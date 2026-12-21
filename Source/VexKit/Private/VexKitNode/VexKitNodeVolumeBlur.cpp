#include "VexKitNode/VexKitNodeVolumeBlur.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeBlur::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeBlurParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集Volume PrimId和PrimBody
	TArray<TPair<int64, FVexKit_PrimVolume>> VolumePrims;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
			VolumePrims.Add(TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
	});
	Ctx.Reset();
	
	// 对每个Volume执行模糊
	for (auto& [PrimId, Vol] : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		
		// 计算体素半径
		FIntVector VoxelRad = Param.VoxelRadius;
		if (!Param.bUseVoxelRadius)
		{
			int32 R = FMath::Max(1, FMath::RoundToInt(Param.Radius / VoxelSize));
			VoxelRad = FIntVector(R, R, R);
		}
		
		// 多次模糊
		for (int32 Pass = 0; Pass < Param.Passes; Pass++)
		{
			// 读取原始值
			TArray<double> OriginalValues;
			Vol.GetDensity_Batch(OriginalValues);
			
			// 执行模糊
			Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				uint32 X = Idx % Res.X;
				uint32 Y = (Idx / Res.X) % Res.Y;
				uint32 Z = Idx / (Res.X * Res.Y);
				
				TArray<double> NeighborVals;
				for (int32 DZ = -VoxelRad.Z; DZ <= VoxelRad.Z; DZ++)
					for (int32 DY = -VoxelRad.Y; DY <= VoxelRad.Y; DY++)
						for (int32 DX = -VoxelRad.X; DX <= VoxelRad.X; DX++)
						{
							int32 NX = static_cast<int32>(X) + DX, NY = static_cast<int32>(Y) + DY, NZ = static_cast<int32>(Z) + DZ;
							if (NX < 0 || NX >= (int32)Res.X || NY < 0 || NY >= (int32)Res.Y || NZ < 0 || NZ >= (int32)Res.Z) continue;
							NeighborVals.Add(OriginalValues[NX + NY * Res.X + NZ * Res.X * Res.Y]);
						}
				
				if (NeighborVals.Num() == 0) return;
				
				double Result = 0.0;
				switch (Param.Reduction)
				{
				case EVexKit_VolumeBlurReduction::Average: for (double V : NeighborVals) Result += V; Result /= NeighborVals.Num(); break;
				case EVexKit_VolumeBlurReduction::Maximum: Result = -MAX_dbl; for (double V : NeighborVals) Result = FMath::Max(Result, V); break;
				case EVexKit_VolumeBlurReduction::Minimum: Result = MAX_dbl; for (double V : NeighborVals) Result = FMath::Min(Result, V); break;
				case EVexKit_VolumeBlurReduction::Median: NeighborVals.Sort(); Result = NeighborVals[NeighborVals.Num() / 2]; break;
				case EVexKit_VolumeBlurReduction::Sum: for (double V : NeighborVals) Result += V; break;
				}
				
				if (Param.bEnableBlending) Result = OriginalValues[Idx] * Param.OriginalBlendAmount + Result * Param.BlurredBlendAmount;
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
			});
		}
		
		// 写回PrimBody
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
