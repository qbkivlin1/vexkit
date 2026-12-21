#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSwitchIf.generated.h"

// Switch-If节点：根据条件选择输入
USTRUCT(BlueprintType)
struct FVexKitNodeSwitchIfParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 条件为true时选择输入0，否则选择输入1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Switch")
	bool bCondition = true;
	
	FVexKitNodeSwitchIfParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSwitchIf : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSwitchIf() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Switch If"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.switchif"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSwitchIfParameter::StaticStruct(); }
};
