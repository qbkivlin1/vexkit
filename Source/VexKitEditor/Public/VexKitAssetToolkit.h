// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitAssetEdGraph.h"
#include "VexKitAsset.h"
#include "VexKitAssetEditorViewport.h"
#include "VexKitEvent.h"
#include "VexKitMeshComponent.h"
#include "Tools/BaseAssetToolkit.h"
#include <atomic>

struct FCreateWidgetForActionData;

// 异步 Cook 状态
struct FVexKitAsyncCookState
{
	std::atomic<bool> bCooking{false};       // 正在异步 Cook
	std::atomic<bool> bCookComplete{false};  // Cook 完成，等待主线程处理
	std::atomic<bool> bCookSuccess{false};   // Cook 结果
	FGuid CookGuid;                          // 正在 Cook 的节点
	
	void Reset()
	{
		bCooking = false;
		bCookComplete = false;
		bCookSuccess = false;
		CookGuid.Invalidate();
	}
};
/**
 * 
 */
class VEXKITEDITOR_API FVexKitAssetToolkit : public FBaseAssetToolkit, public FSelfRegisteringEditorUndoClient, public FGCObject, public FTickableEditorObject 
{
public:
	FVexKitAssetToolkit(UAssetEditor* InOwningAssetEditor);
	~FVexKitAssetToolkit();
	virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	virtual FString GetReferencerName() const override;

	virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;

	virtual const TSharedRef<FTabManager::FLayout> GetDefaultLayout() const override;
	virtual TSharedRef<SDockTab> SpawnTab_Graph(const FSpawnTabArgs& Args);
	virtual TSharedRef<SDockTab> SpawnTab_Parameter(const FSpawnTabArgs& Args);
	virtual TSharedRef<SDockTab> SpawnTab_Sheet(const FSpawnTabArgs& Args);
	virtual TSharedRef<SDockTab> SpawnTab_Debugger(const FSpawnTabArgs& Args);
	virtual void CreateWidgets() override;
	virtual AssetEditorViewportFactoryFunction GetViewportDelegate() override;
	virtual TSharedPtr<FEditorViewportClient> CreateEditorViewportClient() const override;
	
	virtual void BringToolkitToFront() override;

	UVexKitAsset* GetAsset();

	FActionMenuContent OnCreateActionMenu(UEdGraph* InGraph, const FVector2D& InNodePosition, const TArray<UEdGraphPin*>& InDraggedPins, bool bAutoExpand, SGraphEditor::FActionMenuClosed InOnMenuClosed);
	void OnSelectionChanged(const FGraphPanelSelectionSet& InGraphPanelSelectionSet);
	void OnParameterChanged(const FPropertyChangedEvent& PropertyChangedEvent);

	/* VexKitEvent Begin */
	void OnNodeAdded(const TArray<FGuid> InGuid);
	void OnNodeDeleted(const TArray<FGuid> InGuid);
	void OnNodeStateChanged(const FGuid& InGuid, const EVexKitNodeState InNodeState, const bool InValue);
	void OnNodeConnectionChanged(const FGuid& InGuid);
	/* VexKitEvent End */

	//~ Begin FTickableEditorObject Interface
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	//~ End FTickableEditorObject Interface

	void Cook(const FGuid& InCookGuid);
	void CookAsync(const FGuid& InCookGuid);
	void OnAsyncCookComplete();
	bool IsCooking() const { return AsyncCookState.bCooking.load(); }
	bool IsUpstreamContainNode(const FGuid& InCookGuid, const FGuid& InDirtyGuid);
	void TryCook(const FGuid& InDirtyGuid);
	void InvalidateViewport();

public:
	// TObjectPtr<UStaticMesh> PreviewStaticMesh;
	// TObjectPtr<UStaticMeshDescription> PreviewStaticMeshDescription;
	// TObjectPtr<UStaticMeshComponent> PreviewStaticMeshComponent;
	TObjectPtr<UVexKitMeshComponent> PreviewComponent;

protected:
	FGuid SelectedNodeGuid;
	FGuid DisplayNodeGuid;
	static const FName GraphTabID;
	static const FName ParameterTabID;
	static const FName SheetTabID;
	static const FName DebuggerTabID;
	TSharedPtr<class SHorizontalBox> ParameterTitle;
	TSharedPtr<class IStructureDetailsView> ParameterEditor;
	TSharedPtr<class IStructureDetailsView> NodeInfoEditor;
	TSharedPtr<class SVexKitAssetGraphEditor> GraphEditor;
	TSharedPtr<class SVexKitAssetEditorViewport> ViewportEditor;
	TSharedPtr<class SVexKitSheetView> SheetEditor;
	TSharedPtr<class SVexKitDebuggerTab> DebuggerTab;
	TSharedPtr<FTabManager::FLayout> VexKitDefaultLayout;
	TObjectPtr<UVexKitAssetEdGraph> EdGraph;
	TSharedPtr<FVexKitPreviewScene> PreviewScene;
	
	SGraphEditor::FGraphEditorEvents GraphEvent;
	FVexKitEvent VexKitEvent;
	TSharedPtr<FStructOnScope> EmptyProperty;

	bool bCookDirty = false;
	FVexKitAsyncCookState AsyncCookState;
};

class VEXKITEDITOR_API SVexKitAssetGraphEditor : public SGraphEditor, public FGCObject
{
public:
	SLATE_BEGIN_ARGS( SVexKitAssetGraphEditor )
		: _AdditionalCommands( TSharedPtr<FUICommandList>() )
		, _GraphToEdit(nullptr)
	{}
		SLATE_ARGUMENT(TSharedPtr<FUICommandList>, AdditionalCommands)
		SLATE_ARGUMENT( UEdGraph*, GraphToEdit )
		SLATE_ARGUMENT(SGraphEditor::FGraphEditorEvents, GraphEvents)
	SLATE_END_ARGS()

	void Construct( const FArguments& InArgs , FVexKitEvent InVexKitEvent);
	virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	virtual FString GetReferencerName() const override;
public:
	void DeleteNode();
private:
	TSharedPtr<FUICommandList> GraphEditorCommands;
	FVexKitEvent VexKitEvent;
};
