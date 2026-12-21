#pragma once
#include "CoreMinimal.h"
#include "VexKitNode/VexKitNodeAttribNoise.h"
#include "VexKitNodeMountain.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeMountainParameter : public FVexKitNodeAttribNoiseParameter
{
	GENERATED_BODY()
	FVexKitNodeMountainParameter() : FVexKitNodeAttribNoiseParameter()
	{
		AttributeName = TEXT("P");
		AttributeType = EVexKit_AttributeType::VECTOR;
		AttributeClass = EVexKit_AttributeClass::POINT;
		Operation = EVexKit_GeoMode::ADD;
		bNoiseAlongVector = true;
		VectorAttribute = TEXT("N");
	}
};

UCLASS()
class VEXKIT_API UVexKitNodeMountain : public UVexKitNodeAttribNoise
{
	GENERATED_BODY()
public:
	UVexKitNodeMountain() : UVexKitNodeAttribNoise() { Category = TEXT("Deform"); Name = TEXT("Mountain"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.mountain"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeMountainParameter::StaticStruct(); }
};
