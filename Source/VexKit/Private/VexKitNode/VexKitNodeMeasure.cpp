#include "VexKitNode/VexKitNodeMeasure.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeMeasure::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeMeasureParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	FVexKit_SpinLock DataLock;
	std::atomic<double> TotalValue{0.0};
	EVexKit_AttribOwner TargetOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	switch (Param.MeasureType) {
	case EVexKit_MeasureType::PERIMETER:
		if (TargetOwner == EVexKit_AttribOwner::PRIMITIVE) {
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
				TArray<FVector> Positions = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
				double Perimeter = 0.0;
				for (int32 I = 0; I < Positions.Num(); I++) Perimeter += FVector::Distance(Positions[I], Positions[(I + 1) % Positions.Num()]);
				SetPrimAttrib(VCI, Param.AttributeName, VCI.SourceElem, Perimeter);
				if (Param.bAccumulateToDetail) { double Exp = TotalValue.load(); while (!TotalValue.compare_exchange_weak(Exp, Exp + Perimeter)) {} }
			});
		} else if (TargetOwner == EVexKit_AttribOwner::POINT) {
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
				FVector Pos = GetP(VCI, VCI.SourceElem);
				double TotalEdgeLength = 0.0;
				for (int64 NeighborPt : GetPointNeighborPoints(VCI, VCI.SourceElem)) TotalEdgeLength += FVector::Distance(Pos, GetP(VCI, NeighborPt));
				SetPointAttrib(VCI, Param.AttributeName, VCI.SourceElem, TotalEdgeLength * 0.5);
			});
		}
		break;
	case EVexKit_MeasureType::AREA:
		if (TargetOwner == EVexKit_AttribOwner::PRIMITIVE) {
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
				double Area = VexKit_Math::GetPrimArea(GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem)));
				SetPrimAttrib(VCI, Param.AttributeName, VCI.SourceElem, Area);
				if (Param.bAccumulateToDetail) { double Exp = TotalValue.load(); while (!TotalValue.compare_exchange_weak(Exp, Exp + Area)) {} }
			});
		} else if (TargetOwner == EVexKit_AttribOwner::POINT) {
			TMap<int64, double> PointAreas; FVexKit_SpinLock AreaLock;
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
				TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
				double AreaPerPoint = VexKit_Math::GetPrimArea(GetP_Batch(VCI, PrimPoints)) / PrimPoints.Num();
				UE::TScopeLock ScopeLock(AreaLock); for (int64 Pt : PrimPoints) PointAreas.FindOrAdd(Pt) += AreaPerPoint;
			});
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { SetPointAttrib(VCI, Param.AttributeName, VCI.SourceElem, PointAreas.FindRef(VCI.SourceElem)); });
		}
		break;
	case EVexKit_MeasureType::VOLUME:
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			TArray<FVector> Positions = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
			if (Positions.Num() < 3) return;
			double PrimVolume = 0.0;
			for (int32 I = 1; I < Positions.Num() - 1; I++) PrimVolume += FVector::DotProduct(Positions[0], FVector::CrossProduct(Positions[I], Positions[I + 1])) / 6.0;
			if (TargetOwner == EVexKit_AttribOwner::PRIMITIVE) SetPrimAttrib(VCI, Param.AttributeName, VCI.SourceElem, FMath::Abs(PrimVolume));
			double Exp = TotalValue.load(); while (!TotalValue.compare_exchange_weak(Exp, Exp + PrimVolume)) {}
		});
		if (Param.bAccumulateToDetail) TotalValue.store(FMath::Abs(TotalValue.load()));
		break;
	case EVexKit_MeasureType::CURVATURE:
		if (TargetOwner != EVexKit_AttribOwner::POINT) { InNode.Log += TEXT("Curvature measurement only supports Point attribute class\n"); return false; }
		{
			TMap<int64, FVector> PointNormals; TMap<int64, double> PointAreas; FVexKit_SpinLock NormalLock;
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
				TArray<int64> PrimPoints = GetPrimPoints(VCI, VCI.SourceElem);
				TArray<FVector> Positions = GetP_Batch(VCI, PrimPoints);
				FVector Normal = VexKit_Math::GetPrimNormal(Positions); double Area = VexKit_Math::GetPrimArea(Positions);
				UE::TScopeLock ScopeLock(NormalLock); for (int64 Pt : PrimPoints) { PointNormals.FindOrAdd(Pt) += Normal * Area; PointAreas.FindOrAdd(Pt) += Area; }
			});
			for (auto& Pair : PointNormals) Pair.Value.Normalize();

			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
				int64 PtId = VCI.SourceElem;
				FVector* NormalPtr = PointNormals.Find(PtId);
				if (!NormalPtr) { SetPointAttrib(VCI, Param.AttributeName, PtId, 0.0); return; }
				FVector Normal = *NormalPtr, Pos = GetP(VCI, PtId);
				TArray<int64> Neighbors = GetPointNeighborPoints(VCI, PtId);
				if (Neighbors.Num() < 2) { SetPointAttrib(VCI, Param.AttributeName, PtId, 0.0); return; }

				double Curvature = 0.0;
				if (Param.CurvatureType == EVexKit_CurvatureType::MEAN || Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL1 || Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL2) {
					FVector Laplacian = FVector::ZeroVector; double TotalWeight = 0.0;
					for (int64 NeighborPt : Neighbors) { FVector Edge = GetP(VCI, NeighborPt) - Pos; double Weight = 1.0 / FMath::Max(Edge.Size(), SMALL_NUMBER); Laplacian += Edge * Weight; TotalWeight += Weight; }
					if (TotalWeight > SMALL_NUMBER) { Laplacian /= TotalWeight; Curvature = 0.5 * FMath::Abs(FVector::DotProduct(Laplacian, Normal)); }
				}
				if (Param.CurvatureType == EVexKit_CurvatureType::GAUSSIAN || Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL1 || Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL2) {
					double AngleSum = 0.0;
					for (int32 I = 0; I < Neighbors.Num(); I++) {
						FVector V1 = (GetP(VCI, Neighbors[I]) - Pos).GetSafeNormal();
						FVector V2 = (GetP(VCI, Neighbors[(I + 1) % Neighbors.Num()]) - Pos).GetSafeNormal();
						AngleSum += FMath::Acos(FMath::Clamp(FVector::DotProduct(V1, V2), -1.0, 1.0));
					}
					double GaussCurv = (2.0 * PI - AngleSum) / FMath::Max(PointAreas.FindRef(PtId), SMALL_NUMBER);
					if (Param.CurvatureType == EVexKit_CurvatureType::GAUSSIAN) Curvature = GaussCurv;
					else if (Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL1 || Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL2) {
						double Disc = Curvature * Curvature - GaussCurv;
						double SqrtDisc = Disc > 0 ? FMath::Sqrt(Disc) : 0.0;
						Curvature = (Param.CurvatureType == EVexKit_CurvatureType::PRINCIPAL1) ? Curvature + SqrtDisc : Curvature - SqrtDisc;
					}
				}
				SetPointAttrib(VCI, Param.AttributeName, PtId, Curvature);
			});
		}
		break;
	}

	Ctx.Commit();
	if (Param.bAccumulateToDetail && !Param.DetailAttributeName.IsEmpty()) {
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib(VCI, Param.DetailAttributeName, 0, TotalValue.load()); });
		Ctx.Commit();
	}
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
