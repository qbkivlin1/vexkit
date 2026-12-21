#include "VexKitAssetEdGraphNode.h"
#include "SGraphNodeDefault.h"
#include "SLevelOfDetailBranchNode.h"
#include "SPinTypeSelector.h"
#include "VexKitAsset.h"
#include "VexKitAssetEditorStyle.h"
#include "StructUtils/InstancedStruct.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "Widgets/Layout/SScaleBox.h"

class UVexKitAsset;

UE_DISABLE_OPTIMIZATION

FVexKitDataNode& UVexKitAssetEdGraphNode::GetDataNode()
{
	return GetAsset()->GetDataNode(NodeGuid);
}

UVexKitAsset* UVexKitAssetEdGraphNode::GetAsset()
{
	return GetTypedOuter<UVexKitAsset>();
}

TSharedPtr<SGraphNode> UVexKitAssetEdGraphNode::CreateVisualWidget()
{
	SlateNode = SNew(SVexKitAssetEdGraphNode, this, VexKitEvent);
	return SlateNode;
}

void UVexKitAssetEdGraphNode::AllocateDefaultPins()
{
	const FVexKitNodeParameter& VexKitNodeContextBase = GetDataNode().Parameter.Get<FVexKitNodeParameter>();

	for(int32 I = 0; I < VexKitNodeContextBase.InputCount; I++)
	{
		FString PinName = FString::FromInt(I);
		CreatePin(EGPD_Input, TEXT("VexKit"), NAME_None, *PinName);	
	}
	for(int32 I = 0; I < VexKitNodeContextBase.OutputCount; I++)
	{
		FString PinName = FString::FromInt(I);
		CreatePin(EGPD_Output, TEXT("VexKit"), NAME_None, *PinName);	
	}
}

void UVexKitAssetEdGraphNode::SnapToGrid(float GridSnapSize, float Snapthreshold, TArray<FVector2D> PossibleSnapPosArray)
{
	int32 NewNodePosX = GridSnapSize * FMath::RoundToInt((NodePosX + Size.X/2.f)/GridSnapSize) - Size.X/2.f;
	int32 NewNodePosY = GridSnapSize * FMath::RoundToInt((NodePosY + Size.Y/2.f)/GridSnapSize) - Size.Y/2.f;
	for(const FVector2D& PossibleSnapPos : PossibleSnapPosArray)
	{
		NewNodePosX = FMath::Abs(PossibleSnapPos.X - NodePosX)<FMath::Abs(NewNodePosX-NodePosX)? PossibleSnapPos.X : NewNodePosX;
		NewNodePosY = FMath::Abs(PossibleSnapPos.Y - NodePosY)<FMath::Abs(NewNodePosY-NodePosY)? PossibleSnapPos.Y : NewNodePosY;
	}
	if(FMath::Abs(NewNodePosX-NodePosX)<Snapthreshold)
	{
		NodePosX = NewNodePosX;
	}
	if(FMath::Abs(NewNodePosY-NodePosY)<Snapthreshold)
	{
		NodePosY = NewNodePosY;		
	}
}

void UVexKitAssetEdGraphNode::AutowireNewNode(UEdGraphPin* FromPin)
{
	Super::AutowireNewNode(FromPin);

	for (UEdGraphPin*& Pin : Pins)
	{
		if(GetSchema()->TryCreateConnection(Pin, FromPin))
		{
			FromPin->GetOwningNode()->NodeConnectionListChanged();
			NodeConnectionListChanged();
			break;
		}
	}
	
}

