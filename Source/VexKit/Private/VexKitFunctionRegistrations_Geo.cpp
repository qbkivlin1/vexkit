// Copyright VexKit. All Rights Reserved.
// VexKit - 几何/拓扑/属性函数静态注册

#include "VexKitFunctionRegistry.h"

using I = int64;
using F = double;
using S = FString;
using U = FVector2D;
using V = FVector;
using P = FVector4;
using M2 = FVexKit_Mat2;
using M3 = FVexKit_Mat3;
using M4 = FVexKit_Mat4;
using Void = FVexKit_Void;
using VCI = FVexKit_VexContextInstance;
using AI = TArray<int64>;
using AF = TArray<double>;
using AS = TArray<FString>;
using AV = TArray<FVector>;
using AU = TArray<FVector2D>;
using AP = TArray<FVector4>;

// ============================================================================
// 拓扑函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(TopologyFunctions)
{
	auto& R = Registry;
	// addpoint
	R.Fn<I,VCI>(TEXT("addpoint"), &TVexTopology::AddPoint);
	R.Fn<I,V,VCI>(TEXT("addpoint"), &TVexTopology::AddPointWithPos);
	// removepoint
	R.Fn<I,VCI>(TEXT("removepoint"), &TVexTopology::RemovePoint);
	// addvertex
	R.Fn<I,I,I,VCI>(TEXT("addvertex"), &TVexTopology::AddVertex);
	// npoints, nprimitives, nvertices
	R.Fn<I,I,VCI>(TEXT("npoints"), &TVexTopology::NumPoints);
	R.Fn<I,I,VCI>(TEXT("nprimitives"), &TVexTopology::NumPrims);
	R.Fn<I,I,VCI>(TEXT("nvertices"), &TVexTopology::NumVertices);
	// 别名
	R.Fn<I,I,VCI>(TEXT("pointcount"), &TVexTopologyExt::PointCount);
	R.Fn<I,I,VCI>(TEXT("primcount"), &TVexTopologyExt::PrimCount);
	R.Fn<I,I,VCI>(TEXT("vertexcount"), &TVexTopologyExt::VertexCount);
	// primpoints, primvertexcount
	R.Fn<AI,I,I,VCI>(TEXT("primpoints"), &TVexTopology::PrimPoints);
	R.Fn<I,I,I,VCI>(TEXT("primvertexcount"), &TVexTopology::PrimVertexCount);
	// pointprims
	R.Fn<AI,I,I,VCI>(TEXT("pointprims"), &TVexTopology::PointPrims);
	R.Fn<I,I,I,VCI>(TEXT("pointprimcount"), &TVexTopologyExt::PointPrimCount);
	// vertexpoint, vertexprim
	R.Fn<I,I,I,VCI>(TEXT("vertexpoint"), &TVexTopology::VertexPoint);
	R.Fn<I,I,I,VCI>(TEXT("vertexprim"), &TVexTopology::VertexPrim);
	// neighbours
	R.Fn<AI,I,I,VCI>(TEXT("neighbours"), &TVexTopology::Neighbours);
	R.Fn<I,I,I,VCI>(TEXT("neighbourcount"), &TVexTopologyExt::NeighbourCount);
	// addprim
	R.Fn<I,I,VCI>(TEXT("addprim"), &TVexTopology::AddPrim);
	R.Fn<I,I,AI,VCI>(TEXT("addprim"), &TVexTopology::AddPrimWithPts);
	// removeprim
	R.Fn<Void,I,VCI>(TEXT("removeprim"), &TVexTopology::RemovePrim);
	// setprimvertices
	R.Fn<Void,I,AI,VCI>(TEXT("setprimvertices"), &TVexTopology::SetPrimPoints);
	// primpoint, primvertex, primvertices
	R.Fn<I,I,I,I,VCI>(TEXT("primpoint"), &TVexTopology::PrimPoint);
	R.Fn<I,I,I,I,VCI>(TEXT("primvertex"), &TVexTopology::PrimVertex);
	R.Fn<AI,I,I,VCI>(TEXT("primvertices"), &TVexTopology::PrimVertices);
	// pointvertex, pointvertices
	R.Fn<I,I,I,VCI>(TEXT("pointvertex"), &TVexTopology::PointVertex);
	R.Fn<AI,I,I,VCI>(TEXT("pointvertices"), &TVexTopology::PointVertices);
	// removevertex, setvertexpoint
	R.Fn<Void,I,VCI>(TEXT("removevertex"), &TVexTopology::RemoveVertex);
	R.Fn<Void,I,I,I,VCI>(TEXT("setvertexpoint"), &TVexTopology::SetVertexPoint);
	R.Fn<Void,I,I,I,VCI>(TEXT("setprimvertex"), &TVexTopologyExt::SetPrimVertex);
	// hedge
	R.Fn<I,I,I,VCI>(TEXT("vertexhedge"), &TVexTopology::VertexHedgeNext);
	R.Fn<I,I,I,VCI>(TEXT("vertexhedgeprev"), &TVexTopology::VertexHedgePrev);
	// vertexindex, vertexprimindex
	R.Fn<I,I,I,I,VCI>(TEXT("vertexindex"), &TVexTopologyExt::VertexIndex);
	R.Fn<I,I,I,VCI>(TEXT("vertexprimindex"), &TVexTopologyExt::VertexPrimIndex);
}

