#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "Utils/VexKitUtils.h"
#include "VexKitNodeAttribNoise.generated.h"

UENUM(BlueprintType)
enum class EVexKit_NoiseType : uint8 { Fast UMETA(DisplayName="Fast"), SparseConvolution UMETA(DisplayName="Sparse Convolution"), Alligator UMETA(DisplayName="Alligator"), Perlin UMETA(DisplayName="Perlin"), PerlinFlow UMETA(DisplayName="Perlin Flow"), Simplex UMETA(DisplayName="Simplex"), WorleyCellularF1 UMETA(DisplayName="Worley Cellular F1"), WorleyCellularF2MinusF1 UMETA(DisplayName="Worley Cellular F2-F1"), ManhattanCellularF1 UMETA(DisplayName="Manhattan Cellular F1"), ManhattanCellularF2MinusF1 UMETA(DisplayName="Manhattan Cellular F2-F1"), ChebyshevCellularF1 UMETA(DisplayName="Chebyshev Cellular F1"), ChebyshevCellularF2MinusF1 UMETA(DisplayName="Chebyshev Cellular F2-F1") };

UENUM(BlueprintType)
enum class EVexKit_FractalType : uint8 { None UMETA(DisplayName="None"), FBm UMETA(DisplayName="FBm"), Ridged UMETA(DisplayName="Ridged"), PingPong UMETA(DisplayName="Ping Pong") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribNoiseParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("noise");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeType AttributeType = EVexKit_AttributeType::FLOAT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_GeoMode Operation = EVexKit_GeoMode::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise Along Vector") bool bNoiseAlongVector = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise Along Vector", meta=(EditCondition="bNoiseAlongVector", EditConditionHides)) FString VectorAttribute = TEXT("N");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") EVexKit_NoiseType NoiseType = EVexKit_NoiseType::Perlin;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") double Frequency = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") double Amplitude = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") FVector Offset = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") int32 Seed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Noise") bool bUsePosition = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fractal") EVexKit_FractalType FractalType = EVexKit_FractalType::None;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fractal", meta=(ClampMin=1, ClampMax=10)) int32 Octaves = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fractal") double Lacunarity = 2.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fractal") double Gain = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cellular", meta=(ClampMin=0.0, ClampMax=1.0)) double CellularJitter = 1.0;
	FVexKitNodeAttribNoiseParameter() { InputCount = 1; OutputCount = 1; }
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribNoiseFloatParameter : public FVexKitNodeAttribNoiseParameter { GENERATED_BODY() FVexKitNodeAttribNoiseFloatParameter() : FVexKitNodeAttribNoiseParameter() { AttributeType = EVexKit_AttributeType::FLOAT; } };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribNoiseVectorParameter : public FVexKitNodeAttribNoiseParameter { GENERATED_BODY() FVexKitNodeAttribNoiseVectorParameter() : FVexKitNodeAttribNoiseParameter() { AttributeType = EVexKit_AttributeType::VECTOR; } };

UCLASS()
class VEXKIT_API UVexKitNodeAttribNoise : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribNoise() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribNoise"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribnoise"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribNoiseParameter::StaticStruct(); }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribNoiseFloat : public UVexKitNodeAttribNoise
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribNoiseFloat() : UVexKitNodeAttribNoise() { Name = TEXT("AttribNoiseFloat"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribNoiseFloatParameter::StaticStruct(); }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribNoiseVector : public UVexKitNodeAttribNoise
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribNoiseVector() : UVexKitNodeAttribNoise() { Name = TEXT("AttribNoiseVector"); }
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribNoiseVectorParameter::StaticStruct(); }
};
