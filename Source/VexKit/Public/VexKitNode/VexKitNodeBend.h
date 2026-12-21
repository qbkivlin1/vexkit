#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeBend.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBendParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend")
	float Angle = 45.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend")
	FVector Direction = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bend")
	float Length = 1000.0f;

	FVexKitNodeBendParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBend : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeBend()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Bend");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.twist");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBendParameter::StaticStruct(); }
};