// ============================================================================
// 边缘组函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(EdgeGroupFunctions)
{
	auto& R = Registry;
	R.Fn<Void,S,I,I,I,VCI>(TEXT("setedgegroup"), &TVexEdgeGroup::SetEdgeGroup);
	R.Fn<I,I,S,I,I,VCI>(TEXT("inedgegroup"), &TVexEdgeGroup::InEdgeGroup);
	R.Fn<I,S,I,VCI>(TEXT("nedgesgroup"), &TVexEdgeGroup::NEdgesGroup);
	R.Fn<I,I,S,VCI>(TEXT("hasedgegroup"), &TVexEdgeGroup::HasEdgeGroup);
	R.Fn<AS,I,VCI>(TEXT("edgegroupnames"), &TVexEdgeGroup::EdgeGroupNames);
}

// ============================================================================
// 位置属性函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(PositionFunctions)
{
	auto& R = Registry;
	R.Fn<I,V,VCI>(TEXT("setpointpos"), &TVexPosition::Set);
	R.Fn<V,I,I,VCI>(TEXT("point"), &TVexPosition::Get);
}

// ============================================================================
// 属性函数 - 基本类型
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AttributeFunctions)
{
	auto& R = Registry;
	// setpointattrib
	R.Fn<S,I,I,VCI>(TEXT("setpointattrib"), &TVexAttrib<I>::SetPoint);
	R.Fn<S,I,F,VCI>(TEXT("setpointattrib"), &TVexAttrib<F>::SetPoint);
	R.Fn<S,I,S,VCI>(TEXT("setpointattrib"), &TVexAttrib<S>::SetPoint);
	R.Fn<S,I,V,VCI>(TEXT("setpointattrib"), &TVexAttrib<V>::SetPoint);
	R.Fn<S,I,U,VCI>(TEXT("setpointattrib"), &TVexAttrib<U>::SetPoint);
	R.Fn<S,I,P,VCI>(TEXT("setpointattrib"), &TVexAttrib<P>::SetPoint);
	// getpointattrib
	R.Fn<I,S,I,I,VCI>(TEXT("point"), &TVexAttrib<I>::GetPoint);
	R.Fn<F,S,I,I,VCI>(TEXT("point"), &TVexAttrib<F>::GetPoint);
	R.Fn<S,S,I,I,VCI>(TEXT("point"), &TVexAttrib<S>::GetPoint);
	R.Fn<V,S,I,I,VCI>(TEXT("point"), &TVexAttrib<V>::GetPoint);
	R.Fn<U,S,I,I,VCI>(TEXT("point"), &TVexAttrib<U>::GetPoint);
	R.Fn<P,S,I,I,VCI>(TEXT("point"), &TVexAttrib<P>::GetPoint);
	// setprimattrib
	R.Fn<S,I,I,VCI>(TEXT("setprimattrib"), &TVexAttrib<I>::SetPrim);
	R.Fn<S,I,F,VCI>(TEXT("setprimattrib"), &TVexAttrib<F>::SetPrim);
	R.Fn<S,I,S,VCI>(TEXT("setprimattrib"), &TVexAttrib<S>::SetPrim);
	R.Fn<S,I,V,VCI>(TEXT("setprimattrib"), &TVexAttrib<V>::SetPrim);
	// getprimattrib
	R.Fn<I,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<I>::GetPrim);
	R.Fn<F,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<F>::GetPrim);
	R.Fn<S,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<S>::GetPrim);
	R.Fn<V,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<V>::GetPrim);
	// setvertexattrib
	R.Fn<S,I,I,VCI>(TEXT("setvertexattrib"), &TVexAttrib<I>::SetVertex);
	R.Fn<S,I,F,VCI>(TEXT("setvertexattrib"), &TVexAttrib<F>::SetVertex);
	R.Fn<S,I,V,VCI>(TEXT("setvertexattrib"), &TVexAttrib<V>::SetVertex);
	// getvertexattrib
	R.Fn<I,S,I,I,VCI>(TEXT("vertex"), &TVexAttrib<I>::GetVertex);
	R.Fn<F,S,I,I,VCI>(TEXT("vertex"), &TVexAttrib<F>::GetVertex);
	R.Fn<V,S,I,I,VCI>(TEXT("vertex"), &TVexAttrib<V>::GetVertex);
	// setdetailattrib
	R.Fn<S,I,VCI>(TEXT("setdetailattrib"), &TVexAttrib<I>::SetDetail);
	R.Fn<S,F,VCI>(TEXT("setdetailattrib"), &TVexAttrib<F>::SetDetail);
	R.Fn<S,S,VCI>(TEXT("setdetailattrib"), &TVexAttrib<S>::SetDetail);
	R.Fn<S,V,VCI>(TEXT("setdetailattrib"), &TVexAttrib<V>::SetDetail);
	// getdetailattrib
	R.Fn<I,S,I,VCI>(TEXT("detail"), &TVexAttrib<I>::GetDetail);
	R.Fn<F,S,I,VCI>(TEXT("detail"), &TVexAttrib<F>::GetDetail);
	R.Fn<S,S,I,VCI>(TEXT("detail"), &TVexAttrib<S>::GetDetail);
	R.Fn<V,S,I,VCI>(TEXT("detail"), &TVexAttrib<V>::GetDetail);
}

