#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribCreate.h"
#include "VexKitNodeAttribRandomize.generated.h"

UENUM(BlueprintType)
enum class EVexKit_RandomDistribution : uint8 { UNIFORM UMETA(DisplayName="Uniform"), GAUSSIAN UMETA(DisplayName="Gaussian (Normal)"), EXPONENTIAL UMETA(DisplayName="Exponential"), DIRECTION UMETA(DisplayName="Direction (Unit Sphere)"), INSIDE_SPHERE UMETA(DisplayName="Inside Sphere") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribRandomizeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("rand");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttribValueType AttributeType = EVexKit_AttribValueType::FLOAT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_GeoMode Operation = EVexKit_GeoMode::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") EVexKit_RandomDistribution Distribution = EVexKit_RandomDistribution::UNIFORM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Random") int32 Seed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") FVector MinValue = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") FVector MaxValue = FVector::OneVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gaussian") double Mean = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Gaussian") double StdDev = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Direction") double Scale = 1.0;
	FVexKitNodeAttribRandomizeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribRandomize : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribRandomize() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribRandomize"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribrandomize"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribRandomizeParameter::StaticStruct(); }
private:
	double GaussianRandom(FRandomStream& RandomStream, double Mean, double StdDev);
	FVector RandomDirection(FRandomStream& RandomStream);
	FVector RandomInsideSphere(FRandomStream& RandomStream);
};
