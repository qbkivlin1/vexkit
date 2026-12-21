#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCarve.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeCarveParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bFirstU = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bFirstU")) double FirstU = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bSecondU = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0", EditCondition="bSecondU")) double SecondU = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bBreakpoints = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bDeleteOutside = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTreatPolygonsAsCurves = false;
	FVexKitNodeCarveParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCarve : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeCarve() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Carve"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.carve"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCarveParameter::StaticStruct(); }
private:
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	void GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT);
	TArray<FVector> CarveCurve(const TArray<FVector>& Points, double FirstU, double SecondU, bool bClosed);
};
