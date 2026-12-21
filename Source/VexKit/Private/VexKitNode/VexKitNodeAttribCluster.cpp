#include "VexKitNode/VexKitNodeAttribCluster.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribCluster::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribClusterParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if (Ctx.GeoInput.Inputs.Num() == 0 || Ctx.GeoInput.Inputs[0].GetNumPoint() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	TArray<int64> ClusterIds;
	TArray<FVector> Centroids;
	bool bSuccess = KMeansClustering(Ctx, Param, ClusterIds, Centroids);

	if (!bSuccess) { InNode.Log += TEXT("Clustering failed\n"); return false; }

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PtId = VCI.SourceElem;
		if (PtId >= 0 && PtId < ClusterIds.Num())
			SetPointAttrib<int64>(VCI, Param.ClusterAttribName, PtId, ClusterIds[PtId]);
	});
	Ctx.Reset();

	if (Param.bOutputClusterCenters && Centroids.Num() > 0)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (int32 i = 0; i < Centroids.Num(); i++)
			{
				int64 CentroidPt = AddPoint(VCI, Centroids[i]);
				SetPointAttrib<int64>(VCI, Param.ClusterAttribName, CentroidPt, static_cast<int64>(i));
				SetPointAttrib<int64>(VCI, TEXT("centroid"), CentroidPt, 1);
			}
		});
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

bool UVexKitNodeAttribCluster::KMeansClustering(FVexKit_VexContext& Ctx, const FVexKitNodeAttribClusterParameter& Param, TArray<int64>& OutClusterIds, TArray<FVector>& OutCentroids)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	const int64 NumPoints = Ctx.GeoInput.Outputs[0].GetNumPoint();
	const int32 K = FMath::Min(Param.NumClusters, static_cast<int32>(NumPoints));
	if (K <= 0 || NumPoints == 0) return false;

	TArray<FVector> Points;
	Points.SetNum(NumPoints);
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { Points[VCI.SourceElem] = GetClusteringVector(VCI, VCI.SourceElem, Param); });
	Ctx.Reset();

	OutCentroids.SetNum(K);
	OutClusterIds.SetNum(NumPoints);
	FRandomStream Rand(Param.Seed);
	OutCentroids[0] = Points[Rand.RandRange(0, NumPoints - 1)];

	TArray<double> MinDist;
	MinDist.SetNum(NumPoints);
	for (int32 c = 1; c < K; c++)
	{
		double TotalDist = 0.0;
		for (int64 i = 0; i < NumPoints; i++)
		{
			double MinD = TNumericLimits<double>::Max();
			for (int32 j = 0; j < c; j++) MinD = FMath::Min(MinD, CalculateDistance(Points[i], OutCentroids[j], EVexKit_ClusterDistanceMetric::Euclidean));
			MinDist[i] = MinD * MinD;
			TotalDist += MinDist[i];
		}
		double RandVal = Rand.FRand() * TotalDist, CumDist = 0.0;
		int64 SelPt = 0;
		for (int64 i = 0; i < NumPoints; i++) { CumDist += MinDist[i]; if (CumDist >= RandVal) { SelPt = i; break; } }
		OutCentroids[c] = Points[SelPt];
	}

	TArray<FVector> NewCentroids;
	NewCentroids.SetNum(K);
	TArray<int64> ClusterCounts;
	ClusterCounts.SetNum(K);

	for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		for (int64 i = 0; i < NumPoints; i++)
		{
			double MinD = TNumericLimits<double>::Max();
			int64 BestC = 0;
			for (int32 j = 0; j < K; j++) { double D = CalculateDistance(Points[i], OutCentroids[j], EVexKit_ClusterDistanceMetric::Euclidean); if (D < MinD) { MinD = D; BestC = j; } }
			OutClusterIds[i] = BestC;
		}
		for (int32 j = 0; j < K; j++) { NewCentroids[j] = FVector::ZeroVector; ClusterCounts[j] = 0; }
		for (int64 i = 0; i < NumPoints; i++) { int64 C = OutClusterIds[i]; NewCentroids[C] += Points[i]; ClusterCounts[C]++; }
		double MaxShift = 0.0;
		for (int32 j = 0; j < K; j++) { if (ClusterCounts[j] > 0) { NewCentroids[j] /= static_cast<double>(ClusterCounts[j]); MaxShift = FMath::Max(MaxShift, CalculateDistance(OutCentroids[j], NewCentroids[j], EVexKit_ClusterDistanceMetric::Euclidean)); OutCentroids[j] = NewCentroids[j]; } }
		if (MaxShift < 0.0001) break;
	}
	return true;
}

