#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeReduce.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeReduceOp : uint8
{
	Sum,      // 求和
	Average,  // 平均
	Min,      // 最小值
	Max,      // 最大值
	SumSq,    // 平方和
	RMS,      // 均方根
	Count,    // 非零体素计数
	Median    // 中位数
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeReduceParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeReduceOp ReduceOp = EVexKit_VolumeReduceOp::Average;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreateDetailAttrib = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString AttribName = TEXT("volume_reduce");
	
	FVexKitNodeVolumeReduceParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeReduce : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeReduce() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Reduce"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumereduce"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeReduceParameter::StaticStruct(); }
};
