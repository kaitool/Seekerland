#include "SLRunner.h"

#include "SLField.h"
#include "SLFootstepComponent.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraTypes.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/Texture2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "ImageCore.h"
#include "ImageUtils.h"
#include "Misc/App.h"
#include "Misc/ConfigCacheIni.h"
#include "Net/UnrealNetwork.h"
#include "TextureResource.h"

FVector USLFollowArm::BlendLocations(const FVector& Desired, const FVector& Hit, bool bBlocked, float Dt)
{
    const FVector Safe = Super::BlendLocations(Desired, Hit, bBlocked, Dt);
    const auto* Pawn = Cast<APawn>(GetOwner());
    if (!Pawn || !Pawn->IsLocallyControlled()) return Safe;

    // Move only along the ray already swept by USpringArmComponent this frame.
    // Never interpolate between two world positions around a wall corner.
    const FVector Pivot = GetComponentLocation() + TargetOffset;
    const FVector Span = Safe - Pivot;
    const double Length = Span.Size();
    const double Allowed = Recovery.travel(Length, bBlocked, 1. - FMath::Exp(-11. * Dt));
    return Length > .001 && Allowed < Length ? Pivot + Span * (Allowed / Length) : Safe;
}

ASLRunner::ASLRunner()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(35, 90);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    GetMesh()->SetRelativeLocationAndRotation(FVector(0,0,-90), FRotator(0,-90,0));
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    auto* Move = GetCharacterMovement();
    Move->GetNavAgentPropertiesRef().bCanCrouch = true;
    Move->MaxWalkSpeed = 540;
    Move->MaxWalkSpeedCrouched = 155;
    Move->MaxAcceleration = 1250;
    Move->BrakingDecelerationWalking = 1200;
    Move->bOrientRotationToMovement = true;
    Move->RotationRate = FRotator(0,480,0);
    Arm = CreateDefaultSubobject<USLFollowArm>(TEXT("Shoulder"));
    Arm->SetupAttachment(RootComponent);
    Arm->bUsePawnControlRotation = true;
    Arm->bDoCollisionTest = true;
    Arm->ProbeSize = 14;
    Arm->TargetArmLength = 255;
    Arm->TargetOffset = FVector(0,0,60);
    Arm->SocketOffset = FVector(0,38,0);
    Arm->bEnableCameraLag = true;
    Arm->bUseCameraLagSubstepping = true;
    Arm->CameraLagMaxTimeStep = 1.f / 90.f;
    Arm->CameraLagSpeed = 15;
    Arm->CameraLagMaxDistance = 25;
    View = CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    View->SetupAttachment(Arm, USpringArmComponent::SocketName);
    View->SetFieldOfView(78);
    // Protect sunlit limestone and allow a slower return into shadow.
    FPostProcessSettings& Grade = View->PostProcessSettings;
    Grade.bOverride_AutoExposureBias = true;
    Grade.AutoExposureBias = -.45f;
    Grade.bOverride_AutoExposureSpeedUp = true;
    Grade.AutoExposureSpeedUp = 5.f;
    Grade.bOverride_AutoExposureSpeedDown = true;
    Grade.AutoExposureSpeedDown = 1.8f;
    Grade.bOverride_LocalExposureHighlightContrastScale = true;
    Grade.LocalExposureHighlightContrastScale = .77f;
    Grade.bOverride_WhiteTemp = true;
    Grade.WhiteTemp = 6950.f;
    Grade.bOverride_BloomIntensity = true;
    Grade.BloomIntensity = .17f;
    CreateDefaultSubobject<USLFootstepComponent>(TEXT("Footsteps"));
}

void ASLRunner::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && GetNetMode() != NM_Standalone)
        GetCharacterMovement()->DisableMovement();
    FString MeshPath, AnimPath;
    GConfig->GetString(TEXT("Seekerland.Avatar"), TEXT("Mesh"), MeshPath, GGameIni);
    GConfig->GetString(TEXT("Seekerland.Avatar"), TEXT("Animation"), AnimPath, GGameIni);
    auto* Body = MeshPath.IsEmpty() ? nullptr : LoadObject<USkeletalMesh>(nullptr, *MeshPath);
    auto* Anim = AnimPath.IsEmpty() ? nullptr : LoadClass<UAnimInstance>(nullptr, *AnimPath);
    if (Body && Anim)
    {
        GetMesh()->SetSkeletalMesh(Body);
        GetMesh()->SetAnimInstanceClass(Anim);
        bHasAvatar = GetMesh()->GetAnimInstance() != nullptr;
    }
    if (!bHasAvatar) UE_LOG(LogTemp, Warning, TEXT("SL: avatar missing or incompatible. Exploration only."));
}

