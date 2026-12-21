#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCreate.h"
#include "VexKitNodeGroupExpand.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeGroupExpandParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString GroupName = TEXT("expanded");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString BaseGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType GroupType = EVexKit_GroupType::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bFloodFill = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "!bFloodFill")) int32 Steps = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString StepAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Constraints") bool bRestrictByNormal = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Constraints", meta = (EditCondition = "bRestrictByNormal", ClampMin = "0.0", ClampMax = "180.0")) double NormalSpreadAngle = 45.0;
	FVexKitNodeGroupExpandParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupExpand : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupExpand() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Expand"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.groupexpand"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupExpandParameter::StaticStruct(); }
};
