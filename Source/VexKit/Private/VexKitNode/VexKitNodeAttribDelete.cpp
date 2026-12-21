#include "VexKitNode/VexKitNodeAttribDelete.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribDelete::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribDeleteParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if (Ctx.GeoInput.Outputs.Num() == 0) return true;

	auto RemoveAttribs = [&](FVexKit_VexContextInstance& VCI, const FString& Names, EVexKit_AttribOwner Owner)
	{
		if (Names.IsEmpty()) return;
		for (const FString& Name : ParseAttributeNames(Names)) RemoveAttrib(VCI, Owner, Name);
	};

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		if (Param.DeleteType == EVexKit_AttribDeleteType::ATTRIBUTE)
		{
			RemoveAttribs(VCI, Param.PointAttributes, EVexKit_AttribOwner::POINT);
			RemoveAttribs(VCI, Param.VertexAttributes, EVexKit_AttribOwner::VERTEX);
			RemoveAttribs(VCI, Param.PrimitiveAttributes, EVexKit_AttribOwner::PRIMITIVE);
			RemoveAttribs(VCI, Param.DetailAttributes, EVexKit_AttribOwner::GLOBAL);
		}
		else
		{
			RemoveAttribs(VCI, Param.PointGroups, EVexKit_AttribOwner::POINT_GROUP);
			RemoveAttribs(VCI, Param.VertexGroups, EVexKit_AttribOwner::VERTEX_GROUP);
			RemoveAttribs(VCI, Param.PrimitiveGroups, EVexKit_AttribOwner::PRIMITIVE_GROUP);
			RemoveAttribs(VCI, Param.EdgeGroups, EVexKit_AttribOwner::EDGE_GROUP);
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

TArray<FString> UVexKitNodeAttribDelete::ParseAttributeNames(const FString& InNames)
{
	TArray<FString> Result;
	InNames.ParseIntoArray(Result, TEXT(" "), true);
	return Result;
}
