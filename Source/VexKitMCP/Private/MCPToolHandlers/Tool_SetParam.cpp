// Tool: vexkit_set_param
#include "MCPToolCommon.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "UObject/SavePackage.h"

FVexKitMCP_SetParamResponse Handle_SetParam(const FVexKitMCP_SetParamParams& P)
{
    FVexKitMCP_SetParamResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }

    auto* Node = VexKitMCPHelpers::FindNode(Asset, P.NodeId);
    if (!Node) { R.SetError(FString::Printf(TEXT("Node not found: %s"), *P.NodeId)); return R; }

    UScriptStruct* ParamStruct = Node->Klass ? Cast<UVexKitNodeBase>(Node->Klass->GetDefaultObject())->GetParameterType() : nullptr;
    if (!ParamStruct) { R.SetError(TEXT("No parameter struct")); return R; }

    void* Data = Node->Parameter.GetMutableMemory();
    FProperty* Prop = ParamStruct->FindPropertyByName(*P.ParamName);
    if (!Prop) { R.SetError(FString::Printf(TEXT("Param not found: %s"), *P.ParamName)); return R; }

    bool bOk = false; const FString& V = P.Value;
    if (auto* StrP = CastField<FStrProperty>(Prop)) { StrP->SetPropertyValue_InContainer(Data, V); bOk = true; }
    else if (auto* BoolP = CastField<FBoolProperty>(Prop)) { BoolP->SetPropertyValue_InContainer(Data, V.Equals(TEXT("true"), ESearchCase::IgnoreCase) || V == TEXT("1")); bOk = true; }
    else if (auto* IntP = CastField<FIntProperty>(Prop)) { IntP->SetPropertyValue_InContainer(Data, FCString::Atoi(*V)); bOk = true; }
    else if (auto* Int64P = CastField<FInt64Property>(Prop)) { Int64P->SetPropertyValue_InContainer(Data, FCString::Atoi64(*V)); bOk = true; }
    else if (auto* FloatP = CastField<FFloatProperty>(Prop)) { FloatP->SetPropertyValue_InContainer(Data, FCString::Atof(*V)); bOk = true; }
    else if (auto* DoubleP = CastField<FDoubleProperty>(Prop)) { DoubleP->SetPropertyValue_InContainer(Data, FCString::Atod(*V)); bOk = true; }
    else if (auto* EnumP = CastField<FEnumProperty>(Prop)) { if (auto* E = EnumP->GetEnum()) { int64 EV = E->GetValueByNameString(V); if (EV == INDEX_NONE) EV = FCString::Atoi64(*V); if (auto* U = EnumP->GetUnderlyingProperty()) { U->SetIntPropertyValue(EnumP->ContainerPtrToValuePtr<void>(Data), EV); bOk = true; } } }
    else if (auto* ByteP = CastField<FByteProperty>(Prop)) { if (ByteP->Enum) { int64 EV = ByteP->Enum->GetValueByNameString(V); if (EV == INDEX_NONE) EV = FCString::Atoi64(*V); ByteP->SetPropertyValue_InContainer(Data, (uint8)EV); } else ByteP->SetPropertyValue_InContainer(Data, (uint8)FCString::Atoi(*V)); bOk = true; }
    else if (auto* StructP = CastField<FStructProperty>(Prop)) {
        if (StructP->Struct == TBaseStructure<FVector>::Get()) {
            TArray<FString> Parts; V.ParseIntoArray(Parts, TEXT(","));
            if (Parts.Num() >= 3) {
                auto* Vec = StructP->ContainerPtrToValuePtr<FVector>(Data);
                Vec->X = FCString::Atod(*Parts[0]); Vec->Y = FCString::Atod(*Parts[1]); Vec->Z = FCString::Atod(*Parts[2]);
                bOk = true;
            }
        }
        else if (StructP->Struct == TBaseStructure<FRotator>::Get()) {
            TArray<FString> Parts; V.ParseIntoArray(Parts, TEXT(","));
            if (Parts.Num() >= 3) {
                auto* Rot = StructP->ContainerPtrToValuePtr<FRotator>(Data);
                Rot->Pitch = FCString::Atod(*Parts[0]); Rot->Yaw = FCString::Atod(*Parts[1]); Rot->Roll = FCString::Atod(*Parts[2]);
                bOk = true;
            }
        }
    }

    if (!bOk) { R.SetError(FString::Printf(TEXT("Unsupported type: %s"), *P.ParamName)); return R; }

    // 触发 OnParameterChanged（编译 VEX 等）
    if (Node->Klass)
    {
        if (auto* NodeCDO = Cast<UVexKitNodeBase>(Node->Klass->GetDefaultObject()))
        {
            NodeCDO->OnParameterChanged(FPropertyChangedEvent(Prop), *Node);
        }
    }

    Asset->MarkPackageDirty();
    auto* Pkg = Asset->GetOutermost();
    FString File = FPackageName::LongPackageNameToFilename(Pkg->GetName(), FPackageName::GetAssetPackageExtension());
    FSavePackageArgs SA; SA.TopLevelFlags = RF_Public | RF_Standalone;
    UPackage::SavePackage(Pkg, Asset, *File, SA);

    // 刷新编辑器 UI
    VexKitMCPHelpers::RefreshAssetEditor(Asset);

    R.ParamName = P.ParamName; R.Value = V; R.SetSuccess();
    return R;
}

void Register_SetParam(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_set_param, "Set a parameter value on a node", FVexKitMCP_SetParamParams, FVexKitMCP_SetParamResponse, Handle_SetParam);
}
