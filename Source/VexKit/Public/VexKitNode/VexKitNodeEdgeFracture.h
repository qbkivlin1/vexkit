#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeFracture.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeFractureParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", UIMin="0.0"))
	double SeparationDistance = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bInternalEdgesOnly = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreatePieceAttribute = true;
	FVexKitNodeEdgeFractureParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeFracture : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeFracture() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeFracture"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgefracture"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeFractureParameter::StaticStruct(); }
};
