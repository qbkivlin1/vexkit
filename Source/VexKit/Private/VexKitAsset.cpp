// Fill out your copyright notice in the Description page of Project Settings.


#include "VexKitAsset.h"
#include "VexKitType.h"
#include "StaticMeshDescription.h"
#include "StaticMeshOperations.h"
#include "VexKitAssetSubsystem.h"
#include "VexKitMeshComponent.h"
#include "Components/LineBatchComponent.h"
#include "EditorFramework/AssetImportData.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/AssetRegistryTagsContext.h"
#include "UObject/ObjectSaveContext.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"


IMPLEMENT_HIT_PROXY( HVexKitMeshPrimProxy, HHitProxy );
IMPLEMENT_HIT_PROXY( HVexKitMeshEdgeProxy, HHitProxy );
IMPLEMENT_HIT_PROXY( HVexKitMeshPointProxy, HHitProxy );

#if WITH_EDITORONLY_DATA
class UVexKitAssetSubsystem;

void UVexKitAsset::PostInitProperties()
{
	Super::PostInitProperties();
}

void UVexKitAsset::GetAssetRegistryTags(FAssetRegistryTagsContext AssetRegistryTagsContext) const
{
	if (AssetImportData)
	{
		AssetRegistryTagsContext.AddTag(FAssetRegistryTag(SourceFileTagName(), AssetImportData->GetSourceData().ToJson(), FAssetRegistryTag::TT_Hidden));
	}
	Super::GetAssetRegistryTags(AssetRegistryTagsContext);
}

void UVexKitAsset::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);

	if (Ar.IsLoading() && Ar.UEVer() < VER_UE4_ASSET_IMPORT_DATA_AS_JSON && !AssetImportData)
	{
		// AssetImportData should always be valid
		AssetImportData = NewObject<UAssetImportData>(this, TEXT("AssetImportData"));
	}
}

void UVexKitAsset::PreSave(FObjectPreSaveContext SaveContext)
{
	UObject::PreSave(SaveContext);

	if(IsValid(EdGraph))
	{
		for (const TObjectPtr<UEdGraphNode>& EdGraphNode : EdGraph->Nodes)
		{
			FGuid& Guid = EdGraphNode->NodeGuid;
			if(!DataNodeMap.Contains(Guid)) continue;
			GetDataNode(Guid).Position = FVector2D(EdGraphNode->NodePosX, EdGraphNode->NodePosY);
		}
	}
}
#endif

FVexKitRenderData::FVexKitRenderData()
: VertexFactoryRT(GMaxRHIFeatureLevel, "VexKitRenderData")
, NormalVertexFactoryRT(GMaxRHIFeatureLevel, "VexKitNormalRenderData")
{
}

FVexKitRenderData::~FVexKitRenderData()
{
}

