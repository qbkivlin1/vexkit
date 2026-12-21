#include "VexKitNode/VexKitNodeAttribTransfer.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribTransfer::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribTransferParameter>();

	if(InNode.GeoInput.Inputs.Num() < 2) { InNode.Log += TEXT("AttribTransfer requires two inputs\n"); return false; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVexKit_Geo& DstGeo = Ctx.GeoInput.Outputs[0];
	FVexKit_Geo& SrcGeo = Ctx.GeoInput.Inputs[1];

	TArray<FString> AttribNames;
	Param.AttributesToTransfer.ParseIntoArray(AttribNames, TEXT(" "), true);
	if(AttribNames.Num() == 0) return true;

	int64 NumSrcPoints = SrcGeo.GetNumPoint();
	TArray<FVector> SrcPositions;
	SrcPositions.SetNum(NumSrcPoints);

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 PtNum = VCI.SourceElem;
		if(PtNum < NumSrcPoints) SrcPositions[PtNum] = GetP(VCI, PtNum, 1);
	});
	Ctx.Reset();

	TArray<FVexKit_GroupPatternData> DstGroupPatternDatas;
	if(!ParseGroup(Param.DestinationGroup, DstGroupPatternDatas, InNode.Log)) return false;
	Ctx.GroupPatternDatas = DstGroupPatternDatas;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 DstPtNum = VCI.SourceElem;
		FVector DstPos = GetP(VCI, DstPtNum);
		TArray<TPair<int64, double>> NearestPoints;
		if(Param.TransferMethod == EVexKit_TransferMethod::NEAREST) NearestPoints = FindNearestPoints(DstPos, SrcPositions, 1, Param.MaxDistance);
		else if(Param.TransferMethod == EVexKit_TransferMethod::DISTANCE) NearestPoints = FindNearestPoints(DstPos, SrcPositions, Param.NumSamples, Param.MaxDistance);
		if(NearestPoints.Num() == 0) return;

		for(const FString& AttribName : AttribNames)
		{
			const FVexKit_TypeTermBase& Type = GetPointAttribType(VCI, AttribName, 1);
			if(Type.Type == EVexKit_VarType::VOID) continue;

			if(Param.TransferMethod == EVexKit_TransferMethod::NEAREST)
			{
				int64 SrcPtNum = NearestPoints[0].Key;
				if(SrcPtNum >= NumSrcPoints) return;
				if(Type == VexKit_Static::TypeTermBase::Float0) SetPointAttrib<double>(VCI, AttribName, DstPtNum, GetPointAttrib<double>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Int0) SetPointAttrib<int64>(VCI, AttribName, DstPtNum, GetPointAttrib<int64>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Vec20) SetPointAttrib<FVector2D>(VCI, AttribName, DstPtNum, GetPointAttrib<FVector2D>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Vec30) SetPointAttrib<FVector>(VCI, AttribName, DstPtNum, GetPointAttrib<FVector>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Vec40) SetPointAttrib<FVector4>(VCI, AttribName, DstPtNum, GetPointAttrib<FVector4>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::String0) SetPointAttrib<FString>(VCI, AttribName, DstPtNum, GetPointAttrib<FString>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Mat20) SetPointAttrib<FVexKit_Mat2>(VCI, AttribName, DstPtNum, GetPointAttrib<FVexKit_Mat2>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Mat30) SetPointAttrib<FVexKit_Mat3>(VCI, AttribName, DstPtNum, GetPointAttrib<FVexKit_Mat3>(VCI, AttribName, SrcPtNum, 1));
				else if(Type == VexKit_Static::TypeTermBase::Mat40) SetPointAttrib<FMatrix>(VCI, AttribName, DstPtNum, GetPointAttrib<FMatrix>(VCI, AttribName, SrcPtNum, 1));
			}
			else if(Param.TransferMethod == EVexKit_TransferMethod::DISTANCE)
			{
				double TotalWeight = 0.0;
				TArray<double> Weights;
				Weights.SetNum(NearestPoints.Num());
				for(int32 I = 0; I < NearestPoints.Num(); I++)
				{
					double Dist = NearestPoints[I].Value;
					if(Dist < KINDA_SMALL_NUMBER) { Weights[I] = 1.0; for(int32 J = 0; J < I; J++) Weights[J] = 0.0; TotalWeight = 1.0; break; }
					Weights[I] = 1.0 / FMath::Pow(Dist, Param.DistancePower);
					TotalWeight += Weights[I];
				}
				if(TotalWeight < KINDA_SMALL_NUMBER) return;
				for(double& W : Weights) W /= TotalWeight;

				if(Type == VexKit_Static::TypeTermBase::Float0) { double R = 0.0; for(int32 I = 0; I < NearestPoints.Num(); I++) { int64 S = NearestPoints[I].Key; if(S >= NumSrcPoints) continue; R += GetPointAttrib<double>(VCI, AttribName, S, 1) * Weights[I]; } SetPointAttrib<double>(VCI, AttribName, DstPtNum, R); }
				else if(Type == VexKit_Static::TypeTermBase::Vec20) { FVector2D R = FVector2D::ZeroVector; for(int32 I = 0; I < NearestPoints.Num(); I++) { int64 S = NearestPoints[I].Key; if(S >= NumSrcPoints) continue; R += GetPointAttrib<FVector2D>(VCI, AttribName, S, 1) * Weights[I]; } SetPointAttrib<FVector2D>(VCI, AttribName, DstPtNum, R); }
				else if(Type == VexKit_Static::TypeTermBase::Vec30) { FVector R = FVector::ZeroVector; for(int32 I = 0; I < NearestPoints.Num(); I++) { int64 S = NearestPoints[I].Key; if(S >= NumSrcPoints) continue; R += GetPointAttrib<FVector>(VCI, AttribName, S, 1) * Weights[I]; } SetPointAttrib<FVector>(VCI, AttribName, DstPtNum, R); }
				else if(Type == VexKit_Static::TypeTermBase::Vec40) { FVector4 R(0,0,0,0); for(int32 I = 0; I < NearestPoints.Num(); I++) { int64 S = NearestPoints[I].Key; if(S >= NumSrcPoints) continue; FVector4 V = GetPointAttrib<FVector4>(VCI, AttribName, S, 1); R.X += V.X * Weights[I]; R.Y += V.Y * Weights[I]; R.Z += V.Z * Weights[I]; R.W += V.W * Weights[I]; } SetPointAttrib<FVector4>(VCI, AttribName, DstPtNum, R); }
				else if(Type == VexKit_Static::TypeTermBase::Int0) { int64 S = NearestPoints[0].Key; if(S >= NumSrcPoints) return; SetPointAttrib<int64>(VCI, AttribName, DstPtNum, GetPointAttrib<int64>(VCI, AttribName, S, 1)); }
				else if(Type == VexKit_Static::TypeTermBase::String0) { int64 S = NearestPoints[0].Key; if(S >= NumSrcPoints) return; SetPointAttrib<FString>(VCI, AttribName, DstPtNum, GetPointAttrib<FString>(VCI, AttribName, S, 1)); }
				else if(Type == VexKit_Static::TypeTermBase::Mat20) { int64 S = NearestPoints[0].Key; if(S >= NumSrcPoints) return; SetPointAttrib<FVexKit_Mat2>(VCI, AttribName, DstPtNum, GetPointAttrib<FVexKit_Mat2>(VCI, AttribName, S, 1)); }
				else if(Type == VexKit_Static::TypeTermBase::Mat30) { int64 S = NearestPoints[0].Key; if(S >= NumSrcPoints) return; SetPointAttrib<FVexKit_Mat3>(VCI, AttribName, DstPtNum, GetPointAttrib<FVexKit_Mat3>(VCI, AttribName, S, 1)); }
				else if(Type == VexKit_Static::TypeTermBase::Mat40) { int64 S = NearestPoints[0].Key; if(S >= NumSrcPoints) return; SetPointAttrib<FMatrix>(VCI, AttribName, DstPtNum, GetPointAttrib<FMatrix>(VCI, AttribName, S, 1)); }
			}
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

TArray<TPair<int64, double>> UVexKitNodeAttribTransfer::FindNearestPoints(const FVector& Position, const TArray<FVector>& SourcePositions, int32 NumPoints, double MaxDist)
{
	TArray<TPair<int64, double>> Result;
	TArray<TPair<int64, double>> AllDistances;
	for(int64 I = 0; I < SourcePositions.Num(); I++)
	{
		double Dist = FVector::Dist(Position, SourcePositions[I]);
		if(MaxDist <= 0.0 || Dist <= MaxDist) AllDistances.Add(TPair<int64, double>(I, Dist));
	}
	AllDistances.Sort([](const TPair<int64, double>& A, const TPair<int64, double>& B) { return A.Value < B.Value; });
	int32 Count = FMath::Min(NumPoints, AllDistances.Num());
	for(int32 I = 0; I < Count; I++) Result.Add(AllDistances[I]);
	return Result;
}
