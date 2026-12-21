#include "VexKitNode/VexKitNodeSort.h"
#include "VexKitFunctionInternal.h"

UE_DISABLE_OPTIMIZATION

bool UVexKitNodeSort::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSortParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;

	auto SortElements = [&](EVexKit_AttribOwner Owner, EVexKitSortType SortType, bool bReverse, const FString& Group)
	{
		if (SortType == EVexKitSortType::NO_CHANGE) return;
		TArray<TPair<int64, double>> SortPairs;
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			FRandomStream Rand(Param.Seed);
			int64 Num = (Owner == EVexKit_AttribOwner::POINT) ? GetNumPoint(VCI) : GetNumPrim(VCI);
			for (int64 I = 0; I < Num; I++)
			{
				FVector Pos = (Owner == EVexKit_AttribOwner::POINT) ? GetP(VCI, I) : [&]() {
					TArray<int64> Pts = GetPrimPoints(VCI, I);
					if (Pts.Num() == 0) return FVector::ZeroVector;
					FVector Sum = FVector::ZeroVector;
					for (int64 P : Pts) Sum += GetP(VCI, P);
					return Sum / Pts.Num();
				}();
				double Val = 0.0;
				switch (SortType)
				{
				case EVexKitSortType::BY_X: Val = Pos.X; break;
				case EVexKitSortType::BY_Y: Val = Pos.Y; break;
				case EVexKitSortType::BY_Z: Val = Pos.Z; break;
				case EVexKitSortType::ALONG_VECTOR: Val = FVector::DotProduct(Pos, Param.Vector.GetSafeNormal()); break;
				case EVexKitSortType::PROXIMITY_TO_POINT: Val = FVector::DistSquared(Pos, Param.Point); break;
				case EVexKitSortType::BY_ATTRIBUTE: Val = GetAttrib<double>(VCI, Owner, *Param.Attribute, I); break;
				case EVexKitSortType::RANDOM: Val = Rand.GetFraction(); break;
				case EVexKitSortType::REVERSE: Val = -static_cast<double>(I); break;
				case EVexKitSortType::SHIFT: Val = static_cast<double>((I + Param.Offset) % Num); break;
				default: Val = static_cast<double>(I); break;
				}
				SortPairs.Add({I, Val});
			}
		});
		Ctx.Commit();

		SortPairs.Sort([&](const auto& A, const auto& B) { return bReverse ? A.Value > B.Value : A.Value < B.Value; });
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			for (int64 N = 0; N < SortPairs.Num(); N++) SetAttrib(VCI, Owner, TEXT("__sort_order"), SortPairs[N].Key, N);
		});
		Ctx.Commit();
	};

	SortElements(EVexKit_AttribOwner::POINT, Param.PointSort, Param.bReversePointSort, Param.PointGroup);
	SortElements(EVexKit_AttribOwner::PRIMITIVE, Param.PrimitiveSort, Param.bReversePrimitiveSort, Param.PrimitiveGroup);

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}

UE_ENABLE_OPTIMIZATION
