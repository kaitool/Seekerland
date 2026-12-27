#include "SLField.h"

#include "SLWeather.h"
#include "SLRunner.h"
#include "SLWitness.h"
#include "EngineUtils.h"
#include "ImageUtils.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/PackageName.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

namespace
{
FString SwissPosition(const FVector& Position)
{
    const int32 East = FMath::RoundToInt32(2601001.0 + Position.X/100.0);
    const int32 North = FMath::RoundToInt32(1199499.0 - Position.Y/100.0);
    return FString::Printf(TEXT("LV95   E %d   N %d"), East, North);
}

UMaterialInterface* Surface(const TCHAR* Name)
{
    // Upgraded surveys keep V1 intact. Resolve each surface independently.
    const FString Family(Name);
    const FString Revision = Family + TEXT("_V2");
    const FString Folder = TEXT("/Game/Seekerland/Materials/");
    const FString Asset = FPackageName::DoesPackageExist(Folder + Revision) ? Revision : Family;
    const FString Path = Folder + Asset + TEXT(".") + Asset;
    return LoadObject<UMaterialInterface>(nullptr,*Path);
}
}

void ASLFieldState::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    if (!GetWorld() || !GetWorld()->IsGameWorld() || !GetWorld()->GetMapName().EndsWith(TEXT("Bern"))) return;
    bSurveyLoaded = SLWeather::BuildSurvey(this, Surface(TEXT("M_BernSoil")),
                              Surface(TEXT("M_BernClayRoof")), Surface(TEXT("M_BernSandstone")));
    if (!bSurveyLoaded) UE_LOG(LogTemp, Error, TEXT("SL: missing or invalid Geo/Bern/preview.bin"));
}

void ASLFieldState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASLFieldState, Phase);
    DOREPLIFETIME(ASLFieldState, SecondsLeft);
    DOREPLIFETIME(ASLFieldState, RadiusCm);
    DOREPLIFETIME(ASLFieldState, SecondsToShrink);
}

ASLGameMode::ASLGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;
    DefaultPawnClass = ASLRunner::StaticClass();
    GameStateClass = ASLFieldState::StaticClass();
    HUDClass = ASLHud::StaticClass();
}

void ASLGameMode::FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation)
{
    // Correct old Bern starts without touching the static start actors or the saved map.
    FRotator Heading = StartRotation;
    APawn* Runner = NewPlayer->GetPawn();
    if (Runner && GetWorld()->GetMapName().EndsWith(TEXT("Bern")) &&
        FMath::IsNearlyEqual(double(Heading.Yaw),170.,.02))
    {
        const FVector Spot = Runner->GetActorLocation();
        if (Spot.Equals(FVector(3200,-8400,3480),1.) || Spot.Equals(FVector(3400,-8000,3490),1.))
        {
            Heading.Yaw = -100.;
            Runner->SetActorRotation(Heading);
        }
    }
    Super::FinishRestartPlayer(NewPlayer,Heading);
}

void ASLGameMode::PreLogin(const FString& Options, const FString& Address,
                          const FUniqueNetIdRepl& Id, FString& Error)
{
    Super::PreLogin(Options,Address,Id,Error);
    const auto* Field = GetGameState<ASLFieldState>();
    if (Error.IsEmpty() && (GetNumPlayers() >= 2 || (Field && Field->Phase != ESLRound::Waiting)))
        Error = TEXT("Dieses Duell ist bereits belegt.");
}

APlayerController* ASLGameMode::Login(UPlayer* NewPlayer, ENetRole RemoteRole, const FString& Portal,
                                      const FString& Options, const FUniqueNetIdRepl& Id, FString& Error)
{
    const auto* Field = GetGameState<ASLFieldState>();
    if (GetNumPlayers() >= 2 || (Field && Field->Phase != ESLRound::Waiting && Field->Phase != ESLRound::Explore))
    {
        Error = TEXT("Dieses Duell ist bereits belegt.");
        return nullptr;
    }
    return Super::Login(NewPlayer,RemoteRole,Portal,Options,Id,Error);
}

