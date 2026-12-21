#include "VexKitNode/VexKitNodeTriDivide.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeTriDivide::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeTriDivideParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// Root-3 细分迭代
	for (int32 Level = 0; Level < Param.Root3Depth; Level++)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();

		// 收集三角形
		struct FTriData { int64 PrimId; TArray<int64> Points; TArray<FVector> Positions; double Area; };
		TArray<FTriData> Triangles;
		FVexKit_SpinLock Lock;

		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
			if (Type != EVexKit_PrimitiveType::POLYGON) return;
			
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			if (Pts.Num() != 3) return;
			
			TArray<FVector> Pos = GetP_Batch(VCI, Pts);
			double Area = VexKit_Math::GetTriangleArea(Pos[0], Pos[1], Pos[2]);
			
			if (Param.bUseMinArea && Area < Param.MinArea) return;
			
			FTriData Data;
			Data.PrimId = VCI.SourceElem;
			Data.Points = Pts;
			Data.Positions = Pos;
			Data.Area = Area;
			
			UE::TScopeLock ScopeLock(Lock);
			Triangles.Add(MoveTemp(Data));
		});
		Ctx.Reset();

		// Root-3 细分：在每个三角形中心添加点，连接到原顶点形成3个新三角形
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (const FTriData& Tri : Triangles)
			{
				// 计算三角形中心
				FVector Center = VexKit_Math::GetCenterPoint(Tri.Positions);
				int64 CenterPt = AddPoint(VCI, Center);

				// 创建3个新三角形：每个原顶点与相邻两顶点和中心形成三角形
				for (int32 I = 0; I < 3; I++)
				{
					int32 Next = (I + 1) % 3;
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Tri.Points[I], Tri.Points[Next], CenterPt});
				}

				RemovePrim(VCI, Tri.PrimId, false);
			}
		});
		Ctx.Commit();
	}

	// 边分割（按最长边）
	if (Param.bUseMinEdgeLength || Param.bUseNumberOfSplits)
	{
		int32 SplitCount = 0;
		int32 MaxSplits = Param.bUseNumberOfSplits ? Param.NumberOfSplits : INT32_MAX;

		while (SplitCount < MaxSplits)
		{
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();

			struct FSplitData { int64 PrimId; int32 LongestEdgeIdx; double LongestLen; TArray<int64> Points; TArray<FVector> Positions; };
			TArray<FSplitData> ToSplit;
			FVexKit_SpinLock Lock;

			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
				if (Type != EVexKit_PrimitiveType::POLYGON) return;
				
				TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
				if (Pts.Num() != 3) return;
				
				TArray<FVector> Pos = GetP_Batch(VCI, Pts);
				
				// 找最长边
				int32 LongestIdx = 0;
				double LongestLen = 0;
				for (int32 I = 0; I < 3; I++)
				{
					int32 Next = (I + 1) % 3;
					double Len = FVector::Dist(Pos[I], Pos[Next]);
					if (Len > LongestLen) { LongestLen = Len; LongestIdx = I; }
				}

				if (Param.bUseMinEdgeLength && LongestLen < Param.MinEdgeLength) return;

				FSplitData Data;
				Data.PrimId = VCI.SourceElem;
				Data.LongestEdgeIdx = LongestIdx;
				Data.LongestLen = LongestLen;
				Data.Points = Pts;
				Data.Positions = Pos;

				UE::TScopeLock ScopeLock(Lock);
				ToSplit.Add(MoveTemp(Data));
			});
			Ctx.Reset();

			if (ToSplit.Num() == 0) break;

			// 按最长边排序
			ToSplit.Sort([](const FSplitData& A, const FSplitData& B) { return A.LongestLen > B.LongestLen; });

			int32 ThisRoundSplits = FMath::Min(ToSplit.Num(), MaxSplits - SplitCount);
			TMap<FVexKit_Edge, int64> SplitMidpoints;

			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				for (int32 S = 0; S < ThisRoundSplits; S++)
				{
					const FSplitData& Data = ToSplit[S];
					int32 I = Data.LongestEdgeIdx;
					int32 Next = (I + 1) % 3;
					int32 Opp = (I + 2) % 3;

					FVexKit_Edge Edge(Data.Points[I], Data.Points[Next]);
					int64 MidPt;
					if (int64* Found = SplitMidpoints.Find(Edge))
						MidPt = *Found;
					else
					{
						FVector Mid = (Data.Positions[I] + Data.Positions[Next]) * 0.5;
						MidPt = AddPoint(VCI, Mid);
						SplitMidpoints.Add(Edge, MidPt);
					}

					// 分割成两个三角形
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Data.Points[I], MidPt, Data.Points[Opp]});
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {MidPt, Data.Points[Next], Data.Points[Opp]});
					RemovePrim(VCI, Data.PrimId, false);
				}
			});
			Ctx.Commit();

			SplitCount += ThisRoundSplits;
			if (!Param.bUseMinEdgeLength) break;
		}
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