// ============================================================================
// 属性函数 - 数组类型
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AttributeArrayFunctions)
{
	auto& R = Registry;
	// setpointattrib - 数组
	R.Fn<S,I,AI,VCI>(TEXT("setpointattrib"), &TVexAttrib<AI>::SetPoint);
	R.Fn<S,I,AF,VCI>(TEXT("setpointattrib"), &TVexAttrib<AF>::SetPoint);
	R.Fn<S,I,AV,VCI>(TEXT("setpointattrib"), &TVexAttrib<AV>::SetPoint);
	// getpointattrib - 数组
	R.Fn<AI,S,I,I,VCI>(TEXT("point"), &TVexAttrib<AI>::GetPoint);
	R.Fn<AF,S,I,I,VCI>(TEXT("point"), &TVexAttrib<AF>::GetPoint);
	R.Fn<AV,S,I,I,VCI>(TEXT("point"), &TVexAttrib<AV>::GetPoint);
	// setprimattrib - 数组
	R.Fn<S,I,AI,VCI>(TEXT("setprimattrib"), &TVexAttrib<AI>::SetPrim);
	R.Fn<S,I,AF,VCI>(TEXT("setprimattrib"), &TVexAttrib<AF>::SetPrim);
	R.Fn<S,I,AV,VCI>(TEXT("setprimattrib"), &TVexAttrib<AV>::SetPrim);
	// getprimattrib - 数组
	R.Fn<AI,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<AI>::GetPrim);
	R.Fn<AF,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<AF>::GetPrim);
	R.Fn<AV,S,I,I,VCI>(TEXT("prim"), &TVexAttrib<AV>::GetPrim);
	// setdetailattrib - 数组
	R.Fn<S,AI,VCI>(TEXT("setdetailattrib"), &TVexAttrib<AI>::SetDetail);
	R.Fn<S,AF,VCI>(TEXT("setdetailattrib"), &TVexAttrib<AF>::SetDetail);
	R.Fn<S,AV,VCI>(TEXT("setdetailattrib"), &TVexAttrib<AV>::SetDetail);
	// getdetailattrib - 数组
	R.Fn<AI,S,I,VCI>(TEXT("detail"), &TVexAttrib<AI>::GetDetail);
	R.Fn<AF,S,I,VCI>(TEXT("detail"), &TVexAttrib<AF>::GetDetail);
	R.Fn<AV,S,I,VCI>(TEXT("detail"), &TVexAttrib<AV>::GetDetail);
}

