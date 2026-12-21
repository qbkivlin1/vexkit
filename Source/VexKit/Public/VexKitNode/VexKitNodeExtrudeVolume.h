#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtrudeVolume.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeExtrudeVolumeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Depth = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector BaseNormal = FVector(0, 0, -1);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bFlattenBase = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double BasePadding = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double BaseLift = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	FString TopGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	FString BaseGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	FString SideGroup;
	
	FVexKitNodeExtrudeVolumeParameter() { InputCount = 1; OutputCount = 2; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtrudeVolume : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeExtrudeVolume() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Extrude Volume"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.extrudevolume"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtrudeVolumeParameter::StaticStruct(); }
};
