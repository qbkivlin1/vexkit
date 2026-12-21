#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeBlur.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeBlurReduction : uint8
{
	Average = 0,
	Maximum = 1,
	Minimum = 2,
	Median = 3,
	Sum = 4,
};

// Volume Blur节点 - 对Volume进行模糊处理
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeBlurParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUseVoxelRadius = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Radius = 100.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FIntVector VoxelRadius = FIntVector(1, 1, 1);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeBlurReduction Reduction = EVexKit_VolumeBlurReduction::Average;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 Passes = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending")
	bool bEnableBlending = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending", meta=(ClampMin="0.0", ClampMax="1.0"))
	double OriginalBlendAmount = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending", meta=(ClampMin="0.0", ClampMax="1.0"))
	double BlurredBlendAmount = 1.0;
	
	FVexKitNodeVolumeBlurParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeBlur : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeBlur() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Blur"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeblur"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeBlurParameter::StaticStruct(); }
};
