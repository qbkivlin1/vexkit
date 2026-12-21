// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeUVUnwrap.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitGeometry.h"

PRAGMA_DEFAULT_VISIBILITY_START
THIRD_PARTY_INCLUDES_START
#include <Eigen/Core>
#include <Eigen/Sparse>
#include <Eigen/SparseCholesky>
THIRD_PARTY_INCLUDES_END
PRAGMA_DEFAULT_VISIBILITY_END

UE_DISABLE_OPTIMIZATION

// ============================================================================
// ============================================================================
//
//                    模块一：Seam检测与岛构建
//                    FVexKit_SeamDetector
//
// ============================================================================
// ============================================================================

// ----------------------------------------------------------------------------
// 主入口函数：检测seam并构建UV岛
// 
// 工作流程：
// 1. 收集所有Prim和Point的拓扑信息
// 2. 检测seam边（基于角度阈值或属性）
// 3. 使用并查集将非seam相邻的Prim合并成岛
// 4. 为每个岛分割seam边上的共用点
// 5. 三角化每个岛
// 6. 查找每个岛的边界
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::DetectSeamsAndBuildIslands(
	FVexKit_VexContext& Ctx,
	const FVexKitNodeUVUnwrapParameter& Parameter,
	TArray<FVexKit_UVIsland>& OutIslands,
	FString& OutLog)
{
	OutLog += TEXT("\n========== [模块一] Seam检测与岛构建 开始 ==========\n");
	OutIslands.Empty();
	
	OutLog += TEXT("\n----- 步骤1：收集拓扑信息 -----\n");
	TArray<int64> AllPrims;
	TArray<TArray<int64>> PrimPoints;
	TMap<int64, TArray<int64>> PointToPrims;
	CollectPrimData(Ctx, AllPrims, PrimPoints, PointToPrims, OutLog);
	if (AllPrims.Num() == 0) { OutLog += TEXT("[步骤1] 没有找到有效的Prim，退出\n"); return; }

	OutLog += TEXT("\n----- 步骤2：检测Seam边 -----\n");
	TSet<FVexKit_Edge> SeamEdges;
	DetectSeamEdges(Ctx, Parameter, AllPrims, PrimPoints, PointToPrims, SeamEdges, OutLog);

	OutLog += TEXT("\n----- 步骤2.5：UV问题检测与自动修复 -----\n");
	FVexKit_UVIssueReport IssueReport;
	DetectAndFixUVIssues(Ctx, AllPrims, PrimPoints, SeamEdges, IssueReport, OutLog);

	OutLog += TEXT("\n----- 步骤3：分裂seam点 -----\n");
	SplitSeamPoints(Ctx, AllPrims, PrimPoints, SeamEdges, OutLog);

	OutLog += TEXT("\n----- 步骤4：构建UV岛 -----\n");
	BuildIslandsAndCollectData(Ctx, AllPrims, PrimPoints, OutIslands, OutLog);

	OutLog += TEXT("\n----- 步骤5：三角化 -----\n");
	for (int32 I = 0; I < OutIslands.Num(); I++)
	{
		OutLog += FString::Printf(TEXT("[步骤5] 三角化岛 %d...\n"), I);
		TriangulateIsland(Ctx, OutIslands[I], PrimPoints, AllPrims, OutLog);
	}

	OutLog += TEXT("\n----- 步骤6：查找边界 -----\n");
	for (int32 I = 0; I < OutIslands.Num(); I++)
	{
		OutLog += FString::Printf(TEXT("[步骤6] 查找岛 %d 的边界...\n"), I);
		FindIslandBoundary(OutIslands[I], OutLog);
	}
	
	OutLog += TEXT("\n========== [模块一] Seam检测与岛构建 完成 ==========\n");
	OutLog += FString::Printf(TEXT("[模块一] 总共构建了 %d 个UV岛\n"), OutIslands.Num());
}

// ----------------------------------------------------------------------------
// 步骤1：收集拓扑信息
// 
// 遍历所有Prim，收集：
// - AllPrims: 所有Prim的全局索引
// - PrimPoints: 每个Prim包含的Point索引（与AllPrims一一对应）
// - PointToPrims: Point到Prim的反向映射
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::CollectPrimData(
	FVexKit_VexContext& Ctx,
	TArray<int64>& OutAllPrims,
	TArray<TArray<int64>>& OutPrimPoints,
	TMap<int64, TArray<int64>>& OutPointToPrims,
	FString& OutLog)
{
	using namespace VexKit_Func::Topology;
	
	OutAllPrims.Empty(); OutPrimPoints.Empty(); OutPointToPrims.Empty();
	Ctx.bForceSingleThread = true;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PrimNum = VCI.SourceElem;
		TArray<int64> Points = GetPrimPoints(VCI, PrimNum);
		if (Points.Num() < 3) return;
		OutAllPrims.Add(PrimNum);
		OutPrimPoints.Add(Points);
		for (int64 PointIdx : Points) OutPointToPrims.FindOrAdd(PointIdx).Add(PrimNum);
	});
	Ctx.Reset();
	
	OutLog += FString::Printf(TEXT("[步骤1] 收集到 %d 个Prim, %d 个唯一Point\n"), 
		OutAllPrims.Num(), OutPointToPrims.Num());
}

// ----------------------------------------------------------------------------
// 步骤2：检测Seam边
// 
// 根据参数设置的检测模式，标记哪些边是seam边：
// - NONE: 不检测seam
// - AUTO_ANGLE: 基于固定角度阈值
// - ADAPTIVE: 自动计算最佳阈值
// - FROM_ATTRIBUTE: 从属性读取
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::DetectSeamEdges(
	FVexKit_VexContext& Ctx,
	const FVexKitNodeUVUnwrapParameter& Parameter,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	const TMap<int64, TArray<int64>>& PointToPrims,
	TSet<FVexKit_Edge>& OutSeamEdges,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	OutSeamEdges.Empty();
	if (Parameter.SeamDetection == EVexKit_SeamDetectionMode::NONE) { OutLog += TEXT("[步骤2] SeamDetection=NONE，不检测seam边\n"); return; }

	TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
	for (int32 I = 0; I < AllPrims.Num(); I++)
	{
		const TArray<int64>& Points = PrimPoints[I];
		for (int32 J = 0; J < Points.Num(); J++)
			EdgeToPrims.FindOrAdd(FVexKit_Edge(Points[J], Points[(J + 1) % Points.Num()])).Add(AllPrims[I]);
	}
	OutLog += FString::Printf(TEXT("[步骤2] 共有 %d 条边\n"), EdgeToPrims.Num());

	double Threshold = Parameter.SeamAngleThreshold;
	if (Parameter.SeamDetection == EVexKit_SeamDetectionMode::ADAPTIVE)
		Threshold = ComputeAdaptiveThreshold(Ctx, AllPrims, PrimPoints, PointToPrims, Parameter, OutLog);

	int32 BoundaryEdgeCount = 0, NonManifoldEdgeCount = 0, AngleSeamCount = 0, AttributeSeamCount = 0;
	
	for (const auto& EdgePair : EdgeToPrims)
	{
		const FVexKit_Edge& Edge = EdgePair.Key;
		const TArray<int64>& Prims = EdgePair.Value;
		if (Prims.Num() == 1) { BoundaryEdgeCount++; continue; }
		if (Prims.Num() >= 3) { OutSeamEdges.Add(Edge); NonManifoldEdgeCount++; OutLog += FString::Printf(TEXT("[步骤2] 非流形边 (%lld, %lld) 被 %d 个面共享，标记为seam\n"), Edge.PtNum0, Edge.PtNum1, Prims.Num()); continue; }

		bool bIsSeam = false;
		switch (Parameter.SeamDetection)
		{
		case EVexKit_SeamDetectionMode::AUTO_ANGLE:
		case EVexKit_SeamDetectionMode::ADAPTIVE:
			{
				double DihedralAngle = ComputeDihedralAngle(Ctx, Prims[0], Prims[1], PrimPoints, AllPrims);
				bIsSeam = (DihedralAngle > Threshold);
				if (bIsSeam) { AngleSeamCount++; OutLog += FString::Printf(TEXT("[步骤2] 边 (%lld, %lld) 二面角=%.2f° > 阈值%.2f°，标记为seam\n"), Edge.PtNum0, Edge.PtNum1, DihedralAngle, Threshold); }
			}
			break;
		case EVexKit_SeamDetectionMode::FROM_ATTRIBUTE:
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { bIsSeam = static_cast<bool>(GetEdgeGroup(VCI, Parameter.SeamAttributeName, Edge)); });
			Ctx.Reset();
			if (bIsSeam) AttributeSeamCount++;
			break;
		default: break;
		}
		if (bIsSeam) OutSeamEdges.Add(Edge);
	}
	
	OutLog += FString::Printf(TEXT("[步骤2] 边界边: %d, 非流形边: %d, 角度seam: %d, 属性seam: %d\n"),
		BoundaryEdgeCount, NonManifoldEdgeCount, AngleSeamCount, AttributeSeamCount);
	OutLog += FString::Printf(TEXT("[步骤2] 总共标记了 %d 条seam边\n"), OutSeamEdges.Num());
}

// ----------------------------------------------------------------------------
// 计算自适应阈值
// ----------------------------------------------------------------------------

double FVexKit_SeamDetector::ComputeAdaptiveThreshold(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	const TMap<int64, TArray<int64>>& PointToPrims,
	const FVexKitNodeUVUnwrapParameter& Parameter,
	FString& OutLog)
{
	TArray<double> DihedralAngles;
	TMap<TPair<int64, int64>, TArray<int64>> EdgeToPrims;
	for (int32 I = 0; I < AllPrims.Num(); I++)
	{
		const TArray<int64>& Points = PrimPoints[I];
		for (int32 J = 0; J < Points.Num(); J++)
			EdgeToPrims.FindOrAdd(TPair<int64, int64>(FMath::Min(Points[J], Points[(J + 1) % Points.Num()]), FMath::Max(Points[J], Points[(J + 1) % Points.Num()]))).Add(AllPrims[I]);
	}
	for (const auto& EdgePair : EdgeToPrims)
	{
		if (EdgePair.Value.Num() == 2)
			DihedralAngles.Add(ComputeDihedralAngle(Ctx, EdgePair.Value[0], EdgePair.Value[1], PrimPoints, AllPrims));
	}
	if (DihedralAngles.Num() == 0) { OutLog += TEXT("[自适应阈值] 没有共享边，使用默认阈值 60.0\n"); return 60.0; }
	DihedralAngles.Sort();
	
	double MinAngle = DihedralAngles[0], MaxAngle = DihedralAngles.Last();
	double Sum = 0; for (double Angle : DihedralAngles) Sum += Angle;
	double Mean = Sum / DihedralAngles.Num();
	double VarianceSum = 0; for (double Angle : DihedralAngles) VarianceSum += FMath::Square(Angle - Mean);
	double StdDev = FMath::Sqrt(VarianceSum / DihedralAngles.Num());
	OutLog += FString::Printf(TEXT("[自适应阈值] 二面角统计: 数量=%d, 最小=%.2f, 最大=%.2f, 均值=%.2f, 标准差=%.2f\n"), DihedralAngles.Num(), MinAngle, MaxAngle, Mean, StdDev);

	if (StdDev < 1.0)
	{
		if (Mean > 30.0) { double Threshold = Mean - 1.0; OutLog += FString::Printf(TEXT("[自适应阈值] 硬表面检测（Mean=%.2f>30），阈值=%.2f\n"), Mean, Threshold); return Threshold; }
		else { OutLog += FString::Printf(TEXT("[自适应阈值] 平滑表面检测（Mean=%.2f<=30），阈值=60.0\n"), Mean); return 60.0; }
	}
	
	// 根据方法计算阈值
	double Threshold = 60.0;
	
	switch (Parameter.AdaptiveMethod)
	{
	case EVexKit_AdaptiveThresholdMethod::PERCENTILE:
		{
			double Percentile = FMath::Clamp(Parameter.AdaptivePercentile, 0.0, 100.0);
			int32 Index = FMath::Clamp(static_cast<int32>(DihedralAngles.Num() * Percentile / 100.0), 0, DihedralAngles.Num() - 1);
			Threshold = DihedralAngles[Index];
			OutLog += FString::Printf(TEXT("[自适应阈值] 百分位数 %.1f%% -> 阈值 = %.2f\n"), Percentile, Threshold);
		}
		break;
		
	case EVexKit_AdaptiveThresholdMethod::MEAN_STDDEV:
		{
			Threshold = Mean + Parameter.AdaptiveStdDevMultiplier * StdDev;
			Threshold = FMath::Clamp(Threshold, 0.0, 180.0);
			OutLog += FString::Printf(TEXT("[自适应阈值] Mean(%.2f) + %.2f * StdDev(%.2f) = %.2f\n"), 
				Mean, Parameter.AdaptiveStdDevMultiplier, StdDev, Threshold);
		}
		break;
		
	case EVexKit_AdaptiveThresholdMethod::OTSU:
		Threshold = ComputeOtsuThreshold(DihedralAngles, OutLog);
		break;
		
	case EVexKit_AdaptiveThresholdMethod::KMEANS:
		Threshold = ComputeKMeansThreshold(DihedralAngles, OutLog);
		break;
	}
	
	return Threshold;
}

// ----------------------------------------------------------------------------
// 计算两个面之间的二面角
// ----------------------------------------------------------------------------

double FVexKit_SeamDetector::ComputeDihedralAngle(
	FVexKit_VexContext& Ctx,
	int64 Prim0, int64 Prim1,
	const TArray<TArray<int64>>& PrimPoints,
	const TArray<int64>& AllPrims)
{
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	int32 Idx0 = AllPrims.Find(Prim0), Idx1 = AllPrims.Find(Prim1);
	if (Idx0 == INDEX_NONE || Idx1 == INDEX_NONE) return 0.0;
	FVector Normal0, Normal1;
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<FVector> Positions0, Positions1;
		for (int64 Pt : PrimPoints[Idx0]) Positions0.Add(GetP(VCI, Pt));
		for (int64 Pt : PrimPoints[Idx1]) Positions1.Add(GetP(VCI, Pt));
		if (Positions0.Num() >= 3) Normal0 = VexKit_Math::GetPrimNormal(Positions0);
		if (Positions1.Num() >= 3) Normal1 = VexKit_Math::GetPrimNormal(Positions1);
	});
	Ctx.Reset();
	return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(Normal0, Normal1), -1.0, 1.0)));
}

