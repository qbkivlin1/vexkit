#include "VexKitNode/VexKitNodeConnectAdjacentPieces.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeConnectAdjacentPieces::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeConnectAdjacentPiecesParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集每个piece的质心
	TMap<int64, TArray<FVector>> PiecePoints;
	TMap<int64, FVector> PieceCentroids;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 Piece = GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT, *Param.PieceAttribute, VCI.SourceElem);
		FVector P = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		PiecePoints.FindOrAdd(Piece).Add(P);
	});
	Ctx.Reset();

	// 计算质心
	for (auto& Pair : PiecePoints)
	{
		FVector Sum = FVector::ZeroVector;
		for (const FVector& P : Pair.Value) Sum += P;
		PieceCentroids.Add(Pair.Key, Sum / Pair.Value.Num());
	}

	// 找到相邻的pieces并创建连接线
	TArray<TPair<int64, int64>> Connections;
	TArray<int64> PieceIds;
	for (auto& Pair : PieceCentroids) PieceIds.Add(Pair.Key);

	double DistSq = Param.SearchDistance * Param.SearchDistance;
	TMap<int64, int32> ConnectionCount;

	for (int32 I = 0; I < PieceIds.Num(); I++)
	{
		TArray<TPair<double, int64>> Candidates;
		for (int32 J = I + 1; J < PieceIds.Num(); J++)
		{
			double D = FVector::DistSquared(PieceCentroids[PieceIds[I]], PieceCentroids[PieceIds[J]]);
			if (D <= DistSq) Candidates.Add({D, PieceIds[J]});
		}
		Candidates.Sort([](const auto& A, const auto& B) { return A.Key < B.Key; });
		
		int32 Added = 0;
		for (const auto& C : Candidates)
		{
			if (ConnectionCount.FindRef(PieceIds[I]) >= Param.MaxConnections) break;
			if (ConnectionCount.FindRef(C.Value) >= Param.MaxConnections) continue;
			Connections.Add({PieceIds[I], C.Value});
			ConnectionCount.FindOrAdd(PieceIds[I])++;
			ConnectionCount.FindOrAdd(C.Value)++;
			if (++Added >= Param.MaxConnections) break;
		}
	}

	// 创建连接线
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (const auto& Conn : Connections)
		{
			FVector P0 = PieceCentroids[Conn.Key];
			FVector P1 = PieceCentroids[Conn.Value];
			int64 Pt0 = AddPoint(VCI, P0);
			int64 Pt1 = AddPoint(VCI, P1);
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {Pt0, Pt1});
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
