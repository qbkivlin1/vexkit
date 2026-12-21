#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBoolean.h"
#include "VexKitNodeBooleanFracture.generated.h"

UENUM(BlueprintType)
enum class EVexKit_FractureNameMode : uint8
{
	Overwrite UMETA(DisplayName = "Overwrite"),
	Append UMETA(DisplayName = "Append")
};

UENUM(BlueprintType)
enum class EVexKit_FractureNormalMode : uint8
{
	Preserve UMETA(DisplayName = "Preserve Existing Normals"),
	Recompute UMETA(DisplayName = "Recompute Normals"),
	None UMETA(DisplayName = "Do Not Compute Normals")
};

USTRUCT(BlueprintType)
struct FVexKitNodeBooleanFractureParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	// Pieces
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	EVexKit_FractureNameMode NameAttribute = EVexKit_FractureNameMode::Overwrite;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	FString FractureNamespace;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	FString PiecePrefix = TEXT("piece");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	bool bComputeInteriorNormals = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces", meta=(ClampMin="0.0", ClampMax="180.0"))
	double InteriorCuspAngle = 60.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	EVexKit_FractureNormalMode ExteriorNormals = EVexKit_FractureNormalMode::Preserve;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces", meta=(ClampMin="0.0", ClampMax="180.0"))
	double ExteriorCuspAngle = 60.0;
	
	// Output Attributes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FString AttributeNamePrefix;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FString PrimitivePiece = TEXT("piece");
	
	// Output Groups
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	FString InteriorGroup = TEXT("inside");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	FString ExteriorGroup = TEXT("outside");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	bool bMergeWithExistingGroups = false;
	
	// Boolean Settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boolean")
	bool bTreatGeometryAsSolid = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boolean")
	bool bTreatCuttingGeometryAsSolid = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boolean")
	bool bDetriangulate = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Advanced", meta=(ClampMin="1", ClampMax="15"))
	int32 ToleranceDigits = 10;
	
	double GetTolerance() const { return FMath::Pow(10.0, -static_cast<double>(ToleranceDigits)); }
	
	FVexKitNodeBooleanFractureParameter() { InputCount = 2; OutputCount = 2; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBooleanFracture : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeBooleanFracture() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Boolean Fracture"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.booleanfracture"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanFractureParameter::StaticStruct(); }
private:
	void ComputeNormals(FVexKit_VexContext& Ctx, const FVexKitNodeBooleanFractureParameter& Param, const TSet<int64>& InteriorPrims);
	void AssignPieceNames(FVexKit_VexContext& Ctx, const FVexKitNodeBooleanFractureParameter& Param);
	void BuildConstraintGeometry(FVexKit_VexContext& Ctx, const TArray<TPair<int64, int64>>& AdjacentPieces);
};
