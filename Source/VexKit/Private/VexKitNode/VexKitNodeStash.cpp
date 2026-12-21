#include "VexKitNode/VexKitNodeStash.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeStash::Cook(FVexKitDataNode& InNode)
{
	auto& Param = InNode.Parameter.GetMutable<FVexKitNodeStashParameter>();
	
	if (Param.bLocked)
	{
		// 输出缓存的数据
		InNode.GeoInput.Outputs = {Param.StashedGeo};
	}
	else
	{
		// 更新缓存并输出
		InNode.GeoInput.CopyInputsToOutputs();
		if (InNode.GeoInput.Outputs.Num() > 0)
			Param.StashedGeo = InNode.GeoInput.Outputs[0];
		else
			Param.StashedGeo = FVexKit_Geo();
	}
	return true;
}
