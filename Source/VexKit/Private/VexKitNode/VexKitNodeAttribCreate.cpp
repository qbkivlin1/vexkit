#include "VexKitNode/VexKitNodeAttribCreate.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribCreate::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribCreateParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// Check existing attribute
	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	bool bAttribExists = Geo.GetAttrib(Owner, FName(*Param.AttributeName)) != nullptr;
	if(bAttribExists)
	{
		switch(Param.ExistingName)
		{
		case EVexKit_ExistingAttribAction::ERROR:
			InNode.Log += FString::Printf(TEXT("Attribute '%s' already exists\n"), *Param.AttributeName);
			return false;
		case EVexKit_ExistingAttribAction::WARNING:
			InNode.Log += FString::Printf(TEXT("Warning: Attribute '%s' already exists, overwriting values\n"), *Param.AttributeName);
			break;
		case EVexKit_ExistingAttribAction::REPLACE:
		case EVexKit_ExistingAttribAction::USE_BETTER:
			break;
		}
	}

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		switch (Param.AttributeType)
		{
		case EVexKit_AttribValueType::INTEGER: SetAttrib<int64>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.IntegerValue : Param.DefaultInt); break;
		case EVexKit_AttribValueType::FLOAT: SetAttrib<double>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.FloatValue : Param.DefaultFloat); break;
		case EVexKit_AttribValueType::VECTOR2: SetAttrib<FVector2D>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.Vector2Value : FVector2D::ZeroVector); break;
		case EVexKit_AttribValueType::VECTOR3: SetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.Vector3Value : FVector::ZeroVector); break;
		case EVexKit_AttribValueType::VECTOR4: SetAttrib<FVector4>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.Vector4Value : FVector4(0,0,0,0)); break;
		case EVexKit_AttribValueType::STRING: SetAttrib<FString>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Param.bWriteValues ? Param.StringValue : Param.DefaultString); break;
		case EVexKit_AttribValueType::MATRIX2: SetAttrib<FVexKit_Mat2>(VCI, Owner, Param.AttributeName, VCI.SourceElem, FVexKit_Mat2()); break;
		case EVexKit_AttribValueType::MATRIX3: SetAttrib<FVexKit_Mat3>(VCI, Owner, Param.AttributeName, VCI.SourceElem, FVexKit_Mat3()); break;
		case EVexKit_AttribValueType::MATRIX4: SetAttrib<FMatrix>(VCI, Owner, Param.AttributeName, VCI.SourceElem, FMatrix::Identity); break;
		case EVexKit_AttribValueType::DICT: SetAttrib<FVexKit_Dict>(VCI, Owner, Param.AttributeName, VCI.SourceElem, FVexKit_Dict()); break;
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
