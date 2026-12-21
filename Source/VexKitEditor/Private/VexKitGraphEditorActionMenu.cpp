// Copyright Epic Games, Inc. All Rights Reserved.

#include "VexKitGraphEditorActionMenu.h"

#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphSchema.h"
#include "Framework/Application/SlateApplication.h"
#include "HAL/PlatformMath.h"
#include "Layout/Margin.h"
#include "Misc/Attribute.h"
#include "SGraphActionMenu.h"
#include "Styling/AppStyle.h"
#include "Types/SlateStructs.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"

class SEditableTextBox;

SVexKitGraphEditorActionMenu::~SVexKitGraphEditorActionMenu()
{
	OnClosedCallback.ExecuteIfBound();
}

void SVexKitGraphEditorActionMenu::Construct( const FArguments& InArgs )
{


	this->GraphObj = InArgs._GraphObj;
	this->DraggedFromPins = InArgs._DraggedFromPins;
	this->NewNodePosition = InArgs._NewNodePosition;
	this->OnClosedCallback = InArgs._OnClosedCallback;
	this->AutoExpandActionMenu = InArgs._AutoExpandActionMenu;

	// Build the widget layout
	SBorder::Construct( SBorder::FArguments()
		.BorderImage( FAppStyle::GetBrush("Menu.Background") )
		.Padding(5)
		[
			// Achieving fixed width by nesting items within a fixed width box.
			SNew(SBox)
			.WidthOverride(400)
			.HeightOverride(400)
			[
				SAssignNew(GraphActionMenu, SGraphActionMenu)
				.OnActionSelected(this, &SVexKitGraphEditorActionMenu::OnActionSelected)
				.OnCollectAllActions(this, &SVexKitGraphEditorActionMenu::CollectAllActions)
				.AutoExpandActionMenu(AutoExpandActionMenu)
				.DraggedFromPins(DraggedFromPins)
				.GraphObj(GraphObj)
				.OnCreateWidgetForAction(this, &SVexKitGraphEditorActionMenu::OnCreateWidgetForAction)
			]
		]
	);
}

void SVexKitGraphEditorActionMenu::CollectAllActions(FGraphActionListBuilderBase& OutAllActions)
{
	// Build up the context object
	FGraphContextMenuBuilder ContextMenuBuilder(GraphObj);
	if (DraggedFromPins.Num() > 0)
	{
		ContextMenuBuilder.FromPin = DraggedFromPins[0];
	}

	// Determine all possible actions
	GraphObj->GetSchema()->GetGraphContextActions(ContextMenuBuilder);

	// Copy the added options back to the main list
	//@TODO: Avoid this copy
	OutAllActions.Append(ContextMenuBuilder);
}

TSharedRef<SEditableTextBox> SVexKitGraphEditorActionMenu::GetFilterTextBox()
{
	return GraphActionMenu->GetFilterTextBox();
}


void SVexKitGraphEditorActionMenu::OnActionSelected( const TArray< TSharedPtr<FEdGraphSchemaAction> >& SelectedAction, ESelectInfo::Type InSelectionType )
{
	if (InSelectionType == ESelectInfo::OnMouseClick  || InSelectionType == ESelectInfo::OnKeyPress || SelectedAction.Num() == 0)
	{
		bool bDoDismissMenus = true;

		if ( GraphObj != NULL )
		{
			for ( int32 ActionIndex = 0; ActionIndex < SelectedAction.Num(); ActionIndex++ )
			{
				TSharedPtr<FEdGraphSchemaAction> CurrentAction = SelectedAction[ActionIndex];

				if ( CurrentAction.IsValid() )
				{
					if ( bDoDismissMenus )
					{
						FSlateApplication::Get().DismissAllMenus();
						bDoDismissMenus = false;
					}

					CurrentAction->PerformAction(GraphObj, DraggedFromPins, NewNodePosition);
				}
			}
		}
	}
}

TSharedRef<SWidget> SVexKitGraphEditorActionMenu::OnCreateWidgetForAction(FCreateWidgetForActionData* const InCreateData)
{
	return SNew(SVexKitGraphActionMenuItem, InCreateData);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// SVexKitGraphActionMenuItem
/////////////////////////////////////////////////////////////////////////////////////////////////

void SVexKitGraphActionMenuItem::Construct(const FArguments& InArgs, FCreateWidgetForActionData* const InCreateData)
{
	check(InCreateData->Action.IsValid());

	TSharedPtr<FEdGraphSchemaAction> GraphAction = InCreateData->Action;
	ActionPtr = InCreateData->Action;

	// 获取图标
	const FSlateBrush* IconBrush = GraphAction->GetPaletteIcon();
	if (!IconBrush)
	{
		IconBrush = FAppStyle::GetBrush(TEXT("NoBrush"));
	}
	FSlateColor IconColor = FSlateColor::UseForeground();

	TSharedRef<SWidget> IconWidget = CreateIconWidget(IconBrush, IconColor);
	TSharedRef<SWidget> NameSlotWidget = CreateTextSlotWidget(InCreateData);

	// 创建widget布局
	this->ChildSlot
	[
		SNew(SHorizontalBox)
		// 图标槽
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		.Padding(2, 0, 2, 0)
		[
			IconWidget
		]
		// 名称槽
		+ SHorizontalBox::Slot()
		.FillWidth(1.f)
		.VAlign(VAlign_Center)
		.Padding(3, 0)
		[
			NameSlotWidget
		]
	];
}

TSharedRef<SWidget> SVexKitGraphActionMenuItem::CreateIconWidget(const FSlateBrush* IconBrush, const FSlateColor& IconColor)
{
	return SNew(SBox)
		.WidthOverride(16.0f)
		.HeightOverride(16.0f)
		[
			SNew(SImage)
			.Image(IconBrush)
			.ColorAndOpacity(IconColor)
		];
}

TSharedRef<SWidget> SVexKitGraphActionMenuItem::CreateTextSlotWidget(FCreateWidgetForActionData* const InCreateData)
{
	return SNew(SInlineEditableTextBlock)
		.Text(this, &SVexKitGraphActionMenuItem::GetDisplayText)
		.HighlightText(InCreateData->HighlightText)
		.ToolTipText(this, &SVexKitGraphActionMenuItem::GetItemTooltip)
		.IsSelected(InCreateData->IsRowSelectedDelegate)
		.IsReadOnly(true);
}

FText SVexKitGraphActionMenuItem::GetDisplayText() const
{
	TSharedPtr<FEdGraphSchemaAction> GraphAction = ActionPtr.Pin();
	return GraphAction.IsValid() ? GraphAction->GetMenuDescription() : FText::GetEmpty();
}

FText SVexKitGraphActionMenuItem::GetItemTooltip() const
{
	TSharedPtr<FEdGraphSchemaAction> GraphAction = ActionPtr.Pin();
	return GraphAction.IsValid() ? GraphAction->GetTooltipDescription() : FText::GetEmpty();
}
