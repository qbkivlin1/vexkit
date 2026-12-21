#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribFade.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribFadeMode : uint8 { FADE_IN UMETA(DisplayName="Fade In"), FADE_OUT UMETA(DisplayName="Fade Out"), FADE_BOTH UMETA(DisplayName="Fade Both") };

UENUM(BlueprintType)
enum class EVexKit_AttribFadeShape : uint8 { LINEAR UMETA(DisplayName="Linear"), EASE_IN UMETA(DisplayName="Ease In"), EASE_OUT UMETA(DisplayName="Ease Out"), EASE_BOTH UMETA(DisplayName="Ease In/Out"), SMOOTH UMETA(DisplayName="Smooth") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribFadeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttribFadeMode FadeMode = EVexKit_AttribFadeMode::FADE_OUT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttribFadeShape FadeShape = EVexKit_AttribFadeShape::LINEAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double FadeDistance = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double TargetValue = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVector TargetVector = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribFadeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribFade : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribFade() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribFade"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribfade"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribFadeParameter::StaticStruct(); }
private:
	double CalculateFadeFactor(double Distance, double FadeDistance, EVexKit_AttribFadeShape Shape);
};
