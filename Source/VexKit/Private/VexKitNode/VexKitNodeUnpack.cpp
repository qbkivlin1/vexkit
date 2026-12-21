#include "VexKitNode/VexKitNodeUnpack.h"
#include "VexKitNode/VexKitNodeBlast.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeUnpack::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeUnpackParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	UVexKitNodeBlast* BlastCDO = Cast<UVexKitNodeBlast>(UVexKitNodeBlast::StaticClass()->ClassDefaultObject);

	int32 UnpackedCount = 0;

	for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		// 收集packed prims
		TArray<int64> PackedPrims;
		FVexKit_SpinLock Lock;

		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			if (GetPrimType(VCI, VCI.SourceElem) == EVexKit_PrimitiveType::PACKED)
			{
				UE::TScopeLock ScopeLock(Lock);
				PackedPrims.Add(VCI.SourceElem);
			}
		});
		Ctx.Reset();

		if (PackedPrims.Num() == 0) break;

		// 收集每个packed prim的geo并应用变换
		TArray<FVexKit_Geo> UnpackedGeos;

		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (int64 PackedPrimId : PackedPrims)
			{
				TArray<int64> PackedPts = GetPrimPoints(VCI, PackedPrimId);
				FVector Position = PackedPts.Num() > 0 ? GetP(VCI, PackedPts[0]) : FVector::ZeroVector;
				FVector Pivot = GetPrimAttrib<FVector>(VCI, TEXT("pivot"), PackedPrimId);

				FVexKit_PrimPacked PackedBody = GetPrimBody<FVexKit_PrimPacked>(VCI, PackedPrimId);
				FVexKit_Geo PackedGeo = PackedBody.GetGeo();

				// 应用变换：从pivot移动到position
				if (Param.bApplyTransform)
				{
					FVector Offset = Position - Pivot;
					FVexKit_VexContext TransformCtx;
					TransformCtx.GeoInput.Inputs.Add(PackedGeo);
					TransformCtx.GeoInput.CopyInputsToOutputs();
					TransformCtx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& TVCI)
					{
						SetP(TVCI, TVCI.SourceElem, GetP(TVCI, TVCI.SourceElem) + Offset);
					});
					TransformCtx.Commit();
					PackedGeo = TransformCtx.GeoInput.Outputs[0];
				}

				UnpackedGeos.Add(MoveTemp(PackedGeo));
				UnpackedCount++;
			}
		});
		Ctx.Reset();

		// 使用Blast删除packed prims
		FString BlastGroup;
		for (int32 I = 0; I < PackedPrims.Num(); I++)
		{
			if (I > 0) BlastGroup += TEXT(" ");
			BlastGroup += FString::Printf(TEXT("%lld"), PackedPrims[I]);
		}

		FVexKitNodeBlastParameter BlastParam;
		BlastParam.Group = BlastGroup;
		BlastParam.bDeleteNonSelected = false;
		BlastParam.RunOver = EVexKit_AttributeClass::PRIMITIVE;

		FVexKitDataNode BlastNode;
		BlastNode.Parameter = FInstancedStruct::Make(BlastParam);
		BlastNode.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		BlastNode.GeoInput.CopyInputsToOutputs();

		if (!BlastCDO->Cook(BlastNode))
		{
			InNode.Log += BlastNode.Log;
			return false;
		}
		InNode.Log += BlastNode.Log;

		FVexKit_Geo ResultGeo = BlastNode.GeoInput.Outputs.Num() > 0 ? BlastNode.GeoInput.Outputs[0] : FVexKit_Geo();

		// 合并所有unpacked geo
		for (auto& Geo : UnpackedGeos)
			ResultGeo.Merge(Geo);

		Ctx.GeoInput.Outputs.Empty();
		Ctx.GeoInput.Outputs.Add(ResultGeo);

		if (Iter + 1 < Param.Iterations)
		{
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();
		}
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Unpacked %d packed primitives\n"), UnpackedCount);
	return true;
}
