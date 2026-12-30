// Münstergasse 33. The 5.90 m southern shopfront between the two Beyond()
// parcels. Street survey and the bookseller's anniversary display photograph.
// Original room arrangement behind the glazed entrance. Units: centimetres.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>=-11064. && Site.X<=-10435. &&
                FMath::Abs(Site.Y+9459.+(Site.X+10435.)*26./629.)<1.)continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-12600 && Y==-12600){
                TArray<int32,TInlineAllocator<8>> Shop;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    bool Here=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Indices[I+J]]+FVector(X,Y,0);
                        if(Q.X< -11064. || Q.X> -10435. ||
                            FMath::Abs(Q.Y+9459.+(Q.X+10435.)*26./629.)>=1.){Here=false;break;}
                    }
                    if(Here)Shop.Add(I);
                }
                // Includes the narrow overlapping party strip at the west end.
                if(Shop.Num()==8){
                    TArray<int32> Kept;
                    for(int32 I=0;I+2<Indices.Num();I+=3){
                        if(!Shop.Contains(I)){Kept.Append(&Indices[I],3);continue;}
                        WellFragments(&Indices[I],Kept,[](FVector Q,int Edge){
                            return Edge==0?Q.Z-3620.:Edge==1?4052.-Q.Z:1.;
                        });
                    }
                    Indices=MoveTemp(Kept);
                }
            }
