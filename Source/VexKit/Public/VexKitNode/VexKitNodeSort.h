#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSort.generated.h"

UENUM(BlueprintType)
enum class EVexKitSortType : uint8 { NO_CHANGE UMETA(DisplayName = "No Change"), BY_VERTEX_ORDER UMETA(DisplayName = "By Vertex Order"), BY_X UMETA(DisplayName = "By X"), BY_Y UMETA(DisplayName = "By Y"), BY_Z UMETA(DisplayName = "By Z"), REVERSE UMETA(DisplayName = "Reverse"), RANDOM UMETA(DisplayName = "Random"), SHIFT UMETA(DisplayName = "Shift"), PROXIMITY_TO_POINT UMETA(DisplayName = "Proximity to Point"), ALONG_VECTOR UMETA(DisplayName = "Along Vector"), BY_ATTRIBUTE UMETA(DisplayName = "By Attribute"), SPATIAL_LOCALITY UMETA(DisplayName = "Spatial Locality") };

USTRUCT(BlueprintType)
struct FVexKitNodeSortParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points") FString PointGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points") EVexKitSortType PointSort = EVexKitSortType::NO_CHANGE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="PointSort==EVexKitSortType::RANDOM", EditConditionHides)) int32 Seed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="PointSort==EVexKitSortType::SHIFT", EditConditionHides)) int32 Offset = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="PointSort==EVexKitSortType::PROXIMITY_TO_POINT", EditConditionHides)) FVector Point = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="PointSort==EVexKitSortType::ALONG_VECTOR", EditConditionHides)) FVector Vector = FVector(0, 1, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="PointSort==EVexKitSortType::BY_ATTRIBUTE", EditConditionHides)) FString Attribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points") bool bReversePointSort = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Primitives") FString PrimitiveGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Primitives") EVexKitSortType PrimitiveSort = EVexKitSortType::NO_CHANGE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Primitives") bool bReversePrimitiveSort = false;
	FVexKitNodeSortParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSort : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSort() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Sort"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.sort"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSortParameter::StaticStruct(); }
};
