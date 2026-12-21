#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribInterpolate.generated.h"

UENUM(BlueprintType)
enum class EVexKit_InterpolationMethod : uint8 { LINEAR UMETA(DisplayName="Linear"), CUBIC UMETA(DisplayName="Cubic"), SMOOTH UMETA(DisplayName="Smooth Step"), SMOOTHER UMETA(DisplayName="Smoother Step") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribInterpolateParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Attributes = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_InterpolationMethod InterpolationMethod = EVexKit_InterpolationMethod::LINEAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin=0.0, ClampMax=1.0)) double BlendFactor = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bInterpolatePosition = true;
	FVexKitNodeAttribInterpolateParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribInterpolate : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribInterpolate() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribInterpolate"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribinterpolate"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribInterpolateParameter::StaticStruct(); }
private:
	double ApplyInterpolation(double T, EVexKit_InterpolationMethod Method);
};
