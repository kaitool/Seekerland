#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"
#include "Hash/xxhash.h"
#include <initializer_list>
#include "SLBernMesh.generated.h"

// UE 5.9 derives the body GUID from simple collision. Complex geometry must
// identify itself too, otherwise unrelated procedural cells share a Chaos cook.
UCLASS(Transient)
class SEEKERLAND_API USLBernMesh final : public UProceduralMeshComponent
{
    GENERATED_BODY()

public:
    explicit USLBernMesh(const FObjectInitializer& Init) : Super(Init) {}

    virtual void GetMeshId(FString& OutMeshId) override
    {
        FXxHash128Builder Digest;
        const int32 Count = GetNumSections();
        for (int32 Id = 0; Id < Count; ++Id)
        {
            const FProcMeshSection* Part = GetProcMeshSection(Id);
            if (!Part || !Part->bEnableCollision || Part->ProcIndexBuffer.Num() < 3) continue;
            // Include the material section and the same vertex order, UV channel
            // and topology that GetPhysicsTriMeshData passes to the physics cook.
            const int32 Header[] = {Id, Part->ProcVertexBuffer.Num(), Part->ProcIndexBuffer.Num()};
            Digest.Update(Header, sizeof(Header));
            for (const auto& Vertex : Part->ProcVertexBuffer)
            {
                Digest.Update(&Vertex.Position, sizeof(Vertex.Position));
                Digest.Update(&Vertex.UV0, sizeof(Vertex.UV0));
            }
            Digest.Update(Part->ProcIndexBuffer.GetData(),
                          uint64(Part->ProcIndexBuffer.Num()) * sizeof(uint32));
        }
        const FXxHash128 Key = Digest.Finalize();
        OutMeshId = FString::Printf(TEXT("SLBern_1_%08X%08X%08X%08X"),
            uint32(Key.HashHigh >> 32), uint32(Key.HashHigh),
            uint32(Key.HashLow >> 32), uint32(Key.HashLow));
    }

    // Only for new, triangle-only components. Populate every section with
    // collision off, then enable the walkable sections together before registration.
    void FinishBernCollision(std::initializer_list<int32> SolidSections)
    {
        check(!IsRegistered() && bUseComplexAsSimpleCollision && !bUseAsyncCooking);
        const int32 Count = GetNumSections();
        bool HasGeometry = false;
        for (const int32 Id : SolidSections)
        {
            if (Id < 0 || Id >= Count) continue;
            FProcMeshSection* Part = GetProcMeshSection(Id);
            if (!Part || Part->ProcIndexBuffer.Num() < 3 || Part->ProcVertexBuffer.Num() < 3) continue;
            Part->bEnableCollision = true;
            HasGeometry = true;
        }
        // UE's public convex reset invokes UpdateCollision once. These surfaces
        // use complex-as-simple triangles exclusively and have no convex hulls.
        if (HasGeometry) ClearCollisionConvexMeshes();
    }
};
