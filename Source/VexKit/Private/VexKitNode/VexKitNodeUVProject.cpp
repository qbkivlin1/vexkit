// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeUVProject.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeUVProject::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const FVexKitNodeUVProjectParameter& Parameter = InNode.Parameter.Get<FVexKitNodeUVProjectParameter>();

	if (Parameter.UVAttributeName.IsEmpty())
	{
		InNode.Log += TEXT("UV attribute name cannot be empty\n");
		return false;
	}

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Parameter.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if (Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVector BoundsMin = FVector(MAX_dbl, MAX_dbl, MAX_dbl);
	FVector BoundsMax = FVector(-MAX_dbl, -MAX_dbl, -MAX_dbl);
	FVector Center = Parameter.Center;
	FVexKit_SpinLock BoundsLock;

	if (Parameter.bInitializeFromBounds)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			FVector Pos = GetP(VCI, VCI.SourceElem);
			BoundsLock.Lock();
			BoundsMin.X = FMath::Min(BoundsMin.X, Pos.X);
			BoundsMin.Y = FMath::Min(BoundsMin.Y, Pos.Y);
			BoundsMin.Z = FMath::Min(BoundsMin.Z, Pos.Z);
			BoundsMax.X = FMath::Max(BoundsMax.X, Pos.X);
			BoundsMax.Y = FMath::Max(BoundsMax.Y, Pos.Y);
			BoundsMax.Z = FMath::Max(BoundsMax.Z, Pos.Z);
			BoundsLock.Unlock();
		});
		Center = (BoundsMin + BoundsMax) * 0.5;
	}

	FMatrix RotMatrix = FRotationMatrix(Parameter.Rotation);
	FMatrix InvRotMatrix = RotMatrix.Inverse();
	EVexKit_AttribOwner TargetOwner = static_cast<EVexKit_AttribOwner>(Parameter.AttributeClass);

	if (TargetOwner == EVexKit_AttribOwner::VERTEX)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 VtxNum = VCI.SourceElem;
			int64 PtNum = GetVertexPoint(VCI, VtxNum);
			FVector Pos = GetP(VCI, PtNum);

			FVector2D UV;
			switch (Parameter.ProjectionType)
			{
			case EVexKit_UVProjectionType::PLANAR:
				UV = ProjectPlanar(Pos, Center, InvRotMatrix, Parameter.Scale, Parameter.ProjectionAxis);
				break;
			case EVexKit_UVProjectionType::CYLINDRICAL:
				UV = ProjectCylindrical(Pos, Center, InvRotMatrix, Parameter.Scale, Parameter.ProjectionAxis);
				break;
			case EVexKit_UVProjectionType::SPHERICAL:
				UV = ProjectSpherical(Pos, Center, InvRotMatrix, Parameter.Scale);
				break;
			case EVexKit_UVProjectionType::CUBIC:
				UV = ProjectCubic(Pos, Center, InvRotMatrix, Parameter.Scale);
				break;
			}

			// 应用UV调整
			UV = UV * Parameter.UVScale + Parameter.UVOffset;

			SetVertexAttrib(VCI, Parameter.UVAttributeName, VtxNum, UV);
		});
	}
	else if (TargetOwner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PtNum = VCI.SourceElem;
			FVector Pos = GetP(VCI, PtNum);

			FVector2D UV;
			switch (Parameter.ProjectionType)
			{
			case EVexKit_UVProjectionType::PLANAR:
				UV = ProjectPlanar(Pos, Center, InvRotMatrix, Parameter.Scale, Parameter.ProjectionAxis);
				break;
			case EVexKit_UVProjectionType::CYLINDRICAL:
				UV = ProjectCylindrical(Pos, Center, InvRotMatrix, Parameter.Scale, Parameter.ProjectionAxis);
				break;
			case EVexKit_UVProjectionType::SPHERICAL:
				UV = ProjectSpherical(Pos, Center, InvRotMatrix, Parameter.Scale);
				break;
			case EVexKit_UVProjectionType::CUBIC:
				UV = ProjectCubic(Pos, Center, InvRotMatrix, Parameter.Scale);
				break;
			}

			// 应用UV调整
			UV = UV * Parameter.UVScale + Parameter.UVOffset;

			SetPointAttrib(VCI, Parameter.UVAttributeName, PtNum, UV);
		});
	}
	else
	{
		InNode.Log += TEXT("UV projection only supports Vertex or Point attribute class\n");
		return false;
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

FVector2D UVexKitNodeUVProject::ProjectPlanar(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale, EVexKit_UVProjectionAxis Axis)
{
	// 将位置变换到投影空间
	FVector LocalPos = InvRotMatrix.TransformPosition(Pos - Center);
	
	// 应用缩放
	LocalPos.X /= FMath::Max(Scale.X, SMALL_NUMBER);
	LocalPos.Y /= FMath::Max(Scale.Y, SMALL_NUMBER);
	LocalPos.Z /= FMath::Max(Scale.Z, SMALL_NUMBER);

	FVector2D UV;
	switch (Axis)
	{
	case EVexKit_UVProjectionAxis::X_AXIS:
		UV = FVector2D(LocalPos.Y + 0.5, LocalPos.Z + 0.5);
		break;
	case EVexKit_UVProjectionAxis::Y_AXIS:
		UV = FVector2D(LocalPos.X + 0.5, LocalPos.Z + 0.5);
		break;
	case EVexKit_UVProjectionAxis::Z_AXIS:
	default:
		UV = FVector2D(LocalPos.X + 0.5, LocalPos.Y + 0.5);
		break;
	}

	return UV;
}

FVector2D UVexKitNodeUVProject::ProjectCylindrical(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale, EVexKit_UVProjectionAxis Axis)
{
	// 将位置变换到投影空间
	FVector LocalPos = InvRotMatrix.TransformPosition(Pos - Center);
	
	// 应用缩放
	LocalPos.X /= FMath::Max(Scale.X, SMALL_NUMBER);
	LocalPos.Y /= FMath::Max(Scale.Y, SMALL_NUMBER);
	LocalPos.Z /= FMath::Max(Scale.Z, SMALL_NUMBER);

	FVector2D UV;
	double Angle, Height;

	switch (Axis)
	{
	case EVexKit_UVProjectionAxis::X_AXIS:
		Angle = FMath::Atan2(LocalPos.Z, LocalPos.Y);
		Height = LocalPos.X;
		break;
	case EVexKit_UVProjectionAxis::Y_AXIS:
		Angle = FMath::Atan2(LocalPos.X, LocalPos.Z);
		Height = LocalPos.Y;
		break;
	case EVexKit_UVProjectionAxis::Z_AXIS:
	default:
		Angle = FMath::Atan2(LocalPos.Y, LocalPos.X);
		Height = LocalPos.Z;
		break;
	}

	// 将角度映射到 [0, 1]
	UV.X = (Angle + PI) / (2.0 * PI);
	UV.Y = Height + 0.5;

	return UV;
}

FVector2D UVexKitNodeUVProject::ProjectSpherical(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale)
{
	// 将位置变换到投影空间
	FVector LocalPos = InvRotMatrix.TransformPosition(Pos - Center);
	
	// 应用缩放
	LocalPos.X /= FMath::Max(Scale.X, SMALL_NUMBER);
	LocalPos.Y /= FMath::Max(Scale.Y, SMALL_NUMBER);
	LocalPos.Z /= FMath::Max(Scale.Z, SMALL_NUMBER);

	// 归一化
	double Length = LocalPos.Size();
	if (Length > SMALL_NUMBER)
	{
		LocalPos /= Length;
	}

	// 球形投影：经度和纬度
	double Longitude = FMath::Atan2(LocalPos.Y, LocalPos.X);
	double Latitude = FMath::Asin(FMath::Clamp(LocalPos.Z, -1.0, 1.0));

	FVector2D UV;
	UV.X = (Longitude + PI) / (2.0 * PI);
	UV.Y = (Latitude + PI / 2.0) / PI;

	return UV;
}

FVector2D UVexKitNodeUVProject::ProjectCubic(const FVector& Pos, const FVector& Center, const FMatrix& InvRotMatrix, const FVector& Scale)
{
	// 将位置变换到投影空间
	FVector LocalPos = InvRotMatrix.TransformPosition(Pos - Center);
	
	// 应用缩放
	LocalPos.X /= FMath::Max(Scale.X, SMALL_NUMBER);
	LocalPos.Y /= FMath::Max(Scale.Y, SMALL_NUMBER);
	LocalPos.Z /= FMath::Max(Scale.Z, SMALL_NUMBER);

	// 确定主轴（绝对值最大的分量）
	double AbsX = FMath::Abs(LocalPos.X);
	double AbsY = FMath::Abs(LocalPos.Y);
	double AbsZ = FMath::Abs(LocalPos.Z);

	FVector2D UV;

	if (AbsX >= AbsY && AbsX >= AbsZ)
	{
		// X轴为主轴
		double Sign = LocalPos.X > 0 ? 1.0 : -1.0;
		UV.X = (LocalPos.Y / AbsX * Sign + 1.0) * 0.5;
		UV.Y = (LocalPos.Z / AbsX + 1.0) * 0.5;
	}
	else if (AbsY >= AbsX && AbsY >= AbsZ)
	{
		// Y轴为主轴
		double Sign = LocalPos.Y > 0 ? 1.0 : -1.0;
		UV.X = (LocalPos.X / AbsY * Sign + 1.0) * 0.5;
		UV.Y = (LocalPos.Z / AbsY + 1.0) * 0.5;
	}
	else
	{
		// Z轴为主轴
		double Sign = LocalPos.Z > 0 ? 1.0 : -1.0;
		UV.X = (LocalPos.X / AbsZ * Sign + 1.0) * 0.5;
		UV.Y = (LocalPos.Y / AbsZ + 1.0) * 0.5;
	}

	return UV;
}
