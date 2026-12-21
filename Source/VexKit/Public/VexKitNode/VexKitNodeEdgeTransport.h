#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeTransport.generated.h"

// Edge Transport节点：沿边传输属性值
USTRUCT(BlueprintType)
struct FVexKitNodeEdgeTransportParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 要传输的属性名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="EdgeTransport")
	FString AttributeName = TEXT("value");
	
	// 传输距离（边数）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="EdgeTransport", meta=(ClampMin="1"))
	int32 Distance = 1;
	
	// 衰减因子
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="EdgeTransport", meta=(ClampMin="0.0", ClampMax="1.0"))
	double Decay = 0.5;
	
	FVexKitNodeEdgeTransportParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeTransport : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeTransport() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("Edge Transport"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgetransport"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeTransportParameter::StaticStruct(); }
};