void ASLRunner::Tick(float Dt)
{
    Super::Tick(Dt);
    if (!IsLocallyControlled())
    {
        SetLocalOcclusion(nullptr);
        return;
    }
    auto* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!bSentReady && bHasAvatar && Field && Field->bSurveyLoaded)
    {
        ServerReady();
        bSentReady = true;
    }
    UpdateCameraRig(Dt);
}

bool ASLRunner::IsFocusing() const { return bFocusHeld && !bPhone && !Pocket.bOut; }
void ASLRunner::FocusIn() { bFocusHeld = true; }
void ASLRunner::FocusOut() { bFocusHeld = false; }
void ASLRunner::ToggleInertia() { Rig.damped = !Rig.damped; }

void ASLRunner::UpdateCameraRig(float Dt)
{
    const FVector Eye = GetPawnViewLocation();
    FHitResult Ceiling;
    const bool bRoof = GetWorld()->LineTraceSingleByChannel(Ceiling, Eye, Eye + FVector(0,0,145),
        ECC_Camera, FCollisionQueryParams(NAME_None, false, this));
    const double Alpha = 1. - FMath::Exp(-13. * Dt);
    Rig.update(Alpha, bRoof ? Ceiling.Distance : 145., IsFocusing());

    // Use the real capsule and crouched eye height. Keep the sweep origin
    // inside the capsule even on the frame its half-height changes.
    const double Top = FMath::Max(0., double(GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) - Arm->ProbeSize);
    const double WantedZ = Eye.Z - GetActorLocation().Z;
    Arm->TargetOffset.Z = FMath::Clamp(Arm->TargetOffset.Z + (WantedZ - Arm->TargetOffset.Z) * Alpha, 0., Top);
    Arm->TargetArmLength = float(Rig.length);
    Arm->SocketOffset.Y = Rig.shoulder;
    Arm->bEnableCameraLag = Rig.damped;
    Arm->CameraLagSpeed = float(15 + 20 * Rig.focus);
    Arm->CameraLagMaxDistance = float(21 - 17 * Rig.focus);
    View->SetFieldOfView(float(Rig.fov));
}

void ASLRunner::CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult)
{
    Super::CalcCamera(DeltaTime, OutResult);
    auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    const FVector Offset = OutResult.Location - GetActorLocation();
    const double Half = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const double Radius = OccludedView.IsValid() ? 52. : 43.;
    const bool bInside = Offset.SizeSquared2D() < Radius*Radius && FMath::Abs(Offset.Z) < Half + 18.;
    SetLocalOcclusion(bInside ? PC : nullptr);
}

void ASLRunner::SetLocalOcclusion(APlayerController* Viewer)
{
    if (OccludedView.Get() == Viewer) return;
    // The view's hidden list leaves remote characters and the selfie capture alone.
    const TWeakObjectPtr<UPrimitiveComponent> Body(GetMesh());
    if (auto* Old = OccludedView.Get()) Old->HiddenPrimitiveComponents.Remove(Body);
    OccludedView.Reset();
    if (Viewer && !Viewer->HiddenPrimitiveComponents.Contains(Body))
    {
        Viewer->HiddenPrimitiveComponents.Add(Body);
        OccludedView = Viewer;
    }
}

void ASLRunner::EndPlay(const EEndPlayReason::Type Reason)
{
    SetLocalOcclusion(nullptr);
    Super::EndPlay(Reason);
}

void ASLRunner::ServerReady_Implementation()
{
    bReady = bHasAvatar;
}

void ASLRunner::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME_CONDITION(ASLRunner, Pocket, COND_OwnerOnly);
}

