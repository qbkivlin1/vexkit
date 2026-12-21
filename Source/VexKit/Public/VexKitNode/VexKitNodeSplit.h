#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplit.generated.h"

// Split节点：根据组将几何体分割到多个输出
USTRUCT(BlueprintType)
struct FVexKitNodeSplitParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 用于分割的组名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Split")
	FString Group;
	
	FVexKitNodeSplitParameter() { InputCount = 1; OutputCount = 2; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplit : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSplit() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Split"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.primitivesplit"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplitParameter::StaticStruct(); }
};
