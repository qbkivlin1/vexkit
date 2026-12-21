#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeCollapse.generated.h"

UENUM(BlueprintType)
enum class EVexKitEdgeCollapseMode : uint8 { Midpoint, FirstPoint, SecondPoint, ShortestEdge };

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeCollapseParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitEdgeCollapseMode CollapseMode = EVexKitEdgeCollapseMode::Midpoint;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="CollapseMode==EVexKitEdgeCollapseMode::ShortestEdge"))
	double MaxEdgeLength = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPreserveBoundary = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveDegenerateFaces = true;
	FVexKitNodeEdgeCollapseParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeCollapse : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeCollapse() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeCollapse"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgecollapse"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeCollapseParameter::StaticStruct(); }
};
