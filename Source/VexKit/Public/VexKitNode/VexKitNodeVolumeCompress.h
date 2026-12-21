#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeCompress.generated.h"

// Volume Compress节点 - 压缩Volume数据
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeCompressParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	// 阈值 - 低于此值的体素将被设为0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Threshold = 0.001;
	
	// 是否使用绝对值比较
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUseAbsoluteValue = true;
	
	// 是否量化值（减少精度以压缩）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quantization")
	bool bQuantize = false;
	
	// 量化级别（值将被四舍五入到此精度）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quantization", meta=(ClampMin="0.0001"))
	double QuantizationStep = 0.01;
	
	// 是否裁剪边界（移除全零的边界层）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounds")
	bool bTrimBounds = false;
	
	// 裁剪后保留的边界padding
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bounds", meta=(ClampMin="0"))
	int32 BoundsPadding = 1;
	
	FVexKitNodeVolumeCompressParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeCompress : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeCompress() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Compress"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumecompress"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeCompressParameter::StaticStruct(); }
};
