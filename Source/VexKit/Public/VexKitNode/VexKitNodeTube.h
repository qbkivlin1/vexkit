#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTube.generated.h"

UENUM(BlueprintType)
enum class EVexKitTubePrimitiveType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	Points UMETA(DisplayName="Points")
};

UENUM(BlueprintType)
enum class EVexKitTubeOrientation : uint8
{
	X UMETA(DisplayName="X Axis"),
	Y UMETA(DisplayName="Y Axis"),
	Z UMETA(DisplayName="Z Axis")
};

USTRUCT(BlueprintType)
struct FVexKitNodeTubeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitTubePrimitiveType PrimitiveType = EVexKitTubePrimitiveType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitTubeOrientation Orientation = EVexKitTubeOrientation::Z;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bEndCaps = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bEndCaps && PrimitiveType==EVexKitTubePrimitiveType::Polygon", EditConditionHides))
	bool bConsolidateCornerPoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bAddVertexNormals = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(DisplayName="Bottom Radius"))
	double RadiusBottom = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(DisplayName="Top Radius"))
	double RadiusTop = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double RadiusScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Height = 2.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 Rows = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3"))
	int32 Columns = 16;

	FVexKitNodeTubeParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTube : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeTube()
	{
		Category = TEXT("Create");
		Name = TEXT("Tube");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.tube");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTubeParameter::StaticStruct(); }
};