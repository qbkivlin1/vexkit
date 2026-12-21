// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodePolyFill.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

TArray<TArray<int64>> UVexKitNodePolyFill::FindBoundaryLoops(FVexKit_VexContextInstance& VCI)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Utils;
	
	// 收集所有边
	TArray<TPair<int64, int64>> AllEdges;
	const int64 NumPrims = GetNumPrim(VCI);
	
	for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
	{
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		for (int32 I = 0; I < PrimPoints.Num(); I++)
		{
			const int32 NextI = (I + 1) % PrimPoints.Num();
			AllEdges.Add(TPair<int64, int64>(PrimPoints[I], PrimPoints[NextI]));
		}
	}
	
	// 使用VexKit_Geometry::FindBoundaryLoops
	TArray<TArray<int64>> BoundaryLoops;
	VexKit_Geometry::FindBoundaryLoops(AllEdges, BoundaryLoops);
	return BoundaryLoops;
}

bool UVexKitNodePolyFill::ArePointsCoplanar(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices, double Tolerance)
{
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	if (PointIndices.Num() < 4) return true;
	
	// 收集点位置
	TArray<FVector> Positions;
	for (int64 PtIdx : PointIndices)
	{
		Positions.Add(GetP(VCI, PtIdx));
	}
	
	return VexKit_Geometry::ArePointsCoplanar(Positions, Tolerance);
}

FVector UVexKitNodePolyFill::CalculateCenter(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices)
{
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	TArray<FVector> Positions;
	for (int64 PtIdx : PointIndices)
	{
		Positions.Add(GetP(VCI, PtIdx));
	}
	return VexKit_Math::GetCenterPoint(Positions);
}

FVector UVexKitNodePolyFill::CalculateNormal(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices)
{
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	if (PointIndices.Num() < 3) return FVector::UpVector;
	
	TArray<FVector> Positions;
	for (int64 PtIdx : PointIndices)
	{
		Positions.Add(GetP(VCI, PtIdx));
	}
	return VexKit_Math::GetPrimNormal(Positions);
}

bool UVexKitNodePolyFill::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodePolyFillParameter& Parameter = InNode.Parameter.Get<FVexKitNodePolyFillParameter>();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		TArray<TArray<int64>> BoundaryLoops = FindBoundaryLoops(VCI);
		if (BoundaryLoops.Num() == 0) return;
		
		for (const TArray<int64>& Loop : BoundaryLoops)
		{
			if (Parameter.MaxHoleEdges > 0 && Loop.Num() > Parameter.MaxHoleEdges) continue;
			if (Parameter.bPlanarOnly && !ArePointsCoplanar(VCI, Loop, Parameter.PlanarTolerance)) continue;
			
			TArray<int64> PointIndices = Loop;
			if (Parameter.bReverseFace) Algo::Reverse(PointIndices);
			
			switch (Parameter.FillMode)
			{
			case EVexKitPolyFillMode::Single:
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, PointIndices);
				break;
				
			case EVexKitPolyFillMode::Fan:
				{
					FVector Center = CalculateCenter(VCI, PointIndices);
					int64 CenterPointIndex = Parameter.bCreateCenterPoint ? AddPoint(VCI, Center) : PointIndices[0];
					const int32 StartIdx = Parameter.bCreateCenterPoint ? 0 : 1;
					const int32 NumTris = Parameter.bCreateCenterPoint ? PointIndices.Num() : PointIndices.Num() - 2;
					for (int32 I = StartIdx; I < NumTris + StartIdx; I++)
					{
						const int32 NextI = (I + 1) % PointIndices.Num();
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {CenterPointIndex, PointIndices[I], PointIndices[NextI]});
					}
				}
				break;
				
			case EVexKitPolyFillMode::Triangulate:
				{
					TArray<int64> RemainingPoints = PointIndices;
					TArray<FVector> Positions;
					for (int64 PointIndex : RemainingPoints) Positions.Add(GetP(VCI, PointIndex));
					
					while (RemainingPoints.Num() > 3)
					{
						bool bFoundEar = false;
						for (int32 I = 0; I < RemainingPoints.Num(); I++)
						{
							const int32 PrevI = (I - 1 + RemainingPoints.Num()) % RemainingPoints.Num();
							const int32 NextI = (I + 1) % RemainingPoints.Num();
							const FVector& Prev = Positions[PrevI], &Curr = Positions[I], &Next = Positions[NextI];
							const FVector Cross = FVector::CrossProduct(Curr - Prev, Next - Curr);
							if (FVector::DotProduct(Cross, CalculateNormal(VCI, RemainingPoints)) < 0) continue;
							
							bool bPointInside = false;
							for (int32 J = 0; J < RemainingPoints.Num() && !bPointInside; J++)
							{
								if (J == PrevI || J == I || J == NextI) continue;
								const FVector& TestPoint = Positions[J];
								const FVector V0 = Next - Prev, V1 = Curr - Prev, V2 = TestPoint - Prev;
								const double Dot00 = FVector::DotProduct(V0, V0), Dot01 = FVector::DotProduct(V0, V1);
								const double Dot02 = FVector::DotProduct(V0, V2), Dot11 = FVector::DotProduct(V1, V1), Dot12 = FVector::DotProduct(V1, V2);
								const double InvDenom = 1.0 / (Dot00 * Dot11 - Dot01 * Dot01);
								const double U = (Dot11 * Dot02 - Dot01 * Dot12) * InvDenom, V = (Dot00 * Dot12 - Dot01 * Dot02) * InvDenom;
								if (U >= 0 && V >= 0 && U + V < 1) bPointInside = true;
							}
							
							if (!bPointInside)
							{
								AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {RemainingPoints[PrevI], RemainingPoints[I], RemainingPoints[NextI]});
								RemainingPoints.RemoveAt(I); Positions.RemoveAt(I);
								bFoundEar = true; break;
							}
						}
						if (!bFoundEar && RemainingPoints.Num() >= 3)
						{
							AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {RemainingPoints[0], RemainingPoints[1], RemainingPoints[2]});
							RemainingPoints.RemoveAt(1); Positions.RemoveAt(1);
						}
					}
					if (RemainingPoints.Num() == 3) AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, RemainingPoints);
				}
				break;
				
			case EVexKitPolyFillMode::QuadFan:
				{
					FVector Center = CalculateCenter(VCI, PointIndices);
					int64 CenterPointIndex = AddPoint(VCI, Center);
					TArray<FVector> Positions;
					for (int64 PointIndex : PointIndices) Positions.Add(GetP(VCI, PointIndex));
					TArray<int64> MidPointIndices;
					for (int32 I = 0; I < PointIndices.Num(); I++)
					{
						const int32 NextI = (I + 1) % PointIndices.Num();
						MidPointIndices.Add(AddPoint(VCI, (Positions[I] + Positions[NextI]) * 0.5));
					}
					for (int32 I = 0; I < PointIndices.Num(); I++)
					{
						const int32 PrevMidI = (I - 1 + PointIndices.Num()) % PointIndices.Num();
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {CenterPointIndex, MidPointIndices[PrevMidI], PointIndices[I], MidPointIndices[I]});
					}
				}
				break;
			}
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
