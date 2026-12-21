#include "VexKitNode/VexKitNodeVolumeSDF.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeVolumeSDF::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeSDFParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	// 收集几何体边界和三角形
	FVector BoundsMin(MAX_dbl), BoundsMax(-MAX_dbl);
	struct FTriangle { FVector V0, V1, V2, Normal; };
	TArray<FTriangle> Triangles;
	FVexKit_SpinLock DataLock;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::POLYGON) return;
		TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPts.Num() < 3) return;
		
		TArray<FVector> Positions = GetP_Batch(VCI, PrimPts);
		for (int32 I = 1; I < Positions.Num() - 1; I++)
		{
			FTriangle Tri;
			Tri.V0 = Positions[0]; Tri.V1 = Positions[I]; Tri.V2 = Positions[I + 1];
			Tri.Normal = VexKit_Math::GetPrimNormal({Tri.V0, Tri.V1, Tri.V2});
			
			DataLock.Lock();
			Triangles.Add(Tri);
			BoundsMin = BoundsMin.ComponentMin(Tri.V0).ComponentMin(Tri.V1).ComponentMin(Tri.V2);
			BoundsMax = BoundsMax.ComponentMax(Tri.V0).ComponentMax(Tri.V1).ComponentMax(Tri.V2);
			DataLock.Unlock();
		}
	});
	Ctx.Reset();
	
	if (Triangles.Num() == 0)
	{
		InNode.Log += TEXT("Warning: No polygons found for SDF generation\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 添加padding并计算分辨率
	BoundsMin -= FVector(Param.Padding) * Param.VoxelSize;
	BoundsMax += FVector(Param.Padding) * Param.VoxelSize;
	FVector Size = BoundsMax - BoundsMin;
	FUintVector Resolution(
		FMath::Max(1u, static_cast<uint32>(FMath::CeilToInt(Size.X / Param.VoxelSize))),
		FMath::Max(1u, static_cast<uint32>(FMath::CeilToInt(Size.Y / Param.VoxelSize))),
		FMath::Max(1u, static_cast<uint32>(FMath::CeilToInt(Size.Z / Param.VoxelSize))));
	FVector Center = (BoundsMin + BoundsMax) * 0.5;
	FVector HalfSize = FVector(Resolution.X, Resolution.Y, Resolution.Z) * Param.VoxelSize * 0.5;
	
	// 创建SDF Volume
	FVexKit_PrimVolume Vol;
	Vol.SetResolution(Resolution);
	Vol.SetVoxelSize(Param.VoxelSize);
	
	Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
	{
		int64 Idx = VolVCI.SourceElem;
		uint32 X = Idx % Resolution.X;
		uint32 Y = (Idx / Resolution.X) % Resolution.Y;
		uint32 Z = Idx / (Resolution.X * Resolution.Y);
		
		// 计算体素世界坐标（相对于center）
		FVector Pos = Center + FVector(
			X * Param.VoxelSize - HalfSize.X + Param.VoxelSize * 0.5,
			Y * Param.VoxelSize - HalfSize.Y + Param.VoxelSize * 0.5,
			Z * Param.VoxelSize - HalfSize.Z + Param.VoxelSize * 0.5);
		
		// 计算到最近三角形的有符号距离
		double MinDist = MAX_dbl;
		double Sign = 1.0;
		for (const FTriangle& Tri : Triangles)
		{
			FVector ClosestPt = FMath::ClosestPointOnTriangleToPoint(Pos, Tri.V0, Tri.V1, Tri.V2);
			double Dist = FVector::Dist(Pos, ClosestPt);
			if (Dist < FMath::Abs(MinDist))
			{
				MinDist = Dist;
				Sign = FVector::DotProduct(Pos - ClosestPt, Tri.Normal) >= 0 ? 1.0 : -1.0;
			}
		}
		
		double SDFVal = MinDist * Sign;
		if (Param.bInvertSDF) SDFVal = -SDFVal;
		if (Param.MaxDistance > 0) SDFVal = FMath::Clamp(SDFVal, -Param.MaxDistance, Param.MaxDistance);
		
		SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, SDFVal);
	});
	
	// 添加Volume Primitive，PrimPoint作为center
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 CenterPtId = AddPoint(VCI, Center);
		int64 PrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {CenterPtId});
		SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol);
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimId, Param.Name);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
