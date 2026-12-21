#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTorus.generated.h"

UENUM(BlueprintType)
enum class EVexKitTorusPrimitiveType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	Points UMETA(DisplayName="Points")
};

UENUM(BlueprintType)
enum class EVexKitTorusOrientation : uint8
{
	XY UMETA(DisplayName="XY Plane"),
	XZ UMETA(DisplayName="XZ Plane"),
	YZ UMETA(DisplayName="YZ Plane")
};

USTRUCT(BlueprintType)
struct FVexKitNodeTorusParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitTorusPrimitiveType PrimitiveType = EVexKitTorusPrimitiveType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitTorusOrientation Orientation = EVexKitTorusOrientation::XY;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double MajorRadius = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double MinorRadius = 0.25;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double UniformScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3"))
	int32 Rows = 16;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3"))
	int32 Columns = 8;

	FVexKitNodeTorusParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTorus : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeTorus()
	{
		Category = TEXT("Create");
		Name = TEXT("Torus");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.torus");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTorusParameter::StaticStruct(); }
};