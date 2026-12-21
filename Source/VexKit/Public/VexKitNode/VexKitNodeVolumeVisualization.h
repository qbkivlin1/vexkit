#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeVisualization.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeVisMode : uint8
{
	Smoke,      // 烟雾模式
	HeightField // 高度场模式
};

UENUM(BlueprintType)
enum class EVexKit_VolumeColorRamp : uint8
{
	NoRamp,       // 直接使用值
	ClampedRamp,  // 钳制后应用渐变
	PeriodicRamp  // 周期性渐变
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeVisualizationParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString VolumeGroup;
	
	// 可视化模式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeVisMode VisMode = EVexKit_VolumeVisMode::Smoke;
	
	// === 密度设置 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Density")
	FString DensityField = TEXT("density");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Density")
	double DensityMin = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Density")
	double DensityMax = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Density")
	double DensityScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Density")
	double ShadowScale = 1.0;
	
	// === 颜色设置 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Color")
	FString DiffuseField;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Color")
	FLinearColor ExposedColor = FLinearColor::White;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Color")
	FLinearColor OccludedColor = FLinearColor::Black;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Color")
	double AmbientShadowScale = 1.0;
	
	// === 发射设置 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Emission")
	FString EmissionField;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Emission")
	double EmissionScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Emission")
	FString EmissionColorField;
	
	// === 颜色映射 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	EVexKit_VolumeColorRamp ColorRamp = EVexKit_VolumeColorRamp::NoRamp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	FLinearColor RampColorLow = FLinearColor::Black;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp")
	FLinearColor RampColorHigh = FLinearColor::White;
	
	// === 质量设置 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quality")
	int32 MaxVisRes = 256;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quality")
	int32 AmbientMapSize = 64;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quality")
	double AmbientStepRate = 0.5;
	
	FVexKitNodeVolumeVisualizationParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeVisualization : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeVisualization() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Visualization"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumevisualization"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeVisualizationParameter::StaticStruct(); }
};
