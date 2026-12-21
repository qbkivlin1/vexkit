#include "VexKitFunctionInternal.h"

#include <type_traits>

namespace
{
	template <typename T>
	void InitInstancedStructFromValue_Internal(const UScriptStruct* ScriptStruct, const T& Value, FInstancedStruct& OutStruct)
	{
		if (!ScriptStruct)
		{
			return;
		}

		OutStruct.InitializeAs(ScriptStruct);
		uint8* Memory = OutStruct.GetMutableMemory();
		if (!Memory)
		{
			return;
		}

		if constexpr (std::is_same_v<T, int64>)
		{
			if (ScriptStruct == FVexKit_Int::StaticStruct())
			{
				reinterpret_cast<FVexKit_Int*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, double>)
		{
			if (ScriptStruct == FVexKit_Float::StaticStruct())
			{
				reinterpret_cast<FVexKit_Float*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, FString>)
		{
			if (ScriptStruct == FVexKit_String::StaticStruct())
			{
				reinterpret_cast<FVexKit_String*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<int64>>)
		{
			if (ScriptStruct == FVexKit_IntArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_IntArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<double>>)
		{
			if (ScriptStruct == FVexKit_FloatArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_FloatArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FString>>)
		{
			if (ScriptStruct == FVexKit_StringArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_StringArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector2D>>)
		{
			if (ScriptStruct == FVexKit_Vec2Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec2Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector>>)
		{
			if (ScriptStruct == FVexKit_Vec3Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec3Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector4>>)
		{
			if (ScriptStruct == FVexKit_Vec4Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec4Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Mat2>>)
		{
			if (ScriptStruct == FVexKit_Mat2Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Mat2Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Mat3>>)
		{
			if (ScriptStruct == FVexKit_Mat3Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Mat3Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FMatrix>>)
		{
			if (ScriptStruct == FVexKit_Mat4Array::StaticStruct())
			{
				const TArray<FVexKit_Mat4>& ValueAsMat4 = *reinterpret_cast<const TArray<FVexKit_Mat4>*>(&Value);
				reinterpret_cast<FVexKit_Mat4Array*>(Memory)->Value = ValueAsMat4;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Dict>>)
		{
			if (ScriptStruct == FVexKit_DictArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_DictArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Void>>)
		{
			if (ScriptStruct == FVexKit_VoidArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_VoidArray*>(Memory)->Value = Value;
				return;
			}
		}

		ScriptStruct->CopyScriptStruct(Memory, reinterpret_cast<const uint8*>(&Value));
	}
}

int64 VexKit_Func::Topology::AddPoint(FVexKit_VexContextInstance& VCI, const int64& PtNum)
{
	VCI.GeoCommandQueue.PointAdd.Add({.SrcPt = PtNum});
	return VCI.NumPoint + VCI.GeoCommandQueue.PointAdd.Num()-1;
}

int64 VexKit_Func::Topology::AddPoint(FVexKit_VexContextInstance& VCI, const FVector& Pos)
{
	VCI.GeoCommandQueue.PointAdd.Add({.Pos = Pos});
	return VCI.NumPoint + VCI.GeoCommandQueue.PointAdd.Num()-1;
}

void VexKit_Func::Topology::RemovePoint(FVexKit_VexContextInstance& VCI, const int64& PtNum, bool bAndPrims)
{
	if(PtNum == VexKit_INDEX_NONE_64) { return; }
	VCI.GeoCommandQueue.PointRemove.Add({.ObjId = PtNum, .bRemoveWith = bAndPrims});
}

void VexKit_Func::Topology::RemovePrim(FVexKit_VexContextInstance& VCI, const int64& PrimNum, bool bAndPoints)
{
	if(PrimNum == VexKit_INDEX_NONE_64) { return; }
	VCI.GeoCommandQueue.PrimRemove.Add({.ObjId = PrimNum, .bRemoveWith = bAndPoints});
}

void VexKit_Func::Topology::SetPrimPoints(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const TArray<int64>& PtNums)
{
	TArray<int64> VtxNums = GetPrimVertices(VCI,PrimNum);

	int64 NumVtx = VtxNums.Num();
	int64 NumPt = PtNums.Num();
	for(int64 I = 0, N = FMath::Max(NumVtx, NumPt); I < N; I++)
	{
		if(I < NumPt && I < NumVtx) // rewire vtx.
		{
			SetVertexPoint(VCI, VexKit_INDEX_NONE_64, VtxNums[I], PtNums[I]);
		}
		else if(NumPt <= I && I < NumVtx) // remove vtx.
		{
			RemoveVertex(VCI,VtxNums[I]);
		}
		else if(NumVtx <= I && I < NumPt) // add vtx.
		{
			AddVertex(VCI, PrimNum, PtNums[I]);
		}
	}
}

void VexKit_Func::Topology::RemoveVertex(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex)
{
	if(LinearVertexIndex == VexKit_INDEX_NONE_64) { return; }
	VCI.GeoCommandQueue.VertexRemove.Add({.ObjId = LinearVertexIndex, .bRemoveWith = false});
}

int64 VexKit_Func::Topology::AddPrim(FVexKit_VexContextInstance& VCI, const EVexKit_PrimitiveType& PrimType)
{
	VCI.GeoCommandQueue.PrimAdd.Add({.PrimType = PrimType });
	return VCI.NumPrimitive + VCI.GeoCommandQueue.PrimAdd.Num()-1;
}

int64 VexKit_Func::Topology::AddVertex(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& PtNum)
{
	VCI.GeoCommandQueue.VertexAdd.Add({.PrimNum = PrimNum, .PtNum = PtNum});
	return VCI.NumVertex + VCI.GeoCommandQueue.VertexAdd.Num()-1;
}

void VexKit_Func::Topology::SetVertexPoint(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
	const int64& VtxToPrim, const int64& PtNum)
{
	VCI.GeoCommandQueue.VertexRewires.Add({.PrimNum = PrimNum, .VtxIdx = VtxToPrim, .PtNum = PtNum});
}

int64 VexKit_Func::Topology::AddPrim(FVexKit_VexContextInstance& VCI,
	const EVexKit_PrimitiveType& PrimType, const TArray<int64>& PtNums)
{
	const int64 PrimNum = AddPrim(VCI, PrimType);
	for (const int64& PtNum : PtNums)
	{
		AddVertex(VCI, PrimNum, PtNum);
	}
	return PrimNum;
}

int64 VexKit_Func::Topology::GetNumPoint(FVexKit_VexContextInstance& VCI, const int64& Geometry)
{
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	return GeoInput.Inputs.IsValidIndex(Geometry) ? GeoInput.Inputs[Geometry].GetNumPoint() : 0;
}

int64 VexKit_Func::Topology::GetNumPrim(FVexKit_VexContextInstance& VCI, const int64& Geometry)
{
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	return GeoInput.Inputs.IsValidIndex(Geometry) ? GeoInput.Inputs[Geometry].GetNumPrim() : 0;
}

int64 VexKit_Func::Topology::GetNumVertex(FVexKit_VexContextInstance& VCI, const int64& Geometry)
{
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	return GeoInput.Inputs.IsValidIndex(Geometry) ? GeoInput.Inputs[Geometry].GetNumVertex() : 0;
}

TArray<int64> VexKit_Func::Topology::GetPointPrims(FVexKit_VexContextInstance& VCI, const int64& PtNum,
	const int64& Geometry)
{
	TArray<int64> Result;
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& PrimOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return Result;
	
	int64 VertexOffsetCurrent = PointToVertexOffset;
	do
	{
		const int64 VertexToPrimOffset = Topology.VertexToPrimitive[VertexOffsetCurrent];
		if(VertexToPrimOffset != VexKit_INDEX_NONE_64)
		{
			int64 PrimIndex = PrimOffsetToIndex[VertexToPrimOffset];
			Result.AddUnique(PrimIndex);
		};
		VertexOffsetCurrent = Topology.VertexToVertexNext[VertexOffsetCurrent];
	}
	while(VertexOffsetCurrent != PointToVertexOffset);
	return Result;
}

int64 VexKit_Func::Topology::GetPointVertex(FVexKit_VexContextInstance& VCI, const int64& PtNum,
	const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return Result;
	
	const int64 VertexIndex = VertexOffsetToIndex[PointToVertexOffset];
	Result = VertexIndex;
	return Result;
}

TArray<int64> VexKit_Func::Topology::GetPointVertices(FVexKit_VexContextInstance& VCI, const int64& PtNum,
	const int64& Geometry)
{
	TArray<int64> Result;
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return Result;
	
	int64 VertexOffsetCurrent = PointToVertexOffset;
	do
	{
		const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
		Result.Push(VertexIndex);
		VertexOffsetCurrent = Topology.VertexToVertexNext[VertexOffsetCurrent];
	}
	while(VertexOffsetCurrent != PointToVertexOffset);

	return Result;
}

TArray<int64> VexKit_Func::Topology::GetPointNeighborPoints(FVexKit_VexContextInstance& VCI, const int64& PtNum,
	const int64& Geometry)
{
	TArray<int64> VtxIds = GetPointVertices(VCI, PtNum, Geometry);
	TArray<int64> Result;
	Result.Reserve(VtxIds.Num());
	for (const int64& VtxId : VtxIds)
	{
		int64 VtxPrimNextId = GetVertexHedgeNext(VCI, VtxId, Geometry);
		int64 VtxPrimPrevId = GetVertexHedgePrev(VCI, VtxId, Geometry);
		int64 PtNextId = GetVertexPoint(VCI, VtxPrimNextId);
		int64 PtPrevId = GetVertexPoint(VCI, VtxPrimPrevId);
		Result.AddUnique(PtNextId);
		Result.AddUnique(PtPrevId);
	}
	return Result;
}

int64 VexKit_Func::Topology::GetPrimPoint(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
                                          const int64& VertexNum, const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return Result;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	for(int64 I = 0; I < VertexNum; I++)
	{
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}

	const int64 PointOffset = Topology.VertexToPoint[VertexOffsetCurrent];
	const int64 PointIndex = PointOffsetToIndex[PointOffset];
	Result = PointIndex;
	return Result;
}

TArray<int64> VexKit_Func::Topology::GetPrimPoints(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
	const int64& Geometry)
{
	TArray<int64> Result;
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	if(!Topology.PrimitiveToVertex.IsValidIndex(PrimOffset)) return Result;
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return Result;
	if(!Topology.VertexToPoint.IsValidIndex(PrimToVertexOffset) || !Topology.VertexToHedgeNext.IsValidIndex(PrimToVertexOffset)) return Result;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	int64 IterationCount = 0;
	const int64 MaxIterations = Topology.VertexToPoint.Num();
	do
	{
		if(!Topology.VertexToPoint.IsValidIndex(VertexOffsetCurrent) || !Topology.VertexToHedgeNext.IsValidIndex(VertexOffsetCurrent))
		{
			break;
		}
		const int64 PointOffset = Topology.VertexToPoint[VertexOffsetCurrent];
		if(PointOffset != VexKit_INDEX_NONE_64 && PointOffsetToIndex.IsValidIndex(PointOffset))
		{
			const int64 PointIndex = PointOffsetToIndex[PointOffset];
			Result.Push(PointIndex);
		}
		const int64 NextOffset = Topology.VertexToHedgeNext[VertexOffsetCurrent];
		if(NextOffset == VexKit_INDEX_NONE_64)
		{
			break;
		}
		VertexOffsetCurrent = NextOffset;
		IterationCount++;
	}while(VertexOffsetCurrent != PrimToVertexOffset && IterationCount <= MaxIterations);

	return Result;
}

int64 VexKit_Func::Topology::GetPrimVertex(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
	const int64& VertexNum, const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return Result;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	for(int64 I = 0; I < VertexNum; I++)
	{
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}
	
	const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
	Result = VertexIndex;
	return Result;
}

int64 VexKit_Func::Topology::GetPrimVertexCount(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
	const int64& Geometry)
{
	int64 Result = 0;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	if(PrimNum >= PrimIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return Result;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		Result++;
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
	return Result;
}

TArray<int64> VexKit_Func::Topology::GetPrimVertices(FVexKit_VexContextInstance& VCI, const int64& PrimNum,
	const int64& Geometry)
{
	TArray<int64> Result;
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return Result;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
		Result.Push(VertexIndex);	
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
	return Result;
}

int64 VexKit_Func::Topology::GetVertexPoint(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex,
	const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 PointOffset = Topology.VertexToPoint[VertexOffset];
	if(PointOffset == VexKit_INDEX_NONE_64) return Result;
	
	const int64 PointIndex = PointOffsetToIndex[PointOffset];
	Result = PointIndex;
	return Result;
}

int64 VexKit_Func::Topology::GetVertexPrim(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex,
	const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	auto& PrimOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 PrimOffset = Topology.VertexToPrimitive[VertexOffset];
	if(PrimOffset == VexKit_INDEX_NONE_64) return Result;
	
	const int64 PrimIndex = PrimOffsetToIndex[PrimOffset];
	Result = PrimIndex;
	return Result;
}

int64 VexKit_Func::Topology::GetVertexHedgeNext(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex,
	const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	FVexKit_ATITopology& VertexOffsetToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 VertexHedgeNextOffset = Topology.VertexToHedgeNext[VertexOffset];
	const int64 VertexHedgeNextIndex = VertexOffsetToOffset[VertexHedgeNextOffset];
	Result = VertexHedgeNextIndex;
	return Result;
}

int64 VexKit_Func::Topology::GetVertexHedgePrev(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex,
	const int64& Geometry)
{
	int64 Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VCI.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return Result;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	FVexKit_ATITopology& VertexOffsetToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return Result;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 VertexHedgePrevOffset = Topology.VertexToHedgePrev[VertexOffset];
	const int64 VertexHedgePrevIndex = VertexOffsetToOffset[VertexHedgePrevOffset];
	Result = VertexHedgePrevIndex;
	return Result;
}

template <typename T>
bool VexKit_Func::Attribute::AddAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass,
	const FString& Name, const T& DefaultValue)
{
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();
	const FVexKit_AttribEditId AttribEditId{.AttribOwner = AttribClass, .Name = FName(Name) };
	int32 AttribEditIndex;
	if(!VCI.GeoCommandQueue.AttribEditIndexMap.Contains(AttribEditId))
	{
		AttribEditIndex = VCI.GeoCommandQueue.AttribEdit.AddDefaulted();
		VCI.GeoCommandQueue.AttribEditIndexMap.Add(AttribEditId, AttribEditIndex);
	}
	else
	{
		AttribEditIndex = VCI.GeoCommandQueue.AttribEditIndexMap[AttribEditId];
	}
	
	FVexKit_GeoAttribEdit& NewGeoAttribEdit = VCI.GeoCommandQueue.AttribEdit[AttribEditIndex];
	NewGeoAttribEdit.TypeTermBase = TypeTermBase;
	NewGeoAttribEdit.AttribEditId = AttribEditId;
	NewGeoAttribEdit.bDoCreate = true;
	const VexKit_Static::FTypeTermBaseContext* TypeContext = VexKit_Static::GetTypeTermBaseToScriptStructMap().Find(TypeTermBase);
	if(!TypeContext || !TypeContext->ScriptStruct)
	{
		return false;
	}
	const UScriptStruct* ScriptStruct = TypeContext->ScriptStruct;
	FInstancedStruct InstancedStruct;
	InitInstancedStructFromValue_Internal(ScriptStruct, DefaultValue, InstancedStruct);
	NewGeoAttribEdit.DefaultValue = MoveTemp(InstancedStruct);
	NewGeoAttribEdit.CmdList = {};

	return true;
}

bool VexKit_Func::Attribute::RemoveAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass,
	const FString& AttributeName)
{
	const FName AttribName = FName(AttributeName);
	VCI.GeoCommandQueue.AttribRemoval[static_cast<uint8>(AttribClass)].Names.AddUnique(AttribName);
	return true;
}

const FVector& VexKit_Func::Attribute::GetP(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, TEXT("P"), ElementNum, Geometry);
}

TArray<FVector> VexKit_Func::Attribute::GetP_Batch(FVexKit_VexContextInstance& VCI, const TArray<int64>& ElementNumList, const int64& Geometry)
{
	TArray<FVector> Result;
	for (int64 ElementNum : ElementNumList)
	{
		Result.Add(GetP(VCI,ElementNum, Geometry));
	}
	return Result;
}

bool VexKit_Func::Attribute::SetP(FVexKit_VexContextInstance& VCI, const int64& ElementNum,
	const FVector& Value)
{
	return SetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, TEXT("P"), ElementNum, Value);
}

const EVexKit_PrimitiveType VexKit_Func::Attribute::GetPrimType(FVexKit_VexContextInstance& VCI,
	const int64& ElementNum, const int64& Geometry)
{
	return static_cast<EVexKit_PrimitiveType>(GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("PrimType"), ElementNum, Geometry));
}

bool VexKit_Func::Attribute::SetPrimType(FVexKit_VexContextInstance& VCI, const int64& ElementNum,
	const EVexKit_PrimitiveType& Value)
{
	return SetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("PrimType"), ElementNum, static_cast<int64>(Value));
}

template <std::derived_from<FVexKit_Primitive> T>
const T& VexKit_Func::Attribute::GetPrimBody(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry)
{
	const FVexKit_PrimitiveHandle& PrimitiveHandle = GetPrimAttrib<FVexKit_PrimitiveHandle>(VCI, TEXT("PrimBody"), ElementNum, Geometry);
	const UScriptStruct* PrimStruct = PrimitiveHandle.Prim.GetScriptStruct();
	if(!PrimStruct || !PrimitiveHandle.Prim.IsValid())
	{
		static const T DefaultPrim{};
		return DefaultPrim;
	}
	if constexpr (std::is_same_v<T, FVexKit_Primitive>)
	{
		if(PrimStruct != FVexKit_Primitive::StaticStruct()
			&& PrimStruct != FVexKit_PrimVolume::StaticStruct()
			&& PrimStruct != FVexKit_PrimPacked::StaticStruct())
		{
			static const T DefaultPrim{};
			return DefaultPrim;
		}
	}
	else if(PrimStruct != T::StaticStruct())
	{
		static const T DefaultPrim{};
		return DefaultPrim;
	}
	return PrimitiveHandle.Prim.Get<T>();
}
template const FVexKit_Primitive& VexKit_Func::Attribute::GetPrimBody<FVexKit_Primitive>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry);
template const FVexKit_PrimPacked& VexKit_Func::Attribute::GetPrimBody<FVexKit_PrimPacked>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry);
template const FVexKit_PrimVolume& VexKit_Func::Attribute::GetPrimBody<FVexKit_PrimVolume>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry);

template <std::derived_from<FVexKit_Primitive> T>
bool VexKit_Func::Attribute::SetPrimBody(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const T& InPrim)
{
	FVexKit_PrimitiveHandle PrimitiveHandle;
	PrimitiveHandle.Prim = FSharedStruct::Make(T::StaticStruct(), reinterpret_cast<const uint8*>(&InPrim));
	return SetPrimAttrib(VCI, TEXT("PrimBody"), ElementNum, PrimitiveHandle);
}
template bool VexKit_Func::Attribute::SetPrimBody<FVexKit_Primitive>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const FVexKit_Primitive& InPrim);
template bool VexKit_Func::Attribute::SetPrimBody<FVexKit_PrimPacked>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const FVexKit_PrimPacked& InPrim);
template bool VexKit_Func::Attribute::SetPrimBody<FVexKit_PrimVolume>(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const FVexKit_PrimVolume& InPrim);

bool VexKit_Func::Attribute::SetGroup(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const int64& Value)
{
	return SetAttrib<int64>(VCI, AttribClass, AttributeName, ElementNum, Value);
}

bool VexKit_Func::Attribute::ToggleGroup(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum)
{
	return SetAttrib<int64>(VCI, AttribClass, AttributeName, ElementNum, VexKit_INDEX_NONE_64, EVexKit_GeoMode::TOGGLE);
}
bool VexKit_Func::Attribute::SetVertexGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value)
{
	return SetAttrib<int64>(VCI, EVexKit_AttribOwner::VERTEX_GROUP, AttributeName, ElementNum, Value);
}
bool VexKit_Func::Attribute::SetPointGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value)
{
	return SetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT_GROUP, AttributeName, ElementNum, Value);
}
bool VexKit_Func::Attribute::SetPrimGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value)
{
	return SetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE_GROUP, AttributeName, ElementNum, Value);
}
const int64& VexKit_Func::Attribute::GetVertexGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<int64>(VCI, EVexKit_AttribOwner::VERTEX_GROUP, AttributeName, ElementNum, Geometry);
}
const int64& VexKit_Func::Attribute::GetPointGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT_GROUP, AttributeName, ElementNum, Geometry);
}
const int64& VexKit_Func::Attribute::GetPrimGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE_GROUP, AttributeName, ElementNum, Geometry);
}

