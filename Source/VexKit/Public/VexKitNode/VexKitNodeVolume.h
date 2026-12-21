#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolume.generated.h"

// Volume节点 - 创建空Volume基元
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Name = TEXT("density");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FIntVector Resolution = FIntVector(10, 10, 10);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double VoxelSize = 100.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Center = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double InitialValue = 0.0;
	
	FVexKitNodeVolumeParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolume : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolume() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volume"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeParameter::StaticStruct(); }
};
