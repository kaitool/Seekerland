#include "SLRunner.h"

#include "SLField.h"
#include "SLFootstepComponent.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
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
    Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Shoulder"));
    Arm->SetupAttachment(RootComponent);
    Arm->bUsePawnControlRotation = true;
    Arm->bDoCollisionTest = true;
    Arm->ProbeSize = 14;
    Arm->TargetArmLength = 255;
    Arm->TargetOffset = FVector(0,0,60);
    Arm->SocketOffset = FVector(0,38,0);
    Arm->bEnableCameraLag = true;
    Arm->CameraLagSpeed = 15;
    Arm->CameraLagMaxDistance = 25;
    View = CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    View->SetupAttachment(Arm, USpringArmComponent::SocketName);
    View->SetFieldOfView(78);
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
    if (!IsLocallyControlled()) return;
    auto* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!bSentReady && bHasAvatar && Field && Field->bSurveyLoaded)
    {
        ServerReady();
        bSentReady = true;
    }
    Arm->TargetOffset.Z = FMath::FInterpTo(Arm->TargetOffset.Z, bIsCrouched ? 35.0 : 60.0, double(Dt), 10.0);
}

void ASLRunner::ServerReady_Implementation()
{
    bReady = bHasAvatar;
}

void ASLRunner::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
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
void ASLRunner::YawInput(float V) { AddControllerYawInput(V); }
void ASLRunner::PitchInput(float V) { AddControllerPitchInput(V); }
void ASLRunner::StickX(float V) { YawInput(V * 95 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::StickY(float V) { PitchInput(V * 65 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::Zoom(float V) { Arm->TargetArmLength = FMath::Clamp(Arm->TargetArmLength-25*V, 110.f, 420.f); }
void ASLRunner::Closer() { Zoom(1); }
void ASLRunner::Further() { Zoom(-1); }
void ASLRunner::Fov() { View->SetFieldOfView(View->FieldOfView < 80 ? 90.f : 74.f); }
void ASLRunner::Shoulder() { Arm->SocketOffset.Y *= -1; }
void ASLRunner::ToggleCrouch() { if (bIsCrouched) UnCrouch(); else Crouch(); }
void ASLRunner::Phone() { bPhone = !bPhone; bMap = false; }
void ASLRunner::Map() { bMap = !bMap; bPhone = true; }
void ASLRunner::ClientPing_Implementation(FVector2D LocalMetres)
{
    LivePoint = LocalMetres;
    LivePointUntil = GetWorld()->GetRealTimeSeconds()+1.5;
}
void ASLRunner::Prev() { if (bPhone) Choice = (Choice+2)%3; }
void ASLRunner::Next() { if (bPhone) Choice = (Choice+1)%3; }
void ASLRunner::Confirm() { if (bPhone && !bMap && !Pocket.bOut) ServerAction(Choice); }
void ASLRunner::TagTarget() { if (!bPhone && !Pocket.bOut) ServerAction(-1); }

void ASLRunner::ServerAction_Implementation(int32 Id)
{
    const double Now = GetWorld()->GetRealTimeSeconds();
    if (Id < -1 || Id > 2 || Now < NextInput) return;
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
    Pocket.PhotoWait = Wait(0);
    Pocket.CantonWait = Wait(1);
    Pocket.LiveWait = Wait(2);
    if (Pocket.bOut && !IsHidden())
    {
        SetActorEnableCollision(false);
        GetCharacterMovement()->DisableMovement();
        SetActorHiddenInGame(true);
    }
}

void ASLRunner::ClientClue_Implementation(const FString& Body, const TArray<uint8>& Photo)
{
    Feed = Body;
    if (Photo.Num() > 0)
    {
        LastPhoto = FImageUtils::ImportBufferAsTexture2D(TArrayView64<const uint8>(Photo.GetData(),Photo.Num()));
    }
    ClientNotice_Implementation(TEXT("Neuer Hinweis im Handy"));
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
