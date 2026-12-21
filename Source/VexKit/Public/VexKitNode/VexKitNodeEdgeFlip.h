#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeFlip.generated.h"

UENUM(BlueprintType)
enum class EVexKitEdgeFlipCondition : uint8 { All, Delaunay, MaxMinAngle };

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeFlipParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitEdgeFlipCondition FlipCondition = EVexKitEdgeFlipCondition::Delaunay;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="100"))
	int32 Iterations = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPreserveBoundary = true;
	FVexKitNodeEdgeFlipParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeFlip : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeFlip() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeFlip"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgeflip"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeFlipParameter::StaticStruct(); }
};
