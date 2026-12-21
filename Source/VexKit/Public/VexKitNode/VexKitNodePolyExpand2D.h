#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyExpand2D.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyExpand2DOutput : uint8 { OffsetCurves, OffsetSurfaces };

USTRUCT(BlueprintType)
struct FVexKitNodePolyExpand2DParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyExpand2DOutput OutputType = EVexKitPolyExpand2DOutput::OffsetSurfaces;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Offset = 0.1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="100"))
	int32 Divisions = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bOutputInside = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bOutputOutside = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepInput = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector PlaneNormal = FVector::UpVector;
	
	FVexKitNodePolyExpand2DParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyExpand2D : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyExpand2D() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyExpand2D"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyexpand2d"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyExpand2DParameter::StaticStruct(); }
private:
	TArray<FVector> OffsetPolygon(const TArray<FVector>& Points, double Offset, const FVector& Normal);
};
