// Fill out your copyright notice in the Description page of Project Settings.


#include "VexKitType.h"

#include <cassert>

#include "VexKitAssetSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "VexKitFunctionLibrary.h"
#include "VexKitModule.h"
#include "Engine/UserDefinedStruct.h"
#include "Experimental/Async/AwaitableTask.h"
#include "StructUtils/SharedStruct.h"

// ============================================================================
// FVexDebugState 实现
// ============================================================================
FVexDebugState::FVexDebugState()
{
	PauseEvent = FPlatformProcess::GetSynchEventFromPool(false);
}

FVexDebugState::~FVexDebugState()
{
	if (PauseEvent)
	{
		FPlatformProcess::ReturnSynchEventToPool(PauseEvent);
		PauseEvent = nullptr;
	}
}

void FVexDebugState::Enable()
{
	bEnabled.store(true);
	bAbort.store(false);
}

void FVexDebugState::Disable()
{
	bEnabled.store(false);
	// 如果正在暂停，唤醒 VM 线程
	if (bPaused.load())
	{
		bAbort.store(true);
		PauseEvent->Trigger();
	}
}

void FVexDebugState::Continue()
{
	bStepOver.store(false);
	if (bPaused.load())
	{
		PauseEvent->Trigger();
	}
}

void FVexDebugState::StepOver()
{
	bStepOver.store(true);
	if (bPaused.load())
	{
		PauseEvent->Trigger();
	}
}

void FVexDebugState::Abort()
{
	bAbort.store(true);
	if (bPaused.load())
	{
		PauseEvent->Trigger();
	}
}

void FVexDebugState::SetBreakpoint(const FGuid& NodeGuid, int32 Line)
{
	FScopeLock Lock(&BreakpointLock);
	NodeBreakpoints.FindOrAdd(NodeGuid).Add(Line);
}

void FVexDebugState::RemoveBreakpoint(const FGuid& NodeGuid, int32 Line)
{
	FScopeLock Lock(&BreakpointLock);
	if (auto* Lines = NodeBreakpoints.Find(NodeGuid))
	{
		Lines->Remove(Line);
		if (Lines->Num() == 0)
		{
			NodeBreakpoints.Remove(NodeGuid);
		}
	}
}

void FVexDebugState::ClearBreakpoints(const FGuid& NodeGuid)
{
	FScopeLock Lock(&BreakpointLock);
	NodeBreakpoints.Remove(NodeGuid);
}

void FVexDebugState::ClearAllBreakpoints()
{
	FScopeLock Lock(&BreakpointLock);
	NodeBreakpoints.Empty();
}

TSet<int32> FVexDebugState::GetBreakpoints(const FGuid& NodeGuid) const
{
	FScopeLock Lock(&BreakpointLock);
	if (const auto* Lines = NodeBreakpoints.Find(NodeGuid))
	{
		return *Lines;
	}
	return {};
}

bool FVexDebugState::ShouldBreak(const FGuid& NodeGuid, int32 Line, int64 Element) const
{
	if (!bEnabled.load()) return false;

	// 单步模式：每行都断
	if (bStepOver.load()) return true;

	// 检查断点
	FScopeLock Lock(&BreakpointLock);
	if (const auto* Lines = NodeBreakpoints.Find(NodeGuid))
	{
		UE_LOG(LogTemp, Warning, TEXT("ShouldBreak: Line=%d, Breakpoints=%d, Contains=%d"), 
			Line, Lines->Num(), Lines->Contains(Line) ? 1 : 0);
		if (Lines->Contains(Line))
		{
			// 检查元素过滤
			if (TargetElement < 0 || TargetElement == Element)
			{
				return true;
			}
		}
	}
	return false;
}

bool FVexDebugState::Pause(const FGuid& NodeGuid, int32 Line, int64 Element, int64 InTotalElements,
	const TArray<FVexKit_Variable>& Stack, const TArray<FVexKit_VariableSlot>& VariableSlots)
{
	// 更新快照
	{
		FScopeLock Lock(&SnapshotLock);
		CurrentNodeGuid = NodeGuid;
		CurrentLine = Line;
		CurrentElement = Element;
		TotalElements = InTotalElements;

		// 构建变量快照
		VariableSnapshot.Empty();
		for (int32 I = 0; I < VariableSlots.Num() && I < Stack.Num(); ++I)
		{
			const auto& Slot = VariableSlots[I];
			const auto& Var = Stack[I];

			// 获取变量名
			FString Name = Slot.TypeTerm.Identifier;
			if (Name.IsEmpty())
			{
				Name = FString::Printf(TEXT("slot%d"), Slot.Slot);
			}

			// 序列化变量值 - 根据 bRef 选择数据源
			FString Value;
			const UScriptStruct* ScriptStruct = nullptr;
			const void* StructData = nullptr;

			if (Var.bRef)
			{
				// 引用类型：从 StructView 获取
				ScriptStruct = reinterpret_cast<const UScriptStruct*>(Var.StructView.ScriptStruct);
				StructData = reinterpret_cast<const void*>(Var.StructView.StructMemory);
			}
			else if (Var.InstancedStruct.IsValid())
			{
				// 值类型：从 InstancedStruct 获取
				ScriptStruct = Var.InstancedStruct.GetScriptStruct();
				StructData = Var.InstancedStruct.GetMemory();
			}

			if (ScriptStruct && StructData)
			{
				// 传入空的 DefaultData 强制导出所有字段（避免 UE 跳过与 CDO 相同的值）
				// PPF_SimpleObjectText 确保完整导出
				ScriptStruct->ExportText(Value, StructData, StructData, nullptr, PPF_None, nullptr);
			}

			VariableSnapshot.Add({Name, Value});
		}
	}

	// 标记暂停
	bPaused.store(true);
	bStepOver.store(false);

	// 等待用户操作
	PauseEvent->Wait();
	PauseEvent->Reset();

	bPaused.store(false);

	// 返回是否继续执行
	return !bAbort.load();
}

UE_DISABLE_OPTIMIZATION

#define WRITE_OP(Op) FMemoryWriter Wr(Code, true, true); uint8 OC = static_cast<uint8>(Op); Wr << OC;
#define WRITE_OP_IDX(Op, Idx) WRITE_OP(Op) Wr << Idx;
void FVexKit_CodeScript::WriteOpCast(int32 I, int32 Of) { WRITE_OP_IDX(EVexKit_OpCode::OP_CAST, I) Wr << Of; }
void FVexKit_CodeScript::WriteOpCastRegistry(int32 I, int32 Of) { WRITE_OP_IDX(EVexKit_OpCode::OP_CAST_REGISTRY, I) Wr << Of; }
void FVexKit_CodeScript::WriteOpDeclareGlobal(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_DECLARE_GLOBAL, I) }
void FVexKit_CodeScript::WriteOpDeclareVar(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_DECLARE_VAR, I) }
void FVexKit_CodeScript::WriteOpGetVar(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_GET_VAR, I) }
void FVexKit_CodeScript::WriteOpGetConst(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_GET_CONST, I) }
void FVexKit_CodeScript::WriteOpReturn() { WRITE_OP(EVexKit_OpCode::OP_RETURN) }
void FVexKit_CodeScript::WriteOpCallScript(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_CALL_SCRIPT, I) }
void FVexKit_CodeScript::WriteOpCallNative(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_CALL_NATIVE, I) }
void FVexKit_CodeScript::WriteOpCallRegistry(int32 I) { WRITE_OP_IDX(EVexKit_OpCode::OP_CALL_REGISTRY, I) }
void FVexKit_CodeScript::WriteOpPrintf(const TArray<EVexKit_VarType>& Types) { WRITE_OP(EVexKit_OpCode::OP_PRINTF) int32 N = Types.Num(); Wr << N; for (auto T : Types) Wr << T; }
void FVexKit_CodeScript::WriteOpLoop(int32 I) { WRITE_OP(EVexKit_OpCode::OP_LOOP) int32 L = Code.Num() - I; Wr << L; }
int32 FVexKit_CodeScript::BeginWriteOpJump(bool bJumpIfFalse) { WRITE_OP(bJumpIfFalse ? EVexKit_OpCode::OP_JUMP_IF_FALSE : EVexKit_OpCode::OP_JUMP) static int32 D = TNumericLimits<int32>::Max(); const int32 A = Code.Num(); Wr << D; return A; }
void FVexKit_CodeScript::EndWriteOpJump(int32 I) { int32 J = Code.Num() - I; FMemory::Memcpy(&Code[I], &J, sizeof(J)); }
void FVexKit_CodeScript::WritePop() { WRITE_OP(EVexKit_OpCode::OP_POP) }
int32 FVexKit_CodeScript::GetCurrentAddress() const { return Code.Num(); }
#undef WRITE_OP
#undef WRITE_OP_IDX

FVexKit_Variable::FVexKit_Variable(FVexKit_TypeTerm InTypeTerm, void* DefaultValue, bool InRef) : TypeTerm(InTypeTerm), bRef(InRef) { const UScriptStruct* S = VexKit_Static::GetTypeTermBaseToScriptStructMap()[TypeTerm].ScriptStruct; if(bRef) { StructView = FVexKit_StructView(S, static_cast<uint8*>(DefaultValue)); } else { InstancedStruct.InitializeAs(S, static_cast<uint8*>(DefaultValue)); StructView = InstancedStruct; } }
FVexKit_Variable FVexKit_Variable::Ref() const { FVexKit_Variable R; R.TypeTerm = TypeTerm; R.StructView = StructView; R.bRef = true; return R; }
FVexKit_Variable FVexKit_Variable::Copy() const { FVexKit_Variable R; R.TypeTerm = TypeTerm; R.InstancedStruct = InstancedStruct; R.StructView = StructView; return R; }
uint8* FVexKit_Variable::Mem() { return bRef ? StructView.GetMemory() : InstancedStruct.GetMutableMemory(); }



void FVexKit_SpinLock::Lock() { while(true) { if(!bFlag.exchange(true, std::memory_order_acquire)) break; while(bFlag.load(std::memory_order_relaxed)) FPlatformProcess::Yield(); } }
bool FVexKit_SpinLock::TryLock() { return !bFlag.exchange(true, std::memory_order_acquire); }
void FVexKit_SpinLock::Unlock() { bFlag.store(false, std::memory_order_release); }
FVexKit_SpinLock::FVexKit_SpinLock(const FVexKit_SpinLock& InOther) { bFlag.store(false, std::memory_order_release); }

void FVexKit_Attribute::CopyOnWrite(int64 I)
{
	if(UNLIKELY(PageLockArray.Num() != PageArray.Num()))
	{
		PageLockArray.SetNum(PageArray.Num());
	}
	if(UNLIKELY(DirtyArray.Num() != PageArray.Num()))
	{
		DirtyArray.Init(false, PageArray.Num());
	}
	const int64 P = I / GVexKit_PageSize;
	if(!PageArray.IsValidIndex(P) || !DirtyArray.IsValidIndex(P)) { return; }
	if(UNLIKELY(!DirtyArray[P]))
	{
		DirtyArray[P] = true;
		FSharedStruct& Pg = PageArray[P];
		PageArray[P] = FSharedStruct::Make(Pg.GetScriptStruct(), Pg.GetMemory());
	}
}
void FVexKit_Attribute::AddConstPage(int64 N) { const FSharedStruct& CP = VexKit_Static::GetTypeTermBaseToScriptStructMap()[TypeTermBase].Page; DirtyArray.SetNum(DirtyArray.Num() + N); PageLockArray.SetNum(PageLockArray.Num() + N); PageArray.Reserve(PageArray.Num() + N); for(int32 I = 0; I < N; I++) PageArray.Add(CP); }
void FVexKit_Attribute::AddSharedPage(int64 N, const FSharedStruct& SP) { DirtyArray.SetNum(DirtyArray.Num() + N); PageLockArray.SetNum(PageLockArray.Num() + N); PageArray.Reserve(PageArray.Num() + N); for(int32 I = 0; I < N; I++) PageArray.Add(SP); }
bool FVexKit_Attribute::IsValidIndex(int64 I) const { return I >= 0 && I < PageArray.Num() * GVexKit_PageSize; }
void FVexKit_Attribute::ClearDirty() { FMemory::Memset(DirtyArray.GetData(), 0, DirtyArray.Num() * sizeof(bool)); }

template <typename TLambda>
void FVexKit_Geo::WriteLock(EVexKit_AttribOwner InAttribOwner, const int64 Offset, TLambda&& InLambda)
{
	if(Offset == VexKit_INDEX_NONE_64) return;
	FWriteScopeLock WriteScopeLock(Indices.Get(InAttribOwner).OffsetToIndex.PageLockArray[Offset/GVexKit_PageSize]);
	InLambda();
}

FVexKit_Attribute::FAttributeDefer& FVexKit_Attribute::FAttributeDefer::operator=(const FAttributeDefer& InOther) { Apply(EVexKit_GeoMode::SET, InOther); return *this; }
void FVexKit_Attribute::FAttributeDefer::Apply(EVexKit_GeoMode InMode, const FAttributeDefer& InOther)
{
	if(UNLIKELY(!Outer.IsValidIndex(Index) || !InOther.Outer.IsValidIndex(InOther.Index)))
	{
		return;
	}
	FWriteScopeLock WriteScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
	Outer.CopyOnWrite(Index);
	Outer.TypeTermBaseContext->AttribOpMap[InMode](this->GetMemory(), InOther.GetMemory());
}
uint8* FVexKit_Attribute::FAttributeDefer::GetMemory() const
{
	if(UNLIKELY(!Outer.IsValidIndex(Index)))
	{
		return Outer.TypeTermBaseContext ? Outer.TypeTermBaseContext->Page.GetMemory() : nullptr;
	}
	return GetPageMemory() + Outer.GetElementSize() * (Index % GVexKit_PageSize);
}
uint8* FVexKit_Attribute::FAttributeDefer::GetPageMemory() const
{
	const int64 PageIndex = Index / GVexKit_PageSize;
	if(!Outer.PageArray.IsValidIndex(PageIndex))
	{
		return Outer.TypeTermBaseContext ? Outer.TypeTermBaseContext->Page.GetMemory() : nullptr;
	}
	return Outer.PageArray[PageIndex].GetMemory();
}
FVexKit_Attribute::FAttributeDefer FVexKit_Attribute::operator[](int64 Index)
{
	if(UNLIKELY(PageLockArray.Num() != PageArray.Num()))
	{
		PageLockArray.SetNum(PageArray.Num());
	}
	if(UNLIKELY(DirtyArray.Num() != PageArray.Num()))
	{
		DirtyArray.Init(false, PageArray.Num());
	}
	return FAttributeDefer(*this, Index);
}

