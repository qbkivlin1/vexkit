#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBoolean.h"
#include "VexKitNodeBooleanSubtract.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBooleanSubtractParameter : public FVexKitNodeBooleanParameter
{
	GENERATED_BODY()
	FVexKitNodeBooleanSubtractParameter() { Operation = EVexKit_BooleanOperation::Subtract; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBooleanSubtract : public UVexKitNodeBoolean
{
	GENERATED_BODY()
public:
	UVexKitNodeBooleanSubtract() : UVexKitNodeBoolean() { Name = TEXT("Boolean Subtract"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.boolean"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanSubtractParameter::StaticStruct(); }
};
