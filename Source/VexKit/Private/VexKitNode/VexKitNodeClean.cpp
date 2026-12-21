#include "VexKitNode/VexKitNodeClean.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeClean::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCleanParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	FVexKit_SpinLock DataLock;

	if (Param.bRemoveNaNPoints) {
		TSet<int64> NaNPoints;
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			FVector Pos = GetP(VCI, VCI.SourceElem);
			if (!FMath::IsFinite(Pos.X) || !FMath::IsFinite(Pos.Y) || !FMath::IsFinite(Pos.Z)) { UE::TScopeLock ScopeLock(DataLock); NaNPoints.Add(VCI.SourceElem); }
		});
		if (NaNPoints.Num() > 0) {
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { if (NaNPoints.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, true); });
			Ctx.Commit(); Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
			InNode.Log += FString::Printf(TEXT("Removed %d NaN points\n"), NaNPoints.Num());
		}
	}

	if (Param.bRemoveDegeneratePrimitives) {
		TSet<int64> DegeneratePrims;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
			bool bDegenerate = PrimPoints.Num() < 2;
			if (!bDegenerate && PrimPoints.Num() >= 3) { TArray<FVector> Positions = GetP_Batch(VCI, PrimPoints); if (VexKit_Math::GetPrimArea(Positions) < Param.DegenerateAreaThreshold) bDegenerate = true; }
			if (!bDegenerate) { TSet<int64> UniquePoints(PrimPoints); if (UniquePoints.Num() < 3 && PrimPoints.Num() >= 3) bDegenerate = true; }
			if (bDegenerate) { UE::TScopeLock ScopeLock(DataLock); DegeneratePrims.Add(VCI.SourceElem); }
		});
		if (DegeneratePrims.Num() > 0) {
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) { if (DegeneratePrims.Contains(VCI.SourceElem)) RemovePrim(VCI, VCI.SourceElem); });
			Ctx.Commit(); Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
			InNode.Log += FString::Printf(TEXT("Removed %d degenerate primitives\n"), DegeneratePrims.Num());
		}
	}

	if (Param.bRemoveDuplicatePoints) {
		FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
		const int64 NumPoints = Geo.GetNumPoint();
		if (NumPoints > 0) {
			TArray<FVector> PointPositions; PointPositions.SetNum(NumPoints);
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { for (int64 I = 0; I < NumPoints; I++) { UE::TScopeLock ScopeLock(DataLock); PointPositions[I] = GetP(VCI, I); } });

			const double CellSize = FMath::Max(Param.DuplicateDistance, 0.0001);
			TMap<FIntVector, TArray<int64>> SpatialHash;
			auto GetCellKey = [CellSize](const FVector& Pos) -> FIntVector { return FIntVector(FMath::FloorToInt(Pos.X / CellSize), FMath::FloorToInt(Pos.Y / CellSize), FMath::FloorToInt(Pos.Z / CellSize)); };
			for (int64 PtId = 0; PtId < NumPoints; PtId++) SpatialHash.FindOrAdd(GetCellKey(PointPositions[PtId])).Add(PtId);

			TMap<int64, int64> PointRemapMap;
			TSet<int64> ProcessedPoints;
			const double DistSq = Param.DuplicateDistance * Param.DuplicateDistance;

			for (int64 PtId = 0; PtId < NumPoints; PtId++) {
				if (ProcessedPoints.Contains(PtId)) continue;
				const FVector& Pos = PointPositions[PtId];
				FIntVector CellKey = GetCellKey(Pos);
				TArray<int64> PointsToFuse; PointsToFuse.Add(PtId);
				for (int32 DX = -1; DX <= 1; DX++) for (int32 DY = -1; DY <= 1; DY++) for (int32 DZ = -1; DZ <= 1; DZ++) {
					if (TArray<int64>* NeighborPoints = SpatialHash.Find(FIntVector(CellKey.X + DX, CellKey.Y + DY, CellKey.Z + DZ)))
						for (int64 NeighborPt : *NeighborPoints) if (NeighborPt != PtId && !ProcessedPoints.Contains(NeighborPt) && FVector::DistSquared(Pos, PointPositions[NeighborPt]) <= DistSq) PointsToFuse.Add(NeighborPt);
				}
				int64 TargetPt = PointsToFuse[0];
				for (int64 FusePt : PointsToFuse) { PointRemapMap.Add(FusePt, TargetPt); ProcessedPoints.Add(FusePt); }
			}

			TSet<int64> PointsToRemove;
			for (auto& Pair : PointRemapMap) if (Pair.Key != Pair.Value) PointsToRemove.Add(Pair.Key);

			if (PointsToRemove.Num() > 0) {
				Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
					TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
					bool bNeedUpdate = false; TArray<int64> NewPrimPoints; int64 LastPt = VexKit_INDEX_NONE_64;
					for (int64 OldPt : PrimPoints) {
						int64 NewPt = OldPt; if (int64* RemappedPt = PointRemapMap.Find(OldPt)) { NewPt = *RemappedPt; if (NewPt != OldPt) bNeedUpdate = true; }
						if (NewPt != LastPt) { NewPrimPoints.Add(NewPt); LastPt = NewPt; } else bNeedUpdate = true;
					}
					if (bNeedUpdate && NewPrimPoints.Num() >= 2) SetPrimPoints(VCI, VCI.SourceElem, NewPrimPoints);
				});
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { if (PointsToRemove.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false); });
				Ctx.Commit(); Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
				InNode.Log += FString::Printf(TEXT("Removed %d duplicate points\n"), PointsToRemove.Num());
			}
		}
	}

	if (Param.bRemoveUnusedPoints) {
		FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
		const int64 NumPoints = Geo.GetNumPoint();
		if (NumPoints > 0) {
			TSet<int64> UsedPoints;
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) { for (int64 Pt : GetPrimPoints(VCI, VCI.SourceElem)) { UE::TScopeLock ScopeLock(DataLock); UsedPoints.Add(Pt); } });
			TSet<int64> UnusedPoints;
			for (int64 PtId = 0; PtId < NumPoints; PtId++) if (!UsedPoints.Contains(PtId)) UnusedPoints.Add(PtId);
			if (UnusedPoints.Num() > 0) {
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { if (UnusedPoints.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false); });
				Ctx.Commit();
				InNode.Log += FString::Printf(TEXT("Removed %d unused points\n"), UnusedPoints.Num());
			}
		}
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
