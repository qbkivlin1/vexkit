#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCopy.generated.h"

UENUM(BlueprintType)
enum class EVexKit_GroupNameConflict : uint8 { Skip, Overwrite, AddSuffix };

USTRUCT(BlueprintType)
struct FVexKitNodeGroupCopyParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PrimitiveGroups = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PrimitiveGroupPrefix;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PointGroups = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString PointGroupPrefix;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString VertexGroups = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString VertexGroupPrefix;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupNameConflict ConflictResolution = EVexKit_GroupNameConflict::Overwrite;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bCopyEmptyGroups = true;
	FVexKitNodeGroupCopyParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupCopy : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupCopy() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Copy"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.groupcopy"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupCopyParameter::StaticStruct(); }
private:
	bool MatchPattern(const FString& GrpName, const FString& Pattern);
};
