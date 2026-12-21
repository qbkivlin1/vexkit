#include "VexKitNode/VexKitNodeVolumeFeather.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeFeather::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeFeatherParameter>();
	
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
	
	// 对每个Volume执行羽化
	for (auto& [PrimId, Vol] : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		
		// 计算每体素的最大变化量
		double MaxChangePerVoxel = 0.0;
		switch (Param.FeatherMode)
		{
		case EVexKit_VolumeFeatherMode::ChangePerDistance:
			MaxChangePerVoxel = Param.FeatherValue * VoxelSize;
			break;
		case EVexKit_VolumeFeatherMode::ChangePerVoxel:
			MaxChangePerVoxel = Param.FeatherValue;
			break;
		case EVexKit_VolumeFeatherMode::DistanceForUnitChange:
			MaxChangePerVoxel = (Param.FeatherValue > SMALL_NUMBER) ? VoxelSize / Param.FeatherValue : 1.0;
			break;
		case EVexKit_VolumeFeatherMode::VoxelsForUnitChange:
			MaxChangePerVoxel = (Param.FeatherValue > SMALL_NUMBER) ? 1.0 / Param.FeatherValue : 1.0;
			break;
		}
		
		// 迭代羽化
		for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
		{
			TArray<double> OriginalValues;
			Vol.GetDensity_Batch(OriginalValues);
			
			Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				uint32 X = Idx % Res.X;
				uint32 Y = (Idx / Res.X) % Res.Y;
				uint32 Z = Idx / (Res.X * Res.Y);
				
				double CurVal = OriginalValues[Idx];
				double TargetVal = CurVal;
				
				// 检查6个相邻体素
				static const int32 DX[] = {-1, 1, 0, 0, 0, 0};
				static const int32 DY[] = {0, 0, -1, 1, 0, 0};
				static const int32 DZ[] = {0, 0, 0, 0, -1, 1};
				
				for (int32 I = 0; I < 6; I++)
				{
					int32 NX = static_cast<int32>(X) + DX[I];
					int32 NY = static_cast<int32>(Y) + DY[I];
					int32 NZ = static_cast<int32>(Z) + DZ[I];
					if (NX < 0 || NX >= (int32)Res.X || NY < 0 || NY >= (int32)Res.Y || NZ < 0 || NZ >= (int32)Res.Z) continue;
					
					double NeighborVal = OriginalValues[NX + NY * Res.X + NZ * Res.X * Res.Y];
					
					if (Param.bFeatherFromHighToLow)
					{
						// 限制从高到低的下降速率 - 当前值不能比邻居低太多
						double MinAllowed = NeighborVal - MaxChangePerVoxel;
						TargetVal = FMath::Max(TargetVal, MinAllowed);
					}
					else
					{
						// 限制从低到高的上升速率 - 当前值不能比邻居高太多
						double MaxAllowed = NeighborVal + MaxChangePerVoxel;
						TargetVal = FMath::Min(TargetVal, MaxAllowed);
					}
				}
				
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, TargetVal);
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
