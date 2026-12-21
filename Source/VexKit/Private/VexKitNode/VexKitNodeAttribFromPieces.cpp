#include "VexKitNode/VexKitNodeAttribFromPieces.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

void UVexKitNodeAttribFromPieces::ComputeConnectivity(FVexKit_VexContext& Ctx, FVexKit_Geo& Geo, TMap<int64, int64>& PointToPiece)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	int64 NumPoints = Geo.GetNumPoint();
	TArray<int64> Parent;
	Parent.SetNum(NumPoints);
	for(int64 I = 0; I < NumPoints; I++) Parent[I] = I;

	TFunction<int64(int64)> Find = [&Parent, &Find](int64 X) -> int64 { if(Parent[X] != X) Parent[X] = Find(Parent[X]); return Parent[X]; };
	auto Union = [&Parent, &Find](int64 X, int64 Y) { int64 RootX = Find(X), RootY = Find(Y); if(RootX != RootY) Parent[RootX] = RootY; };

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
		for(int64 I = 1; I < PrimPoints.Num(); I++) Union(PrimPoints[0], PrimPoints[I]);
	});
	Ctx.Reset();

	TMap<int64, int64> RootToPiece;
	int64 NextPieceNum = 0;
	for(int64 PtId = 0; PtId < NumPoints; PtId++) {
		int64 Root = Find(PtId);
		if(!RootToPiece.Contains(Root)) RootToPiece.Add(Root, NextPieceNum++);
		PointToPiece.Add(PtId, RootToPiece[Root]);
	}
}

void UVexKitNodeAttribFromPieces::ComputePieceInfo(FVexKit_VexContext& Ctx, FVexKit_Geo& Geo, const TMap<int64, int64>& PointToPiece, TMap<int64, FPieceInfo>& OutPieceInfos)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	int64 NumPoints = Geo.GetNumPoint();

	TMap<int64, TArray<int64>> PiecePoints, PiecePrims;
	for(auto& Pair : PointToPiece) PiecePoints.FindOrAdd(Pair.Value).Add(Pair.Key);

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
		if(PrimPoints.Num() > 0 && PointToPiece.Contains(PrimPoints[0])) PiecePrims.FindOrAdd(PointToPiece[PrimPoints[0]]).Add(VCI.SourceElem);
	});
	Ctx.Reset();

	TArray<FVector> PointPositions;
	PointPositions.SetNum(NumPoints);
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { PointPositions[VCI.SourceElem] = GetP(VCI, VCI.SourceElem); });
	Ctx.Reset();

	for(auto& Pair : PiecePoints) {
		int64 PieceNum = Pair.Key;
		TArray<int64>& Points = Pair.Value;
		FPieceInfo Info;
		Info.PieceNumber = PieceNum;
		Info.PointCount = Points.Num();
		Info.PrimCount = PiecePrims.Contains(PieceNum) ? PiecePrims[PieceNum].Num() : 0;
		Info.Centroid = FVector::ZeroVector;
		Info.BoundsMin = FVector(TNumericLimits<double>::Max());
		Info.BoundsMax = FVector(TNumericLimits<double>::Lowest());
		for(int64 PtId : Points) { FVector Pos = PointPositions[PtId]; Info.Centroid += Pos; Info.BoundsMin = Info.BoundsMin.ComponentMin(Pos); Info.BoundsMax = Info.BoundsMax.ComponentMax(Pos); }
		if(Points.Num() > 0) Info.Centroid /= Points.Num();
		FVector BoundsSize = Info.BoundsMax - Info.BoundsMin;
		Info.Area = 2.0 * (BoundsSize.X * BoundsSize.Y + BoundsSize.Y * BoundsSize.Z + BoundsSize.Z * BoundsSize.X);
		Info.Volume = BoundsSize.X * BoundsSize.Y * BoundsSize.Z;
		OutPieceInfos.Add(PieceNum, Info);
	}
}

bool UVexKitNodeAttribFromPieces::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribFromPiecesParameter>();

	if(Param.OutputAttribute.IsEmpty()) { InNode.Log += TEXT("Output attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if(!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if(Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	TMap<int64, int64> PointToPiece;

	if(Param.bUseConnectivity) ComputeConnectivity(Ctx, OutGeo, PointToPiece);
	else {
		FVexKit_Attribute* PieceAttrib = OutGeo.GetAttrib(EVexKit_AttribOwner::POINT, FName(Param.PieceAttribute));
		if(!PieceAttrib) { InNode.Log += FString::Printf(TEXT("Piece attribute '%s' not found\n"), *Param.PieceAttribute); return false; }
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { PointToPiece.Add(VCI.SourceElem, GetPointAttrib<int64>(VCI, Param.PieceAttribute, VCI.SourceElem)); });
		Ctx.Reset();
	}

	TMap<int64, FPieceInfo> PieceInfos;
	ComputePieceInfo(Ctx, OutGeo, PointToPiece, PieceInfos);
	int64 TotalPieceCount = PieceInfos.Num();

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
		int64 ElemNum = VCI.SourceElem;
		int64 PieceNum = 0;
		if(AttribOwner == EVexKit_AttribOwner::POINT) { if(PointToPiece.Contains(ElemNum)) PieceNum = PointToPiece[ElemNum]; }
		else if(AttribOwner == EVexKit_AttribOwner::PRIMITIVE) { TArray<int64> PrimPoints = GetPrimPoints(VCI, ElemNum); if(PrimPoints.Num() > 0 && PointToPiece.Contains(PrimPoints[0])) PieceNum = PointToPiece[PrimPoints[0]]; }
		FPieceInfo* Info = PieceInfos.Find(PieceNum);
		if(!Info) return;
		switch(Param.PieceAttribType) {
		case EVexKit_PieceAttribType::PIECE_NUMBER: SetAttrib<int64>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->PieceNumber); break;
		case EVexKit_PieceAttribType::PIECE_COUNT: SetAttrib<int64>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, TotalPieceCount); break;
		case EVexKit_PieceAttribType::PIECE_CENTROID: SetAttrib<FVector>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->Centroid); break;
		case EVexKit_PieceAttribType::PIECE_BOUNDS_MIN: SetAttrib<FVector>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->BoundsMin); break;
		case EVexKit_PieceAttribType::PIECE_BOUNDS_MAX: SetAttrib<FVector>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->BoundsMax); break;
		case EVexKit_PieceAttribType::PIECE_BOUNDS_SIZE: SetAttrib<FVector>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->BoundsMax - Info->BoundsMin); break;
		case EVexKit_PieceAttribType::PIECE_AREA: SetAttrib<double>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->Area); break;
		case EVexKit_PieceAttribType::PIECE_VOLUME: SetAttrib<double>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->Volume); break;
		case EVexKit_PieceAttribType::PIECE_POINT_COUNT: SetAttrib<int64>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->PointCount); break;
		case EVexKit_PieceAttribType::PIECE_PRIM_COUNT: SetAttrib<int64>(VCI, AttribOwner, Param.OutputAttribute, ElemNum, Info->PrimCount); break;
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
