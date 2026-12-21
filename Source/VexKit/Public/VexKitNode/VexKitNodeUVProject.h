#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeUVProject.generated.h"

UENUM(BlueprintType)
enum class EVexKit_UVProjectionType : uint8 { PLANAR UMETA(DisplayName="Planar"), CYLINDRICAL UMETA(DisplayName="Cylindrical"), SPHERICAL UMETA(DisplayName="Spherical"), CUBIC UMETA(DisplayName="Cubic") };

UENUM(BlueprintType)
enum class EVexKit_UVProjectionAxis : uint8 { X_AXIS UMETA(DisplayName="X Axis"), Y_AXIS UMETA(DisplayName="Y Axis"), Z_AXIS UMETA(DisplayName="Z Axis") };

USTRUCT(BlueprintType)
struct FVexKitNodeUVProjectParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UVAttributeName = TEXT("uv");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::VERTEX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_UVProjectionType ProjectionType = EVexKit_UVProjectionType::PLANAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_UVProjectionAxis ProjectionAxis = EVexKit_UVProjectionAxis::Z_AXIS;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bInitializeFromBounds = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform", meta=(EditCondition="!bInitializeFromBounds")) FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FVector Scale = FVector::OneVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FRotator Rotation = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UV Adjustment") FVector2D UVOffset = FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UV Adjustment") FVector2D UVScale = FVector2D(1.0, 1.0);
	FVexKitNodeUVProjectParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeUVProject : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeUVProject() : UVexKitNodeBase() { Category = TEXT("UV"); Name = TEXT("UVProject"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.uvproject"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUVProjectParameter::StaticStruct(); }
private:
	FVector2D ProjectPlanar(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale, EVexKit_UVProjectionAxis Axis);
	FVector2D ProjectCylindrical(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale, EVexKit_UVProjectionAxis Axis);
	FVector2D ProjectSpherical(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale);
	FVector2D ProjectCubic(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale);
};
