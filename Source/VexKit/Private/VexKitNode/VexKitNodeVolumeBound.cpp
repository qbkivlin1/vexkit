#include "VexKitNode/VexKitNodeVolumeBound.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeBound::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeBoundParameter>();
	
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
	
	// 计算所有Volume的边界
	FVector GlobalMin(MAX_dbl), GlobalMax(-MAX_dbl);
	for (FVexKit_PrimVolume& Vol : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		
		FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
		FVector VolMin = -HalfSize;
		FVector VolMax = HalfSize;
		
		GlobalMin = GlobalMin.ComponentMin(VolMin);
		GlobalMax = GlobalMax.ComponentMax(VolMax);
	}
	
	if (GlobalMin.X > GlobalMax.X)
	{
		InNode.Log += TEXT("Warning: No volumes found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 应用padding
	GlobalMin -= Param.Padding;
	GlobalMax += Param.Padding;
	
	// 创建包围盒
	if (Param.bCreateBox)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 P0 = AddPoint(VCI, FVector(GlobalMin.X, GlobalMin.Y, GlobalMin.Z));
			int64 P1 = AddPoint(VCI, FVector(GlobalMax.X, GlobalMin.Y, GlobalMin.Z));
			int64 P2 = AddPoint(VCI, FVector(GlobalMax.X, GlobalMax.Y, GlobalMin.Z));
			int64 P3 = AddPoint(VCI, FVector(GlobalMin.X, GlobalMax.Y, GlobalMin.Z));
			int64 P4 = AddPoint(VCI, FVector(GlobalMin.X, GlobalMin.Y, GlobalMax.Z));
			int64 P5 = AddPoint(VCI, FVector(GlobalMax.X, GlobalMin.Y, GlobalMax.Z));
			int64 P6 = AddPoint(VCI, FVector(GlobalMax.X, GlobalMax.Y, GlobalMax.Z));
			int64 P7 = AddPoint(VCI, FVector(GlobalMin.X, GlobalMax.Y, GlobalMax.Z));
			
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P0, P3, P2, P1});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P4, P5, P6, P7});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P0, P1, P5, P4});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P2, P3, P7, P6});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P0, P4, P7, P3});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {P1, P2, P6, P5});
		});
		Ctx.Commit();
	}
	
	// 设置detail属性
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, TEXT("bound_min"), 0LL, GlobalMin);
		SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, TEXT("bound_max"), 0LL, GlobalMax);
		SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, TEXT("bound_size"), 0LL, GlobalMax - GlobalMin);
		SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, TEXT("bound_center"), 0LL, (GlobalMin + GlobalMax) * 0.5);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
