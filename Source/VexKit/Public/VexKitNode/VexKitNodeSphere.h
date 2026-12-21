#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSphere.generated.h"

UENUM(BlueprintType)
enum class EVexKitSpherePrimitiveType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	Points UMETA(DisplayName="Points")
};

UENUM(BlueprintType)
enum class EVexKitSphereConnectivity : uint8
{
	Rows UMETA(DisplayName="Rows"),
	Columns UMETA(DisplayName="Columns"),
	RowsAndCols UMETA(DisplayName="Rows & Cols"),
	Triangles UMETA(DisplayName="Triangles"),
	Quadrilaterals UMETA(DisplayName="Quadrilaterals"),
	AlternatingTriangles UMETA(DisplayName="Alternating Triangles")
};

UENUM(BlueprintType)
enum class EVexKitSphereOrientation : uint8
{
	X UMETA(DisplayName="X Axis"),
	Y UMETA(DisplayName="Y Axis"),
	Z UMETA(DisplayName="Z Axis")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSphereParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitSpherePrimitiveType PrimitiveType = EVexKitSpherePrimitiveType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="PrimitiveType==EVexKitSpherePrimitiveType::Polygon", EditConditionHides))
	EVexKitSphereConnectivity Connectivity = EVexKitSphereConnectivity::RowsAndCols;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Radius = FVector(1.0, 1.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double UniformScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitSphereOrientation Orientation = EVexKitSphereOrientation::Z;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="2"))
	int32 Rows = 8;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3"))
	int32 Columns = 16;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bTriangularPoles = false;

	FVexKitNodeSphereParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSphere : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSphere()
	{
		Category = TEXT("Create");
		Name = TEXT("Sphere");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.sphere");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSphereParameter::StaticStruct(); }
};