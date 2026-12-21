#include "VexKitNode/VexKitNodePointGenerate.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodePointGenerate::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodePointGenerateParameter>();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (int32 I = 0; I < Param.NumberOfPoints; ++I) AddPoint(VCI, FVector::ZeroVector);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
