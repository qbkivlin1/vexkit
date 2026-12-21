#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSkin.generated.h"

UENUM(BlueprintType)
enum class EVexKit_SkinConnectivity : uint8 { ROWS UMETA(DisplayName = "Rows"), COLUMNS UMETA(DisplayName = "Columns") };

USTRUCT(BlueprintType)
struct FVexKitNodeSkinParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UCrossSections;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString VCrossSections;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_SkinConnectivity Connectivity = EVexKit_SkinConnectivity::ROWS;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bPreserveShape = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bVWrap = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bKeepPrimitives = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bOutputPolygons = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="2")) int32 ResampleCount = 10;
	FVexKitNodeSkinParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSkin : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSkin() : UVexKitNodeBase() { Category = TEXT("Spline"); Name = TEXT("Skin"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.skin"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSkinParameter::StaticStruct(); }
private:
	TArray<FVector> ResampleCurve(const TArray<FVector>& Points, int32 Count, bool bClosed);
};
