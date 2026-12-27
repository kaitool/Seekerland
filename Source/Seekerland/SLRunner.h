#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SeekerRules.h"
#include "SLRunner.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UTexture2D;

USTRUCT()
struct FSLPocket
{
    GENERATED_BODY()
    UPROPERTY() int32 Hearts = 5;
    UPROPERTY() int32 Cash = 0;
    UPROPERTY() int32 OutsideCountdown = -1;
    UPROPERTY() int32 PhotoWait = 0;
    UPROPERTY() int32 CantonWait = 0;
    UPROPERTY() int32 LiveWait = 0;
    UPROPERTY() bool bOut = false;
    UPROPERTY() bool bWon = false;
};

UCLASS()
class SEEKERLAND_API ASLRunner : public ACharacter
{
    GENERATED_BODY()
public:
    ASLRunner();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;

    UPROPERTY(VisibleAnywhere) TObjectPtr<USpringArmComponent> Arm;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> View;
    UPROPERTY(Replicated) FSLPocket Pocket;
    UPROPERTY(Transient) TObjectPtr<UTexture2D> LastPhoto;
    bool bHasAvatar = false;
    bool bReady = false;
    bool bPhone = false;
    bool bMap = false;
    FVector2D LivePoint = FVector2D::ZeroVector;
    double LivePointUntil = 0;
    UFUNCTION(Client, Unreliable) void ClientPing(FVector2D LocalMetres);
    int32 Choice = 0;
    FString Feed;
    FString Notice;
    double NoticeUntil = 0;
    seeker::Player Rules;
    void Sync(double Now);
    bool TakeSelfie(TArray<uint8>& Out);
    UFUNCTION(Client, Reliable) void ClientClue(const FString& Body, const TArray<uint8>& Photo);
    UFUNCTION(Client, Reliable) void ClientNotice(const FString& Body);
private:
    bool bSentReady = false;
    double NextInput = 0;
    double NextCapture = 0;
    bool AllowsMovement() const;
    UFUNCTION(Server, Reliable) void ServerReady();
    UFUNCTION(Server, Reliable) void ServerAction(int32 Id);
    void Forward(float Value);
    void Right(float Value);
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
