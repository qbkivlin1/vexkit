#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribNoise.h"
#include "VexKitNodeAttribAdjustFloat.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AdjustRangeType : uint8
{
	MinMax UMETA(DisplayName = "Min/Max"),
	MinPlusRange UMETA(DisplayName = "Min + Range Length"),
	MiddlePlusMinusRange UMETA(DisplayName = "Middle +/- Range Length")
};

UENUM(BlueprintType)
enum class EVexKit_AdjustDistribution : uint8
{
	Uniform UMETA(DisplayName = "Uniform"),
	UniformWithRemap UMETA(DisplayName = "Uniform with Remapping"),
	UniformWithOutliers UMETA(DisplayName = "Uniform with Outliers")
};

UENUM(BlueprintType)
enum class EVexKit_RandomizeBy : uint8
{
	ElementNumber UMETA(DisplayName = "Element Number"),
	CustomAttribute UMETA(DisplayName = "Custom Attribute")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribAdjustFloatParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString AttributeName = TEXT("pscale");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General", meta=(ClampMin="0.0", ClampMax="1.0")) double Blend = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") bool bUseBlendAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General", meta=(EditCondition="bUseBlendAttribute", EditConditionHides)) FString BlendAttribute;
	// Adjustment Value
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") bool bAdjustValue = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_GeoMode Operation = EVexKit_GeoMode::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AttribAdjustPatternType PatternType = EVexKit_AttribAdjustPatternType::CONSTANT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::CONSTANT", EditConditionHides)) double ConstantValue = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AdjustRangeType RangeType = EVexKit_AdjustRangeType::MinMax;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") double RangeMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") double RangeMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AdjustDistribution Distribution = EVexKit_AdjustDistribution::Uniform;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") bool bEnableStepping = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="bEnableStepping", EditConditionHides)) double StepSize = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::ATTRIBUTE", EditConditionHides)) FString AdjustmentAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::ATTRIBUTE", EditConditionHides)) double AdjustScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::ATTRIBUTE", EditConditionHides)) double AdjustOffset = 0.0;
	// Random
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") EVexKit_RandomizeBy RandomizeBy = EVexKit_RandomizeBy::ElementNumber;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random", meta=(EditCondition="RandomizeBy==EVexKit_RandomizeBy::CustomAttribute", EditConditionHides)) FString RandomAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") int32 Seed = 0;
	// Noise
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") EVexKit_NoiseType NoiseType = EVexKit_NoiseType::Perlin;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") FString LocationAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") double ElementSize = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") FVector NoiseOffset = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") bool bAnimateNoise = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") double NoiseAmplitude = 1.0;
	// Post-Process
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess") bool bEnablePostProcess = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMin = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMin", EditConditionHides)) double ClampMinValue = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMax = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMax", EditConditionHides)) double ClampMaxValue = 1.0;
	FVexKitNodeAttribAdjustFloatParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribAdjustFloat : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribAdjustFloat() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribAdjustFloat"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribadjustfloat"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribAdjustFloatParameter::StaticStruct(); }
};
