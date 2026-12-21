#include "VexKitNode/VexKitNodeBlast.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeBlast::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeBlastParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if (Param.Group.IsEmpty()) return true;

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	if (Param.bRecomputeNormal)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.GroupPatternDatas = Patterns;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			SetPrimAttrib(VCI, TEXT("N"), VCI.SourceElem, VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts)));
		});
		Ctx.Commit();
	}

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.GroupPatternDatas = Patterns;
	Ctx.bInvertGroupPattern = Param.bDeleteNonSelected;
	Ctx.Wrangle(static_cast<EVexKit_AttribOwner>(Param.RunOver), [&](FVexKit_VexContextInstance& VCI)
	{
		switch (Param.RunOver)
		{
		case EVexKit_AttributeClass::VERTEX: RemoveVertex(VCI, VCI.SourceElem); break;
		case EVexKit_AttributeClass::POINT: RemovePoint(VCI, VCI.SourceElem); break;
		case EVexKit_AttributeClass::PRIMITIVE: RemovePrim(VCI, VCI.SourceElem); break;
		default: break;
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
