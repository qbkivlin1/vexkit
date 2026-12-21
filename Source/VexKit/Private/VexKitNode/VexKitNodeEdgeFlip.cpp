#include "VexKitNode/VexKitNodeEdgeFlip.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

namespace
{
	// Delaunay条件：如果D在ABC的外接圆内则翻转
	bool ShouldFlipDelaunay(const FVector& A, const FVector& B, const FVector& C, const FVector& D)
	{
		FVector AB = B - A, AC = C - A, AD = D - A;
		FVector Normal = FVector::CrossProduct(AB, AC);
		if (Normal.IsNearlyZero()) return false;
		Normal.Normalize();

		double DistToPlane = FVector::DotProduct(AD, Normal);
		FVector ADProj = D - Normal * DistToPlane - A;

		double ABSq = AB.SizeSquared(), ACSq = AC.SizeSquared(), ADSq = AD.SizeSquared();
		double Det = AB.X * (AC.Y * ADSq - ADProj.Y * ACSq)
		           - AB.Y * (AC.X * ADSq - ADProj.X * ACSq)
		           + ABSq * (AC.X * ADProj.Y - ADProj.X * AC.Y);
		return Det > SMALL_NUMBER;
	}

	double GetMinAngle(const FVector& A, const FVector& B, const FVector& C)
	{
		double AngleA = VexKit_Utils::VexKit_Math::ComputeAngle(A, B, C);
		double AngleB = VexKit_Utils::VexKit_Math::ComputeAngle(B, A, C);
		return FMath::Min3(AngleA, AngleB, PI - AngleA - AngleB);
	}
}

bool UVexKitNodeEdgeFlip::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeFlipParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		// Pass 1: 建立边到三角形映射
		TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
		TSet<FVexKit_Edge> BoundaryEdges;
		FVexKit_SpinLock Lock;

		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			int64 PrimIdx = VCI.SourceElem;
			if (GetPrimType(VCI, PrimIdx) != EVexKit_PrimitiveType::POLYGON) return;

			TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
			if (Pts.Num() != 3) return;

			for (int32 I = 0; I < 3; I++)
			{
				FVexKit_Edge Edge(Pts[I], Pts[(I + 1) % 3]);
				UE::TScopeLock ScopeLock(Lock);
				EdgeToPrims.FindOrAdd(Edge).AddUnique(PrimIdx);
			}
		});
		Ctx.Commit();

		// 找出可翻转的边
		TArray<FVexKit_Edge> EdgesToFlip;
		for (auto& Pair : EdgeToPrims)
		{
			if (Pair.Value.Num() == 1) BoundaryEdges.Add(Pair.Key);
			else if (Pair.Value.Num() == 2) EdgesToFlip.Add(Pair.Key);
		}

		if (EdgesToFlip.Num() == 0) break;

		// Pass 2: 执行翻转
		TSet<int64> ProcessedPrims;
		TArray<int64> PrimsToRemove;
		TArray<TArray<int64>> NewPrimPts;

		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			for (const FVexKit_Edge& E : EdgesToFlip)
			{
				if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, E) <= 0) continue;
				if (Param.bPreserveBoundary && BoundaryEdges.Contains(E)) continue;

				TArray<int64>* Prims = EdgeToPrims.Find(E);
				if (!Prims || Prims->Num() != 2) continue;
				if (ProcessedPrims.Contains((*Prims)[0]) || ProcessedPrims.Contains((*Prims)[1])) continue;

				TArray<int64> Pts0 = GetPrimPoints(VCI, (*Prims)[0]);
				TArray<int64> Pts1 = GetPrimPoints(VCI, (*Prims)[1]);
				if (Pts0.Num() != 3 || Pts1.Num() != 3) continue;

				// 找对角点
				int64 PtA = E.PtNum0, PtB = E.PtNum1, PtC = -1, PtD = -1;
				for (int64 Pt : Pts0) if (Pt != PtA && Pt != PtB) { PtC = Pt; break; }
				for (int64 Pt : Pts1) if (Pt != PtA && Pt != PtB) { PtD = Pt; break; }
				if (PtC < 0 || PtD < 0) continue;

				FVector VA = GetP(VCI, PtA), VB = GetP(VCI, PtB), VC = GetP(VCI, PtC), VD = GetP(VCI, PtD);

				// 检查翻转条件
				bool bFlip = Param.FlipCondition == EVexKitEdgeFlipCondition::All ||
				            (Param.FlipCondition == EVexKitEdgeFlipCondition::Delaunay && ShouldFlipDelaunay(VA, VB, VC, VD)) ||
				            (Param.FlipCondition == EVexKitEdgeFlipCondition::MaxMinAngle &&
				             FMath::Min(GetMinAngle(VA, VC, VD), GetMinAngle(VB, VC, VD)) >
				             FMath::Min(GetMinAngle(VA, VB, VC), GetMinAngle(VA, VB, VD)));

				if (!bFlip) continue;

				// 检查新三角形有效性
				FVector N1 = FVector::CrossProduct(VC - VA, VD - VA);
				FVector N2 = FVector::CrossProduct(VD - VB, VC - VB);
				if (N1.IsNearlyZero() || N2.IsNearlyZero()) continue;

				PrimsToRemove.Add((*Prims)[0]);
				PrimsToRemove.Add((*Prims)[1]);
				ProcessedPrims.Add((*Prims)[0]);
				ProcessedPrims.Add((*Prims)[1]);

				// 确定winding order
				FVector OrigN = FVector::CrossProduct(VB - VA, VC - VA);
				NewPrimPts.Add(FVector::DotProduct(OrigN, N1) >= 0 ? TArray<int64>{PtA, PtC, PtD} : TArray<int64>{PtA, PtD, PtC});
				NewPrimPts.Add(FVector::DotProduct(OrigN, N2) >= 0 ? TArray<int64>{PtB, PtD, PtC} : TArray<int64>{PtB, PtC, PtD});
			}

			PrimsToRemove.Sort([](int64 A, int64 B) { return A > B; });
			for (int64 PrimIdx : PrimsToRemove) RemovePrim(VCI, PrimIdx, false);
			for (const auto& Pts : NewPrimPts) AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Pts);
		});
		Ctx.Commit();

		if (PrimsToRemove.Num() == 0) break;
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
