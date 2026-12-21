#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribBlur.generated.h"

UENUM(BlueprintType)
enum class EVexKit_BlurMethod : uint8
{
	UNIFORM UMETA(DisplayName="Uniform"),
	EDGE_LENGTH UMETA(DisplayName="Edge Length"),
};

UENUM(BlueprintType)
enum class EVexKit_BlurMode : uint8
{
	LAPLACIAN UMETA(DisplayName="Laplacian"),
	VOLUME_PRESERVING UMETA(DisplayName="Volume Preserving"),
	CUSTOM UMETA(DisplayName="Custom"),
};

UENUM(BlueprintType)
enum class EVexKit_BlurInfluenceType : uint8
{
	CONNECTIVITY UMETA(DisplayName="Connectivity"),
	PROXIMITY UMETA(DisplayName="Proximity"),
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribBlurParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Attributes = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	// Blur
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur") EVexKit_BlurMethod Method = EVexKit_BlurMethod::UNIFORM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur", meta=(ClampMin=1)) int32 Iterations = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur") EVexKit_BlurMode Mode = EVexKit_BlurMode::LAPLACIAN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur", meta=(EditCondition="Mode==EVexKit_BlurMode::LAPLACIAN", EditConditionHides)) double StepSize = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur", meta=(EditCondition="Mode==EVexKit_BlurMode::VOLUME_PRESERVING", EditConditionHides)) double CutoffFrequency = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur", meta=(EditCondition="Mode==EVexKit_BlurMode::CUSTOM", EditConditionHides)) double OddStepSize = 0.6307;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blur", meta=(EditCondition="Mode==EVexKit_BlurMode::CUSTOM", EditConditionHides)) double EvenStepSize = -0.6732;
	// Influence
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Influence") EVexKit_BlurInfluenceType InfluenceType = EVexKit_BlurInfluenceType::CONNECTIVITY;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Influence", meta=(EditCondition="InfluenceType==EVexKit_BlurInfluenceType::PROXIMITY", EditConditionHides)) double ProximityRadius = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Influence", meta=(EditCondition="InfluenceType==EVexKit_BlurInfluenceType::PROXIMITY", EditConditionHides)) int32 MaxNeighbors = 10;
	// Options
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options") FString WeightAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options") bool bUseAlphaAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options", meta=(EditCondition="bUseAlphaAttribute", EditConditionHides)) FString AlphaAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options") bool bPinBorderPoints = false;
	// Blending
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending") bool bEnableBlending = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending", meta=(EditCondition="bEnableBlending", EditConditionHides)) double OriginalBlendAmount = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Blending", meta=(EditCondition="bEnableBlending", EditConditionHides)) double BlurredBlendAmount = 1.0;
	FVexKitNodeAttribBlurParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribBlur : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribBlur() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribBlur"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribblur"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribBlurParameter::StaticStruct(); }
};
