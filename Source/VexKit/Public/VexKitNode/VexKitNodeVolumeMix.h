#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeMix.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeMixMethod : uint8
{
	Copy = 0,
	Add = 1,
	Subtract = 2,
	Multiply = 3,
	Divide = 4,
	Diff = 5,
	Maximum = 6,
	Minimum = 7,
	Blend = 8,
};

// Volume Mix节点 - 混合两个Volume
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeMixParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString MixGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeMixMethod MixMethod = EVexKit_VolumeMixMethod::Add;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double BlendAmount = 0.5;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess")
	double DestPreAdd = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess")
	double DestPreMul = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess")
	double SourcePreAdd = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess")
	double SourcePreMul = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double PostAdd = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double PostMul = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bClampMin = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double ClampMinValue = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	bool bClampMax = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess")
	double ClampMaxValue = 1.0;
	
	FVexKitNodeVolumeMixParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeMix : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeMix() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Mix"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumemix"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeMixParameter::StaticStruct(); }
};
