#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeSlice.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeSliceAxis : uint8
{
	X,  // YZ平面
	Y,  // XZ平面
	Z   // XY平面
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeSliceParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeSliceAxis SliceAxis = EVexKit_VolumeSliceAxis::Z;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SlicePosition = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreateMesh = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreateColorAttrib = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	FVexKitNodeVolumeSliceParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeSlice : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeSlice() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Slice"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumeslice"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeSliceParameter::StaticStruct(); }
};
