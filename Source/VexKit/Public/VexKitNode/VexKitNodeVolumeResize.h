#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeResize.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeResizeCombineMode : uint8
{
	Replace = 0,
	Intersect = 1,
	Union = 2,
};

// Volume Resize节点 - 调整Volume边界
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeResizeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeResizeCombineMode CombineMode = EVexKit_VolumeResizeCombineMode::Replace;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Size = FVector(1000, 1000, 1000);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FIntVector VoxelPadding = FIntVector(0, 0, 0);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepData = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limit")
	bool bLimitResolution = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Limit")
	FIntVector MaxResolution = FIntVector(256, 256, 256);
	
	FVexKitNodeVolumeResizeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeResize : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeResize() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Resize"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeresize"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeResizeParameter::StaticStruct(); }
};
