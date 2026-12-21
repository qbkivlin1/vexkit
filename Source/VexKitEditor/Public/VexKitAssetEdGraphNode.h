// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SGraphNode.h"
#include "SGraphPin.h"
#include "VexKitEvent.h"
#include "EdGraph/EdGraphNode.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "VexKitAssetEdGraphNode.generated.h"

/**
 * 
 */
UCLASS()
class VEXKITEDITOR_API UVexKitAssetEdGraphNode : public UEdGraphNode
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category="Vex")
	FVector2D Margin = FVector2D(48.f,48.f);
	UPROPERTY(EditAnywhere, Category="Vex")
	FVector2D Padding = FVector2D(0.f,0.f);
	UPROPERTY(EditAnywhere, Category="Vex")
	FVector2D Size = FVector2D(170.f, 60.f);
	UPROPERTY(EditAnywhere, Category="Vex")
	FLinearColor Color = FLinearColor(0.7f,0.7f,0.7f);

public:
	TSharedPtr<SGraphNode> SlateNode;
	FVexKitEvent VexKitEvent;
	FVexKitDataNode& GetDataNode();
	UVexKitAsset* GetAsset();
	
	virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
	virtual void AllocateDefaultPins() override;
	void SnapToGrid(float GridSnapSize, float Snapthreshold, TArray<FVector2D> PossibleSnapPosArray);
	virtual void AutowireNewNode(UEdGraphPin* FromPin) override;
	virtual void PinConnectionListChanged(UEdGraphPin* Pin) override;
	virtual void NodeConnectionListChanged() override;
};

class VEXKITEDITOR_API SVexKitAssetEdGraphNode : public SGraphNode
{
public:
	SLATE_BEGIN_ARGS(SVexKitAssetEdGraphNode) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, UVexKitAssetEdGraphNode* InNode, FVexKitEvent InVexKitEvent);
	
	virtual void CreatePinWidgets() override;

	void OnBypassChanged(ECheckBoxState InNewState);
	void OnLockChanged(ECheckBoxState InNewState);
	void OnTemplateChanged(ECheckBoxState InNewState);
	void OnDisplayChanged(ECheckBoxState InNewState);

	void AddPin(const TSharedRef<SGraphPin>& PinToAdd) override;

	TSharedPtr<SHorizontalBox> TopNodeBox;
	TSharedPtr<SHorizontalBox> BottomNodeBox;
	TSharedPtr<SEditableText> Label;

	TSharedPtr<SCheckBox> BypassFlag;
	TSharedPtr<SCheckBox> LockFlag;
	TSharedPtr<SCheckBox> TemplateFlag;
	TSharedPtr<SCheckBox> DisplayFlag;

	TObjectPtr<UVexKitAssetEdGraphNode> Node;
	FVexKitEvent VexKitEvent;
};

class VEXKITEDITOR_API SVexKitAssetEdGraphPin : public SGraphPin
{
public:
	SLATE_BEGIN_ARGS(SVexKitAssetEdGraphPin)
		: _PinLabelStyle(NAME_DefaultPinLabelStyle)
		, _UsePinColorForText(false)
		, _SideToSideMargin(0.0f)
	{}
		SLATE_ARGUMENT(FName, PinLabelStyle)
		SLATE_ARGUMENT(bool, UsePinColorForText)
		SLATE_ARGUMENT(float, SideToSideMargin)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs,UEdGraphPin* InPin);
	virtual FSlateColor GetPinColor() const override;

	virtual TSharedPtr<IToolTip> GetToolTip() override;
protected:
	virtual const FSlateBrush* GetPinIcon() const override;
	TOptional<EMouseCursor::Type> GetMyPinCursor() const;
	FText GetMyTooltipText() const;
};
