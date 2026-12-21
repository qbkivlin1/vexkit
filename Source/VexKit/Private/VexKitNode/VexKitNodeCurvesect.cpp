#include "VexKitNode/VexKitNodeCurvesect.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

void UVexKitNodeCurvesect::GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT)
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

FVector UVexKitNodeCurvesect::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	int32 SegmentIndex; double T;
	GetSegmentAtU(Points, U, bClosed, SegmentIndex, T);
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

bool UVexKitNodeCurvesect::FindCurveIntersections(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, double Tolerance, TArray<FIntersection>& OutIntersections)
{
	if (Curve1.Num() < 2 || Curve2.Num() < 2) return false;
	
	// 计算累积弧长用于U值计算
	auto CalcArcLengths = [](const TArray<FVector>& Pts) {
		TArray<double> Lengths; Lengths.Add(0.0); double Total = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; I++) { Total += FVector::Dist(Pts[I], Pts[I + 1]); Lengths.Add(Total); }
		return Lengths;
	};
	TArray<double> Arc1 = CalcArcLengths(Curve1), Arc2 = CalcArcLengths(Curve2);
	const double Len1 = Arc1.Last(), Len2 = Arc2.Last();
	if (Len1 <= 0.0 || Len2 <= 0.0) return false;

	// 遍历所有线段对查找交点
	for (int32 I = 0; I < Curve1.Num() - 1; I++)
	{
		const FVector& A0 = Curve1[I], &A1 = Curve1[I + 1];
		for (int32 J = 0; J < Curve2.Num() - 1; J++)
		{
			const FVector& B0 = Curve2[J], &B1 = Curve2[J + 1];
			// 3D线段最近点
			FVector D1 = A1 - A0, D2 = B1 - B0, R = A0 - B0;
			double A = D1 | D1, E = D2 | D2, F = D2 | R;
			double B = D1 | D2, C = D1 | R, Denom = A * E - B * B;
			double S = 0.0, T = 0.0;
			if (FMath::Abs(Denom) > SMALL_NUMBER) { S = FMath::Clamp((B * F - C * E) / Denom, 0.0, 1.0); T = FMath::Clamp((B * S + F) / E, 0.0, 1.0); }
			else { T = FMath::Clamp(F / E, 0.0, 1.0); }
			FVector P1 = A0 + D1 * S, P2 = B0 + D2 * T;
			if (FVector::Dist(P1, P2) <= Tolerance)
			{
				FIntersection Isect;
				Isect.Position = (P1 + P2) * 0.5;
				Isect.U1 = (Arc1[I] + FVector::Dist(A0, P1)) / Len1;
				Isect.U2 = (Arc2[J] + FVector::Dist(B0, P2)) / Len2;
				OutIntersections.Add(Isect);
			}
		}
	}
	// 按U1排序并去重
	OutIntersections.Sort([](const FIntersection& A, const FIntersection& B) { return A.U1 < B.U1; });
	for (int32 I = OutIntersections.Num() - 1; I > 0; I--)
		if (FMath::Abs(OutIntersections[I].U1 - OutIntersections[I - 1].U1) < 0.001) OutIntersections.RemoveAt(I);
	return OutIntersections.Num() > 0;
}

bool UVexKitNodeCurvesect::FindClosestPoints(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, FIntersection& OutClosest)
{
	if (Curve1.Num() < 2 || Curve2.Num() < 2) return false;
	auto CalcArcLengths = [](const TArray<FVector>& Pts) {
		TArray<double> Lengths; Lengths.Add(0.0); double Total = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; I++) { Total += FVector::Dist(Pts[I], Pts[I + 1]); Lengths.Add(Total); }
		return Lengths;
	};
	TArray<double> Arc1 = CalcArcLengths(Curve1), Arc2 = CalcArcLengths(Curve2);
	const double Len1 = Arc1.Last(), Len2 = Arc2.Last();
	if (Len1 <= 0.0 || Len2 <= 0.0) return false;

	double MinDist = TNumericLimits<double>::Max();
	for (int32 I = 0; I < Curve1.Num() - 1; I++)
	{
		const FVector& A0 = Curve1[I], &A1 = Curve1[I + 1];
		for (int32 J = 0; J < Curve2.Num() - 1; J++)
		{
			const FVector& B0 = Curve2[J], &B1 = Curve2[J + 1];
			FVector D1 = A1 - A0, D2 = B1 - B0, R = A0 - B0;
			double A = D1 | D1, E = D2 | D2, F = D2 | R, B = D1 | D2, C = D1 | R, Denom = A * E - B * B;
			double S = 0.0, T = 0.0;
			if (FMath::Abs(Denom) > SMALL_NUMBER) { S = FMath::Clamp((B * F - C * E) / Denom, 0.0, 1.0); T = FMath::Clamp((B * S + F) / E, 0.0, 1.0); }
			else { T = FMath::Clamp(F / E, 0.0, 1.0); }
			FVector P1 = A0 + D1 * S, P2 = B0 + D2 * T;
			double Dist = FVector::Dist(P1, P2);
			if (Dist < MinDist)
			{
				MinDist = Dist;
				OutClosest.Position = (P1 + P2) * 0.5;
				OutClosest.U1 = (Arc1[I] + FVector::Dist(A0, P1)) / Len1;
				OutClosest.U2 = (Arc2[J] + FVector::Dist(B0, P2)) / Len2;
			}
		}
	}
	return true;
}

