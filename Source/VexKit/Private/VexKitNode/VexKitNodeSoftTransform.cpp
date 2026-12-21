#include "VexKitNode/VexKitNodeSoftTransform.h"
#include "VexKitFunctionInternal.h"

namespace
{
	double CalcFalloff(double Dist, double Inner, double Outer, EVexKitFalloffType Type)
	{
		if (Dist <= Inner) return 1.0;
		if (Dist >= Outer) return 0.0;
		double T = (Dist - Inner) / (Outer - Inner);
		switch (Type)
		{
		case EVexKitFalloffType::Linear: return 1.0 - T;
		case EVexKitFalloffType::Smooth: return 1.0 - T * T * (3.0 - 2.0 * T);
		case EVexKitFalloffType::Quadratic: return 1.0 - T * T;
		case EVexKitFalloffType::Cubic: return 1.0 - T * T * T;
		case EVexKitFalloffType::Exponential: return FMath::Exp(-3.0 * T);
		default: return 1.0 - T;
		}
	}
}

bool UVexKitNodeSoftTransform::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSoftTransformParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		double Dist = FVector::Dist(Pos, Param.Center);
		double F = CalcFalloff(Dist, Param.InnerRadius, Param.OuterRadius, Param.FalloffType);
		
		if (F <= KINDA_SMALL_NUMBER) return;
		
		FVector Rel = Pos - Param.Center;
		Rel = Rel * FMath::Lerp(FVector::OneVector, Param.Scale, F);
		Rel = FQuat::Slerp(FQuat::Identity, Param.Rotation.Quaternion(), F).RotateVector(Rel);
		SetP(VCI, VCI.SourceElem, Rel + Param.Translation * F + Param.Center);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
