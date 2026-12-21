#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeDivide.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeDivideParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Parameter)
	FString Group = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Parameter)
	int64 Divisions = 2;
	FVexKitNodeEdgeDivideParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeDivide : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeDivide() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeDivide"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgedivide"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeDivideParameter::StaticStruct(); }
};
