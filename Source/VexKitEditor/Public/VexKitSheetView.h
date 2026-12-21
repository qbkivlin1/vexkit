// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "VexKitType.h"

class UVexKitAsset;

class SVexKitSheetView : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVexKitSheetView) {}
		SLATE_ARGUMENT(UVexKitAsset*, Asset)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

public:
	void ChangeGeo(const FVexKit_Geo& InGeo);
	void RefreshListView();
	void SetAsset(UVexKitAsset* InAsset) { Asset = InAsset; }
	
	// Check if a row should be highlighted based on PolyEditContext
	bool IsRowHovered(int64 Index) const;
	bool IsRowSelected(int64 Index) const;

private:
	TArray<TSharedPtr<FInt64Vector2>> DataRows;
	TSharedPtr<SListView<TSharedPtr<FInt64Vector2>>> ListViewWidget;
	TSharedPtr<SHeaderRow> HeaderRowWidget;

	TSharedRef< ITableRow > OnGenerateRow(TSharedPtr<FInt64Vector2> InRow, const TSharedRef< STableViewBase >& InOwnerTableView);

	ECheckBoxState IsAttribOwnerChecked(EVexKit_AttribOwner InAttribOwner) const;
	void OnAttribOwnerChanged(ECheckBoxState InCheckBoxState, EVexKit_AttribOwner InAttribOwner);
	ECheckBoxState IsShowTopologyChecked() const;
	void OnShowTopologyChanged(ECheckBoxState InCheckBoxState);

	FVexKit_Geo Geo;
	EVexKit_AttribOwner AttribOwner = EVexKit_AttribOwner::VERTEX;
	bool bShowTopology = false;
	TWeakObjectPtr<UVexKitAsset> Asset;
	
	friend class SVexKitSheetViewRow;
};

class SVexKitSheetViewRow : public SMultiColumnTableRow<TSharedPtr<FInt64Vector2>>
{
public:
	SLATE_BEGIN_ARGS(SVexKitSheetViewRow) 
		: _Row(nullptr)
		, _Geo(nullptr)
		, _AttribOwner(EVexKit_AttribOwner::VERTEX)
		, _bShowTopology(false)
		, _ParentView(nullptr)
	{}
		SLATE_ARGUMENT(TSharedPtr<FInt64Vector2>, Row)
		SLATE_ARGUMENT(FVexKit_Geo*, Geo)
		SLATE_ARGUMENT(EVexKit_AttribOwner, AttribOwner)
		SLATE_ARGUMENT(bool, bShowTopology)
		SLATE_ARGUMENT(SVexKitSheetView*, ParentView)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, const TSharedRef<STableViewBase>& InOwnerTableView);
	virtual TSharedRef< SWidget > GenerateWidgetForColumn(const FName& InColumnName) override;
	
	// Mouse events for hover synchronization
	virtual FReply OnMouseMove(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual void OnMouseLeave(const FPointerEvent& MouseEvent) override;

private:
	TSharedPtr<FInt64Vector2> Row;
	FVexKit_Geo Geo;
	EVexKit_AttribOwner AttribOwner = EVexKit_AttribOwner::VERTEX;
	bool bShowTopology = false;
	FText ValueToDisplay;
	SVexKitSheetView* ParentView = nullptr;
	
	void UpdateHoverState(bool bHovered);
};
