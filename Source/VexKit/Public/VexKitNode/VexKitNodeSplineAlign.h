#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineAlign.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeSplineAlignParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AlignTo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Bias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double LeftU = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightU = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightUEnd = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bIndividualAlignment = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTranslate = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bRotate = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVector AdditionalTranslate = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FRotator AdditionalRotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVector Scale = FVector::OneVector;
	FVexKitNodeSplineAlignParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineAlign : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineAlign() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Align"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.align"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineAlignParameter::StaticStruct(); }
private:
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	FVector GetTangentAtU(const TArray<FVector>& Points, double U, bool bClosed);
	FQuat GetOrientationAtU(const TArray<FVector>& Points, double U, bool bClosed);
};
