#include "VexKitNode/VexKitNodeFuse.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeFuse::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeFuseParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	const int64 NumPts = OutGeo.GetNumPoint();
	if (NumPts == 0) return true;

	TArray<FVector> Positions;
	Positions.SetNum(NumPts);
	FVexKit_SpinLock Lock;

	const bool bUseGrid = (Param.SnapTo == EVexKitFuseSnapTo::Grid);
	const double GridSize = Param.GridSpacing;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		if (bUseGrid && GridSize > SMALL_NUMBER)
		{
			Pos.X = FMath::RoundToDouble(Pos.X / GridSize) * GridSize;
			Pos.Y = FMath::RoundToDouble(Pos.Y / GridSize) * GridSize;
			Pos.Z = FMath::RoundToDouble(Pos.Z / GridSize) * GridSize;
			SetP(VCI, VCI.SourceElem, Pos);
		}
		UE::TScopeLock ScopeLock(Lock);
		Positions[VCI.SourceElem] = Pos;
	});

	// Spatial hash
	const double CellSize = bUseGrid ? GridSize : FMath::Max(Param.SnapDistance, 0.0001);
	TMap<FIntVector, TArray<int64>> Hash;
	auto GetCell = [CellSize](const FVector& P) { return FIntVector(FMath::FloorToInt(P.X/CellSize), FMath::FloorToInt(P.Y/CellSize), FMath::FloorToInt(P.Z/CellSize)); };
	
	for (int64 I = 0; I < NumPts; I++) Hash.FindOrAdd(GetCell(Positions[I])).Add(I);

	TMap<int64, int64> Remap;
	TSet<int64> Processed;
	const double DistSq = bUseGrid ? (GridSize * GridSize * 0.01) : (Param.SnapDistance * Param.SnapDistance);

	for (int64 I = 0; I < NumPts; I++)
	{
		if (Processed.Contains(I)) continue;
		FIntVector Cell = GetCell(Positions[I]);
		TArray<int64> ToFuse;
		ToFuse.Add(I);
		
		for (int32 DX = -1; DX <= 1; DX++)
		for (int32 DY = -1; DY <= 1; DY++)
		for (int32 DZ = -1; DZ <= 1; DZ++)
		{
			if (auto* Pts = Hash.Find(FIntVector(Cell.X+DX, Cell.Y+DY, Cell.Z+DZ)))
				for (int64 J : *Pts)
					if (!Processed.Contains(J) && J != I && FVector::DistSquared(Positions[I], Positions[J]) <= DistSq)
						ToFuse.Add(J);
		}
		
		if (Param.bFuseSnappedPoints)
			for (int64 J : ToFuse) { Remap.Add(J, I); Processed.Add(J); }
	}

	// Update prims
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<int64> NewPts;
		int64 Last = VexKit_INDEX_NONE_64;
		for (int64 P : Pts)
		{
			int64 N = Remap.Contains(P) ? Remap[P] : P;
			if (N != Last) { NewPts.Add(N); Last = N; }
		}
		if (NewPts.Num() > 1 && NewPts[0] == NewPts.Last()) NewPts.Pop();
		if (NewPts.Num() >= 2) SetPrimPoints(VCI, VCI.SourceElem, NewPts);
	});

	// Remove merged points
	if (Param.bRemoveUnusedPoints && !Param.bKeepFusedPoints)
	{
		TSet<int64> ToRemove;
		for (auto& P : Remap) if (P.Key != P.Value) ToRemove.Add(P.Key);

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			if (ToRemove.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false);
		});
	}
	Ctx.Commit();

	if (Param.bRecomputeAffectedNormals)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			SetPrimAttrib(VCI, TEXT("N"), VCI.SourceElem, VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts)));
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
