#include "VexKitNode/VexKitNodeTube.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeTube::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeTubeParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);
	const double ScaledRadiusBottom = Param.RadiusBottom * Param.RadiusScale;
	const double ScaledRadiusTop = Param.RadiusTop * Param.RadiusScale;

	auto MapByOrientation = [&](double X, double Y, double Z) -> FVector {
		switch (Param.Orientation) {
			case EVexKitTubeOrientation::Z: return FVector(X, Y, Z);
			case EVexKitTubeOrientation::Y: return FVector(X, Z, Y);
			case EVexKitTubeOrientation::X: return FVector(Z, Y, X);
		}
		return FVector(X, Y, Z);
	};
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<TArray<int64>> Grid;
		Grid.SetNum(Param.Rows + 1);
		
		for (int32 H = 0; H <= Param.Rows; H++)
		{
			double T = H / static_cast<double>(Param.Rows);
			double Z = (T - 0.5) * Param.Height;
			double Radius = FMath::Lerp(ScaledRadiusBottom, ScaledRadiusTop, T);
			
			if (FMath::IsNearlyZero(Radius))
			{
				Grid[H].SetNum(1);
				Grid[H][0] = AddPoint(VCI, Transform.TransformPosition(MapByOrientation(0, 0, Z)));
			}
			else
			{
				Grid[H].SetNum(Param.Columns);
				for (int32 R = 0; R < Param.Columns; R++)
				{
					double Ang = R * 2.0 * UE_PI / Param.Columns;
					FVector Pos = MapByOrientation(Radius * FMath::Cos(Ang), Radius * FMath::Sin(Ang), Z);
					Grid[H][R] = AddPoint(VCI, Transform.TransformPosition(Pos));
				}
			}
		}

		if (Param.PrimitiveType == EVexKitTubePrimitiveType::Points) return;

		// 创建侧面
		for (int32 H = 0; H < Param.Rows; H++)
		{
			bool bBottomIsPole = (Grid[H].Num() == 1);
			bool bTopIsPole = (Grid[H+1].Num() == 1);
			if (bBottomIsPole && bTopIsPole) continue;
			
			for (int32 R = 0; R < Param.Columns; R++)
			{
				int32 NR = (R + 1) % Param.Columns;
				if (bBottomIsPole)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[H][0], Grid[H+1][R], Grid[H+1][NR]});
				else if (bTopIsPole)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[H][R], Grid[H][NR], Grid[H+1][0]});
				else
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[H][R], Grid[H][NR], Grid[H+1][NR], Grid[H+1][R]});
			}
		}

		// 创建端盖
		if (Param.bEndCaps)
		{
			if (Grid[0].Num() > 1)
			{
				TArray<int64> Bottom;
				for (int32 R = 0; R < Param.Columns; R++) Bottom.Add(Grid[0][R]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Bottom);
			}
			if (Grid[Param.Rows].Num() > 1)
			{
				TArray<int64> Top;
				for (int32 R = Param.Columns - 1; R >= 0; R--) Top.Add(Grid[Param.Rows][R]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Top);
			}
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}