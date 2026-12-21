#include "VexKitNode/VexKitNodeCircle.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeCircle::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCircleParameter>();

	if (Param.Divisions < 3)
	{
		InNode.Log = TEXT("Circle node requires at least 3 divisions");
		return true;
	}

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();

	// 构建变换矩阵
	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);
	const double ScaledRadiusX = Param.RadiusX * Param.UniformScale;
	const double ScaledRadiusY = Param.RadiusY * Param.UniformScale;

	// 根据Orientation确定平面坐标映射
	auto MapToPlane = [&](double X, double Y) -> FVector {
		FVector Pos;
		switch (Param.Orientation) {
			case EVexKitCircleOrientation::XY: Pos = FVector(X, Y, 0); break;
			case EVexKitCircleOrientation::XZ: Pos = FVector(X, 0, Y); break;
			case EVexKitCircleOrientation::YZ: Pos = FVector(0, X, Y); break;
		}
		return Pos;
	};
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts;
		
		double StartRad = FMath::DegreesToRadians(Param.ArcAngleStart);
		double EndRad = FMath::DegreesToRadians(Param.ArcAngleEnd);
		bool bFullCircle = (Param.ArcType == EVexKitCircleArcType::Closed);
		
		int32 NumPts = bFullCircle ? Param.Divisions : Param.Divisions + 1;
		double ArcRange = bFullCircle ? 2.0 * PI : (EndRad - StartRad);
		
		for (int32 I = 0; I < NumPts; I++)
		{
			double T = I / static_cast<double>(Param.Divisions);
			double Rad = bFullCircle ? (T * 2.0 * PI) : (StartRad + T * ArcRange);
			// Reverse翻转方向
			if (Param.bReverse) Rad = -Rad;
			FVector Pos = MapToPlane(FMath::Cos(Rad) * ScaledRadiusX, FMath::Sin(Rad) * ScaledRadiusY);
			Pts.Push(AddPoint(VCI, Transform.TransformPosition(Pos)));
		}

		if (Param.PrimitiveType == EVexKitCirclePrimType::Points) return;

		EVexKit_PrimitiveType PrimType = (Param.PrimitiveType == EVexKitCirclePrimType::Bezier) ? EVexKit_PrimitiveType::BEZIER : EVexKit_PrimitiveType::POLYGON;
		bool bIsBezier = (Param.PrimitiveType == EVexKitCirclePrimType::Bezier);

		auto SetOrderIfBezier = [&](int64 PrimId) {
			if (bIsBezier) SetPrimAttrib(VCI, TEXT("order"), PrimId, static_cast<int64>(Param.Order));
		};

		switch (Param.ArcType)
		{
		case EVexKitCircleArcType::Closed:
			SetOrderIfBezier(AddPrim(VCI, PrimType, Pts));
			break;
		case EVexKitCircleArcType::OpenArc:
			SetOrderIfBezier(AddPrim(VCI, bIsBezier ? EVexKit_PrimitiveType::BEZIER : EVexKit_PrimitiveType::POLYLINE, Pts));
			break;
		case EVexKitCircleArcType::ClosedArc:
			Pts.Add(Pts[0]);
			SetOrderIfBezier(AddPrim(VCI, bIsBezier ? EVexKit_PrimitiveType::BEZIER : EVexKit_PrimitiveType::POLYLINE, Pts));
			break;
		case EVexKitCircleArcType::SlicedArc:
			{
				int64 CenterPt = AddPoint(VCI, Transform.TransformPosition(MapToPlane(0, 0)));
				TArray<int64> SlicePts;
				SlicePts.Add(CenterPt);
				SlicePts.Append(Pts);
				SlicePts.Add(CenterPt);
				SetOrderIfBezier(AddPrim(VCI, PrimType, SlicePts));
			}
			break;
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
