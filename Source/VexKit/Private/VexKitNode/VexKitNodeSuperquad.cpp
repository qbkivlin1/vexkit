#include "VexKitNode/VexKitNodeSuperquad.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSuperquad::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSuperquadParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	// 超级二次曲面公式: 
	// x = rx * sgn(cos(u)) * |cos(u)|^(2/e1) * sgn(cos(v)) * |cos(v)|^(2/e2)
	// y = ry * sgn(cos(u)) * |cos(u)|^(2/e1) * sgn(sin(v)) * |sin(v)|^(2/e2)
	// z = rz * sgn(sin(u)) * |sin(u)|^(2/e1)
	// 其中 e1=ZExponent, e2=XYExponent

	auto SignedPow = [](double Base, double Exp) -> double
	{
		double Sign = (Base >= 0) ? 1.0 : -1.0;
		return Sign * FMath::Pow(FMath::Abs(Base), Exp);
	};

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int32 Rows = Param.Rows;
		const int32 Cols = Param.Columns;
		const double E1 = 2.0 / Param.ZExponent;
		const double E2 = 2.0 / Param.XYExponent;

		TArray<TArray<int64>> Grid;
		Grid.SetNum(Rows);

		// 创建网格点（不包括极点）
		for (int32 R = 0; R < Rows; R++)
		{
			Grid[R].SetNum(Cols);
			double U = -PI / 2.0 + (R + 1) * PI / (Rows + 1);  // -PI/2 到 PI/2
			double CosU = FMath::Cos(U);
			double SinU = FMath::Sin(U);

			for (int32 C = 0; C < Cols; C++)
			{
				double V = C * 2.0 * PI / Cols;  // 0 到 2*PI
				double CosV = FMath::Cos(V);
				double SinV = FMath::Sin(V);

				FVector Pos;
				Pos.X = Param.Radius.X * SignedPow(CosU, E1) * SignedPow(CosV, E2);
				Pos.Y = Param.Radius.Y * SignedPow(CosU, E1) * SignedPow(SinV, E2);
				Pos.Z = Param.Radius.Z * SignedPow(SinU, E1);

				// 根据方向调整
				FVector FinalPos;
				switch (Param.Orientation)
				{
				case EVexKitSuperquadOrientation::XAxis:
					FinalPos = FVector(Pos.Z, Pos.X, Pos.Y);
					break;
				case EVexKitSuperquadOrientation::YAxis:
					FinalPos = FVector(Pos.X, Pos.Z, Pos.Y);
					break;
				default:
					FinalPos = Pos;
					break;
				}

				// 应用旋转和平移
				FinalPos = Param.Rotate.RotateVector(FinalPos) + Param.Center;
				Grid[R][C] = AddPoint(VCI, FinalPos);
			}
		}

		// 创建极点
		FVector NorthPole = FVector(0, 0, Param.Radius.Z);
		FVector SouthPole = FVector(0, 0, -Param.Radius.Z);

		switch (Param.Orientation)
		{
		case EVexKitSuperquadOrientation::XAxis:
			NorthPole = FVector(Param.Radius.Z, 0, 0);
			SouthPole = FVector(-Param.Radius.Z, 0, 0);
			break;
		case EVexKitSuperquadOrientation::YAxis:
			NorthPole = FVector(0, Param.Radius.Z, 0);
			SouthPole = FVector(0, -Param.Radius.Z, 0);
			break;
		default:
			break;
		}

		NorthPole = Param.Rotate.RotateVector(NorthPole) + Param.Center;
		SouthPole = Param.Rotate.RotateVector(SouthPole) + Param.Center;

		int64 NorthPt = AddPoint(VCI, NorthPole);
		int64 SouthPt = AddPoint(VCI, SouthPole);

		// 创建四边形面
		for (int32 R = 0; R < Rows - 1; R++)
		{
			for (int32 C = 0; C < Cols; C++)
			{
				int32 NC = (C + 1) % Cols;
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[R][C], Grid[R][NC], Grid[R + 1][NC], Grid[R + 1][C]});
			}
		}

		// 创建极点三角形
		for (int32 C = 0; C < Cols; C++)
		{
			int32 NC = (C + 1) % Cols;
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {NorthPt, Grid[Rows - 1][C], Grid[Rows - 1][NC]});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {SouthPt, Grid[0][NC], Grid[0][C]});
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
