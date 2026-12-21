#include "VexKitNode/VexKitNodeEdit.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeEdit::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeEditParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	
	for (const auto& Command : Param.Commands)
	{
		const auto* CmdPtr = Command.GetPtr<FVexKit_NodeEditCommand>();
		if (!CmdPtr) continue;
		FVexKit_VexContext Ctx;
		Ctx.GeoInput.Inputs = InNode.GeoInput.Outputs;
		Ctx.GeoInput.Outputs = InNode.GeoInput.Outputs;
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
			switch (CmdPtr->CmdType)
			{
			case EVexKit_NodeEditCmdType::AddPoint:
				for (const auto& Pt : static_cast<const FVexKit_NodeEditCommand_AddPoint*>(CmdPtr)->Points) AddPoint(VCI, Pt);
				break;
			case EVexKit_NodeEditCmdType::RemovePoint:
				for (const auto& Idx : static_cast<const FVexKit_NodeEditCommand_RemovePoint*>(CmdPtr)->PointIndices) RemovePoint(VCI, Idx, true);
				break;
			case EVexKit_NodeEditCmdType::AddPrim:
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, static_cast<const FVexKit_NodeEditCommand_AddPrim*>(CmdPtr)->PointIndices);
				break;
			case EVexKit_NodeEditCmdType::RemovePrim:
				for (const auto& Idx : static_cast<const FVexKit_NodeEditCommand_RemovePrim*>(CmdPtr)->PrimIndices) RemovePrim(VCI, Idx, true);
				break;
			default: break;
			}
		});
		Ctx.Commit();
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		InNode.FetchLog(Ctx);
	}
	return true;
}
