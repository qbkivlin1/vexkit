#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBoolean.h"
#include "VexKitNodeBooleanShatter.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBooleanShatterParameter : public FVexKitNodeBooleanParameter
{
	GENERATED_BODY()
	FVexKitNodeBooleanShatterParameter() { Operation = EVexKit_BooleanOperation::Shatter; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBooleanShatter : public UVexKitNodeBoolean
{
	GENERATED_BODY()
public:
	UVexKitNodeBooleanShatter() : UVexKitNodeBoolean() { Name = TEXT("Boolean Shatter"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.shatter"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanShatterParameter::StaticStruct(); }
};