// ----------------------------------------------------------------------------
// 大津法计算阈值
// ----------------------------------------------------------------------------

double FVexKit_SeamDetector::ComputeOtsuThreshold(const TArray<double>& Angles, FString& OutLog)
{
	if (Angles.Num() < 2)
	{
		return 60.0;
	}
	
	double MinAngle = Angles[0];
	double MaxAngle = Angles.Last();
	double Range = MaxAngle - MinAngle;
	
	if (Range < 1.0)
	{
		double Sum = 0;
		for (double A : Angles) Sum += A;
		return Sum / Angles.Num();
	}
	
	const int32 NumBins = 256;
	TArray<int32> Histogram;
	Histogram.SetNumZeroed(NumBins);
	double BinWidth = Range / NumBins;
	
	for (double Angle : Angles)
	{
		int32 Bin = FMath::Clamp(static_cast<int32>((Angle - MinAngle) / BinWidth), 0, NumBins - 1);
		Histogram[Bin]++;
	}
	
	int32 Total = Angles.Num();
	double SumAll = 0;
	for (int32 I = 0; I < NumBins; I++)
	{
		SumAll += I * Histogram[I];
	}
	
	double BestThreshold = 0;
	double MaxVariance = 0;
	int32 W0 = 0;
	double Sum0 = 0;
	
	for (int32 T = 0; T < NumBins; T++)
	{
		W0 += Histogram[T];
		if (W0 == 0) continue;
		
		int32 W1 = Total - W0;
		if (W1 == 0) break;
		
		Sum0 += T * Histogram[T];
		
		double Mean0 = Sum0 / W0;
		double Mean1 = (SumAll - Sum0) / W1;
		
		double Variance = static_cast<double>(W0) * W1 * FMath::Square(Mean0 - Mean1);
		
		if (Variance > MaxVariance)
		{
			MaxVariance = Variance;
			BestThreshold = MinAngle + (T + 0.5) * BinWidth;
		}
	}
	
	OutLog += FString::Printf(TEXT("[大津法] 最佳阈值: %.2f (方差: %.2f)\n"), BestThreshold, MaxVariance);
	return BestThreshold;
}

// ----------------------------------------------------------------------------
// K-Means计算阈值
// ----------------------------------------------------------------------------

double FVexKit_SeamDetector::ComputeKMeansThreshold(const TArray<double>& Angles, FString& OutLog)
{
	if (Angles.Num() < 2)
	{
		return 60.0;
	}
	
	double C0 = Angles[0];
	double C1 = Angles.Last();
	
	const int32 MaxIterations = 50;
	const double Tolerance = 0.01;
	
	for (int32 Iter = 0; Iter < MaxIterations; Iter++)
	{
		double Sum0 = 0, Sum1 = 0;
		int32 Count0 = 0, Count1 = 0;
		
		for (double Angle : Angles)
		{
			double Dist0 = FMath::Abs(Angle - C0);
			double Dist1 = FMath::Abs(Angle - C1);
			
			if (Dist0 < Dist1)
			{
				Sum0 += Angle;
				Count0++;
			}
			else
			{
				Sum1 += Angle;
				Count1++;
			}
		}
		
		double NewC0 = Count0 > 0 ? Sum0 / Count0 : C0;
		double NewC1 = Count1 > 0 ? Sum1 / Count1 : C1;
		
		if (FMath::Abs(NewC0 - C0) < Tolerance && FMath::Abs(NewC1 - C1) < Tolerance)
		{
			OutLog += FString::Printf(TEXT("[K-Means] 在第 %d 次迭代收敛\n"), Iter);
			break;
		}
		
		C0 = NewC0;
		C1 = NewC1;
	}
	
	if (C0 > C1)
	{
		double Temp = C0;
		C0 = C1;
		C1 = Temp;
	}
	
	double Threshold = (C0 + C1) / 2.0;
	OutLog += FString::Printf(TEXT("[K-Means] 聚类中心: %.2f 和 %.2f -> 阈值: %.2f\n"), C0, C1, Threshold);
	return Threshold;
}

// ----------------------------------------------------------------------------
// 步骤3：分裂seam点
// 
// 对于seam边上被多个Prim共用的点，直接在Geo中创建新Point
// 这样每个Prim使用独立的Point，后续可以有不同的UV
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::SplitSeamPoints(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	TArray<TArray<int64>>& InOutPrimPoints,
	const TSet<FVexKit_Edge>& SeamEdges,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Func::Topology;
	
	Ctx.bForceSingleThread = true;
	TMap<int64, TArray<int64>> PointToPrims;
	for (int32 I = 0; I < AllPrims.Num(); I++)
		for (int64 Pt : InOutPrimPoints[I]) PointToPrims.FindOrAdd(Pt).Add(AllPrims[I]);

	TSet<int64> SeamPointsToSplit;
	for (const auto& SeamEdge : SeamEdges)
		for (int64 Pt : { SeamEdge.PtNum0, SeamEdge.PtNum1 })
		{
			const TArray<int64>* PrimsUsingPt = PointToPrims.Find(Pt);
			if (PrimsUsingPt && PrimsUsingPt->Num() > 1) SeamPointsToSplit.Add(Pt);
		}
	OutLog += FString::Printf(TEXT("[步骤3] 共有 %d 个唯一点，其中 %d 个需要分裂\n"), PointToPrims.Num(), SeamPointsToSplit.Num());
	if (SeamPointsToSplit.Num() == 0) { OutLog += TEXT("[步骤3] 没有需要分裂的点\n"); return; }

	TMap<TPair<int64, int64>, int64> SplitPointMap;
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (int64 OriginalPt : SeamPointsToSplit)
		{
			const TArray<int64>& PrimsUsingPoint = PointToPrims[OriginalPt];
			FVector OriginalPos = GetP(VCI, OriginalPt);
			bool bFirst = true;
			for (int64 PrimIdx : PrimsUsingPoint)
			{
				if (bFirst) { SplitPointMap.Add(TPair<int64, int64>(OriginalPt, PrimIdx), OriginalPt); bFirst = false; }
				else
				{
					int64 NewPointIdx = AddPoint(VCI, OriginalPos);
					SplitPointMap.Add(TPair<int64, int64>(OriginalPt, PrimIdx), NewPointIdx);
					OutLog += FString::Printf(TEXT("[步骤3] seam点 %lld 为Prim %lld 分裂创建新点 %lld\n"), OriginalPt, PrimIdx, NewPointIdx);
				}
			}
		}
	});
	Ctx.Commit();

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (int32 I = 0; I < AllPrims.Num(); I++)
		{
			int64 PrimIdx = AllPrims[I];
			TArray<int64>& Points = InOutPrimPoints[I];
			bool bModified = false;
			for (int32 J = 0; J < Points.Num(); J++)
			{
				int64* NewPt = SplitPointMap.Find(TPair<int64, int64>(Points[J], PrimIdx));
				if (NewPt && *NewPt != Points[J]) { Points[J] = *NewPt; bModified = true; }
			}
			if (bModified) SetPrimPoints(VCI, PrimIdx, Points);
		}
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	OutLog += FString::Printf(TEXT("[步骤3] 分裂完成\n"));
}

// ----------------------------------------------------------------------------
// 步骤4：基于分裂后的点构建UV岛
// 
// 使用并查集，基于共享点来合并Prim成岛
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::BuildIslandsAndCollectData(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	TArray<FVexKit_UVIsland>& OutIslands,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	OutIslands.Empty();
	if (AllPrims.Num() == 0) return;

	TMap<int64, int64> Parent;
	for (int64 Prim : AllPrims) Parent.Add(Prim, Prim);
	TFunction<int64(int64)> FindRoot = [&](int64 Prim) -> int64 { if (Parent[Prim] != Prim) Parent[Prim] = FindRoot(Parent[Prim]); return Parent[Prim]; };
	auto Union = [&](int64 Prim1, int64 Prim2) { int64 R1 = FindRoot(Prim1), R2 = FindRoot(Prim2); if (R1 != R2) Parent[R1] = R2; };

	TMap<int64, TArray<int64>> PointToPrims;
	for (int32 I = 0; I < AllPrims.Num(); I++)
		for (int64 Pt : PrimPoints[I]) PointToPrims.FindOrAdd(Pt).Add(AllPrims[I]);

	int32 MergeCount = 0;
	for (const auto& PointPair : PointToPrims)
	{
		const TArray<int64>& Prims = PointPair.Value;
		if (Prims.Num() >= 2)
			for (int32 I = 1; I < Prims.Num(); I++)
				if (FindRoot(Prims[0]) != FindRoot(Prims[I])) { Union(Prims[0], Prims[I]); MergeCount++; }
	}
	OutLog += FString::Printf(TEXT("[步骤4] 执行了 %d 次合并操作\n"), MergeCount);

	TMap<int64, TArray<int64>> IslandPrims;
	for (int64 Prim : AllPrims) IslandPrims.FindOrAdd(FindRoot(Prim)).Add(Prim);
	OutLog += FString::Printf(TEXT("[步骤4] 构建了 %d 个岛\n"), IslandPrims.Num());

	Ctx.bForceSingleThread = true;
	int32 IslandIdx = 0;
	for (const auto& IslandPair : IslandPrims)
	{
		FVexKit_UVIsland Island;
		Island.IslandID = IslandIdx;
		Island.PrimIndices = IslandPair.Value;
		TSet<int64> IslandPoints;
		for (int64 PrimIdx : Island.PrimIndices)
		{
			int32 PrimArrayIdx = AllPrims.Find(PrimIdx);
			if (PrimArrayIdx != INDEX_NONE) for (int64 Pt : PrimPoints[PrimArrayIdx]) IslandPoints.Add(Pt);
		}
		Island.PointIndices = IslandPoints.Array();
		OutLog += FString::Printf(TEXT("[步骤4] 岛 %d: %d 个Prim, %d 个点\n"), IslandIdx, Island.PrimIndices.Num(), Island.PointIndices.Num());
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { for (int64 Pt : Island.PointIndices) Island.PointPositions.Add(Pt, GetP(VCI, Pt)); });
		Ctx.Reset();
		OutIslands.Add(MoveTemp(Island));
		IslandIdx++;
	}
}

// ----------------------------------------------------------------------------
// 步骤5：三角化
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::TriangulateIsland(
	FVexKit_VexContext& Ctx,
	FVexKit_UVIsland& Island,
	const TArray<TArray<int64>>& PrimPoints,
	const TArray<int64>& AllPrims,
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	Island.Triangles.Empty();
	
	OutLog += FString::Printf(TEXT("[步骤5] 岛 %d: %d 个Prim, %d 个点\n"), 
		Island.IslandID, Island.PrimIndices.Num(), Island.PointIndices.Num());
	
	// 构建点索引集合用于验证
	TSet<int64> IslandPointSet(Island.PointIndices);
	
	for (int64 PrimIdx : Island.PrimIndices)
	{
		int32 PrimArrayIdx = AllPrims.Find(PrimIdx);
		if (PrimArrayIdx == INDEX_NONE) continue;
		
		const TArray<int64>& Points = PrimPoints[PrimArrayIdx];
		if (Points.Num() < 3) continue;
		
		// 验证所有点都在岛内
		bool bAllPointsValid = true;
		for (int64 Pt : Points)
		{
			if (!IslandPointSet.Contains(Pt))
			{
				bAllPointsValid = false;
				break;
			}
		}
		if (!bAllPointsValid) continue;
		
		// 三角化（使用全局索引）
		if (Points.Num() == 3)
		{
			Island.Triangles.Add(MakeTuple(Points[0], Points[1], Points[2]));
		}
		else
		{
			// 耳切法三角化
			TArray<FVector> LocalPositions;
			LocalPositions.SetNum(Points.Num());
			for (int32 I = 0; I < Points.Num(); I++)
			{
				const FVector* Pos = Island.PointPositions.Find(Points[I]);
				LocalPositions[I] = Pos ? *Pos : FVector::ZeroVector;
			}
			
			TArray<int64> PolyIndices;
			PolyIndices.SetNum(Points.Num());
			for (int32 I = 0; I < Points.Num(); I++)
			{
				PolyIndices[I] = I;
			}
			
			TArray<int64> TriangleIndicesLocal;
			FVector PrimNormal;
			if (VexKit_Geometry::Triangulate(LocalPositions, PolyIndices, PrimNormal, TriangleIndicesLocal))
			{
				for (int32 I = 0; I + 2 < TriangleIndicesLocal.Num(); I += 3)
				{
					int64 Idx0 = Points[TriangleIndicesLocal[I]];
					int64 Idx1 = Points[TriangleIndicesLocal[I + 1]];
					int64 Idx2 = Points[TriangleIndicesLocal[I + 2]];
					Island.Triangles.Add(MakeTuple(Idx0, Idx1, Idx2));
				}
			}
			else
			{
				// 回退到扇形三角化
				for (int32 I = 1; I < Points.Num() - 1; I++)
				{
					Island.Triangles.Add(MakeTuple(Points[0], Points[I], Points[I + 1]));
				}
			}
		}
	}
	
	OutLog += FString::Printf(TEXT("[步骤5] 岛 %d 生成了 %d 个三角形\n"), Island.IslandID, Island.Triangles.Num());
}

