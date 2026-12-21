#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTriDivide.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeTriDivideParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Root-3", meta=(ClampMin="0", ClampMax="6"))
	int32 Root3Depth = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Min Area")
	bool bUseMinArea = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Min Area", meta=(EditCondition="bUseMinArea", ClampMin="0"))
	double MinArea = 0.001;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Edge Split")
	bool bUseMinEdgeLength = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Edge Split", meta=(EditCondition="bUseMinEdgeLength", ClampMin="0"))
	double MinEdgeLength = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Edge Split")
	bool bUseNumberOfSplits = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Edge Split", meta=(EditCondition="bUseNumberOfSplits", ClampMin="1"))
	int32 NumberOfSplits = 1;
	
	FVexKitNodeTriDivideParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTriDivide : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeTriDivide() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("TriDivide"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.tridivide"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTriDivideParameter::StaticStruct(); }
};
