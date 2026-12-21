#include "VexKitNode/VexKitNodeUVTransform.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeUVTransform::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeUVTransformParameter>();

	if(Param.UVAttributeName.IsEmpty()) { InNode.Log += TEXT("UV attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if(!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	EVexKit_AttribOwner TargetOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	if(TargetOwner == EVexKit_AttribOwner::VERTEX)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI) {
			int64 VtxNum = VCI.SourceElem;
			FVector2D UV = GetVertexAttrib<FVector2D>(VCI, Param.UVAttributeName, VtxNum);
			UV = TransformUV(UV, Param.Translate, Param.Rotate, Param.Scale, Param.UniformScale, Param.Shear, Param.Pivot);
			SetVertexAttrib(VCI, Param.UVAttributeName, VtxNum, UV);
		});
	}
	else if(TargetOwner == EVexKit_AttribOwner::POINT)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			int64 PtNum = VCI.SourceElem;
			FVector2D UV = GetPointAttrib<FVector2D>(VCI, Param.UVAttributeName, PtNum);
			UV = TransformUV(UV, Param.Translate, Param.Rotate, Param.Scale, Param.UniformScale, Param.Shear, Param.Pivot);
			SetPointAttrib(VCI, Param.UVAttributeName, PtNum, UV);
		});
	}
	else { InNode.Log += TEXT("UV transform only supports Vertex or Point attribute class\n"); return false; }

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

FVector2D UVexKitNodeUVTransform::TransformUV(const FVector2D& UV, const FVector2D& Translate, double RotateDegrees, 
	const FVector2D& Scale, double UniformScale, const FVector2D& Shear, const FVector2D& Pivot)
{
	FVector2D Result = UV - Pivot;
	FVector2D FinalScale = Scale * UniformScale;
	Result.X *= FinalScale.X;
	Result.Y *= FinalScale.Y;
	double ShearX = Result.X + Result.Y * Shear.X;
	double ShearY = Result.Y + Result.X * Shear.Y;
	Result.X = ShearX;
	Result.Y = ShearY;
	if(FMath::Abs(RotateDegrees) > SMALL_NUMBER)
	{
		double RadAngle = FMath::DegreesToRadians(RotateDegrees);
		double CosAngle = FMath::Cos(RadAngle);
		double SinAngle = FMath::Sin(RadAngle);
		double RotX = Result.X * CosAngle - Result.Y * SinAngle;
		double RotY = Result.X * SinAngle + Result.Y * CosAngle;
		Result.X = RotX;
		Result.Y = RotY;
	}
	Result += Pivot + Translate;
	return Result;
}
