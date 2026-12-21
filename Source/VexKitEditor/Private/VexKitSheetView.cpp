// Fill out your copyright notice in the Description page of Project Settings.


#include "..\Public\VexKitSheetView.h"
#include "VexKitAsset.h"
#include "RenderingThread.h"

void SVexKitSheetView::Construct(const FArguments& InArgs)
{
	Asset = InArgs._Asset;
	AttribOwner = EVexKit_AttribOwner::VERTEX;

	SAssignNew(HeaderRowWidget, SHeaderRow);

	ChildSlot
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.VAlign(VAlign_Top)
		.AutoHeight()
		[
			SNew(SHorizontalBox)
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.AutoWidth()
			[
				SNew(SCheckBox)
				.Style(FAppStyle::Get(), TEXT("Menu.RadioButton"))
				.IsChecked(this, &SVexKitSheetView::IsAttribOwnerChecked, EVexKit_AttribOwner::VERTEX)
				.OnCheckStateChanged(this, &SVexKitSheetView::OnAttribOwnerChanged, EVexKit_AttribOwner::VERTEX)
				[
					SNew(STextBlock).Text(FText::FromString("Vertex"))
				]
			]
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.AutoWidth()
			[
				SNew(SCheckBox)
				.Style(FAppStyle::Get(), TEXT("Menu.RadioButton"))
				.IsChecked(this, &SVexKitSheetView::IsAttribOwnerChecked, EVexKit_AttribOwner::POINT)
				.OnCheckStateChanged(this, &SVexKitSheetView::OnAttribOwnerChanged, EVexKit_AttribOwner::POINT)
				[
					SNew(STextBlock).Text(FText::FromString("Point"))
				]
			]
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.AutoWidth()
			[
				SNew(SCheckBox)
				.Style(FAppStyle::Get(), TEXT("Menu.RadioButton"))
				.IsChecked(this, &SVexKitSheetView::IsAttribOwnerChecked, EVexKit_AttribOwner::PRIMITIVE)
				.OnCheckStateChanged(this, &SVexKitSheetView::OnAttribOwnerChanged, EVexKit_AttribOwner::PRIMITIVE)
				[
					SNew(STextBlock).Text(FText::FromString("Primitive"))
				]
			]
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.AutoWidth()
			[
				SNew(SCheckBox)
				.Style(FAppStyle::Get(), TEXT("Menu.RadioButton"))
				.IsChecked(this, &SVexKitSheetView::IsAttribOwnerChecked, EVexKit_AttribOwner::GLOBAL)
				.OnCheckStateChanged(this, &SVexKitSheetView::OnAttribOwnerChanged, EVexKit_AttribOwner::GLOBAL)
				[
					SNew(STextBlock).Text(FText::FromString("Detail"))
				]
			]
			+SHorizontalBox::Slot()
			.HAlign(HAlign_Left)
			.AutoWidth()
			.Padding(20.0f, 0.0f, 0.0f, 0.0f)
			[
				SNew(SCheckBox)
				.IsChecked(this, &SVexKitSheetView::IsShowTopologyChecked)
				.OnCheckStateChanged(this, &SVexKitSheetView::OnShowTopologyChanged)
				[
					SNew(STextBlock).Text(FText::FromString("Show Topology"))
				]
			]
		]
		+ SVerticalBox::Slot()
		[
			SAssignNew(ListViewWidget, SListView<TSharedPtr<FInt64Vector2>>)
			.OnGenerateRow(this, &SVexKitSheetView::OnGenerateRow)
			.ListItemsSource(&DataRows)
			.HeaderRow(HeaderRowWidget)
		]
	];

	RefreshListView();
}

void SVexKitSheetView::ChangeGeo(const FVexKit_Geo& InGeo)
{
	Geo = InGeo;
	RefreshListView();
}

static FName AttribName_ID = TEXT("__ID__");
static FName AttribName_ID_ToDisplay = TEXT("ID");
static FName AttribName_P = TEXT("P");
static FName AttribName_PrimType = TEXT("PrimType");

