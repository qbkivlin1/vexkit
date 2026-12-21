#include "VexKitNode/VexKitNodeVolumeMix.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeMix::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeMixParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Mix requires two inputs\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集第一个输入的Volume（包含PrimBody）
	TMap<FString, TPair<int64, FVexKit_PrimVolume>> SrcVolumes;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
			SrcVolumes.Add(VolName, TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
	});
	Ctx.Reset();
	
	// 收集第二个输入的Volume（包含PrimBody）
	TMap<FString, FVexKit_PrimVolume> MixVolumes;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 1);
		if (Param.MixGroup.IsEmpty() || VolName.Contains(Param.MixGroup))
			MixVolumes.Add(VolName, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1));
	});
	Ctx.Reset();
	
	// 对每个匹配的Volume对执行混合
	for (auto& [VolName, SrcPair] : SrcVolumes)
	{
		if (!MixVolumes.Contains(VolName)) continue;
		auto& [SrcPrimId, SrcVol] = SrcPair;
		FVexKit_PrimVolume& MixVol = MixVolumes[VolName];
		
		// 读取混合Volume的值
		TArray<double> MixValues;
		MixVol.GetDensity_Batch(MixValues);
		
		// 执行混合
		SrcVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			double SrcVal = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
			SrcVal = SrcVal * Param.DestPreMul + Param.DestPreAdd;
			
			double MixVal = (Idx < MixValues.Num()) ? MixValues[Idx] : 0.0;
			MixVal = MixVal * Param.SourcePreMul + Param.SourcePreAdd;
			
			double Result = SrcVal;
			switch (Param.MixMethod)
			{
			case EVexKit_VolumeMixMethod::Copy: Result = MixVal; break;
			case EVexKit_VolumeMixMethod::Add: Result = SrcVal + MixVal; break;
			case EVexKit_VolumeMixMethod::Subtract: Result = SrcVal - MixVal; break;
			case EVexKit_VolumeMixMethod::Multiply: Result = SrcVal * MixVal; break;
			case EVexKit_VolumeMixMethod::Divide: Result = FMath::IsNearlyZero(MixVal) ? SrcVal : SrcVal / MixVal; break;
			case EVexKit_VolumeMixMethod::Diff: Result = FMath::Abs(SrcVal - MixVal); break;
			case EVexKit_VolumeMixMethod::Maximum: Result = FMath::Max(SrcVal, MixVal); break;
			case EVexKit_VolumeMixMethod::Minimum: Result = FMath::Min(SrcVal, MixVal); break;
			case EVexKit_VolumeMixMethod::Blend: Result = FMath::Lerp(SrcVal, MixVal, Param.BlendAmount); break;
			}
			
			Result = Result * Param.PostMul + Param.PostAdd;
			if (Param.bClampMin) Result = FMath::Max(Result, Param.ClampMinValue);
			if (Param.bClampMax) Result = FMath::Min(Result, Param.ClampMaxValue);
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
		});
		
		// 写回PrimBody
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, SrcPrimId, SrcVol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
