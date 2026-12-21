#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeStraighten.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeStraightenParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PointGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double StraightenAmount = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPreserveEndpoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUniformDistribution = false;
	FVexKitNodeEdgeStraightenParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeStraighten : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeStraighten() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeStraighten"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgestraighten"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeStraightenParameter::StaticStruct(); }
};
