#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeFFT.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeFFTParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 源Volume组(实部)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString RealField = TEXT("density");
	
	// 虚部Volume名(留空则使用零)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString ImagField;
	
	// 将DC分量移至中心
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCenterDC = true;
	
	// 逆向FFT
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bInvert = false;
	
	// 归一化
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bNormalize = true;
	
	// 2D切片模式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCompute2DSlices = false;
	
	// 2D切片轴向(0=X, 1=Y, 2=Z)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bCompute2DSlices"))
	int32 SliceAxis = 2;
	
	FVexKitNodeVolumeFFTParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeFFT : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeFFT() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume FFT"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumefft"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeFFTParameter::StaticStruct(); }
};
