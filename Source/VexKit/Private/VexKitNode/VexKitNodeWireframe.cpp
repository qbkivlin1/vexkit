#include "VexKitNode/VexKitNodeWireframe.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeWireframe::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeWireframeParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集所有边
	TSet<FVexKit_Edge> AllEdges;
	TMap<FVexKit_Edge, int32> EdgeSharedCount;  // 边被多少个面共享
	TSet<int64> UsedPoints;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;

		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() < 3) return;

		UE::TScopeLock ScopeLock(Lock);
		for (int32 I = 0; I < Pts.Num(); I++)
		{
			int32 Next = (I + 1) % Pts.Num();
			FVexKit_Edge Edge(Pts[I], Pts[Next]);
			AllEdges.Add(Edge);
			EdgeSharedCount.FindOrAdd(Edge)++;
			UsedPoints.Add(Pts[I]);
		}
	});
	Ctx.Reset();

	// 根据EdgeType过滤边
	TArray<FVexKit_Edge> FilteredEdges;
	for (const FVexKit_Edge& Edge : AllEdges)
	{
		int32 Count = EdgeSharedCount[Edge];
		switch (Param.EdgeType)
		{
		case EVexKitWireframeEdgeType::AllEdges:
			FilteredEdges.Add(Edge);
			break;
		case EVexKitWireframeEdgeType::BoundaryEdges:
			if (Count == 1) FilteredEdges.Add(Edge);
			break;
		case EVexKitWireframeEdgeType::SharedEdges:
			if (Count > 1) FilteredEdges.Add(Edge);
			break;
		}
	}

	// 收集点位置
	TMap<int64, FVector> PointPositions;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		if (!UsedPoints.Contains(VCI.SourceElem)) return;
		FVector Pos = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		PointPositions.Add(VCI.SourceElem, Pos);
	});
	Ctx.Reset();

	// 清除原几何体并创建线框
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 删除所有原有prim
		int64 NumPrim = GetNumPrim(VCI);
		for (int64 I = NumPrim - 1; I >= 0; I--)
			RemovePrim(VCI, I, true);

		const int32 Divs = Param.Divisions;
		const double Radius = Param.WireRadius;
		const double AngleStep = 2.0 * PI / Divs;

		// 为每条边创建管状几何体
		for (const FVexKit_Edge& Edge : FilteredEdges)
		{
			FVector P0 = PointPositions[Edge.PtNum0];
			FVector P1 = PointPositions[Edge.PtNum1];
			FVector Dir = (P1 - P0).GetSafeNormal();

			if (Dir.IsNearlyZero()) continue;

			// 计算垂直于边的两个向量
			FVector Up = FVector::UpVector;
			if (FMath::Abs(FVector::DotProduct(Dir, Up)) > 0.99)
				Up = FVector::ForwardVector;

			FVector Right = FVector::CrossProduct(Dir, Up).GetSafeNormal();
			FVector Forward = FVector::CrossProduct(Right, Dir).GetSafeNormal();

			// 创建两端的圆环点
			TArray<int64> Ring0, Ring1;
			for (int32 J = 0; J < Divs; J++)
			{
				double Angle = J * AngleStep;
				FVector Offset = Right * FMath::Cos(Angle) + Forward * FMath::Sin(Angle);
				Ring0.Add(AddPoint(VCI, P0 + Offset * Radius));
				Ring1.Add(AddPoint(VCI, P1 + Offset * Radius));
			}

			// 创建管壁
			for (int32 J = 0; J < Divs; J++)
			{
				int32 JNext = (J + 1) % Divs;
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Ring0[J], Ring1[J], Ring1[JNext], Ring0[JNext]});
			}
		}

		// 创建关节球体
		if (Param.bCreateJointSpheres)
		{
			// 统计每个点连接的边数
			TMap<int64, int32> PointEdgeCount;
			for (const FVexKit_Edge& Edge : FilteredEdges)
			{
				PointEdgeCount.FindOrAdd(Edge.PtNum0)++;
				PointEdgeCount.FindOrAdd(Edge.PtNum1)++;
			}

			const int32 SphereRows = FMath::Max(3, Divs / 2);
			const int32 SphereCols = Divs;
			const double SphereRadius = Radius * Param.JointScale;

			for (const auto& Pair : PointEdgeCount)
			{
				if (Pair.Value < 2) continue;  // 只在交点处创建球

				FVector Center = PointPositions[Pair.Key];

				// 创建球体网格
				TArray<TArray<int64>> SphereGrid;
				SphereGrid.SetNum(SphereRows);

				for (int32 R = 0; R < SphereRows; R++)
				{
					SphereGrid[R].SetNum(SphereCols);
					double Lat = -PI / 2.0 + (R + 1) * PI / (SphereRows + 1);
					double CosLat = FMath::Cos(Lat), SinLat = FMath::Sin(Lat);

					for (int32 C = 0; C < SphereCols; C++)
					{
						double Lon = C * 2.0 * PI / SphereCols;
						FVector Pos = Center + FVector(
							SphereRadius * CosLat * FMath::Cos(Lon),
							SphereRadius * CosLat * FMath::Sin(Lon),
							SphereRadius * SinLat);
						SphereGrid[R][C] = AddPoint(VCI, Pos);
					}
				}

				int64 NorthPole = AddPoint(VCI, Center + FVector(0, 0, SphereRadius));
				int64 SouthPole = AddPoint(VCI, Center + FVector(0, 0, -SphereRadius));

				// 创建四边形
				for (int32 R = 0; R < SphereRows - 1; R++)
					for (int32 C = 0; C < SphereCols; C++)
					{
						int32 NC = (C + 1) % SphereCols;
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {SphereGrid[R][C], SphereGrid[R][NC], SphereGrid[R + 1][NC], SphereGrid[R + 1][C]});
					}

				// 极点三角形
				for (int32 C = 0; C < SphereCols; C++)
				{
					int32 NC = (C + 1) % SphereCols;
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {NorthPole, SphereGrid[SphereRows - 1][C], SphereGrid[SphereRows - 1][NC]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {SouthPole, SphereGrid[0][NC], SphereGrid[0][C]});
				}
			}
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
