#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeSurface.generated.h"

// Volume Surface节点 - 从Volume提取等值面（Marching Cubes）
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeSurfaceParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double IsoValue = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bInvertNormals = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bComputeNormals = true;
	
	FVexKitNodeVolumeSurfaceParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeSurface : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeSurface() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Surface"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumesurface"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeSurfaceParameter::StaticStruct(); }
};
