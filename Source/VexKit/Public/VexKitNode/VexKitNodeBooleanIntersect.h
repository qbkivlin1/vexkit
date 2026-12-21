#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBoolean.h"
#include "VexKitNodeBooleanIntersect.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBooleanIntersectParameter : public FVexKitNodeBooleanParameter
{
	GENERATED_BODY()
	FVexKitNodeBooleanIntersectParameter() { Operation = EVexKit_BooleanOperation::Intersect; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBooleanIntersect : public UVexKitNodeBoolean
{
	GENERATED_BODY()
public:
	UVexKitNodeBooleanIntersect() : UVexKitNodeBoolean() { Name = TEXT("Boolean Intersect"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.intersectionanalysis"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanIntersectParameter::StaticStruct(); }
};
