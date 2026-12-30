// Jubiläumsstrasse 101. XY from the main and return walls in the Bern survey.
// Local X heads downhill. The walkway is built on the street, not the roof elevation.
void KaWeDe()
{
    const V Corner(-34832,124427,0), End(-33049,122864,0);
    Frame(Corner,Corner+(Corner-End));
    // The broad steps end at the same level as the entrance gallery.
    // Only the steps, the deck and the parapet block movement. Do not add
    // a second closed box across the original street or through the building.
    constexpr double Deck=1696.,StepRise=12.4;
    auto TreadZ=[=](int J){return Deck-(7-J)*StepRise;};
    for(int J=0;J<8;++J){
        const double X=-1360.+34.*J;
        Box(Stone,X,X+34,4,416,1508.,TreadZ(J));
    }
    Box(Stone,-1088,242,0,416,1350,Deck);
    Block(-534,407,Deck-100.,775.,11.,206.);
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    // Slender oxblood casements. Reveal the sill depth even at oblique angles.
    auto LightBand=[&](double L,double R,double Y,double Base,double Top,int CountX,double Reveal){
        Box(Recess,L,R,Y-2,Y+2,Base,Top);
        const double Pitch=(R-L)/CountX;
        for(int J=0;J<CountX;++J){
            const double A=L+Pitch*J,B=A+Pitch,M=(A+B)*.5;
            const int Mat=J%9==4?LitShade:J%4?DeepGlass:Glass;
            Face(Mat,V(A+3,Y+3,Base),V(B-3,Y+3,Base),V(B-3,Y+3,Top),V(A+3,Y+3,Top),V::RightVector);
            Box(Canvas,A,A+Reveal,Y+1,Y+18,Base,Top);
            for(double X:{A+Reveal+3.,M+Reveal*.5,B-3.})Box(Oxblood,X-2.7,X+2.7,Y+4,Y+9,Base,Top);
            for(double Z:{Base+3.,Top-(Top-Base)*.22,Top-3.})Box(Oxblood,A+Reveal,B,Y+5,Y+10,Z-2.5,Z+2.5);
            if(J%6==1)Box(Linen,A+Reveal,B,Y+10,Y+11,Top-26,Top);
            ++Windows;
        }
        Box(Zinc,L-5,R+5,Y,Y+21,Base-5,Base);
        Box(Cap,L-4,R+4,Y,Y+19,Top,Top+6);
    };
    // High west block. The ground drops by almost two metres along the facade.
    Box(Concrete,241,2301,401,412,1020,1572);
    Box(WornPlaster,241,2301,400,413,1572,2478);
    Box(Zinc,235,2309,390,432,2478,2486);
    LightBand(242,2208,414,1698,1888,15,21);
    LightBand(242,2208,414,2096,2287,15,21);
    LightBand(246,890,414,1431,1536,5,36);
    LightBand(1210,2178,414,1371,1518,7,37);
    for(double X:{975.,1094.}){
        Box(Oxblood,X-59,X+59,413,427,1305,1540);
        for(double Z:{1427.,1481.})Box(DeepGlass,X-49,X+49,427,429,Z,Z+40);
        for(double Z:{1324.,1362.,1400.})Box(RedMetal,X-57,X+57,427,430,Z,Z+3);
        Rod(Brass,V(X,432,1405),V(X,432,1422),1.8,6);
    }
    // Clerestory along the pool wing. Three circular openings at the far end.
    Box(PaintedPlaster,-4050,242,-6,8,1450,2224);
    Box(Concrete,-4050,242,7,12,1440,1665);
    Box(WarmAshlar,-4050,241,9,13,1948,2158);
    Box(Zinc,-4050,241,6,29,2223,2231);
    LightBand(-4026,221,16,2161,2219,12,10);
    LightBand(-2360,227,12,1718,1875,13,48);
    LightBand(-3990,-2450,12,1625,1849,9,11);
    for(double X:{-3168.,-2962.,-2756.}){
        Rod(Zinc,V(X,12,2019),V(X,21,2019),65.,24);
        Rod(DeepGlass,V(X,21,2019),V(X,23,2019),56.,24);
        Rod(Lead,V(X-54,25,2019),V(X+54,25,2019),2.1,5);
    }
    for(double X:{-2354.,-129.}){
        Rod(Lead,V(X,33,1605),V(X,33,2216),5.,7);
        for(int J=0;J<4;++J)Box(Zinc,X-8,X+8,19,37,1669+J*138,1674+J*138);
    }
    Letter(TEXT("Kunsteisbahn · Wellenbad · Dählhölzli"),V(-1004,26,1916),29.,FColor(118,44,45));
    // Masts, tension lines and two exhaust cowls on the parapet.
    for(int I=0;I<5;++I){
        const V Top(-3910.+960.*I,-212,2954.-13.*(I%2));
        Rod(Forged,V(Top.X,Top.Y,2215),Top,6.,7);
        Rod(Zinc,Top,V(Top.X-164,-508,2224),1.7,4);
        if(!I)continue;
        auto Sag=[&](double T){return V(Top.X-960.*T,Top.Y,FMath::Lerp(Top.Z,2954.-13.*((I-1)%2),T)-85.*T*(1.-T));};
        for(int J=0;J<6;++J)Rod(Forged,Sag(J/6.),Sag((J+1)/6.),1.4,4);
    }
    for(double X:{-1600.,-1495.}){
        Rod(Zinc,V(X,-230,2210),V(X,-230,2325),33.,12);
        Rod(Zinc,V(X,-230,2325),V(X,-144,2358),34.,16);
        Rod(Recess,V(X,-144,2358),V(X,-141,2359),30.,16);
    }
    for(int J=0;J<8;++J){
        double X=-1360.+J*34.,Z=TreadZ(J);
        Box(HonedLimestone,X-1,X+34,26,414,Z+.15,Z+.9);
        Box(Lead,X,X+3,28,412,Z+1,Z+1.26);
    }
    Box(HonedLimestone,-1088,240,25,416,Deck+.1,Deck+1.);
    Box(Concrete,-1310,243,396,419,1386,Deck-11);
    Box(WornPlaster,-1126,243,395,420,Deck-11,Deck+103);
    Box(Cap,-1127,244,392,424,Deck+103,Deck+109);
    // Rounded parapet at the stair departure.
    auto Curve=[](double A){return V(-1126.-184.*FMath::Cos(A),420,1685.+114.*FMath::Sin(A));};
    for(int I=0;I<10;++I){
        const V A=Curve(I*PI/20.),B=Curve((I+1)*PI/20.);
        Face(WornPlaster,A,B,V(B.X,420,1684.5),V(A.X,420,1684.5),V::RightVector);
        Face(Cap,A,B,B-V(0,25,0),A-V(0,25,0),V::UpVector);
    }
    Rod(Oxblood,V(-935,420,1661),V(-935,425,1661),84.,32);
    for(int J=0;J<3;++J){
        Letter(J==0?TEXT("KA"):J==1?TEXT("WE"):TEXT("DE"),V(-935,429,1703.-J*42.),34,FColor::White);
        for(double S:{-1.,1.})for(int I=0;I<6;++I){
            auto Wave=[&](int K){return V(-935.+S*(37.+K*5.),429,1675.-J*14.+2.3*FMath::Sin(1.05*K));};
            Rod(Canvas,Wave(I),Wave(I+1),1.4,5);
        }
    }
    for(double X:{-1310.,-1110.})Rod(Lead,V(X,70,1605.+.36*(X+1355.)),V(X,70,1697.+.36*(X+1355.)),2.3);
    Rod(Lead,V(-1355,70,1697),V(-1080,70,1796),2.6);
    // Blue parking sign and a ticket column at the low edge of the plaza.
    Rod(Alloy,V(-296,457,1442),V(-296,457,1760),3.,7);
    Box(RailBlue,-322,-270,453,461,1706,1771);
    Letter(TEXT("P"),V(-296,463,1740),40.,FColor::White);
    Box(Graphite,-322,-270,433,483,1431,1580);
    Box(Glass,-313,-279,483,485,1540,1563);
    Box(Brass,-303,-289,484,486,1521,1526);
    for(double U:{-3020.,-2780.,-2540.}){
        Rod(Alloy,V(U,182,1583),V(U,182,1688),3.);
        Rod(Alloy,V(U,282,1583),V(U,282,1688),3.);
        Rod(Alloy,V(U,182,1688),V(U,282,1688),3.);
    }
    // Recessed entry and glazed return face perpendicular to the long wing.
    Frame(At(V(242,0,0)),At(V(242,406,0)));
    Box(Recess,4,405,-5,7,1686,1993);
    for(int J=0;J<3;++J){
        const double X=79.+123.*J;
        Box(Oxblood,X-61,X+61,7,18,1696,1952);
        Box(DeepGlass,X-53,X+53,18,21,1731,1922);
        Box(Brass,X+32,X+35,21,26,1781,1837);
    }
    Box(Lead,0,409,0,105,1965,1977);
    LightBand(9,403,10,2096,2287,3,21);
    Glow(V(177,83,1928),630.f,364.f,3130.f,3010.f);
}
