#include "VexKitNode/VexKitNodeAttribFade.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

double UVexKitNodeAttribFade::CalculateFadeFactor(double Distance, double FadeDistance, EVexKit_AttribFadeShape Shape)
{
	if(FadeDistance <= 0.0) return Distance <= 0.0 ? 0.0 : 1.0;
	double T = FMath::Clamp(Distance / FadeDistance, 0.0, 1.0);
	switch(Shape) {
	case EVexKit_AttribFadeShape::LINEAR: return T;
	case EVexKit_AttribFadeShape::EASE_IN: return T * T;
	case EVexKit_AttribFadeShape::EASE_OUT: return 1.0 - (1.0 - T) * (1.0 - T);
	case EVexKit_AttribFadeShape::EASE_BOTH: return T < 0.5 ? 2.0 * T * T : 1.0 - FMath::Pow(-2.0 * T + 2.0, 2.0) / 2.0;
	case EVexKit_AttribFadeShape::SMOOTH: return T * T * (3.0 - 2.0 * T);
	default: return T;
	}
}

bool UVexKitNodeAttribFade::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribFadeParameter>();

	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if(!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if(Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	FVexKit_Attribute* Attrib = OutGeo.GetAttrib(AttribOwner, FName(*Param.AttributeName));
	if(!Attrib) { InNode.Log += FString::Printf(TEXT("Attribute '%s' not found\n"), *Param.AttributeName); return false; }
	const FVexKit_TypeTermBase& TypeTermBase = Attrib->TypeTermBase;

	TSet<int64> BoundaryPoints, GroupPoints;
	int64 NumPoints = OutGeo.GetNumPoint(), NumPrims = OutGeo.GetNumPrim();

	if(GroupPatternDatas.Num() > 0) {
		EVexKit_AttribOwner GroupOwner = FVexKit_Geo::GetGroupOwnerFromAttribOwner(AttribOwner);
		for(const auto& PatternData : GroupPatternDatas) {
			if(PatternData.Type == EVexKit_GroupPatternType::GroupNamePattern) {
				Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
					int64 ElemNum = VCI.SourceElem;
					if(GetAttrib<int64>(VCI, GroupOwner, PatternData.LHS_Name, ElemNum) != 0) GroupPoints.Add(ElemNum);
				});
				Ctx.Reset();
			}
		}
	} else { for(int64 I = 0; I < OutGeo.GetNumElem(AttribOwner); I++) GroupPoints.Add(I); }

	if(AttribOwner == EVexKit_AttribOwner::POINT) {
		TArray<FVector> PointPositions;
		PointPositions.SetNum(NumPoints);
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { PointPositions[VCI.SourceElem] = GetP(VCI, VCI.SourceElem); });
		Ctx.Reset();

		TArray<TArray<int64>> PointNeighborPrims, PrimPointsList;
		PointNeighborPrims.SetNum(NumPoints);
		PrimPointsList.SetNum(NumPrims);
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) { PrimPointsList[VCI.SourceElem] = GetPrimPoints(VCI, VCI.SourceElem); });
		Ctx.Reset();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { PointNeighborPrims[VCI.SourceElem] = GetPointPrims(VCI, VCI.SourceElem); });
		Ctx.Reset();

		for(int64 PtId : GroupPoints) {
			bool bIsBoundary = false;
			for(int64 PrimId : PointNeighborPrims[PtId]) {
				if(PrimId >= NumPrims) continue;
				for(int64 NeighborPt : PrimPointsList[PrimId]) { if(NeighborPt != PtId && !GroupPoints.Contains(NeighborPt)) { bIsBoundary = true; break; } }
				if(bIsBoundary) break;
			}
			if(bIsBoundary) BoundaryPoints.Add(PtId);
		}
		if(BoundaryPoints.Num() == 0) BoundaryPoints = GroupPoints;

		TMap<int64, double> DistanceToEdge;
		for(int64 PtId : GroupPoints) {
			if(BoundaryPoints.Contains(PtId)) { DistanceToEdge.Add(PtId, 0.0); }
			else {
				FVector Pos = PointPositions[PtId];
				double MinDist = TNumericLimits<double>::Max();
				for(int64 BoundaryPt : BoundaryPoints) MinDist = FMath::Min(MinDist, FVector::Dist(Pos, PointPositions[BoundaryPt]));
				DistanceToEdge.Add(PtId, MinDist);
			}
		}

		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI) {
			int64 PtId = VCI.SourceElem;
			if(!GroupPoints.Contains(PtId)) return;
			double Distance = DistanceToEdge.FindRef(PtId);
			double FadeFactor = CalculateFadeFactor(Distance, Param.FadeDistance, Param.FadeShape);
			if(Param.FadeMode == EVexKit_AttribFadeMode::FADE_IN) FadeFactor = 1.0 - FadeFactor;

			if(TypeTermBase == VexKit_Static::TypeTermBase::Float0) SetPointAttrib<double>(VCI, Param.AttributeName, PtId, FMath::Lerp(GetPointAttrib<double>(VCI, Param.AttributeName, PtId), Param.TargetValue, FadeFactor));
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec20) SetPointAttrib<FVector2D>(VCI, Param.AttributeName, PtId, FMath::Lerp(GetPointAttrib<FVector2D>(VCI, Param.AttributeName, PtId), FVector2D(Param.TargetVector.X, Param.TargetVector.Y), FadeFactor));
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30) SetPointAttrib<FVector>(VCI, Param.AttributeName, PtId, FMath::Lerp(GetPointAttrib<FVector>(VCI, Param.AttributeName, PtId), Param.TargetVector, FadeFactor));
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec40) {
				FVector4 Curr = GetPointAttrib<FVector4>(VCI, Param.AttributeName, PtId);
				FVector4 Tgt(Param.TargetVector.X, Param.TargetVector.Y, Param.TargetVector.Z, 0.0);
				SetPointAttrib<FVector4>(VCI, Param.AttributeName, PtId, FVector4(FMath::Lerp(Curr.X, Tgt.X, FadeFactor), FMath::Lerp(Curr.Y, Tgt.Y, FadeFactor), FMath::Lerp(Curr.Z, Tgt.Z, FadeFactor), FMath::Lerp(Curr.W, Tgt.W, FadeFactor)));
			}
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0) SetPointAttrib<int64>(VCI, Param.AttributeName, PtId, static_cast<int64>(FMath::Lerp(static_cast<double>(GetPointAttrib<int64>(VCI, Param.AttributeName, PtId)), Param.TargetValue, FadeFactor)));
		});
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
