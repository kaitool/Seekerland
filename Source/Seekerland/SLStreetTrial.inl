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
        TWeakObjectPtr<ACameraActor> Camera;
        TWeakObjectPtr<AActor> Prop;
        FVector Nose=FVector::ZeroVector, Head=FVector::ZeroVector;
        double Damage=0., HeadShift=0.;
        int32 Panel=0;
        ETrial Step=ETrial::Arrive;
        FString Directory;
        TArray<FString> Images;
        double Since=0., Start=0., Retry=0., Standing=0., Drop=0., RiseAt=0.;
        bool X=false,G=false,Mouse=false,Sliding=false,Rolling=false,Reacted=false,Down=false;
        TWeakObjectPtr<APlayerController> LookLock;
        int32 CheckedViews=0;
        bool FramingOK=true;
        void ReleaseLook(){
            if(auto* Viewer=LookLock.Get())Viewer->SetIgnoreLookInput(false);
            LookLock.Reset();
        }
    };
    static FTrial T;
    const double Now=World->GetTimeSeconds();
    static const bool ImpactOnly=FParse::Param(FCommandLine::Get(),TEXT("SLImpactOnly"));
    if(T.Level.Get()!=World){
        T.ReleaseLook();
        T=FTrial();
        T.Level=World; T.Start=T.Since=Now;
        T.Directory=FPaths::Combine(FPaths::ScreenShotDir(),TEXT("StreetTrial"),FGuid::NewGuid().ToString(EGuidFormats::Digits));
        IFileManager::Get().MakeDirectory(*T.Directory,true);
        if(ImpactOnly){ UE_LOG(LogTemp,Display,TEXT("SL_IMPACT_TRIAL begin directory=%s"),*T.Directory); }
        else { UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL begin directory=%s"),*T.Directory); }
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
        if(!ImpactOnly && (T.Step==ETrial::Strike || T.Step==ETrial::Verify)){
            FVector Eye;FRotator Look;
            PC->GetPlayerViewPoint(Eye,Look);
            Look.Normalize();
            const FRotator Input=PC->GetControlRotation().GetNormalized();
            int32 Width=0,Height=0;
            PC->GetViewportSize(Width,Height);
            FVector2D Screen(-1.,-1.);
            const FVector Offset=Eye-P->GetActorLocation();
            const double Side=FMath::Abs(Offset|FRotator(0,Input.Yaw+90.,0).Vector());
            const bool Strike=T.Step==ETrial::Strike;
            auto Visible=[&](FName Bone,uint32* Blocker=nullptr){
                if(!T.Target.IsValid() || !T.Target->DoesSocketExist(Bone))return false;
                const FVector End=T.Target->GetSocketLocation(Bone);
                FVector2D Pixel;
                if(!PC->ProjectWorldLocationToScreen(End,Pixel,true) ||
                   Pixel.X<=0. || Pixel.Y<=0. || Pixel.X>=Width || Pixel.Y>=Height)return false;
                // The local character has no camera collision on its own mesh.
                // Exclude views looking straight through the body as well as scenery.
                const FVector Ray=End-Eye;
                if(Ray.SizeSquared2D()<1.)return false;
                const double U=FMath::Clamp(-(Offset.X*Ray.X+Offset.Y*Ray.Y)/Ray.SizeSquared2D(),0.,1.);
                const FVector Near=Offset+Ray*U;
                if(Near.SizeSquared2D()<FMath::Square(16.) && FMath::Abs(Near.Z)<91.)return false;
                FCollisionQueryParams Query(NAME_None,false,P);
                Query.AddIgnoredActor(T.Target->GetOwner());
                if(World->LineTraceTestByChannel(Eye,End,ECC_Visibility,Query))return false;
                if(Strike)return true;
                // Residents have collision disabled. Their pose, unlike the
                // actor origin, follows a lean or fall across the sight line.
                for(const auto& Item:SLLanes::Ride::Session(World).Walkers){
                    auto* Other=Item.Body.Get();
                    if(!Other || Other==P || Other==T.Target->GetOwner() || Other->IsHidden() || PC->HiddenActors.Contains(Other) ||
                       FMath::PointDistToSegmentSquared(Other->GetActorLocation(),Eye,End)>250.*250.)continue;
                    TInlineComponentArray<USkeletalMeshComponent*> Parts(Other);
                    for(auto* M:Parts){
                        if(!M->GetSkeletalMeshAsset() || !M->GetName().StartsWith(TEXT("VisualMesh")))continue;
                        const FVector Hip=M->DoesSocketExist(TEXT("pelvis"))?
                            M->GetSocketLocation(TEXT("pelvis")):M->GetComponentLocation()+FVector(0,0,90);
                        const FVector Neck=M->DoesSocketExist(TEXT("neck_01"))?
                            M->GetSocketLocation(TEXT("neck_01")):Hip+FVector(0,0,58);
                        if(((Hip-Eye)|Ray)<=0. && ((Neck-Eye)|Ray)<=0.)continue;
                        if(((Hip-End)|Ray)>=0. && ((Neck-End)|Ray)>=0.)continue;
                        FVector OnRay,OnBody;
                        FMath::SegmentDistToSegmentSafe(Eye,End,Hip,Neck,OnRay,OnBody);
                        if(FVector::DistSquared(OnRay,OnBody)>FMath::Square(25.))continue;
                        if(Blocker)*Blocker=Other->GetUniqueID();
                        return false;
                    }
                }
                return true;
            };
            uint32 HipBlocker=0,ChestBlocker=0;
            const bool HipClear=!Strike && Visible(TEXT("pelvis"),&HipBlocker);
            const bool ChestClear=Visible(TEXT("spine_03"),&ChestBlocker);
            const bool BodyClear=Strike?(ChestClear || Visible(TEXT("head"))):(HipClear && ChestClear);
            const bool InFrame=T.Target.IsValid() && PC->GetViewTarget()==P &&
                PC->ProjectWorldLocationToScreen(T.Target->GetSocketLocation(TEXT("pelvis")),Screen,true) &&
                Screen.X>0. && Screen.Y>0. && Screen.X<Width && Screen.Y<Height &&
                (!Strike || Side>=70.) && BodyClear &&
                FMath::Abs(FRotator::NormalizeAxis(Look.Yaw-Input.Yaw))<3. &&
                FMath::Abs(FRotator::NormalizeAxis(Input.Yaw+20.64489))<2. &&
                FMath::Abs(Input.Pitch+8.)<2. && Look.Pitch>=-31. && Look.Pitch<=-5.;
            ++T.CheckedViews;T.FramingOK&=InFrame;
            UE_LOG(LogTemp,Display,TEXT("SL_STREET_VIEW photo=%s ok=%d input=%.1f,%.1f lens=%.1f,%.1f pelvis=%.0f,%.0f side=%.1f hip_clear=%d chest_clear=%d hip_blocker=%u chest_blocker=%u"),
                Label,int(InFrame),Input.Yaw,Input.Pitch,Look.Yaw,Look.Pitch,Screen.X,Screen.Y,Side,
                Strike?-1:int(HipClear),int(ChestClear),HipBlocker,ChestBlocker);
        }
        T.Images.Add(Shot);
        FScreenshotRequest::RequestScreenshot(Shot,false,false,false,FIntRect(),true);
        if(ImpactOnly){ UE_LOG(LogTemp,Display,TEXT("SL_IMPACT_TRIAL photo=%s t=%.2f"),*Shot,Now-T.Start); }
        else { UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL photo=%s t=%.2f"),*Shot,Now-T.Start); }
    };
    const double Elapsed=Now-T.Since;
    // Release taps on the next frame. X is held until slide entry.
    Key(EKeys::G,T.G,false);
    Key(EKeys::LeftMouseButton,T.Mouse,false);
    if(Now-T.Start>36. && T.Step!=ETrial::Save){
        if(ImpactOnly){ UE_LOG(LogTemp,Display,TEXT("SL_IMPACT_TRIAL timeout stage=%d"),int32(T.Step)); }
        else { UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL timeout stage=%d"),int32(T.Step)); }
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
            if(ImpactOnly && M->DoesSocketExist(TEXT("head")))
                T.HeadShift=FMath::Max(T.HeadShift,FVector::Dist(T.Head,M->GetSocketLocation(TEXT("head"))));
            if(M->GetOwner() && M->GetOwner()->ActorHasTag(TEXT("SL.React")))T.Reacted=true;
            if(T.Reacted && Loss>48.)T.Down=true;
        }
    }
    if(ImpactOnly){
        using namespace SLLanes::Ride;
        if(T.Step==ETrial::Arrive){
            if(Place(Ground))Change(ETrial::Settle);
            return;
        }
        if(T.Step==ETrial::Settle && Elapsed>3.){
            // Closed test strip on the platform, away from live traffic.
            // Clone the mesh and driving dimensions, never move a real car
            // out of its lane or take control of the player's vehicle.
            auto& Live=Session(World);
            if(!Live.PedestrianImpact)return;
            for(const auto& Item:Live.Walkers){
                auto* A=Item.Body.Get();
                if(!A || A->IsHidden() || !A->ActorHasTag(TEXT("SL.Bern56")))continue;
                TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                for(auto* M:Parts)if(M->GetName().StartsWith(TEXT("VisualMesh")) &&
                        M->GetSingleNodeInstance() && M->DoesSocketExist(TEXT("pelvis")))T.Target=M;
                if(!T.Target.IsValid())return;
                for(const auto& Source:Live.Vehicles){
                    if(Source.Bike || !Source.Object.IsValid() || Source.Damage>0. || Source.Half.X>240.)continue;
                    auto* Original=Source.Object->FindComponentByClass<UStaticMeshComponent>();
                    if(!Original || !Original->GetStaticMesh())continue;
                    const FVector Mark=A->GetActorLocation();
                    const double Sign=((Mark-Ground)|Facing.Vector())<1000.?-1.:1.;
                    const FVector Along=Facing.Vector()*Sign;
                    const FVector Right=FVector::UpVector^Facing.Vector();
                    FVector Start=Mark-Along*(Source.Half.X+62.)-Right*57.;
                    Start.Z=Ground.Z;
                    FRotator Angle=Along.Rotation();
                    FCollisionQueryParams Q(NAME_None,false,P);
                    FVehicle Vehicle=Source;
                    if(!SurfacePose(World,Vehicle,Start,Angle,Q,18.) ||
                       !Clear(World,Vehicle,Start,Start,Angle,Q))return;
                    FActorSpawnParameters Params;
                    Params.ObjectFlags|=RF_Transient;
                    auto* Prop=World->SpawnActor<AActor>(Start,Angle,Params);
                    if(!Prop)return;
                    T.Prop=Prop;
                    auto* Base=NewObject<USceneComponent>(Prop);
                    Prop->AddInstanceComponent(Base);Prop->SetRootComponent(Base);Base->RegisterComponent();
                    Prop->SetActorLocationAndRotation(Start,Angle);
                    auto* Visual=NewObject<UStaticMeshComponent>(Prop);
                    Prop->AddInstanceComponent(Visual);Visual->SetupAttachment(Base);
                    Visual->SetMobility(EComponentMobility::Movable);
                    Visual->SetStaticMesh(Original->GetStaticMesh());
                    Visual->SetRelativeTransform(Original->GetRelativeTransform());
                    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);Visual->RegisterComponent();
                    Vehicle.Object=Prop;
                    FSession Sim;
                    Sim.Walkers=Live.Walkers;Sim.Traffic=Live.Traffic;Sim.Speed=1030.;
                    T.Standing=T.Target->GetSocketLocation(TEXT("pelvis")).Z;
                    T.Head=T.Target->GetSocketLocation(TEXT("head"));
                    // Real suspension, sweep, walker clipping and impact dispatch.
                    for(int K=0;K<4 && Sim.Speed>1.;++K)
                        Step(Sim,Vehicle,World,P,1./60.,1.,0.,false,1.);
                    T.Damage=Vehicle.Damage;T.Panel=Vehicle.Scuffs;
                    T.Nose=Prop->GetActorLocation()+Along*(Vehicle.Half.X-5.)+Right*22.+FVector(0,0,64);
                    const FVector Aim=Mark+FVector(0,0,76.-(Mark.Z-Ground.Z));
                    const FVector Eye=Aim+Along*250.+Right*362.+FVector(0,0,77.);
                    T.Camera=World->SpawnActor<ACameraActor>(Eye,(Aim-Eye).Rotation(),Params);
                    if(T.Camera.IsValid()){
                        T.Camera->GetCameraComponent()->SetFieldOfView(70.f);
                        PC->SetViewTarget(T.Camera.Get());
                    }
                    UE_LOG(LogTemp,Display,TEXT("SL_IMPACT_TRIAL speed=%.1f damage=%.3f panel=%d"),
                        Sim.Speed,T.Damage,T.Panel);
                    Change(ETrial::Verify);return;
                }
            }
        }else if(T.Step==ETrial::Verify){
            if(Elapsed>.26)Photo(TEXT("01_Impact"));
            if(Elapsed>1.25)Photo(TEXT("02_Reaktion"));
            if(Elapsed>1.78 && T.Camera.IsValid() && T.Prop.IsValid()){
                const FVector Aim=T.Nose;
                const FVector Eye=Aim+T.Prop->GetActorForwardVector()*201.+
                    (FVector::UpVector^Facing.Vector())*127.+FVector(0,0,38.);
                T.Camera->SetActorLocationAndRotation(Eye,(Aim-Eye).Rotation());
            }
            if(Elapsed>2.1)Photo(TEXT("03_Schaden"));
            if(Elapsed>2.7)Change(ETrial::Save);
        }else if(T.Step==ETrial::Save){
            int Saved=0;
            for(const auto& File:T.Images)if(IFileManager::Get().FileSize(*File)>0)++Saved;
            if((FScreenshotRequest::IsScreenshotRequested() || Saved<T.Images.Num()) && Elapsed<5.)return;
            const bool Framed=T.Camera.IsValid() && PC->GetViewTarget()==T.Camera.Get();
            if(T.Camera.IsValid()){PC->SetViewTarget(P);T.Camera->Destroy();}
            if(T.Prop.IsValid())T.Prop->Destroy();
            const bool Passed=Framed && T.Reacted && (T.Down || T.HeadShift>12.) && T.Damage>0. && T.Panel!=0 && Saved==3;
            UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL done impact=%s damage=%.3f panel=%d reacted=%d down=%d pelvis_drop=%.1f head_shift=%.1f images=%d/3"),
                Passed?TEXT("PASS"):TEXT("FAIL"),T.Damage,T.Panel,int(T.Reacted),int(T.Down),T.Drop,T.HeadShift,Saved);
            Change(ETrial::Done);
        }
        return;
    }
    switch(T.Step){
    case ETrial::Arrive:
        if(Place(Ground)){
            // Only this test instance. Keep the normal punch binding and never
            // clear another owner's input lock when the trial times out.
            PC->SetIgnoreLookInput(true);T.LookLock=PC;
            Change(ETrial::Settle);
        }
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
        // The simulated press reaches the player on the next tick. A blocking
        // readback during the 213 ms windup can skip the entire contact window
        // and capture the shoulder camera mid-transition. Photograph the first
        // reaction, or record a miss before the second click regardless.
        if(T.Reacted || Elapsed>.46)Photo(TEXT("03_Schlag"));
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
        T.ReleaseLook();
        const bool Framed=T.FramingOK && T.CheckedViews==3;
        const bool Passed=T.Sliding && T.Rolling && T.Reacted && T.Down && Saved==5 && Framed;
        UE_LOG(LogTemp,Display,TEXT("SL_STREET_TRIAL done result=%s slide=%d roll=%d reacted=%d down=%d pelvis_drop=%.1f images=%d/5 framed=%d"),
            Passed?TEXT("PASS"):TEXT("FAIL"),int(T.Sliding),int(T.Rolling),int(T.Reacted),int(T.Down),T.Drop,Saved,int(Framed));
        Change(ETrial::Done);break;
    }
    case ETrial::Done:break;
    }
#endif
}
