// Fill out your copyright notice in the Description page of Project Settings.


#include "VexKitAssetToolkit.h"

#include "Async/Async.h"
#include "AssetViewerSettings.h"
#include "GraphEditorActions.h"
#include "IStructureDetailsView.h"
#include "SGraphEditorActionMenu.h"
#include "StaticMeshDescription.h"
#include "..\Public\VexKitSheetView.h"
#include "VexKitAssetEdGraphSchema.h"
#include "VexKitAssetEditor.h"
#include "VexKitAssetEditorStyle.h"
#include "VexKitAssetEditorViewport.h"
#include "VexKitDebugger.h"
#include "VexKitEditorViewportClient.h"
#include "VexKitGraphEditorActionMenu.h"
#include "Components/LineBatchComponent.h"
#include "Framework/Commands/GenericCommands.h"
#include "Slate/SceneViewport.h"
#include "UObject/SavePackage.h"
#include "VexKitNode/VexKitNodeAttribWrangle.h"
#include "Widgets/Layout/SScaleBox.h"

UE_DISABLE_OPTIMIZATION
#define LOCTEXT_NAMESPACE "VexKitAssetToolkit"

class UVexKitAssetSubsystem;
class SGraphActionMenu;
const FName FVexKitAssetToolkit::GraphTabID(TEXT("VexKitAssetToolkit_Graph"));
const FName FVexKitAssetToolkit::ParameterTabID(TEXT("VexKitAssetToolkit_Parameter"));
const FName FVexKitAssetToolkit::SheetTabID(TEXT("VexKitAssetToolkit_Sheet"));
const FName FVexKitAssetToolkit::DebuggerTabID(TEXT("VexKitAssetToolkit_Debugger"));

