#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeMeasure.generated.h"

UENUM(BlueprintType)
enum class EVexKit_MeasureType : uint8 { PERIMETER, AREA, VOLUME, CURVATURE };

UENUM(BlueprintType)
enum class EVexKit_CurvatureType : uint8 { GAUSSIAN, MEAN, PRINCIPAL1, PRINCIPAL2 };

USTRUCT(BlueprintType)
struct FVexKitNodeMeasureParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_MeasureType MeasureType = EVexKit_MeasureType::AREA;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="MeasureType==EVexKit_MeasureType::CURVATURE")) EVexKit_CurvatureType CurvatureType = EVexKit_CurvatureType::MEAN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("area");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::PRIMITIVE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bAccumulateToDetail = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bAccumulateToDetail")) FString DetailAttributeName = TEXT("total_area");
	FVexKitNodeMeasureParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeMeasure : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeMeasure() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Measure"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.measure"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeMeasureParameter::StaticStruct(); }
};
