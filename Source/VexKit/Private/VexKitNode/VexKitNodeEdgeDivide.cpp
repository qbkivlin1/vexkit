#include "VexKitNode/VexKitNodeEdgeDivide.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEdgeDivide::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeDivideParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if(Param.Divisions < 1) { InNode.Log += TEXT("Error: Divisions must be at least 1\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if(!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	if(Param.Divisions == 1) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	FVexKit_SpinLock EdgeLock;
	TSet<FVexKit_Edge> EdgeSet;
	TMap<FVexKit_Edge, TArray<int64>> EdgeDividePointsMap;
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.GroupPatternDatas = Patterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;
		TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPoints.Num() < 2) return;
		bool bClose = PrimType == EVexKit_PrimitiveType::POLYGON;
		for (int32 I = 0, N = PrimPoints.Num(); I < N; I++) {
			int32 J = (I + 1) % N; if(J == 0 && !bClose) continue;
			UE::TScopeLock ScopeLock(EdgeLock); EdgeSet.Add(FVexKit_Edge(PrimPoints[I], PrimPoints[J]));
		}
	});
	Ctx.Commit(); InNode.FetchLog(Ctx);
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable {
		for (FVexKit_Edge& EdgeKey : EdgeSet) {
			FVector Pos0 = GetP(VCI, EdgeKey.PtNum0), Pos1 = GetP(VCI, EdgeKey.PtNum1);
			TArray<int64> EdgeDividePoints;
			for(int32 I = 1, N = Param.Divisions; I < N; I++) EdgeDividePoints.Add(AddPoint(VCI, FMath::Lerp(Pos0, Pos1, I / static_cast<double>(N))));
			EdgeDividePointsMap.Add(EdgeKey, EdgeDividePoints);
		}
	});
	Ctx.Commit(); InNode.FetchLog(Ctx);
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;
		TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPoints.Num() < 2) return;
		TArray<int64> NewPrimPoints;
		for (int32 I = 0, N = PrimPoints.Num(); I < N; I++) {
			NewPrimPoints.Add(PrimPoints[I]);
			FVexKit_Edge EdgeKey(PrimPoints[I], PrimPoints[(I + 1) % N]);
			if(EdgeDividePointsMap.Contains(EdgeKey)) { TArray<int64> EdgeDividePoints = EdgeDividePointsMap[EdgeKey]; if(EdgeKey.PtNum0 != PrimPoints[I]) Algo::Reverse(EdgeDividePoints); NewPrimPoints.Append(EdgeDividePoints); }
		}
		if(NewPrimPoints.Num() != PrimPoints.Num()) SetPrimPoints(VCI, VCI.SourceElem, NewPrimPoints);
	});
	Ctx.Commit(); InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
