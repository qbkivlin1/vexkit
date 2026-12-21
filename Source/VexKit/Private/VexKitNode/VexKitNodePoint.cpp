#include "VexKitNode/VexKitNodePoint.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodePoint::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodePointParameter>();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		AddPoint(VCI, Param.Position);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
