// Weihergasse 4. The long side of the surveyed dining room faces the courtyard.
// Keep the two mature trees in the terrain layer. One slab carries all the planks.
void Weihergasse(){
    Frame(V(-51200,9250,0),V(-49200,9250,0));
    Box(Slate,112,1980,68,745,290,349);
    Box(Stone,140,620,12,268,609,651);
    Block(1034,36,489,986,32,171);
    for(double X:{870.,1350.})Block(X,608,382,105,104,43);
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

    const V Front=V::RightVector,Up=V::UpVector;
    auto Panel=[&](int Id,double L,double R,double Depth,double Low,double High){
        Face(Id,V(L,Depth,Low),V(R,Depth,Low),V(R,Depth,High),V(L,Depth,High),Front);
    };
    // Split the curtain wall into a recessed entry and two rows of fixed lights.
    Panel(Recess,45,2020,20,310,932);
    for(int I=0;I<12;++I){
        const double X=73.+160.*I;
        const bool Door=I==1 || I==2;
        Panel(I%3==2?DeepGlass:Glass,X+5,X+155,28,Door?349.:376.,584);
        Panel(DeepGlass,X+5,X+155,28,682,866);
        Box(Oak,X-5,X+5,23,62,342,891);
        if(Door){
            Panel(Chalk,X+6,X+154,32,457,461);
            const double Grip=I==1?X+137:X+23;
            Rod(Brass,V(Grip,41,423),V(Grip,41,478),2.7);
            for(double H:{423.,478.})Rod(Brass,V(Grip,29,H),V(Grip,41,H),2.7);
        }else{
            Box(WalnutSeat,X+5,X+155,24,56,344,376);
            Panel(Linen,X+5,X+23+(I%3)*17,31,377,584);
        }
        for(int J=1;J<4;++J)Box(Oak,X+40.*J-3,X+40.*J+3,28,59,670,884);
    }
    Box(Oak,1988,1998,23,62,342,891);
    for(double Z:{584.,658.,868.})Box(Z==584.?CopperShade:Oak,44,2010,27,66,Z,Z+17.);
    Box(CopperShade,40,2015,14,72,913,942);
    Box(SageMetal,136,624,266,273,609,653);
    Letter(TEXT("JUGENDHERBERGE"),V(380,274,632),29,FColor(255,243,209));
    for(double X:{219.,381.,543.})Box(LitShade,X-41,X+41,105,116,605,609);

    // Use one quad per plank. The collision surface has no joints that can catch a wheel.
    for(int I=0;I<34;++I){
        const double D=68.+19.9*I;
        Face(I%5==0?WornWood:Oak,V(112,D,349.6),V(1980,D,349.6),
             V(1980,D+19.1,349.6),V(112,D+19.1,349.6),Up);
    }
    Box(WornWood,112,1980,745,746,291,349);
    for(double X:{870.,1350.}){
        for(int J=-2;J<=2;++J)
            Box(WalnutSeat,X-105,X+105,601.+16.*J,615.+16.*J,418,425);
        for(double S:{-1.,1.}){
            Box(WalnutSeat,X-105,X+105,594.+90.*S,622.+90.*S,387,394);
            const double Leg=X+71.*S;
            Box(SageMetal,Leg-4,Leg+4,509,707,379,387);
            for(double Side:{-1.,1.})
                Rod(SageMetal,V(Leg,608+Side*61,349),V(Leg,608+Side*24,418),4.8,5);
        }
        // Folded menu in a brass holder on each table.
        Box(Brass,X-53,X-33,603,613,425,428);
        Box(Linen,X-51,X-35,607,609,428,451);
        for(int J=0;J<4;++J)Panel(J?Lead:Oxblood,X-49,X-38,609.4,446.-4.*J,447.-4.*J);
    }

    // Breakfast on the two existing trestles. The western table carries a
    // centre pole. Its 276 cm shade stays clear of the guide and hostel guest.
    const TCHAR* Umbrella=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_04_Striped_Canvas_Market_Umbrella.SM_A_04_Striped_Canvas_Market_Umbrella");
    const TCHAR* Tray=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CroissantTray.SM_TerrazzoCafeCounterStarter_CroissantTray");
    const TCHAR* Saucer=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CupSaucerPair.SM_TerrazzoCafeCounterStarter_CupSaucerPair");
    const TCHAR* Mug=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_MugStoneware.SM_TerrazzoCafeCounterStarter_MugStoneware");
    Rod(Brass,V(870,608,425),V(870,608,426.3),7.,14);
    if(SLFab::Exists(Umbrella))QuartierProp(Umbrella,V(870,608,349.6),264.2,0.,276.);
    else{
        Rod(Oak,V(870,608,349.6),V(870,608,611),2.5,8);
        auto Point=[](int J,double R,double H){
            const double T=J*UE_DOUBLE_PI/8.;
            return V(870.+R*FMath::Cos(T),608.+R*FMath::Sin(T),H);
        };
        for(int J=0;J<16;++J){
            const int Shade=J%4<2?Canvas:SageMetal;
            const V A=Point(J,135.,569.),B=Point(J+1,135.,569.);
            const V C=Point(J+1,3.,611.),D=Point(J,3.,611.);
            for(double S:{-1.,1.})Face(Shade,A,B,C,D,Up*S);
            Face(Shade,A-Up*8.,B-Up*8.,B,A,A-V(870,608,569));
        }
    }
    auto BreadBasket=[&](double X,double Y){
        Box(Oak,X-20.,X+20.,Y-13.,Y+13.,425.,427.);
        Box(Linen,X-19.,X+19.,Y-12.,Y+12.,427.,427.3);
        for(double D:{-6.,6.})for(double U:{-12.,0.,12.}){
            const V Bun(X+U,Y+D,427.3);
            Rod(Honey,Bun,Bun+Up*3.8,4.8,14);
            Rod(Chalk,Bun+V(-3,-1,3.9),Bun+V(3,1,3.9),.42,4);
        }
    };
    auto HotDrink=[&](double X,double Y){
        const V Base(X,Y,425.);
        Rod(Chalk,Base,Base+Up*8.,4.,14);
        Rod(WalnutSeat,Base+Up*8.,Base+Up*8.2,3.4,14);
    };
    if(SLFab::Exists(FCafeKit::Tarts))QuartierProp(FCafeKit::Tarts,V(922,607,425),5.6,-6.,47.);
    else BreadBasket(922.,607.);
    if(SLFab::Exists(Saucer)){
        QuartierProp(Saucer,V(789,622,425),7.4,31.,15.);
        QuartierProp(Saucer,V(847,585,425),7.4,-22.,15.);
    }else{HotDrink(789.,622.);HotDrink(847.,585.);}
    if(SLFab::Exists(FCafeKit::Jug))QuartierProp(FCafeKit::Jug,V(853,626,425),17.2,-39.,16.);
    if(SLFab::Exists(Tray))QuartierProp(Tray,V(1360,606,425),6.8,8.,50.);
    else BreadBasket(1360.,606.);
    if(SLFab::Exists(Mug)){
        QuartierProp(Mug,V(1320,629,425),9.5,17.,12.);
        QuartierProp(Mug,V(1404,592,425),9.5,-50.,12.);
    }else{HotDrink(1320.,629.);HotDrink(1404.,592.);}
    if(SLFab::Exists(FCafeKit::Paperback))QuartierProp(FCafeKit::Paperback,V(1270,595,425),2.5,-16.,21.);
    if(SLFab::Exists(FCafeKit::Glass))QuartierProp(FCafeKit::Glass,V(1277,626,425),8.,11.,8.);
    // A folded route sketch across the eastern place setting. The paper,
    // map grid and river line share each fold even without the optional packs.
    for(int J=0;J<4;++J){
        auto MapPoint=[J](double U,double D,double H){
            return V(1396.+11.*(J+U),611.+D,425.15+H+1.6*(J%2?1.-U:U));
        };
        auto Strip=[&](int Mat,double U,double W,double L,double R,double D,double H){
            Face(Mat,MapPoint(U,L,H),MapPoint(W,R,H),MapPoint(W,R+D,H),MapPoint(U,L+D,H),Up);
        };
        Strip(J%2?Canvas:Chalk,0.,1.,0.,0.,28.,0.);
        for(double Y:{4.,10.,16.,22.})Strip(SageMetal,0.,1.,Y,Y,.26,.05);
        constexpr double River[]={12.,5.,13.,22.,14.};
        Strip(RailBlue,0.,1.,River[J],River[J+1],2.4,.1);
        Strip(Vermilion,0.,1.,21.-3.*J,18.-3.*J,.6,.16);
    }
}