FVexKitAssetToolkit::FVexKitAssetToolkit(UAssetEditor* InOwningAssetEditor)
	: FBaseAssetToolkit(InOwningAssetEditor)
{
	// default layout.
	{
		VexKitDefaultLayout = FTabManager::NewLayout(FName(TEXT("VexKitLayout0")))
			->AddArea
			(
				FTabManager::NewPrimaryArea()
				->SetOrientation(Orient_Vertical)
				->Split
				(
					FTabManager::NewSplitter()->SetOrientation(Orient_Horizontal)
					->Split
					(
						FTabManager::NewSplitter()->SetOrientation(Orient_Vertical)
						->Split
						(
							FTabManager::NewStack()
							->SetSizeCoefficient(0.8f)
							->AddTab(ViewportTabID, ETabState::OpenedTab)
							->SetHideTabWell(true)
						)
						->Split
						(
							FTabManager::NewStack()
							->SetSizeCoefficient(0.2f)
							->AddTab(SheetTabID, ETabState::OpenedTab)
							->AddTab(DebuggerTabID, ETabState::OpenedTab)
							->SetForegroundTab(SheetTabID)
						)
					)
					->Split
					(
						FTabManager::NewSplitter()->SetOrientation(Orient_Vertical)
						->Split
						(
							FTabManager::NewStack()
							->SetSizeCoefficient(0.3f)
							->AddTab(ParameterTabID, ETabState::OpenedTab)
							->SetHideTabWell(true)
						)
						->Split
						(
							FTabManager::NewStack()
							->SetSizeCoefficient(0.7f)
							->AddTab(GraphTabID, ETabState::OpenedTab)
							->SetHideTabWell(true)
						)
					)
				)
			);
	}
	// event
	{
		VexKitEvent.OnNodeAdded.BindRaw(this, &FVexKitAssetToolkit::OnNodeAdded);
		VexKitEvent.OnNodeDeleted.BindRaw(this, &FVexKitAssetToolkit::OnNodeDeleted);
		VexKitEvent.OnNodeStateChanged.BindRaw(this, &FVexKitAssetToolkit::OnNodeStateChanged);
		VexKitEvent.OnNodeConnectionChanged.BindRaw(this, &FVexKitAssetToolkit::OnNodeConnectionChanged);
	}
	// sheet
	{

	}
	// graph
	{
		UVexKitAsset* Asset = GetAsset();
		Asset->EdGraph = EdGraph = NewObject<UVexKitAssetEdGraph>(Asset);
		EdGraph->Schema = UVexKitAssetEdGraphSchema::StaticClass();
		EdGraph->VexKitEvent = VexKitEvent;
		// PreviewStaticMesh = NewObject<UStaticMesh>();
		// PreviewStaticMeshDescription = UStaticMesh::CreateStaticMeshDescription();
		// PreviewStaticMeshComponent = NewObject<UStaticMeshComponent>();
		// PreviewStaticMeshComponent->SetStaticMesh(PreviewStaticMesh);
		PreviewComponent = NewObject<UVexKitMeshComponent>();
		PreviewComponent->SetAsset(Asset);
		PreviewComponent->RecreateRenderState_Concurrent();

		PreviewScene = MakeShareable(new FVexKitPreviewScene(FPreviewScene::ConstructionValues()));
		FPreviewSceneProfile Profile;
		Profile.bShowFloor = false;
		PreviewScene->UpdateScene(Profile);
		PreviewScene->AddComponent(PreviewComponent, FTransform::Identity);

		// create node.
		TMap<FGuid, UVexKitAssetEdGraphNode*> NodeMap;
		for (auto& [Guid, Struct] : Asset->DataNodeMap)
		{
			const FVexKitDataNode& DataNode = Struct.GetMutable<FVexKitDataNode>();
			if(DataNode.bDisplay)
			{
				DisplayNodeGuid = Guid;
			};
			UVexKitAssetEdGraphNode* NodeToSpawn = NewObject<UVexKitAssetEdGraphNode>(EdGraph);

			const FScopedTransaction Transaction(LOCTEXT("FVexKit_EdGraphSchemaAction_NewNode", "SpawnNode"));
			EdGraph->Modify();

			NodeToSpawn->NodePosX = DataNode.Position.X;
			NodeToSpawn->NodePosY = DataNode.Position.Y;
			NodeToSpawn->NodeGuid = Guid;
			NodeToSpawn->PostPasteNode();
			NodeToSpawn->AllocateDefaultPins();
			NodeToSpawn->VexKitEvent = VexKitEvent;
			EdGraph->AddNode(NodeToSpawn);
			NodeMap.Add(Guid, NodeToSpawn);
		}
		// create pin
		{
			for (auto& [Guid, Node] : NodeMap)
			{
				FVexKitDataNode& DataNode = Node->GetDataNode();
				for(int32 I = 0, N = DataNode.InputPins.Num(); I < N; ++I)
				{
					FVexKitDataNodePin& DataPin = DataNode.InputPins[I];
					UEdGraphPin* Pin = Node->FindPin(FString::FromInt(I), EGPD_Input);
					for (FVexKitDataNodeLink& DataLinkedTo : DataPin.LinkedTo)
					{
						UVexKitAssetEdGraphNode*& LinkedToNode = NodeMap[DataLinkedTo.Guid];
						UEdGraphPin* LinkedToPin = LinkedToNode->FindPin(FString::FromInt(DataLinkedTo.Index), EGPD_Output);
						Pin->LinkedTo.Add(LinkedToPin);
						LinkedToPin->LinkedTo.Add(Pin);
					}
				}
			}
		}
		// try cook.
		TryCook(DisplayNodeGuid);
	}
	// graph event
	{
		GraphEvent.OnCreateActionMenu = SGraphEditor::FOnCreateActionMenu::CreateRaw(this, &FVexKitAssetToolkit::OnCreateActionMenu);
		GraphEvent.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateRaw(this, &FVexKitAssetToolkit::OnSelectionChanged);
	}
	EmptyProperty = MakeShared<FStructOnScope>();
}