void FVexKitRenderData::InitResources(UVexKitAsset* InAsset)
{
	if(!bInitResources)
	{
		AssetRHIGT = {};
		InAsset->GetAssetRHI(AssetRHIGT);

		const auto PointNum = AssetRHIGT.Points.Num();
		if(!PointNum) return;

		// Build text labels for ptnum/vtxnum/primnum visualization (local space)
		const FColor PtNumColor = FColor::Cyan;
		const FColor VtxNumColor = FColor::Green;
		const FColor PrimNumColor = FColor::Orange;

		TextLabelsPtNum.Reset();
		TextLabelsPtNum.Reserve(PointNum);
		for(int32 PtId = 0; PtId < PointNum; PtId++)
		{
			TextLabelsPtNum.Emplace(FString::FromInt(PtId), AssetRHIGT.Points[PtId], PtNumColor);
		}

		TextLabelsVtxNum.Reset();
		TextLabelsVtxNum.Reserve(AssetRHIGT.VertexPositions.Num());
		for(int32 VtxId = 0, NumVtx = AssetRHIGT.VertexPositions.Num(); VtxId < NumVtx; VtxId++)
		{
			// offset slightly to avoid overlap with ptnum
			FVector Pos = AssetRHIGT.VertexPositions[VtxId] + FVector(2, 2, 0);
			TextLabelsVtxNum.Emplace(FString::FromInt(VtxId), Pos, VtxNumColor);
		}

		TextLabelsPrimNum.Reset();
		TextLabelsPrimNum.Reserve(AssetRHIGT.PrimCenters.Num());
		for(int32 PrimId = 0, NumPrim = AssetRHIGT.PrimCenters.Num(); PrimId < NumPrim; PrimId++)
		{
			TextLabelsPrimNum.Emplace(FString::FromInt(PrimId), AssetRHIGT.PrimCenters[PrimId], PrimNumColor);
		}

		// Volume资源复用
		static UMaterial* VolumeMaterial = LoadObject<UMaterial>(nullptr, TEXT("/Engine/EngineMaterials/VolumeTextureThumbnailMaterial.VolumeTextureThumbnailMaterial"));
		const int32 NumVolumes = AssetRHIGT.Volumes.Num();

		auto ShrinkArray = [](auto& Arr, int32 TargetNum) { while(Arr.Num() > TargetNum) if(auto* P = Arr.Pop()) P->ConditionalBeginDestroy(); };
		ShrinkArray(VolumeTexturesRT, NumVolumes);
		ShrinkArray(VolumeMaterialInstancesRT, NumVolumes);

		auto EnsureSlot = [](auto& Arr, int32 Idx, auto* NewVal) { if(Idx < Arr.Num()) Arr[Idx] = NewVal; else Arr.Add(NewVal); };

		for(int32 I = 0; I < NumVolumes; I++)
		{
			const FVexKitVolumeData& Vol = AssetRHIGT.Volumes[I];
			const FUintVector& Res = Vol.Resolution;
			if(!Res.X || !Res.Y || !Res.Z) continue;

			const int32 NumVoxels = Res.X * Res.Y * Res.Z, DataSize = NumVoxels * sizeof(float);
			UVolumeTexture* Tex = I < VolumeTexturesRT.Num() ? VolumeTexturesRT[I] : nullptr;
			FTexturePlatformData* PD = Tex ? Tex->GetPlatformData() : nullptr;

			if(!PD || PD->SizeX != (int32)Res.X || PD->SizeY != (int32)Res.Y || PD->GetNumSlices() != (int32)Res.Z)
			{
				if(Tex) Tex->ConditionalBeginDestroy();
				Tex = NewObject<UVolumeTexture>(GetTransientPackage(), NAME_None, RF_Transient);
				Tex->SRGB = false; Tex->CompressionSettings = TC_HDR; Tex->MipGenSettings = TMGS_NoMipmaps;
				Tex->Filter = TF_Bilinear; Tex->AddressMode = TA_Clamp;
				Tex->SetPlatformData(PD = new FTexturePlatformData());
				PD->SizeX = Res.X; PD->SizeY = Res.Y; PD->SetNumSlices(Res.Z); PD->PixelFormat = PF_R32_FLOAT;
				FTexture2DMipMap* Mip = new FTexture2DMipMap(); PD->Mips.Add(Mip);
				Mip->SizeX = Res.X; Mip->SizeY = Res.Y; Mip->SizeZ = Res.Z;
				EnsureSlot(VolumeTexturesRT, I, Tex);
			}

			FTexture2DMipMap& Mip = PD->Mips[0];
			Mip.BulkData.Lock(LOCK_READ_WRITE);
			float* Dst = reinterpret_cast<float*>(Mip.BulkData.Realloc(DataSize));
			Vol.DensityData.Num() == NumVoxels ? FMemory::Memcpy(Dst, Vol.DensityData.GetData(), DataSize) : FMemory::Memzero(Dst, DataSize);
			Mip.BulkData.Unlock();
			Tex->UpdateResource();

			UMaterialInstanceDynamic* Mat = I < VolumeMaterialInstancesRT.Num() ? VolumeMaterialInstancesRT[I] : nullptr;
			if(!Mat && VolumeMaterial) { Mat = UMaterialInstanceDynamic::Create(VolumeMaterial, GetTransientPackage()); EnsureSlot(VolumeMaterialInstancesRT, I, Mat); }
			if(Mat) Mat->SetTextureParameterValue(FName("PreviewVolume"), Tex);
		}

		UVexKitAssetSubsystem* VexKitAssetSubsystem = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
		VexKitAssetSubsystem->AddAssetRHIUpdateTask([this](FRHICommandListImmediate& RHICmdList)
		{
			AssetRHIRT = AssetRHIGT;
			const auto PointNum = AssetRHIRT.Points.Num();

			VerticesRT.Reset();
			VerticesRT.Reserve(PointNum);
			const bool bHasPointColors = AssetRHIRT.PointColors.Num() == PointNum;
			for (int32 PtIdx = 0; PtIdx < PointNum; PtIdx++)
			{
				FDynamicMeshVertex Vert;
				const FVector& Pos = AssetRHIRT.Points[PtIdx];
				Vert.Position = FVector3f(Pos);

				// 顶点色：优先使用Cd属性，否则使用白色
				if (bHasPointColors)
				{
					const FVector& Cd = AssetRHIRT.PointColors[PtIdx];
					Vert.Color = FColor(
						FMath::Clamp(static_cast<int32>(Cd.X * 255), 0, 255),
						FMath::Clamp(static_cast<int32>(Cd.Y * 255), 0, 255),
						FMath::Clamp(static_cast<int32>(Cd.Z * 255), 0, 255),
						255);
				}
				else
				{
					Vert.Color = FColor::White;
				}

				// UV (总是有值，来自属性或自动生成)
				const FVector& UV = AssetRHIRT.PointUVs[PtIdx];
				Vert.TextureCoordinate[0] = FVector2f(UV.X, UV.Y);

				// 法线和切线 (总是有值，来自属性或自动计算)
				FVector N = AssetRHIRT.PointNormals[PtIdx].GetSafeNormal();
				Vert.TangentZ = FVector3f(N);
				FVector T = FMath::Abs(N.Z) < 0.999 ? FVector::CrossProduct(FVector::UpVector, N).GetSafeNormal() : FVector::CrossProduct(FVector::RightVector, N).GetSafeNormal();
				Vert.TangentX = FVector3f(T);

				VerticesRT.Add(Vert);
			}

			IndexBufferPrimRT.Indices = AssetRHIRT.IndicesPrim;
			IndexBufferEdgeRT.Indices = AssetRHIRT.IndicesEdge;
			IndexBufferPointRT.Indices = AssetRHIRT.IndicesPoint;
			VertexBuffersRT.InitFromDynamicVertex(RHICmdList, &VertexFactoryRT, VerticesRT);

			VertexBuffersRT.PositionVertexBuffer.InitResource(RHICmdList);
			VertexBuffersRT.StaticMeshVertexBuffer.InitResource(RHICmdList);
			VertexBuffersRT.ColorVertexBuffer.InitResource(RHICmdList);
			VertexFactoryRT.InitResource(RHICmdList);

			if(!IndexBufferPrimRT.Indices.IsEmpty()) IndexBufferPrimRT.InitResource(RHICmdList);
			if(!IndexBufferEdgeRT.Indices.IsEmpty()) IndexBufferEdgeRT.InitResource(RHICmdList);
			if(!IndexBufferPointRT.Indices.IsEmpty()) IndexBufferPointRT.InitResource(RHICmdList);

			HitProxiesForPrimRT.Reset();
			HitProxiesForEdgeRT.Reset();
			HitProxiesForPointRT.Reset();
	#if WITH_EDITOR
			auto& PrimRanges = AssetRHIRT.PrimRanges;
			for (int32 PrimIndex = 0, PrimNum = PrimRanges.Num(); PrimIndex < PrimNum; PrimIndex++)
			{
				auto& PrimRange = PrimRanges[PrimIndex];
				if(!PrimRange.Size()) continue;
				auto HitProxy = new HVexKitMeshPrimProxy(PrimIndex);
				HitProxiesForPrimRT.Add(HitProxy);
			}

			for (int32 EdgeIndex = 0, EdgeNum = IndexBufferEdgeRT.Indices.Num() / 2; EdgeIndex < EdgeNum; EdgeIndex++)
			{
				int32 PointIndex0 = IndexBufferEdgeRT.Indices[EdgeIndex*2];
				int32 PointIndex1 = IndexBufferEdgeRT.Indices[EdgeIndex*2+1];
				auto HitProxy = new HVexKitMeshEdgeProxy(PointIndex0, PointIndex1);
				HitProxiesForEdgeRT.Add(HitProxy);
			}

			for (const uint32& PointIndex : IndexBufferPointRT.Indices)
			{
				auto HitProxy = new HVexKitMeshPointProxy(PointIndex);
				HitProxiesForPointRT.Add(HitProxy);
			}
	#endif

			// Build normal visualization buffers
			NormalVerticesRT.Reset();
			IndexBufferPointNormalRT.Indices.Reset();
			IndexBufferVertexNormalRT.Indices.Reset();
			IndexBufferPrimNormalRT.Indices.Reset();
			uint32 NormalVertexIndex = 0;
			constexpr FColor PointNormalColor(0, 128, 255);    // blue
			constexpr FColor VertexNormalColor(0, 255, 128);   // cyan
			constexpr FColor PrimNormalColor(255, 128, 0);     // orange
			constexpr double NormalLength = 10.0;

			// Point normals
			if(AssetRHIRT.PointNormals.Num() == AssetRHIRT.Points.Num())
			{
				for(int32 PtId = 0, NumPt = AssetRHIRT.Points.Num(); PtId < NumPt; PtId++)
				{
					FVector P0 = AssetRHIRT.Points[PtId];
					FVector N = AssetRHIRT.PointNormals[PtId].GetSafeNormal();
					FVector P1 = P0 + N * NormalLength;

					FDynamicMeshVertex V0, V1;
					V0.Position = FVector3f(P0); V0.Color = PointNormalColor;
					V1.Position = FVector3f(P1); V1.Color = PointNormalColor;
					NormalVerticesRT.Add(V0);
					NormalVerticesRT.Add(V1);
					IndexBufferPointNormalRT.Indices.Add(NormalVertexIndex++);
					IndexBufferPointNormalRT.Indices.Add(NormalVertexIndex++);
				}
			}

			// Vertex normals
			if(AssetRHIRT.VertexNormals.Num() == AssetRHIRT.VertexPositions.Num())
			{
				for(int32 VtxId = 0, NumVtx = AssetRHIRT.VertexPositions.Num(); VtxId < NumVtx; VtxId++)
				{
					FVector P0 = AssetRHIRT.VertexPositions[VtxId];
					FVector N = AssetRHIRT.VertexNormals[VtxId].GetSafeNormal();
					FVector P1 = P0 + N * NormalLength;

					FDynamicMeshVertex V0, V1;
					V0.Position = FVector3f(P0); V0.Color = VertexNormalColor;
					V1.Position = FVector3f(P1); V1.Color = VertexNormalColor;
					NormalVerticesRT.Add(V0);
					NormalVerticesRT.Add(V1);
					IndexBufferVertexNormalRT.Indices.Add(NormalVertexIndex++);
					IndexBufferVertexNormalRT.Indices.Add(NormalVertexIndex++);
				}
			}

			// Prim normals
			if(AssetRHIRT.PrimNormals.Num() == AssetRHIRT.PrimCenters.Num())
			{
				for(int32 PrimId = 0, NumPrim = AssetRHIRT.PrimCenters.Num(); PrimId < NumPrim; PrimId++)
				{
					FVector P0 = AssetRHIRT.PrimCenters[PrimId];
					FVector N = AssetRHIRT.PrimNormals[PrimId].GetSafeNormal();
					FVector P1 = P0 + N * NormalLength;

					FDynamicMeshVertex V0, V1;
					V0.Position = FVector3f(P0); V0.Color = PrimNormalColor;
					V1.Position = FVector3f(P1); V1.Color = PrimNormalColor;
					NormalVerticesRT.Add(V0);
					NormalVerticesRT.Add(V1);
					IndexBufferPrimNormalRT.Indices.Add(NormalVertexIndex++);
					IndexBufferPrimNormalRT.Indices.Add(NormalVertexIndex++);
				}
			}

			// Init normal RHI resources
			if(NormalVerticesRT.Num())
			{
				NormalVertexBuffersRT.InitFromDynamicVertex(RHICmdList, &NormalVertexFactoryRT, NormalVerticesRT);
				NormalVertexBuffersRT.PositionVertexBuffer.InitResource(RHICmdList);
				NormalVertexBuffersRT.StaticMeshVertexBuffer.InitResource(RHICmdList);
				NormalVertexBuffersRT.ColorVertexBuffer.InitResource(RHICmdList);
				NormalVertexFactoryRT.InitResource(RHICmdList);
				if(!IndexBufferPointNormalRT.Indices.IsEmpty()) IndexBufferPointNormalRT.InitResource(RHICmdList);
				if(!IndexBufferVertexNormalRT.Indices.IsEmpty()) IndexBufferVertexNormalRT.InitResource(RHICmdList);
				if(!IndexBufferPrimNormalRT.Indices.IsEmpty()) IndexBufferPrimNormalRT.InitResource(RHICmdList);
			}

			bInitRHI = true;
		});
		bInitResources = true;
	}
}

