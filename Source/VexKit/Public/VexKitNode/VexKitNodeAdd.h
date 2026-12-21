#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAdd.generated.h"

USTRUCT(BlueprintType)
struct FVexKit_AddPoint
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Point", meta = (ToolTip = "Point position"))
	FVector Position = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Point", meta = (ToolTip = "Weight for NURBS/Bezier curves"))
	double Weight = 1.0;
};

USTRUCT(BlueprintType)
struct FVexKit_AddPrimitives
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Add Primitives", meta = (ToolTip = "Point pattern to connect, e.g. '0-3' or '1 2 3 4'"))
	FString Pattern;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Add Primitives", meta = (ToolTip = "Create closed polygon instead of open polyline"))
	bool bClosed = false;
};

UENUM(BlueprintType)
enum class EVexKitAddPolyMode : uint8
{
	ByPattern UMETA(DisplayName = "By Pattern"),
	ByGroup UMETA(DisplayName = "By Group")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAddParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// Points Tab
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points", meta = (ToolTip = "Points to add with position and weight"))
	TArray<FVexKit_AddPoint> Points;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Points", meta = (ToolTip = "Delete all primitives but keep points"))
	bool bDeleteGeoButKeepPoints = false;

	// Polygons Tab - By Pattern
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons", meta = (ToolTip = "Method to create polygons"))
	EVexKitAddPolyMode PolyMode = EVexKitAddPolyMode::ByPattern;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Pattern", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByPattern", EditConditionHides))
	TArray<FVexKit_AddPrimitives> Primitives;

	// Polygons Tab - By Group
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Group", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByGroup", EditConditionHides, ToolTip = "Point group to connect"))
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Group", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByGroup", EditConditionHides, ToolTip = "Sub-group step for connection"))
	int32 N = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Group", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByGroup", EditConditionHides, ToolTip = "Connect points with same attribute value"))
	FString ConnectByAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Group", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByGroup", EditConditionHides, ToolTip = "Create closed polygon"))
	bool bClosedByGroup = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Polygons|By Group", meta = (EditCondition = "PolyMode == EVexKitAddPolyMode::ByGroup", EditConditionHides, ToolTip = "Remove points not used by any primitive"))
	bool bRemoveUnusedPoints = false;

	// Particles Tab
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Particles", meta = (ToolTip = "Create a particle system primitive"))
	bool bAddParticleSystem = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Particles", meta = (EditCondition = "bAddParticleSystem", EditConditionHides, ToolTip = "Point group to add to particle system"))
	FString ParticleGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Particles", meta = (EditCondition = "bAddParticleSystem", EditConditionHides, ToolTip = "Add unused points to particle system"))
	bool bAddUnusedToParticle = false;

	FVexKitNodeAddParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAdd : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAdd()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Add");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.add");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAddParameter::StaticStruct(); }
};
