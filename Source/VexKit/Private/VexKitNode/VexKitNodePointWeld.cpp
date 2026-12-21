#include "VexKitNode/VexKitNodePointWeld.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePointWeld::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePointWeldParameter>();

	if (Param.PointsToWeld.IsEmpty())
	{
		InNode.Log += TEXT("PointsToWeld is empty\n");
		return true;
	}

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 解析要焊接的点组
	TArray<FVexKit_GroupPatternData> WeldPatterns;
	if (!ParseGroup(Param.PointsToWeld, WeldPatterns, InNode.Log)) return false;
	
	TSet<int64> PointsToWeld;
	FVexKit_SpinLock Lock;
	Ctx.GroupPatternDatas = WeldPatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		UE::TScopeLock ScopeLock(Lock);
		PointsToWeld.Add(VCI.SourceElem);
	});
	Ctx.Reset();
	Ctx.GroupPatternDatas.Empty();

	if (PointsToWeld.Num() == 0)
	{
		InNode.Log += TEXT("No points to weld\n");
		return true;
	}

	// 确定目标位置
	FVector TargetPos = FVector::ZeroVector;
	int64 TargetPtId = VexKit_INDEX_NONE_64;

	if (Param.bCollapseToAverage)
	{
		// 计算所有焊接点的平均位置
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			FVector Sum = FVector::ZeroVector;
			for (int64 PtId : PointsToWeld)
				Sum += GetP(VCI, PtId);
			TargetPos = Sum / PointsToWeld.Num();
			TargetPtId = *PointsToWeld.begin();
		});
		Ctx.Reset();
	}
	else
	{
		// 解析目标点
		TArray<FVexKit_GroupPatternData> TargetPatterns;
		if (!Param.TargetPoint.IsEmpty() && ParseGroup(Param.TargetPoint, TargetPatterns, InNode.Log))
		{
			Ctx.GroupPatternDatas = TargetPatterns;
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
			{
				if (TargetPtId == VexKit_INDEX_NONE_64)
				{
					TargetPtId = VCI.SourceElem;
					TargetPos = GetP(VCI, TargetPtId);
				}
			});
			Ctx.Reset();
			Ctx.GroupPatternDatas.Empty();
		}

		if (TargetPtId == VexKit_INDEX_NONE_64)
		{
			// 如果没有指定目标点，使用焊接点中的第一个
			TargetPtId = *PointsToWeld.begin();
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				TargetPos = GetP(VCI, TargetPtId);
			});
			Ctx.Reset();
		}

		if (Param.bMidpoint)
		{
			// 计算焊接点平均位置与目标点的中点
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				FVector Sum = FVector::ZeroVector;
				for (int64 PtId : PointsToWeld)
					Sum += GetP(VCI, PtId);
				FVector AvgPos = Sum / PointsToWeld.Num();
				TargetPos = (AvgPos + TargetPos) * 0.5;
			});
			Ctx.Reset();
		}
	}

	// 确保目标点在焊接点集合中
	PointsToWeld.Remove(TargetPtId);

	if (PointsToWeld.Num() == 0)
	{
		InNode.Log += TEXT("No points to weld after removing target\n");
		return true;
	}

	// 移动目标点到目标位置
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		SetP(VCI, TargetPtId, TargetPos);
	});
	Ctx.Commit();

	// 更新所有primitives中的点引用
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<int64> NewPts;
		int64 LastPt = VexKit_INDEX_NONE_64;
		
		for (int64 Pt : Pts)
		{
			int64 NewPt = PointsToWeld.Contains(Pt) ? TargetPtId : Pt;
			// 避免连续重复点
			if (NewPt != LastPt)
			{
				NewPts.Add(NewPt);
				LastPt = NewPt;
			}
		}
		
		// 处理闭合多边形首尾相同的情况
		if (NewPts.Num() > 1 && NewPts[0] == NewPts.Last())
			NewPts.Pop();
		
		if (NewPts.Num() >= 2)
			SetPrimPoints(VCI, VCI.SourceElem, NewPts);
		else
			RemovePrim(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();

	// 删除被焊接的点
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		if (PointsToWeld.Contains(VCI.SourceElem))
			RemovePoint(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Welded %d points to point %lld\n"), PointsToWeld.Num(), TargetPtId);
	return true;
}
