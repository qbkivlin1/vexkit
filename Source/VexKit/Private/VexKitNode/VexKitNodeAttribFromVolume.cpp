#include "VexKitNode/VexKitNodeAttribFromVolume.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribFromVolume::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribFromVolumeParameter>();

	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }
	if(InNode.GeoInput.Inputs.Num() < 2) { InNode.Log += TEXT("Second input (volume) is required\n"); return false; }

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if(!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if(Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& VolumeGeo = InNode.GeoInput.Inputs[1];
	if(Param.VolumePrimitive >= VolumeGeo.GetNumPrim()) { InNode.Log += FString::Printf(TEXT("Volume primitive %lld not found\n"), Param.VolumePrimitive); return false; }

	EVexKit_PrimitiveType PrimType = EVexKit_PrimitiveType::NONE;
	FVexKit_PrimVolume Volume;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		if(VCI.SourceElem == 0) { PrimType = GetPrimType(VCI, Param.VolumePrimitive, 1); Volume = GetPrimBody<FVexKit_PrimVolume>(VCI, Param.VolumePrimitive, 1); }
	});
	Ctx.Reset();

	if(PrimType != EVexKit_PrimitiveType::VOLUME) { InNode.Log += TEXT("Specified primitive is not a volume\n"); return false; }

	FUintVector Resolution = Volume.GetResolution();
	if(Resolution.X == 0 || Resolution.Y == 0 || Resolution.Z == 0) { InNode.Log += TEXT("Volume resolution is zero\n"); return false; }
	double VoxelSize = Volume.GetVoxelSize();
	if(VoxelSize <= 0.0) VoxelSize = 1.0;

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
		int64 ElemNum = VCI.SourceElem;
		FVector Position = Param.PositionAttribute == TEXT("P") ? GetP(VCI, ElemNum) : GetAttrib<FVector>(VCI, AttribOwner, Param.PositionAttribute, ElemNum);
		FVector VoxelPos = Position / VoxelSize;
		double SampledValue = 0.0;

		auto SampleLinear = [&]() {
			int32 X0 = FMath::Clamp(FMath::FloorToInt(VoxelPos.X), 0, (int32)Resolution.X - 1);
			int32 Y0 = FMath::Clamp(FMath::FloorToInt(VoxelPos.Y), 0, (int32)Resolution.Y - 1);
			int32 Z0 = FMath::Clamp(FMath::FloorToInt(VoxelPos.Z), 0, (int32)Resolution.Z - 1);
			int32 X1 = FMath::Clamp(X0 + 1, 0, (int32)Resolution.X - 1);
			int32 Y1 = FMath::Clamp(Y0 + 1, 0, (int32)Resolution.Y - 1);
			int32 Z1 = FMath::Clamp(Z0 + 1, 0, (int32)Resolution.Z - 1);
			double Xd = VoxelPos.X - X0, Yd = VoxelPos.Y - Y0, Zd = VoxelPos.Z - Z0;
			double V000 = Volume.GetDensity(FUintVector(X0, Y0, Z0)), V100 = Volume.GetDensity(FUintVector(X1, Y0, Z0));
			double V010 = Volume.GetDensity(FUintVector(X0, Y1, Z0)), V110 = Volume.GetDensity(FUintVector(X1, Y1, Z0));
			double V001 = Volume.GetDensity(FUintVector(X0, Y0, Z1)), V101 = Volume.GetDensity(FUintVector(X1, Y0, Z1));
			double V011 = Volume.GetDensity(FUintVector(X0, Y1, Z1)), V111 = Volume.GetDensity(FUintVector(X1, Y1, Z1));
			double V00 = FMath::Lerp(V000, V100, Xd), V10 = FMath::Lerp(V010, V110, Xd);
			double V01 = FMath::Lerp(V001, V101, Xd), V11 = FMath::Lerp(V011, V111, Xd);
			return FMath::Lerp(FMath::Lerp(V00, V10, Yd), FMath::Lerp(V01, V11, Yd), Zd);
		};

		switch(Param.SampleMode) {
		case EVexKit_VolumeSampleMode::NEAREST: {
			uint32 X = static_cast<uint32>(FMath::Clamp(FMath::RoundToInt(VoxelPos.X), 0, (int32)Resolution.X - 1));
			uint32 Y = static_cast<uint32>(FMath::Clamp(FMath::RoundToInt(VoxelPos.Y), 0, (int32)Resolution.Y - 1));
			uint32 Z = static_cast<uint32>(FMath::Clamp(FMath::RoundToInt(VoxelPos.Z), 0, (int32)Resolution.Z - 1));
			SampledValue = Volume.GetDensity(FUintVector(X, Y, Z));
		} break;
		case EVexKit_VolumeSampleMode::LINEAR:
		case EVexKit_VolumeSampleMode::CUBIC:
			SampledValue = SampleLinear();
			break;
		}

		SampledValue = SampledValue * Param.Scale + Param.Bias;
		if(Param.bClampToRange) SampledValue = FMath::Clamp(SampledValue, Param.MinValue, Param.MaxValue);
		SetAttrib<double>(VCI, AttribOwner, Param.AttributeName, ElemNum, SampledValue);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
