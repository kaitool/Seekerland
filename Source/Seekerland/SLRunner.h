#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "SeekerCamera.h"
#include "SeekerRules.h"
#include "Components/SkeletalMeshComponent.h"
#include "SLRunner.generated.h"
struct FSLContactLibrary;
class UChildActorComponent;
class APlayerController;
class UCameraComponent;
class UTexture2D;
struct FSLContactPose;
UCLASS()
class SEEKERLAND_API USLFollowArm : public USpringArmComponent
{
    GENERATED_BODY()
public:
    void SnapAfterRide();
protected:
    virtual FVector BlendLocations(const FVector& Desired, const FVector& Hit, bool bBlocked, float Dt) override;
private:
    seeker::BoomRecovery Recovery;
};
USTRUCT()
struct FSLClue
{
    GENERATED_BODY()
    UPROPERTY() FString Message;
    UPROPERTY() TObjectPtr<UTexture2D> Photo = nullptr;
    double Received = 0;
};

USTRUCT()
struct FSLPocket
{
    GENERATED_BODY()
    UPROPERTY() int32 Hearts = 5;
    UPROPERTY() int32 Cash = 0;
    UPROPERTY() int32 OutsideCountdown = -1;
    UPROPERTY() TArray<int32> Waits;
    UPROPERTY() bool bOut = false;
    UPROPERTY() bool bWon = false;
};

// Procedural stroke on the hidden driver before the MetaHuman retarget pass.
UCLASS()
class SEEKERLAND_API USLStrokeMesh : public USkeletalMeshComponent
{
    GENERATED_BODY()
public:
    uint8 TravelPose=0; // 0 swimmer, 1 pedal cycle, 2 steering wheel
    bool bRollInPlace=false;
    double Blend=0., Pace=0., Phase=0., RiderBank=0., PedalLoad=0., DriverHipHeight=55.;
    virtual void FinalizeBoneTransform() override;
};

