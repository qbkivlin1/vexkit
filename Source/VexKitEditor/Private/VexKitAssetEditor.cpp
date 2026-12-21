#include "VexKitAssetEditor.h"

#include "VexKitAssetToolkit.h"

void UVexKitAssetEditor::SetObjectToEdit(UObject* InObject)
{
	ObjectToEdit = InObject;
}

UObject* UVexKitAssetEditor::GetObjectToEdit()
{
	return ObjectToEdit;
}

void UVexKitAssetEditor::GetObjectsToEdit(TArray<UObject*>& OutObjectsToEdit)
{
	OutObjectsToEdit.Add(ObjectToEdit);
}

TSharedPtr<FBaseAssetToolkit> UVexKitAssetEditor::CreateToolkit()
{
	return  MakeShared<FVexKitAssetToolkit>(this);
}
