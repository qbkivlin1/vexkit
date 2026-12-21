#include "VexKitNode/VexKitNodeSwitchIf.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSwitchIf::Cook(FVexKitDataNode& InNode)
{
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSwitchIfParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Inputs.Num() == 0) { return true; }
	int32 Idx = Param.bCondition ? 0 : 1;
	if (Idx >= InNode.GeoInput.Inputs.Num()) Idx = InNode.GeoInput.Inputs.Num() - 1;
	InNode.GeoInput.Outputs[0] = InNode.GeoInput.Inputs[Idx];
	return true;
}
