#include "VexKitDebugger.h"
#include "VexKitAsset.h"
#include "VexKitNode/VexKitNodeAttribWrangle.h"
#include "VexKitScriptSubsystem.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SSplitter.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Images/SImage.h"
#include "Styling/AppStyle.h"
#include "HAL/PlatformProcess.h"

#define LOCTEXT_NAMESPACE "VexKitDebugger"

// ==================== SVexKitDebugCodeView ====================

void SVexKitDebugCodeView::Construct(const FArguments& InArgs)
{
	OnBreakpointsChanged = InArgs._OnBreakpointsChanged;

	ChildSlot
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::GetBrush("ToolPanel.DarkGroupBorder"))
		.Padding(2)
		[
			SAssignNew(ListView, SListView<TSharedPtr<FVexDebugLine>>)
			.ListItemsSource(&Lines)
			.OnGenerateRow(this, &SVexKitDebugCodeView::GenerateLineRow)
			.SelectionMode(ESelectionMode::None)
		]
	];
}

void SVexKitDebugCodeView::SetCode(const FString& InCode, const TSet<int32>& ValidLines)
{
	Lines.Empty();

	TArray<FString> CodeLines;
	InCode.ParseIntoArrayLines(CodeLines, false);  // false = 保留空行

	// 用 Scanner 扫描代码，获取每行是否有有效 Token
	TSet<int32> LinesWithCode;
	{
		UVexKitScriptSubsystem::FReporter Reporter;
		UVexKitScriptSubsystem::FScanner Scanner(InCode, &Reporter);
		Scanner.bCommentToken = true;  // 需要注释 Token 来区分
		Scanner.Scan();

		for (const auto& Token : Scanner.Tokens)
		{
			// 跳过注释和 EOF
			if (Token.Type != EVexKit_TokenType::COMMENT && 
				Token.Type != EVexKit_TokenType::END_OF_FILE &&
				Token.Line > 0)
			{
				LinesWithCode.Add(Token.Line);
			}
		}
	}

	for (int32 i = 0; i < CodeLines.Num(); i++)
	{
		TSharedPtr<FVexDebugLine> Line = MakeShared<FVexDebugLine>();
		Line->LineNumber = i + 1;
		Line->Code = CodeLines[i];
		Line->bHasBreakpoint = false;
		// 只有有代码的行才能设置断点
		Line->bCanBreak = LinesWithCode.Contains(i + 1);
		Lines.Add(Line);
	}

	// 确保至少有一行
	if (Lines.Num() == 0)
	{
		TSharedPtr<FVexDebugLine> Line = MakeShared<FVexDebugLine>();
		Line->LineNumber = 1;
		Line->Code = TEXT("");
		Lines.Add(Line);
	}

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();
	}
}

void SVexKitDebugCodeView::ToggleBreakpoint(int32 LineNumber)
{
	for (auto& Line : Lines)
	{
		if (Line->LineNumber == LineNumber)
		{
			// 只允许在有效行设置断点
			if (Line->bCanBreak)
			{
				Line->bHasBreakpoint = !Line->bHasBreakpoint;
			}
			break;
		}
	}

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();
	}

	OnBreakpointsChanged.ExecuteIfBound();
}

void SVexKitDebugCodeView::ClearBreakpoints()
{
	for (auto& Line : Lines)
	{
		Line->bHasBreakpoint = false;
	}

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();
	}
}

TSet<int32> SVexKitDebugCodeView::GetBreakpoints() const
{
	TSet<int32> Result;
	for (const auto& Line : Lines)
	{
		if (Line->bHasBreakpoint)
		{
			Result.Add(Line->LineNumber);
		}
	}
	return Result;
}

void SVexKitDebugCodeView::SetBreakpoints(const TSet<int32>& InBreakpoints)
{
	for (auto& Line : Lines)
	{
		Line->bHasBreakpoint = InBreakpoints.Contains(Line->LineNumber);
	}

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();
	}
}

