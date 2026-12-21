#include "VexKitNode/VexKitNodeCopy.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeCopy::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCopyParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_Geo OutGeo;
	FTransform AccumTransform = FTransform::Identity;
	
	for (int32 I = 0; I < Param.TotalNumber; I++)
	{
		FVexKit_VexContext Ctx;
		Ctx.GeoInput = InNode.GeoInput;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
			int64 PtId = VCI.SourceElem;
			SetP(VCI, PtId, AccumTransform.TransformPosition(GetP(VCI, PtId)));
		});
		Ctx.Commit();
		InNode.FetchLog(Ctx);
		for (FVexKit_Geo& CopyGeo : Ctx.GeoInput.Outputs) OutGeo.Merge(CopyGeo);
		AccumTransform = Param.Transform * AccumTransform;
	}
	InNode.GeoInput.Outputs = {OutGeo};
	return true;
}