// ============================================================================
// Group 函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(GroupFunctions)
{
	auto& R = Registry;
	// setpointgroup, inpointgroup
	R.Fn<S,I,I,VCI>(TEXT("setpointgroup"), &TVexGroup::SetPoint);
	R.Fn<I,S,I,I,VCI>(TEXT("inpointgroup"), &TVexGroup::GetPoint);
	// setprimgroup, inprimgroup
	R.Fn<S,I,I,VCI>(TEXT("setprimgroup"), &TVexGroup::SetPrim);
	R.Fn<I,S,I,I,VCI>(TEXT("inprimgroup"), &TVexGroup::GetPrim);
	// setvertexgroup, invertexgroup
	R.Fn<S,I,I,VCI>(TEXT("setvertexgroup"), &TVexGroup::SetVertex);
	R.Fn<I,S,I,I,VCI>(TEXT("invertexgroup"), &TVexGroup::GetVertex);
	// expand/count
	R.Fn<AI,S,I,VCI>(TEXT("expandpointgroup"), &TVexGroup::ExpandPointGroup);
	R.Fn<AI,S,I,VCI>(TEXT("expandprimgroup"), &TVexGroup::ExpandPrimGroup);
	R.Fn<AI,S,I,VCI>(TEXT("expandvertexgroup"), &TVexGroup::ExpandVertexGroup);
	R.Fn<I,S,I,VCI>(TEXT("npointsgroup"), &TVexGroup::NPointsGroup);
	R.Fn<I,S,I,VCI>(TEXT("nprimsgroup"), &TVexGroup::NPrimsGroup);
	R.Fn<I,S,I,VCI>(TEXT("nverticesgroup"), &TVexGroup::NVerticesGroup);
}

