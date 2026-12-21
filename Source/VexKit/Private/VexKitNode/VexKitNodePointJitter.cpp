#include "VexKitNode/VexKitNodePointJitter.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePointJitter::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodePointJitterParameter>();
	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;
	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
		int64 PtId = VCI.SourceElem;
		FRandomStream Rand(Param.Seed + PtId);
		FVector Offset(Rand.FRandRange(-1.0, 1.0) * Param.Scale.X, Rand.FRandRange(-1.0, 1.0) * Param.Scale.Y, Rand.FRandRange(-1.0, 1.0) * Param.Scale.Z);
		SetP(VCI, PtId, GetP(VCI, PtId) + Offset);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}