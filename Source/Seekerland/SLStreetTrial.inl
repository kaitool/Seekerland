// Included inside SLPlaces. The opt-in standalone process exercises the same
// bindings as the player. Never set a reaction, slide or roll flag in the test.
void StreetTrial(ASLRunner* P,APlayerController* PC,UWorld* World)
{
#if UE_BUILD_DEVELOPMENT
    if(!World || !P || !PC || World->GetNetMode()!=NM_Standalone || !PC->IsLocalController() ||
       PC->GetPawn()!=P || World->WorldType!=EWorldType::Game || !FParse::Param(FCommandLine::Get(),TEXT("SLStreetTrial")))return;
    enum class ETrial { Arrive, Settle, Run, Slide, Roll, Partner, Aim, Strike, Verify, Save, Done };
    struct FTrial {
        TWeakObjectPtr<UWorld> Level;
        TWeakObjectPtr<USkeletalMeshComponent> Target;
        ETrial Step=ETrial::Arrive;
        FString Directory;
        TArray<FString> Images;
        double Since=0., Start=0., Retry=0., Standing=0., Drop=0., RiseAt=0.;
        bool X=false,G=false,Mouse=false,Sliding=false,Rolling=false,Reacted=false,Down=false;
    };
    static FTrial T;
    const double Now=World->GetTimeSeconds();
    if(T.Level.Get()!=World){
        T=FTrial();
        T.Level=World; T.Start=T.Since=Now;
        T.Directory=FPaths::Combine(FPaths::ScreenShotDir(),TEXT("StreetTrial"),FGuid::NewGuid().ToString(EGuidFormats::Digits));
        IFileManager::Get().MakeDirectory(*T.Directory,true);
        UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL begin directory=%s"),*T.Directory);
        P->RequestContactClips();
    }
    if(T.Step==ETrial::Done)return;
    auto Key=[&](const FKey& Button,bool& Held,bool Press){
        if(Held==Press)return;
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button,Press?IE_Pressed:IE_Released,Press?1.f:0.f));
        Held=Press;
    };
    auto Change=[&](ETrial Step){T.Step=Step;T.Since=Now;};
    auto Photo=[&](const TCHAR* Label){
        if(FScreenshotRequest::IsScreenshotRequested())return;
        const FString Shot=FPaths::Combine(T.Directory,FString(Label)+TEXT(".png"));
        if(T.Images.Contains(Shot))return;
        T.Images.Add(Shot);
        FScreenshotRequest::RequestScreenshot(Shot,false,false,false,FIntRect(),true);
        UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL photo=%s t=%.2f"),*Shot,Now-T.Start);
    };
    const double Elapsed=Now-T.Since;
    // Release taps on the next frame. X is held until slide entry.
    Key(EKeys::G,T.G,false);
    Key(EKeys::LeftMouseButton,T.Mouse,false);
    if(Now-T.Start>36. && T.Step!=ETrial::Save){
        UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL timeout stage=%d"),int32(T.Step));
        Key(EKeys::X,T.X,false);Change(ETrial::Save);return;
    }
    const FVector Ground(-99127.49,-28498.02,4076.5);
    // Offset the camera from the other member of the pair. The 19 degree
    // approach sends a possible fall towards the broad centre of the island.
    const FRotator Facing(0.,T.Step==ETrial::Partner?-20.64489:-39.64489,0.);
    auto Place=[&](FVector Site){
        if(Now<T.Retry)return false;
        T.Retry=Now+.23;
        if(!SLRegion::Focus(World,Site))return false;
        // Visit exact local start validates floor, capsule, pedestrians and traffic.
        const FStop Stop{Site,Facing.Yaw,TEXT("StreetTrial"),-8.,true};
        return Visit(World,PC,P,0,&Stop);
    };
    auto* Pose=Cast<USLStrokeMesh>(P->GetMesh());
    if(T.Step==ETrial::Slide || T.Step==ETrial::Roll){
        if(auto* Node=P->GetMesh()->GetSingleNodeInstance()){
            if(auto* Clip=Node->GetCurrentAsset()){
                const FString Name=Clip->GetName();
                T.Sliding|=Name.Contains(TEXT("Slide"));
                T.Rolling|=Name.Contains(TEXT("Land_Roll"));
            }
        }
        if(Pose && Pose->bRollInPlace)T.Rolling=true;
    }
    if(T.Step==ETrial::Strike || T.Step==ETrial::Verify){
        if(auto* M=T.Target.Get()){
            const double Loss=T.Standing-M->GetSocketLocation(TEXT("pelvis")).Z;
            T.Drop=FMath::Max(T.Drop,Loss);
            if(M->GetOwner() && M->GetOwner()->ActorHasTag(TEXT("SL.React")))T.Reacted=true;
            if(T.Reacted && Loss>48.)T.Down=true;
        }
    }
    switch(T.Step){
    case ETrial::Arrive:
        if(Place(Ground))Change(ETrial::Settle);
        break;
    case ETrial::Settle:
        if(Elapsed>3. && P->GetCharacterMovement()->IsMovingOnGround()){
            Key(EKeys::X,T.X,true);Change(ETrial::Run);
        }
        break;
    case ETrial::Run:
        if(P->GetVelocity().Size2D()>610.){
            UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL sprint speed=%.1f"),P->GetVelocity().Size2D());
            Key(EKeys::G,T.G,true);Change(ETrial::Slide);
        }else if(Elapsed>1.45){
            Key(EKeys::X,T.X,false);Change(ETrial::Partner);
        }
        break;
    case ETrial::Slide:
        Key(EKeys::X,T.X,false);
        if(Elapsed>.21)Photo(TEXT("01_Slide"));
        if(Elapsed>.46){Key(EKeys::G,T.G,true);Change(ETrial::Roll);}
        break;
    case ETrial::Roll:
        if(Elapsed>.33)Photo(TEXT("02_Rolle"));
        if(Elapsed>1.65){
            UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL slide=%d roll=%d"),int(T.Sliding),int(T.Rolling));
            Change(ETrial::Partner);
        }
        break;
    case ETrial::Partner:
        if(P->bIsCrouched){
            if(Now>=T.RiseAt){Key(EKeys::G,T.G,true);T.RiseAt=Now+.65;}
            break;
        }
        // The guest is stationary. Face along the open bay, away from the
        // timetable and columns. No NPC position or behaviour is overridden.
        for(const auto& Item:SLLanes::Ride::Session(World).Walkers){
            auto* A=Item.Body.Get();
            if(!A || A->IsHidden() || !A->ActorHasTag(TEXT("SL.Bern56Guest")))continue;
            TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
            for(auto* M:Parts){
                if(!M->GetSkeletalMeshAsset() || !M->GetName().StartsWith(TEXT("VisualMesh")) ||
                   !M->DoesSocketExist(TEXT("pelvis")))continue;
                FVector Site=M->GetComponentLocation()-Facing.Vector()*86.;
                Site.Z=Ground.Z;
                if(!Place(Site))break;
                T.Target=M;Change(ETrial::Aim);break;
            }
            break;
        }
        break;
    case ETrial::Aim:
        if(!T.Target.IsValid()){Change(ETrial::Partner);break;}
        if(Elapsed>.8 && P->GetCharacterMovement()->IsMovingOnGround()){
            T.Standing=T.Target->GetSocketLocation(TEXT("pelvis")).Z;
            UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL aim range=%.1f pelvis=%.1f"),
                FVector::Dist2D(P->GetActorLocation(),T.Target->GetComponentLocation()),T.Standing);
            Key(EKeys::LeftMouseButton,T.Mouse,true);Change(ETrial::Strike);
        }
        break;
    case ETrial::Strike:
        if(Elapsed>.18)Photo(TEXT("03_Schlag"));
        if(Elapsed>.65){
            Key(EKeys::LeftMouseButton,T.Mouse,true);Change(ETrial::Verify);
        }
        break;
    case ETrial::Verify:
        if(Elapsed>.98)Photo(TEXT("04_Sturz"));
        if(Elapsed>2.05)Photo(TEXT("05_Boden"));
        if(Elapsed>2.7)Change(ETrial::Save);
        break;
    case ETrial::Save:{
        int Saved=0;
        for(const auto& File:T.Images)if(IFileManager::Get().FileSize(*File)>0)++Saved;
        if((FScreenshotRequest::IsScreenshotRequested() || Saved<T.Images.Num()) && Elapsed<5.)break;
        const bool Passed=T.Sliding && T.Rolling && T.Reacted && T.Down && Saved==5;
        UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL done result=%s slide=%d roll=%d reacted=%d down=%d pelvis_drop=%.1f images=%d/5"),
            Passed?TEXT("PASS"):TEXT("FAIL"),int(T.Sliding),int(T.Rolling),int(T.Reacted),int(T.Down),T.Drop,Saved);
        Change(ETrial::Done);break;
    }
    case ETrial::Done:break;
    }
#endif
}
