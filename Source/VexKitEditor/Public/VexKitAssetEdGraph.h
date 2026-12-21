// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitEvent.h"
#include "EdGraph/EdGraph.h"
#include "VexKitAssetEdGraph.generated.h"

/**
 * 
 */
UCLASS()
class VEXKITEDITOR_API UVexKitAssetEdGraph : public UEdGraph
{
	GENERATED_BODY()
public:
	FVexKitEvent VexKitEvent;
};