// Topology column names
static FName TopoName_PointVertex = TEXT("pointvertex");
static FName TopoName_VertexPoint = TEXT("vertexpoint");
static FName TopoName_VertexPrim = TEXT("vertexprim");
static FName TopoName_VertexPrev = TEXT("vertexprev");
static FName TopoName_VertexNext = TEXT("vertexnext");
static FName TopoName_VertexHedgePrev = TEXT("vertexhedgeprev");
static FName TopoName_VertexHedgeNext = TEXT("vertexhedgenext");
static FName TopoName_PrimToVertex = TEXT("primtovertex");

void SVexKitSheetView::RefreshListView()
{
	HeaderRowWidget->ClearColumns();
	DataRows.Reset();
	ListViewWidget->ClearItemsSource();

	TArray<FName> AttribNames = {AttribName_ID};
	if(AttribOwner == EVexKit_AttribOwner::POINT)
	{
		AttribNames.Push(AttribName_P);
	}
	if(AttribOwner == EVexKit_AttribOwner::PRIMITIVE)
	{
		AttribNames.Push(AttribName_PrimType);
	}
	TArray<FName> ResultNames;
	Geo.Attributes.Get(AttribOwner).Data.GetKeys(ResultNames);
	AttribNames.Append(ResultNames);

	// Add topology columns if enabled
	if (bShowTopology)
	{
		switch (AttribOwner)
		{
		case EVexKit_AttribOwner::POINT:
			AttribNames.Push(TopoName_PointVertex);
			break;
		case EVexKit_AttribOwner::VERTEX:
			AttribNames.Push(TopoName_VertexPoint);
			AttribNames.Push(TopoName_VertexPrim);
			AttribNames.Push(TopoName_VertexPrev);
			AttribNames.Push(TopoName_VertexNext);
			AttribNames.Push(TopoName_VertexHedgePrev);
			AttribNames.Push(TopoName_VertexHedgeNext);
			break;
		case EVexKit_AttribOwner::PRIMITIVE:
			AttribNames.Push(TopoName_PrimToVertex);
			break;
		default: break;
		}
	}

	for (FName AttribName : AttribNames)
	{
		SHeaderRow::FColumn::FArguments Args = HeaderRowWidget->Column(AttribName);
		FText DisplayText = AttribName == AttribName_ID ? FText::FromName(AttribName_ID_ToDisplay) : FText::FromName(AttribName);

		Args
		.FillWidth(100.0f)
		.DefaultLabel(DisplayText)
		.DefaultTooltip(DisplayText);
		HeaderRowWidget->AddColumn(Args);
	}

	auto& IndexToOffset = Geo.Indices.Get(AttribOwner).IndexToOffset;
	const int64 RowCount = IndexToOffset.Num();
	DataRows.SetNum(RowCount);
	for(int64 Index = 0; Index < RowCount; ++Index)
	{
		const int64 Offset = IndexToOffset[Index];
		DataRows[Index] = MakeShared<FInt64Vector2>(FInt64Vector2{Index,Offset});
	}

	ListViewWidget->SetItemsSource(&DataRows);
	ListViewWidget->RebuildList();
}

TSharedRef<ITableRow> SVexKitSheetView::OnGenerateRow(TSharedPtr<FInt64Vector2> InRow, const TSharedRef<STableViewBase>& InOwnerTableView)
{
	return SNew(SVexKitSheetViewRow, InOwnerTableView)
		.Row(InRow)
		.Geo(&Geo)
		.AttribOwner(AttribOwner)
		.bShowTopology(bShowTopology)
		.ParentView(this);
}

ECheckBoxState SVexKitSheetView::IsAttribOwnerChecked(EVexKit_AttribOwner InAttribOwner) const
{
	const bool bChecked = InAttribOwner == this->AttribOwner;
	return bChecked ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
}

void SVexKitSheetView::OnAttribOwnerChanged(ECheckBoxState InCheckBoxState, EVexKit_AttribOwner InAttribOwner)
{
	if(this->AttribOwner != InAttribOwner)
	{
		this->AttribOwner = InAttribOwner;
		RefreshListView();
	}
}

ECheckBoxState SVexKitSheetView::IsShowTopologyChecked() const
{
	return bShowTopology ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
}

