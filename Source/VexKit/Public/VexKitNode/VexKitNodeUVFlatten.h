#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeUVUnwrap.h"
#include "VexKitNodeUVFlatten.generated.h"

// UV Flatten节点，复用UVUnwrap实现
// 默认使用Spectral Conformal算法（对应Houdini的SCP）

USTRUCT(BlueprintType)
struct FVexKitNodeUVFlattenParameter : public FVexKitNodeUVUnwrapParameter
{
	GENERATED_BODY()
	FVexKitNodeUVFlattenParameter()
	{
		Algorithm = EVexKit_UVUnwrapAlgorithm::SPECTRAL;
		Strategy = EVexKit_UVUnwrapStrategy::ISLAND_BASED;
		SeamDetection = EVexKit_SeamDetectionMode::ADAPTIVE;
	}
};

UCLASS()
class VEXKIT_API UVexKitNodeUVFlatten : public UVexKitNodeUVUnwrap
{
	GENERATED_BODY()
public:
	UVexKitNodeUVFlatten() : UVexKitNodeUVUnwrap() { Name = TEXT("UV Flatten"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.uvflatten"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUVFlattenParameter::StaticStruct(); }
};
