#include "VexKitNode/VexKitNodeAttribCopy.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribCopy::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribCopyParameter>();

	if(InNode.GeoInput.Inputs.Num() < 2) { InNode.Log += TEXT("AttribCopy requires two inputs\n"); return false; }
	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }
	if(!Param.bCopyData) { return true; } // No-op if copy disabled

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVexKit_Geo& SrcGeo = Ctx.GeoInput.Inputs[1];
	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	TArray<FString> AttribNames;
	Param.AttributeName.ParseIntoArray(AttribNames, TEXT(" "), true);

	// Filter P attribute
	if(!Param.bAllowPAttribute) AttribNames.RemoveAll([](const FString& N) { return N.Equals(TEXT("P"), ESearchCase::IgnoreCase); });

	TArray<FVexKit_GroupPatternData> DstGroupPatternDatas;
	if(!ParseGroup(Param.DestinationGroup, DstGroupPatternDatas, InNode.Log)) return false;
	Ctx.GroupPatternDatas = DstGroupPatternDatas;

	int64 SrcNum = SrcGeo.GetNumPoint();
	if(AttribOwner == EVexKit_AttribOwner::VERTEX) SrcNum = SrcGeo.GetNumVertex();
	else if(AttribOwner == EVexKit_AttribOwner::PRIMITIVE) SrcNum = SrcGeo.GetNumPrim();
	else if(AttribOwner == EVexKit_AttribOwner::GLOBAL) SrcNum = 1;

	FString DstAttribName;
	auto CopyAttribByType = [&](FVexKit_VexContextInstance& VCI, const FString& SrcAttribName, int64 SrcIdx, int64 DstIdx) {
		const FString& OutName = Param.bUseNewName && !Param.NewName.IsEmpty() ? Param.NewName : SrcAttribName;
		const FVexKit_TypeTermBase& Type = GetAttribType(VCI, AttribOwner, SrcAttribName, 1);
		if(Type.Type == EVexKit_VarType::VOID) return;
		if(Type == VexKit_Static::TypeTermBase::Int0) SetAttrib<int64>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<int64>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Float0) SetAttrib<double>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<double>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Vec20) SetAttrib<FVector2D>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVector2D>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Vec30) SetAttrib<FVector>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVector>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Vec40) SetAttrib<FVector4>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVector4>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::String0) SetAttrib<FString>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FString>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Mat20) SetAttrib<FVexKit_Mat2>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVexKit_Mat2>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Mat30) SetAttrib<FVexKit_Mat3>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVexKit_Mat3>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Mat40) SetAttrib<FMatrix>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FMatrix>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
		else if(Type == VexKit_Static::TypeTermBase::Dict0) SetAttrib<FVexKit_Dict>(VCI, AttribOwner, OutName, DstIdx, GetAttrib<FVexKit_Dict>(VCI, AttribOwner, SrcAttribName, SrcIdx, 1));
	};

	if(Param.MatchMode == EVexKit_AttribCopyMatchMode::NONE)
	{
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
			int64 DstIdx = VCI.SourceElem, SrcIdx = DstIdx;
			if(SrcIdx >= SrcNum) return;
			for(const FString& AttribName : AttribNames) CopyAttribByType(VCI, AttribName, SrcIdx, DstIdx);
		});
	}
	else if(Param.MatchMode == EVexKit_AttribCopyMatchMode::TO_ELEMENT)
	{
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
			int64 DstIdx = VCI.SourceElem;
			int64 SrcIdx = GetAttrib<int64>(VCI, AttribOwner, Param.AttributeToMatch, DstIdx);
			if(SrcIdx < 0 || SrcIdx >= SrcNum) return;
			for(const FString& AttribName : AttribNames) CopyAttribByType(VCI, AttribName, SrcIdx, DstIdx);
		});
	}
	else // BY_VALUES
	{
		FVexKit_Attribute* MatchAttrib = SrcGeo.GetAttrib(AttribOwner, FName(*Param.AttributeToMatch));
		if(!MatchAttrib) { InNode.Log += FString::Printf(TEXT("Match attribute '%s' not found in source\n"), *Param.AttributeToMatch); return false; }

		TMap<int64, int64> SrcValueToIndex;
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
			int64 I = VCI.SourceElem;
			if(I < SrcNum) SrcValueToIndex.Add(GetAttrib<int64>(VCI, AttribOwner, Param.AttributeToMatch, I, 1), I);
		});
		Ctx.Reset();

		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
			int64 DstIdx = VCI.SourceElem;
			int64 MatchValue = GetAttrib<int64>(VCI, AttribOwner, Param.AttributeToMatch, DstIdx);
			int64* SrcIdxPtr = SrcValueToIndex.Find(MatchValue);
			if(!SrcIdxPtr) return;
			for(const FString& AttribName : AttribNames) CopyAttribByType(VCI, AttribName, *SrcIdxPtr, DstIdx);
		});
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
