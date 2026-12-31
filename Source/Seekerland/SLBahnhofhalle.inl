// FBuilder, centimetres. The services and two shops use the existing hall
// batches. No new lights, actors or collision surfaces on the walking route.
void MeetingSeat(V Centre){
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    // Radial section of the red seat. The old top was a floating sheet,
    // with two open ends and the entire inner face missing.
    struct FProfile {double Z,Inner,Outer; EFinish Finish;};
    constexpr FProfile Profile[]={
        {0.,92.,128.,PowderSteel},{6.,92.,128.,Alloy},
        {8.,87.,133.,HonedLimestone},{34.,87.,133.,Graphite},
        {36.,87.,133.,Oxblood},{37.,84.,136.,Vermilion},
        {41.,84.,136.,Vermilion},{43.,85.,135.,Vermilion},
        {44.,87.,133.,Vermilion}
    };
    constexpr int Steps=56;
    const V Up=V::UpVector;
    auto Radial=[](int K){
        const double T=UE_DOUBLE_PI*(K-10)/34.;
        return V(FMath::Cos(T),FMath::Sin(T),0);
    };
    V A=Radial(0);
    for(int K=0;K<Steps;++K){
        const V B=Radial(K+1);
        auto AtRim=[&](V N,double R,double Z){return Centre+N*R+Up*Z;};
        for(int J=1;J<int(UE_ARRAY_COUNT(Profile));++J){
            const FProfile& L=Profile[J-1];
            const FProfile& H=Profile[J];
            for(bool Outside:{true,false}){
                const double R=Outside?L.Outer:L.Inner,S=Outside?H.Outer:H.Inner;
                Face(L.Finish,AtRim(A,R,L.Z),AtRim(B,R,L.Z),AtRim(B,S,H.Z),AtRim(A,S,H.Z),
                     Outside?A+B:-(A+B));
            }
            if(K==0 || K==Steps-1){
                const V N=K==0?A:B;
                Face(L.Finish,AtRim(N,L.Inner,L.Z),AtRim(N,L.Outer,L.Z),
                     AtRim(N,H.Outer,H.Z),AtRim(N,H.Inner,H.Z),V(N.Y,-N.X,0)*(K==0?1.:-1.));
            }
        }
        const FProfile& Seat=Profile[UE_ARRAY_COUNT(Profile)-1];
        Face(Seat.Finish,AtRim(A,Seat.Inner,Seat.Z),AtRim(A,Seat.Outer,Seat.Z),
             AtRim(B,Seat.Outer,Seat.Z),AtRim(B,Seat.Inner,Seat.Z),Up);
        A=B;
    }
}

