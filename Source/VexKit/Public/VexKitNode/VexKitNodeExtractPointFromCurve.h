#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtractPointFromCurve.generated.h"

// Extract Point from Curve节点：从曲线上提取指定位置的点
USTRUCT(BlueprintType)
struct FVexKitNodeExtractPointFromCurveParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 曲线参数 (0-1)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Extract", meta=(ClampMin="0.0", ClampMax="1.0"))
	double U = 0.5;
	
	// 要处理的组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Extract")
	FString Group;
	
	FVexKitNodeExtractPointFromCurveParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtractPointFromCurve : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeExtractPointFromCurve() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Extract Point from Curve"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.extractpointfromcurve"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtractPointFromCurveParameter::StaticStruct(); }
};