bool FVexKit_Attribute::Serialize(FArchive& Ar)
{
	UScriptStruct* Struct = StaticStruct();
 
	if (Ar.IsLoading() || Ar.IsSaving())
	{
		//Add your custom logic here
		if(Ar.IsSaving())
		{
			EVexKitAttributeSerializationVersion Version = EVexKitAttributeSerializationVersion::CurrentVersion;
			uint8 VersionUint8 = static_cast<uint8>(Version);
			Ar << VersionUint8;
			if(Version == EVexKitAttributeSerializationVersion::V0)
			{
				int32 NumPage = PageArray.Num();
				Ar << NumPage;
				for (FSharedStruct& Page : PageArray)
				{
					FInstancedStruct PageWrapper;
					PageWrapper.InitializeAs(Page.GetScriptStruct(), Page.GetMemory());
					PageWrapper.Serialize(Ar);
				}
			}
		}
		else if(Ar.IsLoading())
		{
			PageArray.SetNum(0);
			uint8 VersionUint8 = -1;
			Ar << VersionUint8;
			EVexKitAttributeSerializationVersion Version = static_cast<EVexKitAttributeSerializationVersion>(VersionUint8);
			if(Version == EVexKitAttributeSerializationVersion::V0)
			{
				int32 NumPage = -1;
				Ar << NumPage;
				for(int32 I = 0; I < NumPage; I++)
				{
					FInstancedStruct PageWrapper;
					PageWrapper.Serialize(Ar);
					PageArray.Push(FSharedStruct::Make(PageWrapper.GetScriptStruct(), PageWrapper.GetMemory()));
				}
				PageLockArray.SetNum(NumPage);
				DirtyArray.Init(false, NumPage);
			}
		}

		//This serializes all properties which have SaveGame
		Struct->SerializeTaggedProperties(Ar, (uint8*)this, Struct, nullptr);
	}
	
	return true;
}

void FVexKit_Attribute::Apply(EVexKit_GeoMode M, int64 I, uint8* S)
{
	if(UNLIKELY(PageLockArray.Num() != PageArray.Num()))
	{
		PageLockArray.SetNum(PageArray.Num());
	}
	if(!IsValidIndex(I)) { return; }
	FWriteScopeLock L(PageLockArray[I/GVexKit_PageSize]);
	CopyOnWrite(I);
	if(!IsValidIndex(I)) { return; }
	ApplyInternal(M, I, (*this)[I].GetMemory(), S);
}
void FVexKit_Attribute::ApplyInternal(EVexKit_GeoMode M, int64 I, uint8* D, uint8* S) { check(TypeTermBaseContext); TypeTermBaseContext->AttribOpMap[M](D, S); }
int32 FVexKit_Attribute::GetElementSize() { return TypeTermBaseContext->ElementSize; }
FVexKit_Attribute::FVexKit_Attribute(const FVexKit_TypeTermBase& T) : TypeTermBase(T), TypeTermBaseContext(&VexKit_Static::GetTypeTermBaseToScriptStructMap()[T]) {}
FVexKit_Attribute::FVexKit_Attribute(const FVexKit_Attribute& O) : TypeTermBase(O.TypeTermBase), DirtyArray(O.DirtyArray), PageArray(O.PageArray), TypeTermBaseContext(O.TypeTermBaseContext) { PageLockArray.SetNum(O.PageLockArray.Num()); }
FVexKit_Attribute& FVexKit_Attribute::operator=(const FVexKit_Attribute& O) { TypeTermBase = O.TypeTermBase; PageArray = O.PageArray; DirtyArray = O.DirtyArray; PageLockArray.SetNum(O.PageLockArray.Num()); TypeTermBaseContext = O.TypeTermBaseContext;

	return *this;
}

int64 FVexKit_ATITopology::Num() const { const int64 N = PageArray.Num(); if(N <= 0) return 0; int64 L = 0; const FVexKit_IntPage& P = PageArray[N-1].Get<FVexKit_IntPage>(); for(int64 I = 0; I < GVexKit_PageSize; I++) if(P.Value[I] != VexKit_INDEX_NONE_64) L = I+1; return (N-1) * GVexKit_PageSize + L; }
FVexKit_ATITopology::FVexKit_ATITopology() : FVexKit_Attribute(VexKit_Static::TypeTermBase::Int0) {}
FVexKit_ATITopology::FVexKit_ATITopology(const FVexKit_ATITopology& O) : FVexKit_Attribute(O) {}
FVexKit_ATITopology& FVexKit_ATITopology::operator=(const FVexKit_ATITopology& O) { Super::operator=(O); return *this; }
bool FVexKit_ATITopology::ReleasePageIfNeeded() { 
	const int64 N = PageArray.Num(); 
	if(N <= 0) return false; 
	bool R = false; 
	for(int64 PgI = N-1; PgI >= 0; --PgI) { 
		bool F = true; 
		const FVexKit_IntPage& Pg = PageArray[PgI].Get<FVexKit_IntPage>(); 
		for(int64 I = 0; I < GVexKit_PageSize; I++) if(Pg.Value[I] != VexKit_INDEX_NONE_64) { F = false; break; } 
		if(F) { 
			int32 NewNum = PageArray.Num()-1; 
			PageArray.SetNum(NewNum); 
			PageLockArray.SetNum(NewNum); 
			DirtyArray.SetNum(NewNum); 
			R = true; 
			continue; 
		} 
		break; 
	} 
	return R; 
}
bool FVexKit_ATITopology::Serialize(FArchive& Ar) { FVexKit_Attribute::Serialize(Ar); StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)this, StaticStruct(), nullptr); return true; }
int64 FVexKit_OffsetList::Num() const { return FixedNum; }
FVexKit_OffsetList::FVexKit_OffsetList() : FVexKit_ATITopology(), FixedNum(0) {
}

FVexKit_OffsetList::FVexKit_OffsetList(const FVexKit_OffsetList& O) : FVexKit_ATITopology(O), FixedNum(O.FixedNum) {}
FVexKit_OffsetList& FVexKit_OffsetList::operator=(const FVexKit_OffsetList& O) { Super::operator=(O); FixedNum = O.FixedNum; return *this; }
bool FVexKit_OffsetList::Serialize(FArchive& Ar) { FVexKit_ATITopology::Serialize(Ar); StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)this, StaticStruct(), nullptr); return true; }
void FVexKit_PrimitiveBody::AddConstPage(int64 N)
{
	static FSharedStruct CP;
	if(UNLIKELY(!CP.IsValid()))
	{
		CP = FSharedStruct::Make(FVexKit_PrimitivePage::StaticStruct(), nullptr);
		FVexKit_PrimitivePage& Page = CP.Get<FVexKit_PrimitivePage>();
		const FVexKit_PrimitiveHandle& DefaultHandle = FVexKit_PrimitiveHandle::GetConstHandle(EVexKit_PrimitiveType::NONE);
		for(int32 I = 0; I < GVexKit_PageSize; I++)
		{
			Page.Value[I] = DefaultHandle;
		}
	}
	DirtyArray.SetNum(DirtyArray.Num() + N);
	PageLockArray.SetNum(PageLockArray.Num() + N);
	PageArray.Reserve(PageArray.Num() + N);
	for(int32 I = 0; I < N; I++) PageArray.Add(CP);
}
bool FVexKit_PrimitiveBody::Serialize(FArchive& Ar) { FVexKit_Attribute::Serialize(Ar); StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)this, StaticStruct(), nullptr); return true; }
int32 FVexKit_PrimitiveBody::GetElementSize() { return sizeof(FVexKit_PrimitiveHandle); }
void FVexKit_PrimitiveBody::ApplyInternal(EVexKit_GeoMode M, int64 I, uint8* D, uint8* S) { *reinterpret_cast<FVexKit_PrimitiveHandle*>(D) = *reinterpret_cast<FVexKit_PrimitiveHandle*>(S); }
FVexKit_PrimitiveHandle::FVexKit_PrimitiveHandle() : FVexKit_PrimitiveHandle(GetPrimStruct(EVexKit_PrimitiveType::NONE)) {}
FVexKit_PrimitiveHandle::FVexKit_PrimitiveHandle(const UScriptStruct* S) { Prim = FSharedStruct::Make(S, nullptr); }

bool FVexKit_PrimitiveHandle::Serialize(FArchive& Ar) 
{
	UScriptStruct* Struct = StaticStruct();
 
	if (Ar.IsLoading() || Ar.IsSaving())
	{
		//Add your custom logic here
		if(Ar.IsSaving())
		{
			EVexKitAttributeSerializationVersion Version = EVexKitAttributeSerializationVersion::CurrentVersion;
			uint8 VersionUint8 = static_cast<uint8>(Version);
			Ar << VersionUint8;
			if(Version == EVexKitAttributeSerializationVersion::V0)
			{
				int32 Num = Prim.IsValid() ? 1 : 0;
				Ar << Num;
				
				FInstancedStruct PrimInstancedStruct;
				PrimInstancedStruct.InitializeAs(Prim.GetScriptStruct(), Prim.GetMemory());
				PrimInstancedStruct.Serialize(Ar);
			}
		}
		else if(Ar.IsLoading())
		{
			uint8 VersionUint8 = -1;
			Ar << VersionUint8;
			EVexKitAttributeSerializationVersion Version = static_cast<EVexKitAttributeSerializationVersion>(VersionUint8);
			if(Version == EVexKitAttributeSerializationVersion::V0)
			{
				int32 Num = -1;
				Ar << Num;
				if(Num)
				{
					FInstancedStruct PrimInstancedStruct;
					PrimInstancedStruct.Serialize(Ar);
					Prim = FSharedStruct::Make(PrimInstancedStruct.GetScriptStruct(), PrimInstancedStruct.GetMemory());	
				}
			}
		}

		//This serializes all properties which have SaveGame
		Struct->SerializeTaggedProperties(Ar, (uint8*)this, Struct, nullptr);
	}
	
	return true;
}

const FVexKit_PrimitiveHandle& FVexKit_PrimitiveHandle::GetConstHandle(const EVexKit_PrimitiveType& T) { static FVexKit_PrimitiveHandle H0, H1(GetPrimStruct(EVexKit_PrimitiveType::VOLUME)), H2(GetPrimStruct(EVexKit_PrimitiveType::PACKED)); switch(T) { case EVexKit_PrimitiveType::VOLUME: return H1; case EVexKit_PrimitiveType::PACKED: return H2; default: return H0; } }
UScriptStruct* FVexKit_PrimitiveHandle::GetPrimStruct(const EVexKit_PrimitiveType& T) { switch(T) { case EVexKit_PrimitiveType::VOLUME: return FVexKit_PrimVolume::StaticStruct(); case EVexKit_PrimitiveType::PACKED: return FVexKit_PrimPacked::StaticStruct(); default: return FVexKit_Primitive::StaticStruct(); } }

FVexKit_AttributeDict& FVexKit_AttributeSet::Get(EVexKit_AttribOwner O) { return Data[static_cast<uint8>(O)]; }
FVexKit_IndexMap& FVexKit_IndexSet::Get(EVexKit_AttribOwner O) { return Data[static_cast<uint8>(O)]; }

void FVexKit_Geo::AddNum(int64 InNumPoint, int64 InNumPrim, int64 InNumVertex)
{
	bool bParallel = false;
	
	const FSharedStruct& ConstTopologyPage = VexKit_Static::GetConstTopologyPage();// prefetch const topology page.
	
	static auto ProcessPageAdd = [](int64 InNumAdd, EVexKit_AttribOwner InAttribOwner, FVexKit_Geo& InGeo, const FSharedStruct& ConstTopologyPage)
	{
		auto& [IndexToOffset, OffsetToIndex] = InGeo.Indices.Get(InAttribOwner);
		const int64 NumIndexStart = IndexToOffset.Num();
		const int64 NumOffsetStart = OffsetToIndex.Num();
		const int64 NumOffsetNext = NumOffsetStart + InNumAdd;
		int64 PageAddIndex = CalcPageAdd(InNumAdd, IndexToOffset);
		int64 PageAddOffset = CalcPageAdd(InNumAdd, OffsetToIndex);
		OffsetToIndex.FixedNum = NumOffsetNext;
		IndexToOffset.AddSharedPage(PageAddIndex, ConstTopologyPage);
		OffsetToIndex.AddSharedPage(PageAddOffset, ConstTopologyPage);

		for(int32 I = 0; I < InNumAdd; I++)
		{
			IndexToOffset[NumIndexStart+I] = NumOffsetStart+I;
			OffsetToIndex[NumOffsetStart+I] = NumIndexStart+I;
		}

		FVexKit_AttributeDict& AttributeDict = InGeo.Attributes.Get(InAttribOwner);
		for (auto& [Name, Attrib] : AttributeDict.Data)
		{
			Attrib.AddConstPage(PageAddOffset);
		}
		return PageAddOffset;
	};
	TArray<UE::Tasks::FTask> AddTasks;
	if(InNumPoint)
	{
		auto PointProcessor = [this,InNumPoint,ConstTopologyPage]()
		{
			const int64 PageAddOffset = ProcessPageAdd(InNumPoint, EVexKit_AttribOwner::POINT, *this, ConstTopologyPage); 
			Topology.PointToVertex.AddSharedPage(PageAddOffset, ConstTopologyPage);
			P.AddConstPage(PageAddOffset);
			FVexKit_AttributeDict& AttributeDict = Attributes.Get(EVexKit_AttribOwner::POINT_GROUP);
			for (auto& [Name, Attrib] : AttributeDict.Data)
			{
				Attrib.AddConstPage(PageAddOffset);
			}
			FVexKit_AttributeDict& EdgeGroupDict = Attributes.Get(EVexKit_AttribOwner::EDGE_GROUP);
			for (auto& [Name, Attrib] : EdgeGroupDict.Data)
			{
				Attrib.AddConstPage(PageAddOffset);
			}	
		};
		
		if(bParallel)
		{
			AddTasks.Emplace(UE::Tasks::Launch(TEXT("VC::AddPoint"), MoveTemp(PointProcessor)));
		}
		else
		{
			PointProcessor();	
		}
		
	}

	if(InNumPrim)
	{
		auto PrimProcessor = [this,InNumPrim,ConstTopologyPage]()
		{
			const int64 PageAddOffset = ProcessPageAdd(InNumPrim, EVexKit_AttribOwner::PRIMITIVE, *this, ConstTopologyPage);  
			Topology.PrimitiveToVertex.AddSharedPage(PageAddOffset, ConstTopologyPage);
			PrimType.AddConstPage(PageAddOffset);
			PrimBody.AddConstPage(PageAddOffset);
			FVexKit_AttributeDict& AttributeDict = Attributes.Get(EVexKit_AttribOwner::PRIMITIVE_GROUP);
			for (auto& [Name, Attrib] : AttributeDict.Data)
			{
				Attrib.AddConstPage(PageAddOffset);
			}
		};
		if(bParallel)
		{
			AddTasks.Emplace(UE::Tasks::Launch(TEXT("VC::AddPrim"), MoveTemp(PrimProcessor)));
		}
		else
		{
			PrimProcessor();
		}
	}

	if(InNumVertex)
	{
		auto VertexProcessor = [this,InNumVertex,ConstTopologyPage]()
			{
				const int64 PageAddOffset = ProcessPageAdd(InNumVertex, EVexKit_AttribOwner::VERTEX, *this, ConstTopologyPage); 
				Topology.VertexToPoint.AddSharedPage(PageAddOffset, ConstTopologyPage);
				Topology.VertexToPrimitive.AddSharedPage(PageAddOffset, ConstTopologyPage);
				Topology.VertexToHedgeNext.AddSharedPage(PageAddOffset, ConstTopologyPage);
				Topology.VertexToHedgePrev.AddSharedPage(PageAddOffset,ConstTopologyPage);
				Topology.VertexToVertexNext.AddSharedPage(PageAddOffset, ConstTopologyPage);
				Topology.VertexToVertexPrev.AddSharedPage(PageAddOffset, ConstTopologyPage);

				FVexKit_AttributeDict& AttributeDict = Attributes.Get(EVexKit_AttribOwner::VERTEX_GROUP);
				for (auto& [Name, Attrib] : AttributeDict.Data)
				{
					Attrib.AddConstPage(PageAddOffset);
				}
			};
		if(bParallel)
		{
			AddTasks.Emplace(UE::Tasks::Launch(TEXT("VC::AddPrim"), MoveTemp(VertexProcessor)));
		}
		else
		{
			VertexProcessor();
		}
	}

	if(!Indices.Get(EVexKit_AttribOwner::GLOBAL).IndexToOffset.PageArray.Num())
	{
		auto GlobalProcessor = [this, ConstTopologyPage]()
		{
			ProcessPageAdd(1, EVexKit_AttribOwner::GLOBAL,*this, ConstTopologyPage);
		};
		if(bParallel)
		{
			AddTasks.Emplace(UE::Tasks::Launch(TEXT("VC::AddDetail"), MoveTemp(GlobalProcessor)));
		}
		else
		{
			GlobalProcessor();
		}
	}

	UE::Tasks::Wait(AddTasks);
}

