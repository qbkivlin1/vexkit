#include "VexKitNode/VexKitNodeBase.h"

#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Engine/UserDefinedStruct.h"
#include "StructUtils/InstancedStruct.h"
#include "StructUtils/UserDefinedStruct.h"

bool UVexKitNodeBase::OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode)
{
	FVexKitNodeParameter& Parameter = InNode.Parameter.GetMutable<FVexKitNodeParameter>();
	Parameter.Version++;
	return false;
}

bool FVexKitDataNode::Cook()
{
	if(bLock)
	{
		return true;
	}
	if(bBypass)
	{
		GeoInput.CopyInputsToOutputs();
		CookHash = -1;
		return true;
	}
	
	const uint32 NewCookHash = CalcCookHash();
	if(NewCookHash == CookHash) { return true; }
	CookHash = NewCookHash;
	CookTime = FDateTime::Now();
	Log.Reset();
	const bool bCookSuccess = Klass && Cast<UVexKitNodeBase>(Klass->ClassDefaultObject)->Cook(*this);
	for (FVexKit_Geo& Output : GeoInput.Outputs)
	{
		Output.CookTime = CookTime; 
	}
	if(!LogParameterChanged.IsEmpty())
	{
		Log.Append(LogParameterChanged);
		Log.Append(TEXT("\n"));
	}
	return bCookSuccess;
}

uint32 FVexKitDataNode::CalcCookHash()
{
	// uint32 Hash = UUserDefinedStruct::GetUserDefinedStructTypeHash(Parameter.GetMemory(), Parameter.GetScriptStruct());
	const FVexKitNodeParameter& VexKitNodeParameter = Parameter.Get<FVexKitNodeParameter>();
	uint32 Hash = GetTypeHash(VexKitNodeParameter.Version);
	for (FVexKit_Geo& Input : GeoInput.Inputs)
	{
		Hash = HashCombine(GetTypeHash(Input.CookTime), Hash);
	}
	return Hash;
}

void FVexKitDataNode::FetchLog(FVexKit_VexContext& InVexContext)
{
	if(!InVexContext.Log.IsEmpty())
	{
		Log += InVexContext.Log;
	}
}

bool UVexKitNodeBase::ParseGroup(const FString& InGroup, TArray<FVexKit_GroupPatternData>& OutGroupPatternData, FString& OutLog)
{
	UVexKitScriptSubsystem::FReporter Reporter;
	UVexKitScriptSubsystem::FScanner Scanner(InGroup, &Reporter);
	Scanner.Scan();

	if(Reporter.bHasCompileError)
	{
		OutLog += Reporter.Log;
		return false;
	}

	UVexKitScriptSubsystem::FGroupPatternParser Parser(Scanner.Tokens, &Reporter);
	Parser.Parse();

	if(Reporter.bHasCompileError)
	{
		OutLog += Reporter.Log;
		return false;
	}

	OutGroupPatternData = Parser.Patterns;

	return true;
}

bool UVexKitNodeBase::ParseEdgeGroup(const FString& InGroup, TArray<FVexKit_EdgePatternData>& OutEdgePatternData, FString& OutLog)
{
	UVexKitScriptSubsystem::FReporter Reporter;
	UVexKitScriptSubsystem::FScanner Scanner(InGroup, &Reporter);
	Scanner.bWhitespaceToken = true;
	Scanner.Scan();

	if(Reporter.bHasCompileError)
	{
		OutLog += Reporter.Log;
		return false;
	}

	UVexKitScriptSubsystem::FEdgeGroupPatternParser Parser(Scanner.Tokens, &Reporter);
	Parser.Parse();

	if(Reporter.bHasCompileError)
	{
		OutLog += Reporter.Log;
		return false;
	}

	OutEdgePatternData = Parser.Patterns;
	return true;
}

TSet<FVexKit_Edge> UVexKitNodeBase::CollectAllEdges(FVexKit_VexContextInstance& VCI, int64 Geometry)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	TSet<FVexKit_Edge> AllEdges;
	int64 NumPrims = GetNumPrim(VCI, Geometry);
	
	for (int64 PrimIdx = 0; PrimIdx < NumPrims; PrimIdx++)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIdx, Geometry);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE)
			continue;
		
		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx, Geometry);
		if (Pts.Num() < 2) continue;
		
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
		int32 EdgeCount = bClosed ? Pts.Num() : Pts.Num() - 1;
		
		for (int32 I = 0; I < EdgeCount; I++)
		{
			AllEdges.Add(FVexKit_Edge(Pts[I], Pts[(I + 1) % Pts.Num()]));
		}
	}
	
	return AllEdges;
}

namespace
{
	// Helper: Check if value matches numeric range pattern
	bool MatchesNumericRange(int64 Value, const FVector4& Range)
	{
		int64 Start = static_cast<int64>(Range.X);
		int64 End = static_cast<int64>(Range.Y);
		int64 Step = static_cast<int64>(Range.Z);
		int64 Keep = static_cast<int64>(Range.W);
		
		if (Value < Start || Value > End) return false;
		if (Step <= 0) Step = 1;
		
		int64 Offset = Value - Start;
		int64 CycleLen = Step + Keep - 1;
		if (CycleLen <= 0) CycleLen = 1;
		
		int64 PosInCycle = Offset % CycleLen;
		return PosInCycle < Keep;
	}
	
	// Helper: Check if value matches any range in array
	bool MatchesAnyRange(int64 Value, const TArray<FVector4>& Ranges)
	{
		for (const FVector4& Range : Ranges)
		{
			if (MatchesNumericRange(Value, Range)) return true;
		}
		return false;
	}
}

