#include "VexKitNode/VexKitNodeBooleanFracture.h"
#include "VexKitNode/VexKitNodeBoolean.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

void UVexKitNodeBooleanFracture::ComputeNormals(FVexKit_VexContext& Ctx, const FVexKitNodeBooleanFractureParameter& Param, const TSet<int64>& InteriorPrims)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const double InteriorCuspRad = FMath::DegreesToRadians(Param.InteriorCuspAngle);
	const double ExteriorCuspRad = FMath::DegreesToRadians(Param.ExteriorCuspAngle);
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> NeighborPrims = GetPointPrims(VCI, VCI.SourceElem);
		if (NeighborPrims.Num() == 0) return;
		
		FVector AvgNormal = FVector::ZeroVector;
		int32 Count = 0;
		
		for (int64 PrimId : NeighborPrims)
		{
			bool bIsInterior = InteriorPrims.Contains(PrimId);
			
			if (bIsInterior && !Param.bComputeInteriorNormals) continue;
			if (!bIsInterior && Param.ExteriorNormals == EVexKit_FractureNormalMode::None) continue;
			if (!bIsInterior && Param.ExteriorNormals == EVexKit_FractureNormalMode::Preserve)
			{
				FVector ExistingN = GetPointAttrib<FVector>(VCI, TEXT("N"), VCI.SourceElem);
				if (!ExistingN.IsNearlyZero()) continue;
			}
			
			TArray<FVector> Positions = GetP_Batch(VCI, GetPrimPoints(VCI, PrimId));
			FVector PrimN = VexKit_Math::GetPrimNormal(Positions);
			AvgNormal += PrimN;
			Count++;
		}
		
		if (Count > 0)
		{
			AvgNormal.Normalize();
			SetPointAttrib(VCI, TEXT("N"), VCI.SourceElem, AvgNormal);
		}
	});
}

void UVexKitNodeBooleanFracture::AssignPieceNames(FVexKit_VexContext& Ctx, const FVexKitNodeBooleanFractureParameter& Param)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	// 使用连通性分析分配piece编号
	TMap<int64, int64> PrimToPiece;
	int64 NextPieceId = 0;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 NumPrims = GetNumPrim(VCI);
		TSet<int64> Visited;
		
		for (int64 StartPrim = 0; StartPrim < NumPrims; StartPrim++)
		{
			if (Visited.Contains(StartPrim)) continue;
			
			// BFS找连通的面
			TArray<int64> Queue;
			Queue.Add(StartPrim);
			Visited.Add(StartPrim);
			
			while (Queue.Num() > 0)
			{
				int64 CurrPrim = Queue.Pop();
				PrimToPiece.Add(CurrPrim, NextPieceId);
				
				// 找相邻面（共享边的面）
				TArray<int64> PrimPts = GetPrimPoints(VCI, CurrPrim);
				for (int32 I = 0; I < PrimPts.Num(); I++)
				{
					int64 Pt0 = PrimPts[I];
					int64 Pt1 = PrimPts[(I + 1) % PrimPts.Num()];
					
					TArray<int64> Prims0 = GetPointPrims(VCI, Pt0);
					TArray<int64> Prims1 = GetPointPrims(VCI, Pt1);
					
					for (int64 NeighborPrim : Prims0)
					{
						if (NeighborPrim == CurrPrim || Visited.Contains(NeighborPrim)) continue;
						if (Prims1.Contains(NeighborPrim))
						{
							Queue.Add(NeighborPrim);
							Visited.Add(NeighborPrim);
						}
					}
				}
			}
			NextPieceId++;
		}
		
		// 设置属性
		for (const auto& Pair : PrimToPiece)
		{
			FString PieceName;
			if (Param.NameAttribute == EVexKit_FractureNameMode::Append)
			{
				FString ExistingName = GetPrimAttrib<FString>(VCI, TEXT("name"), Pair.Key);
				if (!ExistingName.IsEmpty())
					PieceName = FString::Printf(TEXT("%s%s%s%lld"), *Param.FractureNamespace, *ExistingName, *Param.PiecePrefix, Pair.Value);
				else
					PieceName = FString::Printf(TEXT("%s%lld"), *Param.PiecePrefix, Pair.Value);
			}
			else
			{
				PieceName = FString::Printf(TEXT("%s%lld"), *Param.PiecePrefix, Pair.Value);
			}
			
			SetPrimAttrib(VCI, TEXT("name"), Pair.Key, PieceName);
			SetPrimAttrib(VCI, Param.AttributeNamePrefix + Param.PrimitivePiece, Pair.Key, Pair.Value);
		}
	});
}

