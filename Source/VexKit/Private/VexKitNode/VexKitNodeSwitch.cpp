#include "VexKitNode/VexKitNodeSwitch.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSwitch::Cook(FVexKitDataNode& InNode)
{
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSwitchParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Inputs.Num() == 0) { return true; }
	int32 Idx = FMath::Clamp(Param.SelectIndex, 0, InNode.GeoInput.Inputs.Num() - 1);
	InNode.GeoInput.Outputs[0] = InNode.GeoInput.Inputs[Idx];
	return true;
}
