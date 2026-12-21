// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitAssetEditorViewport.h"
#include "AdvancedPreviewScene.h"
#include "AssetViewerSettings.h"
#include "VexKitAssetToolkit.h"
#include "VexKitEditorViewportClient.h"
#include "Widgets/Input/SSpinBox.h"
#include "Widgets/Layout/SUniformGridPanel.h"

#define LOCTEXT_NAMESPACE "VexKitViewport"

FVexKitPreviewScene::FVexKitPreviewScene(const ConstructionValues& CVS, float InFloorOffset)
	: FAdvancedPreviewScene(CVS, InFloorOffset)
{
}

//////////////////////////////////////////////////////////////////////////
// SVexKitViewportToolbar

void SVexKitViewportToolbar::Construct(const FArguments& InArgs)
{
	DrawSettings = InArgs._DrawSettings;
	ViewportPtr = InArgs._Viewport;
	Toolkit = InArgs._Toolkit;

	ChildSlot
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::GetBrush("ToolPanel.DarkGroupBorder"))
		.Padding(FMargin(4.f, 2.f))
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().Padding(2.f, 0.f)
			[
				SNew(SComboButton)
				.ContentPadding(FMargin(6.f, 2.f))
				.ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("SimpleComboButton"))
				.HasDownArrow(true)
				.ButtonContent()[ SNew(STextBlock).Text(LOCTEXT("Display", "Display")).ColorAndOpacity(FSlateColor::UseForeground()) ]
				.MenuContent()[ MakeDisplayMenu() ]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(2.f, 0.f)
			[
				SNew(SComboButton)
				.ContentPadding(FMargin(6.f, 2.f))
				.ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("SimpleComboButton"))
				.HasDownArrow(true)
				.ButtonContent()[ SNew(STextBlock).Text(LOCTEXT("Normal", "Normal")).ColorAndOpacity(FSlateColor::UseForeground()) ]
				.MenuContent()[ MakeNormalMenu() ]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(2.f, 0.f)
			[
				SNew(SComboButton)
				.ContentPadding(FMargin(6.f, 2.f))
				.ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("SimpleComboButton"))
				.HasDownArrow(true)
				.ButtonContent()[ SNew(STextBlock).Text(LOCTEXT("Number", "Number")).ColorAndOpacity(FSlateColor::UseForeground()) ]
				.MenuContent()[ MakeNumberMenu() ]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(2.f, 0.f)
			[
				SNew(SComboButton)
				.ContentPadding(FMargin(6.f, 2.f))
				.ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("SimpleComboButton"))
				.HasDownArrow(true)
				.ButtonContent()[ SNew(STextBlock).Text(LOCTEXT("Size", "Size")).ColorAndOpacity(FSlateColor::UseForeground()) ]
				.MenuContent()[ MakeSizeMenu() ]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(2.f, 0.f)
			[
				SNew(SComboButton)
				.ContentPadding(FMargin(6.f, 2.f))
				.ComboButtonStyle(&FAppStyle::Get().GetWidgetStyle<FComboButtonStyle>("SimpleComboButton"))
				.HasDownArrow(true)
				.ButtonContent()[ SNew(STextBlock).Text(LOCTEXT("Volume", "Volume")).ColorAndOpacity(FSlateColor::UseForeground()) ]
				.MenuContent()[ MakeVolumeMenu() ]
			]
		]
	];
}

void SVexKitViewportToolbar::InvalidateViewport()
{
	if (Toolkit)
	{
		Toolkit->InvalidateViewport();
	}
}

TSharedRef<SWidget> SVexKitViewportToolbar::MakeDisplayMenu()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPrim ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPrim = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("DrawPrim", "Draw Prim")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawEdge ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawEdge = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("DrawEdge", "Draw Edge")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPoint ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPoint = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("DrawPoint", "Draw Point")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsEnabled_Lambda([this]() { return DrawSettings->bDrawPrim; })
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPrimHitProxy ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPrimHitProxy = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PrimHitProxy", "Prim HitProxy")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsEnabled_Lambda([this]() { return DrawSettings->bDrawEdge; })
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawEdgeHitProxy ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawEdgeHitProxy = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("EdgeHitProxy", "Edge HitProxy")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsEnabled_Lambda([this]() { return DrawSettings->bDrawPoint; })
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPointHitProxy ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPointHitProxy = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PointHitProxy", "Point HitProxy")) ]
		];
}

