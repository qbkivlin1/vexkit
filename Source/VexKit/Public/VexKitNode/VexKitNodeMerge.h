#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeMerge.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeMergeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Merge")
	bool bMergeAttributes = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Merge")
	bool bMergeGroups = true;
	FVexKitNodeMergeParameter() { InputCount = 2; OutputCount = 1; bInputVariadic = true; }
};

UCLASS()
class VEXKIT_API UVexKitNodeMerge : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeMerge() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Merge"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.merge"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeMergeParameter::StaticStruct(); }
};