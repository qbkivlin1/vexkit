#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSnap.generated.h"

UENUM(BlueprintType)
enum class EVexKitSnapTo : uint8 { NearPoints, Grid, SpecifiedPoints };

UENUM(BlueprintType)
enum class EVexKitSnapPosition : uint8 { Average, First, Last, Min, Max };

USTRUCT(BlueprintType)
struct FVexKitNodeSnapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitSnapTo SnapTo = EVexKitSnapTo::Grid;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0001"))
	double SnapDistance = 0.1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid", meta=(ClampMin="0.0001", EditCondition="SnapTo==EVexKitSnapTo::Grid"))
	double GridSpacingX = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid", meta=(ClampMin="0.0001", EditCondition="SnapTo==EVexKitSnapTo::Grid"))
	double GridSpacingY = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid", meta=(ClampMin="0.0001", EditCondition="SnapTo==EVexKitSnapTo::Grid"))
	double GridSpacingZ = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid", meta=(EditCondition="SnapTo==EVexKitSnapTo::Grid"))
	FVector GridOffset = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="SnapTo==EVexKitSnapTo::NearPoints"))
	EVexKitSnapPosition OutputPosition = EVexKitSnapPosition::Average;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(EditCondition="SnapTo==EVexKitSnapTo::SpecifiedPoints"))
	FString TargetAttrib = TEXT("target");
	
	FVexKitNodeSnapParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSnap : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSnap() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Snap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.fuse"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSnapParameter::StaticStruct(); }
};
