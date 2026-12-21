#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCopy.h"
#include "VexKitNodeGroupTransfer.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeGroupTransferParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PrimitiveGroups = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PrimitiveGroupPrefix;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PointGroups = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PointGroupPrefix;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupNameConflict ConflictResolution = EVexKit_GroupNameConflict::Overwrite;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") double DistanceThreshold = 1000.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bCreateEmptyGroups = true;
	FVexKitNodeGroupTransferParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupTransfer : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupTransfer() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Transfer"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.grouptransfer"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupTransferParameter::StaticStruct(); }
private:
	bool MatchPattern(const FString& GrpName, const FString& Pattern);
};
