#include "VexKitNode/VexKitNodePolyFrame.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePolyFrame::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyFrameParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_SpinLock Lock;
	
	// 预计算所有Prim的法线和质心
	TMap<int64, FVector> PrimNormals;
	TMap<int64, FVector> PrimCentroids;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<FVector> Positions = GetP_Batch(VCI, Pts);
		FVector N = VexKit_Math::GetPrimNormal(Positions);
		FVector C = VexKit_Math::GetCenterPoint(Positions);
		
		UE::TScopeLock ScopeLock(Lock);
		PrimNormals.Add(VCI.SourceElem, N);
		PrimCentroids.Add(VCI.SourceElem, C);
	});
	Ctx.Reset();

	// 根据Entity选择处理对象
	EVexKit_AttribOwner Owner;
	switch (Param.Entity)
	{
	case EVexKitPolyFrameEntity::Points: Owner = EVexKit_AttribOwner::POINT; break;
	case EVexKitPolyFrameEntity::Vertices: Owner = EVexKit_AttribOwner::VERTEX; break;
	case EVexKitPolyFrameEntity::Primitives: Owner = EVexKit_AttribOwner::PRIMITIVE; break;
	default: Owner = EVexKit_AttribOwner::POINT;
	}

	if (Owner == EVexKit_AttribOwner::PRIMITIVE)
	{
		// Primitive模式：直接使用面法线
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			if (Pts.Num() < 2) return;
			
			TArray<FVector> Positions = GetP_Batch(VCI, Pts);
			FVector N = PrimNormals.FindRef(VCI.SourceElem);
			N.Normalize();
			
			// 计算切线
			FVector T = (Positions[1] - Positions[0]).GetSafeNormal();
			FVector B = FVector::CrossProduct(N, T).GetSafeNormal();
			if (Param.bLeftHanded) B = -B;
			
			if (Param.bMakeOrthogonal)
			{
				T = FVector::CrossProduct(B, N).GetSafeNormal();
			}
			
			if (Param.bOutputNormal) SetPrimAttrib(VCI, Param.NormalName, VCI.SourceElem, N);
			if (Param.bOutputTangent) SetPrimAttrib(VCI, Param.TangentName, VCI.SourceElem, T);
			if (Param.bOutputBitangent) SetPrimAttrib(VCI, Param.BitangentName, VCI.SourceElem, B);
		});
	}
	else if (Owner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PtId = VCI.SourceElem;
			FVector P = GetP(VCI, PtId);
			TArray<int64> Prims = GetPointPrims(VCI, PtId);
			if (Prims.Num() == 0) return;
			
			// 计算法线（面积加权平均）
			FVector N = FVector::ZeroVector;
			for (int64 PrimId : Prims)
			{
				if (FVector* PN = PrimNormals.Find(PrimId))
					N += *PN;
			}
			N.Normalize();
			
			// 计算切线
			FVector T = FVector::ZeroVector;
			
			switch (Param.Style)
			{
			case EVexKitPolyFrameStyle::FirstEdge:
				{
					// 找到第一条边
					for (int64 PrimId : Prims)
					{
						TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
						for (int32 I = 0; I < PrimPts.Num(); I++)
						{
							if (PrimPts[I] == PtId)
							{
								int64 NextPt = PrimPts[(I + 1) % PrimPts.Num()];
								T = (GetP(VCI, NextPt) - P).GetSafeNormal();
								break;
							}
						}
						if (!T.IsNearlyZero()) break;
					}
				}
				break;
				
			case EVexKitPolyFrameStyle::TwoEdges:
				{
					// 使用两条邻边向量和
					TSet<int64> NeighborPts;
					for (int64 PrimId : Prims)
					{
						TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
						for (int32 I = 0; I < PrimPts.Num(); I++)
						{
							if (PrimPts[I] == PtId)
							{
								NeighborPts.Add(PrimPts[(I + 1) % PrimPts.Num()]);
								NeighborPts.Add(PrimPts[(I - 1 + PrimPts.Num()) % PrimPts.Num()]);
							}
						}
					}
					for (int64 NPt : NeighborPts)
						T += (GetP(VCI, NPt) - P).GetSafeNormal();
					T.Normalize();
				}
				break;
				
			case EVexKitPolyFrameStyle::PrimitiveCentroid:
				{
					// 指向质心的方向
					for (int64 PrimId : Prims)
					{
						if (FVector* C = PrimCentroids.Find(PrimId))
						{
							T = (*C - P).GetSafeNormal();
							break;
						}
					}
				}
				break;
				
			case EVexKitPolyFrameStyle::TextureUV:
				{
					// 基于UV计算切线
					for (int64 PrimId : Prims)
					{
						TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
						if (PrimPts.Num() < 3) continue;
						
						int32 Idx = PrimPts.Find(PtId);
						if (Idx == INDEX_NONE) continue;
						
						int64 Pt0 = PrimPts[Idx];
						int64 Pt1 = PrimPts[(Idx + 1) % PrimPts.Num()];
						int64 Pt2 = PrimPts[(Idx + 2) % PrimPts.Num()];
						
						FVector P0 = GetP(VCI, Pt0);
						FVector P1 = GetP(VCI, Pt1);
						FVector P2 = GetP(VCI, Pt2);
						
						FVector UV0 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt0);
						FVector UV1 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt1);
						FVector UV2 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt2);
						
						FVector E1 = P1 - P0;
						FVector E2 = P2 - P0;
						FVector2D DUV1(UV1.X - UV0.X, UV1.Y - UV0.Y);
						FVector2D DUV2(UV2.X - UV0.X, UV2.Y - UV0.Y);
						
						double Det = DUV1.X * DUV2.Y - DUV2.X * DUV1.Y;
						if (FMath::Abs(Det) > SMALL_NUMBER)
						{
							double InvDet = 1.0 / Det;
							T = (E1 * DUV2.Y - E2 * DUV1.Y) * InvDet;
							T.Normalize();
						}
						break;
					}
				}
				break;
			}
			
			if (T.IsNearlyZero())
			{
				// 默认切线
				T = FVector::CrossProduct(N, FVector::UpVector);
				if (T.IsNearlyZero()) T = FVector::CrossProduct(N, FVector::ForwardVector);
				T.Normalize();
			}
			
			FVector B = FVector::CrossProduct(N, T).GetSafeNormal();
			if (Param.bLeftHanded) B = -B;
			
			if (Param.bMakeOrthogonal)
			{
				T = FVector::CrossProduct(B, N).GetSafeNormal();
			}
			
			if (Param.bOutputNormal) SetPointAttrib(VCI, Param.NormalName, PtId, N);
			if (Param.bOutputTangent) SetPointAttrib(VCI, Param.TangentName, PtId, T);
			if (Param.bOutputBitangent) SetPointAttrib(VCI, Param.BitangentName, PtId, B);
		});
	}
	else // VERTEX
	{
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 VtxId = VCI.SourceElem;
			int64 PtId = GetVertexPoint(VCI, VtxId);
			int64 PrimId = GetVertexPrim(VCI, VtxId);
			
			FVector P = GetP(VCI, PtId);
			FVector N = PrimNormals.FindRef(PrimId);
			N.Normalize();
			
			TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
			int32 Idx = PrimPts.Find(PtId);
			
			FVector T = FVector::ZeroVector;
			
			switch (Param.Style)
			{
			case EVexKitPolyFrameStyle::FirstEdge:
			case EVexKitPolyFrameStyle::TwoEdges:
				{
					if (Idx != INDEX_NONE && PrimPts.Num() >= 2)
					{
						int64 NextPt = PrimPts[(Idx + 1) % PrimPts.Num()];
						int64 PrevPt = PrimPts[(Idx - 1 + PrimPts.Num()) % PrimPts.Num()];
						
						if (Param.Style == EVexKitPolyFrameStyle::FirstEdge)
							T = (GetP(VCI, NextPt) - P).GetSafeNormal();
						else
							T = ((GetP(VCI, NextPt) - P).GetSafeNormal() + (P - GetP(VCI, PrevPt)).GetSafeNormal()).GetSafeNormal();
					}
				}
				break;
				
			case EVexKitPolyFrameStyle::PrimitiveCentroid:
				{
					if (FVector* C = PrimCentroids.Find(PrimId))
						T = (*C - P).GetSafeNormal();
				}
				break;
				
			case EVexKitPolyFrameStyle::TextureUV:
				{
					if (Idx != INDEX_NONE && PrimPts.Num() >= 3)
					{
						int64 Pt0 = PrimPts[Idx];
						int64 Pt1 = PrimPts[(Idx + 1) % PrimPts.Num()];
						int64 Pt2 = PrimPts[(Idx + 2) % PrimPts.Num()];
						
						FVector P0 = GetP(VCI, Pt0);
						FVector P1 = GetP(VCI, Pt1);
						FVector P2 = GetP(VCI, Pt2);
						
						FVector UV0 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt0);
						FVector UV1 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt1);
						FVector UV2 = GetPointAttrib<FVector>(VCI, Param.UVAttributeName, Pt2);
						
						FVector E1 = P1 - P0;
						FVector E2 = P2 - P0;
						FVector2D DUV1(UV1.X - UV0.X, UV1.Y - UV0.Y);
						FVector2D DUV2(UV2.X - UV0.X, UV2.Y - UV0.Y);
						
						double Det = DUV1.X * DUV2.Y - DUV2.X * DUV1.Y;
						if (FMath::Abs(Det) > SMALL_NUMBER)
						{
							double InvDet = 1.0 / Det;
							T = (E1 * DUV2.Y - E2 * DUV1.Y) * InvDet;
							T.Normalize();
						}
					}
				}
				break;
			}
			
			if (T.IsNearlyZero())
			{
				T = FVector::CrossProduct(N, FVector::UpVector);
				if (T.IsNearlyZero()) T = FVector::CrossProduct(N, FVector::ForwardVector);
				T.Normalize();
			}
			
			FVector B = FVector::CrossProduct(N, T).GetSafeNormal();
			if (Param.bLeftHanded) B = -B;
			
			if (Param.bMakeOrthogonal)
			{
				T = FVector::CrossProduct(B, N).GetSafeNormal();
			}
			
			if (Param.bOutputNormal) SetVertexAttrib(VCI, Param.NormalName, VtxId, N);
			if (Param.bOutputTangent) SetVertexAttrib(VCI, Param.TangentName, VtxId, T);
			if (Param.bOutputBitangent) SetVertexAttrib(VCI, Param.BitangentName, VtxId, B);
		});
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
