// MCPToolCommon.h - 所有 MCP Tool 的公共头文件
#pragma once

#include "CoreMinimal.h"
#include "VexKitMCPServer.h"
#include "VexKitMCPParams.h"
#include "VexKitMCPToolHandler.h"
#include "VexKitAsset.h"
#include "VexKitAssetSubsystem.h"
#include "VexKitType.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Editor.h"
#include "Subsystems/AssetEditorSubsystem.h"

// 通用辅助函数实现
namespace VexKitMCPHelpers
{
    inline UVexKitAsset* LoadAsset(const FString& AssetPath)
    {
        return Cast<UVexKitAsset>(FSoftObjectPath(AssetPath).TryLoad());
    }

    // 注意: 自动保存功能已移除，因为在MCP工作线程上执行会导致D3D12RHI崩溃
    // 资产修改后只调用MarkPackageDirty()，用户需要手动保存或关闭UE时保存

    inline FVexKitDataNode* FindNode(UVexKitAsset* Asset, const FString& NodeId)
    {
        if (!Asset) return nullptr;
        FGuid Guid;
        if (!FGuid::Parse(NodeId, Guid) || !Asset->IsDataNodeExist(Guid)) return nullptr;
        return &Asset->GetDataNode(Guid);
    }

    // 刷新资产编辑器 UI（在 GameThread 上执行）
    inline void RefreshAssetEditor(UVexKitAsset* Asset)
    {
        if (!Asset || !GEditor) return;
        AsyncTask(ENamedThreads::GameThread, [Asset]()
        {
            if (!IsValid(Asset) || !GEditor) return;
            auto* EditorSubsystem = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>();
            if (EditorSubsystem)
            {
                // 重新打开编辑器触发刷新
                if (EditorSubsystem->FindEditorForAsset(Asset, false))
                {
                    EditorSubsystem->OpenEditorForAsset(Asset);
                }
            }
        });
    }

    inline EVexKit_AttribOwner ParseAttribOwner(const FString& S)
    {
        if (S.Equals(TEXT("point"), ESearchCase::IgnoreCase)) return EVexKit_AttribOwner::POINT;
        if (S.Equals(TEXT("vertex"), ESearchCase::IgnoreCase)) return EVexKit_AttribOwner::VERTEX;
        if (S.Equals(TEXT("prim"), ESearchCase::IgnoreCase) || S.Equals(TEXT("primitive"), ESearchCase::IgnoreCase)) return EVexKit_AttribOwner::PRIMITIVE;
        if (S.Equals(TEXT("detail"), ESearchCase::IgnoreCase) || S.Equals(TEXT("global"), ESearchCase::IgnoreCase)) return EVexKit_AttribOwner::GLOBAL;
        return EVexKit_AttribOwner::POINT;
    }

    inline FString GetAttribTypeString(FVexKit_Attribute& A)
    {
        switch (A.TypeTermBase.Type)
        {
        case EVexKit_VarType::FLOAT: return TEXT("float");
        case EVexKit_VarType::INT: return TEXT("int");
        case EVexKit_VarType::VEC3: return TEXT("vector3");
        case EVexKit_VarType::VEC4: return TEXT("vector4");
        case EVexKit_VarType::STRING: return TEXT("string");
        case EVexKit_VarType::MAT3: return TEXT("matrix3");
        case EVexKit_VarType::MAT4: return TEXT("matrix4");
        default: return TEXT("unknown");
        }
    }

    inline TSharedPtr<FJsonValue> AttribValueToJson(FVexKit_Attribute& A, int64 Idx)
    {
        if (!A.IsValidIndex(Idx)) return MakeShared<FJsonValueNull>();
        auto T = A.TypeTermBase.Type;
        if (T == EVexKit_VarType::FLOAT) return MakeShared<FJsonValueNumber>(A[Idx].Get<double>());
        if (T == EVexKit_VarType::INT) return MakeShared<FJsonValueNumber>((double)A[Idx].Get<int64>());
        if (T == EVexKit_VarType::VEC3) { FVector V = A[Idx].Get<FVector>(); return MakeShared<FJsonValueArray>(TArray<TSharedPtr<FJsonValue>>{MakeShared<FJsonValueNumber>(V.X), MakeShared<FJsonValueNumber>(V.Y), MakeShared<FJsonValueNumber>(V.Z)}); }
        if (T == EVexKit_VarType::VEC4) { FVector4 V = A[Idx].Get<FVector4>(); return MakeShared<FJsonValueArray>(TArray<TSharedPtr<FJsonValue>>{MakeShared<FJsonValueNumber>(V.X), MakeShared<FJsonValueNumber>(V.Y), MakeShared<FJsonValueNumber>(V.Z), MakeShared<FJsonValueNumber>(V.W)}); }
        if (T == EVexKit_VarType::STRING) return MakeShared<FJsonValueString>(A[Idx].Get<FString>());
        return MakeShared<FJsonValueNull>();
    }
}
