#include "VexKitNode/VexKitNodeSplit.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSplit::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplitParameter>();

	if (InNode.GeoInput.Inputs.Num() == 0) { InNode.GeoInput.Outputs = {FVexKit_Geo(), FVexKit_Geo()}; return true; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	// 如果没有组，输出0是全部，输出1为空
	if (Param.Group.IsEmpty())
	{
		InNode.GeoInput.Outputs.SetNum(2);
		InNode.GeoInput.Outputs[0] = InNode.GeoInput.Inputs[0];
		InNode.GeoInput.Outputs[1] = FVexKit_Geo();
		return true;
	}

	// 收集匹配组的primitives
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	TSet<int64> MatchedPrims;
	FVexKit_SpinLock Lock;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		UE::TScopeLock ScopeLock(Lock);
		MatchedPrims.Add(VCI.SourceElem);
	});
	Ctx.Reset();

	// 输出0：匹配的prims
	FVexKit_Geo GeoMatched = InNode.GeoInput.Inputs[0];
	FVexKit_Geo GeoUnmatched = InNode.GeoInput.Inputs[0];

	// 删除不匹配的prims从GeoMatched
	Ctx.GeoInput.Outputs[0] = GeoMatched;
	Ctx.GroupPatternDatas.Empty();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		if (!MatchedPrims.Contains(VCI.SourceElem)) RemovePrim(VCI, VCI.SourceElem, true);
	});
	Ctx.Commit();
	GeoMatched = Ctx.GeoInput.Outputs[0];

	// 删除匹配的prims从GeoUnmatched
	Ctx.GeoInput.Outputs[0] = GeoUnmatched;
	Ctx.GeoInput.Inputs[0] = GeoUnmatched;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		if (MatchedPrims.Contains(VCI.SourceElem)) RemovePrim(VCI, VCI.SourceElem, true);
	});
	Ctx.Commit();
	GeoUnmatched = Ctx.GeoInput.Outputs[0];

	InNode.GeoInput.Outputs.SetNum(2);
	InNode.GeoInput.Outputs[0] = GeoMatched;
	InNode.GeoInput.Outputs[1] = GeoUnmatched;
	InNode.FetchLog(Ctx);
	return true;
}
