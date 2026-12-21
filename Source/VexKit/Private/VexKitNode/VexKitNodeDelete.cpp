#include "VexKitNode/VexKitNodeDelete.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeDelete::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeDeleteParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	TSet<int64> ToDelete;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable {
		FRandomStream Rand(Param.RandomSeed);
		int64 NumElems = (Param.Target == EVexKit_DeleteTarget::Points) ? GetNumPoint(VCI) : GetNumPrim(VCI);
		
		for (int64 I = 0; I < NumElems; I++)
		{
			bool bMatch = false;
			switch (Param.Mode)
			{
			case EVexKit_DeleteMode::ByGroup: {
				EVexKit_AttribOwner GroupOwner = (Param.Target == EVexKit_DeleteTarget::Points) ? EVexKit_AttribOwner::POINT_GROUP : EVexKit_AttribOwner::PRIMITIVE_GROUP;
				bMatch = GetAttrib<int64>(VCI, GroupOwner, *Param.GroupName, I) != 0;
			} break;
			case EVexKit_DeleteMode::ByBoundingBox: {
				FVector Pos = FVector::Zero();
				if (Param.Target == EVexKit_DeleteTarget::Points) Pos = GetP(VCI, I);
				else { TArray<int64> Pts = GetPrimPoints(VCI, I); if (Pts.Num()) { FVector Sum = FVector::ZeroVector; for (int64 Pt : Pts) Sum += GetP(VCI, Pt); Pos = Sum / Pts.Num(); } }
				bMatch = Pos.X >= Param.BoundsMin.X && Pos.X <= Param.BoundsMax.X && Pos.Y >= Param.BoundsMin.Y && Pos.Y <= Param.BoundsMax.Y && Pos.Z >= Param.BoundsMin.Z && Pos.Z <= Param.BoundsMax.Z;
			} break;
			case EVexKit_DeleteMode::ByNormal: {
				FVector N = FVector::ZeroVector;
				if (Param.Target == EVexKit_DeleteTarget::Points) N = GetPointAttrib<FVector>(VCI, TEXT("N"), I);
				else { TArray<int64> Pts = GetPrimPoints(VCI, I); if (Pts.Num() >= 3) N = FVector::CrossProduct(GetP(VCI, Pts[1]) - GetP(VCI, Pts[0]), GetP(VCI, Pts[2]) - GetP(VCI, Pts[0])).GetSafeNormal(); }
				double Angle = VexKit_Utils::VexKit_Math::AngleBetweenVectors(N, Param.NormalDirection.GetSafeNormal());
				bMatch = Angle <= FMath::DegreesToRadians(Param.NormalAngleThreshold);
			} break;
			case EVexKit_DeleteMode::Random: bMatch = Rand.GetFraction() < Param.RandomRatio; break;
			case EVexKit_DeleteMode::ByRange: bMatch = I >= Param.RangeStart && I <= Param.RangeEnd; break;
			default: break;
			}
			if ((Param.Operation == EVexKit_DeleteOperation::DeleteMatching) ? bMatch : !bMatch) ToDelete.Add(I);
		}
	});
	Ctx.Commit();
	
	if (ToDelete.Num() > 0)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		if (Param.Target == EVexKit_DeleteTarget::Points)
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable { if (ToDelete.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem); });
		else
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable { if (ToDelete.Contains(VCI.SourceElem)) RemovePrim(VCI, VCI.SourceElem, Param.bDeleteUnusedPoints); });
		Ctx.Commit();
	}
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
