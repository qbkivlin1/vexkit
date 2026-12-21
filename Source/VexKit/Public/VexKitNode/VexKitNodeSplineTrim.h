#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineTrim.generated.h"

UENUM(BlueprintType)
enum class EVexKit_TrimOperation : uint8 
{ 
	KEEP_OUTSIDE UMETA(DisplayName = "Keep Outside"),
	KEEP_INSIDE UMETA(DisplayName = "Keep Inside"),
	KEEP_NATURAL UMETA(DisplayName = "Keep Natural"),
	UNTRIM UMETA(DisplayName = "Untrim")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineTrimParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString SurfaceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString ProfileGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_TrimOperation Operation = EVexKit_TrimOperation::KEEP_OUTSIDE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bProcessIndividually = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bBuildOuterLoop = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Tolerance = 0.001;
	FVexKitNodeSplineTrimParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineTrim : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineTrim() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Trim"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.trim"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineTrimParameter::StaticStruct(); }
private:
	bool IsPointInsideProfile(const FVector& Point, const TArray<FVector>& Profile, const FVector& Normal);
	TArray<FVector> ProjectToPlane(const TArray<FVector>& Points, const FVector& PlaneOrigin, const FVector& PlaneNormal);
	double GetWindingNumber2D(const TArray<FVector2D>& Polygon, const FVector2D& Point);
};
