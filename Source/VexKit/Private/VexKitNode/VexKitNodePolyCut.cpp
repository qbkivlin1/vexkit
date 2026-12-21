#include "VexKitNode/VexKitNodePolyCut.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePolyCut::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyCutParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.PolygonGroup.IsEmpty() && !ParseGroup(Param.PolygonGroup, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_SpinLock Lock;
	TArray<int64> PrimsToRemove;
	TArray<TArray<TArray<int64>>> NewPrimSegments; // 每个原始prim的分割结果

	// 检测边是否需要切割
	auto ShouldCutEdge = [&](double Val0, double Val1) -> bool
	{
		if (Param.Detection == EVexKitPolyCutDetection::AttributeCrossing)
		{
			// 检测属性值是否跨越阈值
			return (Val0 < Param.CutValue && Val1 >= Param.CutValue) ||
			       (Val0 >= Param.CutValue && Val1 < Param.CutValue);
		}
		else
		{
			// 检测属性变化是否超过阈值
			return FMath::Abs(Val1 - Val0) > Param.CutThreshold;
		}
	};

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::POLYGON)
			return;

		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() < 2) return;

		// 获取属性值
		TArray<double> AttrValues;
		for (int64 PtId : Pts)
			AttrValues.Add(GetPointAttrib<double>(VCI, Param.CutAttribute, PtId));

		// 找到切割位置
		TArray<int32> CutIndices;
		bool bIsClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
		int32 EdgeCount = bIsClosed ? Pts.Num() : Pts.Num() - 1;

		for (int32 I = 0; I < EdgeCount; I++)
		{
			int32 NextI = (I + 1) % Pts.Num();
			if (ShouldCutEdge(AttrValues[I], AttrValues[NextI]))
				CutIndices.Add(I);
		}

		if (CutIndices.Num() == 0) return;

		// 根据策略处理
		TArray<TArray<int64>> Segments;

		if (Param.Strategy == EVexKitPolyCutStrategy::Remove)
		{
			// 删除模式：跳过切割边
			TArray<int64> CurrentSegment;
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				bool bIsCutPoint = CutIndices.Contains(I) || 
				                   (I > 0 && CutIndices.Contains(I - 1)) ||
				                   (bIsClosed && I == 0 && CutIndices.Contains(Pts.Num() - 1));
				
				if (Param.Type == EVexKitPolyCutType::Points && bIsCutPoint)
				{
					if (CurrentSegment.Num() >= 2)
						Segments.Add(CurrentSegment);
					CurrentSegment.Empty();
				}
				else
				{
					CurrentSegment.Add(Pts[I]);
					if (Param.Type == EVexKitPolyCutType::Edges && CutIndices.Contains(I))
					{
						if (CurrentSegment.Num() >= 2)
							Segments.Add(CurrentSegment);
						CurrentSegment.Empty();
					}
				}
			}
			if (CurrentSegment.Num() >= 2)
				Segments.Add(CurrentSegment);
		}
		else // Cut模式
		{
			// 切割模式：在切割位置断开曲线
			TArray<int64> CurrentSegment;
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				CurrentSegment.Add(Pts[I]);
				
				if (CutIndices.Contains(I))
				{
					if (CurrentSegment.Num() >= 2)
						Segments.Add(CurrentSegment);
					CurrentSegment.Empty();
					// 切割模式下，下一个点也加入新段
					if (I + 1 < Pts.Num())
						CurrentSegment.Add(Pts[I + 1]);
				}
			}
			
			// 处理闭合曲线
			if (bIsClosed && Segments.Num() > 0 && CurrentSegment.Num() > 0)
			{
				// 将最后一段与第一段合并
				if (!Param.bKeepPolygonsClosed)
				{
					CurrentSegment.Append(Segments[0]);
					Segments[0] = CurrentSegment;
				}
				else if (CurrentSegment.Num() >= 2)
				{
					Segments.Add(CurrentSegment);
				}
			}
			else if (CurrentSegment.Num() >= 2)
			{
				Segments.Add(CurrentSegment);
			}
		}

		if (Segments.Num() > 0)
		{
			UE::TScopeLock ScopeLock(Lock);
			PrimsToRemove.Add(VCI.SourceElem);
			NewPrimSegments.Add(Segments);
		}
	});
	Ctx.Reset();

	// 创建新的曲线段
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const TArray<TArray<int64>>& Segments : NewPrimSegments)
		{
			for (const TArray<int64>& Segment : Segments)
			{
				if (Segment.Num() >= 2)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, Segment);
			}
		}
	});
	Ctx.Commit();

	// 删除原始曲线
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	TSet<int64> RemoveSet(PrimsToRemove);
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (RemoveSet.Contains(VCI.SourceElem))
			RemovePrim(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Cut %d primitives into %d segments\n"), PrimsToRemove.Num(), NewPrimSegments.Num());
	return true;
}
