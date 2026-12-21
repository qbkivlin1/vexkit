#include "VexKitNode/VexKitNodeFillet.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

FVector UVexKitNodeFillet::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) return Points[0];
	
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	int32 SegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { SegmentIndex = I - 1; break; } }
	const double SegmentLength = ArcLengths[SegmentIndex + 1] - ArcLengths[SegmentIndex];
	const double T = SegmentLength > SMALL_NUMBER ? (TargetLength - ArcLengths[SegmentIndex]) / SegmentLength : 0.0;
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

FVector UVexKitNodeFillet::GetTangentAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() < 2) return FVector::ForwardVector;
	
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) return FVector::ForwardVector;
	
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	int32 SegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { SegmentIndex = I - 1; break; } }
	return (Points[(SegmentIndex + 1) % Points.Num()] - Points[SegmentIndex]).GetSafeNormal();
}

TArray<FVector> UVexKitNodeFillet::CreateFilletCurve(const FVector& P0, const FVector& T0, const FVector& P1, const FVector& T1, EVexKit_FilletType Type, int32 Divisions)
{
	TArray<FVector> Result;
	if (Divisions < 2) Divisions = 2;
	
	const double Dist = FVector::Dist(P0, P1);
	double TangentScale = Dist * 0.5;
	
	if (Type == EVexKit_FilletType::CIRCULAR)
	{
		// 调整切线长度以形成圆弧
		FVector MidPoint = (P0 + P1) * 0.5;
		FVector ChordDir = (P1 - P0).GetSafeNormal();
		double Dot0 = FMath::Abs(T0 | ChordDir), Dot1 = FMath::Abs(T1 | ChordDir);
		TangentScale = Dist / (3.0 * FMath::Max(0.1, 1.0 - (Dot0 + Dot1) * 0.5));
	}
	else if (Type == EVexKit_FilletType::CONVEX)
	{
		TangentScale = Dist * 0.4;
	}
	
	// 三次Bezier控制点
	FVector CP0 = P0, CP1 = P0 + T0 * TangentScale, CP2 = P1 - T1 * TangentScale, CP3 = P1;
	
	for (int32 I = 0; I <= Divisions; I++)
	{
		const double T = static_cast<double>(I) / Divisions;
		Result.Add(VexKit_Utils::VexKit_Math::EvaluateCubicBezier(CP0, CP1, CP2, CP3, T));
	}
	return Result;
}

bool UVexKitNodeFillet::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeFilletParameter>();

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

	// 按N分组创建fillet
	TArray<TArray<FVector>> FilletCurves;
	const int32 GroupSize = FMath::Max(2, Param.N);
	for (int32 I = 0; I + 1 < Curves.Num(); I += GroupSize)
	{
		auto& Left = Curves[I], &Right = Curves[FMath::Min(I + 1, Curves.Num() - 1)];
		FVector P0 = GetPointAtU(Left.Points, Param.LeftU, Left.bClosed);
		FVector T0 = GetTangentAtU(Left.Points, Param.LeftU, Left.bClosed);
		FVector P1 = GetPointAtU(Right.Points, Param.RightU, Right.bClosed);
		FVector T1 = GetTangentAtU(Right.Points, Param.RightU, Right.bClosed);
		FilletCurves.Add(CreateFilletCurve(P0, T0, P1, -T1, Param.FilletType, Param.Divisions));
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (!Param.bKeepOriginal) for (auto& C : Curves) RemovePrim(VCI, C.PrimId);
		for (auto& Fillet : FilletCurves)
		{
			if (Fillet.Num() < 2) continue;
			TArray<int64> PtIds; for (auto& P : Fillet) PtIds.Add(AddPoint(VCI, P));
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, PtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