void SVexKitDebugCodeView::SetCurrentLine(int32 Line)
{
	CurrentLine = Line;

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();

		// 滚动到当前行
		for (const auto& LineData : Lines)
		{
			if (LineData->LineNumber == Line)
			{
				ListView->RequestScrollIntoView(LineData);
				break;
			}
		}
	}
}

void SVexKitDebugCodeView::ClearCurrentLine()
{
	CurrentLine = -1;

	if (ListView.IsValid())
	{
		ListView->RequestListRefresh();
	}
}

TSharedRef<ITableRow> SVexKitDebugCodeView::GenerateLineRow(TSharedPtr<FVexDebugLine> Item, const TSharedRef<STableViewBase>& OwnerTable)
{
	TWeakPtr<FVexDebugLine> WeakItem = Item;

	return SNew(STableRow<TSharedPtr<FVexDebugLine>>, OwnerTable)
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::GetBrush("WhiteBrush"))
		.BorderBackgroundColor_Lambda([this, WeakItem]()
		{
			if (auto Item = WeakItem.Pin())
			{
				return (Item->LineNumber == CurrentLine) ? FLinearColor(0.3f, 0.3f, 0.0f, 0.5f) : FLinearColor::Transparent;
			}
			return FLinearColor::Transparent;
		})
		.Padding(FMargin(0, 1))
		[
			SNew(SHorizontalBox)

			// 断点按钮区域
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(2, 0)
			.VAlign(VAlign_Center)
			[
				SNew(SBox)
				.WidthOverride(12)
				.HeightOverride(12)
				[
					SNew(SButton)
					.ButtonStyle(FAppStyle::Get(), "NoBorder")
					.ContentPadding(FMargin(0))
					.Cursor(EMouseCursor::Hand)
					.OnClicked_Lambda([this, WeakItem]()
					{
						if (auto Item = WeakItem.Pin())
						{
							// 只允许在有效行设置断点
							if (Item->bCanBreak)
							{
								Item->bHasBreakpoint = !Item->bHasBreakpoint;
								OnBreakpointsChanged.ExecuteIfBound();
								if (ListView.IsValid())
								{
									ListView->RequestListRefresh();
								}
							}
						}
						return FReply::Handled();
					})
					[
						SNew(SBox)
						.WidthOverride(12)
						.HeightOverride(12)
						.HAlign(HAlign_Center)
						.VAlign(VAlign_Center)
						// 只有有断点时才显示红色圆形
						.Visibility_Lambda([WeakItem]()
						{
							if (auto Item = WeakItem.Pin())
							{
								return Item->bHasBreakpoint ? EVisibility::Visible : EVisibility::Hidden;
							}
							return EVisibility::Hidden;
						})
						[
							SNew(SImage)
							.Image(FAppStyle::GetBrush("Icons.FilledCircle"))
							.ColorAndOpacity(FLinearColor(0.9f, 0.1f, 0.1f))
						]
					]
				]
			]

			// 行号
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(4, 0)
			.VAlign(VAlign_Center)
			[
				SNew(SBox)
				.MinDesiredWidth(30)
				.HAlign(HAlign_Right)
				[
					SNew(STextBlock)
					.Text(FText::AsNumber(Item->LineNumber))
					.Font(FCoreStyle::GetDefaultFontStyle("Mono", 9))
					.ColorAndOpacity_Lambda([this, WeakItem]()
					{
						if (auto Item = WeakItem.Pin())
						{
							if (Item->bHasBreakpoint) return FSlateColor(FLinearColor::Red);
							if (Item->LineNumber == CurrentLine) return FSlateColor(FLinearColor::Yellow);
						}
						return FSlateColor(FLinearColor(0.5f, 0.5f, 0.5f));
					})
				]
			]

			// 分隔线
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(4, 0)
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("|")))
				.ColorAndOpacity(FLinearColor(0.3f, 0.3f, 0.3f))
			]

			// 代码
			+ SHorizontalBox::Slot()
			.FillWidth(1.f)
			.Padding(4, 0)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(FText::FromString(Item->Code))
				.Font(FCoreStyle::GetDefaultFontStyle("Mono", 9))
				.ColorAndOpacity(FLinearColor(0.9f, 0.9f, 0.9f))
			]
		]
	];
}

