#include "VexKitEditorViewportClient.h"

#include "CanvasTypes.h"
#include "DynamicMeshBuilder.h"
#include "StaticMeshDescription.h"
#include "VexKitAssetToolkit.h"
#include "VexKitNode/VexKitNodeEdit.h"

FVexKitEditorViewportClient::FVexKitEditorViewportClient(FEditorModeTools* InModeTools, FVexKitAssetToolkit* InVexKitAssetToolkit, 
                                                                 FPreviewScene* InPreviewScene, const TWeakPtr<SEditorViewport>& InEditorViewportWidget): FEditorViewportClient(InModeTools, InPreviewScene, InEditorViewportWidget)
{
	VexKitAssetToolkit = InVexKitAssetToolkit;
}

void FVexKitEditorViewportClient::ProcessClick(FSceneView& View, HHitProxy* HitProxy, FKey Key, EInputEvent Event,
	uint32 HitX, uint32 HitY)
{
	FEditorViewportClient::ProcessClick(View, HitProxy, Key, Event, HitX, HitY);

	auto Toolkit = VexKitAssetToolkit;
	auto Asset = Toolkit->GetAsset();
	if(!IsValid(Asset)) return;

	const FInputEventState InputState(Viewport, Key, Event);

	bool bTopologyOp_AddPoint = InputState.IsButtonPressed(EKeys::V); 
	bool bTopologyOp = bTopologyOp_AddPoint;
	bool bSelectionOp = !bTopologyOp;

	if(bTopologyOp)
	{
		FVexKitDataNode* DataNode = Asset->GetDisplayNodePtr();
		if(!DataNode) return;
		if(DataNode->Klass != UVexKitNodeEdit::StaticClass()) return;
		FVexKitNodeEditParameter* Parameter = DataNode->Parameter.GetMutablePtr<FVexKitNodeEditParameter>();
		if(bTopologyOp_AddPoint)
		{
			const FViewportClick Click(&View, this, Key, Event, HitX, HitY);
			const FPlane ZPlane(FVector::Zero(), {0,0,1});
			const FVector WorldPoint = FMath::LinePlaneIntersection(Click.GetOrigin(), Click.GetOrigin() + Click.GetDirection(), ZPlane);
			FVexKit_NodeEditCommand_AddPoint Cmd;
			Cmd.Points = {WorldPoint};
			TInstancedStruct<FVexKit_NodeEditCommand_AddPoint> CmdPayload = TInstancedStruct<FVexKit_NodeEditCommand_AddPoint>::Make(Cmd);
			Parameter->Commands.Add(CmdPayload);
			Parameter->Version++;
			Toolkit->TryCook(DataNode->Guid);
		}
	}
	
	if(bSelectionOp)
	{
		bool bUnion = IsShiftPressed();
		if(!bUnion)
		{
			Asset->PolyEditContextGameThread.ResetSelect();	
		}
	
		if(HitProxy)
		{
			if(HitProxy->IsA(HVexKitMeshPrimProxy::StaticGetType()))
			{
				const HVexKitMeshPrimProxy* PrimHitProxy = static_cast<HVexKitMeshPrimProxy*>(HitProxy);
				auto& Prims = Asset->PolyEditContextGameThread.Select.Prims;
				auto& Index = PrimHitProxy->PrimIndex;
				if(Prims.Contains(Index)) { Prims.Remove(Index); }
				else { Prims.Add(Index); }
			}
			if(HitProxy->IsA(HVexKitMeshEdgeProxy::StaticGetType()))
			{
				const HVexKitMeshEdgeProxy* EdgeHitProxy = static_cast<HVexKitMeshEdgeProxy*>(HitProxy);
				auto& Edges = Asset->PolyEditContextGameThread.Select.Edges;
				auto& Index = EdgeHitProxy->Edge;
				if(Edges.Contains(Index)) { Edges.Remove(Index); }
				else { Edges.Add(Index); }
			}
			if(HitProxy->IsA(HVexKitMeshPointProxy::StaticGetType()))
			{
				const HVexKitMeshPointProxy* PointHitProxy = static_cast<HVexKitMeshPointProxy*>(HitProxy);
				auto& Points = Asset->PolyEditContextGameThread.Select.Points;
				auto& Index = PointHitProxy->PointIndex;
				if(Points.Contains(Index)) { Points.Remove(Index); }
				else { Points.Add(Index); };
			}
		}

		// 在游戏线程捕获数据副本，避免渲染线程读取游戏线程数据
		FVexKitPolyEditContextDomain SelectCopy = Asset->PolyEditContextGameThread.Select;
		ENQUEUE_RENDER_COMMAND(VexKitUpdatePolyEditContext)(
				[Asset, SelectCopy](FRHICommandList& RHICmdList)
				{
					if(IsValid(Asset))
					{
						Asset->PolyEditContextRenderThread.Select = SelectCopy;
					}
				});
	}
}

