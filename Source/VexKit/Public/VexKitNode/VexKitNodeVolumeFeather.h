#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeFeather.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeFeatherMode : uint8
{
	ChangePerDistance,     // 单位距离内体积值的变化量
	ChangePerVoxel,        // 单个体素内体积值的变化量
	DistanceForUnitChange, // 体积值变化一个单位所需的距离
	VoxelsForUnitChange,   // 体积值变化一个单位所需的体素数
};

// Volume Feather节点 - 对Volume边缘进行羽化处理
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeFeatherParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeFeatherMode FeatherMode = EVexKit_VolumeFeatherMode::ChangePerVoxel;
	
	// 根据FeatherMode的不同，此值含义不同
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double FeatherValue = 0.1;
	
	// 勾选时限制体积值从高到低的下降速率（体积扩张）；取消时限制从低到高的上升速率（体积收缩）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bFeatherFromHighToLow = true;
	
	// 迭代次数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 Iterations = 1;
	
	FVexKitNodeVolumeFeatherParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeFeather : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeFeather() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Feather"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumefeather"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeFeatherParameter::StaticStruct(); }
};
