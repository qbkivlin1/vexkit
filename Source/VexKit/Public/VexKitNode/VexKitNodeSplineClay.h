#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineClay.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ClayMode : uint8 
{ 
	MATRIX UMETA(DisplayName = "Matrix"),
	VECTOR UMETA(DisplayName = "Vector"),
	POINT UMETA(DisplayName = "Point"),
	PRIMITIVE UMETA(DisplayName = "Primitive")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineClayParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bEditU = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bEditV = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditU", EditConditionHides)) double U = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditU", EditConditionHides)) double UBias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditU", EditConditionHides)) double USharpness = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditV", EditConditionHides)) double V = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditV", EditConditionHides)) double VBias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bEditV", EditConditionHides)) double VSharpness = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ClayMode Mode = EVexKit_ClayMode::VECTOR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Mode==EVexKit_ClayMode::VECTOR", EditConditionHides)) double Distance = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Mode==EVexKit_ClayMode::VECTOR", EditConditionHides)) bool bAlongNormal = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Mode==EVexKit_ClayMode::VECTOR && !bAlongNormal", EditConditionHides)) FVector Direction = FVector::UpVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Point", meta=(EditCondition="Mode==EVexKit_ClayMode::POINT", EditConditionHides)) FVector TargetPoint = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Matrix", meta=(EditCondition="Mode==EVexKit_ClayMode::MATRIX", EditConditionHides)) FVector Translate = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Matrix", meta=(EditCondition="Mode==EVexKit_ClayMode::MATRIX", EditConditionHides)) FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Matrix", meta=(EditCondition="Mode==EVexKit_ClayMode::MATRIX", EditConditionHides)) FVector Scale = FVector::OneVector;
	FVexKitNodeSplineClayParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineClay : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineClay() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Clay"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.clay"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineClayParameter::StaticStruct(); }
private:
	double ComputeWeight(double PointU, double TargetU, double Bias, double Sharpness);
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	FVector GetNormalAtU(const TArray<FVector>& Points, double U, bool bClosed);
};