#else
    void Buchhandlung()
    {
        const V A(-10435,-9459,0),B(-11064,-9433,0),Up=V::UpVector,N=V::RightVector;
        Frame(A,B);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        constexpr double F=3736.;
        // Follow the actual uphill grade. The toe of the dark tread sits
        // 9–14 cm above the survey. A new toe bridges the steepest first metre,
        // with a 6 cm reveal to the dark step and a low lip to the cobbles.
        for(int K=0;K<5;++K){
            const double L=K?160.+(K-1)*107.5:0.,R=160.+107.5*K;
            const V P(L,57,3685.+FMath::Max(K-1,0)*4.),Q(R,57,3685.+4*K);
            const V U(L,-68,3725),W(R,-68,3725);
            const V P1=P-6.*Up,Q1=Q-6.*Up;
            const V P2=P1+111.*N-22.*Up,Q2=Q1+111.*N-22.*Up;
            Face(Slate,P1,Q1,Q2,P2,Up);
            Face(Stone,P2,Q2,Q2-28.*Up,P2-28.*Up,N);
            if(K==0)Face(Stone,P1,P2,P2-25.*Up,P1-25.*Up,-V::ForwardVector);
            if(K==4)Face(Stone,Q2,Q1,Q1-25.*Up,Q2-25.*Up,V::ForwardVector);
            if(Draw){
                Face(HonedLimestone,P1+.76*Up,Q1+.76*Up,Q2+.76*Up,P2+.76*Up,Up);
                Rod(Graphite,P1+.83*Up,P2+.83*Up,.54,5);
            }
            Face(Slate,U,W,Q,P,Up);
            Face(Stone,P,Q,Q-Up*52,P-Up*52,N);
            if(!K)Face(Stone,U,P,P-Up*52,U-Up*52,-V::ForwardVector);
            if(K==4)Face(Stone,W,Q,Q-Up*52,W-Up*52,V::ForwardVector);
            if(Draw){
                Face(GraniteBase,U+Up,W+Up,Q+Up,P+Up,Up);
                Rod(Thyme,P,Q,1.7,5);
            }
        }
        Face(Slate,V(0,-212,F),V(590,-212,F),V(590,-68,3725),V(0,-68,3725),Up);
        Box(Slate,0,567,-345,-212,3600,F);
        Box(Slate,0,502,-1290,-345,3600,F);
        Box(Stone,0,40,-331,8,3600,4070);
        Box(Stone,274,316,-67,8,3600,4070);
        Box(Stone,550,630,-331,8,3600,4070);
        for(double X:{157.,433.})Arch(X,8,3943,117,100,75,4070);
        Box(Stone,0,574,-324,-67,4050,4072);
        Box(Stone,1,17,-1290,-320,3600,4055);
        Box(Stone,482,500,-1290,-320,3600,4055);
        Box(Stone,16,483,-1290,-1268,3600,4055);
        Box(Stone,10,490,-1268,-324,4039,4056);
        Box(Stone,482,560,-348,-320,3650,4056);
        Box(Stone,16,490,-348,-320,3964,4056);
        for(double L:{17.,334.})Block(L+74,-339,3850,74,23,116);
        Block(235,-828,3785,60,116,50);
        Block(255,-1247,3845,219,22,110);
        Block(33,-856,3845,17,347,110);
        Block(465,-856,3845,17,347,110);
        Block(65,-135,3779,24,92,57);
        for(double D:{-108.,-219.})Block(513,D,3815,26,27,90);
        Block(570,76,3705,58,65,61);
        Block(74,-423,3781,37,36,46);
        Block(449,-425,3772,33,49,37);
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        auto Plane=[&](int M,double L,double R,double Y,double Z,double H){
            Face(M,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),N);
        };
        // Two pairs of tall windows per floor, sill boxes and balcony rails.
        Plane(AgedLime,0,590,3,4070,5096);
        Box(HonedLimestone,0,590,2,29,4070,4102);
        Box(CutStone,0,590,2,37,4102,4114);
        Box(PolishedSill,0,590,2,40,4114,4119);
        for(int J=0;J<3;++J)for(double X:{88.,215.,373.,500.}){
            const double Z=4154.+308*J;
            Box(CutStone,X-57,X+57,3,14,Z-11,Z+208);
            QuartierWindow(X,14,Z,91,196,2,J*5+int(X));
            Box(HonedLimestone,X-61,X+61,8,27,Z+204,Z+215);
            if(J==2)continue;
            const double H=J?59.:23.;
            Rod(Forged,V(X-54,43,Z+H),V(X+54,43,Z+H),2.1);
            for(int I=-5;I<=5;++I)Rod(Forged,V(X+I*10,37,Z-3),V(X+I*10,43,Z+H),1.25,5);
            if(J)continue;
            Box(Graphite,X-45,X+45,24,42,Z,Z+15);
            for(int I=0;I<9;++I){
                const V Leaf(X-37+I*9,40,Z+13);
                Rod(I%3?Myrtle:Thyme,Leaf,Leaf+V(I%2?7:-5,4,13),5.,6);
                Rod(I%3?Oxblood:Vermilion,Leaf+Up*11.,Leaf+Up*(15.+I%4),4.,14);
            }
        }
        for(double X:{21.,566.}){
            Rod(Copper,V(X,22,3700),V(X,22,5029),5.3);
            for(int I=0;I<6;++I)Rod(Bronze,V(X,22,3755+210*I),V(X,22,3762+210*I),7.);
            Patina(TEXT("WaterStain_01"),V(X,4,4740),44,355,2,.23);
        }
        Patina(TEXT("WaterStain_03"),V(295,9,3821),41,202,2,.31);
        Letter(TEXT("33"),V(295,11,3912),14,FColor(247,237,205));
        // Pole-mounted Swiss pennant plus a second, pale ochre-banded banner.
        for(double X:{56.,536.}){
            Rod(Forged,V(X,26,4484),V(X,180,4578),3.);
            Box(X<100?Vermilion:Linen,X-49,X+49,176,178,4474,4572);
            if(X<100){
                Plane(Linen,X-31,X+31,179,4514,4532);
                Plane(Linen,X-9,X+9,180,4492,4554);
            }else{
                Face(Honey,V(X-49,179,4571),V(X-20,179,4571),V(X+49,179,4502),V(X+49,179,4474),N);
            }
        }
        // Right cellar hatch. The sloped covers stay on the blind side of
        // the opening. Two wheeled postcard racks just inside, bicycle opposite.
        for(double X:{513.,570.}){
            Face(WornWood,V(X,15,3764),V(X+55,15,3764),V(X+55,139,3685),V(X,139,3685),Up);
            for(double Y:{32.,113.}){
                const double H=3766.-(Y-15.)*.637;
                Rod(Forged,V(X,Y,H),V(X+55,Y,H),2.);
            }
        }
        for(double X:{512.,626.})
            Face(Oak,V(X,16,3762),V(X,139,3684),V(X,139,3660),V(X,16,3660),X<550?-V::ForwardVector:V::ForwardVector);
        Frame(At(V(60,-81,0)),At(V(60,-189,0)));
        Cycle(0,0,Pine,3727.,9.);
        Frame(A,B);
        const int Colours[]={RailBlue,Linen,RedMetal,Honey,Myrtle,CopperShade,Chalk,SbbBlue,Oxblood};
        for(double D:{-108.,-219.}){
            const double Z=D< -200?F:3729.;
            Rod(Alloy,V(513,D,Z),V(513,D,Z+169),2.4);
            Rod(Graphite,V(513,D,Z),V(513,D,Z+6),22,16);
            Rod(LitShade,V(513,D,Z+158),V(513,D,Z+163),21,16);
            for(int I=0;I<6;++I){
                const double T=I*PI/3.+D*.018;
                const V Dir(FMath::Cos(T),FMath::Sin(T),0),U(-Dir.Y,Dir.X,0);
                const V P=V(513,D,Z+22)+Dir*19.-U*9.;
                Rod(Alloy,P,P+Up*136.,1.,5);
                for(int K=0;K<7;++K){
                    const V L=P+Up*(19.*K);
                    Face(Colours[(K*2+I)%9],L,L+U*17.,L+U*17.+Up*15.,L+Up*15.,Dir);
                    Rod(Alloy,L+Up*3.,L+Up*3.+U*18.,.85,4);
                }
            }
        }
        Face(ConcourseGranite,V(0,-212,F+.8),V(552,-212,F+.8),V(552,-68,3725.8),V(0,-68,3725.8),Up);
        Face(ConcourseGranite,V(0,-324,F+.8),V(552,-324,F+.8),V(552,-212,F+.8),V(0,-212,F+.8),Up);
        // Scuffed grey plinths and varnished mullions. An open glass door
        // folded along the left display does not cross the entrance axis.
        for(double L:{17.,334.}){
            Box(GraniteBase,L,L+148,-361,-316,F,F+53);
            Box(WalnutSeat,L,L+148,-363,-313,F+53,F+59);
            for(double X:{L,L+74,L+148})Box(Oak,X-3,X+3,-328,-312,F+57,3965);
            Plane(ShopPane,L,L+148,-325,F+59,3964);
            Face(ShopPane,V(L,-326,F+59),V(L+148,-326,F+59),V(L+148,-326,3964),V(L,-326,3964),-N);
            Box(WalnutSeat,L,L+148,-327,-313,3926,3931);
            for(int I=0;I<5;++I){
                const double X=L+7+27*I,Z=F+86+I%3*4;
                Box(Colours[(I+int(L))%9],X,X+20,-355,-347,F+59,Z);
                Plane(Linen,X+3,X+17,-346,Z-8,Z-6);
                Box(Canvas,X+7,X+15,-350,-349,Z,Z+6);
            }
        }
        Box(WalnutSeat,15,482,-351,-312,3961,4000);
        Letter(TEXT("MÜNSTERGASS-BUCHHANDLUNG"),V(250,-310,3980),20,FColor(254,243,209));
        for(double X:{79.,156.})Box(Oak,X,X+6,-312,-306,F+7,3954);
        for(double Z:{F+7,3948.})Box(Oak,79,162,-312,-306,Z,Z+6);
        Plane(ShopPane,84,155,-305,F+15,3948);
        Rod(Brass,V(85,-301,3841),V(105,-301,3841),2.);
        // Boards on the shop floor. Staggered display piles on the island.
        for(int J=0;J<27;++J){
            const double X=18+17*J;
            Face(J%7?WalnutSeat:Oak,V(X,-1268,F+.8),V(X+16.5,-1268,F+.8),
                V(X+16.5,-325,F+.8),V(X,-325,F+.8),Up);
        }
        Box(Oak,175,295,-944,-712,F,F+83);
        Box(HonedLimestone,171,299,-948,-708,F+83,F+88);
        for(int J=0;J<3;++J)for(int K=0;K<6;++K){
            const double X=183+40*J,Y=-938+37*K;
            for(int I=0;I<1+(K*5+J*3)%4;++I){
                const double H=F+88+I*4.;
                Box(Linen,X+1,X+25,Y,Y+29,H,H+3);
                Box(Colours[(J*2+K*7+I)%9],X,X+26,Y-1,Y+30,H+3,H+4);
            }
        }
        QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_OfficeChair_Guest_Exec_01.SM_OfficeChair_Guest_Exec_01"),
            V(74,-423,F+.8),89.,-15.,74.);
        Box(WalnutSeat,417,482,-474,-375,F+68,F+73);
        for(double D:{-465.,-382.})Box(Forged,421,427,D-3,D+3,F,F+68);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(448,-406,F+73),2.,18.,35.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(442,-451,F+73),10.,10.,16.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CeilingLamp.SM_CeilingLamp"),V(250,-237,4006),44.,0.,48.);
        for(double D:{-556.,-1033.}){
            Rod(Forged,V(250,D,4039),V(250,D,4005),1.5);
            Rod(LitRoom,V(250,D,4006),V(250,D,3999),24.,16);
            Glow(V(250,D,3974),1100.f,454.f,3260.f);
        }
        Glow(V(250,-189,3977),570.f,392.f,3140.f);
        // Off-white cases with differently sized bindings. Only the visible
        // spines, gilt rules and paper labels need individual quads.
        auto Casework=[&](V Start,V End,int Seed){
            Frame(Start,End);
            const int Bays=Span>500.?6:4;
            const double W=Span/Bays;
            Box(Recess,0,Span,2,21,F,F+219);
            for(int J=0;J<=5;++J){
                const double H=F+14.+39.*J;
                Box(Linen,0,Span,4,33,H,H+4);
                if(J==5)break;
                for(int K=0;K<Bays;++K)for(int I=0;I<14;++I){
                    const int Index=Seed+J*37+K*23+I*17;
                    const double X=K*W+3.+I*(W-6)/14.,R=X+(W-6)/14.-.6;
                    const double T=H+25.+Index%11,Y=30.-Index%5;
                    Plane(Colours[Index%9],X,R,Y,H+4,T);
                    if(Index%3==0)Plane(Index%2?Brass:Chalk,X+.75,R-.75,Y+.35,T-7,T-5);
                }
            }
            for(int K=0;K<=Bays;++K)Box(Linen,K*W-2,K*W+2,3,33,F,F+217);
            Frame(A,B);
        };
        Casework(At(V(38,-1267,0)),At(V(462,-1267,0)),1);
        Casework(At(V(18,-510,0)),At(V(18,-1194,0)),2);
        Casework(At(V(481,-1194,0)),At(V(481,-510,0)),3);
        Box(WalnutSeat,139,361,-1267,-1244,F+221,F+252);
        Letter(TEXT("BERN   /   SCHWEIZ"),V(250,-1241,F+236),13,FColor(239,220,185));
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
