#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCreate.h"
#include "VexKitNodeGroupCombine.generated.h"

UENUM(BlueprintType)
enum class EVexKit_GroupCombineOp : uint8 { Equals, Union, Intersect, Subtract, EqualsAllBut };

USTRUCT(BlueprintType)
struct FVexKit_GroupCombineRule
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString SourceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupCombineOp Operation = EVexKit_GroupCombineOp::Union;
};

USTRUCT(BlueprintType)
struct FVexKitNodeGroupCombineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType GroupType = EVexKit_GroupType::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString DestinationGroup = TEXT("combined");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") TArray<FVexKit_GroupCombineRule> Rules;
	FVexKitNodeGroupCombineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupCombine : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupCombine() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Combine"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.groupcombine"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupCombineParameter::StaticStruct(); }
};
