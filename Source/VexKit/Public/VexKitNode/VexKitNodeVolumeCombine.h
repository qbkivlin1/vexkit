#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeCombine.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeCombineOp : uint8
{
	Copy = 0,
	Add = 1,
	Subtract = 2,
	Multiply = 3,
	Divide = 4,
	Maximum = 5,
	Minimum = 6,
};

UENUM(BlueprintType)
enum class EVexKit_VolumeCombineAdjust : uint8
{
	None = 0,
	Scale = 1,
	ScaleAdd = 2,
	ScaleAddProcess = 3,
};

UENUM(BlueprintType)
enum class EVexKit_VolumeCombineProcess : uint8
{
	None = 0,
	Reciprocal = 1,
	Clamp01 = 2,
	ComplementClamp01 = 3,
	Threshold05 = 4,
};

// Volume Combine节点 - 组合多个Volume到单个Volume
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeCombineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Destination = TEXT("density");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	FString Source = TEXT("density");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	EVexKit_VolumeCombineOp Operation = EVexKit_VolumeCombineOp::Copy;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	EVexKit_VolumeCombineAdjust Adjust = EVexKit_VolumeCombineAdjust::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	double Scale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	double Add = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine")
	EVexKit_VolumeCombineProcess Process = EVexKit_VolumeCombineProcess::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combine", meta=(ClampMin="0.0", ClampMax="1.0"))
	double Blend = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double OverallScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bDoThreshold = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double Threshold = 0.5;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bClampMin = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double ClampMinValue = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bClampMax = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double ClampMaxValue = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bDeleteSourceVolumes = false;
	
	FVexKitNodeVolumeCombineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeCombine : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeCombine() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Combine"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumecombine"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeCombineParameter::StaticStruct(); }
};