// ============================================================================
// 属性辅助函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AttributeHelperFunctions)
{
	auto& R = Registry;
	// hasattrib
	R.Fn<I,S,I,VCI>(TEXT("haspointattrib"), &TVexAttribHelper::HasPointAttrib);
	R.Fn<I,S,I,VCI>(TEXT("hasprimattrib"), &TVexAttribHelper::HasPrimAttrib);
	R.Fn<I,S,I,VCI>(TEXT("hasvertexattrib"), &TVexAttribHelper::HasVertexAttrib);
	R.Fn<I,S,I,VCI>(TEXT("hasdetailattrib"), &TVexAttribHelper::HasDetailAttrib);
	// attribsize
	R.Fn<I,S,I,VCI>(TEXT("pointattribsize"), &TVexAttribHelper::PointAttribSize);
	R.Fn<I,S,I,VCI>(TEXT("primattribsize"), &TVexAttribHelper::PrimAttribSize);
	R.Fn<I,S,I,VCI>(TEXT("vertexattribsize"), &TVexAttribHelper::VertexAttribSize);
	R.Fn<I,S,I,VCI>(TEXT("detailattribsize"), &TVexAttribHelper::DetailAttribSize);
	// attribtype
	R.Fn<S,S,I,VCI>(TEXT("pointattribtype"), &TVexAttribHelper::PointAttribType);
	R.Fn<S,S,I,VCI>(TEXT("primattribtype"), &TVexAttribHelper::PrimAttribType);
	R.Fn<S,S,I,VCI>(TEXT("vertexattribtype"), &TVexAttribHelper::VertexAttribType);
	R.Fn<S,S,I,VCI>(TEXT("detailattribtype"), &TVexAttribHelper::DetailAttribType);
	// addattrib
	R.Fn<S,I,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<I>);
	R.Fn<S,F,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<F>);
	R.Fn<S,S,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<S>);
	R.Fn<S,V,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<V>);
	R.Fn<S,U,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<U>);
	R.Fn<S,P,VCI>(TEXT("addpointattrib"), &TVexAttribHelper::AddPointAttrib<P>);
	R.Fn<S,I,VCI>(TEXT("addprimattrib"), &TVexAttribHelper::AddPrimAttrib<I>);
	R.Fn<S,F,VCI>(TEXT("addprimattrib"), &TVexAttribHelper::AddPrimAttrib<F>);
	R.Fn<S,S,VCI>(TEXT("addprimattrib"), &TVexAttribHelper::AddPrimAttrib<S>);
	R.Fn<S,V,VCI>(TEXT("addprimattrib"), &TVexAttribHelper::AddPrimAttrib<V>);
	R.Fn<S,I,VCI>(TEXT("addvertexattrib"), &TVexAttribHelper::AddVertexAttrib<I>);
	R.Fn<S,F,VCI>(TEXT("addvertexattrib"), &TVexAttribHelper::AddVertexAttrib<F>);
	R.Fn<S,V,VCI>(TEXT("addvertexattrib"), &TVexAttribHelper::AddVertexAttrib<V>);
	R.Fn<S,I,VCI>(TEXT("adddetailattrib"), &TVexAttribHelper::AddDetailAttrib<I>);
	R.Fn<S,F,VCI>(TEXT("adddetailattrib"), &TVexAttribHelper::AddDetailAttrib<F>);
	R.Fn<S,S,VCI>(TEXT("adddetailattrib"), &TVexAttribHelper::AddDetailAttrib<S>);
	R.Fn<S,V,VCI>(TEXT("adddetailattrib"), &TVexAttribHelper::AddDetailAttrib<V>);
	// removeattrib
	R.Fn<S,VCI>(TEXT("removepointattrib"), &TVexAttribHelper::RemovePointAttrib);
	R.Fn<S,VCI>(TEXT("removeprimattrib"), &TVexAttribHelper::RemovePrimAttrib);
	R.Fn<S,VCI>(TEXT("removevertexattrib"), &TVexAttribHelper::RemoveVertexAttrib);
	R.Fn<S,VCI>(TEXT("removedetailattrib"), &TVexAttribHelper::RemoveDetailAttrib);
	// attribclass
	R.Fn<S,S,I,VCI>(TEXT("attribclass"), &TVexAttribHelper::AttribClass);
	// uniqueval
	R.Fn<I,I,S,I,VCI>(TEXT("uniqueval"), &TVexAttribHelper::UniqueValPoint<I>);
	R.Fn<F,I,S,I,VCI>(TEXT("uniqueval"), &TVexAttribHelper::UniqueValPoint<F>);
	R.Fn<S,I,S,I,VCI>(TEXT("uniqueval"), &TVexAttribHelper::UniqueValPoint<S>);
	R.Fn<AI,I,S,VCI>(TEXT("uniquevals"), &TVexAttribHelper::UniqueValsPoint<I>);
	R.Fn<AF,I,S,VCI>(TEXT("uniquevals"), &TVexAttribHelper::UniqueValsPoint<F>);
	R.Fn<AS,I,S,VCI>(TEXT("uniquevals"), &TVexAttribHelper::UniqueValsPoint<S>);
	R.Fn<I,I,S,VCI>(TEXT("nuniqueval"), &TVexAttribHelper::NUniqueValPoint<I>);
	R.Fn<I,I,S,VCI>(TEXT("nuniqueval"), &TVexAttribHelper::NUniqueValPoint<F>);
	R.Fn<I,I,S,VCI>(TEXT("nuniqueval"), &TVexAttribHelper::NUniqueValPoint<S>);
}

