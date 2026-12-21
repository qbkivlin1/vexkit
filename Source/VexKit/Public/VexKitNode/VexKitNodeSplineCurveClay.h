#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineCurveClay.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CurveClayMode : uint8 
{ 
	TRANSLATE UMETA(DisplayName = "Translate"),
	SCALE UMETA(DisplayName = "Scale"),
	ROTATE UMETA(DisplayName = "Rotate"),
	SMOOTH UMETA(DisplayName = "Smooth"),
	SHARPEN UMETA(DisplayName = "Sharpen")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineCurveClayParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double U = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Falloff = 0.2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_CurveClayMode Mode = EVexKit_CurveClayMode::TRANSLATE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Translate", meta=(EditCondition="Mode==EVexKit_CurveClayMode::TRANSLATE", EditConditionHides)) FVector Offset = FVector(0, 0, 10);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Translate", meta=(EditCondition="Mode==EVexKit_CurveClayMode::TRANSLATE", EditConditionHides)) bool bAlongNormal = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Scale", meta=(EditCondition="Mode==EVexKit_CurveClayMode::SCALE", EditConditionHides)) double ScaleFactor = 1.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Rotate", meta=(EditCondition="Mode==EVexKit_CurveClayMode::ROTATE", EditConditionHides)) double RotateAngle = 45.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Smooth", meta=(EditCondition="Mode==EVexKit_CurveClayMode::SMOOTH || Mode==EVexKit_CurveClayMode::SHARPEN", EditConditionHides)) int32 Iterations = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Smooth", meta=(EditCondition="Mode==EVexKit_CurveClayMode::SMOOTH || Mode==EVexKit_CurveClayMode::SHARPEN", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double Strength = 0.5;
	FVexKitNodeSplineCurveClayParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineCurveClay : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineCurveClay() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Curve Clay"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.curveclay"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineCurveClayParameter::StaticStruct(); }
private:
	double ComputeFalloff(double PointU, double TargetU, double FalloffRadius);
	FVector GetTangentAtIndex(const TArray<FVector>& Points, int32 Index, bool bClosed);
	FVector GetNormalAtIndex(const TArray<FVector>& Points, int32 Index, bool bClosed);
};
