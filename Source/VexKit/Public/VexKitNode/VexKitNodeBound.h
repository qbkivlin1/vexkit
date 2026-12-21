#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeBound.generated.h"

UENUM(BlueprintType)
enum class EVexKit_BoundType : uint8 { BoundingBox UMETA(DisplayName = "Bounding Box"), BoundingSphere UMETA(DisplayName = "Bounding Sphere"), BoundingRectangle UMETA(DisplayName = "Bounding Rectangle (XY)") };

UENUM(BlueprintType)
enum class EVexKit_BoundOrientation : uint8 { XYZ UMETA(DisplayName = "XYZ (World Aligned)") };

USTRUCT(BlueprintType)
struct FVexKitNodeBoundParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") EVexKit_BoundType BoundType = EVexKit_BoundType::BoundingBox;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter", meta = (EditCondition = "BoundType == EVexKit_BoundType::BoundingBox")) EVexKit_BoundOrientation Orientation = EVexKit_BoundOrientation::XYZ;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") bool bKeepOriginal = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") bool bAddMinMaxAttribs = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") bool bCreateCentroid = false;
	FVexKitNodeBoundParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBound : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeBound() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Bound"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.bound"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBoundParameter::StaticStruct(); }
private:
	void CreateBoundingBox(FVexKit_VexContextInstance& VCI, const FVector& Min, const FVector& Max);
	void CreateBoundingSphere(FVexKit_VexContextInstance& VCI, const FVector& Center, double Radius, int32 Rows = 16, int32 Cols = 32);
	void CreateBoundingRectangle(FVexKit_VexContextInstance& VCI, const FVector& Min, const FVector& Max);
};