// ----------------------------------------------------------------------------
// 步骤6：查找边界
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::FindIslandBoundary(
	FVexKit_UVIsland& Island,
	FString& OutLog)
{
	Island.BoundaryEdges.Empty();
	Island.BoundaryPoints.Empty();
	
	if (Island.Triangles.Num() == 0)
	{
		OutLog += FString::Printf(TEXT("[步骤6] 岛 %d 没有三角形，跳过边界查找\n"), Island.IslandID);
		return;
	}
	
	// 统计每条边出现的次数（使用全局索引）
	TMap<FVexKit_Edge, int32> EdgeCount;
	
	for (const auto& Tri : Island.Triangles)
	{
		auto AddEdge = [&](int64 A, int64 B)
		{
			FVexKit_Edge Edge(A, B);
			EdgeCount.FindOrAdd(Edge)++;
		};
		
		AddEdge(Tri.Get<0>(), Tri.Get<1>());
		AddEdge(Tri.Get<1>(), Tri.Get<2>());
		AddEdge(Tri.Get<2>(), Tri.Get<0>());
	}
	
	// 边界边只出现一次
	for (const auto& EC : EdgeCount)
	{
		if (EC.Value == 1)
		{
			Island.BoundaryEdges.Add(EC.Key);
		}
	}
	
	if (Island.BoundaryEdges.Num() == 0)
	{
		OutLog += FString::Printf(TEXT("[步骤6] 岛 %d 没有边界边（闭合曲面）\n"), Island.IslandID);
		return;
	}
	
	// 构建边界点的邻接关系
	TMap<int64, TArray<int64>> PointNeighbors;
	for (const auto& Edge : Island.BoundaryEdges)
	{
		PointNeighbors.FindOrAdd(Edge.PtNum0).Add(Edge.PtNum1);
		PointNeighbors.FindOrAdd(Edge.PtNum1).Add(Edge.PtNum0);
	}
	
	// 收集所有边界点
	TSet<int64> AllBoundaryPoints;
	for (const auto& Edge : Island.BoundaryEdges)
	{
		AllBoundaryPoints.Add(Edge.PtNum0);
		AllBoundaryPoints.Add(Edge.PtNum1);
	}
	
	// 遍历所有边界环（可能有多个不连通的边界）
	TSet<int64> GlobalVisited;
	int32 BoundaryLoopCount = 0;
	
	for (int64 StartCandidate : AllBoundaryPoints)
	{
		if (GlobalVisited.Contains(StartCandidate))
		{
			continue;
		}
		
		// 从这个点开始遍历一个边界环
		int64 StartPoint = StartCandidate;
		int64 CurrentPoint = StartPoint;
		int64 PrevPoint = -1;
		
		while (!GlobalVisited.Contains(CurrentPoint))
		{
			GlobalVisited.Add(CurrentPoint);
			Island.BoundaryPoints.Add(CurrentPoint);
			
			const TArray<int64>* Neighbors = PointNeighbors.Find(CurrentPoint);
			if (!Neighbors || Neighbors->Num() == 0) break;
			
			int64 NextPoint = -1;
			for (int64 N : *Neighbors)
			{
				if (N != PrevPoint && !GlobalVisited.Contains(N))
				{
					NextPoint = N;
					break;
				}
			}
			
			if (NextPoint == -1)
			{
				// 检查是否回到起点形成闭环
				if (Neighbors->Contains(StartPoint))
				{
					break;
				}
				// 尝试找任何未访问的邻居
				for (int64 N : *Neighbors)
				{
					if (!GlobalVisited.Contains(N))
					{
						NextPoint = N;
						break;
					}
				}
				if (NextPoint == -1) break;
			}
			
			PrevPoint = CurrentPoint;
			CurrentPoint = NextPoint;
		}
		
		BoundaryLoopCount++;
	}
	
	OutLog += FString::Printf(TEXT("[步骤6] 岛 %d 有 %d 条边界边, %d 个边界点, %d 个边界环\n"), 
		Island.IslandID, Island.BoundaryEdges.Num(), Island.BoundaryPoints.Num(), BoundaryLoopCount);
}

// ----------------------------------------------------------------------------
// UV问题检测与自动修复
// 
// 完整的UV问题检测流程：
// 1. 检测非流形几何
// 2. 检测闭合曲面
// 3. 分类曲面类型（圆柱、球面、环面等）
// 4. 检查现有seam是否足够
// 5. 自动建议并添加seam边
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::DetectAndFixUVIssues(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	TSet<FVexKit_Edge>& InOutSeamEdges,
	FVexKit_UVIssueReport& OutReport,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	OutReport = FVexKit_UVIssueReport();
	OutReport.NumFaces = AllPrims.Num();
	if (AllPrims.Num() == 0) { OutLog += TEXT("[UV问题检测] 没有面，跳过检测\n"); return; }

	TSet<int64> Vertices;
	TMap<FVexKit_Edge, int32> EdgeCount;
	TArray<FVexKit_Edge> BoundaryEdges, InternalEdges;
	for (int32 I = 0; I < AllPrims.Num(); I++)
	{
		const TArray<int64>& Points = PrimPoints[I];
		for (int32 J = 0; J < Points.Num(); J++)
		{
			Vertices.Add(Points[J]);
			EdgeCount.FindOrAdd(FVexKit_Edge(Points[J], Points[(J + 1) % Points.Num()]))++;
		}
	}
	OutReport.NumVertices = Vertices.Num();
	OutReport.NumEdges = EdgeCount.Num();
	for (const auto& EC : EdgeCount)
	{
		if (EC.Value == 1) BoundaryEdges.Add(EC.Key);
		else if (EC.Value == 2 && !InOutSeamEdges.Contains(EC.Key)) InternalEdges.Add(EC.Key);
	}
	OutReport.NumBoundaryEdges = BoundaryEdges.Num();
	OutReport.bHasNonManifoldGeometry = HasNonManifoldGeometry(EdgeCount);
	if (OutReport.bHasNonManifoldGeometry) { OutReport.bHasIssues = true; OutReport.Issues.Add(TEXT("存在非流形几何（边被3个或更多面共享）")); OutLog += TEXT("[UV问题检测] 警告：存在非流形几何\n"); }
	OutReport.EulerCharacteristic = OutReport.NumVertices - OutReport.NumEdges + OutReport.NumFaces;
	OutReport.NumBoundaryLoops = CountBoundaryLoops(BoundaryEdges);
	OutReport.bIsClosedSurface = (OutReport.NumBoundaryEdges == 0);
	OutReport.Genus = OutReport.bIsClosedSurface ? (2 - OutReport.EulerCharacteristic) / 2 : (2 - OutReport.EulerCharacteristic - OutReport.NumBoundaryLoops) / 2;
	OutReport.Genus = FMath::Max(0, OutReport.Genus);
	OutLog += FString::Printf(TEXT("[UV问题检测] 拓扑信息: V=%d, E=%d, F=%d, χ=%d, 边界环=%d, 亏格=%d\n"), OutReport.NumVertices, OutReport.NumEdges, OutReport.NumFaces, OutReport.EulerCharacteristic, OutReport.NumBoundaryLoops, OutReport.Genus);
	OutReport.SurfaceType = ClassifySurfaceType(OutReport.EulerCharacteristic, OutReport.NumBoundaryLoops, OutReport.Genus, OutReport.bIsClosedSurface);
	OutLog += FString::Printf(TEXT("[UV问题检测] 曲面类型: %s\n"), *OutReport.GetSurfaceTypeName());
	OutReport.MinSeamsRequired = CalculateMinSeams(OutReport.SurfaceType, OutReport.Genus);

	switch (OutReport.SurfaceType)
	{
	case EVexKit_SurfaceType::DISK: OutLog += TEXT("[UV问题检测] 圆盘拓扑，无需额外seam\n"); break;
	case EVexKit_SurfaceType::CYLINDER: OutReport.bHasIssues = true; OutReport.Issues.Add(TEXT("圆柱体需要至少一条竖向接缝")); OutLog += TEXT("[UV问题检测] 圆柱体检测，需要添加seam\n"); SuggestCylinderSeams(Ctx, AllPrims, PrimPoints, InternalEdges, InOutSeamEdges, OutReport.SuggestedSeams, OutLog); break;
	case EVexKit_SurfaceType::SPHERE: OutReport.bHasIssues = true; OutReport.Issues.Add(TEXT("球面需要接缝，且无法无拉伸展开")); OutReport.Issues.Add(TEXT("建议使用多面体投影或分割")); OutLog += TEXT("[UV问题检测] 球面检测，需要添加seam\n"); SuggestSphereSeams(Ctx, AllPrims, PrimPoints, InternalEdges, InOutSeamEdges, OutReport.SuggestedSeams, OutLog); break;
	case EVexKit_SurfaceType::TORUS: OutReport.bHasIssues = true; OutReport.Issues.Add(TEXT("环面需要至少两条接缝")); OutLog += TEXT("[UV问题检测] 环面检测，需要添加seam\n"); SuggestTorusSeams(Ctx, AllPrims, PrimPoints, InternalEdges, InOutSeamEdges, OutReport.SuggestedSeams, OutLog); break;
	case EVexKit_SurfaceType::CLOSED_OTHER: OutReport.bHasIssues = true; OutReport.Issues.Add(FString::Printf(TEXT("闭合曲面（亏格=%d），需要接缝"), OutReport.Genus)); OutLog += FString::Printf(TEXT("[UV问题检测] 其他闭合曲面（亏格=%d），需要添加seam\n"), OutReport.Genus); SuggestSphereSeams(Ctx, AllPrims, PrimPoints, InternalEdges, InOutSeamEdges, OutReport.SuggestedSeams, OutLog); break;
	default: break;
	}

	if (OutReport.SuggestedSeams.Num() > 0)
	{
		OutLog += FString::Printf(TEXT("[UV问题检测] 自动添加 %d 条seam边\n"), OutReport.SuggestedSeams.Num());
		for (const FVexKit_Edge& Edge : OutReport.SuggestedSeams) { InOutSeamEdges.Add(Edge); OutLog += FString::Printf(TEXT("[UV问题检测] 添加seam边: (%lld, %lld)\n"), Edge.PtNum0, Edge.PtNum1); }
	}
	if (OutReport.bHasIssues) { OutLog += TEXT("[UV问题检测] 检测到以下问题:\n"); for (const FString& Issue : OutReport.Issues) OutLog += FString::Printf(TEXT("  - %s\n"), *Issue); }
	else OutLog += TEXT("[UV问题检测] 未检测到UV问题\n");
}

// ----------------------------------------------------------------------------
// 分类曲面类型
// ----------------------------------------------------------------------------

EVexKit_SurfaceType FVexKit_SeamDetector::ClassifySurfaceType(
	int32 EulerCharacteristic,
	int32 NumBoundaryLoops,
	int32 Genus,
	bool bIsClosedSurface)
{
	// 圆盘拓扑：χ=1, 1个边界环
	if (EulerCharacteristic == 1 && NumBoundaryLoops == 1)
	{
		return EVexKit_SurfaceType::DISK;
	}
	
	// 闭合曲面
	if (bIsClosedSurface)
	{
		// 球面：χ=2, g=0
		if (EulerCharacteristic == 2 && Genus == 0)
		{
			return EVexKit_SurfaceType::SPHERE;
		}
		
		// 环面：χ=0, g=1
		if (EulerCharacteristic == 0 && Genus == 1)
		{
			return EVexKit_SurfaceType::TORUS;
		}
		
		// 其他闭合曲面
		return EVexKit_SurfaceType::CLOSED_OTHER;
	}
	
	// 圆柱体：χ=0, 2个边界环
	if (EulerCharacteristic == 0 && NumBoundaryLoops == 2)
	{
		return EVexKit_SurfaceType::CYLINDER;
	}
	
	// 其他情况
	if (NumBoundaryLoops > 0)
	{
		return EVexKit_SurfaceType::DISK;  // 有边界的开放曲面
	}
	
	return EVexKit_SurfaceType::UNKNOWN;
}

// ----------------------------------------------------------------------------
// 计算最少需要的seam数量
// ----------------------------------------------------------------------------

int32 FVexKit_SeamDetector::CalculateMinSeams(EVexKit_SurfaceType SurfaceType, int32 Genus)
{
	switch (SurfaceType)
	{
	case EVexKit_SurfaceType::DISK:
		return 0;
	case EVexKit_SurfaceType::CYLINDER:
		return 1;  // 一条竖向seam
	case EVexKit_SurfaceType::SPHERE:
		return 1;  // 至少一条seam（通常是经线）
	case EVexKit_SurfaceType::TORUS:
		return 2;  // 两条seam（经向和纬向各一条）
	case EVexKit_SurfaceType::CLOSED_OTHER:
		return 2 * Genus;  // 每个handle需要2条seam
	default:
		return 0;
	}
}

// ----------------------------------------------------------------------------
// 检测非流形几何
// ----------------------------------------------------------------------------

bool FVexKit_SeamDetector::HasNonManifoldGeometry(
	const TMap<FVexKit_Edge, int32>& EdgeCount)
{
	for (const auto& EC : EdgeCount)
	{
		if (EC.Value >= 3)
		{
			return true;
		}
	}
	return false;
}

// ----------------------------------------------------------------------------
// 计算边界环数量
// ----------------------------------------------------------------------------

int32 FVexKit_SeamDetector::CountBoundaryLoops(
	const TArray<FVexKit_Edge>& BoundaryEdges)
{
	if (BoundaryEdges.Num() == 0)
	{
		return 0;
	}
	
	// 构建邻接关系
	TMap<int64, TArray<int64>> PointNeighbors;
	for (const FVexKit_Edge& Edge : BoundaryEdges)
	{
		PointNeighbors.FindOrAdd(Edge.PtNum0).Add(Edge.PtNum1);
		PointNeighbors.FindOrAdd(Edge.PtNum1).Add(Edge.PtNum0);
	}
	
	// 收集所有边界点
	TSet<int64> AllPoints;
	for (const FVexKit_Edge& Edge : BoundaryEdges)
	{
		AllPoints.Add(Edge.PtNum0);
		AllPoints.Add(Edge.PtNum1);
	}
	
	// 使用并查集计算连通分量数
	TMap<int64, int64> Parent;
	for (int64 Pt : AllPoints)
	{
		Parent.Add(Pt, Pt);
	}
	
	TFunction<int64(int64)> FindRoot = [&](int64 Pt) -> int64
	{
		if (Parent[Pt] != Pt)
		{
			Parent[Pt] = FindRoot(Parent[Pt]);
		}
		return Parent[Pt];
	};
	
	auto Union = [&](int64 A, int64 B)
	{
		int64 RootA = FindRoot(A);
		int64 RootB = FindRoot(B);
		if (RootA != RootB)
		{
			Parent[RootA] = RootB;
		}
	};
	
	for (const FVexKit_Edge& Edge : BoundaryEdges)
	{
		Union(Edge.PtNum0, Edge.PtNum1);
	}
	
	TSet<int64> Roots;
	for (int64 Pt : AllPoints)
	{
		Roots.Add(FindRoot(Pt));
	}
	
	return Roots.Num();
}

