#include "VexKitNode/VexKitNodeXform.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeXform::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeXformParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	
	FVector FinalScale = Param.bUniformScale ? FVector(Param.Scale.X) : Param.Scale;
	FTransform Xform(Param.Rotate.Quaternion(), Param.Translate, FinalScale);
	
	if (!Param.Pivot.IsNearlyZero())
	{
		FTransform ToPivot(FQuat::Identity, -Param.Pivot);
		FTransform FromPivot(FQuat::Identity, Param.Pivot);
		Xform = FromPivot * Xform * ToPivot;
	}

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		SetP(VCI, VCI.SourceElem, Xform.TransformPosition(GetP(VCI, VCI.SourceElem)));
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}