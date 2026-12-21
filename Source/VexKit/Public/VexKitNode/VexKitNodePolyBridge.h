#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyBridge.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyBridgeSource : uint8 { SourceGroup, DestGroup, BothGroups };

USTRUCT(BlueprintType)
struct FVexKitNodePolyBridgeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup = TEXT("source");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString DestGroup = TEXT("dest");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 Divisions = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bAutoMatch = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverse = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bClosedBridge = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Twist = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Scale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bDeleteSource = false;
	FVexKitNodePolyBridgeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyBridge : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyBridge() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyBridge"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polybridge"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyBridgeParameter::StaticStruct(); }
private:
	TArray<TPair<int64, int64>> GetEdgesFromGroup(FVexKit_Geo& Geo, const FString& GroupName, FVexKit_VexContextInstance& VCI);
	TArray<int64> GetOrderedPointsFromEdges(const TArray<TPair<int64, int64>>& Edges);
	void CreateBridgeFaces(FVexKit_VexContextInstance& VCI, const TArray<int64>& SourcePoints, const TArray<int64>& DestPoints, int32 Divisions, bool bClosed);
};
