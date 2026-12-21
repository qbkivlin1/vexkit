#include "VexKitNode/VexKitNodeSphere.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSphere::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSphereParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	const FVector ScaledRadius = Param.Radius * Param.UniformScale;
	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);

	// 根据Orientation映射坐标
	auto MapByOrientation = [&](double X, double Y, double Z) -> FVector {
		switch (Param.Orientation) {
			case EVexKitSphereOrientation::Z: return FVector(X, Y, Z);
			case EVexKitSphereOrientation::Y: return FVector(X, Z, Y);
			case EVexKitSphereOrientation::X: return FVector(Z, Y, X);
		}
		return FVector(X, Y, Z);
	};
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<TArray<int64>> Grid;
		Grid.SetNum(Param.Rows);
		
		for (int32 R = 0; R < Param.Rows; R++)
		{
			Grid[R].SetNum(Param.Columns);
			double Lat = -PI/2.0 + (R + 1) * PI / (Param.Rows + 1);
			double CosLat = FMath::Cos(Lat), SinLat = FMath::Sin(Lat);
			
			for (int32 C = 0; C < Param.Columns; C++)
			{
				double Lon = C * 2.0 * PI / Param.Columns;
				FVector Pos = MapByOrientation(ScaledRadius.X * CosLat * FMath::Cos(Lon), ScaledRadius.Y * CosLat * FMath::Sin(Lon), ScaledRadius.Z * SinLat);
				Grid[R][C] = AddPoint(VCI, Transform.TransformPosition(Pos));
			}
		}

		int64 NorthPole = AddPoint(VCI, Transform.TransformPosition(MapByOrientation(0, 0, ScaledRadius.Z)));
		int64 SouthPole = AddPoint(VCI, Transform.TransformPosition(MapByOrientation(0, 0, -ScaledRadius.Z)));

		if (Param.PrimitiveType == EVexKitSpherePrimitiveType::Points) return;

		// 中间行的四边形
		for (int32 R = 0; R < Param.Rows - 1; R++)
			for (int32 C = 0; C < Param.Columns; C++)
			{
				int32 NC = (C + 1) % Param.Columns;
				if (Param.Connectivity == EVexKitSphereConnectivity::Triangles || Param.Connectivity == EVexKitSphereConnectivity::AlternatingTriangles) {
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][NC], Grid[R+1][C]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][NC], Grid[R+1][NC], Grid[R+1][C]});
				} else {
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][NC], Grid[R+1][NC], Grid[R+1][C]});
				}
			}

		// 极点处理
		for (int32 C = 0; C < Param.Columns; C++)
		{
			int32 NC = (C + 1) % Param.Columns;
			if (Param.bTriangularPoles) {
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {NorthPole, Grid[Param.Rows-1][C], Grid[Param.Rows-1][NC]});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {SouthPole, Grid[0][NC], Grid[0][C]});
			} else {
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {NorthPole, Grid[Param.Rows-1][C], Grid[Param.Rows-1][NC]});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {SouthPole, Grid[0][NC], Grid[0][C]});
			}
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}