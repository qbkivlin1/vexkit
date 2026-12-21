#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCircle.generated.h"

UENUM(BlueprintType)
enum class EVexKitCirclePrimType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	Bezier UMETA(DisplayName="Bezier Curve"),
	Points UMETA(DisplayName="Points")
};

UENUM(BlueprintType)
enum class EVexKitCircleOrientation : uint8
{
	XY UMETA(DisplayName="XY Plane"),
	XZ UMETA(DisplayName="XZ Plane"),
	YZ UMETA(DisplayName="YZ Plane")
};

UENUM(BlueprintType)
enum class EVexKitCircleArcType : uint8
{
	Closed UMETA(DisplayName="Closed"),
	OpenArc UMETA(DisplayName="Open Arc"),
	ClosedArc UMETA(DisplayName="Closed Arc"),
	SlicedArc UMETA(DisplayName="Sliced Arc")
};

USTRUCT(BlueprintType)
struct FVexKitNodeCircleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitCirclePrimType PrimitiveType = EVexKitCirclePrimType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitCircleOrientation Orientation = EVexKitCircleOrientation::XY;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverse = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(DisplayName="Radius X"))
	double RadiusX = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(DisplayName="Radius Y"))
	double RadiusY = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double UniformScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="PrimitiveType==EVexKitCirclePrimType::Bezier", EditConditionHides, ClampMin="2", ClampMax="11"))
	int32 Order = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3"))
	int32 Divisions = 16;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitCircleArcType ArcType = EVexKitCircleArcType::Closed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="ArcType!=EVexKitCircleArcType::Closed", EditConditionHides))
	double ArcAngleStart = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="ArcType!=EVexKitCircleArcType::Closed", EditConditionHides))
	double ArcAngleEnd = 360.0;

	FVexKitNodeCircleParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCircle : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeCircle()
	{
		Category = TEXT("Create");
		Name = TEXT("Circle");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.circle");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCircleParameter::StaticStruct(); }
};