FReply SVexKitDebugCodeView::OnLineClicked(int32 LineNumber)
{
	ToggleBreakpoint(LineNumber);
	return FReply::Handled();
}

// ==================== SVexKitDebuggerTab ====================

FVexDebugState* SVexKitDebuggerTab::GetDebugState() const
{
	if (Asset.IsValid() && Asset->DebugState.IsValid())
	{
		return Asset->DebugState.Get();
	}
	return nullptr;
}

void SVexKitDebuggerTab::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SVerticalBox)

		// 主内容区
		+ SVerticalBox::Slot()
		.FillHeight(1.f)
		[
			SNew(SSplitter)
			.Orientation(Orient_Horizontal)

			// 左侧：节点列表
			+ SSplitter::Slot()
			.Value(0.25f)
			[
				SNew(SVerticalBox)

				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SNew(STextBlock)
					.Text(LOCTEXT("VexNodes", "VEX Nodes"))
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
				]

				+ SVerticalBox::Slot()
				.FillHeight(1.f)
				[
					SNew(SBorder)
					.BorderImage(FAppStyle::GetBrush("ToolPanel.DarkGroupBorder"))
					.Padding(2)
					[
						SAssignNew(NodeListView, SListView<TSharedPtr<FVexDebugNodeInfo>>)
						.ListItemsSource(&NodeList)
						.OnGenerateRow(this, &SVexKitDebuggerTab::GenerateNodeRow)
						.OnSelectionChanged(this, &SVexKitDebuggerTab::OnNodeSelectionChanged)
						.SelectionMode(ESelectionMode::Single)
					]
				]
			]

			// 中间：代码视图
			+ SSplitter::Slot()
			.Value(0.5f)
			[
				SNew(SVerticalBox)

				// 代码标题 + 调试控制按钮
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SNew(SHorizontalBox)

					+ SHorizontalBox::Slot()
					.AutoWidth()
					.VAlign(VAlign_Center)
					[
						SNew(STextBlock)
						.Text(LOCTEXT("Code", "Code"))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
					]

					+ SHorizontalBox::Slot()
					.FillWidth(1.f)
					[
						SNullWidget::NullWidget
					]

					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(2, 0)
					[
						SNew(SButton)
						.Text(LOCTEXT("Continue", "▶"))
						.ToolTipText(LOCTEXT("ContinueTip", "Continue (F5)"))
						.OnClicked(this, &SVexKitDebuggerTab::OnContinueClicked)
					]

					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(2, 0)
					[
						SNew(SButton)
						.Text(LOCTEXT("Step", "→"))
						.ToolTipText(LOCTEXT("StepTip", "Step Over (F10)"))
						.OnClicked(this, &SVexKitDebuggerTab::OnStepClicked)
					]

					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(2, 0)
					[
						SNew(SButton)
						.Text(LOCTEXT("Stop", "■"))
						.ToolTipText(LOCTEXT("StopTip", "Stop Debugging"))
						.OnClicked(this, &SVexKitDebuggerTab::OnStopClicked)
					]
				]

				+ SVerticalBox::Slot()
				.FillHeight(1.f)
				[
					SAssignNew(CodeView, SVexKitDebugCodeView)
					.OnBreakpointsChanged(this, &SVexKitDebuggerTab::OnBreakpointsChanged)
				]
			]

			// 右侧：变量视图
			+ SSplitter::Slot()
			.Value(0.25f)
			[
				SNew(SVerticalBox)

				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SNew(STextBlock)
					.Text(LOCTEXT("Variables", "Variables"))
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
				]

				+ SVerticalBox::Slot()
				.FillHeight(1.f)
				[
					SNew(SBorder)
					.BorderImage(FAppStyle::GetBrush("ToolPanel.DarkGroupBorder"))
					.Padding(2)
					[
						SAssignNew(VariableListView, SListView<TSharedPtr<FVexDebugVariable>>)
						.ListItemsSource(&Variables)
						.OnGenerateRow(this, &SVexKitDebuggerTab::GenerateVariableRow)
						.SelectionMode(ESelectionMode::None)
					]
				]

				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SAssignNew(ElementText, STextBlock)
					.Text(LOCTEXT("ElementNone", "Element: -"))
				]

				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(4)
				[
					SAssignNew(LineText, STextBlock)
					.Text(LOCTEXT("LineNone", "Line: -"))
				]
			]
		]

		// 控制按钮
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(4)
		[
			SNew(SHorizontalBox)

			// Debug Toggle Button
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(2)
			[
				SNew(SButton)
				.Text_Lambda([this]()
				{
					auto* Debug = GetDebugState();
					return (Debug && Debug->bEnabled.load()) 
						? LOCTEXT("DebugOn", "🔴 Debug ON") 
						: LOCTEXT("DebugOff", "⚪ Debug OFF");
				})
				.OnClicked_Lambda([this]()
				{
					auto* Debug = GetDebugState();
					if (!Debug) return FReply::Handled();

					if (Debug->bEnabled.load())
					{
						Debug->Disable();
						CodeView->ClearCurrentLine();
						Variables.Empty();
						VariableListView->RequestListRefresh();
					}
					else
					{
						Debug->Enable();
					}
					return FReply::Handled();
				})
			]

			+ SHorizontalBox::Slot()
			.FillWidth(1.f)
			[
				SNullWidget::NullWidget
			]

			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(2)
			[
				SAssignNew(StatusText, STextBlock)
				.Text(LOCTEXT("StatusDisabled", "Disabled"))
				.ColorAndOpacity(FLinearColor::Gray)
			]
		]
	];
}

