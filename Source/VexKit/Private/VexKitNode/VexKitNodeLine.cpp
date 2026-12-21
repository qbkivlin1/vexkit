#include "VexKitNode/VexKitNodeLine.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeLine::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeLineParameter>();

	if (Param.Points < 2)
	{
		InNode.Log = TEXT("Line node requires at least 2 points");
		return true;
	}

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts;
		FVector Dir = Param.Direction.IsNearlyZero() ? FVector(1, 0, 0) : Param.Direction.GetSafeNormal();
		
		for (int32 I = 0; I < Param.Points; I++)
		{
			double T = Param.Points > 1 ? I / static_cast<double>(Param.Points - 1) : 0.0;
			Pts.Push(AddPoint(VCI, Param.Origin + Dir * T * Param.Length));
		}

		switch (Param.PrimitiveType)
		{
		case EVexKitLinePrimType::Polygon:
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, Pts);
			break;
		case EVexKitLinePrimType::Bezier:
			{
				int64 PrimId = AddPrim(VCI, EVexKit_PrimitiveType::BEZIER, Pts);
				SetPrimAttrib(VCI, TEXT("order"), PrimId, static_cast<int64>(Param.Order));
			}
			break;
		case EVexKitLinePrimType::Points:
			break;
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}