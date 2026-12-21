#include "VexKitNode/VexKitNodeVolume.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolume::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeParameter>();
	
	if (Param.Resolution.X <= 0 || Param.Resolution.Y <= 0 || Param.Resolution.Z <= 0)
	{
		InNode.Log += TEXT("Error: Resolution must be greater than 0\n");
		return false;
	}
	
	// 创建PrimVolume
	FVexKit_PrimVolume Vol;
	Vol.SetResolution(FUintVector(Param.Resolution.X, Param.Resolution.Y, Param.Resolution.Z));
	Vol.SetVoxelSize(Param.VoxelSize);
	
	// 通过VolumeWrangle设置density
	Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
	{
		SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Param.InitialValue);
	});
	
	// 创建输出Geo，添加Volume Primitive并SetPrimBody
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 创建PrimPoint作为center
		int64 CenterPtId = AddPoint(VCI, Param.Center);
		int64 PrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {CenterPtId});
		SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimId, Param.Name);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
