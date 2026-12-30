// Line 19, Wander - Sulgenau. BERNMOBIL's line 19 and electric fleet
// photographs inform the livery and the black wrap-around glazing.
// A compact double-ended game shuttle reuses the two east-side stops.
// The real articulated vehicle continues beyond this playable section.
inline const FNorthLine& MonbijouBusPath()
{
    static const FNorthLine Path=[]{
        FNorthLine Road(nullptr);
        // Surveyed Z on the east running lane, 195 cm from MonbijouTram.
        // The first and last anchors extend the tangent past both axles.
        const V Route[]={
            {-115677,110978,3087.0},{-115855,109978,3041.0},{-116563,106000,2863.1},{-116741,105000,2821.9},
            {-116831,104500,2804.0},{-116899,104000,2777.4},{-117036,103000,2720.6},{-117158,102000,2656.9},
            {-117280,101000,2602.2},{-117341,100500,2569.1},{-117402,100000,2549.2},{-117524,99000,2485.1},
            {-117645,98000,2421.5},{-117796,97000,2367.1},{-117947,96000,2302.8},{-118022,95500,2280.0},
            {-118173,94500,2226.7},{-118296,93500,2183.6},{-118357,93000,2162.2},{-118479,92000,2132.2},
            {-118600,91000,2103.7},{-118722,90000,2091.7},{-118844,89000,2070.0},{-118966,88000,2072.0},
            {-119149,86500,2069.6},{-119332,85000,2061.6},{-119576,83000,2058.3},{-119820,81000,2050.9},
            {-120064,79000,2051.6},{-120308,77000,2051.6},{-120552,75000,2049.1},{-120735,73500,2043.3},
            {-120918,72000,2048.9},{-121040,71000,2046.3},{-121065,70800,2041.2},{-121424,67854,2056.0},
            {-121546,66854,2061.0}
        };
        for(const V& Point:Route)Road.Push(Point);
        Road.Station=Road.Dist[1]; Road.Hirsch=Road.Dist[Road.Dist.Num()-2];
        return Road;
    }();
    return Path;
}

struct FBusDisplay
{
    TWeakObjectPtr<UTextRenderComponent> Names[4];
    int Last=INDEX_NONE;
    void Towards(const FTramRun& Line,int Destination)
    {
        if(Last==Destination)return;
        Last=Destination;
        const FText Text=FText::FromString(FString::Printf(TEXT("%d   %s"),Line.Number(),Line.Name(Destination)));
        for(auto& Name:Names)if(auto* Label=Name.Get())Label->SetText(Text);
    }
};

