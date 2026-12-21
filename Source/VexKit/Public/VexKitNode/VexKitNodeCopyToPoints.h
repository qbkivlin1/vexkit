#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCopyToPoints.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeCopyToPointsParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FTransform Transform = FTransform::Identity;
	
	// 使用目标点的方向属性（orient/N/up）来旋转复制的几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	bool bTransformUsingPointOrientations = true;
	
	FVexKitNodeCopyToPointsParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCopyToPoints : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeCopyToPoints() : UVexKitNodeBase() { Category = TEXT("Primitive"); Name = TEXT("CopyToPoints"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.copytopoints"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCopyToPointsParameter::StaticStruct(); }
};
