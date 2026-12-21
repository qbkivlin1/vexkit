#include "VexKitNode/VexKitNodeLattice.h"
#include "VexKitFunctionInternal.h"

int64 UVexKitNodeLattice::Factorial(int32 N)
{
	if (N <= 1) return 1;
	int64 Result = 1;
	for (int32 I = 2; I <= N; I++) Result *= I;
	return Result;
}

int64 UVexKitNodeLattice::BinomialCoefficient(int32 N, int32 K)
{
	if (K < 0 || K > N) return 0;
	if (K == 0 || K == N) return 1;
	K = FMath::Min(K, N - K);
	int64 Result = 1;
	for (int32 I = 0; I < K; I++) Result = Result * (N - I) / (I + 1);
	return Result;
}

double UVexKitNodeLattice::Bernstein(int32 N, int32 I, double T)
{
	if (I < 0 || I > N) return 0.0;
	return static_cast<double>(BinomialCoefficient(N, I)) * FMath::Pow(T, I) * FMath::Pow(1.0 - T, N - I);
}

TArray<FVector> UVexKitNodeLattice::GenerateRestLatticePoints(const FVector& BoundsMin, const FVector& BoundsMax, int32 DivX, int32 DivY, int32 DivZ)
{
	TArray<FVector> Points;
	Points.Reserve(DivX * DivY * DivZ);
	FVector Size = BoundsMax - BoundsMin;
	for (int32 Z = 0; Z < DivZ; Z++)
	{
		double W = static_cast<double>(Z) / (DivZ - 1);
		for (int32 Y = 0; Y < DivY; Y++)
		{
			double V = static_cast<double>(Y) / (DivY - 1);
			for (int32 X = 0; X < DivX; X++)
			{
				double U = static_cast<double>(X) / (DivX - 1);
				Points.Add(BoundsMin + FVector(U * Size.X, V * Size.Y, W * Size.Z));
			}
		}
	}
	return Points;
}

FVector UVexKitNodeLattice::EvaluateLattice(const TArray<FVector>& LatticePoints, int32 DivX, int32 DivY, int32 DivZ, double U, double V, double W)
{
	FVector Result = FVector::ZeroVector;
	int32 NX = DivX - 1, NY = DivY - 1, NZ = DivZ - 1;
	for (int32 K = 0; K < DivZ; K++)
	{
		double BW = Bernstein(NZ, K, W);
		for (int32 J = 0; J < DivY; J++)
		{
			double BV = Bernstein(NY, J, V);
			for (int32 I = 0; I < DivX; I++)
			{
				int32 Index = K * (DivY * DivX) + J * DivX + I;
				if (Index < LatticePoints.Num()) Result += LatticePoints[Index] * Bernstein(NX, I, U) * BV * BW;
			}
		}
	}
	return Result;
}

bool UVexKitNodeLattice::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeLatticeParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Outputs.Num() == 0) return true;
	
	FVexKit_Geo& OutGeo = InNode.GeoInput.Outputs[0];
	FVector BoundsMin = Param.RestBoundsMin, BoundsMax = Param.RestBoundsMax;
	
	if (Param.bUseGeometryBounds)
	{
		int64 NumPts = OutGeo.GetNumPoint();
		if (NumPts == 0) return true;
		FVexKit_Attribute* PosAttrib = OutGeo.GetAttrib(EVexKit_AttribOwner::POINT, FName(TEXT("P")));
		if (!PosAttrib) return false;
		BoundsMin = FVector(DBL_MAX); BoundsMax = FVector(-DBL_MAX);
		for (int64 I = 0; I < NumPts; I++)
		{
			FVector Pos = (*PosAttrib)[I].GetMutableRef<FVector>();
			BoundsMin = FVector::Min(BoundsMin, Pos);
			BoundsMax = FVector::Max(BoundsMax, Pos);
		}
		BoundsMin -= FVector(Param.BoundsExpand);
		BoundsMax += FVector(Param.BoundsExpand);
	}
	
	TArray<FVector> RestLatticePoints = GenerateRestLatticePoints(BoundsMin, BoundsMax, Param.DivisionsX, Param.DivisionsY, Param.DivisionsZ);
	TArray<FVector> DeformedLatticePoints = RestLatticePoints;
	
	if (InNode.GeoInput.Inputs[1].GetNumPoint())
	{
		int64 LatticePointCount = InNode.GeoInput.Inputs[1].GetNumPoint();
		int32 ExpectedCount = Param.DivisionsX * Param.DivisionsY * Param.DivisionsZ;
		if (LatticePointCount == ExpectedCount)
		{
			FVexKit_VexContext TmpCtx;
			TmpCtx.GeoInput = InNode.GeoInput;
			TmpCtx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
				DeformedLatticePoints[VCI.SourceElem] = GetP(VCI, VCI.SourceElem, 1);
			});
		}
	}
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	FVector BoundsSize = BoundsMax - BoundsMin;
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
		int64 PtId = VCI.SourceElem;
		FVector Pos = GetP(VCI, PtId);
		double U = FMath::Clamp((Pos.X - BoundsMin.X) / BoundsSize.X, 0.0, 1.0);
		double V = FMath::Clamp((Pos.Y - BoundsMin.Y) / BoundsSize.Y, 0.0, 1.0);
		double W = FMath::Clamp((Pos.Z - BoundsMin.Z) / BoundsSize.Z, 0.0, 1.0);
		SetP(VCI, PtId, EvaluateLattice(DeformedLatticePoints, Param.DivisionsX, Param.DivisionsY, Param.DivisionsZ, U, V, W));
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