void UVexKitAssetEdGraphNode::PinConnectionListChanged(UEdGraphPin* Pin)
{
	Super::PinConnectionListChanged(Pin);

	FVexKitDataNode& DataNode = GetDataNode();
	// rebuild connections.
	{
		const int32 PinIndex = FCString::Atoi(*Pin->PinName.ToString());
		TArray<FVexKitDataNodePin>& DataNodePins = Pin->Direction == EEdGraphPinDirection::EGPD_Input ? DataNode.InputPins : DataNode.OutputPins;
		FVexKitDataNodePin& DataNodePin = DataNodePins[PinIndex];
		DataNodePin.LinkedTo.Reset();

		for (UEdGraphPin*& LinkedTo : Pin->LinkedTo)
		{
			const int32 LinkedToPinIndex = FCString::Atoi(*LinkedTo->PinName.ToString());
			UVexKitAssetEdGraphNode* linkedToNode = Cast<UVexKitAssetEdGraphNode>(LinkedTo->GetOwningNode());
			const FVexKitDataNode& LinkedToDataNode = linkedToNode->GetDataNode();

			DataNodePin.LinkedTo.Add({.Guid = LinkedToDataNode.Guid, .Index = LinkedToPinIndex});
		}
	}
}

void UVexKitAssetEdGraphNode::NodeConnectionListChanged()
{
	Super::NodeConnectionListChanged();
	VexKitEvent.OnNodeConnectionChanged.ExecuteIfBound(NodeGuid);
}

