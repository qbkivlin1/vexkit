#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeCusp.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeCuspParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCuspEdgePointsOnly = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", UIMin="0.0"))
	double SeparationDistance = 0.0;
	FVexKitNodeEdgeCuspParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeCusp : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeCusp() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeCusp"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgecusp"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeCuspParameter::StaticStruct(); }
};