int64 VexKit_Func::Attribute::GetEdgeGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName,
	const FVexKit_Edge& ElementNum, const int64& Geometry)
{
	const TArray<int64>& EdgeGroup = GetAttrib<TArray<int64>>(VCI, EVexKit_AttribOwner::EDGE_GROUP, AttributeName, ElementNum.PtNum0, Geometry);
	return EdgeGroup.Contains(ElementNum.PtNum1);
}

template <typename T>
bool VexKit_Func::Attribute::SetAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass,
	const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode,
	const int64& Geometry)
{
	const FVexKit_AttribEditId AttribEditId{.AttribOwner = AttribClass, .Name = FName(AttributeName) };
	int32 AttribEditIndex;
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();
	const VexKit_Static::FTypeTermBaseContext* TypeContext = VexKit_Static::GetTypeTermBaseToScriptStructMap().Find(TypeTermBase);
	const bool bIsPrimBody = (AttribClass == EVexKit_AttribOwner::PRIMITIVE && AttribEditId.Name == VexKit_Attrib_PrimBody);
	if(!TypeContext || !TypeContext->ScriptStruct)
	{
		return false;
	}
	const UScriptStruct* ScriptStruct = bIsPrimBody ? FVexKit_PrimitiveHandle::StaticStruct() : TypeContext->ScriptStruct;
	if(!ScriptStruct)
	{
		return false;
	}
	if(!VCI.GeoCommandQueue.AttribEditIndexMap.Contains(AttribEditId))
	{
		FVexKit_GeoAttribEdit NewGeoAttribEdit;
		NewGeoAttribEdit.TypeTermBase = TypeTermBase;
		NewGeoAttribEdit.AttribEditId = AttribEditId;
		NewGeoAttribEdit.bDoCreate = true;
		FInstancedStruct InstancedStruct;
		InstancedStruct.InitializeAs(ScriptStruct, nullptr);
		NewGeoAttribEdit.DefaultValue = MoveTemp(InstancedStruct);
		NewGeoAttribEdit.CmdList = {};
		AttribEditIndex = VCI.GeoCommandQueue.AttribEdit.Add(MoveTemp(NewGeoAttribEdit));
		VCI.GeoCommandQueue.AttribEditIndexMap.Add(AttribEditId, AttribEditIndex);
	}
	else
	{
		AttribEditIndex = VCI.GeoCommandQueue.AttribEditIndexMap[AttribEditId];	
	}
			
	FVexKit_GeoAttribEdit& GeoAttribEdit = VCI.GeoCommandQueue.AttribEdit[AttribEditIndex];
			
	if(GeoAttribEdit.TypeTermBase != TypeTermBase) { return false; };

	const int64& VertexNum = VexKit_INDEX_NONE_64;
			
	FVexKit_DataCommandAttribEdit DataCommandAttribEdit;
	DataCommandAttribEdit.ObjId = ElementNum;
	DataCommandAttribEdit.SecId = VertexNum;
	DataCommandAttribEdit.Mode = Mode;
	FInstancedStruct InstancedStruct;
	InitInstancedStructFromValue_Internal(ScriptStruct, Value, InstancedStruct);
	DataCommandAttribEdit.Data = MoveTemp(InstancedStruct);
	GeoAttribEdit.CmdList.Add(MoveTemp(DataCommandAttribEdit));
	return true;
}

