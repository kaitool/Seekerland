// Included in SLPlaces for non-shipping builds. Only the explicit local test
// process receives simulated keys. The normal Tram::Update handles each one.
void CabinTrial(ASLRunner* P,APlayerController* PC,UWorld* World)
{
    static const bool Enabled=FParse::Param(FCommandLine::Get(),TEXT("SLCabinTrial"));
    static const bool BusOnly=FParse::Param(FCommandLine::Get(),TEXT("SLBusOnly"));
    if(!Enabled || !World || World->WorldType!=EWorldType::Game || World->GetNetMode()!=NM_Standalone ||
       !P || !PC || !PC->IsLocalController() || PC->GetPawn()!=P)return;
    enum class EStage { Find, Ground, Board, Standing, Sit, Seated, Turn, Window, Rise, Upright, Finish, Done };
    struct FTrial {
        TWeakObjectPtr<ASLRunner> Owner;
        TWeakPtr<SLBernStreet::FTramRun> Service;
        EStage Stage=EStage::Find;
        double Start=0.,Since=0.,Probe=0.,BeforeTurn=0.,Requested=0.;
        int Stop=INDEX_NONE,Images=0;
        FKey Held;
        FString Directory,Pending;
    };
    static FTrial Test;
    const double Now=World->GetTimeSeconds();
    if(Test.Owner.Get()!=P){
        Test=FTrial();
        Test.Owner=P;
        Test.Start=Test.Since=Now;
        Test.Directory=FPaths::Combine(FPaths::ScreenShotDir(),TEXT("CabinTrial"),FGuid::NewGuid().ToString(EGuidFormats::Digits));
        IFileManager::Get().MakeDirectory(*Test.Directory,true);
        UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL start dir=%s"),*FPaths::ConvertRelativePathToFull(Test.Directory));
    }
    if(Test.Stage==EStage::Done)return;
    auto Change=[&](EStage Next){Test.Stage=Next;Test.Since=Now;};
    auto Finish=[&](const TCHAR* Reason){
        UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL done result=%s stage=%d images=%d seconds=%.2f"),
            Reason,int(Test.Stage),Test.Images,Now-Test.Start);
        Change(EStage::Done);
    };
    if(Test.Held.IsValid()){
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(Test.Held,IE_Released,0.f));
        Test.Held=FKey();
    }
    auto Press=[&](const FKey& Key,EStage Next){
        Test.Held=Key;
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(Key,IE_Pressed,1.f));
        UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL key=%s time=%.2f"),*Key.ToString(),Now);
        Change(Next);
    };
    if(Now-Test.Start>85.){Finish(TEXT("timeout"));return;}
    if(!Test.Pending.IsEmpty()){
        if(!FScreenshotRequest::IsScreenshotRequested() && IFileManager::Get().FileSize(*Test.Pending)>0){
            ++Test.Images;
            UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL saved %s"),*Test.Pending);
            Test.Pending.Reset();
        }else{
            if(Now-Test.Requested>8.)Finish(TEXT("missing-image"));
            return;
        }
    }
    const auto& J=Tram::Trip;
    const double Age=Now-Test.Since;
    if(Test.Stage==EStage::Find){
        if(Now<Test.Probe || J.Run || P->bPhone || P->bMap)return;
        Test.Probe=Now+.16;
        const auto& Lines=SLBernStreet::TramLines(World);
        for(int Index:{1,0,2}){
            const auto& Line=Lines.Run[Index];
            // Keep time for one movement tick and the controller input tick
            // before the door stops accepting passengers at 0.85 s.
            if(!Line || (BusOnly && !Line->Bus) || !Line->Car.IsValid() || !Line->AtDoor() || Line->Wait<1.10 ||
               !Line->Platforms.IsValidIndex(Line->Here))continue;
            const auto& Frame=Line->Platforms[Line->Here];
            if(!SLRegion::Focus(World,Frame.Pad))continue;
            TOptional<FVector> Ready(Frame.Pad);
            // Visit uses the atlas floor, door-crossing and capsule checks.
            for(double Shift:{0.,-76.,76.})for(double Offset:{0.,-25.,27.}){
                const FStop Start{Frame.Pad+Frame.Along*Shift+Frame.Out*Offset,
                    (-Frame.Out).Rotation().Yaw,Line->Name(Line->Here),-3.};
                if(!Visit(World,PC,P,0,&Start,&Ready))continue;
                Test.Service=Line;
                Test.Stop=Line->Here;
                UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL platform line=%d stop=%d remaining=%.2f"),
                    Line->Number(),Test.Stop,Line->Wait);
                Change(EStage::Ground);
                return;
            }
        }
        return;
    }
    const auto Line=Test.Service.Pin();
    if(Test.Stage==EStage::Ground){
        if(!Line || Line->Here!=Test.Stop || !Line->AtDoor()){Change(EStage::Find);return;}
        if(P->GetCharacterMovement()->IsMovingOnGround())Press(EKeys::T,EStage::Board);
        return;
    }
    if(Test.Stage==EStage::Board){
        if(J.Run)Change(EStage::Standing);
        else if(Age>1. && J.Queue==INDEX_NONE)Change(EStage::Find);
        return;
    }
    if(!Line || J.Run!=Line || J.Rider.Get()!=P || !J.View.IsValid() || PC->GetViewTarget()!=J.View.Get()){
        Finish(TEXT("camera-lost"));return;
    }
    if(Age>14. && Test.Stage!=EStage::Standing){Finish(TEXT("state-timeout"));return;}
    auto Capture=[&](const TCHAR* Name,EStage Next){
        if(FScreenshotRequest::IsScreenshotRequested())return;
        Test.Pending=FPaths::Combine(Test.Directory,FString::Printf(TEXT("line%d_%s.png"),Line->Number(),Name));
        Test.Requested=Now;
        UE_LOG(LogTemp,Display,TEXT("SL_CABIN_TRIAL capture=%s line=%d speed=%.1f seated=%d alpha=%.2f yaw=%.1f pitch=%.1f eye=%s"),
            Name,Line->Number(),Line->LastSpeed,int(J.Sitting),J.SeatAlpha,J.LensYaw,J.LensPitch,
            *J.View->GetRootComponent()->GetRelativeLocation().ToString());
        FScreenshotRequest::RequestScreenshot(Test.Pending,false,false,false,FIntRect(),true);
        Change(Next);
    };
    switch(Test.Stage){
    case EStage::Standing:
        if(Age>.4 && Line->Here==INDEX_NONE && FMath::Abs(Line->LastSpeed)>30.)
            Capture(TEXT("01_standing"),EStage::Sit);
        break;
    case EStage::Sit: Press(EKeys::E,EStage::Seated);break;
    case EStage::Seated:
        if(J.Sitting && J.SeatEnd==0. && J.SeatAlpha>.99 && Age>1.1)Capture(TEXT("02_seated"),EStage::Turn);
        break;
    case EStage::Turn: Test.BeforeTurn=J.Window;Press(EKeys::C,EStage::Window);break;
    case EStage::Window:
        if(J.Sitting && J.Window!=Test.BeforeTurn && J.ShiftTime>=1. && Age>.8)
            Capture(TEXT("03_window"),EStage::Rise);
        break;
    case EStage::Rise: Press(EKeys::E,EStage::Upright);break;
    case EStage::Upright:
        if(!J.Sitting && J.SeatAlpha<.01 && J.ShiftTime>=1. && Age>1.1)
            Capture(TEXT("04_upright"),EStage::Finish);
        break;
    case EStage::Finish: Finish(TEXT("PASS"));break;
    default: break;
    }
}
