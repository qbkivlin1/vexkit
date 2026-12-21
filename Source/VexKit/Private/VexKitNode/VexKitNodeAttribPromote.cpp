#include "VexKitNode/VexKitNodeAttribPromote.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribPromote::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribPromoteParameter>();

	if(Param.OriginalName.IsEmpty()) { InNode.Log += TEXT("Original attribute name cannot be empty\n"); return false; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	EVexKit_AttribOwner OrigOwner = static_cast<EVexKit_AttribOwner>(Param.OriginalClass);
	EVexKit_AttribOwner NewOwner = static_cast<EVexKit_AttribOwner>(Param.NewClass);
	FVexKit_Attribute* OrigAttrib = Geo.GetAttrib(OrigOwner, FName(*Param.OriginalName));
	if(!OrigAttrib) { InNode.Log += FString::Printf(TEXT("Attribute '%s' not found\n"), *Param.OriginalName); return false; }

	FString NewName = Param.NewName.IsEmpty() ? Param.OriginalName : Param.NewName;
	const FVexKit_TypeTermBase& Type = OrigAttrib->TypeTermBase;

	if(OrigOwner == EVexKit_AttribOwner::POINT && NewOwner == EVexKit_AttribOwner::PRIMITIVE)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			int64 PrimIdx = VCI.SourceElem;
			TArray<int64> Points = GetPrimPoints(VCI, PrimIdx);
			if(Type == VexKit_Static::TypeTermBase::Float0) { TArray<double> V; for(int64 P:Points) V.Add(GetPointAttrib<double>(VCI, Param.OriginalName, P)); SetPrimAttrib<double>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
			else if(Type == VexKit_Static::TypeTermBase::Int0) { TArray<int64> V; for(int64 P:Points) V.Add(GetPointAttrib<int64>(VCI, Param.OriginalName, P)); SetPrimAttrib<int64>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
			else if(Type == VexKit_Static::TypeTermBase::Vec20) { TArray<FVector2D> V; for(int64 P:Points) V.Add(GetPointAttrib<FVector2D>(VCI, Param.OriginalName, P)); SetPrimAttrib<FVector2D>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
			else if(Type == VexKit_Static::TypeTermBase::Vec30) { TArray<FVector> V; for(int64 P:Points) V.Add(GetPointAttrib<FVector>(VCI, Param.OriginalName, P)); SetPrimAttrib<FVector>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
			else if(Type == VexKit_Static::TypeTermBase::Vec40) { TArray<FVector4> V; for(int64 P:Points) V.Add(GetPointAttrib<FVector4>(VCI, Param.OriginalName, P)); SetPrimAttrib<FVector4>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
			else if(Type == VexKit_Static::TypeTermBase::String0) { TArray<FString> V; for(int64 P:Points) V.Add(GetPointAttrib<FString>(VCI, Param.OriginalName, P)); SetPrimAttrib<FString>(VCI, NewName, PrimIdx, AggregateValues(V, Param.PromotionMethod)); }
		});
	}
	else if(OrigOwner == EVexKit_AttribOwner::PRIMITIVE && NewOwner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			int64 PtNum = VCI.SourceElem;
			TArray<int64> Prims = GetPointPrims(VCI, PtNum);
			if(Type == VexKit_Static::TypeTermBase::Float0) { TArray<double> V; for(int64 P:Prims) V.Add(GetPrimAttrib<double>(VCI, Param.OriginalName, P)); SetPointAttrib<double>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):0.0); }
			else if(Type == VexKit_Static::TypeTermBase::Int0) { TArray<int64> V; for(int64 P:Prims) V.Add(GetPrimAttrib<int64>(VCI, Param.OriginalName, P)); SetPointAttrib<int64>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):0); }
			else if(Type == VexKit_Static::TypeTermBase::Vec20) { TArray<FVector2D> V; for(int64 P:Prims) V.Add(GetPrimAttrib<FVector2D>(VCI, Param.OriginalName, P)); SetPointAttrib<FVector2D>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector2D::ZeroVector); }
			else if(Type == VexKit_Static::TypeTermBase::Vec30) { TArray<FVector> V; for(int64 P:Prims) V.Add(GetPrimAttrib<FVector>(VCI, Param.OriginalName, P)); SetPointAttrib<FVector>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector::ZeroVector); }
			else if(Type == VexKit_Static::TypeTermBase::Vec40) { TArray<FVector4> V; for(int64 P:Prims) V.Add(GetPrimAttrib<FVector4>(VCI, Param.OriginalName, P)); SetPointAttrib<FVector4>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector4(0,0,0,0)); }
			else if(Type == VexKit_Static::TypeTermBase::String0) { TArray<FString> V; for(int64 P:Prims) V.Add(GetPrimAttrib<FString>(VCI, Param.OriginalName, P)); SetPointAttrib<FString>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FString()); }
		});
	}
	else if(OrigOwner == EVexKit_AttribOwner::POINT && NewOwner == EVexKit_AttribOwner::GLOBAL)
	{
		if(Type == VexKit_Static::TypeTermBase::Float0) { TArray<double> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<double>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); double R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<double>(VCI, NewName, 0, R); }); }
		else if(Type == VexKit_Static::TypeTermBase::Int0) { TArray<int64> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<int64>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); int64 R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<int64>(VCI, NewName, 0, R); }); }
		else if(Type == VexKit_Static::TypeTermBase::Vec20) { TArray<FVector2D> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<FVector2D>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); FVector2D R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<FVector2D>(VCI, NewName, 0, R); }); }
		else if(Type == VexKit_Static::TypeTermBase::Vec30) { TArray<FVector> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<FVector>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); FVector R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<FVector>(VCI, NewName, 0, R); }); }
		else if(Type == VexKit_Static::TypeTermBase::Vec40) { TArray<FVector4> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<FVector4>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); FVector4 R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<FVector4>(VCI, NewName, 0, R); }); }
		else if(Type == VexKit_Static::TypeTermBase::String0) { TArray<FString> V; Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { V.Add(GetPointAttrib<FString>(VCI, Param.OriginalName, VCI.SourceElem)); }); Ctx.Reset(); FString R = AggregateValues(V, Param.PromotionMethod); Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetGlobalAttrib<FString>(VCI, NewName, 0, R); }); }
	}
	else if(OrigOwner == EVexKit_AttribOwner::GLOBAL && NewOwner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			if(Type == VexKit_Static::TypeTermBase::Float0) SetPointAttrib<double>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<double>(VCI, Param.OriginalName, 0));
			else if(Type == VexKit_Static::TypeTermBase::Int0) SetPointAttrib<int64>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<int64>(VCI, Param.OriginalName, 0));
			else if(Type == VexKit_Static::TypeTermBase::Vec20) SetPointAttrib<FVector2D>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<FVector2D>(VCI, Param.OriginalName, 0));
			else if(Type == VexKit_Static::TypeTermBase::Vec30) SetPointAttrib<FVector>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<FVector>(VCI, Param.OriginalName, 0));
			else if(Type == VexKit_Static::TypeTermBase::Vec40) SetPointAttrib<FVector4>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<FVector4>(VCI, Param.OriginalName, 0));
			else if(Type == VexKit_Static::TypeTermBase::String0) SetPointAttrib<FString>(VCI, NewName, VCI.SourceElem, GetGlobalAttrib<FString>(VCI, Param.OriginalName, 0));
		});
	}
	else if(OrigOwner == EVexKit_AttribOwner::VERTEX && NewOwner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			int64 PtNum = VCI.SourceElem;
			TArray<int64> Vtxs = GetPointVertices(VCI, PtNum);
			if(Type == VexKit_Static::TypeTermBase::Float0) { TArray<double> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<double>(VCI, Param.OriginalName, Vx)); SetPointAttrib<double>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):0.0); }
			else if(Type == VexKit_Static::TypeTermBase::Int0) { TArray<int64> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<int64>(VCI, Param.OriginalName, Vx)); SetPointAttrib<int64>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):0); }
			else if(Type == VexKit_Static::TypeTermBase::Vec20) { TArray<FVector2D> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<FVector2D>(VCI, Param.OriginalName, Vx)); SetPointAttrib<FVector2D>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector2D::ZeroVector); }
			else if(Type == VexKit_Static::TypeTermBase::Vec30) { TArray<FVector> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<FVector>(VCI, Param.OriginalName, Vx)); SetPointAttrib<FVector>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector::ZeroVector); }
			else if(Type == VexKit_Static::TypeTermBase::Vec40) { TArray<FVector4> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<FVector4>(VCI, Param.OriginalName, Vx)); SetPointAttrib<FVector4>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FVector4(0,0,0,0)); }
			else if(Type == VexKit_Static::TypeTermBase::String0) { TArray<FString> V; for(int64 Vx:Vtxs) V.Add(GetVertexAttrib<FString>(VCI, Param.OriginalName, Vx)); SetPointAttrib<FString>(VCI, NewName, PtNum, V.Num()>0?AggregateValues(V, Param.PromotionMethod):FString()); }
		});
	}
	else if(OrigOwner == EVexKit_AttribOwner::POINT && NewOwner == EVexKit_AttribOwner::VERTEX)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI) {
			int64 VtxNum = VCI.SourceElem;
			int64 PtNum = GetVertexPoint(VCI, VtxNum);
			if(Type == VexKit_Static::TypeTermBase::Float0) SetVertexAttrib<double>(VCI, NewName, VtxNum, GetPointAttrib<double>(VCI, Param.OriginalName, PtNum));
			else if(Type == VexKit_Static::TypeTermBase::Int0) SetVertexAttrib<int64>(VCI, NewName, VtxNum, GetPointAttrib<int64>(VCI, Param.OriginalName, PtNum));
			else if(Type == VexKit_Static::TypeTermBase::Vec20) SetVertexAttrib<FVector2D>(VCI, NewName, VtxNum, GetPointAttrib<FVector2D>(VCI, Param.OriginalName, PtNum));
			else if(Type == VexKit_Static::TypeTermBase::Vec30) SetVertexAttrib<FVector>(VCI, NewName, VtxNum, GetPointAttrib<FVector>(VCI, Param.OriginalName, PtNum));
			else if(Type == VexKit_Static::TypeTermBase::Vec40) SetVertexAttrib<FVector4>(VCI, NewName, VtxNum, GetPointAttrib<FVector4>(VCI, Param.OriginalName, PtNum));
			else if(Type == VexKit_Static::TypeTermBase::String0) SetVertexAttrib<FString>(VCI, NewName, VtxNum, GetPointAttrib<FString>(VCI, Param.OriginalName, PtNum));
		});
	}

	if(Param.bDeleteOriginal && OrigOwner != NewOwner)
	{
		Ctx.Wrangle(OrigOwner, [&](FVexKit_VexContextInstance& VCI) { if(VCI.SourceElem == 0) RemoveAttrib(VCI, OrigOwner, Param.OriginalName); });
	}

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

