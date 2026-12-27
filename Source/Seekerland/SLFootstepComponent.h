#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "Components/ActorComponent.h"
#include "Engine/DataAsset.h"
#include "SLFootstepComponent.generated.h"

class USkeletalMeshComponent;
class USoundWave;
class USoundAttenuation;
class USoundConcurrency;

USTRUCT(BlueprintType)
struct SEEKERLAND_API FSLFootstepTake
{
    GENERATED_BODY()

    // Index in the project's physical surface table. Zero is the fallback.
    UPROPERTY(EditAnywhere, Category="Steps", meta=(ClampMin="0", ClampMax="62"))
    int32 SurfaceIndex = 0;

    UPROPERTY(EditAnywhere, Category="Steps")
    TObjectPtr<USoundWave> Clip = nullptr;
};

UCLASS(BlueprintType)
class SEEKERLAND_API USLFootstepBank : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category="Steps")
    TArray<FSLFootstepTake> Takes;

    UPROPERTY(EditAnywhere, Category="Steps")
    TObjectPtr<USoundConcurrency> Concurrency = nullptr;
};

UCLASS(ClassGroup=(Audio), meta=(BlueprintSpawnableComponent))
class SEEKERLAND_API USLFootstepComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USLFootstepComponent();

    UFUNCTION(BlueprintCallable, Category="Steps")
    void Footfall(USkeletalMeshComponent* Mesh, FName Socket, USLFootstepBank* Bank, float Gain = 1.f);

private:
    UPROPERTY(Transient)
    TObjectPtr<USoundAttenuation> Profile = nullptr;

    TWeakObjectPtr<USoundWave> Previous;
    double LastContact = -100.;
};

UCLASS(Const, meta=(DisplayName="SL Footstep"))
class SEEKERLAND_API USLFootstepNotify : public UAnimNotify
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category="Steps")
    TObjectPtr<USLFootstepBank> Bank = nullptr;

    UPROPERTY(EditAnywhere, Category="Steps")
    FName Socket = FName(TEXT("foot_l"));

    UPROPERTY(EditAnywhere, Category="Steps", meta=(ClampMin="0", ClampMax="1"))
    float Gain = 1.f;

    virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                        const FAnimNotifyEventReference& EventReference) override;
};
