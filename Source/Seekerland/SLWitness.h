#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SLWitness.generated.h"

UENUM(BlueprintType)
enum class ESLWitnessRole : uint8 { Civilian, Police, Camera };

// Attach to an authored civilian, police character or an actual camera actor.
// Forward X and the eye viewpoint define sight. Server sets scene visibility.
UCLASS(ClassGroup=(Seekerland), meta=(BlueprintSpawnableComponent))
class SEEKERLAND_API USLWitness : public UActorComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Observation")
    ESLWitnessRole Role = ESLWitnessRole::Civilian;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Observation", meta=(ClampMin="0", ClampMax="1"))
    float Visibility = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Observation", meta=(ClampMin="0", ClampMax="1"))
    float Reliability = .8f;
    UPROPERTY(BlueprintReadOnly, Category="Observation")
    bool bRemoved = false;

    // No hidden positions are delivered to Blueprint behaviours.
    UFUNCTION(BlueprintImplementableEvent, Category="Observation")
    void OnObservedIncident(FVector LastSeenLocation);
    UFUNCTION(BlueprintImplementableEvent, Category="Observation")
    void OnVisibleSuspect(FVector VisibleLocation);
    bool See(const AActor* Subject, double& Metres, double& Dot) const;
};
