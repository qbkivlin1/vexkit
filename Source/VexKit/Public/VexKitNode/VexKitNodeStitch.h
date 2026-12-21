#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeStitch.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeStitchParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 N = 2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bWrapLastToFirst = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0")) double Tolerance = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Bias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double LeftU = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightU = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double LeftWidth = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightWidth = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bStitch = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTangent = true;
	FVexKitNodeStitchParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeStitch : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeStitch() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Stitch"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.stitch"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeStitchParameter::StaticStruct(); }
private:
	void StitchCurves(TArray<FVector>& Curve1, TArray<FVector>& Curve2, double LeftU, double RightU, double LeftWidth, double RightWidth, double Bias, bool bTangent);
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	void GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT);
};
