#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeFillet.generated.h"

UENUM(BlueprintType)
enum class EVexKit_FilletType : uint8 { FREEFORM UMETA(DisplayName = "Freeform"), CONVEX UMETA(DisplayName = "Convex"), CIRCULAR UMETA(DisplayName = "Circular") };

USTRUCT(BlueprintType)
struct FVexKitNodeFilletParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 N = 2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_FilletType FilletType = EVexKit_FilletType::CIRCULAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 Order = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 Divisions = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double LeftU = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightU = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double LeftWidth = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double RightWidth = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bKeepOriginal = false;
	FVexKitNodeFilletParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeFillet : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeFillet() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Fillet"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.fillet"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeFilletParameter::StaticStruct(); }
private:
	TArray<FVector> CreateFilletCurve(const FVector& P0, const FVector& T0, const FVector& P1, const FVector& T1, EVexKit_FilletType Type, int32 Divisions);
	FVector GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed);
	FVector GetTangentAtU(const TArray<FVector>& Points, double U, bool bClosed);
};