void FVexKitRenderData::ReleaseResources()
{
	if(bInitResources)
	{
		VertexBuffersRT.PositionVertexBuffer.ReleaseResource();
		VertexBuffersRT.StaticMeshVertexBuffer.ReleaseResource();
		VertexBuffersRT.ColorVertexBuffer.ReleaseResource();
		if(!IndexBufferPrimRT.Indices.IsEmpty()) IndexBufferPrimRT.ReleaseResource();
		if(!IndexBufferEdgeRT.Indices.IsEmpty()) IndexBufferEdgeRT.ReleaseResource();
		if(!IndexBufferPointRT.Indices.IsEmpty()) IndexBufferPointRT.ReleaseResource();
		VertexFactoryRT.ReleaseResource();

		// Release normal buffers
		if(NormalVerticesRT.Num())
		{
			NormalVertexBuffersRT.PositionVertexBuffer.ReleaseResource();
			NormalVertexBuffersRT.StaticMeshVertexBuffer.ReleaseResource();
			NormalVertexBuffersRT.ColorVertexBuffer.ReleaseResource();
			NormalVertexFactoryRT.ReleaseResource();
			if(!IndexBufferPointNormalRT.Indices.IsEmpty()) IndexBufferPointNormalRT.ReleaseResource();
			if(!IndexBufferVertexNormalRT.Indices.IsEmpty()) IndexBufferVertexNormalRT.ReleaseResource();
			if(!IndexBufferPrimNormalRT.Indices.IsEmpty()) IndexBufferPrimNormalRT.ReleaseResource();
		}

		// Release volume textures and material instances
		for(UVolumeTexture* VolTex : VolumeTexturesRT)
		{
			if(VolTex) VolTex->ConditionalBeginDestroy();
		}
		VolumeTexturesRT.Reset();
		for(UMaterialInstanceDynamic* MatInst : VolumeMaterialInstancesRT)
		{
			if(MatInst) MatInst->ConditionalBeginDestroy();
		}
		VolumeMaterialInstancesRT.Reset();

		ReleaseFence.BeginFence();
		bInitResources = false;
		bInitRHI = false;
	}
}

