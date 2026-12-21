#include "VexKitNode/VexKitNodeAttribSwap.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribSwap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribSwapParameter>();

	if(!Param.bEnable) { InNode.GeoInput.CopyInputsToOutputs(); return true; }
	if(Param.SourceAttribute.IsEmpty() || Param.DestinationAttribute.IsEmpty()) { InNode.Log += TEXT("Source and destination attribute names cannot be empty\n"); return false; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_Attribute* SrcAttrib = Geo.GetAttrib(AttribOwner, FName(*Param.SourceAttribute));
	if(!SrcAttrib) { InNode.Log += FString::Printf(TEXT("Source attribute '%s' not found\n"), *Param.SourceAttribute); return false; }
	const FVexKit_TypeTermBase SrcType = SrcAttrib->TypeTermBase;

	auto SwapOrCopy = [&](FVexKit_VexContextInstance& VCI, int64 ElemNum, bool bSwap) {
		#define SWAP_ATTRIB(T) { T Src = GetAttrib<T>(VCI, AttribOwner, Param.SourceAttribute, ElemNum); \
			if(bSwap) { T Dst = GetAttrib<T>(VCI, AttribOwner, Param.DestinationAttribute, ElemNum); SetAttrib<T>(VCI, AttribOwner, Param.SourceAttribute, ElemNum, Dst); } \
			SetAttrib<T>(VCI, AttribOwner, Param.DestinationAttribute, ElemNum, Src); }
		if(SrcType == VexKit_Static::TypeTermBase::Float0) SWAP_ATTRIB(double)
		else if(SrcType == VexKit_Static::TypeTermBase::Int0) SWAP_ATTRIB(int64)
		else if(SrcType == VexKit_Static::TypeTermBase::Vec20) SWAP_ATTRIB(FVector2D)
		else if(SrcType == VexKit_Static::TypeTermBase::Vec30) SWAP_ATTRIB(FVector)
		else if(SrcType == VexKit_Static::TypeTermBase::Vec40) SWAP_ATTRIB(FVector4)
		else if(SrcType == VexKit_Static::TypeTermBase::String0) SWAP_ATTRIB(FString)
		else if(SrcType == VexKit_Static::TypeTermBase::Mat20) SWAP_ATTRIB(FVexKit_Mat2)
		else if(SrcType == VexKit_Static::TypeTermBase::Mat30) SWAP_ATTRIB(FVexKit_Mat3)
		else if(SrcType == VexKit_Static::TypeTermBase::Mat40) SWAP_ATTRIB(FMatrix)
		else if(SrcType == VexKit_Static::TypeTermBase::Dict0) SWAP_ATTRIB(FVexKit_Dict)
		#undef SWAP_ATTRIB
	};

	switch(Param.Method) {
	case EVexKit_AttribSwapMethod::SWAP: {
		FVexKit_Attribute* DstAttrib = Geo.GetAttrib(AttribOwner, FName(*Param.DestinationAttribute));
		if(!DstAttrib) { InNode.Log += FString::Printf(TEXT("Destination attribute '%s' not found for swap\n"), *Param.DestinationAttribute); return false; }
		if(SrcType != DstAttrib->TypeTermBase && !Param.bTypeCast) { InNode.Log += TEXT("Attribute types don't match. Enable Type Cast to convert.\n"); return false; }
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) { SwapOrCopy(VCI, VCI.SourceElem, true); });
	} break;
	case EVexKit_AttribSwapMethod::COPY:
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) { SwapOrCopy(VCI, VCI.SourceElem, false); });
		break;
	case EVexKit_AttribSwapMethod::MOVE:
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) { SwapOrCopy(VCI, VCI.SourceElem, false); if(VCI.SourceElem == 0) RemoveAttrib(VCI, AttribOwner, Param.SourceAttribute); });
		break;
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