double UVexKitNodeAttribCluster::CalculateDistance(const FVector& A, const FVector& B, EVexKit_ClusterDistanceMetric Metric)
{
	switch (Metric)
	{
	case EVexKit_ClusterDistanceMetric::Euclidean: return FVector::Dist(A, B);
	case EVexKit_ClusterDistanceMetric::Manhattan: return FMath::Abs(A.X - B.X) + FMath::Abs(A.Y - B.Y) + FMath::Abs(A.Z - B.Z);
	case EVexKit_ClusterDistanceMetric::Chebyshev: return FMath::Max3(FMath::Abs(A.X - B.X), FMath::Abs(A.Y - B.Y), FMath::Abs(A.Z - B.Z));
	default: return FVector::Dist(A, B);
	}
}

FVector UVexKitNodeAttribCluster::GetClusteringVector(FVexKit_VexContextInstance& VCI, int64 PtId, const FVexKitNodeAttribClusterParameter& Param)
{
	using namespace VexKit_Func::Attribute;
	if (Param.ControlAttributes.Num() == 0) return GetP(VCI, PtId);
	
	FVector Result = FVector::ZeroVector;
	for (const FVexKit_ClusterControlAttribute& CtrlAttr : Param.ControlAttributes)
	{
		FVector AttrVec = FVector::ZeroVector;
		if (CtrlAttr.AttributeName == TEXT("P")) AttrVec = GetP(VCI, PtId);
		else
		{
			FVexKit_Geo& Geo = VCI.Owner->GeoInput.Outputs[VCI.GeoHandle];
			FVexKit_Attribute* Attrib = Geo.GetAttrib(EVexKit_AttribOwner::POINT, FName(*CtrlAttr.AttributeName));
			if (Attrib)
			{
				if (Attrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec30) AttrVec = GetPointAttrib<FVector>(VCI, CtrlAttr.AttributeName, PtId);
				else if (Attrib->TypeTermBase == VexKit_Static::TypeTermBase::Float0) AttrVec = FVector(GetPointAttrib<double>(VCI, CtrlAttr.AttributeName, PtId), 0, 0);
				else if (Attrib->TypeTermBase == VexKit_Static::TypeTermBase::Int0) AttrVec = FVector(static_cast<double>(GetPointAttrib<int64>(VCI, CtrlAttr.AttributeName, PtId)), 0, 0);
			}
		}
		Result += AttrVec * CtrlAttr.Weight;
	}
	return Result;
}

int64 UVexKitNodeAttribCluster::UnionFind(TArray<int64>& Parent, int64 X)
{
	if (Parent[X] != X) Parent[X] = UnionFind(Parent, Parent[X]);
	return Parent[X];
}

void UVexKitNodeAttribCluster::UnionMerge(TArray<int64>& Parent, TArray<int64>& Rank, int64 X, int64 Y)
{
	int64 RootX = UnionFind(Parent, X), RootY = UnionFind(Parent, Y);
	if (RootX != RootY)
	{
		if (Rank[RootX] < Rank[RootY]) Parent[RootX] = RootY;
		else if (Rank[RootX] > Rank[RootY]) Parent[RootY] = RootX;
		else { Parent[RootY] = RootX; Rank[RootX]++; }
	}
}
