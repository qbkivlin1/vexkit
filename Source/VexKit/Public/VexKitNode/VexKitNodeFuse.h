#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeFuse.generated.h"

UENUM(BlueprintType)
enum class EVexKitFuseSnapTo : uint8
{
	NearPoints UMETA(DisplayName="Near Points"),
	Grid UMETA(DisplayName="Grid")
};

USTRUCT(BlueprintType)
struct FVexKitNodeFuseParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitFuseSnapTo SnapTo = EVexKitFuseSnapTo::NearPoints;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", EditCondition="SnapTo==EVexKitFuseSnapTo::NearPoints", EditConditionHides))
	double SnapDistance = 0.01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0001", EditCondition="SnapTo==EVexKitFuseSnapTo::Grid", EditConditionHides))
	double GridSpacing = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bFuseSnappedPoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepFusedPoints = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveUnusedPoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRecomputeAffectedNormals = true;

	FVexKitNodeFuseParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeFuse : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeFuse()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Fuse");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.fuse");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeFuseParameter::StaticStruct(); }
};
