#include "VexKitMeshComponent.h"

#include "DynamicMeshBuilder.h"
#include "MaterialDomain.h"
#include "PrimitiveUniformShaderParametersBuilder.h"
#include "Materials/MaterialRenderProxy.h"
#include "Engine/Font.h"
#include "Engine/Engine.h"

UE_DISABLE_OPTIMIZATION

class FVexKitMeshSceneProxy : public FPrimitiveSceneProxy
{
public:
	SIZE_T GetTypeHash() const override
	{
		static size_t UniquePointer;
		return reinterpret_cast<size_t>(&UniquePointer);
	}

	FVexKitMeshSceneProxy(const UVexKitMeshComponent* Component)
		: FPrimitiveSceneProxy(Component)
		, MaterialRelevance(Component->GetMaterialRelevance(GetScene().GetFeatureLevel()))
	{
		VexKitMeshComponent = Component;
		bVerifyUsedMaterials = false;
		// TODO: fix data racing here.
		bSupportsParallelGDME = false;

		// Grab material
		Material = Component->GetMaterial(0);
		if(Material == NULL)
		{
			Material = UMaterial::GetDefaultMaterial(MD_Surface);
		}
		
		bDrawVolume = Component->DrawSettings.bDrawVolume;
		
		// 在游戏线程缓存字体纹理资源
		CachedFont = GEngine->GetSmallFont();
		if (CachedFont && CachedFont->Textures.Num() > 0)
		{
			CachedFontTexture = CachedFont->Textures[0];
			if (CachedFontTexture)
			{
				CachedFontTextureResource = CachedFontTexture->GetResource();
			}
		}
	}

	// 使用Font纹理绘制数字字符串
	void DrawNumberSprite(FPrimitiveDrawInterface* PDI, const FSceneView* View, const FVector& WorldPos, const FString& NumStr, const FColor& Color, float CharSize) const
	{
		if (!CachedFont || !CachedFontTextureResource) return;
		
		const float PointScale = static_cast<float>(View->WorldToScreen(WorldPos).W * (4.0f / View->UnscaledViewRect.Width() / View->ViewMatrices.GetProjectionMatrix().M[0][0]));
		const float ScaledSize = CharSize * PointScale;
		
		// 计算相机右向量用于水平排列字符
		FVector CamRight = View->ViewMatrices.GetViewMatrix().GetColumn(0);
		
		float OffsetX = 0.f;
		for (int32 i = 0; i < NumStr.Len(); ++i)
		{
			TCHAR Ch = NumStr[i];
			int32 CharIdx = CachedFont->RemapChar(Ch);
			if (!CachedFont->Characters.IsValidIndex(CharIdx)) continue;
			
			const FFontCharacter& CharInfo = CachedFont->Characters[CharIdx];
			
			// 字符位置偏移
			FVector CharPos = WorldPos + CamRight * OffsetX * PointScale;
			
			// UV坐标 (DrawSprite的U/V参数是像素坐标，UL/VL是像素大小)
			PDI->DrawSprite(CharPos,
				ScaledSize * 0.6f,  // 宽度
				ScaledSize,         // 高度
				CachedFontTextureResource,
				FLinearColor(Color),
				SDPG_Foreground,
				CharInfo.StartU, CharInfo.USize,
				CharInfo.StartV, CharInfo.VSize,
				SE_BLEND_Masked);
			
			OffsetX += CharInfo.USize * 0.8f;  // 字符间距
		}
	}

#if WITH_EDITOR
	virtual HHitProxy* CreateHitProxies(UPrimitiveComponent* Component, TArray<TRefCountPtr<HHitProxy>>& OutHitProxies) override
	{
		HHitProxy* DefaultHitProxy = FPrimitiveSceneProxy::CreateHitProxies(Component, OutHitProxies);

		if(UVexKitMeshComponent* MyComponent = Cast<UVexKitMeshComponent>(Component))
		{
			auto& Asset = MyComponent->GetAsset();
			if(IsValid(Asset) && Asset->IsRenderReady(true))
			{
				auto RenderData = Asset->RenderData.Get();
				OutHitProxies.Append(RenderData->HitProxiesForPrimRT);
				OutHitProxies.Append(RenderData->HitProxiesForEdgeRT);
				OutHitProxies.Append(RenderData->HitProxiesForPointRT);
			}
		}
		return DefaultHitProxy;
	}
#endif

	virtual ~FVexKitMeshSceneProxy()
	{
	}

	virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views, const FSceneViewFamily& ViewFamily, uint32 VisibilityMap, FMeshElementCollector& Collector) const override
	{
		auto Asset = VexKitMeshComponent->GetAsset();
		if(!IsValid(Asset)) return;
		if(!Asset->IsRenderReady(true)) return;
		
		auto RenderData = Asset->RenderData.Get();
		auto& DrawSettings = VexKitMeshComponent->DrawSettings;
		const bool bDisableBackfaceCulling = DrawSettings.bDisableBackfaceCulling;
		
		FVexKitPolyEditContext* PolyEditContext = &(Asset->PolyEditContextRenderThread);
		

		const FLinearColor SelectColor = FLinearColor::Green;
		const FLinearColor HoverColor = FLinearColor::Yellow;
		const FLinearColor NormalColor = FLinearColor::White;
		
		auto SelectMaterialProxy = new FColoredMaterialRenderProxy(
			GEngine->DebugEditorMaterial->GetRenderProxy(),
			SelectColor
			);
		
		auto HoverMaterialProxy = new FColoredMaterialRenderProxy(
			GEngine->DebugEditorMaterial->GetRenderProxy(),
			HoverColor
			);

		Collector.RegisterOneFrameMaterialProxy(SelectMaterialProxy);
		Collector.RegisterOneFrameMaterialProxy(HoverMaterialProxy);

		FMaterialRenderProxy* NormalMaterialProxy = Material->GetRenderProxy();

		FDynamicPrimitiveUniformBuffer& DynamicPrimitiveUniformBuffer = Collector.AllocateOneFrameResource<FDynamicPrimitiveUniformBuffer>();
		FPrimitiveUniformShaderParametersBuilder Builder;
		BuildUniformShaderParameters(Builder);
		DynamicPrimitiveUniformBuffer.Set(Collector.GetRHICommandList(), Builder);

		for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ViewIndex++)
		{
			if (VisibilityMap & (1 << ViewIndex))
			{
				const FSceneView* View = Views[ViewIndex];
				auto PDI = Collector.GetPDI(ViewIndex);
				
				// draw mesh.
				if(DrawSettings.bDrawPrim && DrawSettings.bDrawPrimHitProxy)
				{
					auto& PrimRanges = RenderData->AssetRHIRT.PrimRanges;
					auto& PrimToVolume = RenderData->AssetRHIRT.PrimIndexToVolumeIndex;
					for (int32 PrimIndex = 0, PrimNum = PrimRanges.Num(); PrimIndex < PrimNum; PrimIndex++)
					{
						auto& PrimRange = PrimRanges[PrimIndex];
						if(!PrimRange.Size()) continue;
						int32 NumPrimitives = (PrimRange[1] - PrimRange[0]) / 3; 
						if(NumPrimitives <= 0) continue;
						
						FMeshBatch& Mesh = Collector.AllocateMesh();
						FMeshBatchElement& BatchElement = Mesh.Elements[0];
						BatchElement.IndexBuffer = &RenderData->IndexBufferPrimRT;
						Mesh.bWireframe = false;
						Mesh.VertexFactory = &RenderData->VertexFactoryRT;
						
						// 检查是否是Volume prim
						if(const int32* VolIdxPtr = PrimToVolume.Find(PrimIndex))
						{
							// Volume prim使用预创建的材质实例
							if(bDrawVolume && RenderData->VolumeMaterialInstancesRT.IsValidIndex(*VolIdxPtr) && RenderData->VolumeMaterialInstancesRT[*VolIdxPtr])
							{
								Mesh.MaterialRenderProxy = RenderData->VolumeMaterialInstancesRT[*VolIdxPtr]->GetRenderProxy();
							}
							else
							{
								Mesh.MaterialRenderProxy = NormalMaterialProxy;
							}
						}
						else
						{
							Mesh.MaterialRenderProxy = NormalMaterialProxy;
							if(PolyEditContext)
							{
								if(PolyEditContext->Hover.Prims.Contains(PrimIndex))
								{
									Mesh.MaterialRenderProxy = HoverMaterialProxy;
								}
								else if(PolyEditContext->Select.Prims.Contains(PrimIndex))
								{
									Mesh.MaterialRenderProxy = SelectMaterialProxy;
								}
							}
						}
				
						BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
						BatchElement.FirstIndex = PrimRange[0];
						BatchElement.NumPrimitives = NumPrimitives;
						BatchElement.MinVertexIndex = 0;
						BatchElement.MaxVertexIndex = RenderData->VertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
						Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
						Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
						Mesh.Type = PT_TriangleList;
						Mesh.DepthPriorityGroup = SDPG_World;
						Mesh.bCanApplyViewModeOverrides = false;
#if WITH_EDITOR
						Mesh.BatchHitProxyId = RenderData->HitProxiesForPrimRT[PrimIndex]->Id;
#endif
						Collector.AddMesh(ViewIndex, Mesh);
						
					}
				}
				else if(RenderData->IndexBufferPrimRT.Indices.Num() && DrawSettings.bDrawPrim)
				{
					FMeshBatch& Mesh = Collector.AllocateMesh();
					FMeshBatchElement& BatchElement = Mesh.Elements[0];
					BatchElement.IndexBuffer = &RenderData->IndexBufferPrimRT;
					Mesh.bWireframe = false;
					Mesh.VertexFactory = &RenderData->VertexFactoryRT;
					Mesh.MaterialRenderProxy = NormalMaterialProxy;
				
					BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
					BatchElement.FirstIndex = 0;
					BatchElement.NumPrimitives = RenderData->IndexBufferPrimRT.Indices.Num() / 3;
					BatchElement.MinVertexIndex = 0;
					BatchElement.MaxVertexIndex = RenderData->VertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
					Mesh.Type = PT_TriangleList;
					Mesh.DepthPriorityGroup = SDPG_World;
					Mesh.bCanApplyViewModeOverrides = false;
					Collector.AddMesh(ViewIndex, Mesh);
				}

				// draw edge.
				if(DrawSettings.bDrawEdge && DrawSettings.bDrawEdgeHitProxy)
				{
					auto& Transform = GetLocalToWorld();
					for (int32 EdgeIndex = 0, EdgeNum = RenderData->IndexBufferEdgeRT.Indices.Num() / 2; EdgeIndex < EdgeNum; EdgeIndex++)
					{
#if WITH_EDITOR
						PDI->SetHitProxy(RenderData->HitProxiesForEdgeRT[EdgeIndex]);
#endif
						auto PointIndex0 = RenderData->IndexBufferEdgeRT.Indices[EdgeIndex*2];
						auto PointIndex1 = RenderData->IndexBufferEdgeRT.Indices[EdgeIndex*2+1];
						auto& Vertex0 = RenderData->VerticesRT[PointIndex0];
						auto& Vertex1 = RenderData->VerticesRT[PointIndex1];
						FVector PointWorld0 = Transform.TransformPosition(FVector(Vertex0.Position));
						FVector PointWorld1 = Transform.TransformPosition(FVector(Vertex1.Position));

						FLinearColor Color = FLinearColor::White;
						if(PolyEditContext)
						{
							FVexKit_Edge Edge(PointIndex0, PointIndex1);
							if(PolyEditContext->Hover.Edges.Contains(Edge))
							{
								Color = HoverColor;
							}
							else if(PolyEditContext->Select.Edges.Contains(Edge))
							{
								Color = SelectColor;
							}
						}
						
						PDI->DrawLine(PointWorld0, PointWorld1, Color, SDPG_World, DrawSettings.EdgeSize, 0, true);
#if WITH_EDITOR					
						PDI->SetHitProxy(nullptr);
#endif
					}
				}
				else if(RenderData->IndexBufferEdgeRT.Indices.Num() && DrawSettings.bDrawEdge)
				{
					FMeshBatch& Mesh = Collector.AllocateMesh();
					FMeshBatchElement& BatchElement = Mesh.Elements[0];
					BatchElement.IndexBuffer = &RenderData->IndexBufferEdgeRT;
					Mesh.bWireframe = false;
					Mesh.VertexFactory = &RenderData->VertexFactoryRT;
					Mesh.MaterialRenderProxy = NormalMaterialProxy;
					
					BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
					BatchElement.FirstIndex = 0;
					BatchElement.NumPrimitives = RenderData->IndexBufferEdgeRT.Indices.Num() / 2;
					BatchElement.MinVertexIndex = 0;
					BatchElement.MaxVertexIndex = RenderData->VertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
					Mesh.Type = PT_LineList;
					Mesh.DepthPriorityGroup = SDPG_World;
					Mesh.bCanApplyViewModeOverrides = false;
					Collector.AddMesh(ViewIndex, Mesh);
				}

				// draw point.
				if(DrawSettings.bDrawPoint && DrawSettings.bDrawPointHitProxy)
				{
					auto TextureResource = GEngine->DefaultBSPVertexTexture->GetResource();
					auto& Transform = GetLocalToWorld();
					for (const uint32& PointIndex : RenderData->IndexBufferPointRT.Indices)
					{
#if WITH_EDITOR
						PDI->SetHitProxy(RenderData->HitProxiesForPointRT[PointIndex]);
#endif
						auto& Vertex = RenderData->VerticesRT[PointIndex];
						FVector PointWorld = Transform.TransformPosition(FVector(Vertex.Position));
						const float PointScale =
								static_cast<float>(View->WorldToScreen(PointWorld).W * (4.0f / View->UnscaledViewRect.Width() / View->ViewMatrices.GetProjectionMatrix().M[0][0]));
						
						float PointSize = DrawSettings.PointSize * PointScale;

						FLinearColor Color = FLinearColor::White;
						if(PolyEditContext)
						{
							if(PolyEditContext->Hover.Points.Contains(PointIndex))
							{
								Color = HoverColor;
							}
							else if(PolyEditContext->Select.Points.Contains(PointIndex))
							{
								Color = SelectColor;
							}
						}
						
						PDI->DrawSprite(PointWorld,
							PointSize,
							PointSize,
							TextureResource,
							Color,
							SDPG_World,
							0, TextureResource->GetSizeX(),
							0, TextureResource->GetSizeY(),
						SE_BLEND_Masked);
#if WITH_EDITOR					
						PDI->SetHitProxy(nullptr);
#endif
					}
				}
				else if(RenderData->IndexBufferPointRT.Indices.Num() && DrawSettings.bDrawPoint)
				{
					if(DrawSettings.PointSize == 1)
					{
						FMeshBatch& Mesh = Collector.AllocateMesh();
						FMeshBatchElement& BatchElement = Mesh.Elements[0];
						BatchElement.IndexBuffer = &RenderData->IndexBufferPointRT;
						Mesh.bWireframe = false;
						Mesh.VertexFactory = &RenderData->VertexFactoryRT;
						Mesh.MaterialRenderProxy = NormalMaterialProxy;
					
						BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
						BatchElement.FirstIndex = 0;
						BatchElement.NumPrimitives = RenderData->IndexBufferPointRT.Indices.Num();
						BatchElement.MinVertexIndex = 0;
						BatchElement.MaxVertexIndex = RenderData->VertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
						Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
						Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
						Mesh.Type = PT_PointList;
						Mesh.DepthPriorityGroup = SDPG_World;
						Mesh.bCanApplyViewModeOverrides = false;
						Collector.AddMesh(ViewIndex, Mesh);
					}
					else
					{
						auto TextureResource = GEngine->DefaultBSPVertexTexture->GetResource();
						auto& Transform = GetLocalToWorld();
						for (const uint32& Index : RenderData->IndexBufferPointRT.Indices)
						{
							auto& Vertex = RenderData->VerticesRT[Index];
							
							FVector PointWorld = Transform.TransformPosition(FVector(Vertex.Position));
						
							const float PointScale =
									static_cast<float>(View->WorldToScreen(PointWorld).W * (4.0f / View->UnscaledViewRect.Width() / View->ViewMatrices.GetProjectionMatrix().M[0][0]));
						
							float PointSize = DrawSettings.PointSize * PointScale; 
						
							PDI->DrawSprite(PointWorld,
								PointSize,
								PointSize,
								TextureResource,
								FLinearColor::White,
								SDPG_World,
								0, TextureResource->GetSizeX(),
								0, TextureResource->GetSizeY(),
							SE_BLEND_Masked);
						}
					}
				}

				// draw normals using PT_LineList.
				// draw point normals.
				if(DrawSettings.bDrawPointNormal && RenderData->IndexBufferPointNormalRT.Indices.Num())
				{
					FMeshBatch& Mesh = Collector.AllocateMesh();
					FMeshBatchElement& BatchElement = Mesh.Elements[0];
					BatchElement.IndexBuffer = &RenderData->IndexBufferPointNormalRT;
					Mesh.bWireframe = false;
					Mesh.VertexFactory = &RenderData->NormalVertexFactoryRT;
					Mesh.MaterialRenderProxy = NormalMaterialProxy;
					
					BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
					BatchElement.FirstIndex = 0;
					BatchElement.NumPrimitives = RenderData->IndexBufferPointNormalRT.Indices.Num() / 2;
					BatchElement.MinVertexIndex = 0;
					BatchElement.MaxVertexIndex = RenderData->NormalVertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
					Mesh.Type = PT_LineList;
					Mesh.DepthPriorityGroup = SDPG_World;
					Mesh.bCanApplyViewModeOverrides = false;
					Collector.AddMesh(ViewIndex, Mesh);
				}

				// draw vertex normals.
				if(DrawSettings.bDrawVertexNormal && RenderData->IndexBufferVertexNormalRT.Indices.Num())
				{
					FMeshBatch& Mesh = Collector.AllocateMesh();
					FMeshBatchElement& BatchElement = Mesh.Elements[0];
					BatchElement.IndexBuffer = &RenderData->IndexBufferVertexNormalRT;
					Mesh.bWireframe = false;
					Mesh.VertexFactory = &RenderData->NormalVertexFactoryRT;
					Mesh.MaterialRenderProxy = NormalMaterialProxy;
					
					BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
					BatchElement.FirstIndex = 0;
					BatchElement.NumPrimitives = RenderData->IndexBufferVertexNormalRT.Indices.Num() / 2;
					BatchElement.MinVertexIndex = 0;
					BatchElement.MaxVertexIndex = RenderData->NormalVertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
					Mesh.Type = PT_LineList;
					Mesh.DepthPriorityGroup = SDPG_World;
					Mesh.bCanApplyViewModeOverrides = false;
					Collector.AddMesh(ViewIndex, Mesh);
				}

				// draw prim normals.
				if(DrawSettings.bDrawPrimNormal && RenderData->IndexBufferPrimNormalRT.Indices.Num())
				{
					FMeshBatch& Mesh = Collector.AllocateMesh();
					FMeshBatchElement& BatchElement = Mesh.Elements[0];
					BatchElement.IndexBuffer = &RenderData->IndexBufferPrimNormalRT;
					Mesh.bWireframe = false;
					Mesh.VertexFactory = &RenderData->NormalVertexFactoryRT;
					Mesh.MaterialRenderProxy = NormalMaterialProxy;
					
					BatchElement.PrimitiveUniformBufferResource = &DynamicPrimitiveUniformBuffer.UniformBuffer;
					BatchElement.FirstIndex = 0;
					BatchElement.NumPrimitives = RenderData->IndexBufferPrimNormalRT.Indices.Num() / 2;
					BatchElement.MinVertexIndex = 0;
					BatchElement.MaxVertexIndex = RenderData->NormalVertexBuffersRT.PositionVertexBuffer.GetNumVertices() - 1;
					Mesh.ReverseCulling = IsLocalToWorldDeterminantNegative();
					Mesh.bDisableBackfaceCulling = bDisableBackfaceCulling;
					Mesh.Type = PT_LineList;
					Mesh.DepthPriorityGroup = SDPG_World;
					Mesh.bCanApplyViewModeOverrides = false;
					Collector.AddMesh(ViewIndex, Mesh);
				}
			}
		}


		// Draw number sprites (ptnum, vtxnum, primnum)
		const bool bDrawNumbers = DrawSettings.bDrawPtNum || DrawSettings.bDrawVtxNum || DrawSettings.bDrawPrimNum;
		if (bDrawNumbers)
		{
			const FMatrix& Transform = GetLocalToWorld();
			const float CharSize = 8.0f;
			
			for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ViewIndex++)
			{
				if (!(VisibilityMap & (1 << ViewIndex))) continue;
				const FSceneView* View = Views[ViewIndex];
				FPrimitiveDrawInterface* PDI = Collector.GetPDI(ViewIndex);
				
				auto DrawLabels = [&](const TArray<FVexKitTextLabel>& Labels)
				{
					for (const auto& Label : Labels)
					{
						FVector WorldPos = Transform.TransformPosition(Label.LocalPosition);
						DrawNumberSprite(PDI, View, WorldPos, Label.Text, Label.Color, CharSize);
					}
				};
				
				if (DrawSettings.bDrawPtNum) DrawLabels(RenderData->TextLabelsPtNum);
				if (DrawSettings.bDrawVtxNum) DrawLabels(RenderData->TextLabelsVtxNum);
				if (DrawSettings.bDrawPrimNum) DrawLabels(RenderData->TextLabelsPrimNum);
			}
		}
	}

	virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
	{
		FPrimitiveViewRelevance Result;
		Result.bDrawRelevance = IsShown(View);
		Result.bShadowRelevance = IsShadowCast(View);
		Result.bDynamicRelevance = true;
		Result.bRenderInMainPass = true;
		Result.bUsesLightingChannels = GetLightingChannelMask() != GetDefaultLightingChannelMask();
		Result.bRenderCustomDepth = ShouldRenderCustomDepth();
		Result.bTranslucentSelfShadow = bCastVolumetricTranslucentShadow;
		MaterialRelevance.SetPrimitiveViewRelevance(Result);
		Result.bVelocityRelevance = DrawsVelocity() && Result.bOpaque && Result.bRenderInMainPass;
		return Result;
	}

	virtual bool CanBeOccluded() const override
	{
		return !MaterialRelevance.bDisableDepthTest;
	}

	virtual uint32 GetMemoryFootprint( void ) const override { return( sizeof( *this ) + GetAllocatedSize() ); }

	uint32 GetAllocatedSize( void ) const { return( FPrimitiveSceneProxy::GetAllocatedSize() ); }

