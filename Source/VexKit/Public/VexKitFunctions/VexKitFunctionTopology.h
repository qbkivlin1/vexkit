// Copyright VexKit. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "VexKitFunctionInternal.h"

// ============================================================================
// 几何体拓扑函数 - 需要 VCI 参数
// ============================================================================

struct TVexTopology {
	static void AddPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		Ret = VexKit_Func::Topology::AddPoint(VCI, 0);
	}
	
	static void AddPointWithPos(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Pos = *static_cast<FVector*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::AddPoint(VCI, Pos);
	}
	
	static void RemovePoint(TArray<void*>& Args) {
		const auto& PtNum = *static_cast<int64*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Topology::RemovePoint(VCI, PtNum, false);
	}
	
	static void AddPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimType = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::AddPrim(VCI, static_cast<EVexKit_PrimitiveType>(PrimType));
	}
	
	static void AddPrimWithPts(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimType = *static_cast<int64*>(Args[1]);
		const auto& PtNums = *static_cast<TArray<int64>*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::AddPrim(VCI, static_cast<EVexKit_PrimitiveType>(PrimType), PtNums);
	}
	
	static void RemovePrim(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Topology::RemovePrim(VCI, PrimNum, false);
	}
	
	static void AddVertex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::AddVertex(VCI, PrimNum, PtNum);
	}
	
	static void NumPoints(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
	}
	
	static void NumPrims(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
	}
	
	static void NumVertices(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumVertex(VCI, Geo);
	}
	
	static void PrimPoints(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
	}
	
	static void PrimVertexCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPrimVertexCount(VCI, PrimNum, Geo);
	}
	
	static void PointPrims(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPointPrims(VCI, PtNum, Geo);
	}
	
	static void VertexPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexPoint(VCI, VtxNum, Geo);
	}
	
	static void VertexPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexPrim(VCI, VtxNum, Geo);
	}
	
	static void Neighbours(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPointNeighborPoints(VCI, PtNum, Geo);
	}
	
	static void SetPrimPoints(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		const auto& PtNums = *static_cast<TArray<int64>*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Topology::SetPrimPoints(VCI, PrimNum, PtNums);
	}
	
	static void PrimPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Topology::GetPrimPoint(VCI, PrimNum, VtxNum, Geo);
	}
	
	static void PrimVertex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Topology::GetPrimVertex(VCI, PrimNum, VtxNum, Geo);
	}
	
	static void PrimVertices(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPrimVertices(VCI, PrimNum, Geo);
	}
	
	static void PointVertex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPointVertex(VCI, PtNum, Geo);
	}
	
	static void PointVertices(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPointVertices(VCI, PtNum, Geo);
	}
	
	static void RemoveVertex(TArray<void*>& Args) {
		const auto& VtxNum = *static_cast<int64*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Topology::RemoveVertex(VCI, VtxNum);
	}
	
	static void SetVertexPoint(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		const auto& VtxToPrim = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Topology::SetVertexPoint(VCI, PrimNum, VtxToPrim, PtNum);
	}
	
	static void VertexHedgeNext(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgeNext(VCI, VtxNum, Geo);
	}
	
	static void VertexHedgePrev(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgePrev(VCI, VtxNum, Geo);
	}
};

// ============================================================================
// 半边缘(Half-Edge)函数
// ============================================================================

