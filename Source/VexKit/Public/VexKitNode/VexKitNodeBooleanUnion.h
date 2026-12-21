#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBoolean.h"
#include "VexKitNodeBooleanUnion.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBooleanUnionParameter : public FVexKitNodeBooleanParameter
{
	GENERATED_BODY()
	FVexKitNodeBooleanUnionParameter() { Operation = EVexKit_BooleanOperation::Union; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBooleanUnion : public UVexKitNodeBoolean
{
	GENERATED_BODY()
public:
	UVexKitNodeBooleanUnion() : UVexKitNodeBoolean() { Name = TEXT("Boolean Union"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.boolean"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanUnionParameter::StaticStruct(); }
};
