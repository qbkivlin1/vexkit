#include "VexKitNode/VexKitNodeEdgeTransport.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeEdgeTransport::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeTransportParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 构建点邻接图
	TMap<int64, TSet<int64>> PointNeighbors;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		for (int32 I = 0; I < Pts.Num(); I++)
		{
			int32 Next = (I + 1) % Pts.Num();
			PointNeighbors.FindOrAdd(Pts[I]).Add(Pts[Next]);
			PointNeighbors.FindOrAdd(Pts[Next]).Add(Pts[I]);
		}
	});
	Ctx.Reset();

	// 读取原始属性值
	TMap<int64, double> OriginalValues;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		double Val = GetAttrib<double>(VCI, EVexKit_AttribOwner::POINT, *Param.AttributeName, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		OriginalValues.Add(VCI.SourceElem, Val);
	});
	Ctx.Reset();

	// 传输属性
	TMap<int64, double> NewValues = OriginalValues;
	for (int32 D = 0; D < Param.Distance; D++)
	{
		TMap<int64, double> TempValues;
		double DecayFactor = FMath::Pow(Param.Decay, D + 1);
		
		for (auto& Pair : PointNeighbors)
		{
			double MaxNeighborVal = OriginalValues.FindRef(Pair.Key);
			for (int64 Neighbor : Pair.Value)
				MaxNeighborVal = FMath::Max(MaxNeighborVal, OriginalValues.FindRef(Neighbor) * DecayFactor);
			TempValues.Add(Pair.Key, FMath::Max(NewValues.FindRef(Pair.Key), MaxNeighborVal));
		}
		NewValues = TempValues;
	}

	// 写入新值
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		double Val = NewValues.FindRef(VCI.SourceElem);
		SetPointAttrib(VCI, Param.AttributeName, VCI.SourceElem, Val);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
