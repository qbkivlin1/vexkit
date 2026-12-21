#include "VexKitNode/VexKitNodeSnap.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeSnap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSnapParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	// 收集第二输入的点（用于NearPoints和SpecifiedPoints模式）
	TArray<FVector> TargetPositions;
	if ((Param.SnapTo == EVexKitSnapTo::NearPoints || Param.SnapTo == EVexKitSnapTo::SpecifiedPoints) 
		&& InNode.GeoInput.Inputs.Num() > 1)
	{
		FVexKit_Geo& TargetGeo = InNode.GeoInput.Inputs[1];
		const int64 NumTargetPts = TargetGeo.GetNumPoint();
		TargetPositions.SetNum(NumTargetPts);
		
		for (int64 I = 0; I < NumTargetPts; I++)
		{
			FVexKit_Attribute* PAttrib = TargetGeo.GetAttrib(EVexKit_AttribOwner::POINT, FName(TEXT("P")));
			if (PAttrib)
				TargetPositions[I] = (*PAttrib)[I].GetMutableRef<FVector>();
		}
	}
	
	// 构建空间哈希（用于快速查找）
	const double CellSize = FMath::Max(Param.SnapDistance, 0.0001);
	TMap<FIntVector, TArray<int32>> SpatialHash;
	auto GetCell = [CellSize](const FVector& P) -> FIntVector
	{
		return FIntVector(
			FMath::FloorToInt(P.X / CellSize),
			FMath::FloorToInt(P.Y / CellSize),
			FMath::FloorToInt(P.Z / CellSize)
		);
	};
	
	if (Param.SnapTo == EVexKitSnapTo::NearPoints)
	{
		for (int32 I = 0; I < TargetPositions.Num(); I++)
			SpatialHash.FindOrAdd(GetCell(TargetPositions[I])).Add(I);
	}
	
	const double DistSq = Param.SnapDistance * Param.SnapDistance;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		FVector NewPos = Pos;
		
		switch (Param.SnapTo)
		{
		case EVexKitSnapTo::Grid:
			{
				// 捕捉到网格
				NewPos.X = FMath::RoundToDouble((Pos.X - Param.GridOffset.X) / Param.GridSpacingX) * Param.GridSpacingX + Param.GridOffset.X;
				NewPos.Y = FMath::RoundToDouble((Pos.Y - Param.GridOffset.Y) / Param.GridSpacingY) * Param.GridSpacingY + Param.GridOffset.Y;
				NewPos.Z = FMath::RoundToDouble((Pos.Z - Param.GridOffset.Z) / Param.GridSpacingZ) * Param.GridSpacingZ + Param.GridOffset.Z;
			}
			break;
			
		case EVexKitSnapTo::NearPoints:
			{
				// 捕捉到最近的目标点
				FIntVector Cell = GetCell(Pos);
				TArray<int32> NearbyTargets;
				
				for (int32 DX = -1; DX <= 1; DX++)
				for (int32 DY = -1; DY <= 1; DY++)
				for (int32 DZ = -1; DZ <= 1; DZ++)
				{
					FIntVector NeighborCell(Cell.X + DX, Cell.Y + DY, Cell.Z + DZ);
					if (auto* Indices = SpatialHash.Find(NeighborCell))
					{
						for (int32 Idx : *Indices)
						{
							if (FVector::DistSquared(Pos, TargetPositions[Idx]) <= DistSq)
								NearbyTargets.Add(Idx);
						}
					}
				}
				
				if (NearbyTargets.Num() > 0)
				{
					switch (Param.OutputPosition)
					{
					case EVexKitSnapPosition::Average:
						{
							NewPos = FVector::ZeroVector;
							for (int32 Idx : NearbyTargets)
								NewPos += TargetPositions[Idx];
							NewPos /= NearbyTargets.Num();
						}
						break;
					case EVexKitSnapPosition::First:
						NewPos = TargetPositions[NearbyTargets[0]];
						break;
					case EVexKitSnapPosition::Last:
						NewPos = TargetPositions[NearbyTargets.Last()];
						break;
					case EVexKitSnapPosition::Min:
						{
							double MinDist = TNumericLimits<double>::Max();
							for (int32 Idx : NearbyTargets)
							{
								double D = FVector::DistSquared(Pos, TargetPositions[Idx]);
								if (D < MinDist)
								{
									MinDist = D;
									NewPos = TargetPositions[Idx];
								}
							}
						}
						break;
					case EVexKitSnapPosition::Max:
						{
							double MaxDist = 0;
							for (int32 Idx : NearbyTargets)
							{
								double D = FVector::DistSquared(Pos, TargetPositions[Idx]);
								if (D > MaxDist)
								{
									MaxDist = D;
									NewPos = TargetPositions[Idx];
								}
							}
						}
						break;
					}
				}
			}
			break;
			
		case EVexKitSnapTo::SpecifiedPoints:
			{
				// 从属性读取目标点索引
				int64 TargetIdx = GetPointAttrib<int64>(VCI, Param.TargetAttrib, VCI.SourceElem);
				if (TargetIdx >= 0 && TargetIdx < TargetPositions.Num())
					NewPos = TargetPositions[TargetIdx];
			}
			break;
		}
		
		if (!NewPos.Equals(Pos))
			SetP(VCI, VCI.SourceElem, NewPos);
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
