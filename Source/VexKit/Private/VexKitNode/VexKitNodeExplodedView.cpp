#include "VexKitNode/VexKitNodeExplodedView.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeExplodedView::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExplodedViewParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 计算全局中心和每个piece的中心
	FVector GlobalCenter = FVector::ZeroVector;
	TMap<int64, FVector> PieceCenters;
	TMap<int64, int64> PieceCounts;
	FVexKit_SpinLock Lock;
	int64 TotalCount = 0;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 Piece = GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT, *Param.PieceAttribute, VCI.SourceElem);
		FVector P = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		GlobalCenter += P;
		PieceCenters.FindOrAdd(Piece) += P;
		PieceCounts.FindOrAdd(Piece)++;
		TotalCount++;
	});
	Ctx.Reset();

	if (TotalCount == 0) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	GlobalCenter /= static_cast<double>(TotalCount);
	for (auto& Pair : PieceCenters)
		Pair.Value /= static_cast<double>(PieceCounts[Pair.Key]);

	FVector ExplosionCenter = Param.bUseCentroid ? GlobalCenter : Param.Center;

	// 移动每个piece
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 Piece = GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT, *Param.PieceAttribute, VCI.SourceElem);
		FVector PieceCenter = PieceCenters.FindRef(Piece);
		FVector Direction = PieceCenter - ExplosionCenter;
		FVector Offset = Direction * Param.Scale;
		SetP(VCI, VCI.SourceElem, GetP(VCI, VCI.SourceElem) + Offset);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