void UVexKitNodeBooleanFracture::BuildConstraintGeometry(FVexKit_VexContext& Ctx, const TArray<TPair<int64, int64>>& AdjacentPieces)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	// 约束几何体在第二个输出
	if (Ctx.GeoInput.Outputs.Num() < 2) return;
	
	FVexKit_VexContext CtxConstraint;
	CtxConstraint.GeoInput.Outputs.Add(FVexKit_Geo());
	CtxConstraint.GeoInput.Inputs = CtxConstraint.GeoInput.Outputs;
	
	CtxConstraint.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TSet<int64> AllPieces;
		for (const auto& Pair : AdjacentPieces)
		{
			AllPieces.Add(Pair.Key);
			AllPieces.Add(Pair.Value);
		}
		
		// 为每个piece创建一个点
		TMap<int64, int64> PieceToPoint;
		for (int64 PieceId : AllPieces)
		{
			int64 PtId = AddPoint(VCI, FVector::ZeroVector); // 位置稍后更新
			PieceToPoint.Add(PieceId, PtId);
			SetPointAttrib(VCI, TEXT("piece"), PtId, PieceId);
		}
		
		// 创建连接线
		TSet<FVexKit_Edge> AddedEdges;
		for (const auto& Pair : AdjacentPieces)
		{
			FVexKit_Edge E(Pair.Key, Pair.Value);
			if (!AddedEdges.Contains(E))
			{
				AddedEdges.Add(E);
				int64* Pt0 = PieceToPoint.Find(Pair.Key);
				int64* Pt1 = PieceToPoint.Find(Pair.Value);
				if (Pt0 && Pt1)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {*Pt0, *Pt1});
			}
		}
	});
	CtxConstraint.Commit();
	
	Ctx.GeoInput.Outputs[1] = CtxConstraint.GeoInput.Outputs[0];
}

bool UVexKitNodeBooleanFracture::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeBooleanFractureParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Boolean Fracture requires two inputs.\n");
		return false;
	}
	
	// 使用Boolean节点进行Shatter操作
	FVexKitNodeBooleanParameter BoolParam;
	BoolParam.Operation = EVexKit_BooleanOperation::Shatter;
	BoolParam.ToleranceDigits = Param.ToleranceDigits;
	BoolParam.bTriangulateOutput = !Param.bDetriangulate;
	BoolParam.InputCount = 2;
	BoolParam.OutputCount = 1;
	
	FVexKitDataNode BoolNode;
	BoolNode.GeoInput = InNode.GeoInput;
	BoolNode.Parameter = FInstancedStruct::Make(BoolParam);
	
	UVexKitNodeBoolean* BoolCDO = Cast<UVexKitNodeBoolean>(UVexKitNodeBoolean::StaticClass()->ClassDefaultObject);
	if (!BoolCDO->Cook(BoolNode))
	{
		InNode.Log += BoolNode.Log;
		return false;
	}
	InNode.Log += BoolNode.Log;
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs = BoolNode.GeoInput.Outputs;
	if (Ctx.GeoInput.Outputs.Num() < 2)
	{
		Ctx.GeoInput.Outputs.SetNum(2);
		Ctx.GeoInput.Outputs[1] = FVexKit_Geo();
	}
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	// 标记内部面（来自切割几何体的面）
	TSet<int64> InteriorPrims;
	FVexKit_SpinLock InteriorLock;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 MeshId = GetPrimAttrib<int64>(VCI, TEXT("__bool_mesh_id"), VCI.SourceElem);
		if (MeshId == 1) // 来自第二个输入（切割几何体）
		{
			InteriorLock.Lock();
			InteriorPrims.Add(VCI.SourceElem);
			InteriorLock.Unlock();
		}
	});
	Ctx.Reset();
	
	// 设置组
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		bool bIsInterior = InteriorPrims.Contains(VCI.SourceElem);
		if (bIsInterior && !Param.InteriorGroup.IsEmpty())
			SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.AttributeNamePrefix + Param.InteriorGroup, VCI.SourceElem, true);
		if (!bIsInterior && !Param.ExteriorGroup.IsEmpty())
			SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.AttributeNamePrefix + Param.ExteriorGroup, VCI.SourceElem, true);
	});
	Ctx.Commit();
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	// 计算法线
	ComputeNormals(Ctx, Param, InteriorPrims);
	Ctx.Commit();
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	// 分配piece名称
	AssignPieceNames(Ctx, Param);
	Ctx.Commit();
	
	// 构建约束几何体
	TArray<TPair<int64, int64>> AdjacentPieces;
	// 简化：这里不实现完整的相邻检测
	BuildConstraintGeometry(Ctx, AdjacentPieces);
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
