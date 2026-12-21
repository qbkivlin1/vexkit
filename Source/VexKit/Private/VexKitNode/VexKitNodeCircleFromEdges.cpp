#include "VexKitNode/VexKitNodeCircleFromEdges.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeCircleFromEdges::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeCircleFromEdgesParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	TSet<int64> EdgePoints;
	FVexKit_SpinLock Lock;

	// Pass 1: 收集边端点并计算圆参数
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIdx = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIdx);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;

		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
		if (Pts.Num() < 2) return;

		bool bClose = PrimType == EVexKit_PrimitiveType::POLYGON;
		int32 NumEdges = bClose ? Pts.Num() : Pts.Num() - 1;

		for (int32 I = 0; I < NumEdges; I++)
		{
			int64 Pt0 = Pts[I], Pt1 = Pts[(I + 1) % Pts.Num()];
			if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, FVexKit_Edge(Pt0, Pt1)) <= 0) continue;

			UE::TScopeLock ScopeLock(Lock);
			EdgePoints.Add(Pt0);
			EdgePoints.Add(Pt1);
		}
	});
	Ctx.Commit();

	if (EdgePoints.Num() < 2)
	{
		InNode.Log += TEXT("Warning: Not enough edge points\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// Pass 2: 计算圆心、半径、法线并创建圆
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		// 收集位置并计算质心
		TArray<FVector> Positions;
		FVector Centroid = FVector::ZeroVector;
		for (int64 Pt : EdgePoints)
		{
			FVector P = GetP(VCI, Pt);
			Positions.Add(P);
			Centroid += P;
		}
		Centroid /= Positions.Num();

		// 计算平均半径
		double Radius = 0.0;
		for (const FVector& P : Positions) Radius += FVector::Dist(P, Centroid);
		Radius = Radius / Positions.Num() * Param.RadiusScale;

		// 使用VexKit_Math计算平面法线
		FVector Normal = VexKit_Math::GetPrimNormal(Positions);
		if (Normal.IsNearlyZero()) Normal = FVector::UpVector;

		// 计算切向量
		FVector T1 = FVector::CrossProduct(Normal, FVector::UpVector);
		if (T1.IsNearlyZero()) T1 = FVector::CrossProduct(Normal, FVector::RightVector);
		T1.Normalize();
		FVector T2 = FVector::CrossProduct(Normal, T1).GetSafeNormal();

		// 创建圆
		TArray<int64> CirclePts;
		for (int32 I = 0; I < Param.Divisions; I++)
		{
			double Angle = (double(I) / Param.Divisions) * 2.0 * PI;
			FVector Pos = Centroid + (T1 * FMath::Cos(Angle) + T2 * FMath::Sin(Angle)) * Radius;
			CirclePts.Add(AddPoint(VCI, Pos));
		}
		AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, CirclePts);
	});
	Ctx.Commit();

	// Pass 3: 可选删除原始点
	if (Param.bDeleteSourcePoints)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			if (EdgePoints.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem);
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
