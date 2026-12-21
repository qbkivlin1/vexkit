#include "VexKitEditor.h"

#include "VexKitAssetEditorStyle.h"
#include "VexKitCustomization.h"

DEFINE_LOG_CATEGORY(LogVexKitEditor);

#define LOCTEXT_NAMESPACE "FVexKitEditorModule"

void FVexKitEditorModule::StartupModule()
{
    FVexKitAssetEditorStyle::Initialize();

	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	// Register the customization
	PropertyModule.RegisterCustomPropertyTypeLayout(
		"VexKit_ChannelVariables",
		FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FVexKit_ChannelVariablesCustomization::MakeInstance)
	);
	PropertyModule.RegisterCustomPropertyTypeLayout(
		"VexKitDataNode",
		FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FVexKit_DataNodeCustomization::MakeInstance)
	);
	PropertyModule.NotifyCustomizationModuleChanged();
}

void FVexKitEditorModule::ShutdownModule()
{
	FVexKitAssetEditorStyle::Shutdown();

	if (FPropertyEditorModule* PropertyModule = FModuleManager::GetModulePtr<FPropertyEditorModule>("PropertyEditor"))
	{
		PropertyModule->UnregisterCustomPropertyTypeLayout("VexKit_ChannelVariables");
		PropertyModule->UnregisterCustomPropertyTypeLayout("VexKitDataNode");
	}
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FVexKitEditorModule, VexKitEditor)