void SVexKitDebuggerTab::SetAsset(UVexKitAsset* InAsset)
{
	Asset = InAsset;
	RefreshNodeList();
}

void SVexKitDebuggerTab::RefreshNodeList()
{
	NodeList.Empty();

	if (!Asset.IsValid()) return;

	// 遍历所有节点，找出 AttribWrangle 节点
	for (auto& Pair : Asset->DataNodeMap)
	{
		FVexKitDataNode& DataNode = Pair.Value.GetMutable<FVexKitDataNode>();

		// 检查是否是 AttribWrangle 节点
		if (DataNode.Klass && DataNode.Klass->IsChildOf(UVexKitNodeAttributeWrangle::StaticClass()))
		{
			auto* Param = DataNode.Parameter.GetMutablePtr<FVexKitNodeAttribWrangleParameter>();
			if (Param)
			{
				TSharedPtr<FVexDebugNodeInfo> Info = MakeShared<FVexDebugNodeInfo>();
				Info->NodeGuid = DataNode.Guid;
				Info->NodeName = DataNode.InstanceName.IsEmpty() ? DataNode.DefaultName.ToString() : DataNode.InstanceName.ToString();
				Info->VexCode = Param->VexExpression;
				NodeList.Add(Info);
			}
		}
	}

	if (NodeListView.IsValid())
	{
		NodeListView->RequestListRefresh();
	}
}