void SVexKitAssetEdGraphNode::Construct(const FArguments& InArgs, UVexKitAssetEdGraphNode* InNode, FVexKitEvent InVexKitEvent)
{
	GraphNode = Node = InNode;
	VexKitEvent = InVexKitEvent;
	InputPins.Empty();
	OutputPins.Empty();

	TopNodeBox.Reset();
	BottomNodeBox.Reset();

	int32 FontSize = 30;
	FSlateFontInfo FontDefault = FCoreStyle::GetDefaultFontStyle("Regular", FontSize);
	
	FVector2D PinHorizontalBoxSize = FVector2D(Node->Size.X*0.6,Node->Size.Y*0.25);

	GetOrAddSlot(ENodeZone::Center)
	.SlotSize(Node->Size)
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::Get().GetBrush("Graph.StateNode.Body"))
		.VAlign(VAlign_Fill)
		.HAlign(HAlign_Fill)
		.Padding(FMargin(1.0f,1.0f))
		.Clipping(EWidgetClipping::ClipToBoundsAlways)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SAssignNew(BypassFlag,SCheckBox)
				.Style(&FVexKitAssetEditorStyle::Get().GetWidgetStyle<FCheckBoxStyle>("VexKitEditor.NodeFlags.Bypass"))   
				.IsChecked_Lambda([this]() { return Node->GetDataNode().bBypass ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
				.OnCheckStateChanged(this, &SVexKitAssetEdGraphNode::OnBypassChanged)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SNew(SBorder)
				.BorderImage(new FSlateColorBrush(FLinearColor(0.3f,0.3f,0.3f)))
				.ColorAndOpacity(FLinearColor(0.3f,0.3f,0.3f,1.0f))
				.Padding(FMargin(1.0f,0.0f))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SAssignNew(LockFlag,SCheckBox)
				.Style(&FVexKitAssetEditorStyle::Get().GetWidgetStyle<FCheckBoxStyle>("VexKitEditor.NodeFlags.Lock"))
				.IsChecked_Lambda([this]() { return Node->GetDataNode().bLock ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
				.OnCheckStateChanged(this, &SVexKitAssetEdGraphNode::OnLockChanged)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SNew(SBorder)
				.BorderImage(new FSlateColorBrush(FLinearColor(0.3f,0.3f,0.3f)))
				.ColorAndOpacity(FLinearColor(0.3f,0.3f,0.3f,1.0f))
				.Padding(FMargin(1.0f,0.0f))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Center)
			.Padding(FMargin(Node->Padding))
			[
				SNew(SScaleBox)
				.Stretch(EStretch::ScaleToFit)
				[
					SNew(SImage)
					.Image(FVexKitAssetEditorStyle::Get().GetBrush(Node->GetDataNode().DefaultIcon))
					.DesiredSizeOverride(FVector2D(48.0f,48.0f))
				]
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SNew(SBorder)
				.BorderImage(new FSlateColorBrush(FLinearColor(0.3f,0.3f,0.3f)))
				.ColorAndOpacity(FLinearColor(0.3f,0.3f,0.3f,1.0f))
				.Padding(FMargin(1.0f,0.0f))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SAssignNew(TemplateFlag,SCheckBox)
				.Style(&FVexKitAssetEditorStyle::Get().GetWidgetStyle<FCheckBoxStyle>("VexKitEditor.NodeFlags.Template"))
				.IsChecked_Lambda([this]() { return Node->GetDataNode().bTemplate ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
				.OnCheckStateChanged(this, &SVexKitAssetEdGraphNode::OnTemplateChanged)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SNew(SBorder)
				.BorderImage(new FSlateColorBrush(FLinearColor(0.3f,0.3f,0.3f)))
				.ColorAndOpacity(FLinearColor(0.3f,0.3f,0.3f,1.0f))
				.Padding(FMargin(1.0f,0.0f))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			.Padding(FMargin(0.0f,0.0f))
			[
				SAssignNew(DisplayFlag,SCheckBox)
				.Style(&FVexKitAssetEditorStyle::Get().GetWidgetStyle<FCheckBoxStyle>("VexKitEditor.NodeFlags.Display"))
				.IsChecked_Lambda([this]() { return Node->GetDataNode().bDisplay ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
				.OnCheckStateChanged(this, &SVexKitAssetEdGraphNode::OnDisplayChanged)
			]
		]
	];

	GetOrAddSlot(ENodeZone::Right)
	.SlotSize(PinHorizontalBoxSize)
	.SlotOffset(FVector2D((Node->Size.X-PinHorizontalBoxSize.X)/2,(+Node->Size.Y+5)))
	.HAlign(HAlign_Center)
	[
		SAssignNew(BottomNodeBox, SHorizontalBox)		
	];
	GetOrAddSlot(ENodeZone::Left)
	.SlotSize(PinHorizontalBoxSize)
	.SlotOffset(FVector2D((Node->Size.X-PinHorizontalBoxSize.X)/2,-18))
	.HAlign(HAlign_Center)
	[
		SAssignNew(TopNodeBox, SHorizontalBox)
	];
	GetOrAddSlot(ENodeZone::BottomCenter)
	.SlotOffset(FVector2D(Node->Size.X,(Node->Size.Y-FontSize*3.0f/2.0f)/2))
	.VAlign(VAlign_Center)
	[
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.HAlign(HAlign_Fill)
		.VAlign(VAlign_Center)
		[
			SAssignNew(Label,SEditableText)
			.Text_Lambda([this]{ return Node->GetDataNode().InstanceName;})
			.OnTextCommitted_Lambda([this](const FText& InText, ETextCommit::Type TextCommitType){ Node->GetDataNode().InstanceName = InText; })
			.Clipping(EWidgetClipping::Inherit)
			.Font(FontDefault)
			.ColorAndOpacity(FLinearColor(1.0f,1.0f,1.0f,0.8))
		]
	];

	CreatePinWidgets();
}

void SVexKitAssetEdGraphNode::CreatePinWidgets()
{
	for(auto Pin: Node->Pins)
	{
		if(!Pin->bHidden)
		{
			TSharedPtr<SGraphPin> NewPin = SNew(SVexKitAssetEdGraphPin, Pin);
			AddPin(NewPin.ToSharedRef());
		}
	}
}

void SVexKitAssetEdGraphNode::OnBypassChanged(ECheckBoxState InNewState)
{
	const bool bValue = InNewState == ECheckBoxState::Checked;
	VexKitEvent.OnNodeStateChanged.ExecuteIfBound(Node->NodeGuid, EVexKitNodeState::Bypass, bValue);
}

void SVexKitAssetEdGraphNode::OnLockChanged(ECheckBoxState InNewState)
{
	const bool bValue = InNewState == ECheckBoxState::Checked;
	VexKitEvent.OnNodeStateChanged.ExecuteIfBound(Node->NodeGuid, EVexKitNodeState::Lock, bValue);
}

void SVexKitAssetEdGraphNode::OnTemplateChanged(ECheckBoxState InNewState)
{
	const bool bValue = InNewState == ECheckBoxState::Checked;
	VexKitEvent.OnNodeStateChanged.ExecuteIfBound(Node->NodeGuid, EVexKitNodeState::Template, bValue);
}

void SVexKitAssetEdGraphNode::OnDisplayChanged(ECheckBoxState InNewState)
{
	const bool bValue = InNewState == ECheckBoxState::Checked;
	VexKitEvent.OnNodeStateChanged.ExecuteIfBound(Node->NodeGuid, EVexKitNodeState::Display, bValue);
}

void SVexKitAssetEdGraphNode::AddPin(const TSharedRef<SGraphPin>& PinToAdd)
{
	PinToAdd->SetOwner(SharedThis(this));
	PinToAdd->SetColorAndOpacity(FLinearColor(0.9f,0.9f,0.9f,1.0f));
	PinToAdd->SetClipping(EWidgetClipping::ClipToBoundsAlways);

	const UEdGraphPin* PinObj = PinToAdd->GetPinObj();
	const bool bAdvancedParameter = (PinObj != nullptr) && PinObj->bAdvancedView;
	if (bAdvancedParameter)
	{
		PinToAdd->SetVisibility( TAttribute<EVisibility>(PinToAdd, &SGraphPin::IsPinVisibleAsAdvanced) );
	}

	if (PinToAdd->GetDirection() == EEdGraphPinDirection::EGPD_Input)
	{
		TopNodeBox->AddSlot()
		.AutoWidth()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Fill)
		.FillWidth(1.0f)
		.Padding(FMargin(1.0f,1.0f))
		[
			PinToAdd
		];
		InputPins.Add(PinToAdd);
	}
	else // Direction == EEdGraphPinDirection::EGPD_Output
	{
		BottomNodeBox->AddSlot()
		.AutoWidth()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Fill)
		.FillWidth(1.0f)
		.Padding(FMargin(1.0f,1.0f))
		[
			PinToAdd
		];
		OutputPins.Add(PinToAdd);
	}
}

void SVexKitAssetEdGraphPin::Construct(const FArguments& InArgs, UEdGraphPin* InPin)
{
	bUsePinColorForText = InArgs._UsePinColorForText;
	this->SetCursor(EMouseCursor::Default);

	SetVisibility(MakeAttributeSP(this, &SVexKitAssetEdGraphPin::GetPinVisiblity));

	GraphPinObj = InPin;
	check(GraphPinObj != NULL);

	const UEdGraphSchema* Schema = GraphPinObj->GetSchema();
	checkf(
		Schema, 
		TEXT("Missing schema for pin: %s with outer: %s of type %s"), 
		*(GraphPinObj->GetName()),
		GraphPinObj->GetOuter() ? *(GraphPinObj->GetOuter()->GetName()) : TEXT("NULL OUTER"), 
		GraphPinObj->GetOuter() ? *(GraphPinObj->GetOuter()->GetClass()->GetName()) : TEXT("NULL OUTER")
	);

	CachedImg_Pin_Connected = FAppStyle::Get().GetBrush( "Graph.Pin.Connected" );
	CachedImg_Pin_Disconnected = FAppStyle::Get().GetBrush( "Graph.Pin.Disconnected" );

	const bool bIsInput = (GetDirection() == EGPD_Input);

	TSharedRef<SWidget> PinWidgetRef = SPinTypeSelector::ConstructPinTypeImage(
		MakeAttributeSP(this, &SVexKitAssetEdGraphPin::GetPinIcon ),
		MakeAttributeSP(this, &SVexKitAssetEdGraphPin::GetPinColor),
		MakeAttributeSP(this, &SVexKitAssetEdGraphPin::GetSecondaryPinIcon),
		MakeAttributeSP(this, &SVexKitAssetEdGraphPin::GetSecondaryPinColor));
	PinImage = PinWidgetRef;
	
	PinWidgetRef->SetCursor( 
		TAttribute<TOptional<EMouseCursor::Type> >::Create (
			TAttribute<TOptional<EMouseCursor::Type> >::FGetter::CreateRaw( this, &SVexKitAssetEdGraphPin::GetMyPinCursor )
		)
	);

	static const FName NAME_NoBorder("NoBorder");
	TSharedRef<SWidget> PinStatusIndicator =
		SNew(SButton)
		.ButtonStyle(FAppStyle::Get(), NAME_NoBorder)
		.Visibility(this, &SVexKitAssetEdGraphPin::GetPinStatusIconVisibility)
		.ContentPadding(0)
		.OnClicked(this, &SVexKitAssetEdGraphPin::ClickedOnPinStatusIcon)
		[
			SNew(SImage)
			.Image(this, &SVexKitAssetEdGraphPin::GetPinStatusIcon)
		];

	TSharedRef<SWidget> LabelWidget = GetLabelWidget(InArgs._PinLabelStyle);

	LabelAndValue =
		SNew(SWrapBox)
		.PreferredSize(150.f);

	if (!bIsInput)
	{
		LabelAndValue->AddSlot()
			.VAlign(VAlign_Center)
			[
				LabelWidget
			];
	}
	else
	{
		LabelAndValue->AddSlot()
			.VAlign(VAlign_Center)
			[
				LabelWidget
			];
	}

	TSharedPtr<SHorizontalBox> PinContent;

	if (bIsInput)
	{
		// Input pin
		FullPinHorizontalRowWidget = PinContent = 
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Fill)
			.Padding(0, 0, InArgs._SideToSideMargin, 0)
			[
				SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.HAlign(HAlign_Center)
				.AutoHeight()
				[
					PinWidgetRef
				]	
			]
		;
	}
	else
	{
		// Output pin
		FullPinHorizontalRowWidget = PinContent = SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Fill)
			.Padding(InArgs._SideToSideMargin, 0, 0, 0)
			[
				SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.HAlign(HAlign_Center)
				.AutoHeight()
				[
					PinWidgetRef
				]				
			]
		;
	}

	SBorder::Construct(SBorder::FArguments()
		.BorderImage(this, &SVexKitAssetEdGraphPin::GetPinBorder)
		.BorderBackgroundColor(this, &SVexKitAssetEdGraphPin::GetPinColor)
		.OnMouseButtonDown(this, &SVexKitAssetEdGraphPin::OnPinNameMouseDown)
		[
			SNew(SLevelOfDetailBranchNode)
			.UseLowDetailSlot(this, &SVexKitAssetEdGraphPin::UseLowDetailPinNames)
			.LowDetail()
			[
				PinWidgetRef
			]
			.HighDetail()
			[
				//PinWidgetRef
				PinContent.ToSharedRef()
			]
		]
	);
	
	
	// TSharedPtr<IToolTip> TooltipWidget = SNew(SToolTip)
	// 	.Text(this, &SVexKitAssetEdGraphPin::GetMyTooltipText)
	// ;
	//
	// SetToolTip(TooltipWidget);
	SetToolTip(nullptr);
}

FSlateColor SVexKitAssetEdGraphPin::GetPinColor() const
{
	return FLinearColor::White;
}

TSharedPtr<IToolTip> SVexKitAssetEdGraphPin::GetToolTip()
{
	return nullptr;
}

const FSlateBrush* SVexKitAssetEdGraphPin::GetPinIcon() const
{
	return SGraphPin::GetPinIcon();
}

TOptional<EMouseCursor::Type> SVexKitAssetEdGraphPin::GetMyPinCursor() const
{
	check(PinImage.IsValid());

	if (PinImage->IsHovered())
	{
		if (bIsMovingLinks)
		{
			return EMouseCursor::GrabHandClosed;
		}
		else
		{
			return EMouseCursor::Crosshairs;
		}
	}
	else
	{
		return EMouseCursor::Default;
	}
}

FText SVexKitAssetEdGraphPin::GetMyTooltipText() const
{
	return FText();
}

UE_ENABLE_OPTIMIZATION
