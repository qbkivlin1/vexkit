#include "VexKitNode/VexKitNodeSplineTrim.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

double UVexKitNodeSplineTrim::GetWindingNumber2D(const TArray<FVector2D>& Polygon, const FVector2D& Point)
{
	double WindingNumber = 0.0;
	for (int32 I = 0; I < Polygon.Num(); I++)
	{
		const FVector2D& P1 = Polygon[I];
		const FVector2D& P2 = Polygon[(I + 1) % Polygon.Num()];
		
		if (P1.Y <= Point.Y)
		{
			if (P2.Y > Point.Y)
			{
				double Cross = (P2.X - P1.X) * (Point.Y - P1.Y) - (Point.X - P1.X) * (P2.Y - P1.Y);
				if (Cross > 0) WindingNumber += 1.0;
			}
		}
		else
		{
			if (P2.Y <= Point.Y)
			{
				double Cross = (P2.X - P1.X) * (Point.Y - P1.Y) - (Point.X - P1.X) * (P2.Y - P1.Y);
				if (Cross < 0) WindingNumber -= 1.0;
			}
		}
	}
	return WindingNumber;
}

TArray<FVector> UVexKitNodeSplineTrim::ProjectToPlane(const TArray<FVector>& Points, const FVector& PlaneOrigin, const FVector& PlaneNormal)
{
	TArray<FVector> Result;
	for (const FVector& P : Points)
	{
		double Dist = (P - PlaneOrigin) | PlaneNormal;
		Result.Add(P - PlaneNormal * Dist);
	}
	return Result;
}

bool UVexKitNodeSplineTrim::IsPointInsideProfile(const FVector& Point, const TArray<FVector>& Profile, const FVector& Normal)
{
	if (Profile.Num() < 3) return false;
	
	// 计算轮廓中心
	FVector Center = FVector::ZeroVector;
	for (auto& P : Profile) Center += P;
	Center /= Profile.Num();
	
	// 建立局部坐标系
	FVector UAxis = (Profile[0] - Center).GetSafeNormal();
	if (UAxis.IsNearlyZero()) UAxis = FVector::ForwardVector;
	FVector VAxis = (Normal ^ UAxis).GetSafeNormal();
	
	// 投影到2D
	TArray<FVector2D> Profile2D;
	for (auto& P : Profile)
	{
		FVector Local = P - Center;
		Profile2D.Add(FVector2D(Local | UAxis, Local | VAxis));
	}
	
	FVector LocalPoint = Point - Center;
	FVector2D Point2D(LocalPoint | UAxis, LocalPoint | VAxis);
	
	double Winding = GetWindingNumber2D(Profile2D, Point2D);
	return FMath::Abs(Winding) > 0.5;
}

bool UVexKitNodeSplineTrim::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineTrimParameter>();

	TArray<FVexKit_GroupPatternData> SurfacePatterns, ProfilePatterns;
	if (!ParseGroup(Param.SurfaceGroup, SurfacePatterns, InNode.Log)) return false;
	ParseGroup(Param.ProfileGroup, ProfilePatterns, InNode.Log);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集曲面和轮廓线
	struct FSurfaceData { int64 PrimId; TArray<FVector> Points; FVector Normal; };
	struct FProfileData { int64 PrimId; TArray<FVector> Points; bool bClosed; };
	TArray<FSurfaceData> Surfaces;
	TArray<FProfileData> Profiles;
	FVexKit_SpinLock Lock;

	Ctx.GroupPatternDatas = SurfacePatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;
		FSurfaceData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		if (Data.Points.Num() >= 3)
		{
			Data.Normal = ((Data.Points[1] - Data.Points[0]) ^ (Data.Points[2] - Data.Points[0])).GetSafeNormal();
			UE::TScopeLock ScopeLock(Lock); Surfaces.Add(MoveTemp(Data));
		}
	});

	Ctx.GroupPatternDatas = ProfilePatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem, 1);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FProfileData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem, 1), 1);
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem, 1);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); Profiles.Add(MoveTemp(Data));
	});

	if (Surfaces.Num() == 0 || Profiles.Num() == 0)
	{
		Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true;
	}

	// 确定要删除的面
	TSet<int64> PrimsToRemove;
	
	for (auto& Surface : Surfaces)
	{
		// 计算面中心
		FVector Center = FVector::ZeroVector;
		for (auto& P : Surface.Points) Center += P;
		if (Surface.Points.Num() > 0) Center /= Surface.Points.Num();
		
		// 检查是否在任意轮廓内
		bool bInsideAny = false;
		for (auto& Profile : Profiles)
		{
			// 将轮廓投影到曲面平面
			TArray<FVector> ProjectedProfile = ProjectToPlane(Profile.Points, Center, Surface.Normal);
			if (IsPointInsideProfile(Center, ProjectedProfile, Surface.Normal))
			{
				bInsideAny = true;
				break;
			}
		}
		
		bool bKeep = false;
		switch (Param.Operation)
		{
		case EVexKit_TrimOperation::KEEP_OUTSIDE: bKeep = !bInsideAny; break;
		case EVexKit_TrimOperation::KEEP_INSIDE: bKeep = bInsideAny; break;
		case EVexKit_TrimOperation::KEEP_NATURAL:
			// 根据轮廓方向判断
			bKeep = !bInsideAny; // 简化实现
			break;
		case EVexKit_TrimOperation::UNTRIM: bKeep = true; break;
		}
		
		if (!bKeep) PrimsToRemove.Add(Surface.PrimId);
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (int64 PrimId : PrimsToRemove) RemovePrim(VCI, PrimId);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
