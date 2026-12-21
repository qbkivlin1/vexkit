#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTwist.generated.h"

UENUM(BlueprintType)
enum class EVexKitTwistOperation : uint8 { BEND UMETA(DisplayName = "Bend"), LINEAR_TAPER UMETA(DisplayName = "Linear Taper"), SHEAR UMETA(DisplayName = "Shear"), SQUASH_AND_STRETCH UMETA(DisplayName = "Squash and Stretch"), TAPER UMETA(DisplayName = "Taper"), TWIST UMETA(DisplayName = "Twist") };
UENUM(BlueprintType)
enum class EVexKitTwistAxis : uint8 { X UMETA(DisplayName = "X"), Y UMETA(DisplayName = "Y"), Z UMETA(DisplayName = "Z") };

USTRUCT(BlueprintType)
struct FVexKitNodeTwistParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitTwistOperation Operation = EVexKitTwistOperation::TWIST;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitTwistAxis PrimaryAxis = EVexKitTwistAxis::Z;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitTwistAxis SecondaryAxis = EVexKitTwistAxis::X;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVector Pivot = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Strength = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Rolloff = 0.0;
	FVexKitNodeTwistParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTwist : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeTwist()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Twist");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.twist");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTwistParameter::StaticStruct(); }
};