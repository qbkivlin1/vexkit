#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyLoft.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyLoftMinimize : uint8 { TwoPointDistance, ThreePointDistance };

USTRUCT(BlueprintType)
struct FVexKitNodePolyLoftParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bConnectClosestEnds = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bConsolidatePoints = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", EditCondition="bConsolidatePoints"))
	double ConsolidateDistance = 0.001;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyLoftMinimize Minimize = EVexKitPolyLoftMinimize::TwoPointDistance;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUWrap = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bVWrap = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepPrimitives = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0"))
	double CollinearityTolerance = 0.0001;
	
	FVexKitNodePolyLoftParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyLoft : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyLoft() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyLoft"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyloft"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyLoftParameter::StaticStruct(); }
private:
	int32 FindBestStartIndex(const TArray<FVector>& Source, const TArray<FVector>& Dest);
};
