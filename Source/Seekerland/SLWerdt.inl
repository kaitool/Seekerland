// Von-Werdt-Passage, Bern. Surveyed path between Neuengasse and Spitalgasse 36.
// Bauinventar Bern, Von-Werdt-Passage / Nr. 8. The arcade follows the existing
// irregular party walls. The glass span, display cases and shop fit-out are
// interpretations of public photographs, not a survey of the private interior.
#if defined(SL_WERDT_COURTS)
            Segment(FVector(-77530,-27531,0),FVector(-77834,-25279,0),735,0.,-.04473768);
            Segment(FVector(-77834,-25279,0),FVector(-77908,-23627,0),736,-.04473768,-.14177215);
            Segment(FVector(-77908,-23627,0),FVector(-77182,-20620,0),737,-.14177215,.37951396);
            Segment(FVector(-77182,-20620,0),FVector(-77494,-20033,0),736,.37951396,-.37391856);
            Segment(FVector(-77494,-20033,0),FVector(-76495,-15710,0),738,-.37391856);
#elif defined(SL_WERDT_PAVING)
            if(Mode>=735 && Mode<=738){
                const double Half=Mode==737?244.:Mode==738?149.:132.;
                Paint(12,0,Len,-Half,Half);
                if(Mode==737){
                    for(int G=-4;G<=4;++G)Paint(1,0,Len,58.*G-.62,58.*G+.62);
                    for(double U=58.;U<Len;U+=58.)if(L<U+180 && R>U-180)
                        Paint(1,U-.62,U+.62,-Half,Half);
                }else{
                    for(double T:{-Half,Half-30.})Paint(8,0,Len,T,T+30.);
                    for(double U=95.;U<Len;U+=95.)if(L<U+140 && R>U-140)
                        for(double T:{-Half,Half-30.})Paint(1,U-.6,U+.6,T,T+30.);
                }
                continue;
            }
#elif defined(SL_QUARTIER_TRIM)
#include "SLAltstadtFenster.inl"
            if(Site.X>-78600 && Site.X< -75900 && Site.Y>-27500 && Site.Y< -15700){
                // West display of No. 36, from (-77101,-15820) to (-76703,-15914).
                if(FVector::DistSquared2D(Site,FVector(-76902,-15867,0))<1.)continue;
                if(Site.X>-76404. && Site.X< -75947. &&
                   FMath::Abs(Site.Y+15984.+.23684211*(Site.X+76403.))<7.)continue;
                auto InPassage=[&](FVector A0,FVector B0,double Width){
                    const FVector U=(B0-A0).GetSafeNormal2D(),Q=Site-A0;
                    const double AlongWall=FVector::DotProduct(Q,U);
                    return AlongWall>=-6. && AlongWall<=FVector::Dist2D(A0,B0)+6.
                        && FMath::Abs(Q.X*U.Y-Q.Y*U.X)<Width;
                };
                if(InPassage(FVector(-77563,-27265,0),FVector(-77834,-25279,0),157.) ||
                   InPassage(FVector(-77834,-25279,0),FVector(-77908,-23627,0),252.) ||
                   InPassage(FVector(-77908,-23627,0),FVector(-77182,-20620,0),280.) ||
                   InPassage(FVector(-77182,-20620,0),FVector(-77494,-20033,0),255.) ||
                   InPassage(FVector(-77494,-20033,0),FVector(-76553,-15949,0),167.))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if((S==1 || S==2) && X==-88200 && Y==-25200){
                // Only the flat low roof above the central court and the west shop front.
                // Preserve both original street lintels and the former Splendid overhang.
                const FVector Rail=FVector(-669,-2772,0).GetSafeNormal2D(),Offset(X+77444,Y+20667,0);
                const double LeftU=S==1?30.:1010.,RightU=S==1?2810.:1540.;
                const double BottomV=S==1?26.:4090.,TopV=S==1?354.:4410.;
                TArray<int32> Passage;
                Passage.Reserve(Indices.Num()+120);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    bool Hit=true;
                    double MinU=1e9,MaxU=-1e9,MinV=1e9,MaxV=-1e9;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Tri[J]]+Offset;
                        const double U=FVector::DotProduct(Q,Rail),Depth=Rail.X*Q.Y-Rail.Y*Q.X;
                        if(S==1?(Q.Z<4420. || Q.Z>4570.):FMath::Abs(Depth)>4.){Hit=false;break;}
                        const double W=S==1?Depth:Q.Z;
                        MinU=FMath::Min(MinU,U);MaxU=FMath::Max(MaxU,U);
                        MinV=FMath::Min(MinV,W);MaxV=FMath::Max(MaxV,W);
                    }
                    if(!Hit || MaxU<=LeftU || MinU>=RightU || MaxV<=BottomV || MinV>=TopV){
                        Passage.Append(Tri,3);continue;
                    }
                    WellFragments(Tri,Passage,[&](FVector P0,int Edge){
                        const FVector Q=P0+Offset;
                        const double U=FVector::DotProduct(Q,Rail),W=S==1?Rail.X*Q.Y-Rail.Y*Q.X:Q.Z;
                        return Edge==0?U-LeftU:Edge==1?RightU-U:Edge==2?W-BottomV:TopV-W;
                    });
                }
                Indices=MoveTemp(Passage);
            }
