#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyCap.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePolyCapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCapAllUnsharedEdges = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseCaps = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bTriangulateCaps = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUniquePoints = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bUpdatePointNormals = true;
	
	FVexKitNodePolyCapParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyCap : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyCap() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyCap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polycap"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyCapParameter::StaticStruct(); }
private:
	TArray<TArray<int64>> FindBoundaryLoops(FVexKit_VexContextInstance& VCI);
};