void SVexKitSheetView::OnShowTopologyChanged(ECheckBoxState InCheckBoxState)
{
	bShowTopology = (InCheckBoxState == ECheckBoxState::Checked);
	RefreshListView();
}

bool SVexKitSheetView::IsRowHovered(int64 Index) const
{
	if (!Asset.IsValid()) return false;
	auto& Hover = Asset->PolyEditContextGameThread.Hover;

	switch (AttribOwner)
	{
	case EVexKit_AttribOwner::POINT:
		return Hover.Points.Contains(static_cast<int32>(Index));
	case EVexKit_AttribOwner::PRIMITIVE:
		return Hover.Prims.Contains(static_cast<int32>(Index));
	default:
		return false;
	}
}

bool SVexKitSheetView::IsRowSelected(int64 Index) const
{
	if (!Asset.IsValid()) return false;
	auto& Select = Asset->PolyEditContextGameThread.Select;

	switch (AttribOwner)
	{
	case EVexKit_AttribOwner::POINT:
		return Select.Points.Contains(static_cast<int32>(Index));
	case EVexKit_AttribOwner::PRIMITIVE:
		return Select.Prims.Contains(static_cast<int32>(Index));
	default:
		return false;
	}
}

// Helper: Get topology value at offset, convert to index
static int64 GetTopoIndex(const FVexKit_ATITopology& Topo, int64 Offset, const FVexKit_ATITopology& OffsetToIndex)
{
	if (Offset < 0 || !Topo.IsValidIndex(Offset)) return -1;
	int64 TargetOffset = const_cast<FVexKit_ATITopology&>(Topo)[Offset].Get<int64>();
	if (TargetOffset < 0 || !OffsetToIndex.IsValidIndex(TargetOffset)) return -1;
	return const_cast<FVexKit_ATITopology&>(OffsetToIndex)[TargetOffset].Get<int64>();
}

void SVexKitSheetViewRow::Construct(const FArguments& InArgs, const TSharedRef<STableViewBase>& InOwnerTableView)
{
	this->Row = InArgs._Row;
	this->Geo = InArgs._Geo ? *InArgs._Geo : FVexKit_Geo();
	this->AttribOwner = InArgs._AttribOwner;
	this->bShowTopology = InArgs._bShowTopology;
	this->ParentView = InArgs._ParentView;
	SMultiColumnTableRow<TSharedPtr<FInt64Vector2>>::Construct(FSuperRowType::FArguments(), InOwnerTableView);
}

