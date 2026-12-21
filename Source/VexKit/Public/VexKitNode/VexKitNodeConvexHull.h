#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeConvexHull.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ConvexHullMode : uint8
{
	Hull3D UMETA(DisplayName = "3D Convex Hull"),
	Hull2D UMETA(DisplayName = "2D Convex Hull (XY Plane)")
};

USTRUCT(BlueprintType)
struct FVexKitNodeConvexHullParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ConvexHullMode Mode = EVexKit_ConvexHullMode::Hull3D;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bKeepOriginal = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bPerPiece = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bPerPiece")) FString PieceAttrib = TEXT("class");
	FVexKitNodeConvexHullParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeConvexHull : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeConvexHull() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Convex Hull"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.bound"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeConvexHullParameter::StaticStruct(); }
};
