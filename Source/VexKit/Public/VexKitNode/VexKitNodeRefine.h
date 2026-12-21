#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeRefine.generated.h"

UENUM(BlueprintType)
enum class EVexKit_RefineMethod : uint8 { UNIFORM_DOMAIN UMETA(DisplayName = "Uniform Domain"), UNIFORM_ARC UMETA(DisplayName = "Uniform Arc Length") };

USTRUCT(BlueprintType)
struct FVexKitNodeRefineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double FirstU = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double SecondU = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1")) int32 Divisions = 2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_RefineMethod Method = EVexKit_RefineMethod::UNIFORM_DOMAIN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bUnrefine = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bUnrefine", EditConditionHides, ClampMin="0.0")) double UnrefineTolerance = 0.01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTreatPolygonsAsCurves = false;
	FVexKitNodeRefineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeRefine : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeRefine() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Refine"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.refine"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeRefineParameter::StaticStruct(); }
private:
	TArray<FVector> RefineCurve(const TArray<FVector>& Points, double FirstU, double SecondU, int32 Divisions, EVexKit_RefineMethod Method, bool bClosed);
	TArray<FVector> UnrefineCurve(const TArray<FVector>& Points, double Tolerance, bool bClosed);
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	void GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT);
};