void FVexKit_Geo::CreateAttrib(FVexKit_GeoAttribEdit& InGeoAttribEdit)
{
	FVexKit_AttributeDict& AttributeDict = Attributes.Get(InGeoAttribEdit.AttribEditId.AttribOwner);
	const FVexKit_Attribute* Attribute = AttributeDict.Data.Find(InGeoAttribEdit.AttribEditId.Name);
	if(Attribute == nullptr || Attribute->TypeTermBase != InGeoAttribEdit.TypeTermBase) // create or override.
	{
		
		// build shared page.
		const VexKit_Static::FTypeTermBaseContext* TypeTermBaseContext = VexKit_Static::GetTypeTermBaseToScriptStructMap().Find(InGeoAttribEdit.TypeTermBase);
		if(!TypeTermBaseContext || !TypeTermBaseContext->ScriptStruct)
		{
			UE_LOG(LogVexKit, Warning, TEXT("CreateAttrib failed: invalid TypeTermBase for %s"), *InGeoAttribEdit.AttribEditId.Name.ToString());
			return;
		}
		const FSharedStruct& SharedPage = TypeTermBaseContext->Page;
		// Use struct defaults from the page allocation; avoid calling into attribute ops here.
		EVexKit_AttribOwner IndexOwner = InGeoAttribEdit.AttribEditId.AttribOwner;
		switch (IndexOwner)
		{
		case EVexKit_AttribOwner::VERTEX_GROUP:
			IndexOwner = EVexKit_AttribOwner::VERTEX;
			break;
		case EVexKit_AttribOwner::POINT_GROUP:
			IndexOwner = EVexKit_AttribOwner::POINT;
			break;
		case EVexKit_AttribOwner::PRIMITIVE_GROUP:
			IndexOwner = EVexKit_AttribOwner::PRIMITIVE;
			break;
		case EVexKit_AttribOwner::EDGE_GROUP:
			IndexOwner = EVexKit_AttribOwner::POINT;
			break;
		default:
			break;
		}
		int64 ElemCount = Indices.Get(IndexOwner).OffsetToIndex.Num();
		const int64 PageCount =  FMath::CeilToInt(ElemCount / static_cast<double>(GVexKit_PageSize));
		FVexKit_Attribute NewAttribute(InGeoAttribEdit.TypeTermBase);
		NewAttribute.AddSharedPage(PageCount, SharedPage);
		AttributeDict.Data.Add(InGeoAttribEdit.AttribEditId.Name, MoveTemp(NewAttribute));
	}
}

void FVexKit_Geo::CreateEdgeGroup(FName Name)
{
	FVexKit_AttributeDict& EdgeGroupDict = Attributes.Get(EVexKit_AttribOwner::EDGE_GROUP);
	const FVexKit_Attribute* EdgeGroup = EdgeGroupDict.Data.Find(Name);
	if(EdgeGroup == nullptr)
	{
		// build shared page.
		const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Int1;
		const int64 ElemCount = Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex.Num();
		const int64 PageCount = ElemCount / GVexKit_PageSize;
		FVexKit_Attribute NewAttribute(TypeTermBase);
		NewAttribute.AddConstPage(PageCount);
		EdgeGroupDict.Data.Add(Name, MoveTemp(NewAttribute));
	}
}

int64 FVexKit_Geo::CalcPageAdd(int64 InNumAdd, const FVexKit_ATITopology& InTopology)
{
	const int64 NumElemCurrent = InTopology.Num();
	const int64 NumPageCurrent = InTopology.PageArray.Num();
	const int64 NumElemNext = NumElemCurrent + InNumAdd;
	const int64 NumPageNext = FMath::CeilToInt(NumElemNext / static_cast<double>(GVexKit_PageSize));

	return NumPageNext - NumPageCurrent;
}

FVexKit_Attribute* FVexKit_Geo::GetAttrib(EVexKit_AttribOwner InAttribOwner, FName InName)
{
	
	if(InAttribOwner == EVexKit_AttribOwner::POINT && InName == VexKit_Attrib_P)
	{
		return &P;
	}
	if(InAttribOwner == EVexKit_AttribOwner::PRIMITIVE && InName == VexKit_Attrib_PrimType)
	{
		return &PrimType;
	}
	if(InAttribOwner == EVexKit_AttribOwner::PRIMITIVE && InName == VexKit_Attrib_PrimBody)
	{
		return &PrimBody;
	}
	{
		return Attributes.Get(InAttribOwner).Data.Find(InName);
	}
}

void FVexKit_Geo::RemovePointFromEdgeGroup(int64 InPointOffset)
{
	FVexKit_AttributeDict& EdgeGroupDict = Attributes.Get(EVexKit_AttribOwner::EDGE_GROUP);
	for (auto& [Data, Attribute] : EdgeGroupDict.Data)
	{
		FVexKit_IntArray& OutPointEdgeGroup = Attribute[InPointOffset].GetMutableRef<FVexKit_IntArray>();
		for (const int64& OutOtherPointOffset : OutPointEdgeGroup.Value)
		{
			Attribute.CopyOnWrite(OutOtherPointOffset);
			FVexKit_IntArray& OutOtherPointEdgeGroup = Attribute[OutOtherPointOffset].GetMutableRef<FVexKit_IntArray>();
			OutOtherPointEdgeGroup.Value.Remove(InPointOffset);
		}
		if(OutPointEdgeGroup.Value.Num())
		{
			Attribute[InPointOffset] = FVexKit_IntArray();
		}
	}
}

FVexKit_Geo::FVexKit_Geo() :P(VexKit_Static::TypeTermBase::Vec30) {}
FVexKit_Geo::FVexKit_Geo(const FVexKit_Geo& O) :Indices(O.Indices), Attributes(O.Attributes), Topology(O.Topology), P(O.P), PrimType(O.PrimType), CookTime(O.CookTime), PrimBody(O.PrimBody) {}
FVexKit_Geo& FVexKit_Geo::operator=(const FVexKit_Geo& O) { Indices = O.Indices; Attributes = O.Attributes; Topology = O.Topology; P = O.P; PrimType = O.PrimType; PrimBody = O.PrimBody; CookTime = O.CookTime; return *this; }

void FVexKit_Geo::ClearDirty()
{
	for (FVexKit_IndexMap& Data : Indices.Data)
	{
		Data.IndexToOffset.ClearDirty();
		Data.OffsetToIndex.ClearDirty();
	}

	for (FVexKit_AttributeDict& FVexKit_AttributeDict : Attributes.Data)
	{
		for (auto& [Name, Attribute] : FVexKit_AttributeDict.Data)
		{
			Attribute.ClearDirty();
		}
	}

	Topology.PrimitiveToVertex.ClearDirty();
	Topology.VertexToPoint.ClearDirty();
	Topology.VertexToPrimitive.ClearDirty();
	Topology.PointToVertex.ClearDirty();
	Topology.VertexToVertexPrev.ClearDirty();
	Topology.VertexToVertexNext.ClearDirty();
	Topology.VertexToHedgePrev.ClearDirty();
	Topology.VertexToHedgeNext.ClearDirty();

	P.ClearDirty();

	PrimType.ClearDirty();
	PrimBody.ClearDirty();
}
void FVexKit_Geo::Merge(const FVexKit_Geo& InOther)
{
	FVexKit_Geo MutableInOther = InOther;
	MutableInOther.ClearDirty();
	
	static auto MergeOffsetList = [](FVexKit_ATITopology& InSelfAttrib, const FVexKit_ATITopology& InOtherAttribConstRef, const int64 Base)
	{
		FVexKit_ATITopology InOtherAttrib = InOtherAttribConstRef;
		for(int64 I = 0; I < InOtherAttrib.PageArray.Num(); I++)
		{
			InOtherAttrib.CopyOnWrite(I * GVexKit_PageSize);
			FSharedStruct& Page = InOtherAttrib.PageArray[I];
			FVexKit_IntPage& IntPage = Page.Get<FVexKit_IntPage>();
			for (int64& Value : IntPage.Value)
			{
				if(Value != VexKit_INDEX_NONE_64)
				{
					Value += Base;
				}
			}
			InSelfAttrib.AddSharedPage(1, Page);
		}
	};

	static auto MergeEdgeGroup = [](FVexKit_Attribute& InSelfAttrib, const FVexKit_Attribute* InOtherAttribPtr, const int64 Base, int32 PageAddOffset)
	{
		if(InOtherAttribPtr && InSelfAttrib.TypeTermBase == InOtherAttribPtr->TypeTermBase)
		{
			ensure(InOtherAttribPtr->PageArray.Num() == PageAddOffset);
			FVexKit_Attribute InOtherAttrib = *InOtherAttribPtr;
			for(int64 I = 0; I < InOtherAttrib.PageArray.Num(); I++)
			{
				InOtherAttrib.CopyOnWrite(I * GVexKit_PageSize);
				FSharedStruct& Page = InOtherAttrib.PageArray[I];
				FVexKit_IntArrayPage& IntPage = Page.Get<FVexKit_IntArrayPage>();
				for (FVexKit_IntArray& Value : IntPage.Value)
				{
					if(Value.Value.Num())
					{
						for (int64& PointOffset : Value.Value)
						{
							if(PointOffset != VexKit_INDEX_NONE_64)
                            {
                            	PointOffset += Base;
                            }
						}
					}
					
				}
				
				InSelfAttrib.AddSharedPage(1, Page);
			}
		}
		else
		{
			InSelfAttrib.AddConstPage(PageAddOffset);
		}
	};

	static auto MergeAttrib = [](FVexKit_Attribute& InSelfAttrib, FVexKit_Attribute* InOtherAttribPtr, int32 PageAddOffset)
	{
		if(InOtherAttribPtr && InSelfAttrib.TypeTermBase == InOtherAttribPtr->TypeTermBase)
		{
			ensure(InOtherAttribPtr->PageArray.Num() == PageAddOffset);
			for (FSharedStruct& Page : InOtherAttribPtr->PageArray)
			{
				InSelfAttrib.AddSharedPage(1, Page);
			}
		}
		else
		{
			InSelfAttrib.AddConstPage(PageAddOffset); // todo.
		}
	};
	
	const FSharedStruct& ConstTopologyPage = VexKit_Static::GetConstTopologyPage();// prefetch const topology page.

	// merge index, merge offset, merge topology. merge p, merge prim type. merge attrib. merge group. merge edge group.
	for(int32 AttribOwner = static_cast<uint8>(EVexKit_AttribOwner::VERTEX)/*VERTEX*/; AttribOwner <= static_cast<uint8>(EVexKit_AttribOwner::PRIMITIVE) /*PRIMITIVE*/ ; AttribOwner++)
	{
		// alignment offset.
		auto& [SelfIndexToOffset,SelfOffsetToIndex] = Indices.Data[AttribOwner];
		SelfOffsetToIndex.FixedNum = SelfOffsetToIndex.PageArray.Num() * GVexKit_PageSize;

		// merge index.
		const int64 NumIndexStart = SelfIndexToOffset.Num();
		const int64 NumOffsetStart = SelfOffsetToIndex.Num();
		auto& [OtherIndexToOffset,OtherOffsetToIndex] = MutableInOther.Indices.Data[AttribOwner];
		const int64 NumAddIndex = OtherIndexToOffset.Num();
		const int32 PageAddIndex = CalcPageAdd(NumAddIndex, SelfIndexToOffset);
		SelfIndexToOffset.AddSharedPage(PageAddIndex, ConstTopologyPage);
		for(int32 I = 0; I < NumAddIndex; I++)
		{
			SelfIndexToOffset[I+NumIndexStart] = static_cast<int64>(OtherIndexToOffset[I]) + NumOffsetStart;
		}

		// merge offset.
		const int32 SelfPageNumBefore = SelfOffsetToIndex.PageArray.Num(); // Self 合并前的页数
		const int32 PageAddOffset = OtherOffsetToIndex.PageArray.Num();
		MergeOffsetList(SelfOffsetToIndex,OtherOffsetToIndex, NumIndexStart);
		// alignment offset again.
		SelfOffsetToIndex.FixedNum = SelfOffsetToIndex.PageArray.Num() * GVexKit_PageSize;
		
		if(AttribOwner == static_cast<uint8>(EVexKit_AttribOwner::VERTEX)/*VERTEX*/)
		{
			// merge topology.
			MergeOffsetList(Topology.PointToVertex, MutableInOther.Topology.PointToVertex, NumOffsetStart);
			MergeOffsetList(Topology.PrimitiveToVertex, MutableInOther.Topology.PrimitiveToVertex, NumOffsetStart);
			MergeOffsetList(Topology.VertexToHedgeNext, MutableInOther.Topology.VertexToHedgeNext, NumOffsetStart);
			MergeOffsetList(Topology.VertexToHedgePrev, MutableInOther.Topology.VertexToHedgePrev, NumOffsetStart);
			MergeOffsetList(Topology.VertexToVertexNext, MutableInOther.Topology.VertexToVertexNext, NumOffsetStart);
			MergeOffsetList(Topology.VertexToVertexPrev, MutableInOther.Topology.VertexToVertexPrev, NumOffsetStart);
		}
		if(AttribOwner == static_cast<uint8>(EVexKit_AttribOwner::POINT)/*POINT*/)
		{
			// merge topology.
			MergeOffsetList(Topology.VertexToPoint, MutableInOther.Topology.VertexToPoint, NumOffsetStart);
			// merge P.
			MergeAttrib(P, &MutableInOther.P, PageAddOffset);

			// merge edge group.
			FVexKit_AttributeDict& SelfAttribDict = Attributes.Data[static_cast<uint8>(EVexKit_AttribOwner::EDGE_GROUP)];
			FVexKit_AttributeDict& OtherAttribDict = MutableInOther.Attributes.Data[static_cast<uint8>(EVexKit_AttribOwner::EDGE_GROUP)];
			for (auto&[Name, Attrib] : SelfAttribDict.Data)
			{
				if(!OtherAttribDict.Data.Contains(Name))
				{
					MergeEdgeGroup(SelfAttribDict.Data[Name],nullptr, NumOffsetStart, PageAddOffset);
				}
			}
			for (auto&[Name, Attrib] : OtherAttribDict.Data)
			{
				if(!SelfAttribDict.Data.Contains(Name))
				{
					// 创建新属性，页数为 Self 合并前的页数
					FVexKit_Attribute NewAttribute(Attrib.TypeTermBase);
					NewAttribute.AddConstPage(SelfPageNumBefore);
					SelfAttribDict.Data.Add(Name, MoveTemp(NewAttribute));
				}
				MergeEdgeGroup(SelfAttribDict.Data[Name],&Attrib, NumOffsetStart, PageAddOffset);
			}
		}
		if(AttribOwner == static_cast<uint8>(EVexKit_AttribOwner::PRIMITIVE))
		{
			// merge topology.
			MergeOffsetList(Topology.VertexToPrimitive, MutableInOther.Topology.VertexToPrimitive, NumOffsetStart);
			// merge prim type.
			MergeAttrib(PrimType, &MutableInOther.PrimType, PageAddOffset);
			// merge prim list.
			MergeAttrib(PrimBody, &MutableInOther.PrimBody, PageAddOffset);
		}

		// merge attrib.
		// merge group.
		for(auto& MyAttribOwner : {AttribOwner, AttribOwner+GVexKit_AttribNum})
		{
			FVexKit_AttributeDict& SelfAttribDict = Attributes.Data[MyAttribOwner];
			FVexKit_AttributeDict& OtherAttribDict = MutableInOther.Attributes.Data[MyAttribOwner];
			for (auto&[Name, Attrib] : SelfAttribDict.Data)
			{
				if(!OtherAttribDict.Data.Contains(Name))
				{
					MergeAttrib(SelfAttribDict.Data[Name],nullptr, PageAddOffset);
				}
			}
			for (auto&[Name, Attrib] : OtherAttribDict.Data)
			{
				if(!SelfAttribDict.Data.Contains(Name))
				{
					// 创建新属性，页数为 Self 合并前的页数
					FVexKit_Attribute NewAttribute(Attrib.TypeTermBase);
					NewAttribute.AddConstPage(SelfPageNumBefore);
					SelfAttribDict.Data.Add(Name, MoveTemp(NewAttribute));
				}
				MergeAttrib(SelfAttribDict.Data[Name],&Attrib, PageAddOffset);
			}
		}
	}

	// merge detail.
	{
		constexpr int32 GlobalAttribOwner = static_cast<uint8>(EVexKit_AttribOwner::GLOBAL); // global attrib cannot merge, just override if not exist.
		FVexKit_AttributeDict& SelfAttribDict = Attributes.Data[GlobalAttribOwner];
		FVexKit_AttributeDict& OtherAttribDict = MutableInOther.Attributes.Data[GlobalAttribOwner];
		for (auto&[Name, Attrib] : OtherAttribDict.Data)
		{
			if(!SelfAttribDict.Data.Contains(Name))
			{
				SelfAttribDict.Data.Add(Name, Attrib);
			}
		}
	}
}

