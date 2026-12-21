#include "VexKitNode/VexKitNodeSubdivide.h"

#include "VexKitFunctionLibrary.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
// see https://en.wikipedia.org/wiki/Catmull%E2%80%93Clark_subdivision_surface
bool UVexKitNodeSubdivide::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodeSubdivideParameter& Parameter = InNode.Parameter.Get<FVexKitNodeSubdivideParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	static int64 PointType_Origin = 0;
	static int64 PointType_EdgeMid = 1;
	static int64 PointType_FaceCenter = 2;

	for (int32 Level = 0; Level < Parameter.Depth; Level++)
	{
		TMap<FVexKit_Edge, int64> EdgeMidpointMap;
		TSet<FVexKit_Edge> EdgeMidpointToOriginSet;
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			int64 CountPrim = GetNumPrim(VCI);

			for(int64 PrimIndex = 0; PrimIndex < CountPrim; PrimIndex++)
			{
				EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
				bool bPrimValid = (PrimType == EVexKit_PrimitiveType::POLYGON) || (PrimType == EVexKit_PrimitiveType::POLYLINE);  
				if(!bPrimValid) continue;
			
				// Get the vertices of the current primitive
				TArray<int64> OriginalPoints = GetPrimPoints(VCI, PrimIndex);
				if (OriginalPoints.Num() < 3) continue; // Need at least 3 points for a polygon
			
				// Get original point positions
				TArray<FVector> OriginalPositions;
				for (int64 PointIndex : OriginalPoints)
				{
					FVector Pos = GetP(VCI, PointIndex);
					OriginalPositions.Add(Pos);
				}
			
				// Process each edge of the primitive
				for (int32 i = 0; i < OriginalPoints.Num(); i++)
				{
					int32 next_i = (i + 1) % OriginalPoints.Num();
					int64 Pt1 = OriginalPoints[i];
					int64 Pt2 = OriginalPoints[next_i];
				
				// Create edge key using FVexKit_Edge (automatically ensures smaller index first)
				FVexKit_Edge EdgeKey(Pt1, Pt2);
				
					// Only create midpoint if this edge hasn't been processed before
					if (!EdgeMidpointMap.Contains(EdgeKey))
					{
						FVector Midpoint = (OriginalPositions[i] + OriginalPositions[next_i]) * 0.5f;
						int64 NewPointIndex = AddPoint(VCI, Midpoint);
						EdgeMidpointMap.Add(EdgeKey, NewPointIndex);
						EdgeMidpointToOriginSet.Add(FVexKit_Edge(NewPointIndex, EdgeKey.PtNum0));
						EdgeMidpointToOriginSet.Add(FVexKit_Edge(NewPointIndex, EdgeKey.PtNum1));
						SetPointAttrib(VCI, TEXT("PointType"), NewPointIndex, PointType_EdgeMid);
					}
				}
			}
		});
		Ctx.Commit();
		InNode.FetchLog(Ctx);
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			int64 PrimIndex = VCI.SourceElem;
			int64 PrimType = GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("PrimType"), PrimIndex);
			bool bPrimValid = (PrimType == static_cast<int64>(EVexKit_PrimitiveType::POLYGON)) || (PrimType == static_cast<int64>(EVexKit_PrimitiveType::POLYLINE));  
			if(!bPrimValid) return;
			
			// Get the vertices of the current primitive
			TArray<int64> OriginalPoints = GetPrimPoints(VCI, PrimIndex);
			if (OriginalPoints.Num() < 3) return; // Need at least 3 points for a polygon
			
			// Get original point positions
			TArray<FVector> OriginalPositions = GetP_Batch(VCI,OriginalPoints);
			
			// Calculate face centroid using progressive midpoint calculation to avoid overflow
			FVector FaceCentroid = VexKit_Utils::VexKit_Math::GetCenterPoint(OriginalPositions);
			
			// Create face centroid point
			int64 FaceCentroidIndex = AddPoint(VCI, FaceCentroid);
			SetPointAttrib(VCI, TEXT("PointType"), FaceCentroidIndex, PointType_FaceCenter);
			
			// Create new subdivided polygons - one quad for each original edge
			for (int32 i = 0; i < OriginalPoints.Num(); i++)
			{
				int32 next_i = (i + 1) % OriginalPoints.Num();
				
				// Get edge midpoints from the shared map
				int64 PtCurrent = OriginalPoints[i];
				int64 PtNext = OriginalPoints[next_i];
				
				FVexKit_Edge EdgeKey(PtCurrent, PtNext);
				int64 MidpointIndex = EdgeMidpointMap[EdgeKey];
				
				// Create a quadrilateral for each original edge
				// Vertices: original[i], edge_midpoint, face_centroid, edge_midpoint[next_i]
				TArray<int64> NewPrimPoints;
				NewPrimPoints.Add(OriginalPoints[i]); // Original vertex
				NewPrimPoints.Add(MidpointIndex); // Current edge midpoint
				NewPrimPoints.Add(FaceCentroidIndex); // Face centroid
				
				// Get next edge midpoint
				int32 prev_i = (i - 1 + OriginalPoints.Num()) % OriginalPoints.Num();
				int64 PtPrev = OriginalPoints[prev_i];
				FVexKit_Edge PrevEdgeKey(PtPrev, PtCurrent);
				int64 PrevMidpointIndex = EdgeMidpointMap[PrevEdgeKey];
				
				NewPrimPoints.Add(PrevMidpointIndex); // Previous edge midpoint
				
				// Add the new primitive
				int64 NewPrimIndex = AddPrim(VCI, static_cast<EVexKit_PrimitiveType>(PrimType), NewPrimPoints);
			}
			RemovePrim(VCI, PrimIndex, false);
		});
		Ctx.Commit();
		InNode.FetchLog(Ctx);

		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
        Ctx.GeoInput.CopyInputsToOutputs();
        Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
        {
        	int64 PointIndex = VCI.SourceElem;
        	int64 PointType = GetPointAttrib<int64>(VCI, TEXT("PointType"), PointIndex);
        	bool bPointEdgeMid = PointType == PointType_EdgeMid;
        	bool bPointOrigin = PointType == PointType_Origin;
        	if(!bPointEdgeMid && !bPointOrigin) return;

        	FVector PointPos = GetP(VCI, PointIndex);
        	
        	TArray<int64> PrimIndices = GetPointPrims(VCI, PointIndex);
        	TSet<int64> AdjacentPointSet;
        	for (int64 AdjacentPrimIndex : PrimIndices)
        	{
        		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, AdjacentPrimIndex);
        		AdjacentPointSet.Append(PrimPointIndices);
        	}
        	TSet<int64> AdjacentPointSetToSmooth_Adjacent; // use for mid point.
        	TSet<int64> AdjacentPointSetToSmooth_FaceCenter; // use for origin point.
        	TSet<int64> AdjacentPointSetToSmooth_EdgeMid; // use for origin point.
        	for (int64 AdjacentPointIndex : AdjacentPointSet)
        	{
        		if(AdjacentPointIndex == PointIndex) continue;
        		bool bAdjacent = EdgeMidpointToOriginSet.Contains(FVexKit_Edge(AdjacentPointIndex, PointIndex));
        		int64 AdjacentPointType = GetPointAttrib<int64>(VCI, TEXT("PointType"), AdjacentPointIndex);
				bool bFaceCenter = AdjacentPointType == PointType_FaceCenter;
				bool bEdgeMid = AdjacentPointType == PointType_EdgeMid;
        		if(bPointEdgeMid)
        		{
        			// face center not in EdgeMidpointAdjacentSet
					if(bAdjacent)
					{
						ensure(!bFaceCenter);
						AdjacentPointSetToSmooth_Adjacent.Add(AdjacentPointIndex);
					}
        			if(bFaceCenter)
        			{
						ensure(!bAdjacent);
						AdjacentPointSetToSmooth_Adjacent.Add(AdjacentPointIndex);
					}
        		}
        		if(bPointOrigin)
        		{
        			if(bFaceCenter)
        			{
        				ensure(!bAdjacent);
						AdjacentPointSetToSmooth_FaceCenter.Add(AdjacentPointIndex);
					}
					if(bEdgeMid)
					{
						ensure(bAdjacent);
						AdjacentPointSetToSmooth_EdgeMid.Add(AdjacentPointIndex);
					}
        		}
        	}

        	if(bPointEdgeMid && AdjacentPointSetToSmooth_Adjacent.Num())
        	{
        		TArray<FVector> AdjacentPointPosListOfAdjacent;
        		for (int64 AdjacentPointIndex : AdjacentPointSetToSmooth_Adjacent)
        		{
					FVector AdjacentPointPos = GetP(VCI, AdjacentPointIndex);
					AdjacentPointPosListOfAdjacent.Add(AdjacentPointPos);
				}
        		
        		FVector SmoothCentroid = VexKit_Utils::VexKit_Math::GetCenterPoint(AdjacentPointPosListOfAdjacent);
				FVector SmoothedPos = Parameter.bSmoothVertexAttributes ? FMath::Lerp(PointPos, SmoothCentroid, Parameter.Bias) : PointPos;
				SetP(VCI, PointIndex, SmoothedPos);
        	}
        	if(bPointOrigin && AdjacentPointSetToSmooth_FaceCenter.Num() && AdjacentPointSetToSmooth_EdgeMid.Num())
        	{
        		TArray<FVector> AdjacentPointPosListOfFaceCenter;
				for (int64 AdjacentPointIndex : AdjacentPointSetToSmooth_FaceCenter)
				{
					FVector AdjacentPointPos = GetP(VCI, AdjacentPointIndex);
					AdjacentPointPosListOfFaceCenter.Add(AdjacentPointPos);
				}
        		TArray<FVector> AdjacentPointPosListOfEdgeMid;
				for (int64 AdjacentPointIndex : AdjacentPointSetToSmooth_EdgeMid)
				{
					FVector AdjacentPointPos = GetP(VCI, AdjacentPointIndex);
					AdjacentPointPosListOfEdgeMid.Add(AdjacentPointPos);
				}
        		FVector SmoothFaceCenter = VexKit_Utils::VexKit_Math::GetCenterPoint(AdjacentPointPosListOfFaceCenter);
        		FVector SmoothEdgeMid = VexKit_Utils::VexKit_Math::GetCenterPoint(AdjacentPointPosListOfEdgeMid);
        		int64 N = AdjacentPointPosListOfFaceCenter.Num();
        		FVector SmoothCentroid = (SmoothFaceCenter + 2.f * SmoothEdgeMid + (N-3) * PointPos) / N; 

        		FVector SmoothedPos = Parameter.bSmoothVertexAttributes ? FMath::Lerp(PointPos, SmoothCentroid, Parameter.Bias) : PointPos;
				SetP(VCI, PointIndex, SmoothedPos);
        	}
        });
        Ctx.Commit();
        InNode.FetchLog(Ctx);

		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			RemoveAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("PointType"));
		});
		Ctx.Commit();
		InNode.FetchLog(Ctx);
	}
	
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}