// In the hall frame z=7 is the floor of the east passage. Its sign hangs
// at x=4911, so the throat can wrap the concrete reveal without hiding text.
void NeuengassePortal(){
    constexpr double Centre=-5200.,Spring=219.,Half=237.;
    const V Front(-1,0,0);
    Box(WalnutSeat,4834,4840,-6010,-4706,290,412);
    for(int J=0;J<46;++J){
        const double Y=-5998.+28.*J;
        Box(Lamella,4828,4834,Y,Y+14,298,412);
    }
    struct FPortalLayer {double X,Inner,Outer; EFinish Finish;};
    constexpr FPortalLayer Layers[]={
        {4830.,109.,127.,Graphite},{4828.,101.,109.,Alloy},
        {4825.,96.,101.,Honey},{4827.,74.,96.,HonedLimestone}
    };
    for(const FPortalLayer& Band:Layers){
        const double A=Band.Inner,B=Band.Outer,X=Band.X;
        Box(Band.Finish,X,4842,Centre-Half,Centre+Half,Spring+A,Spring+B);
        for(double S:{-1.,1.}){
            const V P(X,Centre+Half*S,Spring),Side(0,S,0);
            const V U=P+Side*A,W=P+Side*B,Drop(0,0,Spring-7.);
            Face(Band.Finish,U,W,W-Drop,U-Drop,Front);
            if(B==127.){
                const V Back(12,0,0);
                Face(Graphite,W,W+Back,W+Back-Drop,W-Drop,Side);
            }
            const V Depth(4899.-X,0,0);
            if(A==74.)Face(Zinc,U,U+Depth,U+Depth-Drop,U-Drop,-Side);
            V N=Side;
            for(int J=1;J<=12;++J){
                const double T=J*UE_DOUBLE_PI/24.;
                const V M=Side*FMath::Cos(T)+V::UpVector*FMath::Sin(T);
                Face(Band.Finish,P+N*A,P+N*B,P+M*B,P+M*A,Front);
                if(A==74.)Face(Zinc,P+N*A,P+M*A,P+M*A+Depth,P+N*A+Depth,-(N+M));
                N=M;
            }
        }
    }
    // The dial on the wide north pier repeats the hands of the main board.
    Box(HonedLimestone,4837,4841,-6005,-5570,7,296);
    Box(HonedLimestone,4837,4841,-4830,-4710,7,296);
    Box(Graphite,4834,4838,-6005,-5570,7,32);
    Box(Graphite,4834,4838,-4830,-4710,7,32);
    const V Hub(4815,-5778,206);
    Rod(Graphite,Hub-Front*23.,Hub,69,36);
    Rod(Alloy,Hub,Hub+Front*3.,64,36);
    Rod(Canvas,Hub+Front*3.,Hub+Front*5.,60,36);
    auto Dial=[&](double Angle,double R,double Depth){
        return Hub+V(-Depth,R*FMath::Sin(Angle),R*FMath::Cos(Angle));
    };
    for(int J=0;J<60;++J){
        const double T=J*UE_DOUBLE_PI/30.;
        const V Across(0,FMath::Cos(T),-FMath::Sin(T));
        const V P=Dial(T,56.,6.),Q=Dial(T,J%5?51.:41.,6.),D=Across*(J%5?.85:2.5);
        Face(Recess,P-D,P+D,Q+D,Q-D,Front);
    }
    Rod(Recess,Dial(5.34,-8,9),Dial(5.34,36,9),4.,8);
    Rod(Recess,Dial(1.12,-7,11),Dial(1.12,49,11),3.,8);
    Rod(Vermilion,Dial(3.7,-8,15),Dial(3.7,45,15),1.4,7);
    Rod(Vermilion,Dial(3.7,45,14),Dial(3.7,45,17),7.,16);
}

void AtriumBeltEnd(V Foot,V Up,double Sign){
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    const V Tip(0,Sign*24.,0),Hub=Foot+Tip+Up-V(0,0,29);
    Rod(Lead,Foot,Foot+Up,5.);
    Rod(Recess,Foot+Up,Foot+Up+Tip,6.,9);
    V P=Foot+Up+Tip;
    for(int J=1;J<=10;++J){
        const double Angle=J*UE_DOUBLE_PI/10.;
        const V Q=Hub+V(0,Sign*FMath::Sin(Angle)*29.,FMath::Cos(Angle)*29.);
        Rod(Recess,P,Q,6.,9);
        P=Q;
    }
    const V Toe=Foot+Tip;
    Box(PowderSteel,Toe.X-8,Toe.X+8,Toe.Y-13,Toe.Y+13,Toe.Z-5,Toe.Z+38);
    Box(Brass,Toe.X-7,Toe.X+7,Toe.Y-14,Toe.Y+14,Toe.Z+19,Toe.Z+24);
}