bool FVexKitEditorViewportClient::InputKey(const FInputKeyEventArgs& EventArgs)
{
	bool bHandle = FEditorViewportClient::InputKey(EventArgs);
	
	const FInputEventState InputState(EventArgs.Viewport, EventArgs.Key, EventArgs.Event);
	auto Toolkit = VexKitAssetToolkit;
	auto Asset = Toolkit->GetAsset();
	if(!IsValid(Asset)) return bHandle;
	
	// Focus on bounding box when pressing F (without selection for topology edit)
	bool bFocusOp = EventArgs.Key == EKeys::F && EventArgs.Event == IE_Pressed && !Asset->PolyEditContextGameThread.Select.Points.Num();
	if (bFocusOp)
	{
		if (Asset->IsRenderReady() && Asset->RenderData.IsValid())
		{
			const FBox& BBox = Asset->RenderData->AssetRHIGT.BoundingBox;
			if (BBox.IsValid)
			{
				FocusViewportOnBox(BBox);
				return true;
			}
		}
	}
	
	bool bTopologyOp_AddPrim = InputState.IsButtonPressed(EKeys::F) && EventArgs.Event == IE_Pressed && Asset->PolyEditContextGameThread.Select.Points.Num() > 0;
	bool bTopologyOp_RemovePoint = InputState.IsButtonPressed(EKeys::X) && EventArgs.Event == IE_Pressed;
	bool bTopologyOp = bTopologyOp_AddPrim || bTopologyOp_RemovePoint;

	if(bTopologyOp)
	{
		FVexKitDataNode* DataNode = Asset->GetDisplayNodePtr();
        if(!DataNode) return bHandle;
        if(DataNode->Klass != UVexKitNodeEdit::StaticClass()) return bHandle;
        FVexKitNodeEditParameter* Parameter = DataNode->Parameter.GetMutablePtr<FVexKitNodeEditParameter>();
		if(bTopologyOp_AddPrim)
		{
			TArray<int64> PointIndices;
			for (int32& PointIndex : Asset->PolyEditContextGameThread.Select.Points)
			{
				PointIndices.Add(PointIndex);
			}
			if(PointIndices.Num())
			{
				for(int32 I = 0, N = PointIndices.Num()-1; I < N; I++)
				{
					FVexKit_NodeEditCommand_AddPrim Cmd;
					Cmd.PointIndices = {PointIndices[I], PointIndices[I+1]};
					TInstancedStruct<FVexKit_NodeEditCommand_AddPrim> CmdPayload = TInstancedStruct<FVexKit_NodeEditCommand_AddPrim>::Make(Cmd);
					Parameter->Commands.Add(CmdPayload);	
				}
				Parameter->Version++;
				Toolkit->TryCook(DataNode->Guid);
			}
		}

		if(bTopologyOp_RemovePoint)
		{
			TArray<int64> PointIndices;
			for (int32& PointIndex : Asset->PolyEditContextGameThread.Select.Points)
			{
				PointIndices.Add(PointIndex);
			}
			if(PointIndices.Num())
			{
				FVexKit_NodeEditCommand_RemovePoint Cmd;
				Cmd.PointIndices = PointIndices;
				TInstancedStruct<FVexKit_NodeEditCommand_RemovePoint> CmdPayload = TInstancedStruct<FVexKit_NodeEditCommand_RemovePoint>::Make(Cmd);
				Parameter->Commands.Add(CmdPayload);
				Parameter->Version++;
				Toolkit->TryCook(DataNode->Guid);

				Asset->PolyEditContextGameThread.Select.Points.Reset();
				// 在游戏线程捕获数据副本
				FVexKitPolyEditContextDomain SelectCopy = Asset->PolyEditContextGameThread.Select;
				ENQUEUE_RENDER_COMMAND(VexKitUpdatePolyEditContext)(
					[Asset, SelectCopy](FRHICommandList& RHICmdList)
					{
						if(IsValid(Asset))
						{
							Asset->PolyEditContextRenderThread.Select = SelectCopy;
						}
					});
			}
		}
	}
	
	return bHandle;
}

void FVexKitEditorViewportClient::Draw(const FSceneView* View, FPrimitiveDrawInterface* PDI)
{
	FEditorViewportClient::Draw(View, PDI);
}

void FVexKitEditorViewportClient::MouseMove(FViewport* InViewport, int32 X, int32 Y)
{
	FEditorViewportClient::MouseMove(InViewport, X, Y);
	auto Toolkit = VexKitAssetToolkit;
	auto Asset = Toolkit->GetAsset();
	if(!IsValid(Asset)) return;
	Asset->PolyEditContextGameThread.ResetHover();
	HHitProxy* HitProxy = InViewport->GetHitProxy(X,Y);
	
	if(HitProxy)
	{
		if(HitProxy->IsA(HVexKitMeshPrimProxy::StaticGetType()))
		{
			const HVexKitMeshPrimProxy* PrimHitProxy = static_cast<HVexKitMeshPrimProxy*>(HitProxy);
			Asset->PolyEditContextGameThread.Hover.Prims.Add(PrimHitProxy->PrimIndex);
		}
		if(HitProxy->IsA(HVexKitMeshEdgeProxy::StaticGetType()))
		{
			const HVexKitMeshEdgeProxy* EdgeHitProxy = static_cast<HVexKitMeshEdgeProxy*>(HitProxy);
			Asset->PolyEditContextGameThread.Hover.Edges.Add(EdgeHitProxy->Edge);
		}
		if(HitProxy->IsA(HVexKitMeshPointProxy::StaticGetType()))
		{
			const HVexKitMeshPointProxy* PointHitProxy = static_cast<HVexKitMeshPointProxy*>(HitProxy);
			Asset->PolyEditContextGameThread.Hover.Points.Add(PointHitProxy->PointIndex);
		}
	}

	// 在游戏线程捕获数据副本
	FVexKitPolyEditContextDomain HoverCopy = Asset->PolyEditContextGameThread.Hover;
	ENQUEUE_RENDER_COMMAND(VexKitUpdatePolyEditContext)(
			[Asset, HoverCopy](FRHICommandList& RHICmdList)
			{
				if(IsValid(Asset))
				{
					Asset->PolyEditContextRenderThread.Hover = HoverCopy;
				}
			});
}