double UVexKitNodeAttribPromote::AggregateValues(const TArray<double>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return 0.0;
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::MIN: { double R = V[0]; for(double X:V) R = FMath::Min(R, X); return R; }
	case EVexKit_PromotionMethod::MAX: { double R = V[0]; for(double X:V) R = FMath::Max(R, X); return R; }
	case EVexKit_PromotionMethod::SUM: { double R = 0.0; for(double X:V) R += X; return R; }
	case EVexKit_PromotionMethod::AVERAGE: { double R = 0.0; for(double X:V) R += X; return R / V.Num(); }
	case EVexKit_PromotionMethod::MEDIAN: { TArray<double> S = V; S.Sort(); int32 Mid = S.Num()/2; return (S.Num()%2==0) ? (S[Mid-1]+S[Mid])/2.0 : S[Mid]; }
	default: return V[0];
	}
}

int64 UVexKitNodeAttribPromote::AggregateValues(const TArray<int64>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return 0;
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::MIN: { int64 R = V[0]; for(int64 X:V) R = FMath::Min(R, X); return R; }
	case EVexKit_PromotionMethod::MAX: { int64 R = V[0]; for(int64 X:V) R = FMath::Max(R, X); return R; }
	case EVexKit_PromotionMethod::SUM: { int64 R = 0; for(int64 X:V) R += X; return R; }
	case EVexKit_PromotionMethod::AVERAGE: { int64 R = 0; for(int64 X:V) R += X; return R / V.Num(); }
	case EVexKit_PromotionMethod::MODE: { TMap<int64,int32> C; for(int64 X:V) C.FindOrAdd(X)++; int64 MV = V[0]; int32 MC = 0; for(const auto& P:C) if(P.Value>MC) { MC=P.Value; MV=P.Key; } return MV; }
	case EVexKit_PromotionMethod::MEDIAN: { TArray<int64> S = V; S.Sort(); int32 Mid = S.Num()/2; return (S.Num()%2==0) ? (S[Mid-1]+S[Mid])/2 : S[Mid]; }
	default: return V[0];
	}
}

