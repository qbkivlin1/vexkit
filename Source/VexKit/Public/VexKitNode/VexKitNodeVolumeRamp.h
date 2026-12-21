#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeRamp.generated.h"

// Ramp控制点
USTRUCT(BlueprintType)
struct FVexKit_RampControlPoint
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	double Position = 0.0; // 0-1范围
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	double Value = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	FVector Color = FVector(1, 1, 1);
};

// Volume Ramp节点 - 基于ramp曲线重映射Volume值
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeRampParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString NewName; // 如果不为空，将体积的名称属性改为该名称
	
	// 输入体积中要映射的数值范围
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SourceMin = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SourceMax = 1.0;
	
	// 输出范围
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double DestMin = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double DestMax = 1.0;
	
	// 是否使用颜色渐变（生成3个体积）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUseColorRamp = false;
	
	// Ramp控制点
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	TArray<FVexKit_RampControlPoint> RampPoints;
	
	FVexKitNodeVolumeRampParameter()
	{
		InputCount = 1; OutputCount = 1;
		// 默认线性渐变
		FVexKit_RampControlPoint P0, P1;
		P0.Position = 0.0; P0.Value = 0.0; P0.Color = FVector(0, 0, 0);
		P1.Position = 1.0; P1.Value = 1.0; P1.Color = FVector(1, 1, 1);
		RampPoints.Add(P0);
		RampPoints.Add(P1);
	}
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeRamp : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeRamp() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Ramp"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeramp"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeRampParameter::StaticStruct(); }
};