FVexKitAssetToolkit::~FVexKitAssetToolkit()
{
	// 等待异步 Cook 完成
	while (AsyncCookState.bCooking.load() && !AsyncCookState.bCookComplete.load())
	{
		FPlatformProcess::Sleep(0.01f);
	}
	AsyncCookState.Reset();
	
	// save asset.
	UVexKitAsset* Asset = GetAsset();
	{
		Asset->MarkPackageDirty();
		FSavePackageArgs FontSavePackageArgs;
		FontSavePackageArgs.TopLevelFlags = RF_Public | RF_Standalone;
		UPackage* Package = Asset->GetOutermost();
		FString const PackageName = Package->GetName();
		FString const PackageFileName = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
		FSavePackageArgs SaveArgs;
		SaveArgs.TopLevelFlags = RF_Standalone;
		SaveArgs.Error = GError;
		UPackage::SavePackage(Package, Asset, *PackageFileName, SaveArgs);
	}
	EdGraph->ConditionalBeginDestroy();
	EdGraph = nullptr;
	// PreviewStaticMesh->ConditionalBeginDestroy();
	// PreviewStaticMesh = nullptr;
	// PreviewStaticMeshDescription->ConditionalBeginDestroy();
	// PreviewStaticMeshDescription = nullptr;
	// PreviewStaticMeshComponent->ConditionalBeginDestroy();
	// PreviewStaticMeshComponent = nullptr;
	PreviewComponent->ConditionalBeginDestroy();
	PreviewComponent = nullptr;

	SelectedNodeGuid.Invalidate();
	DisplayNodeGuid.Invalidate();
	ParameterTitle.Reset();
	ParameterEditor.Reset();
	NodeInfoEditor.Reset();
	GraphEditor.Reset();
	ViewportEditor.Reset();
	SheetEditor.Reset();
	DebuggerTab.Reset();
	VexKitDefaultLayout.Reset();
	EmptyProperty.Reset();
}

void FVexKitAssetToolkit::AddReferencedObjects(FReferenceCollector& Collector)
{
	Collector.AddReferencedObject(EdGraph);
	// Collector.AddReferencedObject(PreviewStaticMesh);
	// Collector.AddReferencedObject(PreviewStaticMeshDescription);
	// Collector.AddReferencedObject(PreviewStaticMeshComponent);
	Collector.AddReferencedObject(PreviewComponent);
}

FString FVexKitAssetToolkit::GetReferencerName() const
{
return TEXT("FVexKitAssetToolkit");
}

void FVexKitAssetToolkit::RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FBaseAssetToolkit::RegisterTabSpawners(InTabManager);

	InTabManager->RegisterTabSpawner(GraphTabID, FOnSpawnTab::CreateSP(this, &FVexKitAssetToolkit::SpawnTab_Graph))
		.SetDisplayName(LOCTEXT("GraphTab", "Graph"))
		.SetGroup(AssetEditorTabsCategory.ToSharedRef())
		.SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "PhysicsAssetEditor.Tabs.Graph"));

	InTabManager->RegisterTabSpawner(ParameterTabID, FOnSpawnTab::CreateSP(this, &FVexKitAssetToolkit::SpawnTab_Parameter))
		.SetDisplayName(LOCTEXT("PropertyTab", "Parameter"))
		.SetGroup(AssetEditorTabsCategory.ToSharedRef())
		.SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.Details"));

	InTabManager->RegisterTabSpawner(SheetTabID, FOnSpawnTab::CreateSP(this, &FVexKitAssetToolkit::SpawnTab_Sheet))
		.SetDisplayName(LOCTEXT("SheetTab", "Sheet"))
		.SetGroup(AssetEditorTabsCategory.ToSharedRef())
		.SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.StatsViewer"));

	InTabManager->RegisterTabSpawner(DebuggerTabID, FOnSpawnTab::CreateSP(this, &FVexKitAssetToolkit::SpawnTab_Debugger))
		.SetDisplayName(LOCTEXT("DebuggerTab", "Debugger"))
		.SetGroup(AssetEditorTabsCategory.ToSharedRef())
		.SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.Debug"));
}

void FVexKitAssetToolkit::UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FBaseAssetToolkit::UnregisterTabSpawners(InTabManager);
	InTabManager->UnregisterTabSpawner(GraphTabID);
	InTabManager->UnregisterTabSpawner(ParameterTabID);
	InTabManager->UnregisterTabSpawner(SheetTabID);
	InTabManager->UnregisterTabSpawner(DebuggerTabID);
}

const TSharedRef<FTabManager::FLayout> FVexKitAssetToolkit::GetDefaultLayout() const
{
	return VexKitDefaultLayout.ToSharedRef();
}

TSharedRef<SDockTab> FVexKitAssetToolkit::SpawnTab_Graph(const FSpawnTabArgs& Args)
{
	TSharedPtr<SDockTab> GraphTab = SNew(SDockTab)
.Label(LOCTEXT("FVexKitAssetToolkit", "Graph"))
		[
			GraphEditor.ToSharedRef()
		];

	return GraphTab.ToSharedRef();
}

