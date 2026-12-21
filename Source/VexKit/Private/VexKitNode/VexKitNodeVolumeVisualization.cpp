#include "VexKitNode/VexKitNodeVolumeVisualization.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeVisualization::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeVisualizationParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集Volume并设置可视化属性
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (!Param.VolumeGroup.IsEmpty() && !VolName.Contains(Param.VolumeGroup)) return;
		
		int64 PrimId = VCI.SourceElem;
		
		// 设置可视化属性到Primitive上
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_mode"), PrimId, (int64)Param.VisMode);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_density_field"), PrimId, Param.DensityField);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_density_min"), PrimId, Param.DensityMin);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_density_max"), PrimId, Param.DensityMax);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_density_scale"), PrimId, Param.DensityScale);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_shadow_scale"), PrimId, Param.ShadowScale);
		
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_diffuse_field"), PrimId, Param.DiffuseField);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_exposed_color"), PrimId, FVector(Param.ExposedColor.R, Param.ExposedColor.G, Param.ExposedColor.B));
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_occluded_color"), PrimId, FVector(Param.OccludedColor.R, Param.OccludedColor.G, Param.OccludedColor.B));
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_ambient_shadow_scale"), PrimId, Param.AmbientShadowScale);
		
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_emission_field"), PrimId, Param.EmissionField);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_emission_scale"), PrimId, Param.EmissionScale);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_emission_color_field"), PrimId, Param.EmissionColorField);
		
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_color_ramp"), PrimId, (int64)Param.ColorRamp);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_ramp_color_low"), PrimId, FVector(Param.RampColorLow.R, Param.RampColorLow.G, Param.RampColorLow.B));
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_ramp_color_high"), PrimId, FVector(Param.RampColorHigh.R, Param.RampColorHigh.G, Param.RampColorHigh.B));
		
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_max_res"), PrimId, (int64)Param.MaxVisRes);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_ambient_map_size"), PrimId, (int64)Param.AmbientMapSize);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("vis_ambient_step_rate"), PrimId, Param.AmbientStepRate);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
