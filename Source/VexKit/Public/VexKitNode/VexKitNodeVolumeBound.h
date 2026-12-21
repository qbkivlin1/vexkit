#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeBound.generated.h"

// Volume Bound节点 - 创建Volume的包围盒
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeBoundParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreateBox = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Padding = FVector::ZeroVector;
	
	FVexKitNodeVolumeBoundParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeBound : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeBound() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Bound"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumebound"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeBoundParameter::StaticStruct(); }
};
