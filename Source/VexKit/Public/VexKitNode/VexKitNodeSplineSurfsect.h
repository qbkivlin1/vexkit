#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineSurfsect.generated.h"

UENUM(BlueprintType)
enum class EVexKit_SurfsectOperation : uint8 
{ 
	UNION UMETA(DisplayName = "Union"),
	INTERSECT UMETA(DisplayName = "Intersect"),
	A_MINUS_B UMETA(DisplayName = "A - B"),
	B_MINUS_A UMETA(DisplayName = "B - A"),
	GENERATE_PROFILES UMETA(DisplayName = "Generate Profiles")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineSurfsectParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString GroupA;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString GroupB;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_SurfsectOperation Operation = EVexKit_SurfsectOperation::INTERSECT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Tolerance3D = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Tolerance2D = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 MarchingSteps = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation!=EVexKit_SurfsectOperation::GENERATE_PROFILES", EditConditionHides)) bool bKeepInsideA = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation!=EVexKit_SurfsectOperation::GENERATE_PROFILES", EditConditionHides)) bool bKeepInsideB = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation!=EVexKit_SurfsectOperation::GENERATE_PROFILES", EditConditionHides)) bool bKeepOutsideA = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Operation!=EVexKit_SurfsectOperation::GENERATE_PROFILES", EditConditionHides)) bool bKeepOutsideB = false;
	FVexKitNodeSplineSurfsectParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineSurfsect : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineSurfsect() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Surfsect"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.surfsect"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineSurfsectParameter::StaticStruct(); }
private:
	struct FMeshData { TArray<FVector> Verts; TArray<int32> Tris; TArray<int64> PrimIds; };
	TArray<FVector> FindMeshIntersection(const FMeshData& MeshA, const FMeshData& MeshB, double Tolerance);
	bool TriangleTriangleIntersection(const FVector& A0, const FVector& A1, const FVector& A2, const FVector& B0, const FVector& B1, const FVector& B2, TArray<FVector>& OutPoints);
	bool IsPointInsideMesh(const FVector& Point, const FMeshData& Mesh);
};
