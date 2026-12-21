#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyPath.generated.h"

UENUM(BlueprintType)
enum class EVexKit_PolyPathShape : uint8 { CIRCLE, SQUARE };

USTRUCT(BlueprintType)
struct FVexKitNodePolyPathParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_PolyPathShape Shape = EVexKit_PolyPathShape::CIRCLE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Shape!=EVexKit_PolyPathShape::CUSTOM", EditConditionHides))
	double Radius = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Shape==EVexKit_PolyPathShape::CIRCLE", EditConditionHides))
	int32 Divisions = 8;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCaps = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bScaleAlongPath = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bScaleAlongPath", EditConditionHides))
	double StartScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bScaleAlongPath", EditConditionHides))
	double EndScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bTwistAlongPath = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bTwistAlongPath", EditConditionHides))
	double TwistAngle = 0.0;
	FVexKitNodePolyPathParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyPath : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyPath() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyPath"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polywire"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyPathParameter::StaticStruct(); }
private:
	TArray<FVector2D> GenerateCircleProfile(double Radius, int32 Divisions);
	TArray<FVector2D> GenerateSquareProfile(double Radius);
	void CalculateFrame(const FVector& Tangent, const FVector& PrevNormal, FVector& OutNormal, FVector& OutBinormal);
	void SweepAlongPath(const TArray<FVector>& PathPoints, const TArray<FVector2D>& ProfilePoints, const FVexKitNodePolyPathParameter& Parameter, TArray<FVector>& OutVertices, TArray<TArray<int64>>& OutFaces, bool bClosedPath);
};
