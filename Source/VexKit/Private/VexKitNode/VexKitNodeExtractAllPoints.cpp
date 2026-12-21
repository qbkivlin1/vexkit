#include "VexKitNode/VexKitNodeExtractAllPoints.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeExtractAllPoints::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtractAllPointsParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 删除所有primitives
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		RemovePrim(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();

	// 如果指定了组且要删除非选中点
	if (!Param.Group.IsEmpty() && Param.bDeleteNonSelected)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		
		TSet<int64> SelectedPoints;
		FVexKit_SpinLock Lock;
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			UE::TScopeLock ScopeLock(Lock);
			SelectedPoints.Add(VCI.SourceElem);
		});
		Ctx.Reset();
		
		Ctx.GroupPatternDatas.Empty();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			if (!SelectedPoints.Contains(VCI.SourceElem))
				RemovePoint(VCI, VCI.SourceElem, false);
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
