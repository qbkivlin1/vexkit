#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribAdjustFloat.h"
#include "VexKitNodeAttribAdjustInteger.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeAttribAdjustIntegerParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString AttributeName = TEXT("id");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	// Adjustment Value
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") bool bAdjustValue = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_GeoMode Operation = EVexKit_GeoMode::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AttribAdjustPatternType PatternType = EVexKit_AttribAdjustPatternType::CONSTANT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="PatternType==EVexKit_AttribAdjustPatternType::CONSTANT", EditConditionHides)) int64 ConstantValue = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") EVexKit_AdjustRangeType RangeType = EVexKit_AdjustRangeType::MinMax;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") int64 RangeMin = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") int64 RangeMax = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment") bool bEnableStepping = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Adjustment", meta=(EditCondition="bEnableStepping", EditConditionHides)) int64 StepSize = 1;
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMin = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMin", EditConditionHides)) int64 ClampMinValue = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess", EditConditionHides)) bool bClampMax = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PostProcess", meta=(EditCondition="bEnablePostProcess&&bClampMax", EditConditionHides)) int64 ClampMaxValue = 100;
	FVexKitNodeAttribAdjustIntegerParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribAdjustInteger : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribAdjustInteger() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribAdjustInteger"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribadjustinteger"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribAdjustIntegerParameter::StaticStruct(); }
};