template <typename T>
const T& VexKit_Func::Attribute::GetAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	static const T DefaultValue = T();
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();

	TArray<FVexKit_Geo>& InputGeos = VCI.Owner->GeoInput.Inputs;
	if(InputGeos.Num() <= Geometry) { return DefaultValue; };
	FVexKit_Geo& TargetGeo = InputGeos[Geometry];

	auto& [IndexToOffset, OffsetToIndex] = TargetGeo.Indices.Get(AttribClass);
	if(IndexToOffset.Num() <= ElementNum) { return DefaultValue; };

	const FName AttribName = FName(AttributeName);
	FVexKit_Attribute* Attribute = TargetGeo.GetAttrib(AttribClass, AttribName);
	if(Attribute == nullptr) { return DefaultValue; };
	if(Attribute->TypeTermBase != TypeTermBase) { return DefaultValue; };

	const int64& Offset = IndexToOffset[ElementNum];
	if(Offset == VexKit_INDEX_NONE_64 || Offset < 0 || !Attribute->IsValidIndex(Offset)) { return DefaultValue; }
	return (*Attribute)[Offset].GetMutableRef<T>();
}

template <typename T>
bool VexKit_Func::Attribute::SetVertexAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry)
{
	return SetAttrib(VCI, EVexKit_AttribOwner::VERTEX, AttributeName, ElementNum, Value, Mode, Geometry);
}
template <typename T>
bool VexKit_Func::Attribute::SetPointAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry)
{
	return SetAttrib(VCI, EVexKit_AttribOwner::POINT, AttributeName, ElementNum, Value, Mode, Geometry);
}
template <typename T>
bool VexKit_Func::Attribute::SetPrimAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry)
{
	return SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, AttributeName, ElementNum, Value, Mode, Geometry);
}
template <typename T>
bool VexKit_Func::Attribute::SetGlobalAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry)
{
	return SetAttrib(VCI, EVexKit_AttribOwner::GLOBAL, AttributeName, ElementNum, Value, Mode, Geometry);
}
template <typename T>
const T& VexKit_Func::Attribute::GetVertexAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<T>(VCI, EVexKit_AttribOwner::VERTEX, AttributeName, ElementNum, Geometry);
}
template <typename T>
const T& VexKit_Func::Attribute::GetPointAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<T>(VCI, EVexKit_AttribOwner::POINT, AttributeName, ElementNum, Geometry);
}
template <typename T>
const T& VexKit_Func::Attribute::GetPrimAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<T>(VCI, EVexKit_AttribOwner::PRIMITIVE, AttributeName, ElementNum, Geometry);
}
template <typename T>
const T& VexKit_Func::Attribute::GetGlobalAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry)
{
	return GetAttrib<T>(VCI, EVexKit_AttribOwner::GLOBAL, AttributeName, ElementNum, Geometry);
}

