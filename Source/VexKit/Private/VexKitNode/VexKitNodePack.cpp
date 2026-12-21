#include "VexKitNode/VexKitNodePack.h"
#include "VexKitNode/VexKitNodeBlast.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePack::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePackParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集要打包的prim及其分组
	TMap<FString, TArray<int64>> NameToPrims;
	TArray<int64> AllPrims;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType == EVexKit_PrimitiveType::PACKED) return;

		FString Name;
		if (Param.bPackByName)
			Name = GetPrimAttrib<FString>(VCI, Param.NameAttribute, VCI.SourceElem);
		
		UE::TScopeLock ScopeLock(Lock);
		if (Param.bPackByName && !Name.IsEmpty())
			NameToPrims.FindOrAdd(Name).Add(VCI.SourceElem);
		else
			AllPrims.Add(VCI.SourceElem);
	});
	Ctx.Reset();

	if (!Param.bPackByName && AllPrims.Num() > 0)
		NameToPrims.Add(TEXT(""), AllPrims);
	else if (Param.bPackByName && AllPrims.Num() > 0)
		NameToPrims.Add(TEXT("__unnamed__"), AllPrims);

	// 获取Blast CDO用于提取geo
	UVexKitNodeBlast* BlastCDO = Cast<UVexKitNodeBlast>(UVexKitNodeBlast::StaticClass()->ClassDefaultObject);

	int32 PackedCount = 0;
	FVexKit_Geo ResultGeo;
	bool bFirstGroup = true;

	for (auto& Pair : NameToPrims)
	{
		const FString& GroupName = Pair.Key;
		const TArray<int64>& Prims = Pair.Value;
		if (Prims.Num() == 0) continue;

		// 构建prim group字符串
		FString PrimGroupStr;
		for (int32 I = 0; I < Prims.Num(); I++)
		{
			if (I > 0) PrimGroupStr += TEXT(" ");
			PrimGroupStr += FString::Printf(TEXT("%lld"), Prims[I]);
		}

		// 使用Blast提取这组prim的geo (bDeleteNonSelected=true 保留选中的prim)
		FVexKitNodeBlastParameter BlastParam;
		BlastParam.Group = PrimGroupStr;
		BlastParam.bDeleteNonSelected = true;  // 保留选中的，删除其他的
		BlastParam.RunOver = EVexKit_AttributeClass::PRIMITIVE;

		FVexKitDataNode BlastNode;
		BlastNode.Parameter = FInstancedStruct::Make(BlastParam);
		BlastNode.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		BlastNode.GeoInput.CopyInputsToOutputs();

		if (!BlastCDO->Cook(BlastNode) || BlastNode.GeoInput.Outputs.Num() == 0)
		{
			InNode.Log += BlastNode.Log;
			continue;
		}

		FVexKit_Geo PackedGeo = BlastNode.GeoInput.Outputs[0];
		InNode.Log += BlastNode.Log;

		// 计算枢轴点
		FVector Pivot = FVector::ZeroVector;
		FVector Sum = FVector::ZeroVector;
		FBox Bounds(ForceInit);
		int64 PtCount = 0;

		FVexKit_VexContext PivotCtx;
		PivotCtx.GeoInput.Inputs.Add(PackedGeo);
		PivotCtx.GeoInput.CopyInputsToOutputs();
		PivotCtx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			FVector P = GetP(VCI, VCI.SourceElem);
			UE::TScopeLock ScopeLock(Lock);
			Sum += P;
			Bounds += P;
			PtCount++;
		});
		PivotCtx.Reset();

		if (PtCount > 0)
		{
			switch (Param.PivotLocation)
			{
			case EVexKitPackPivotLocation::Centroid:
				Pivot = Sum / PtCount;
				break;
			case EVexKitPackPivotLocation::BoundingBoxCenter:
				Pivot = Bounds.GetCenter();
				break;
			case EVexKitPackPivotLocation::Origin:
			default:
				break;
			}
		}

		// 在结果geo中创建packed prim
		if (bFirstGroup)
		{
			// 使用Blast删除要打包的prim，保留其他的
			FVexKitNodeBlastParameter KeepParam;
			KeepParam.Group = PrimGroupStr;
			KeepParam.bDeleteNonSelected = false;  // 删除选中的，保留其他的
			KeepParam.RunOver = EVexKit_AttributeClass::PRIMITIVE;

			FVexKitDataNode KeepNode;
			KeepNode.Parameter = FInstancedStruct::Make(KeepParam);
			KeepNode.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			KeepNode.GeoInput.CopyInputsToOutputs();

			if (BlastCDO->Cook(KeepNode) && KeepNode.GeoInput.Outputs.Num() > 0)
				ResultGeo = KeepNode.GeoInput.Outputs[0];

			bFirstGroup = false;
		}
		else
		{
			// 后续组需要从ResultGeo中删除对应的prim
			FVexKitNodeBlastParameter KeepParam;
			KeepParam.Group = PrimGroupStr;
			KeepParam.bDeleteNonSelected = false;
			KeepParam.RunOver = EVexKit_AttributeClass::PRIMITIVE;

			FVexKitDataNode KeepNode;
			KeepNode.Parameter = FInstancedStruct::Make(KeepParam);
			KeepNode.GeoInput.Inputs.Add(ResultGeo);
			KeepNode.GeoInput.CopyInputsToOutputs();

			if (BlastCDO->Cook(KeepNode) && KeepNode.GeoInput.Outputs.Num() > 0)
				ResultGeo = KeepNode.GeoInput.Outputs[0];
		}

		// 在ResultGeo上创建packed prim
		FVexKit_VexContext AddCtx;
		AddCtx.GeoInput.Inputs.Add(ResultGeo);
		AddCtx.GeoInput.CopyInputsToOutputs();
		AddCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PackedPrimId = AddPrim(VCI, EVexKit_PrimitiveType::PACKED);
			int64 PackedPtId = AddPoint(VCI, Pivot);
			AddVertex(VCI, PackedPrimId, PackedPtId);

			FVexKit_PrimPacked PackedBody;
			PackedBody.SetGeo(PackedGeo);
			SetPrimBody(VCI, PackedPrimId, PackedBody);

			if (Param.bCreatePathAttribute)
			{
				FString Path = GroupName.IsEmpty() ? TEXT("/packed") : FString::Printf(TEXT("/%s"), *GroupName);
				SetPrimAttrib(VCI, Param.PathAttribute, PackedPrimId, Path);
			}

			SetPrimAttrib(VCI, TEXT("pivot"), PackedPrimId, Pivot);

			if (Param.bPackByName && !GroupName.IsEmpty() && GroupName != TEXT("__unnamed__"))
				SetPrimAttrib(VCI, TEXT("name"), PackedPrimId, GroupName);
		});
		AddCtx.Commit();

		if (AddCtx.GeoInput.Outputs.Num() > 0)
			ResultGeo = AddCtx.GeoInput.Outputs[0];

		PackedCount++;
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs.Empty();
	InNode.GeoInput.Outputs.Add(ResultGeo);
	InNode.Log += FString::Printf(TEXT("Packed %d groups into %d packed primitives\n"), NameToPrims.Num(), PackedCount);
	return true;
}