// ============================================================================
// 几何查询函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(GeoQueryFunctions)
{
	auto& R = Registry;
	// nearpoint
	R.Fn<I,I,V,VCI>(TEXT("nearpoint"), &TVexGeoQuery::NearPoint);
	R.Fn<AI,I,V,F,I,VCI>(TEXT("nearpoints"), &TVexGeoQuery::NearPoints);
	// xyzdist, minpos
	R.Fn<F,I,V,VCI>(TEXT("xyzdist"), &TVexGeoQuery::XYZDist);
	R.Fn<V,I,V,VCI>(TEXT("minpos"), &TVexGeoQuery::MinPos);
	// planepointdistance
	R.Fn<F,V,V,V>(TEXT("planepointdistance"), &TVexGeoQuery::PlanePointDistance);
	// ptlined
	R.Fn<F,V,V,V>(TEXT("ptlined"), &TVexGeoQuery::PtLineDist);
	// getbbox
	R.Fn<V,I,VCI>(TEXT("getbbox_center"), &TVexGeoQuery::GetBBoxCenter);
	R.Fn<V,I,VCI>(TEXT("getbbox_size"), &TVexGeoQuery::GetBBoxSize);
	R.Fn<V,I,VCI>(TEXT("getbbox_min"), &TVexGeoQuery::GetBBoxMin);
	R.Fn<V,I,VCI>(TEXT("getbbox_max"), &TVexGeoQuery::GetBBoxMax);
	// relbbox
	R.Fn<V,I,V,VCI>(TEXT("relbbox"), &TVexGeoQuery::RelBBox);
	// intersect
	R.Fn<I,I,V,V,VCI>(TEXT("intersect"), &TVexGeoQuery::Intersect);
	// primuv
	R.Fn<F,I,S,I,U,VCI>(TEXT("primuv"), &TVexGeoQuery::PrimUVF);
	R.Fn<V,I,S,I,U,VCI>(TEXT("primuv"), &TVexGeoQuery::PrimUVV);
	// prim_normal
	R.Fn<V,I,I,VCI>(TEXT("prim_normal"), &TVexGeoQuery::PrimNormal);
	// curvearclen
	R.Fn<F,I,I,F,F,VCI>(TEXT("curvearclen"), &TVexGeoQuery::CurveArcLen);
	// primarea, perimeter, prim_barycentre
	R.Fn<F,I,I,VCI>(TEXT("primarea"), &TVexGeoQuery::PrimArea);
	R.Fn<F,I,I,VCI>(TEXT("perimeter"), &TVexGeoQuery::Perimeter);
	R.Fn<V,I,I,VCI>(TEXT("prim_barycentre"), &TVexGeoQuery::PrimBaryCentre);
	// pointnormal, vertexnormal
	R.Fn<V,I,I,VCI>(TEXT("pointnormal"), &TVexGeoQuery::PointNormal);
	R.Fn<V,I,I,VCI>(TEXT("vertexnormal"), &TVexGeoQuery::VertexNormal);
	// pointedge, vertexnext, vertexprev
	R.Fn<I,I,I,I,VCI>(TEXT("pointedge"), &TVexGeoQuery::PointEdge);
	R.Fn<I,I,I,VCI>(TEXT("vertexnext"), &TVexGeoQuery::VertexNext);
	R.Fn<I,I,I,VCI>(TEXT("vertexprev"), &TVexGeoQuery::VertexPrev);
	// nearprim, primuv_pos, edgelength, avgpoint
	R.Fn<I,I,V,VCI>(TEXT("nearprim"), &TVexGeoQuery::NearPrim);
	R.Fn<V,I,I,U,VCI>(TEXT("primuv_pos"), &TVexGeoQuery::PrimUVPos);
	R.Fn<F,I,I,I,VCI>(TEXT("edgelength"), &TVexGeoQuery::EdgeLength);
	R.Fn<V,I,I,VCI>(TEXT("avgpoint"), &TVexGeoQuery::AvgPoint);
}

