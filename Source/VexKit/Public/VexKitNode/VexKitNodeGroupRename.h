#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCreate.h"
#include "VexKitNodeGroupRename.generated.h"

USTRUCT(BlueprintType)
struct FVexKit_GroupRenameRule
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType GroupType = EVexKit_GroupType::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString GroupName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString NewName;
};

USTRUCT(BlueprintType)
struct FVexKitNodeGroupRenameParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") TArray<FVexKit_GroupRenameRule> Renames;
	FVexKitNodeGroupRenameParameter() { InputCount = 1; OutputCount = 1; Renames.Add(FVexKit_GroupRenameRule()); }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupRename : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupRename() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Rename"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.grouprename"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupRenameParameter::StaticStruct(); }
};
