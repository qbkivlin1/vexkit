#include "VexKitNode/VexKitNodeVolumeReduce.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeReduce::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeReduceParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集Volume PrimId和PrimBody
	TArray<TPair<FString, FVexKit_PrimVolume>> VolumePrims;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
			VolumePrims.Add(TPair<FString, FVexKit_PrimVolume>(VolName, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
	});
	Ctx.Reset();
	
	// 对每个Volume计算归约值
	TArray<TPair<FString, double>> Results;
	for (auto& [VolName, Vol] : VolumePrims)
	{
		// 读取所有density值
		TArray<double> Values;
		Vol.GetDensity_Batch(Values);
		if (Values.Num() == 0) continue;
		
		// 计算归约值
		double Result = 0.0;
		switch (Param.ReduceOp)
		{
		case EVexKit_VolumeReduceOp::Sum: for (double V : Values) Result += V; break;
		case EVexKit_VolumeReduceOp::Average: for (double V : Values) Result += V; Result /= Values.Num(); break;
		case EVexKit_VolumeReduceOp::Min: Result = Values[0]; for (double V : Values) Result = FMath::Min(Result, V); break;
		case EVexKit_VolumeReduceOp::Max: Result = Values[0]; for (double V : Values) Result = FMath::Max(Result, V); break;
		case EVexKit_VolumeReduceOp::SumSq: for (double V : Values) Result += V * V; break;
		case EVexKit_VolumeReduceOp::RMS: for (double V : Values) Result += V * V; Result = FMath::Sqrt(Result / Values.Num()); break;
		case EVexKit_VolumeReduceOp::Count: for (double V : Values) if (FMath::Abs(V) > SMALL_NUMBER) Result += 1.0; break;
		case EVexKit_VolumeReduceOp::Median:
			Values.Sort();
			Result = (Values.Num() % 2 == 0) ? (Values[Values.Num() / 2 - 1] + Values[Values.Num() / 2]) / 2.0 : Values[Values.Num() / 2];
			break;
		}
		
		Results.Add(TPair<FString, double>(VolName, Result));
	}
	
	// 创建detail属性
	if (Param.bCreateDetailAttrib && Results.Num() > 0)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			if (Results.Num() == 1)
				SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, Param.AttribName, 0LL, Results[0].Value);
			else
				for (const auto& R : Results)
					SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, FString::Printf(TEXT("%s_%s"), *Param.AttribName, *R.Key), 0LL, R.Value);
		});
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
