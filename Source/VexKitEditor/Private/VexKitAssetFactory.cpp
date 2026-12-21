
#include "VexKitAssetFactory.h"
#include "AssetToolsModule.h"
#include "VexKitAsset.h"
#include "VexKitEditor.h"
#include "EditorFramework/AssetImportData.h"

#define LOCTEXT_NAMESPACE "VexKit"

UVexKitAssetFactory::UVexKitAssetFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SupportedClass = UVexKitAsset::StaticClass();
	bEditorImport = true;
	bText = true;
Formats.Add(FString::Format(TEXT("{0};{0}"), {TEXT("vexkit")}));
}

UObject* UVexKitAssetFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	UVexKitAsset* VexKitAsset = NewObject<UVexKitAsset>(InParent, InClass, InName, Flags);
	return VexKitAsset;
}

UObject* UVexKitAssetFactory::FactoryCreateFile(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, const FString& Filename, const TCHAR* Parms, FFeedbackContext* Warn, bool& bOutOperationCanceled)
{
	FString FileExtension = FPaths::GetExtension(Filename);

	// load as text
	FString Data;
	if (!FFileHelper::LoadFileToString(Data, *Filename))
	{
		UE_LOG(LogVexKitEditor, Error, TEXT("Failed to load file '%s' to string"), *Filename);
		return nullptr;
	}

	ParseParms(Parms);
	const TCHAR* Ptr = *Data;
		
	UVexKitAsset* VexKitAsset = Cast<UVexKitAsset>(FactoryCreateText(InClass, InParent, InName, Flags, nullptr, *FileExtension, Ptr, Ptr + Data.Len(), Warn));
	VexKitAsset->AssetImportData = NewObject<UAssetImportData>(VexKitAsset, TEXT("AssetImportData"));
	VexKitAsset->AssetImportData->Update(Filename);

	return VexKitAsset;
}

bool UVexKitAssetFactory::FactoryCanImport(const FString& Filename)
{
	return FPaths::GetExtension(Filename) == TEXT("vda");
}

uint32 UVexKitAssetFactory::GetMenuCategories() const
{
	IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
	return AssetTools.RegisterAdvancedAssetCategory("VexKit", LOCTEXT("AssetCategoryName", "VexKit"));
}

bool UVexKitAssetFactory::ShouldShowInNewMenu() const
{
	return true;
}

FText UVexKitAssetFactory::GetDisplayName() const
{
	return FText::FromString(TEXT("VexKitAsset"));
}

bool UVexKitAssetFactory::CanReimport(UObject* Obj, TArray<FString>& OutFilenames)
{
	const UVexKitAsset* VexKitAsset = Cast<UVexKitAsset>(Obj);
	if (VexKitAsset && VexKitAsset->AssetImportData)
	{
		VexKitAsset->AssetImportData->ExtractFilenames(OutFilenames);
		return true;
	}
	return false;
}

void UVexKitAssetFactory::SetReimportPaths(UObject* Obj, const TArray<FString>& NewReimportPaths)
{
	UVexKitAsset* VexKitAsset = Cast<UVexKitAsset>(Obj);
	if (VexKitAsset && NewReimportPaths.Num() == 1)
	{
		VexKitAsset->AssetImportData->UpdateFilenameOnly(NewReimportPaths[0]);
	}
}

EReimportResult::Type UVexKitAssetFactory::Reimport(UObject* Obj)
{
	UVexKitAsset* VexKitAsset = Cast<UVexKitAsset>(Obj);
	if (!VexKitAsset)
	{
		return EReimportResult::Failed;
	}

	// Make sure file is valid and exists
	const FString Filename = VexKitAsset->AssetImportData->GetFirstFilename();
	if (!Filename.Len() || IFileManager::Get().FileSize(*Filename) == INDEX_NONE)
	{
		return EReimportResult::Failed;
	}

	// Run the import again
	EReimportResult::Type Result = EReimportResult::Failed;
	bool OutCanceled = false;

	if (ImportObject(VexKitAsset->GetClass(), VexKitAsset->GetOuter(), *VexKitAsset->GetName(), RF_Public | RF_Standalone, Filename, nullptr, OutCanceled) != nullptr)
	{
		UE_LOG(LogVexKitEditor, Log, TEXT("Imported successfully"));

		VexKitAsset->AssetImportData->Update(Filename);
		
		// Try to find the outer package so we can dirty it up
		if (VexKitAsset->GetOuter())
		{
			VexKitAsset->GetOuter()->MarkPackageDirty();
		}
		else
		{
			VexKitAsset->MarkPackageDirty();
		}
		Result = EReimportResult::Succeeded;
	}
	else
	{
		if (OutCanceled)
		{
			UE_LOG(LogVexKitEditor, Warning, TEXT("-- import canceled"));
		}
		else
		{
			UE_LOG(LogVexKitEditor, Warning, TEXT("-- import failed"));
		}

		Result = EReimportResult::Failed;
	}

	return Result;
}

int32 UVexKitAssetFactory::GetPriority() const
{
	return ImportPriority;
}

#undef LOCTEXT_NAMESPACE
