#include "VexKitNode/VexKitNodeGroupExpand.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeGroupExpand::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupExpandParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (Param.GroupName.IsEmpty() || Param.BaseGroup.IsEmpty()) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	if (Ctx.GeoInput.Outputs.Num() == 0) return true;

	EVexKit_AttribOwner GroupOwner, ElemOwner;
	switch (Param.GroupType)
	{
	case EVexKit_GroupType::Points: GroupOwner = EVexKit_AttribOwner::POINT_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	case EVexKit_GroupType::Primitives: GroupOwner = EVexKit_AttribOwner::PRIMITIVE_GROUP; ElemOwner = EVexKit_AttribOwner::PRIMITIVE; break;
	case EVexKit_GroupType::Vertices: GroupOwner = EVexKit_AttribOwner::VERTEX_GROUP; ElemOwner = EVexKit_AttribOwner::VERTEX; break;
	default: GroupOwner = EVexKit_AttribOwner::EDGE_GROUP; ElemOwner = EVexKit_AttribOwner::POINT; break;
	}

	TSet<int64> CurrentSet, NextSet;
	TMap<int64, int32> StepMap;
	FVexKit_SpinLock Lock;

	// 初始化：收集基础组成员
	Ctx.Wrangle(ElemOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		int64 Val = GetAttrib<int64>(VCI, GroupOwner, Param.BaseGroup, I);
		if (Val != 0)
		{
			UE::TScopeLock ScopeLock(Lock);
			CurrentSet.Add(I);
			StepMap.Add(I, 0);
		}
	});
	Ctx.Reset();

	int32 MaxSteps = Param.bFloodFill ? 10000 : FMath::Abs(Param.Steps);
	bool bExpand = Param.Steps >= 0;
	double CosThreshold = FMath::Cos(FMath::DegreesToRadians(Param.NormalSpreadAngle));

	// 扩展/收缩迭代
	for (int32 Step = 1; Step <= MaxSteps; Step++)
	{
		NextSet.Empty();
		Ctx.Wrangle(ElemOwner, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 I = VCI.SourceElem;
			if (bExpand)
			{
				{
					UE::TScopeLock ScopeLock(Lock);
					if (CurrentSet.Contains(I)) return;
				}
				TArray<int64> Neighbors;
				if (Param.GroupType == EVexKit_GroupType::Points) Neighbors = GetPointNeighborPoints(VCI, I);
				else if (Param.GroupType == EVexKit_GroupType::Primitives)
				{
					for (int64 Pt : GetPrimPoints(VCI, I))
						for (int64 Prim : GetPointPrims(VCI, Pt))
							if (Prim != I) Neighbors.AddUnique(Prim);
				}

				for (int64 N : Neighbors)
				{
					bool bNeighborInSet = false;
					{
						UE::TScopeLock ScopeLock(Lock);
						bNeighborInSet = CurrentSet.Contains(N);
					}
					if (bNeighborInSet)
					{
						bool bPass = true;
						if (Param.bRestrictByNormal && Param.GroupType == EVexKit_GroupType::Primitives)
						{
							FVector N1 = VexKit_Utils::VexKit_Math::GetPrimNormal(GetP_Batch(VCI, GetPrimPoints(VCI, I)));
							FVector N2 = VexKit_Utils::VexKit_Math::GetPrimNormal(GetP_Batch(VCI, GetPrimPoints(VCI, N)));
							bPass = FVector::DotProduct(N1, N2) >= CosThreshold;
						}
						if (bPass)
						{
							UE::TScopeLock ScopeLock(Lock);
							NextSet.Add(I);
							break;
						}
					}
				}
			}
			else
			{
				bool bInCurrentSet = false;
				{
					UE::TScopeLock ScopeLock(Lock);
					bInCurrentSet = CurrentSet.Contains(I);
				}
				if (!bInCurrentSet) return;

				TArray<int64> Neighbors;
				if (Param.GroupType == EVexKit_GroupType::Points) Neighbors = GetPointNeighborPoints(VCI, I);
				else if (Param.GroupType == EVexKit_GroupType::Primitives)
				{
					for (int64 Pt : GetPrimPoints(VCI, I))
						for (int64 Prim : GetPointPrims(VCI, Pt))
							if (Prim != I) Neighbors.AddUnique(Prim);
				}

				bool bOnBoundary = false;
				for (int64 N : Neighbors)
				{
					UE::TScopeLock ScopeLock(Lock);
					if (!CurrentSet.Contains(N)) { bOnBoundary = true; break; }
				}
				if (bOnBoundary)
				{
					UE::TScopeLock ScopeLock(Lock);
					NextSet.Add(I);
				}
			}
		});
		Ctx.Reset();

		if (NextSet.Num() == 0) break;

		if (bExpand)
		{
			for (int64 I : NextSet) { CurrentSet.Add(I); StepMap.Add(I, Step); }
		}
		else
		{
			for (int64 I : NextSet) CurrentSet.Remove(I);
		}
	}

	// 写入结果组
	Ctx.Wrangle(ElemOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		bool bInSet = false;
		int32 StepVal = -1;
		{
			UE::TScopeLock ScopeLock(Lock);
			bInSet = CurrentSet.Contains(I);
			if (StepMap.Contains(I)) StepVal = StepMap[I];
		}
		SetGroup(VCI, GroupOwner, Param.GroupName, I, bInSet ? 1LL : 0LL);
		if (!Param.StepAttribute.IsEmpty() && StepVal >= 0)
			SetAttrib(VCI, ElemOwner, Param.StepAttribute, I, static_cast<int64>(StepVal));
	});
	Ctx.Commit();

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
