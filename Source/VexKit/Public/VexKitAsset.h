#pragma once

#include "CoreMinimal.h"
#include "DynamicMeshBuilder.h"
#include "UObject/Object.h"
#include "Engine/VolumeTexture.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "VexKitAsset.generated.h"
enum class EVexKitNodeState : uint8
{
	Template,
	Display,
	Lock,
	Bypass
};

USTRUCT()
struct FVexKitPolyEditContextDomain
{
	GENERATED_BODY()
	TArray<int32> Prims;
	UPROPERTY()
	TArray<FVexKit_Edge> Edges;
	UPROPERTY()
	TArray<int32> Points;
};

USTRUCT()
struct FVexKitPolyEditContext
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKitPolyEditContextDomain Hover;
	UPROPERTY()
	FVexKitPolyEditContextDomain Select;

	void ResetHover()
	{
		Hover = {};
	};
	void ResetSelect()
	{
		Select = {};
	};
};

USTRUCT()
struct FVexKitVolumeData
{
	GENERATED_BODY()
	UPROPERTY()
	FUintVector Resolution = FUintVector::ZeroValue;
	UPROPERTY()
	double VoxelSize = 100.0;
	UPROPERTY()
	FVector Origin = FVector::ZeroVector;
	UPROPERTY()
	TArray<float> DensityData; // 线性存储的密度数据 [Z][Y][X]
};

USTRUCT()
struct FVexKitAssetRHI
{
	GENERATED_BODY()
	UPROPERTY()
	TArray<FVector> Points;
	UPROPERTY()
	TArray<uint32> IndicesPrim;
	UPROPERTY()
	TArray<uint32> IndicesEdge;
	UPROPERTY()
	TArray<uint32> IndicesPoint;
	UPROPERTY()
	TArray<FIntVector> PrimRanges;
	UPROPERTY()
	TArray<FVector> PrimNormals;
	UPROPERTY()
	TArray<FVector> PrimCenters;
	UPROPERTY()
	TArray<FVector> PointNormals;
	UPROPERTY()
	TArray<FVector> PointColors;
	UPROPERTY()
	TArray<FVector> PointUVs;
	UPROPERTY()
	TArray<FVector> VertexNormals;
	UPROPERTY()
	TArray<FVector> VertexPositions; // vertex positions for vtx normal/number visualization
	UPROPERTY()
	TArray<int32> VertexToPointIndex; // vertex index -> point index mapping
	UPROPERTY()
	FBox BoundingBox;
	UPROPERTY()
	TArray<FVexKitVolumeData> Volumes; // Volume数据列表
	UPROPERTY()
	TMap<int32, int32> PrimIndexToVolumeIndex; // PrimIndex -> VolumeIndex映射
};

// Text label data for ptnum/vtxnum/primnum visualization (local space)
struct FVexKitTextLabel
{
	FString Text;
	FVector LocalPosition;
	FColor Color;
	
	FVexKitTextLabel() = default;
	FVexKitTextLabel(const FString& InText, const FVector& InPos, const FColor& InColor)
		: Text(InText), LocalPosition(InPos), Color(InColor) {}
};

struct VEXKIT_API HVexKitMeshPrimProxy : public HHitProxy
{
	DECLARE_HIT_PROXY();
	int32				PrimIndex;

	HVexKitMeshPrimProxy(int32 InPrimIndex):
		HHitProxy(HPP_World),
		PrimIndex(InPrimIndex)
	{}
};

struct VEXKIT_API HVexKitMeshEdgeProxy : public HHitProxy
{
	DECLARE_HIT_PROXY();
	FVexKit_Edge Edge;

	HVexKitMeshEdgeProxy(int32 InPointIndex0, int32 InPointIndex1):
		HHitProxy(HPP_World),
		Edge(InPointIndex0, InPointIndex1)
	{}
};

struct VEXKIT_API HVexKitMeshPointProxy : public HHitProxy
{
	DECLARE_HIT_PROXY();
	int32				PointIndex;

	HVexKitMeshPointProxy(int32 InPointIndex):
		HHitProxy(HPP_World),
		PointIndex(InPointIndex)
	{}
};

