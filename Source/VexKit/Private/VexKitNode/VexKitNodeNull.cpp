#include "VexKitNode/VexKitNodeNull.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeNull::Cook(FVexKitDataNode& InNode)
{
	InNode.GeoInput.CopyInputsToOutputs();
	return true;
}