// ----------------------------------------------------------------------------
// 为圆柱体建议seam位置
// 
// 策略：找一条从一个边界环到另一个边界环的最短路径
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::SuggestCylinderSeams(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	const TArray<FVexKit_Edge>& InternalEdges,
	const TSet<FVexKit_Edge>& ExistingSeams,
	TArray<FVexKit_Edge>& OutSuggestedSeams,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	if (InternalEdges.Num() == 0) { OutLog += TEXT("[圆柱体seam] 没有可用的内部边\n"); return; }
	double MaxLength = -1.0;
	FVexKit_Edge BestEdge(-1, -1);
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FVexKit_Edge& Edge : InternalEdges)
		{
			double Length = FVector::Distance(GetP(VCI, Edge.PtNum0), GetP(VCI, Edge.PtNum1));
			if (Length > MaxLength) { MaxLength = Length; BestEdge = Edge; }
		}
	});
	Ctx.Reset();
	if (BestEdge.PtNum0 >= 0) { OutSuggestedSeams.Add(BestEdge); OutLog += FString::Printf(TEXT("[圆柱体seam] 建议seam边: (%lld, %lld), 长度: %.2f\n"), BestEdge.PtNum0, BestEdge.PtNum1, MaxLength); }
}

// ----------------------------------------------------------------------------
// 为球面建议seam位置
// 
// 策略：找一条从"北极"到"南极"的路径（最高点到最低点）
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::SuggestSphereSeams(
	FVexKit_VexContext& Ctx,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	const TArray<FVexKit_Edge>& InternalEdges,
	const TSet<FVexKit_Edge>& ExistingSeams,
	TArray<FVexKit_Edge>& OutSuggestedSeams,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	if (InternalEdges.Num() == 0)
	{
		OutLog += TEXT("[球面seam] 没有可用的内部边\n");
		return;
	}
	
	// 收集所有点
	TSet<int64> AllPoints;
	for (const FVexKit_Edge& Edge : InternalEdges)
	{
		AllPoints.Add(Edge.PtNum0);
		AllPoints.Add(Edge.PtNum1);
	}
	
	// 找最高点和最低点
	int64 TopPoint = -1, BottomPoint = -1;
	double MaxZ = -DBL_MAX, MinZ = DBL_MAX;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (int64 Pt : AllPoints)
		{
			FVector Pos = GetP(VCI, Pt);
			if (Pos.Z > MaxZ) { MaxZ = Pos.Z; TopPoint = Pt; }
			if (Pos.Z < MinZ) { MinZ = Pos.Z; BottomPoint = Pt; }
		}
	});
	Ctx.Reset();
	
	if (TopPoint < 0 || BottomPoint < 0 || TopPoint == BottomPoint)
	{
		// 回退：选择最长的边
		double MaxLength = -1.0;
		FVexKit_Edge BestEdge(-1, -1);
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (const FVexKit_Edge& Edge : InternalEdges)
			{
				FVector P0 = GetP(VCI, Edge.PtNum0), P1 = GetP(VCI, Edge.PtNum1);
				double Length = FVector::Distance(P0, P1);
				if (Length > MaxLength) { MaxLength = Length; BestEdge = Edge; }
			}
		});
		Ctx.Reset();
		if (BestEdge.PtNum0 >= 0) OutSuggestedSeams.Add(BestEdge);
		return;
	}
	
	// 使用BFS找从TopPoint到BottomPoint的路径
	TMap<int64, TArray<int64>> PointNeighbors;
	TMap<TPair<int64, int64>, FVexKit_Edge> NeighborToEdge;
	
	for (const FVexKit_Edge& Edge : InternalEdges)
	{
		PointNeighbors.FindOrAdd(Edge.PtNum0).Add(Edge.PtNum1);
		PointNeighbors.FindOrAdd(Edge.PtNum1).Add(Edge.PtNum0);
		NeighborToEdge.Add(TPair<int64, int64>(Edge.PtNum0, Edge.PtNum1), Edge);
		NeighborToEdge.Add(TPair<int64, int64>(Edge.PtNum1, Edge.PtNum0), Edge);
	}
	
	// BFS
	TMap<int64, int64> Parent;
	TQueue<int64> Queue;
	TSet<int64> Visited;
	
	Queue.Enqueue(TopPoint);
	Visited.Add(TopPoint);
	Parent.Add(TopPoint, -1);
	
	bool bFound = false;
	while (!Queue.IsEmpty() && !bFound)
	{
		int64 Current;
		Queue.Dequeue(Current);
		
		if (Current == BottomPoint)
		{
			bFound = true;
			break;
		}
		
		const TArray<int64>* Neighbors = PointNeighbors.Find(Current);
		if (Neighbors)
		{
			for (int64 Next : *Neighbors)
			{
				if (!Visited.Contains(Next))
				{
					Visited.Add(Next);
					Parent.Add(Next, Current);
					Queue.Enqueue(Next);
				}
			}
		}
	}
	
	if (bFound)
	{
		// 回溯路径
		int64 Current = BottomPoint;
		while (Parent.Contains(Current) && Parent[Current] >= 0)
		{
			int64 Prev = Parent[Current];
			FVexKit_Edge* Edge = NeighborToEdge.Find(TPair<int64, int64>(Prev, Current));
			if (Edge)
			{
				OutSuggestedSeams.Add(*Edge);
			}
			Current = Prev;
		}
		
		OutLog += FString::Printf(TEXT("[球面seam] 找到从顶点%lld到底点%lld的路径，共%d条边\n"), 
			TopPoint, BottomPoint, OutSuggestedSeams.Num());
	}
	else
	{
		// 回退：选择最长的边
		double MaxLength = -1.0;
		FVexKit_Edge BestEdge(-1, -1);
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (const FVexKit_Edge& Edge : InternalEdges)
			{
				FVector P0 = GetP(VCI, Edge.PtNum0), P1 = GetP(VCI, Edge.PtNum1);
				double Length = FVector::Distance(P0, P1);
				if (Length > MaxLength) { MaxLength = Length; BestEdge = Edge; }
			}
		});
		Ctx.Reset();
		if (BestEdge.PtNum0 >= 0) OutSuggestedSeams.Add(BestEdge);
		OutLog += TEXT("[球面seam] 未找到路径，使用最长边作为seam\n");
	}
}

// ----------------------------------------------------------------------------
// 为环面建议seam位置
// 
// 策略：需要两条正交的seam（经向和纬向）
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::SuggestTorusSeams(
	FVexKit_VexContext& VexContext,
	const TArray<int64>& AllPrims,
	const TArray<TArray<int64>>& PrimPoints,
	const TArray<FVexKit_Edge>& InternalEdges,
	const TSet<FVexKit_Edge>& ExistingSeams,
	TArray<FVexKit_Edge>& OutSuggestedSeams,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	if (InternalEdges.Num() < 2)
	{
		OutLog += TEXT("[环面seam] 内部边不足\n");
		return;
	}
	
	// 简化策略：选择两条最长且不共享顶点的边
	TArray<TPair<double, FVexKit_Edge>> EdgeLengths;
	
	VexContext.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FVexKit_Edge& Edge : InternalEdges)
		{
			FVector P0 = GetP(VCI, Edge.PtNum0);
			FVector P1 = GetP(VCI, Edge.PtNum1);
			double Length = FVector::Distance(P0, P1);
			EdgeLengths.Add(TPair<double, FVexKit_Edge>(Length, Edge));
		}
	});
	VexContext.Reset();
	
	// 按长度排序
	EdgeLengths.Sort([](const TPair<double, FVexKit_Edge>& A, const TPair<double, FVexKit_Edge>& B)
	{
		return A.Key > B.Key;
	});
	
	// 选择最长的边
	if (EdgeLengths.Num() > 0)
	{
		OutSuggestedSeams.Add(EdgeLengths[0].Value);
		
		// 选择第二条不共享顶点的边
		for (int32 I = 1; I < EdgeLengths.Num(); I++)
		{
			const FVexKit_Edge& Candidate = EdgeLengths[I].Value;
			const FVexKit_Edge& First = EdgeLengths[0].Value;
			
			// 检查是否共享顶点
			if (Candidate.PtNum0 != First.PtNum0 && Candidate.PtNum0 != First.PtNum1 &&
				Candidate.PtNum1 != First.PtNum0 && Candidate.PtNum1 != First.PtNum1)
			{
				OutSuggestedSeams.Add(Candidate);
				break;
			}
		}
	}
	
	OutLog += FString::Printf(TEXT("[环面seam] 建议 %d 条seam边\n"), OutSuggestedSeams.Num());
}

// ----------------------------------------------------------------------------
// 通用的seam路径查找
// ----------------------------------------------------------------------------

void FVexKit_SeamDetector::FindSeamPath(
	FVexKit_VexContext& VexContext,
	const TArray<FVexKit_Edge>& CandidateEdges,
	int64 StartPoint,
	int64 EndPoint,
	TArray<FVexKit_Edge>& OutPath,
	FString& OutLog)
{
	// 构建邻接关系
	TMap<int64, TArray<int64>> PointNeighbors;
	TMap<TPair<int64, int64>, FVexKit_Edge> NeighborToEdge;
	
	for (const FVexKit_Edge& Edge : CandidateEdges)
	{
		PointNeighbors.FindOrAdd(Edge.PtNum0).Add(Edge.PtNum1);
		PointNeighbors.FindOrAdd(Edge.PtNum1).Add(Edge.PtNum0);
		NeighborToEdge.Add(TPair<int64, int64>(Edge.PtNum0, Edge.PtNum1), Edge);
		NeighborToEdge.Add(TPair<int64, int64>(Edge.PtNum1, Edge.PtNum0), Edge);
	}
	
	// BFS
	TMap<int64, int64> Parent;
	TQueue<int64> Queue;
	TSet<int64> Visited;
	
	Queue.Enqueue(StartPoint);
	Visited.Add(StartPoint);
	Parent.Add(StartPoint, -1);
	
	bool bFound = false;
	while (!Queue.IsEmpty() && !bFound)
	{
		int64 Current;
		Queue.Dequeue(Current);
		
		if (Current == EndPoint)
		{
			bFound = true;
			break;
		}
		
		const TArray<int64>* Neighbors = PointNeighbors.Find(Current);
		if (Neighbors)
		{
			for (int64 Next : *Neighbors)
			{
				if (!Visited.Contains(Next))
				{
					Visited.Add(Next);
					Parent.Add(Next, Current);
					Queue.Enqueue(Next);
				}
			}
		}
	}
	
	if (bFound)
	{
		// 回溯路径
		int64 Current = EndPoint;
		while (Parent.Contains(Current) && Parent[Current] >= 0)
		{
			int64 Prev = Parent[Current];
			FVexKit_Edge* Edge = NeighborToEdge.Find(TPair<int64, int64>(Prev, Current));
			if (Edge)
			{
				OutPath.Add(*Edge);
			}
			Current = Prev;
		}
	}
}


// ============================================================================
// ============================================================================
//
//                    模块二：UV计算与布局
//                    FVexKit_UVComputer
//
// ============================================================================
// ============================================================================

// ----------------------------------------------------------------------------
// 主入口函数：计算UV并布局
// 
// 工作流程：
// 1. 对每个岛执行UV展开算法
// 2. 布局所有岛
// 3. 归一化UV（可选）
// 4. 应用缩放
// 5. 构建Vertex到UV的映射
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::ComputeUVs(
	FVexKit_VexContext& VexContext,
	const FVexKitNodeUVUnwrapParameter& Parameter,
	TArray<FVexKit_UVIsland>& Islands,
	FString& OutLog)
{
	OutLog += TEXT("\n========== [模块二] UV计算与布局 开始 ==========\n");
	
	if (Islands.Num() == 0)
	{
		OutLog += TEXT("[模块二] 没有岛需要处理，退出\n");
		return;
	}
	
	// ========== 步骤1：对每个岛执行UV展开 ==========
	OutLog += TEXT("\n----- 步骤1：UV展开 -----\n");
	
	for (int32 I = 0; I < Islands.Num(); I++)
	{
		FVexKit_UVIsland& Island = Islands[I];
		
		OutLog += FString::Printf(TEXT("[步骤1] 展开岛 %d: %d 个点, %d 个三角形\n"), 
			Island.IslandID, Island.PointIndices.Num(), Island.Triangles.Num());
		
		if (Island.PointIndices.Num() < 3)
		{
			// 点数太少，设置空UV
			for (int64 Pt : Island.PointIndices)
			{
				Island.PointUVs.Add(Pt, FVector2D::ZeroVector);
			}
			continue;
		}
		
		// 根据算法选择展开方法
		switch (Parameter.Algorithm)
		{
		case EVexKit_UVUnwrapAlgorithm::PLANAR:
			UnwrapPlanar(Island, OutLog);
			break;
		case EVexKit_UVUnwrapAlgorithm::EDGE_LENGTH:
			UnwrapEdgeLength(Island, OutLog);
			break;
		case EVexKit_UVUnwrapAlgorithm::LSCM:
			UnwrapLSCM(Island, Parameter, OutLog);
			break;
		case EVexKit_UVUnwrapAlgorithm::ABF:
			UnwrapABF(Island, Parameter, OutLog);
			break;
		case EVexKit_UVUnwrapAlgorithm::ABF_PLUS_PLUS:
			UnwrapABFPlusPlus(Island, Parameter, OutLog);
			break;
		case EVexKit_UVUnwrapAlgorithm::SPECTRAL:
			UnwrapSpectral(Island, Parameter, OutLog);
			break;
		default:
			UnwrapPlanar(Island, OutLog);
			break;
		}
		
		OutLog += FString::Printf(TEXT("[步骤1] 岛 %d 展开完成，UV数量: %d\n"), Island.IslandID, Island.PointUVs.Num());
	}
	
	// ========== 步骤2：布局 ==========
	if (Parameter.bLayoutAfterUnwrap)
	{
		OutLog += TEXT("\n----- 步骤2：布局 -----\n");
		LayoutIslands(Islands, Parameter.LayoutPadding, OutLog);
	}
	
	// ========== 步骤3：归一化 ==========
	if (Parameter.bNormalizeUVs)
	{
		OutLog += TEXT("\n----- 步骤3：归一化 -----\n");
		NormalizeUVs(Islands, OutLog);
	}
	
	// ========== 步骤4：应用缩放 ==========
	if (FMath::Abs(Parameter.Scale - 1.0) > SMALL_NUMBER)
	{
		OutLog += TEXT("\n----- 步骤4：应用缩放 -----\n");
		ApplyScale(Islands, Parameter.Scale, OutLog);
	}
	
	// ========== 步骤5：构建Vertex到UV的映射 ==========
	OutLog += TEXT("\n----- 步骤5：构建Vertex到UV映射 -----\n");
	BuildVertexToUVMapping(VexContext, Islands, OutLog);
	
	OutLog += TEXT("\n========== [模块二] UV计算与布局 完成 ==========\n");
}