bool FVexKit_Geo::CanCreateAttrib(EVexKit_AttribOwner InAttribOwner, FName InName)
{
	if(InName == VexKit_Attrib_ElemNum) { return false; };
	if(InName == VexKit_Attrib_NumElem) { return false; };
	if(InName == VexKit_Attrib_PtNum) { return false; };
	if(InName == VexKit_Attrib_PrimNum) { return false; };
	if(InName == VexKit_Attrib_VtxNum) { return false; };
	if(InName == VexKit_Attrib_NumPt) { return false; };
	if(InName == VexKit_Attrib_NumPrim) { return false; };
	if(InName == VexKit_Attrib_NumVtx) { return false; };

	if(InAttribOwner == EVexKit_AttribOwner::POINT && InName == VexKit_Attrib_P)
	{
		return false;
	}
	if(InAttribOwner == EVexKit_AttribOwner::PRIMITIVE && InName == VexKit_Attrib_PrimType)
	{
		return false;
	}
	if(InAttribOwner == EVexKit_AttribOwner::PRIMITIVE && InName == VexKit_Attrib_PrimBody)
	{
		return false;
	}

	return true;
}


int64 FVexKit_Geo::GetElemNum(EVexKit_AttribOwner O, int64 N) { switch(O) { case EVexKit_AttribOwner::VERTEX: return GetVertexNum(O,N); case EVexKit_AttribOwner::POINT: return GetPointNum(O,N); case EVexKit_AttribOwner::PRIMITIVE: return GetPrimNum(O,N); case EVexKit_AttribOwner::GLOBAL: return 0; } return VexKit_INDEX_NONE_64; }
int64 FVexKit_Geo::GetPointNum(EVexKit_AttribOwner O, int64 N) { switch(O) { case EVexKit_AttribOwner::VERTEX: { const int64 VO = Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset[N]; const int64 PO = Topology.VertexToPoint[VO]; return Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex[PO]; } case EVexKit_AttribOwner::POINT: return N; case EVexKit_AttribOwner::PRIMITIVE: { const int64 PrO = Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset[N]; const int64 VO = Topology.PrimitiveToVertex[PrO]; const int64 PO = Topology.VertexToPoint[VO]; return Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex[PO]; } } return VexKit_INDEX_NONE_64; }
int64 FVexKit_Geo::GetPrimNum(EVexKit_AttribOwner O, int64 N) { switch(O) { case EVexKit_AttribOwner::VERTEX: { const int64 VO = Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset[N]; const int64 PrO = Topology.VertexToPrimitive[VO]; return Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex[PrO]; } case EVexKit_AttribOwner::POINT: { const int64 PO = Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset[N]; const int64 VO = Topology.PointToVertex[PO]; const int64 PrO = Topology.VertexToPrimitive[VO]; return Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex[PrO]; } case EVexKit_AttribOwner::PRIMITIVE: return N; } return VexKit_INDEX_NONE_64; }
int64 FVexKit_Geo::GetVertexNum(EVexKit_AttribOwner O, int64 N) { switch(O) { case EVexKit_AttribOwner::VERTEX: return N; case EVexKit_AttribOwner::POINT: { const int64 PO = Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset[N]; const int64 VO = Topology.PointToVertex[PO]; return Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex[VO]; } case EVexKit_AttribOwner::PRIMITIVE: { const int64 PrO = Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset[N]; const int64 VO = Topology.PrimitiveToVertex[PrO]; return Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex[VO]; } } return VexKit_INDEX_NONE_64; }
int64 FVexKit_Geo::GetNumElem(EVexKit_AttribOwner O, int64 N) { switch(O) { case EVexKit_AttribOwner::VERTEX: return GetNumVertex(); case EVexKit_AttribOwner::POINT: return GetNumPoint(); case EVexKit_AttribOwner::PRIMITIVE: return GetNumPrim(); } return 0; }
int64 FVexKit_Geo::GetNumPoint() { return Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset.Num(); }
int64 FVexKit_Geo::GetNumPrim() { return Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset.Num(); }
int64 FVexKit_Geo::GetNumVertex() { return Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset.Num(); }

int64 FVexKit_Geo::GetBuiltinAttribValue(const FName& N, EVexKit_AttribOwner O, int64 I) { if(N==VexKit_Attrib_ElemNum) return GetElemNum(O,I); if(N==VexKit_Attrib_NumElem) return GetNumElem(O,I); if(N==VexKit_Attrib_PtNum) return GetPointNum(O,I); if(N==VexKit_Attrib_PrimNum) return GetPrimNum(O,I); if(N==VexKit_Attrib_VtxNum) return GetVertexNum(O,I); if(N==VexKit_Attrib_NumPt) return GetNumPoint(); if(N==VexKit_Attrib_NumPrim) return GetNumPrim(); if(N==VexKit_Attrib_NumVtx) return GetNumVertex(); return VexKit_INDEX_NONE_64; }
EVexKit_AttribOwner FVexKit_Geo::GetGroupOwnerFromAttribOwner(EVexKit_AttribOwner O) { uint8 V = static_cast<uint8>(O); if(V >= static_cast<uint8>(EVexKit_AttribOwner::VERTEX_GROUP)) return O; return static_cast<EVexKit_AttribOwner>(V + 4); }
FString FVexKit_Geo::GetPrimTypeString(const int64& T) { EVexKit_PrimitiveType E = static_cast<EVexKit_PrimitiveType>(T); if(E==EVexKit_PrimitiveType::NONE) return TEXT("none"); if(E==EVexKit_PrimitiveType::POLYGON) return TEXT("poly"); if(E==EVexKit_PrimitiveType::POLYLINE) return TEXT("polyline"); if(E==EVexKit_PrimitiveType::VOLUME) return TEXT("volume"); if(E==EVexKit_PrimitiveType::BEZIER) return TEXT("bezier"); return TEXT(""); }
const FVexKit_Geo& FVexKit_PrimPacked::GetGeo() { return Geo; }
bool FVexKit_PrimPacked::SetGeo(const FVexKit_Geo& G) { Geo = G; Geo.ClearDirty(); return true; }

bool FVexKit_PrimVolume::SetResolution(const FUintVector& R)
{
	Resolution = R;
	FVexKit_VexContext VC;
	VC.GeoInput.Inputs = {FVexKit_Geo()};
	VC.GeoInput.Outputs.SetNum(1);
	VC.GeoInput.CopyInputsToOutputs();
	VC.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), 0.0);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("ix"), (int64)0);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("iy"), (int64)0);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("iz"), (int64)0);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("resx"), (int64)R.X);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("resy"), (int64)R.Y);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("resz"), (int64)R.Z);
		for (uint32 Z = 0; Z < R.Z; Z++) for (uint32 Y = 0; Y < R.Y; Y++) for (uint32 X = 0; X < R.X; X++)
		{
			VexKit_Func::Topology::AddPoint(VCI, FVector(X, Y, Z));
		}
	});
	VC.Commit();
	Geo = VC.GeoInput.Outputs[0];
	if (R.X > 0 && R.Y > 0 && R.Z > 0)
	{
		FVexKit_Attribute* Ix = Geo.GetAttrib(EVexKit_AttribOwner::POINT, TEXT("ix"));
		FVexKit_Attribute* Iy = Geo.GetAttrib(EVexKit_AttribOwner::POINT, TEXT("iy"));
		FVexKit_Attribute* Iz = Geo.GetAttrib(EVexKit_AttribOwner::POINT, TEXT("iz"));
		auto& [IndexToOffset, OffsetToIndex] = Geo.Indices.Get(EVexKit_AttribOwner::POINT);
		if (Ix && Iy && Iz)
		{
			for (uint32 Z = 0; Z < R.Z; Z++) for (uint32 Y = 0; Y < R.Y; Y++) for (uint32 X = 0; X < R.X; X++)
			{
				const int64 P = static_cast<int64>(X) + static_cast<int64>(Y) * R.X + static_cast<int64>(Z) * R.X * R.Y;
				if (!IndexToOffset.IsValidIndex(P)) { continue; }
				const int64 O = IndexToOffset[P];
				if (O == VexKit_INDEX_NONE_64 || O < 0 || !Ix->IsValidIndex(O) || !Iy->IsValidIndex(O) || !Iz->IsValidIndex(O)) { continue; }
				int64 Vx = static_cast<int64>(X);
				int64 Vy = static_cast<int64>(Y);
				int64 Vz = static_cast<int64>(Z);
				Ix->Apply(EVexKit_GeoMode::SET, O, reinterpret_cast<uint8*>(&Vx));
				Iy->Apply(EVexKit_GeoMode::SET, O, reinterpret_cast<uint8*>(&Vy));
				Iz->Apply(EVexKit_GeoMode::SET, O, reinterpret_cast<uint8*>(&Vz));
			}
		}
	}
	return true;
}
const FUintVector& FVexKit_PrimVolume::GetResolution() const { return Resolution; }
bool FVexKit_PrimVolume::SetVoxelSize(double V) { VoxelSize = V; return true; }
const double& FVexKit_PrimVolume::GetVoxelSize() { return VoxelSize; }

const double& FVexKit_PrimVolume::GetDensity(const FUintVector& C)
{
	static double Z = 0.0;
	if (C.X >= Resolution.X || C.Y >= Resolution.Y || C.Z >= Resolution.Z) return Z;
	const int64 P = static_cast<int64>(C.X) + static_cast<int64>(C.Y) * Resolution.X + static_cast<int64>(C.Z) *
		Resolution.X * Resolution.Y;
	FVexKit_Attribute* D = const_cast<FVexKit_Geo&>(Geo).GetAttrib(EVexKit_AttribOwner::POINT, TEXT("density"));
	if (D)
	{
		auto& [I2O, O2I] = Geo.Indices.Get(EVexKit_AttribOwner::POINT);
		if (I2O.IsValidIndex(P))
		{
			const int64 O = I2O[P];
			return (*D)[O].Get<double>();
		}
	}
	return Z;
}

bool FVexKit_PrimVolume::GetDensity_Batch(TArray<double>& InOutDensities)
{
	TArray<double>& Ret = InOutDensities;
	FVexKit_Attribute* D = const_cast<FVexKit_Geo&>(Geo).GetAttrib(EVexKit_AttribOwner::POINT, TEXT("density"));
	if(D)
	{
		const int32 ElemNum = Resolution.X * Resolution.Y * Resolution.Z;
		Ret.Reserve(ElemNum);
		for (FSharedStruct& Page : D->PageArray)
		{
			const FVexKit_FloatPage& DensityPage = Page.Get<FVexKit_FloatPage>();
			Ret.Append(DensityPage.Value);
		}
		Ret.SetNum(ElemNum);
		return true;
	}
	return false;
}

void FVexKit_PrimVolume::VolumeWrangle(TFunctionRef<void(FVexKit_VexContextInstance& VCI)> InBody, bool bCommit, TArray<FVexKit_TypeTerm>* InLocalVarTypes, FVexKit_ChannelVariables* InChannelVariables)
{
	FVexKit_VexContext VC;
	VC.GeoInput.Inputs = {Geo};
	VC.GeoInput.Outputs.SetNum(1);
	VC.GeoInput.CopyInputsToOutputs();
	if (InLocalVarTypes) VC.LocalVarTypes = *InLocalVarTypes;
	if (InChannelVariables) VC.ChannelVariables = *InChannelVariables;
	VC.Wrangle(EVexKit_AttribOwner::POINT, InBody);
	if (bCommit)
	{
		VC.Commit();
		Geo = VC.GeoInput.Outputs[0];
	}
	else { VC.Reset(); }
}
void FVexKit_GeoInput::CopyInputsToOutputs() { if(Outputs.Num() == 0) Outputs.SetNum(1); for(int32 I = 0, N = FMath::Min(Outputs.Num(), Inputs.Num()); I < N; I++) { Outputs[I] = Inputs[I]; Outputs[I].ClearDirty(); } }

