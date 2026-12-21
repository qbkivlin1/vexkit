#include "VexKitNode/VexKitNodeGrid.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGrid::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGridParameter>();

	if (Param.Rows < 2 || Param.Columns < 2) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);

	auto MapToPlane = [&](double X, double Y) -> FVector {
		switch (Param.Orientation) {
			case EVexKitGridOrientation::XY: return FVector(X, Y, 0);
			case EVexKitGridOrientation::XZ: return FVector(X, 0, Y);
			case EVexKitGridOrientation::YZ: return FVector(0, X, Y);
		}
		return FVector(X, Y, 0);
	};
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<TArray<int64>> Grid;
		Grid.SetNum(Param.Rows);
		
		for (int32 R = 0; R < Param.Rows; R++)
		{
			Grid[R].SetNum(Param.Columns);
			double Y = (R / static_cast<double>(Param.Rows - 1) - 0.5) * Param.Size.Y;
			
			for (int32 C = 0; C < Param.Columns; C++)
			{
				double X = (C / static_cast<double>(Param.Columns - 1) - 0.5) * Param.Size.X;
				Grid[R][C] = AddPoint(VCI, Transform.TransformPosition(MapToPlane(X, Y)));
			}
		}

		if (Param.PrimitiveType == EVexKitGridPrimitiveType::Points) return;

		switch (Param.Connectivity)
		{
		case EVexKitGridConnectivity::Quadrilaterals:
			for (int32 R = 0; R < Param.Rows - 1; R++)
				for (int32 C = 0; C < Param.Columns - 1; C++)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][C+1], Grid[R+1][C+1], Grid[R+1][C]});
			break;
		case EVexKitGridConnectivity::Triangles:
			for (int32 R = 0; R < Param.Rows - 1; R++)
				for (int32 C = 0; C < Param.Columns - 1; C++) {
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][C+1], Grid[R+1][C]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C+1], Grid[R+1][C+1], Grid[R+1][C]});
				}
			break;
		case EVexKitGridConnectivity::AlternatingTriangles:
			for (int32 R = 0; R < Param.Rows - 1; R++)
				for (int32 C = 0; C < Param.Columns - 1; C++) {
					if ((R + C) % 2 == 0) {
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][C+1], Grid[R+1][C]});
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C+1], Grid[R+1][C+1], Grid[R+1][C]});
					} else {
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R+1][C+1], Grid[R+1][C]});
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][C+1], Grid[R+1][C+1]});
					}
				}
			break;
		case EVexKitGridConnectivity::ReverseTriangles:
			for (int32 R = 0; R < Param.Rows - 1; R++)
				for (int32 C = 0; C < Param.Columns - 1; C++) {
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R+1][C+1], Grid[R+1][C]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][C+1], Grid[R+1][C+1]});
				}
			break;
		case EVexKitGridConnectivity::Rows:
			for (int32 R = 0; R < Param.Rows; R++) {
				TArray<int64> RowPts; for (int32 C = 0; C < Param.Columns; C++) RowPts.Add(Grid[R][C]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, RowPts);
			}
			break;
		case EVexKitGridConnectivity::Columns:
			for (int32 C = 0; C < Param.Columns; C++) {
				TArray<int64> ColPts; for (int32 R = 0; R < Param.Rows; R++) ColPts.Add(Grid[R][C]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, ColPts);
			}
			break;
		case EVexKitGridConnectivity::RowsAndCols:
			for (int32 R = 0; R < Param.Rows; R++) {
				TArray<int64> RowPts; for (int32 C = 0; C < Param.Columns; C++) RowPts.Add(Grid[R][C]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, RowPts);
			}
			for (int32 C = 0; C < Param.Columns; C++) {
				TArray<int64> ColPts; for (int32 R = 0; R < Param.Rows; R++) ColPts.Add(Grid[R][C]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, ColPts);
			}
			break;
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}