#include "VexKitNode/VexKitNodeTriangulate2D.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeTriangulate2D::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeTriangulate2DParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.PointGroup.IsEmpty() && !ParseGroup(Param.PointGroup, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	struct FPolyData { int64 PrimId; TArray<int64> Points; TArray<FVector> Positions; };
	TArray<FPolyData> Polys;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;
		FPolyData Data;
		Data.PrimId = VCI.SourceElem;
		Data.Points = GetPrimPoints(VCI, VCI.SourceElem);
		if (Data.Points.Num() < 3) return;
		Data.Positions = GetP_Batch(VCI, Data.Points);
		UE::TScopeLock ScopeLock(Lock);
		Polys.Add(MoveTemp(Data));
	});
	Ctx.Reset();

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FPolyData& Poly : Polys)
		{
			if (Poly.Points.Num() <= 3)
			{
				if (!Param.bKeepPrimitives && Poly.Points.Num() == 3) continue;
				continue;
			}

			FVector PlaneNormal, PlaneU, PlaneV;
			FVector Center = VexKit_Math::GetCenterPoint(Poly.Positions);

			if (Param.Positions2D == EVexKitTriangulate2DPositions::FIT_PLANE)
			{
				PlaneNormal = VexKit_Math::GetPrimNormal(Poly.Positions);
				if (PlaneNormal.IsNearlyZero()) PlaneNormal = FVector::UpVector;
				PlaneU = FVector::CrossProduct(PlaneNormal, FVector::UpVector);
				if (PlaneU.IsNearlyZero()) PlaneU = FVector::CrossProduct(PlaneNormal, FVector::ForwardVector);
				PlaneU.Normalize();
				PlaneV = FVector::CrossProduct(PlaneNormal, PlaneU).GetSafeNormal();
			}
			else if (Param.Positions2D == EVexKitTriangulate2DPositions::SELECT_PROJECTION_PLANE)
			{
				PlaneNormal = Param.Direction.GetSafeNormal();
				if (PlaneNormal.IsNearlyZero()) PlaneNormal = FVector::UpVector;
				PlaneU = FVector::CrossProduct(PlaneNormal, FVector::UpVector);
				if (PlaneU.IsNearlyZero()) PlaneU = FVector::CrossProduct(PlaneNormal, FVector::ForwardVector);
				PlaneU.Normalize();
				PlaneV = FVector::CrossProduct(PlaneNormal, PlaneU).GetSafeNormal();
				Center = Param.Origin;
			}
			else
			{
				PlaneU = FVector::ForwardVector; PlaneV = FVector::RightVector;
			}

			TArray<FVector> Positions2D;
			TArray<int64> LocalIndices;
			for (int32 I = 0; I < Poly.Positions.Num(); I++)
			{
				FVector Rel = Poly.Positions[I] - Center;
				Positions2D.Add(FVector(FVector::DotProduct(Rel, PlaneU), FVector::DotProduct(Rel, PlaneV), 0));
				LocalIndices.Add(I);
			}

			TArray<int64> TriIndices;
			FVector Normal;
			if (!VexKit_Geometry::Triangulate(Positions2D, LocalIndices, Normal, TriIndices)) continue;

			for (int32 I = 0; I < TriIndices.Num(); I += 3)
			{
				TArray<int64> TriPts = { Poly.Points[TriIndices[I]], Poly.Points[TriIndices[I + 1]], Poly.Points[TriIndices[I + 2]] };
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, TriPts);
			}
			RemovePrim(VCI, Poly.PrimId, false);
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