FVexKit_VexContextInstance::FVexKit_VexContextInstance(FVexKit_VexContext* O, int64 S, int32 NV, int32 NP, int32 NPr) { Owner = O; SourceElem = S; NumVertex = NV; NumPoint = NP; NumPrimitive = NPr; }

void FVexKit_VexContext::Commit(bool bReset)
{
	// log.
	{
		for (FVexKit_VexContextInstance& Instance : Instances)
		{
			for (FVexKit_DataCommandLog& DataCommandLog : Instance.GeoCommandQueue.Log)
			{
				Log += DataCommandLog.Message;
			}
			if(Instance.GeoCommandQueue.Log.Num())
			{
				Log += TEXT('\n');
			}
		}
	}
	if(GeoInput.Outputs.IsEmpty()){ return; }
	FVexKit_Geo& OutGeo0 = GeoInput.Outputs[0];
	
	// net alloc.
	{
		if(Instances.Num())
		{
			FInt64Vector TotalSum = ParallelPrefixSum(0, Instances.Num());
			OutGeo0.AddNum(TotalSum[0], TotalSum[1], TotalSum[2]);
		}
	}
	
	// point add.
	{
		auto& [OutIndexToOffset, OutOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.PointAdd.Num(); I < N; ++I)
			{
				const int64 OutIndex = Instance.NumPoint + Instance.NetPoints + I;
				if(!OutIndexToOffset.IsValidIndex(OutIndex)) continue;
				const int64 OutOffset = OutIndexToOffset[OutIndex];
				const FVexKit_GeoCommandPointAdd& GeoCommandPointAdd = Instance.GeoCommandQueue.PointAdd[I];
				if(GeoCommandPointAdd.SrcPt == VexKit_INDEX_NONE_64)
				{
					OutGeo0.P[OutOffset] = GeoCommandPointAdd.Pos;
				}
				else
				{
					const int64 InIndex = GeoCommandPointAdd.SrcPt < Instance.NumPoint ? GeoCommandPointAdd.SrcPt : GeoCommandPointAdd.SrcPt + Instance.NetPoints;
					if(!OutIndexToOffset.IsValidIndex(InIndex)) continue;
					const int64 InOffset = OutIndexToOffset[InIndex];
					OutGeo0.P[OutOffset] = OutGeo0.P[InOffset]; // copy p.
					FVexKit_AttributeDict& OutAttributeDict = OutGeo0.Attributes.Get(EVexKit_AttribOwner::POINT);
					FVexKit_AttributeDict& InAttributeDict = OutGeo0.Attributes.Get(EVexKit_AttribOwner::POINT);
					for (auto& [Name, OutAttrib] : OutAttributeDict.Data)
					{
						if(InAttributeDict.Data.Contains(Name))
						{
							FVexKit_Attribute& InAttrib = InAttributeDict.Data[Name]; 
							OutAttrib[OutOffset] = InAttrib[InOffset]; // copy attrib.
						}
					}
				}
			}
		}, ParallelForFlags);
	}

	// prim add.
	{
		auto& [OutIndexToOffset, OutOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.PrimAdd.Num(); I < N; ++I)
			{
				const int64 OutIndex = Instance.NumPrimitive + Instance.NetPrimitives + I;
				if(!OutIndexToOffset.IsValidIndex(OutIndex)) continue;
				const int64 OutOffset = OutIndexToOffset[OutIndex];
				const FVexKit_GeoCommandPrimAdd& GeoCommandPrimAdd = Instance.GeoCommandQueue.PrimAdd[I];
				OutGeo0.PrimType[OutOffset] = GeoCommandPrimAdd.PrimType;
				OutGeo0.PrimBody[OutOffset] = FVexKit_PrimitiveHandle::GetConstHandle(GeoCommandPrimAdd.PrimType);
			}
		}, ParallelForFlags);
	}

	// vertex add.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.VertexAdd.Num(); I < N; ++I)
			{
				const int64 OutVertexIndex = Instance.NumVertex + Instance.NetVertices + I;
				if(!OutVertexIndexToOffset.IsValidIndex(OutVertexIndex)) continue;
				const int64 OutVertexOffset = OutVertexIndexToOffset[OutVertexIndex];
				const FVexKit_GeoCommandVertexAdd& GeoCommandVertexAdd = Instance.GeoCommandQueue.VertexAdd[I];

				const int64 OutPrimIndex = GeoCommandVertexAdd.PrimNum  < Instance.NumPrimitive ? GeoCommandVertexAdd.PrimNum : GeoCommandVertexAdd.PrimNum + Instance.NetPrimitives;
				if(!OutPrimIndexToOffset.IsValidIndex(OutPrimIndex)) continue;
				const int64 OutPrimOffset = OutPrimIndexToOffset[OutPrimIndex];

				const int64 OutPointIndex = GeoCommandVertexAdd.PtNum < Instance.NumPoint ? GeoCommandVertexAdd.PtNum : GeoCommandVertexAdd.PtNum + Instance.NetPoints;
				if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex)) continue;
				const int64 OutPointOffset = OutPointIndexToOffset[OutPointIndex];

				
				OutGeo0.Topology.VertexToPrimitive[OutVertexOffset] = OutPrimOffset; // vertex to prim.
				OutGeo0.Topology.VertexToPoint[OutVertexOffset] = OutPointOffset; // vertex to point.

				OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset, [&]()
				{
					const int64 PointHeadToVertexOffset = OutGeo0.Topology.PointToVertex[OutPointOffset]; // point to vertex.
					if(PointHeadToVertexOffset == VexKit_INDEX_NONE_64)
					{
						OutGeo0.Topology.PointToVertex[OutPointOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = OutVertexOffset;
					}
					else
					{
						// PointHeadToVertexPrev <=> PointHeadToVertex -> PointHeadToVertexPrev <=> OutVertexOffset <=> PointHeadToVertex. 
						const int64 PointHeadToVertexPrevOffset = OutGeo0.Topology.VertexToVertexPrev[PointHeadToVertexOffset];

						OutGeo0.Topology.VertexToVertexNext[PointHeadToVertexPrevOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = PointHeadToVertexOffset;

						OutGeo0.Topology.VertexToVertexPrev[PointHeadToVertexOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = PointHeadToVertexPrevOffset;
					}
				});
				
				OutGeo0.WriteLock(EVexKit_AttribOwner::PRIMITIVE, OutPrimOffset, [&]()
				{
					const int64 PrimHeadToVertexOffset = OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset]; // prim to vertex.
					if(PrimHeadToVertexOffset == VexKit_INDEX_NONE_64)
					{
						OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset] = OutVertexOffset;
					}
					else
					{
						// PrimHeadToHedgePrev <=> PrimHeadToVertex -> PrimHeadToHedgePrev <=> OutVertexOffset <=> PrimHeadToVertex.
						const int64 PrimHeadToHedgePrevOffset = OutGeo0.Topology.VertexToHedgePrev[PrimHeadToVertexOffset];

						OutGeo0.Topology.VertexToHedgeNext[PrimHeadToHedgePrevOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset] = PrimHeadToVertexOffset;

						OutGeo0.Topology.VertexToHedgePrev[PrimHeadToVertexOffset] = OutVertexOffset;
						OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset] = PrimHeadToHedgePrevOffset;
					}
				});
			}
		}, ParallelForFlags);
	}

	

	// vertex rewire.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.VertexRewires.Num(); I < N; ++I)
			{
				const FVexKit_GeoCommandVertexRewire& GeoCommandVertexRewire = Instance.GeoCommandQueue.VertexRewires[I];
				int64 OutVertexIndex = GeoCommandVertexRewire.VtxIdx;
				const int64 OutPrimIndex = GeoCommandVertexRewire.PrimNum;
				const int64 OutPointIndex = GeoCommandVertexRewire.PtNum;
				if(OutPointIndex == VexKit_INDEX_NONE_64) { continue; };

				if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex)) continue;
				const int64 NewPointOffset = OutPointIndexToOffset[OutPointIndex];

				int64 OutVertexOffset;
				if(!PickVertexOffset(OutGeo0, OutVertexIndex, OutPrimIndex, Instance, OutVertexOffset)) { continue; };

				const int64 OldPointOffset = OutGeo0.Topology.VertexToPoint[OutVertexOffset];
				if(OldPointOffset == NewPointOffset) continue; // make sure we are not break the same point.
				OutGeo0.Topology.VertexToPoint[OutVertexOffset] = NewPointOffset;
				
				// break link to old point.
				{
				 	if(OldPointOffset != VexKit_INDEX_NONE_64)	// make sure we are not break the empty point
					{
						OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OldPointOffset, [&]()
						{
							const int64 OutVertexToVertexNextOffset = OutGeo0.Topology.VertexToVertexNext[OutVertexOffset];
							const int64 OutVertexToVertexPrevOffset = OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset];
							OutGeo0.Topology.VertexToVertexPrev[OutVertexToVertexNextOffset] = OutVertexToVertexPrevOffset;
							OutGeo0.Topology.VertexToVertexNext[OutVertexToVertexPrevOffset] = OutVertexToVertexNextOffset;

							const int64 OldPointHeadToVertex = OutGeo0.Topology.PointToVertex[OldPointOffset];
							if(OldPointHeadToVertex == OutVertexOffset)
							{
								int64 OldPointHeadToVertexNext = OutGeo0.Topology.VertexToVertexNext[OldPointHeadToVertex];
								if(OldPointHeadToVertexNext == OutVertexOffset) { OldPointHeadToVertexNext = VexKit_INDEX_NONE_64; };
								OutGeo0.Topology.PointToVertex[OldPointOffset] = OldPointHeadToVertexNext;
							};
						});
					}
				}

				// rewire to new point.
				{
					OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, NewPointOffset, [&]()
					{
						const int64 PointHeadToVertexOffset = OutGeo0.Topology.PointToVertex[NewPointOffset]; // point to vertex.
						if(PointHeadToVertexOffset == VexKit_INDEX_NONE_64)
						{
							OutGeo0.Topology.PointToVertex[NewPointOffset] = OutVertexOffset;
							OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = OutVertexOffset;
							OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = OutVertexOffset;
						}
						else
						{
							// PointHeadToVertexPrev <=> PointHeadToVertex -> PointHeadToVertexPrev <=> OutVertexOffset <=> PointHeadToVertex. 
							const int64 PointHeadToVertexPrevOffset = OutGeo0.Topology.VertexToVertexPrev[PointHeadToVertexOffset];

							OutGeo0.Topology.VertexToVertexNext[PointHeadToVertexPrevOffset] = OutVertexOffset;
							OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = PointHeadToVertexOffset;

							OutGeo0.Topology.VertexToVertexPrev[PointHeadToVertexOffset] = OutVertexOffset;
							OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = PointHeadToVertexPrevOffset;
						}
					});
				}
			}
		}, ParallelForFlags);
	}

	// local variable .
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		auto& [OutDetailIndexToOffset, OutDetailOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::GLOBAL);
		FVexKit_ATITopology* LocalVarOffsetPicker[4] = {&OutVertexIndexToOffset, &OutPointIndexToOffset, &OutPrimIndexToOffset, &OutDetailIndexToOffset};
		FVexKit_ATITopology& LocalVarIndexToOffset = *LocalVarOffsetPicker[static_cast<uint8>(LocalVarAttribOwner)];
		TArray<FVexKit_Attribute*> LocalVarAttribs; LocalVarAttribs.Reserve(LocalVarTypes.Num());
		TArray<FName> LocalVarAttribNames; LocalVarAttribNames.Reserve(LocalVarTypes.Num());
		for (auto& TypeTerm : LocalVarTypes)
		{
			FString NameStr = TypeTerm.Identifier; NameStr.RemoveFromStart(TEXT("@"));
			FName Name = FName(NameStr);
			LocalVarAttribNames.Push(Name);
			if(OutGeo0.CanCreateAttrib(LocalVarAttribOwner, Name))
			{
				FVexKit_GeoAttribEdit GeoAttribEdit;
				GeoAttribEdit.TypeTermBase = static_cast<FVexKit_TypeTermBase>(TypeTerm);
				GeoAttribEdit.AttribEditId.AttribOwner = LocalVarAttribOwner;
				GeoAttribEdit.AttribEditId.Name = Name;
				GeoAttribEdit.bDoCreate = true;
				GeoAttribEdit.DefaultValue.Reset();
				GeoAttribEdit.CmdList.Reset();
				OutGeo0.CreateAttrib(GeoAttribEdit);
			}
		}
		for (int32 I = 0, N = LocalVarAttribNames.Num(); I < N; I++)
		{
			const FName& LocalVarAttribName = LocalVarAttribNames[I];
			FVexKit_Attribute* Attribute = OutGeo0.GetAttrib(LocalVarAttribOwner, LocalVarAttribName);
			if(Attribute && Attribute->TypeTermBase != static_cast<FVexKit_TypeTermBase>(LocalVarTypes[I])) { Attribute = nullptr; };
			LocalVarAttribs.Push(Attribute);
		}
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int32 I = 0, N = Instance.GeoCommandQueue.LocalVars.Num(); I < N; I++)
			{
				auto& LocalVar =  Instance.GeoCommandQueue.LocalVars[I];
				
				FVexKit_Attribute* Attribute = LocalVarAttribs[I];
				if(Attribute)
				{
					if(!LocalVarIndexToOffset.IsValidIndex(Instance.SourceElem)) continue;
					const int64 OutOffset = LocalVarIndexToOffset[Instance.SourceElem];
					if(OutOffset == VexKit_INDEX_NONE_64 || OutOffset < 0 || !Attribute->IsValidIndex(OutOffset)) { continue; }
					const bool bIdentical = LocalVar.Value.GetScriptStruct()->CompareScriptStruct(LocalVar.Value.GetMemory(), (*Attribute)[OutOffset].GetMemory(), 0);
					if(!bIdentical)
					{
						Attribute->Apply(EVexKit_GeoMode::SET, OutOffset, LocalVar.Value.GetMutableMemory());
					}
				}
			}
		}, ParallelForFlags);
	}

	// attrib edit.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		auto& [OutDetailIndexToOffset, OutDetailOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::GLOBAL);
		for (FVexKit_VexContextInstance& Instance : Instances)
		{
			for(int64 I = 0, N = Instance.GeoCommandQueue.AttribEdit.Num(); I < N; ++I)
			{
				FVexKit_GeoAttribEdit& GeoAttribEdit = Instance.GeoCommandQueue.AttribEdit[I];
				auto& [AttribOwner, Name] = GeoAttribEdit.AttribEditId;
				if(GeoAttribEdit.bDoCreate && OutGeo0.CanCreateAttrib(LocalVarAttribOwner, Name))
				{
					OutGeo0.CreateAttrib(GeoAttribEdit);
				}
			}
		}
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.AttribEdit.Num(); I < N; ++I)
			{
				FVexKit_GeoAttribEdit& GeoAttribEdit = Instance.GeoCommandQueue.AttribEdit[I];
				auto& [AttribOwner, Name] = GeoAttribEdit.AttribEditId;
				FVexKit_Attribute* Attribute = OutGeo0.GetAttrib(AttribOwner, Name);
				bool bIsPrimType = (AttribOwner == EVexKit_AttribOwner::PRIMITIVE) && (Name == VexKit_Attrib_PrimType);
				if(!Attribute) { continue; }
				
				switch(AttribOwner)
				{
				case EVexKit_AttribOwner::POINT:
				case EVexKit_AttribOwner::POINT_GROUP:
					{
						for (FVexKit_DataCommandAttribEdit& CmdList : GeoAttribEdit.CmdList)
						{
							if(CmdList.Data.GetScriptStruct() != GeoAttribEdit.DefaultValue.GetScriptStruct()) { continue; }
							int64 OutPointIndex = CmdList.ObjId < Instance.NumPoint ? CmdList.ObjId : CmdList.ObjId + Instance.NetPoints;
							if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex)) continue;
							int64 OutPointOffset = OutPointIndexToOffset[OutPointIndex];
							if(OutPointOffset == VexKit_INDEX_NONE_64 || OutPointOffset < 0 || !Attribute->IsValidIndex(OutPointOffset)) { continue; }
							Attribute->Apply(CmdList.Mode, OutPointOffset, CmdList.Data.GetMutableMemory());
						}
						break;
					}
				case EVexKit_AttribOwner::PRIMITIVE:
				case EVexKit_AttribOwner::PRIMITIVE_GROUP:
					{
						for (FVexKit_DataCommandAttribEdit& CmdList : GeoAttribEdit.CmdList)
						{
							if(CmdList.Data.GetScriptStruct() != GeoAttribEdit.DefaultValue.GetScriptStruct()) { continue; }
							int64 OutPrimIndex = CmdList.ObjId < Instance.NumPrimitive ? CmdList.ObjId : CmdList.ObjId + Instance.NetPrimitives;
							if(!OutPrimIndexToOffset.IsValidIndex(OutPrimIndex)) continue;
							int64 OutPrimOffset = OutPrimIndexToOffset[OutPrimIndex];
							if(OutPrimOffset == VexKit_INDEX_NONE_64 || OutPrimOffset < 0 || !Attribute->IsValidIndex(OutPrimOffset)) { continue; }
							Attribute->Apply(CmdList.Mode, OutPrimOffset, CmdList.Data.GetMutableMemory());
							if(bIsPrimType)
							{
								const EVexKit_PrimitiveType& SrcPrimType = (*Attribute)[OutPrimOffset];
								const EVexKit_PrimitiveType& DstPrimType = *reinterpret_cast<const EVexKit_PrimitiveType*>(CmdList.Data.GetMutableMemory());
								if(SrcPrimType != DstPrimType)
								{
									const FVexKit_PrimitiveHandle& NewPrimHandle = FVexKit_PrimitiveHandle::GetConstHandle(DstPrimType);
									OutGeo0.PrimBody.Apply(CmdList.Mode, OutPrimOffset, reinterpret_cast<uint8*>(const_cast<FVexKit_PrimitiveHandle*>(&NewPrimHandle)));
								}
							}
						}
						break;
					}
				case EVexKit_AttribOwner::VERTEX:
				case EVexKit_AttribOwner::VERTEX_GROUP:					
					{
						for (FVexKit_DataCommandAttribEdit& CmdList : GeoAttribEdit.CmdList)
						{
							if(CmdList.Data.GetScriptStruct() != GeoAttribEdit.DefaultValue.GetScriptStruct()) { continue; }
							const int64 OutVertexIndex = CmdList.SecId;
							const int64 OutPrimIndex = CmdList.ObjId;
							int64 OutVertexOffset;
							if(!PickVertexOffset(OutGeo0, OutVertexIndex, OutPrimIndex, Instance, OutVertexOffset)) { continue; };
							if(OutVertexOffset == VexKit_INDEX_NONE_64 || OutVertexOffset < 0 || !Attribute->IsValidIndex(OutVertexOffset)) { continue; }
							Attribute->Apply(CmdList.Mode, OutVertexOffset, CmdList.Data.GetMutableMemory());
						}
						break;
					}
				case EVexKit_AttribOwner::GLOBAL:
					{
						for (FVexKit_DataCommandAttribEdit& CmdList : GeoAttribEdit.CmdList)
						{
							if(CmdList.Data.GetScriptStruct() != GeoAttribEdit.DefaultValue.GetScriptStruct()) { continue; }
							constexpr int64 OutDetailOffset = 0;
							if(Attribute->PageArray.Num() == 0)
							{
								Attribute->AddConstPage(1); // add 1 page for detail if needed.
							}
							if(!Attribute->IsValidIndex(OutDetailOffset)) { continue; }
							Attribute->Apply(CmdList.Mode, OutDetailOffset, CmdList.Data.GetMutableMemory());
						}
						break;
					}
				default:
					{
						break;
					};
				}
			}
		}, ParallelForFlags);
	}

	// edge group edit.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		FVexKit_AttributeDict& EdgeGroupDict = OutGeo0.Attributes.Get(EVexKit_AttribOwner::EDGE_GROUP);
		for (FVexKit_VexContextInstance& Instance : Instances)
		{
			for(int64 I = 0, N = Instance.GeoCommandQueue.EdgeGroupEdit.Num(); I < N; ++I)
			{
				FVexKit_GeoEditGroupEdit& GeoEditGroupEdit = Instance.GeoCommandQueue.EdgeGroupEdit[I];
				const FName& Name = GeoEditGroupEdit.GroupName;
				if(UNLIKELY(!EdgeGroupDict.Data.Contains(Name)))
				{
					OutGeo0.CreateEdgeGroup(Name);
				}
			}
		}
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.EdgeGroupEdit.Num(); I < N; ++I)
			{
				FVexKit_GeoEditGroupEdit& GeoEditGroupEdit = Instance.GeoCommandQueue.EdgeGroupEdit[I];
				const FName& Name = GeoEditGroupEdit.GroupName;
				FVexKit_Attribute& EdgeGroup = *EdgeGroupDict.Data.Find(Name);
				for (FVexKit_GeoCommandEdgeGroupEdit& CmdList : GeoEditGroupEdit.CmdList)
				{
					const int64 OutPointIndex0 = CmdList.PtNum0 < Instance.NumPoint ? CmdList.PtNum0 : CmdList.PtNum0 + Instance.NetPoints;
					const int64 OutPointIndex1 = CmdList.PtNum1 < Instance.NumPoint ? CmdList.PtNum1 : CmdList.PtNum1 + Instance.NetPoints;

					if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex0)) continue;
					if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex1)) continue;
					
					int64 OutPointOffset0 = OutPointIndexToOffset[OutPointIndex0];
					int64 OutPointOffset1 = OutPointIndexToOffset[OutPointIndex1];

					OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset0, [&]()
					{
						EdgeGroup.CopyOnWrite(OutPointOffset0);
						FVexKit_IntArray& OutPointEdgeGroup0 = EdgeGroup[OutPointOffset0].GetMutableRef<FVexKit_IntArray>();
						if(CmdList.Data)
						{
							OutPointEdgeGroup0.Value.AddUnique(OutPointOffset1);
						}
						else
						{
							OutPointEdgeGroup0.Value.Remove(OutPointOffset1);
						}
					});
					
					OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset1, [&]()
					{
						EdgeGroup.CopyOnWrite(OutPointOffset1);
						FVexKit_IntArray& OutPointEdgeGroup1 = EdgeGroup[OutPointOffset1].GetMutableRef<FVexKit_IntArray>();
						if(CmdList.Data)
						{
							OutPointEdgeGroup1.Value.AddUnique(OutPointOffset0);
						}
						else
						{
							OutPointEdgeGroup1.Value.Remove(OutPointOffset0);
						}
					});
				}
			}
		}, ParallelForFlags);
	}

	FVexKit_SpinLock RemovedPointIndexSpinLock;
	FVexKit_SpinLock RemovedPrimIndexSpinLock;
	FVexKit_SpinLock RemovedVertexIndexSpinLock;
	TSet<int64> RemovedPointIndexSet;
	TSet<int64> RemovedPrimIndexSet;
	TSet<int64> RemovedVertexIndexSet;

	// point remove with prim.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.PointRemove.Num(); I < N; ++I)
			{
				FVexKit_GeoCommandObjectRemove& GeoCommandObjectRemove = Instance.GeoCommandQueue.PointRemove[I];

				int64 OutPointIndex = GeoCommandObjectRemove.ObjId < Instance.NumPoint ? GeoCommandObjectRemove.ObjId : GeoCommandObjectRemove.ObjId + Instance.NetPoints;
				if(!OutPointIndexToOffset.IsValidIndex(OutPointIndex)) continue;			
				int64 OutPointOffset =  OutPointIndexToOffset[OutPointIndex];
				TArray<int64> OutVertexOffsets;
				OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset, [&]()
				{
					if(OutPointIndexToOffset[OutPointIndex] == VexKit_INDEX_NONE_64){ return; } // check again.
					{
						UE::TScopeLock ScopeLock(RemovedPointIndexSpinLock);
						RemovedPointIndexSet.Add(OutPointIndex);
					}
					// dead lock
					// OutPointOffsetToIndex[OutPointOffset] = VexKit_INDEX_NONE_64;
					OutPointIndexToOffset[OutPointIndex] = VexKit_INDEX_NONE_64;

					// vertex to remove.
					{
						int64 PointHeadToVertexOffset = OutGeo0.Topology.PointToVertex[OutPointOffset];
						if(PointHeadToVertexOffset != VexKit_INDEX_NONE_64)
						{
							int64 PointCurrentVertexOffset = PointHeadToVertexOffset;
							do
							{
								OutVertexOffsets.Push(PointCurrentVertexOffset);
								PointCurrentVertexOffset = OutGeo0.Topology.VertexToVertexNext[PointCurrentVertexOffset];	
							}
							while(PointCurrentVertexOffset != PointHeadToVertexOffset);
						}
					}
					// remove vertex from point.
					{
						for (int64& OutVertexOffset : OutVertexOffsets)
						{
							OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
							OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = VexKit_INDEX_NONE_64;

							const int64& OutVertexIndex = OutVertexOffsetToIndex[OutVertexOffset];
							OutGeo0.WriteLock(EVexKit_AttribOwner::VERTEX, OutVertexOffset, [&]()
							{
								if(OutVertexIndexToOffset[OutVertexIndex] == VexKit_INDEX_NONE_64){ return; } // check again.
								{
									UE::TScopeLock ScopeLock(RemovedPrimIndexSpinLock);
									RemovedVertexIndexSet.Add(OutVertexIndex);
								}
								// dead lock
								// OutVertexOffsetToIndex[OutVertexOffset] = VexKit_INDEX_NONE_64;
								OutVertexIndexToOffset[OutVertexIndex] = VexKit_INDEX_NONE_64;
							});
						}
						OutGeo0.Topology.PointToVertex[OutPointOffset] = VexKit_INDEX_NONE_64;
					}
				});
				// remove vertex from primitives.
				{
					for (int64& OutVertexOffset : OutVertexOffsets)
					{
						int64 OutPrimOffset = OutGeo0.Topology.VertexToPrimitive[OutVertexOffset];
						const int64 OutPrimIndex = OutPrimOffsetToIndex[OutPrimOffset];
						OutGeo0.WriteLock(EVexKit_AttribOwner::PRIMITIVE, OutPrimOffset, [&]()
						{
							const int64 VertexToHedgeNextOffset = OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset];
							const int64 VertexToHedgePrevOffset = OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset];

							OutGeo0.Topology.VertexToHedgeNext[VertexToHedgePrevOffset] = VertexToHedgeNextOffset;
							OutGeo0.Topology.VertexToHedgePrev[VertexToHedgeNextOffset] = VertexToHedgePrevOffset;
							const int64 PrimHeadToVertexOffset = OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset];
							if(PrimHeadToVertexOffset == OutVertexOffset)
							{
								int64 NewPrimHeadToVertexOffset = OutVertexOffset != VertexToHedgeNextOffset ? VertexToHedgeNextOffset : VexKit_INDEX_NONE_64;
								OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset] = NewPrimHeadToVertexOffset;
								if(NewPrimHeadToVertexOffset == VexKit_INDEX_NONE_64 && GeoCommandObjectRemove.bRemoveWith)
								{
									// dead lock
									// OutPrimOffsetToIndex[OutPrimOffset] =  VexKit_INDEX_NONE_64;
									OutPrimIndexToOffset[OutPrimIndex] = VexKit_INDEX_NONE_64;
									OutGeo0.PrimType[OutPrimOffset] = EVexKit_PrimitiveType::NONE;
									OutGeo0.PrimBody[OutPrimOffset] = FVexKit_PrimitiveHandle::GetConstHandle(EVexKit_PrimitiveType::NONE);
									{
										UE::TScopeLock ScopeLock(RemovedPrimIndexSpinLock);
										RemovedPrimIndexSet.Add(OutPrimIndex);
									}
								}
							}

							OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
							OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset] = VexKit_INDEX_NONE_64;
						});
					}
				}
				// remove edge group.
				OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset, [&]()
				{
					OutGeo0.RemovePointFromEdgeGroup(OutPointOffset);
				});
			}
		}, ParallelForFlags);
	}

	// prim remove with point.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.PrimRemove.Num(); I < N; ++I)
			{
				FVexKit_GeoCommandObjectRemove& GeoCommandObjectRemove = Instance.GeoCommandQueue.PrimRemove[I];

				int64 OutPrimIndex = GeoCommandObjectRemove.ObjId < Instance.NumPrimitive ? GeoCommandObjectRemove.ObjId : GeoCommandObjectRemove.ObjId + Instance.NetPrimitives;
				if(!OutPrimIndexToOffset.IsValidIndex(OutPrimIndex)) continue;
				int64 OutPrimOffset =  OutPrimIndexToOffset[OutPrimIndex];
				TArray<int64> OutVertexOffsets;
				OutGeo0.WriteLock(EVexKit_AttribOwner::PRIMITIVE, OutPrimOffset, [&]()
				{
					if(OutPrimIndexToOffset[OutPrimIndex] == VexKit_INDEX_NONE_64){ return; } // check again.
					{
						UE::TScopeLock ScopeLock(RemovedPrimIndexSpinLock);
						RemovedPrimIndexSet.Add(OutPrimIndex);
					}
					// dead lock
					// OutPrimOffsetToIndex[OutPrimOffset] = VexKit_INDEX_NONE_64; 
					OutPrimIndexToOffset[OutPrimIndex] = VexKit_INDEX_NONE_64;
					OutGeo0.PrimType[OutPrimOffset] = EVexKit_PrimitiveType::NONE;
					OutGeo0.PrimBody[OutPrimOffset] = FVexKit_PrimitiveHandle::GetConstHandle(EVexKit_PrimitiveType::NONE);

					// vertex to remove.
					{
						int64 PrimHeadToVertexOffset = OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset];
						if(PrimHeadToVertexOffset != VexKit_INDEX_NONE_64)
						{
							int64 PrimCurrentVertexOffset = PrimHeadToVertexOffset;
							do
							{
								OutVertexOffsets.Push(PrimCurrentVertexOffset);
								PrimCurrentVertexOffset = OutGeo0.Topology.VertexToHedgeNext[PrimCurrentVertexOffset];	
							}
							while(PrimCurrentVertexOffset != PrimHeadToVertexOffset);
						}
					}
					// remove vertex from prim.
					{
						for (const int64& OutVertexOffset : OutVertexOffsets)
						{
							OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
							OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset] = VexKit_INDEX_NONE_64;

							const int64& OutVertexIndex = OutVertexOffsetToIndex[OutVertexOffset];
							OutGeo0.WriteLock(EVexKit_AttribOwner::VERTEX, OutVertexOffset, [&]()
							{
								if(OutVertexIndexToOffset[OutVertexIndex] == VexKit_INDEX_NONE_64){ return; } // check again.
								{
									UE::TScopeLock ScopeLock(RemovedPrimIndexSpinLock);
									RemovedVertexIndexSet.Add(OutVertexIndex);
								}
								// dead lock
								// OutVertexOffsetToIndex[OutVertexOffset] = VexKit_INDEX_NONE_64; 
								OutVertexIndexToOffset[OutVertexIndex] = VexKit_INDEX_NONE_64;
							});
						}
						OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset] = VexKit_INDEX_NONE_64;
					}
				});
				
				// remove vertex from points.
				{
					for (const int64& OutVertexOffset : OutVertexOffsets)
					{
						int64 OutPointOffset = OutGeo0.Topology.VertexToPoint[OutVertexOffset];
						const int64 OutPointIndex = OutPointOffsetToIndex[OutPointOffset];
						OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset, [&]()
						{
							const int64 VertexToVertexNextOffset = OutGeo0.Topology.VertexToVertexNext[OutVertexOffset];
							const int64 VertexToVertexPrevOffset = OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset];

							OutGeo0.Topology.VertexToVertexNext[VertexToVertexPrevOffset] = VertexToVertexNextOffset;
							OutGeo0.Topology.VertexToVertexPrev[VertexToVertexNextOffset] = VertexToVertexPrevOffset;
						
							const int64 PointHeadToVertexOffset = OutGeo0.Topology.PointToVertex[OutPointOffset];
							if(PointHeadToVertexOffset == OutVertexOffset)
							{
								int64 NewPointHeadToVertexOffset = OutVertexOffset != VertexToVertexNextOffset ? VertexToVertexNextOffset : VexKit_INDEX_NONE_64;
								OutGeo0.Topology.PointToVertex[OutPointOffset] = NewPointHeadToVertexOffset;	
								if(NewPointHeadToVertexOffset == VexKit_INDEX_NONE_64 && GeoCommandObjectRemove.bRemoveWith)
								{
									// dead lock
									// OutPointOffsetToIndex[OutPointOffset] = VexKit_INDEX_NONE_64;
									OutPointIndexToOffset[OutPointIndex] = VexKit_INDEX_NONE_64;
									RemovedPointIndexSet.Add(OutPointIndex);

									// remove edge group.
									{
										OutGeo0.RemovePointFromEdgeGroup(OutPointOffset);
									}
								}
							}

							OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
							OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = VexKit_INDEX_NONE_64;
						});
					}
				}
			}
		}, ParallelForFlags);
	}

	// vertex remove.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);
		ParallelFor(Instances.Num(), [&](int32 InstanceIndex)
		{
			FVexKit_VexContextInstance& Instance = Instances[InstanceIndex];
			for(int64 I = 0, N = Instance.GeoCommandQueue.VertexRemove.Num(); I < N; ++I)
			{
				FVexKit_GeoCommandObjectRemove& GeoCommandObjectRemove = Instance.GeoCommandQueue.VertexRemove[I];

				int64 OutVertexIndex = GeoCommandObjectRemove.ObjId < Instance.NumVertex ? GeoCommandObjectRemove.ObjId : GeoCommandObjectRemove.ObjId + Instance.NetVertices;
				if(!OutVertexIndexToOffset.IsValidIndex(OutVertexIndex)) continue;
				int64 OutVertexOffset =  OutVertexIndexToOffset[OutVertexIndex];
				OutGeo0.WriteLock(EVexKit_AttribOwner::VERTEX, OutVertexOffset, [&]()
				{
					if(OutVertexIndexToOffset[OutVertexIndex] == VexKit_INDEX_NONE_64){ return; } // check again.
					{
						UE::TScopeLock ScopeLock(RemovedVertexIndexSpinLock);
						RemovedVertexIndexSet.Add(OutVertexIndex);
					}
					// dead lock
					// OutVertexOffsetToIndex[OutVertexOffset] = VexKit_INDEX_NONE_64;
					OutVertexIndexToOffset[OutVertexIndex] = VexKit_INDEX_NONE_64;
					
					// remove vertex from point.
					const int64 OutPointOffset = OutGeo0.Topology.VertexToPoint[OutVertexOffset];
					OutGeo0.WriteLock(EVexKit_AttribOwner::POINT, OutPointOffset, [&]()
					{
						const int64 VertexToVertexNextOffset = OutGeo0.Topology.VertexToVertexNext[OutVertexOffset];
						const int64 VertexToVertexPrevOffset = OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset];

						OutGeo0.Topology.VertexToVertexNext[VertexToVertexPrevOffset] = VertexToVertexNextOffset;
						OutGeo0.Topology.VertexToVertexPrev[VertexToVertexNextOffset] = VertexToVertexPrevOffset;

						
						const int64 PointHeadToVertexOffset = OutGeo0.Topology.PointToVertex[OutPointOffset];
						if(PointHeadToVertexOffset == OutVertexOffset)
						{
							OutGeo0.Topology.PointToVertex[OutPointOffset] = OutVertexOffset != VertexToVertexNextOffset ? VertexToVertexNextOffset : VexKit_INDEX_NONE_64;
						}

						OutGeo0.Topology.VertexToVertexNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
						OutGeo0.Topology.VertexToVertexPrev[OutVertexOffset] = VexKit_INDEX_NONE_64;
					});
					// remove vertex from prim.
					const int64 OutPrimOffset = OutGeo0.Topology.VertexToPrimitive[OutVertexOffset];
					OutGeo0.WriteLock(EVexKit_AttribOwner::PRIMITIVE, OutPointOffset, [&]()
					{
						const int64 VertexToHedgeNextOffset = OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset];
						const int64 VertexToHedgePrevOffset = OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset];

						OutGeo0.Topology.VertexToHedgeNext[VertexToHedgePrevOffset] = VertexToHedgeNextOffset;
						OutGeo0.Topology.VertexToHedgePrev[VertexToHedgeNextOffset] = VertexToHedgePrevOffset;

						
						const int64 PrimHeadToVertexOffset = OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset];
						if(PrimHeadToVertexOffset == OutVertexOffset)
						{
							OutGeo0.Topology.PrimitiveToVertex[OutPrimOffset] = OutVertexOffset != VertexToHedgeNextOffset ? VertexToHedgeNextOffset : VexKit_INDEX_NONE_64;
						}

						OutGeo0.Topology.VertexToHedgeNext[OutVertexOffset] = VexKit_INDEX_NONE_64;
						OutGeo0.Topology.VertexToHedgePrev[OutVertexOffset] = VexKit_INDEX_NONE_64;
					});
				});
			}
		}, ParallelForFlags);
	}

	// defragment remove.
	{
		auto& [OutPointIndexToOffset, OutPointOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo0.Indices.Get(EVexKit_AttribOwner::VERTEX);

		// NOTE: can't access Num() before defragment.
		
		ParallelFor(3, [&](int32 TaskI)
		{
			switch (TaskI)
			{
			case 0:
				{
					TArray<int64> RemovedPointIndexArray = RemovedPointIndexSet.Array();
					Algo::Sort(RemovedPointIndexArray, TDereferenceWrapper<int64, TGreater<>>(TGreater<>()));
					OutPointIndexToOffset.ReleasePageIfNeeded();
					for (const int64& RemovedPointIndex : RemovedPointIndexArray)
					{
						const int64 LastPointIndex = OutPointIndexToOffset.Num()-1;
						// NOTE: we should swap in one way.
						if(LastPointIndex > RemovedPointIndex)
						{
							const int64 LastPointOffset = OutPointIndexToOffset[LastPointIndex];
							check(LastPointOffset > VexKit_INDEX_NONE_64);
							OutPointIndexToOffset[LastPointIndex] = VexKit_INDEX_NONE_64;

							OutPointIndexToOffset[RemovedPointIndex] = LastPointOffset;
							OutPointOffsetToIndex[LastPointOffset] = RemovedPointIndex;

							OutPointIndexToOffset.ReleasePageIfNeeded();
						}
					}
					break;
				}
			case 1:
				{
					TArray<int64> RemovedPrimIndexArray = RemovedPrimIndexSet.Array();
					Algo::Sort(RemovedPrimIndexArray, TDereferenceWrapper<int64, TGreater<>>(TGreater<>()));
					OutPrimIndexToOffset.ReleasePageIfNeeded();
					for (const int64& RemovedPrimIndex : RemovedPrimIndexArray)
					{
						const int64 LastPrimIndex = OutPrimIndexToOffset.Num()-1;
						// NOTE: we should swap in one way.
						if(LastPrimIndex > RemovedPrimIndex)
						{
							const int64 LastPrimOffset = OutPrimIndexToOffset[LastPrimIndex];
							check(LastPrimOffset > VexKit_INDEX_NONE_64);
							OutPrimIndexToOffset[LastPrimIndex] = VexKit_INDEX_NONE_64;

							OutPrimIndexToOffset[RemovedPrimIndex] = LastPrimOffset;
							OutPrimOffsetToIndex[LastPrimOffset] = RemovedPrimIndex;

							OutPrimIndexToOffset.ReleasePageIfNeeded();
						}
					}
					break;
				}
			case 2:
				{
					TArray<int64> RemovedVertexIndexArray = RemovedVertexIndexSet.Array();
					Algo::Sort(RemovedVertexIndexArray, TDereferenceWrapper<int64, TGreater<>>(TGreater<>()));
					OutVertexIndexToOffset.ReleasePageIfNeeded();
					for (int64& RemovedVertexIndex : RemovedVertexIndexArray)
					{
						int64 LastVertexIndex = OutVertexIndexToOffset.Num()-1;
						// NOTE: we should swap in one way.
						if(LastVertexIndex > RemovedVertexIndex)
						{
							int64 LastVertexOffset = OutVertexIndexToOffset[LastVertexIndex];
							check(LastVertexOffset > VexKit_INDEX_NONE_64);
							OutVertexIndexToOffset[LastVertexIndex] = VexKit_INDEX_NONE_64;

							OutVertexIndexToOffset[RemovedVertexIndex] = LastVertexOffset;
							OutVertexOffsetToIndex[LastVertexOffset] = RemovedVertexIndex;

							OutVertexIndexToOffset.ReleasePageIfNeeded();
						}
					}
					break;
				}
			default: break;
			}
		}, ParallelForFlags);
	}

	// attrib remove.
	{
		for (FVexKit_VexContextInstance& Instance : Instances)
		{
			for(int64 I = 0; I < GVexKit_AttribWithGroupNum; I++)
			{
				FVexKit_GeoAttribRemove& GeoAttribRemove =  Instance.GeoCommandQueue.AttribRemoval[I];
				for (FName& Name : GeoAttribRemove.Names)
				{
					OutGeo0.Attributes.Data[I].Data.Remove(Name);
				}
			}
		}
	}

	// reset
	if(bReset)
	{
		Reset();
	}
}