void SVexKitDebuggerTab::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

	auto* Debug = GetDebugState();
	if (!Debug)
	{
		StatusText->SetText(LOCTEXT("StatusNoAsset", "No Asset"));
		StatusText->SetColorAndOpacity(FLinearColor::Gray);
		return;
	}

	if (Debug->bEnabled.load() && Debug->bPaused.load())
	{
		FScopeLock Lock(&Debug->SnapshotLock);

		// 如果暂停的节点和当前选中的不同，自动切换并更新代码
		bool bNodeSwitched = false;
		if (!SelectedNode.IsValid() || SelectedNode->NodeGuid != Debug->CurrentNodeGuid)
		{
			for (const auto& Node : NodeList)
			{
				if (Node->NodeGuid == Debug->CurrentNodeGuid)
				{
					// 手动更新代码视图（因为 SetSelection 可能不会立即触发回调）
					SelectedNode = Node;
					NodeListView->SetSelection(Node);
					CodeView->SetCode(Node->VexCode);
					
					// 恢复该节点的断点
					TSet<int32> Breakpoints;
					if (const auto* Lines = Debug->NodeBreakpoints.Find(Node->NodeGuid))
					{
						Breakpoints = *Lines;
					}
					CodeView->SetBreakpoints(Breakpoints);
					bNodeSwitched = true;
					break;
				}
			}
		}

		// 更新当前行
		CodeView->SetCurrentLine(Debug->CurrentLine);
		LineText->SetText(FText::Format(LOCTEXT("LineFmt", "Line: {0}"), FText::AsNumber(Debug->CurrentLine)));

		// 更新元素信息
		ElementText->SetText(FText::Format(LOCTEXT("ElementFmt", "Element: {0} / {1}"),
			FText::AsNumber(Debug->CurrentElement), FText::AsNumber(Debug->TotalElements)));

		// 更新变量
		Variables.Empty();
		for (const auto& Var : Debug->VariableSnapshot)
		{
			TSharedPtr<FVexDebugVariable> V = MakeShared<FVexDebugVariable>();
			V->Name = Var.Key;
			V->Value = Var.Value;
			Variables.Add(V);
		}
		VariableListView->RequestListRefresh();

		StatusText->SetText(LOCTEXT("StatusPaused", "Paused"));
		StatusText->SetColorAndOpacity(FLinearColor::Yellow);
	}
	else if (Debug->bEnabled.load())
	{
		StatusText->SetText(LOCTEXT("StatusEnabled", "Enabled"));
		StatusText->SetColorAndOpacity(FLinearColor::Green);
	}
	else
	{
		StatusText->SetText(LOCTEXT("StatusDisabled", "Disabled"));
		StatusText->SetColorAndOpacity(FLinearColor::Gray);
	}
}

TSharedRef<ITableRow> SVexKitDebuggerTab::GenerateNodeRow(TSharedPtr<FVexDebugNodeInfo> Item, const TSharedRef<STableViewBase>& OwnerTable)
{
	// 检查是否有断点
	auto* Debug = GetDebugState();
	TSet<int32> Breakpoints = Debug ? Debug->GetBreakpoints(Item->NodeGuid) : TSet<int32>();
	bool bHasBreakpoints = Breakpoints.Num() > 0;

	return SNew(STableRow<TSharedPtr<FVexDebugNodeInfo>>, OwnerTable)
	[
		SNew(SHorizontalBox)

		// 断点指示器
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.Padding(4, 2)
		.VAlign(VAlign_Center)
		[
			SNew(SBox)
			.WidthOverride(8)
			.HeightOverride(8)
			[
				SNew(SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("GenericWhiteBox"))
				.BorderBackgroundColor(bHasBreakpoints ? FLinearColor::Red : FLinearColor::Transparent)
				.Visibility(bHasBreakpoints ? EVisibility::Visible : EVisibility::Hidden)
			]
		]

		// 节点名称
		+ SHorizontalBox::Slot()
		.FillWidth(1.f)
		.Padding(4, 2)
		[
			SNew(STextBlock)
			.Text(FText::FromString(Item->NodeName))
		]
	];
}

