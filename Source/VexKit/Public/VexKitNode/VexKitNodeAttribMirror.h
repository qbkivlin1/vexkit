#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribMirror.generated.h"

UENUM(BlueprintType)
enum class EVexKit_MirrorAxis : uint8 { X UMETA(DisplayName="X (YZ Plane)"), Y UMETA(DisplayName="Y (XZ Plane)"), Z UMETA(DisplayName="Z (XY Plane)") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribMirrorParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mirror") EVexKit_MirrorAxis MirrorAxis = EVexKit_MirrorAxis::X;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mirror") FVector Origin = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mirror") bool bMirrorPosition = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mirror") bool bMirrorNormal = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mirror") bool bMirrorVelocity = true;
	FVexKitNodeAttribMirrorParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribMirror : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribMirror() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribMirror"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribmirror"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribMirrorParameter::StaticStruct(); }
private:
	FVector MirrorVector(const FVector& V, EVexKit_MirrorAxis Axis, const FVector& Origin, bool bIsDirection = false);
};
