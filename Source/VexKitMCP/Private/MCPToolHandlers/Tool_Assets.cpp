// Tool: vexkit_list_assets, vexkit_create_asset, vexkit_delete_asset
#include "MCPToolCommon.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "UObject/SavePackage.h"
#include "ObjectTools.h"
#include "Editor.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "Async/Async.h"
#include "HAL/PlatformProcess.h"

static void RunOnGameThread(TFunction<void()>&& Fn)
{
    if (IsInGameThread())
    {
        Fn();
        return;
    }

    FEvent* Done = FPlatformProcess::GetSynchEventFromPool(true);
    AsyncTask(ENamedThreads::GameThread, [Done, Fn = MoveTemp(Fn)]() mutable
    {
        Fn();
        Done->Trigger();
    });
    Done->Wait();
    FPlatformProcess::ReturnSynchEventToPool(Done);
}

FVexKitMCP_ListAssetsResponse Handle_ListAssets(const FVexKitMCP_ListAssetsParams& P)
{
    FVexKitMCP_ListAssetsResponse R;
    FString Base = P.Path.IsEmpty() ? TEXT("/Game/") : P.Path;
    
    auto& M = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> Assets; M.Get().GetAssetsByClass(UVexKitAsset::StaticClass()->GetClassPathName(), Assets, true);
    
    for (const auto& A : Assets)
    {
        FString Path = A.PackageName.ToString(); if (!Path.StartsWith(Base)) continue;
        FVexKitMCP_AssetInfo I; I.Path = Path; I.Name = A.AssetName.ToString(); R.Assets.Add(I);
    }
    R.Count = R.Assets.Num(); R.SetSuccess();
    return R;
}

FVexKitMCP_CreateAssetResponse Handle_CreateAsset(const FVexKitMCP_CreateAssetParams& P)
{
    FVexKitMCP_CreateAssetResponse R;
    int32 Slash;
    if (!P.AssetPath.FindLastChar('/', Slash)) { R.SetError(TEXT("Invalid path")); return R; }

    FString Error;
    bool bSaved = false;

    RunOnGameThread([&]()
    {
        FString PkgPath = P.AssetPath;
        FString Name = P.AssetPath.RightChop(Slash + 1);

        if (FSoftObjectPath(P.AssetPath).TryLoad()) { Error = TEXT("Asset exists"); return; }

        UPackage* Pkg = CreatePackage(*PkgPath);
        if (!Pkg) { Error = TEXT("Failed to create package"); return; }

        auto* A = NewObject<UVexKitAsset>(Pkg, *Name, RF_Public | RF_Standalone);
        if (!A) { Error = TEXT("Failed to create asset"); return; }

        A->MarkPackageDirty();
        FAssetRegistryModule::AssetCreated(A);
        FString File = FPackageName::LongPackageNameToFilename(PkgPath, FPackageName::GetAssetPackageExtension());
        FSavePackageArgs SA; SA.TopLevelFlags = RF_Public | RF_Standalone;
        bSaved = UPackage::SavePackage(Pkg, A, *File, SA);
    });

    R.AssetPath = P.AssetPath;
    R.bSaved = bSaved;
    if (!Error.IsEmpty()) { R.SetError(Error); }
    else { R.SetSuccess(TEXT("created")); }
    return R;
}

FVexKitMCP_SaveAssetResponse Handle_SaveAsset(const FVexKitMCP_SaveAssetParams& P)
{
    FVexKitMCP_SaveAssetResponse R;
    bool bSaved = false;
    FString Error;

    auto SaveFn = [&]()
    {
        auto* Asset = VexKitMCPHelpers::LoadAsset(P.AssetPath);
        if (!Asset) { Error = FString::Printf(TEXT("Failed to load: %s"), *P.AssetPath); return; }
        if (!IsValid(Asset)) { Error = TEXT("Asset invalid"); return; }
        Asset->MarkPackageDirty();
        auto* Pkg = Asset->GetOutermost();
        if (!Pkg) { Error = TEXT("Failed to resolve package"); return; }

        FString File = FPackageName::LongPackageNameToFilename(Pkg->GetName(), FPackageName::GetAssetPackageExtension());
        FSavePackageArgs SA; SA.TopLevelFlags = RF_Public | RF_Standalone;
        bSaved = UPackage::SavePackage(Pkg, Asset, *File, SA);
        if (!bSaved) { Error = TEXT("SavePackage failed"); }
    };

    RunOnGameThread([&]() { SaveFn(); });

    R.AssetPath = P.AssetPath;
    R.bSaved = bSaved;
    if (!Error.IsEmpty()) { R.SetError(Error); }
    else { R.SetSuccess(TEXT("saved")); }
    return R;
}

FVexKitMCP_DeleteAssetResponse Handle_DeleteAsset(const FVexKitMCP_DeleteAssetParams& P)
{
    FVexKitMCP_DeleteAssetResponse R;
    FString Error;
    FString Hint;
    FString Status;

    RunOnGameThread([&]()
    {
        auto* A = VexKitMCPHelpers::LoadAsset(P.AssetPath);
        if (!A) { Error = FString::Printf(TEXT("Not found: %s"), *P.AssetPath); return; }

        if (GEditor) GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->CloseAllEditorsForAsset(A);
        FString File = FPackageName::LongPackageNameToFilename(P.AssetPath, FPackageName::GetAssetPackageExtension());

        TArray<UObject*> Objs;
        Objs.Add(A);
        if (ObjectTools::DeleteObjects(Objs, false) > 0)
        {
            IFileManager::Get().Delete(*File, false, true);
            Status = TEXT("deleted");
        }
        else
        {
            Status = TEXT("unloaded_only");
            Hint = TEXT("File may still exist");
        }
    });

    R.AssetPath = P.AssetPath;
    R.Hint = Hint;
    if (!Error.IsEmpty()) { R.SetError(Error); }
    else { R.SetSuccess(Status.IsEmpty() ? TEXT("deleted") : Status); }
    return R;
}

void Register_Assets(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_list_assets, "List all VexKitAsset files in the project", FVexKitMCP_ListAssetsParams, FVexKitMCP_ListAssetsResponse, Handle_ListAssets);
    REGISTER_MCP_TOOL(Server, vexkit_create_asset, "Create a new VexKitAsset", FVexKitMCP_CreateAssetParams, FVexKitMCP_CreateAssetResponse, Handle_CreateAsset);
    REGISTER_MCP_TOOL(Server, vexkit_save_asset, "Save a VexKitAsset package to disk", FVexKitMCP_SaveAssetParams, FVexKitMCP_SaveAssetResponse, Handle_SaveAsset);
    REGISTER_MCP_TOOL(Server, vexkit_delete_asset, "Delete a VexKitAsset", FVexKitMCP_DeleteAssetParams, FVexKitMCP_DeleteAssetResponse, Handle_DeleteAsset);
}