TSharedRef<SWidget> SVexKitViewportToolbar::MakeNormalMenu()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawVertexNormal ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawVertexNormal = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("VertexNormal", "Vertex Normal")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPointNormal ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPointNormal = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PointNormal", "Point Normal")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPrimNormal ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPrimNormal = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PrimNormal", "Prim Normal")) ]
		];
}

TSharedRef<SWidget> SVexKitViewportToolbar::MakeNumberMenu()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPtNum ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPtNum = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PointNum", "Point Number")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawVtxNum ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawVtxNum = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("VertexNum", "Vertex Number")) ]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawPrimNum ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawPrimNum = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("PrimNum", "Prim Number")) ]
		];
}

TSharedRef<SWidget> SVexKitViewportToolbar::MakeSizeMenu()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
			[ SNew(STextBlock).Text(LOCTEXT("PointSize", "Point Size")) ]
			+ SHorizontalBox::Slot().FillWidth(1.f).Padding(8.f, 0.f, 0.f, 0.f)
			[
				SNew(SSpinBox<uint32>)
				.MinValue(1).MaxValue(32)
				.Value_Lambda([this]() { return DrawSettings->PointSize; })
				.OnValueChanged_Lambda([this](uint32 Val) { DrawSettings->PointSize = Val; InvalidateViewport(); })
			]
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
			[ SNew(STextBlock).Text(LOCTEXT("EdgeSize", "Edge Size")) ]
			+ SHorizontalBox::Slot().FillWidth(1.f).Padding(8.f, 0.f, 0.f, 0.f)
			[
				SNew(SSpinBox<uint32>)
				.MinValue(1).MaxValue(32)
				.Value_Lambda([this]() { return DrawSettings->EdgeSize; })
				.OnValueChanged_Lambda([this](uint32 Val) { DrawSettings->EdgeSize = Val; InvalidateViewport(); })
			]
		];
}

TSharedRef<SWidget> SVexKitViewportToolbar::MakeVolumeMenu()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(4.f)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return DrawSettings->bDrawVolume ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([this](ECheckBoxState State) { DrawSettings->bDrawVolume = (State == ECheckBoxState::Checked); InvalidateViewport(); })
			[ SNew(STextBlock).Text(LOCTEXT("DrawVolume", "Draw Volume")) ]
		];
}

//////////////////////////////////////////////////////////////////////////
// SVexKitAssetEditorViewport

void SVexKitAssetEditorViewport::Construct(const FArguments& InArgs, const FAssetEditorViewportConstructionArgs& InViewportConstructionArgs)
{
	Toolkit = InArgs._Toolkit;
	SAssetEditorViewport::FArguments ParentArgs;
	ParentArgs._EditorViewportClient = InArgs._EditorViewportClient;
	SAssetEditorViewport::Construct(ParentArgs, InViewportConstructionArgs);
}

SVexKitAssetEditorViewport::SVexKitAssetEditorViewport() {}
SVexKitAssetEditorViewport::~SVexKitAssetEditorViewport() {}

FVexKitDrawSettings* SVexKitAssetEditorViewport::GetDrawSettings() const
{
	return Toolkit ? &Toolkit->PreviewComponent->DrawSettings : nullptr;
}

void SVexKitAssetEditorViewport::AddReferencedObjects(FReferenceCollector& Collector) {}

TSharedRef<SEditorViewport> SVexKitAssetEditorViewport::GetViewportWidget()
{
	return SharedThis(this);
}

TSharedPtr<FExtender> SVexKitAssetEditorViewport::GetExtenders() const
{
	return MakeShareable(new FExtender);
}

void SVexKitAssetEditorViewport::OnFloatingButtonClicked() {}

EVisibility SVexKitAssetEditorViewport::OnGetViewportContentVisibility() const
{
	return SAssetEditorViewport::OnGetViewportContentVisibility();
}

void SVexKitAssetEditorViewport::BindCommands()
{
	SAssetEditorViewport::BindCommands();
}

void SVexKitAssetEditorViewport::OnFocusViewportToSelection()
{
	SAssetEditorViewport::OnFocusViewportToSelection();
}

TSharedPtr<SWidget> SVexKitAssetEditorViewport::MakeViewportToolbar()
{
	return SNew(SVexKitViewportToolbar)
		.DrawSettings(GetDrawSettings())
		.Viewport(SharedThis(this))
		.Toolkit(Toolkit);
}

void SVexKitAssetEditorViewport::PopulateViewportOverlays(TSharedRef<SOverlay> Overlay)
{
	SAssetEditorViewport::PopulateViewportOverlays(Overlay);
}

#undef LOCTEXT_NAMESPACE
