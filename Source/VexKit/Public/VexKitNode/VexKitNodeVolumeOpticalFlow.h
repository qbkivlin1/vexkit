#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeOpticalFlow.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeOpticalFlowParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 源Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	// 目标Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString GoalGroup;
	
	// 容差(抑制小尺度噪声)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Tolerance = 0.001;
	
	// 模糊窗口半径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 BlurringWindowRadius = 5;
	
	// 使用高斯滤波
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUseGaussianFilter = false;
	
	// 金字塔层数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 PyramidLevels = 3;
	
	// 金字塔缩放比例
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double PyramidScale = 0.5;
	
	// 每层迭代次数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 Iterations = 5;
	
	// 近似窗口半径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 ApproximationWindowRadius = 3;
	
	FVexKitNodeVolumeOpticalFlowParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeOpticalFlow : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeOpticalFlow() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Optical Flow"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeopticalflow"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeOpticalFlowParameter::StaticStruct(); }
};
