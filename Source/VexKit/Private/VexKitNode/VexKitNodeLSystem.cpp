#include "VexKitNode/VexKitNodeLSystem.h"
#include "VexKitFunctionInternal.h"

TMap<TCHAR, FString> UVexKitNodeLSystem::ParseRules(const FString& RulesString)
{
	TMap<TCHAR, FString> RulesMap;
	TArray<FString> RuleArray; RulesString.ParseIntoArray(RuleArray, TEXT(","), true);
	for (const FString& Rule : RuleArray) { FString Pred, Succ; if (Rule.Split(TEXT("="), &Pred, &Succ)) { Pred.TrimStartAndEndInline(); Succ.TrimStartAndEndInline(); if (Pred.Len() == 1) RulesMap.Add(Pred[0], Succ); } }
	return RulesMap;
}

FString UVexKitNodeLSystem::GenerateLSystem(const FString& Axiom, const TMap<TCHAR, FString>& RulesMap, int32 Generations)
{
	FString Current = Axiom;
	for (int32 Gen = 0; Gen < Generations; Gen++) {
		FString Next; Next.Reserve(Current.Len() * 2);
		for (TCHAR C : Current) { if (const FString* Rule = RulesMap.Find(C)) Next.Append(*Rule); else Next.AppendChar(C); }
		Current = Next;
		if (Current.Len() > 1000000) { UE_LOG(LogTemp, Warning, TEXT("L-System string too long, stopping at generation %d"), Gen); break; }
	}
	return Current;
}

void UVexKitNodeLSystem::InterpretLSystem(const FString& LSystemString, const FVexKitNodeLSystemParameter& Param, FVexKit_VexContextInstance& VCI, FRandomStream& Rand)
{
	using namespace VexKit_Func::Topology;
	FTurtleState State; State.Position = Param.InitialPosition; State.Forward = Param.InitialDirection.GetSafeNormal(); State.Up = Param.InitialUp.GetSafeNormal();
	State.Right = FVector::CrossProduct(State.Forward, State.Up).GetSafeNormal(); State.Up = FVector::CrossProduct(State.Right, State.Forward).GetSafeNormal();
	TArray<FTurtleState> StateStack;
	TArray<int64> CurrentLinePoints; CurrentLinePoints.Add(AddPoint(VCI, State.Position));

	auto GetStepLength = [&]() { double L = Param.StepSize; if (Param.LengthVariation > 0.0) L *= (1.0 + Rand.FRandRange(-Param.LengthVariation, Param.LengthVariation)); return L; };
	auto GetAngle = [&]() { double A = Param.Angle; if (Param.AngleVariation > 0.0) A += Rand.FRandRange(-Param.AngleVariation, Param.AngleVariation); return A; };

	for (TCHAR C : LSystemString) {
		switch (C) {
		case 'F': State.Position += State.Forward * GetStepLength(); CurrentLinePoints.Add(AddPoint(VCI, State.Position)); break;
		case 'f':
			if (CurrentLinePoints.Num() >= 2) { AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, CurrentLinePoints); CurrentLinePoints.Empty(); }
			State.Position += State.Forward * GetStepLength(); CurrentLinePoints.Add(AddPoint(VCI, State.Position)); break;
		case '+': { FQuat R = FQuat(State.Up, FMath::DegreesToRadians(GetAngle())); State.Forward = R.RotateVector(State.Forward); State.Right = R.RotateVector(State.Right); } break;
		case '-': { FQuat R = FQuat(State.Up, FMath::DegreesToRadians(-GetAngle())); State.Forward = R.RotateVector(State.Forward); State.Right = R.RotateVector(State.Right); } break;
		case '&': { FQuat R = FQuat(State.Right, FMath::DegreesToRadians(GetAngle())); State.Forward = R.RotateVector(State.Forward); State.Up = R.RotateVector(State.Up); } break;
		case '^': { FQuat R = FQuat(State.Right, FMath::DegreesToRadians(-GetAngle())); State.Forward = R.RotateVector(State.Forward); State.Up = R.RotateVector(State.Up); } break;
		case '\\': { FQuat R = FQuat(State.Forward, FMath::DegreesToRadians(GetAngle())); State.Up = R.RotateVector(State.Up); State.Right = R.RotateVector(State.Right); } break;
		case '/': { FQuat R = FQuat(State.Forward, FMath::DegreesToRadians(-GetAngle())); State.Up = R.RotateVector(State.Up); State.Right = R.RotateVector(State.Right); } break;
		case '|': { FQuat R = FQuat(State.Up, FMath::DegreesToRadians(180.0)); State.Forward = R.RotateVector(State.Forward); State.Right = R.RotateVector(State.Right); } break;
		case '[':
			if (CurrentLinePoints.Num() >= 2) { AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, CurrentLinePoints); CurrentLinePoints.Empty(); }
			StateStack.Push(State); CurrentLinePoints.Add(AddPoint(VCI, State.Position)); break;
		case ']':
			if (CurrentLinePoints.Num() >= 2) { AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, CurrentLinePoints); CurrentLinePoints.Empty(); }
			if (StateStack.Num() > 0) { State = StateStack.Pop(); CurrentLinePoints.Add(AddPoint(VCI, State.Position)); } break;
		default: break;
		}
	}
	if (CurrentLinePoints.Num() >= 2) AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, CurrentLinePoints);
}

bool UVexKitNodeLSystem::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeLSystemParameter>();

	if (Param.Axiom.IsEmpty()) { InNode.Log = TEXT("L-System axiom is empty"); return true; }
	if (Param.Generations < 0) { InNode.Log = TEXT("L-System generations must be non-negative"); return true; }

	TMap<TCHAR, FString> RulesMap = ParseRules(Param.Rules);
	FString LSystemString = GenerateLSystem(Param.Axiom, RulesMap, Param.Generations);
	InNode.Log = FString::Printf(TEXT("Generated L-System string with %d characters"), LSystemString.Len());

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	FRandomStream Rand(Param.Seed);

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&, this](FVexKit_VexContextInstance& VCI) { InterpretLSystem(LSystemString, Param, VCI, Rand); });
	Ctx.Commit();

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
