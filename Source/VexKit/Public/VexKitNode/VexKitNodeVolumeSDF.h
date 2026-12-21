#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeSDF.generated.h"

// Volume SDF节点 - 从几何体生成SDF Volume
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeSDFParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Name = TEXT("sdf");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double VoxelSize = 100.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FIntVector Padding = FIntVector(2, 2, 2);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bInvertSDF = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double MaxDistance = 0.0; // 0表示无限制
	
	FVexKitNodeVolumeSDFParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeSDF : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeSDF() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume SDF"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumesdf"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeSDFParameter::StaticStruct(); }
};
