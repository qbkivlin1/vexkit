#include "VexKitNode/VexKitNodeBend.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeBend::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeBendParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	
	float AngleRad = FMath::DegreesToRadians(Param.Angle);
	FVector TwistAxis = Param.Direction.GetSafeNormal();
	FVector BendAxis = FVector::CrossProduct(TwistAxis, FVector(0,0,1)).GetSafeNormal(KINDA_SMALL_NUMBER, FVector(1,0,0));
	float HalfLen = Param.Length * 0.5f;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		FVector Rel = Pos - Param.Center;
		float Coord = FVector::DotProduct(Rel, TwistAxis);
		
		if (Coord >= -HalfLen && Coord <= HalfLen && Param.Length > KINDA_SMALL_NUMBER)
		{
			float Factor = (Coord + HalfLen) / Param.Length;
			FQuat Rot(BendAxis, AngleRad * Factor);
			SetP(VCI, VCI.SourceElem, Rot.RotateVector(Rel) + Param.Center);
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}