#include "VexKitNode/VexKitNodeEnumerate.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeEnumerate::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeEnumerateParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	EVexKit_AttribOwner Owner;
	switch (Param.Target)
	{
	case EVexKit_EnumerateTarget::Points: Owner = EVexKit_AttribOwner::POINT; break;
	case EVexKit_EnumerateTarget::Primitives: Owner = EVexKit_AttribOwner::PRIMITIVE; break;
	case EVexKit_EnumerateTarget::Vertices: Owner = EVexKit_AttribOwner::VERTEX; break;
	default: Owner = EVexKit_AttribOwner::POINT; break;
	}

	// 收集元素并排序以保证顺序
	TArray<int64> Elements;
	FVexKit_SpinLock Lock;
	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI) {
		UE::TScopeLock ScopeLock(Lock);
		Elements.Add(VCI.SourceElem);
	});
	Ctx.Reset();
	Elements.Sort();

	// 创建索引映射
	TMap<int64, int64> IndexMap;
	for (int64 I = 0; I < Elements.Num(); I++)
		IndexMap.Add(Elements[I], Param.StartValue + I * Param.Increment);

	// 写入属性
	Ctx.GroupPatternDatas.Empty();
	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI) {
		int64* Val = IndexMap.Find(VCI.SourceElem);
		SetAttrib(VCI, Owner, *Param.AttributeName, VCI.SourceElem, Val ? *Val : 0LL);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