#else
#include "SLAltstadtFenster.inl"
    // The court is 21 cm below the shop. Carry the sill down to the
    // survey instead of leaving a vertical ledge between the folded doors.
    void WerdtSill(bool Draw){
        auto P=[](double X,double D,double H){
            return V(X,D,4141.-(D-12.)*24./104.+H);
        };
        constexpr double L=1225.,R=1415.;
        if(!Draw){
            Face(Stone,P(L,12,0),P(R,12,0),P(R,116,0),P(L,116,0),V::UpVector);
            for(double U:{L,R})
                Face(Stone,P(U,12,0),P(U,116,0),V(U,116,4112),V(U,12,4112),
                     U==L?-V::ForwardVector:V::ForwardVector);
            return;
        }
        // Adjacent paving is drawn above the terrain collision surface.
        Face(HonedLimestone,P(L,12,.7),P(R,12,.7),P(R,116,1.9),P(L,116,1.9),V::UpVector);
        for(int I=0;I<7;++I){
            const double D=22.+11.*I,H=.98+.012*(D-12.);
            Face(Brass,P(L+4,D,H),P(R-4,D,H),P(R-4,D+2,H),P(L+4,D+2,H),V::UpVector);
        }
    }

    // Repeated motifs are part of the existing passage mesh. Each poster
    // faces into its arcade, without new textures, lights or text actors.
    void WerdtPrint(double X,double Y,double Z,double W,double H,int Seed,double Side=1.){
        auto Q=[&](double U,double T,double Layer){return V(X+W*U,Y+Side*Layer,Z+H*T);};
        auto Print=[&](int Id,double L,double R,double A,double B,double D,double Layer){
            Face(Id,Q(L,D,Layer),Q(R,D,Layer),Q(R,B,Layer),Q(L,A,Layer),V(0,Side,0));
        };
        const double U=Seed%2?.18:-.18;
        Rod(Seed%3?Linen:TrafficYellow,Q(U,.68,.1),Q(U,.68,.7),FMath::Min(W,H)*.16,16);
        Print(Seed%2?Myrtle:Oxblood,-.46,-U,.30,.70,.08,1.);
        Print(Seed%2?Myrtle:Oxblood,-U,.46,.70,.36,.08,1.);
        Print(DeepGlass,-.46,.46,.13,.42,.06,1.4);
        Print(Linen,-.46,.46,.11,.16,.08,1.7);
        Print(Linen,-.42,.21,.92,.92,.89,.4);
        Print(Linen,-.42,.04,.86,.86,.845,.4);
    }

    void WerdtPassage(){
        Frame(V(-77444,-20667,0),V(-78113,-23439,0));
        // Put the entire shell, sill and glass
        // collision in the shared server/client pass. The clear door is 194 cm.
        Box(Stone,1000,1550,-438,12,4086,4141);
        WerdtSill(false);
        Box(Slate,1000,1550,-438,12,4406,4421);
        Box(Stone,1000,1550,-438,-422,4141,4406);
        for(double X:{1000.,1531.})Box(Stone,X,X+19,-423,11,4141,4406);
        Box(Slate,1018,1219,-6,8,4141,4192);
        Box(Slate,1421,1532,-6,8,4141,4192);
        Box(Stone,1018,1532,-6,8,4367,4407);
        Box(Stone,1050,1500,-308,-223,4141,4222);
        Block(1275,-258,4243,221,36,21);
        Block(1119,-42,4280,104,47,88);
        Block(1475,-42,4280,58,47,88);
        for(double Side:{-1.,1.})
            Block(1421,190+84*Side,4597,95,1399,3,V(0,168,-89*Side));
        // Survey walls stop at the lintels. Cap the old passages on both
        // clients and server so a jump cannot end up inside the upper storeys.
        Frame(V(-76703,-15914,0),V(-76403,-15984,0));
        Block(560,22,4259,173,22,99);
        Frame(V(-76553,-15949,0),V(-77494,-20033,0));
        Box(Slate,0,4108,-153,154,4405,4416);
        Frame(V(-77563,-27265,0),V(-77834,-25279,0));
        Box(Slate,0,2008,-133,135,4395,4407);
        Frame(V(-77444,-20667,0),V(-78113,-23439,0));
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        WerdtSill(true);
        // Narrow asymmetric iron truss. The projecting eastern gallery owns
        // the last 145 cm. Pendant bottoms stay above raised flooring.
        for(double Y:{22.,358.}){
            Box(CopperShade,21,2820,Y-6,Y+6,4460,4562);
            Face(ClearPane,V(22,Y,4555),V(2820,Y,4555),V(2820,190,4644),V(22,190,4644),-V::UpVector);
            for(double X:{22.,2820.})
                Face(ClearPane,V(X,Y,4490),V(X,190,4490),V(X,190,4644),V(X,Y,4555),X<500?V::ForwardVector:-V::ForwardVector);
        }
        Box(Forged,18,2824,186,194,4638,4652);
        for(int J=0;J<=36;++J){
            const double X=22.+J*(2798./36.);
            for(double Y:{22.,358.}){
                Rod(Forged,V(X,Y,4552),V(X,190,4642),J%6?1.65:4.6,6);
                if(J%6)continue;
                Rod(CopperShade,V(X,Y,4472),V(X,190,4472),3.8);
                Rod(CopperShade,V(X,Y,4552),V(X,190,4472),3.5);
                Rod(CopperShade,V(X,Y,4473),V(X,Y<190?5.:495.,4392),4.3);
            }
            if(J%6!=3)continue;
            Rod(Forged,V(X,190,4645),V(X,190,4453),1.8);
            Rod(Zinc,V(X,190,4453),V(X,190,4446),24,16);
            Rod(LitShade,V(X,190,4446),V(X,190,4419),13,16);
            Rod(Brass,V(X,190,4419),V(X,190,4416),14,16);
        }
        // Walder: five lights and two folded leaves. Recessed working counter,
        // slat ceiling, wrapped goods and contrasting apron.
        const FColor GoldInk(251,204,114),CreamInk(251,243,211),DarkInk(46,37,29);
        Box(HonedLimestone,1019,1531,-421,10,4141,4141.7);
        Box(WalnutSeat,1018,1532,-422,-415,4141,4406);
        Letter(TEXT("Walder"),V(1270,-413,4324),44.,GoldInk);
        // Stepped stock racks flank the lettering, clear of the display case.
        for(double X:{1089.,1459.}){
            Box(Oak,X-57,X+57,-415,-409,4230,4377);
            for(int I=0;I<3;++I){
                const double H=4231.+46.*I;
                Box(WalnutSeat,X-57,X+57,-412,-383,H,H+4);
                Box(Brass,X-57,X+57,-383,-382,H+1,H+4);
                for(int K=-1;K<=1;++K){
                    const double U=X+K*30.,Top=H+22.+((K+2*I+1)%3)*5.;
                    Box(K==I%2?Linen:Oxblood,U-12,U+12,-406,-388,H+4,Top);
                    Box(Brass,U-2,U+2,-388,-387,H+4,Top);
                    Box(Linen,U-8,U+8,-387,-386,H+11,H+16);
                }
            }
        }
        for(int J=0;J<26;++J)Box(Oak,1019+J*20,1032+J*20,-420,-7,4401,4406);
        for(double X:{1090.,1230.,1370.,1495.})
            for(double Y:{-60.,-260.})Rod(LitShade,V(X,Y,4403),V(X,Y,4399),8,14);
        Box(Oxblood,1049,1501,-308,-221,4148,4224);
        Box(LitShade,1053,1497,-225,-222,4142,4152);
        Box(PolishedSill,1045,1505,-310,-215,4221,4229);
        Box(ClearPane,1054,1497,-224,-222,4229,4264);
        Box(ClearPane,1054,1497,-285,-222,4264,4266);
        for(double X:{1054.,1202.,1350.,1497.})Rod(Brass,V(X,-222,4228),V(X,-222,4266),1.3);
        for(int J=0;J<13;++J){
            const double X=1079.+32.*J;
            Box(J%3?Oxblood:Linen,X-13,X+13,-270,-237,4229,4239);
            Box(Brass,X-2,X+2,-271,-236,4229,4240);
            Box(Brass,X-13,X+13,-257,-252,4239,4240);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(1462,-293,4229),14.,15.,18.);
        for(double X:{1018.,1119.,1220.,1420.,1531.})Box(Thyme,X-4,X+4,-7,17,4141,4393);
        for(double X:{1220.,1420.}){
            Box(ClearPane,X-1,X+1,-91,3,4144,4364);
            Box(Thyme,X-3,X+3,-94,-88,4142,4367);
            for(double Z:{4143.,4362.})Box(Thyme,X-3,X+3,-94,13,Z,Z+5);
            Rod(Brass,V(X,-83,4234),V(X,-83,4274),2.3);
            for(double H:{4237.,4271.})Rod(Brass,V(X,-83,H),V(X,-72,H),1.4,6);
        }
        for(double X:{1019.,1421.}){
            const double R=X<1200?1219.:1531.;
            Box(Thyme,X,R,7,14,4141,4196);
            Box(Brass,X,R,8,21,4191,4196);
            Box(ClearPane,X,R,1,3,4196,4367);
            Box(Oak,X,R,-43,-8,4193,4198);
            for(double P=X+16;P<R-9;P+=29.){
                Box(P>1150?Terracotta:Linen,P-10,P+10,-35,-12,4198,4223);
                Box(Brass,P-1,P+1,-36,-11,4198,4224);
            }
        }
        for(int J=0;J<=12;++J){
            const double A=J*PI/12.;
            Rod(Thyme,V(1069,11,4307),V(1069+45.*FMath::Cos(A),11,4307+51.*FMath::Sin(A)),1.);
        }
        Box(Thyme,1002,1548,11,25,4360,4368);
        Box(DeepGlass,1004,1548,10,14,4368,4394);
        for(int J=1;J<=9;++J)Box(Thyme,1010+J*53,1014+J*53,14,21,4368,4394);
        Box(Oxblood,1002,1548,8,20,4393,4430);
        Box(Thyme,998,1552,4,27,4430,4435);
        Box(CopperShade,994,1556,4,32,4435,4439);
        Letter(TEXT("WALDER    CHOCOLATERIE    DEPUIS 1919"),V(1275,21,4411),18.,GoldInk);
        Box(Thyme,1555,1703,0,12,4100,4390);
        for(double X:{1595.,1662.}){
            Box(DeepGlass,X-26,X+26,12,14,4200,4356);
            Box(CopperShade,X-25,X+25,12,16,4140,4190);
            for(double Z:{4222.,4290.})Box(Thyme,X-26,X+26,14,17,Z,Z+4);
        }
        for(double X:{1617.,1639.})Rod(Brass,V(X,19,4216),V(X,19,4259),2.);
        Letter(TEXT("WERDT-PASSAGE  3"),V(1629,14,4376),11.,CreamInk);
        Box(Linen,1537,1548,16,75,4361,4446);
        Patina(TEXT("WaterStain_03"),V(1590,12,4138),62,39,1,.29);
        Glow(V(1300,-163,4376),770.f,507.f,3270.f,2300.f);

        const V BladeFront=At(V(1549,75,0)),BladeBack=At(V(1549,16,0));
        Frame(BladeFront,BladeBack);
        Letter(TEXT("Walder"),V(29,1,4404),12.,DarkInk);
        Frame(V(-77444,-20667,0),V(-78113,-23439,0));
        auto TraceMark=[&](const TCHAR* Key,V Point,double Width,double Height,float Alpha){
            SLRegion::ApplyPatina(Host,Key,At(Point),FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),Width,Height,4.,2,Alpha);
        };
        TraceMark(TEXT("CoffeeStain_02"),V(1403,-120,4142),31,27,.39f);
        TraceMark(TEXT("GumStains_03"),V(973,166,4119),60,54,.43f);
        TraceMark(TEXT("PaverCracked_03"),V(2278,294,4108),58,58,.41f);
        // Flanking display fronts. Variable plinth and transom over the incline.
        for(int J=0;J<9;++J){
            const double X=J<4?154.+226.*J:1820.+220.*(J-4);
            const double Z=J==0?4182.:J==1?4161.:J==2?4140.:J==3?4127.:4116.-(J-4)*2.3;
            Box(GraniteBase,X-108,X+108,-3,16,Z-51,Z+37);
            Box(ShopPane,X-106,X+106,1,5,Z+37,4378);
            for(double D:{-103.,0.,103.})Box(PowderSteel,X+D-3,X+D+3,5,14,Z+37,4393);
            Box(Oak,X-108,X+108,1,20,4378,4394);
            Box(WornPlaster,X-109,X+109,0,9,4394,4522);
            Box(Zinc,X-106,X+106,9,13,4450,4454);
            if(J==1 || J==5 || J==8)
                Patina(TEXT("WaterStain_02"),V(X+26,9,4420),71,50,1,.36);
        }
        const V EastTop=At(V(2848,501,0)),EastBase=At(V(0,501,0));
        Frame(EastTop,EastBase);
        // East gallery and historic cinema front. Keep the overhead return
        // flush with its original footprint, outside the path of pedestrians.
        Box(WarmAshlar,26,2824,0,151,4484,4518);
        Box(CutStone,26,2824,147,158,4478,4502);
        for(int J=0;J<5;++J){
            const double X=317.+553.*J;
            const double Z=J==4?4164.:4102.+6.*J;
            const double Spring=4359.;
            Box(GraniteBase,X-275,X+275,-14,13,4084,Z+19);
            Box(J==2?Oak:DeepGlass,X-256,X+256,-10,6,Z+19,4447);
            for(double D:{-248.,-120.,0.,120.,248.})
                Box(Forged,X+D-4,X+D+4,6,13,Z+18,Spring);
            Box(Brass,X-247,X+247,8,15,Spring-4,Spring+1);
            for(int I=0;I<16;++I){
                auto Rim=[&](int K,double Offset){
                    const double T=K*PI/16.;
                    return V(X+(248.+Offset)*FMath::Cos(T),19,Spring+(78.+Offset)*FMath::Sin(T));
                };
                Face(CutStone,Rim(I,0),Rim(I+1,0),Rim(I+1,20),Rim(I,20),V::RightVector);
                Face(WarmAshlar,Rim(I,20),Rim(I+1,20),V(Rim(I+1,20).X,19,4485),V(Rim(I,20).X,19,4485),V::RightVector);
                if(!(I%2))Rod(Forged,V(X,11,Spring),Rim(I,0),1.7,5);
            }
            for(double D:{-263.,263.}){
                Box(WarmAshlar,X+D-15,X+D+15,-12,20,4083,4485);
                Box(CutStone,X+D-21,X+D+21,17,29,Spring-11,Spring+5);
            }
            if(J==2){
                for(double D:{-60.,60.})
                    for(int I=0;I<4;++I){
                        const double H=Z+25.+55.*I;
                        for(double Side:{-50.,50.})Rod(Forged,V(X+D+Side,16,H),V(X+D-Side,16,H+55),1.6,6);
                    }
                Letter(TEXT("S P L E N D I D"),V(X,21,4470),20.,DarkInk);
            }else{
                for(double D:{-179.,179.}){
                    Box(Brass,X+D-48,X+D+48,6,22,Z+34,Z+184);
                    Box(LitShade,X+D-44,X+D+44,22,24,Z+39,Z+180);
                    Box((J==1 || D>0)?Oxblood:Thyme,X+D-38,X+D+38,24,25,Z+63,Z+173);
                    WerdtPrint(X+D,25,Z+63,76,110,2*J+int(D>0));
                    for(int I=0;I<3;++I)Box(Linen,X+D-31,X+D+26-8*I,25,26,Z+47+I*5,Z+49+I*5);
                }
            }
            if(J%2)Patina(TEXT("WaterStain_03"),V(X+263,20,Z+34),29,83,1,.54);
        }
        // Spitalgasse. A curved glazed return on the east and black-framed
        // watch cases opposite. One shallow display reveal per survey wall.
        Frame(V(-76553,-15949,0),V(-77494,-20033,0));
        Face(Linen,V(0,-153,4404),V(4108,-153,4404),V(4108,154,4404),V(0,154,4404),-V::UpVector);
        for(int J=0;J<12;++J){
            const double X=167.+331.*J;
            Rod(LitShade,V(X,0,4405),V(X,0,4400),15,16);
            for(double Side:{-1.,1.}){
                const double D=Side>0?0.:-J*.67;
                auto Strip=[&](int Id,double L,double R,double Lo,double Hi,double Z,double H){
                    Box(Id,L,R,Side>0?Lo:-Hi-D,Side>0?Hi:-Lo-D,Z,H);
                };
                const double Base=4232.+FMath::Min(J,4)*5.;
                Strip(GraniteBase,X-165,X+165,131,158,4158,Base);
                Strip(Side>0?WalnutSeat:LitRoom,X-165,X+165,149,158,Base,4383);
                Strip(Side>0?Zinc:Forged,X-165,X+165,130,158,4382,4404);
                for(double P:{X-162.,X+162.})Strip(Side>0?Alloy:Forged,P-3,P+3,129,156,Base,4384);
                if(J>2 && (J%3==0 || Side<0)){
                    Strip(PowderSteel,X-117,X+117,132,156,Base+7,4376);
                    Strip(LitShade,X-111,X+111,131,134,Base+13,4371);
                    Strip(J%2?Oxblood:Myrtle,X-100,X+100,130,132,Base+38,4363);
                    WerdtPrint(X,Side>0?130.:-130.-D,Base+38,150,4363.-Base-38.,J,-Side);
                    for(int I=0;I<3;++I)Strip(Lead,X-95,X+76-15*I,129,131,Base+18+I*5,Base+20+I*5);
                    continue;
                }
                Strip(ClearPane,X-158,X+158,130,132,Base,4382);
                if(Side>0){
                    for(int I=0;I<3;++I){
                        const double Z=Base+I*43.;
                        Strip(WalnutSeat,X-159,X+159,133,155,Z,Z+4);
                        for(int K=0;K<(J<3?7:4);++K){
                            const double T=X-128.+K*(J<3?42.:85.);
                            Strip((K+J+I)%3?Terracotta:Linen,T-14,T+14,135,152,Z+4,Z+22+(K%3)*4);
                            Strip(Brass,T-2,T+2,134,136,Z+4,Z+22+(K%3)*4);
                        }
                    }
                }else{
                    Strip(Linen,X-159,X+159,133,155,Base,Base+16);
                    for(double D0:{-90.,0.,90.}){
                        Strip(Oxblood,X+D0-21,X+D0+21,134,153,Base+16,Base+25);
                        // Dial, winding crown and two straps inside the shallow case.
                        const V Dial(X+D0,-141-D,Base+59);
                        Strip(D0!=0.?Oak:Oxblood,X+D0-6,X+D0+6,140,146,Base+25,Base+93);
                        Rod(Brass,Dial-V(0,4,0),Dial+V(0,3,0),16,18);
                        Rod(Linen,Dial+V(0,3,0),Dial+V(0,4,0),13,16);
                        Rod(Brass,Dial+V(15,0,0),Dial+V(18,0,0),2.3,6);
                        for(double A:{-.92,.98}){
                            const V Centre=Dial+V(0,5,0);
                            Rod(Forged,Centre,Centre+V(10.*FMath::Sin(A),0,10.*FMath::Cos(A)),.8,5);
                        }
                        Rod(LitShade,V(X+D0,-141-D,4383),V(X+D0,-141-D,4378),6,14);
                    }
                }
            }
        }
        for(int J=0;J<10;++J){
            auto ReturnPoint=[&](int K,double H){
                const double A=K*PI/20.;
                return V(57.-56.*FMath::Cos(A),184.-56.*FMath::Sin(A),H);
            };
            Face(ClearPane,ReturnPoint(J,4231),ReturnPoint(J+1,4231),ReturnPoint(J+1,4382),ReturnPoint(J,4382),-V::RightVector);
            for(double H:{4230.,4383.})Rod(Alloy,ReturnPoint(J,H),ReturnPoint(J+1,H),2.2,6);
        }
        for(double Side:{-1.,1.}){
            Box(ClearPane,22,121,Side*122-1,Side*122+1,4176,4390);
            for(double X:{21.,121.})Box(Alloy,X-3,X+3,Side*122-3,Side*122+3,4174,4394);
            for(double H:{4174.,4390.})Box(Alloy,20,124,Side*122-4,Side*122+4,H,H+5);
        }
        TraceMark(TEXT("GumStains_03"),V(169,-40,4174),62,53,.43f);
        Glow(V(235,14,4388),560.f,437.f,3630.f,2060.f);
        const V WatchA=At(V(4,-128,0)),WatchB=At(V(330,-128,0));
        Frame(WatchA,WatchB);
        Letter(TEXT("SONDEREGGER"),V(163,1,4392),14.,GoldInk);
        // The ellipse is a facing only. Existing vertical jambs and clearances stay.
        auto StreetFront=[&](bool South){
            if(South)Frame(V(-76703,-15914,0),V(-76403,-15984,0));
            else Frame(V(-77430,-27243,0),V(-77692,-27286,0));
            const double X=South?154.:132.,Z=South?4171.:4055.,Rise=South?54.:90.;
            const double Radius=South?157.:134.,Spring=South?4376.:4300.;
            // The southern ceiling ends 4 cm below the survey lintel. Close
            // the slit and tie both arcs to the underside of the flat soffits.
            const double Beam=South?4404.:4394.;
            Box(WalnutSeat,X-Radius,X+Radius,-10,4,Beam,Beam+35);
            Box(Brass,X-Radius,X+Radius,4,6,Beam,Beam+3);
            for(int I=0;I<20;++I){
                auto P=[&](int J,double Rim){
                    const double T=J*PI/20.;
                    return V(X+(Radius+Rim)*FMath::Cos(T),21,Spring+(Rise+Rim)*FMath::Sin(T));
                };
                Face(HonedLimestone,P(I,0),P(I+1,0),P(I+1,22),P(I,22),V::RightVector);
                Face(Linen,P(I,0),P(I+1,0),P(I+1,0)-V(0,28,0),P(I,0)-V(0,28,0),-V::UpVector);
                Face(AgedLime,P(I,22),P(I+1,22),V(P(I+1,22).X,21,4467),V(P(I,22).X,21,4467),V::RightVector);
                // Radial joints and a brass bead over the arch.
                Rod(Brass,P(I,3)+V(0,2,0),P(I+1,3)+V(0,2,0),1.7,5);
                if(I && !(I%2))Rod(Lead,P(I,5)+V(0,1,0),P(I,22)+V(0,1,0),.75,4);
            }
            for(double Side:{-1.,1.}){
                const double Jamb=X+Side*(Radius+30.);
                Box(HonedLimestone,Jamb-30,Jamb+30,-5,20,Z-25,Spring);
                Box(GraniteBase,Jamb-31,Jamb+31,18,23,Z-20,Z+31);
                Box(Forged,Jamb-25,Jamb+25,20,25,Z+75,Z+182);
                Box(Linen,Jamb-23,Jamb+23,25,26,Z+77,Z+163);
                for(int K=0;K<5;++K)Box(Lead,Jamb-19,Jamb+15-K,26,27,Z+86+15*K,Z+89+15*K);
                Box(Brass,Jamb-23,Jamb+23,26,28,Z+166,Z+169);
                Box(CutStone,Jamb-33,Jamb+33,17,29,Spring-5,Spring+3);
                Box(HonedLimestone,Jamb-32,Jamb+32,19,26,Z+28,Z+35);
                for(double U:{Jamb-22,Jamb+22})
                    Rod(Brass,V(U,28,Z+80),V(U,28,Z+158),1.4,5);
                Patina(TEXT("WaterStain_01"),V(Jamb-3,20,Z+52),34,44,1,.27);
            }
            Box(Myrtle,X-154,X+154,10,29,4459,4495);
            Letter(TEXT("VON-WERDT-PASSAGE"),V(X,30,4476),21.,CreamInk);
            for(double H:{4462.,4491.})Box(Brass,X-151,X+151,29,30,H,H+1.5);
            if(South){
                WerdtFrontage36();
                // The flower window ends before the neighbouring No. 34 reveal.
                Box(DeepGlass,384,741,-4,5,4190,4382);
                Box(GraniteBase,384,741,-3,46,4155,4202);
                Box(ClearPane,386,739,43,44,4202,4382);
                for(double U:{386.,560.,739.})Box(Alloy,U-4,U+4,2,47,4202,4386);
                Box(CopperShade,380,746,-2,47,4370,4387);
                Face(Canvas,V(378,4,4400),V(744,4,4400),V(744,98,4385),V(378,98,4385),-V::UpVector);
                Face(Canvas,V(378,4,4401),V(744,4,4401),V(744,98,4386),V(378,98,4386),V::UpVector);
                Box(Linen,378,744,95,99,4367,4386);
                Rod(TrafficYellow,V(693,100,4387),V(693,106,4387),28,22);
                Letter(TEXT("BLUMEN"),V(693,107,4387),11.,DarkInk);
                for(int K=0;K<5;++K){
                    const double U=422.+K*66.+(K>1?12.:0.);
                    QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(U,23,4202),27.,31.*K,32.);
                    for(int I=-1;I<=1;++I){
                        const V Bloom(U+I*18.,26.,4284.+((K*23+I*11+40)%41));
                        Rod(Myrtle,V(U,23,4215),Bloom,1.35,5);
                        Rod(TrafficYellow,Bloom,Bloom+V(0,4,0),13.,14);
                        Rod(Oxblood,Bloom+V(0,4,0),Bloom+V(0,6,0),6.,14);
                    }
                }
                Patina(TEXT("WaterStain_03"),V(623,46,4185),154,31,1,.41);
                Box(Lead,X+104,X+141,21,26,4417,4445);
                Letter(TEXT("36"),V(X+122,27,4431),17.,CreamInk);
            }
            // Signs read from inside the arcade. Their centres meet the
            // higher entrance ceilings, not the low part of the Spitalgasse.
            const V Left=At(V(X+116,-30,0)),Right=At(V(X-116,-30,0));
            Frame(Left,Right);
            Box(Myrtle,0,232,-4,4,Beam-28,Beam);
            Box(Brass,0,232,-5,5,Beam-29,Beam-27);
            Letter(South?TEXT("SPITALGASSE"):TEXT("NEUENGASSE"),V(116,5,Beam-13),18.,CreamInk);
            Frame(Right,Left);
            Letter(South?TEXT("ZUR NEUENGASSE"):TEXT("ZUR SPITALGASSE"),V(116,5,Beam-13),16.,CreamInk);
        };
        StreetFront(true);
        StreetFront(false);
        Frame(V(-77563,-27265,0),V(-77834,-25279,0));
        Face(Linen,V(0,-133,4394),V(2008,-133,4394),V(2008,135,4394),V(0,135,4394),-V::UpVector);
        for(int J=0;J<7;++J){
            const double X=144.+286.*J;
            Rod(LitShade,V(X,0,4395),V(X,0,4389),14,16);
            for(double D:{-1.,1.}){
                // The west party wall comes within 129.08 cm of the axis.
                const double Y=D*123.;
                Box(GraniteBase,X-141,X+141,Y-10,Y+10,4030,4104);
                Box(ShopPane,X-139,X+139,Y-3,Y+3,4104,4344);
                // Low relief behind the Neuengasse panes keeps the survey
                // walls intact. Dark backing hides the generic wall texture.
                auto Inset=[&](int Id,double L,double R,double Depth,double Z,double H){
                    const double W=Y+D*Depth;
                    Face(Id,V(L,W,Z),V(R,W,Z),V(R,W,H),V(L,W,H),V(0,-D,0));
                };
                for(double U:{X-69.,X+69.}){
                    Inset(DeepGlass,U-65,U+65,4,4104,4344);
                    const int Seed=2*J+int(U>X)+int(D>0);
                    if(Seed%3==0){
                        Inset(Seed%2?Oxblood:Myrtle,U-53,U+53,2,4156,4306);
                        WerdtPrint(U,Y+D*2.,4156,106,150,Seed,-D);
                    }else{
                        for(double H:{4164.,4220.,4276.}){
                            Inset(Oak,U-63,U+63,1,H,H+4);
                            for(int K=-1;K<=1;++K){
                                const double B=U+39.*K,T=H+24.+(Seed+K+1)%3*8.;
                                Inset(K%2?Linen:Terracotta,B-14,B+14,2,H+4,T);
                                Inset(Brass,B-2,B+2,1,H+4,T);
                            }
                        }
                    }
                }
                Box(Thyme,X-142,X+142,Y-9,Y+9,4344,4395);
                for(double K:{-139.,0.,139.})Box(CopperShade,X+K-3,X+K+3,Y-9,Y+9,4104,4344);
                Box(Brass,X-140,X+140,Y-10,Y+10,4337,4344);
            }
        }
        TraceMark(TEXT("GumStains_03"),V(195,42,4059),56,42,.42f);
        // The north end flares out asymmetrically. Follow the two surveyed
        // wall lines separately, leaving both side returns open.
        Frame(V(-78152,-24233,0),V(-78095,-24823,0));
        Box(GraniteBase,0,Span,-2,14,4072,4136);
        Box(ShopPane,0,Span,-3,4,4136,4370);
        for(int I=0;I<=5;++I){
            const double X=Span*I/5.;
            Box(PowderSteel,X-4,X+4,3,16,4136,4370);
        }
        Box(AgedLime,0,Span,-4,18,4370,4426);
        Box(Zinc,-1,Span+1,4,24,4426,4432);
        Patina(TEXT("WaterStain_01"),V(486,18,4397),109,53,1,.44);
        Frame(V(-77726,-24573,0),V(-77709,-23886,0));
        Box(WornPlaster,0,Span,-2,8,4078,4438);
        Box(GraniteBase,0,Span,7,14,4076,4128);
        for(double X:{124.,343.,562.}){
            Box(Forged,X-72,X+72,7,23,4148,4345);
            Box(LitShade,X-66,X+66,23,24,4155,4338);
            Box(X>400?Myrtle:Oxblood,X-54,X+54,24,25,4190,4329);
            WerdtPrint(X,25,4190,108,139,int(X/219.));
            for(int I=0;I<3;++I)Box(Lead,X-53,X+41-15*I,25,26,4164+7*I,4167+7*I);
        }
        Box(CopperShade,0,Span,8,19,4368,4374);
        Letter(TEXT("SPITALGASSE    36     >"),V(344,10,4403),20.,DarkInk);
        Patina(TEXT("WaterStain_02"),V(20,8,4311),39,108,1,.36);
        AltstadtFrontage(EGasse::SpitalWest);
    }

    // Spitalgasse 36. The measured wall spans -408.9 to 776.7 in the south
    // portal frame. Its eaves rise from 5732 to 5741. Keep the original shell,
    // arch, lettering and neighbour at No. 34 clear of this decorative facing.
    void WerdtFrontage36(){
        constexpr double L=-406.,R=774.;
        // A shallow print display opposite the flower window. The west jamb
        // starts at -63. All three frames sit behind the same pane.
        Box(GraniteBase,-395,-78,-3,17,4146,4210);
        Box(WalnutSeat,-395,-78,-3,8,4210,4397);
        for(int I=0;I<3;++I){
            const double X=-334.+I*97.;
            Box(Brass,X-44,X+44,8,12,4231,4364);
            Box(Linen,X-41,X+41,12,13,4234,4361);
            WerdtPrint(X,13,4236,78,122,7+I);
        }
        Box(ClearPane,-390,-83,17,18,4210,4388);
        for(double X:{-391.,-82.})Box(Forged,X-4,X+4,3,21,4208,4395);
        Box(CopperShade,-397,-76,1,23,4387,4398);
        Box(PolishedSill,-397,-76,3,23,4201,4210);

        // Three 3 m bays in each course. The installed panels face local +Y.
        // QuartierProp places the centre of the bottom bounds, so restore the
        // measured Y offset of each mesh to align their common wall datum.
        struct FCourse { const TCHAR* Path; double Low,Height,Offset; };
        constexpr FCourse Courses[]={
            {TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_C.SM_WindowKit_Window_3m_C"),4588.,316.73,8.13},
            {TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_A.SM_WindowKit_Window_3m_A"),4957.,307.89,-3.66},
            {TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_B.SM_WindowKit_Window_3m_B"),5326.,318.04,.87}
        };
        Box(AgedLime,L,R,-3,3,4498,5728);
        double Band=4498.;
        for(int I=0;I<3;++I){
            const auto& Row=Courses[I];
            const bool Fitted=SLFab::Exists(Row.Path);
            Box(HonedLimestone,L,R,2,44,Band,Row.Low);
            Box(PolishedSill,L,R,43,52,Row.Low-9.,Row.Low);
            Rod(CopperShade,V(L,51,Row.Low-9.),V(R,51,Row.Low-9.),2.1,6);
            for(int J=0;J<3;++J){
                const double X=-188.+372.*J;
                if(Fitted)QuartierProp(Row.Path,V(X,31.+Row.Offset,Row.Low),Row.Height,0.,300.);
                else QuartierWindow(X,4.,Row.Low+26.,145.,228.-I*13.,2,3*I+J,true);
            }
            Band=Row.Low+Row.Height-.2;
        }
        // Pilasters cover the ends of the imported courses. No new blocking
        // faces or light components. The old opening still owns the collision.
        for(double X:{-371.,-2.,370.,739.}){
            const double A=FMath::Max(L,X-39.),B=FMath::Min(R,X+39.);
            Box(WarmAshlar,FMath::Max(L,X-37.),FMath::Min(R,X+37.),2,46,4512,5660);
            Box(CutStone,A,B,4,53,5642,5660);
            Box(CutStone,A,B,4,53,4506,4530);
        }
        Box(HonedLimestone,L,R,1,46,Band,5701);
        Box(CutStone,L,R,2,63,5701,5718);
        Box(PolishedSill,L,R,-1,71,5718,5729);
        Rod(CopperShade,V(L,69,5727),V(R,69,5727),4.,8);
    }
#endif
