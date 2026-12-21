#include "VexKitNode/VexKitNodeGroupCreate.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

UE_DISABLE_OPTIMIZATION

bool UVexKitNodeGroupCreate::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupCreateParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;

	EVexKit_AttribOwner GroupOwner, ElemOwner;
	switch (Param.GroupType)
	{
	case EVexKit_GroupType::Points: GroupOwner = EVexKit_AttribOwner::POINT_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	case EVexKit_GroupType::Primitives: GroupOwner = EVexKit_AttribOwner::PRIMITIVE_GROUP; ElemOwner = EVexKit_AttribOwner::PRIMITIVE; break;
	case EVexKit_GroupType::Vertices: GroupOwner = EVexKit_AttribOwner::VERTEX_GROUP; ElemOwner = EVexKit_AttribOwner::VERTEX; break;
	default: GroupOwner = EVexKit_AttribOwner::EDGE_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	}

	Ctx.Wrangle(ElemOwner, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		FRandomStream Rand(Param.RandomSeed + VCI.SourceElem);
		int64 I = VCI.SourceElem;
		bool bIn = false;
		switch (Param.Mode)
		{
		case EVexKit_GroupCreateMode::ByBoundingBox: {
			FVector P = (Param.GroupType == EVexKit_GroupType::Primitives) ? VexKit_Utils::VexKit_Math::GetCenterPoint(GetP_Batch(VCI, GetPrimPoints(VCI, I))) : GetP(VCI, I);
			bIn = P.X >= Param.BoundsMin.X && P.X <= Param.BoundsMax.X && P.Y >= Param.BoundsMin.Y && P.Y <= Param.BoundsMax.Y && P.Z >= Param.BoundsMin.Z && P.Z <= Param.BoundsMax.Z;
		} break;
		case EVexKit_GroupCreateMode::ByNormal: {
			FVector N = (Param.GroupType == EVexKit_GroupType::Primitives) ? VexKit_Utils::VexKit_Math::GetPrimNormal(GetP_Batch(VCI, GetPrimPoints(VCI, I))) : GetPointAttrib<FVector>(VCI, TEXT("N"), I);
			bIn = VexKit_Utils::VexKit_Math::AngleBetweenVectors(N, Param.NormalDirection.GetSafeNormal()) <= FMath::DegreesToRadians(Param.NormalAngleThreshold);
		} break;
		case EVexKit_GroupCreateMode::Random: bIn = Rand.GetFraction() < Param.RandomRatio; break;
		case EVexKit_GroupCreateMode::ByRange: bIn = I >= Param.RangeStart && I <= Param.RangeEnd; break;
		case EVexKit_GroupCreateMode::ByAttribute: bIn = GetAttrib<double>(VCI, ElemOwner, *Param.AttributeName, I) >= Param.AttributeMin && GetAttrib<double>(VCI, ElemOwner, *Param.AttributeName, I) <= Param.AttributeMax; break;
		case EVexKit_GroupCreateMode::All: bIn = true; break;
		default: break;
		}
		SetAttrib(VCI, GroupOwner, *Param.GroupName, I, (Param.bInvert ? !bIn : bIn) ? 1LL : 0LL);
	});
	Ctx.Commit();

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}

UE_ENABLE_OPTIMIZATION
