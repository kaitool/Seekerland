#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/HUD.h"
#include "SeekerEvidence.h"
#include "SLField.generated.h"

class ASLRunner;
class USLWitness;

struct FSLIncident
{
    seeker::Evidence Evidence;
    TWeakObjectPtr<ASLRunner> Subject;
    TArray<TWeakObjectPtr<USLWitness>> DirectOfficers;
};

UENUM()
enum class ESLRound : uint8 { Waiting, Hunting, Finished, Draw, Explore };

UCLASS()
class SEEKERLAND_API ASLFieldState : public AGameStateBase
{
    GENERATED_BODY()
public:
    virtual void PostInitializeComponents() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    // Local timed run. Never replicated or used to adjudicate a duel.
    int32 RelayGate = -1;
    double RelayStart = 0.;
    double RelayTime = 0.;
    double RelayBest = 0.;
    double RelayPulse = -5.;
    bool bRelayWon = false;
    bool bRelayFinished = false;
    bool bSurveyLoaded = false;
    UPROPERTY(Replicated) ESLRound Phase = ESLRound::Waiting;
    UPROPERTY(Replicated) int32 SecondsLeft = 10800;
    UPROPERTY(Replicated) int32 RadiusCm = 14000;
    UPROPERTY(Replicated) int32 SecondsToShrink = 60;
    static FVector Centre() { return FVector(3200, -8400, 3365); }
};

UCLASS()
class SEEKERLAND_API ASLGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASLGameMode();
    virtual void FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void Logout(AController* Exiting) override;
    virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& Id, FString& Error) override;
    virtual APlayerController* Login(UPlayer* NewPlayer, ENetRole RemoteRole, const FString& Portal,
        const FString& Options, const FUniqueNetIdRepl& Id, FString& Error) override;
    void Act(ASLRunner* Sender, int32 Action);
private:
    double Epoch = 0;
    double NextSignal = 0;
    TArray<TWeakObjectPtr<ASLRunner>> Roster;
    TArray<FSLIncident> Incidents;
    void Mistake(ASLRunner* Sender, USLWitness* Victim, double Now);
    void Investigate(double Now);
    void Advance(double Elapsed);
    void Signal(ASLRunner* Sender, const FString& Body, const TArray<uint8>& Image);
};

UCLASS()
class SEEKERLAND_API ASLHud : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    UPROPERTY(Transient) TObjectPtr<UTexture2D> PhoneMap;
    void PrepareMap();
    bool bTriedMap = false;
    bool bLoadingMap = false;
    bool bRegionalMap = false;
};
