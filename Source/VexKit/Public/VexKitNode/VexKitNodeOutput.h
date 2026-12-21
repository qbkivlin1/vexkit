#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeOutput.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeOutputParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	FVexKitNodeOutputParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeOutput : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeOutput() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Output"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.null"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeOutputParameter::StaticStruct(); }
};