void GalleryCeiling(){
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    NeuengassePortal();
    // The two galleries have different depths. Keep the central skylight
    // unobstructed and terminate the oak fins short of the two shop fascias.
    for(bool East:{true,false}){
        const double L=East?3850.:1868.,R=East?4440.:2040.;
        for(double X=L;X+10.<R;X+=22.){
            Box(Lamella,X,X+9,-5950,-1170,396,412);
            Box(WalnutSeat,X+1,X+8,-5950,-1170,394,396);
        }
        if(!East){
            Box(Honey,1946,1964,-5900,-1210,391,394);
            continue;
        }
        // Broad, recessed pendant diffusers, one per structural bay. Rod
        // caps its second end, hence the downward direction on the lens.
        for(int J=0;J<6;++J){
            const V Base(4148,-1460.-J*850.,394);
            Rod(Graphite,Base,Base-V(0,0,9),89,24);
            Rod(Brass,Base-V(0,0,8),Base-V(0,0,12),87,24);
            Rod(Honey,Base-V(0,0,12),Base-V(0,0,14),79,24);
            SLFab::Spot(Host,At(Base-V(0,0,20)),At(Base-V(0,0,386)),
                        10800.f,610.f,3540.f,J==2?1540.f:2290.f,J==2);
        }
        for(double X:{3894.,4380.}){
            Box(PowderSteel,X-10,X+10,-5950,-1170,388,395);
            for(int J=0;J<12;++J){
                const double Y=-1194.-J*397.;
                Box(Honey,X-6,X+6,Y-369,Y,386,388);
            }
        }
    }
}

// Shop coordinates, X across the counter, D towards the customer.
// Each loaf shares vertices around its shoulder. Keep the scored crowns in the
// same opaque sections as the counter so the 80+ loaves cost no extra draws.
void BakeryLoaf(double X,double D,double H,int Seed,bool Front){
    // One tart tray takes the place of the two middle rolls. At installations
    // without the pastry kit, the pair remains on the original marble slab.
    if(Front && FMath::Abs(X)<35.){
        const TCHAR* Tarts=FCafeKit::Tarts;
        if(SLFab::Exists(Tarts)){
            if(X<0.)QuartierProp(Tarts,V(0,D,H),8.,-3.,51.);
            return;
        }
    }
    const int Row=Front?0:FMath::RoundToInt32((H-99.)/48.);
    const int Kind=(int((X+530.)/(Front?130.:210.))+Row)%4;
    const bool Pair=Kind==3,Long=Kind==1;
    const double Turn=(Seed%5-2)*.061;
    const V U(FMath::Cos(Turn),FMath::Sin(Turn),0),W(-U.Y,U.X,0),Up=V::UpVector;
    const double Width=Pair?7.2:Long?(Front?17.:22.5):12.6+Seed%4;
    const double Depth=Pair?7.:Long?7.5:10.+Seed%3;
    const double Height=Pair?8.4:Long?10.:12.8+Seed%4;
    const int Steps=Front?16:12;
    // The underside rests flat on the board. Normals from the upper ellipsoid
    // remain continuous at the shoulder and the pole, even on the long batards.
    struct FSection {double Radius,Z,Lift;};
    constexpr FSection Bands[]={{.79,0.,-.32},{1.,.23,0.},{.924,.525,.383},
                                {.707,.775,.707},{.383,.941,.924}};
    const int Last=int(UE_ARRAY_COUNT(Bands))-1;
    for(int Piece=0;Piece<(Pair?2:1);++Piece){
        const V Centre=V(X,D+(Seed%3-1)*1.6,H)+U*(Pair?(Piece?7.6:-7.6):0.);
        const EFinish Crust=Kind==2?Oak:(Kind==0 && Seed%3==1)?WarmAshlar:WalnutSeat;
        FBatch& Dough=Parts[Crust];
        const int Start=Dough.P.Num();
        auto Vertex=[&](V Local,V Normal){
            const V P=Centre+Local;
            V Tan=(U-Normal*(Normal|U)).GetSafeNormal();
            if(Tan.IsNearlyZero())Tan=W;
            Dough.P.Add(At(P));
            Dough.N.Add(Axis(Normal));
            Dough.T.Emplace(Axis(Tan),false);
            Dough.UV.Emplace((P.X+.24*P.Z)*.013,(P.Y+.31*P.Z)*.013);
        };
        for(int J=0;J<Steps;++J){
            const double T=2.*UE_DOUBLE_PI*J/Steps;
            const double C=FMath::Cos(T),S=FMath::Sin(T);
            const V Rim=(U*Width*C+W*Depth*S)*(1.+.018*FMath::Sin(3.*T+Seed));
            for(const auto& Band:Bands){
                const V N=(U*C/Width+W*S/Depth)*Band.Radius+Up*(Band.Lift/(.77*Height));
                Vertex(Rim*Band.Radius+Up*(Band.Z*Height),N.GetSafeNormal());
            }
        }
        const int Crown=Dough.P.Num();
        Vertex(Up*Height,Up);
        for(int J=0;J<Steps;++J){
            const int A=Start+J*(Last+1),B=Start+((J+1)%Steps)*(Last+1);
            for(int K=0;K<Last;++K)
                Dough.I.Append({A+K,A+K+1,B+K+1,A+K,B+K+1,B+K});
            Dough.I.Append({A+Last,Crown,B+Last});
        }
        // Tapered, diagonal crumb openings follow the crown towards the glass.
        const int Cuts=Pair?1:Long?3:2;
        for(int K=0;K<Cuts;++K){
            auto Score=[&](int J,double Edge){
                const double T=J*.25;
                const double A=.48*(K-.5*(Cuts-1))+.31*(T-.5)+Edge*(.004+.068*FMath::Sin(T*UE_DOUBLE_PI));
                const double B=.82-1.22*T;
                const double Z=.23+.77*FMath::Sqrt(FMath::Max(.01,1.-A*A-B*B));
                return Centre+U*(Width*A)+W*(Depth*B)+Up*(Height*Z);
            };
            for(int J=0;J<4;++J)
                Face(Lime,Score(J,-1),Score(J,1),Score(J+1,1),Score(J+1,-1),Up);
        }
    }
}

