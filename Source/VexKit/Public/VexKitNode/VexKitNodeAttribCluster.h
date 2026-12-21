#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribCluster.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ClusterDistanceMetric : uint8 { Euclidean UMETA(DisplayName="Euclidean"), Manhattan UMETA(DisplayName="Manhattan"), Chebyshev UMETA(DisplayName="Chebyshev") };

USTRUCT(BlueprintType)
struct FVexKit_ClusterControlAttribute
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Control") FString AttributeName = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Control") double Weight = 1.0;
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribClusterParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// General
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General", meta=(ClampMin=1)) int32 NumClusters = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") FString ClusterAttribName = TEXT("cluster");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") bool bOutputClusterCenters = false;
	// Control Attributes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Control") TArray<FVexKit_ClusterControlAttribute> ControlAttributes;
	// K-Means
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="KMeans", meta=(ClampMin=1)) int32 Iterations = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="KMeans") int32 Seed = 0;
	// Threshold
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Threshold") bool bUseThreshold = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Threshold", meta=(EditCondition="bUseThreshold", EditConditionHides)) FString ThresholdAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Threshold", meta=(EditCondition="bUseThreshold", EditConditionHides)) double ThresholdWeight = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Threshold", meta=(EditCondition="bUseThreshold", EditConditionHides)) double InitialThreshold = 4.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Threshold", meta=(EditCondition="bUseThreshold", EditConditionHides)) double GoalThreshold = 1.0;
	FVexKitNodeAttribClusterParameter() { InputCount = 2; OutputCount = 1; ControlAttributes.Add(FVexKit_ClusterControlAttribute()); }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribCluster : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribCluster() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("Cluster"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.cluster"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribClusterParameter::StaticStruct(); }
private:
	bool KMeansClustering(FVexKit_VexContext& Ctx, const FVexKitNodeAttribClusterParameter& Param, TArray<int64>& OutClusterIds, TArray<FVector>& OutCentroids);
	double CalculateDistance(const FVector& A, const FVector& B, EVexKit_ClusterDistanceMetric Metric);
	FVector GetClusteringVector(FVexKit_VexContextInstance& VCI, int64 PtId, const FVexKitNodeAttribClusterParameter& Param);
	int64 UnionFind(TArray<int64>& Parent, int64 X);
	void UnionMerge(TArray<int64>& Parent, TArray<int64>& Rank, int64 X, int64 Y);
};
