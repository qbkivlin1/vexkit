#include "VexKitNode/VexKitNodeSplineAlign.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

FVector UVexKitNodeSplineAlign::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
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

FVector UVexKitNodeSplineAlign::GetTangentAtU(const TArray<FVector>& Points, double U, bool bClosed)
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

FQuat UVexKitNodeSplineAlign::GetOrientationAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	FVector Tangent = GetTangentAtU(Points, U, bClosed);
	FVector Up = FVector::UpVector;
	if (FMath::Abs(Tangent | Up) > 0.99) Up = FVector::RightVector;
	FVector Right = (Up ^ Tangent).GetSafeNormal();
	Up = (Tangent ^ Right).GetSafeNormal();
	return FRotationMatrix::MakeFromXZ(Tangent, Up).ToQuat();
}

bool UVexKitNodeSplineAlign::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineAlignParameter>();

	TArray<FVexKit_GroupPatternData> SourcePatterns, TargetPatterns;
	if (!ParseGroup(Param.Group, SourcePatterns, InNode.Log)) return false;
	ParseGroup(Param.AlignTo, TargetPatterns, InNode.Log);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集源曲线
	struct FCurveData { int64 PrimId; TArray<FVector> Points; bool bClosed; int64 Geometry; };
	TArray<FCurveData> SourceCurves;
	FCurveData TargetCurve;
	TargetCurve.PrimId = -1;
	FVexKit_SpinLock Lock;

	Ctx.GroupPatternDatas = SourcePatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FCurveData Data; Data.PrimId = VCI.SourceElem; Data.Geometry = 0;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); SourceCurves.Add(MoveTemp(Data));
	});

	// 获取目标曲线（从第二输入）
	Ctx.GroupPatternDatas = TargetPatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		if (TargetCurve.PrimId >= 0) return; // 只取第一个
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem, 1);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		TargetCurve.PrimId = VCI.SourceElem; TargetCurve.Geometry = 1;
		TargetCurve.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem, 1), 1);
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem, 1);
			TargetCurve.Points = FVexKit_Bezier(TargetCurve.Points, Order).ToPolyline(20);
		}
		TargetCurve.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
	});

	if (SourceCurves.Num() == 0 || TargetCurve.PrimId < 0)
	{
		Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true;
	}

	// 计算对齐变换
	for (int32 I = 0; I < SourceCurves.Num(); I++)
	{
		auto& Source = SourceCurves[I];
		
		// 计算源点和目标点
		FVector SourcePivot = GetPointAtU(Source.Points, Param.LeftU, Source.bClosed);
		FQuat SourceOrient = GetOrientationAtU(Source.Points, Param.LeftU, Source.bClosed);
		
		// 目标位置（沿目标曲线均匀分布）
		double TargetU = Param.bIndividualAlignment ? Param.RightU : 
			FMath::Lerp(Param.RightU, Param.RightUEnd, SourceCurves.Num() > 1 ? static_cast<double>(I) / (SourceCurves.Num() - 1) : 0.0);
		FVector TargetPos = GetPointAtU(TargetCurve.Points, TargetU, TargetCurve.bClosed);
		FQuat TargetOrient = GetOrientationAtU(TargetCurve.Points, TargetU, TargetCurve.bClosed);

		// 应用变换
		FVector Translation = Param.bTranslate ? (TargetPos - SourcePivot) : FVector::ZeroVector;
		FQuat Rotation = Param.bRotate ? (TargetOrient * SourceOrient.Inverse()) : FQuat::Identity;
		
		// 混合
		Translation = FMath::Lerp(FVector::ZeroVector, Translation, 1.0 - Param.Bias);
		Rotation = FQuat::Slerp(FQuat::Identity, Rotation, 1.0 - Param.Bias);

		// 变换所有点
		for (FVector& P : Source.Points)
		{
			P = P - SourcePivot;
			P = Rotation.RotateVector(P);
			P = P * Param.Scale;
			P = P + SourcePivot + Translation;
			P = P + Param.AdditionalTranslate;
		}
	}

	// 更新几何体
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (auto& C : SourceCurves)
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