FVector UVexKitNodeAttribPromote::AggregateValues(const TArray<FVector>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return FVector::ZeroVector;
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::MIN: { FVector R = V[0]; for(const FVector& X:V) { R.X = FMath::Min(R.X, X.X); R.Y = FMath::Min(R.Y, X.Y); R.Z = FMath::Min(R.Z, X.Z); } return R; }
	case EVexKit_PromotionMethod::MAX: { FVector R = V[0]; for(const FVector& X:V) { R.X = FMath::Max(R.X, X.X); R.Y = FMath::Max(R.Y, X.Y); R.Z = FMath::Max(R.Z, X.Z); } return R; }
	case EVexKit_PromotionMethod::SUM: { FVector R = FVector::ZeroVector; for(const FVector& X:V) R += X; return R; }
	case EVexKit_PromotionMethod::AVERAGE: { FVector R = FVector::ZeroVector; for(const FVector& X:V) R += X; return R / V.Num(); }
	default: return V[0];
	}
}

FVector2D UVexKitNodeAttribPromote::AggregateValues(const TArray<FVector2D>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return FVector2D::ZeroVector;
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::MIN: { FVector2D R = V[0]; for(const FVector2D& X:V) { R.X = FMath::Min(R.X, X.X); R.Y = FMath::Min(R.Y, X.Y); } return R; }
	case EVexKit_PromotionMethod::MAX: { FVector2D R = V[0]; for(const FVector2D& X:V) { R.X = FMath::Max(R.X, X.X); R.Y = FMath::Max(R.Y, X.Y); } return R; }
	case EVexKit_PromotionMethod::SUM: { FVector2D R = FVector2D::ZeroVector; for(const FVector2D& X:V) R += X; return R; }
	case EVexKit_PromotionMethod::AVERAGE: { FVector2D R = FVector2D::ZeroVector; for(const FVector2D& X:V) R += X; return R / V.Num(); }
	default: return V[0];
	}
}

