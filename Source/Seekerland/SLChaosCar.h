#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ChaosVehicleWheel.h"
#include "SLChaosCar.generated.h"

// Chaos reads the wheel class defaults when creating each axle. Each chassis
// has its own immutable pair. Weather, wear and upgrades are per simulation.

UCLASS()
class SEEKERLAND_API USLHatchFrontWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLHatchFrontWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLHatchRearWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLHatchRearWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLSUVFrontWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLSUVFrontWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLSUVRearWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLSUVRearWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLPickupFrontWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLPickupFrontWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLPickupRearWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLPickupRearWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLSportFrontWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLSportFrontWheel(const FObjectInitializer& Init);
};

UCLASS()
class SEEKERLAND_API USLSportRearWheel final : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    explicit USLSportRearWheel(const FObjectInitializer& Init);
};

struct FSLCarTune
{
    double Limit, Accel, Decel, Lock, Lateral, Damage;
};

struct FSLCarHit
{
    TWeakObjectPtr<AActor> Other;
    FVector At=FVector::ZeroVector, Normal=FVector::ZeroVector, Before=FVector::ZeroVector;
    double Delta=0.;
};

// Only the driven car (and a rolling car after a jump) needs an active solver.
// The exploration pawn retains the camera and all game input.
UCLASS(Transient, NotBlueprintable)
class SEEKERLAND_API ASLChaosCar final : public APawn
{
    GENERATED_BODY()
public:
    ASLChaosCar();
    static int32 ModelIndex(const FString& Name);
    static TSharedPtr<struct FStreamableHandle> Preload(int32 Index);
    bool Start(UStaticMeshComponent* Shell,const FSLCarTune& Tune,FVector InitialVelocity);
    void Control(const FSLCarTune& Tune,double Pedal,double Turn,double Grip,bool Brake,bool Hand,bool Slow);
    bool ReadPose(FTransform& Pose);
    void Park();
    void Kick(const FVector& Change);
    void SeedVelocity(FVector Velocity);
    bool Recover();
    virtual void NotifyHit(UPrimitiveComponent* MyComp,AActor* Other,UPrimitiveComponent* OtherComp,
        bool bSelfMoved,FVector Location,FVector Normal,FVector NormalImpulse,const FHitResult& Hit) override;
    FVector Velocity=FVector::ZeroVector;
    double Slip=0.,RPM=0.,Steering=0.,ForwardSpeed=0.,Travel=0.;
    int32 Grounded=0,Gear=0;
    bool ABS=false,HasPatch=false;
    FVector Patch=FVector::ZeroVector;
    FSLCarHit Pending;
private:
    UPROPERTY(Transient)
    TObjectPtr<class USkeletalMeshComponent> Body;
    UPROPERTY(Transient)
    TObjectPtr<class UPoseableMeshComponent> Visual;
    UPROPERTY(Transient)
    TObjectPtr<class UChaosWheeledVehicleMovementComponent> Drive;
    TWeakObjectPtr<UStaticMeshComponent> Parked;
    FTransform Hubs[4];
    FVector LastWheelPose[4]{};
    bool DrawnWheels=false,HandActive=false;
    FTransform Origin=FTransform::Identity,Safe=FTransform::Identity;
    FTransform PreviousSafe=FTransform::Identity;
    FVector HalfExtent=FVector::ZeroVector;
    int32 Kind=0,Recoveries=0;
public:
    int32 RecoveryCount() const { return Recoveries; }
private:
    double LastFriction=-1.,LastPower=-1.,LastLock=-1.,LastDecel=-1.;
};
