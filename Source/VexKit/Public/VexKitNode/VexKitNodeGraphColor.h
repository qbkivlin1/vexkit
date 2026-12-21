#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGraphColor.generated.h"

// Graph Color节点：为相邻的元素分配不同的颜色索引
USTRUCT(BlueprintType)
struct FVexKitNodeGraphColorParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 输出属性名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GraphColor")
	FString AttributeName = TEXT("color");
	
	// 随机种子
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="GraphColor")
	int32 Seed = 0;
	
	FVexKitNodeGraphColorParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGraphColor : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGraphColor() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("Graph Color"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.graphcolor"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGraphColorParameter::StaticStruct(); }
};
