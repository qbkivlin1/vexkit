#include "VexKitNode/VexKitNodeExtractTransform.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeExtractTransform::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtractTransformParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVector Sum = FVector::ZeroVector;
	FVector Min = FVector(TNumericLimits<double>::Max());
	FVector Max = FVector(TNumericLimits<double>::Lowest());
	int64 Count = 0;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		FVector P = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		Sum += P;
		Min = Min.ComponentMin(P);
		Max = Max.ComponentMax(P);
		Count++;
	});
	Ctx.Reset();

	if (Count == 0) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	FVector Centroid = Sum / static_cast<double>(Count);
	FVector Size = Max - Min;

	// 写入detail属性
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (Param.bExtractPosition)
		{
			SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, *(Param.AttributePrefix + TEXT("P")), 0LL, Centroid);
			SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, *(Param.AttributePrefix + TEXT("min")), 0LL, Min);
			SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, *(Param.AttributePrefix + TEXT("max")), 0LL, Max);
		}
		if (Param.bExtractSize)
			SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, *(Param.AttributePrefix + TEXT("size")), 0LL, Size);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
