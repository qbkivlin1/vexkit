// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitAssetEdGraphNode.h"
#include "EdGraph/EdGraphSchema.h"
#include "VexKitAssetEdGraphSchema.generated.h"

/**
 * 
 */
UCLASS()
class VEXKITEDITOR_API UVexKitAssetEdGraphSchema : public UEdGraphSchema
{
	GENERATED_BODY()
public:
	virtual void CreateDefaultNodesForGraph(UEdGraph& Graph) const override;
	virtual void GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;

	virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;

	virtual const FPinConnectionResponse CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const override;

	virtual FConnectionDrawingPolicy* CreateConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, FSlateWindowElementList& InDrawElements, UEdGraph* InGraphObj) const override;
};


USTRUCT()
struct VEXKITEDITOR_API FVexKitAssetEdGraphSchemaAction_NewNode : public FEdGraphSchemaAction
{
	GENERATED_BODY()

	static FName StaticGetTypeId() {static FName Type("FVexKitAssetEdGraphSchemaAction_NewNode"); return Type;}
	virtual FName GetTypeId() const override { return StaticGetTypeId(); }

	FVexKitAssetEdGraphSchemaAction_NewNode() = default;
	FVexKitAssetEdGraphSchemaAction_NewNode(TSharedPtr<FVexKitDataNode>& InTemplateDataNode);
public:
	TSharedPtr<FVexKitDataNode> TemplateDataNode;
	virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode) override;
	virtual const FSlateBrush* GetPaletteIcon() const override;
};
