#include "VexKitNode/VexKitNodeEnds.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEnds::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEndsParameter>();
	if (Param.CloseU == EVexKitEndsMode::NoChange) return true;

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	int32 ModifiedCount = 0;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PrimId = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimId);
		
		// 主要处理 polyline 和 bezier
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::BEZIER)
			return;

		TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
		if (PrimPts.Num() < 2) return;

		bool bIsClosed = (PrimPts.Num() > 2 && PrimPts[0] == PrimPts.Last());

		switch (Param.CloseU)
		{
		case EVexKitEndsMode::Close:
			if (!bIsClosed && PrimPts.Num() >= 2)
			{
				// 闭合：添加首点到末尾
				PrimPts.Add(PrimPts[0]);
				SetPrimPoints(VCI, PrimId, PrimPts);
				ModifiedCount++;
			}
			break;

		case EVexKitEndsMode::Open:
			if (bIsClosed)
			{
				// 打开：移除末尾的重复首点
				PrimPts.Pop();
				SetPrimPoints(VCI, PrimId, PrimPts);
				ModifiedCount++;
			}
			break;

		case EVexKitEndsMode::Unroll:
			if (bIsClosed)
			{
				// 展开：移除闭合但保持所有点
				PrimPts.Pop();
				SetPrimPoints(VCI, PrimId, PrimPts);
				ModifiedCount++;
			}
			break;

		default:
			break;
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Modified %d primitives\n"), ModifiedCount);

	return true;
}