FInt64Vector FVexKit_VexContext::ParallelPrefixSum(int64 InMin, int64 InMax)
{
	if(InMax - InMin == 1)
	{
		const auto& Instance = Instances[InMin];
		return {
			Instance.GeoCommandQueue.PointAdd.Num(),
			Instance.GeoCommandQueue.PrimAdd.Num(),
			Instance.GeoCommandQueue.VertexAdd.Num(),
		};
	}

	const int64 InMid = (InMax + InMin) / 2;
	TAwaitableTask<FInt64Vector> LowerSumTask, HigherSumTask;
	LowerSumTask.InitAndLaunch(TEXT("FVexKit_VexContext::PrefixSum"), [=,this]() { return ParallelPrefixSum(InMin, InMid); });
	HigherSumTask.InitAndLaunch(TEXT("FVexKit_VexContext::PrefixSum"), [=,this]() { return ParallelPrefixSum(InMid, InMax); });

	const FInt64Vector LowerSum = LowerSumTask.Await();
	const FInt64Vector HigherSum = HigherSumTask.Await();
	ParallelFor(InMax - InMid, [&](int32 Index)
	{
		auto& Instance = Instances[Index + InMid];
		Instance.NetPoints += LowerSum[0];
		Instance.NetPrimitives += LowerSum[1];
		Instance.NetVertices += LowerSum[2];
	}, ParallelForFlags);
	return LowerSum + HigherSum;
}