TSharedRef<SDockTab> FVexKitAssetToolkit::SpawnTab_Parameter(const FSpawnTabArgs& Args)
{
	TSharedPtr<SDockTab> ParameterTab = SNew(SDockTab)
.Label(LOCTEXT("FVexKitAssetToolkit", "Parameter"))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				ParameterTitle.ToSharedRef()
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				ParameterEditor->GetWidget().ToSharedRef()
			]
			+ SVerticalBox::Slot()
			.AutoHeight()
			[
				NodeInfoEditor->GetWidget().ToSharedRef()
			]
		];

	return ParameterTab.ToSharedRef();
}

TSharedRef<SDockTab> FVexKitAssetToolkit::SpawnTab_Sheet(const FSpawnTabArgs& Args)
{
	TSharedPtr<SDockTab> SheetTab = SNew(SDockTab)
.Label(LOCTEXT("FVexKitAssetToolkit", "Sheet"))
		[
			SheetEditor.ToSharedRef()
		];

	return SheetTab.ToSharedRef();
}

TSharedRef<SDockTab> FVexKitAssetToolkit::SpawnTab_Debugger(const FSpawnTabArgs& Args)
{
	TSharedPtr<SDockTab> Tab = SNew(SDockTab)
		.Label(LOCTEXT("DebuggerTabLabel", "Debugger"))
		[
			SAssignNew(DebuggerTab, SVexKitDebuggerTab)
		];

	DebuggerTab->SetAsset(GetAsset());

	return Tab.ToSharedRef();
}

void FVexKitAssetToolkit::CreateWidgets()
{

	FBaseAssetToolkit::CreateWidgets();
	GraphEditor = SNew(SVexKitAssetGraphEditor, VexKitEvent)
	.GraphToEdit(EdGraph)
	.GraphEvents(GraphEvent);

	FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
	DetailsViewArgs.bHideSelectionTip = true;
	DetailsViewArgs.bAllowSearch = false;
	FStructureDetailsViewArgs StructureDetailsViewArgs;
	StructureDetailsViewArgs.bShowAssets = true;
	StructureDetailsViewArgs.bShowClasses = true;
	StructureDetailsViewArgs.bShowObjects = true;
	StructureDetailsViewArgs.bShowInterfaces = true;
	ParameterEditor = PropertyEditorModule.CreateStructureDetailView(DetailsViewArgs, StructureDetailsViewArgs, EmptyProperty);
	ParameterEditor->GetOnFinishedChangingPropertiesDelegate().AddSP(this, &FVexKitAssetToolkit::OnParameterChanged);
	NodeInfoEditor = PropertyEditorModule.CreateStructureDetailView(DetailsViewArgs, StructureDetailsViewArgs, EmptyProperty);

	ParameterTitle = SNew(SHorizontalBox)
	.Visibility_Lambda([this](){ return SelectedNodeGuid.IsValid()?EVisibility::Visible : EVisibility::Hidden; })
	+ SHorizontalBox::Slot()
	.AutoWidth()
	.VAlign(VAlign_Center)
	.HAlign(HAlign_Center)
	.Padding(FMargin(5,5))
	[
		SNew(SScaleBox)
		.Stretch(EStretch::ScaleToFit)
		[
			SNew(SImage)
			.Image_Lambda([this](){ return FVexKitAssetEditorStyle::Get().GetBrush(SelectedNodeGuid.IsValid() ? GetAsset()->GetDataNode(SelectedNodeGuid).DefaultIcon : TEXT("")); })
			.DesiredSizeOverride(FVector2D(16.0f,16.0f))
		]
	]
	+ SHorizontalBox::Slot()
	.AutoWidth()
	.VAlign(VAlign_Center)
	.HAlign(HAlign_Center)
	[
		SNew(STextBlock)
		.Text_Lambda([this] { return SelectedNodeGuid.IsValid() ? FText::FromName(GetAsset()->GetDataNode(SelectedNodeGuid).DefaultName) : FText::FromString(TEXT("")); })
	]
	+ SHorizontalBox::Slot()
	.AutoWidth()
	.VAlign(VAlign_Center)
	.HAlign(HAlign_Center)
	.Padding(3.f, 0.f)
	[
		SNew(SEditableText)
		.ColorAndOpacity(FStyleColors::ForegroundHeader)
		.Text_Lambda([this] { return SelectedNodeGuid.IsValid() ? GetAsset()->GetDataNode(SelectedNodeGuid).InstanceName : FText::FromString(TEXT("")); })
		.OnTextCommitted_Lambda([this](FText InText, ETextCommit::Type InCommitType){ if(SelectedNodeGuid.IsValid()){ GetAsset()->GetDataNode(SelectedNodeGuid).InstanceName = InText; }; })
	];

	SheetEditor = SNew(SVexKitSheetView).Asset(GetAsset());
}

