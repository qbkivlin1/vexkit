#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAssemble.generated.h"

UENUM(BlueprintType)
enum class EVexKitAssemblePivotLocation : uint8
{
	Centroid UMETA(DisplayName = "Centroid"),
	BoundingBoxCenter UMETA(DisplayName = "Bounding Box Center"),
	Origin UMETA(DisplayName = "Origin")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAssembleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group", meta = (ToolTip = "Primitives to assemble"))
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group", meta = (ToolTip = "Inside faces group created by Break node"))
	FString InsideGroup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta = (ToolTip = "Prefix for piece names and groups"))
	FString OutputPrefix = TEXT("piece");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta = (ToolTip = "Create integer piece attribute on primitives"))
	bool bCreatePieceAttribute = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta = (EditCondition = "bCreatePieceAttribute", EditConditionHides))
	FString PieceAttributeName = TEXT("piece");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta = (ToolTip = "Create name attribute on primitives"))
	bool bCreateNameAttribute = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta = (ToolTip = "Create group for each piece"))
	bool bCreateGroups = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry", meta = (ToolTip = "Connect inside faces to outside faces"))
	bool bConnectInsideEdges = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry", meta = (ToolTip = "Cusp edges between inside and outside faces"))
	bool bCuspEdges = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry", meta = (EditCondition = "bCuspEdges", EditConditionHides, ToolTip = "Cusp angle threshold in degrees"))
	double CuspAngle = 60.0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pivot")
	EVexKitAssemblePivotLocation PivotLocation = EVexKitAssemblePivotLocation::Centroid;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pivot", meta = (ToolTip = "Create pivot attribute on primitives"))
	bool bCreatePivotAttribute = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Packed", meta = (ToolTip = "Output packed primitives instead of geometry"))
	bool bCreatePackedPrimitives = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Packed", meta = (EditCondition = "bCreatePackedPrimitives", EditConditionHides, ToolTip = "Path attribute for packed primitives"))
	FString PathAttribute = TEXT("path");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Packed", meta = (EditCondition = "bCreatePackedPrimitives", EditConditionHides, ToolTip = "Create packed fragments instead of packed geometry"))
	bool bCreatePackedFragments = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Packed", meta = (EditCondition = "bCreatePackedPrimitives", EditConditionHides, ToolTip = "Attributes to transfer to packed primitives"))
	FString TransferAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Packed", meta = (EditCondition = "bCreatePackedPrimitives", EditConditionHides, ToolTip = "Groups to transfer to packed primitives"))
	FString TransferGroups;

	FVexKitNodeAssembleParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAssemble : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAssemble()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Assemble");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.assemble");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAssembleParameter::StaticStruct(); }
};
