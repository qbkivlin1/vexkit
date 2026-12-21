#include "VexKitNode/VexKitNodeScatter.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeScatter::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeScatterParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	// 阶段1: 删除没有连接面的孤立点
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PtId = VCI.SourceElem;
		TArray<int64> Prims = GetPointPrims(VCI, PtId);
		if (Prims.Num() == 0)
		{
			RemovePoint(VCI, PtId, false);
		}
	});
	Ctx.Commit();

	// 阶段2: 在面上撒点，然后删除面
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PrimId = VCI.SourceElem;
		EVexKit_PrimitiveType Type = GetPrimType(VCI, PrimId);
		if (Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::POLYLINE) return;
		TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
		if (Pts.Num() < 2) return;
		TArray<FVector> Pos = GetP_Batch(VCI, Pts);
		FRandomStream Rand(Param.GlobalSeed + PrimId);

		if (Type == EVexKit_PrimitiveType::POLYGON)
		{
			TArray<int64> Tris = VexKit_Math::Triangulate(Pos);
			double Total = VexKit_Math::GetPrimArea(Pos);
			if (Total > 0)
			{
				// 计算面法线
				FVector Normal = VexKit_Math::GetPrimNormal(Pos);
				
				TArray<double> CDFs; double Prev = 0;
				for (int32 T = 0; T < Tris.Num() / 3; T++)
				{
					double A = VexKit_Math::GetTriangleArea(Pos[Tris[T*3]], Pos[Tris[T*3+1]], Pos[Tris[T*3+2]]);
					Prev += A / Total; CDFs.Add(Prev);
				}
				if (CDFs.Num()) CDFs.Last() = 1;
				int64 N = (Param.Generate == EVexKitScatterGenerate::ByDensity)
					? (Param.bForceTotalCount ? Param.TotalCount : static_cast<int64>(Total * Param.DensityScale))
					: Param.CountPerPrim;
				for (int64 I = 0; I < N; I++)
				{
					double W = Rand.GetFraction(); int64 Ti = 0;
					for (; Ti < CDFs.Num() && CDFs[Ti] <= W; Ti++);
					double R1 = Rand.GetFraction(), R2 = Rand.GetFraction(), S = FMath::Sqrt(R1);
					int64 NewPtId = AddPoint(VCI, Pos[Tris[Ti*3]] * (1 - S) + Pos[Tris[Ti*3+1]] * (R2 * S) + Pos[Tris[Ti*3+2]] * ((1 - R2) * S));
					if (Param.bComputeNormal) { SetPointAttrib<FVector>(VCI, TEXT("N"), NewPtId, Normal); }
				}
			}
		}
		else
		{
			double Total = VexKit_Math::GetPrimPerimeter(Pos, false);
			if (Total > 0)
			{
				TArray<double> CDFs; double Prev = 0;
				for (int32 S = 0; S < Pos.Num() - 1; S++) { Prev += (Pos[S] - Pos[S+1]).Length() / Total; CDFs.Add(Prev); }
				if (CDFs.Num()) CDFs.Last() = 1;
				int64 N = (Param.Generate == EVexKitScatterGenerate::ByDensity)
					? (Param.bForceTotalCount ? Param.TotalCount : static_cast<int64>(Total * Param.DensityScale))
					: Param.CountPerPrim;
				for (int64 I = 0; I < N; I++)
				{
					double W = Rand.GetFraction(); int64 Si = 0;
					for (; Si < CDFs.Num() && CDFs[Si] <= W; Si++);
					double U = Rand.GetFraction();
					int64 NewPtId = AddPoint(VCI, Pos[Si] * U + Pos[Si+1] * (1 - U));
					if (Param.bComputeNormal)
					{
						// Polyline 法线：切线的垂直方向（Z-up）
						FVector Tangent = (Pos[Si+1] - Pos[Si]).GetSafeNormal();
						FVector Normal = FVector::CrossProduct(Tangent, FVector::UpVector).GetSafeNormal();
						if (Normal.IsNearlyZero()) Normal = FVector::UpVector;
						SetPointAttrib<FVector>(VCI, TEXT("N"), NewPtId, Normal);
					}
				}
			}
		}
		// 删除面和其关联的点
		RemovePrim(VCI, PrimId, true);
	});
	Ctx.Commit();

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
