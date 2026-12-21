#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtrude.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ExtrudeFaceType : uint8
{
	Polygon UMETA(DisplayName = "Polygon"),
	None UMETA(DisplayName = "No Output")
};

UENUM(BlueprintType)
enum class EVexKit_ExtrudeFusion : uint8
{
	All UMETA(DisplayName = "All Points"),
	Minimal UMETA(DisplayName = "Minimal"),
	Individual UMETA(DisplayName = "Individual Faces")
};

USTRUCT(BlueprintType)
struct FVexKitNodeExtrudeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Thickness = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 Divisions = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_ExtrudeFusion PointFusion = EVexKit_ExtrudeFusion::All;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Faces")
	EVexKit_ExtrudeFaceType FrontFace = EVexKit_ExtrudeFaceType::Polygon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Faces")
	EVexKit_ExtrudeFaceType BackFace = EVexKit_ExtrudeFaceType::Polygon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Faces")
	EVexKit_ExtrudeFaceType SideMesh = EVexKit_ExtrudeFaceType::Polygon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double ThicknessOffset = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double ThicknessScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double DepthOffset = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double DepthScale = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cusp")
	bool bCuspSides = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cusp", meta=(ClampMin="0.0", ClampMax="180.0"))
	double SideCuspAngle = 60.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	bool bCreateOutputGroups = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateOutputGroups"))
	FString FrontGroup = TEXT("front");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateOutputGroups"))
	FString BackGroup = TEXT("back");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateOutputGroups"))
	FString SideGroup = TEXT("side");
	
	FVexKitNodeExtrudeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtrude : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeExtrude() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Extrude"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.extrude"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtrudeParameter::StaticStruct(); }
};
