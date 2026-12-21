#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeRay.generated.h"

UENUM(BlueprintType)
enum class EVexKitRayMethod : uint8 { MinimumDistance UMETA(DisplayName = "Minimum Distance"), AlongNormal UMETA(DisplayName = "Along Normal"), AlongDirection UMETA(DisplayName = "Along Direction") };

USTRUCT(BlueprintType)
struct FVexKitNodeRayParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitRayMethod Method = EVexKitRayMethod::MinimumDistance;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVector Direction = FVector(0, 0, -1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double MaxDistance = 1000000.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bReverse = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bBidirectional = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTransformNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Offset = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bCreateDistanceAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString DistanceAttributeName = TEXT("dist");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bCreateHitAttribute = false;
	FVexKitNodeRayParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeRay : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeRay() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("Ray"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.ray"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeRayParameter::StaticStruct(); }
private:
	FVector ClosestPointOnTriangle(const FVector& Point, const FVector& A, const FVector& B, const FVector& C, double& OutDistance);
	bool RayTriangleIntersection(const FVector& RayOrigin, const FVector& RayDir, const FVector& V0, const FVector& V1, const FVector& V2, double& OutT, FVector& OutHitPoint, FVector& OutNormal);
};