// ============================================================================
// 半边缘函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(HedgeFunctions)
{
	auto& R = Registry;
	R.Fn<I,I,I,VCI>(TEXT("hedge_srcpoint"), &TVexHedge::HedgeSrcPoint);
	R.Fn<I,I,I,VCI>(TEXT("hedge_dstpoint"), &TVexHedge::HedgeDstPoint);
	R.Fn<I,I,I,VCI>(TEXT("hedge_next"), &TVexHedge::HedgeNext);
	R.Fn<I,I,I,VCI>(TEXT("hedge_prev"), &TVexHedge::HedgePrev);
	R.Fn<I,I,I,VCI>(TEXT("hedge_prim"), &TVexHedge::HedgePrim);
	R.Fn<I,I,I,VCI>(TEXT("pointhedge"), &TVexHedge::PointHedge);
	R.Fn<I,I,I,VCI>(TEXT("hedge_equivcount"), &TVexHedge::HedgeEquivCount);
}

// ============================================================================
// 点云查询函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(PointCloudFunctions)
{
	auto& R = Registry;
	R.Fn<AI,I,V,F,I,VCI>(TEXT("pcfind"), &TVexPointCloud::PCFind);
	R.Fn<AI,I,V,AF,I,VCI>(TEXT("pcfind_radius"), &TVexPointCloud::PCFindRadius);
	R.Fn<AI,I,V,F,I,S,VCI>(TEXT("pgfind"), &TVexPointCloud::PGFind);
}

// ============================================================================
// 射线/相交函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(IntersectFunctions)
{
	auto& R = Registry;
	R.Fn<AI,I,V,V,VCI>(TEXT("intersect_all"), &TVexIntersect::IntersectAll);
	R.Fn<I,I,S,U,VCI>(TEXT("uvintersect"), &TVexIntersect::UVIntersect);
	R.Fn<AI,I,V,V,VCI>(TEXT("primfind"), &TVexIntersect::PrimFind);
	R.Fn<AI,I,V,V,VCI>(TEXT("pointfind"), &TVexIntersect::PointFind);
}

// ============================================================================
// 距离/测量函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MeasureFunctions)
{
	auto& R = Registry;
	R.Fn<F,I,I,I,VCI>(TEXT("surfacedist"), &TVexMeasure::SurfaceDist);
	R.Fn<F,I,V,VCI>(TEXT("solidangle"), &TVexMeasure::SolidAngle);
}

// ============================================================================
// 曲线/多边形辅助函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(PolyHelperFunctions)
{
	auto& R = Registry;
	R.Fn<AI,I,I,VCI>(TEXT("polyneighbours"), &TVexPolyHelper::PolyNeighbours);
	R.Fn<U,I,I,U,I,VCI>(TEXT("primuvconvert"), &TVexPolyHelper::PrimUVConvert);
	R.Fn<F,I,I,VCI>(TEXT("curvelength"), &TVexPolyHelper::CurveLength);
	R.Fn<I,I,I,I,VCI>(TEXT("vertexindex"), &TVexPolyHelper::VertexIndex);
	R.Fn<F,I,I,VCI>(TEXT("vertexcurveparam"), &TVexPolyHelper::VertexCurveParam);
}

