// Development-only Schützenmatte test. The fixture positions the sports car
// and injects the final impact. All decisions after impact use gameplay code.
static void BlastTrial(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    using namespace SLLanes::Ride;
    static const bool Stay=FParse::Param(FCommandLine::Get(),TEXT("SLStayTrial"));
    static const bool Near=FParse::Param(FCommandLine::Get(),TEXT("SLNearTrial"));
    const bool Escape=!Stay && !Near;
    struct FRun {
        TWeakObjectPtr<ASLRunner> Pawn;
        int32 Index=INDEX_NONE,Stage=0;
        double Start=0.,Deadline=0.,Distance=0.;
        bool Armed=false,Left=false,Safe=false,Died=false,Observed=false,Hospital=false,OnTime=false;
        bool Photo=false,Turned=false;
    };
    static FRun R;
    const double Now=W->GetTimeSeconds();
    if(R.Pawn.Get()!=P){R=FRun();R.Pawn=P;R.Start=Now;}
    if(R.Stage<0)return;
    auto& S=Session(W);
    auto Key=[&](FKey K,bool Down){
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(K,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
    };
    auto Shot=[](const TCHAR* File){
        if(!FScreenshotRequest::IsScreenshotRequested())
            FScreenshotRequest::RequestScreenshot(FPaths::Combine(FPaths::ScreenShotDir(),File),true,false,false,FIntRect(),true);
    };
    auto End=[&](){
        const bool Mobile=P->GetActorEnableCollision() && S.Active==INDEX_NONE && !P->ActorHasTag(TEXT("SLMounted")) &&
            !P->ActorHasTag(TEXT("SLKnockedOut")) && P->GetCharacterMovement()->IsMovingOnGround() && P->InputEnabled();
        const bool Pass=R.Armed && R.Observed && R.OnTime && (R.Left==!Stay) && Mobile &&
            (Escape?(R.Safe && !R.Died && !R.Hospital):(R.Died && R.Hospital));
        UE_LOG(LogTemp,Display,TEXT("SL_BLAST_TRIAL done result=%s mode=%s armed=%d left=%d safe=%d metres=%.2f blast=%d time=%d died=%d hospital=%d mobile=%d stage=%d"),
            Pass?TEXT("PASS"):TEXT("FAIL"),Stay?TEXT("stay"):Near?TEXT("near"):TEXT("escape"),int(R.Armed),
            int(R.Left),int(R.Safe),R.Distance,int(R.Observed),int(R.OnTime),int(R.Died),int(R.Hospital),int(Mobile),R.Stage);
        R.Stage=-1;
    };
    if(Now-R.Start>29.){End();return;}
    if(!R.Stage){
        if(Now-R.Start<3.)return;
        R.Index=S.Vehicles.IndexOfByPredicate([](const FVehicle& V){return V.BayIndex==2 && V.Object.IsValid();});
        if(R.Index==INDEX_NONE)return;
        AActor* Wall=nullptr;
        for(TActorIterator<AActor> It(W);It;++It)if(It->ActorHasTag(TEXT("SL.LooseBrick"))){Wall=*It;break;}
        if(!Wall)return;
        const FVector Point=Wall->GetActorLocation()-Wall->GetActorForwardVector()*545.-FVector(0,0,48);
        if(!SLRegion::Focus(W,Point))return;
        auto& Car=S.Vehicles[R.Index];
        Car.Ready=true;Car.Block->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        const auto Face=Wall->GetActorRotation();
        Car.Object->SetActorHiddenInGame(false);
        Car.Object->SetActorLocationAndRotation(Point,Face);
        if(!P->TeleportTo(Point+Wall->GetActorRightVector()*(Car.Half.Y+76.)+FVector(0,0,94),Face)){End();return;}
        S.Nearby=R.Index;Enter(S,P,PC);
        if(S.Active!=R.Index){End();return;}
        R.Stage=1;return;
    }
    if(!S.Vehicles.IsValidIndex(R.Index)){End();return;}
    auto& Car=S.Vehicles[R.Index];
    auto* Body=Car.Object.Get();
    if(!Body){End();return;}
    if(R.Stage==1){
        if(Now-R.Start<4.)return;
        Car.Damage=.99;
        RoadImpact(Car,P,720.,Body->GetActorLocation()+Body->GetActorForwardVector()*Car.Half.X+FVector(0,0,65));
        FBlastWarning A;
        R.Armed=Car.Wrecked() && BlastWarning(P,A) && A.Inside && A.Danger && FMath::Abs(A.Seconds-BlastDelay)<.01;
        R.Deadline=Car.BlastAt;
        R.Stage=2;return;
    }
    const double T=Now-R.Deadline;
    if(R.Stage==2 && T> -BlastDelay+.64){
        Shot(TEXT("Totalschaden.png"));
        if(!Stay)Key(EKeys::Enter,true);
        R.Stage=3;return;
    }
    if(R.Stage==3 && !Stay){
        Key(EKeys::Enter,false);
        if(S.Active==INDEX_NONE && !Car.Exploded){
            R.Left=true;
            FRotator Away=(P->GetActorLocation()-Body->GetActorLocation()).GetSafeNormal2D().Rotation();
            Away.Pitch=-12.;
            PC->SetControlRotation(Away);
            Key(EKeys::LeftShift,true);Key(EKeys::W,true);
            R.Stage=4;
        }
    }
    if(R.Stage==4){
        const double D=FVector::Dist(P->GetActorLocation(),BlastCentre(Car));
        if(D>(Escape?1350.:535.) || T>-.55){
            Key(EKeys::W,false);Key(EKeys::LeftShift,false);
            R.Stage=5;
        }
    }
    if(R.Stage==5){
        if(!R.Turned && P->GetVelocity().Size2D()<40.){
            R.Turned=true;
            PC->SetControlRotation(FRotator(-9.,(Body->GetActorLocation()-P->GetActorLocation()).Rotation().Yaw,0.));
        }
        FBlastWarning A;
        if(BlastWarning(P,A) && !A.Inside && !A.Danger)R.Safe=true;
        if(T> -1.35 && !R.Photo){Shot(TEXT("Abstand.png"));R.Photo=true;}
    }
    if(!Car.Exploded){
        R.Distance=FVector::Dist(P->GetActorLocation(),BlastCentre(Car))*.01;
        return;
    }
    if(!R.Observed){
        R.Observed=true;R.OnTime=T>=0. && T<=FMath::Max(.1,2.*W->GetDeltaSeconds());
        R.Stage=6;
    }
    R.Died|=P->ActorHasTag(TEXT("SLBlastDeath")) && P->ActorHasTag(TEXT("SLKnockedOut"));
    if(R.Stage==6 && T>.23){Shot(TEXT("Explosion.png"));R.Stage=7;}
    if(R.Stage==7 && T>.83){Shot(TEXT("Folge.png"));R.Stage=8;}
    if(R.Died && !P->ActorHasTag(TEXT("SLKnockedOut")) && SLLanes::AtHospitalExit(P->GetActorLocation()))R.Hospital=true;
    if(R.Stage==8 && T>3.6 && (Escape || R.Hospital)){
        Shot(Escape?TEXT("Gerettet.png"):TEXT("Inselspital.png"));R.Stage=9;
    }
    if(R.Stage==9 && T>4.2 && !FScreenshotRequest::IsScreenshotRequested())End();
}
