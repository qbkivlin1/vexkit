#include "VexKitNode/VexKitNodePeak.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodePeak::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodePeakParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector N = Param.bUsePointNormals ? GetPointAttrib<FVector>(VCI, TEXT("N"), VCI.SourceElem) : FVector::ZeroVector;
		if (N.IsNearlyZero()) N = FVector(0, 0, 1);
		else N.Normalize();
		SetP(VCI, VCI.SourceElem, GetP(VCI, VCI.SourceElem) + N * Param.Distance);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
