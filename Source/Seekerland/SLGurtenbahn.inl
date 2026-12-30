// Wabern, Mani-Matter-Platz 1. Swiss survey in cm. 2024 public entrance
// references: Gurtenbahn, BERNMOBIL and Garaventa. Interpretive foyer inside.
// Include alongside SLQuartiere.inl in the wall, trim and FBuilder passes.
#if defined(SL_QUARTIER_TRIM)
            if(FVector::DistSquared2D(Site,FVector(-45224,208170,0))<4.)continue;
            if(Site.X>=-43855. && Site.X<=-42154. && Site.Y>=207550. && Site.Y<=208140.){
                const double GuE=Site.X+42157.,GuR=Site.Y-208136.;
                const double GuU=-.8768647077*GuE-.4807372301*GuR,GuD=.4807372301*GuE-.8768647077*GuR;
                if(GuU>=-2. && GuU<=1765. && GuD>=-312. && GuD<=3.)continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            // Clip only the two end bays. Both returns, the lintels and sills remain.
            if(S==2 && X==-50400 && Y==201600){
                auto ToBay=[&](FVector Q){
                    const double GuE=Q.X+X+42157.,GuR=Q.Y+Y-208136.;
                    return FVector(-.8768647077*GuE-.4807372301*GuR,.4807372301*GuE-.8768647077*GuR,Q.Z);
                };
                TArray<int32> GurtenKept;
                GurtenKept.Reserve(Indices.Num()+84);
                int32 PortalFaces[2]={};
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    const bool UpperBay=ToBay(P[Tri[0]]).X>1000.;
                    auto OnBay=[&](FVector Q){
                        const FVector W=ToBay(Q);
                        return UpperBay?(W.X>1494. && W.X<1765. && FMath::Abs(W.Y+307.)<3.):
                                    (W.X>-2. && W.X<263. && FMath::Abs(W.Y)<3.);
                    };
                    if(!OnBay(P[Tri[0]]) || !OnBay(P[Tri[1]]) || !OnBay(P[Tri[2]])){
                        GurtenKept.Append(Tri,3);continue;
                    }
                    ++PortalFaces[UpperBay?1:0];
                    WellFragments(Tri,GurtenKept,[&](FVector Q,int Edge){
                        const FVector W=ToBay(Q);
                        const double GuU=W.X-(UpperBay?1630.:130.);
                        return Edge==0?GuU+85.:Edge==1?85.-GuU:Edge==2?W.Z-7343.:7602.-W.Z;
                    });
                }
                if(PortalFaces[0]==2 && PortalFaces[1]==2)Indices=MoveTemp(GurtenKept);
            }
