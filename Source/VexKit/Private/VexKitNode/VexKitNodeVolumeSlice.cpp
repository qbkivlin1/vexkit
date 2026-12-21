#include "VexKitNode/VexKitNodeVolumeSlice.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeSlice::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeSliceParameter>();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	
	// 收集Volume PrimId和PrimBody
	TArray<FVexKit_PrimVolume> VolumePrims;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
			VolumePrims.Add(GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem));
	});
	Ctx.Reset();
	
	// 对每个Volume创建切片
	for (FVexKit_PrimVolume& Vol : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		
		// 计算切片索引和维度
		int32 SliceIdx = 0;
		int32 Dim1 = 0, Dim2 = 0;
		FVector Axis1, Axis2;
		FVector SliceOrigin = FVector::ZeroVector;
		
		switch (Param.SliceAxis)
		{
		case EVexKit_VolumeSliceAxis::X:
			SliceIdx = FMath::Clamp(static_cast<int32>(Param.SlicePosition / VoxelSize + static_cast<int32>(Res.X) * 0.5), 0, static_cast<int32>(Res.X) - 1);
			Dim1 = Res.Y; Dim2 = Res.Z;
			Axis1 = FVector(0, VoxelSize, 0); Axis2 = FVector(0, 0, VoxelSize);
			SliceOrigin = FVector(SliceIdx * VoxelSize - static_cast<int32>(Res.X) * VoxelSize * 0.5, -static_cast<int32>(Res.Y) * VoxelSize * 0.5, -static_cast<int32>(Res.Z) * VoxelSize * 0.5);
			break;
		case EVexKit_VolumeSliceAxis::Y:
			SliceIdx = FMath::Clamp(static_cast<int32>(Param.SlicePosition / VoxelSize + static_cast<int32>(Res.Y) * 0.5), 0, static_cast<int32>(Res.Y) - 1);
			Dim1 = Res.X; Dim2 = Res.Z;
			Axis1 = FVector(VoxelSize, 0, 0); Axis2 = FVector(0, 0, VoxelSize);
			SliceOrigin = FVector(-static_cast<int32>(Res.X) * VoxelSize * 0.5, SliceIdx * VoxelSize - static_cast<int32>(Res.Y) * VoxelSize * 0.5, -static_cast<int32>(Res.Z) * VoxelSize * 0.5);
			break;
		case EVexKit_VolumeSliceAxis::Z:
			SliceIdx = FMath::Clamp(static_cast<int32>(Param.SlicePosition / VoxelSize + static_cast<int32>(Res.Z) * 0.5), 0, static_cast<int32>(Res.Z) - 1);
			Dim1 = Res.X; Dim2 = Res.Y;
			Axis1 = FVector(VoxelSize, 0, 0); Axis2 = FVector(0, VoxelSize, 0);
			SliceOrigin = FVector(-static_cast<int32>(Res.X) * VoxelSize * 0.5, -static_cast<int32>(Res.Y) * VoxelSize * 0.5, SliceIdx * VoxelSize - static_cast<int32>(Res.Z) * VoxelSize * 0.5);
			break;
		}
		
		if (!Param.bCreateMesh) continue;
		
		// 读取切片数据并找值范围
		TArray<double> SliceValues;
		SliceValues.SetNum(Dim1 * Dim2);
		double MinVal = MAX_dbl, MaxVal = -MAX_dbl;
		
		for (int32 J = 0; J < Dim2; J++)
		{
			for (int32 I = 0; I < Dim1; I++)
			{
				FUintVector Coord;
				switch (Param.SliceAxis)
				{
				case EVexKit_VolumeSliceAxis::X: Coord = FUintVector(SliceIdx, I, J); break;
				case EVexKit_VolumeSliceAxis::Y: Coord = FUintVector(I, SliceIdx, J); break;
				case EVexKit_VolumeSliceAxis::Z: Coord = FUintVector(I, J, SliceIdx); break;
				}
				double Val = Vol.GetDensity(Coord);
				SliceValues[I + J * Dim1] = Val;
				MinVal = FMath::Min(MinVal, Val);
				MaxVal = FMath::Max(MaxVal, Val);
			}
		}
		double Range = (MaxVal - MinVal > SMALL_NUMBER) ? MaxVal - MinVal : 1.0;
		
		// 创建网格
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			// 创建点
			TArray<int64> PointIds;
			PointIds.SetNum((Dim1 + 1) * (Dim2 + 1));
			for (int32 J = 0; J <= Dim2; J++)
			{
				for (int32 I = 0; I <= Dim1; I++)
				{
					FVector Pos = SliceOrigin + Axis1 * I + Axis2 * J;
					PointIds[I + J * (Dim1 + 1)] = AddPoint(VCI, Pos);
				}
			}
			
			// 创建四边形
			for (int32 J = 0; J < Dim2; J++)
			{
				for (int32 I = 0; I < Dim1; I++)
				{
					int64 P0 = PointIds[I + J * (Dim1 + 1)];
					int64 P1 = PointIds[I + 1 + J * (Dim1 + 1)];
					int64 P2 = PointIds[I + 1 + (J + 1) * (Dim1 + 1)];
					int64 P3 = PointIds[I + (J + 1) * (Dim1 + 1)];
					int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P0, P1, P2, P3});
					
					if (Param.bCreateColorAttrib)
					{
						double Val = SliceValues[I + J * Dim1];
						double Normalized = (Val - MinVal) / Range;
						// 热力图颜色
						FVector Color;
						if (Normalized < 0.25) Color = FVector(0, Normalized * 4, 1);
						else if (Normalized < 0.5) Color = FVector(0, 1, 1 - (Normalized - 0.25) * 4);
						else if (Normalized < 0.75) Color = FVector((Normalized - 0.5) * 4, 1, 0);
						else Color = FVector(1, 1 - (Normalized - 0.75) * 4, 0);
						SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("Cd"), NewPrimId, Color);
					}
				}
			}
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
