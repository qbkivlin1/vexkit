// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitAsset.h"
struct VEXKITEDITOR_API FVexKitEvent
{
	DECLARE_DELEGATE_OneParam(FOnNodeAdded, const TArray<FGuid> /* Guid */)
	DECLARE_DELEGATE_OneParam(FOnNodeDeleted, const TArray<FGuid> /* Guid */)
	DECLARE_DELEGATE_ThreeParams(FOnNodeStateChanged, const FGuid& /* Guid */, const EVexKitNodeState /* State */, const bool /* Value */)
	DECLARE_DELEGATE_OneParam(FOnNodeConnectionChanged, const FGuid& /* Guid */)

	FOnNodeAdded OnNodeAdded;
	FOnNodeDeleted OnNodeDeleted;
	FOnNodeStateChanged OnNodeStateChanged;
	FOnNodeConnectionChanged OnNodeConnectionChanged;
};
