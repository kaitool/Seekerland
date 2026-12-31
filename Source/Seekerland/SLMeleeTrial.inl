// Included inside SLPlaces. Exercise the actual click, contact and camera paths.
// Never move a pedestrian, assign a hit or change the camera during a swing.
void MeleeTrial(ASLRunner* P,APlayerController* PC,UWorld* World)
{
#if UE_BUILD_DEVELOPMENT
    if(!World || !P || !PC || World->GetNetMode()!=NM_Standalone || !PC->IsLocalController() ||
       PC->GetPawn()!=P || World->WorldType!=EWorldType::Game || !FParse::Param(FCommandLine::Get(),TEXT("SLMeleeTrial")))return;

    enum class EStage { Arrive, Find, Settle, Strike, Save, Done };
    struct FSample {
        FRotator Input=FRotator::ZeroRotator, View=FRotator::ZeroRotator;
        double Side=0.;
    };
    struct FAttempt {
        TWeakObjectPtr<USkeletalMeshComponent> Target;
        FSample Before;
        FVector Feet=FVector::ZeroVector;
        double Control=0.,Lens=0.,Travel=0.,Turn=0.;
        uint32 Struck=0;
        int32 Frames=0;
        bool Pressed=false,Turned=false,ChangedSide=false,Fresh=false,Hit=false,Photo=false;
    };
    struct FRun {
        TWeakObjectPtr<UWorld> Level;
        FAttempt Shot;
        EStage Stage=EStage::Arrive;
        double Start=0.,Since=0.,Retry=0.;
        int32 Index=0,Passed=0;
        FString Directory;
        TArray<FString> Images;
    };
    static FRun T;
    const double Now=World->GetTimeSeconds();
    const bool Render=FApp::CanEverRender();
    if(T.Level.Get()!=World){
        T=FRun();
        T.Level=World;T.Start=T.Since=Now;
        if(Render){
            T.Directory=FPaths::Combine(FPaths::ScreenShotDir(),TEXT("MeleeTrial"),FGuid::NewGuid().ToString(EGuidFormats::Digits));
            IFileManager::Get().MakeDirectory(*T.Directory,true);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_MELEE_TRIAL begin render=%d directory=%s"),int(Render),*T.Directory);
        P->RequestContactClips();
    }
    if(T.Stage==EStage::Done)return;
    auto& S=T.Shot;
    auto Click=[&](bool Down){
        if(S.Pressed==Down)return;
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::LeftMouseButton,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
        S.Pressed=Down;
    };
    auto Change=[&](EStage Next){T.Stage=Next;T.Since=Now;};
    auto Read=[&](){
        FSample Value;
        Value.Input=PC->GetControlRotation().GetNormalized();
        FVector Eye;
        PC->GetPlayerViewPoint(Eye,Value.View);
        Value.View.Normalize();
        Value.Side=(Eye-P->GetActorLocation())|FRotator(0.,Value.View.Yaw+90.,0.).Vector();
        return Value;
    };
    const double Elapsed=Now-T.Since;
    const bool Moving=T.Index==2;
    const FVector Ground(-99127.49,-28498.02,4076.5);
    auto Place=[&](const FVector& Feet,double Yaw){
        const FStop Stop{Feet,Yaw,TEXT("MeleeTrial"),-8.,true};
        return Visit(World,PC,P,0,&Stop);
    };
    Click(false);
    if(Now-T.Start>37. && T.Stage!=EStage::Save){
        UE_LOG(LogTemp,Display,TEXT("SL_MELEE_TRIAL timeout case=%d stage=%d"),T.Index,int(T.Stage));
        Change(EStage::Save);return;
    }
    // An intervening counter can disable input and relocate the player.
    // Stage each new opponent from the safe end of the platform.
    if(T.Stage!=EStage::Strike && T.Stage!=EStage::Save && P->ActorHasTag(TEXT("SLKnockedOut"))){
        Change(EStage::Arrive);return;
    }
    switch(T.Stage){
    case EStage::Arrive:
        if(Now>=T.Retry){
            T.Retry=Now+.25;
            if(Place(Ground,-20.64489))Change(EStage::Find);
        }
        break;
    case EStage::Find:
        // Let the previous follow-through and camera settle before the next baseline.
        if(Elapsed<(T.Index==0?2.5:1.45) || Now<T.Retry)return;
        T.Retry=Now+.15;
        for(const auto& Item:SLLanes::Ride::Session(World).Walkers){
            auto* A=Item.Body.Get();
            if(!A || A->IsHidden() || A->ActorHasTag(TEXT("SL.React")))continue;
            FVector Axis=FRotator(0.,-20.64489,0.).Vector();
            if(Moving){
                if(!(A->ActorHasTag(TEXT("SL.Bern56")) || A->ActorHasTag(TEXT("SL.Bern78")) ||
                     A->ActorHasTag(TEXT("SL.Bern56Change")) || A->ActorHasTag(TEXT("SL.Bern78Change")) ||
                     A->ActorHasTag(TEXT("SL.Bern34Change")) || A->ActorHasTag(TEXT("SL.Bern78Board")) ||
                     A->ActorHasTag(TEXT("SL.Bern56Board"))) ||
                     Item.Velocity.Size2D()<52. || Item.Velocity.Size2D()>180.)continue;
                // Stand on the inner side of the platform, facing across the path.
                Axis=FRotator(0.,50.,0.).Vector();
            }else if(!A->ActorHasTag(T.Index==0?TEXT("SL.Bern56Guest"):TEXT("SL.Bern78Guest")))continue;
            TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
            for(auto* Mesh:Parts){
                if(!Mesh->GetSkeletalMeshAsset() || !Mesh->GetName().StartsWith(TEXT("VisualMesh")) ||
                   !Mesh->DoesSocketExist(TEXT("pelvis")))continue;
                FVector Site=Mesh->GetComponentLocation()-Axis*95.;
                if(Moving)Site+=Item.Velocity*.44;
                Site.Z=Ground.Z;
                const double Yaw=Axis.Rotation().Yaw+(Moving?0.:(T.Index==0?20.:-20.));
                if(!Place(Site,Yaw))break;
                S=FAttempt();S.Target=Mesh;
                Change(EStage::Settle);return;
            }
        }
        break;
    case EStage::Settle:
        if(!S.Target.IsValid() || S.Target->GetOwner()->IsHidden() || S.Target->GetOwner()->ActorHasTag(TEXT("SL.React"))){
            Change(EStage::Find);return;
        }
        if(Elapsed<(Moving?.30:.80) || !P->GetCharacterMovement()->IsMovingOnGround())return;
        {
            S.Before=Read();
            S.Feet=S.Target->GetComponentLocation();
            const FVector Delta=S.Feet-P->GetActorLocation();
            const double Offset=FRotator::NormalizeAxis(Delta.Rotation().Yaw-S.Before.Input.Yaw);
            const double Desired=T.Index==0?-20.:20.;
            if(Delta.Size2D()>113. || Delta.Size2D()<80. || (Moving?FMath::Abs(Offset)>26.:FMath::Abs(Offset-Desired)>3.)){
                Change(EStage::Find);return;
            }
            UE_LOG(LogTemp,Display,TEXT("SL_MELEE_TRIAL aim case=%d target=%u range=%.2f offset=%.2f input=%.2f,%.2f view=%.2f,%.2f side=%.2f"),
                T.Index,S.Target->GetOwner()->GetUniqueID(),Delta.Size2D(),Offset,S.Before.Input.Yaw,S.Before.Input.Pitch,
                S.Before.View.Yaw,S.Before.View.Pitch,S.Before.Side);
            Click(true);Change(EStage::Strike);
        }
        break;
    case EStage::Strike:
        {
            const auto Current=Read();
            ++S.Frames;
            auto InputDelta=(Current.Input-S.Before.Input).GetNormalized();
            auto ViewDelta=(Current.View-S.Before.View).GetNormalized();
            // A real controller delta during windup must reach the view and persist.
            // Allow one camera tick to consume it. Never excuse a pitch or roll jump.
            if(Moving && S.Turned){
                if(S.Turn==0. && InputDelta.Yaw>2.)S.Turn=InputDelta.Yaw;
                InputDelta.Yaw-=S.Turn;
                if(Elapsed>.35)ViewDelta.Yaw-=S.Turn;
                else if(ViewDelta.Yaw>=-.05 && ViewDelta.Yaw<=S.Turn+.05)ViewDelta.Yaw=0.;
            }
            S.Control=FMath::Max(S.Control,InputDelta.GetManhattanDistance(FRotator::ZeroRotator));
            S.Lens=FMath::Max(S.Lens,ViewDelta.GetManhattanDistance(FRotator::ZeroRotator));
            if(S.Before.Side*Current.Side<0. && FMath::Abs(Current.Side)>2.)S.ChangedSide=true;
            if(Moving && !S.Turned && Elapsed>=.07){P->AddControllerYawInput(8.f);S.Turned=true;}
            if(S.Target.IsValid() && !S.Struck){
                // A previous swing can still be in LastPlayerBlow until the press
                // reaches AimBlow. Only measure motion before this impact.
                auto* Actor=SLLanes::FTownAction::LastPlayerBlow.Get();
                if(!Actor)S.Fresh=true;
                if(S.Fresh && Actor){
                    S.Hit=Actor==S.Target->GetOwner();S.Struck=Actor->GetUniqueID();
                }else if(Elapsed<.23)S.Travel=FVector::Dist2D(S.Feet,S.Target->GetComponentLocation());
            }
            if(Render && !S.Photo && (S.Hit || Elapsed>.50) && !FScreenshotRequest::IsScreenshotRequested()){
                const FString Path=FPaths::Combine(T.Directory,FString::Printf(TEXT("%02d_Schlag.png"),T.Index+1));
                FScreenshotRequest::RequestScreenshot(Path,false,false,false,FIntRect(),true);
                T.Images.Add(Path);S.Photo=true;
            }
            // Measure through full follow-through, then clear the fight
            // before the second NPC can join in and knock the tester out.
            if(Elapsed<.83)return;
            const bool Good=S.Hit && S.Frames>=4 && S.Control<=.05 && S.Lens<=1. &&
                FMath::Abs(S.Before.Side)>2. && !S.ChangedSide &&
                (!Moving || (S.Travel>=4. && S.Turn>=4. && S.Turn<=24.));
            UE_LOG(LogTemp,Display,TEXT("SL_MELEE_TRIAL outcome case=%d pass=%d hit=%d struck=%u frames=%d control_max=%.4f lens_max=%.4f swapped=%d input=%.2f,%.2f view=%.2f,%.2f side=%.2f turn=%.2f travel=%.2f"),
                T.Index,int(Good),int(S.Hit),S.Struck,S.Frames,S.Control,S.Lens,int(S.ChangedSide),Current.Input.Yaw,Current.Input.Pitch,
                Current.View.Yaw,Current.View.Pitch,Current.Side,S.Turn,S.Travel);
            T.Passed+=int(Good);
            ++T.Index;Change(T.Index==3?EStage::Save:EStage::Arrive);
        }
        break;
    case EStage::Save:
        {
            int32 Saved=0;
            for(const auto& Path:T.Images)Saved+=int(IFileManager::Get().FileSize(*Path)>0);
            if(Saved<T.Images.Num() && Elapsed<2.)return;
            const bool Good=T.Passed==3 && (!Render || Saved==3);
            UE_LOG(LogTemp,Display,TEXT("SL_MELEE_TRIAL done result=%s passed=%d cases=%d images=%d"),
                Good?TEXT("PASS"):TEXT("FAIL"),T.Passed,T.Index,Saved);
            Change(EStage::Done);
        }
        break;
    case EStage::Done:break;
    }
#endif
}
