#include "VexKitNode/VexKitNodeStitch.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

void UVexKitNodeStitch::GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT)
{
	if (Points.Num() < 2) { OutSegmentIndex = 0; OutT = 0.0; return; }
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) { OutSegmentIndex = 0; OutT = 0.0; return; }
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	OutSegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { OutSegmentIndex = I - 1; break; } }
	const double SegmentLength = ArcLengths[OutSegmentIndex + 1] - ArcLengths[OutSegmentIndex];
	OutT = SegmentLength > SMALL_NUMBER ? (TargetLength - ArcLengths[OutSegmentIndex]) / SegmentLength : 0.0;
}

FVector UVexKitNodeStitch::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	int32 SegmentIndex; double T;
	GetSegmentAtU(Points, U, bClosed, SegmentIndex, T);
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

void UVexKitNodeStitch::StitchCurves(TArray<FVector>& Curve1, TArray<FVector>& Curve2, double LeftU, double RightU, double LeftWidth, double RightWidth, double Bias, bool bTangent)
{
	if (Curve1.Num() < 2 || Curve2.Num() < 2) return;

	// 计算缝合点
	FVector StitchPoint1 = GetPointAtU(Curve1, LeftU, false);
	FVector StitchPoint2 = GetPointAtU(Curve2, RightU, false);
	FVector TargetPoint = FMath::Lerp(StitchPoint1, StitchPoint2, Bias);

	// 计算累积弧长
	auto CalcArcLengths = [](const TArray<FVector>& Pts) {
		TArray<double> Lengths; Lengths.Add(0.0); double Total = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; I++) { Total += FVector::Dist(Pts[I], Pts[I + 1]); Lengths.Add(Total); }
		return Lengths;
	};

	// 修改Curve1的点
	TArray<double> Arc1 = CalcArcLengths(Curve1);
	double Len1 = Arc1.Last();
	double LeftStart = FMath::Max(0.0, LeftU - LeftWidth);
	double LeftEnd = FMath::Min(1.0, LeftU + LeftWidth);
	
	for (int32 I = 0; I < Curve1.Num(); I++)
	{
		double U = Len1 > 0.0 ? Arc1[I] / Len1 : 0.0;
		if (U >= LeftStart && U <= LeftEnd)
		{
			double LocalT = (LeftWidth > SMALL_NUMBER) ? 1.0 - FMath::Abs(U - LeftU) / LeftWidth : 1.0;
			LocalT = FMath::SmoothStep(0.0, 1.0, LocalT) * (1.0 - Bias);
			Curve1[I] = FMath::Lerp(Curve1[I], TargetPoint, LocalT);
		}
	}

	// 修改Curve2的点
	TArray<double> Arc2 = CalcArcLengths(Curve2);
	double Len2 = Arc2.Last();
	double RightStart = FMath::Max(0.0, RightU - RightWidth);
	double RightEnd = FMath::Min(1.0, RightU + RightWidth);
	
	for (int32 I = 0; I < Curve2.Num(); I++)
	{
		double U = Len2 > 0.0 ? Arc2[I] / Len2 : 0.0;
		if (U >= RightStart && U <= RightEnd)
		{
			double LocalT = (RightWidth > SMALL_NUMBER) ? 1.0 - FMath::Abs(U - RightU) / RightWidth : 1.0;
			LocalT = FMath::SmoothStep(0.0, 1.0, LocalT) * Bias;
			Curve2[I] = FMath::Lerp(Curve2[I], TargetPoint, LocalT);
		}
	}

	// 切线平滑
	if (bTangent && Curve1.Num() >= 3 && Curve2.Num() >= 3)
	{
		// 计算目标切线
		int32 Seg1, Seg2; double T1, T2;
		GetSegmentAtU(Curve1, LeftU, false, Seg1, T1);
		GetSegmentAtU(Curve2, RightU, false, Seg2, T2);
		
		FVector Tan1 = (Curve1[FMath::Min(Seg1 + 1, Curve1.Num() - 1)] - Curve1[Seg1]).GetSafeNormal();
		FVector Tan2 = (Curve2[FMath::Min(Seg2 + 1, Curve2.Num() - 1)] - Curve2[Seg2]).GetSafeNormal();
		FVector AvgTan = FMath::Lerp(Tan1, Tan2, Bias).GetSafeNormal();
		
		// 调整相邻点以匹配切线
		if (Seg1 > 0 && Seg1 < Curve1.Num() - 1)
		{
			double Dist = FVector::Dist(Curve1[Seg1], Curve1[Seg1 + 1]);
			Curve1[Seg1 + 1] = Curve1[Seg1] + AvgTan * Dist;
		}
	}
}

bool UVexKitNodeStitch::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeStitchParameter>();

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
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FCurveData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); Curves.Add(MoveTemp(Data));
	});

	if (Curves.Num() < 2) { Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	// 按N分组缝合
	const int32 GroupSize = FMath::Max(2, Param.N);
	for (int32 I = 0; I + 1 < Curves.Num(); I += GroupSize)
	{
		int32 J = FMath::Min(I + 1, Curves.Num() - 1);
		if (Param.bStitch) StitchCurves(Curves[I].Points, Curves[J].Points, Param.LeftU, Param.RightU, Param.LeftWidth, Param.RightWidth, Param.Bias, Param.bTangent);
	}

	// 首尾缝合
	if (Param.bWrapLastToFirst && Curves.Num() >= 2)
		StitchCurves(Curves.Last().Points, Curves[0].Points, Param.LeftU, Param.RightU, Param.LeftWidth, Param.RightWidth, Param.Bias, Param.bTangent);

	// 更新几何体
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (auto& C : Curves)
		{
			RemovePrim(VCI, C.PrimId);
			if (C.Points.Num() >= 2)
			{
				TArray<int64> PtIds; for (auto& P : C.Points) PtIds.Add(AddPoint(VCI, P));
				if (C.bClosed && PtIds.Num() > 0) PtIds.Add(PtIds[0]);
				AddPrim(VCI, C.bClosed ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, PtIds);
			}
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