FVector4 UVexKitNodeAttribPromote::AggregateValues(const TArray<FVector4>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return FVector4(0,0,0,0);
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::MIN: { FVector4 R = V[0]; for(const FVector4& X:V) { R.X = FMath::Min(R.X, X.X); R.Y = FMath::Min(R.Y, X.Y); R.Z = FMath::Min(R.Z, X.Z); R.W = FMath::Min(R.W, X.W); } return R; }
	case EVexKit_PromotionMethod::MAX: { FVector4 R = V[0]; for(const FVector4& X:V) { R.X = FMath::Max(R.X, X.X); R.Y = FMath::Max(R.Y, X.Y); R.Z = FMath::Max(R.Z, X.Z); R.W = FMath::Max(R.W, X.W); } return R; }
	case EVexKit_PromotionMethod::SUM: { FVector4 R(0,0,0,0); for(const FVector4& X:V) { R.X += X.X; R.Y += X.Y; R.Z += X.Z; R.W += X.W; } return R; }
	case EVexKit_PromotionMethod::AVERAGE: { FVector4 R(0,0,0,0); for(const FVector4& X:V) { R.X += X.X; R.Y += X.Y; R.Z += X.Z; R.W += X.W; } R.X /= V.Num(); R.Y /= V.Num(); R.Z /= V.Num(); R.W /= V.Num(); return R; }
	default: return V[0];
	}
}

FString UVexKitNodeAttribPromote::AggregateValues(const TArray<FString>& V, EVexKit_PromotionMethod M)
{
	if(V.Num() == 0) return FString();
	switch(M)
	{
	case EVexKit_PromotionMethod::FIRST: return V[0];
	case EVexKit_PromotionMethod::LAST: return V.Last();
	case EVexKit_PromotionMethod::SUM: { FString R; for(const FString& X:V) R += X; return R; }
	default: return V[0];
	}
}
