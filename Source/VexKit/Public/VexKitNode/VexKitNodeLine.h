#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeLine.generated.h"

UENUM(BlueprintType)
enum class EVexKitLinePrimType : uint8
{
	Polygon UMETA(DisplayName="Polygon"),
	Bezier UMETA(DisplayName="Bezier Curve"),
	Points UMETA(DisplayName="Points")
};

USTRUCT(BlueprintType)
struct FVexKitNodeLineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitLinePrimType PrimitiveType = EVexKitLinePrimType::Polygon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Origin = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Direction = FVector(0, 1, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Length = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="2"))
	int32 Points = 2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="PrimitiveType==EVexKitLinePrimType::Bezier", EditConditionHides, ClampMin="2", ClampMax="11"))
	int32 Order = 2;

	FVexKitNodeLineParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeLine : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeLine()
	{
		Category = TEXT("Create");
		Name = TEXT("Line");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.line");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeLineParameter::StaticStruct(); }
};