#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyWire.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePolyWireParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire", meta=(ClampMin="0.001"))
	double WireRadius = 0.1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire")
	FString RadiusScaleAttrib;  // 浮点属性，与WireRadius相乘
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire", meta=(ClampMin="3", ClampMax="64"))
	int32 Divisions = 8;  // 截面圆的细分段数
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire", meta=(ClampMin="1", ClampMax="32"))
	int32 Segments = 1;  // 每条边被分割成的段数
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Joint")
	bool bPreventJointBuckling = true;  // 避免锐角转弯处塌陷
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Joint", meta=(ClampMin="1.0", ClampMax="10.0", EditCondition="bPreventJointBuckling"))
	double MaxJointScale = 2.0;  // 限制交点缩放的最大值
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Caps")
	bool bCapEnds = true;  // 是否封闭端点
	
	FVexKitNodePolyWireParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyWire : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyWire() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyWire"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polywire"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyWireParameter::StaticStruct(); }
};
