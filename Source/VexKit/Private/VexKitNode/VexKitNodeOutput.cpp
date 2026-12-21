#include "VexKitNode/VexKitNodeOutput.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeOutput::Cook(FVexKitDataNode& InNode)
{
	InNode.GeoInput.CopyInputsToOutputs();
	return true;
}
