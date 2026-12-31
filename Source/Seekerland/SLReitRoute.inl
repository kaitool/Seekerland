// Included in SLPlaces. Only the opt-in standalone Development run can control a pawn.
// This state is discarded when its owning pawn changes. No editor or network automation.
struct FReitWalk
{
    enum class EStep { Arrive, Settle, Camera, Expose, Save, Station, Walk, Finish, Done };
    EStep Step=EStep::Arrive;
    TWeakObjectPtr<ASLRunner> Owner;
    TWeakObjectPtr<APlayerController> Viewer;
    TWeakObjectPtr<ACameraActor> Tripod;
    TArray<TWeakObjectPtr<AActor>> Masked;
    FString Directory,Shot;
    double Since=0.,Start=0.,Best=1.e9,Progress=0.,Travel=0.,LastTime=0.,Air=0.;
    FVector Previous=FVector::ZeroVector;
    int FrameCount=0,ViewIndex=0,Waypoint=0,Images=0,Frames=0;
    bool WasHidden=false,UsingTripod=false,Passed=false;
    int LastPlace=INDEX_NONE;
    TArray<float> DeltaMS;
    double SampleTime=0.;
    struct FFrame
    {
        const TCHAR* Label;
        FVector Eye,Target;
        float Fov;
        int Place=INDEX_NONE;
    };

    static int Destination(){
        for(int I=0;I<int(UE_ARRAY_COUNT(Stops));++I)
            if(FCString::Strcmp(Stops[I].Name,TEXT("Reitschule"))==0)return I;
        return INDEX_NONE;
    }
    void Change(EStep To,double Now){Step=To;Since=Now;FrameCount=0;}
    // The detached camera bypasses ASLRunner::CalcCamera. Mask the driver and
    // its child actors (including the MetaHuman meshes and grooms) only for
    // this viewport. Leave actor visibility, collision and selfie capture alone.
    void MaskPlayer(ASLRunner* P,APlayerController* PC)
    {
        TArray<AActor*> Actors;
        P->GetAllChildActors(Actors,true);
        Actors.Add(P);
        for(AActor* Actor:Actors){
            if(!IsValid(Actor) || PC->HiddenActors.Contains(Actor))continue;
            PC->HiddenActors.Add(Actor);
            Masked.Emplace(Actor);
        }
    }
    void Restore()
    {
        if(!UsingTripod)return;
        ASLRunner* P=Owner.Get();
        if(auto* PC=Viewer.Get()){
            for(const auto& Actor:Masked)
                if(Actor.IsValid())PC->HiddenActors.RemoveSingle(Actor.Get());
            if(Tripod.IsValid() && PC->GetViewTarget()==Tripod.Get()){
                if(P && PC->GetPawn()==P)PC->SetViewTarget(P);
                else if(APawn* NewPawn=PC->GetPawn())PC->SetViewTarget(NewPawn);
            }
        }
        Masked.Reset();
        if(Tripod.IsValid())Tripod->Destroy();
        Tripod.Reset();
        if(P)P->bHideFieldHud=WasHidden;
        UsingTripod=false;
    }
    void Cancel()
    {
        Restore();
        Step=EStep::Done;
    }
    static FVector FromHall(FVector Q){
        const FVector Right=FVector(731,-682,0).GetSafeNormal();
        return SLBernStreet::FBuilder::HallOrigin()+Right*Q.X+FVector(-Right.Y,Right.X,0)*Q.Y+FVector::UpVector*Q.Z;
    }
    bool SetCamera(UWorld* W,APlayerController* PC,const FFrame& ShotView)
    {
        const bool Local=ShotView.Place==INDEX_NONE;
        const FVector Origin=Local?FromHall(ShotView.Eye):ShotView.Eye;
        const FRotator Look=((Local?FromHall(ShotView.Target):ShotView.Target)-Origin).Rotation();
        if(!Tripod.IsValid()){
            FActorSpawnParameters Params;
            Params.ObjectFlags|=RF_Transient;
            Params.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            Tripod=W->SpawnActor<ACameraActor>(Origin,Look,Params);
        }
        if(!Tripod.IsValid())return false;
        Tripod->SetActorLocationAndRotation(Origin,Look);
        auto* Lens=Tripod->GetCameraComponent();
        if(const ASLRunner* Player=Owner.Get(); Player && Player->View){
            Lens->PostProcessSettings=Player->View->PostProcessSettings;
            Lens->PostProcessBlendWeight=Player->View->PostProcessBlendWeight;
        }
        Lens->SetConstraintAspectRatio(false);
        Lens->SetFieldOfView(ShotView.Fov);
        MaskPlayer(Owner.Get(),PC);
        PC->SetViewTarget(Tripod.Get());
        if(PC->PlayerCameraManager)PC->PlayerCameraManager->SetGameCameraCutThisFrame();
        return true;
    }

    void Result(ASLRunner* P,const TCHAR* Why,bool Success,double Now)
    {
        Passed=Success;
        if(DeltaMS.Num()>0){
            DeltaMS.Sort();
            int LongFrames=0;
            for(float Millis:DeltaMS)if(Millis>50.f)++LongFrames;
            UE_LOG(LogTemp,Display,TEXT("SL_WALK_TIME n=%d median_ms=%.2f p95_ms=%.2f max_ms=%.2f over_50ms=%d"),
                DeltaMS.Num(),DeltaMS[(DeltaMS.Num()-1)/2],DeltaMS[FMath::CeilToInt32(.95*DeltaMS.Num())-1],
                DeltaMS.Last(),LongFrames);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_REIT_ROUTE result=%s reason=%s waypoint=%d distance_m=%.2f seconds=%.2f frames=%d position=%s images=%d"),
            Success?TEXT("PASS"):TEXT("FAIL"),Why,Waypoint,Travel*.01,Now-Start,Frames,*P->GetActorLocation().ToString(),Images);
        P->GetCharacterMovement()->StopMovementImmediately();
        Change(EStep::Finish,Now);
    }