inline void BusInterior(FBuilder& B,FTramRun& Line)
{
    B.Box(Graphite,-558,558,-81,81,20,41);
    B.Box(Lead,-553,553,-115,115,258,277);
    B.Box(Canvas,-552,552,-111,111,254,258);
    B.Box(Vermilion,-545,545,-107,107,277,297);
    for(double X:{-402.,-134.,134.,402.}){
        B.Box(Graphite,X-116,X+116,-97,97,297,313);
        B.Box(Lead,X-113,X+113,-94,94,313,315);
        for(int I=-5;I<=5;++I)B.Box(Recess,X+18*I-4,X+18*I+4,-53,53,315,316);
    }
    for(double Side:{-1.,1.}){
        auto Strip=[&](int Id,double L,double R,double D,double W,double Z,double H){
            B.Box(Id,L,R,Side*D-W,Side*D+W,Z,H);
        };
        Strip(Graphite,-278,278,98,17,25,41);
        Strip(LitShade,-439,439,74,4,251,254);
        Strip(Alloy,-436,436,47,2,228,231);
        // Keep the door sight line and the 184/-184 cm seat anchors clear.
        for(double X:{-420.,-255.,-35.,269.,422.}){
            const V Foot(X,Side*47,41);
            B.Rod(Side>0.?Alloy:Vermilion,Foot,Foot+V(0,0,212),1.8,8);
            B.Rod(Lead,Foot,Foot+V(0,0,6),2.8,7);
            Strip(Recess,X-3,X+3,47,3,144,158);
            Strip(TrafficYellow,X-3,X+3,50.6,.7,147,153);
        }
        for(double X:{-377.,-210.,-108.,118.,218.,348.}){
            const V P(X,Side*47,229);
            B.Rod(Graphite,P,P-V(0,0,18),1.2,5);
            for(double D:{-9.,9.})B.Rod(Alloy,P-V(0,0,18),P+V(D,0,-27),1.1,5);
            B.Rod(Recess,P+V(-9,0,-27),P+V(9,0,-27),1.6,7);
        }
        // +X seats, finished cushion at 89. Reserve -184/+81 for the NPC.
        for(double X:{-184.,-94.,184.}){
            Strip(Lead,X-12,X+9,81,11,41,80);
            Strip(Alloy,X-24,X+24,81,22,80,83);
            Strip(Oxblood,X-23,X+23,81,21,83,89);
            Strip(Graphite,X-25,X-19,81,22,86,153);
            Strip(Oxblood,X-19,X-14,81,20,94,149);
            Strip(Alloy,X-25,X-14,81,21,149,152);
            Strip(Graphite,X-24,X-14,81,12,143,149);
            for(double Y:{61.,101.})B.Rod(Alloy,V(X-22,Side*Y,149),V(X-22,Side*Y,154),1.7,6);
        }
        // The opposite wall carries a folding seat and a red stop request.
        if(Side>0.){
            Strip(Lead,9,115,99,4,44,146);
            Strip(Oxblood,16,62,92,4,62,121);
            Strip(Oxblood,67,111,92,4,62,121);
            Strip(Vermilion,10,116,88,2,123,127);
        }
        for(double X:{-334.,334.}){
            Strip(Graphite,X-57,X+57,98,17,96,111);
            Strip(Oxblood,X-54,X+54,96,16,111,117);
        }
    }
    for(int K=0;K<2;++K){
        const double S=K?1.:-1.;
        const double X=S*442.;
        B.Box(Lead,X-3,X+3,-111,111,41,100);
        B.Box(Recess,X-3,X+3,-86,86,211,251);
        B.Box(Graphite,X-5,X+5,-64,64,211,245);
        auto* Text=B.Letter(TEXT("19"),V(X-S*6,0,229),13,FColor::White);
        if(Text)Text->SetRelativeRotation(FRotator(0,K?180.:0.,0));
        Line.Boards[K]=Text;
        for(double Y:{-67.,67.})B.Rod(Lead,V(X,Y,99),V(X,Y,254),2.,7);
        B.Box(Graphite,X-45,X+45,-116,-81,28,41);
        B.Box(Graphite,X-45,X+45,81,116,28,41);
        B.Box(Lead,514*S-49,514*S+49,-106,106,41,94);
        B.Box(Recess,537*S-14,537*S+14,-77,77,94,108);
        for(int I=-3;I<=3;++I)B.Box(I?Alloy:RailBlue,539*S-6,539*S+6,I*14-4,I*14+4,108,109);
    }
    B.Box(TrafficYellow,4,123,-117,-107,41,42);
    B.Box(Alloy,4,123,-120,-116,36,41);
    B.Box(Lead,4,123,-117,-103,244,255);
    B.Box(LitShade,6,121,-114,-109,242,244);
}

inline void BusAxle(FBuilder& B)
{
    for(double S:{-1.,1.}){
        auto Ring=[&](int Id,double Back,double Out,double Radius){
            B.Rod(Id,V(0,S*Back,0),V(0,S*Out,0),Radius,24);
        };
        Ring(Recess,81,115,47);Ring(Graphite,115,116,36);
        Ring(Alloy,116,117,28);Ring(Lead,117,118,21);Ring(Alloy,118,119,10);
        for(int J=0;J<10;++J){
            const double A=.2*PI*J;
            const V Hub(FMath::Cos(A)*15.,118.*S,FMath::Sin(A)*15.);
            B.Rod(Recess,Hub,Hub+V(0,1.2*S,0),2.2,5);
        }
    }
}

