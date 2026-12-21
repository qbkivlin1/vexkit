#include "VexKitNode/VexKitNodeExtrudeVolume.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeExtrudeVolume::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtrudeVolumeParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	// 确保有第二个输出用于Base
	if (Ctx.GeoInput.Outputs.Num() < 2)
	{
		Ctx.GeoInput.Outputs.SetNum(2);
		Ctx.GeoInput.Outputs[1] = FVexKit_Geo();
	}
	
	const FVector ExtrudeDir = Param.BaseNormal.GetSafeNormal() * Param.Depth;
	
	struct FExtrudeData
	{
		int64 PrimId;
		TArray<int64> OrigPts;
		TArray<FVector> OrigPos;
		FVector Normal;
	};
	TArray<FExtrudeData> ExtrudeDatas;
	FVexKit_SpinLock DataLock;
	
	// 收集需要挤出的面
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPts.Num() < 3) return;
		
		TArray<FVector> Positions = GetP_Batch(VCI, PrimPts);
		FVector Normal = VexKit_Math::GetPrimNormal(Positions);
		
		FExtrudeData Data;
		Data.PrimId = VCI.SourceElem;
		Data.OrigPts = PrimPts;
		Data.OrigPos = Positions;
		Data.Normal = Normal;
		
		DataLock.Lock();
		ExtrudeDatas.Add(Data);
		DataLock.Unlock();
	});
	Ctx.Reset();
	
	// 计算边界框用于padding
	FVector BoundsMin(MAX_dbl), BoundsMax(-MAX_dbl);
	for (const auto& Data : ExtrudeDatas)
	{
		for (const FVector& P : Data.OrigPos)
		{
			BoundsMin = BoundsMin.ComponentMin(P);
			BoundsMax = BoundsMax.ComponentMax(P);
		}
	}
	const FVector BoundsCenter = (BoundsMin + BoundsMax) * 0.5;
	const double PaddingScale = 1.0 + Param.BasePadding;
	
	// 计算Base平面高度
	double BaseZ = MAX_dbl;
	if (Param.bFlattenBase)
	{
		for (const auto& Data : ExtrudeDatas)
		{
			for (const FVector& P : Data.OrigPos)
			{
				FVector ExtrudedP = P + ExtrudeDir;
				double ProjZ = FVector::DotProduct(ExtrudedP, Param.BaseNormal.GetSafeNormal());
				BaseZ = FMath::Min(BaseZ, ProjZ);
			}
		}
	}
	
	TArray<int64> TopPrims, BasePrims, SidePrims;
	FVexKit_SpinLock GroupLock;
	
	// 执行挤出
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		FVexKit_Geo& BaseGeo = Ctx.GeoInput.Outputs[1];
		
		for (const auto& Data : ExtrudeDatas)
		{
			// 创建挤出点（Base）
			TArray<int64> BasePts;
			TArray<FVector> BasePositions;
			
			for (int32 I = 0; I < Data.OrigPos.Num(); I++)
			{
				FVector ExtrudedP = Data.OrigPos[I] + ExtrudeDir;
				
				// 应用padding
				if (Param.BasePadding > 0.0)
				{
					FVector ToCenter = BoundsCenter - ExtrudedP;
					ToCenter.Z = 0; // 只在XY平面padding
					ExtrudedP = ExtrudedP - ToCenter * Param.BasePadding;
				}
				
				// 应用flatten
				if (Param.bFlattenBase)
				{
					FVector N = Param.BaseNormal.GetSafeNormal();
					double CurrentProj = FVector::DotProduct(ExtrudedP, N);
					ExtrudedP = ExtrudedP + N * (BaseZ - CurrentProj);
				}
				
				// 应用lift
				if (!FMath::IsNearlyZero(Param.BaseLift))
					ExtrudedP = ExtrudedP - Param.BaseNormal.GetSafeNormal() * Param.BaseLift;
				
				BasePts.Add(AddPoint(VCI, ExtrudedP));
				BasePositions.Add(ExtrudedP);
			}
			
			// 创建侧面
			for (int32 I = 0; I < Data.OrigPts.Num(); I++)
			{
				int32 NextI = (I + 1) % Data.OrigPts.Num();
				int64 SidePrim = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, 
					{Data.OrigPts[I], Data.OrigPts[NextI], BasePts[NextI], BasePts[I]});
				SidePrims.Add(SidePrim);
			}
			
			// 创建底面（反转顺序）
			TArray<int64> ReversedBasePts = BasePts;
			Algo::Reverse(ReversedBasePts);
			int64 BasePrim = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, ReversedBasePts);
			BasePrims.Add(BasePrim);
			
			// 原始顶面
			TopPrims.Add(Data.PrimId);
		}
	});
	Ctx.Commit();
	
	// 设置组
	if (!Param.TopGroup.IsEmpty() || !Param.BaseGroup.IsEmpty() || !Param.SideGroup.IsEmpty())
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			if (!Param.TopGroup.IsEmpty())
				for (int64 PrimId : TopPrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.TopGroup, PrimId, true);
			if (!Param.BaseGroup.IsEmpty())
				for (int64 PrimId : BasePrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.BaseGroup, PrimId, true);
			if (!Param.SideGroup.IsEmpty())
				for (int64 PrimId : SidePrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.SideGroup, PrimId, true);
		});
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
