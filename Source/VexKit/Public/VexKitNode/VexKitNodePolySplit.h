#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolySplit.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolySplitMode : uint8 { QuadSplit, EdgeLoop, EdgeRing, ByPlane, ByAttribute };

USTRUCT(BlueprintType)
struct FVexKitNodePolySplitParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolySplitMode SplitMode = EVexKitPolySplitMode::QuadSplit;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SplitPosition = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector PlaneOrigin = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector PlaneNormal = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString AttributeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double AttributeThreshold = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 NumSplits = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUniformSplit = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PrimitiveGroup;
	FVexKitNodePolySplitParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolySplit : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolySplit() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolySplit"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polysplit"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolySplitParameter::StaticStruct(); }
private:
	int64 CreateSplitPoint(FVexKit_VexContextInstance& VCI, int64 PointIndex1, int64 PointIndex2, double T);
	void QuadSplitPrimitive(FVexKit_VexContextInstance& VCI, int64 PrimIndex, double SplitPos, TArray<int64>& NewPrims, TArray<int64>& PrimsToRemove);
	void SplitByPlane(FVexKit_VexContextInstance& VCI, const FVector& PlaneOrigin, const FVector& PlaneNormal);
};