private:

	UMaterialInterface* Material;
	bool bDrawVolume;
	FMaterialRelevance MaterialRelevance;
	
	// 缓存字体资源用于渲染线程
	UFont* CachedFont = nullptr;
	UTexture2D* CachedFontTexture = nullptr;
	FTexture* CachedFontTextureResource = nullptr;
	
	const UVexKitMeshComponent* VexKitMeshComponent;
};


UVexKitMeshComponent::UVexKitMeshComponent()
{
	
}

void UVexKitMeshComponent::SetAsset(const TObjectPtr<UVexKitAsset>& InAsset)
{
	Asset = InAsset;
	if(IsValid(Asset) && !Asset->IsRenderReady())
	{
		Asset->RefreshRHI();
	}
	MarkRenderStateDirty();
}

UVolumeTexture* UVexKitMeshComponent::GetVolumeTexture(int32 Index) const
{
	if(!IsValid(Asset) || !Asset->IsRenderReady()) return nullptr;
	auto RenderData = Asset->RenderData.Get();
	if(RenderData->VolumeTexturesRT.IsValidIndex(Index))
	{
		return RenderData->VolumeTexturesRT[Index];
	}
	return nullptr;
}

int32 UVexKitMeshComponent::GetNumVolumeTextures() const
{
	if(!IsValid(Asset) || !Asset->IsRenderReady()) return 0;
	auto RenderData = Asset->RenderData.Get();
	return RenderData->VolumeTexturesRT.Num();
}

