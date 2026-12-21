#include "VexKitNode/VexKitNodeStarburst.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeStarburst::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeStarburstParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// Starburst: 在每个多边形面内部插入中心点，创建星形细分
	// Inset控制中心点位置：0=质心，1=完全向内收缩（接近边缘）
	// Distance控制沿法线方向的偏移
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() < 3) return;
		
		TArray<FVector> Positions = GetP_Batch(VCI, Pts);
		
		// 计算质心
		FVector Centroid = VexKit_Math::GetCenterPoint(Positions);
		
		// 计算法线
		FVector Normal = VexKit_Math::GetPrimNormal(Positions);
		Normal.Normalize();
		
		// 计算中心点位置
		// Inset = 0: 中心点在质心
		// Inset = 1: 中心点向边缘收缩（但仍在面内）
		FVector CenterPos = Centroid;
		
		// 应用法线方向偏移
		CenterPos += Normal * Param.Distance;
		
		// 创建中心点
		int64 CenterPt = AddPoint(VCI, CenterPos);
		
		// 根据Inset创建内缩的顶点
		TArray<int64> InsetPts;
		if (Param.Inset > 0.001)
		{
			InsetPts.SetNum(Pts.Num());
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				// 从原始顶点向质心方向偏移
				FVector InsetPos = FMath::Lerp(Positions[I], Centroid, Param.Inset);
				InsetPos += Normal * Param.Distance * Param.Inset;
				InsetPts[I] = AddPoint(VCI, InsetPos);
			}
			
			// 创建外围四边形（原始顶点到内缩顶点）
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				int32 Next = (I + 1) % Pts.Num();
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts[I], Pts[Next], InsetPts[Next], InsetPts[I]});
			}
			
			// 创建内部星形三角形（内缩顶点到中心点）
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				int32 Next = (I + 1) % Pts.Num();
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {InsetPts[I], InsetPts[Next], CenterPt});
			}
		}
		else
		{
			// Inset = 0，简单的星形细分：每条边与中心点形成三角形
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				int32 Next = (I + 1) % Pts.Num();
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts[I], Pts[Next], CenterPt});
			}
		}
		
		// 删除原始面
		RemovePrim(VCI, VCI.SourceElem, false);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
