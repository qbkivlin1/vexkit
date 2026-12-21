#include "VexKitNode/VexKitNodeJoin.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

int32 UVexKitNodeJoin::FindClosestEndpoint(const TArray<FVector>& Points, const FVector& Target, bool& bIsStart)
{
	if (Points.Num() == 0) { bIsStart = true; return 0; }
	double DistStart = FVector::DistSquared(Points[0], Target);
	double DistEnd = FVector::DistSquared(Points.Last(), Target);
	bIsStart = (DistStart <= DistEnd);
	return bIsStart ? 0 : Points.Num() - 1;
}

TArray<FVector> UVexKitNodeJoin::BlendCurves(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, double Tolerance, double Bias)
{
	TArray<FVector> Result;
	if (Curve1.Num() == 0) return Curve2;
	if (Curve2.Num() == 0) return Curve1;

	// 找到最近的端点配对
	double MinDist = TNumericLimits<double>::Max();
	bool bReverse1 = false, bReverse2 = false;
	
	TArray<TPair<int32, int32>> EndPairs = {{0, 0}, {0, Curve2.Num()-1}, {Curve1.Num()-1, 0}, {Curve1.Num()-1, Curve2.Num()-1}};
	int32 BestPair = 2; // 默认: Curve1末端 -> Curve2起点
	for (int32 I = 0; I < EndPairs.Num(); I++)
	{
		double D = FVector::DistSquared(Curve1[EndPairs[I].Key], Curve2[EndPairs[I].Value]);
		if (D < MinDist) { MinDist = D; BestPair = I; }
	}
	
	bReverse1 = (BestPair == 0 || BestPair == 1);
	bReverse2 = (BestPair == 1 || BestPair == 3);

	TArray<FVector> C1 = Curve1, C2 = Curve2;
	if (bReverse1) Algo::Reverse(C1);
	if (bReverse2) Algo::Reverse(C2);

	// 混合连接点
	FVector JoinPoint = FMath::Lerp(C1.Last(), C2[0], Bias);
	
	// 应用容差范围内的平滑
	for (int32 I = 0; I < C1.Num(); I++)
	{
		double Dist = FVector::Dist(C1[I], C1.Last());
		if (Dist < Tolerance)
		{
			double Alpha = (Tolerance > SMALL_NUMBER) ? (1.0 - Dist / Tolerance) * (1.0 - Bias) : 0.0;
			Result.Add(FMath::Lerp(C1[I], JoinPoint, Alpha));
		}
		else Result.Add(C1[I]);
	}
	
	// 添加第二条曲线（跳过第一个点，因为已经在连接点）
	for (int32 I = 1; I < C2.Num(); I++)
	{
		double Dist = FVector::Dist(C2[I], C2[0]);
		if (Dist < Tolerance)
		{
			double Alpha = (Tolerance > SMALL_NUMBER) ? (1.0 - Dist / Tolerance) * Bias : 0.0;
			Result.Add(FMath::Lerp(C2[I], JoinPoint, Alpha));
		}
		else Result.Add(C2[I]);
	}
	
	return Result;
}

bool UVexKitNodeJoin::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeJoinParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	// 收集曲线
	struct FCurveData { int64 PrimId; TArray<FVector> Points; bool bClosed; };
	TArray<FCurveData> Curves;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE) return; // Join只处理开放曲线
		FCurveData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		Data.bClosed = false;
		UE::TScopeLock ScopeLock(Lock); Curves.Add(MoveTemp(Data));
	});

	if (Curves.Num() < 2) { Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	// 按最近端点排序连接
	if (Param.bConnectClosestEnds && Curves.Num() > 1)
	{
		TArray<int32> Order; Order.Add(0);
		TSet<int32> Used; Used.Add(0);
		
		while (Order.Num() < Curves.Num())
		{
			int32 LastIdx = Order.Last();
			FVector LastEnd = Curves[LastIdx].Points.Last();
			double MinDist = TNumericLimits<double>::Max();
			int32 NextIdx = -1;
			
			for (int32 I = 0; I < Curves.Num(); I++)
			{
				if (Used.Contains(I)) continue;
				double D1 = FVector::DistSquared(LastEnd, Curves[I].Points[0]);
				double D2 = FVector::DistSquared(LastEnd, Curves[I].Points.Last());
				double D = FMath::Min(D1, D2);
				if (D < MinDist) { MinDist = D; NextIdx = I; }
			}
			if (NextIdx >= 0) { Order.Add(NextIdx); Used.Add(NextIdx); }
			else break;
		}
		
		TArray<FCurveData> Sorted;
		for (int32 Idx : Order) Sorted.Add(Curves[Idx]);
		Curves = MoveTemp(Sorted);
	}

	// 连接所有曲线
	TArray<FVector> JoinedPoints = Curves[0].Points;
	for (int32 I = 1; I < Curves.Num(); I++)
	{
		if (Param.bOnlyConnected)
		{
			double Dist = FVector::Dist(JoinedPoints.Last(), Curves[I].Points[0]);
			double Dist2 = FVector::Dist(JoinedPoints.Last(), Curves[I].Points.Last());
			if (FMath::Min(Dist, Dist2) > Param.Tolerance) continue;
		}
		JoinedPoints = BlendCurves(JoinedPoints, Curves[I].Points, Param.bBlend ? Param.Tolerance : 0.0, Param.Bias);
	}

	// 闭合
	if (Param.bWrapLastToFirst && JoinedPoints.Num() > 2)
	{
		JoinedPoints = BlendCurves(JoinedPoints, {JoinedPoints[0]}, Param.bBlend ? Param.Tolerance : 0.0, Param.Bias);
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (!Param.bKeepPrimitives) for (auto& C : Curves) RemovePrim(VCI, C.PrimId);
		if (JoinedPoints.Num() >= 2)
		{
			TArray<int64> PtIds; for (auto& P : JoinedPoints) PtIds.Add(AddPoint(VCI, P));
			if (Param.bWrapLastToFirst) PtIds.Add(PtIds[0]);
			AddPrim(VCI, Param.bWrapLastToFirst ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, PtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
