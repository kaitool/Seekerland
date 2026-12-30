// Kunstmuseum Bern, Hodlerstrasse 8. Sources: KMB competition brief 3.2
// (Stettlerbau steps + ramp), SBB and Kunstbulletin frontage photographs,
// local swissSURFACE3D 2023. The entrance hall is an interpretation. The
// continuation behind the survey edge is tightly bounded, not a new district.
static double MuseumEdge(double X)
{
    return X>=-68700. && X<=-65100. ? -51700. : -49800.;
}

void Kunstmuseum()
{
    if(!Host)return;
    Frame(V::ZeroVector,V::ForwardVector);
    constexpr int Lip[]={3476,3479,3497,3494,3499,3506,3515,3515,3521,3523,
                          3528,3567,3631,3646,3542,3450,3357,3316,3287,3269};
    static_assert((UE_ARRAY_COUNT(Lip)-1)*200==3800);
    for(int I=0;I<19;++I){
        const double X=-68800.+200.*I;
        Face(Slate,V(X,-51800,3498),V(X+200,-51800,3498),
             V(X+200,-50400,Lip[I+1]),V(X,-50400,Lip[I]),V::UpVector);
    }
    Box(Stone,-68800,-65000,-51800,-51650,3090,3890);
    for(double X:{-68800.,-65150.})Box(Stone,X,X+150,-51650,-49740,3090,3800);

    // Side walls, rear, ceiling and walking surfaces exist on the server too.
    Frame(V(-66500,-50220,0),V(-65740,-49570,0));
    Box(Stone,-1580,-440,-2050,0,2750,4940);
    Box(Stone,440,1580,-2050,0,2750,4940);
    Box(Stone,-440,440,-2050,-680,2750,4940);
    Box(Stone,-440,440,-680,-72,4080,4940);
    Box(Stone,-440,-120,-72,0,3250,4940);
    Box(Stone,120,440,-72,0,3250,4940);
    Box(Stone,-120,120,-72,0,3940,4940);
    Box(Stone,-600,600,-680,190,3120,3656);
    for(int I=0;I<8;++I){
        const double Y=470.-40.*I;
        Box(Stone,-600,600,Y,Y+40.,3390,3544.+16.*I);
    }
    // East approach runs parallel to the wall. No step colliders on the ramp.
    const V RA(600,25,3656),RB(1680,25,3573),Across(0,165,0);
    Face(Stone,RA,RB,RB+Across,RA+Across,V::UpVector);
    for(double Y:{25.,190.})
        Face(Stone,V(600,Y,3400),V(1680,Y,3400),V(1680,Y,3573),V(600,Y,3656),Y>100.?V::RightVector:-V::RightVector);
    Face(Stone,V(1680,25,3400),V(1680,190,3400),RB+Across,RB,V::ForwardVector);
    Block(0,-573,3707,205,42,51);
    Block(-553,452,3644,45,8,84);
    for(int I=0;I<8;I+=2)Block(-221,488.-I*40.,3588.+I*16.,3.,3.,44.);
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

    // Jointed treads and offset handrail. Keep the central walking line open.
    for(int I=0;I<8;++I){
        const double Y=470.-40.*I,H=3544.+I*16.;
        Box(GraniteBase,-600,600,Y,Y+41.,H-6.,H+.6);
        for(int J=-3;J<=3;++J){
            const double X=163.*J+31.*(I%2);
            Box(Graphite,X,X+1.,Y,Y+41.,H+.5,H+.85);
        }
        if(!(I%2))Rod(PowderSteel,V(-221,Y+18,H),V(-221,Y+18,H+88),2.3);
    }
    Rod(PowderSteel,V(-221,518,3620),V(-221,197,3748),3.);
    for(double X:{624.,970.,1316.,1662.}){
        const double Z=3656.-(X-600.)*83./1080.;
        Rod(Lead,V(X,184,Z),V(X,184,Z+90),2.5);
    }
    Rod(Lead,V(620,184,3746),V(1664,184,3665),3.);
    Box(RailBlue,-598,-508,444,460,3560,3728);
    for(int I=0;I<3;++I)Letter(I==0?TEXT("KUNST"):I==1?TEXT("MUSEUM"):TEXT("BERN"),
        V(-553,461,3700-15*I),14,FColor::White);

    // Recessed arch fields. The portal remains open below the glazed fanlight.
    auto Roundel=[&](double X,double Y,double H,double R,int32 Id,bool Grid){
        for(int I=0;I<16;++I){
            const double A=PI*I/16.,B=PI*(I+1)/16.;
            const V P(FMath::Cos(A),0,FMath::Sin(A)),Q(FMath::Cos(B),0,FMath::Sin(B));
            const V C(X,Y,H),D(0,9,0);
            Face(Id,C+P*R,C+Q*R,C+Q*.01,C+P*.01,V::RightVector);
            Face(CutStone,C+P*R+D,C+Q*R+D,C+Q*(R+15)+D,C+P*(R+15)+D,V::RightVector);
            Face(GraniteBase,C+P*R,C+Q*R,C+Q*R+D,C+P*R+D,-P);
            if(Grid && I && !(I%2))Rod(Oak,C+D*.22,C+P*R+D*.22,1.9,5);
        }
    };
    auto LightWell=[&](double X,double Y,double Z,double W,double H,bool Open){
        const int32 Id=Open?DeepGlass:Linen;
        Box(Id,X-W,X+W,Y-1,Y,Z,H);
        Roundel(X,Y,H,W,Id,Open);
        for(double S:{-1.,1.}){
            const double U=X+S*(W+7.5);
            Box(CutStone,U-7.5,U+7.5,Y-6,Y+9,Z,H);
            Box(PolishedSill,U-13,U+13,Y-2,Y+13,H-6,H+5);
            if(Open)Box(Oak,X+S*W*.48-2.,X+S*W*.48+2.,Y,Y+4,Z,H);
        }
        if(Open)for(int I=1;I<=4;++I){
            const double L=FMath::Lerp(Z,H,I*.25);
            Box(Oak,X-W,X+W,Y,Y+4,L-2,L+2);
        }
        Box(PolishedSill,X-W-24,X+W+24,Y-7,Y+18,Z-14,Z+2);
    };
    Box(WarmAshlar,-1580,1580,0,7,4220,4940);
    Box(CutStone,-1580,1580,0,32,4200,4228);
    Box(PolishedSill,-1598,1598,0,48,4228,4240);
    for(int I=0;I<14;++I){
        const double Z=3535.+I*47.;
        const int32 Id=(I%4==0)?WarmAshlar:CutStone;
        const double Gap=I<9?120.:0.;
        Box(Id,-1580,-Gap,0,8,Z,Z+44.);
        Box(Id,Gap,1580,0,8,Z,Z+44.);
    }
    for(double S:{-1.,1.}){
        const double X=S*736.;
        LightWell(S*345.,12,3820,91,4047,true);
        LightWell(S*1260.,12,3768,103,4040,false);
        LightWell(S*1260.,11,4363,89,4690,false);
        Box(GraniteBase,X-174,X+174,1,56,3500,3610);
        for(int J=0;J<12;++J)
            Box(J%4==2?WarmAshlar:CutStone,X-166,X+166,3,49,3610+J*49,3655+J*49);
        Box(PolishedSill,X-180,X+180,1,66,4198,4240);
        Box(WarmAshlar,X-165,X+165,6,46,4240,4890);
        Box(DeepGlass,X-56,X+56,45,49,4342,4685);
        for(double Z:{4342.,4504.,4685.})Box(Oak,X-61,X+61,49,54,Z,Z+6);
        Rod(GraniteBase,V(X,47,4042),V(X,56,4042),70,20);
        Rod(HonedLimestone,V(X,55,4042),V(X,59,4042),56,18);
        LightWell(X,49,3837,38,3938,true);
        for(double F:{-1.,1.}){
            const double C=X+F*116.;
            Rod(WarmAshlar,V(C,49,4304),V(C,49,4790),26,12);
            Box(PolishedSill,C-36,C+36,43,84,4240,4304);
            Box(CutStone,C-36,C+36,42,87,4790,4830);
            Box(GraniteBase,C-41,C+41,42,93,4830,4840);
        }
        // Segmental pediments over the projecting bays.
        for(int I=0;I<18;++I){
            auto Point=[&](int J,double R){
                const double A=(J-9)*.095;
                return V(X+R*FMath::Sin(A),80,4735+R*FMath::Cos(A));
            };
            const V A=Point(I,250),B=Point(I+1,250);
            Face(WarmAshlar,A,B,V(B.X,80,4888),V(A.X,80,4888),V::RightVector);
            Face(PolishedSill,A,B,Point(I+1,265),Point(I,265),V::RightVector);
            Rod(GraniteBase,Point(I,265),Point(I+1,265),5.,6);
        }
        Box(CutStone,X-187,X+187,1,86,4840,4898);
        for(double F:{-1.,1.}){
            const double C=S*1260.+F*198.;
            Box(CutStone,C-24,C+24,6,19,4240,4810);
            Box(PolishedSill,C-37,C+37,6,30,4788,4816);
        }
        Patina(TEXT("WaterStain_02"),V(X+S*117.,49,3790),66,246,1,.34);
        Patina(TEXT("WaterStain_03"),V(S*1488.,8,3881),97,392,1,.29);
    }
    for(int I=-1;I<=1;++I){
        const double X=I*325.;
        LightWell(X,12,4350,94,4675,true);
        Box(GraniteBase,X-54,X+54,11,66,4350,4411);
        // Pale carved reliefs with a folded mantle in each central niche.
        for(int J=-5;J<5;++J){
            auto Fold=[&](int N,int Level){
                constexpr double Z[]={4411,4510,4574,4624,4640,4661,4685,4694};
                constexpr double R[]={49,34,26,42,36,14,17,8};
                const double T=N*.2;
                return V(X+R[Level]*T+I*7.*FMath::Sin(Level*.75),
                         39-18*T*T+(N%2?4.:0.),Z[Level]);
            };
            for(int K=0;K<7;++K)
                Face(HonedLimestone,Fold(J,K),Fold(J+1,K),Fold(J+1,K+1),Fold(J,K+1),V::RightVector);
        }
    }
    Box(GraniteBase,-1590,1590,5,33,4817,4844);
    Box(PolishedSill,-1618,1618,-2070,53,4909,4946);
    Box(Graphite,-1560,1560,-2000,-8,4946,4961);
    for(int I=-26;I<=26;++I)Box(CutStone,I*59-10,I*59+10,6,35,4873,4909);
    Letter(TEXT("VEDO   DOVE   DEVO"),V(0,36,4859),39,FColor(255,236,200));
    Roundel(0,11,3940,120,DeepGlass,true);
    for(double S:{-1.,1.}){
        const double X=S*138;
        Box(CutStone,X-16,X+16,1,29,3656,3940);
        Box(PolishedSill,X-22,X+22,0,37,3924,3946);
        Box(Oak,112*S-5,112*S+5,-71,10,3656,3940);
    }
    for(double S:{-1.,1.}){
        const double X=114.*S;
        Box(Oak,X-4,X+4,-146,-68,3658,3927);
        for(int J=0;J<3;++J){
            const double H=3674+83*J;
            Box(WalnutSeat,X-5,X+5,-138,-80,H,H+72);
        }
        Rod(Brass,V(106*S,-128,3746),V(106*S,-128,3822),1.7);
        for(double H:{3746.,3822.})Rod(Brass,V(106*S,-128,H),V(X,-128,H),1.7);
    }
    Box(Oak,-120,120,-72,13,3930,3944);
    Box(CutStone,-21,21,3,32,4060,4108);

    // The short western return is visible from the landing. Turn the
    // frame through ninety degrees to continue its masonry around the corner.
    const V Corner=At(V(-1580,0,0)),End=At(V(-1580,-2050,0));
    Frame(End,Corner);
    for(int I=0;I<14;++I){
        const double H=3535.+I*47.;
        Box(CutStone,0,2050,0,8,H,H+44.);
    }
    Box(PolishedSill,0,2050,0,38,4200,4240);
    Box(WarmAshlar,0,2050,0,6,4240,4908);
    for(double X:{1280.,1740.}){
        LightWell(X,11,3768,103,4040,false);
        LightWell(X,11,4363,89,4690,false);
    }
    Frame(V(-66500,-50220,0),V(-65740,-49570,0));
    // Stone reveals and two pendant lights lead to a small ticket hall.
    Box(HonedLimestone,-439,439,-679,-72,3656,3657);
    for(double S:{-1.,1.}){
        const double X=401*S;
        Box(WarmAshlar,X-35,X+35,-668,-73,3657,4079);
        Box(PolishedSill,X-41,X+41,-668,-73,3918,3942);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(S*296,-120,3657),81.,S*29.,69.);
    }
    for(double Y:{-190.,-448.}){
        Rod(Brass,V(0,Y,4015),V(0,Y,4080),1.7);
        Rod(LitRoom,V(0,Y,3983),V(0,Y,4015),19.,16);
    }
    Glow(V(0,-310,3945),1530.f,580.f,3470.f,3700.f);
    Box(AgedLime,-434,434,-680,-676,3656,4080);
    Box(WalnutSeat,-203,203,-613,-533,3657,3750);
    Box(HonedLimestone,-205,205,-615,-531,3750,3758);
    Letter(TEXT("KASSE"),V(0,-675,3912),27,FColor(50,48,38));
    QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(102,-563,3758),3.,14.,40.);
    QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Ottoman_Exec_01.SM_Ottoman_Exec_01"),
                 V(293,-370,3657),43.,-5.,96.);
}
