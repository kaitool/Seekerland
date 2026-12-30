// Aarbergergasse 40. Through the stone frontage, under the gallery and into
// the cafe. The three transverse walls and glass-block roof follow SL01.
// Reference: Trachsel + Steiner, Werkschau pp. 38-39, Time Out and Remo
// Neuhaus photographs. The seating, posters and bar are original staging.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>-72400. && Site.X< -69500. && Site.Y>-37850. && Site.Y< -34300.){
                const FVector HofAxis=FVector(247,80,0).GetSafeNormal2D();
                const FVector HofDelta=Site-FVector(-70274.5,-37538,0);
                const double HofU=HofDelta|HofAxis,HofV=HofDelta.Y*HofAxis.X-HofDelta.X*HofAxis.Y;
                if((HofV>-26. && HofV<2210. && FMath::Abs(HofU)<370.) ||
                   (HofU>-1099. && HofU<795. && FMath::Abs(HofV+.08925*HofU-3028.)<7.))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if((S==1 || S==2) && X==-75600 && Y==-37800){
                // Clip exactly one of four disjoint planes per triangle.
                // Keep the return walls, neighbouring flats and terrain intact.
                const FVector HofAxis=FVector(247,80,0).GetSafeNormal2D();
                const FVector HofSide(-HofAxis.Y,HofAxis.X,0),HofShift(X+70274.5,Y+37538.,0);
                TArray<int32> HofKeep;
                HofKeep.Reserve(Indices.Num()+160);
                for(int32 HofIndex=0;HofIndex<Indices.Num();HofIndex+=3){
                    const int32* HofTri=Indices.GetData()+HofIndex;
                    double LowV=1.e9,HighV=-1.e9,LowZ=1.e9,HighZ=-1.e9,LowU=1.e9,HighU=-1.e9;
                    for(int HJ=0;HJ<3;++HJ){
                        const FVector HQ=P[HofTri[HJ]]+HofShift;
                        const double HU=HQ|HofAxis,HV=HQ|HofSide;
                        LowU=FMath::Min(LowU,HU);HighU=FMath::Max(HighU,HU);
                        LowV=FMath::Min(LowV,HV);HighV=FMath::Max(HighV,HV);
                        LowZ=FMath::Min(LowZ,HQ.Z);HighZ=FMath::Max(HighZ,HQ.Z);
                    }
                    const bool HofSky=S==1 && LowZ==4781. && HighZ==4781. && HighV>78. && LowV<2060.;
                    const bool HofStreet=S==2 && LowV>=2948. && HighV<=3133.;
                    const bool HofInner=S==2 && LowV>=2140. && HighV<=2205.;
                    const bool HofDoor=S==2 && LowV>=-4. && HighV<=4.;
                    const double HofHalf=HofStreet?232.:HofInner?219.:HofDoor?115.:121.;
                    const double HofLow=HofStreet?4010.:HofInner?3990.:HofDoor?3968.:78.;
                    const double HofHigh=HofStreet?4350.:HofInner?4370.:HofDoor?4290.:2060.;
                    if((!HofStreet && !HofInner && !HofDoor && !HofSky) ||
                       HighU<=-HofHalf || LowU>=HofHalf || (S==2 && (HighZ<=HofLow || LowZ>=HofHigh))){
                        HofKeep.Append(HofTri,3);continue;
                    }
                    WellFragments(HofTri,HofKeep,[&](FVector HPos,int HEdge){
                        HPos+=HofShift;
                        const double HU=HPos|HofAxis,HV=HofSky?(HPos|HofSide):HPos.Z;
                        return HEdge==0?HU+HofHalf:HEdge==1?HofHalf-HU:HEdge==2?HV-HofLow:HofHigh-HV;
                    });
                }
                Indices=MoveTemp(HofKeep);
            }
