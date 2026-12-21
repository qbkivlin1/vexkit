#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeBox.generated.h"

UENUM(BlueprintType)
enum class EVexKitBoxPrimitiveType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	PolygonMesh UMETA(DisplayName="Polygon Mesh"),
	Mesh UMETA(DisplayName="Mesh"),
	Points UMETA(DisplayName="Points")
};

UENUM(BlueprintType)
enum class EVexKitBoxConnectivity : uint8
{
	Rows UMETA(DisplayName="Rows"),
	Columns UMETA(DisplayName="Columns"),
	RowsAndCols UMETA(DisplayName="Rows & Cols"),
	Triangles UMETA(DisplayName="Triangles"),
	Quadrilaterals UMETA(DisplayName="Quadrilaterals"),
	AlternatingTriangles UMETA(DisplayName="Alternating Triangles"),
	ReverseTriangles UMETA(DisplayName="Reverse Triangles")
};

USTRUCT(BlueprintType)
struct FVexKitNodeBoxParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitBoxPrimitiveType PrimitiveType = EVexKitBoxPrimitiveType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="PrimitiveType != EVexKitBoxPrimitiveType::Polygon", EditConditionHides))
	EVexKitBoxConnectivity Connectivity = EVexKitBoxConnectivity::Quadrilaterals;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bConsolidateCornerPoints = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Size = FVector(1.0, 1.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double UniformScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", EditCondition="PrimitiveType == EVexKitBoxPrimitiveType::PolygonMesh || PrimitiveType == EVexKitBoxPrimitiveType::Mesh", EditConditionHides))
	FIntVector Divisions = FIntVector(2, 2, 2);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bAddVertexNormals = false;

	FVexKitNodeBoxParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBox : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeBox()
	{
		Category = TEXT("Create");
		Name = TEXT("Box");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.box");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBoxParameter::StaticStruct(); }
};
