#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePeak.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePeakParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Peak")
	double Distance = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Peak")
	bool bUsePointNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Peak")
	bool bUpdateNormals = false;

	FVexKitNodePeakParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePeak : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodePeak()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Peak");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.peak");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePeakParameter::StaticStruct(); }
};