void FVexKit_VexContext::Reset()
{
	LocalVarTypes.Reset();
	ChannelVariables.Variables.Reset();
	GroupPatternDatas.Reset();
	bInvertGroupPattern = false;
	bForceSingleThread = false;
}

void FVexKit_VexContext::Wrangle(EVexKit_AttribOwner InAttribOwner, TFunctionRef<void(FVexKit_VexContextInstance& InVexContext)> InBody)
{
	LocalVarAttribOwner = InAttribOwner;
	TArray<FVexKit_Attribute*> LocalVarAttribs;
	TArray<UScriptStruct*> LocalVarStructs;
	TArray<FName> LocalVarNames;

	TArray<TArray<FVexKit_Attribute*>> GroupPatternAttribsSet;
	
	Instances.Reset();
	int64 NumElems[4] = {0, 0, 0, 1}; 
	FVexKit_ATITopology* IndexToOffsetLists[4] = {nullptr, nullptr, nullptr, nullptr}; // vertex, point, prim, global
	FVexKit_Geo* GeoPtr = nullptr;
	FVexKit_ATITopology* IndexToOffset = nullptr;
	if(!GeoInput.Inputs.IsEmpty())
	{
		GeoPtr = &GeoInput.Inputs[0];
		auto& [VertexIndexToOffset, VertexOffsetToIndex] = GeoPtr->Indices.Get(EVexKit_AttribOwner::VERTEX);
		auto& [PointIndexToOffset, PointOffsetToIndex] = GeoPtr->Indices.Get(EVexKit_AttribOwner::POINT);
		auto& [PrimIndexToOffset, PrimOffsetToIndex] = GeoPtr->Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
		auto& [DetailIndexToOffset, DetailOffsetToIndex] = GeoPtr->Indices.Get(EVexKit_AttribOwner::GLOBAL);

		IndexToOffsetLists[0] = &VertexIndexToOffset; NumElems[0] = IndexToOffsetLists[0]->Num(); 
		IndexToOffsetLists[1] = &PointIndexToOffset; NumElems[1] = IndexToOffsetLists[1]->Num(); 
		IndexToOffsetLists[2] = &PrimIndexToOffset; NumElems[2] = IndexToOffsetLists[2]->Num(); 
		IndexToOffsetLists[3] = &DetailIndexToOffset; NumElems[3] = 1;

		for (auto& LocalVarType : LocalVarTypes)
		{
			FString NameStr = LocalVarType.Identifier; NameStr.RemoveFromStart(TEXT("@"));
			const FName Name = FName(NameStr);
			FVexKit_Attribute* OutAttrib = GeoPtr->GetAttrib(InAttribOwner, Name);
			const bool bAttribValid = OutAttrib && OutAttrib->TypeTermBase == static_cast<FVexKit_TypeTermBase&>(LocalVarType); 
			LocalVarAttribs.Add(bAttribValid ?  OutAttrib : nullptr);
			LocalVarStructs.Add(VexKit_Static::GetTypeTermBaseToScriptStructMap()[LocalVarType].ScriptStruct);
			LocalVarNames.Add(Name);
		}

		if(GroupPatternDatas.Num())
		{
			EVexKit_AttribOwner GroupOwner = FVexKit_Geo::GetGroupOwnerFromAttribOwner(InAttribOwner);
			TMap<FName, FVexKit_Attribute>& GroupAttribMap = GeoPtr->Attributes.Get(GroupOwner).Data;
			TMap<FName, FVexKit_Attribute>& TopoAttribMap = GeoPtr->Attributes.Get(InAttribOwner).Data;
			for (FVexKit_GroupPatternData& GroupPatternData : GroupPatternDatas)
			{
				switch (GroupPatternData.Type)
				{
				case EVexKit_GroupPatternType::GenericPattern:
					{
						if(GroupPatternData.LHS_Name == TEXT("*")) // all elem.
						{
							//
							GroupPatternAttribsSet.Push({});
						}
						else if(GroupPatternData.LHS_Name == TEXT("?*")) // all named group.
						{
							TArray<FVexKit_Attribute*> GroupAttribs;
							for (auto& KV : GroupAttribMap)
							{
								GroupAttribs.Add(&KV.Value);
							}
							GroupPatternAttribsSet.Push(GroupAttribs);
						}
					}
					break;
				case EVexKit_GroupPatternType::GroupNamePattern:
					{
						TArray<FVexKit_Attribute*> GroupAttribs;
						auto* GroupAttrib = GroupAttribMap.Find(FName(GroupPatternData.LHS_Name));
						GroupAttribs.Add(GroupAttrib);
						for (FString& RHS_String : GroupPatternData.RHS_Strings)
						{
							auto* ExcludeGroupAttrib = GroupAttribMap.Find(FName(RHS_String));
							GroupAttribs.Add(ExcludeGroupAttrib);
						}
						GroupPatternAttribsSet.Push(GroupAttribs);
					}
					break;
				case EVexKit_GroupPatternType::AttribPattern:
					{
						auto* TopoAttrib = TopoAttribMap.Find(FName(GroupPatternData.LHS_Name.Mid(1))); // remove @
						GroupPatternAttribsSet.Push({TopoAttrib});
					}
					break;
				case EVexKit_GroupPatternType::NumericPattern:
					{
						// @elemnum defer in vex thread.
						GroupPatternAttribsSet.Push({});
					}
					break;
				}
			}
		}
	}
	
	const int32 NumElem = NumElems[static_cast<uint8>(InAttribOwner)];
	IndexToOffset = IndexToOffsetLists[static_cast<uint8>(InAttribOwner)];
	Instances.SetNum(NumElem);
	
	ParallelFor(NumElem, [&,this](const int32 InIndex) mutable
	{
		int64 Offset = 0;
		if(IndexToOffset && IndexToOffset->Num()) { Offset = (*IndexToOffset)[InIndex]; }
		FVexKit_VexContextInstance Instance(this, InIndex, NumElems[0], NumElems[1], NumElems[2]);
		
		TArray<FVexKit_LocalVar>& LocalVars = Instance.GeoCommandQueue.LocalVars;
		LocalVars.SetNum(LocalVarTypes.Num());
		
		for(int32 I = 0, N = LocalVarTypes.Num(); I < N; I++)
		{
			auto& LocalVarType = LocalVarTypes[I];
			const FName Name = LocalVarNames[I];
			uint8* Memory = nullptr;
			int64 BuiltinAttribValue = GeoPtr->GetBuiltinAttribValue(Name, InAttribOwner, InIndex);
			if(BuiltinAttribValue != VexKit_INDEX_NONE_64)
			{
				Memory = reinterpret_cast<uint8*>(&BuiltinAttribValue);
			}
			else
			{
				const auto& LocalVarAttrib = LocalVarAttribs[I];
				if(LocalVarAttrib)
				{
					Memory = (*LocalVarAttrib)[Offset].GetMemory();
				}
			}
			FVexKit_LocalVar& LocalVar = LocalVars[I];
			const UScriptStruct* Struct = LocalVarStructs[I];
			LocalVar.Value.InitializeAs(Struct, Memory);
		}
		
		Instances[InIndex] = MoveTemp(Instance);
		
		// group bypass
		bool bGroupSelected = GroupPatternDatas.IsEmpty(); // true if empty.
		if(GroupPatternDatas.Num())
		{
			for (int32 I = 0; I < GroupPatternDatas.Num(); I++)
			{
				FVexKit_GroupPatternData& GroupPatternData = GroupPatternDatas[I];
				if(!GroupPatternAttribsSet.IsValidIndex(I)) continue;
				TArray<FVexKit_Attribute*>& GroupPatternAttribs = GroupPatternAttribsSet[I];
				bool bLocalGroupSelected = false;
				bool bUnion = GroupPatternData.PrefixFlag == EVexKit_GroupPatternPrefixFlag::Union; 
				bool bExclude = GroupPatternData.PrefixFlag == EVexKit_GroupPatternPrefixFlag::Exclude; // ^
				bool bNot = GroupPatternData.PrefixFlag == EVexKit_GroupPatternPrefixFlag::Not; // !
				switch (GroupPatternData.Type)
				{
				case EVexKit_GroupPatternType::GenericPattern:
					{
						if(GroupPatternData.LHS_Name == TEXT("*")) // all elem.
						{
							bLocalGroupSelected = true;
						}
						else if(GroupPatternData.LHS_Name == TEXT("?*")) // all named group.
						{
							for (auto& GroupAttrib : GroupPatternAttribs)
							{
								bLocalGroupSelected |= static_cast<bool>((*GroupAttrib)[Offset].Get<int64>());
								if(bLocalGroupSelected) break;
							}
						}
					}
					break;
				case EVexKit_GroupPatternType::GroupNamePattern:
					{
						auto* GroupAttrib = !GroupPatternAttribs.IsEmpty() ? GroupPatternAttribs[0] : nullptr;
						if(GroupAttrib)
						{
							bLocalGroupSelected |= static_cast<bool>((*GroupAttrib)[Offset].Get<int64>());
						}
						for(int32 K = 1; K < GroupPatternAttribs.Num(); K++)
						{
							auto* ExcludeGroupAttrib = GroupPatternAttribs[K];
							if(ExcludeGroupAttrib)
							{
								bool bExcludeGroupSelected = static_cast<bool>((*GroupAttrib)[Offset].Get<int64>());
								if(bExcludeGroupSelected)
								{
									bLocalGroupSelected = false;
									break;
								}
							}
						}
					}
					break;
				case EVexKit_GroupPatternType::AttribPattern:
					{
						auto* TopoAttrib = !GroupPatternAttribs.IsEmpty() ? GroupPatternAttribs[0] : nullptr;
						if(TopoAttrib)
						{
							uint8* Memory = (*TopoAttrib)[Offset].GetMemory();
							if(GroupPatternData.RHS_Strings.Num() && (TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::String0))
							{
								// FString
								FString& LHS_Value = *reinterpret_cast<FString*>(Memory);
								for (FString& RHS_String : GroupPatternData.RHS_Strings)
								{
									switch (GroupPatternData.Op)
									{
									case EVexKit_TokenType::BANG_EQUAL:
										bLocalGroupSelected |= LHS_Value != RHS_String;
										break;
									case EVexKit_TokenType::EQUAL:
									case EVexKit_TokenType::EQUAL_EQUAL:
										bLocalGroupSelected |= LHS_Value == RHS_String;
										break;
									default:break;
									}
									if(bLocalGroupSelected) break;
								}
							}
							else if(GroupPatternData.RHS_NumericPatterns.Num())
							{
								double LHS_Value = 0;
								if(TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Int0)
								{
									LHS_Value = *(reinterpret_cast<int64*>(Memory));
								}
								else if(TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Float0)
								{
									LHS_Value = *(reinterpret_cast<double*>(Memory));
								}
								else if(TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec20)
								{
									LHS_Value = *(reinterpret_cast<double*>(Memory) + FMath::Min(1, GroupPatternData.ComponentIdx));
								}
								else if(TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
								{
									LHS_Value = *(reinterpret_cast<double*>(Memory) + FMath::Min(2, GroupPatternData.ComponentIdx));
								}
								else if(TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
								{
									LHS_Value = *(reinterpret_cast<double*>(Memory) + GroupPatternData.ComponentIdx);
								}
								else if(
									TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Mat20
									||TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Mat30
									||TopoAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Mat40
									)
								{
									LHS_Value = *(reinterpret_cast<double*>(Memory) + GroupPatternData.ComponentIdx);
								}
								else
								{
									continue;
								}
								for (FVector4& RHS_NumericPattern : GroupPatternData.RHS_NumericPatterns)
								{
									// n, m, step, keep
									double N = RHS_NumericPattern.X;
									double M = RHS_NumericPattern.Y;
									double Step = RHS_NumericPattern.Z;
									double Keep = RHS_NumericPattern.W;
									for(double RHS_Float = N;RHS_Float <= M; RHS_Float += Step)
									{
										for(double J = 0.f; J < Keep; J+=1.f)
										{
											RHS_Float += J;
											switch (GroupPatternData.Op)
											{
											case EVexKit_TokenType::BANG_EQUAL:
												bLocalGroupSelected |= LHS_Value != RHS_Float;
												break;
											case EVexKit_TokenType::EQUAL:
											case EVexKit_TokenType::EQUAL_EQUAL:
												bLocalGroupSelected |= LHS_Value == RHS_Float;
												break;
											case EVexKit_TokenType::GREATER:
												bLocalGroupSelected |= LHS_Value > RHS_Float;
												break;
											case EVexKit_TokenType::GREATER_EQUAL:
												bLocalGroupSelected |= LHS_Value >= RHS_Float;
												break;
											case EVexKit_TokenType::LESS:
												bLocalGroupSelected |= LHS_Value < RHS_Float;
												break;
											case EVexKit_TokenType::LESS_EQUAL:
												bLocalGroupSelected |= LHS_Value <= RHS_Float;
												break;
											default:break;
											}
											if(bLocalGroupSelected) break;
										}
									}
								}
							}
						}
					}
					break;
				case EVexKit_GroupPatternType::NumericPattern:
					{
						int64 LHS_Value = GeoPtr->GetElemNum(InAttribOwner, InIndex);
						for (FVector4& RHS_NumericPattern : GroupPatternData.RHS_NumericPatterns)
						{
							// n, m, step, keep
							int64 N = RHS_NumericPattern.X;
							int64 M = RHS_NumericPattern.Y;
							int64 Step = RHS_NumericPattern.Z;
							int64 Keep = RHS_NumericPattern.W;
							for(int64 RHS_Int = N;RHS_Int <= M; RHS_Int += Step)
							{
								for(int64 J = 0; J < Keep; J+=1)
								{
									RHS_Int += J;
									switch (GroupPatternData.Op)
									{
									case EVexKit_TokenType::EQUAL:
									case EVexKit_TokenType::EQUAL_EQUAL:
										bLocalGroupSelected |= LHS_Value == RHS_Int;
										break;
										default:break;
									}
									if(bLocalGroupSelected) break;
								}
							}
						}
					}
					break;
				}

				if(bUnion) { bGroupSelected |= bLocalGroupSelected; }
				else if(bExclude && bGroupSelected && bLocalGroupSelected) { bGroupSelected = false; }
				else if(bNot && bLocalGroupSelected) { bGroupSelected = false; break; };
			}
		}
		if(bInvertGroupPattern) { bGroupSelected = !bGroupSelected; }
		if(!bGroupSelected) return;

		
		InBody(Instances[InIndex]);
	}, bForceSingleThread ? EParallelForFlags::ForceSingleThread : ParallelForFlags);
}

bool FVexKit_VexContext::PickVertexOffset(FVexKit_Geo& OutGeo, int64 OutVertexIndex, int64 OutPrimIndex, const FVexKit_VexContextInstance& InInstance, int64& OutVertexOffset)
{
	auto& [OutPrimIndexToOffset, OutPrimOffsetToIndex] = OutGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
	auto& [OutVertexIndexToOffset, OutVertexOffsetToIndex] = OutGeo.Indices.Get(EVexKit_AttribOwner::VERTEX);

	if(OutVertexIndex == VexKit_INDEX_NONE_64 && OutPrimIndex == VexKit_INDEX_NONE_64) { return false; }
	bool bLinearVertexIndex = false;
	if(OutVertexIndex == VexKit_INDEX_NONE_64 && OutPrimIndex != VexKit_INDEX_NONE_64) { OutVertexIndex = OutPrimIndex; bLinearVertexIndex = true; }
	else if(OutVertexIndex != VexKit_INDEX_NONE_64 && OutPrimIndex == VexKit_INDEX_NONE_64) { bLinearVertexIndex = true; };
		
	{
		if(bLinearVertexIndex)
		{
			OutVertexIndex = OutVertexIndex < InInstance.NumVertex ? OutVertexIndex : OutVertexIndex + InInstance.NetVertices;
			if(!OutVertexIndexToOffset.IsValidIndex(OutVertexIndex)) { return false; };
			OutVertexOffset = OutVertexIndexToOffset[OutVertexIndex];
		}
		else
		{
			if(!OutPrimIndexToOffset.IsValidIndex(OutPrimIndex)) { return false; };
			const int64 OutPrimOffset = OutPrimIndexToOffset[OutPrimIndex];
			OutVertexOffset = OutGeo.Topology.PrimitiveToVertex[OutPrimOffset]; 

			int64 LocalVertxIndex = OutVertexIndex;
			while(LocalVertxIndex--)
			{
				OutVertexOffset = OutGeo.Topology.VertexToHedgeNext[OutVertexOffset];
			}
		}
	}
	return true;
}

void FVexKit_ChannelVariables::Update(const FVexKit_ChannelVariables& I) { for (const FVexKit_Variable& O : I.Variables) { for (FVexKit_Variable& N : Variables) { if(N.TypeTerm == O.TypeTerm) { N.InstancedStruct = O.InstancedStruct; } } } };

UE_ENABLE_OPTIMIZATION
