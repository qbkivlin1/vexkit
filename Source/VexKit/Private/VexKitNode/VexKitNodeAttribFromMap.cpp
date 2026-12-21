#include "VexKitNode/VexKitNodeAttribFromMap.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Engine/Texture2D.h"

bool UVexKitNodeAttribFromMap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribFromMapParameter>();

	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	UTexture2D* Texture = Param.Texture.LoadSynchronous();
	if(!Texture) { InNode.Log += TEXT("No texture specified or failed to load texture\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if(!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if(Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	FVexKit_Attribute* UVAttrib = OutGeo.GetAttrib(AttribOwner, FName(Param.UVAttribute));
	if(!UVAttrib) { InNode.Log += FString::Printf(TEXT("UV attribute '%s' not found\n"), *Param.UVAttribute); return false; }

	FTexturePlatformData* PlatformData = Texture->GetPlatformData();
	if(!PlatformData || PlatformData->Mips.Num() == 0) { InNode.Log += TEXT("Texture platform data not available\n"); return false; }

	const int32 Width = PlatformData->Mips[0].SizeX, Height = PlatformData->Mips[0].SizeY;
	if(Width == 0 || Height == 0) { InNode.Log += TEXT("Texture has zero dimensions\n"); return false; }

	FBulkData& BulkData = PlatformData->Mips[0].BulkData;
	const bool bWasLocked = BulkData.IsLocked();
	const FColor* MipData = nullptr;
	if(!bWasLocked)
	{
		MipData = static_cast<const FColor*>(BulkData.LockReadOnly());
		if(!MipData)
		{
			InNode.Log += TEXT("Failed to lock texture data; using default sample values\n");
			BulkData.Unlock();
		}
	}
	else
	{
		InNode.Log += TEXT("Texture bulk data is locked; using default sample values\n");
	}
	const bool bUseFallback = bWasLocked || !MipData;

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 ElemNum = VCI.SourceElem;
		FVector2D UV;
		const FVexKit_TypeTermBase& UVType = UVAttrib->TypeTermBase;
		
		if(UVType == VexKit_Static::TypeTermBase::Vec20) UV = GetAttrib<FVector2D>(VCI, AttribOwner, Param.UVAttribute, ElemNum);
		else if(UVType == VexKit_Static::TypeTermBase::Vec30) { FVector UV3 = GetAttrib<FVector>(VCI, AttribOwner, Param.UVAttribute, ElemNum); UV = FVector2D(UV3.X, UV3.Y); }
		else return;

		double FloatValue = 0.0;
		FVector VectorValue = FVector::ZeroVector;
		if(!bUseFallback)
		{
			const double U = FMath::Frac(UV.X), V = FMath::Frac(UV.Y);
			const int32 X = FMath::Clamp(static_cast<int32>(U * Width), 0, Width - 1);
			const int32 Y = FMath::Clamp(static_cast<int32>(V * Height), 0, Height - 1);
			const FLinearColor SampledColor(MipData[Y * Width + X]);
			switch(Param.MapType)
			{
			case EVexKit_MapType::COLOR: VectorValue = FVector(SampledColor.R, SampledColor.G, SampledColor.B); break;
			case EVexKit_MapType::ALPHA: FloatValue = SampledColor.A; break;
			case EVexKit_MapType::LUMINANCE: FloatValue = SampledColor.GetLuminance(); break;
			case EVexKit_MapType::RED: FloatValue = SampledColor.R; break;
			case EVexKit_MapType::GREEN: FloatValue = SampledColor.G; break;
			case EVexKit_MapType::BLUE: FloatValue = SampledColor.B; break;
			}
		}

		FloatValue = FloatValue * Param.Scale + Param.Bias;
		VectorValue = VectorValue * Param.Scale + FVector(Param.Bias);

		if(Param.MapType == EVexKit_MapType::COLOR) SetAttrib<FVector>(VCI, AttribOwner, Param.AttributeName, ElemNum, VectorValue);
		else SetAttrib<double>(VCI, AttribOwner, Param.AttributeName, ElemNum, FloatValue);
	});

	if(!bWasLocked && MipData)
	{
		BulkData.Unlock();
	}
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