// Bound wicker and upright Parisettes break the long horizontal shelf lines.
void BakeryBasket(V Foot){
    const V Up=V::UpVector;
    auto Rim=[](int J){
        const double T=2.*UE_DOUBLE_PI*J/20.;
        return V(FMath::Cos(T),FMath::Sin(T),0);
    };
    for(int J=0;J<20;++J){
        const V A=Rim(J),B=Rim(J+1);
        const V P=Foot+A*15.,Q=Foot+B*15.;
        const V R=Foot+B*20.+Up*26.,S=Foot+A*20.+Up*26.;
        Face(J%2?Oak:WalnutSeat,P,Q,R,S,A+B);
        Face(Oak,S,R,Q,P,-A-B);
        for(double T:{.09,.77,1.})Rod(WarmAshlar,FMath::Lerp(P,S,T),FMath::Lerp(Q,R,T),.82,5);
        Face(Oak,Foot+A*19.+Up*22.,Foot+B*19.+Up*22.,Foot+B*.001+Up*22.,Foot+A*.001+Up*22.,Up);
    }
    for(int K=0;K<5;++K){
        const V Away=Rim(4*K+1);
        const V Start=Foot+Away*8.+Up*16.;
        const V End=Foot+V(17.*Away.X,13.*Away.Y,57.+(K*11)%19);
        const V N=(End-Start).GetSafeNormal(),U=(V::RightVector^N).GetSafeNormal(),F=N^U;
        auto Edge=[&](double T){return F*FMath::Cos(T)+U*FMath::Sin(T);};
        const int Crust=K%2?WalnutSeat:WarmAshlar;
        Rod(Crust,Start,End,4.25,10);
        for(int J=0;J<10;++J){
            const V A=Edge(UE_DOUBLE_PI*J*.2),B=Edge(UE_DOUBLE_PI*(J+1)*.2);
            const V Q=End+N*2.9,T=End+N*4.3;
            Face(Crust,End+A*4.25,End+B*4.25,Q+B*3.,Q+A*3.,A+B+N);
            Face(Crust,Q+A*3.,Q+B*3.,T+B*.001,T+A*.001,N);
        }
        for(int J=0;J<3;++J){
            const V C=End-N*(6.+J*9.);
            const V A=C+Edge(-.61)*4.25-N*2.7,B=C+Edge(.61)*4.25+N*2.7;
            const V M=C+F*4.32;
            Face(Lime,A,M-N*.84,M+N*.84,A+N*.1,F);
            Face(Lime,M-N*.84,B,B+N*.1,M+N*.84,F);
        }
    }
}

