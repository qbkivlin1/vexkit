#include "VexKitNode/VexKitNodeCopyAndTransform.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeCopyAndTransform::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCopyAndTransformParameter>();

	if (InNode.GeoInput.Inputs.Num() == 0) { InNode.GeoInput.Outputs = {FVexKit_Geo()}; return true; }

	FVexKit_Geo OutGeo;
	FTransform AccumTransform = FTransform::Identity;

	for (int32 I = 0; I < Param.TotalNumber; I++)
	{
		FVexKit_VexContext Ctx;
		Ctx.GeoInput = InNode.GeoInput;
		Ctx.GeoInput.CopyInputsToOutputs();

		FTransform CurrentTransform = AccumTransform;
		int32 CopyNum = I;

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			SetP(VCI, VCI.SourceElem, CurrentTransform.TransformPosition(GetP(VCI, VCI.SourceElem)));
		});
		
		if (Param.bAddCopyAttribute)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
				SetPointAttrib(VCI, TEXT("copynum"), VCI.SourceElem, static_cast<int64>(CopyNum));
			});
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
				SetPrimAttrib(VCI, TEXT("copynum"), VCI.SourceElem, static_cast<int64>(CopyNum));
			});
		}
		Ctx.Commit();

		if (Param.bMerge)
		{
			for (FVexKit_Geo& CopyGeo : Ctx.GeoInput.Outputs) OutGeo.Merge(CopyGeo);
		}
		else if (I == Param.TotalNumber - 1)
		{
			OutGeo = Ctx.GeoInput.Outputs[0];
		}

		AccumTransform = Param.Transform * AccumTransform;
		InNode.FetchLog(Ctx);
	}

	InNode.GeoInput.Outputs = {OutGeo};
	return true;
}