class VEXKIT_API FVexKitRenderData
{
public:
	FRenderCommandFence ReleaseFence;
public:
	// RT
	FStaticMeshVertexBuffers VertexBuffersRT;
	FDynamicMeshIndexBuffer32 IndexBufferPrimRT;
	FDynamicMeshIndexBuffer32 IndexBufferEdgeRT;
	FDynamicMeshIndexBuffer32 IndexBufferPointRT;
	FLocalVertexFactory VertexFactoryRT;
	
	TArray<FDynamicMeshVertex> VerticesRT;
	FVexKitAssetRHI AssetRHIRT;
	
	// Normal visualization buffers
	FStaticMeshVertexBuffers NormalVertexBuffersRT;
	FDynamicMeshIndexBuffer32 IndexBufferPointNormalRT;
	FDynamicMeshIndexBuffer32 IndexBufferVertexNormalRT;
	FDynamicMeshIndexBuffer32 IndexBufferPrimNormalRT;
	FLocalVertexFactory NormalVertexFactoryRT;
	TArray<FDynamicMeshVertex> NormalVerticesRT;
	
	// Volume Texture资源
	TArray<class UVolumeTexture*> VolumeTexturesRT;
	// Volume材质实例（每个Volume一个）
	TArray<class UMaterialInstanceDynamic*> VolumeMaterialInstancesRT;
	
	// GT
	FVexKitAssetRHI AssetRHIGT;
	
#if WITH_EDITOR
	// RT
	TArray<TRefCountPtr<HHitProxy>> HitProxiesForPrimRT;
	TArray<TRefCountPtr<HHitProxy>> HitProxiesForEdgeRT;
	TArray<TRefCountPtr<HHitProxy>> HitProxiesForPointRT;
	
#endif

	// Text labels for ptnum/vtxnum/primnum visualization (local space, built once)
	TArray<FVexKitTextLabel> TextLabelsPtNum;
	TArray<FVexKitTextLabel> TextLabelsVtxNum;
	TArray<FVexKitTextLabel> TextLabelsPrimNum;

	FVexKitRenderData();
	~FVexKitRenderData();
	void InitResources(UVexKitAsset* InAsset);
	void ReleaseResources();

	bool bInitResources = false;
	bool bInitRHI = false;
};

UCLASS(BlueprintType)
class VEXKIT_API UVexKitAsset : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category="Vex")
	TMap<FGuid, FInstancedStruct> DataNodeMap;
	TUniquePtr<class FVexKitRenderData> RenderData;

	// 调试状态（每个 Asset 独立）
	TSharedPtr<FVexDebugState> DebugState;

	UVexKitAsset();
    bool IsUpstreamContainNode(const FGuid& InRootNodeGuid, const FGuid& InContainNodeGuid);
	bool Cook(const FGuid& InNodeGuid);
	bool RefreshRHI();

	bool IsDataNodeExist(const FGuid& InGuid) const;
	FVexKitDataNode& GetDataNode(const FGuid& InGuid);
	FVexKitDataNode& AddDataNode(const FGuid& InGuid, FVexKitDataNode& InTemplate);

	FVexKitDataNode* GetDisplayNodePtr();

#if WITH_EDITORONLY_DATA
	// Import data for this 
	UPROPERTY(VisibleAnywhere, Instanced, Category = ImportSettings)
	class UAssetImportData* AssetImportData;

	// UObject interface
	virtual void PostInitProperties() override;
	virtual void GetAssetRegistryTags(FAssetRegistryTagsContext AssetRegistryTagsContext) const override;
	virtual void Serialize(FArchive& Ar) override;
	virtual bool IsAsset() const override { return true; }
	// End of UObject interface

	UPROPERTY(Transient)
	UEdGraph* EdGraph;

	virtual void PreSave(FObjectPreSaveContext SaveContext) override;

	UPROPERTY(Transient)
	FVexKitPolyEditContext PolyEditContextGameThread;
	UPROPERTY(Transient)
	FVexKitPolyEditContext PolyEditContextRenderThread;
	
#endif
	
	virtual void BeginDestroy() override;
	virtual bool IsReadyForFinishDestroy() override;
	bool IsRenderReady(bool bRT = false);
private:
	void GetAssetRHI(FVexKitAssetRHI& OutRHI);
	void InitResources();
	void ReleaseResources();

	friend class FVexKitRenderData;
};
