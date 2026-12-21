#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtractTransform.generated.h"

// Extract Transform节点：提取几何体的变换信息作为属性
USTRUCT(BlueprintType)
struct FVexKitNodeExtractTransformParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 输出变换属性名前缀
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExtractTransform")
	FString AttributePrefix = TEXT("xform_");
	
	// 是否提取位置（质心）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExtractTransform")
	bool bExtractPosition = true;
	
	// 是否提取包围盒尺寸
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExtractTransform")
	bool bExtractSize = true;
	
	FVexKitNodeExtractTransformParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtractTransform : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeExtractTransform() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("Extract Transform"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.xform"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtractTransformParameter::StaticStruct(); }
};
