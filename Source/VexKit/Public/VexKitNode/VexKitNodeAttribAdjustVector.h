#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribAdjustFloat.h"
#include "VexKitNodeAttribAdjustVector.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VectorAdjustFor : uint8
{
	DirectionAndLength UMETA(DisplayName = "Direction & Length"),
	DirectionOnly UMETA(DisplayName = "Direction Only"),
	LengthOnly UMETA(DisplayName = "Length Only")
};

UENUM(BlueprintType)
enum class EVexKit_VectorRangeType : uint8
{
	Positive UMETA(DisplayName = "Positive"),
	ZeroCentered UMETA(DisplayName = "Zero Centered"),
	MinMax UMETA(DisplayName = "Min/Max")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribAdjustVectorParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString AttributeName = TEXT("N");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	// Pre-Process
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess") bool bEnablePreProcess = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess", meta=(EditCondition="bEnablePreProcess", EditConditionHides)) bool bReverseDirection = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess", meta=(EditCondition="bEnablePreProcess", EditConditionHides)) bool bMakeUnitLengthPre = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PreProcess", meta=(EditCondition="bEnablePreProcess", EditConditionHides)) double LengthScalePre = 1.0;
	// Adjustment Value
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") bool bAdjustValue = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_VectorAdjustFor AdjustFor = EVexKit_VectorAdjustFor::DirectionAndLength;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_GeoMode Operation = EVexKit_GeoMode::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AttribAdjustPatternType PatternType = EVexKit_AttribAdjustPatternType::CONSTANT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::CONSTANT", EditConditionHides)) FVector ConstantValue = FVector(0.0, 0.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_VectorRangeType RangeType = EVexKit_VectorRangeType::MinMax;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") FVector RangeMin = FVector(-1.0, -1.0, -1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") FVector RangeMax = FVector(1.0, 1.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") double Amplitude = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::ATTRIBUTE", EditConditionHides)) FString AdjustmentAttribute;
	// Random
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") EVexKit_RandomizeBy RandomizeBy = EVexKit_RandomizeBy::ElementNumber;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random", meta=(EditCondition="RandomizeBy==EVexKit_RandomizeBy::CustomAttribute", EditConditionHides)) FString RandomAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") int32 Seed = 0;
	// Noise
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") EVexKit_NoiseType NoiseType = EVexKit_NoiseType::Perlin;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") FString LocationAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") double ElementSize = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") FVector NoiseOffset = FVector::ZeroVector;
	// Post-Process
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess") bool bEnablePostProcess = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double Blend = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) double LengthScalePost = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMinLength = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMinLength", EditConditionHides)) double MinLength = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMaxLength = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMaxLength", EditConditionHides)) double MaxLength = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bMakeUnitLengthPost = false;
	FVexKitNodeAttribAdjustVectorParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribAdjustVector : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribAdjustVector() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribAdjustVector"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribadjustvector"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribAdjustVectorParameter::StaticStruct(); }
};
