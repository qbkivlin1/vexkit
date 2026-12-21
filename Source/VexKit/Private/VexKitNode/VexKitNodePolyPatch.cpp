#include "VexKitNode/VexKitNodePolyPatch.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePolyPatch::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyPatchParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集输入点作为控制网格
	TArray<FVector> ControlPoints;
	int64 NumPoints = 0;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		NumPoints = GetNumPoint(VCI);
	});
	Ctx.Reset();

	if (NumPoints < 4)
	{
		InNode.Log += TEXT("PolyPatch requires at least 4 control points\n");
		return false;
	}

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		// 按点序号收集
	});
	Ctx.Reset();

	// 收集所有点位置
	TArray<FVector> AllPositions;
	AllPositions.SetNum(NumPoints);
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		if (VCI.SourceElem < NumPoints)
			AllPositions[VCI.SourceElem] = GetP(VCI, VCI.SourceElem);
	});
	Ctx.Reset();

	// 尝试推断网格尺寸 (假设是方形网格)
	int32 GridU = FMath::RoundToInt(FMath::Sqrt((double)NumPoints));
	int32 GridV = NumPoints / GridU;
	if (GridU * GridV != NumPoints)
	{
		// 尝试其他组合
		for (int32 U = GridU; U >= 2; U--)
		{
			if (NumPoints % U == 0)
			{
				GridU = U;
				GridV = NumPoints / U;
				break;
			}
		}
	}

	if (GridU < 2 || GridV < 2)
	{
		InNode.Log += TEXT("Cannot determine grid dimensions from point count\n");
		return false;
	}

	// 将点组织成2D网格
	TArray<TArray<FVector>> ControlGrid;
	ControlGrid.SetNum(GridV);
	for (int32 V = 0; V < GridV; V++)
	{
		ControlGrid[V].SetNum(GridU);
		for (int32 U = 0; U < GridU; U++)
		{
			int64 Idx = V * GridU + U;
			ControlGrid[V][U] = AllPositions[Idx];
		}
	}

	// 样条插值函数
	auto CardinalSpline = [](const TArray<FVector>& Points, double T, bool bWrap) -> FVector
	{
		int32 N = Points.Num();
		if (N < 2) return Points.Num() > 0 ? Points[0] : FVector::ZeroVector;

		double Scaled = T * (bWrap ? N : (N - 1));
		int32 I0 = FMath::FloorToInt(Scaled);
		double Frac = Scaled - I0;

		auto GetPoint = [&](int32 Idx) -> FVector
		{
			if (bWrap) return Points[(Idx % N + N) % N];
			return Points[FMath::Clamp(Idx, 0, N - 1)];
		};

		FVector P0 = GetPoint(I0 - 1);
		FVector P1 = GetPoint(I0);
		FVector P2 = GetPoint(I0 + 1);
		FVector P3 = GetPoint(I0 + 2);

		// Catmull-Rom样条
		double T2 = Frac * Frac;
		double T3 = T2 * Frac;
		return 0.5 * ((2.0 * P1) + (-P0 + P2) * Frac + (2.0 * P0 - 5.0 * P1 + 4.0 * P2 - P3) * T2 + (-P0 + 3.0 * P1 - 3.0 * P2 + P3) * T3);
	};

	auto BSpline = [](const TArray<FVector>& Points, double T, bool bWrap) -> FVector
	{
		int32 N = Points.Num();
		if (N < 4) return Points.Num() > 0 ? Points[N / 2] : FVector::ZeroVector;

		double Scaled = T * (bWrap ? N : (N - 3));
		int32 I0 = FMath::FloorToInt(Scaled);
		double Frac = Scaled - I0;

		auto GetPoint = [&](int32 Idx) -> FVector
		{
			if (bWrap) return Points[(Idx % N + N) % N];
			return Points[FMath::Clamp(Idx, 0, N - 1)];
		};

		FVector P0 = GetPoint(I0);
		FVector P1 = GetPoint(I0 + 1);
		FVector P2 = GetPoint(I0 + 2);
		FVector P3 = GetPoint(I0 + 3);

		// B-Spline基函数
		double T2 = Frac * Frac;
		double T3 = T2 * Frac;
		double B0 = (1.0 - 3.0 * Frac + 3.0 * T2 - T3) / 6.0;
		double B1 = (4.0 - 6.0 * T2 + 3.0 * T3) / 6.0;
		double B2 = (1.0 + 3.0 * Frac + 3.0 * T2 - 3.0 * T3) / 6.0;
		double B3 = T3 / 6.0;
		return P0 * B0 + P1 * B1 + P2 * B2 + P3 * B3;
	};

	// 清除原几何体并创建补丁
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 删除所有点和prim
		int64 NumPrim = GetNumPrim(VCI);
		for (int64 I = NumPrim - 1; I >= 0; I--)
			RemovePrim(VCI, I, true);

		const int32 UDivs = Param.UDivisions;
		const int32 VDivs = Param.VDivisions;

		// 生成插值网格
		TArray<TArray<int64>> OutputGrid;
		OutputGrid.SetNum(VDivs + 1);

		for (int32 VI = 0; VI <= VDivs; VI++)
		{
			OutputGrid[VI].SetNum(UDivs + 1);
			double V = (double)VI / VDivs;

			// 先沿V方向插值得到一行控制点
			TArray<FVector> VInterpolated;
			VInterpolated.SetNum(GridU);
			for (int32 UI = 0; UI < GridU; UI++)
			{
				TArray<FVector> VColumn;
				for (int32 VJ = 0; VJ < GridV; VJ++)
					VColumn.Add(ControlGrid[VJ][UI]);

				if (Param.SplineType == EVexKitPolyPatchSplineType::Cardinal)
					VInterpolated[UI] = CardinalSpline(VColumn, V, Param.bWrapV);
				else
					VInterpolated[UI] = BSpline(VColumn, V, Param.bWrapV);
			}

			// 再沿U方向插值
			for (int32 UI = 0; UI <= UDivs; UI++)
			{
				double U = (double)UI / UDivs;
				FVector Pos;
				if (Param.SplineType == EVexKitPolyPatchSplineType::Cardinal)
					Pos = CardinalSpline(VInterpolated, U, Param.bWrapU);
				else
					Pos = BSpline(VInterpolated, U, Param.bWrapU);

				OutputGrid[VI][UI] = AddPoint(VCI, Pos);
			}
		}

		// 创建面
		int32 UEnd = Param.bWrapU ? UDivs + 1 : UDivs;
		int32 VEnd = Param.bWrapV ? VDivs + 1 : VDivs;

		for (int32 VI = 0; VI < VEnd; VI++)
		{
			int32 VNext = (VI + 1) % (VDivs + 1);
			for (int32 UI = 0; UI < UEnd; UI++)
			{
				int32 UNext = (UI + 1) % (UDivs + 1);

				switch (Param.Connectivity)
				{
				case EVexKitPolyPatchConnectivity::Rows:
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {OutputGrid[VI][UI], OutputGrid[VI][UNext]});
					break;
				case EVexKitPolyPatchConnectivity::Columns:
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {OutputGrid[VI][UI], OutputGrid[VNext][UI]});
					break;
				case EVexKitPolyPatchConnectivity::RowsAndCols:
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {OutputGrid[VI][UI], OutputGrid[VI][UNext]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {OutputGrid[VI][UI], OutputGrid[VNext][UI]});
					break;
				case EVexKitPolyPatchConnectivity::Triangles:
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {OutputGrid[VI][UI], OutputGrid[VI][UNext], OutputGrid[VNext][UI]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {OutputGrid[VI][UNext], OutputGrid[VNext][UNext], OutputGrid[VNext][UI]});
					break;
				case EVexKitPolyPatchConnectivity::Quadrilaterals:
				default:
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {OutputGrid[VI][UI], OutputGrid[VI][UNext], OutputGrid[VNext][UNext], OutputGrid[VNext][UI]});
					break;
				}
			}
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
