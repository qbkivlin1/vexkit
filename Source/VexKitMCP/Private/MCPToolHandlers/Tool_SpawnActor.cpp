// Tool: vexkit_spawn_actor
#include "MCPToolCommon.h"
#include "VexKitMeshComponent.h"
#include "Editor.h"

FVexKitMCP_SpawnActorResponse Handle_SpawnActor(const FVexKitMCP_SpawnActorParams& P)
{
    FVexKitMCP_SpawnActorResponse R;
    FVector Loc = FVexKitMCPToolHandler::ParseVector(P.Location);
    FRotator Rot = FVexKitMCPToolHandler::ParseRotator(P.Rotation);
    FVector Scl = P.Scale.IsEmpty() ? FVector::OneVector : FVexKitMCPToolHandler::ParseVector(P.Scale, FVector::OneVector);
    
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.AssetPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.AssetPath)); return R; }
    
    UWorld* World = GEditor ? GEditor->GetEditorWorldContext().World() : nullptr;
    if (!World) { R.SetError(TEXT("No valid world")); return R; }
    
    UClass* Cls = LoadClass<AActor>(nullptr, TEXT("/Script/VexKit.VexKitMeshActor"));
    if (!Cls) { R.SetError(TEXT("VexKitMeshActor not found")); return R; }
    
    FActorSpawnParameters SP; SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    FTransform T; T.SetLocation(Loc); T.SetRotation(Rot.Quaternion()); T.SetScale3D(Scl);
    AActor* A = World->SpawnActor(Cls, &T, SP);
    if (!A) { R.SetError(TEXT("Spawn failed")); return R; }
    
    if (auto* C = Cast<UVexKitMeshComponent>(A->GetComponentByClass(UVexKitMeshComponent::StaticClass()))) C->SetAsset(Asset);
    World->MarkPackageDirty();
    
    R.AssetPath = P.AssetPath; R.ActorName = A->GetName();
    R.Location = FString::Printf(TEXT("%.2f,%.2f,%.2f"), Loc.X, Loc.Y, Loc.Z); R.SetSuccess(TEXT("spawned"));
    return R;
}

void Register_SpawnActor(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_spawn_actor, "Spawn a VexKitActor in the current level", FVexKitMCP_SpawnActorParams, FVexKitMCP_SpawnActorResponse, Handle_SpawnActor);
}
