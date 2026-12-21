#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeBlast.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeBlastParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_AttributeClass RunOver = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bDeleteNonSelected = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRecomputeNormal = false;

	FVexKitNodeBlastParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeBlast : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeBlast()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Blast");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.blast");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBlastParameter::StaticStruct(); }
};