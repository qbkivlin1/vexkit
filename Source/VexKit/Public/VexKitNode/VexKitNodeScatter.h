#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeScatter.generated.h"

UENUM(BlueprintType)
enum class EVexKitScatterGenerate : uint8
{
	ByDensity UMETA(DisplayName="By Density"),
	CountPerPrimitive UMETA(DisplayName="Count per Primitive")
};

USTRUCT(BlueprintType)
struct FVexKitNodeScatterParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitScatterGenerate Generate = EVexKitScatterGenerate::ByDensity;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Generate==EVexKitScatterGenerate::ByDensity", EditConditionHides))
	bool bForceTotalCount = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Generate==EVexKitScatterGenerate::ByDensity && bForceTotalCount", EditConditionHides))
	int32 TotalCount = 1000;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Generate==EVexKitScatterGenerate::ByDensity && !bForceTotalCount", EditConditionHides))
	double DensityScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Generate==EVexKitScatterGenerate::CountPerPrimitive", EditConditionHides))
	int32 CountPerPrim = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 GlobalSeed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 RelaxIterations = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRandomizePointOrder = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output Attributes")
	bool bComputeNormal = true;

	FVexKitNodeScatterParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeScatter : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeScatter() : UVexKitNodeBase() { Category = TEXT("Particle"); Name = TEXT("Scatter"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.scatter"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeScatterParameter::StaticStruct(); }
};