void SVexKitDebuggerTab::OnNodeSelectionChanged(TSharedPtr<FVexDebugNodeInfo> Item, ESelectInfo::Type SelectInfo)
{
	SelectedNode = Item;

	if (Item.IsValid())
	{
		// 显示代码
		UE_LOG(LogTemp, Warning, TEXT("VexCode:\n%s"), *Item->VexCode);
		CodeView->SetCode(Item->VexCode);

		// 恢复断点
		auto* Debug = GetDebugState();
		TSet<int32> Breakpoints = Debug ? Debug->GetBreakpoints(Item->NodeGuid) : TSet<int32>();
		CodeView->SetBreakpoints(Breakpoints);
	}
	else
	{
		CodeView->SetCode(TEXT(""));
	}
}

TSharedRef<ITableRow> SVexKitDebuggerTab::GenerateVariableRow(TSharedPtr<FVexDebugVariable> Item, const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(STableRow<TSharedPtr<FVexDebugVariable>>, OwnerTable)
	[
		SNew(SHorizontalBox)

		+ SHorizontalBox::Slot()
		.AutoWidth()
		.Padding(4, 2)
		[
			SNew(STextBlock)
			.Text(FText::FromString(Item->Name))
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 9))
			.ColorAndOpacity(FLinearColor(0.7f, 0.9f, 1.0f))
		]

		+ SHorizontalBox::Slot()
		.AutoWidth()
		.Padding(4, 2)
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("=")))
			.ColorAndOpacity(FLinearColor(0.5f, 0.5f, 0.5f))
		]

		+ SHorizontalBox::Slot()
		.FillWidth(1.f)
		.Padding(4, 2)
		[
			SNew(STextBlock)
			.Text(FText::FromString(Item->Value))
			.Font(FCoreStyle::GetDefaultFontStyle("Mono", 9))
			.ColorAndOpacity(FLinearColor(0.9f, 0.9f, 0.9f))
		]
	];
}

void SVexKitDebuggerTab::OnBreakpointsChanged()
{
	if (!SelectedNode.IsValid()) return;

	auto* Debug = GetDebugState();
	if (!Debug) return;

	// 同步断点到调试状态
	TSet<int32> Breakpoints = CodeView->GetBreakpoints();

	Debug->ClearBreakpoints(SelectedNode->NodeGuid);
	for (int32 Line : Breakpoints)
	{
		Debug->SetBreakpoint(SelectedNode->NodeGuid, Line);
	}

	// 刷新节点列表（更新断点指示器）
	if (NodeListView.IsValid())
	{
		NodeListView->RequestListRefresh();
	}
}

FReply SVexKitDebuggerTab::OnStartClicked()
{
	auto* Debug = GetDebugState();
	if (Debug)
	{
		Debug->Enable();
		StatusText->SetText(LOCTEXT("StatusEnabled", "Enabled"));
		StatusText->SetColorAndOpacity(FLinearColor::Green);
	}
	return FReply::Handled();
}

FReply SVexKitDebuggerTab::OnContinueClicked()
{
	auto* Debug = GetDebugState();
	if (Debug)
	{
		Debug->Continue();
		CodeView->ClearCurrentLine();
	}
	return FReply::Handled();
}

FReply SVexKitDebuggerTab::OnStepClicked()
{
	auto* Debug = GetDebugState();
	if (Debug)
	{
		Debug->StepOver();
	}
	return FReply::Handled();
}

FReply SVexKitDebuggerTab::OnStopClicked()
{
	auto* Debug = GetDebugState();
	if (Debug)
	{
		Debug->Disable();
		CodeView->ClearCurrentLine();
		Variables.Empty();
		VariableListView->RequestListRefresh();
		StatusText->SetText(LOCTEXT("StatusDisabled", "Disabled"));
		StatusText->SetColorAndOpacity(FLinearColor::Gray);
	}
	return FReply::Handled();
}

#undef LOCTEXT_NAMESPACE