#else
void Gurtenbahn()
{
    Frame(V(-42157,208136,0),V(-42385,208011,0));
    const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    // Shared collision in visual and headless worlds. Keep both 170 cm doors open.
    Box(Stone,0,330,0,122,7196,7352);
    for(int I=0;I<8;++I){
        const double Y=122.+32.*I,H=7337.-15.*I;
        Box(Stone,0,330,Y,Y+32,7196,H);
        if(Draw){
            Box(GraniteBase,1,329,Y,Y+32,H+.04,H+.43);
            Box(PaleStone,1,329,Y+27,Y+32,H+.43,H+.69);
            Box(Recess,1,329,Y+32,Y+32.4,H-5,H-3);
        }
    }
    Box(Stone,0,261,-310,0,7210,7352);
    Box(Stone,261,505,-310,-53,7200,7352);
    Box(Stone,505,750,-310,-106,7200,7352);
    Box(Stone,750,1000,-310,-179,7200,7352);
    Box(Stone,1000,1242,-310,-211,7200,7352);
    Box(Stone,1242,1499,-310,-260,7200,7352);
    Box(Stone,0,1760,-526,-310,7200,7352);
    Box(Stone,63,1530,-690,-526,7200,7352);
    Box(Stone,1499,1760,-310,-287,7200,7352);
    // Ramp follows the stepped front on the uphill side of the square.
    const V A(1505,-287,7352),B(1755,-287,7352),Run(0,1320,-184.8),Down(0,0,118);
    Face(Stone,A,B,B+Run,A+Run,V::UpVector);
    Face(Stone,A,A+Run,A+Run-Down,A-Down,-V::ForwardVector);
    Face(Stone,B,B+Run,B+Run-Down,B-Down,V::ForwardVector);
    Face(Stone,A+Run,B+Run,B+Run-Down,A+Run-Down,V::RightVector);
    const V Mid=(A+B+Run)*.5;
    for(double X:{7.,323.}){
        Block(X,65,7400,4.,53.,50.);
        Block(X,245,7340,142.,4.,50.,V(0,256,-120));
    }
    for(double X:{1509.,1751.})Block(X,Mid.Y,Mid.Z+46,Run.Size()*.5,5.,48.,Run);
    // Rising platform to the left of a closed bank of glazed automatic doors.
    Box(Stone,29,70,-699,-400,7170,7754);
    Box(Stone,36,196,-716,-690,7170,7754);
    Box(Stone,591,1542,-716,-690,7170,7754);
    Box(Stone,1516,1542,-690,-525,7170,7754);
    Box(Stone,1530,1760,-551,-526,7170,7754);
    Box(Stone,1731,1764,-526,-310,7170,7754);
    Box(Stone,166,196,-1210,-695,7200,7754);
    Box(Stone,591,610,-1210,-696,7200,7754);
    Box(Stone,196,591,-1210,-1190,7200,7754);
    for(int I=0;I<8;++I){
        const double H=7366.+I*14.,D=-690.-I*40.;
        Box(Stone,196,591,D-40,D,7210,H);
        if(Draw){
            Box(GraniteBase,196,591,D-40,D,H,H+.4);
            Box(TrafficYellow,196,591,D-6,D,H+.4,H+.67);
        }
    }
    Box(Stone,196,591,-1190,-1010,7210,7464);
    Box(Stone,196,591,-1190,-690,7737,7747);
    Box(Stone,37,1725,-690,-310,7737,7747);
    Box(Stone,15,260,-310,0,7737,7747);
    const V FenceStep(-129,390,0);
    for(int I=0;I<3;++I){
        const V L(-186.-129.*I,390.*I,7333.-I*18.);
        const V R=L+FenceStep,M=(L+R)*.5;
        Block(M.X,M.Y,M.Z+15,206,13,128,FenceStep);
        if(!Draw)continue;
        const V Side(15,5,0),Drop(0,0,202);
        Face(Concrete,L+Side,R+Side,R+Side-Drop,L+Side-Drop,Side);
        Face(GraniteBase,L-Side,L+Side,R+Side,R-Side,V::UpVector);
        Face(Grey,R+Side,R-Side,R-Side-Drop,R+Side-Drop,V::RightVector);
        QuartierProp(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_Fence_ChainLink_A03_N1.SM_Fence_ChainLink_A03_N1"),
                     M-V(0,0,2),144.,108.30,411.);
    }
    Block(-52,108,7352,39,80,131);
    Block(25,38,7400,16,16,49);
    if(!Draw)return;
    QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03"),V(-305,195,7430),139.,123.,212.);
    QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03"),V(-565,975,7285),148.,42.,196.);
    QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),V(-254,91,7402),56.,217.,61.);
    auto Panel=[&](int Id,double L,double R,double Y,double Lo,double Hi){
        Face(Id,V(L,Y,Lo),V(R,Y,Lo),V(R,Y,Hi),V(L,Y,Hi),V::RightVector);
    };
    auto Rail=[&](V L,V R,int PostsN,bool SharedStart=false){
        for(int J=SharedStart?1:0;J<=PostsN;++J){
            const V P=FMath::Lerp(L,R,double(J)/PostsN);
            Rod(Alloy,P-V(0,0,4),P+V(0,0,98),2.,7);
        }
        for(double Z:{62.,98.})Rod(Alloy,L+V(0,0,Z),R+V(0,0,Z),2.3,8);
    };
    for(double X:{7.,323.}){
        Rail(V(X,12,7352),V(X,117,7352),1);
        Rail(V(X,117,7352),V(X,373,7232),3,true);
    }
    for(double X:{1509.,1751.}){
        const V L(X,-287,7352);
        Rail(L,L+Run,10);
        Face(Concrete,L,L+Run,L+Run+V(0,0,11),L+V(0,0,11),V::ForwardVector);
    }
    for(int I=0;I<18;++I){
        const V L=A+Run*(I/18.)+V(0,0,.6),R=L+(B-A),D=Run*.055;
        Face(I%5?Concrete:Grey,L,R,R+D,L+D,V::UpVector);
    }
    // Staggered 2.4 m bays. Glazing follows the survey recesses and keeps the side returns.
    const double Edge[]={0,260,504,749,1000,1242,1497,1762};
    const double Depth[]={0,-52,-105,-178,-211,-260,-307};
    for(int K=0;K<7;++K){
        const double L=Edge[K],R=Edge[K+1],D=Depth[K],U=(L+R)*.5;
        const bool Portal=K==0 || K==6;
        const double Low=Portal?7641.:K==4?7349.:7358.;
        for(int J=0;J<4;++J){
            const double X=L+J*(R-L)/4.,T=X+(R-L)/4.;
            Panel((K+J)%5?Glass:DeepGlass,X,T,D+5,Low,7826);
            Panel(ShopPane,X+3,T-3,D+8,Low,7826);
            Box(Graphite,X,X+4,D+3,D+13,Low,7836);
            Panel(Alloy,X+3,X+4,D+13.4,Low,7826);
            Panel(Chalk,X+5,T-2,D+9,7692,7693.2);
        }
        Box(Graphite,R-5,R,D+2,D+14,Low,7838);
        Box(Graphite,L,R,D+2,D+14,7824,7844);
        Box(Zinc,L-1,R+1,D,D+18,7844,7851);
        if(K)Box(Graphite,L-3,L+3,D+2,Depth[K-1]+9,7240,7844);
        if(!Portal){
            Box(Concrete,L,R,D+1,D+8,7190,Low-4);
            Box(Graphite,L,R,D+3,D+13,Low-5,Low);
            Box(DeepGlass,L+1,R-1,D-6,D-4,7352,7720);
            if(K%2)Patina(TEXT("WaterStain_03"),V(L+47,D+8,7329),55,51,1,.31);
            continue;
        }
        const double X=K?1630.:130.;
        Box(Graphite,L,R,D+1,D+17,7599,7642);
        Box(PowderSteel,L,R,D-12,D+8,7599,7604);
        for(double S:{-1.,1.}){
            const double M=X+105.*S;
            Box(Graphite,M-20,M+20,D-8,D+16,7346,7601);
            Panel(DeepGlass,M-17,M+17,D+17,7364,7593);
            Box(ShopPane,M-17,M+17,D+18,D+20,7360,7595);
            Box(Alloy,M-17,M+17,D+20,D+22,7441,7454);
            for(int I=0;I<6;++I)Panel(Chalk,M-16+I*6,M-14+I*6,D+22,7482,7485);
        }
        Box(GraniteBase,X-85,X+85,D-9,D+12,7352,7352.7);
        Box(Lead,X-59,X+59,D+17,D+19,7609,7632);
        Letter(K?TEXT("AUSGANG"):TEXT("EINGANG"),V(X,D+20,7621),14,FColor::White);
        Box(SbbBlue,L+4,L+21,D+17,D+21,7514,7528);
        Letter(TEXT("1"),V(L+12.5,D+22,7521),10,FColor::White);
    }
    // White lettering and the opposed rising red ribs of the station sign.
    for(double S:{-1.,1.})for(int K=0;K<4;++K){
        const double X=130.+S*(12.+19.*K),Z=7734.+S*24.,H=S*(9.+7.*K);
        Box(Vermilion,X-8,X+8,14,23,FMath::Min(Z,Z+H),FMath::Max(Z,Z+H));
    }
    Letter(TEXT("GURTENBAHN"),V(130,25,7734),30.,FColor::White);
    // Measured brick return. Static cable wheel on the red parapet.
    Box(KilnRed,-8,10,-362,19,7219,7834);
    for(int K=0;K<38;++K)Panel(WarmAshlar,-8,10,19.3,7358.+12.*K,7359.+12.*K);
    Box(RedMetal,-89,-14,61,154,7218,7383);
    auto Wheel=[](int J,double R){return V(-53.,109.+R*FMath::Cos(UE_DOUBLE_PI*J/32.),7433.+R*FMath::Sin(UE_DOUBLE_PI*J/32.));};
    for(int I=0;I<32;++I){
        Rod(Chalk,Wheel(I,87),Wheel(I+1,87),4.5,6);
        if(I%4==0)Rod(Alloy,Wheel(I,0),Wheel(I,85),3.4,5);
    }
    Rod(Chalk,V(-75,109,7433),V(-31,109,7433),13.,14);
    for(double X:{-76.,-32.})Rod(Chalk,V(X,109,7382),V(X,109,7434),5.);
    // Small station-side litter bin under the number plate.
    Rod(Alloy,V(25,38,7352),V(25,38,7434),16.,18);
    Rod(Graphite,V(25,38,7434),V(25,38,7452),15.5,18);
    Rod(Alloy,V(25,38,7452),V(25,38,7456),16.,18);
    // Inside, backlit leaves, side guides, contrast markings and tactile strips.
    Box(ConcourseGranite,67,1515,-689,-312,7352.1,7352.45);
    Box(KilnRed,182,196,-1189,-690,7344,7735);
    Box(KilnRed,199,592,-1190,-1187,7464,7735);
    for(int J=0;J<6;++J){
        const double X=591.+154.*J;
        Box(PowderSteel,X,X+6,-690,-680,7352,7688);
        Panel(DeepGlass,X+6,X+154,-687,7356,7679);
        Panel(ShopPane,X+7,X+153,-684,7356,7679);
        for(double Z:{7434.,7510.})Panel(Alloy,X+8,X+151,-682,Z,Z+3);
        Panel(Vermilion,X+9,X+149,-681,7637,7647);
    }
    Box(Graphite,590,1522,-689,-677,7678,7736);
    Letter(TEXT("Gurten Kulm"),V(1038,-676,7706),29,FColor::White);
    for(int J=0;J<5;++J){
        const double D=-790.-J*74.;
        Box(Graphite,580,592,D,D+6,7400,7710);
        Box(FactoryGlass,589,591,D-68,D,7400,7706);
    }
    for(double X:{222.,550.})Rail(V(X,-687,7352),V(X,-1013,7464),4);
    for(double X:{232.,600.,966.,1334.,1643.}){
        Box(Lead,X-31,X+31,-482,-420,7730,7737);
        Box(Honey,X-29,X+29,-480,-422,7728,7730);
    }
    for(double X:{370.,389.,408.})Box(Chalk,X,X+5,-679,-386,7352.5,7352.8);
    Glow(V(398,-517,7651),5300.f,615.f,3380.f,2880.f);
    Glow(V(1349,-467,7656),4500.f,613.f,3630.f,2540.f);
    // Forecourt light panels. A fictional hill profile on the advertising bay.
    Box(Graphite,280,481,-48,-35,7365,7771);
    Panel(Chalk,285,476,-34,7370,7765);
    for(int I=0;I<23;++I){
        const double X=288.+I*8.;
        Panel(I<8?Myrtle:Thyme,X,X+8.,-33,7424.,7540.+65.*FMath::Sin(I*.17)+9.*FMath::Sin(I*.62));
    }
    Letter(TEXT("GURTEN"),V(380,-32,7718),30.,FColor(38,62,56));
    Letter(TEXT("Bern"),V(380,-32,7675),21.,FColor(38,62,56));
    Rod(Amber,V(418,-32,7624),V(418,-30,7624),22.,18);
    Box(Vermilion,306,365,-33,-30,7385,7405);
    Box(Graphite,372,455,-33,-30,7385,7390);
    Box(Graphite,372,433,-33,-30,7394,7399);
    // A slotted grate and flush expansion joints in the entrance landing.
    for(int I=0;I<31;++I){
        const double X=58.+6.*I;
        Box(Graphite,X,X+3.,76,92,7352,7352.6);
    }
    for(double X:{86.,143.,196.})Box(Zinc,X,X+2.,6,116,7352,7352.26);
    // White return on the west side of Mani-Matter-Platz, four double-height axes.
    Frame(V(-45362,208988,0),V(-45086,207352,0));
    PlasterSkin(PaintedPlaster,0,Span,4,7280,8516,7370);
    Box(Zinc,0,Span,2,23,8507,8525);
    Box(GraniteBase,0,Span,1,9,7290,7607);
    for(int K=0;K<4;++K){
        const double C=198.+413.*K;
        for(double Z:{7660.,8068.}){
            Box(Graphite,C-168,C+168,3,14,Z,Z+328);
            for(int J=0;J<4;++J){
                const double L=C-162.+82.*J;
                Panel((K+J)%3?DeepGlass:Glass,L,L+76.,15,Z+7,Z+321);
                Panel(Alloy,L,L+76.,16,Z+227,Z+230);
                Panel(ShopPane,L+2,L+74.,17,Z+9,Z+319);
            }
            Box(Zinc,C-172,C+172,5,26,Z-7,Z);
        }
        if(K>0)Patina(TEXT("WaterStain_02"),V(C-129,9,7541),61.,109.,1,.26);
    }
}
#endif