AssetEditorViewportFactoryFunction FVexKitAssetToolkit::GetViewportDelegate()
{
	AssetEditorViewportFactoryFunction TempViewportDelegate = [this](FAssetEditorViewportConstructionArgs InArgs)
	{
		return SAssignNew(ViewportEditor, SVexKitAssetEditorViewport, InArgs)
			.EditorViewportClient(ViewportClient)
			.Toolkit(this);
	};

	return TempViewportDelegate;
}

TSharedPtr<FEditorViewportClient> FVexKitAssetToolkit::CreateEditorViewportClient() const
{
	// return FBaseAssetToolkit::CreateEditorViewportClient();
	TSharedPtr<FEditorViewportClient> Client = MakeShareable(new FVexKitEditorViewportClient(nullptr, const_cast<FVexKitAssetToolkit*>(this), PreviewScene.Get()));
	Client->SetRealtime(true);
	if (Client && Client->IsPerspective())
	{
		const FVector CameraLocation = FVector(100,100,100);
		const FVector LookAtTarget = FVector(0,0,0);
		const FRotator CameraRotation = (LookAtTarget - CameraLocation).ToOrientationQuat().Rotator();
		Client->SetViewLocationForOrbiting(CameraLocation);
		Client->SetViewLocation(CameraLocation);
		Client->SetViewRotation(CameraRotation);
	}

	return Client;
}

void FVexKitAssetToolkit::BringToolkitToFront()
{
	if (ToolkitHost.IsValid())
	{
		FBaseAssetToolkit::BringToolkitToFront();
	}
}

UVexKitAsset* FVexKitAssetToolkit::GetAsset()
{
	return Cast<UVexKitAsset>(Cast<UVexKitAssetEditor>(OwningAssetEditor)->GetObjectToEdit());
}

FActionMenuContent FVexKitAssetToolkit::OnCreateActionMenu(UEdGraph* InGraph, const FVector2D& InNodePosition, const TArray<UEdGraphPin*>& InDraggedPins, bool bAutoExpand, SGraphEditor::FActionMenuClosed InOnMenuClosed)
{
	TSharedRef<SVexKitGraphEditorActionMenu> Menu =
		SNew(SVexKitGraphEditorActionMenu)
		.GraphObj( InGraph )
		.NewNodePosition(InNodePosition)
		.DraggedFromPins(InDraggedPins)
		.AutoExpandActionMenu(bAutoExpand)
		.OnClosedCallback( InOnMenuClosed)
	;

	return FActionMenuContent( Menu, Menu->GetFilterTextBox() );
}

void FVexKitAssetToolkit::OnSelectionChanged(const FGraphPanelSelectionSet& InGraphPanelSelectionSet)
{
	TArray<UVexKitAssetEdGraphNode*> NodeSelections;
	for (const UObject* InObject : InGraphPanelSelectionSet)
	{
		if(const UVexKitAssetEdGraphNode* Node = Cast<UVexKitAssetEdGraphNode>(InObject))
		{
			NodeSelections.Push(const_cast<UVexKitAssetEdGraphNode*>(Node));
		}
	}
	if(NodeSelections.Num())
	{
		UVexKitAssetEdGraphNode*& FirstNode = NodeSelections[0];
		FVexKitDataNode& DataNode = FirstNode->GetDataNode();
		FInstancedStruct& Parameter = DataNode.Parameter;
		ParameterEditor->SetStructureData(MakeShared<FStructOnScope>(Parameter.GetScriptStruct(), Parameter.GetMutableMemory()));
		NodeInfoEditor->SetStructureData(MakeShared<FStructOnScope>(FVexKitDataNode::StaticStruct(), reinterpret_cast<uint8*>(&DataNode)));
		SelectedNodeGuid = FirstNode->NodeGuid;
		SheetEditor->ChangeGeo(DataNode.GeoInput.Outputs.Num() ? DataNode.GeoInput.Outputs[0] : FVexKit_Geo());
	}
	else
	{
		ParameterEditor->SetStructureData(EmptyProperty);
		NodeInfoEditor->SetStructureData(EmptyProperty);
		SelectedNodeGuid.Invalidate();
		SheetEditor->ChangeGeo(FVexKit_Geo());
	}
}