void ASLRunner::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("SLForward"), this, &ASLRunner::Forward);
    Input->BindAxis(TEXT("SLRight"), this, &ASLRunner::Right);
    Input->BindAxis(TEXT("SLYaw"), this, &ASLRunner::YawInput);
    Input->BindAxis(TEXT("SLPitch"), this, &ASLRunner::PitchInput);
    Input->BindAxis(TEXT("SLStickX"), this, &ASLRunner::StickX);
    Input->BindAxis(TEXT("SLStickY"), this, &ASLRunner::StickY);
    Input->BindAxis(TEXT("SLZoom"), this, &ASLRunner::Zoom);
    Input->BindAction(TEXT("SLFocus"), IE_Pressed, this, &ASLRunner::FocusIn);
    Input->BindAction(TEXT("SLFocus"), IE_Released, this, &ASLRunner::FocusOut);
    Input->BindAction(TEXT("SLInertia"), IE_Pressed, this, &ASLRunner::ToggleInertia);
    Input->BindAction(TEXT("SLMap"), IE_Pressed, this, &ASLRunner::Map);
    Input->BindAction(TEXT("SLPhone"), IE_Pressed, this, &ASLRunner::Phone);
    Input->BindAction(TEXT("SLTag"), IE_Pressed, this, &ASLRunner::TagTarget);
    Input->BindAction(TEXT("SLShoulder"), IE_Pressed, this, &ASLRunner::Shoulder);
    Input->BindAction(TEXT("SLCrouch"), IE_Pressed, this, &ASLRunner::ToggleCrouch);
    Input->BindAction(TEXT("SLPrev"), IE_Pressed, this, &ASLRunner::Prev);
    Input->BindAction(TEXT("SLNext"), IE_Pressed, this, &ASLRunner::Next);
    Input->BindAction(TEXT("SLConfirm"), IE_Pressed, this, &ASLRunner::Confirm);
    Input->BindAction(TEXT("SLCloser"), IE_Pressed, this, &ASLRunner::Closer);
    Input->BindAction(TEXT("SLFurther"), IE_Pressed, this, &ASLRunner::Further);
    Input->BindAction(TEXT("SLFov"), IE_Pressed, this, &ASLRunner::Fov);
}

bool ASLRunner::AllowsMovement() const
{
    const ASLFieldState* State = GetWorld()->GetGameState<ASLFieldState>();
    return State && State->bSurveyLoaded && !Pocket.bOut &&
        (State->Phase == ESLRound::Hunting || State->Phase == ESLRound::Explore);
}

