#include "VexKitNode/VexKitNodePolySpline.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

TArray<FVector> UVexKitNodePolySpline::EvaluateSpline(const TArray<FVector>& Points, EVexKit_SplineType Type, int32 Divisions, bool bClosed, double Tension)
{
	using namespace VexKit_Utils;
	
	TArray<FVector> Result;
	if (Points.Num() < 2) return Points;
	if (Type == EVexKit_SplineType::Linear) return Points;
	
	const int32 N = Points.Num();
	const int32 NumSegments = bClosed ? N : N - 1;
	
	for (int32 Seg = 0; Seg < NumSegments; Seg++)
	{
		int32 I0, I1, I2, I3;
		if (bClosed)
		{
			I0 = (Seg - 1 + N) % N;
			I1 = Seg;
			I2 = (Seg + 1) % N;
			I3 = (Seg + 2) % N;
		}
		else
		{
			I0 = FMath::Max(0, Seg - 1);
			I1 = Seg;
			I2 = FMath::Min(N - 1, Seg + 1);
			I3 = FMath::Min(N - 1, Seg + 2);
		}
		
		const FVector& P0 = Points[I0];
		const FVector& P1 = Points[I1];
		const FVector& P2 = Points[I2];
		const FVector& P3 = Points[I3];
		
		for (int32 D = 0; D < Divisions; D++)
		{
			const double T = static_cast<double>(D) / Divisions;
			FVector Pt;
			switch (Type)
			{
			case EVexKit_SplineType::CatmullRom: Pt = VexKit_Math::EvaluateCatmullRom(P0, P1, P2, P3, T, Tension); break;
			case EVexKit_SplineType::Cardinal: Pt = VexKit_Math::EvaluateCardinal(P0, P1, P2, P3, T, Tension); break;
			case EVexKit_SplineType::BSpline: Pt = VexKit_Math::EvaluateBSpline(P0, P1, P2, P3, T); break;
			case EVexKit_SplineType::Bezier: Pt = VexKit_Math::EvaluateCubicBezier(P0, P1, P2, P3, T); break;
			default: Pt = FMath::Lerp(P1, P2, T); break;
			}
			Result.Add(Pt);
		}
	}
	
	if (!bClosed && Points.Num() > 0) Result.Add(Points.Last());
	return Result;
}

bool UVexKitNodePolySpline::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodePolySplineParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	TArray<TArray<FVector>> NewCurves;
	TArray<bool> NewClosed;
	TSet<int64> PrimsToRemove;
	FVexKit_SpinLock DataLock;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		const EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem);
		if (PrimPts.Num() < 2) return;
		
		TArray<FVector> Positions = GetP_Batch(VCI, PrimPts);
		const bool bInputClosed = (PrimType == EVexKit_PrimitiveType::POLYGON) || 
			(PrimPts.Num() > 2 && PrimPts[0] == PrimPts.Last());
		const bool bOutputClosed = Param.bMatchInputClosure ? bInputClosed : Param.bClose;
		
		TArray<FVector> SplinePoints = EvaluateSpline(Positions, Param.SplineType, Param.SampleDivisions, bOutputClosed, Param.Tension);
		
		if (Param.DivisionMethod == EVexKit_DivisionMethod::EvenLength && Param.SegmentLength > 0.0)
			SplinePoints = VexKit_Math::ResampleByLength(SplinePoints, Param.SegmentLength, bOutputClosed);
		else if (Param.OutputDivisions > 0)
			SplinePoints = VexKit_Math::ResampleByCount(SplinePoints, Param.OutputDivisions + 1, bOutputClosed);
		
		DataLock.Lock();
		NewCurves.Add(SplinePoints);
		NewClosed.Add(bOutputClosed);
		PrimsToRemove.Add(VCI.SourceElem);
		DataLock.Unlock();
	});
	Ctx.Reset();
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (int64 PrimId : PrimsToRemove) RemovePrim(VCI, PrimId, true);
		
		for (int32 I = 0; I < NewCurves.Num(); I++)
		{
			const TArray<FVector>& Curve = NewCurves[I];
			const bool bClosed = NewClosed[I];
			
			TArray<int64> NewPts;
			for (const FVector& P : Curve) NewPts.Add(AddPoint(VCI, P));
			
			if (bClosed && NewPts.Num() > 0) NewPts.Add(NewPts[0]);
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, NewPts);
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
