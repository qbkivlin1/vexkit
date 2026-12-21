#include "VexKitNode/VexKitNodePolyExtrude.h"

#include "VexKitFunctionLibrary.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

/**
 * PolyExtrude Node - 面挤出实现
 * 
 * 核心功能：
 * 1. 只支持面挤出模式（Primitive挤出）
 * 2. 使用VexKitUtils::GetPrimNormal计算面法线
 * 3. ExtrudeDistance正负号控制方向（正数沿法线方向，负数反向）
 * 4. 创建侧面连接原始面和挤出面
 * 
 * 数据流：
 * 输入几何体 → 遍历所有面 → 计算面法线 → 创建挤出点 → 构建侧面 → 输出新几何体
 */
bool UVexKitNodePolyExtrude::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const FVexKitNodePolyExtrudeParameter& Parameter = InNode.Parameter.Get<FVexKitNodePolyExtrudeParameter>();
	if (FMath::IsNearlyZero(Parameter.ExtrudeDistance)) return true;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIndex) != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if (PrimPoints.Num() < 3) return;
		
		TArray<FVector> PointPositions = GetP_Batch(VCI, PrimPoints);
		FVector PrimNormal = VexKit_Math::GetPrimNormal(PointPositions);
		FVector ExtrudeDirection = PrimNormal * Parameter.ExtrudeDistance;
		
		TArray<FVector> ExtrudePosList;
		for (int32 i = 0; i < PrimPoints.Num(); i++)
			ExtrudePosList.Add(PointPositions[i] + ExtrudeDirection);
		SetPrimAttrib(VCI, TEXT("$ExtrudePosList"), PrimIndex, ExtrudePosList);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIndex) != EVexKit_PrimitiveType::POLYGON) return;

		TArray<FVector> ExtrudePosList = GetPrimAttrib<TArray<FVector>>(VCI, TEXT("ExtrudePosList"), PrimIndex);
		TArray<int64> OriginalPoints = GetPrimPoints(VCI, PrimIndex);
		if (OriginalPoints.Num() != ExtrudePosList.Num()) return;

		TArray<int64> ExtrudePoints;
		for (FVector& ExtrudePos : ExtrudePosList)
			ExtrudePoints.Add(AddPoint(VCI, ExtrudePos));
		
		for (int32 i = 0; i < OriginalPoints.Num(); i++)
		{
			int32 next_i = (i + 1) % OriginalPoints.Num();
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {OriginalPoints[i],OriginalPoints[next_i],ExtrudePoints[next_i],ExtrudePoints[i]});
		}
		AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, ExtrudePoints);
		RemovePrim(VCI, PrimIndex);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		RemoveAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("$ExtrudePosList"));
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}