void ASLRunner::Forward(float V)
{
    if (AllowsMovement()) AddMovementInput(FRotator(0, GetControlRotation().Yaw, 0).Vector(), V);
}
void ASLRunner::Right(float V)
{
    if (AllowsMovement()) AddMovementInput(FRotator(0, GetControlRotation().Yaw+90, 0).Vector(), V);
}
void ASLRunner::YawInput(float V) { if (!bPhone) AddControllerYawInput(V); }
void ASLRunner::PitchInput(float V) { if (!bPhone) AddControllerPitchInput(V); }
void ASLRunner::StickX(float V) { YawInput(V * 95 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::StickY(float V) { PitchInput(V * 65 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::Zoom(float V) { if (!bPhone && V != 0) Rig.zoom(V); }
void ASLRunner::Closer()
{
    if (bPhone) { ReadClue(-1); return; }
    Zoom(1);
}
void ASLRunner::Further()
{
    if (bPhone) { ReadClue(1); return; }
    Zoom(-1);
}
void ASLRunner::Fov() { Rig.wideFov = Rig.wideFov < 80 ? 90 : 74; }
void ASLRunner::Shoulder() { Rig.right = !Rig.right; }
void ASLRunner::ToggleCrouch() { if (bIsCrouched) UnCrouch(); else Crouch(); }
void ASLRunner::Phone() { bPhone = !bPhone; bMap = false; }
void ASLRunner::Map() { bMap = !bMap; bPhone = true; }
void ASLRunner::ClientPing_Implementation(FVector2D LocalMetres, double ServerExpiry)
{
    const auto* State = GetWorld()->GetGameState<ASLFieldState>();
    if (!State) return;
    const double Remaining = ServerExpiry - State->GetServerWorldTimeSeconds();
    if (Remaining <= 0 || ServerExpiry <= LastPingDeadline) return;
    LastPingDeadline = ServerExpiry;
    LivePoint = LocalMetres;
    LivePointUntil = GetWorld()->GetRealTimeSeconds() + FMath::Min(Remaining, 1.5);
}
void ASLRunner::Prev() { if (bPhone && !bMap) Choice = (Choice+seeker::FieldCount-1)%seeker::FieldCount; }
void ASLRunner::Next() { if (bPhone && !bMap) Choice = (Choice+1)%seeker::FieldCount; }
void ASLRunner::Confirm()
{
    if (!bPhone || bMap || Pocket.bOut) return;
    const ASLFieldState* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!Field || Field->Phase != ESLRound::Hunting)
    {
        ClientNotice_Implementation(TEXT("Teilen ist nur im Duell möglich"));
        return;
    }
    ServerAction(seeker::slotFor(Choice));
}
void ASLRunner::TagTarget() { if (!bPhone && !Pocket.bOut) ServerAction(-1); }

void ASLRunner::ServerAction_Implementation(int32 Id)
{
    const double Now = GetWorld()->GetRealTimeSeconds();
    if ((Id != -1 && !seeker::supported(Id)) || Now < NextInput) return;
    if (Id == 0)
    {
        if (Now < NextCapture) return;
        NextCapture = Now + 5.0;
    }
    NextInput = Now + .25;
    if (auto* GM = GetWorld()->GetAuthGameMode<ASLGameMode>()) GM->Act(this, Id);
}

void ASLRunner::Sync(double Now)
{
    Pocket.Hearts = Rules.hearts;
    Pocket.Cash = Rules.cash;
    Pocket.bOut = !Rules.alive();
    Pocket.OutsideCountdown = Rules.outsideSince < 0 ? -1 : FMath::CeilToInt32(Rules.outsideSince+20-Now);
    auto Wait = [&](int32 Id) { return FMath::Max(0,FMath::CeilToInt32(FMath::Max(Rules.ready[Id],Rules.publishAt)-Now)); };
    Pocket.Waits.SetNum(seeker::FieldCount);
    for (int32 Index = 0; Index < seeker::FieldCount; ++Index)
        Pocket.Waits[Index] = Wait(seeker::FieldContracts[Index]);
    if (Pocket.bOut && !IsHidden())
    {
        SetActorEnableCollision(false);
        GetCharacterMovement()->DisableMovement();
        SetActorHiddenInGame(true);
    }
}

void ASLRunner::ClientClue_Implementation(const FString& Body, const TArray<uint8>& Photo)
{
    FSLClue Entry;
    Entry.Message = Body;
    Entry.Received = GetWorld()->GetRealTimeSeconds();
    if (!Photo.IsEmpty())
    {
        Entry.Photo = FImageUtils::ImportBufferAsTexture2D(TArrayView64<const uint8>(Photo.GetData(), Photo.Num()));
        if (!Entry.Photo) Entry.Message = TEXT("Foto konnte nicht geladen werden");
    }
    Inbox.Insert(MoveTemp(Entry), 0);
    if (Inbox.Num() > 8) Inbox.Pop(EAllowShrinking::No);
    // Do not interrupt someone reviewing an older clue.
    OpenClue = bPhone && !bMap && OpenClue > 0 ? FMath::Min(OpenClue + 1, Inbox.Num() - 1) : 0;
    ClientNotice_Implementation(TEXT("Neuer Hinweis im Handy"));
}

void ASLRunner::ReadClue(int32 Offset)
{
    if (bMap || Inbox.IsEmpty()) return;
    OpenClue = (OpenClue + Offset + Inbox.Num()) % Inbox.Num();
}

void ASLRunner::ClientNotice_Implementation(const FString& Body)
{
    Notice = Body;
    NoticeUntil = GetWorld()->GetRealTimeSeconds() + 3;
}

// Rendering listen server only. No image bytes or transforms accepted from the client.
bool ASLRunner::TakeSelfie(TArray<uint8>& Out)
{
    if (!HasAuthority() || !bHasAvatar || IsRunningDedicatedServer() || !FApp::CanEverRender()) return false;
    const FVector Face = GetActorLocation() + FVector(0,0,bIsCrouched ? 27 : 65);
    const FVector Lens = Face + 105*GetActorForwardVector() + FVector(0,0,13);
    if (GetWorld()->LineTraceTestByChannel(Face,Lens,ECC_Visibility,FCollisionQueryParams(NAME_None,true,this))) return false;
    auto* RT = NewObject<UTextureRenderTarget2D>(this);
    RT->InitCustomFormat(240,160,PF_B8G8R8A8,false);
    RT->UpdateResourceImmediate(true);
    auto* Capture = NewObject<USceneCaptureComponent2D>(this);
    Capture->bCaptureEveryFrame = false;
    Capture->bCaptureOnMovement = false;
    Capture->TextureTarget = RT;
    Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
    Capture->FOVAngle = 77;
    Capture->SetWorldLocationAndRotation(Lens, (Face-FVector(0,0,14)-Lens).Rotation());
    Capture->RegisterComponent();
    Capture->CaptureScene();
    TArray<FColor> Pixels;
    const bool bRead = RT->GameThread_GetRenderTargetResource()->ReadPixels(Pixels);
    Capture->DestroyComponent();
    if (!bRead || Pixels.Num() != 240*160) return false;
    int32 Low = 255, High = 0;
    for (const FColor& Pixel : Pixels)
    {
        Low = FMath::Min(Low, int32(Pixel.G));
        High = FMath::Max(High, int32(Pixel.G));
    }
    if (High-Low < 8) return false;
    TArray64<uint8> Bytes;
    const FImageView Image(Pixels.GetData(),240,160,EGammaSpace::sRGB);
    if (!FImageUtils::CompressImage(Bytes,TEXT("jpg"),Image,72) ||
        Bytes.Num() <= 0 || Bytes.Num() > 24576) return false;
    Out.Append(Bytes.GetData(), int32(Bytes.Num()));
    return true;
}
