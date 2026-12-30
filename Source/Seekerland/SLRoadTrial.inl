// Optional standalone effects fixture. Spawn positioning, the initial
// speed and the *second* damage pulse are synthetic. The first strike,
// wall breakup, exit and landing go through the normal simulation.
static void RoadTrial(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    using namespace SLLanes::Ride;
    struct FRun {
        TWeakObjectPtr<ASLRunner> Pawn;
        TWeakObjectPtr<AActor> Wall;
        int Stage=0,Vehicle=INDEX_NONE;
        double Start=0.,Since=0.;
        bool Broke=false,Fire=false,Air=false,Shot=false,Extinguished=false;
        bool Inverted=false,Landed=false;
        bool Recovered=false;
    };
    static FRun Run;
    static const bool BikeOnly=FParse::Param(FCommandLine::Get(),TEXT("SLBikeFallTrial"));
    static const bool RollOnly=FParse::Param(FCommandLine::Get(),TEXT("SLRollTrial"));
    const double Now=W->GetTimeSeconds();
    if(Run.Pawn.Get()!=P){Run=FRun();Run.Pawn=P;Run.Start=Now;}
    if(Run.Stage<0)return;
    auto& S=Session(W);
    auto End=[&](){
        if(BikeOnly){
            const bool Passed=Run.Air && Run.Landed && S.Active==INDEX_NONE && P->GetActorEnableCollision();
            UE_LOG(LogTemp,Display,TEXT("SL_BIKE_TRIAL done result=%s air=%d landed=%d stage=%d"),
                Passed?TEXT("PASS"):TEXT("FAIL"),int(Run.Air),int(Run.Landed),Run.Stage);
            Run.Stage=-1;return;
        }
        if(RollOnly){
            const bool Passed=Run.Inverted && Run.Landed && Run.Shot && !Run.Recovered;
            UE_LOG(LogTemp,Display,TEXT("SL_ROLL_TRIAL done result=%s inverted=%d landed=%d stage=%d"),
                Passed?TEXT("PASS"):TEXT("FAIL"),int(Run.Inverted),int(Run.Landed),Run.Stage);
            Run.Stage=-1;return;
        }
        const bool Success=Run.Broke && Run.Fire && Run.Extinguished && Run.Air && S.Active==INDEX_NONE && P->GetActorEnableCollision();
        UE_LOG(LogTemp,Display,TEXT("SL_ROAD_TRIAL done result=%s break=%d fire=%d air=%d off=%d stage=%d"),
            Success?TEXT("PASS"):TEXT("FAIL"),int(Run.Broke),int(Run.Fire),int(Run.Air),int(S.Active==INDEX_NONE),Run.Stage);
        Run.Stage=-1;
    };
    if(Now-Run.Start>35.){End();return;}
    auto Change=[&](int Stage){Run.Stage=Stage;Run.Since=Now;};
    auto Key=[&](FKey Button,bool Down){
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
    };
    auto Shot=[](const TCHAR* Name){
        if(!FScreenshotRequest::IsScreenshotRequested())
            FScreenshotRequest::RequestScreenshot(FPaths::Combine(FPaths::ScreenShotDir(),Name),false,false,false,FIntRect(),true);
    };
    const double T=Now-Run.Since;
    if(Run.Stage==0){
        if(Now-Run.Start<3.)return;
        for(TActorIterator<AActor> It(W);It;++It)if(It->ActorHasTag(TEXT("SL.LooseBrick"))){Run.Wall=*It;break;}
        Run.Vehicle=S.Vehicles.IndexOfByPredicate([](const FVehicle& V){return V.BayIndex==(BikeOnly?0:2) && V.Object.IsValid();});
        if(!Run.Wall.IsValid() || Run.Vehicle==INDEX_NONE){End();return;}
        Change(1);return;
    }
    auto& V=S.Vehicles[Run.Vehicle];
    auto* A=V.Object.Get();
    if(!A){End();return;}
    if(Run.Stage==1){
        auto* Wall=Run.Wall.Get();
        if(!Wall){End();return;}
        const FVector Point=Wall->GetActorLocation()-Wall->GetActorForwardVector()*1080.-FVector(0,0,48);
        if(!SLRegion::Focus(W,Point))return;
        const auto Face=Wall->GetActorRotation();
        V.Ready=true;V.Block->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        A->SetActorHiddenInGame(false);A->SetActorLocationAndRotation(Point,Face);
        if(!P->TeleportTo(Point+Wall->GetActorRightVector()*(V.Half.Y+76.)+FVector(0,0,94),Face)){End();return;}
        S.Nearby=Run.Vehicle;Enter(S,P,PC);
        if(S.Active!=Run.Vehicle){End();return;}
        if(BikeOnly){S.Speed=907.;Change(10);return;}
        if(!S.Chaos.IsValid()){End();return;}
        if(RollOnly){
            // A fixed obstruction, angled to catch the front right corner.
            // Only the approach is prescribed. Chaos must detect the strike,
            // calculate the impulse and find a free landing by itself.
            const FRotator Slant=Face+FRotator(0.,45.,0.);
            const FVector Corner=Point+Face.RotateVector(FVector(438.+V.Half.X,V.Half.Y,48.));
            Wall->Tags.Remove(TEXT("SL.LooseBrick"));
            Wall->SetActorLocationAndRotation(Corner+Slant.Vector()*15.,Slant);
            S.Speed=3670.;S.Chaos->SeedVelocity(Face.Vector()*S.Speed);Change(8);return;
        }
        S.Speed=1480.;S.Chaos->SeedVelocity(Face.Vector()*S.Speed);Change(2);return;
    }
    if(Run.Stage==10){
        if(S.Active==INDEX_NONE && P->GetCharacterMovement()->IsFalling()){
            Run.Air=true;Change(11);
        }else if(T>3.)End();
        return;
    }
    if(Run.Stage==11){
        if(T>.21 && !Run.Shot){Shot(TEXT("Veloabwurf.png"));Run.Shot=true;}
        if(T>1.2 && P->GetCharacterMovement()->IsMovingOnGround()){
            Run.Landed=true;Shot(TEXT("Velolandung.png"));Change(9);
        }else if(T>3.)End();
        return;
    }
    if(Run.Stage==8){
        if(!S.Chaos.IsValid() || T>6.){End();return;}
        if(!Run.Inverted && A->GetActorUpVector().Z<-.88){
            Run.Inverted=true;Shot(TEXT("Ueberschlag.png"));
        }else if(Run.Inverted && S.Chaos->Grounded>=3 && A->GetActorUpVector().Z>.90){
            Run.Recovered=S.Chaos->RecoveryCount()>0;
            Run.Landed=true;
            Shot(TEXT("Raeder.png"));Run.Shot=true;Change(9);
        }
        return;
    }
    if(Run.Stage==9){
        if(T>.4 && !FScreenshotRequest::IsScreenshotRequested())End();
        return;
    }
    // A secondary physical contact can consume the impact cooldown
    // just before the prescribed hit. Observe the real flame and light
    // until dismount, independently of the exact ignition frame.
    if(!Run.Fire && Run.Stage>=3 && Run.Stage<=6 && V.Ignited){
        Run.Fire=A->GetComponentsByTag(USceneComponent::StaticClass(),TEXT("SL.EngineFire")).Num()==2;
        if(Run.Fire)UE_LOG(LogTemp,Display,TEXT("SL_FIRE_OBSERVED stage=%d damage=%.2f"),Run.Stage,V.Damage);
    }
    if(Run.Stage==2){
        if(!Run.Wall.IsValid()){
            Run.Broke=true;Shot(TEXT("Mauer.png"));Change(3);return;
        }
        if(T>3.)End();
    }else if(Run.Stage==3 && T>.77){
        RoadImpact(V,P,2050.,A->GetActorLocation()+A->GetActorForwardVector()*V.Half.X+FVector(0,0,65));
        Change(4);
    }else if(Run.Stage==4 && T>1.){
        if(!S.Chaos.IsValid()){End();return;}
        Shot(TEXT("Motor.png"));S.Speed=762.;S.Chaos->SeedVelocity(A->GetActorForwardVector()*S.Speed);
        Key(EKeys::LeftShift,true);Key(EKeys::Enter,true);Change(5);
    }else if(Run.Stage==5){
        Key(EKeys::LeftShift,false);Key(EKeys::Enter,false);Change(6);
    }else if(Run.Stage==6){
        Run.Air|=P->GetCharacterMovement()->IsFalling();
        if(T>.27 && !Run.Shot){Shot(TEXT("Absprung.png"));Run.Shot=true;}
        if(T>1.65){Shot(TEXT("Landung.png"));Change(7);}
    }else if(Run.Stage==7 && T>14.5 && !FScreenshotRequest::IsScreenshotRequested()){
        // Keep ticking beyond the last flame update, including its cleanup.
        Run.Extinguished=A->GetComponentsByTag(USceneComponent::StaticClass(),TEXT("SL.EngineFire")).IsEmpty();
        End();
    }
}