bool UVexKitMeshComponent::GetVolumeBounds(int32 Index, FVector& OutOrigin, FVector& OutSize) const
{
	if(!IsValid(Asset) || !Asset->IsRenderReady()) return false;
	auto RenderData = Asset->RenderData.Get();
	if(RenderData->AssetRHIGT.Volumes.IsValidIndex(Index))
	{
		const FVexKitVolumeData& VolData = RenderData->AssetRHIGT.Volumes[Index];
		OutOrigin = VolData.Origin;
		OutSize = FVector(
			VolData.Resolution.X * VolData.VoxelSize,
			VolData.Resolution.Y * VolData.VoxelSize,
			VolData.Resolution.Z * VolData.VoxelSize
		);
		return true;
	}
	return false;
}

FPrimitiveSceneProxy* UVexKitMeshComponent::CreateSceneProxy()
{
	FPrimitiveSceneProxy* Proxy = nullptr;
	if(IsValid(Asset))
	{
		Proxy = new FVexKitMeshSceneProxy(this);
	}
	return Proxy;
}

FBoxSphereBounds UVexKitMeshComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	if(IsValid(Asset) && Asset->IsRenderReady())
	{
		// Graphics bounds.
		auto RenderData = Asset->RenderData.Get();
		FBoxSphereBounds NewBounds = RenderData->AssetRHIGT.BoundingBox.TransformBy(LocalToWorld);
		NewBounds.BoxExtent *= BoundsScale;
		NewBounds.SphereRadius *= BoundsScale;

		return NewBounds;
	}
	else
	{
		return FBoxSphereBounds(LocalToWorld.GetLocation(), FVector::ZeroVector, UE_OLD_HALF_WORLD_MAX);
	}
}

#if WITH_EDITOR
void UVexKitMeshComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	if(PropertyChangedEvent.GetPropertyName() == GET_MEMBER_NAME_CHECKED(UVexKitMeshComponent, Asset))
	{
		if(IsValid(Asset) && !Asset->IsRenderReady())
		{
			Asset->RefreshRHI();
		}
	}
}
#endif

UE_ENABLE_OPTIMIZATION

