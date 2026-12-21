#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeHole.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeHoleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;  // 内部面组
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUnbridgeHoles = false;  // 移除已有桥接
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0"))
	double DistanceTolerance = 0.01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="180.0"))
	double AngleTolerance = 15.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bSnapToOutline = false;
	
	FVexKitNodeHoleParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeHole : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeHole() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Hole"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.hole"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeHoleParameter::StaticStruct(); }
};
