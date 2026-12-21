// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class FVexKitAssetToolkit;
/**
 * 
 */
class VEXKITEDITOR_API FVexKitEditorViewportClient : public FEditorViewportClient
{
public:
	FVexKitEditorViewportClient(FEditorModeTools* InModeTools, FVexKitAssetToolkit* InVexKitAssetToolkit, FPreviewScene* InPreviewScene = nullptr,
		const TWeakPtr<SEditorViewport>& InEditorViewportWidget = nullptr);

	virtual void ProcessClick(FSceneView& View, HHitProxy* HitProxy, FKey Key, EInputEvent Event, uint32 HitX, uint32 HitY) override;
	virtual bool InputKey(const FInputKeyEventArgs& EventArgs) override;

	virtual void Draw(const FSceneView* View, FPrimitiveDrawInterface* PDI) override;

	virtual void MouseMove(FViewport* InViewport, int32 X, int32 Y) override;

private:
	FVexKitAssetToolkit* VexKitAssetToolkit;
};