UVexKitAsset::UVexKitAsset()
	: AssetImportData(nullptr), EdGraph(nullptr)
{
	RenderData = MakeUnique<FVexKitRenderData>();
	DebugState = MakeShared<FVexDebugState>();
}

bool UVexKitAsset::IsUpstreamContainNode(const FGuid& InRootNodeGuid, const FGuid& InContainNodeGuid)
{
	TQueue<FGuid> UpstreamQueue;
	TSet<FGuid> UpstreamSet;
	UpstreamQueue.Enqueue(InRootNodeGuid);
	while(!UpstreamQueue.IsEmpty())
	{
		FGuid CurrentNodeGuid;
		UpstreamQueue.Dequeue(CurrentNodeGuid);

		if(CurrentNodeGuid == InContainNodeGuid) { return true; };

		if(IsDataNodeExist(CurrentNodeGuid))
		{
			const FVexKitDataNode& CurrentDataNode = GetDataNode(CurrentNodeGuid);
			for (const FVexKitDataNodePin& InputPin : CurrentDataNode.InputPins)
			{
				for (const FVexKitDataNodeLink& LinkedTo : InputPin.LinkedTo)
				{
					const FGuid& UpstreamGuid = LinkedTo.Guid;
					if(UpstreamSet.Contains(UpstreamGuid)) { continue; }
					UpstreamSet.Add(UpstreamGuid);
					UpstreamQueue.Enqueue(UpstreamGuid);
				}
			}
		}
	}
	return false;
}

