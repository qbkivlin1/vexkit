#include "VexKitNode/VexKitNodeCarve.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

void UVexKitNodeCarve::GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT)
{
	if (Points.Num() < 2) { OutSegmentIndex = 0; OutT = 0.0; return; }
	TArray<double> ArcLengths;
	ArcLengths.Add(0.0);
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

FVector UVexKitNodeCarve::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	int32 SegmentIndex; double T;
	GetSegmentAtU(Points, U, bClosed, SegmentIndex, T);
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

TArray<FVector> UVexKitNodeCarve::CarveCurve(const TArray<FVector>& Points, double FirstU, double SecondU, bool bClosed)
{
	TArray<FVector> Result;
	if (Points.Num() < 2) return Points;
	if (FirstU > SecondU) Swap(FirstU, SecondU);
	int32 StartSegment, EndSegment; double StartT, EndT;
	GetSegmentAtU(Points, FirstU, bClosed, StartSegment, StartT);
	GetSegmentAtU(Points, SecondU, bClosed, EndSegment, EndT);
	if (StartSegment == EndSegment) {
		const FVector& SegStart = Points[StartSegment]; const FVector& SegEnd = Points[(StartSegment + 1) % Points.Num()];
		Result.Add(FMath::Lerp(SegStart, SegEnd, StartT));
		if (!FMath::IsNearlyEqual(StartT, EndT)) Result.Add(FMath::Lerp(SegStart, SegEnd, EndT));
		return Result;
	}
	Result.Add(FMath::Lerp(Points[StartSegment], Points[(StartSegment + 1) % Points.Num()], StartT));
	for (int32 I = StartSegment + 1; I <= EndSegment; I++) Result.Add(Points[I % Points.Num()]);
	if (EndT > SMALL_NUMBER) Result.Add(FMath::Lerp(Points[EndSegment], Points[(EndSegment + 1) % Points.Num()], EndT));
	return Result;
}

bool UVexKitNodeCarve::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCarveParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	const double ActualFirstU = Param.bFirstU ? Param.FirstU : 0.0;
	const double ActualSecondU = Param.bSecondU ? Param.SecondU : 1.0;
	if (FMath::IsNearlyEqual(ActualFirstU, 0.0) && FMath::IsNearlyEqual(ActualSecondU, 1.0)) { Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	TArray<int64> PrimsToProcess;
	FVexKit_SpinLock PrimLock;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType == EVexKit_PrimitiveType::POLYLINE || PrimType == EVexKit_PrimitiveType::BEZIER || (Param.bTreatPolygonsAsCurves && PrimType == EVexKit_PrimitiveType::POLYGON)) { UE::TScopeLock ScopeLock(PrimLock); PrimsToProcess.Add(VCI.SourceElem); }
	});

	struct FCarvedPrim { int64 OriginalPrimIndex; TArray<FVector> NewPoints; EVexKit_PrimitiveType PrimType; };
	TArray<FCarvedPrim> CarvedPrims;
	FVexKit_SpinLock CarvedLock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		if (!PrimsToProcess.Contains(VCI.SourceElem)) return;
		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<FVector> PrimPoints;
		for (int64 PtId : PrimPointIndices) PrimPoints.Add(GetP(VCI, PtId));
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
		TArray<FVector> PointsToCarve = PrimPoints;
		if (PrimType == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			PointsToCarve = FVexKit_Bezier(PrimPoints, Order).ToPolyline(50);
		}
		FCarvedPrim Carved; Carved.OriginalPrimIndex = VCI.SourceElem; Carved.NewPoints = CarveCurve(PointsToCarve, ActualFirstU, ActualSecondU, bClosed); Carved.PrimType = EVexKit_PrimitiveType::POLYLINE;
		UE::TScopeLock ScopeLock(CarvedLock); CarvedPrims.Add(MoveTemp(Carved));
	});

	TSet<int64> PrimsToDelete;
	for (const auto& Carved : CarvedPrims) PrimsToDelete.Add(Carved.OriginalPrimIndex);

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (int64 PrimId : PrimsToDelete) RemovePrim(VCI, PrimId);
		for (const auto& Carved : CarvedPrims) {
			if (Carved.NewPoints.Num() < 2) continue;
			TArray<int64> NewPointIndices;
			for (const FVector& Pos : Carved.NewPoints) NewPointIndices.Add(AddPoint(VCI, Pos));
			AddPrim(VCI, Carved.PrimType, NewPointIndices);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
