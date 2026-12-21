#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/SListView.h"
#include "VexKitType.h"  // 使用 Runtime 模块的 FVexDebugState

class UVexKitAsset;

// 调试行数据
struct FVexDebugLine
{
	int32 LineNumber = 0;
	FString Code;
	bool bHasBreakpoint = false;
	bool bCanBreak = false;  // 是否可以设置断点（在 LineTable 中有记录）
};

// 调试变量数据
struct FVexDebugVariable
{
	FString Name;
	FString Value;
	FString Type;
};

// VEX 节点信息（用于列表显示）
struct FVexDebugNodeInfo
{
	FGuid NodeGuid;
	FString NodeName;
	FString VexCode;
};

/**
 * 只读代码视图 - 显示代码、行号、断点
 */
class VEXKITEDITOR_API SVexKitDebugCodeView : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVexKitDebugCodeView) {}
		SLATE_EVENT(FSimpleDelegate, OnBreakpointsChanged)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	// 设置代码和有效断点行
	void SetCode(const FString& InCode, const TSet<int32>& ValidLines = {});

	// 断点管理
	void ToggleBreakpoint(int32 Line);
	void ClearBreakpoints();
	TSet<int32> GetBreakpoints() const;
	void SetBreakpoints(const TSet<int32>& InBreakpoints);

	// 当前执行行
	void SetCurrentLine(int32 Line);
	void ClearCurrentLine();

private:
	TSharedRef<ITableRow> GenerateLineRow(TSharedPtr<FVexDebugLine> Item, const TSharedRef<STableViewBase>& OwnerTable);
	FReply OnLineClicked(int32 LineNumber);

	TArray<TSharedPtr<FVexDebugLine>> Lines;
	TSharedPtr<SListView<TSharedPtr<FVexDebugLine>>> ListView;
	int32 CurrentLine = -1;
	FSimpleDelegate OnBreakpointsChanged;
};

/**
 * 调试器 Tab - 左侧节点列表，右侧代码+变量+控制
 */
class VEXKITEDITOR_API SVexKitDebuggerTab : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVexKitDebuggerTab) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	// 设置 Asset（用于获取节点列表和调试状态）
	void SetAsset(UVexKitAsset* InAsset);

	// 刷新节点列表
	void RefreshNodeList();

	// Tick 用于更新调试状态
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

private:
	// 获取当前 Asset 的调试状态
	FVexDebugState* GetDebugState() const;

	// 节点列表
	TSharedRef<ITableRow> GenerateNodeRow(TSharedPtr<FVexDebugNodeInfo> Item, const TSharedRef<STableViewBase>& OwnerTable);
	void OnNodeSelectionChanged(TSharedPtr<FVexDebugNodeInfo> Item, ESelectInfo::Type SelectInfo);

	// 变量列表
	TSharedRef<ITableRow> GenerateVariableRow(TSharedPtr<FVexDebugVariable> Item, const TSharedRef<STableViewBase>& OwnerTable);

	// 控制按钮
	FReply OnStartClicked();
	FReply OnContinueClicked();
	FReply OnStepClicked();
	FReply OnStopClicked();

	// 断点变化
	void OnBreakpointsChanged();

	// Asset
	TWeakObjectPtr<UVexKitAsset> Asset;

	// 节点列表
	TArray<TSharedPtr<FVexDebugNodeInfo>> NodeList;
	TSharedPtr<SListView<TSharedPtr<FVexDebugNodeInfo>>> NodeListView;
	TSharedPtr<FVexDebugNodeInfo> SelectedNode;

	// 代码视图
	TSharedPtr<SVexKitDebugCodeView> CodeView;

	// 变量列表
	TArray<TSharedPtr<FVexDebugVariable>> Variables;
	TSharedPtr<SListView<TSharedPtr<FVexDebugVariable>>> VariableListView;

	// 状态显示
	TSharedPtr<STextBlock> StatusText;
	TSharedPtr<STextBlock> ElementText;
	TSharedPtr<STextBlock> LineText;
};
