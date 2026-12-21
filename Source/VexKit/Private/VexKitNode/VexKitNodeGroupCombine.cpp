#include "VexKitNode/VexKitNodeGroupCombine.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGroupCombine::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupCombineParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (Param.DestinationGroup.IsEmpty() || Param.Rules.Num() == 0) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	if (Ctx.GeoInput.Outputs.Num() == 0) return true;

	EVexKit_AttribOwner GroupOwner, ElemOwner;
	switch (Param.GroupType)
	{
	case EVexKit_GroupType::Points: GroupOwner = EVexKit_AttribOwner::POINT_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	case EVexKit_GroupType::Primitives: GroupOwner = EVexKit_AttribOwner::PRIMITIVE_GROUP; ElemOwner = EVexKit_AttribOwner::PRIMITIVE; break;
	case EVexKit_GroupType::Vertices: GroupOwner = EVexKit_AttribOwner::VERTEX_GROUP; ElemOwner = EVexKit_AttribOwner::VERTEX; break;
	default: GroupOwner = EVexKit_AttribOwner::EDGE_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	}

	Ctx.Wrangle(ElemOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		bool bResult = false;
		bool bFirst = true;

		for (const auto& Rule : Param.Rules)
		{
			if (Rule.SourceGroup.IsEmpty()) continue;
			int64 SrcVal = GetAttrib<int64>(VCI, GroupOwner, Rule.SourceGroup, I);
			bool bInSrc = SrcVal != 0;

			switch (Rule.Operation)
			{
			case EVexKit_GroupCombineOp::Equals: bResult = bInSrc; break;
			case EVexKit_GroupCombineOp::EqualsAllBut: bResult = !bInSrc; break;
			case EVexKit_GroupCombineOp::Union: bResult = bFirst ? bInSrc : (bResult || bInSrc); break;
			case EVexKit_GroupCombineOp::Intersect: bResult = bFirst ? bInSrc : (bResult && bInSrc); break;
			case EVexKit_GroupCombineOp::Subtract: bResult = bFirst ? bInSrc : (bResult && !bInSrc); break;
			}
			bFirst = false;
		}
		SetGroup(VCI, GroupOwner, Param.DestinationGroup, I, bResult ? 1LL : 0LL);
	});
	Ctx.Commit();

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
