#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineProject.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ProjectMethod : uint8 
{ 
	ALONG_VECTOR UMETA(DisplayName = "Along Vector"),
	PARAMETRIC UMETA(DisplayName = "Parametrically"),
	CLOSEST_POINT UMETA(DisplayName = "Closest Point")
};

UENUM(BlueprintType)
enum class EVexKit_ProjectAxis : uint8 { X UMETA(DisplayName = "X"), Y UMETA(DisplayName = "Y"), Z UMETA(DisplayName = "Z"), CUSTOM UMETA(DisplayName = "Custom") };

USTRUCT(BlueprintType)
struct FVexKitNodeSplineProjectParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString FaceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString SurfaceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ProjectMethod Method = EVexKit_ProjectMethod::ALONG_VECTOR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Method==EVexKit_ProjectMethod::ALONG_VECTOR", EditConditionHides)) EVexKit_ProjectAxis Axis = EVexKit_ProjectAxis::Z;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Method==EVexKit_ProjectMethod::ALONG_VECTOR && Axis==EVexKit_ProjectAxis::CUSTOM", EditConditionHides)) FVector CustomVector = FVector(0, 0, -1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Method==EVexKit_ProjectMethod::ALONG_VECTOR", EditConditionHides)) int32 DivisionsPerSpan = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Vector", meta=(EditCondition="Method==EVexKit_ProjectMethod::ALONG_VECTOR", EditConditionHides)) double RayTolerance = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Parametric", meta=(EditCondition="Method==EVexKit_ProjectMethod::PARAMETRIC", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double UMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Parametric", meta=(EditCondition="Method==EVexKit_ProjectMethod::PARAMETRIC", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double UMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Parametric", meta=(EditCondition="Method==EVexKit_ProjectMethod::PARAMETRIC", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double VMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Parametric", meta=(EditCondition="Method==EVexKit_ProjectMethod::PARAMETRIC", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double VMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bKeepOriginal = false;
	FVexKitNodeSplineProjectParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineProject : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineProject() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Project"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.project"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineProjectParameter::StaticStruct(); }
private:
	FVector ProjectPointToMesh(const FVector& Point, const FVector& Direction, const TArray<FVector>& MeshVerts, const TArray<int32>& MeshTris, double Tolerance, bool& bHit);
	FVector FindClosestPointOnMesh(const FVector& Point, const TArray<FVector>& MeshVerts, const TArray<int32>& MeshTris);
	FVector ClosestPointOnTriangle(const FVector& P, const FVector& A, const FVector& B, const FVector& C);
};