void ASLGameMode::Logout(AController* Exiting)
{
    if (Exiting)
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get(); P && P->GetController() == Exiting) P->Rules.forfeit();
    Super::Logout(Exiting);
}

void ASLGameMode::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* Field = GetGameState<ASLFieldState>();
    if (!Field || !Field->bSurveyLoaded) return;
    if (GetNetMode() == NM_Standalone)
    {
        Field->Phase = ESLRound::Explore;
        return;
    }
    if (Field->Phase == ESLRound::Waiting)
    {
        Roster.Reset();
        for (auto It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            auto* PC = It->Get();
            auto* Runner = PC ? Cast<ASLRunner>(PC->GetPawn()) : nullptr;
            if (Runner && Runner->bReady) Roster.Add(Runner);
        }
        if (Roster.Num() != 2) return;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get()) P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        Epoch = GetWorld()->GetRealTimeSeconds();
        Field->Phase = ESLRound::Hunting;
    }
    if (Field->Phase == ESLRound::Hunting) Advance(GetWorld()->GetRealTimeSeconds()-Epoch);
}

void ASLGameMode::Advance(double Elapsed)
{
    auto* Field = GetGameState<ASLFieldState>();
    if (!Field || Field->Phase != ESLRound::Hunting) return;
    const double Now = FMath::Clamp(Elapsed,0.0,seeker::Limit);
    Field->SecondsLeft = FMath::CeilToInt32(seeker::Limit-Now);
    Field->SecondsToShrink = FMath::Max(0, FMath::CeilToInt32(60.0-Now));
    // Regional test only. The national wall requires a validated transit graph.
    const double U = FMath::Clamp((Now-60.0)/(seeker::Limit-60.0),0.0,1.0);
    Field->RadiusCm = FMath::RoundToInt32(14000.0 - U*12800.0);
    Investigate(Now);
    ASLRunner* Last = nullptr;
    int32 Survivors = 0;
    for (const auto& Ref : Roster)
    {
        if (ASLRunner* P = Ref.Get())
        {
            if (!P->GetController()) P->Rules.forfeit();
            const double D = FVector::Dist2D(P->GetActorLocation(), ASLFieldState::Centre());
            P->Rules.wall(Now, D > Field->RadiusCm);
            P->Sync(Now);
            if (P->Rules.alive()) { Last = P; ++Survivors; }
        }
    }
    const auto Outcome = seeker::result(Now,Survivors);
    if (Outcome != seeker::Result::Running)
    {
        Field->Phase = Last && Outcome == seeker::Result::Winner ? ESLRound::Finished : ESLRound::Draw;
        if (Field->Phase == ESLRound::Finished) Last->Pocket.bWon = true;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get()) P->GetCharacterMovement()->DisableMovement();
        return;
    }
    if (Now >= NextSignal)
    {
        NextSignal = Now + 1;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get(); P && P->Rules.live(Now))
            {
                const FVector Pos = P->GetActorLocation();
                for (const auto& Other : Roster)
                    if (Other.IsValid() && Other.Get()!=P && Other->Rules.alive())
                        Other->ClientPing(FVector2D(Pos.X*.01,Pos.Y*.01),
                            Field->GetServerWorldTimeSeconds() + FMath::Min(1.5, P->Rules.liveUntil - Now));
            }
    }
}

void ASLGameMode::Signal(ASLRunner* Sender, const FString& Body, const TArray<uint8>& Image)
{
    for (const auto& Ref : Roster)
        if (ASLRunner* P = Ref.Get(); P && P != Sender && P->Rules.alive())
            P->ClientClue(Body,Image);
}

