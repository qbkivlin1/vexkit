#pragma once
#include "CoreMinimal.h"
#include "VexKitDrawSettings.generated.h"

USTRUCT(BlueprintType)
struct FVexKitDrawSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="Settings")
	bool bDrawPrim = true;
	UPROPERTY(EditAnywhere, Category="Settings")
	bool bDrawEdge = true;
	UPROPERTY(EditAnywhere, Category="Settings")
	bool bDrawPoint = true;
	UPROPERTY(EditAnywhere, Category="Settings")
	bool bDisableBackfaceCulling = false;
	UPROPERTY(EditAnywhere, Category="Settings", meta=(EditCondition=bDrawPrim))
	bool bDrawPrimHitProxy = false;
	UPROPERTY(EditAnywhere, Category="Settings", meta=(EditCondition=bDrawEdge))
	bool bDrawEdgeHitProxy = false;
	UPROPERTY(EditAnywhere, Category="Settings", meta=(EditCondition=bDrawPoint))
	bool bDrawPointHitProxy = false;
	UPROPERTY(EditAnywhere, Category="Settings")
	uint32 PointSize = 2;
	UPROPERTY(EditAnywhere, Category="Settings")
	uint32 EdgeSize = 1;
	
	// Normal visualization
	UPROPERTY(EditAnywhere, Category="Normal")
	bool bDrawVertexNormal = false;
	UPROPERTY(EditAnywhere, Category="Normal")
	bool bDrawPointNormal = false;
	UPROPERTY(EditAnywhere, Category="Normal")
	bool bDrawPrimNormal = false;
	
	// Number visualization
	UPROPERTY(EditAnywhere, Category="Number")
	bool bDrawPtNum = false;
	UPROPERTY(EditAnywhere, Category="Number")
	bool bDrawVtxNum = false;
	UPROPERTY(EditAnywhere, Category="Number")
	bool bDrawPrimNum = false;
	
	// Volume visualization
	UPROPERTY(EditAnywhere, Category="Volume")
	bool bDrawVolume = true;
};
