#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeLattice.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeLatticeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice", meta=(ClampMin="2", ClampMax="32"))
	int32 DivisionsX = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice", meta=(ClampMin="2", ClampMax="32"))
	int32 DivisionsY = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice", meta=(ClampMin="2", ClampMax="32"))
	int32 DivisionsZ = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice")
	FVector RestBoundsMin = FVector(-100, -100, -100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice")
	FVector RestBoundsMax = FVector(100, 100, 100);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice")
	bool bUseGeometryBounds = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Lattice")
	double BoundsExpand = 10.0;
	FVexKitNodeLatticeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeLattice : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeLattice() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("Lattice"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.lattice"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeLatticeParameter::StaticStruct(); }
private:
	TArray<FVector> GenerateRestLatticePoints(const FVector& BoundsMin, const FVector& BoundsMax, int32 DivX, int32 DivY, int32 DivZ);
	FVector EvaluateLattice(const TArray<FVector>& LatticePoints, int32 DivX, int32 DivY, int32 DivZ, double U, double V, double W);
	static double Bernstein(int32 N, int32 I, double T);
	static int64 Factorial(int32 N);
	static int64 BinomialCoefficient(int32 N, int32 K);
};