inline void BusShell(FBuilder& B,FBusDisplay& Signs)
{
    const V Up=V::UpVector;
    for(int K=0;K<2;++K){
        const double S=K?1.:-1.;
        const V Side(0,S,0),Nose(S,0,0);
        auto Belt=[&](int Id,double L,double R,double D,double Thick,double Z,double Top){
            B.Box(Id,L,R,D*S-Thick,D*S+Thick,Z,Top);
        };
        // Large, individually glazed bays separated by black bonded seams.
        const double Divides[]={-550,-420,-267,-128,4,123,264,420,550};
        Belt(Vermilion,-550,550,112,6,254,294);
        Belt(Recess,-550,550,113,6,244,254);
        Belt(Lead,-550,550,114,3,294,297);
        for(int J=0;J<8;++J){
            const double L=Divides[J],R=Divides[J+1];
            if(!K && J==4)continue;
            Belt(Vermilion,L,R,111,6,104,112);
            Belt(Recess,L,R,112,6,112,119);
            Belt(Recess,L,L+5,113,5,119,244);
            Belt(Recess,R-4,R,113,5,119,244);
            B.Face(ShopPane,V(L+5,114*S,119),V(R-4,114*S,119),
                   V(R-4,114*S,244),V(L+5,114*S,244),Side);
            Belt(Lead,L+5,R-4,115,1,214,216);
            if(J!=1 && J!=6){
                Belt(Vermilion,L,R,111,6,25,104);
                Belt(Graphite,L,R,112,5,18,25);
                Belt(Canvas,L,R,104,1,43,111);
                Belt(Lead,L,L+.9,117.4,.6,24,107);
            }
            if(J==0 || J==7){
                const double X=(L+R)*.5;
                Belt(Recess,X-23,X+23,118,1,34,40);
                Belt(Amber,X-10,X+10,119,1,35,39);
            }
        }
        for(double X:{-334.,334.}){
            // Leave a real cutout for each spinning tyre.
            auto Arc=[&](int I,double D){
                const double A=I*PI/14.;
                return V(X-55.*FMath::Cos(A),S*D,47.+55.*FMath::Sin(A));
            };
            for(int I=0;I<14;++I){
                const V A=Arc(I,117),C=Arc(I+1,117);
                B.Face(Vermilion,A,C,V(C.X,C.Y,104),V(A.X,A.Y,104),Side);
                B.Face(Recess,A,C,Arc(I+1,82),Arc(I,82),V(X,0,47)-A);
                B.Rod(Graphite,A,C,2.2,5);
            }
            const double L=X<0.?-420.:264.,R=X<0.?-267.:420.;
            Belt(Vermilion,L,X-55,111,6,24,104);
            Belt(Vermilion,X+55,R,111,6,24,104);
            for(double DX:{-56.,56.})Belt(Graphite,X+DX-2,X+DX+2,113,5,20,47);
        }
        Belt(Recess,-405,-277,119,1.5,209,246);
        auto* Destination=B.Letter(TEXT("19"),V(-341,S*121,228),13,FColor(255,236,178));
        if(Destination)Destination->SetRelativeRotation(FRotator(0,K?90.:-90.,0));
        Signs.Names[K]=Destination;
        if(auto* Name=B.Letter(TEXT("BERNMOBIL"),V(-128,118*S,73),20,FColor::White))
            Name->SetRelativeRotation(FRotator(0,K?90.:-90.,0));
        for(double U:{-530.,530.}){
            const V P(U,117*S,235),Q(U,140*S,219);
            B.Rod(Recess,P,Q,2.4,6);
            Belt(Graphite,U-6,U+6,140,5,193,222);
            Belt(Glass,U-6.6,U+6.6,140,4,196,218);
        }

        // Raked windscreen and bevelled, seamless corners at both ends.
        auto End=[&](double Y,double H){
            const double X=H<98.?579.+.1*H:H<248.?589.-.083*(H-98.):576.-.27*(H-248.);
            return V(S*X,Y,H);
        };
        const double Levels[]={22.,37.,98.,117.,248.,279.,296.};
        const int Band[]={Graphite,Vermilion,Recess,ShopPane,Recess,Vermilion};
        for(int J=0;J<6;++J){
            const double Z=Levels[J],H=Levels[J+1];
            B.Face(Band[J],End(-98,Z),End(98,Z),End(98,H),End(-98,H),Nose);
            for(double Y:{-1.,1.}){
                const V P=End(98*Y,Z),Q=End(98*Y,H);
                B.Face(J==3?Recess:Band[J],P,V(S*550,Y*117,Z),
                       V(S*550,Y*117,H),Q,Nose+V(0,Y,0));
            }
        }
        B.Face(Vermilion,End(-98,296),End(98,296),V(S*544,109,296),V(S*544,-109,296),Up);
        B.Rod(Recess,End(0,117),End(0,249),1.8,6);
        B.Rod(Lead,End(-98,98),End(98,98),1.3,7);
        for(double Y:{-1.,1.}){
            B.Rod(Recess,End(56*Y,107)+Nose,End(21*Y,140)+Nose*3.,1.25,6);
            B.Rod(Lead,End(4*Y,127)+Nose*3.,End(74*Y,166)+Nose*3.,1.2,6);
            B.Rod(Recess,End(55*Y,61),End(94*Y,77),8,8);
            B.Rod(LitShade,End(57*Y,63)+Nose*7.,End(94*Y,78)+Nose*7.,2.4,7);
            B.Rod(RedMetal,End(57*Y,57)+Nose*7.,End(94*Y,72)+Nose*7.,1.8,6);
        }
        auto* Display=B.Letter(TEXT("19"),End(0,264)+Nose*4.,21.,FColor(255,235,185));
        if(Display)Display->SetRelativeRotation(FRotator(0,K?0.:180.,0));
        Signs.Names[K+2]=Display;
        B.Box(Canvas,S*588.-1,S*588.+1,-23,23,42,52);
        auto* Plate=B.Letter(TEXT("BE  190 019"),V(S*590,0,47),5.8,FColor(23,23,26));
        if(Plate)Plate->SetRelativeRotation(FRotator(0,K?0.:180.,0));
    }
}

