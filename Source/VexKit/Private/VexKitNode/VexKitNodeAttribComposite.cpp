#include "VexKitNode/VexKitNodeAttribComposite.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribComposite::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribCompositeParameter>();

	if(InNode.GeoInput.Inputs.Num() < 2) { InNode.Log += TEXT("AttribComposite requires two inputs\n"); return false; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVexKit_Geo& GeoA = Ctx.GeoInput.Outputs[0];
	FVexKit_Geo& GeoB = Ctx.GeoInput.Inputs[1];

	auto CompositeVector = [&](const FVector& A, const FVector& B, double Alpha) -> FVector
	{
		double W1 = Param.Blend1, W2 = Param.Blend2;
		switch(Param.Operation)
		{
		case EVexKit_CompositeOperation::MEAN: return (A * W1 + B * W2) / (W1 + W2);
		case EVexKit_CompositeOperation::MAX: return FVector(FMath::Max(A.X * W1, B.X * W2), FMath::Max(A.Y * W1, B.Y * W2), FMath::Max(A.Z * W1, B.Z * W2));
		case EVexKit_CompositeOperation::MIN: return FVector(FMath::Min(A.X * W1, B.X * W2), FMath::Min(A.Y * W1, B.Y * W2), FMath::Min(A.Z * W1, B.Z * W2));
		case EVexKit_CompositeOperation::OVER: return A * Alpha + B * (1.0 - Alpha);
		case EVexKit_CompositeOperation::UNDER: return A * (1.0 - Alpha) + B * Alpha;
		default: return A;
		}
	};

	// Process Point attributes
	if(!Param.PointAttributes.IsEmpty() && (Param.bAllowPAttribute || Param.PointAttributes != TEXT("P")))
	{
		TArray<FString> AttrNames;
		Param.PointAttributes.ParseIntoArray(AttrNames, TEXT(" "), true);
		
		for(const FString& AttrName : AttrNames)
		{
			bool bIsP = (AttrName == TEXT("P"));
			if(!Param.bAllowPAttribute && bIsP) continue;
			
			int64 NumB = GeoB.GetNumPoint();
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
			{
				int64 PtId = VCI.SourceElem;
				if(PtId >= NumB) return;
				
				double Alpha = Param.AlphaAttribute.IsEmpty() ? 1.0 : GetPointAttrib<double>(VCI, Param.AlphaAttribute, PtId);
				FVector ValA = bIsP ? GetP(VCI, PtId) : GetPointAttrib<FVector>(VCI, AttrName, PtId);
				FVector ValB = bIsP ? GetP(VCI, PtId, 1) : GetPointAttrib<FVector>(VCI, AttrName, PtId, 1);
				FVector R = CompositeVector(ValA, ValB, Alpha);
				if(bIsP) SetP(VCI, PtId, R); else SetPointAttrib<FVector>(VCI, AttrName, PtId, R);
			});
		}
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