struct TVexHedge {
	static void HedgeSrcPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexPoint(VCI, Hedge, Geo);
	}
	
	static void HedgeDstPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		int64 NextVtx = VexKit_Func::Topology::GetVertexHedgeNext(VCI, Hedge, Geo);
		Ret = (NextVtx >= 0) ? VexKit_Func::Topology::GetVertexPoint(VCI, NextVtx, Geo) : -1;
	}
	
	static void HedgeNext(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgeNext(VCI, Hedge, Geo);
	}
	
	static void HedgePrev(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgePrev(VCI, Hedge, Geo);
	}
	
	static void HedgePrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexPrim(VCI, Hedge, Geo);
	}
	
	static void PointHedge(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetPointVertex(VCI, PtNum, Geo);
	}
	
	static void HedgeEquivCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Hedge = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		int64 SrcPt = VexKit_Func::Topology::GetVertexPoint(VCI, Hedge, Geo);
		int64 NextVtx = VexKit_Func::Topology::GetVertexHedgeNext(VCI, Hedge, Geo);
		if (NextVtx < 0) { Ret = 0; return; }
		int64 DstPt = VexKit_Func::Topology::GetVertexPoint(VCI, NextVtx, Geo);
		
		Ret = 0;
		TArray<int64> SrcVtxs = VexKit_Func::Topology::GetPointVertices(VCI, SrcPt, Geo);
		for (int64 VtxId : SrcVtxs) {
			int64 NxtVtx = VexKit_Func::Topology::GetVertexHedgeNext(VCI, VtxId, Geo);
			if (NxtVtx >= 0 && VexKit_Func::Topology::GetVertexPoint(VCI, NxtVtx, Geo) == DstPt) ++Ret;
		}
		TArray<int64> DstVtxs = VexKit_Func::Topology::GetPointVertices(VCI, DstPt, Geo);
		for (int64 VtxId : DstVtxs) {
			int64 NxtVtx = VexKit_Func::Topology::GetVertexHedgeNext(VCI, VtxId, Geo);
			if (NxtVtx >= 0 && VexKit_Func::Topology::GetVertexPoint(VCI, NxtVtx, Geo) == SrcPt) ++Ret;
		}
	}
};

// ============================================================================
// 边缘组函数
// ============================================================================

struct TVexEdgeGroup {
	// setedgegroup(geo, groupname, pt0, pt1, value) - 设置边缘组成员 (暂不支持)
	static void SetEdgeGroup(TArray<void*>& Args) {
		(void)Args; // TODO: 需要底层支持
	}
	
	// inedgegroup(geo, groupname, pt0, pt1) - 检查边缘是否在组中
	static void InEdgeGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& GroupName = *static_cast<FString*>(Args[2]);
		const auto& Pt0 = *static_cast<int64*>(Args[3]);
		const auto& Pt1 = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		FVexKit_Edge Edge(Pt0, Pt1);
		Ret = VexKit_Func::Attribute::GetEdgeGroup(VCI, GroupName, Edge, Geo);
	}
	
	// nedgesgroup(geo, groupname) - 获取边缘组中的边数 (暂不支持)
	static void NEdgesGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = 0; // TODO: 需要底层支持
	}
	
	// hasedgegroup(geo, groupname) - 检查边缘组是否存在 (暂不支持)
	static void HasEdgeGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = 0; // TODO: 需要底层支持
	}
	
	// edgegroupnames(geo) - 获取所有边缘组名称 (暂不支持)
	static void EdgeGroupNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
};

// ============================================================================
// 额外拓扑函数
// ============================================================================

struct TVexTopologyExt {
	// pointcount(geo) - 获取点数量 (npoints的别名)
	static void PointCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
	}
	
	// primcount(geo) - 获取prim数量 (nprimitives的别名)
	static void PrimCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
	}
	
	// vertexcount(geo) - 获取顶点数量 (nvertices的别名)
	static void VertexCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		Ret = VexKit_Func::Topology::GetNumVertex(VCI, Geo);
	}
	
	// pointprims(geo, ptnum) - 获取点所属的所有prims
	static void PointPrimCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		TArray<int64> Prims = VexKit_Func::Topology::GetPointPrims(VCI, PtNum, Geo);
		Ret = Prims.Num();
	}
	
	// neighbourcount(geo, ptnum) - 获取邻居点数量
	static void NeighbourCount(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		TArray<int64> Neighbors = VexKit_Func::Topology::GetPointNeighborPoints(VCI, PtNum, Geo);
		Ret = Neighbors.Num();
	}
	
	// setprimvertex(geo, primnum, vtxnum, ptnum) - 设置prim的顶点指向的点
	static void SetPrimVertex(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Topology::SetVertexPoint(VCI, PrimNum, VtxNum, PtNum);
	}
	
	// vertexindex(geo, primnum, vtxnum) - 获取prim内顶点的全局索引
	static void VertexIndex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& VtxNum = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Topology::GetPrimVertex(VCI, PrimNum, VtxNum, Geo);
	}
	
	// vertexprimindex(geo, vtxnum) - 获取顶点在其prim中的索引
	static void VertexPrimIndex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		int64 PrimNum = VexKit_Func::Topology::GetVertexPrim(VCI, VtxNum, Geo);
		TArray<int64> Vtxs = VexKit_Func::Topology::GetPrimVertices(VCI, PrimNum, Geo);
		Ret = Vtxs.Find(VtxNum);
	}
};