const FVexKit_TypeTermBase& VexKit_Func::Attribute::GetAttribType(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& Geometry)
{
	static const FVexKit_TypeTermBase InvalidType = FVexKit_TypeTermBase();
	
	TArray<FVexKit_Geo>& InputGeos = VCI.Owner->GeoInput.Inputs;
	if(InputGeos.Num() <= Geometry) { return InvalidType; };
	FVexKit_Geo& TargetGeo = InputGeos[Geometry];

	const FName AttribName = FName(AttributeName);
	FVexKit_Attribute* Attribute = TargetGeo.GetAttrib(AttribClass, AttribName);
	if(Attribute == nullptr) { return InvalidType; };

	return Attribute->TypeTermBase;
}

const FVexKit_TypeTermBase& VexKit_Func::Attribute::GetVertexAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry)
{
	return GetAttribType(VCI, EVexKit_AttribOwner::VERTEX, AttributeName, Geometry);
}

const FVexKit_TypeTermBase& VexKit_Func::Attribute::GetPointAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry)
{
	return GetAttribType(VCI, EVexKit_AttribOwner::POINT, AttributeName, Geometry);
}

const FVexKit_TypeTermBase& VexKit_Func::Attribute::GetPrimAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry)
{
	return GetAttribType(VCI, EVexKit_AttribOwner::PRIMITIVE, AttributeName, Geometry);
}

