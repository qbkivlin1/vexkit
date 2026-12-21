#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeMirror.generated.h"

UENUM(BlueprintType)
enum class EVexKitMirrorAxis : uint8 { X, Y, Z };

UENUM(BlueprintType)
enum class EVexKitMirrorOperation : uint8 { Copy UMETA(DisplayName="Copy and Mirror"), Move UMETA(DisplayName="Move Only") };

USTRUCT(BlueprintType)
struct FVexKitNodeMirrorParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitMirrorOperation Operation = EVexKitMirrorOperation::Copy;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitMirrorAxis MirrorAxis = EVexKitMirrorAxis::X;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Origin = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Direction = FVector(1, 0, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUseCustomDirection = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepOriginal = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double WeldDistance = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bWeldSeam = false;
	FVexKitNodeMirrorParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeMirror : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeMirror() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("Mirror"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.mirror"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeMirrorParameter::StaticStruct(); }
private:
	FVector GetMirrorNormal(const FVexKitNodeMirrorParameter& Param);
	FVector MirrorPoint(const FVector& Point, const FVector& Origin, const FVector& Normal);
	FVector MirrorVector(const FVector& Vec, const FVector& Normal);
};
