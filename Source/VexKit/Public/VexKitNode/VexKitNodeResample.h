#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeResample.generated.h"

UENUM(BlueprintType)
enum class EVexKitResampleMethod : uint8 { EVEN_LENGTH UMETA(DisplayName = "Even Length Segments"), EVEN_X UMETA(DisplayName = "Even X Segments"), EVEN_Y UMETA(DisplayName = "Even Y Segments"), EVEN_Z UMETA(DisplayName = "Even Z Segments") };
UENUM(BlueprintType)
enum class EVexKitResampleMeasure : uint8 { ALONG_ARC UMETA(DisplayName = "Along Arc"), ALONG_CHORD UMETA(DisplayName = "Along Chord") };
UENUM(BlueprintType)
enum class EVexKitResampleTreatPolygonsAs : uint8 { STRAIGHT_EDGES UMETA(DisplayName = "Straight Edges"), SUBDIVISION_CURVES UMETA(DisplayName = "Subdivision Curves"), INTERPOLATING_CURVES UMETA(DisplayName = "Interpolating Curves") };

USTRUCT(BlueprintType)
struct FVexKitNodeResampleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bResampleByPolygonEdge = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitResampleMethod Method = EVexKitResampleMethod::EVEN_LENGTH;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitResampleMeasure Measure = EVexKitResampleMeasure::ALONG_ARC;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bMaxSegmentLength = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bMaxSegmentLength", EditConditionHides)) double Length = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bMaxSegments = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bMaxSegments", EditConditionHides)) int32 Segments = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bEvenLastSegmentSameLength = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bMaintainLastVertex = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bRandomizeFirstSegmentLength = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bCreateOnlyPoints = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitResampleTreatPolygonsAs TreatPolygonsAs = EVexKitResampleTreatPolygonsAs::STRAIGHT_EDGES;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString DistanceAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString TangentAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString CurveUAttribute;
	FVexKitNodeResampleParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeResample : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeResample() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Resample"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.resample"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeResampleParameter::StaticStruct(); }
private:
	double CalculateCurveLength(const TArray<FVector>& Points, bool bClosed, EVexKitResampleMeasure Measure);
	TArray<FVector> ResampleByLength(const TArray<FVector>& Points, double MaxLength, bool bClosed, const FVexKitNodeResampleParameter& Param);
	TArray<FVector> ResampleBySegments(const TArray<FVector>& Points, int32 Segments, bool bClosed, const FVexKitNodeResampleParameter& Param);
};
