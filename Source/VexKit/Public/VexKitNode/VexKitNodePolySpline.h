#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolySpline.generated.h"

UENUM(BlueprintType)
enum class EVexKit_SplineType : uint8
{
	Linear UMETA(DisplayName = "Linear"),
	Bezier UMETA(DisplayName = "Bezier"),
	BSpline UMETA(DisplayName = "B-Spline"),
	Cardinal UMETA(DisplayName = "Cardinal"),
	CatmullRom UMETA(DisplayName = "Catmull-Rom")
};

UENUM(BlueprintType)
enum class EVexKit_DivisionMethod : uint8
{
	Standard UMETA(DisplayName = "Standard"),
	EvenLength UMETA(DisplayName = "Even Length Segments"),
	EvenX UMETA(DisplayName = "Even X Segments"),
	EvenY UMETA(DisplayName = "Even Y Segments"),
	EvenZ UMETA(DisplayName = "Even Z Segments")
};

USTRUCT(BlueprintType)
struct FVexKitNodePolySplineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_SplineType SplineType = EVexKit_SplineType::CatmullRom;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bClose = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bMatchInputClosure = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_DivisionMethod DivisionMethod = EVexKit_DivisionMethod::Standard;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0"))
	double SegmentLength = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0"))
	int32 OutputDivisions = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 SampleDivisions = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double Tension = 0.5;
	
	FVexKitNodePolySplineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolySpline : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodePolySpline() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolySpline"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyspline"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolySplineParameter::StaticStruct(); }
private:
	TArray<FVector> EvaluateSpline(const TArray<FVector>& Points, EVexKit_SplineType Type, int32 Divisions, bool bClosed, double Tension);
};
