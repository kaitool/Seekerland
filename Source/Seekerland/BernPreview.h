#pragma once
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Serialization/MemoryReader.h"

// Game thread, once per game world on authority and every client. SL01 is little-endian.
inline bool BuildBern(UWorld* World, UMaterialInterface* Terrain = nullptr,
                      UMaterialInterface* Roof = nullptr, UMaterialInterface* Wall = nullptr)
{
    TArray<uint8> Bytes;
    const FString Path = FPaths::ProjectContentDir() / TEXT("Geo/Bern/preview.bin");
    if (!World || !FFileHelper::LoadFileToArray(Bytes, *Path) || Bytes.Num() < 8 ||
        FMemory::Memcmp(Bytes.GetData(), "SL01", 4)) return false;
    FMemoryReader R(Bytes);
    R.Seek(4);
    int32 Count = 0;
    R << Count;
    if (Count < 1 || Count > 128) return false;
    UMaterialInterface* Materials[] = {Terrain, Roof, Wall};
    TArray<AActor*> Cells;
    auto Abort = [&Cells]()
    {
        for (AActor* A : Cells) A->Destroy();
        return false;
    };
    for (int32 Cell = 0; Cell < Count; ++Cell)
    {
        int32 X = 0, Y = 0;
        R << X << Y;
        if (R.IsError()) return Abort();
        AActor* Actor = World->SpawnActor<AActor>();
        if (!Actor) return Abort();
        Cells.Add(Actor);
        auto* Mesh = NewObject<UProceduralMeshComponent>(Actor);
        Actor->SetRootComponent(Mesh);
        Actor->AddInstanceComponent(Mesh);
        Mesh->SetRelativeLocation(FVector(X,Y,0));
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));
        Mesh->bUseComplexAsSimpleCollision = true;
        Mesh->bUseAsyncCooking = false;
        for (int32 S = 0; S < 3; ++S)
        {
            int32 N = 0, M = 0;
            R << N << M;
            if (R.IsError() || N < 0 || M < 0 || M % 3 || N > 500000 ||
                R.TotalSize()-R.Tell() < 32LL*N + 4LL*M) return Abort();
            if (!N && !M && S) continue;
            if (!N || !M) return Abort();
            TArray<FVector> P, Normals;
            TArray<FVector2D> UV;
            TArray<int32> Indices;
            TArray<FProcMeshTangent> Tangents;
            P.Reserve(N);
            Normals.Reserve(N);
            UV.Reserve(N);
            Tangents.Reserve(N);
            for (int32 I = 0; I < N; ++I)
            {
                float V[8];
                R.Serialize(V,sizeof(V));
                for (float A : V) if (!FMath::IsFinite(A)) return Abort();
                P.Emplace(V[0],V[1],V[2]);
                Normals.Emplace(V[3],V[4],V[5]);
                UV.Emplace(V[6],V[7]);

                // Invert the exporter's dominant-plane UV projection on the tangent plane.
                const FVector Normal = Normals.Last();
                const FVector Abs = Normal.GetAbs();
                const bool ProjectX = S && Abs.X >= Abs.Y && Abs.X >= Abs.Z;
                const bool ProjectY = S && !ProjectX && Abs.Y >= Abs.Z;
                const FVector UAxis = ProjectX ? FVector::RightVector : FVector::ForwardVector;
                const FVector VAxis = (ProjectX || ProjectY) ? -FVector::UpVector : FVector::RightVector;
                FVector Tangent = FVector::CrossProduct(VAxis, Normal).GetSafeNormal();
                if (Tangent.IsNearlyZero()) return Abort();
                if (FVector::DotProduct(Tangent, UAxis) < 0) Tangent = -Tangent;
                const bool Flip = FVector::DotProduct(FVector::CrossProduct(Normal, Tangent), VAxis) < 0;
                Tangents.Emplace(Tangent, Flip);
            }
            Indices.SetNumUninitialized(M);
            R.Serialize(Indices.GetData(),4LL*M);
            for (int32 Index : Indices) if (!P.IsValidIndex(Index)) return Abort();
            Mesh->CreateMeshSection(S,P,Indices,Normals,UV,{},{},{},{},Tangents,true);
            if (Materials[S]) Mesh->SetMaterial(S,Materials[S]);
        }
        Mesh->RegisterComponent();
    }
    if (R.IsError() || R.Tell() != R.TotalSize()) return Abort();
    return true;
}
