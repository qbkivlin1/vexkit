#include "VexKitNode/VexKitNodeAttribFromParm.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

double UVexKitNodeAttribFromParm::SampleRamp(const TArray<FVexKit_RampPoint>& RampPoints, double T)
{
	if(RampPoints.Num() == 0) return 0.0;
	if(RampPoints.Num() == 1) return RampPoints[0].Value;
	
	T = FMath::Clamp(T, 0.0, 1.0);
	int32 LeftIndex = 0, RightIndex = RampPoints.Num() - 1;
	
	for(int32 I = 0; I < RampPoints.Num() - 1; I++)
		if(T >= RampPoints[I].Position && T <= RampPoints[I + 1].Position) { LeftIndex = I; RightIndex = I + 1; break; }
	
	const FVexKit_RampPoint& Left = RampPoints[LeftIndex];
	const FVexKit_RampPoint& Right = RampPoints[RightIndex];
	double SegmentLength = Right.Position - Left.Position;
	if(SegmentLength <= 0.0) return Left.Value;
	
	double LocalT = (T - Left.Position) / SegmentLength;
	switch(Left.Interpolation)
	{
	case 0: return Left.Value;
	case 1: return FMath::Lerp(Left.Value, Right.Value, LocalT);
	case 2: return FMath::Lerp(Left.Value, Right.Value, LocalT * LocalT * (3.0 - 2.0 * LocalT));
	default: return FMath::Lerp(Left.Value, Right.Value, LocalT);
	}
}

bool UVexKitNodeAttribFromParm::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribFromParmParameter>();

	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if(!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if(Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 ElemNum = VCI.SourceElem;
		switch(Param.ParmType)
		{
		case EVexKit_ParmType::INTEGER: SetAttrib<int64>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.IntegerValue); break;
		case EVexKit_ParmType::FLOAT: SetAttrib<double>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.FloatValue); break;
		case EVexKit_ParmType::VECTOR2: SetAttrib<FVector2D>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.Vector2Value); break;
		case EVexKit_ParmType::VECTOR3: SetAttrib<FVector>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.Vector3Value); break;
		case EVexKit_ParmType::VECTOR4: SetAttrib<FVector4>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.Vector4Value); break;
		case EVexKit_ParmType::STRING: SetAttrib<FString>(VCI, AttribOwner, Param.AttributeName, ElemNum, Param.StringValue); break;
		case EVexKit_ParmType::RAMP:
			{
				double T = 0.0;
				if(!Param.RampInputAttribute.IsEmpty())
				{
					FVexKit_Attribute* InputAttrib = OutGeo.GetAttrib(AttribOwner, FName(Param.RampInputAttribute));
					if(InputAttrib)
					{
						if(InputAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Float0) T = GetAttrib<double>(VCI, AttribOwner, Param.RampInputAttribute, ElemNum);
						else if(InputAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Int0) T = static_cast<double>(GetAttrib<int64>(VCI, AttribOwner, Param.RampInputAttribute, ElemNum));
					}
				}
				else { int64 NumElems = OutGeo.GetNumElem(AttribOwner); T = NumElems > 1 ? static_cast<double>(ElemNum) / static_cast<double>(NumElems - 1) : 0.0; }
				SetAttrib<double>(VCI, AttribOwner, Param.AttributeName, ElemNum, SampleRamp(Param.RampPoints, T));
			}
			break;
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
