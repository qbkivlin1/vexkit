#include "VexKitNode/VexKitNodeBound.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeBound::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeBoundParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if (Ctx.GeoInput.Inputs.Num() == 0 || Ctx.GeoInput.Inputs[0].GetNumPoint() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVector BBoxMin = FVector(TNumericLimits<double>::Max()), BBoxMax = FVector(TNumericLimits<double>::Lowest());
	FVexKit_SpinLock BBoxLock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		FVector Pos = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(BBoxLock);
		BBoxMin = BBoxMin.ComponentMin(Pos); BBoxMax = BBoxMax.ComponentMax(Pos);
	});
	Ctx.Reset();
	InNode.FetchLog(Ctx);

	if (BBoxMin.X > BBoxMax.X) { InNode.Log += TEXT("Invalid bounding box - no valid points found\n"); return false; }

	FVector Center = (BBoxMin + BBoxMax) * 0.5, Size = BBoxMax - BBoxMin;
	if (!Param.bKeepOriginal) { Ctx.GeoInput.Inputs[0] = FVexKit_Geo(); Ctx.GeoInput.CopyInputsToOutputs(); }

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		switch (Param.BoundType) {
		case EVexKit_BoundType::BoundingBox: CreateBoundingBox(VCI, BBoxMin, BBoxMax); break;
		case EVexKit_BoundType::BoundingSphere: CreateBoundingSphere(VCI, Center, Size.Size() * 0.5); break;
		case EVexKit_BoundType::BoundingRectangle: CreateBoundingRectangle(VCI, BBoxMin, BBoxMax); break;
		}
		if (Param.bCreateCentroid) { int64 CentroidPt = AddPoint(VCI, Center); SetPointAttrib<int64>(VCI, TEXT("centroid"), CentroidPt, 1); }
		if (Param.bAddMinMaxAttribs) { SetGlobalAttrib<FVector>(VCI, TEXT("min"), 0, BBoxMin); SetGlobalAttrib<FVector>(VCI, TEXT("max"), 0, BBoxMax); SetGlobalAttrib<FVector>(VCI, TEXT("center"), 0, Center); SetGlobalAttrib<FVector>(VCI, TEXT("size"), 0, Size); }
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

void UVexKitNodeBound::CreateBoundingBox(FVexKit_VexContextInstance& VCI, const FVector& Min, const FVector& Max)
{
	using namespace VexKit_Func::Topology;
	TArray<int64> Points; Points.Reserve(8);
	for (int32 Z = 0; Z <= 1; Z++) for (int32 Y = 0; Y <= 1; Y++) for (int32 X = 0; X <= 1; X++)
		Points.Add(AddPoint(VCI, FVector(X == 0 ? Min.X : Max.X, Y == 0 ? Min.Y : Max.Y, Z == 0 ? Min.Z : Max.Z)));
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[0], Points[1], Points[3], Points[2]});
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[4], Points[6], Points[7], Points[5]});
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[0], Points[4], Points[5], Points[1]});
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[2], Points[3], Points[7], Points[6]});
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[0], Points[2], Points[6], Points[4]});
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[1], Points[5], Points[7], Points[3]});
}

void UVexKitNodeBound::CreateBoundingSphere(FVexKit_VexContextInstance& VCI, const FVector& Center, double Radius, int32 Rows, int32 Cols)
{
	using namespace VexKit_Func::Topology;
	TArray<int64> Points;
	int64 TopPole = AddPoint(VCI, Center + FVector(0, 0, Radius)); Points.Add(TopPole);
	for (int32 Row = 1; Row < Rows; Row++) {
		double Phi = PI * Row / Rows, Z = Radius * FMath::Cos(Phi), RingRadius = Radius * FMath::Sin(Phi);
		for (int32 Col = 0; Col < Cols; Col++) { double Theta = 2.0 * PI * Col / Cols; Points.Add(AddPoint(VCI, Center + FVector(RingRadius * FMath::Cos(Theta), RingRadius * FMath::Sin(Theta), Z))); }
	}
	int64 BottomPole = AddPoint(VCI, Center - FVector(0, 0, Radius)); Points.Add(BottomPole);
	for (int32 Col = 0; Col < Cols; Col++) AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[0], Points[1 + (Col + 1) % Cols], Points[1 + Col]});
	for (int32 Row = 0; Row < Rows - 2; Row++) { int32 RowStart = 1 + Row * Cols, NextRowStart = 1 + (Row + 1) * Cols;
		for (int32 Col = 0; Col < Cols; Col++) { int32 NextCol = (Col + 1) % Cols;
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[RowStart + Col], Points[NextRowStart + Col], Points[NextRowStart + NextCol]});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[RowStart + Col], Points[NextRowStart + NextCol], Points[RowStart + NextCol]}); } }
	int32 LastRowStart = 1 + (Rows - 2) * Cols, BottomPoleIndex = Points.Num() - 1;
	for (int32 Col = 0; Col < Cols; Col++) AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[LastRowStart + Col], Points[BottomPoleIndex], Points[LastRowStart + (Col + 1) % Cols]});
}

void UVexKitNodeBound::CreateBoundingRectangle(FVexKit_VexContextInstance& VCI, const FVector& Min, const FVector& Max)
{
	using namespace VexKit_Func::Topology;
	double MidZ = (Min.Z + Max.Z) * 0.5;
	TArray<int64> Points = {AddPoint(VCI, FVector(Min.X, Min.Y, MidZ)), AddPoint(VCI, FVector(Max.X, Min.Y, MidZ)), AddPoint(VCI, FVector(Max.X, Max.Y, MidZ)), AddPoint(VCI, FVector(Min.X, Max.Y, MidZ))};
	AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Points[0], Points[1], Points[2], Points[3]});
}
