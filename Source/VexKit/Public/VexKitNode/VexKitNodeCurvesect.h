#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCurvesect.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CurvesectOperation : uint8 { CUT UMETA(DisplayName = "Cut"), EXTRACT UMETA(DisplayName = "Extract") };

UENUM(BlueprintType)
enum class EVexKit_CurvesectKeep : uint8 { KEEP_ALL UMETA(DisplayName = "Keep All"), KEEP_ODD UMETA(DisplayName = "Keep Odd"), KEEP_EVEN UMETA(DisplayName = "Keep Even"), KEEP_NONE UMETA(DisplayName = "Keep None") };

USTRUCT(BlueprintType)
struct FVexKitNodeCurvesectParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString FaceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString CutterGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_CurvesectOperation Operation = EVexKit_CurvesectOperation::CUT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bFindAllIntersections = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Tolerance = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation==EVexKit_CurvesectOperation::CUT", EditConditionHides)) EVexKit_CurvesectKeep LeftFacePieces = EVexKit_CurvesectKeep::KEEP_ALL;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation==EVexKit_CurvesectOperation::CUT", EditConditionHides)) EVexKit_CurvesectKeep RightFacePieces = EVexKit_CurvesectKeep::KEEP_ALL;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation==EVexKit_CurvesectOperation::EXTRACT", EditConditionHides)) bool bKeepOriginal = false;
	FVexKitNodeCurvesectParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCurvesect : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeCurvesect() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Curvesect"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.curvesect"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCurvesectParameter::StaticStruct(); }
private:
	struct FIntersection { double U1; double U2; FVector Position; };
	bool FindCurveIntersections(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, double Tolerance, TArray<FIntersection>& OutIntersections);
	bool FindClosestPoints(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, FIntersection& OutClosest);
	TArray<TArray<FVector>> SplitCurveAtUs(const TArray<FVector>& Points, const TArray<double>& Us, bool bClosed);
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	void GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT);
};
