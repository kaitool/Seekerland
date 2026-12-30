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
void BakeryLoaf(double X,double D,double H,int Seed,bool Front){
    const double Width=Front?13.+Seed%5:15.+Seed%9;
    const double Depth=Front?9.:8.+Seed%4,Height=Front?9.+Seed%5:12.+Seed%7;
    const V Base(X,D,H),Up(0,0,Height);
    const EFinish Crust=Seed%6==0?Oak:Seed%3==1?Terracotta:Lamella;
    const int Steps=Front?12:8;
    auto Edge=[&](int J){
        const double T=2.*UE_DOUBLE_PI*J/Steps+Seed*.37;
        return V(Width*FMath::Cos(T),Depth*FMath::Sin(T),0);
    };
    V A=Edge(0);
    for(int J=0;J<Steps;++J){
        const V B=Edge(J+1),N=A+B;
        const V P=Base+Up*.39,Q=Base+Up*.84,T=Base+Up;
        Face(Crust,Base+A*.87,Base+B*.87,P+B,P+A,N);
        Face(Crust,P+A,P+B,Q+B*.74,Q+A*.74,N);
        Face(Crust,Q+A*.74,Q+B*.74,T+B*.001,T+A*.001,V::UpVector);
        A=B;
    }
    // Flour in the diagonal scoring, only on the near trays.
    if(Front)for(double Offset:{-.36,0.,.36}){
        const V M=Base+Up*(1.008-FMath::Abs(Offset)*.21)+V(Width*Offset,0,0);
        const V U(1.7,Depth*.45,0),W(1,0,0);
        Face(Canvas,M-U-W,M-U+W,M+U+W-Up*.034,M+U-W-Up*.034,V::UpVector);
    }
}

void BakeryDisplay(){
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
    const TCHAR* Kettle=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_GooseneckKtl.SM_TerrazzoCafeCounterStarter_GooseneckKtl");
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
    Box(Graphite,-530,530,20,25,34,269);
    for(int Row=0;Row<4;++Row){
        const double Z=57.+Row*49.;
        Box(WalnutSeat,-520,520,25,90,Z-6,Z);
        Box(Honey,-509,509,79,86,Z-8,Z-6);
        Box(Alloy,-520,520,88,91,Z,Z+4);
        for(int J=0;J<22;++J){
            const int Seed=J*13+Row*7+J*Row;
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
            if(Seed%3)Print(Ink,7,16,13,17,.5);
        }
    }
}