void BakeryDisplay(){
    SLFab::Spot(Host,At(V(390,214,236)),At(V(366,112,124)),1240.f,276.f,3090.f,1830.f);
    SLFab::Spot(Host,At(V(-390,214,236)),At(V(-392,110,99)),1240.f,276.f,3090.f,1830.f);
    // Vertical staves behind the shelves. Small dark price tabs on the lip.
    Box(WalnutSeat,-530,530,20,22,90,299);
    for(int I=-12;I<=12;++I)Box(Lamella,I*42.-1,I*42.+1,22,23.5,91,299);
    for(int I=0;I<4;++I){
        const double H=99.+48.*I;
        for(double X:{-388.,-142.,112.,373.}){
            Box(Graphite,X-24,X+24,61,63,H-9,H+4);
            Box(Canvas,X-19,X+5,63,64,H-3,H);
            Box(Brass,X+10,X+19,63,64,H-5,H);
        }
    }
    for(double X:{-356.,356.}){
        Rod(Brass,V(X-175,384,104),V(X+175,384,104),2.,8);
        Box(Lamella,X-171,X+171,380,382,84,95);
    }
    // The low window cases end at x = +/-179. Keep the centre open
    // and all the pastries behind the glazing at y = 378.
    const TCHAR* Dome=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CakeDomeStnd.SM_TerrazzoCafeCounterStarter_CakeDomeStnd");
    const TCHAR* Tray=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CroissantTray.SM_TerrazzoCafeCounterStarter_CroissantTray");
    const TCHAR* Kettle=FCafeKit::Kettle;
    BakeryBasket(V(-439,351,110));
    const TCHAR* Flowerpot=FCafeKit::Pot;
    const TCHAR* Fern=FCafeKit::Fern;
    if(SLFab::Exists(Flowerpot) && SLFab::Exists(Fern)){
        QuartierProp(Flowerpot,V(450,351,110),27.,0.,34.);
        QuartierProp(Fern,V(450,351,133),24.,0.,48.);
    }
    if(SLFab::Exists(Dome)){
        QuartierProp(Dome,V(-245,351,110),31.,12.,33.);
        QuartierProp(Dome,V(346,350,110),35.,-8.,37.);
    }
    if(SLFab::Exists(Tray)){
        QuartierProp(Tray,V(-311,350,110),8.,-4.,49.);
        QuartierProp(Tray,V(279,350,110),8.,5.,49.);
    }else{
        BakeryLoaf(-311,350,110,3,true);
        BakeryLoaf(279,350,110,5,true);
    }
    if(SLFab::Exists(Kettle))QuartierProp(Kettle,V(464,119,96),20.,-23.,28.);
    const TCHAR* Espresso=FCafeKit::Espresso;
    if(SLFab::Exists(Espresso)){
        QuartierProp(Espresso,V(366,117,96),49.,0.,92.);
        const TCHAR* Mug=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_MugStoneware.SM_TerrazzoCafeCounterStarter_MugStoneware");
        if(SLFab::Exists(Mug)){
            QuartierProp(Mug,V(427,132,96),11.,-23.,14.);
            QuartierProp(Mug,V(299,124,96),10.,34.,13.);
        }
        return;
    }

    // Two group heads, brass gauges, cup rack and drip tray. Keep entirely
    // inside the existing counter footprint so the customer can browse.
    Box(PowderSteel,302,430,84,137,96,106);
    Box(Graphite,308,424,84,109,106,148);
    Box(Vermilion,304,428,84,144,133,154);
    Rod(Alloy,V(304,144,148),V(428,144,148),4.,12);
    for(double X:{333.,395.}){
        Rod(Alloy,V(X,130,133),V(X,130,127),10.,16);
        Rod(Lead,V(X,133,129),V(X+21,149,129),2.,7);
        Rod(Graphite,V(X,145,144),V(X,150,144),8.,16);
        Rod(Canvas,V(X,150,144),V(X,151,144),6.,16);
        Rod(Lead,V(X,152,144),V(X+3,152,148),.8,5);
        Rod(Chalk,V(X,128,106),V(X,128,119),8.,16);
        Rod(Oak,V(X,128,119),V(X,128,119.6),6.,16);
    }
    for(int J=0;J<5;++J){
        const double X=318.+24.*J;
        Rod(Chalk,V(X,105,154),V(X,105,170),8.,16);
        Rod(Recess,V(X,105,170),V(X,105,170.5),6.,16);
    }
}

