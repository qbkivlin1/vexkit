#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCopyAndTransform.generated.h"

// Copy and Transform节点：复制并累积变换
USTRUCT(BlueprintType)
struct FVexKitNodeCopyAndTransformParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 复制次数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Copy", meta=(ClampMin="1"))
	int32 TotalNumber = 5;
	
	// 每次复制的变换
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Copy")
	FTransform Transform = FTransform::Identity;
	
	// 是否合并结果
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Copy")
	bool bMerge = true;
	
	// 是否添加copy属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Copy")
	bool bAddCopyAttribute = true;
	
	FVexKitNodeCopyAndTransformParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCopyAndTransform : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeCopyAndTransform() : UVexKitNodeBase() { Category = TEXT("Copy"); Name = TEXT("Copy and Transform"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.duplicate"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCopyAndTransformParameter::StaticStruct(); }
};
