#include "VexKitNode/VexKitNodeVolumeBreak.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeBreak::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeBreakParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Break requires two inputs (Geometry + SDF Volume)\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 获取SDF Volume
	FVexKit_PrimVolume SDFVol;
	bool bFoundSDF = false;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (bFoundSDF) return;
		if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
		SDFVol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1);
		bFoundSDF = true;
	});
	Ctx.Reset();
	
	if (!bFoundSDF)
	{
		InNode.Log += TEXT("Error: No SDF volume found in second input\n");
		return false;
	}
	
	const FUintVector& Res = SDFVol.GetResolution();
	double VoxelSize = SDFVol.GetVoxelSize();
	FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
	
	// 采样SDF值的Lambda
	auto SampleSDF = [&](const FVector& WorldPos) -> double
	{
		FVector LocalPos = WorldPos + HalfSize;
		FVector VoxelPos = LocalPos / VoxelSize;
		uint32 X = FMath::Clamp(FMath::FloorToInt(VoxelPos.X), 0, (int32)Res.X - 1);
		uint32 Y = FMath::Clamp(FMath::FloorToInt(VoxelPos.Y), 0, (int32)Res.Y - 1);
		uint32 Z = FMath::Clamp(FMath::FloorToInt(VoxelPos.Z), 0, (int32)Res.Z - 1);
		return SDFVol.GetDensity(FUintVector(X, Y, Z));
	};
	
	// 收集点的SDF值
	TMap<int64, double> PointSDFValues;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector P = GetP(VCI, VCI.SourceElem);
		PointSDFValues.Add(VCI.SourceElem, SampleSDF(P));
	});
	Ctx.Reset();
	
	// 收集需要删除的Primitive
	TArray<int64> PrimsToRemove;
	TArray<int64> InsidePrims, OutsidePrims;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType == EVexKit_PrimitiveType::VOLUME) return; // 跳过Volume
		
		TArray<int64> PrimPtList = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPtList.IsEmpty()) return;
		
		// 计算Primitive的平均SDF值
		double AvgSDF = 0;
		for (int64 PtId : PrimPtList)
		{
			if (PointSDFValues.Contains(PtId))
				AvgSDF += PointSDFValues[PtId];
		}
		AvgSDF /= PrimPtList.Num();
		
		bool bInside = AvgSDF < 0;
		
		if (bInside)
			InsidePrims.Add(VCI.SourceElem);
		else
			OutsidePrims.Add(VCI.SourceElem);
		
		// 根据保留模式决定是否删除
		bool bShouldRemove = false;
		switch (Param.GeometryToKeep)
		{
		case EVexKit_VolumeBreakKeep::Inside:  bShouldRemove = !bInside; break;
		case EVexKit_VolumeBreakKeep::Outside: bShouldRemove = bInside; break;
		case EVexKit_VolumeBreakKeep::All:     bShouldRemove = false; break;
		}
		
		if (bShouldRemove)
			PrimsToRemove.Add(VCI.SourceElem);
	});
	Ctx.Reset();
	
	// 删除Primitive
	if (!PrimsToRemove.IsEmpty())
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (int64 PrimId : PrimsToRemove)
				RemovePrim(VCI, PrimId);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	// 创建组
	if (Param.bCreateGroups)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (int64 PrimId : InsidePrims)
			{
				if (PrimsToRemove.Contains(PrimId)) continue;
				SetPrimGroup(VCI, Param.InsideGroup, PrimId, 1);
			}
			for (int64 PrimId : OutsidePrims)
			{
				if (PrimsToRemove.Contains(PrimId)) continue;
				SetPrimGroup(VCI, Param.OutsideGroup, PrimId, 1);
			}
		});
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
