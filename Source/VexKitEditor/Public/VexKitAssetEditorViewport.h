// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedPreviewScene.h"
#include "SAssetEditorViewport.h"
#include "SCommonEditorViewportToolbarBase.h"
#include "VexKitDrawSettings.h"

class FVexKitAssetToolkit;
class FAdvancedPreviewScene;

class FVexKitPreviewScene : public FAdvancedPreviewScene
{
public:
	FVexKitPreviewScene(const ConstructionValues& CVS, float InFloorOffset = 0.0f);
};

/** Viewport Toolbar */
class VEXKITEDITOR_API SVexKitViewportToolbar : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVexKitViewportToolbar) {}
		SLATE_ARGUMENT(FVexKitDrawSettings*, DrawSettings)
		SLATE_ARGUMENT(TWeakPtr<class SVexKitAssetEditorViewport>, Viewport)
		SLATE_ARGUMENT(FVexKitAssetToolkit*, Toolkit)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TSharedRef<SWidget> MakeDisplayMenu();
	TSharedRef<SWidget> MakeNormalMenu();
	TSharedRef<SWidget> MakeNumberMenu();
	TSharedRef<SWidget> MakeVolumeMenu();
	TSharedRef<SWidget> MakeSizeMenu();
	void InvalidateViewport();
	
	FVexKitDrawSettings* DrawSettings = nullptr;
	TWeakPtr<SVexKitAssetEditorViewport> ViewportPtr;
	FVexKitAssetToolkit* Toolkit = nullptr;
};

/** Viewport */
class VEXKITEDITOR_API SVexKitAssetEditorViewport : public SAssetEditorViewport, public FGCObject, public ICommonEditorViewportToolbarInfoProvider
{
public:
	SLATE_BEGIN_ARGS(SVexKitAssetEditorViewport) {}
		SLATE_ARGUMENT(TSharedPtr<FEditorViewportClient>, EditorViewportClient)
		SLATE_ARGUMENT(FVexKitAssetToolkit*, Toolkit)
	SLATE_END_ARGS()
	void Construct(const FArguments& InArgs, const FAssetEditorViewportConstructionArgs& InViewportConstructionArgs);
	
	SVexKitAssetEditorViewport();
	~SVexKitAssetEditorViewport();

	FVexKitDrawSettings* GetDrawSettings() const;

	// FGCObject interface
	virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	virtual FString GetReferencerName() const override { return TEXT("SVexKitAssetEditorViewport"); }

	// ICommonEditorViewportToolbarInfoProvider interface
	virtual TSharedRef<class SEditorViewport> GetViewportWidget() override;
	virtual TSharedPtr<FExtender> GetExtenders() const override;
	virtual void OnFloatingButtonClicked() override;

protected:
	virtual EVisibility OnGetViewportContentVisibility() const override;
	virtual void BindCommands() override;
	virtual void OnFocusViewportToSelection() override;
	virtual TSharedPtr<SWidget> MakeViewportToolbar() override;
	virtual void PopulateViewportOverlays(TSharedRef<SOverlay> Overlay) override;

private:
	FVexKitAssetToolkit* Toolkit = nullptr;
};
