#include "VexKitAssetEdGraphSchema.h"

#include "VexKitAsset.h"
#include "VexKitAssetConnectionDrawingPolicy.h"
#include "VexKitAssetEdGraph.h"
#include "VexKitAssetEditorStyle.h"
#include "VexKitAssetSubsystem.h"
#include "VexKitNode/VexKitNodeBase.h"

#define LOCTEXT_NAMESPACE "VexKit_EdGraphSchema"

void UVexKitAssetEdGraphSchema::CreateDefaultNodesForGraph(UEdGraph& Graph) const
{
	Super::CreateDefaultNodesForGraph(Graph);
}

void UVexKitAssetEdGraphSchema::GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	Super::GetContextMenuActions(Menu, Context);
}

void UVexKitAssetEdGraphSchema::GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const
{
	if(!GEngine) return;
	UVexKitAssetSubsystem* VexKitAssetSubsystem = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
	TArray<TSharedPtr<FVexKitDataNode>>& VexKitDataNodes = VexKitAssetSubsystem->GetTemplateDataNodes();
	for (TSharedPtr<FVexKitDataNode>& VexKitDataNode : VexKitDataNodes)
	{
		TSharedPtr<FVexKitAssetEdGraphSchemaAction_NewNode> NewNodeAction(new FVexKitAssetEdGraphSchemaAction_NewNode(VexKitDataNode));
		ContextMenuBuilder.AddAction(NewNodeAction);
	}
}

const FPinConnectionResponse UVexKitAssetEdGraphSchema::CanCreateConnection(const UEdGraphPin* A, const UEdGraphPin* B) const
{
	if(A->GetOwningNode()==B->GetOwningNode())
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW,TEXT("A->GetOwningNode()==B->GetOwningNode()"));
	}
	if(A->Direction==B->Direction)
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW,TEXT("A->Direction==B->Direction"));
	}

	UVexKitAssetEdGraphNode* NodeA = Cast<UVexKitAssetEdGraphNode>(A->GetOwningNode());
	UVexKitAssetEdGraphNode* NodeB = Cast<UVexKitAssetEdGraphNode>(B->GetOwningNode());
	if(IsValid(NodeA) && IsValid(NodeB))
	{
		UVexKitAsset* Asset = NodeA->GetAsset();
		if(A->Direction == EEdGraphPinDirection::EGPD_Output)
		{
			if(Asset->IsUpstreamContainNode(NodeA->NodeGuid, NodeB->NodeGuid))
			{
				return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW,TEXT("A->UpstreamContainNode(B)"));
			}
		}
		if(B->Direction == EEdGraphPinDirection::EGPD_Output)
		{
			if(Asset->IsUpstreamContainNode(NodeB->NodeGuid, NodeA->NodeGuid))
			{
				return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW,TEXT("B->UpstreamContainNode(A)"));
			}
		}
	}

	if(A->Direction == EEdGraphPinDirection::EGPD_Input && A->LinkedTo.Num())
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_BREAK_OTHERS_A, TEXT("A->LinkedTo.Num()"));
	}

	if(B->Direction == EEdGraphPinDirection::EGPD_Input && B->LinkedTo.Num())
	{
		return FPinConnectionResponse(CONNECT_RESPONSE_BREAK_OTHERS_B, TEXT("B->LinkedTo.Num()"));
	}

	return FPinConnectionResponse();
}

FConnectionDrawingPolicy* UVexKitAssetEdGraphSchema::CreateConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, FSlateWindowElementList& InDrawElements, UEdGraph* InGraphObj) const
{
	return new FVexKitAssetConnectionDrawingPolicy(InBackLayerID, InFrontLayerID, InZoomFactor, InClippingRect, InDrawElements, InGraphObj);
}


FVexKitAssetEdGraphSchemaAction_NewNode::FVexKitAssetEdGraphSchemaAction_NewNode(TSharedPtr<FVexKitDataNode>& InTemplateDataNode)
{
	TemplateDataNode = InTemplateDataNode;
	UpdateSearchData(FText::FromName(TemplateDataNode->DefaultName), FText::FromName(TemplateDataNode->DefaultName), FText::FromName(TemplateDataNode->DefaultCategory), FText::FromName(TemplateDataNode->DefaultName));
}

UEdGraphNode* FVexKitAssetEdGraphSchemaAction_NewNode::PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode)
{
	UVexKitAssetEdGraph* VexKitAssetEdGraph = Cast<UVexKitAssetEdGraph>(ParentGraph);
	UVexKitAsset* Asset = VexKitAssetEdGraph->GetTypedOuter<UVexKitAsset>();
	if(!IsValid(Asset)) return nullptr;

	Asset->Modify();
	const FGuid Guid = FGuid::NewGuid();
	FVexKitDataNode& InstanceDataNode = Asset->AddDataNode(Guid, *TemplateDataNode);
	InstanceDataNode.Guid = Guid;
	VexKitAssetEdGraph->VexKitEvent.OnNodeAdded.ExecuteIfBound({Guid});
	
	UVexKitAssetEdGraphNode* NodeToSpawn = NewObject<UVexKitAssetEdGraphNode>(VexKitAssetEdGraph);
	
	const FScopedTransaction Transaction(LOCTEXT("FVexKit_EdGraphSchemaAction_NewNode", "SpawnNode"));
	ParentGraph->Modify();
	if (FromPin)
	{
		FromPin->Modify();
	}

	NodeToSpawn->NodePosX = Location.X-NodeToSpawn->Size.X/2;
	NodeToSpawn->NodePosY = Location.Y-NodeToSpawn->Size.Y/2;
	NodeToSpawn->NodeGuid = Guid;
	NodeToSpawn->PostPasteNode();
	NodeToSpawn->AllocateDefaultPins();
	NodeToSpawn->VexKitEvent = VexKitAssetEdGraph->VexKitEvent;
	ParentGraph->AddNode(NodeToSpawn);
	if(FromPin)
	{
		NodeToSpawn->AutowireNewNode(FromPin);
	}
	return NodeToSpawn;
}

const FSlateBrush* FVexKitAssetEdGraphSchemaAction_NewNode::GetPaletteIcon() const
{
	if (TemplateDataNode.IsValid() && !TemplateDataNode->DefaultIcon.IsNone())
	{
		return FVexKitAssetEditorStyle::Get().GetBrush(TemplateDataNode->DefaultIcon);
	}
	return FEdGraphSchemaAction::GetPaletteIcon();
}

#undef LOCTEXT_NAMESPACE
