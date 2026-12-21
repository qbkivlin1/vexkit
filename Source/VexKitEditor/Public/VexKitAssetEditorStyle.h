// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class FVexKitAssetEditorStyle
{
public:

	static void Initialize();
	static void Shutdown();
	/** reloads textures used by slate renderer */
	static void ReloadTextures();
	/** @return The Slate style set for niagara editor widgets */
	static const ISlateStyle& Get();
	static FName GetStyleSetName();
	static TSharedPtr<FSlateStyleSet> MyEditorStyleInstance;
private:
	static TSharedRef<FSlateStyleSet > Create();
	
};