// ============================================================================
// 属性名称函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AttribNamesFunctions)
{
	auto& R = Registry;
	R.Fn<AS,I,VCI>(TEXT("pointattribnames"), &TVexAttribNames::PointAttribNames);
	R.Fn<AS,I,VCI>(TEXT("primattribnames"), &TVexAttribNames::PrimAttribNames);
	R.Fn<AS,I,VCI>(TEXT("vertexattribnames"), &TVexAttribNames::VertexAttribNames);
	R.Fn<AS,I,VCI>(TEXT("detailattribnames"), &TVexAttribNames::DetailAttribNames);
	R.Fn<AS,I,VCI>(TEXT("pointgroupnames"), &TVexAttribNames::PointGroupNames);
	R.Fn<AS,I,VCI>(TEXT("primgroupnames"), &TVexAttribNames::PrimGroupNames);
	R.Fn<AS,I,VCI>(TEXT("vertexgroupnames"), &TVexAttribNames::VertexGroupNames);
	R.Fn<I,I,S,VCI>(TEXT("haspointgroup"), &TVexAttribNames::HasPointGroup);
	R.Fn<I,I,S,VCI>(TEXT("hasprimgroup"), &TVexAttribNames::HasPrimGroup);
	R.Fn<I,I,S,VCI>(TEXT("hasvertexgroup"), &TVexAttribNames::HasVertexGroup);
}

// ============================================================================
// 属性插值函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AttribInterpFunctions)
{
	auto& R = Registry;
	R.Fn<F,I,S,I,I,F,VCI>(TEXT("attribinterp"), &TVexAttribInterp::AttribInterpF);
	R.Fn<V,I,S,I,I,F,VCI>(TEXT("attribinterp"), &TVexAttribInterp::AttribInterpV);
}

// ============================================================================
// Prim Intrinsic 函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(PrimIntrinsicFunctions)
{
	auto& R = Registry;
	R.Fn<S,I,I,VCI>(TEXT("primtype"), &TVexPrimIntrinsic::PrimType);
	R.Fn<I,I,I,VCI>(TEXT("primtypeid"), &TVexPrimIntrinsic::PrimTypeId);
	R.Fn<Void,I,I,VCI>(TEXT("setprimtype"), &TVexPrimIntrinsic::SetPrimType);
	R.Fn<I,I,I,VCI>(TEXT("primintrinsic_closed"), &TVexPrimIntrinsic::GetClosed);
	R.Fn<Void,I,I,VCI>(TEXT("setprimintrinsic_closed"), &TVexPrimIntrinsic::SetClosed);
}

// ============================================================================
// 额外几何函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(GeoExtraFunctions)
{
	auto& R = Registry;
	// curvept, curvetan
	R.Fn<V,I,I,F,VCI>(TEXT("curvept"), &TVexGeoExtra::CurvePt);
	R.Fn<V,I,I,F,VCI>(TEXT("curvetan"), &TVexGeoExtra::CurveTan);
	// findattribval
	R.Fn<I,I,S,S,I,VCI>(TEXT("findattribval"), &TVexGeoExtra::FindAttribValI);
	R.Fn<I,I,S,S,S,VCI>(TEXT("findattribval"), &TVexGeoExtra::FindAttribValS);
	R.Fn<I,I,S,S,I,VCI>(TEXT("findattribvalcount"), &TVexGeoExtra::FindAttribValCountI);
	// bbox helpers
	R.Fn<V,I,I,VCI>(TEXT("getpointbbox"), &TVexGeoExtra::GetPointBBox);
	R.Fn<V,I,I,VCI>(TEXT("getprimbbox_center"), &TVexGeoExtra::GetPrimBBoxCenter);
	R.Fn<V,I,I,VCI>(TEXT("getprimbbox_size"), &TVexGeoExtra::GetPrimBBoxSize);
	R.Fn<V,I,VCI>(TEXT("centroid"), &TVexGeoExtra::Centroid);
	R.Fn<F,I,VCI>(TEXT("getbbox_D"), &TVexGeoExtra::GetBBoxD);
	// connectivity
	R.Fn<I,I,I,I,VCI>(TEXT("isconnected"), &TVexGeoExtra::IsConnected);
}
