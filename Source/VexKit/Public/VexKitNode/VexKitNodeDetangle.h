#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeDetangle.generated.h"

// Detangle节点：解开交叉的曲线（简化实现：通过微小偏移避免交叉）
USTRUCT(BlueprintType)
struct FVexKitNodeDetangleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 迭代次数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detangle", meta=(ClampMin="1", ClampMax="100"))
	int32 Iterations = 10;
	
	// 排斥距离
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detangle")
	double RepelDistance = 1.0;
	
	// 排斥强度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Detangle", meta=(ClampMin="0.0", ClampMax="1.0"))
	double RepelStrength = 0.5;
	
	FVexKitNodeDetangleParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeDetangle : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeDetangle() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Detangle"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.detangle"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeDetangleParameter::StaticStruct(); }
};
