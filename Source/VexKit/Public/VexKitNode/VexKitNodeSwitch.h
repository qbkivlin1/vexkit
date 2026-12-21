#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSwitch.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeSwitchParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Switch", meta=(ClampMin="0"))
	int32 SelectIndex = 0;
	FVexKitNodeSwitchParameter() { InputCount = 4; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSwitch : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSwitch() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Switch"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.switch"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSwitchParameter::StaticStruct(); }
};