void ASLGameMode::Act(ASLRunner* Sender, int32 Action)
{
    auto* Field = GetGameState<ASLFieldState>();
    if (!Sender || !Field || Field->Phase != ESLRound::Hunting ||
        !Roster.ContainsByPredicate([Sender](const auto& Ref){ return Ref.Get()==Sender; })) return;
    const double Now = GetWorld()->GetRealTimeSeconds()-Epoch;
    Advance(Now);
    if (Field->Phase != ESLRound::Hunting || !Sender->Rules.active(Now)) return;
    if (Action == -1)
    {
        const FVector Eye = Sender->GetPawnViewLocation();
        const FVector Facing = Sender->GetControlRotation().Vector();
        FHitResult Hit;
        const FCollisionQueryParams Params(NAME_None, true, Sender);
        if (!GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye+Facing*700.0, ECC_Visibility, Params)) return;
        if (Hit.GetActor() && !Cast<ASLRunner>(Hit.GetActor()))
        {
            if (auto* Resident = Hit.GetActor()->FindComponentByClass<USLWitness>())
                Mistake(Sender, Resident, Now);
            return;
        }
        auto* Other = Cast<ASLRunner>(Hit.GetActor());
        if (!Other || !Roster.ContainsByPredicate([Other](const auto& Ref){ return Ref.Get()==Other; })) return;
        const FVector Delta = Other->GetActorLocation() - Sender->GetActorLocation();
        const double Dot = FVector::DotProduct(Delta.GetSafeNormal2D(),Facing.GetSafeNormal2D());
        if (seeker::tag(Sender->Rules, Other->Rules, Now, Delta.Size2D()*.01,
                        FMath::Abs(Delta.Z)*.01, FMath::Clamp(Dot,-1.0,1.0),true))
            Advance(Now);
        return;
    }
    if (!seeker::supported(Action) || Now < Sender->Rules.publishAt || Now < Sender->Rules.ready[Action]) return;
    if (!Roster.ContainsByPredicate([Sender](const auto& Ref) {
            auto* Recipient = Ref.Get();
            return Recipient && Recipient != Sender && Recipient->GetController() && Recipient->Rules.alive();
        })) return;
    TArray<uint8> Frame;
    FString Clue;
    const FVector Position = Sender->GetActorLocation();
    if (FMath::Abs(Position.X)>25200 || FMath::Abs(Position.Y)>25200) return;
    switch (Action)
    {
    case 0:
        if (!Sender->TakeSelfie(Frame))
        {
            Sender->ClientNotice(TEXT("Kein brauchbares Foto. Keine Gutschrift."));
            return;
        }
        Clue = TEXT("Selfie aus dem Duell");
        break;
    case 1: Clue = TEXT("Aktueller Kanton  ·  Bern"); break; // Entire regional fixture lies in BE.
    case 2:
    case 39:
        Clue = SwissPosition(Position);
        break;
    case 5:
    {
        const int32 E = seeker::grid20(2601001.0 + Position.X * .01);
        const int32 N = seeker::grid20(1199499.0 - Position.Y * .01);
        Clue = FString::Printf(TEXT("20-m-Feld ab E %d / N %d"), E, N);
        break;
    }
    case 28:
    {
        const FVector Delta = Position - ASLFieldState::Centre();
        const TCHAR* Dirs[] = {TEXT("N"), TEXT("NO"), TEXT("O"), TEXT("SO"),
                               TEXT("S"), TEXT("SW"), TEXT("W"), TEXT("NW")};
        const TCHAR* Sector = Delta.Size2D() < 100.0 ? TEXT("Mitte") : Dirs[seeker::compass8(Delta.Rotation().Yaw)];
        const TCHAR* Look = Dirs[seeker::compass8(Sender->GetControlRotation().GetNormalized().Yaw)];
        Clue = FString::Printf(TEXT("Sektor %s   ·   Blick nach %s"), Sector, Look);
        break;
    }
    case 34:
        Clue = FString::Printf(TEXT("%d m bis zur Zonenmitte"),
            FMath::RoundToInt32(FVector::Dist2D(Position, ASLFieldState::Centre()) * .01));
        break;
    default: return;
    }
    const int32 Reward = Sender->Rules.publish(Action, Now, !Clue.IsEmpty());
    if (Reward > 0)
    {
        if (Action == 2 || Action == 39) NextSignal = Now;
        Signal(Sender,Clue,Frame);
        Sender->Sync(Now);
        Sender->ClientNotice(FString::Printf(TEXT("Hinweis geteilt   + CHF %d"),Reward));
    }
}

