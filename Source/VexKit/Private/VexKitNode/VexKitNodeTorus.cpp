#include "VexKitNode/VexKitNodeTorus.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeTorus::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeTorusParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);
	const double ScaledMajor = Param.MajorRadius * Param.UniformScale;
	const double ScaledMinor = Param.MinorRadius * Param.UniformScale;

	auto MapByOrientation = [&](double X, double Y, double Z) -> FVector {
		switch (Param.Orientation) {
			case EVexKitTorusOrientation::XY: return FVector(X, Y, Z);
			case EVexKitTorusOrientation::XZ: return FVector(X, Z, Y);
			case EVexKitTorusOrientation::YZ: return FVector(Z, X, Y);
		}
		return FVector(X, Y, Z);
	};
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<TArray<int64>> Grid;
		Grid.SetNum(Param.Columns);
		
		for (int32 Mi = 0; Mi < Param.Columns; Mi++)
		{
			Grid[Mi].SetNum(Param.Rows);
			double MinorAng = Mi * 2.0 * UE_PI / Param.Columns;
			double CosMi = FMath::Cos(MinorAng), SinMi = FMath::Sin(MinorAng);
			
			for (int32 Ma = 0; Ma < Param.Rows; Ma++)
			{
				double MajorAng = Ma * 2.0 * UE_PI / Param.Rows;
				double R = ScaledMajor + ScaledMinor * CosMi;
				FVector Pos = MapByOrientation(R * FMath::Cos(MajorAng), R * FMath::Sin(MajorAng), ScaledMinor * SinMi);
				Grid[Mi][Ma] = AddPoint(VCI, Transform.TransformPosition(Pos));
			}
		}

		if (Param.PrimitiveType == EVexKitTorusPrimitiveType::Points) return;

		for (int32 Mi = 0; Mi < Param.Columns; Mi++)
		{
			int32 NMi = (Mi + 1) % Param.Columns;
			for (int32 Ma = 0; Ma < Param.Rows; Ma++)
			{
				int32 NMa = (Ma + 1) % Param.Rows;
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[Mi][Ma], Grid[Mi][NMa], Grid[NMi][NMa], Grid[NMi][Ma]});
			}
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}