// ----------------------------------------------------------------------------
// 展开算法：平面投影
// 
// 使用PCA找到最佳投影平面，然后将3D点投影到2D
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapPlanar(FVexKit_UVIsland& Island, FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法获取位置数组
	TArray<FVector> Positions = Island.GetPositionsArray();
	int32 NumPoints = Positions.Num();
	
	if (NumPoints < 3)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	OutLog += FString::Printf(TEXT("[平面投影] 岛 %d: %d 个点\n"), Island.IslandID, NumPoints);
	
	// 计算质心
	FVector Centroid = VexKit_Math::GetCenterPoint(Positions);
	
	// 使用PCA找到最佳投影平面
	double Cov[3][3] = {{0}};
	for (const FVector& P : Positions)
	{
		FVector D = P - Centroid;
		Cov[0][0] += D.X * D.X;
		Cov[0][1] += D.X * D.Y;
		Cov[0][2] += D.X * D.Z;
		Cov[1][1] += D.Y * D.Y;
		Cov[1][2] += D.Y * D.Z;
		Cov[2][2] += D.Z * D.Z;
	}
	Cov[1][0] = Cov[0][1];
	Cov[2][0] = Cov[0][2];
	Cov[2][1] = Cov[1][2];
	
	// 幂迭代法找最大特征向量
	FVector V1(1, 0, 0);
	for (int32 Iter = 0; Iter < 50; Iter++)
	{
		FVector NewV;
		NewV.X = Cov[0][0] * V1.X + Cov[0][1] * V1.Y + Cov[0][2] * V1.Z;
		NewV.Y = Cov[1][0] * V1.X + Cov[1][1] * V1.Y + Cov[1][2] * V1.Z;
		NewV.Z = Cov[2][0] * V1.X + Cov[2][1] * V1.Y + Cov[2][2] * V1.Z;
		V1 = NewV.GetSafeNormal();
	}
	
	// 找第二大特征向量
	double Lambda1 = Cov[0][0] * V1.X * V1.X + Cov[1][1] * V1.Y * V1.Y + Cov[2][2] * V1.Z * V1.Z +
		2 * (Cov[0][1] * V1.X * V1.Y + Cov[0][2] * V1.X * V1.Z + Cov[1][2] * V1.Y * V1.Z);
	
	double Cov2[3][3];
	for (int32 I = 0; I < 3; I++)
	{
		for (int32 J = 0; J < 3; J++)
		{
			double V1I = (I == 0) ? V1.X : ((I == 1) ? V1.Y : V1.Z);
			double V1J = (J == 0) ? V1.X : ((J == 1) ? V1.Y : V1.Z);
			Cov2[I][J] = Cov[I][J] - Lambda1 * V1I * V1J;
		}
	}
	
	FVector V2(0, 1, 0);
	if (FMath::Abs(FVector::DotProduct(V2, V1)) > 0.9)
	{
		V2 = FVector(0, 0, 1);
	}
	V2 = (V2 - V1 * FVector::DotProduct(V2, V1)).GetSafeNormal();
	
	for (int32 Iter = 0; Iter < 50; Iter++)
	{
		FVector NewV;
		NewV.X = Cov2[0][0] * V2.X + Cov2[0][1] * V2.Y + Cov2[0][2] * V2.Z;
		NewV.Y = Cov2[1][0] * V2.X + Cov2[1][1] * V2.Y + Cov2[1][2] * V2.Z;
		NewV.Z = Cov2[2][0] * V2.X + Cov2[2][1] * V2.Y + Cov2[2][2] * V2.Z;
		NewV = NewV - V1 * FVector::DotProduct(NewV, V1);
		V2 = NewV.GetSafeNormal();
	}
	
	// 投影
	TArray<FVector2D> UVs;
	UVs.SetNum(NumPoints);
	for (int32 I = 0; I < NumPoints; I++)
	{
		FVector LocalPos = Positions[I] - Centroid;
		UVs[I].X = FVector::DotProduct(LocalPos, V1);
		UVs[I].Y = FVector::DotProduct(LocalPos, V2);
	}
	
	// 移动到正坐标
	FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
	for (FVector2D& UV : UVs)
	{
		UV -= Bounds.Min;
	}
	
	Island.SetUVsFromLocalArray(UVs);
}

// ----------------------------------------------------------------------------
// 展开算法：基于边长
// 
// 从第一个三角形开始，逐步展开相邻三角形，保持边长比例
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapEdgeLength(FVexKit_UVIsland& Island, FString& OutLog)
{
	using namespace VexKit_Utils;
	
	int32 NumPoints = Island.PointIndices.Num();
	int32 NumTriangles = Island.Triangles.Num();
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		for (int64 Pt : Island.PointIndices)
		{
			Island.PointUVs.Add(Pt, FVector2D::ZeroVector);
		}
		return;
	}
	
	OutLog += FString::Printf(TEXT("[边长展开] 岛 %d: %d 个点, %d 个三角形\n"), 
		Island.IslandID, NumPoints, NumTriangles);
	
	// 构建点索引到数组索引的映射
	TMap<int64, int32> PointToArrayIdx;
	for (int32 I = 0; I < NumPoints; I++)
	{
		PointToArrayIdx.Add(Island.PointIndices[I], I);
	}
	
	// 收集位置
	TArray<FVector> Positions;
	Positions.SetNum(NumPoints);
	for (int32 I = 0; I < NumPoints; I++)
	{
		FVector* Pos = Island.PointPositions.Find(Island.PointIndices[I]);
		Positions[I] = Pos ? *Pos : FVector::ZeroVector;
	}
	
	TArray<FVector2D> UVs;
	UVs.SetNum(NumPoints);
	
	TArray<bool> Placed;
	Placed.SetNumZeroed(NumPoints);
	TSet<int32> ProcessedTris;
	
	FVector IslandNormal = VexKit_Math::GetPrimNormal(Positions);
	
	// 用于布局多个不连通组的偏移
	double CurrentOffsetX = 0.0;
	int32 ComponentCount = 0;
	
	// 处理所有不连通的三角形组
	while (ProcessedTris.Num() < NumTriangles)
	{
		// 找到第一个未处理的三角形作为新组的起点
		int32 StartTriIdx = -1;
		for (int32 T = 0; T < NumTriangles; T++)
		{
			if (!ProcessedTris.Contains(T))
			{
				StartTriIdx = T;
				break;
			}
		}
		
		if (StartTriIdx == -1) break;
		
		// 记录这个组开始前已放置的点数，用于计算组的边界
		TArray<int32> ComponentPoints;
		
		// 放置起始三角形
		const auto& FirstTri = Island.Triangles[StartTriIdx];
		int32 I0 = PointToArrayIdx.FindRef(FirstTri.Get<0>());
		int32 I1 = PointToArrayIdx.FindRef(FirstTri.Get<1>());
		int32 I2 = PointToArrayIdx.FindRef(FirstTri.Get<2>());
		
		const FVector& P0 = Positions[I0];
		const FVector& P1 = Positions[I1];
		const FVector& P2 = Positions[I2];
		
		double L01 = FVector::Distance(P0, P1);
		double L20 = FVector::Distance(P2, P0);
		double A0 = ComputeAngle(P0, P1, P2);
		
		// 放置在当前偏移位置
		UVs[I0] = FVector2D(CurrentOffsetX, 0);
		UVs[I1] = FVector2D(CurrentOffsetX + L01, 0);
		
		double X2 = L20 * FMath::Cos(A0);
		double Y2 = L20 * FMath::Sin(A0);
		
		FVector E01 = P1 - P0;
		FVector E02 = P2 - P0;
		FVector TriNormal = FVector::CrossProduct(E01, E02);
		if (FVector::DotProduct(TriNormal, IslandNormal) < 0) Y2 = -Y2;
		
		UVs[I2] = FVector2D(CurrentOffsetX + X2, Y2);
		
		Placed[I0] = true;
		Placed[I1] = true;
		Placed[I2] = true;
		ProcessedTris.Add(StartTriIdx);
		ComponentPoints.Add(I0);
		ComponentPoints.Add(I1);
		ComponentPoints.Add(I2);
		
		// BFS展开这个连通组
		TQueue<int32> Queue;
		for (int32 T = 0; T < NumTriangles; T++)
		{
			if (ProcessedTris.Contains(T)) continue;
			
			const auto& Tri = Island.Triangles[T];
			int32 Idx0 = PointToArrayIdx.FindRef(Tri.Get<0>());
			int32 Idx1 = PointToArrayIdx.FindRef(Tri.Get<1>());
			int32 Idx2 = PointToArrayIdx.FindRef(Tri.Get<2>());
			int32 PlacedCount = (Placed[Idx0] ? 1 : 0) + (Placed[Idx1] ? 1 : 0) + (Placed[Idx2] ? 1 : 0);
			if (PlacedCount >= 2)
			{
				Queue.Enqueue(T);
			}
		}
		
		while (!Queue.IsEmpty())
		{
			int32 T;
			Queue.Dequeue(T);
			
			if (ProcessedTris.Contains(T)) continue;
			
			const auto& Tri = Island.Triangles[T];
			int32 Verts[3] = { 
				PointToArrayIdx.FindRef(Tri.Get<0>()), 
				PointToArrayIdx.FindRef(Tri.Get<1>()), 
				PointToArrayIdx.FindRef(Tri.Get<2>()) 
			};
			
			int32 UnplacedV = -1;
			int32 PlacedV0 = -1;
			int32 PlacedV1 = -1;
			
			for (int32 I = 0; I < 3; I++)
			{
				if (!Placed[Verts[I]])
				{
					UnplacedV = Verts[I];
				}
				else if (PlacedV0 == -1)
				{
					PlacedV0 = Verts[I];
				}
				else
				{
					PlacedV1 = Verts[I];
				}
			}
			
			if (UnplacedV != -1 && PlacedV0 != -1 && PlacedV1 != -1)
			{
				double L0U = FVector::Distance(Positions[PlacedV0], Positions[UnplacedV]);
				double L1U = FVector::Distance(Positions[PlacedV1], Positions[UnplacedV]);
				
				FVector2D UV0 = UVs[PlacedV0];
				FVector2D UV1 = UVs[PlacedV1];
				FVector2D Edge = UV1 - UV0;
				double EdgeLen = Edge.Size();
				
				if (EdgeLen > SMALL_NUMBER)
				{
					double D0 = L0U;
					double D1 = L1U;
					
					double X = (D0 * D0 - D1 * D1 + EdgeLen * EdgeLen) / (2.0 * EdgeLen);
					double YSq = D0 * D0 - X * X;
					double Y = YSq > 0 ? FMath::Sqrt(YSq) : 0.0;
					
					FVector E3D_01 = Positions[PlacedV1] - Positions[PlacedV0];
					FVector E3D_0U = Positions[UnplacedV] - Positions[PlacedV0];
					FVector Cross3D = FVector::CrossProduct(E3D_01, E3D_0U);
					if (FVector::DotProduct(Cross3D, IslandNormal) < 0) Y = -Y;
					
					FVector2D Dir = Edge / EdgeLen;
					FVector2D Perp(-Dir.Y, Dir.X);
					UVs[UnplacedV] = UV0 + Dir * X + Perp * Y;
				}
				else
				{
					UVs[UnplacedV] = UV0;
				}
				
				Placed[UnplacedV] = true;
				ComponentPoints.Add(UnplacedV);
			}
			
			ProcessedTris.Add(T);
			
			// 查找更多可以处理的三角形
			for (int32 OtherT = 0; OtherT < NumTriangles; OtherT++)
			{
				if (ProcessedTris.Contains(OtherT)) continue;
				
				const auto& OtherTri = Island.Triangles[OtherT];
				int32 OIdx0 = PointToArrayIdx.FindRef(OtherTri.Get<0>());
				int32 OIdx1 = PointToArrayIdx.FindRef(OtherTri.Get<1>());
				int32 OIdx2 = PointToArrayIdx.FindRef(OtherTri.Get<2>());
				int32 PlacedCount = (Placed[OIdx0] ? 1 : 0) + (Placed[OIdx1] ? 1 : 0) + (Placed[OIdx2] ? 1 : 0);
				if (PlacedCount >= 2)
				{
					Queue.Enqueue(OtherT);
				}
			}
		}
		
		// 计算这个组的边界，更新下一个组的偏移
		double MaxX = -DBL_MAX;
		for (int32 PtIdx : ComponentPoints)
		{
			MaxX = FMath::Max(MaxX, UVs[PtIdx].X);
		}
		
		// 添加间距
		CurrentOffsetX = MaxX + 10.0;  // 10单位间距
		ComponentCount++;
	}
	
	if (ComponentCount > 1)
	{
		OutLog += FString::Printf(TEXT("[边长展开] 岛 %d 包含 %d 个不连通的组\n"), Island.IslandID, ComponentCount);
	}
	
	// 移动到正坐标
	FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
	for (FVector2D& UV : UVs)
	{
		UV -= Bounds.Min;
	}
	
	// 存储到PointUVs
	for (int32 I = 0; I < NumPoints; I++)
	{
		Island.PointUVs.Add(Island.PointIndices[I], UVs[I]);
	}
}