void FVexKitAssetToolkit::OnParameterChanged(const FPropertyChangedEvent& PropertyChangedEvent)
{
	UVexKitAsset* Asset = GetAsset();
	const FGuid& Guid = SelectedNodeGuid;
	if(!Guid.IsValid()) return;
	FVexKitDataNode& DataNode = Asset->GetDataNode(Guid);
	const bool bRefresh = Cast<UVexKitNodeBase>(DataNode.Klass->ClassDefaultObject)->OnParameterChanged(PropertyChangedEvent, DataNode);
	if(bRefresh) { ParameterEditor->GetDetailsView()->ForceRefresh(); }
	TryCook(Guid);
}

void FVexKitAssetToolkit::OnNodeAdded(const TArray<FGuid> InGuid)
{

}

void FVexKitAssetToolkit::OnNodeDeleted(const TArray<FGuid> InGuid)
{
	UVexKitAsset* Asset = GetAsset();
	// change state.
	for (const FGuid& Guid : InGuid)
	{
		if(SelectedNodeGuid == Guid)
		{
			OnSelectionChanged({});
		};
		if(DisplayNodeGuid == Guid)
		{
			OnNodeStateChanged(Guid, EVexKitNodeState::Display, false);
		};
	}
	// break link.
	for (const FGuid& Guid : InGuid)
	{
		FVexKitDataNode& DataNode = Asset->GetDataNode(Guid);
		for (FVexKitDataNodePin& InputPin : DataNode.InputPins)
		{
			for (FVexKitDataNodeLink& LinkedTo : InputPin.LinkedTo)
			{
				FVexKitDataNodePin& PinOther = Asset->GetDataNode(LinkedTo.Guid).OutputPins[LinkedTo.Index];
				const int32 Index = PinOther.LinkedTo.IndexOfByPredicate([&](const FVexKitDataNodeLink& LinkedToOther) {return LinkedToOther.Guid == Guid;});
				if(Index != INDEX_NONE)
				{
					PinOther.LinkedTo.RemoveAt(Index);
				}
			}
		}
		for (FVexKitDataNodePin& OutputPin : DataNode.OutputPins)
		{
			for (FVexKitDataNodeLink& LinkedTo : OutputPin.LinkedTo)
			{
				FVexKitDataNodePin& PinOther = Asset->GetDataNode(LinkedTo.Guid).InputPins[LinkedTo.Index];
				const int32 Index = PinOther.LinkedTo.IndexOfByPredicate([&](const FVexKitDataNodeLink& LinkedToOther) {return LinkedToOther.Guid == Guid;});
				if(Index != INDEX_NONE)
				{
					PinOther.LinkedTo.RemoveAt(Index);
				}
			}
		}
	}

	// refresh cook.
	for (const FGuid& Guid : InGuid)
	{
		TryCook(Guid);
	}

	// remove node.
	for (const FGuid& Guid : InGuid)
	{
		Asset->DataNodeMap.Remove(Guid);
	}

}


