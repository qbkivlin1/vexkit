#include "VexKitNode/VexKitNodeSplineProfile.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

TArray<FVector> UVexKitNodeSplineProfile::ExtractProfile(const TArray<FVector>& SurfacePoints, int32 NumU, int32 NumV, double U, bool bIsUProfile)
{
	TArray<FVector> Result;
	if (SurfacePoints.Num() != NumU * NumV || NumU < 2 || NumV < 2) return Result;

	if (bIsUProfile)
	{
		// 提取U方向的轮廓线（固定V，沿U方向）
		int32 VIndex = FMath::Clamp(FMath::RoundToInt(U * (NumV - 1)), 0, NumV - 1);
		for (int32 I = 0; I < NumU; I++)
			Result.Add(SurfacePoints[I * NumV + VIndex]);
	}
	else
	{
		// 提取V方向的轮廓线（固定U，沿V方向）
		int32 UIndex = FMath::Clamp(FMath::RoundToInt(U * (NumU - 1)), 0, NumU - 1);
		for (int32 I = 0; I < NumV; I++)
			Result.Add(SurfacePoints[UIndex * NumV + I]);
	}
	return Result;
}

TArray<FVector2D> UVexKitNodeSplineProfile::ProjectToParametric(const TArray<FVector>& Points3D, const FVector& Origin, const FVector& UAxis, const FVector& VAxis)
{
	TArray<FVector2D> Result;
	for (const FVector& P : Points3D)
	{
		FVector Local = P - Origin;
		Result.Add(FVector2D(Local | UAxis, Local | VAxis));
	}
	return Result;
}

bool UVexKitNodeSplineProfile::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineProfileParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	// 收集曲线（作为轮廓线处理）
	struct FProfileData { int64 PrimId; TArray<FVector> Points; bool bClosed; };
	TArray<FProfileData> Profiles;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FProfileData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); Profiles.Add(MoveTemp(Data));
	});

	if (Profiles.Num() == 0) { Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	if (Param.Operation == EVexKit_ProfileOperation::EXTRACT)
	{
		// 提取模式：将曲线投影到XY平面（参数化）或保持3D
		TArray<TArray<FVector>> ExtractedCurves;
		
		for (auto& Profile : Profiles)
		{
			if (Param.bParametricToXY)
			{
				// 计算最佳拟合平面
				FVector Center = FVector::ZeroVector;
				for (auto& P : Profile.Points) Center += P;
				if (Profile.Points.Num() > 0) Center /= Profile.Points.Num();
				
				// 使用PCA找主轴
				FVector UAxis = FVector::ForwardVector, VAxis = FVector::RightVector;
				if (Profile.Points.Num() >= 2)
				{
					UAxis = (Profile.Points.Last() - Profile.Points[0]).GetSafeNormal();
					if (UAxis.IsNearlyZero()) UAxis = FVector::ForwardVector;
					FVector Up = FVector::UpVector;
					if (FMath::Abs(UAxis | Up) > 0.99) Up = FVector::RightVector;
					VAxis = (UAxis ^ Up).GetSafeNormal();
				}
				
				// 投影到XY
				TArray<FVector> Projected;
				for (auto& P : Profile.Points)
				{
					FVector Local = P - Center;
					Projected.Add(FVector(Local | UAxis, Local | VAxis, 0.0));
				}
				ExtractedCurves.Add(Projected);
			}
			else
			{
				ExtractedCurves.Add(Profile.Points);
			}
		}

		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
			if (Param.bDeleteOriginalProfile)
				for (auto& P : Profiles) RemovePrim(VCI, P.PrimId);
			
			for (int32 I = 0; I < ExtractedCurves.Num(); I++)
			{
				auto& Curve = ExtractedCurves[I];
				if (Curve.Num() < 2) continue;
				TArray<int64> PtIds; for (auto& P : Curve) PtIds.Add(AddPoint(VCI, P));
				if (Profiles[I].bClosed && PtIds.Num() > 0) PtIds.Add(PtIds[0]);
				AddPrim(VCI, Profiles[I].bClosed ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, PtIds);
			}
		});
	}
	else // REMAP
	{
		// 重映射模式：调整曲线点的UV属性
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
			if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
			
			TArray<int64> PtIds = GetPrimPoints(VCI, VCI.SourceElem);
			if (PtIds.Num() == 0) return;
			
			// 确保UV属性存在
			if (GetPointAttribType(VCI, TEXT("uv")).Type == EVexKit_VarType::VOID) AddAttrib<FVector2D>(VCI, EVexKit_AttribOwner::POINT, TEXT("uv"), FVector2D::ZeroVector);
			
			for (int32 I = 0; I < PtIds.Num(); I++)
			{
				double T = PtIds.Num() > 1 ? static_cast<double>(I) / (PtIds.Num() - 1) : 0.0;
				double NewU = FMath::Lerp(Param.UMin, Param.UMax, T);
				double NewV = FMath::Lerp(Param.VMin, Param.VMax, T);
				SetPointAttrib(VCI, TEXT("uv"), PtIds[I], FVector2D(NewU, NewV));
			}
		});
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