bool UVexKitAsset::Cook(const FGuid& InNodeGuid)
{
	if(!IsDataNodeExist(InNodeGuid)) return false;
	FVexKitDataNode& DataNode = GetDataNode(InNodeGuid);
	DataNode.GeoInput.Inputs.SetNum(DataNode.InputPins.Num());
	DataNode.GeoInput.Outputs.SetNum(DataNode.OutputPins.Num());
	TAtomic<bool> bUpstreamSuccess(true);
	ParallelFor(DataNode.InputPins.Num(), [&,this](int32 InputIndex)
	{
		FVexKitDataNodePin& InputPin = DataNode.InputPins[InputIndex];
		if(InputPin.LinkedTo.IsEmpty())
		{
DataNode.GeoInput.Inputs[InputIndex] = FVexKit_Geo(); return;
		};

		const FVexKitDataNodeLink& LinkedTo = InputPin.LinkedTo[0];
		if(!Cook(LinkedTo.Guid)) { bUpstreamSuccess = false; return; }
		FVexKitDataNode& UpstreamDataNode = GetDataNode(LinkedTo.Guid);
		DataNode.GeoInput.Inputs[InputIndex] = UpstreamDataNode.GeoInput.Outputs[LinkedTo.Index];

	}, EParallelForFlags::ForceSingleThread);
	if(!bUpstreamSuccess) return false;
	if(!DataNode.Cook()) return false;
	return true;
}

bool UVexKitAsset::RefreshRHI()
{
	ReleaseResources();
	InitResources();
	return true;
}

bool UVexKitAsset::IsDataNodeExist(const FGuid& InGuid) const
{
	return DataNodeMap.Contains(InGuid);
}

void UVexKitAsset::BeginDestroy()
{
	Super::BeginDestroy();
	ReleaseResources();
}

bool UVexKitAsset::IsReadyForFinishDestroy()
{
	ReleaseResources();
	return RenderData.IsValid() ? RenderData->ReleaseFence.IsFenceComplete() : true;
}

void UVexKitAsset::InitResources()
{
	if(RenderData.IsValid())
	{
		RenderData->InitResources(this);
	}
}

void UVexKitAsset::ReleaseResources()
{
	if(RenderData.IsValid())
	{
		RenderData->ReleaseResources();
	}
}

bool UVexKitAsset::IsRenderReady(bool bRT)
{
	if(!RenderData.IsValid()) return false;
	if(!RenderData->bInitResources) return false;
	if(bRT)
	{
		if(!RenderData->bInitRHI) return false;
	}
	return true;
}

UE_DISABLE_OPTIMIZATION

