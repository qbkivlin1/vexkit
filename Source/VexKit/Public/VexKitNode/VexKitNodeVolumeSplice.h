#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeSplice.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeSpliceBlend : uint8
{
	Replace,  // 直接替换
	Max,      // 取最大值
	Min,      // 取最小值
	Add,      // 相加
	Average   // 平均
};

// Volume Splice节点 - 将多个Volume拼接在一起
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeSpliceParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 第一输入的Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString DestinationGroup;
	
	// 第二输入的Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	// 混合模式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeSpliceBlend BlendMode = EVexKit_VolumeSpliceBlend::Max;
	
	// 混合权重（0-1）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double BlendWeight = 1.0;
	
	// 是否自动扩展目标Volume以包含源Volume
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bAutoExpand = true;
	
	FVexKitNodeVolumeSpliceParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeSplice : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeSplice() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Splice"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumesplice"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeSpliceParameter::StaticStruct(); }
};
