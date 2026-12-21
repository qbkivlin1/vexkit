// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Tools/UAssetEditor.h"
#include "VexKitAssetEditor.generated.h"

/**
 * 
 */
UCLASS()
class VEXKITEDITOR_API UVexKitAssetEditor : public UAssetEditor
{
	GENERATED_BODY()
public:
	void SetObjectToEdit(UObject* InObject);
	UObject* GetObjectToEdit();
	
protected:
	virtual void GetObjectsToEdit(TArray<UObject*>& OutObjectsToEdit) override;
	virtual TSharedPtr<FBaseAssetToolkit> CreateToolkit() override;

private:
	UPROPERTY(Transient)
	TObjectPtr<UObject> ObjectToEdit;
};