const FVexKit_TypeTermBase& VexKit_Func::Attribute::GetGlobalAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry)
{
	return GetAttribType(VCI, EVexKit_AttribOwner::GLOBAL, AttributeName, Geometry);
}



#define DEFINE_VEXKIT_ATTRIB_TEMPLATE(T) \
template bool VexKit_Func::Attribute::AddAttrib<T>(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& Name, const T& DefaultValue); \
template bool VexKit_Func::Attribute::SetAttrib<T>(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry); \
template bool VexKit_Func::Attribute::SetVertexAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry); \
template bool VexKit_Func::Attribute::SetPointAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry); \
template bool VexKit_Func::Attribute::SetPrimAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry); \
template bool VexKit_Func::Attribute::SetGlobalAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode, const int64& Geometry); \
template const T& VexKit_Func::Attribute::GetAttrib<T>(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const int64& Geometry); \
template const T& VexKit_Func::Attribute::GetVertexAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry); \
template const T& VexKit_Func::Attribute::GetPointAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry); \
template const T& VexKit_Func::Attribute::GetPrimAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry); \
template const T& VexKit_Func::Attribute::GetGlobalAttrib<T>(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry); 
DEFINE_VEXKIT_ATTRIB_TEMPLATE(int64)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(double)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FString)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVector2D)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVector)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVector4)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVexKit_Mat2)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVexKit_Mat3)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FMatrix)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(FVexKit_Dict)

DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<int64>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<double>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FString>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVector2D>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVector>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVector4>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVexKit_Mat2>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVexKit_Mat3>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FMatrix>)
DEFINE_VEXKIT_ATTRIB_TEMPLATE(TArray<FVexKit_Dict>)
#undef DEFINE_VEXKIT_ATTRIB_TEMPLATE
