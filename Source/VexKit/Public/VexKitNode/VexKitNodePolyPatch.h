#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyPatch.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyPatchSplineType : uint8
{
	Cardinal UMETA(DisplayName="Cardinal"),
	BSpline UMETA(DisplayName="B-Spline")
};

UENUM(BlueprintType)
enum class EVexKitPolyPatchConnectivity : uint8
{
	Rows UMETA(DisplayName="Rows"),
	Columns UMETA(DisplayName="Columns"),
	RowsAndCols UMETA(DisplayName="Rows & Cols"),
	Triangles UMETA(DisplayName="Triangles"),
	Quadrilaterals UMETA(DisplayName="Quadrilaterals")
};

USTRUCT(BlueprintType)
struct FVexKitNodePolyPatchParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline")
	EVexKitPolyPatchSplineType SplineType = EVexKitPolyPatchSplineType::Cardinal;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline")
	EVexKitPolyPatchConnectivity Connectivity = EVexKitPolyPatchConnectivity::Quadrilaterals;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wrap")
	bool bWrapU = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wrap")
	bool bWrapV = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Divisions", meta=(ClampMin="1", ClampMax="100"))
	int32 UDivisions = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Divisions", meta=(ClampMin="1", ClampMax="100"))
	int32 VDivisions = 10;
	
	FVexKitNodePolyPatchParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyPatch : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyPatch() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyPatch"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polypatch"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyPatchParameter::StaticStruct(); }
};
