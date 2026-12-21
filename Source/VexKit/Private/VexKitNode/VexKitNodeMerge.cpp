#include "VexKitNode/VexKitNodeMerge.h"
#include "VexKitType.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeMerge::Cook(FVexKitDataNode& InNode)
{
	const auto& Param = InNode.Parameter.Get<FVexKitNodeMergeParameter>();
	if (InNode.GeoInput.Inputs.Num() == 0) { InNode.GeoInput.Outputs = {FVexKit_Geo()}; return true; }
	if (InNode.GeoInput.Inputs.Num() == 1) { InNode.GeoInput.Outputs = {InNode.GeoInput.Inputs[0]}; return true; }
	FVexKit_Geo OutGeo;
	for (auto& Geo : InNode.GeoInput.Inputs) OutGeo.Merge(Geo);
	InNode.GeoInput.Outputs = {OutGeo};
	return true;
}