void UVexKitAsset::GetAssetRHI(FVexKitAssetRHI& OutRHI)
{
	auto* DataNodePtr = GetDisplayNodePtr();
	if(!DataNodePtr) return;
	auto& Geos = DataNodePtr->GeoInput.Outputs;
	if(!Geos.Num()) return;

	FVexKit_Geo& Geo = Geos[0];
	{
		auto& [PointIndexToOffset, PointOffsetToIndex] = Geo.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [PrimIndexToOffset, PrimOffsetToIndex] = Geo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [VertexIndexToOffset, VertexOffsetToIndex] = Geo.Indices.Get(EVexKit_AttribOwner::VERTEX);
		auto& VertexToPoint = Geo.Topology.VertexToPoint;
		auto& PrimToVertex = Geo.Topology.PrimitiveToVertex;
		auto& VertexToHedgeNext = Geo.Topology.VertexToHedgeNext;

		const int64 NumPoint = PointIndexToOffset.Num();
		const int64 NumPrim = PrimIndexToOffset.Num();
		const int64 NumVertex = VertexIndexToOffset.Num();

		OutRHI.Points.Reserve(NumPoint);
		OutRHI.IndicesPoint.Reserve(NumPoint);
		for(int64 PointIndex = 0; PointIndex < NumPoint; PointIndex++)
		{
			const int64 PointOffset = PointIndexToOffset[PointIndex];
			FVector P = FVector::ZeroVector;
			if(Geo.P.IsValidIndex(PointOffset))
			{
				P = Geo.P[PointOffset];
			}
			OutRHI.Points.Add(P);
			OutRHI.IndicesPoint.Add(PointIndex);
			OutRHI.BoundingBox += P;
		}
		// 如果没有点或 BBox 太小，设置一个合理的默认值（1m 立方体）
		if(NumPoint == 0 || !OutRHI.BoundingBox.IsValid)
		{
			OutRHI.BoundingBox = FBox(FVector(-50), FVector(50));
		}
		else if(OutRHI.BoundingBox.GetSize().Size() < 1.0) // 小于 1cm
		{
			FVector Center = OutRHI.BoundingBox.GetCenter();
			OutRHI.BoundingBox = FBox(Center - FVector(50), Center + FVector(50));
		}

		TSet<FVexKit_Edge> EdgeSet;
		TArray<int64> VertexIndexToPointIndices; VertexIndexToPointIndices.Reserve(NumVertex);
		OutRHI.VertexPositions.Reserve(NumVertex);
		OutRHI.VertexToPointIndex.Reserve(NumVertex);
		for(int64 VertexIndex = 0; VertexIndex < NumVertex; VertexIndex++)
		{
			const int64 VertexOffset = VertexIndexToOffset[VertexIndex];
			const int64& PointOffset = VertexToPoint[VertexOffset];
			const int64& PointIndex = PointOffsetToIndex[PointOffset];
			VertexIndexToPointIndices.Add(PointIndex);
			OutRHI.VertexPositions.Add(OutRHI.Points[PointIndex]);
			OutRHI.VertexToPointIndex.Add(static_cast<int32>(PointIndex));
		}

		// 用于累加从prim计算出的法线
		TArray<FVector> ComputedPointNormals;
		ComputedPointNormals.SetNumZeroed(NumPoint);

		for(int64 PrimIndex = 0; PrimIndex < NumPrim; PrimIndex++)
		{
			TArray<int64> PrimVertexIndices = {};
			const int64& PrimOffset = PrimIndexToOffset[PrimIndex];
			EVexKit_PrimitiveType PrimType = EVexKit_PrimitiveType::NONE;
			if(Geo.PrimType.IsValidIndex(PrimOffset))
			{
				PrimType = static_cast<EVexKit_PrimitiveType>(Geo.PrimType[PrimOffset]);
			}
			if(PrimType == EVexKit_PrimitiveType::POLYGON || PrimType == EVexKit_PrimitiveType::POLYLINE)
			{
				const int64& PrimHeadToVertexOffset = PrimToVertex[PrimOffset];
				int64 PrimCurrentVertexOffset = PrimHeadToVertexOffset;
				if(PrimCurrentVertexOffset != -1)
				{
					do
					{
						const int64 VertexIndexCurrent = VertexOffsetToIndex[PrimCurrentVertexOffset];
						PrimVertexIndices.Add(VertexIndexCurrent);

						PrimCurrentVertexOffset = VertexToHedgeNext[PrimCurrentVertexOffset];
					}while(PrimCurrentVertexOffset != PrimHeadToVertexOffset);
				}

				TArray<int64> PrimPolygonIndices;
				for (const int64& PrimVertexIndex : PrimVertexIndices)
				{
					PrimPolygonIndices.Add(VertexIndexToPointIndices[PrimVertexIndex]);
				}

				// prim center.
				{
					FVector PrimCenter = VexKit_Utils::VexKit_Math::GetCenterPoint(OutRHI.Points, PrimPolygonIndices);
					OutRHI.PrimCenters.Add(PrimCenter);
				}

				if(PrimType == EVexKit_PrimitiveType::POLYGON)
				{

					TArray<int64> PrimTriangleIndices;
					FVector PrimNormal;
					VexKit_Utils::VexKit_Geometry::Triangulate(OutRHI.Points, PrimPolygonIndices, PrimNormal, PrimTriangleIndices);
					int32 PrimRangeStart = OutRHI.IndicesPrim.Num();
					OutRHI.IndicesPrim.Append(PrimTriangleIndices);
					int32 PrimRangeEnd = OutRHI.IndicesPrim.Num();

					OutRHI.PrimRanges.Add(FIntVector(PrimRangeStart,PrimRangeEnd, 0));

					// 累加prim法线到每个点
					for (const int64& PtIdx : PrimPolygonIndices)
					{
						ComputedPointNormals[PtIdx] += PrimNormal;
					}
				}
				bool bClose = PrimType == EVexKit_PrimitiveType::POLYGON;
				for(int32 I = 0, N = PrimVertexIndices.Num(); I < N; I++)
				{
					int32 BeginI = I;
					int32 EndI = (I+1)%N;
					if((EndI < BeginI) && !bClose) continue;
					const int64 PrimVertexIndex0 = PrimVertexIndices[BeginI];
					const int64 PrimVertexIndex1 = PrimVertexIndices[EndI];
					const int64 PrimPointIndex0 = VertexIndexToPointIndices[PrimVertexIndex0];
					const int64 PrimPointIndex1 = VertexIndexToPointIndices[PrimVertexIndex1];
					FVexKit_Edge Edge(PrimPointIndex0, PrimPointIndex1);
					if(EdgeSet.Contains(Edge)) continue;
					if(PrimPointIndex0 == PrimPointIndex1) continue;
					EdgeSet.Add(Edge);
					OutRHI.IndicesEdge.Add(PrimPointIndex0);
					OutRHI.IndicesEdge.Add(PrimPointIndex1);
				}
			}
			else if(PrimType == EVexKit_PrimitiveType::BEZIER)
			{
				// 获取控制点
				const int64& PrimHeadToVertexOffset = PrimToVertex[PrimOffset];
				int64 PrimCurrentVertexOffset = PrimHeadToVertexOffset;
				TArray<FVector> ControlPoints;
				if(PrimCurrentVertexOffset != -1)
				{
					do
					{
						const int64 VertexIndexCurrent = VertexOffsetToIndex[PrimCurrentVertexOffset];
						PrimVertexIndices.Add(VertexIndexCurrent);
						const int64 PointIndex = VertexIndexToPointIndices[VertexIndexCurrent];
						ControlPoints.Add(OutRHI.Points[PointIndex]);
						PrimCurrentVertexOffset = VertexToHedgeNext[PrimCurrentVertexOffset];
					}while(PrimCurrentVertexOffset != PrimHeadToVertexOffset);
				}

				// 获取order属性
				int64 Order = 1;
				if(FVexKit_Attribute* OrderAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::PRIMITIVE).Data.Find(TEXT("order")))
				{
					if(OrderAttrib->IsValidIndex(PrimOffset))
					{
					Order = (*OrderAttrib)[PrimOffset];
					}
				}
				Order = FMath::Clamp<int64>(Order, 1, FMath::Max<int64>(1, ControlPoints.Num() - 1));

				// 将Bezier曲线转换为折线并添加边
				if(ControlPoints.Num() >= 2)
				{
					VexKit_Utils::FVexKit_Bezier Bezier(ControlPoints, Order);
					TArray<FVector> PolylinePoints = Bezier.ToPolyline(20);

					// 添加采样点到Points数组并生成边
					int32 BasePointIndex = OutRHI.Points.Num();
					for(const FVector& P : PolylinePoints)
					{
						OutRHI.Points.Add(P);
						OutRHI.IndicesPoint.Add(OutRHI.Points.Num() - 1);
						OutRHI.BoundingBox += P;
					}

					// 生成边
					for(int32 I = 0; I < PolylinePoints.Num() - 1; I++)
					{
						OutRHI.IndicesEdge.Add(BasePointIndex + I);
						OutRHI.IndicesEdge.Add(BasePointIndex + I + 1);
					}

					// prim center
					FVector PrimCenter = FVector::ZeroVector;
					for(const FVector& P : ControlPoints) PrimCenter += P;
					PrimCenter /= ControlPoints.Num();
					OutRHI.PrimCenters.Add(PrimCenter);
				}
			}
			else if(PrimType == EVexKit_PrimitiveType::VOLUME)
			{
				if(!Geo.PrimBody.IsValidIndex(PrimOffset))
				{
					continue;
				}
				const FVexKit_PrimitiveHandle& Handle = Geo.PrimBody[PrimOffset];
				if(!Handle.Prim.IsValid() || Handle.Prim.GetScriptStruct() != FVexKit_PrimVolume::StaticStruct())
				{
					continue;
				}
				const FVexKit_PrimVolume& Volume = Handle.Prim.Get<FVexKit_PrimVolume>();
				const FUintVector& Res = Volume.GetResolution();
				const double VoxelSize = const_cast<FVexKit_PrimVolume&>(Volume).GetVoxelSize();

				FVector VolumeMin = FVector::ZeroVector;
				FVector VolumeMax(Res.X * VoxelSize, Res.Y * VoxelSize, Res.Z * VoxelSize);
				int32 B = OutRHI.Points.Num();

				// 8个顶点: 用位运算生成 (X,Y,Z) 组合
				for(int32 I = 0; I < 8; I++)
				{
					OutRHI.Points.Add(FVector(
						(I & 1) ? VolumeMax.X : VolumeMin.X,
						(I & 2) ? VolumeMax.Y : VolumeMin.Y,
						(I & 4) ? VolumeMax.Z : VolumeMin.Z));
					OutRHI.IndicesPoint.Add(B + I);
					OutRHI.BoundingBox += OutRHI.Points[B + I];
				}

				// 12条边和12个三角形的索引表
				static constexpr uint8 BoxEdges[24] = {0,1,1,3,3,2,2,0, 4,5,5,7,7,6,6,4, 0,4,1,5,3,7,2,6};
				static constexpr uint8 BoxTris[36] = {0,3,1,0,2,3, 4,5,7,4,7,6, 0,1,5,0,5,4, 3,2,6,3,6,7, 0,4,6,0,6,2, 1,3,7,1,7,5};
				for(int32 I = 0; I < 24; I += 2) { OutRHI.IndicesEdge.Add(B + BoxEdges[I]); OutRHI.IndicesEdge.Add(B + BoxEdges[I+1]); }
				int32 PrimRangeStart = OutRHI.IndicesPrim.Num();
				for(int32 I = 0; I < 36; I++) OutRHI.IndicesPrim.Add(B + BoxTris[I]);
				OutRHI.PrimRanges.Add(FIntVector(PrimRangeStart, OutRHI.IndicesPrim.Num(), 0));

				OutRHI.PrimCenters.Add((VolumeMin + VolumeMax) * 0.5);
				OutRHI.PrimIndexToVolumeIndex.Add(PrimIndex, OutRHI.Volumes.Num());

				FVexKitVolumeData VolumeData;
				VolumeData.Resolution = Res; VolumeData.VoxelSize = VoxelSize; VolumeData.Origin = VolumeMin;
				TArray<double> DensityDouble;
				const_cast<FVexKit_PrimVolume&>(Volume).GetDensity_Batch(DensityDouble);
				VolumeData.DensityData.Reserve(DensityDouble.Num());
				for(double D : DensityDouble) VolumeData.DensityData.Add(static_cast<float>(D));
				OutRHI.Volumes.Add(MoveTemp(VolumeData));
			}
		}

		// 归一化计算出的点法线
		for (FVector& N : ComputedPointNormals)
		{
			N = N.GetSafeNormal();
		}

		// N
		FVexKit_Attribute* VertexNAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::VERTEX).Data.Find(TEXT("N"));
		FVexKit_Attribute* PointNAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::POINT).Data.Find(TEXT("N"));
		FVexKit_Attribute* PrimNAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::PRIMITIVE).Data.Find(TEXT("N"));

		// 点法线：优先使用属性，否则使用从prim计算的法线
		OutRHI.PointNormals.Reserve(NumPoint);
		for(int64 PointIndex = 0; PointIndex < NumPoint; PointIndex++)
		{
			if(PointNAttrib)
			{
				const int64 PointOffset = PointIndexToOffset[PointIndex];
				if(PointNAttrib->IsValidIndex(PointOffset))
				{
					OutRHI.PointNormals.Add((*PointNAttrib)[PointOffset]);
				}
				else
				{
					OutRHI.PointNormals.Add(ComputedPointNormals[PointIndex]);
				}
			}
			else
			{
				OutRHI.PointNormals.Add(ComputedPointNormals[PointIndex]);
			}
		}
		// 为Bezier/Volume新增的点填充默认法线
		while(OutRHI.PointNormals.Num() < OutRHI.Points.Num())
		{
			OutRHI.PointNormals.Add(FVector::UpVector);
		}

		// Cd (顶点色)
		FVexKit_Attribute* PointCdAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::POINT).Data.Find(TEXT("Cd"));
		if(PointCdAttrib)
		{
			OutRHI.PointColors.Reserve(NumPoint);
			for(int64 PointIndex = 0; PointIndex < NumPoint; PointIndex++)
			{
				const int64 PointOffset = PointIndexToOffset[PointIndex];
				if(PointCdAttrib->IsValidIndex(PointOffset))
				{
					OutRHI.PointColors.Add((*PointCdAttrib)[PointOffset]);
				}
				else
				{
					OutRHI.PointColors.Add(FVector::ZeroVector);
				}
			}
		}

		// uv：优先使用属性，否则默认为0
		FVexKit_Attribute* PointUVAttrib = Geo.Attributes.Get(EVexKit_AttribOwner::POINT).Data.Find(TEXT("uv"));
		const int32 TotalPoints = OutRHI.Points.Num();
		OutRHI.PointUVs.Reserve(TotalPoints);
		if(PointUVAttrib)
		{
			for(int64 PointIndex = 0; PointIndex < NumPoint; PointIndex++)
			{
				const int64 PointOffset = PointIndexToOffset[PointIndex];
				if(PointUVAttrib->IsValidIndex(PointOffset))
				{
					OutRHI.PointUVs.Add((*PointUVAttrib)[PointOffset]);
				}
				else
				{
					OutRHI.PointUVs.Add(FVector::ZeroVector);
				}
			}
		}
		// 默认UV：全部为0
		{
			int64 StartIndex = PointUVAttrib ? NumPoint : 0;
			for(int64 PointIndex = StartIndex; PointIndex < TotalPoints; PointIndex++)
			{
				OutRHI.PointUVs.Add(FVector::ZeroVector);
			}
		}

		if(VertexNAttrib)
		{
			OutRHI.VertexNormals.Reserve(NumVertex);
			for(int64 VertexIndex = 0; VertexIndex < NumVertex; VertexIndex++)
			{
				const int64 VertexOffset = VertexIndexToOffset[VertexIndex];
				if(VertexNAttrib->IsValidIndex(VertexOffset))
				{
					const FVector& N = (*VertexNAttrib)[VertexOffset];
					OutRHI.VertexNormals.Add(N);
				}
				else
				{
					OutRHI.VertexNormals.Add(FVector::UpVector);
				}
			}
		}
		if(PrimNAttrib)
		{
			OutRHI.PrimNormals.Reserve(NumPrim);
			for(int64 PrimIndex = 0; PrimIndex < NumPrim; PrimIndex++)
			{
				const int64 PrimOffset = PrimIndexToOffset[PrimIndex];
				if(PrimNAttrib->IsValidIndex(PrimOffset))
				{
					const FVector& N = (*PrimNAttrib)[PrimOffset];
					OutRHI.PrimNormals.Add(N);
				}
				else
				{
					OutRHI.PrimNormals.Add(FVector::UpVector);
				}
			}
		}
	}
}

