#include "VexKitNode/VexKitNodeAttribBlur.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribBlur::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribBlurParameter>();

	if(Param.Attributes.IsEmpty()) { InNode.Log += TEXT("Attributes cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if(!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);
	FVexKit_Attribute* Attrib = Geo.GetAttrib(AttribOwner, FName(*Param.Attributes));
	bool bIsPositionAttrib = (Param.Attributes == TEXT("P"));
	
	if(!Attrib && !bIsPositionAttrib) { InNode.Log += FString::Printf(TEXT("Attribute '%s' not found\n"), *Param.Attributes); return false; }

	const FVexKit_TypeTermBase TypeTermBase = bIsPositionAttrib ? VexKit_Static::TypeTermBase::Vec30 : Attrib->TypeTermBase;

	auto GetStepSize = [&](int32 Iter) -> double
	{
		switch (Param.Mode)
		{
		case EVexKit_BlurMode::LAPLACIAN: return Param.StepSize;
		case EVexKit_BlurMode::VOLUME_PRESERVING: return Param.CutoffFrequency;
		case EVexKit_BlurMode::CUSTOM: return (Iter % 2 == 0) ? Param.OddStepSize : Param.EvenStepSize;
		default: return Param.StepSize;
		}
	};

	for(int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		TArray<FVector> VectorValues; TArray<FVector2D> Vector2DValues; TArray<FVector4> Vector4Values;
		TArray<double> FloatValues; TArray<int64> IntValues;
		
		int64 NumElements = 0;
		switch(AttribOwner)
		{
		case EVexKit_AttribOwner::POINT: NumElements = Geo.GetNumPoint(); break;
		case EVexKit_AttribOwner::VERTEX: NumElements = Geo.GetNumVertex(); break;
		case EVexKit_AttribOwner::PRIMITIVE: NumElements = Geo.GetNumPrim(); break;
		default: NumElements = 1; break;
		}

		if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30) VectorValues.SetNum(NumElements);
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec20) Vector2DValues.SetNum(NumElements);
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec40) Vector4Values.SetNum(NumElements);
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Float0) FloatValues.SetNum(NumElements);
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0) IntValues.SetNum(NumElements);

		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 ElemNum = VCI.SourceElem;
			if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
				VectorValues[ElemNum] = bIsPositionAttrib ? GetP(VCI, ElemNum) : GetAttrib<FVector>(VCI, AttribOwner, Param.Attributes, ElemNum);
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec20)
				Vector2DValues[ElemNum] = GetAttrib<FVector2D>(VCI, AttribOwner, Param.Attributes, ElemNum);
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
				Vector4Values[ElemNum] = GetAttrib<FVector4>(VCI, AttribOwner, Param.Attributes, ElemNum);
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Float0)
				FloatValues[ElemNum] = GetAttrib<double>(VCI, AttribOwner, Param.Attributes, ElemNum);
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0)
				IntValues[ElemNum] = GetAttrib<int64>(VCI, AttribOwner, Param.Attributes, ElemNum);
		});
		Ctx.Reset();

		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 ElemNum = VCI.SourceElem;
			TArray<int64> Neighbors;
			
			if(Param.InfluenceType == EVexKit_BlurInfluenceType::CONNECTIVITY && AttribOwner == EVexKit_AttribOwner::POINT)
			{
				TArray<int64> Prims = GetPointPrims(VCI, ElemNum);
				for(int64 PrimNum : Prims)
				{
					TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimNum);
					for(int64 PtNum : PrimPoints)
						if(PtNum != ElemNum) Neighbors.AddUnique(PtNum);
				}
			}
			else if(Param.InfluenceType == EVexKit_BlurInfluenceType::PROXIMITY && AttribOwner == EVexKit_AttribOwner::POINT)
			{
				FVector MyPos = VectorValues[ElemNum];
				for(int64 i = 0; i < NumElements && Neighbors.Num() < Param.MaxNeighbors; ++i)
				{
					if(i != ElemNum && FVector::Dist(MyPos, VectorValues[i]) <= Param.ProximityRadius)
						Neighbors.Add(i);
				}
			}
			else
			{
				if(ElemNum > 0) Neighbors.Add(ElemNum - 1);
				if(ElemNum < NumElements - 1) Neighbors.Add(ElemNum + 1);
			}

			if(Neighbors.Num() == 0) return;

			if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
			{
				FVector NeighborAvg = FVector::ZeroVector;
				double TotalWeight = 0.0;
				for(int64 NeighborIdx : Neighbors)
				{
					double Weight = 1.0;
					if(Param.Method == EVexKit_BlurMethod::EDGE_LENGTH && bIsPositionAttrib)
					{
						double EdgeLength = FVector::Dist(VectorValues[ElemNum], VectorValues[NeighborIdx]);
						Weight = EdgeLength > KINDA_SMALL_NUMBER ? 1.0 / EdgeLength : 1.0;
					}
					NeighborAvg += VectorValues[NeighborIdx] * Weight;
					TotalWeight += Weight;
				}
				if(TotalWeight > KINDA_SMALL_NUMBER) NeighborAvg /= TotalWeight;
				double BlurAmount = GetStepSize(Iter);
				FVector BlurredValue = FMath::Lerp(VectorValues[ElemNum], NeighborAvg, BlurAmount);
				bIsPositionAttrib ? SetP(VCI, ElemNum, BlurredValue) : SetAttrib<FVector>(VCI, AttribOwner, Param.Attributes, ElemNum, BlurredValue);
			}
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec20)
			{
				FVector2D NeighborAvg = FVector2D::ZeroVector;
				for(int64 NeighborIdx : Neighbors) NeighborAvg += Vector2DValues[NeighborIdx];
				NeighborAvg /= Neighbors.Num();
				SetAttrib<FVector2D>(VCI, AttribOwner, Param.Attributes, ElemNum, FMath::Lerp(Vector2DValues[ElemNum], NeighborAvg, GetStepSize(Iter)));
			}
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
			{
				FVector4 NeighborAvg(0, 0, 0, 0);
				for(int64 NeighborIdx : Neighbors) { NeighborAvg.X += Vector4Values[NeighborIdx].X; NeighborAvg.Y += Vector4Values[NeighborIdx].Y; NeighborAvg.Z += Vector4Values[NeighborIdx].Z; NeighborAvg.W += Vector4Values[NeighborIdx].W; }
				NeighborAvg.X /= Neighbors.Num(); NeighborAvg.Y /= Neighbors.Num(); NeighborAvg.Z /= Neighbors.Num(); NeighborAvg.W /= Neighbors.Num();
				double BlurAmt = GetStepSize(Iter);
				FVector4 BlurredValue; BlurredValue.X = FMath::Lerp(Vector4Values[ElemNum].X, NeighborAvg.X, BlurAmt); BlurredValue.Y = FMath::Lerp(Vector4Values[ElemNum].Y, NeighborAvg.Y, BlurAmt); BlurredValue.Z = FMath::Lerp(Vector4Values[ElemNum].Z, NeighborAvg.Z, BlurAmt); BlurredValue.W = FMath::Lerp(Vector4Values[ElemNum].W, NeighborAvg.W, BlurAmt);
				SetAttrib<FVector4>(VCI, AttribOwner, Param.Attributes, ElemNum, BlurredValue);
			}
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Float0)
			{
				double NeighborAvg = 0.0;
				for(int64 NeighborIdx : Neighbors) NeighborAvg += FloatValues[NeighborIdx];
				NeighborAvg /= Neighbors.Num();
				SetAttrib<double>(VCI, AttribOwner, Param.Attributes, ElemNum, FMath::Lerp(FloatValues[ElemNum], NeighborAvg, GetStepSize(Iter)));
			}
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0)
			{
				double NeighborAvg = 0.0;
				for(int64 NeighborIdx : Neighbors) NeighborAvg += static_cast<double>(IntValues[NeighborIdx]);
				NeighborAvg /= Neighbors.Num();
				SetAttrib<int64>(VCI, AttribOwner, Param.Attributes, ElemNum, FMath::RoundToInt64(FMath::Lerp(static_cast<double>(IntValues[ElemNum]), NeighborAvg, GetStepSize(Iter))));
			}
		});

		Ctx.Commit();
		if(Iter < Param.Iterations - 1) { Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs(); }
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