void ASLGameMode::Mistake(ASLRunner* Sender, USLWitness* Victim, double Now)
{
    if (Victim->Role != ESLWitnessRole::Civilian || Victim->bRemoved || Now < Sender->Rules.tagAt) return;
    auto* Civilian = Victim->GetOwner();
    const FVector Delta = Civilian->GetActorLocation() - Sender->GetActorLocation();
    if (Delta.Size2D()>550 || FMath::Abs(Delta.Z)>300) return;
    Sender->Rules.tagAt = Now + 1.25;
    Sender->ClientNotice(TEXT("Verwechslung mit einer Zivilperson"));
    FSLIncident Case;
    Case.Subject = Sender;
    // All characters in this fixture share an outfit category. Only direct
    // police witnesses with continuous visual contact can make an arrest.
    Case.Evidence.begin(Now,1);
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        auto* Witness = It->FindComponentByClass<USLWitness>();
        if (!Witness || Witness==Victim) continue;
        double Range, Dot, VictimRange, VictimDot;
        if (!Witness->See(Sender, Range, Dot) || !Witness->See(Civilian, VictimRange, VictimDot)) continue;
        const auto Role = Witness->Role == ESLWitnessRole::Camera ? seeker::Observer::Camera :
            Witness->Role == ESLWitnessRole::Police ? seeker::Observer::Police : seeker::Observer::Civilian;
        if (Case.Evidence.observe(Now,Witness->GetUniqueID(),Role,FMath::Max(Range,VictimRange),
                                  FMath::Min(Dot,VictimDot),true,Witness->Visibility,Witness->Reliability))
        {
            if (Role == seeker::Observer::Police) Case.DirectOfficers.Add(Witness);
            Witness->OnObservedIncident(Sender->GetActorLocation());
        }
    }
    Victim->bRemoved = true;
    Civilian->SetActorEnableCollision(false);
    Civilian->SetActorHiddenInGame(true);
    Civilian->SetLifeSpan(.25f);
    if (Case.Evidence.stage(Now)!=seeker::Stage::None) Incidents.Add(MoveTemp(Case));
}

void ASLGameMode::Investigate(double Now)
{
    for (int32 I = Incidents.Num()-1; I>=0; --I)
    {
        FSLIncident& Case = Incidents[I];
        ASLRunner* Subject = Case.Subject.Get();
        if (!Subject || !Subject->Rules.alive() || Case.Evidence.stage(Now)==seeker::Stage::Expired)
        {
            Incidents.RemoveAtSwap(I);
            continue;
        }
        for (int32 J=Case.DirectOfficers.Num()-1; J>=0; --J)
        {
            USLWitness* Officer = Case.DirectOfficers[J].Get();
            double Range, Dot;
            if (!Officer || !Officer->See(Subject, Range, Dot) || Officer->Visibility<.25f ||
                Officer->Reliability<.7f || Range>=23*(.35+.65*Officer->Visibility))
            {
                Case.DirectOfficers.RemoveAtSwap(J);
                continue;
            }
            if (Case.Evidence.police(Now, Officer->GetUniqueID(), 1, Range, Dot, true,
                                     Officer->Visibility,Officer->Reliability))
            {
                Subject->Rules.cause = seeker::Exit::Arrest;
                Subject->ClientNotice(TEXT("Von der Polizei festgenommen"));
                break;
            }
            if (Case.Evidence.stage(Now)==seeker::Stage::Pursuit)
                Officer->OnVisibleSuspect(Subject->GetActorLocation());
        }
    }
}

