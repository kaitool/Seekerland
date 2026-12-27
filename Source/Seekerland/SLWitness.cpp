#include "SLWitness.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

bool USLWitness::See(const AActor* Subject, double& Metres, double& Dot) const
{
    Metres = 0;
    Dot = -1;
    const AActor* Eye = GetOwner();
    if (bRemoved || !IsValid(Eye) || !Eye->HasAuthority() || !IsValid(Subject) || Subject == Eye) return false;
    FVector Origin, Target;
    FRotator Look, Ignored;
    Eye->GetActorEyesViewPoint(Origin, Look);
    Subject->GetActorEyesViewPoint(Target, Ignored);
    const FVector Ray = Target - Origin;
    Metres = Ray.Size() / 100.;
    Dot = FMath::Clamp(FVector::DotProduct(Look.Vector(),Ray.GetSafeNormal()),-1.,1.);
    if (Metres > 48. || Dot < .18) return false;
    FCollisionQueryParams Query(NAME_None, true, Eye);
    Query.AddIgnoredActor(Subject);
    return !GetWorld()->LineTraceTestByChannel(Origin, Target, ECC_Visibility, Query);
}
