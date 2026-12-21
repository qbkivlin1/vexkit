#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupDelete.generated.h"

UENUM(BlueprintType)
enum class EVexKit_GroupDeleteType : uint8 { Any, Points, Primitives, Edges, Vertices };

USTRUCT(BlueprintType)
struct FVexKit_GroupDeleteRule
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bEnable = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupDeleteType GroupType = EVexKit_GroupDeleteType::Any;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString GroupNames = TEXT("*");
};

USTRUCT(BlueprintType)
struct FVexKitNodeGroupDeleteParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") TArray<FVexKit_GroupDeleteRule> Deletions;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bDeleteUnusedGroups = false;
	FVexKitNodeGroupDeleteParameter() { InputCount = 1; OutputCount = 1; Deletions.Add(FVexKit_GroupDeleteRule()); }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupDelete : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupDelete() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Delete"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.groupdelete"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupDeleteParameter::StaticStruct(); }
private:
	void DeleteGroups(FVexKit_Geo& Geo, EVexKit_AttribOwner GroupOwner, const FString& Pattern, bool bDeleteUnused);
	bool MatchPattern(const FString& GrpName, const FString& Pattern);
};
