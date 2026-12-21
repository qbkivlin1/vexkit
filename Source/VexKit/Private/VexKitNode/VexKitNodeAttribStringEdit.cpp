#include "VexKitNode/VexKitNodeAttribStringEdit.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribStringEdit::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribStringEditParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		FString Cur = GetAttrib<FString>(VCI, Owner, Param.AttributeName, I);
		FString Val = Param.Value;
		if (Param.bUseElementNumber)
		{
			FString Num = FString::Printf(TEXT("%0*lld"), Param.NumberPadding, I);
			Val = Val.Replace(TEXT("$N"), *Num).Replace(TEXT("$n"), *Num).Replace(TEXT("{N}"), *Num);
		}

		FString R;
		switch (Param.Operation)
		{
		case EVexKit_StringEditOperation::SET: R = Val; break;
		case EVexKit_StringEditOperation::PREPEND: R = Val + Cur; break;
		case EVexKit_StringEditOperation::APPEND: R = Cur + Val; break;
		case EVexKit_StringEditOperation::REPLACE: R = Cur.Replace(*Param.FindString, *Param.ReplaceString); break;
		case EVexKit_StringEditOperation::REMOVE: R = Cur.Replace(*Param.FindString, TEXT("")); break;
		case EVexKit_StringEditOperation::UPPERCASE: R = Cur.ToUpper(); break;
		case EVexKit_StringEditOperation::LOWERCASE: R = Cur.ToLower(); break;
		case EVexKit_StringEditOperation::TRIM: R = Cur.TrimStartAndEnd(); break;
		case EVexKit_StringEditOperation::SUBSTRING: R = Cur.Mid(FMath::Clamp(Param.SubstringStart, 0, Cur.Len()), Param.SubstringLength < 0 ? Cur.Len() - Param.SubstringStart : Param.SubstringLength); break;
		}
		SetAttrib<FString>(VCI, Owner, Param.AttributeName, I, R);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
