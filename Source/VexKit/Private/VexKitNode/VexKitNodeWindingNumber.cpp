#include "VexKitNode/VexKitNodeWindingNumber.h"
#include "VexKitFunctionLibrary.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeWindingNumber::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeWindingNumberParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if(Param.AttributeName.IsEmpty()) { Ctx.Log += TEXT("错误：属性名称不能为空\n"); InNode.FetchLog(Ctx); return false; }

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		if(GetPrimType(VCI, PrimIndex) != EVexKit_PrimitiveType::POLYGON) return;
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() < 3) return;
		TArray<FVector> PointPositions = GetP_Batch(VCI, PrimPoints);
		double PrimWindingNumber = VexKit_Math::WindingNumber(PointPositions, Param.CenterPoint);
		SetGlobalAttrib(VCI, Param.AttributeName, 0, PrimWindingNumber, EVexKit_GeoMode::ADD);
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
