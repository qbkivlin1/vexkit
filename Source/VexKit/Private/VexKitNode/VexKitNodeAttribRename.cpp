#include "VexKitNode/VexKitNodeAttribRename.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribRename::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribRenameParameter>();

	if(Param.OriginalName.IsEmpty() || Param.NewName.IsEmpty()) { InNode.Log += TEXT("Original and new attribute names cannot be empty\n"); return false; }
	if(Param.OriginalName == Param.NewName) { InNode.GeoInput.CopyInputsToOutputs(); return true; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);
	FVexKit_Attribute* SrcAttrib = Geo.GetAttrib(AttribOwner, FName(*Param.OriginalName));
	if(!SrcAttrib) { InNode.Log += FString::Printf(TEXT("Attribute '%s' not found\n"), *Param.OriginalName); return false; }

	const FVexKit_TypeTermBase SrcType = SrcAttrib->TypeTermBase;

	auto CopyAttrib = [&](FVexKit_VexContextInstance& VCI, int64 ElemNum) {
		if(SrcType == VexKit_Static::TypeTermBase::Float0) SetAttrib<double>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<double>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Int0) SetAttrib<int64>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<int64>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec20) SetAttrib<FVector2D>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVector2D>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec30) SetAttrib<FVector>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVector>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec40) SetAttrib<FVector4>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVector4>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::String0) SetAttrib<FString>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FString>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Mat20) SetAttrib<FVexKit_Mat2>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVexKit_Mat2>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Mat30) SetAttrib<FVexKit_Mat3>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVexKit_Mat3>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Mat40) SetAttrib<FMatrix>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FMatrix>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Dict0) SetAttrib<FVexKit_Dict>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<FVexKit_Dict>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Float1) SetAttrib<TArray<double>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<double>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Int1) SetAttrib<TArray<int64>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<int64>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec21) SetAttrib<TArray<FVector2D>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<FVector2D>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec31) SetAttrib<TArray<FVector>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<FVector>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::Vec41) SetAttrib<TArray<FVector4>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<FVector4>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
		else if(SrcType == VexKit_Static::TypeTermBase::String1) SetAttrib<TArray<FString>>(VCI, AttribOwner, Param.NewName, ElemNum, GetAttrib<TArray<FString>>(VCI, AttribOwner, Param.OriginalName, ElemNum));
	};

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 ElemNum = VCI.SourceElem;
		CopyAttrib(VCI, ElemNum);
		if(ElemNum == 0) RemoveAttrib(VCI, AttribOwner, Param.OriginalName);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