TSet<FVexKit_Edge> UVexKitNodeBase::FilterEdgesByPattern(FVexKit_VexContextInstance& VCI, const TArray<FVexKit_EdgePatternData>& Patterns, int64 Geometry)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	TSet<FVexKit_Edge> Result;
	
	if (Patterns.IsEmpty())
	{
		return CollectAllEdges(VCI, Geometry);
	}
	
	// Build helper structures
	int64 NumPrims = GetNumPrim(VCI, Geometry);
	int64 NumPts = GetNumPoint(VCI, Geometry);
	
	// Point to edges map (for PointEdges pattern)
	TMap<int64, TArray<FVexKit_Edge>> PointToEdges;
	// Primitive to edges map (for PrimitiveEdges and PrimitiveEdgeIndex patterns)
	TMap<int64, TArray<FVexKit_Edge>> PrimToEdges;
	
	// Build maps
	for (int64 PrimIdx = 0; PrimIdx < NumPrims; PrimIdx++)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIdx, Geometry);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE)
			continue;
		
		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx, Geometry);
		if (Pts.Num() < 2) continue;
		
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
		int32 EdgeCount = bClosed ? Pts.Num() : Pts.Num() - 1;
		
		TArray<FVexKit_Edge>& PrimEdges = PrimToEdges.FindOrAdd(PrimIdx);
		
		for (int32 I = 0; I < EdgeCount; I++)
		{
			FVexKit_Edge Edge(Pts[I], Pts[(I + 1) % Pts.Num()]);
			PrimEdges.Add(Edge);
			PointToEdges.FindOrAdd(Pts[I]).AddUnique(Edge);
			PointToEdges.FindOrAdd(Pts[(I + 1) % Pts.Num()]).AddUnique(Edge);
		}
	}
	
	// Process each pattern
	for (const FVexKit_EdgePatternData& Pattern : Patterns)
	{
		TSet<FVexKit_Edge> PatternResult;
		
		switch (Pattern.Type)
		{
		case EVexKit_EdgePatternType::PrimitiveEdges:
			// n - all edges of primitive n
			for (int64 PrimIdx = 0; PrimIdx < NumPrims; PrimIdx++)
			{
				if (MatchesAnyRange(PrimIdx, Pattern.NumericRanges))
				{
					if (TArray<FVexKit_Edge>* Edges = PrimToEdges.Find(PrimIdx))
					{
						for (const FVexKit_Edge& E : *Edges)
						{
							PatternResult.Add(E);
						}
					}
				}
			}
			break;
			
		case EVexKit_EdgePatternType::PointEdges:
			// pn - edges containing point n
			for (int64 PtIdx = 0; PtIdx < NumPts; PtIdx++)
			{
				if (MatchesAnyRange(PtIdx, Pattern.NumericRanges))
				{
					if (TArray<FVexKit_Edge>* Edges = PointToEdges.Find(PtIdx))
					{
						for (const FVexKit_Edge& E : *Edges)
						{
							PatternResult.Add(E);
						}
					}
				}
			}
			break;
			
		case EVexKit_EdgePatternType::PrimitiveEdgeIndex:
			// nem - edge m of primitive n
			for (int64 PrimIdx = 0; PrimIdx < NumPrims; PrimIdx++)
			{
				if (MatchesAnyRange(PrimIdx, Pattern.NumericRanges))
				{
					if (TArray<FVexKit_Edge>* Edges = PrimToEdges.Find(PrimIdx))
					{
						for (int32 EdgeIdx = 0; EdgeIdx < Edges->Num(); EdgeIdx++)
						{
							if (MatchesAnyRange(EdgeIdx, Pattern.SecondNumericRanges))
							{
								PatternResult.Add((*Edges)[EdgeIdx]);
							}
						}
					}
				}
			}
			break;
			
		case EVexKit_EdgePatternType::PointPair:
			// pa-b - edge between point a and b
			for (int64 PtA = 0; PtA < NumPts; PtA++)
			{
				if (!MatchesAnyRange(PtA, Pattern.NumericRanges)) continue;
				
				for (int64 PtB = 0; PtB < NumPts; PtB++)
				{
					if (!MatchesAnyRange(PtB, Pattern.SecondNumericRanges)) continue;
					
					FVexKit_Edge Edge(PtA, PtB);
					// Check if this edge actually exists
					if (TArray<FVexKit_Edge>* Edges = PointToEdges.Find(PtA))
					{
						if (Edges->Contains(Edge))
						{
							PatternResult.Add(Edge);
						}
					}
				}
			}
			break;
		}
		
		// Apply prefix flag
		switch (Pattern.PrefixFlag)
		{
		case EVexKit_GroupPatternPrefixFlag::Union:
			Result.Append(PatternResult);
			break;
		case EVexKit_GroupPatternPrefixFlag::Exclude:
			Result = Result.Difference(PatternResult);
			break;
		case EVexKit_GroupPatternPrefixFlag::Not:
			{
				TSet<FVexKit_Edge> AllEdges = CollectAllEdges(VCI, Geometry);
				TSet<FVexKit_Edge> Inverted = AllEdges.Difference(PatternResult);
				Result.Append(Inverted);
			}
			break;
		}
	}
	
	return Result;
}

TSet<FVexKit_Edge> UVexKitNodeBase::FilterEdges(FVexKit_VexContextInstance& VCI, const FString& EdgePattern, FString& OutLog, int64 Geometry)
{
	if (EdgePattern.IsEmpty())
	{
		return CollectAllEdges(VCI, Geometry);
	}
	
	TArray<FVexKit_EdgePatternData> Patterns;
	if (!ParseEdgeGroup(EdgePattern, Patterns, OutLog))
	{
		// Parse failed, return empty set
		return TSet<FVexKit_Edge>();
	}
	
	return FilterEdgesByPattern(VCI, Patterns, Geometry);
}
