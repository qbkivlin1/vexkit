#pragma once
#include "VexKitType.h"

namespace VexKit_Func
{
	namespace Topology
	{
		int64 AddPoint(FVexKit_VexContextInstance& VCI, const int64& PtNum); // -> new ptnum
		int64 AddPoint(FVexKit_VexContextInstance& VCI, const FVector& Pos); // -> new ptnum
		void RemovePoint(FVexKit_VexContextInstance& VCI, const int64& PtNum, bool bAndPrims = false);
		
		int64 AddPrim(FVexKit_VexContextInstance& VCI, const EVexKit_PrimitiveType& PrimType); // -> new primnum
		int64 AddPrim(FVexKit_VexContextInstance& VCI, const EVexKit_PrimitiveType& PrimType, const TArray<int64>& PtNums); // -> new primnum
		void RemovePrim(FVexKit_VexContextInstance& VCI, const int64& PrimNum, bool bAndPoints = false);
		void SetPrimPoints(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const TArray<int64>& PtNums);
		
		int64 AddVertex(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& PtNum); // -> new vtxnum
		void SetVertexPoint(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& VtxToPrim, const int64& PtNum);
		void RemoveVertex(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex);
		
		int64 GetNumPoint(FVexKit_VexContextInstance& VCI, const int64& Geometry = 0); // -> numpt
		int64 GetNumPrim(FVexKit_VexContextInstance& VCI, const int64& Geometry = 0); // -> numprim
		int64 GetNumVertex(FVexKit_VexContextInstance& VCI, const int64& Geometry = 0); // -> numvtx
		
		TArray<int64> GetPointPrims(FVexKit_VexContextInstance& VCI, const int64& PtNum, const int64& Geometry = 0); // -> [primnum]
		int64 GetPointVertex(FVexKit_VexContextInstance& VCI, const int64& PtNum, const int64& Geometry = 0); // -> vtxnum
		TArray<int64> GetPointVertices(FVexKit_VexContextInstance& VCI, const int64& PtNum, const int64& Geometry = 0); // -> [vtxnum]
		TArray<int64> GetPointNeighborPoints(FVexKit_VexContextInstance& VCI, const int64& PtNum, const int64& Geometry = 0);
		
		int64 GetPrimPoint(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& VertexNum, const int64& Geometry = 0); // -> ptnum
		TArray<int64> GetPrimPoints(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& Geometry = 0); // -> [ptnum]
		int64 GetPrimVertex(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& VertexNum, const int64& Geometry = 0); // -> vtxnum
		int64 GetPrimVertexCount(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& Geometry = 0); // -> count of vtx in prim
		TArray<int64> GetPrimVertices(FVexKit_VexContextInstance& VCI, const int64& PrimNum, const int64& Geometry = 0); // -> [vtxnum]
		
		int64 GetVertexPoint(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex, const int64& Geometry = 0); // -> ptnum
		int64 GetVertexPrim(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex, const int64& Geometry = 0); // -> primnum
		int64 GetVertexHedgeNext(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex, const int64& Geometry = 0); // -> half edge to next vtxnum
		int64 GetVertexHedgePrev(FVexKit_VexContextInstance& VCI, const int64& LinearVertexIndex, const int64& Geometry = 0); // -> half edge to pref vtxnum
	}
	namespace Attribute
	{
		// AttribClass = ["vertex", "point", "prim", "detail"]
		// typename T = [int64, double, FString, FVector2D, FVector, FVector4, FVexKit_Mat2, FVexKit_Mat3, FVexKit_Mat4, FVexKit_Dict] && TArray<T> which T is define in previous.
		// Mode = ["set", "add", "min", "max", "mult", "toggle", "append"]
		template <typename T>
		bool AddAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& Name, const T& DefaultValue);
		bool RemoveAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName);
		// SetAttrib会直接创建Attrib，如果Attrib不存在的话
		template <typename T>
		bool SetAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode = EVexKit_GeoMode::SET, const int64& Geometry = 0);
		template <typename T>
		const T& GetAttrib(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		const FVexKit_TypeTermBase& GetAttribType(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& Geometry = 0);
		const FVexKit_TypeTermBase& GetVertexAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0);
		const FVexKit_TypeTermBase& GetPointAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0);
		const FVexKit_TypeTermBase& GetPrimAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0);
		const FVexKit_TypeTermBase& GetGlobalAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0);

		template <typename T>
		bool IsAttribType(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& Geometry = 0)
		{
			return GetAttribType(VCI, AttribClass, AttributeName, Geometry) == VexKit_Static::TypeTermBase::Get<T>();
		}
		template <typename T>
		bool IsVertexAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0)
		{
			return GetVertexAttribType(VCI, AttributeName, Geometry) == VexKit_Static::TypeTermBase::Get<T>();
		}
		template <typename T>
		bool IsPointAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0)
		{
			return GetPointAttribType(VCI, AttributeName, Geometry) == VexKit_Static::TypeTermBase::Get<T>();
		}
		template <typename T>
		bool IsPrimAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0)
		{
			return GetPrimAttribType(VCI, AttributeName, Geometry) == VexKit_Static::TypeTermBase::Get<T>();
		}
		template <typename T>
		bool IsGlobalAttribType(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& Geometry = 0)
		{
			return GetGlobalAttribType(VCI, AttributeName, Geometry) == VexKit_Static::TypeTermBase::Get<T>();
		}
		
		const FVector& GetP(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry = 0);
		TArray<FVector> GetP_Batch(FVexKit_VexContextInstance& VCI, const TArray<int64>& ElementNumList, const int64& Geometry = 0);
		bool SetP(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const FVector& Value);
		const EVexKit_PrimitiveType GetPrimType(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry = 0);
		bool SetPrimType(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const EVexKit_PrimitiveType& Value);
		// primbody
		template<std::derived_from<FVexKit_Primitive> T>
		const T& GetPrimBody(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const int64& Geometry = 0);
		template<std::derived_from<FVexKit_Primitive> T>
		bool SetPrimBody(FVexKit_VexContextInstance& VCI, const int64& ElementNum, const T& InPrim);

		bool SetGroup(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum, const int64& Value);
		bool ToggleGroup(FVexKit_VexContextInstance& VCI, const EVexKit_AttribOwner& AttribClass, const FString& AttributeName, const int64& ElementNum);
		bool SetVertexGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value);
		bool SetPointGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value);
		bool SetPrimGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Value);
		const int64& GetVertexGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		const int64& GetPointGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		const int64& GetPrimGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		int64 GetEdgeGroup(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const FVexKit_Edge& ElementNum, const int64& Geometry = 0);

		// Set[Name]Attrib会直接创建Attrib，如果Attrib不存在的话
		template <typename T>
		bool SetVertexAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode = EVexKit_GeoMode::SET, const int64& Geometry = 0);
		template <typename T>
		bool SetPointAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode = EVexKit_GeoMode::SET, const int64& Geometry = 0);
		template <typename T>
		bool SetPrimAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode = EVexKit_GeoMode::SET, const int64& Geometry = 0);
		template <typename T>
		bool SetGlobalAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const T& Value, const EVexKit_GeoMode& Mode = EVexKit_GeoMode::SET, const int64& Geometry = 0);
		template <typename T>
		const T& GetVertexAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		template <typename T>
		const T& GetPointAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		template <typename T>
		const T& GetPrimAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
		template <typename T>
		const T& GetGlobalAttrib(FVexKit_VexContextInstance& VCI, const FString& AttributeName, const int64& ElementNum, const int64& Geometry = 0);
	}
};