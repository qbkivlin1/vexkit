#include "AssetDefinition_VexKitAsset.h"

#include "VexKitAsset.h"
#include "VexKitAssetEditor.h"
#include "ThumbnailRendering/SceneThumbnailInfo.h"

class UVexKitAssetEditor;

FText UAssetDefinition_VexKitAsset::GetAssetDisplayName() const
{
	return FText::FromString(TEXT("VexKitAsset"));
}

TSoftClassPtr<UObject> UAssetDefinition_VexKitAsset::GetAssetClass() const
{
	return UVexKitAsset::StaticClass();
}

FLinearColor UAssetDefinition_VexKitAsset::GetAssetColor() const
{
	return FLinearColor::Green;
}

TConstArrayView<FAssetCategoryPath> UAssetDefinition_VexKitAsset::GetAssetCategories() const
{
	static const auto Categories = { EAssetCategoryPaths::Misc };
	return Categories;
}

UThumbnailInfo* UAssetDefinition_VexKitAsset::LoadThumbnailInfo(const FAssetData& InAssetData) const
{
	return UE::Editor::FindOrCreateThumbnailInfo(InAssetData.GetAsset(), USceneThumbnailInfo::StaticClass());
}

EAssetCommandResult UAssetDefinition_VexKitAsset::OpenAssets(const FAssetOpenArgs& OpenArgs) const
{
	TArray<UVexKitAsset*> Objects = OpenArgs.LoadObjects<UVexKitAsset>();
	if (Objects.Num() > 0)
	{
		UAssetEditorSubsystem* const AssetEditorSubsystem = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>();
		UVexKitAssetEditor* const AssetEditor = NewObject<UVexKitAssetEditor>(AssetEditorSubsystem, NAME_None, RF_Transient);

		AssetEditor->SetObjectToEdit(Objects[0]);
		AssetEditor->Initialize();
		return EAssetCommandResult::Handled;
	}
	return EAssetCommandResult::Unhandled;
}
