// Hallwylstrasse 15. The south court is framed by the two surveyed wings.
// The visitor entrance and shelter interpret the January 2018 panorama.
void Nationalbibliothek(){
    Frame(V(-17992,60238,0),V(-14042,59558,0));
    const V Up=V::UpVector,Front=V::RightVector;
    constexpr double Centre=2700.,Landing=2985.;
    // Five tread surfaces, including the edge of the landing itself.
    Box(Slate,2120,3280,-4,330,2800,Landing);
    for(int J=1;J<=4;++J)
        Box(Slate,2120,3280,330.+34.*(J-1),330.+34.*J,2800,Landing-14.*J);
    Block(2515,367,3007,4,108,82);
    // Real headroom under the canopy, and a clear route along both handrail sides.
    Box(Stone,2110,3290,-5,386,3304,3324);
    for(double S:{-1.,1.}){
        Block(Centre+S*498,58,3145,74,61,160);
        Block(Centre+S*456,19,3145,36,22,160);
    }
    Block(Centre,11,3145,420,15,160);
    // Trim the hedge to the graded apron. It screens the lower windows but
    // ends before the stair edges. Only two collision shapes for the planting.
    Block(1090,364,2899,985,57,80);
    Block(4320,364,2897,984,57,80);
    for(double X:{1210.,4090.})Block(X,439,3102,7,7,215);
    // Slab and back feet of the cycle shelter. The road side remains open.
    Box(Stone,4300,5240,1710,2060,2850,2913);
    Box(Slate,4280,5260,1690,2074,3158,3167);
    for(double X:{4324.,4770.,5216.})Block(X,2010,3036,8,12,123);

    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    auto Panel=[&](int Id,double L,double R,double D,double Base,double Top){
        Face(Id,V(L,D,Base),V(R,D,Base),V(R,D,Top),V(L,D,Top),Front);
    };
    // The survey changes bearing by about 0.4 degrees at the eastern join.
    // Keep the facing beyond both substrate planes. Individual mullions
    // are quads, all sharing one section per finish.
    auto Ribbon=[&](double L,double R,double D,double H,int Bays,bool Upper){
        Panel(Upper?DeepGlass:Glass,L,R,D,H,H+173);
        Box(Lead,L-4,R+4,D-2,D+10,H-5,H);
        Box(Lead,L-4,R+4,D-2,D+10,H+173,H+179);
        const double Step=(R-L)/Bays;
        for(int J=0;J<Bays;++J){
            const double X=L+J*Step;
            if(!Upper || J%5==2 || J%9==7)
                Panel(J%3?Zinc:Concrete,X+5,X+Step-5,D+1,H+18.+(J%4)*10,H+172);
            if(Upper)for(int K=1;K<3;++K){
                const double A=X+Step*K/3.;
                Panel(Forged,A-2,A+2,D+2,H,H+173);
            }
            Panel(Concrete,X-6,X+6,D+3,H-4,H+178);
        }
        Panel(Concrete,R-6,R+6,D+3,H-4,H+178);
    };
    Panel(Chalk,-8,5467,6,2780,3773);
    Box(Lead,-3,5465,-12,22,3764,3777);
    Ribbon(16,2110,11,3130,8,false);
    Ribbon(3290,5445,11,3130,8,false);
    Ribbon(16,5445,11,3492,21,true);
    Panel(DeepGlass,2275,3125,26,Landing,3304);
    for(double S:{-1.,1.}){
        // Quarter-round returns from the recessed doors to the main elevation.
        auto Curve=[&](double A){return V(Centre+S*(575.-158.*FMath::Cos(A)),16.+158.*FMath::Sin(A),Landing);};
        for(int J=0;J<12;++J){
            const V A=Curve(PI*J/24.),B=Curve(PI*(J+1)/24.);
            Face(HonedLimestone,A,B,B+Up*319.,A+Up*319.,Front-V(S,0,0));
        }
        const double Jamb=Centre+S*276;
        Panel(Zinc,Jamb-9,Jamb+9,31,Landing,3304);
        Panel(Glass,FMath::Min(Jamb,Centre+S*418),FMath::Max(Jamb,Centre+S*418),29,Landing+12,3300);
        for(double Distance:{58.,162.}){
            const double X=Centre+S*Distance;
            Panel(Alloy,X-4,X+4,33,Landing,3203);
        }
        Rod(Alloy,V(Centre+S*61,41,3060),V(Centre+S*61,41,3134),2.4,6);
    }
    Panel(Zinc,2534,2866,33,3199,3207);
    Panel(Zinc,2280,3120,32,2985,2995);
    Panel(Lead,2110,3290,386.8,3320,3325);
    auto Title=[&](const TCHAR* Words,V P,double Size){
        if(auto* Sign=Letter(Words,P,Size,FColor(241,238,222))){
            Sign->SetCastShadow(false); Sign->SetCullDistance(3800.f);
        }
    };
    Title(TEXT("SCHWEIZERISCHE NATIONALBIBLIOTHEK"),V(Centre,39,3233),26);
    Title(TEXT("15"),V(Centre,38,3140),27);
    for(int J=0;J<=4;++J){
        const double D=330.+34.*J,H=Landing-14.*J;
        Box(Zinc,2122,3278,D-3,D+.4,H-2,H+.2);
    }
    for(double D:{270.,332.,454.}){
        const double Base=D<330?Landing:D<364?2971.:2929.;
        Rod(Alloy,V(2515,D,Base),V(2515,D,Landing+94.-FMath::Max(0.,D-330.)*14./34.),2.2);
    }
    Rod(Alloy,V(2515,255,3079),V(2515,330,3079),2.5);
    Rod(Alloy,V(2515,330,3079),V(2515,478,3018),2.5);
    for(double X:{1210.,4090.}){
        Rod(Zinc,V(X,439,2840),V(X,439,3290),4.5);
        Rod(Lead,V(X,439,3287),V(X,439,3298),13.);
        Rod(Canvas,V(X,439,3298),V(X,439,3337),14.,14);
    }
    for(double Begin:{105.,3336.}){
        Box(Myrtle,Begin,Begin+1968,307,421,2800,2966);
        for(int J=0;J<24;++J){
            const double L=Begin+82.*J;
            Box(J%3?Myrtle:Thyme,L,L+82,306,423,2965,2980+(J*5)%9);
        }
    }
    // Window ribbons on the side wings follow their own measured baselines.
    auto Wing=[&](V A,V B){
        Frame(A,B);
        Panel(Chalk,1,Span-1,5,2780,4509);
        for(double H:{3090.,3490.,3890.,4290.})Ribbon(40,Span-40,11,H,12,H>3400.);
    };
    Wing(V(-21671,61161,0),V(-17981,60500,0));
    Wing(V(-12544,59521,0),V(-8892,58863,0));

    // Each cycle uses the same registration as the rest of the playable fleet.
    Frame(V(-17992,60238,0),V(-14042,59558,0));
    for(double X:{4324.,4770.,5216.}){
        Box(Zinc,X-8,X+8,1998,2022,2913,3158);
        Rod(Zinc,V(X,2010,3107),V(X,1890,3157),7.,6);
        Box(Zinc,X-8,X+8,1694,2068,3147,3158);
    }
    for(int J=0;J<19;++J)Box(Zinc,4292+52.*J,4296+52.*J,1696,2070,3167,3171);
    for(double X:{4420.,4560.,4700.,4840.,4980.,5120.}){
        Rod(Lead,V(X,2023,2913),V(X,2023,2968),2.);
        Rod(Lead,V(X,2023,2968),V(X,1960,2968),2.);
        Rod(Lead,V(X,1960,2968),V(X,1960,2913),2.);
    }
    const V Back=At(V(4290,1954,0)),Aisle=At(V(4290,1710,0));
    Frame(Back,Aisle);
    Cycle(0,166,RailBlue,2913);
    Cycle(0,306,Vermilion,2913);
    Cycle(0,586,Pine,2913);
    Cycle(0,726,Oxblood,2913);
}