TSharedRef<SWidget> SVexKitSheetViewRow::GenerateWidgetForColumn(const FName& InColumnName)
{
	TSharedPtr< SWidget > TableRowContent;
	static const FTextBlockStyle TextStyle = FTextBlockStyle(FCoreStyle::Get().GetWidgetStyle<FTextBlockStyle>("TinyText"))
		.SetFontSize(10);

	const int64 Index = (*Row)[0];
	const int64 Offset = (*Row)[1];

	// Reset ValueToDisplay for each column
	ValueToDisplay = FText::GetEmpty();

	FVexKit_Attribute* AttributePtr = nullptr;
	if(InColumnName == AttribName_ID)
	{
		ValueToDisplay = FText::FromString(FString::FromInt(Index));
	}
	// Handle topology columns
	else if (bShowTopology)
	{
		auto& PtIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& VtxIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::VERTEX);
		auto& PrimIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);

		int64 TopoValue = -1;
		bool bIsTopoColumn = true;

		if (InColumnName == TopoName_PointVertex)
		{
			TopoValue = GetTopoIndex(Geo.Topology.PointToVertex, Offset, VtxIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexPoint)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToPoint, Offset, PtIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexPrim)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToPrimitive, Offset, PrimIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexPrev)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToVertexPrev, Offset, VtxIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexNext)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToVertexNext, Offset, VtxIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexHedgePrev)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToHedgePrev, Offset, VtxIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_VertexHedgeNext)
		{
			TopoValue = GetTopoIndex(Geo.Topology.VertexToHedgeNext, Offset, VtxIndexMap.OffsetToIndex);
		}
		else if (InColumnName == TopoName_PrimToVertex)
		{
			TopoValue = GetTopoIndex(Geo.Topology.PrimitiveToVertex, Offset, VtxIndexMap.OffsetToIndex);
		}
		else
		{
			bIsTopoColumn = false;
		}

		if (bIsTopoColumn)
		{
			ValueToDisplay = FText::FromString(FString::Printf(TEXT("%lld"), TopoValue));
		}
	}

	if (ValueToDisplay.IsEmpty())
	{
		AttributePtr = Geo.GetAttrib(AttribOwner, InColumnName);

		if(!AttributePtr)
		{
			const EVexKit_AttribOwner AttribGroup = static_cast<EVexKit_AttribOwner>((static_cast<uint8>(AttribOwner)+GVexKit_AttribNum));
			AttributePtr = Geo.Attributes.Get(AttribGroup).Data.Find(InColumnName);
		}
		if(AttributePtr)
		{
			FString TextValue;
			const uint8* Value = (*AttributePtr)[Offset].GetMemory();
			AttributePtr->TypeTermBaseContext->ScriptStruct->ExportText(TextValue, Value, Value, nullptr, EPropertyPortFlags::PPF_None, nullptr);

			ValueToDisplay = FText::FromString(TextValue);
		}
	}

	SAssignNew(TableRowContent, SHorizontalBox)
		+ SHorizontalBox::Slot()
		.Padding(1.5f)
		.FillWidth(100.0f)
		[
			SNew(STextBlock)
			.Text(ValueToDisplay)
			.ColorAndOpacity_Lambda([this]()
			{
				if (!ParentView || !Row.IsValid()) return FLinearColor::White;
				const int64 RowIndex = (*Row)[0];
				if (ParentView->IsRowSelected(RowIndex))
				{
					return FLinearColor::Green;
				}
				if (ParentView->IsRowHovered(RowIndex))
				{
					return FLinearColor::Yellow;
				}
				return FLinearColor::White;
			})
			.HighlightColor(FLinearColor(0.f, 1.f, 0.f, 0.25f))
			.TextStyle(&TextStyle)
		];

	return TableRowContent.ToSharedRef();
}

void SVexKitSheetViewRow::UpdateHoverState(bool bHovered)
{
	if (!ParentView || !Row.IsValid()) return;

	UVexKitAsset* Asset = ParentView->Asset.Get();
	if (!IsValid(Asset)) return;

	const int64 Index = (*Row)[0];

	if (bHovered)
	{
		Asset->PolyEditContextGameThread.ResetHover();

		switch (AttribOwner)
		{
		case EVexKit_AttribOwner::POINT:
			Asset->PolyEditContextGameThread.Hover.Points.Add(static_cast<int32>(Index));
			break;
		case EVexKit_AttribOwner::PRIMITIVE:
			Asset->PolyEditContextGameThread.Hover.Prims.Add(static_cast<int32>(Index));
			break;
		default:
			break;
		}
	}
	else
	{
		Asset->PolyEditContextGameThread.ResetHover();
	}

	// Sync to render thread - 在游戏线程捕获数据副本
	FVexKitPolyEditContextDomain HoverCopy = Asset->PolyEditContextGameThread.Hover;
	ENQUEUE_RENDER_COMMAND(VexKitUpdatePolyEditContextFromSheet)(
		[Asset, HoverCopy](FRHICommandList& RHICmdList)
		{
			if (IsValid(Asset))
			{
				Asset->PolyEditContextRenderThread.Hover = HoverCopy;
			}
		});
}

FReply SVexKitSheetViewRow::OnMouseMove(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	UpdateHoverState(true);
	return SMultiColumnTableRow<TSharedPtr<FInt64Vector2>>::OnMouseMove(MyGeometry, MouseEvent);
}

void SVexKitSheetViewRow::OnMouseLeave(const FPointerEvent& MouseEvent)
{
	UpdateHoverState(false);
	SMultiColumnTableRow<TSharedPtr<FInt64Vector2>>::OnMouseLeave(MouseEvent);
}