#else
    void Aarbergerhof(){
        const V BistroOrigin(-70274.5,-37538,0);
        Frame(BistroOrigin,BistroOrigin+V(247,80,0));
        const V Up=V::UpVector;
        // The entrance crosses the frontage at a slight angle. One continuous
        // 1.97% slope spans the fall from the undercroft to the cafe door.
        constexpr double FloorZ=3999.,EntryZ=4042.;
        auto RiseAt=[](double D){return 3999.+43.*FMath::Clamp(D/2180.,0.,1.);};
        auto FloorBand=[&](int Id,double L,double R,double A0,double B0,double Lift){
            const double Z0=RiseAt(A0)+Lift,Z1=RiseAt(B0)+Lift;
            Face(Id,V(L,A0,Z0),V(R,A0,Z0),V(R,B0,Z1),V(L,B0,Z1),Up);
        };
        FloorBand(Stone,-245,245,0,2180,0);
        Box(Stone,-245,245,2180,3056,3995,EntryZ);
        Box(Slate,-251,251,2118,3055,4340,4354);
        for(double D:{-1.,1.}){
            const double X=D*241.;
            Box(Stone,X-14,X+14,3,3049,3960,4373);
            Block(D*186,1067,4350,65,1062,19);
            Block(D*112,59,4117,5,63,119);
        }
        Block(0,1069,4780,122,992,3);
        Block(0,77,4349,137,78,17);
        Box(Stone,-687,480,-1091,0,3942,FloorZ);
        Box(Slate,-687,480,-1091,0,4313,4324);
        Box(Stone,-687,480,-1091,-1071,FloorZ,4313);
        Box(Stone,-687,-667,-1072,-1,FloorZ,4313);
        Box(Stone,461,480,-1072,-1,FloorZ,4313);
        Box(Stone,-687,-114,-20,-1,FloorZ,4313);
        Box(Stone,114,480,-20,-1,FloorZ,4313);
        Box(Stone,-114,114,-20,1,4234,4313);
        // Bar, banquettes and table envelopes. Leave a clear sightline from
        // the pavement to the dining room, including the widest chair backs.
        Block(-321,-241,4052,42,217,56);
        Block(-483,-421,4052,122,37,56);
        Block(430,-537,4048,31,512,50);
        Block(-636,-767,4048,32,279,50);
        static constexpr double BistroTables[][3]={
            {332,-171,-1},{332,-486,-1},{332,-814,-1},
            {-542,-602,1},{-542,-916,1},{-231,-800,0}};
        for(const auto& T:BistroTables){
            Block(T[0],T[1],4036,47,47,39);
            if(T[2]!=0.)Block(T[0]+T[2]*75.,T[1],4041,28,28,43);
            else for(double D:{-1.,1.})Block(T[0],T[1]+D*75.,4041,27,27,43);
        }
        for(double D:{-1.,1.})for(double Y:{590.,1450.})
            Block(D*160,Y,RiseAt(Y)+39.,41,99,44);
        const V WallA(-72280,-34902,0),WallB(-70430,-34480,0);
        Frame(WallA,WallB);
        static constexpr double PierU[]={28.,435.,836.,1374.,1870.};
        for(double U:PierU)Block(U,174,4152,27,23,158);
        Block(946,106,4361,941,87,19);
        for(int J=0;J<4;++J){
            const double W=(PierU[J+1]-PierU[J]-52.)*.5;
            Arch(PierU[J]+26.+W,196,4274,W,55.,44.,4373);
        }
        Frame(BistroOrigin,BistroOrigin+V(247,80,0));
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const FColor IceInk(155,217,252),WarmInk(251,229,183),DarkInk(44,43,38);
        auto FloorMark=[&](const TCHAR* Key,V Point,double Width,double Height,float Alpha){
            SLRegion::ApplyPatina(Host,Key,At(Point),FRotationMatrix::MakeFromXZ(-Up,Along).Rotator(),Width,Height,4.,2,Alpha);
        };
        for(int J=0;J<2;++J){
            const double Start=J?2180.:0.,End=J?3056.:2180.;
            FloorBand(ConcourseGranite,-227,227,Start,End,.67);
            for(double D:{-1.,1.}){
                const double X=D*102.;
                FloorBand(PolishedSill,X-10,X+10,Start,End,.92);
                FloorBand(Brass,X-.7,X+.7,Start,End,1.08);
            }
            for(double Y=Start+75.;Y<End;Y+=75.)FloorBand(Graphite,-227,227,Y,Y+.55,1.11);
        }
        FloorMark(TEXT("GumStains_02"),V(-36,2671,4043),69,56,.38f);
        FloorMark(TEXT("CoffeeStain_01"),V(101,1328,RiseAt(1328)+1),44,31,.51f);
        FloorMark(TEXT("PaverCracked_03"),V(-51,775,RiseAt(775)+1),68,61,.39f);
        // A flush glazed roof over the court. Black steel in the shop fronts,
        // narrow brass beads and a continuous light-coloured gallery fascia.
        Face(ClearPane,V(-122,77,4780),V(122,77,4780),V(122,2061,4780),V(-122,2061,4780),-Up);
        Face(ClearPane,V(-122,77,4782),V(122,77,4782),V(122,2061,4782),V(-122,2061,4782),Up);
        for(int K=0;K<=8;++K){
            const double X=-121.+K*30.25;
            Box(Zinc,X-1.2,X+1.2,76,2062,4776,4784);
        }
        for(int K=0;K<=66;++K){
            const double Y=78.+K*(1982./66.);
            Box(K%6?Zinc:PowderSteel,-124,124,Y-1.2,Y+1.2,K%6?4776:4763,4783);
        }
        Box(WarmAshlar,-253,253,24,156,4330,4366);
        for(double D:{-1.,1.}){
            const double X=184.*D,RailX=D*122.;
            Box(WarmAshlar,X-63,X+63,0,2140,4330,4366);
            Box(Brass,RailX-3,RailX+3,42,2140,4362,4368);
            Box(WalnutSeat,RailX-4,RailX+4,149,2142,4468,4474);
            Box(DeepGlass,D*245.-6,D*245.+6,0,2143,4366,4779);
            for(int J=0;J<68;++J){
                const double Y=153.+J*29.5,W=J%4?1.1:2.6;
                Box(Forged,RailX-W,RailX+W,Y-W,Y+W,4367,4468);
                if(!(J%4))Box(Zinc,D*242.-6,D*242.+6,Y-5,Y+5,4366,4781);
            }
            for(int J=0;J<11;++J){
                const double Y=22.+J*272.,EndY=Y+266.,Z=RiseAt(Y);
                const double Inner=D*196.;
                auto Strip=[&](int Id,double A0,double B0,double NearU,double FarU,double Bottom,double Top){
                    Box(Id,D>0?NearU:-FarU,D>0?FarU:-NearU,A0,B0,Bottom,Top);
                };
                Strip(GraniteBase,Y,EndY,194,228,Z-38,Z+35);
                Strip(J%3?ShopPane:Oak,Y,EndY,222,228,Z+35,4301);
                Strip(Graphite,Y,EndY+6,193,231,4301,4330);
                Strip(Brass,Y,EndY,191,197,4297,4302);
                for(double T:{Y,EndY})Strip(PowderSteel,T-3,T+3,193,232,Z-35,4305);
                Strip(ClearPane,Y+3,EndY-3,195,197,Z+35,4299);
                if(J%3==0){
                    for(int K=0;K<3;++K){
                        const double H=Z+35+62*K;
                        Strip(WalnutSeat,Y+5,EndY-5,198,226,H,H+4);
                        for(int L=0;L<5;++L){
                            const double A0=Y+15.+49.*L;
                            Strip((L+J+K)%3?Linen:Terracotta,A0,A0+32,202,217,H+4,H+24+(K+L)%3*8);
                        }
                    }
                }else{
                    Strip(LitShade,Y+64,EndY-64,216,225,Z+60,4268);
                    Strip((J%2)?Oxblood:Myrtle,Y+72,EndY-72,215,217,Z+84,4257);
                }
                Rod(LitShade,V(Inner,Y+120,4332),V(Inner,Y+120,4326),10,14);
            }
        }
        Box(Forged,-124,124,150,156,4470,4475);
        for(int J=-5;J<=5;++J)Box(Forged,22*J-1,22*J+1,151,154,4366,4472);
        for(double Y:{250.,850.,1450.,2000.}){
            Rod(Lead,V(0,Y,4776),V(0,Y,4397),1.2);
            Rod(Zinc,V(0,Y,4397),V(0,Y,4391),20,16);
            Rod(LitShade,V(0,Y,4390),V(0,Y,4368),15,16);
        }
        Face(Linen,V(-225,2130,4338),V(225,2130,4338),V(225,3042,4338),V(-225,3042,4338),-Up);
        for(double Y:{2280.,2570.,2860.})Rod(LitShade,V(0,Y,4339),V(0,Y,4335),18,16);

        // Café threshold. Two open leaves fold towards the arcade, not into
        // the bar. The upper glazing is backed by the structural lintel.
        for(double D:{-1.,1.}){
            const double X=D*110.;
            Box(ClearPane,X-1,X+1,4,120,4006,4227);
            for(double Y:{2.,121.})Box(Brass,X-3,X+3,Y-3,Y+3,4000,4234);
            for(double Z:{4000.,4091.,4227.})Box(Oak,X-4,X+4,0,125,Z,Z+7);
            Rod(Brass,V(X-D*6.,101,4098),V(X-D*6.,101,4146),2.);
            Box(PowderSteel,D*179-58,D*179+58,0,10,3970,4329);
            Box(LitRoom,D*179-50,D*179+50,11,13,4041,4215);
            Box(Brass,D*179-55,D*179+55,7,21,4032,4042);
        }
        Box(DeepGlass,-240,240,4,17,4233,4329);
        Box(CopperShade,-240,240,14,26,4231,4239);
        Letter(TEXT("CAFÉ"),V(-3,19,4311),17.,IceInk);
        // One continuous, slanting light tube. Its rises and descenders
        // are laid out on the transom rather than in the game HUD.
        auto Script=[&](V Start,double Scale){
            auto Sweep=[&](std::initializer_list<FVector2D> Keys){
                V Previous=V::ZeroVector;
                for(const auto& K:Keys){
                    const V Q=Start+Scale*V(K.X+.19*K.Y,0,K.Y);
                    if(!Previous.IsNearlyZero())Rod(LitShade,Previous,Q,Scale*1.1,6);
                    Previous=Q;
                }
            };
            Sweep({{-12,-1},{-2,0},{10,22},{24,42},{30,46},{31,38},{27,2},{31,0},{42,6}});
            Sweep({{-5,11},{9,17},{35,17}});
            Sweep({{55,14},{52,19},{44,18},{39,13},{36,4},{38,0},{43,0},{51,7},{55,19},{52,4},{55,0},
                {63,6},{66,17},{69,20},{70,16},{79,15},{75,10},{72,3},{74,0},{83,6},{97,34},{96,40},
                {92,38},{84,18},{82,4},{84,0},{92,0},{100,9},{99,17},{94,18},{86,11},{94,7},{106,10},
                {113,14},{115,18},{111,20},{105,16},{103,6},{106,0},{113,1},{122,8}});
            Sweep({{120,6},{124,17},{127,20},{128,16},{137,15},{133,9},{131,3},{133,0},{142,6},
                {149,18},{154,19},{158,14},{157,6},{150,1},{143,2},{141,7},{144,14},{153,19},{160,17},
                {156,-7},{151,-17},{145,-22},{139,-20},{139,-16},{149,-10},{166,6}});
            Sweep({{165,7},{175,13},{178,17},{174,20},{168,17},{164,10},{164,3},{168,0},{175,1},
                {184,8},{188,19},{192,17},{199,15},{194,7},{194,1},{198,0},{207,8},{221,35},{220,40},
                {216,38},{207,15},{203,0},{215,16},{221,18},{221,13},{218,4},{220,0},{229,6},
                {235,16},{241,19},{246,16},{246,8},{241,1},{235,0},{230,3},{229,9},{232,15},{239,19},
                {245,17},{247,12},{255,16},{266,35},{265,40},{260,39},{254,21},{249,-17},
                {252,-22},{256,-16},{258,-8},{254,0},{268,2},{281,8}});
            Sweep({{242,12},{270,16}});
        };
        Script(V(-135,22,4260),1.);
        // The dining room is below a second, lower roof. Narrow staggered
        // wood strips lead from the entrance towards the large luminous disc.
        Box(WalnutSeat,-665,460,-1071,0,3999,3999.8);
        for(int I=0;I<20;++I){
            const double Y=-1067.+53.*I;
            Box(WornWood,-665,460,Y,Y+1,3999.8,4000.);
            for(int J=0;J<4;++J){
                const double X=-650.+(I%3)*91.+271.*J;
                Box(Oak,X,X+1,Y,Y+53.,3999.8,4000.);
            }
        }
        Box(Linen,-667,461,-1072,-15,4310,4313);
        Box(Lime,-665,460,-1071,-1063,4097,4310);
        Box(WalnutSeat,-666,460,-1071,-1056,3999,4104);
        Box(Oak,-666,460,-1058,-1050,4102,4111);
        for(int I=0;I<18;++I)Box(Oak,-665+62*I,-662+62*I,-1056,-1052,4003,4102);
        for(double X:{-662.,456.}){
            const double D=X<0?1.:-1.;
            Box(Lime,X-5,X+5,-1070,-18,4103,4311);
            Box(WalnutSeat,X-7,X+7,-1070,-18,3999,4105);
            Box(Oak,X-10,X+10,-1070,-18,4105,4111);
            for(double Y:{-100.,-425.,-736.,-987.}){
                const V Stem(X,Y,4190),End=Stem+V(22*D,0,0);
                Rod(Brass,Stem,End,2.);
                Rod(Brass,End,End+Up*12.,2.);
                for(int I=0;I<5;++I){
                    const double H=12.+I*4.6;
                    Rod(LitShade,End+Up*H,End+Up*(H+4.6),I==0 || I==4?7.:I==2?11.5:10.,10);
                }
            }
        }
        Box(WalnutSeat,398,455,-1045,-33,3999,4042);
        Box(Oxblood,397,450,-1045,-33,4042,4048);
        Box(Oxblood,438,450,-1045,-33,4048,4097);
        Box(WalnutSeat,-658,-602,-1045,-493,3999,4042);
        Box(Oxblood,-653,-601,-1045,-493,4042,4048);
        Box(Oxblood,-653,-640,-1045,-493,4048,4097);
        auto Setting=[&](double X,double Y,double H,bool Round,int K){
            Rod(Forged,V(X,Y,H),V(X,Y,H+4),29.,14);
            Rod(Lead,V(X,Y,H+3),V(X,Y,H+73),5.);
            if(Round){
                Rod(WalnutSeat,V(X,Y,H+70),V(X,Y,H+76),43.,22);
                Rod(Brass,V(X,Y,H+73),V(X,Y,H+74),43.4,22);
            }else{
                Box(Oak,X-42,X+42,Y-42,Y+42,H+71,H+75);
                Box(Linen,X-44,X+44,Y-44,Y+44,H+75,H+76);
                for(double D:{-1.,1.}){
                    Box(Linen,X+44*D-1,X+44*D+1,Y-44,Y+44,H+52,H+76);
                    Box(Linen,X-44,X+44,Y+44*D-1,Y+44*D+1,H+52,H+76);
                }
            }
            if(K%3==0)
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_ReservedSign.SM_ReservedSign"),V(X,Y,H+76),13.,-11.,24.);
            else{
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X+8,Y+16,H+76),10.,11.*K,15.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate2.SM_Plate2"),V(X-12,Y-17,H+76),3.,23.,24.);
            }
            Rod(Amber,V(X+19,Y-10,H+76),V(X+19,Y-10,H+87),4.,8);
            Rod(LitShade,V(X+19,Y-10,H+87),V(X+19,Y-10,H+89),2.,8);
        };
        auto Chair=[&](double X,double Y,double Z,double Angle){
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"),V(X,Y,Z),87.,Angle,56.);
        };
        for(int J=0;J<6;++J){
            const auto& T=BistroTables[J];
            Setting(T[0],T[1],4000.,J==1 || J==3,J);
            if(T[2]!=0.)Chair(T[0]+75*T[2],T[1],4000,T[2]>0?177.:3.);
            else for(double D:{-1.,1.})Chair(T[0],T[1]+D*75.,4000,-90*D);
        }
        for(double D:{-1.,1.})for(double Y:{590.,1450.}){
            Setting(160*D,Y,RiseAt(Y)+.67,Y>1000,D>0?2:3);
            for(double Sign:{-1.,1.}){
                const double ChairY=Y+Sign*73.;
                Chair(160*D,ChairY,RiseAt(ChairY)+.67,-90.*Sign);
            }
        }
        const V Hub(-57,-725,4308);
        Rod(LitShade,Hub,Hub-Up*8.,176.,36);
        Rod(Brass,Hub-Up*8.,Hub-Up*10.,14.,16);
        for(int K=0;K<24;++K){
            auto Radial=[&](int J,double Radius){
                const double T=J*PI/12.;
                return Hub+V(Radius*FMath::Cos(T),Radius*FMath::Sin(T),-8.8);
            };
            for(double R:{89.,176.})Rod(Brass,Radial(K,R),Radial(K+1,R),1.15,6);
            if(!(K%2))Rod(Brass,Radial(K,12),Radial(K,176),1.1,6);
        }
        // Framed bistro posters. Original colour blocks, type and motifs.
        for(int J=0;J<7;++J){
            const double X=-580.+J*154.,H=4128.+(J%3)*9.;
            const int Id=J%3==0?Oxblood:J%3==1?Myrtle:RailShade;
            Box(Oak,X-62,X+62,-1064,-1056,H,H+136);
            Box(Canvas,X-58,X+58,-1056,-1054,H+4,H+132);
            Box(Id,X-53,X+53,-1054,-1052,H+8,H+128);
            Rod(J%2?Honey:Terracotta,V(X-8,-1052,H+62),V(X-8,-1050,H+62),36.,20);
            for(int K=0;K<=4;++K)Box(Linen,X-34+8*K,X-30+8*K,-1050,-1049,H+18,H+36+K*7);
            if(!(J%2))Letter(J==0?TEXT("THUN"):J==2?TEXT("JAZZ"):J==4?TEXT("AARE"):TEXT("BERN"),V(X,-1049,H+110),19.,WarmInk);
        }
        // Return bar. A free aisle behind the case allows a bartender there.
        Box(WalnutSeat,-361,-281,-455,-26,3999,4100);
        Box(WalnutSeat,-608,-361,-455,-386,3999,4100);
        Box(PolishedSill,-372,-273,-462,-21,4100,4107);
        Box(PolishedSill,-613,-372,-462,-380,4100,4107);
        Box(Vermilion,-282,-278,-448,-41,4095,4099);
        Box(Oak,-642,-615,-363,-35,4000,4266);
        for(int J=0;J<3;++J){
            const double Z=4117.+J*47.;
            Box(WalnutSeat,-651,-587,-361,-41,Z-5,Z);
            for(int I=0;I<10;++I){
                const double Y=-335.+29.*I;
                if((I+J)%4==0)
                    QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(-603,Y,Z),32.,17.*I,14.);
                else{
                    Rod((J+I)%2?Myrtle:Bronze,V(-603,Y,Z),V(-603,Y,Z+23),6.,6);
                    Rod(Brass,V(-603,Y,Z+22),V(-603,Y,Z+32),2.2,6);
                }
            }
        }
        Rod(Brass,V(-263,-453,4025),V(-263,-30,4025),2.8);
        for(double Y:{-442.,-256.,-41.})Rod(Brass,V(-282,Y,4025),V(-263,Y,4025),2.8);
        Box(ClearPane,-288,-286,-407,-220,4107,4156);
        Box(ClearPane,-364,-286,-407,-220,4156,4158);
        for(double Y:{-407.,-220.})Box(Brass,-292,-286,Y-3,Y+3,4107,4157);
        Box(LitShade,-339,-321,-402,-226,4151,4156);
        for(int K=0;K<6;++K){
            const double Y=-388.+K*29.;
            Rod(Linen,V(-320,Y,4107),V(-320,Y,4110),12.,14);
            Rod(Honey,V(-320,Y,4110),V(-320,Y,4123),9.,10);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(-321,-74,4107),27.,0.,31.);
        for(int J=0;J<7;++J){
            const double T=J*2.4;
            const V Tip(-321.+15*FMath::Sin(T),-74.+15*FMath::Cos(T),4150.+(J%3)*6.);
            Rod(Myrtle,V(-321,-74,4126),Tip,1.,5);
            Rod(J%2?Vermilion:Honey,Tip,Tip+Up*5.,5.4,7);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(-326,-159,4107),17.,25.,20.);
        Glow(V(0,-690,4261),1130.f,681.f,3280.f,2300.f);
        Glow(V(-285,-194,4235),515.f,420.f,2970.f,2040.f);
        Glow(V(0,365,4268),610.f,429.f,3650.f,2950.f);
        Glow(V(0,1760,4295),740.f,573.f,3730.f,2650.f);

        // Street frontage is rotated by five degrees relative to the court.
        // East and west pier faces stay inside the neighbouring survey seams.
        Frame(WallA,WallB);
        const double Toes[]={4012.,4028.,4024.,4029.,4030.};
        for(int I=0;I<5;++I){
            const double U=PierU[I],Z=Toes[I];
            Box(GraniteBase,U-28,U+28,149,199,Z-29,Z+38);
            Box(CutStone,U-26,U+26,151,197,Z+38,4322);
            Box(HonedLimestone,U-28,U+28,145,200,4260,4276);
            if(I==1 || I==3)Patina(TEXT("WaterStain_02"),V(U-3,197,4201),42,109,2,.36);
            if(I==4)break;
            const double L=U+26.,R=PierU[I+1]-26.,C=(L+R)*.5;
            if(I==2)continue;
            Box(GraniteBase,L,R,0,23,Z-17,Z+40);
            Box(ShopPane,L+3,R-3,-2,7,Z+40,4315);
            Box(PowderSteel,L,R,0,14,4313,4355);
            for(double X:{L+3.,C,R-3.})Box(Bronze,X-3,X+3,7,21,Z+40,4313);
            Box(Oak,L,R,9,17,4242,4248);
        }
        Box(Lime,1,1896,1,192,4344,4377);
        Box(CutStone,0,1896,0,203,4377,4395);
        Box(HonedLimestone,3,1893,2,13,4395,5572);
        for(int J=0;J<4;++J){
            const double Z=4411.+301.*J;
            for(int I=0;I<8;++I){
                const double X=125.+235.*I,H=J==3?149.:192.;
                const int Id=(I+J*5)%9==3?LitShade:(I+J)%3?Glass:DeepGlass;
                Box(CutStone,X-66,X+66,12,25,Z-5,Z+H+8);
                Face(Id,V(X-58,26,Z),V(X+58,26,Z),V(X+58,26,Z+H),V(X-58,26,Z+H),V::RightVector);
                Box(Canvas,X-2,X+2,26,30,Z,Z+H);
                for(int K=1;K<4;++K)Box(Canvas,X-58,X+58,26,29,Z+K*H/4.,Z+K*H/4.+2.);
                Box(PolishedSill,X-73,X+73,14,47,Z-7,Z);
                if(!J || J==1){
                    for(int K=-3;K<=3;++K)Rod(Forged,V(X+18*K,41,Z),V(X+18*K,41,Z+34),1.);
                    Rod(Forged,V(X-61,41,Z+34),V(X+61,41,Z+34),2.);
                }
                if((I+J*2)%5==0)Patina(TEXT("SillDrip_02"),V(X+13,13,Z-38),102,57,1,.33);
            }
        }
        Box(CutStone,-4,1899,0,76,5530,5553);
        Box(Zinc,-4,1899,0,82,5553,5561);
        for(double U:{52.,1810.}){
            Rod(Zinc,V(U,58,4394),V(U,58,5533),5.7);
            for(int J=0;J<5;++J)Rod(Graphite,V(U,13,4450+229*J),V(U,58,4450+229*J),2.);
        }
        Script(V(865,70,4650),1.63);
        Box(SbbBlue,1385,1429,199,203,4232,4263);
        Letter(TEXT("40"),V(1407,204,4247),18.,FColor::White);
        Letter(TEXT("CAFÉ     AARBERGERHOF"),V(1104,194,4360),17.,DarkInk);
        // Small double-sided enamel blade. A geometric penguin on the
        // projecting bracket identifies the entrance from either direction.
        Rod(Forged,V(1374,196,4362),V(1374,305,4362),3.);
        for(double Y:{225.,289.})Rod(Forged,V(1374,Y,4362),V(1374,Y,4347),1.5);
        Box(Forged,1368,1380,211,304,4278,4350);
        for(double D:{-1.,1.}){
            const double X=1374.+D*6.;
            auto Badge=[&](int Id,double Y,double Z,double R,double T){
                Rod(Id,V(X+D*T,Y,Z),V(X+D*(T+1.),Y,Z),R,16);
            };
            Badge(Canvas,257,4314,34,0.);
            Badge(Graphite,256,4310,20,1.);
            Badge(Graphite,255,4328,11,1.);
            Badge(Linen,258,4307,13,2.);
            Badge(Honey,266,4326,3.5,2.);
        }
        Patina(TEXT("RisingDamp_01"),V(365,23,4047),69,22,1,.42);
    }
#endif
