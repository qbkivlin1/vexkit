#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeResample.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeResampleFilter : uint8
{
	Point = 0,
	Box = 1,
	Gaussian = 2,
	Catmull = 3,
};

UENUM(BlueprintType)
enum class EVexKit_VolumeResampleMode : uint8
{
	ByScale = 0,
	ByDivisions = 1,
	ByVoxelSize = 2,
};

// Volume Resample节点 - 重采样Volume分辨率
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeResampleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeResampleMode Mode = EVexKit_VolumeResampleMode::ByScale;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double ResolutionScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FIntVector SamplingDivs = FIntVector(10, 10, 10);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double NewVoxelSize = 100.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeResampleFilter Filter = EVexKit_VolumeResampleFilter::Gaussian;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double FilterScale = 1.0;
	
	FVexKitNodeVolumeResampleParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeResample : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeResample() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Resample"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeresample"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeResampleParameter::StaticStruct(); }
};
