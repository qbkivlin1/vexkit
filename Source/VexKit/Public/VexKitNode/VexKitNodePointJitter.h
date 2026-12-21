#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePointJitter.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePointJitterParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Scale = FVector(1.0, 1.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 Seed = 0;
	FVexKitNodePointJitterParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePointJitter : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePointJitter() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("PointJitter"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.pointjitter"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePointJitterParameter::StaticStruct(); }
};