void FVexKitAssetToolkit::OnNodeStateChanged(const FGuid& InGuid, const EVexKitNodeState InNodeState, const bool InValue)
{
	UVexKitAsset* Asset = GetAsset();
	FVexKitDataNode& DataNode = Asset->GetDataNode(InGuid);
	switch(InNodeState)
	{
	case EVexKitNodeState::Template: { DataNode.bTemplate = InValue; break; }
	case EVexKitNodeState::Bypass: { DataNode.bBypass = InValue; break; }
	case EVexKitNodeState::Lock: { DataNode.bLock = InValue; break; }
	case EVexKitNodeState::Display:
		{
			if(InValue == false)
			{
				// do nothing.
			}
			else
			{
				if(DisplayNodeGuid.IsValid())
				{
					if(Asset->IsDataNodeExist(DisplayNodeGuid))
					{
						Asset->GetDataNode(DisplayNodeGuid).bDisplay = false;
					}
					DisplayNodeGuid.Invalidate();
				}
				DataNode.bDisplay = InValue;
				DisplayNodeGuid = InGuid;
				bCookDirty = true; // Display flag 改变时直接标记需要 Cook
			}
			break;
		}
	}

	TryCook(InGuid);
}

void FVexKitAssetToolkit::OnNodeConnectionChanged(const FGuid& InGuid)
{
	TryCook(InGuid);
}

void FVexKitAssetToolkit::Tick(float DeltaTime)
{
	// 检查异步 Cook 是否完成
	if (AsyncCookState.bCookComplete.load())
	{
		AsyncCookState.bCookComplete = false;
		OnAsyncCookComplete();
		AsyncCookState.bCooking = false;
	}
	
	// 如果有待处理的 Cook 且当前没有在 Cook
	if (bCookDirty && !AsyncCookState.bCooking.load())
	{
		bCookDirty = false;
		CookAsync(DisplayNodeGuid);
	}
}

TStatId FVexKitAssetToolkit::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(FVexKitAssetToolkit, STATGROUP_Tickables);
}

void FVexKitAssetToolkit::Cook(const FGuid& InCookGuid)
{
	UVexKitAsset* Asset = GetAsset();

	FDateTime SelectedNodePreCookTime;
	FVexKitDataNode* SelectedDataNodePtr = nullptr;
	if(SelectedNodeGuid.IsValid())
	{
		SelectedDataNodePtr = &Asset->GetDataNode(SelectedNodeGuid);
		SelectedNodePreCookTime = SelectedDataNodePtr->CookTime;
	}

	bool bCookSuccess = Asset->Cook(InCookGuid);
	bool bDisplayNodeValid = Asset->IsDataNodeExist(DisplayNodeGuid);
	if(bCookSuccess || !bDisplayNodeValid)
	{
		Asset->RefreshRHI();
	}

	if(InCookGuid == DisplayNodeGuid)
	{
		// PreviewComponent->Asset = Asset;
		PreviewComponent->MarkRenderStateDirty();

		if(auto Viewport = ViewportClient->Viewport)
		{
			Viewport->Invalidate();
		}
	}


	if(SelectedNodeGuid.IsValid())
	{
		if(SelectedNodePreCookTime != SelectedDataNodePtr->CookTime)
		{
			SheetEditor->ChangeGeo(SelectedDataNodePtr->GeoInput.Outputs.Num() ? SelectedDataNodePtr->GeoInput.Outputs[0] : FVexKit_Geo());
		}
	}
}

void FVexKitAssetToolkit::CookAsync(const FGuid& InCookGuid)
{
	// 如果已经在 Cook，标记 dirty 等下次
	if (AsyncCookState.bCooking.load())
	{
		bCookDirty = true;
		return;
	}
	
	AsyncCookState.bCooking = true;
	AsyncCookState.bCookComplete = false;
	AsyncCookState.CookGuid = InCookGuid;
	
	UVexKitAsset* Asset = GetAsset();
	
	// 在后台线程执行 Cook
	Async(EAsyncExecution::ThreadPool, [this, Asset, InCookGuid]()
	{
		bool bSuccess = Asset->Cook(InCookGuid);
		
		// 标记完成，等待主线程处理
		AsyncCookState.bCookSuccess = bSuccess;
		AsyncCookState.bCookComplete = true;
	});
}

