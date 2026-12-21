#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeVelocity.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeVelocityParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString VolumeGroup;
	
	// === 恒定速度 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Uniform")
	bool bAddUniformVelocity = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Uniform", meta=(EditCondition="bAddUniformVelocity"))
	FVector ConstantVelocity = FVector(0, 0, 100);
	
	// === 涡旋 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vortex")
	bool bAddVortex = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vortex", meta=(EditCondition="bAddVortex"))
	FVector VortexCenter = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vortex", meta=(EditCondition="bAddVortex"))
	FVector VortexDirection = FVector(0, 0, 1);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vortex", meta=(EditCondition="bAddVortex"))
	double AngularVelocity = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vortex", meta=(EditCondition="bAddVortex"))
	double VortexRadius = 500.0;
	
	// === 旋度噪声 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CurlNoise")
	bool bAddCurlNoise = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CurlNoise", meta=(EditCondition="bAddCurlNoise"))
	double NoiseScale = 100.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CurlNoise", meta=(EditCondition="bAddCurlNoise"))
	double SwirlSize = 200.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CurlNoise", meta=(EditCondition="bAddCurlNoise"))
	int32 Turbulence = 3;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="CurlNoise", meta=(EditCondition="bAddCurlNoise"))
	FVector NoiseOffset = FVector::ZeroVector;
	
	// === 从点生成 ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points")
	bool bAddPointVelocity = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="bAddPointVelocity"))
	FString PointGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="bAddPointVelocity"))
	FString VelocityAttribute = TEXT("v");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="bAddPointVelocity"))
	double PointVelocityScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="bAddPointVelocity"))
	double ExtrapolationDistance = 100.0;
	
	FVexKitNodeVolumeVelocityParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeVelocity : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeVelocity() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Velocity"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumevelocity"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeVelocityParameter::StaticStruct(); }
};
