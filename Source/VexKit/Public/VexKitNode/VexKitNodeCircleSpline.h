#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCircleSpline.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CircleSplineType : uint8
{
	Hybrid UMETA(DisplayName = "Hybrid"),
	Circle UMETA(DisplayName = "Circle"),
	Ellipse UMETA(DisplayName = "Ellipse")
};

USTRUCT(BlueprintType)
struct FVexKitNodeCircleSplineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_CircleSplineType SplineType = EVexKit_CircleSplineType::Hybrid;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="100")) int32 SegmentDivisions = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bAdjustByArcLength = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bOutputCurveu = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bOutputCurveu")) FString CurveuAttrib = TEXT("curveu");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bOutputTangent = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bOutputTangent")) FString TangentAttrib = TEXT("tangent");
	FVexKitNodeCircleSplineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCircleSpline : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeCircleSpline() : UVexKitNodeBase() { Category = TEXT("Curve"); Name = TEXT("Circle Spline"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.circlespline"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCircleSplineParameter::StaticStruct(); }
private:
	// 计算过三点的圆弧插值
	TArray<FVector> InterpolateCircleArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions);
	// 计算过三点的椭圆弧插值
	TArray<FVector> InterpolateEllipseArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions);
	// 混合模式：自动选择圆或椭圆
	TArray<FVector> InterpolateHybridArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions);
};
