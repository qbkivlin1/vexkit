#include "VexKitNode/VexKitNodeDivide.h"
#include "VexKitFunctionLibrary.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeDivide::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeDivideParameter>();
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable {
		int64 PrimId = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimId);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;
		
		TArray<int64> IndicesGlobal = GetPrimPoints(VCI, PrimId);
		if (IndicesGlobal.Num() <= 3) return;
		
		TArray<FVector> PointsLocal; PointsLocal.SetNumZeroed(IndicesGlobal.Num());
		TArray<int64> IndicesLocal; IndicesLocal.SetNumZeroed(IndicesGlobal.Num());
		for (int32 I = 0, N = IndicesGlobal.Num(); I < N; I++) { IndicesLocal[I] = I; PointsLocal[I] = GetP(VCI, IndicesGlobal[I]); }
		
		TArray<int64> TriIndicesLocal;
		FVector PrimNormal;
		if (!VexKit_Utils::VexKit_Geometry::Triangulate(PointsLocal, IndicesLocal, PrimNormal, TriIndicesLocal)) return;
		
		TArray<int64> TriIndicesGlobal; TriIndicesGlobal.SetNumZeroed(TriIndicesLocal.Num());
		for (int32 I = 0, N = TriIndicesLocal.Num(); I < N; I++) TriIndicesGlobal[I] = IndicesGlobal[TriIndicesLocal[I]];
		
		if (TriIndicesGlobal.Num())
		{
			RemovePrim(VCI, PrimId, false);
			for (int32 I = 0, N = TriIndicesGlobal.Num(); I < N; I += 3)
				AddPrim(VCI, PrimType, {TriIndicesGlobal[I], TriIndicesGlobal[I+1], TriIndicesGlobal[I+2]});
		}
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