    // All waypoints between the station and the gate use character input, the
    // normal floor solver and collision. Never heal a broken leg by teleporting.
    void Drive(UWorld* W,ASLRunner* P,APlayerController* PC,double Now)
    {
        const auto& Route=ReitPath;
        const FVector Pos=P->GetActorLocation();
        const double Dt=FMath::Max(0.,Now-LastTime),Delta=FVector::Dist2D(Pos,Previous);
        const double TickTime=FPlatformTime::Seconds();
        if(SampleTime>0.){
            const float WallMs=float((TickTime-SampleTime)*1000.);
            DeltaMS.Add(WallMs);
            if(WallMs>50.f)UE_LOG(LogTemp,Display,TEXT("SL_WALK_SLOW target=%d m=%.1f ms=%.2f x=%.0f y=%.0f z=%.0f game_ms=%.2f render_ms=%.2f rhi_ms=%.2f"),
                Waypoint,Travel*.01,WallMs,Pos.X,Pos.Y,Pos.Z,FPlatformTime::ToMilliseconds(GGameThreadTime),
                FPlatformTime::ToMilliseconds(GRenderThreadTime),FPlatformTime::ToMilliseconds(GRHIThreadTime));
        }
        SampleTime=TickTime;
        LastTime=Now;Previous=Pos;++Frames;
        if(Delta>FMath::Max(145.,Dt*920.+65.) || Pos.Z<3200. || Pos.Y< -68900. || P->bInRiver){
            Result(P,TEXT("unexpected-position"),false,Now);return;
        }
        Air=P->GetCharacterMovement()->IsMovingOnGround()?0.:Air+Dt;
        if(Air>1.2 || Now-Start>195.){Result(P,Air>1.2?TEXT("airborne"):TEXT("timeout"),false,Now);return;}
        Travel+=Delta;
        const FVector2D Here(Pos.X,Pos.Y);
        const FVector2D D=FVector2D(Route[Waypoint])-Here;
        const double Distance=D.Size();
        if(Distance<88.){
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_POINT i=%d x=%.1f y=%.1f z=%.1f m=%.1f"),Waypoint,Pos.X,Pos.Y,Pos.Z,Travel*.01);
            ++Waypoint;Best=1.e9;Progress=Now;
            if(Waypoint==int(UE_ARRAY_COUNT(ReitPath))){
                const bool Valid=Travel>49000. && P->GetCharacterMovement()->IsMovingOnGround() &&
                    FVector::Dist2D(Pos,Stops[Destination()].Ground)<115.;
                Result(P,TEXT("gate"),Valid,Now);
            }
            return;
        }
        if(Distance+18.<Best){Best=Distance;Progress=Now;}
        if(Now-Progress>7.5){Result(P,TEXT("blocked"),false,Now);return;}
        FVector Dir=FVector(D.X,D.Y,0).GetSafeNormal2D();
        // Probe at chest height, excluding the runner. Avoid posts and waiting
        // pedestrians without changing collision flags or skipping a target.
        FCollisionQueryParams Query(NAME_None,false,P);
        const FCollisionShape Shape=FCollisionShape::MakeCapsule(P->GetCapsuleComponent()->GetScaledCapsuleRadius()+3.f,46.f);
        auto Clear=[&](FVector Way){
            FHitResult H;
            return !W->SweepSingleByChannel(H,Pos+FVector(0,0,11),Pos+FVector(0,0,11)+Way*FMath::Min(171.,Distance),
                    FQuat::Identity,ECC_Pawn,Shape,Query);
        };
        if(!Clear(Dir)){
            for(double Angle:{29.,-29.,54.,-54.,77.,-77.,92.,-92.}){
                const FVector Try=Dir.RotateAngleAxis(Angle,FVector::UpVector);
                if(Clear(Try)){Dir=Try;break;}
            }
        }
        PC->SetControlRotation(FRotator(-11,Dir.Rotation().Yaw,0));
        P->AddMovementInput(Dir,Distance<210.?.26f:.65f);
    }

