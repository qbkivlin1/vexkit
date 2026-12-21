#include "VexKitNode/VexKitNodeVolumeMerge.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeMerge::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeMergeParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集第一个输入的基础Volume（包含PrimBody）
	TMap<FString, TPair<int64, FVexKit_PrimVolume>> BaseVolumes;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
			BaseVolumes.Add(VolName, TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
	});
	Ctx.Reset();
	
	// 收集第二个输入的合并Volume（包含PrimBody）
	TArray<TPair<FString, FVexKit_PrimVolume>> MergeVolumes;
	if (InNode.GeoInput.Inputs.Num() >= 2)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
			FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 1);
			if (Param.MergeGroup.IsEmpty() || VolName.Contains(Param.MergeGroup))
				MergeVolumes.Add(TPair<FString, FVexKit_PrimVolume>(VolName, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1)));
		});
		Ctx.Reset();
	}
	
	// 对每个基础Volume执行合并
	for (auto& [VolName, BasePair] : BaseVolumes)
	{
		auto& [BasePrimId, BaseVol] = BasePair;
		
		// 收集所有要合并的Volume
		TArray<FVexKit_PrimVolume> MergeVols;
		for (auto& MergePair : MergeVolumes)
			if (MergePair.Key == VolName) MergeVols.Add(MergePair.Value);
		if (MergeVols.Num() == 0) continue;
		
		// 读取所有合并Volume的值
		TArray<TArray<double>> MergeValuesArrays;
		for (FVexKit_PrimVolume& MergeVol : MergeVols)
		{
			TArray<double> MergeValues;
			MergeVol.GetDensity_Batch(MergeValues);
			MergeValuesArrays.Add(MoveTemp(MergeValues));
		}
		
		// 执行合并
		BaseVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			double BaseVal = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
			BaseVal = BaseVal * Param.DestPreMul + Param.DestPreAdd;
			
			double Result = BaseVal;
			for (const TArray<double>& MergeValues : MergeValuesArrays)
			{
				double MergeVal = (Idx < MergeValues.Num()) ? MergeValues[Idx] : 0.0;
				MergeVal = MergeVal * Param.SourcePreMul + Param.SourcePreAdd;
				
				switch (Param.MergeMethod)
				{
				case EVexKit_VolumeMergeMethod::Copy: Result = MergeVal; break;
				case EVexKit_VolumeMergeMethod::Add: Result += MergeVal; break;
				case EVexKit_VolumeMergeMethod::Multiply: Result *= MergeVal; break;
				case EVexKit_VolumeMergeMethod::Maximum: Result = FMath::Max(Result, MergeVal); break;
				case EVexKit_VolumeMergeMethod::Minimum: Result = FMath::Min(Result, MergeVal); break;
				case EVexKit_VolumeMergeMethod::Average: Result = (Result + MergeVal) / 2.0; break;
				}
			}
			
			Result = Result * Param.PostMul + Param.PostAdd;
			if (Param.bClampMin) Result = FMath::Max(Result, Param.ClampMinValue);
			if (Param.bClampMax) Result = FMath::Min(Result, Param.ClampMaxValue);
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
		});
		
		// 写回PrimBody
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, BasePrimId, BaseVol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
