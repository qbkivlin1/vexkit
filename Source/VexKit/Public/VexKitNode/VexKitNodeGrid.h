#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeGrid.generated.h"

UENUM(BlueprintType)
enum class EVexKitGridPrimitiveType : uint8
{
	Points UMETA(DisplayName="Points"),
	Polygon UMETA(DisplayName="Polygon")
};

UENUM(BlueprintType)
enum class EVexKitGridConnectivity : uint8
{
	Rows UMETA(DisplayName="Rows"),
	Columns UMETA(DisplayName="Columns"),
	RowsAndCols UMETA(DisplayName="Rows & Cols"),
	Triangles UMETA(DisplayName="Triangles"),
	Quadrilaterals UMETA(DisplayName="Quadrilaterals"),
	AlternatingTriangles UMETA(DisplayName="Alternating Triangles"),
	ReverseTriangles UMETA(DisplayName="Reverse Triangles")
};

UENUM(BlueprintType)
enum class EVexKitGridOrientation : uint8
{
	XY UMETA(DisplayName="XY Plane"),
	XZ UMETA(DisplayName="XZ Plane"),
	YZ UMETA(DisplayName="YZ Plane")
};

USTRUCT(BlueprintType)
struct FVexKitNodeGridParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitGridPrimitiveType PrimitiveType = EVexKitGridPrimitiveType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="PrimitiveType==EVexKitGridPrimitiveType::Polygon", EditConditionHides))
	EVexKitGridConnectivity Connectivity = EVexKitGridConnectivity::Quadrilaterals;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitGridOrientation Orientation = EVexKitGridOrientation::XY;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector2D Size = FVector2D(2, 2);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="2"))
	int32 Rows = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="2"))
	int32 Columns = 10;

	FVexKitNodeGridParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeGrid : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeGrid()
	{
		Category = TEXT("Create");
		Name = TEXT("Grid");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.grid");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeGridParameter::StaticStruct(); }
};