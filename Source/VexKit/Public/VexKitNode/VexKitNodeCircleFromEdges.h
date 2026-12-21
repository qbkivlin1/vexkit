#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCircleFromEdges.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeCircleFromEdgesParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="3", UIMin="3"))
	int32 Divisions = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.01", UIMin="0.01"))
	double RadiusScale = 1.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bDeleteSourcePoints = false;

	FVexKitNodeCircleFromEdgesParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCircleFromEdges : public UVexKitNodeBase
{
	GENERATED_BODY()

public:
	UVexKitNodeCircleFromEdges()
	{
		Category = TEXT("Polygon");
		Name = TEXT("CircleFromEdges");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.circlefromedges");
	}

	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCircleFromEdgesParameter::StaticStruct(); }
};
