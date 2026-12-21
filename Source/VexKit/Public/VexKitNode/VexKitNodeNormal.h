#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeNormal.generated.h"

UENUM(BlueprintType)
enum class EVexKitNormalAddTo : uint8
{
	Points UMETA(DisplayName="Points"),
	Vertices UMETA(DisplayName="Vertices"),
	Primitives UMETA(DisplayName="Primitives")
};

UENUM(BlueprintType)
enum class EVexKitNormalWeighting : uint8
{
	ByVertexAngle UMETA(DisplayName="By Vertex Angle"),
	EachVertexEqually UMETA(DisplayName="Each Vertex Equally"),
	ByFaceArea UMETA(DisplayName="By Face Area")
};

USTRUCT(BlueprintType)
struct FVexKitNodeNormalParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString OverrideNormal = TEXT("N");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bComputeNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bComputeNormals", EditConditionHides))
	EVexKitNormalAddTo AddNormalsTo = EVexKitNormalAddTo::Vertices;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bComputeNormals", EditConditionHides, ClampMin="0", ClampMax="180"))
	double CuspAngle = 30.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bComputeNormals", EditConditionHides))
	EVexKitNormalWeighting WeightingMethod = EVexKitNormalWeighting::ByVertexAngle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="!bComputeNormals", EditConditionHides))
	bool bMakeNormalsUnitLength = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseNormals = false;

	FVexKitNodeNormalParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeNormal : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeNormal() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Normal"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.normal"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeNormalParameter::StaticStruct(); }
};
