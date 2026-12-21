#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeJoin.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeJoinParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bBlend = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0")) double Tolerance = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Bias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bConnectClosestEnds = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bWrapLastToFirst = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bKeepPrimitives = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bOnlyConnected = false;
	FVexKitNodeJoinParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeJoin : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeJoin() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Join"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.join"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeJoinParameter::StaticStruct(); }
private:
	TArray<FVector> BlendCurves(const TArray<FVector>& Curve1, const TArray<FVector>& Curve2, double Tolerance, double Bias);
	int32 FindClosestEndpoint(const TArray<FVector>& Points, const FVector& Target, bool& bIsStart);
};