void ASLHud::DrawHUD()
{
    Super::DrawHUD();
    const auto* P = PlayerOwner ? Cast<ASLRunner>(PlayerOwner->GetPawn()) : nullptr;
    const auto* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!Field || !P || !Canvas || Canvas->SizeX <= 0 || Canvas->SizeY <= 0) return;
    const float S = FMath::Min(Canvas->SizeX/1000.f, Canvas->SizeY/650.f);
    const float W = Canvas->SizeX/S;
    const FLinearColor Ink(.009f,.014f,.018f,.94f), White(.96f,.95f,.91f), Red(1.f,.17f,.085f);
    const auto Label = [&](const FString& Value,float X,float Y,float Size,FLinearColor Tint)
    { DrawText(Value,Tint,X*S,Y*S,nullptr,Size*S,false); };
    const auto& Bag = P->Pocket;
    const bool Explore = Field->Phase == ESLRound::Explore && Field->bSurveyLoaded;
    const FLinearColor Quiet(.64f,.71f,.73f);
    if (Explore)
    {
        // A narrow field strip leaves the centre free. Convert east/south yaw to north-up bearing.
        const int32 Azimuth = (FMath::RoundToInt(FRotator::ClampAxis(P->GetControlRotation().Yaw+90.0)) + 360) % 360;
        static const TCHAR* const Directions[] = { TEXT("N"), TEXT("NO"), TEXT("O"), TEXT("SO"),
                                                 TEXT("S"), TEXT("SW"), TEXT("W"), TEXT("NW") };
        DrawRect(Ink,20*S,20*S,262*S,52*S);
        DrawRect(Red,20*S,20*S,3*S,52*S);
        Label(TEXT("BERN   /   ALTSTADT"),34,28,1.14f,White);
        Label(P->bHasAvatar ? TEXT("Freie Erkundung") : TEXT("Erkundung ohne Avatar"),34,50,.90f,Quiet);
        DrawRect(Quiet,194*S,32*S,S,28*S);
        Label(FString::Printf(TEXT("%03d°  %s"),Azimuth,Directions[((Azimuth+22)/45)%8]),207,38,1.02f,White);
        if (!P->bPhone)
        {
            const float Bottom = Canvas->SizeY/S-48.f;
            DrawRect(Ink,20*S,Bottom*S,256*S,29*S);
            Label(TEXT("WASD   Gehen       M   Karte       Tab   Handy"),31,Bottom+8,.91f,White);
        }
    }
    else
    {
        DrawRect(Ink,22*S,22*S,355*S,85*S);
        Label(TEXT("SEEKERLAND    /    BERN"),38,34,1.25f,White);
    }
    FString Status;
    if (!Field->bSurveyLoaded) Status = TEXT("Geländedaten fehlen");
    else if (!P->bHasAvatar) Status = TEXT("Erkundung  ·  Spielfigur fehlt");
    else if (Field->Phase == ESLRound::Waiting) Status = TEXT("Warte auf zweite Person");
    else if (Field->Phase == ESLRound::Explore) Status = TEXT("Freie Erkundung");
    else if (Field->Phase == ESLRound::Draw) Status = TEXT("Unentschieden");
    else if (Field->Phase == ESLRound::Finished) Status = Bag.bWon ? TEXT("Du hast gewonnen") : TEXT("Ausgeschieden");
    else Status = FString::Printf(TEXT("%d Herzen      CHF %d      %02d:%02d:%02d"),
        Bag.Hearts,Bag.Cash,Field->SecondsLeft/3600,Field->SecondsLeft/60%60,Field->SecondsLeft%60);
    if (!Explore) Label(Status,38,68,1.12f,White);
    if (Field->Phase == ESLRound::Hunting)
    {
        const int32 Gap = FMath::CeilToInt32((FVector::Dist2D(P->GetActorLocation(),ASLFieldState::Centre())-Field->RadiusCm)/100);
        DrawRect(Ink,22*S,110*S,355*S,40*S);
        if (Bag.OutsideCountdown >= 0)
            Label(FString::Printf(TEXT("%d m bis zur Zone   ·   Herz in %d s"),Gap,Bag.OutsideCountdown),38,121,1.1f,Red);
        else Label(FString::Printf(TEXT("Sicher   ·   %d m bis zum Rand"),FMath::Max(0,-Gap)),38,121,1.1f,White);
    }
    if (P->NoticeUntil > GetWorld()->GetRealTimeSeconds())
    {
        DrawRect(Ink,22*S,158*S,355*S,40*S);
        Label(P->Notice,38,170,1,White);
    }
    if (!P->bPhone)
    {
        if (P->IsFocusing() && Field->bSurveyLoaded)
        {
            // The shoulder view has parallax. Mark the eye ray, never the identity of the target.
            const FVector Eye = P->GetPawnViewLocation();
            const FVector End = Eye + P->GetControlRotation().Vector() * 700.0;
            FHitResult Hit;
            const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
                Hit, Eye, End, ECC_Visibility, FCollisionQueryParams(NAME_None, true, P));
            FVector2D Screen;
            if (PlayerOwner->ProjectWorldLocationToScreen(bBlocked ? Hit.ImpactPoint : End, Screen, true))
            {
                DrawRect(Ink, Screen.X - 3*S, Screen.Y - 3*S, 6*S, 6*S);
                DrawRect(White, Screen.X - 1.5f*S, Screen.Y - 1.5f*S, 3*S, 3*S);
            }
        }
        return;
    }
    const float X = W-387;
    DrawRect(Ink,X*S,22*S,365*S,605*S);
    DrawRect(Red,X*S,22*S,68*S,5*S);
    if (P->bMap)
    {
        if (!bTriedMap)
        {
            bTriedMap = true;
            TArray<uint8> PNG;
            const FString Path = FPaths::ProjectContentDir() / TEXT("Geo/Bern/field.png");
            if (FFileHelper::LoadFileToArray(PNG,*Path)) PhoneMap = FImageUtils::ImportBufferAsTexture2D(PNG);
        }
        Label(TEXT("Bern    /    Nord oben"),X+22,45,1.6f,White);
        Label(SwissPosition(P->GetActorLocation()),X+22,92,1.1f,White);
        if (!PhoneMap) { Label(TEXT("Kartendaten fehlen"),X+22,139,1,Red); return; }
        DrawTextureSimple(PhoneMap.Get(),(X+22)*S,130*S,S*320.f/504.f,false);
        const auto Project = [X,S](FVector2D M)
        { return FVector2D(X+182+M.X*320./504.,290+M.Y*320./504.) * S; };
        const auto Ring = [&](float Radius, const FLinearColor& Tint)
        {
            FVector2D A;
            for (int I=0; I<=96; ++I)
            {
                const float Theta = float(I)*2*UE_PI/96.f;
                const auto B = Project(FVector2D(32+Radius*FMath::Cos(Theta),-84+Radius*FMath::Sin(Theta)));
                if (I) DrawLine(A.X,A.Y,B.X,B.Y,Tint,S*1.8f);
                A = B;
            }
        };
        if (Field->Phase==ESLRound::Hunting)
        {
            Ring(Field->RadiusCm*.01f, White);
            Ring(12.f, FLinearColor(.3f,.85f,.69f));
        }
        const auto Dot = [&](FVector2D Metres, FLinearColor Tint)
        {
            if (FMath::Abs(Metres.X)>252 || FMath::Abs(Metres.Y)>252) return;
            const auto Centre = Project(Metres);
            DrawRect(Ink,Centre.X-6*S,Centre.Y-6*S,12*S,12*S);
            DrawRect(Tint,Centre.X-4*S,Centre.Y-4*S,8*S,8*S);
        };
        const FVector Loc = P->GetActorLocation();
        Dot(FVector2D(Loc.X*.01,Loc.Y*.01),White);
        const bool Live = P->LivePointUntil>GetWorld()->GetRealTimeSeconds() && Field->Phase==ESLRound::Hunting;
        if (Live) Dot(P->LivePoint,Red);
        if (FMath::Abs(Loc.X) < 23400 && FMath::Abs(Loc.Y) < 23400)
        {
            const FVector2D Origin = Project(FVector2D(Loc.X*.01,Loc.Y*.01));
            const FVector Face = FRotator(0,P->GetControlRotation().Yaw,0).Vector();
            const FVector2D Forward(Face.X,Face.Y), Right(-Face.Y,Face.X);
            const FVector2D Tip = Origin+Forward*12.*S;
            for (double Sign : {-1.,1.})
            {
                const FVector2D Base = Origin + (Forward*7. + Right*(Sign*4.))*S;
                DrawLine(Base.X,Base.Y,Tip.X,Tip.Y,Red,2*S);
            }
        }
        Label(Field->Phase==ESLRound::Hunting ? TEXT("Weiss  ·  Du und die sichere Zone") :
              TEXT("Weiss  ·  Deine Position"),X+22,465,1.f,White);
        Label(Live ? TEXT("Rot  ·  Freigegebener Standort") : TEXT("Kein Live-Standort"),X+22,493,1.f,Live?Red:White);
        Label(TEXT("M  ·  Hinweise      Tab  ·  Schliessen"),X+22,541,1,White);
        Label(TEXT("Gelände und Gebäude © swisstopo"),X+22,585,.9f,White);
        return;
    }
    Label(TEXT("Hinweise"),X+22,45,2,White);
    Label(FString::Printf(TEXT("%d / %d"), P->Choice+1, seeker::FieldCount),X+282,53,1,White);
    Label(SwissPosition(P->GetActorLocation()),X+22,92,1.1f,White);
    const int32 First = FMath::Clamp(P->Choice - 1, 0, seeker::FieldCount - 3);
    for (int32 I=0; I<3; ++I)
    {
        const float Y = 130+I*51;
        const int32 Slot = First + I;
        const int32 Wait = Bag.Waits.IsValidIndex(Slot) ? Bag.Waits[Slot] : 0;
        const auto& Term = seeker::Catalog[seeker::FieldContracts[Slot]];
        if (P->Choice==Slot) DrawRect(Red,(X+12)*S,Y*S,340*S,43*S);
        const auto Colour = P->Choice==Slot ? Ink : White;
        Label(UTF8_TO_TCHAR(Term.title),X+23,Y+12,1.1f,Colour);
        Label(Wait ? FString::Printf(TEXT("%d:%02d"),Wait/60,Wait%60) : FString::Printf(TEXT("CHF %d"),Term.reward),
              X+260,Y+12,1.1f,Colour);
    }
    Label(Field->Phase == ESLRound::Hunting ? TEXT("Hoch / runter   ·   Eingabe teilt") : TEXT("Teilen ist nur im Duell möglich"),X+22,293,1,White);
    if (P->Inbox.IsValidIndex(P->OpenClue))
    {
        const FSLClue& Entry = P->Inbox[P->OpenClue];
        const int32 Age = FMath::Max(0, FMath::FloorToInt32(GetWorld()->GetRealTimeSeconds() - Entry.Received));
        const FString Since = Age < 60 ? FString::Printf(TEXT("vor %d s"), Age)
            : FString::Printf(TEXT("vor %d min"), Age/60);
        Label(FString::Printf(TEXT("Hinweis %d / %d    ·    %s"), P->OpenClue+1, P->Inbox.Num(), *Since),
              X+22,325,1.12f,Red);
        Label(Entry.Message, X+22,353,1.05f,White);
        if (Entry.Photo) DrawTextureSimple(Entry.Photo.Get(),(X+22)*S,380*S,S,false);
        if (P->Inbox.Num()>1) Label(TEXT("Links / rechts   ·   Blättern"), X+22,548,.95f,White);
    }
    else
    {
        Label(TEXT("POSTEINGANG"),X+22,334,1,Red);
        Label(TEXT("Noch keine Meldung"),X+22,362,1.04f,White);
    }
    if (Field->Phase == ESLRound::Hunting)
    {
        Label(FString::Printf(TEXT("Zone  %d m   /   Ziel  12 m"),Field->RadiusCm/100),X+22,577,1.04f,White);
        Label(Field->SecondsToShrink ? FString::Printf(TEXT("Verkleinerung in %d s"), Field->SecondsToShrink)
                                      : FString(TEXT("Zone wird kleiner")),X+22,600,1,White);
    }
    else Label(TEXT("M  ·  Karte      Tab  ·  Schliessen"),X+22,590,1,White);
}