    bool Tick(ASLRunner* P,APlayerController* PC,UWorld* W)
    {
        const double Now=W->GetTimeSeconds();
        static const bool WalkOnly=FParse::Param(FCommandLine::Get(),TEXT("SLReitWalkOnly"));
        if(Owner.Get()!=P || Viewer.Get()!=PC){
            Restore();
            *this=FReitWalk();
            Owner=P;Viewer=PC;Since=Now;
        }
        if(Step==EStep::Done){
            // Optional development tour. No restarts during normal play or a ride.
            if((!WalkOnly && !FParse::Param(FCommandLine::Get(),TEXT("SLReitTest"))) ||
               !PC->IsInputKeyDown(EKeys::Z) || !PC->WasInputKeyJustPressed(EKeys::BackSpace) ||
               P->bPhone || P->bMap || P->bSeated || P->bInRiver || P->ActorHasTag(FName(TEXT("SLMounted"))))
                return false;
            *this=FReitWalk();
            Owner=P; Viewer=PC; Since=Now;
            P->ClientNotice(TEXT("Testlauf startet erneut   ·   WASD zum Übernehmen"));
            return true;
        }
        if(PC->WasInputKeyJustPressed(EKeys::BackSpace) || PC->IsInputKeyDown(EKeys::W) ||
           PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::D) || P->bPhone){
            Cancel();
            P->ClientNotice(TEXT("Freies Spiel   ·   Z + Rückschritt startet den Testlauf erneut"));
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_CANCEL manual input"));
            return false;
        }
        // World-frame stops request a real cell focus before the camera is set.
        static const FFrame Views[]={
            {TEXT("Vorplatz"),{-2030,3860,187},{-1520,2110,553},112.f},
            {TEXT("Innenhof"),{-1771,86,164},{-1990,-2280,274},91.f},
            {TEXT("GrosseHalle"),{357,965,167},{-76,-1430,528},88.f},
            {TEXT("Skatepark"),{-2747,5880,172},{-4496,5851,174},95.f},
            {TEXT("Schweizerhof"),{-85668,-23650,4484},{-83251,-24248,5360},101.f,113},
            {TEXT("Hotelhalle"),{-82745,-24376,4268},{-81976,-24564,4276},96.f,113},
            {TEXT("Landoltstrasse24"),{-90118,113289,2114},{-91439,113616,2384},89.f,114},
            {TEXT("Sulgenau"),{-122616,65963,2241},{-120640,66385,2809},94.f,107},
            {TEXT("Baerengraben"),{60295,-17884,2328},{59581,-16474,1792},97.f,47},
            {TEXT("Baerenlift"),{52600,-5200,460},{55000,-6660,475},90.f,33},
            {TEXT("Aare"),{54502,-12231,180},{49600,-11033,-312},87.f,33},
            {TEXT("Dampfzentrale"),{-54890,68860,626},{-56680,66720,746},86.f,100},
            {TEXT("Welle"),{-128757,-19824,4696},{-129720,-19479,4736},93.f,17},
            {TEXT("KanteD"),{-87740,-12546,4396},{-88446,-12436,4512},63.f,19},
            {TEXT("FranzoesischeKirche"),{-45104,-25722,4210},{-43490,-27288,4810},88.f,115},
            {TEXT("UniWest"),{-105000,-40300,6244},{-105265,-41047,6716},106.f,116},
            {TEXT("Muristalden"),{60974,-2497,3389},{60206,-1880,3345},88.f,117},
            {TEXT("KaWeDe"),{-34716,122804,1688},{-34593,124219,1870},94.f,118},
            {TEXT("Cafe"),{-120390,66144,2204},{-120345,65688,2184},93.f,107},
            {TEXT("Blumen"),{-120353,66421,2214},{-120268,67169,2188},92.f,107},
            {TEXT("Backstube"),{-89189,-26298,3810},{-88435,-26483,3802},90.f,22},
            {TEXT("ProgrHof"),{-62472,-40523,4067},{-63063,-42901,4815},88.f,119},
            {TEXT("Nydeggkirche"),{38535,-25326,1747},{42977,-25078,2730},85.f,120},
            {TEXT("Monbijou22"),{-117129,23879,3106},{-120077,25376,3900},87.f,121},
            {TEXT("Lichtspiel"),{-69506,69915,466},{-69164,68714,570},90.f,122},
            {TEXT("Brunnhof"),{-187421,24543,2960},{-186296,25004,2970},86.f,123},
            {TEXT("BoulderBad"),{-118470,1854,3857},{-117854,757,4205},92.f,124},
            {TEXT("Hallenfenster"),{-120787,1148,3829},{-120536,47,4222},96.f,124},
            {TEXT("SchulhausKirchenfeld"),{-38550,78098,2122},{-36970,78143,2750},96.f,125},
            {TEXT("VillaStucki"),{-146892,79700,3473},{-144806,81123,3770},87.f,126},
            {TEXT("VillaGarten"),{-142515,82347,3154},{-144025,81238,3701},91.f,126},
            {TEXT("Gaskessel"),{-71550,96320,652},{-71533,92040,641},91.f,127},
            {TEXT("GasKasse"),{-71560,93885,442},{-71674,92709,516},92.f,127},
            {TEXT("GasSkate"),{-72180,94800,650},{-71548,95744,420},93.f,127},
            {TEXT("Petruskirche"),{86208,82462,5652},{88507,84835,6852},96.f,128},
            {TEXT("Brunnadern"),{84812,83859,5602},{85350,84303,5624},96.f,128},
            {TEXT("Tierparkhaus"),{-25047,143090,539},{-23095,142578,775},77.f,129},
            {TEXT("GelateriaAussen"),{-63710,43308,389},{-64713,42768,711},92.f,130},
            {TEXT("GelateriaTheke"),{-65056,43216,492},{-65340,42987,432},83.f,130},
            {TEXT("Wildhain"),{-149350,-31395,4645},{-147882,-30483,5030},82.f,131},
            {TEXT("Ryfflihof"),{-75904,-35782,4091},{-74991,-34411,4460},96.f,132},
            {TEXT("SuederGiebel"),{-180710,88464,4717},{-179370,89268,5169},92.f,133},
            {TEXT("SuederGaststube"),{-179049,89144,4797},{-179388,88530,4724},92.f,133},
            {TEXT("GurtenbahnRampe"),{-41853,206137,7215},{-42990,207825,7534},82.f,134},
            {TEXT("GurtenbahnVorhalle"),{-42623,208351,7512},{-42864,208845,7575},94.f,134},
            {TEXT("Thunstrasse5"),{-11202,35362,3250},{-9994,33816,3570},72.f,135},
            {TEXT("Altenbergsteg"),{-24733,-40269,130},{-25766,-37613,26},80.f,136},
            {TEXT("EichholzEmpfang"),{29682,152758,1025},{28889,151880,990},73.f,137},
            {TEXT("EichholzBistro"),{28072,149310,803},{28026,151065,814},85.f,137},
            // Across the road deck above the railway cutting, looking at the northern gable.
            {TEXT("WabernGiebel"),{-38128,202497,6790},{-38084,203850,7020},74.f,138},
            {TEXT("WabernTreppe"),{-38372,201735,6749},{-39334,201340,6480},82.f,138},
            {TEXT("WabernPerron"),{-41255,200898,6192},{-39344,201392,6453},82.f,138},
            {TEXT("KocherparkLaube"),{-144746,4146,2963},{-144627,5658,2984},73.f,139},
            {TEXT("HeitereFahne"),{-36280,194013,6125},{-36936,195078,6246},86.f,140},
            {TEXT("WildhainNord"),{-155814,-42640,6145},{-154901,-44437,6726},75.f,141},
            {TEXT("GrandPalais"),{-11345,34975,3236},{-11440,32912,3330},76.f,142},
            {TEXT("GrandPalaisInnen"),{-11367,32897,3278},{-10928,32970,3241},94.f,142},
            {TEXT("Kocherbrunnen"),{-146139,1241,3041},{-145970,2264,2841},76.f,143},
            {TEXT("KocherGabel"),{-143341,1741,3021},{-143058,2666,2866},75.f,143},
            {TEXT("WildhainBogen"),{-152286,-38241,5525},{-151603,-37811,5421},81.f,144},
            {TEXT("WildhainHof"),{-149379,-31640,4660},{-148510,-32630,5023},83.f,144},
            {TEXT("Bahnhoefli"),{-162950,117314,5079},{-162789,116069,5594},79.f,145},
            {TEXT("Gaststube"),{-162734,115645,5146},{-162682,115244,5090},79.f,145},
            {TEXT("Kunstmuseum"),{-67650,-48875,3681},{-66500,-50220,4090},76.f,146},
            {TEXT("Ostrampe"),{-65665,-48491,3724},{-66500,-50220,3926},72.f,146},
            {TEXT("Museumskasse"),{-66604,-50098,3820},{-66150,-50629,3820},85.f,146},
            {TEXT("Generationenhaus"),{-93729,-10488,4394},{-94039,-11750,4664},83.f,147},
            {TEXT("Spitalhof"),{-94701,-14471,4373},{-94379,-13144,4614},79.f,147},
            {TEXT("Laeuferbrunnen"),{44507,-32914,534.79},{44993,-33237,555},75.f,148},
            {TEXT("CasaNovo"),{43838,-33917,505.73},{44391,-34666,729},75.f,148},
            {TEXT("Eigerpark"),{-158760,49880,2628},{-158675,50550,2510},78.f,149},
            {TEXT("PostEigerplatz"),{-159250,51720,2605},{-158440,48394,3017},79.f,149},
            {TEXT("Turnhalle"),{-63634,-42474,4090},{-63418,-43197,4212},86.f,119},
            {TEXT("Wintergarten"),{-63748.12,-43132.6,4209},{-64143.27,-43622.68,4164},76.f,119},
            {TEXT("Dreifaltigkeit"),{-91588,13453,3955},{-93147,14802,4654},82.f,150},
            {TEXT("Rosette"),{-91986,13884,3853},{-93147,14802,4422},68.f,150},
            {TEXT("Seitengang"),{-91664,15548,3835},{-92927,16547,3723},76.f,150},
            {TEXT("Blumenkaffee"),{-116691,110351,3220},{-117121,110330,3232},78.f,151},
            {TEXT("WandererInnen"),{-117395,110317,3270},{-117121,110330,3217},92.f,151},
            {TEXT("WandererZeile"),{-115356,109869,3315},{-117300,109910,3729},78.f,151},
            {TEXT("Bellevue"),{-39181,-3300,4359},{-39181,-2011,4590},94.f,152},
            {TEXT("Empfang"),{-39181,-1090,4371},{-39708,-935,4325},84.f,152},
            {TEXT("Lichtdecke"),{-38870,-392,4371},{-39181,34,4531},88.f,152},
            {TEXT("Kaffeehalle"),{8075,5490,253.45},{9653,3875,724},79.f,153},
            {TEXT("Zaehringer"),{8175,5050,251.5},{7634,3493,520},77.f,154},
            {TEXT("Bundesarchiv"),{-35593,69615,2367.46},{-38471,68804,3400},91.f,155},
            {TEXT("Archivportal"),{-37094,69192,2330.38},{-38471,68804,2810},78.f,155},
            {TEXT("Kloesterli"),{58090,-28080,977.95},{57353,-27838,971},81.f,156},
            {TEXT("Weincafe"),{57353,-27838,1006},{56932,-27573,965},86.f,156},
            {TEXT("Landolthof"),{-88553,118134,2071.64},{-91077,119290,2156},81.f,157},
            {TEXT("Garagen"),{-91242,119359,2169.26},{-92118,119297,2111},82.f,157},
            {TEXT("Schifflaube"),{16490,3910,209.9},{17414,2950,380},75.f,158},
            {TEXT("Tychufer"),{15005,4322,223.52},{13430,4511,186},83.f,158},
            {TEXT("KraftwerkMatte"),{37122,1462,308.11},{36041,2080,391},80.f,159},
            {TEXT("Winden"),{34771,1194,235.12},{35319,1937,414},81.f,159},
            {TEXT("Turbinenraum"),{35988,2519,318},{36430,1914,365},87.f,159},
            {TEXT("Zahnklinik"),{-192085,-10545,4515.98},{-191547,-9372,4816},82.f,160},
            {TEXT("Westtreppe"),{-191487,-5349,4072.63},{-190682,-4940,4204},82.f,160},
            {TEXT("Matteschulen"),{28800,-3400,144},{28235,-1722,804},96.f,161},
            {TEXT("MatteKlein"),{23518,-224,184.24},{24322,489,467},89.f,161},
            {TEXT("Spitalgasse34"),{-75152,-15919,4321},{-75366,-16826,4375},80.f,162},
            {TEXT("LadenSpitalgasse"),{-75366,-16826,4348},{-75516,-17562,4318},82.f,162},
            {TEXT("Falkenplatz"),{-123559,-48918,6310},{-124965,-47825,6658},82.f,163},
            {TEXT("Falkenburg"),{-124287,-47861,6307},{-124574,-47606,6325},89.f,163},
            {TEXT("UniKiosk"),{-122264,-47599,6327},{-121609,-48168,6306},76.f,163},
            {TEXT("UniBus"),{-123233,-46723,6323},{-123527,-46326,6282},83.f,163},
            {TEXT("Mattesport"),{22364,-1955,232},{24484,-3715,208},84.f,164},
            {TEXT("HalleMatte"),{26506,-2138,177},{25829,-3137,439},72.f,164},
            {TEXT("Brunngasse"),{-23401,-25636,3845},{-23602,-26221,3945},90.f,165},
            {TEXT("Brunnlaube"),{-24206,-25922,3870},{-23006,-26407,3848},80.f,165},
            {TEXT("Gymnasium"),{-13539,69510,3071},{-13951,67339,3950},83.f,166},
            {TEXT("KinoRex"),{-97917,-1071,4259},{-96239,-1488,4401},71.f,167},
            {TEXT("RexVorhalle"),{-96239,-1488,4271},{-95398,-1697,4322},88.f,167},
            {TEXT("RexEmpore"),{-94763,-1855,4622},{-95973,-1553,4284},81.f,167},
            {TEXT("Buchhandlung"),{-10634,-9923,3801},{-10662,-8893,3947},80.f,168},
            {TEXT("Lesetisch"),{-10763,-8385,3896},{-10798,-9232,3869},84.f,168},
            {TEXT("DampfNord"),{-56487,61228,437},{-56580,62621,802},79.f,169},
            {TEXT("MarziliUfer"),{-53608,59896,380},{-52851,60020,123},77.f,169},
            {TEXT("Werkhalle"),{-55400,62900,431},{-55846,63693,704},95.f,169},
            {TEXT("PeleMele"),{53394,-36319,627},{53572,-37123,762},82.f,170},
            {TEXT("LandhausBar"),{53572,-37123,700},{53619,-38083,716},90.f,170},
            {TEXT("Schanzentreppe"),{-116099,-29482,5548},{-117365,-29112,5784},76.f,171},
            {TEXT("Obergericht"),{-118963,-28693,5914},{-118536,-30210,6450},83.f,171},
            {TEXT("Sulgenbach"),{-133767,74730,2307.4},{-134223,72537,2849},78.f,172},
            {TEXT("Pausenplatz"),{-135948,75454,2553.9},{-134078,71461,3699},84.f,172},
            {TEXT("Waldbrunnen"),{16546,24027,1604},{16664,24440,1554},88.f,173},
            {TEXT("Eigerstrasse"),{-135034,69641,2294},{-131472,68078,3000},78.f,174},
            {TEXT("Titanic"),{-123884,73902,2233},{-127982,69608,2980},84.f,174},
            {TEXT("Werdt"),{-77406,-22024,4276},{-77845,-21918,4317},92.f,175},
            {TEXT("WerdtPortal"),{-76495,-15710,4329},{-76720,-16684,4391},80.f,175},
            {TEXT("Kornplatz"),{-31582,-25809,4053},{-33109,-24764,4165},90.f,176},
            {TEXT("Kornforum"),{-33822,-23579,4084},{-34685,-23085,4099},84.f,176},
            {TEXT("Vinoteca"),{-33406,-24780,4084},{-34424,-24973,4100},82.f,176},
            {TEXT("AarbergerLaube"),{-71359,-34189,4201},{-71208,-34657,4570},76.f,177},
            {TEXT("Aarbergerhof"),{-70120,-38017,4159},{-70518,-37963,4169},88.f,177},
            {TEXT("Matteladen"),{39574,-11614,113.3},{40308,-11063,461},78.f,178},
            {TEXT("Gerberngasse"),{40140,-9811,111.5},{40368,-10262,215},78.f,178},
            {TEXT("Kirchplatz"),{-16732,198234,5447},{-17520,199300,5850},84.f,179},
            {TEXT("Kirchlaube"),{-16177,199237,5476},{-16993,199462,5645},79.f,179},
            {TEXT("TramMuseum"),{-141929,124365,4360},{-143368,124782,4450},86.f,180},
            {TEXT("TramRemise"),{-143391,125047,4358},{-144003,125412,4405},92.f,180},
            // Append new checks so earlier image numbers still identify the same views.
            {TEXT("SulgenauFront"),{-122500,67800,2203},{-120370,68440,2770},89.f,107},
            {TEXT("SulgenauAusgang"),{-120314,66169,2212},{-120989,66251,2170},82.f,107},
            {TEXT("SulgenauEinstieg"),{-121346,66793,2225},{-121153,67885,2180},86.f,107},
            {TEXT("WildhainGiebel"),{-148046,-31614,4627},{-147870,-30394,5010},89.f,131},
            {TEXT("MatteOben"),{3329,-5842,3571},{4138,-5952,3240},84.f,49},
            {TEXT("MattePodest"),{4575,-4018,2297},{5078,-4086,2240},91.f,49},
            {TEXT("MatteUnten"),{6640,-1133,640},{5748,-1013,756},82.f,49},
            {TEXT("KramWest"),{-15759,-16132,3891},{-14762,-16173,3850},86.f,25},
            {TEXT("KramOst"),{-14762,-16173,3876},{-15759,-16132,3865},86.f,25},
            {TEXT("KramVitrine"),{-15608,-15599,3871},{-15756,-16015,3875},90.f,25},
            {TEXT("GerechtigkeitWest"),{14341,-17198,3352},{15351,-17531,3294},86.f,43},
            {TEXT("GerechtigkeitOst"),{15351,-17531,3320},{14341,-17198,3326},86.f,43},
            {TEXT("GerechtigkeitVitrine"),{14044,-17666,3325},{14304,-17309,3333},90.f,43},
            {TEXT("WelleOben34"),{-115537,-18939,4908},{-116523,-18664,4510},93.f,17},
            {TEXT("WelleTreppe34"),{-116506,-18669,4579},{-117714,-18333,4185},86.f,17},
            {TEXT("WellePerron34"),{-117714,-18333,4250},{-115864,-18848,4790},80.f,17},
            {TEXT("ReitStart"),{-88013,-17978,4314},{-88490,-19611,4235},86.f,4},
            {TEXT("ReitBollwerk"),{-84500,-48300,3796},{-83300,-50400,3677},83.f,112},
            {TEXT("HallenAbzweig"),{-89825,-25513,3814},{-88927,-25734,3720},82.f,22},
            {TEXT("TunnelPortal"),{-90558,-28010,3814},{-90797,-28981,3700},85.f,181},
            {TEXT("TunnelMitte"),{-91122,-30302,3814},{-91409,-31467,3720},85.f,181},
            {TEXT("TunnelTreppe34"),{-92485,-33540,3814},{-93020,-32656,4110},87.f,181},
            {TEXT("PerronMitte34"),{-106272,-22090,4236.5},{-108245,-21347,4190},76.f,182},
            {TEXT("WelleKehre34"),{-116346,-18527,4250},{-117365,-18347,4150},88.f,17},
            {TEXT("SulgenauBlumentuer"),{-120284,66414,2223},{-120632,66456,2170},87.f,107},
            {TEXT("WanderBuskante"),{-115626,110002,3204},{-117121,110330,3250},63.f,108},
            {TEXT("WandererEingang"),{-116912,110330,3219},{-117121,110330,3190},94.f,151},
            {TEXT("WandererTheke"),{-117223,110318,3269},{-117542,110242,3239},90.f,151},
            {TEXT("Neuengang"),{-89333,-27385,3814},{-88401,-27614,3862},88.f,22},
            {TEXT("NeuengasseStufen"),{-84711,-28523,3814},{-83551,-28808,4070},86.f,22},
            {TEXT("WerdtNord"),{-77906,-27759,4203},{-77561,-27265,4330},78.f,175},
            {TEXT("Glashof"),{-77684,-22492,4271},{-77445,-21480,4542},90.f,175},
            {TEXT("WalderRampe"),{-77426,-22029,4275},{-77754,-21950,4218},94.f,183},
            {TEXT("WalderTheke"),{-77876,-21921,4301},{-78070,-21822,4257},96.f,183},
            {TEXT("WerdtUhren"),{-76521,-16131,4334},{-76712,-16084,4310},80.f,184},
            {TEXT("Panetteria"),{-75473,-17282,4348},{-75558,-17642,4310},86.f,184},
            {TEXT("Stadtmodell"),{-34114,-23643,4084},{-34070,-23846,4087},92.f,186},
            {TEXT("Jugendherberge"),{-50820,9910,509},{-50820,9360,509},86.f,200},
            {TEXT("Weihergasse"),{-49000,10050,481.5},{-50250,9390,553},83.f,199},
            {TEXT("Florabrunnen"),{-111050,41250,2969.83},{-110400,41645,3055},73.f,198},
            {TEXT("FloraTor"),{-115360,38200,2773.67},{-116100,38200,2815},75.f,197},
            {TEXT("Parkbrunnen"),{-129930,46250,2489.53},{-130577,46424,2404},78.f,196},
            {TEXT("Grillplatz"),{-127900,49100,2335.33},{-127270,49395,2245},83.f,195},
            {TEXT("Nationalbibliothek"),{-15100.41,61120.21,3060.06},{-15329.44,59789.78,3233},90.f,194},
            {TEXT("Velodach"),{-13197.99,60559.32,3051.96},{-12999.74,61357.26,3013},86.f,193},
            {TEXT("Perron910"),{-99985,-31906,4238},{-99110,-32892,4251},84.f,192},
            {TEXT("Perron1213"),{-100578,-34034,4240},{-99695,-35013,4253},84.f,191},
            {TEXT("Perron56"),{-99127,-28498,4236},{-97716,-29772,4287},84.f,190},
            {TEXT("Perron78"),{-99643,-30353,4236},{-98228,-31624,4287},84.f,189},
            {TEXT("Seilerbrunnen"),{-57550,-17060,4335},{-57000,-17654,4422},83.f,187},
            {TEXT("Schuetzenbrunnen"),{-40250,-14460,4268},{-40800,-14993,4370},86.f,188}
        };
        static const bool StationOnly=FParse::Param(FCommandLine::Get(),TEXT("SLStationPhotos")) &&
            FParse::Param(FCommandLine::Get(),TEXT("SLReitTest")) && !WalkOnly;
        static const TArray<FFrame> Focus=[](){
            TArray<FFrame> Selected;
            if(StationOnly){
                Selected.Add(FFrame{TEXT("Schanzenband"),{-112345,-19665,5071},{-112981,-23370,5620},82.f,16});
                // Reuse the surveyed tripod transforms for map-wide lighting comparisons.
                // Run at a fixed frame rate so exposure and the shower agree across both passes.
                if(FParse::Param(FCommandLine::Get(),TEXT("SLLookPhotos"))){
                    for(const TCHAR* Name:{TEXT("Perron56"),TEXT("HallenAbzweig"),TEXT("WandererTheke"),
                        TEXT("WandererInnen"),TEXT("Kocherbrunnen"),TEXT("Eigerpark"),TEXT("Aare"),TEXT("MarziliUfer")})
                        for(const auto& View:Views)if(FCString::Strcmp(Name,View.Label)==0){Selected.Add(View);break;}
                    Selected.Add(FFrame{TEXT("MarktGlas"),{-53286,-16222,4320},{-52941,-17578,4850},85.f,187});
                    // Keep the ten established pairs in their original order.
                    // Optional close-ups cover the street, hall and river meadow.
                    if(FParse::Param(FCommandLine::Get(),TEXT("SLReferencePhotos"))){
                        Selected.Add(FFrame{TEXT("SchanzenNah"),{-111756,-17851,4882},{-112560,-20650,4795},78.f,16});
                        Selected.Add(FFrame{TEXT("Bubenberg"),{-107100,-7850,4351},{-105602,-3740,4368},78.f,20});
                        Selected.Add(FFrame{TEXT("AbfahrtBern"),{-89941,-24733,3814},{-90189,-25742,4030},88.f,22});
                        for(const auto& View:Views)
                            if(FCString::Strcmp(View.Label,TEXT("WellePerron34"))==0){Selected.Add(View);break;}
                        Selected.Add(FFrame{TEXT("Monbijouwiese"),{-60500,67760,387},{-63590,74150,440},84.f,169});
                    }
                    return Selected;
                }
                for(const TCHAR* Name:{TEXT("ReitStart"),TEXT("HallenAbzweig"),TEXT("Backstube"),TEXT("Neuengang"),
                    TEXT("TunnelPortal"),TEXT("Perron56"),TEXT("Perron78"),TEXT("Perron910"),TEXT("Perron1213"),
                    TEXT("WelleOben34"),TEXT("WellePerron34")})
                    for(const auto& View:Views)if(FCString::Strcmp(Name,View.Label)==0){Selected.Add(View);break;}
                if(FParse::Param(FCommandLine::Get(),TEXT("SLFabPhotos"))){
                    Selected.Add(FFrame{TEXT("Buecherhof"),{-108593,-41338,6330},{-109598,-40958,6360},97.f,116});
                    Selected.Add(FFrame{TEXT("Teegarten"),{-100305,-46007,6263},{-100380,-45520,6207},92.f,116});
                    Selected.Add(FFrame{TEXT("FalkenKaffee"),{-124535,-47638,6363},{-124724,-47465,6325},81.f,163});
                    Selected.Add(FFrame{TEXT("KiesuferBoote"),{43130,135113,649},{43513,134500,591},76.f,103});
                    Selected.Add(FFrame{TEXT("SchoenauPumpe"),{-44998,140084,694},{-45126,140681,647},75.f,93});
                    Selected.Add(FFrame{TEXT("SeriniGarten"),{27835,150390,795},{27206,150362,770},80.f,137});
                    Selected.Add(FFrame{TEXT("HofFruehstueck"),{-49545,10179,516},{-50154,9810,469},77.f,199});
                    Selected.Add(FFrame{TEXT("MarktFenster"),{-53286,-16222,4320},{-52941,-17578,4850},85.f,187});
                    Selected.Add(FFrame{TEXT("KramFenster"),{-25315,-16112,4110},{-25327,-14712,4670},85.f,24});
                    Selected.Add(FFrame{TEXT("SpitalWest"),{-77381,-14315,4330},{-77702,-15678,4860},85.f,162});
                    Selected.Add(FFrame{TEXT("Spitalgasse36"),{-76501,-14431,4330},{-76523,-15952,4860},84.f,175});
                    for(const TCHAR* Name:{TEXT("Kocherbrunnen"),TEXT("WandererEingang"),TEXT("WandererTheke"),TEXT("WandererInnen"),TEXT("WerdtPortal")})
                        for(const auto& View:Views)if(FCString::Strcmp(Name,View.Label)==0){Selected.Add(View);break;}
                }
            }
            return Selected;
        }();
        TConstArrayView<FFrame> Tour=Views;
        if(StationOnly)Tour=Focus;
        ++FrameCount;
        const double Elapsed=Now-Since;
        switch(Step){
        case EStep::Arrive:
            if(WalkOnly){
                UE_LOG(LogTemp,Display,TEXT("SL_REIT_MODE walk-only"));
                Change(EStep::Station,Now);break;
            }
            if(!Visit(W,PC,P,Destination())){
                if(Elapsed>12.){
                    UE_LOG(LogTemp,Warning,TEXT("SL_REIT_ABORT spawn failed"));
                    Change(EStep::Done,Now);
                }
                return true;
            }
            if(StationOnly)P->ClientNotice(TEXT("Fototour Bahnhof Bern   ·   WASD zum Übernehmen"));
            else if(FParse::Param(FCommandLine::Get(),TEXT("SLReitTest")))
                P->ClientNotice(FString::Printf(TEXT("%d Fotos und Wegtest laufen   ·   WASD für freies Spiel"),Tour.Num()));
            Change(EStep::Settle,Now);
            break;
        case EStep::Settle:
            if(Now<1.)break;
            PC->SetControlRotation(FRotator(6.,-133.,0));
            if(!FParse::Param(FCommandLine::Get(),TEXT("SLReitTest"))){Change(EStep::Done,Now);break;}
            if(Elapsed<3. || FrameCount<24)break;
            Directory=FPaths::Combine(FPaths::ScreenShotDir(),TEXT("Reitschule"),FGuid::NewGuid().ToString(EGuidFormats::Digits));
            if(!IFileManager::Get().MakeDirectory(*Directory,true)){
                UE_LOG(LogTemp,Warning,TEXT("SL_REIT_PHOTO directory unavailable"));
                if(StationOnly)UE_LOG(LogTemp,Display,TEXT("SL_STATION_PHOTOS result=FAIL directory"));
                Change(StationOnly?EStep::Done:EStep::Station,Now);break;
            }
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_DIR %s"),*FPaths::ConvertRelativePathToFull(Directory));
            WasHidden=P->bHideFieldHud;UsingTripod=true;
            P->bHideFieldHud=true;Change(EStep::Camera,Now);
            break;
        case EStep::Camera:
            if(ViewIndex==Tour.Num()){
                Restore();
                if(StationOnly){
                    UE_LOG(LogTemp,Display,TEXT("SL_STATION_PHOTOS result=%s written=%d expected=%d"),
                        Images==Tour.Num()?TEXT("PASS"):TEXT("FAIL"),Images,Tour.Num());
                    Change(EStep::Done,Now);
                }else Change(EStep::Station,Now);
                break;
            }
            if(LastPlace!=Tour[ViewIndex].Place){
                if(!Visit(W,PC,P,Tour[ViewIndex].Place)){
                    if(Elapsed<9.)break;
                    UE_LOG(LogTemp,Warning,TEXT("SL_REIT_PHOTO focus-failed %s"),Tour[ViewIndex].Label);
                    ++ViewIndex;Change(EStep::Camera,Now);break;
                }
                LastPlace=Tour[ViewIndex].Place;
                P->bHideFieldHud=true;
            }
            if(!SetCamera(W,PC,Tour[ViewIndex])){
                UE_LOG(LogTemp,Warning,TEXT("SL_REIT_PHOTO camera-failed %s"),Tour[ViewIndex].Label);
                Restore();
                if(StationOnly)UE_LOG(LogTemp,Display,TEXT("SL_STATION_PHOTOS result=FAIL camera"));
                Change(StationOnly?EStep::Done:EStep::Station,Now);break;
            }
            Shot=FPaths::Combine(Directory,FString(Tour[ViewIndex].Label)+TEXT(".png"));
            Change(EStep::Expose,Now);break;
        case EStep::Expose:
            if(!Tripod.IsValid() || PC->GetViewTarget()!=Tripod.Get()){
                UE_LOG(LogTemp,Warning,TEXT("SL_REIT_CANCEL camera lost"));
                Cancel();return false;
            }
            if(Elapsed>24. && FrameCount>=40){UE_LOG(LogTemp,Warning,TEXT("SL_REIT_PHOTO timeout"));++ViewIndex;Change(EStep::Camera,Now);break;}
            if(Elapsed<3. || FrameCount<40 || FScreenshotRequest::IsScreenshotRequested())break;
            // A cold park visit queues the crown meshes behind the collision apron.
            // Give a reference shoot time to populate its near field after teleport.
            if(Elapsed<6. && (ViewIndex==0 || LastPlace==143 || LastPlace==149 || LastPlace==169) &&
               FParse::Param(FCommandLine::Get(),TEXT("SLReferencePhotos")))break;
            // Include any child actors that finished loading during the settle period.
            MaskPlayer(P,PC);
            FScreenshotRequest::RequestScreenshot(Shot,false,false,false,FIntRect(),true);
            Change(EStep::Save,Now);break;
        case EStep::Save:
            if(FScreenshotRequest::IsScreenshotRequested() && Elapsed<15.)break;
            if(IFileManager::Get().FileSize(*Shot)>0){
                ++Images;UE_LOG(LogTemp,Display,TEXT("SL_REIT_PHOTO OK %s"),*Shot);
            }else if(Elapsed<5.)break;
            else UE_LOG(LogTemp,Warning,TEXT("SL_REIT_PHOTO missing %s"),*Shot);
            ++ViewIndex;Change(EStep::Camera,Now);break;
        case EStep::Station:
            if(Elapsed<.5)break;
            if(!Visit(W,PC,P,4)){
                if(Elapsed>12.){Start=Now;Result(P,TEXT("station-spawn"),false,Now);}
                break;
            }
            Previous=P->GetActorLocation();
            DeltaMS.Reserve(16000);
            Start=Progress=LastTime=Now;
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_ROUTE start Bahnhofplatz %s"),*Previous.ToString());
            Change(EStep::Walk,Now);break;
        case EStep::Walk:
            Drive(W,P,PC,Now);break;
        case EStep::Finish:
            if(Elapsed<.4)break;
            if(!Passed && !Visit(W,PC,P,Destination()) && Elapsed<8.)break;
            PC->SetControlRotation(FRotator(6.,-133.,0));
            P->SetActorRotation(FRotator(0.,-133.,0));
            if(WalkOnly)P->ClientNotice(Passed?TEXT("Reitschule  ·  Weg geprüft"):TEXT("Reitschule  ·  Weg blockiert"));
            else{
                UE_LOG(LogTemp,Display,TEXT("SL_REIT_FILES result=%s written=%d expected=%d"),
                    Images==Tour.Num()?TEXT("PASS"):TEXT("FAIL"),Images,Tour.Num());
                P->ClientNotice(FString::Printf(TEXT("Reitschule  ·  %d/%d Fotos  ·  Weg %s"),Images,Tour.Num(),Passed?TEXT("geprüft"):TEXT("blockiert")));
            }
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_END location=%s"),*P->GetActorLocation().ToString());
            Change(EStep::Done,Now);break;
        case EStep::Done:break;
        }
        return true;
    }
};
inline FReitWalk Trial;
