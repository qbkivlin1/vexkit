#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeAnalysis.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeAnalysisType : uint8
{
	Gradient,        // 梯度（向量）
	GradientMag,     // 梯度长度（标量）
	Laplacian,       // 拉普拉斯算子（标量）
	Curvature,       // 曲率（标量）
	DivergenceX,     // X方向偏导
	DivergenceY,     // Y方向偏导
	DivergenceZ,     // Z方向偏导
};

// Volume Analysis节点 - 分析Volume属性
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeAnalysisParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeAnalysisType AnalysisType = EVexKit_VolumeAnalysisType::Gradient;
	
	// 是否原地修改（true则覆盖原Volume，false则创建新Volume）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bInPlace = true;
	
	FVexKitNodeVolumeAnalysisParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeAnalysis : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeAnalysis() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Analysis"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeanalysis"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeAnalysisParameter::StaticStruct(); }
};
