#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeDelete.generated.h"

UENUM(BlueprintType)
enum class EVexKit_DeleteTarget : uint8 { Points, Primitives, Edges };

UENUM(BlueprintType)
enum class EVexKit_DeleteMode : uint8 { ByGroup, ByExpression, ByBoundingBox, ByNormal, Random, ByRange };

UENUM(BlueprintType)
enum class EVexKit_DeleteOperation : uint8 { DeleteMatching, KeepMatching };

USTRUCT(BlueprintType)
struct FVexKitNodeDeleteParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete")
	EVexKit_DeleteTarget Target = EVexKit_DeleteTarget::Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete")
	EVexKit_DeleteMode Mode = EVexKit_DeleteMode::ByBoundingBox;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete")
	EVexKit_DeleteOperation Operation = EVexKit_DeleteOperation::DeleteMatching;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByGroup"))
	FString GroupName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByBoundingBox"))
	FVector BoundsMin = FVector(-100, -100, -100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByBoundingBox"))
	FVector BoundsMax = FVector(100, 100, 100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByNormal"))
	FVector NormalDirection = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByNormal", ClampMin="0.0", ClampMax="180.0"))
	double NormalAngleThreshold = 45.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::Random", ClampMin="0.0", ClampMax="1.0"))
	double RandomRatio = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::Random"))
	int32 RandomSeed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByRange"))
	int64 RangeStart = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete", meta=(EditCondition="Mode==EVexKit_DeleteMode::ByRange"))
	int64 RangeEnd = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Delete")
	bool bDeleteUnusedPoints = true;
	FVexKitNodeDeleteParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeDelete : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeDelete() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Delete"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.delete"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeDeleteParameter::StaticStruct(); }
};
