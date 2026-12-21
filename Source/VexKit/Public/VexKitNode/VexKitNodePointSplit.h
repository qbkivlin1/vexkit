#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePointSplit.generated.h"

// Point Split节点：在指定点处分割曲线
USTRUCT(BlueprintType)
struct FVexKitNodePointSplitParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 要分割的点组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PointSplit")
	FString Group;
	
	FVexKitNodePointSplitParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePointSplit : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePointSplit() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Point Split"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.splitpoints"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePointSplitParameter::StaticStruct(); }
};