UCLASS()
class SEEKERLAND_API ASLRunner : public ACharacter
{
    GENERATED_BODY()
public:
    explicit ASLRunner(const FObjectInitializer& Initializer = FObjectInitializer::Get());
    static void ConfigureBernView(struct FPostProcessSettings& Grade);
    bool bInRiver = false;
    double RiverZ = 0.;
    void UpdateRiver(float Dt);
    void BeginCabinRide();
    void SetCabinHidden(bool Hide);
    class UAnimSequence* CabinSeatClip(int32 Slot) const;
    bool ContactRequested() const { return ContactLibrary.IsValid(); }
    void RequestContactClips();
    bool ContactPose(int32 Take,double Seconds,int32 Hand,FSLContactPose& Pose) const;
    void PlayContactSound(FVector Location,int32 Variant);
    void FrameMelee(double Hold,bool bPlayerAttack=false);
    FVector StrikeFacing() const;
    void CheckMeleeView(const TArray<TWeakObjectPtr<AActor>>& Crowd,double Now);
    virtual void BeginPlay() override;
    virtual void CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    bool IsFocusing() const;
    virtual void Tick(float DeltaSeconds) override;
    void Burst(int32 Index,const FVector& Origin,double Scale);
    void BailOut(const FVector& Velocity);
    void WheelContact(const AActor* Mount,double Rear,double Track,double Speed,double Grip,double Turn,bool Brake,double PhysicalSlip=-1.,const FVector* ContactPatch=nullptr);
    virtual void Landed(const FHitResult& Hit) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Arm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> View;
    UPROPERTY(Replicated) FSLPocket Pocket;
    UPROPERTY(Transient) TArray<FSLClue> Inbox;
    bool bHasAvatar = false;
    bool bHideFieldHud = false;
    bool bSprintIntent = false;
    bool bSlowIntent = false;
    bool bEvening = false;
    bool bCloseView = false;
    bool bReady = false;
    UPROPERTY(Replicated) bool bSeated = false;
    UFUNCTION(Server, Reliable) void ServerBench(bool Leave);
    bool bJoinAddress = false;
    FString JoinAddress;
    FString SessionNote;
    double SessionNoticeUntil = 0.;
    double NextBearing = 0.;
    double LastTravel = -75.;
    bool bPhone = false;
    bool bMap = false;
    uint64 AtlasClickFrame = TNumericLimits<uint64>::Max();
    FVector2D LivePoint = FVector2D::ZeroVector;
    double LivePointUntil = 0;
    double LastPingDeadline = 0;
    UFUNCTION(Client, Reliable) void ClientArrive(FVector Destination, FRotator Facing);
    UFUNCTION(Client, Unreliable) void ClientPing(FVector2D LocalMetres, double ServerExpiry);
    int32 Choice = 0;
    int32 OpenClue = 0;
    void ReadClue(int32 Offset);
    FString Notice;
    double NoticeUntil = 0;
    seeker::Player Rules;
    void Sync(double Now);
    bool TakeSelfie(TArray<uint8>& Out);
    UFUNCTION(Client, Reliable) void ClientClue(const FString& Body, const TArray<uint8>& Photo);
    UFUNCTION(Client, Reliable) void ClientNotice(const FString& Body);
private:
    TSharedPtr<FSLContactLibrary> ContactLibrary;
    UPROPERTY(Transient) TArray<TObjectPtr<UObject>> ContactAssets;
    UPROPERTY() TArray<FSoftObjectPath> BernMotion;
    UPROPERTY(Transient) TArray<TObjectPtr<UObject>> BernLoaded;
    UPROPERTY(Transient) TObjectPtr<UChildActorComponent> StreetLook = nullptr;
    int32 StreetClip = -1;
    int32 StopTake = -1;
    double StopUntil = -1., LastTravelSpeed = 0.;
    UPROPERTY() TArray<FSoftObjectPath> StepSources;
    UPROPERTY(Transient) TArray<TObjectPtr<class USLFootstepBank>> ShoeBanks;
    UPROPERTY(Transient) TArray<TObjectPtr<class UNiagaraSystem>> SurfaceFX;
    void PrepareSteps();
    bool bStepsQueued=false;
    bool Lifted[2] = {false,false};
    int32 LastFoot = -1;
    double LastStepTime = -5.;
    double LastScuffTime = -5.;
    UPROPERTY(Transient) TObjectPtr<UObject> FlameAtlas;
    UPROPERTY(Transient) TObjectPtr<class UNiagaraSystem> BonnetFlame;
    double NextWheelSample = 0., BailUntil = -1., SwimBurstAt = -1.;
    int32 WheelBursts = 0;
    double GroundedAt = -20., FallRate = 0., HadImpact = 0., SeatOffset = 0.;
    bool bAirClip = false;
    double PitchGrade = 0., SlideStart = -10., SlideDuration = 0., SlideEntry = 0.;
    FVector SlideAlong = FVector::ZeroVector;
    bool IsSliding() const;
    double GroundGrade() const;
    void StartSlide();
    UFUNCTION(Server, Reliable) void ServerSlide();
    UFUNCTION(NetMulticast, Unreliable) void ShowSlide();
    int32 RollSlot=INDEX_NONE;
    double RollAt=-10.,RollEntry=0.,RollDuration=0.;
    float RollPlayRate=1.f;
    FVector RollAlong=FVector::ZeroVector;
    bool IsRolling() const;
    bool RollPath(double Distance) const;
    bool StartRoll(bool FromSlide);
    void EndRoll();
    UFUNCTION(Server, Reliable) void ServerRoll();
    UFUNCTION(NetMulticast, Unreliable) void ShowRoll();
    UFUNCTION(Server, Reliable) void ServerGesture(uint8 Kind);
    UFUNCTION(NetMulticast, Unreliable) void ShowGesture(uint8 Kind);
    int32 GestureClip=-1, IdleVariant=-1;
    double IdleDue=0., IdleFinish=0.;
    double NextGesture=0.,GestureUntil=0.;
    virtual void OnJumped_Implementation() override;
    void UpdateStreetMotion();
    seeker::CameraRig Rig;
    TWeakObjectPtr<APlayerController> OccludedView;
    bool bFocusHeld = false;
    void SetLocalOcclusion(APlayerController* Viewer);
    void FocusIn();
    void FocusOut();
    void ToggleInertia();
    void UpdateCameraRig(float Dt);
    double FallBlend=0.;
    double MeleeUntil=-1.,MeleeBlend=0.,WindupUntil=-1.,StrikeYaw=0.;
    double MeleeCheckAt=0.;
    TWeakObjectPtr<APlayerController> MeleeViewer;
    TArray<TWeakObjectPtr<AActor>,TInlineAllocator<4>> MeleeForeground;
    void ClearMeleeView();
#if !UE_BUILD_SHIPPING
    void SampleBernFrame(bool Mounted,bool Down);
#endif
    bool bSentReady = false;
    double NextInput = 0;
    double NextCapture = 0;
    bool AllowsMovement() const;
    UFUNCTION(Server, Reliable) void ServerReady();
    UFUNCTION(Server, Reliable) void ServerAction(int32 Id);
    void Forward(float Value);
    void JumpPressed();
    void JumpReleased();
    void ToggleView();
    void ToggleFieldHud();
    void ToggleEvening();
    double Stride = 0.;
    double FootBlend = 0.;
    double PaceFov = 0.;
    double Landing = 0.;
    double PreviousZSpeed = 0.;
    double SavedDistance = 255.;
    int32 LastGait = -1;
    void DetectStep(double Speed, bool MovingOnFloor, bool Touchdown, bool Cadence);
    float BufferedJump = 0.f;
    float SprintHopTime=0.f;
    bool bTripCursor=false;
    bool bPreviousCursor=false;
    void PlayContact(int32 Shoe, float Amount, bool bLanding);
    void YawInput(float Value);
    void PitchInput(float Value);
    void StickX(float Value);
    void StickY(float Value);
    void Zoom(float Value);
    void Closer();
    void Further();
    void Fov();
    void Shoulder();
    void ToggleCrouch();
    void Phone();
    void Map();
    void Prev();
    void Next();
    void Confirm();
    void TagTarget();
};

// A direction-only sample can be shared by the UE4 take, the UEFN source
// mesh and crowd bodies without copying local joint axes or limb lengths.
struct FSLContactPose
{
    FVector Upper[2],Lower[2];
    double Twist=0.,Lean=0.;
};