void KioskPress(){
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    // A sloping news rack. Single faces for printed details instead of a
    // component or a whole solid per stripe. One seed per title, not per row.
    constexpr EFinish Covers[]={RailShade,Oxblood,Canvas,Vermilion,Pine,Chalk,DeepGlass,Copper};
    // Low piles of pocket books on the existing counters, clear of the tills.
    const TCHAR* Novel=FCafeKit::Paperback;
    const TCHAR* Atlas=FCafeKit::Atlas;
    const bool HasNovel=SLFab::Exists(Novel),HasAtlas=SLFab::Exists(Atlas);
    const bool HasStacks=SLFab::Exists(SLFab::Leather) && SLFab::Exists(SLFab::Paperback);
    SLFab::Strip(Host,At(V(0,319,286)),Along,318.f,36.f,2880.f,395.f,3660.f,1710.f);
    for(int K=0;K<4;++K){
        const double X=K<2?-260.-K*35.:413.+(K-2)*36.;
        const double D=324.+(K%3)*7.;
        if(HasStacks){
            // A low folio and a paperback lie on separate supports next to each till.
            QuartierProp(K%2?SLFab::Paperback:SLFab::Leather,V(X,D,113),K%2?3.4:4.5,K%2?8.:-8.,27.);
            continue;
        }
        const int Books=4+(K*3)%5;
        for(int J=0;J<Books;++J){
            const double Z=113.+J*3.2,U=X+FMath::Sin(double(J+K));
            Box(Canvas,U-10,U+10,D-14,D+14,Z,Z+2.8);
            Box(Covers[(J*3+K)%8],U-10.4,U+10.4,D-14.2,D+14.2,Z+2.8,Z+3.2);
        }
        const V Top(X,D,113.+Books*3.2);
        if(K%2 && HasNovel)QuartierProp(Novel,Top,3.4,8.,28.);
        if(!(K%2) && HasAtlas)QuartierProp(Atlas,Top,4.8,-9.,28.);
    }
    Box(Graphite,-530,530,20,25,34,269);
    for(int Row=0;Row<4;++Row){
        const double Z=57.+Row*49.;
        Box(WalnutSeat,-520,520,25,90,Z-6,Z);
        Box(Honey,-509,509,79,86,Z-8,Z-6);
        Box(Alloy,-520,520,88,91,Z,Z+4);
        for(int J=0;J<22;++J){
            const int Seed=J*13+Row*7+(J*17+Row*23)%11;
            if(Seed%23==17)continue;
            const double X=-485.+J*46.,H=35.+Seed%8;
            const EFinish Cover=Covers[Seed%8],Ink=(Cover==Canvas || Cover==Chalk)?Graphite:Canvas;
            auto Print=[&](EFinish Id,double L,double R,double Bottom,double Top,double Offset){
                auto Point=[&](double U,double V0){return V(X+U,85.-.32*V0+Offset,Z+V0);};
                Face(Id,Point(L,Bottom),Point(R,Bottom),Point(R,Top),Point(L,Top),V::RightVector);
            };
            Print(Cover,-19,19,0,H,0);
            Print(Ink,-17,Seed%2?8:17,H-8,H-3,.5);
            Print(Covers[(Seed+3)%8],-17,Seed%3?4:17,9,H-11,.5);
            Print(Ink,-17,Seed%2?4:12,5,7,.5);
            if(Seed%3)for(int I=0;I<4;++I)Print(Ink,6,15-I%2*3,10+3*I,11+3*I,.61);
            else Print(Covers[(Seed+5)%8],-11,11,12,H-14,.63);
        }
    }
}
