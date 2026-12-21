#include "VexKitNode/VexKitNodeVolumeStamp.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeStamp::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeStampParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Stamp requires two inputs (Volume + Stamp geometry)\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集印章点
	TArray<FVector> StampPoints;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { StampPoints.Add(GetP(VCI, VCI.SourceElem, 1)); });
	Ctx.Reset();
	
	if (StampPoints.IsEmpty())
	{
		InNode.Log += TEXT("Warning: No stamp points found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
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
	
	// 对每个Volume执行印章
	for (auto& [PrimId, Vol] : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
		double MaxDist = Param.FalloffDistance > 0 ? Param.FalloffDistance : VoxelSize * 0.5;
		int32 Radius = FMath::CeilToInt(MaxDist / VoxelSize) + 1;
		
		// 预计算每个体素受影响的值
		TMap<int64, double> AffectedVoxels;
		for (const FVector& StampPt : StampPoints)
		{
			FVector LocalPt = StampPt + HalfSize;
			FIntVector CenterIdx(FMath::FloorToInt(LocalPt.X / VoxelSize), FMath::FloorToInt(LocalPt.Y / VoxelSize), FMath::FloorToInt(LocalPt.Z / VoxelSize));
			
			for (int32 DZ = -Radius; DZ <= Radius; DZ++)
				for (int32 DY = -Radius; DY <= Radius; DY++)
					for (int32 DX = -Radius; DX <= Radius; DX++)
					{
						FIntVector VoxelIdx = CenterIdx + FIntVector(DX, DY, DZ);
						if (VoxelIdx.X < 0 || VoxelIdx.X >= (int32)Res.X || VoxelIdx.Y < 0 || VoxelIdx.Y >= (int32)Res.Y || VoxelIdx.Z < 0 || VoxelIdx.Z >= (int32)Res.Z) continue;
						
						FVector VoxelCenter = FVector(VoxelIdx.X + 0.5, VoxelIdx.Y + 0.5, VoxelIdx.Z + 0.5) * VoxelSize - HalfSize;
						double Dist = (VoxelCenter - StampPt).Size();
						if (Dist > MaxDist) continue;
						
						double Falloff = Param.FalloffDistance > 0 ? 1.0 - (Dist / MaxDist) : 1.0;
						double Value = Param.StampValue * Falloff;
						int64 LinearIdx = VoxelIdx.X + VoxelIdx.Y * Res.X + VoxelIdx.Z * Res.X * Res.Y;
						
						if (!AffectedVoxels.Contains(LinearIdx)) AffectedVoxels.Add(LinearIdx, Value);
						else
						{
							double& Existing = AffectedVoxels[LinearIdx];
							switch (Param.StampMode)
							{
							case EVexKit_VolumeStampMode::Replace: Existing = Value; break;
							case EVexKit_VolumeStampMode::Add: Existing += Value; break;
							case EVexKit_VolumeStampMode::Max: Existing = FMath::Max(Existing, Value); break;
							case EVexKit_VolumeStampMode::Min: Existing = FMath::Min(Existing, Value); break;
							case EVexKit_VolumeStampMode::Multiply: Existing *= Value; break;
							}
						}
					}
		}
		
		// 通过VolumeWrangle应用印章
		Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			if (!AffectedVoxels.Contains(Idx)) return;
			
			double OldVal = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
			double StampVal = AffectedVoxels[Idx];
			double NewVal = OldVal;
			
			switch (Param.StampMode)
			{
			case EVexKit_VolumeStampMode::Replace: NewVal = StampVal; break;
			case EVexKit_VolumeStampMode::Add: NewVal = OldVal + StampVal; break;
			case EVexKit_VolumeStampMode::Max: NewVal = FMath::Max(OldVal, StampVal); break;
			case EVexKit_VolumeStampMode::Min: NewVal = FMath::Min(OldVal, StampVal); break;
			case EVexKit_VolumeStampMode::Multiply: NewVal = OldVal * StampVal; break;
			}
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, NewVal);
		});
		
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
