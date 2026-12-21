#include "VexKitNode/VexKitNodeVolumeResize.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeResize::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeResizeParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 获取参考边界
	FVector RefMin, RefMax;
	if (InNode.GeoInput.Inputs.Num() >= 2)
	{
		RefMin = FVector(MAX_dbl); RefMax = FVector(-MAX_dbl);
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			FVector Pos = GetP(VCI, VCI.SourceElem, 1);
			RefMin = RefMin.ComponentMin(Pos);
			RefMax = RefMax.ComponentMax(Pos);
		});
		Ctx.Reset();
	}
	else
	{
		RefMin = Param.Center - Param.Size * 0.5;
		RefMax = Param.Center + Param.Size * 0.5;
	}
	
	// 收集Volume信息（包含PrimBody）
	struct FVolumeInfo { FString Name; int64 PrimId; FVexKit_PrimVolume Vol; TArray<double> Values; };
	TArray<FVolumeInfo> Volumes;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (!Param.SourceGroup.IsEmpty() && !VolName.Contains(Param.SourceGroup)) return;
		
		FVolumeInfo Info;
		Info.Name = VolName;
		Info.PrimId = VCI.SourceElem;
		Info.Vol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem);
		Volumes.Add(Info);
	});
	Ctx.Reset();
	
	// 获取每个Volume的数据
	for (FVolumeInfo& Info : Volumes)
	{
		if (!Param.bKeepData) continue;
		Info.Vol.GetDensity_Batch(Info.Values);
	}
	
	// 对每个Volume执行resize
	for (const FVolumeInfo& OldInfo : Volumes)
	{
		const FUintVector& OldRes = OldInfo.Vol.GetResolution();
		double OldVoxelSize = const_cast<FVexKit_PrimVolume&>(OldInfo.Vol).GetVoxelSize();
		
		// 计算旧边界
		FVector OldHalfSize(OldRes.X * OldVoxelSize * 0.5, OldRes.Y * OldVoxelSize * 0.5, OldRes.Z * OldVoxelSize * 0.5);
		FVector OldMin = -OldHalfSize, OldMax = OldHalfSize;
		
		// 计算新边界
		FVector NewMin, NewMax;
		switch (Param.CombineMode)
		{
		case EVexKit_VolumeResizeCombineMode::Replace: NewMin = RefMin; NewMax = RefMax; break;
		case EVexKit_VolumeResizeCombineMode::Intersect: NewMin = OldMin.ComponentMax(RefMin); NewMax = OldMax.ComponentMin(RefMax); break;
		case EVexKit_VolumeResizeCombineMode::Union: NewMin = OldMin.ComponentMin(RefMin); NewMax = OldMax.ComponentMax(RefMax); break;
		}
		
		NewMin -= FVector(Param.VoxelPadding) * OldVoxelSize;
		NewMax += FVector(Param.VoxelPadding) * OldVoxelSize;
		
		FVector NewSize = NewMax - NewMin;
		FUintVector NewRes(FMath::Max(1u, static_cast<uint32>(NewSize.X / OldVoxelSize)),
			FMath::Max(1u, static_cast<uint32>(NewSize.Y / OldVoxelSize)),
			FMath::Max(1u, static_cast<uint32>(NewSize.Z / OldVoxelSize)));
		
		if (Param.bLimitResolution)
		{
			NewRes.X = FMath::Min(NewRes.X, (uint32)Param.MaxResolution.X);
			NewRes.Y = FMath::Min(NewRes.Y, (uint32)Param.MaxResolution.Y);
			NewRes.Z = FMath::Min(NewRes.Z, (uint32)Param.MaxResolution.Z);
		}
		
		// 删除旧Volume
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { RemovePrim(VCI, OldInfo.PrimId, true); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		
		// 创建新Volume
		FVexKit_PrimVolume NewVol;
		NewVol.SetResolution(NewRes);
		NewVol.SetVoxelSize(OldVoxelSize);
		
		if (Param.bKeepData)
		{
			NewVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				uint32 X = Idx % NewRes.X, Y = (Idx / NewRes.X) % NewRes.Y, Z = Idx / (NewRes.X * NewRes.Y);
				
				FVector NewPos = NewMin + FVector(X + 0.5, Y + 0.5, Z + 0.5) * OldVoxelSize;
				FVector LocalPos = NewPos - OldMin;
				FIntVector OldIdx(FMath::FloorToInt(LocalPos.X / OldVoxelSize), FMath::FloorToInt(LocalPos.Y / OldVoxelSize), FMath::FloorToInt(LocalPos.Z / OldVoxelSize));
				
				double Val = 0.0;
				if (OldIdx.X >= 0 && OldIdx.X < (int32)OldRes.X && OldIdx.Y >= 0 && OldIdx.Y < (int32)OldRes.Y && OldIdx.Z >= 0 && OldIdx.Z < (int32)OldRes.Z)
				{
					int32 LinearIdx = OldIdx.X + OldIdx.Y * OldRes.X + OldIdx.Z * OldRes.X * OldRes.Y;
					if (LinearIdx >= 0 && LinearIdx < OldInfo.Values.Num()) Val = OldInfo.Values[LinearIdx];
				}
				
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Val);
			});
		}
		
		// 添加新Volume Primitive
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {});
			SetPrimBody<FVexKit_PrimVolume>(VCI, NewPrimId, NewVol);
			SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), NewPrimId, OldInfo.Name);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
