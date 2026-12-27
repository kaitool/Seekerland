#include "SLFootstepComponent.h"

#include "CollisionQueryParams.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundConcurrency.h"
#include "Sound/SoundWave.h"

namespace
{
constexpr float InnerCm = 135.f;
constexpr float FadeCm = 2065.f;

// Uniform selection without allocating a temporary array or repeating a take.
USoundWave* SelectTake(const USLFootstepBank& Bank, int32 SurfaceIndex, USoundWave* Last)
{
    USoundWave* Choice = nullptr;
    USoundWave* Repeat = nullptr;
    int32 Count = 0;
    for (const FSLFootstepTake& Take : Bank.Takes)
    {
        USoundWave* Wave = Take.Clip.Get();
        if (Take.SurfaceIndex != SurfaceIndex || !IsValid(Wave) || Wave->IsLooping())
        {
            continue;
        }
        if (Wave == Last)
        {
            Repeat = Wave;
        }
        else if (FMath::RandHelper(++Count) == 0)
        {
            Choice = Wave;
        }
    }
    return Choice ? Choice : Repeat;
}
}

USLFootstepComponent::USLFootstepComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USLFootstepComponent::Footfall(USkeletalMeshComponent* Mesh, FName Socket,
                                    USLFootstepBank* Bank, float Gain)
{
    UWorld* World = GetWorld();
    if (!World || !World->IsGameWorld() || World->GetNetMode() == NM_DedicatedServer ||
        !IsValid(Mesh) || Mesh->GetOwner() != GetOwner() || !IsValid(Bank) ||
        Bank->Takes.IsEmpty() || !FMath::IsFinite(Gain) || Gain <= 0.f)
    {
        return;
    }

    const double Now = World->GetTimeSeconds();
    // Blend spaces can report the same heel strike from multiple clips.
    if ((Now >= LastContact && Now - LastContact < 0.075) ||
        !UGameplayStatics::AreAnyListenersWithinRange(this, Mesh->GetComponentLocation(),
                                                     InnerCm + FadeCm + 200.f) ||
        !Mesh->DoesSocketExist(Socket))
    {
        return;
    }
    const FVector Foot = Mesh->GetSocketLocation(Socket);
    FCollisionQueryParams Query(SCENE_QUERY_STAT(SLFootstep), false, GetOwner());
    Query.bReturnPhysicalMaterial = true;
    FHitResult Hit;
    if (!World->LineTraceSingleByChannel(Hit, Foot + FVector(0, 0, 12),
                                         Foot - FVector(0, 0, 32), ECC_Visibility, Query)
        || Hit.ImpactNormal.Z < 0.4)
    {
        return;
    }

    const int32 Surface = static_cast<int32>(UGameplayStatics::GetSurfaceType(Hit));
    USoundWave* Clip = SelectTake(*Bank, Surface, Previous.Get());
    if (!Clip && Surface != 0)
    {
        Clip = SelectTake(*Bank, 0, Previous.Get());
    }
    if (!Clip)
    {
        return;
    }

    if (!Profile)
    {
        Profile = NewObject<USoundAttenuation>(this);
        FSoundAttenuationSettings& A = Profile->Attenuation;
        A.bSpatialize = true;
        A.bAttenuate = true;
        A.AttenuationShape = EAttenuationShape::Sphere;
        A.AttenuationShapeExtents = FVector(InnerCm, 0, 0);
        A.DistanceAlgorithm = EAttenuationDistanceModel::Linear;
        A.FalloffDistance = FadeCm;
        A.bEnableOcclusion = true;
        A.bUseComplexCollisionForOcclusion = false;
        A.OcclusionTraceChannel = ECC_Visibility;
        A.OcclusionVolumeAttenuation = 0.36f;
        A.OcclusionLowPassFilterFrequency = 1650.f;
        A.OcclusionInterpolationTime = 0.075f;
    }

    Previous = Clip;
    LastContact = Now;
    const FVector Source = Hit.ImpactPoint + Hit.ImpactNormal * 8.;
    UGameplayStatics::PlaySoundAtLocation(this, Clip, Source, FRotator::ZeroRotator,
        FMath::Min(Gain, 1.f), 1.f, 0.f, Profile.Get(), Bank->Concurrency.Get(), GetOwner(), nullptr);
}

void USLFootstepNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                              const FAnimNotifyEventReference& EventReference)
{
    Super::Notify(MeshComp, Animation, EventReference);
    if (IsValid(MeshComp) && IsValid(MeshComp->GetOwner()))
    {
        if (auto* Steps = MeshComp->GetOwner()->FindComponentByClass<USLFootstepComponent>())
        {
            Steps->Footfall(MeshComp, Socket, Bank.Get(), Gain);
        }
    }
}
