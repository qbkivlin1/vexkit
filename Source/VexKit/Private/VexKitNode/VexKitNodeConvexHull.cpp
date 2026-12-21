#include "VexKitNode/VexKitNodeConvexHull.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitGeometry.h"

bool UVexKitNodeConvexHull::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeConvexHullParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if (Ctx.GeoInput.Inputs.Num() == 0 || Ctx.GeoInput.Inputs[0].GetNumPoint() == 0)
	{
		InNode.Log += TEXT("No input geometry\n");
		return false;
	}

	// 收集点数据
	TMap<int64, TArray<FVector>> PiecePoints; // piece -> points
	FVexKit_SpinLock Lock;

	if (Param.bPerPiece)
	{
		// 按piece分组
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			int64 Piece = GetPointAttrib<int64>(VCI, Param.PieceAttrib, VCI.SourceElem);
			FVector Pos = GetP(VCI, VCI.SourceElem);
			UE::TScopeLock ScopeLock(Lock);
			PiecePoints.FindOrAdd(Piece).Add(Pos);
		});
	}
	else
	{
		// 所有点作为一个整体
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			FVector Pos = GetP(VCI, VCI.SourceElem);
			UE::TScopeLock ScopeLock(Lock);
			PiecePoints.FindOrAdd(0).Add(Pos);
		});
	}
	Ctx.Reset();

	// 清除原始几何体
	if (!Param.bKeepOriginal)
	{
		Ctx.GeoInput.Inputs[0] = FVexKit_Geo();
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 为每个piece生成凸包
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (auto& Pair : PiecePoints)
		{
			TArray<FVector>& Points = Pair.Value;
			if (Points.Num() < 3) continue;

			if (Param.Mode == EVexKit_ConvexHullMode::Hull3D)
			{
				if (Points.Num() < 4)
				{
					// 不足4点，创建一个三角形
					TArray<int64> Pts;
					for (const FVector& P : Points) Pts.Add(AddPoint(VCI, P));
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Pts);
					continue;
				}

				FConvexHull3DResult Result;
				if (VexKit_Geometry::ConvexHull3D(Points, Result))
				{
					// 添加点
					TArray<int64> PtIds;
					for (const FVector& P : Result.Points) PtIds.Add(AddPoint(VCI, P));
					// 添加面
					for (const FConvexHull3DFace& F : Result.Faces)
					{
						if (!F.bValid) continue;
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {PtIds[F.A], PtIds[F.B], PtIds[F.C]});
					}
				}
			}
			else // Hull2D
			{
				// 投影到XY平面
				TArray<FVector2D> Points2D;
				TArray<double> ZValues;
				double AvgZ = 0;
				for (const FVector& P : Points)
				{
					Points2D.Add(FVector2D(P.X, P.Y));
					ZValues.Add(P.Z);
					AvgZ += P.Z;
				}
				AvgZ /= Points.Num();

				TArray<int64> HullIndices = VexKit_Geometry::ConvexHull2D(Points2D);
				if (HullIndices.Num() >= 3)
				{
					TArray<int64> PtIds;
					for (int64 Idx : HullIndices)
						PtIds.Add(AddPoint(VCI, FVector(Points2D[Idx].X, Points2D[Idx].Y, ZValues[Idx])));
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, PtIds);
				}
			}
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