inline void CityBus(AGameStateBase* Clock,UMaterialInterface* StoneMat,UMaterialInterface* Master,UMaterialInterface* Paint=nullptr)
{
    if(!Clock || !FApp::CanEverRender() || Clock->GetNetMode()==NM_DedicatedServer)return;
    UWorld* W=Clock->GetWorld();
    auto MakeUnit=[W]()->AActor*{
        auto* Unit=W->SpawnActor<AActor>();
        if(!Unit)return nullptr;
        auto* Pivot=NewObject<USceneComponent>(Unit);
        Unit->AddInstanceComponent(Pivot);Unit->SetRootComponent(Pivot);
        Pivot->SetMobility(EComponentMobility::Movable);Pivot->RegisterComponent();
        return Unit;
    };
    // One shell, two sliding leaves, two rigid axles. Never register a
    // boardable service if a child could not be attached.
    AActor* Car=MakeUnit();
    if(!Car)return;
    TArray<TWeakObjectPtr<AActor>> Units;
    for(int I=0;I<4;++I){
        auto* Unit=MakeUnit();
        if(!Unit || !Unit->AttachToActor(Car,FAttachmentTransformRules::KeepRelativeTransform)){
            if(Unit)Unit->Destroy();
            for(const auto& Made:Units)if(Made.IsValid())Made->Destroy();
            Car->Destroy();return;
        }
        Units.Add(Unit);
    }
    auto Service=MakeShared<FTramRun>();
    Service->Bus=true; Service->Path=&MonbijouBusPath(); Service->Car=Car;
    FBusDisplay Signs;
    {
        FBuilder B; B.Host=Car;B.BodyFinish=Paint;
        BusInterior(B,*Service);BusShell(B,Signs);
        B.Commit(StoneMat,Master,38900.f);
    }
    for(int K=0;K<2;++K){
        auto* Leaf=Units[K].Get();
        FBuilder Gate;Gate.Host=Leaf;Gate.BodyFinish=Paint;
        Gate.TramLeaf(K,-1.);Gate.Commit(StoneMat,Master,38900.f);
        Service->Leaf[K]=Leaf;
        auto* Axle=Units[K+2].Get();
        FBuilder Tyres;Tyres.Host=Axle;
        BusAxle(Tyres);Tyres.Commit(StoneMat,Master,38900.f);
        Axle->SetActorRelativeLocation(V(K?334.:-334.,0,47));
    }
    const auto& Road=*Service->Path;
    const bool Local=Clock->GetNetMode()==NM_Standalone;
    SLLanes::ObserveTraffic(Car,590.,124.,158.);
    auto Place=[Service,Units](double D){
        auto* Body=Service->Car.Get();if(!Body)return;
        const FNorthLine& Path=*Service->Path;
        const V A=Path.At(D-334.),B=Path.At(D+334.);
        V Origin=Path.At(D);
        Origin.Z=(A.Z+B.Z)*.5+.65;
        FRotator Frame=(A-B).Rotation();
        // Filtered crossfall on the steeper southern section. Lane survey
        // at +97/+293 cm rises by 10-13 cm on the east side of the axles.
        auto Bank=[Y=Origin.Y](double L,double R){
            return FMath::SmoothStep(L,L+790.,Y)*(1.-FMath::SmoothStep(R-790.,R,Y));
        };
        Frame.Roll=2.55*Bank(97700.,102030.)+2.05*Bank(102270.,105670.);
        Body->SetActorLocationAndRotation(Origin,Frame);
        const double Roll=FMath::RadiansToDegrees((D-Path.Station)/47.);
        for(int K=2;K<4;++K)if(auto* Axle=Units[K].Get())
            Axle->SetActorRelativeRotation(FRotator(Roll,0,0));
    };
    constexpr double Dwell=12.;
    Place(Road.Station);Signs.Towards(*Service,1);
    Service->Step(Road.Station,Dwell,1.,false,0.);
    if(Local){
        Service->PreparePlatforms();
        TramLines(W).Run[2]=Service;
    }
    FTimerHandle Timer;
    UE_LOG(LogTemp,Display,TEXT("SL_BUS line=19 stops=2 length=%.1f"),Road.Hirsch-Road.Station);
    W->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(Car,
        [Service,Signs,Place,W,Clock,Local,D=Road.Station,Speed=0.,Direction=1.,Wait=Dwell,Last=W->GetTimeSeconds()]()mutable{
        if(!IsValid(Clock))return;
        const FNorthLine& Path=*Service->Path;
        const double Now=W->GetTimeSeconds(),Dt=FMath::Clamp(Now-Last,0.,.12);Last=Now;
        if(!Local){
            // Cosmetic service for network clients, synchronized with late joins.
            const double Leg=12.+FTramRun::TravelTime(Path.Hirsch-Path.Station,60.);
            const double Time=FMath::Fmod(FMath::Max(0.,double(Clock->GetServerWorldTimeSeconds())),2.*Leg);
            Direction=Time<Leg?1.:-1.;
            const double Age=FMath::Fmod(Time,Leg);
            const double T=FMath::SmoothStep(12.,Leg,Age);
            D=FMath::Lerp(Path.Station,Path.Hirsch,Direction>0.?T:1.-T);
            Wait=FMath::Max(0.,12.-Age);
        }else if(Wait>0. || Service->Open>.001){
            // Doors must finish closing before movement resumes, even after a stall.
            Wait=Service->TickDwell(Wait,Dt);
        }else{
            const double Stop=Direction>0.?Path.Hirsch:Path.Station;
            const V Here=Path.At(D);
            const V Along=(Path.At(D+480.*Direction)-Here).GetSafeNormal2D();
            const auto* PC=W->GetFirstPlayerController();
            const APawn* Rider=PC?PC->GetPawn():nullptr;
            double Free=SLLanes::ParkedAhead(W,Here,Along,590.,124.,FMath::Abs(D-Stop));
            const double Limit=Free;
            if(Rider && !Rider->ActorHasTag(FName(TEXT("SL.TramPassenger")))){
                const V Gap=Rider->GetActorLocation()-Here;
                const double Buffer=Rider->ActorHasTag(FName(TEXT("SLMounted")))?235.:0.;
                const double Forward=Gap|Along;
                if(Forward>0. && FMath::Abs(Gap.Z)<316. &&
                   FMath::Abs(Gap.X*Along.Y-Gap.Y*Along.X)<174.+Buffer)
                    Free=FMath::Min(Free,FMath::Max(0.,Forward-670.-Buffer));
            }
            const double Goal=FTramRun::ApproachSpeed(829.,Free,162.,Dt);
            Speed=FMath::FInterpConstantTo(Speed,Goal,Dt,Goal<Speed?180.:123.);
            // Stops and parked objects remain hard bounds. A late runner
            // gets the same real braking distance as the tram.
            D+=Direction*FMath::Min(Limit,Speed*Dt);
            if(FMath::Abs(Stop-D)<.5){
                D=Stop;Speed=0.;Direction=-Direction;Wait=12.;
                UE_LOG(LogTemp,Display,TEXT("SL_BUS arrival=%s"),Service->Name(Direction>0.?0:1));
            }
        }
        if(!Local || Speed>0. || Wait==12.)Place(D);
        Signs.Towards(*Service,Direction>0.?1:0);
        Service->Step(D,Wait,Direction,false,Dt);
    }),1.f/90.f,FTimerManagerTimerParameters{true,true,.02f});
}
