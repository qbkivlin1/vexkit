#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyFill.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyFillMode : uint8 { Single, Fan, Triangulate, QuadFan };

USTRUCT(BlueprintType)
struct FVexKitNodePolyFillParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyFillMode FillMode = EVexKitPolyFillMode::Single;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseFace = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveOriginalEdges = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPlanarOnly = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double PlanarTolerance = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 MaxHoleEdges = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreateCenterPoint = true;
	FVexKitNodePolyFillParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyFill : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyFill() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyFill"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyfill"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyFillParameter::StaticStruct(); }
private:
	TArray<TArray<int64>> FindBoundaryLoops(FVexKit_VexContextInstance& VCI);
	bool ArePointsCoplanar(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices, double Tolerance);
	FVector CalculateCenter(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices);
	FVector CalculateNormal(FVexKit_VexContextInstance& VCI, const TArray<int64>& PointIndices);
};
