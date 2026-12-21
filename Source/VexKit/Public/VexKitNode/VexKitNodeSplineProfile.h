#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplineProfile.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ProfileOperation : uint8 
{ 
	EXTRACT UMETA(DisplayName = "Extract"),
	REMAP UMETA(DisplayName = "Remap")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSplineProfileParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ProfileOperation Operation = EVexKit_ProfileOperation::EXTRACT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT", EditConditionHides)) bool bParametricToXY = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT", EditConditionHides)) bool bSmoothCurve = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT && bSmoothCurve", EditConditionHides)) int32 DivisionsPerSpan = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT", EditConditionHides)) double Tolerance = 0.01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT", EditConditionHides)) bool bKeepSurface = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Extract", meta=(EditCondition="Operation==EVexKit_ProfileOperation::EXTRACT", EditConditionHides)) bool bDeleteOriginalProfile = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Remap", meta=(EditCondition="Operation==EVexKit_ProfileOperation::REMAP", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double UMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Remap", meta=(EditCondition="Operation==EVexKit_ProfileOperation::REMAP", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double UMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Remap", meta=(EditCondition="Operation==EVexKit_ProfileOperation::REMAP", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double VMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter|Remap", meta=(EditCondition="Operation==EVexKit_ProfileOperation::REMAP", EditConditionHides, ClampMin="0.0", ClampMax="1.0")) double VMax = 1.0;
	FVexKitNodeSplineProfileParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplineProfile : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSplineProfile() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Spline Profile"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.profile"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplineProfileParameter::StaticStruct(); }
private:
	TArray<FVector> ExtractProfile(const TArray<FVector>& SurfacePoints, int32 NumU, int32 NumV, double U, bool bIsUProfile);
	TArray<FVector2D> ProjectToParametric(const TArray<FVector>& Points3D, const FVector& Origin, const FVector& UAxis, const FVector& VAxis);
};
