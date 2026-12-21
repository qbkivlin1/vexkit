#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSuperquad.generated.h"

UENUM(BlueprintType)
enum class EVexKitSuperquadOrientation : uint8
{
	ZAxis UMETA(DisplayName="Z Axis"),
	XAxis UMETA(DisplayName="X Axis"),
	YAxis UMETA(DisplayName="Y Axis")
};

USTRUCT(BlueprintType)
struct FVexKitNodeSuperquadParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Size")
	FVector Radius = FVector(100.0, 100.0, 100.0);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FVector Center = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FRotator Rotate = FRotator::ZeroRotator;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	EVexKitSuperquadOrientation Orientation = EVexKitSuperquadOrientation::ZAxis;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Divisions", meta=(ClampMin="3", ClampMax="100"))
	int32 Rows = 12;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Divisions", meta=(ClampMin="3", ClampMax="100"))
	int32 Columns = 24;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape", meta=(ClampMin="0.01", ClampMax="10.0"))
	double XYExponent = 1.0;  // <1=星形, 1=圆, >1=方形
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shape", meta=(ClampMin="0.01", ClampMax="10.0"))
	double ZExponent = 1.0;
	
	FVexKitNodeSuperquadParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSuperquad : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSuperquad() : UVexKitNodeBase() { Category = TEXT("Create"); Name = TEXT("Superquad"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.sphere"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSuperquadParameter::StaticStruct(); }
};
