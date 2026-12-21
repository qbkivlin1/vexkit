#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeWireframe.generated.h"

UENUM(BlueprintType)
enum class EVexKitWireframeEdgeType : uint8
{
	AllEdges UMETA(DisplayName="All Edges"),
	BoundaryEdges UMETA(DisplayName="Boundary Edges"),
	SharedEdges UMETA(DisplayName="Shared Edges")
};

USTRUCT(BlueprintType)
struct FVexKitNodeWireframeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Edge")
	EVexKitWireframeEdgeType EdgeType = EVexKitWireframeEdgeType::AllEdges;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire", meta=(ClampMin="0.001"))
	double WireRadius = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wire", meta=(ClampMin="3", ClampMax="32"))
	int32 Divisions = 6;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Joint")
	bool bCreateJointSpheres = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Joint", meta=(EditCondition="bCreateJointSpheres", ClampMin="0.5", ClampMax="2.0"))
	double JointScale = 1.0;
	
	FVexKitNodeWireframeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeWireframe : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeWireframe() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Wireframe"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polywire"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeWireframeParameter::StaticStruct(); }
};
