#include "VexKitNode/VexKitNodeExtrude.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeExtrude::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtrudeParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	// 获取截面曲线（如果有第二个输入）
	TArray<FVector> CrossSection;
	if (InNode.GeoInput.Inputs.Num() >= 2)
	{
		FVexKit_SpinLock CrossLock;
		FVexKit_VexContext CtxCross;
		CtxCross.GeoInput.Inputs.Add(InNode.GeoInput.Inputs[1]);
		CtxCross.GeoInput.CopyInputsToOutputs();
		CtxCross.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			CrossLock.Lock();
			CrossSection.Add(GetP(VCI, VCI.SourceElem));
			CrossLock.Unlock();
		});
		CtxCross.Reset();
	}
	
	// 默认截面：直线
	if (CrossSection.Num() < 2)
	{
		CrossSection.Empty();
		for (int32 I = 0; I <= Param.Divisions; I++)
		{
			double T = static_cast<double>(I) / Param.Divisions;
			CrossSection.Add(FVector(0, T * Param.Thickness, 0));
		}
	}
	
	TArray<int64> FrontPrims, BackPrims, SidePrims;
	FVexKit_SpinLock GroupLock;
	
	struct FExtrudeData
	{
		int64 PrimId;
		TArray<int64> OrigPts;
		TArray<FVector> OrigPos;
		FVector Normal;
	};
	TArray<FExtrudeData> ExtrudeDatas;
	FVexKit_SpinLock DataLock;
	
	// 收集需要挤出的面/曲线
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;
		
		TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPts.Num() < 2) return;
		
		TArray<FVector> Positions = GetP_Batch(VCI, PrimPts);
		FVector Normal = (PrimType == EVexKit_PrimitiveType::POLYGON) 
			? VexKit_Math::GetPrimNormal(Positions) 
			: FVector::UpVector;
		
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
	
	// 执行挤出
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const auto& Data : ExtrudeDatas)
		{
			const FVector ExtrudeDir = Data.Normal * Param.Thickness * Param.DepthScale;
			const FVector Offset = Data.Normal * Param.DepthOffset;
			
			// 创建各层的点
			TArray<TArray<int64>> LayerPts;
			LayerPts.SetNum(CrossSection.Num());
			
			for (int32 Layer = 0; Layer < CrossSection.Num(); Layer++)
			{
				double T = CrossSection[Layer].Y / Param.Thickness;
				double Scale = 1.0 + (Param.ThicknessScale - 1.0) * T;
				
				for (int32 I = 0; I < Data.OrigPos.Num(); I++)
				{
					FVector P = Data.OrigPos[I];
					P += Data.Normal * CrossSection[Layer].Y + Offset;
					// 应用缩放（相对于中心）
					// 简化：不实现完整的缩放
					LayerPts[Layer].Add(AddPoint(VCI, P));
				}
			}
			
			// 创建前盖（第一层）
			if (Param.FrontFace == EVexKit_ExtrudeFaceType::Polygon && LayerPts.Num() > 0)
			{
				TArray<int64> ReversedPts = LayerPts[0];
				Algo::Reverse(ReversedPts);
				int64 FrontPrim = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, ReversedPts);
				FrontPrims.Add(FrontPrim);
			}
			
			// 创建后盖（最后一层）
			if (Param.BackFace == EVexKit_ExtrudeFaceType::Polygon && LayerPts.Num() > 0)
			{
				int64 BackPrim = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, LayerPts.Last());
				BackPrims.Add(BackPrim);
			}
			
			// 创建侧面
			if (Param.SideMesh == EVexKit_ExtrudeFaceType::Polygon)
			{
				for (int32 Layer = 0; Layer < LayerPts.Num() - 1; Layer++)
				{
					const TArray<int64>& CurrLayer = LayerPts[Layer];
					const TArray<int64>& NextLayer = LayerPts[Layer + 1];
					
					for (int32 I = 0; I < CurrLayer.Num(); I++)
					{
						int32 NextI = (I + 1) % CurrLayer.Num();
						int64 SidePrim = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON,
							{CurrLayer[I], CurrLayer[NextI], NextLayer[NextI], NextLayer[I]});
						SidePrims.Add(SidePrim);
					}
				}
			}
			
			// 删除原始面
			RemovePrim(VCI, Data.PrimId, false);
		}
	});
	Ctx.Commit();
	
	// 设置组
	if (Param.bCreateOutputGroups)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			if (!Param.FrontGroup.IsEmpty())
				for (int64 PrimId : FrontPrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.FrontGroup, PrimId, true);
			if (!Param.BackGroup.IsEmpty())
				for (int64 PrimId : BackPrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.BackGroup, PrimId, true);
			if (!Param.SideGroup.IsEmpty())
				for (int64 PrimId : SidePrims) SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.SideGroup, PrimId, true);
		});
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
