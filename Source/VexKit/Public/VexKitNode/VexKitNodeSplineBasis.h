#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineBasis.generated.h"

UENUM(BlueprintType)
enum class EVexKit_Parameterization : uint8 
{ 
	UNCHANGED UMETA(DisplayName = "Unchanged"),
	UNIFORM UMETA(DisplayName = "Uniform"),
	CHORD_LENGTH UMETA(DisplayName = "Chord Length"),
	CENTRIPETAL UMETA(DisplayName = "Centripetal"),
	ARC_LENGTH UMETA(DisplayName = "Approximate Arc Length")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineBasisParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bEditUBasis = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bEditUBasis", EditConditionHides)) EVexKit_Parameterization UParameterization = EVexKit_Parameterization::UNIFORM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bEditUBasis", EditConditionHides)) double UOrigin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bEditUBasis", EditConditionHides)) double ULength = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bEditUBasis", EditConditionHides)) double UScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bConcatenate = false;
	FVexKitNodeSplineBasisParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineBasis : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineBasis() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Basis"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.basis"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineBasisParameter::StaticStruct(); }
private:
	TArray<double> ComputeKnots(const TArray<FVector>& Points, EVexKit_Parameterization Method);
	TArray<FVector> ReparameterizeCurve(const TArray<FVector>& Points, const TArray<double>& OldKnots, const TArray<double>& NewKnots);
};
