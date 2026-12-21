#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGroupCreate.generated.h"

UENUM(BlueprintType)
enum class EVexKit_GroupType : uint8 { Points, Primitives, Edges, Vertices };

UENUM(BlueprintType)
enum class EVexKit_GroupCreateMode : uint8 { ByBoundingBox, ByNormal, Random, ByRange, ByAttribute, All };

USTRUCT(BlueprintType)
struct FVexKitNodeGroupCreateParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") FString GroupName = TEXT("group1");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupType GroupType = EVexKit_GroupType::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") EVexKit_GroupCreateMode Mode = EVexKit_GroupCreateMode::ByBoundingBox;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByBoundingBox")) FVector BoundsMin = FVector(-100, -100, -100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByBoundingBox")) FVector BoundsMax = FVector(100, 100, 100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByNormal")) FVector NormalDirection = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByNormal", ClampMin = "0.0", ClampMax = "180.0")) double NormalAngleThreshold = 45.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::Random", ClampMin = "0.0", ClampMax = "1.0")) double RandomRatio = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::Random")) int32 RandomSeed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByRange")) int64 RangeStart = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByRange")) int64 RangeEnd = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByAttribute")) FString AttributeName = TEXT("id");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByAttribute")) double AttributeMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group", meta = (EditCondition = "Mode == EVexKit_GroupCreateMode::ByAttribute")) double AttributeMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Group") bool bInvert = false;
	FVexKitNodeGroupCreateParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGroupCreate : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeGroupCreate() : UVexKitNodeBase() { Category = TEXT("Group"); Name = TEXT("Group Create"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.groupcreate"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGroupCreateParameter::StaticStruct(); }
};
