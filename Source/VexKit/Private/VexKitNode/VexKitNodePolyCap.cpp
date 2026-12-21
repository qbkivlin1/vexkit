#include "VexKitNode/VexKitNodePolyCap.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

TArray<TArray<int64>> UVexKitNodePolyCap::FindBoundaryLoops(FVexKit_VexContextInstance& VCI)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Utils;
	
	TArray<TPair<int64, int64>> AllEdges;
	const int64 NumPrims = GetNumPrim(VCI);
	
	for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
	{
		TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
		for (int32 I = 0; I < PrimPts.Num(); I++)
		{
			int32 NextI = (I + 1) % PrimPts.Num();
			AllEdges.Add(TPair<int64, int64>(PrimPts[I], PrimPts[NextI]));
		}
	}
	
	TArray<TArray<int64>> BoundaryLoops;
	VexKit_Geometry::FindBoundaryLoops(AllEdges, BoundaryLoops);
	return BoundaryLoops;
}

bool UVexKitNodePolyCap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyCapParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<TArray<int64>> Loops = FindBoundaryLoops(VCI);
		if (Loops.Num() == 0) return;
		
		for (TArray<int64>& Loop : Loops)
		{
			if (Loop.Num() < 3) continue;
			
			// 反转方向
			if (Param.bReverseCaps) Algo::Reverse(Loop);
			
			// 创建独立点
			TArray<int64> CapPts = Loop;
			if (Param.bUniquePoints)
			{
				CapPts.Empty();
				for (int64 PtId : Loop)
					CapPts.Add(AddPoint(VCI, GetP(VCI, PtId)));
			}
			
			if (Param.bTriangulateCaps && CapPts.Num() > 3)
			{
				// 简单扇形三角化
				for (int32 I = 1; I < CapPts.Num() - 1; I++)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {CapPts[0], CapPts[I], CapPts[I + 1]});
			}
			else
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, CapPts);
			}
		}
		
		// 更新法线
		if (Param.bUpdatePointNormals)
		{
			const int64 NumPts = GetNumPoint(VCI);
			for (int64 PtId = 0; PtId < NumPts; PtId++)
			{
				TArray<int64> NeighborPrims = GetPointPrims(VCI, PtId);
				if (NeighborPrims.Num() == 0) continue;
				
				FVector AvgNormal = FVector::ZeroVector;
				for (int64 PrimId : NeighborPrims)
				{
					TArray<FVector> Positions = GetP_Batch(VCI, GetPrimPoints(VCI, PrimId));
					AvgNormal += VexKit_Math::GetPrimNormal(Positions);
				}
				AvgNormal.Normalize();
				SetPointAttrib(VCI, TEXT("N"), PtId, AvgNormal);
			}
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