void FVexKitAssetToolkit::OnAsyncCookComplete()
{
	UVexKitAsset* Asset = GetAsset();
	const FGuid& InCookGuid = AsyncCookState.CookGuid;
	bool bCookSuccess = AsyncCookState.bCookSuccess.load();
	
	// 以下必须在主线程执行（渲染资源操作）
	FDateTime SelectedNodePreCookTime;
	FVexKitDataNode* SelectedDataNodePtr = nullptr;
	if (SelectedNodeGuid.IsValid())
	{
		SelectedDataNodePtr = &Asset->GetDataNode(SelectedNodeGuid);
		SelectedNodePreCookTime = SelectedDataNodePtr->CookTime;
	}
	
	bool bDisplayNodeValid = Asset->IsDataNodeExist(DisplayNodeGuid);
	if (bCookSuccess || !bDisplayNodeValid)
	{
		Asset->RefreshRHI();
	}
	
	if (InCookGuid == DisplayNodeGuid)
	{
		PreviewComponent->MarkRenderStateDirty();
		if (auto Viewport = ViewportClient->Viewport)
		{
			Viewport->Invalidate();
		}
	}
	
	if (SelectedNodeGuid.IsValid() && SelectedDataNodePtr)
	{
		if (SelectedNodePreCookTime != SelectedDataNodePtr->CookTime)
		{
			SheetEditor->ChangeGeo(SelectedDataNodePtr->GeoInput.Outputs.Num() ? 
				SelectedDataNodePtr->GeoInput.Outputs[0] : FVexKit_Geo());
		}
	}
}

bool FVexKitAssetToolkit::IsUpstreamContainNode(const FGuid& InCookGuid, const FGuid& InDirtyGuid)
{
	UVexKitAsset* Asset = GetAsset();
	return  InCookGuid.IsValid() && Asset->IsUpstreamContainNode(InCookGuid, InDirtyGuid);
}

void FVexKitAssetToolkit::TryCook(const FGuid& InDirtyGuid)
{
	if(IsUpstreamContainNode(DisplayNodeGuid, InDirtyGuid))
	{
		bCookDirty = true;
	}
}

void FVexKitAssetToolkit::InvalidateViewport()
{
	if (PreviewComponent)
	{
		PreviewComponent->MarkRenderStateDirty();
	}
	if (ViewportClient && ViewportClient->Viewport)
	{
		ViewportClient->Viewport->Invalidate();
	}
}

void SVexKitAssetGraphEditor::Construct(const FArguments& InArgs, FVexKitEvent InVexKitEvent)
{
	VexKitEvent = InVexKitEvent;
	FGraphEditorCommands::Register();
	if(!GraphEditorCommands.IsValid())
	{
		GraphEditorCommands = MakeShareable(new FUICommandList);
		{
			GraphEditorCommands->MapAction(
				FGenericCommands::Get().Delete,
				FExecuteAction::CreateSP(this, &SVexKitAssetGraphEditor::DeleteNode)
			);
		}
	}

	SGraphEditor::FArguments Arguments;
	Arguments._AdditionalCommands = GraphEditorCommands;
	Arguments._GraphToEdit = InArgs._GraphToEdit;
	Arguments._GraphEvents = InArgs._GraphEvents;

	SGraphEditor::Construct(Arguments);
}

void SVexKitAssetGraphEditor::AddReferencedObjects(FReferenceCollector& Collector)
{
}

FString SVexKitAssetGraphEditor::GetReferencerName() const
{
return TEXT("SVexKitAssetGraphEditor");
}

void SVexKitAssetGraphEditor::DeleteNode()
{
	const FGraphPanelSelectionSet& SelectedNodes = GetSelectedNodes();
	if (SelectedNodes.Num() > 0)
	{
		TArray<FGuid> NodeGuids;
		TArray<UVexKitAssetEdGraphNode*> EdGraphNodes;
		for (const UObject* InObject : SelectedNodes)
		{
			if(const UVexKitAssetEdGraphNode* Node = Cast<UVexKitAssetEdGraphNode>(InObject))
			{
				UVexKitAssetEdGraphNode* EdGraphNode = const_cast<UVexKitAssetEdGraphNode*>(Node);
				NodeGuids.Push(EdGraphNode->NodeGuid);
				EdGraphNodes.Push(EdGraphNode);
			}
		}

		VexKitEvent.OnNodeDeleted.ExecuteIfBound(NodeGuids);

		for (UVexKitAssetEdGraphNode*& GraphNode : EdGraphNodes)
		{
			GraphNode->DestroyNode();
		}
	}
}

#undef LOCTEXT_NAMESPACE

UE_ENABLE_OPTIMIZATION
