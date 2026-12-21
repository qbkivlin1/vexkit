#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCreate.h"
#include "VexKitNodeGroupPromote.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeGroupPromoteParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType ConvertFrom = EVexKit_GroupType::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType ConvertTo = EVexKit_GroupType::Primitives;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString GroupName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString NewName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bKeepOriginalGroup = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bIncludeOnlyBoundary = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bIncludeOnlyContained = false;
	FVexKitNodeGroupPromoteParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupPromote : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupPromote() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Promote"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.grouppromote"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupPromoteParameter::StaticStruct(); }
};