FVexKitDataNode& UVexKitAsset::GetDataNode(const FGuid& InGuid)
{
	FInstancedStruct* Struct = DataNodeMap.Find(InGuid);
	check(Struct != nullptr);
	FVexKitDataNode& Node = Struct->GetMutable<FVexKitDataNode>();
	// 确保 OwnerAsset 已设置（处理加载后的情况）
	if (!Node.OwnerAsset.IsValid())
	{
		Node.OwnerAsset = this;
	}
	return Node;
}

FVexKitDataNode& UVexKitAsset::AddDataNode(const FGuid& InGuid, FVexKitDataNode& InTemplate)
{
	FInstancedStruct Struct;
	Struct.InitializeAs(FVexKitDataNode::StaticStruct(), reinterpret_cast<uint8*>(&InTemplate));
	DataNodeMap.Add(InGuid, Struct);
	FVexKitDataNode& Node = GetDataNode(InGuid);
	Node.OwnerAsset = this;  // 设置所属 Asset
	return Node;
}

FVexKitDataNode* UVexKitAsset::GetDisplayNodePtr()
{
	for (auto& [Guid, Struct] : DataNodeMap)
	{
		FVexKitDataNode* DataNodePtr = Struct.GetMutablePtr<FVexKitDataNode>();
		if(DataNodePtr->bDisplay)
		{
			return DataNodePtr;
		};
	}
	return nullptr;
}

UE_ENABLE_OPTIMIZATION