// ----------------------------------------------------------------------------
// 展开算法：LSCM（最小二乘共形映射）
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapLSCM(
	FVexKit_UVIsland& Island, 
	const FVexKitNodeUVUnwrapParameter& Parameter, 
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法转换为局部索引系统
	TMap<int64, int32> GlobalToLocal = Island.BuildGlobalToLocalMap();
	TArray<FVector> Positions = Island.GetPositionsArray();
	TArray<FIntVector> Triangles = Island.GetTrianglesLocal(GlobalToLocal);
	TArray<int32> BoundaryPointsLocal = Island.GetBoundaryPointsLocal(GlobalToLocal);
	
	int32 NumPoints = Positions.Num();
	int32 NumTriangles = Triangles.Num();
	
	OutLog += FString::Printf(TEXT("[LSCM] 岛 %d: %d 个点, %d 个三角形\n"), 
		Island.IslandID, NumPoints, NumTriangles);
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	FVector IslandNormal = VexKit_Math::GetPrimNormal(Positions);
	
	// 选择固定点
	TArray<int32> PinnedIndices;
	if (Parameter.bPinBoundary && BoundaryPointsLocal.Num() >= 2)
	{
		double MaxDist = 0;
		int32 Best0 = 0, Best1 = 1;
		
		for (int32 I = 0; I < BoundaryPointsLocal.Num(); I++)
		{
			int32 Idx0 = BoundaryPointsLocal[I];
			if (Idx0 < 0 || Idx0 >= NumPoints) continue;
			
			for (int32 J = I + 1; J < BoundaryPointsLocal.Num(); J++)
			{
				int32 Idx1 = BoundaryPointsLocal[J];
				if (Idx1 < 0 || Idx1 >= NumPoints) continue;
				
				double Dist = FVector::Distance(Positions[Idx0], Positions[Idx1]);
				if (Dist > MaxDist)
				{
					MaxDist = Dist;
					Best0 = Idx0;
					Best1 = Idx1;
				}
			}
		}
		
		PinnedIndices.Add(Best0);
		PinnedIndices.Add(Best1);
	}
	else
	{
		PinnedIndices.Add(0);
		if (NumPoints > 1) PinnedIndices.Add(1);
	}
	
	// 初始化UV
	TArray<FVector2D> UVs;
	UVs.SetNumZeroed(NumPoints);
	
	// 设置固定点的UV
	if (PinnedIndices.Num() >= 2)
	{
		double Dist = FVector::Distance(Positions[PinnedIndices[0]], Positions[PinnedIndices[1]]);
		UVs[PinnedIndices[0]] = FVector2D(0, 0);
		UVs[PinnedIndices[1]] = FVector2D(Dist, 0);
	}
	
	// 构建自由变量索引映射
	TSet<int32> PinnedSet(PinnedIndices);
	TArray<int32> FreeToOrig;
	TMap<int32, int32> OrigToFree;
	
	for (int32 I = 0; I < NumPoints; I++)
	{
		if (!PinnedSet.Contains(I))
		{
			OrigToFree.Add(I, FreeToOrig.Num());
			FreeToOrig.Add(I);
		}
	}
	
	int32 NumFree = FreeToOrig.Num();
	
	if (NumFree == 0)
	{
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	// 构建线性系统
	int32 NumEquations = NumTriangles * 2;
	
	FVexKit_SparseMatrix A(NumEquations, NumFree * 2);
	TArray<double> b;
	b.SetNumZeroed(NumEquations);
	
	int32 EqIdx = 0;
	for (int32 TriIdx = 0; TriIdx < NumTriangles; TriIdx++)
	{
		const FIntVector& Tri = Triangles[TriIdx];
		int32 I0 = Tri.X;
		int32 I1 = Tri.Y;
		int32 I2 = Tri.Z;
		
		const FVector& P0 = Positions[I0];
		const FVector& P1 = Positions[I1];
		const FVector& P2 = Positions[I2];
		
		FVector E01 = P1 - P0;
		FVector E02 = P2 - P0;
		FVector TriNormal = FVector::CrossProduct(E01, E02).GetSafeNormal();
		
		double DotWithIsland = FVector::DotProduct(TriNormal, IslandNormal);
		
		FVector LocalX = E01.GetSafeNormal();
		FVector LocalY = FVector::CrossProduct(TriNormal, LocalX).GetSafeNormal();
		
		if (DotWithIsland < 0)
		{
			LocalY = -LocalY;
		}
		
		double X1 = E01.Size();
		double X2 = FVector::DotProduct(E02, LocalX);
		double Y2 = FVector::DotProduct(E02, LocalY);
		
		if (FMath::Abs(X1) < SMALL_NUMBER)
		{
			EqIdx += 2;
			continue;
		}
		
		double WReal = X2 / X1;
		double WImag = Y2 / X1;
		
		double CoeffsU_Real[3] = { WReal - 1.0, -WReal, 1.0 };
		double CoeffsV_Real[3] = { -WImag, WImag, 0.0 };
		
		double CoeffsU_Imag[3] = { WImag, -WImag, 0.0 };
		double CoeffsV_Imag[3] = { WReal - 1.0, -WReal, 1.0 };
		
		int32 Indices[3] = { I0, I1, I2 };
		for (int32 J = 0; J < 3; J++)
		{
			int32 Idx = Indices[J];
			int32* FreeIdx = OrigToFree.Find(Idx);
			if (FreeIdx)
			{
				A.AddEntry(EqIdx, *FreeIdx, CoeffsU_Real[J]);
				A.AddEntry(EqIdx, NumFree + *FreeIdx, CoeffsV_Real[J]);
			}
			else
			{
				b[EqIdx] -= CoeffsU_Real[J] * UVs[Idx].X;
				b[EqIdx] -= CoeffsV_Real[J] * UVs[Idx].Y;
			}
		}
		EqIdx++;
		
		for (int32 J = 0; J < 3; J++)
		{
			int32 Idx = Indices[J];
			int32* FreeIdx = OrigToFree.Find(Idx);
			if (FreeIdx)
			{
				A.AddEntry(EqIdx, *FreeIdx, CoeffsU_Imag[J]);
				A.AddEntry(EqIdx, NumFree + *FreeIdx, CoeffsV_Imag[J]);
			}
			else
			{
				b[EqIdx] -= CoeffsU_Imag[J] * UVs[Idx].X;
				b[EqIdx] -= CoeffsV_Imag[J] * UVs[Idx].Y;
			}
		}
		EqIdx++;
	}
	
	// 构建正规方程 A^T A x = A^T b
	FVexKit_SparseMatrix AtA(NumFree * 2, NumFree * 2);
	TArray<double> Atb;
	Atb.SetNumZeroed(NumFree * 2);
	
	TMap<int32, TArray<FVexKit_SparseMatrixEntry>> ColEntries;
	for (const FVexKit_SparseMatrixEntry& E : A.Entries)
	{
		ColEntries.FindOrAdd(E.Col).Add(E);
	}
	
	for (int32 I = 0; I < NumFree * 2; I++)
	{
		TArray<FVexKit_SparseMatrixEntry>* ColI = ColEntries.Find(I);
		if (!ColI) continue;
		
		for (int32 J = I; J < NumFree * 2; J++)
		{
			TArray<FVexKit_SparseMatrixEntry>* ColJ = ColEntries.Find(J);
			if (!ColJ) continue;
			
			double Sum = 0;
			for (const FVexKit_SparseMatrixEntry& EI : *ColI)
			{
				for (const FVexKit_SparseMatrixEntry& EJ : *ColJ)
				{
					if (EI.Row == EJ.Row)
					{
						Sum += EI.Value * EJ.Value;
					}
				}
			}
			
			if (FMath::Abs(Sum) > SMALL_NUMBER)
			{
				AtA.AddEntry(I, J, Sum);
				if (I != J)
				{
					AtA.AddEntry(J, I, Sum);
				}
			}
		}
	}
	
	for (int32 I = 0; I < NumFree * 2; I++)
	{
		TArray<FVexKit_SparseMatrixEntry>* ColI = ColEntries.Find(I);
		if (!ColI) continue;
		
		for (const FVexKit_SparseMatrixEntry& E : *ColI)
		{
			Atb[I] += E.Value * b[E.Row];
		}
	}
	
	// 求解
	TArray<double> x;
	if (!SolveSparseSystem(AtA, Atb, x, Parameter.Iterations, 1e-6))
	{
		OutLog += FString::Printf(TEXT("[LSCM] 岛 %d 求解失败，回退到平面投影\n"), Island.IslandID);
		UnwrapPlanar(Island, OutLog);
		return;
	}
	
	// 提取UV
	for (int32 I = 0; I < NumFree; I++)
	{
		int32 OrigIdx = FreeToOrig[I];
		UVs[OrigIdx].X = x[I];
		UVs[OrigIdx].Y = x[NumFree + I];
	}
	
	// 移动到正坐标
	FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
	for (FVector2D& UV : UVs)
	{
		UV -= Bounds.Min;
	}
	
	Island.SetUVsFromLocalArray(UVs);
}

// ----------------------------------------------------------------------------
// 展开算法：ABF
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapABF(
	FVexKit_UVIsland& Island, 
	const FVexKitNodeUVUnwrapParameter& Parameter, 
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法转换为局部索引系统
	TMap<int64, int32> GlobalToLocal = Island.BuildGlobalToLocalMap();
	TArray<FVector> Positions = Island.GetPositionsArray();
	TArray<FIntVector> Triangles = Island.GetTrianglesLocal(GlobalToLocal);
	TArray<int32> BoundaryPointsLocal = Island.GetBoundaryPointsLocal(GlobalToLocal);
	
	int32 NumPoints = Positions.Num();
	int32 NumTriangles = Triangles.Num();
	
	OutLog += FString::Printf(TEXT("[ABF] 岛 %d: %d 个点, %d 个三角形\n"), 
		Island.IslandID, NumPoints, NumTriangles);
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	int32 NumAngles = NumTriangles * 3;
	
	// 计算3D角度
	TArray<double> Beta;
	Beta.SetNum(NumAngles);
	
	for (int32 T = 0; T < NumTriangles; T++)
	{
		const FIntVector& Tri = Triangles[T];
		const FVector& P0 = Positions[Tri.X];
		const FVector& P1 = Positions[Tri.Y];
		const FVector& P2 = Positions[Tri.Z];
		
		Beta[T * 3 + 0] = ComputeAngle(P0, P1, P2);
		Beta[T * 3 + 1] = ComputeAngle(P1, P2, P0);
		Beta[T * 3 + 2] = ComputeAngle(P2, P0, P1);
		
		for (int32 I = 0; I < 3; I++)
		{
			Beta[T * 3 + I] = FMath::Clamp(Beta[T * 3 + I], 0.01, PI - 0.02);
		}
	}
	
	TArray<double> Alpha = Beta;
	
	// 构建顶点到角度的映射
	TArray<TArray<int32>> VertexAngles;
	VertexAngles.SetNum(NumPoints);
	
	for (int32 T = 0; T < NumTriangles; T++)
	{
		const FIntVector& Tri = Triangles[T];
		VertexAngles[Tri.X].Add(T * 3 + 0);
		VertexAngles[Tri.Y].Add(T * 3 + 1);
		VertexAngles[Tri.Z].Add(T * 3 + 2);
	}
	
	TSet<int32> BoundaryPointSet(BoundaryPointsLocal);
	
	// 迭代优化
	for (int32 Iter = 0; Iter < Parameter.Iterations; Iter++)
	{
		// 三角形约束
		for (int32 T = 0; T < NumTriangles; T++)
		{
			double Sum = Alpha[T * 3 + 0] + Alpha[T * 3 + 1] + Alpha[T * 3 + 2];
			double Error = Sum - PI;
			
			double TotalWeight = 1.0/Beta[T*3+0] + 1.0/Beta[T*3+1] + 1.0/Beta[T*3+2];
			for (int32 I = 0; I < 3; I++)
			{
				double Weight = 1.0 / Beta[T * 3 + I];
				Alpha[T * 3 + I] -= Error * Weight / TotalWeight;
			}
		}
		
		// 顶点约束
		for (int32 V = 0; V < NumPoints; V++)
		{
			if (VertexAngles[V].Num() == 0) continue;
			if (BoundaryPointSet.Contains(V)) continue;
			
			double Sum = 0;
			double TotalWeight = 0;
			for (int32 AngleIdx : VertexAngles[V])
			{
				Sum += Alpha[AngleIdx];
				TotalWeight += 1.0 / Beta[AngleIdx];
			}
			
			double Error = Sum - 2.0 * PI;
			
			for (int32 AngleIdx : VertexAngles[V])
			{
				double Weight = 1.0 / Beta[AngleIdx];
				Alpha[AngleIdx] -= Error * Weight / TotalWeight;
			}
		}
		
		// 限制角度范围
		for (int32 I = 0; I < NumAngles; I++)
		{
			Alpha[I] = FMath::Clamp(Alpha[I], 0.01, PI - 0.02);
		}
	}
	
	// 从角度重建UV
	ReconstructUVFromAngles(Island, Alpha, OutLog);
}

// ----------------------------------------------------------------------------
// 展开算法：ABF++
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapABFPlusPlus(
	FVexKit_UVIsland& Island, 
	const FVexKitNodeUVUnwrapParameter& Parameter, 
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法转换为局部索引系统
	TMap<int64, int32> GlobalToLocal = Island.BuildGlobalToLocalMap();
	TArray<FVector> Positions = Island.GetPositionsArray();
	TArray<FIntVector> Triangles = Island.GetTrianglesLocal(GlobalToLocal);
	TArray<int32> BoundaryPointsLocal = Island.GetBoundaryPointsLocal(GlobalToLocal);
	
	int32 NumPoints = Positions.Num();
	int32 NumTriangles = Triangles.Num();
	
	OutLog += FString::Printf(TEXT("[ABF++] 岛 %d: %d 个点, %d 个三角形\n"), 
		Island.IslandID, NumPoints, NumTriangles);
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	int32 NumAngles = NumTriangles * 3;
	
	TArray<double> Beta;
	Beta.SetNum(NumAngles);
	
	for (int32 T = 0; T < NumTriangles; T++)
	{
		const FIntVector& Tri = Triangles[T];
		const FVector& P0 = Positions[Tri.X];
		const FVector& P1 = Positions[Tri.Y];
		const FVector& P2 = Positions[Tri.Z];
		
		Beta[T * 3 + 0] = ComputeAngle(P0, P1, P2);
		Beta[T * 3 + 1] = ComputeAngle(P1, P2, P0);
		Beta[T * 3 + 2] = ComputeAngle(P2, P0, P1);
		
		for (int32 I = 0; I < 3; I++)
		{
			Beta[T * 3 + I] = FMath::Clamp(Beta[T * 3 + I], 0.01, PI - 0.02);
		}
	}
	
	TArray<double> Alpha = Beta;
	
	TArray<TArray<int32>> VertexAngles;
	VertexAngles.SetNum(NumPoints);
	
	for (int32 T = 0; T < NumTriangles; T++)
	{
		const FIntVector& Tri = Triangles[T];
		VertexAngles[Tri.X].Add(T * 3 + 0);
		VertexAngles[Tri.Y].Add(T * 3 + 1);
		VertexAngles[Tri.Z].Add(T * 3 + 2);
	}
	
	TSet<int32> BoundaryPointSet(BoundaryPointsLocal);
	
	for (int32 Iter = 0; Iter < Parameter.Iterations; Iter++)
	{
		// 三角形约束
		for (int32 T = 0; T < NumTriangles; T++)
		{
			double Sum = Alpha[T * 3 + 0] + Alpha[T * 3 + 1] + Alpha[T * 3 + 2];
			double Error = Sum - PI;
			
			double TotalWeight = 1.0/Beta[T*3+0] + 1.0/Beta[T*3+1] + 1.0/Beta[T*3+2];
			for (int32 I = 0; I < 3; I++)
			{
				double Weight = 1.0 / Beta[T * 3 + I];
				Alpha[T * 3 + I] -= Error * Weight / TotalWeight;
			}
		}
		
		// 顶点约束
		for (int32 V = 0; V < NumPoints; V++)
		{
			if (VertexAngles[V].Num() == 0) continue;
			if (BoundaryPointSet.Contains(V)) continue;
			
			double Sum = 0;
			double TotalWeight = 0;
			for (int32 AngleIdx : VertexAngles[V])
			{
				Sum += Alpha[AngleIdx];
				TotalWeight += 1.0 / Beta[AngleIdx];
			}
			
			double Error = Sum - 2.0 * PI;
			
			for (int32 AngleIdx : VertexAngles[V])
			{
				double Weight = 1.0 / Beta[AngleIdx];
				Alpha[AngleIdx] -= Error * Weight / TotalWeight;
			}
		}
		
		// ABF++特有：轮约束
		for (int32 V = 0; V < NumPoints; V++)
		{
			if (VertexAngles[V].Num() < 2) continue;
			if (BoundaryPointSet.Contains(V)) continue;
			
			double LogProduct = 0;
			for (int32 AngleIdx : VertexAngles[V])
			{
				LogProduct += FMath::Loge(FMath::Max(FMath::Sin(Alpha[AngleIdx]), SMALL_NUMBER));
			}
			
			double TargetLogProduct = 0;
			for (int32 AngleIdx : VertexAngles[V])
			{
				TargetLogProduct += FMath::Loge(FMath::Max(FMath::Sin(Beta[AngleIdx]), SMALL_NUMBER));
			}
			
			double Adjustment = (LogProduct - TargetLogProduct) / VertexAngles[V].Num();
			for (int32 AngleIdx : VertexAngles[V])
			{
				double Cot = FMath::Cos(Alpha[AngleIdx]) / FMath::Max(FMath::Sin(Alpha[AngleIdx]), SMALL_NUMBER);
				Alpha[AngleIdx] -= Adjustment / FMath::Max(FMath::Abs(Cot), 0.1) * 0.1;
			}
		}
		
		// 限制角度范围
		for (int32 I = 0; I < NumAngles; I++)
		{
			Alpha[I] = FMath::Clamp(Alpha[I], 0.01, PI - 0.02);
		}
	}
	
	ReconstructUVFromAngles(Island, Alpha, OutLog);
}

// ----------------------------------------------------------------------------
// 展开算法：Spectral
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::UnwrapSpectral(
	FVexKit_UVIsland& Island, 
	const FVexKitNodeUVUnwrapParameter& Parameter, 
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法转换为局部索引系统
	TMap<int64, int32> GlobalToLocal = Island.BuildGlobalToLocalMap();
	TArray<FVector> Positions = Island.GetPositionsArray();
	TArray<FIntVector> Triangles = Island.GetTrianglesLocal(GlobalToLocal);
	TArray<int32> BoundaryPointsLocal = Island.GetBoundaryPointsLocal(GlobalToLocal);
	
	int32 NumPoints = Positions.Num();
	int32 NumTriangles = Triangles.Num();
	
	OutLog += FString::Printf(TEXT("[Spectral] 岛 %d: %d 个点, %d 个三角形\n"), 
		Island.IslandID, NumPoints, NumTriangles);
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	// 如果边界点不足，回退到LSCM
	if (BoundaryPointsLocal.Num() < 3)
	{
		OutLog += FString::Printf(TEXT("[Spectral] 岛 %d 边界点不足，回退到LSCM\n"), Island.IslandID);
		UnwrapLSCM(Island, Parameter, OutLog);
		return;
	}
	
	TArray<FVector2D> UVs;
	UVs.SetNumZeroed(NumPoints);
	
	// 构建余切拉普拉斯矩阵
	TArray<TMap<int32, double>> LaplacianRows;
	LaplacianRows.SetNum(NumPoints);
	
	for (int32 I = 0; I < NumPoints; I++)
	{
		LaplacianRows[I].Add(I, 0.0);
	}
	
	for (const FIntVector& Tri : Triangles)
	{
		int32 Indices[3] = { Tri.X, Tri.Y, Tri.Z };
		
		bool bValidTri = true;
		for (int32 I = 0; I < 3; I++)
		{
			if (Indices[I] < 0 || Indices[I] >= NumPoints)
			{
				bValidTri = false;
				break;
			}
		}
		if (!bValidTri) continue;
		
		for (int32 I = 0; I < 3; I++)
		{
			int32 I0 = Indices[I];
			int32 I1 = Indices[(I + 1) % 3];
			int32 I2 = Indices[(I + 2) % 3];
			
			double CotWeight = ComputeCotangentWeight(
				Positions[I0], 
				Positions[I1], 
				Positions[I2]);
			
			LaplacianRows[I0].FindOrAdd(I1) -= CotWeight * 0.5;
			LaplacianRows[I1].FindOrAdd(I0) -= CotWeight * 0.5;
			LaplacianRows[I0].FindOrAdd(I0) += CotWeight * 0.5;
			LaplacianRows[I1].FindOrAdd(I1) += CotWeight * 0.5;
		}
	}
	
	// Tutte嵌入：将边界点映射到单位圆
	TSet<int32> BoundaryPointSet(BoundaryPointsLocal);
	
	int32 NumBoundary = BoundaryPointsLocal.Num();
	for (int32 I = 0; I < NumBoundary; I++)
	{
		double Angle = 2.0 * PI * I / NumBoundary;
		int32 Idx = BoundaryPointsLocal[I];
		UVs[Idx].X = FMath::Cos(Angle);
		UVs[Idx].Y = FMath::Sin(Angle);
	}
	
	// 构建内部点的索引映射
	TArray<int32> InternalToOrig;
	TMap<int32, int32> OrigToInternal;
	
	for (int32 I = 0; I < NumPoints; I++)
	{
		if (!BoundaryPointSet.Contains(I))
		{
			OrigToInternal.Add(I, InternalToOrig.Num());
			InternalToOrig.Add(I);
		}
	}
	
	int32 NumInternal = InternalToOrig.Num();
	
	if (NumInternal == 0)
	{
		FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
		for (FVector2D& UV : UVs)
		{
			UV -= Bounds.Min;
		}
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	// 使用Eigen求解
	typedef Eigen::SparseMatrix<double> SpMat;
	typedef Eigen::Triplet<double> Triplet;
	
	TArray<Triplet> EigenTriplets;
	Eigen::VectorXd bU(NumInternal), bV(NumInternal);
	bU.setZero();
	bV.setZero();
	
	for (int32 I = 0; I < NumInternal; I++)
	{
		int32 OrigI = InternalToOrig[I];
		const TMap<int32, double>& Row = LaplacianRows[OrigI];
		
		for (const auto& Entry : Row)
		{
			int32 OrigJ = Entry.Key;
			double Value = Entry.Value;
			
			if (BoundaryPointSet.Contains(OrigJ))
			{
				bU(I) -= Value * UVs[OrigJ].X;
				bV(I) -= Value * UVs[OrigJ].Y;
			}
			else
			{
				int32* InternalJ = OrigToInternal.Find(OrigJ);
				if (InternalJ)
				{
					EigenTriplets.Add(Triplet(I, *InternalJ, Value));
				}
			}
		}
	}
	
	SpMat A(NumInternal, NumInternal);
	A.setFromTriplets(EigenTriplets.GetData(), EigenTriplets.GetData() + EigenTriplets.Num());
	
	Eigen::SimplicialLDLT<SpMat> Solver;
	Solver.compute(A);
	
	Eigen::VectorXd xU, xV;
	
	if (Solver.info() == Eigen::Success)
	{
		xU = Solver.solve(bU);
		xV = Solver.solve(bV);
	}
	else
	{
		Eigen::ConjugateGradient<SpMat, Eigen::Lower|Eigen::Upper> CG;
		CG.setMaxIterations(Parameter.Iterations);
		CG.setTolerance(1e-6);
		CG.compute(A);
		
		xU = CG.solve(bU);
		xV = CG.solve(bV);
	}
	
	for (int32 I = 0; I < NumInternal; I++)
	{
		int32 OrigI = InternalToOrig[I];
		UVs[OrigI].X = xU(I);
		UVs[OrigI].Y = xV(I);
	}
	
	FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
	for (FVector2D& UV : UVs)
	{
		UV -= Bounds.Min;
	}
	
	Island.SetUVsFromLocalArray(UVs);
}

// ----------------------------------------------------------------------------
// 从角度重建UV
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::ReconstructUVFromAngles(
	FVexKit_UVIsland& Island, 
	const TArray<double>& Angles, 
	FString& OutLog)
{
	using namespace VexKit_Utils;
	
	// 使用辅助方法转换为局部索引系统
	TMap<int64, int32> GlobalToLocal = Island.BuildGlobalToLocalMap();
	TArray<FVector> Positions = Island.GetPositionsArray();
	TArray<FIntVector> Triangles = Island.GetTrianglesLocal(GlobalToLocal);
	
	int32 NumPoints = Positions.Num();
	int32 NumTriangles = Triangles.Num();
	
	if (NumPoints < 3 || NumTriangles == 0)
	{
		TArray<FVector2D> UVs;
		UVs.SetNumZeroed(NumPoints);
		Island.SetUVsFromLocalArray(UVs);
		return;
	}
	
	TArray<FVector2D> UVs;
	UVs.SetNumZeroed(NumPoints);
	
	TArray<bool> Placed;
	Placed.SetNumZeroed(NumPoints);
	TSet<int32> ProcessedTris;
	
	FVector IslandNormal = VexKit_Math::GetPrimNormal(Positions);
	
	// 放置第一个三角形
	const FIntVector& FirstTri = Triangles[0];
	int32 I0 = FirstTri.X;
	int32 I1 = FirstTri.Y;
	int32 I2 = FirstTri.Z;
	
	double A0 = Angles[0];
	double A1 = Angles[1];
	double A2 = Angles[2];
	
	double L01 = FVector::Distance(Positions[I0], Positions[I1]);
	
	UVs[I0] = FVector2D(0, 0);
	UVs[I1] = FVector2D(L01, 0);
	
	double L20 = L01 * FMath::Sin(A1) / FMath::Max(FMath::Sin(A2), SMALL_NUMBER);
	double X2 = L20 * FMath::Cos(A0);
	double Y2 = FMath::Abs(L20 * FMath::Sin(A0));
	
	UVs[I2] = FVector2D(X2, Y2);
	
	Placed[I0] = true;
	Placed[I1] = true;
	Placed[I2] = true;
	ProcessedTris.Add(0);
	
	// BFS展开
	TQueue<int32> Queue;
	for (int32 T = 1; T < NumTriangles; T++)
	{
		const FIntVector& Tri = Triangles[T];
		int32 PlacedCount = (Placed[Tri.X] ? 1 : 0) + (Placed[Tri.Y] ? 1 : 0) + (Placed[Tri.Z] ? 1 : 0);
		if (PlacedCount >= 2)
		{
			Queue.Enqueue(T);
		}
	}
	
	while (!Queue.IsEmpty())
	{
		int32 T;
		Queue.Dequeue(T);
		
		if (ProcessedTris.Contains(T)) continue;
		
		const FIntVector& Tri = Triangles[T];
		int32 Verts[3] = { Tri.X, Tri.Y, Tri.Z };
		
		int32 UnplacedV = -1;
		int32 UnplacedLocalIdx = -1;
		int32 PlacedV0 = -1, PlacedV0Idx = -1;
		int32 PlacedV1 = -1, PlacedV1Idx = -1;
		
		for (int32 I = 0; I < 3; I++)
		{
			if (!Placed[Verts[I]])
			{
				UnplacedV = Verts[I];
				UnplacedLocalIdx = I;
			}
			else if (PlacedV0 == -1)
			{
				PlacedV0 = Verts[I];
				PlacedV0Idx = I;
			}
			else
			{
				PlacedV1 = Verts[I];
				PlacedV1Idx = I;
			}
		}
		
		if (UnplacedV != -1 && PlacedV0 != -1 && PlacedV1 != -1)
		{
			double TriAngles[3] = { Angles[T * 3 + 0], Angles[T * 3 + 1], Angles[T * 3 + 2] };
			
			double L_Placed = FVector::Distance(Positions[PlacedV0], Positions[PlacedV1]);
			double AngleOppositeToPlacedEdge = TriAngles[UnplacedLocalIdx];
			
			double AngleAtPlacedV1 = TriAngles[PlacedV1Idx];
			double L_V0_to_Unplaced = L_Placed * FMath::Sin(AngleAtPlacedV1) / FMath::Max(FMath::Sin(AngleOppositeToPlacedEdge), SMALL_NUMBER);
			
			FVector2D UV0 = UVs[PlacedV0];
			FVector2D UV1 = UVs[PlacedV1];
			FVector2D Edge = UV1 - UV0;
			double EdgeLen = Edge.Size();
			
			if (EdgeLen > SMALL_NUMBER)
			{
				double AngleAtPlacedV0 = TriAngles[PlacedV0Idx];
				double L_V1_to_Unplaced = L_Placed * FMath::Sin(AngleAtPlacedV0) / FMath::Max(FMath::Sin(AngleOppositeToPlacedEdge), SMALL_NUMBER);
				
				double D0 = L_V0_to_Unplaced;
				double D1 = L_V1_to_Unplaced;
				
				double X = (D0 * D0 - D1 * D1 + EdgeLen * EdgeLen) / (2.0 * EdgeLen);
				double YSq = D0 * D0 - X * X;
				double Y = YSq > 0 ? FMath::Sqrt(YSq) : 0.0;
				
				FVector P0_3D = Positions[PlacedV0];
				FVector P1_3D = Positions[PlacedV1];
				FVector PNew_3D = Positions[UnplacedV];
				
				FVector Cross = FVector::CrossProduct(P1_3D - P0_3D, PNew_3D - P0_3D);
				if (FVector::DotProduct(Cross, IslandNormal) < 0)
				{
					Y = -Y;
				}
				
				FVector2D Dir = Edge / EdgeLen;
				FVector2D Perp(-Dir.Y, Dir.X);
				UVs[UnplacedV] = UV0 + Dir * X + Perp * Y;
			}
			else
			{
				UVs[UnplacedV] = UV0;
			}
			
			Placed[UnplacedV] = true;
		}
		
		ProcessedTris.Add(T);
		
		for (int32 OtherT = 0; OtherT < NumTriangles; OtherT++)
		{
			if (ProcessedTris.Contains(OtherT)) continue;
			
			const FIntVector& OtherTri = Triangles[OtherT];
			int32 PlacedCount = (Placed[OtherTri.X] ? 1 : 0) + (Placed[OtherTri.Y] ? 1 : 0) + (Placed[OtherTri.Z] ? 1 : 0);
			if (PlacedCount >= 2)
			{
				Queue.Enqueue(OtherT);
			}
		}
	}
	
	// 处理未放置的点
	for (int32 I = 0; I < NumPoints; I++)
	{
		if (!Placed[I])
		{
			UVs[I] = FVector2D::ZeroVector;
		}
	}
	
	// 移动到正坐标
	FBox2D Bounds = VexKit_Math::GetBounds2D(UVs);
	for (FVector2D& UV : UVs)
	{
		UV -= Bounds.Min;
	}
	
	Island.SetUVsFromLocalArray(UVs);
}

// ----------------------------------------------------------------------------
// 布局所有岛
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::LayoutIslands(TArray<FVexKit_UVIsland>& Islands, double Padding, FString& OutLog)
{
	using namespace VexKit_Utils;
	
	if (Islands.Num() == 0) return;
	
	// 首先将每个岛的UV移动到原点
	for (FVexKit_UVIsland& Island : Islands)
	{
		if (Island.PointUVs.Num() == 0) continue;
		
		// 收集所有UV值
		TArray<FVector2D> UVValues;
		for (const auto& Pair : Island.PointUVs)
		{
			UVValues.Add(Pair.Value);
		}
		
		FBox2D Bounds = VexKit_Math::GetBounds2D(UVValues);
		for (auto& Pair : Island.PointUVs)
		{
			Pair.Value -= Bounds.Min;
		}
	}
	
	// 计算每个岛的边界
	struct FIslandBounds
	{
		int32 Index;
		double Width;
		double Height;
		double Area;
	};
	
	TArray<FIslandBounds> AllBounds;
	double TotalArea = 0;
	
	for (int32 I = 0; I < Islands.Num(); I++)
	{
		if (Islands[I].PointUVs.Num() == 0) continue;
		
		TArray<FVector2D> UVValues;
		for (const auto& Pair : Islands[I].PointUVs)
		{
			UVValues.Add(Pair.Value);
		}
		
		FBox2D Bounds = VexKit_Math::GetBounds2D(UVValues);
		
		FIslandBounds B;
		B.Index = I;
		B.Width = Bounds.Max.X - Bounds.Min.X + Padding;
		B.Height = Bounds.Max.Y - Bounds.Min.Y + Padding;
		B.Area = B.Width * B.Height;
		TotalArea += B.Area;
		AllBounds.Add(B);
	}
	
	if (AllBounds.Num() == 0) return;
	
	// 按高度降序排序
	AllBounds.Sort([](const FIslandBounds& A, const FIslandBounds& B)
	{
		return A.Height > B.Height;
	});
	
	double TargetWidth = FMath::Sqrt(TotalArea) * 1.2;
	
	// 行打包算法
	double CurrentX = 0;
	double CurrentY = 0;
	double RowHeight = 0;
	
	for (const FIslandBounds& B : AllBounds)
	{
		if (CurrentX + B.Width > TargetWidth && CurrentX > 0)
		{
			CurrentX = 0;
			CurrentY += RowHeight + Padding;
			RowHeight = 0;
		}
		
		FVector2D Offset(CurrentX, CurrentY);
		for (auto& Pair : Islands[B.Index].PointUVs)
		{
			Pair.Value += Offset;
		}
		
		CurrentX += B.Width + Padding;
		RowHeight = FMath::Max(RowHeight, B.Height);
	}
	
	OutLog += FString::Printf(TEXT("[布局] 完成 %d 个岛的布局\n"), AllBounds.Num());
}

// ----------------------------------------------------------------------------
// 归一化UV
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::NormalizeUVs(TArray<FVexKit_UVIsland>& Islands, FString& OutLog)
{
	using namespace VexKit_Utils;
	
	if (Islands.Num() == 0) return;
	
	TArray<FVector2D> AllUVs;
	for (const FVexKit_UVIsland& Island : Islands)
	{
		for (const auto& Pair : Island.PointUVs)
		{
			AllUVs.Add(Pair.Value);
		}
	}
	
	if (AllUVs.Num() == 0) return;
	
	FBox2D GlobalBounds = VexKit_Math::GetBounds2D(AllUVs);
	FVector2D Range = GlobalBounds.Max - GlobalBounds.Min;
	double MaxRange = FMath::Max(Range.X, Range.Y);
	
	if (MaxRange < SMALL_NUMBER) return;
	
	for (FVexKit_UVIsland& Island : Islands)
	{
		for (auto& Pair : Island.PointUVs)
		{
			Pair.Value = (Pair.Value - GlobalBounds.Min) / MaxRange;
		}
	}
	
	OutLog += FString::Printf(TEXT("[归一化] UV范围: [0,0] - [%.4f, %.4f]\n"), Range.X / MaxRange, Range.Y / MaxRange);
}

// ----------------------------------------------------------------------------
// 应用缩放
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::ApplyScale(TArray<FVexKit_UVIsland>& Islands, double Scale, FString& OutLog)
{
	for (FVexKit_UVIsland& Island : Islands)
	{
		for (auto& Pair : Island.PointUVs)
		{
			Pair.Value *= Scale;
		}
	}
	
	OutLog += FString::Printf(TEXT("[缩放] 应用缩放因子: %.4f\n"), Scale);
}

// ----------------------------------------------------------------------------
// 构建Vertex到UV的映射
// ----------------------------------------------------------------------------

void FVexKit_UVComputer::BuildVertexToUVMapping(
	FVexKit_VexContext& VexContext,
	TArray<FVexKit_UVIsland>& Islands,
	FString& OutLog)
{
	using namespace VexKit_Func::Topology;
	
	for (FVexKit_UVIsland& Island : Islands)
	{
		Island.VertexToUV.Empty();
		
		VexContext.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (int64 PrimIdx : Island.PrimIndices)
			{
				TArray<int64> Vertices = GetPrimVertices(VCI, PrimIdx);
				TArray<int64> Points = GetPrimPoints(VCI, PrimIdx);
				
				for (int32 I = 0; I < FMath::Min(Vertices.Num(), Points.Num()); I++)
				{
					int64 PointIdx = Points[I];
					
					// 直接从PointUVs获取UV（现在所有点都是全局索引）
					const FVector2D* UV = Island.PointUVs.Find(PointIdx);
					if (UV)
					{
						Island.VertexToUV.Add(Vertices[I], *UV);
					}
				}
			}
		});
		VexContext.Reset();
		
		OutLog += FString::Printf(TEXT("[映射] 岛 %d: %d 个Vertex到UV映射\n"), Island.IslandID, Island.VertexToUV.Num());
	}
}

