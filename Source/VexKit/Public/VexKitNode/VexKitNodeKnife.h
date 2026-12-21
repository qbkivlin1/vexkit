#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeClip.h"
#include "VexKitNodeKnife.generated.h"

// Knife节点已弃用，功能由Clip节点取代
// 此节点仅为兼容性保留，内部复用Clip实现

USTRUCT(BlueprintType)
struct FVexKitNodeKnifeParameter : public FVexKitNodeClipParameter
{
	GENERATED_BODY()
	FVexKitNodeKnifeParameter() { Keep = EVexKitClipKeep::All; }
};

UCLASS()
class VEXKIT_API UVexKitNodeKnife : public UVexKitNodeClip
{
	GENERATED_BODY()
public:
	UVexKitNodeKnife() : UVexKitNodeClip() { Name = TEXT("Knife"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.clip"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeKnifeParameter::StaticStruct(); }
};