TArray<TArray<FVector>> UVexKitNodeCurvesect::SplitCurveAtUs(const TArray<FVector>& Points, const TArray<double>& Us, bool bClosed)
{
	TArray<TArray<FVector>> Result;
	if (Points.Num() < 2 || Us.Num() == 0) { Result.Add(Points); return Result; }
	
	TArray<double> SortedUs = Us;
	SortedUs.Sort();
	// 添加起点和终点
	if (SortedUs[0] > SMALL_NUMBER) SortedUs.Insert(0.0, 0);
	if (SortedUs.Last() < 1.0 - SMALL_NUMBER) SortedUs.Add(1.0);

	for (int32 I = 0; I < SortedUs.Num() - 1; I++)
	{
		TArray<FVector> Segment;
		double StartU = SortedUs[I], EndU = SortedUs[I + 1];
		if (EndU - StartU < SMALL_NUMBER) continue;
		
		Segment.Add(GetPointAtU(Points, StartU, bClosed));
		// 添加中间原始点
		int32 StartSeg, EndSeg; double StartT, EndT;
		GetSegmentAtU(Points, StartU, bClosed, StartSeg, StartT);
		GetSegmentAtU(Points, EndU, bClosed, EndSeg, EndT);
		for (int32 J = StartSeg + 1; J <= EndSeg && J < Points.Num(); J++) Segment.Add(Points[J]);
		Segment.Add(GetPointAtU(Points, EndU, bClosed));
		
		if (Segment.Num() >= 2) Result.Add(Segment);
	}
	return Result;
}

bool UVexKitNodeCurvesect::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCurvesectParameter>();

	TArray<FVexKit_GroupPatternData> FacePatterns, CutterPatterns;
	if (!ParseGroup(Param.FaceGroup, FacePatterns, InNode.Log)) return false;
	if (!ParseGroup(Param.CutterGroup, CutterPatterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集左输入曲线和右输入曲线
	struct FCurveData { int64 PrimId; TArray<FVector> Points; bool bClosed; int64 Geometry; };
	TArray<FCurveData> LeftCurves, RightCurves;
	FVexKit_SpinLock Lock;

	Ctx.GroupPatternDatas = FacePatterns;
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
		UE::TScopeLock ScopeLock(Lock); LeftCurves.Add(MoveTemp(Data));
	});

	Ctx.GroupPatternDatas = CutterPatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem, 1);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FCurveData Data; Data.PrimId = VCI.SourceElem; Data.Geometry = 1;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem, 1), 1);
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem, 1);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); RightCurves.Add(MoveTemp(Data));
	});

	// 计算交点
	struct FPrimResult { int64 OrigPrimId; TArray<TArray<FVector>> Segments; EVexKit_PrimitiveType Type; };
	TArray<FPrimResult> LeftResults, RightResults;
	TArray<FVector> ExtractedPoints;

	for (auto& Left : LeftCurves)
	{
		TArray<double> AllUs;
		for (auto& Right : RightCurves)
		{
			TArray<FIntersection> Isects;
			if (Param.bFindAllIntersections) FindCurveIntersections(Left.Points, Right.Points, Param.Tolerance, Isects);
			else { FIntersection Closest; if (FindClosestPoints(Left.Points, Right.Points, Closest)) Isects.Add(Closest); }
			for (auto& Isect : Isects) { AllUs.Add(Isect.U1); if (Param.Operation == EVexKit_CurvesectOperation::EXTRACT) ExtractedPoints.Add(Isect.Position); }
		}
		if (Param.Operation == EVexKit_CurvesectOperation::CUT && AllUs.Num() > 0)
		{
			FPrimResult Res; Res.OrigPrimId = Left.PrimId; Res.Type = Left.bClosed ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE;
			Res.Segments = SplitCurveAtUs(Left.Points, AllUs, Left.bClosed);
			LeftResults.Add(MoveTemp(Res));
		}
	}

	// 应用结果
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (Param.Operation == EVexKit_CurvesectOperation::CUT)
		{
			for (auto& Res : LeftResults) RemovePrim(VCI, Res.OrigPrimId);
			for (auto& Res : LeftResults)
			{
				for (int32 I = 0; I < Res.Segments.Num(); I++)
				{
					bool bKeep = true;
					if (Param.LeftFacePieces == EVexKit_CurvesectKeep::KEEP_NONE) bKeep = false;
					else if (Param.LeftFacePieces == EVexKit_CurvesectKeep::KEEP_ODD) bKeep = (I % 2 == 0);
					else if (Param.LeftFacePieces == EVexKit_CurvesectKeep::KEEP_EVEN) bKeep = (I % 2 == 1);
					if (!bKeep || Res.Segments[I].Num() < 2) continue;
					TArray<int64> PtIds; for (auto& P : Res.Segments[I]) PtIds.Add(AddPoint(VCI, P));
					AddPrim(VCI, Res.Type, PtIds);
				}
			}
		}
		else // EXTRACT
		{
			if (!Param.bKeepOriginal) for (auto& Left : LeftCurves) RemovePrim(VCI, Left.PrimId);
			for (auto& P : ExtractedPoints) AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {AddPoint(VCI, P)});
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