// ----------------------------------------------------------------------------
// 辅助函数 - 使用VexKit_Utils
// ----------------------------------------------------------------------------

double FVexKit_UVComputer::ComputeCotangentWeight(const FVector& Pi, const FVector& Pj, const FVector& Pk)
{
	return VexKit_Utils::VexKit_Math::ComputeCotangentWeight(Pi, Pj, Pk);
}

double FVexKit_UVComputer::ComputeAngle(const FVector& A, const FVector& B, const FVector& C)
{
	return VexKit_Utils::VexKit_Math::ComputeAngle(A, B, C);
}

bool FVexKit_UVComputer::SolveSparseSystem(
	const FVexKit_SparseMatrix& A,
	const TArray<double>& b,
	TArray<double>& x,
	int32 MaxIterations,
	double Tolerance)
{
	int32 N = b.Num();
	if (N == 0) return false;
	
	typedef Eigen::SparseMatrix<double> SpMat;
	typedef Eigen::Triplet<double> Triplet;
	
	TArray<Triplet> Triplets;
	Triplets.Reserve(A.Entries.Num());
	
	for (const FVexKit_SparseMatrixEntry& E : A.Entries)
	{
		if (E.Row < N && E.Col < N)
		{
			Triplets.Add(Triplet(E.Row, E.Col, E.Value));
		}
	}
	
	SpMat EigenA(N, N);
	EigenA.setFromTriplets(Triplets.GetData(), Triplets.GetData() + Triplets.Num());
	
	Eigen::VectorXd EigenB(N);
	for (int32 I = 0; I < N; I++)
	{
		EigenB(I) = b[I];
	}
	
	Eigen::SimplicialLDLT<SpMat> Solver;
	Solver.compute(EigenA);
	
	if (Solver.info() != Eigen::Success)
	{
		Eigen::ConjugateGradient<SpMat, Eigen::Lower|Eigen::Upper> CG;
		CG.setMaxIterations(MaxIterations);
		CG.setTolerance(Tolerance);
		CG.compute(EigenA);
		
		if (CG.info() != Eigen::Success)
		{
			return false;
		}
		
		Eigen::VectorXd EigenX = CG.solve(EigenB);
		
		x.SetNumZeroed(N);
		for (int32 I = 0; I < N; I++)
		{
			x[I] = EigenX(I);
		}
		
		return CG.info() == Eigen::Success;
	}
	
	Eigen::VectorXd EigenX = Solver.solve(EigenB);
	
	x.SetNumZeroed(N);
	for (int32 I = 0; I < N; I++)
	{
		x[I] = EigenX(I);
	}
	
	return Solver.info() == Eigen::Success;
}


