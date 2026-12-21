#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeMerge.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeMergeMethod : uint8
{
	Copy = 0,
	Add = 1,
	Multiply = 2,
	Maximum = 3,
	Minimum = 4,
	Average = 5,
};

// Volume Merge节点 - 合并多个Volume到基础Volume
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeMergeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString MergeGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeMergeMethod MergeMethod = EVexKit_VolumeMergeMethod::Add;
	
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
	
	FVexKitNodeVolumeMergeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeMerge : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeMerge() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Merge"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumemerge"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeMergeParameter::StaticStruct(); }
};
