#include "VexKitNode/VexKitNodeBox.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeBox::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeBoxParameter>();

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.SetNum(1);
	Ctx.GeoInput.CopyInputsToOutputs();
	
	// 根据PrimitiveType决定是否使用Divisions
	const bool bUseDivisions = Param.PrimitiveType == EVexKitBoxPrimitiveType::PolygonMesh || Param.PrimitiveType == EVexKitBoxPrimitiveType::Mesh;
	const int32 DivX = bUseDivisions ? FMath::Max(1, Param.Divisions.X) : 1;
	const int32 DivY = bUseDivisions ? FMath::Max(1, Param.Divisions.Y) : 1;
	const int32 DivZ = bUseDivisions ? FMath::Max(1, Param.Divisions.Z) : 1;
	const FVector ScaledSize = Param.Size * Param.UniformScale;
	const FVector HalfSize = ScaledSize * 0.5;
	const FTransform Transform(Param.Rotate.Quaternion(), Param.Center, FVector::OneVector);

	// Points模式只生成点
	if (Param.PrimitiveType == EVexKitBoxPrimitiveType::Points)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<FVector> Corners = {
				FVector(-HalfSize.X, -HalfSize.Y, -HalfSize.Z), FVector(HalfSize.X, -HalfSize.Y, -HalfSize.Z),
				FVector(HalfSize.X, HalfSize.Y, -HalfSize.Z), FVector(-HalfSize.X, HalfSize.Y, -HalfSize.Z),
				FVector(-HalfSize.X, -HalfSize.Y, HalfSize.Z), FVector(HalfSize.X, -HalfSize.Y, HalfSize.Z),
				FVector(HalfSize.X, HalfSize.Y, HalfSize.Z), FVector(-HalfSize.X, HalfSize.Y, HalfSize.Z)
			};
			for (const FVector& C : Corners) AddPoint(VCI, Transform.TransformPosition(C));
		});
		Ctx.Commit();
		InNode.FetchLog(Ctx);
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		auto MakeFace = [&](TFunction<FVector(double, double)> PosFunc, int32 DivU, int32 DivV, bool bFlip)
		{
			TArray<TArray<int64>> Grid;
			Grid.SetNum(DivV + 1);
			for (int32 V = 0; V <= DivV; V++)
			{
				Grid[V].SetNum(DivU + 1);
				for (int32 U = 0; U <= DivU; U++)
				{
					double Tu = U / static_cast<double>(DivU);
					double Tv = V / static_cast<double>(DivV);
					Grid[V][U] = AddPoint(VCI, Transform.TransformPosition(PosFunc(Tu, Tv)));
				}
			}
			for (int32 V = 0; V < DivV; V++)
				for (int32 U = 0; U < DivU; U++)
				{
					if (bFlip)
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[V][U], Grid[V+1][U], Grid[V+1][U+1], Grid[V][U+1]});
					else
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Grid[V][U], Grid[V][U+1], Grid[V+1][U+1], Grid[V+1][U]});
				}
		};

		// -Z面 (底)
		MakeFace([&](double U, double V) { return FVector((U - 0.5) * ScaledSize.X, (V - 0.5) * ScaledSize.Y, -HalfSize.Z); }, DivX, DivY, true);
		// +Z面 (顶)
		MakeFace([&](double U, double V) { return FVector((U - 0.5) * ScaledSize.X, (V - 0.5) * ScaledSize.Y, HalfSize.Z); }, DivX, DivY, false);
		// -X面
		MakeFace([&](double U, double V) { return FVector(-HalfSize.X, (U - 0.5) * ScaledSize.Y, (V - 0.5) * ScaledSize.Z); }, DivY, DivZ, true);
		// +X面
		MakeFace([&](double U, double V) { return FVector(HalfSize.X, (U - 0.5) * ScaledSize.Y, (V - 0.5) * ScaledSize.Z); }, DivY, DivZ, false);
		// -Y面
		MakeFace([&](double U, double V) { return FVector((U - 0.5) * ScaledSize.X, -HalfSize.Y, (V - 0.5) * ScaledSize.Z); }, DivX, DivZ, false);
		// +Y面
		MakeFace([&](double U, double V) { return FVector((U - 0.5) * ScaledSize.X, HalfSize.Y, (V - 0.5) * ScaledSize.Z); }, DivX, DivZ, true);

		if (Param.bAddVertexNormals)
			AddAttrib(VCI, EVexKit_AttribOwner::VERTEX, TEXT("N"), FVector::ZeroVector);
	});
	Ctx.Commit();

	// 合并角点 - 通过遍历点并合并距离接近的点
	if (Param.bConsolidateCornerPoints)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		
		// 使用简单的点融合逻辑
		TMap<int64, int64> PointRemap;
		TSet<int64> Processed;
		const double FuseDist = 0.001;
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 NumPts = GetNumPoint(VCI);
			TArray<FVector> Positions;
			for (int64 I = 0; I < NumPts; I++)
				Positions.Add(GetP(VCI, I));
			
			for (int64 I = 0; I < NumPts; I++)
			{
				if (Processed.Contains(I)) continue;
				Processed.Add(I);
				for (int64 J = I + 1; J < NumPts; J++)
				{
					if (Processed.Contains(J)) continue;
					if (FVector::DistSquared(Positions[I], Positions[J]) <= FuseDist * FuseDist)
					{
						PointRemap.Add(J, I);
						Processed.Add(J);
					}
				}
			}
			
			// 重映射prim中的点
			int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
				bool bChanged = false;
				for (int64& Pt : PrimPts)
				{
					if (int64* Remap = PointRemap.Find(Pt))
					{
						Pt = *Remap;
						bChanged = true;
					}
				}
				if (bChanged) SetPrimPoints(VCI, PrimId, PrimPts);
			}
			
			// 删除被合并的点
			TArray<int64> ToRemove;
			for (auto& Pair : PointRemap) ToRemove.Add(Pair.Key);
			ToRemove.Sort([](int64 A, int64 B) { return A > B; });
			for (int64 Pt : ToRemove) RemovePoint(VCI, Pt);
		});
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