// ============================================================================
// ============================================================================
//
//                    Cook主函数
//
// ============================================================================
// ============================================================================

bool UVexKitNodeUVUnwrap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodeUVUnwrapParameter& Parameter = InNode.Parameter.Get<FVexKitNodeUVUnwrapParameter>();
	
	if (Parameter.UVAttributeName.IsEmpty())
	{
		InNode.Log += TEXT("[Cook] UV属性名不能为空\n");
		return false;
	}
	
	// 解析Group Pattern
	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Parameter.Group, GroupPatternDatas, InNode.Log))
	{
		return false;
	}
	
	// 初始化VexContext
	FVexKit_VexContext VexContext;
	InNode.GeoInput.CopyInputsToOutputs();
	VexContext.GeoInput = InNode.GeoInput;
	VexContext.GroupPatternDatas = GroupPatternDatas;
	
	if (VexContext.GeoInput.Outputs[0].GetNumPoint() == 0)
	{
		return true;
	}
	
	InNode.Log += TEXT("\n========== UVUnwrap 节点开始执行 ==========\n");
	InNode.Log += FString::Printf(TEXT("参数: 策略=%s, 算法=%s, 存储模式=%s\n"),
		Parameter.Strategy == EVexKit_UVUnwrapStrategy::PER_FACE ? TEXT("PerFace") : TEXT("IslandBased"),
		*UEnum::GetValueAsString(Parameter.Algorithm),
		Parameter.StorageMode == EVexKit_UVStorageMode::VERTEX ? TEXT("Vertex") : TEXT("Point"));
	
	// ========== 模块一：Seam检测与岛构建 ==========
	TArray<FVexKit_UVIsland> Islands;
	FVexKit_SeamDetector::DetectSeamsAndBuildIslands(VexContext, Parameter, Islands, InNode.Log);
	
	if (Islands.Num() == 0)
	{
		InNode.Log += TEXT("[Cook] 没有有效的UV岛，退出\n");
		return true;
	}
	
	// ========== 模块二：UV计算与布局 ==========
	FVexKit_UVComputer::ComputeUVs(VexContext, Parameter, Islands, InNode.Log);
	
	// ========== 写入UV到几何体 ==========
	WriteUVsToGeometry(VexContext, Parameter, Islands, InNode.Log);
	
	// 提交修改
	VexContext.Commit();
	InNode.FetchLog(VexContext);
	InNode.GeoInput.Outputs = VexContext.GeoInput.Outputs;
	
	InNode.Log += TEXT("\n========== UVUnwrap 节点执行完成 ==========\n");
	
	return true;
}

void UVexKitNodeUVUnwrap::WriteUVsToGeometry(
	FVexKit_VexContext& VexContext,
	const FVexKitNodeUVUnwrapParameter& Parameter,
	const TArray<FVexKit_UVIsland>& Islands,
	FString& OutLog)
{
	using namespace VexKit_Func::Attribute;
	
	OutLog += TEXT("\n----- 写入UV到几何体 -----\n");
	
	if (Parameter.StorageMode == EVexKit_UVStorageMode::VERTEX)
	{
		// Vertex模式
		TMap<int64, FVector2D> VertexToUV;
		for (const FVexKit_UVIsland& Island : Islands)
		{
			for (const auto& Pair : Island.VertexToUV)
			{
				VertexToUV.Add(Pair.Key, Pair.Value);
			}
		}
		
		OutLog += FString::Printf(TEXT("[写入] Vertex模式: %d 个UV\n"), VertexToUV.Num());
		
		VexContext.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 VertexIdx = VCI.SourceElem;
			if (FVector2D* UV = VertexToUV.Find(VertexIdx))
			{
				SetVertexAttrib(VCI, Parameter.UVAttributeName, VertexIdx, *UV);
			}
		});
	}
	else
	{
		// Point模式 - 现在seam点已经在Geo中分裂，可以直接使用Point模式
		TMap<int64, FVector2D> PointToUV;
		
		for (const FVexKit_UVIsland& Island : Islands)
		{
			for (const auto& Pair : Island.PointUVs)
			{
				PointToUV.Add(Pair.Key, Pair.Value);
			}
		}
		
		OutLog += FString::Printf(TEXT("[写入] Point模式: %d 个UV\n"), PointToUV.Num());
		
		VexContext.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PointIdx = VCI.SourceElem;
			if (FVector2D* UV = PointToUV.Find(PointIdx))
			{
				SetPointAttrib(VCI, Parameter.UVAttributeName, PointIdx, *UV);
			}
		});
	}
}

UE_ENABLE_OPTIMIZATION
