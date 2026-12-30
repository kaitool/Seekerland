// Falkenplatz, Bern. South end of the Falkenburg terrace, the University
// stop and the kiosk. The little coffee counter is an original playable room.
#if defined(SL_FALKEN_COURTS)
            Segment(FVector(-122585,-45507,0),FVector(-125699,-49027,0),709);
            Segment(FVector(-122408,-48634,0),FVector(-120810,-46803,0),712);
#elif defined(SL_FALKEN_PAVING)
            if(Mode==709){
                Paint(12,0,Len,0,404,0.,.032);
                Paint(8,459,1610,-116,180);
                for(int I=0;I<3;++I)Paint(5,804,1280,229+I*7,232+I*7);
                continue;
            }
            if(Mode==712){
                Paint(12,0,Len,0,772);
                // Only split the near-field cobbles where this triangle lies.
                for(int J=0;J<30;++J){
                    const double D=20.+J*19.;
                    if(Hi<D || Lo>D+19)continue;
                    for(int I=FMath::Max(0,FMath::FloorToInt32((L-442.)/28.));I<53;++I){
                        const double U=390.+28.*I+(J%2)*14.;
                        if(U>R)break;
                        if(U+28.<L)continue;
                        Paint((I+J*3)%11?8:7,U,U+26.5,D,D+17.8);
                        if((I+J*7)%13==0)Paint(11,U,U+27,D+17.8,D+19.);
                    }
                }
                continue;
            }
#elif defined(SL_QUARTIER_TRIM)
#include "SLUniHoefe.inl"
            if(Site.X> -126000. && Site.X< -121000. && Site.Y> -49200. && Site.Y< -46800.){
                const FVector U=FVector(-1682,-1901,0).GetSafeNormal2D();
                const FVector Q=Site-FVector(-124016,-47125,0);
                const double D=Q.Y*U.X-Q.X*U.Y,T0=FVector::DotProduct(Q,U);
                if(FMath::Abs(FVector::DotProduct(U,N))<.03 &&
                    ((T0>0. && T0<2575. && FMath::Abs(D)<30.) ||
                     (T0> -1570. && T0< -482. && FMath::Abs(D-2196.)<13.)))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==0 && X==-126000 && Y==-50400){
                // One DSM knot had interpolated a raised bed across the stop.
                // Its 1.30 m retaining wall is now independent of the footway.
                for(auto& Point:P)
                    if(Point.X==2400. && Point.Y==4200. && Point.Z==6302.)Point.Z=6172.;
            }
            if(S==2 && X==-126000 && Y==-50400){
                const FVector Row=FVector(-1682,-1901,0).GetSafeNormal2D();
                TArray<int32> Arcade;
                Arcade.Reserve(Indices.Num()+48);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    bool Panel=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Tri[J]]+FVector(X,Y,0);
                        if(FVector::DistSquared2D(Q,FVector(-124390,-47552,0))>1. &&
                           FVector::DistSquared2D(Q,FVector(-124602,-47793,0))>1.)Panel=false;
                    }
                    if(!Panel){Arcade.Append(Tri,3);continue;}
                    WellFragments(Tri,Arcade,[&](FVector Q,int Edge){
                        const double U=FVector::DotProduct(Q+FVector(X+124016,Y+47125,0),Row);
                        return Edge==0?U-628.:Edge==1?828.-U:Edge==2?Q.Z-6170.:6460.-Q.Z;
                    });
                }
                Indices=MoveTemp(Arcade);
            }
#else
    void Falkenplatz(){
        auto Row=[&](){Frame(V(-124016,-47125,0),V(-125698,-49026,0));};
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Row();
        const V T=At(V(-1610,117,6174)),F=Along;
        Frame(T,T+F*100.);
        TicketMachine(TEXT("Universität"),TEXT("20"));
        Row();
        Box(Stone,-1540,-674,-350,-140,6045,6297);
        Block(-1081,23,6280,330,5,117);
        Block(-1042,65,6189,261,22,24);
        Box(Slate,-1453,-724,-23,207,6412,6426);
        // Three low step edges and a glazed, open arch; all shared on server.
        Box(Stone,540,909,-465,81,6050,6202);
        for(int I=0;I<3;++I){
            const double D=81.+I*33.,Z=6188.-14.*I;
            Box(Stone,605-I*4,851+I*4,D,D+33,6060,Z);
            if(Draw)Box(PolishedSill,603-I*4,853+I*4,D-.5,D+34,Z-6,Z+.65);
        }
        Box(Slate,530,544,-465,-6,6115,6495);
        Box(Slate,904,915,-465,-6,6115,6495);
        Box(Slate,541,910,-465,-453,6115,6495);
        Box(Slate,532,914,-457,15,6480,6495);
        Block(727,-308,6250,154,35,50);
        Block(599,30,6334,30,28,133);
        Block(856,30,6334,30,28,133);
        Frame(V(-122040,-48212,0),V(-121339,-47409,0));
        for(double X:{122.,420.})Block(X,362,6204,33,33,41);
        if(!Draw)return;
        Row();
        Box(GraniteBase,-1541,-673,-351,-139,6091,6298);
        Box(WarmAshlar,-1543,-671,-355,-132,6298,6304);
        for(double U:{-1420.,-1261.,-1096.,-933.,-761.}){
            Rod(Zinc,V(U,25,6150),V(U,25,6412),3.7);
            Box(Lead,U-3,U+3,10,168,6395,6412);
        }
        Box(ClearPane,-1418,-760,21,23,6188,6400);
        for(double D:{6323.,6327.})Box(Chalk,-1418,-760,23,24,D,D+1.6);
        Box(Zinc,-1454,-723,-24,208,6410,6428);
        Box(LitShade,-1350,-815,69,87,6408,6410);
        for(int J=0;J<6;++J){
            const double D=43.+J*7.7;
            Box(WalnutSeat,-1303,-780,D,D+6.6,6208,6214);
            if(J<4)Box(WalnutSeat,-1303,-780,32-J,36-J,6220+8*J,6227+8*J);
        }
        for(double X:{-1281.,-1210.,-1060.,-907.,-805.}){
            Box(Forged,X-3,X+3,32,85,6203,6208);
            Rod(Lead,V(X,35,6156),V(X,35,6246),2.7);
        }
        Box(Lead,-1407,-1304,27,30,6257,6377);
        Box(Canvas,-1401,-1310,30,31,6263,6371);
        for(int I=0;I<16;++I)Box(I%4?Graphite:Vermilion,-1397,-1317,31,32,6270+6*I,6272+6*I);
        Letter(TEXT("20   Bern Bahnhof"),V(-1061,209,6419),12,FColor::White);
        for(double X:{-1400.,-1214.,-1030.,-865.})
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Seedling_01.SM_CommonHazel_Seedling_01"),
                V(X,-238,6294),122.,X,173.);
        QuartierProp(TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01"),
            V(-430,38,6165),946.,24.,925.);
        Cycle(-299,131,RedMetal,6165.,-.9);
        Cycle(-109,152,Graphite,6162.5,-.7);
        // The sandstone plinth is cut between the arches, not a continuous
        // backing sheet. The inner reveal of the centre bay remains open.
        auto Rustica=[&](double L,double R){
            Box(GraniteBase,L,R,0,49,6060,6208);
            for(int J=0;J<9;++J){
                const double Z=6208.+J*33.;
                Box(J%4?WarmAshlar:CutStone,L,R,0,53,Z,Z+30);
                Box(PaleStone,L+1,R-1,52,55,Z+26,Z+30);
            }
        };
        auto ShopArc=[&](double X,double Radius,double Rise,bool Door,bool Open){
            const double Z=6503.-Rise;
            auto Bend=[&](int J,double Extra){
                const double A=(J/13.-.5)*PI;
                return V(X+(Radius+Extra)*FMath::Sin(A),61,Z+(Rise+Extra)*FMath::Cos(A));
            };
            for(int J=0;J<13;++J){
                const V P=Bend(J,0),Q=Bend(J+1,0),A=Bend(J,26),B=Bend(J+1,26);
                const V Skew=(Q-P)*.024,In(0,17,0);
                Face(J==6?PaleStone:WarmAshlar,P+Skew,Q-Skew,B-Skew,A+Skew,V::RightVector);
                Face(GraniteBase,P+Skew,Q-Skew,Q-Skew-In,P+Skew-In,-V::UpVector);
                Face(CutStone,A-In,B-In,V(B.X,44,6547),V(A.X,44,6547),V::RightVector);
                Face(Door?DeepGlass:Glass,P-In,Q-In,V(Q.X,44,Z-1),V(P.X,44,Z-1),V::RightVector);
            }
            Box(Door?Oak:Honey,X-Radius,X+Radius,32,49,Z-9,Z);
            if(Open)return;
            Box(Door?Oak:Glass,X-Radius,X+Radius,28,44,6184,Z-9);
            for(double D:{-.95,0.,.95})Box(Door?Bronze:Lead,X+Radius*D-3,X+Radius*D+3,44,50,6184,Z-9);
            if(Door){
                for(double D:{-.48,.48}){
                    const double U=X+D*Radius;
                    Box(DeepGlass,U-20,U+20,44,48,6281,Z-21);
                    Box(WornWood,U-19,U+19,44,47,6196,6255);
                }
                Rod(Brass,V(X+11,52,6265),V(X+11,52,6329),2.);
                Box(Concrete,X-Radius,X+Radius,2,80,6110,6186);
            }else{
                Box(GraniteBase,X-Radius,X+Radius,0,47,6030,6212);
                Box(PolishedSill,X-Radius-1,X+Radius+1,24,59,6210,6220);
                Box(Lead,X-Radius,X+Radius,44,49,Z-61,Z-56);
            }
        };
        Rustica(0,106);Rustica(364,580);Rustica(876,997);Rustica(1219,1330);
        Rustica(1466,1592);Rustica(1866,1944);Rustica(2220,2336);Rustica(2474,2574);
        ShopArc(235,129,48,false,false);ShopArc(728,148,59,false,true);
        ShopArc(1108,111,49,false,false);ShopArc(1398,68,91,true,false);
        ShopArc(1729,137,50,false,false);ShopArc(2082,138,50,false,false);ShopArc(2405,69,87,true,false);
        Box(WarmAshlar,0,2574,0,57,6502,6550);
        Box(PolishedSill,-5,2580,0,68,6544,6557);
        for(double S:{-1.,1.}){
            const double X=728+S*124;
            Box(FactoryGlass,X-24,X+24,28,34,6202,6440);
            Box(Oak,X-25,X+25,27,46,6202,6222);
            for(double J:{-22.,22.})Box(Oak,X+J-3,X+J+3,28,46,6202,6441);
            Rod(Bronze,V(X,32,6310),V(X,168,6265),2.);
            Rod(Bronze,V(X,163,6137),V(X,163,6266),2.);
        }
        Letter(TEXT("K A F F E E"),V(728,47,6473),23,FColor(253,229,182));
        Box(ConcourseGranite,545,904,-451,79,6202,6203);
        Box(AgedLime,543,903,-453,-448,6203,6479);
        Box(WalnutSeat,574,880,-343,-272,6203,6290);
        Box(HonedLimestone,570,884,-347,-267,6290,6296);
        Box(Graphite,612,837,-448,-444,6329,6440);
        Letter(TEXT("Espresso     4.50"),V(724,-441,6398),15,FColor(235,232,213));
        Letter(TEXT("Café crème   5.00"),V(724,-441,6369),15,FColor(235,232,213));
        for(double X:{623.,817.}){
            Rod(Graphite,V(X,-287,6432),V(X,-287,6481),1.);
            Rod(Honey,V(X,-287,6431),V(X,-287,6425),15.,16);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(814,-299,6296),17,26.);
        if(SLFab::Exists(FUniKit::Cup))QuartierProp(FUniKit::Cup,V(686,-292,6296),7.4,149.,15.);
        else QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(681,-292,6296),10,149.);
        if(SLFab::Exists(FCafeKit::Espresso))QuartierProp(FCafeKit::Espresso,V(746,-307,6296),44.5,0.,83.);
        if(SLFab::Exists(FCafeKit::Tarts))QuartierProp(FCafeKit::Tarts,V(651,-307,6296),5.6,0.,44.);
        if(SLFab::Exists(FCafeKit::Glass))QuartierProp(FCafeKit::Glass,V(841,-296,6296),8.,24.,8.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(603,-305,6296),44,21.,37.);

        // Salmon brick, cut surrounds, paired shutters and drip ledges.
        Box(KilnRed,0,2574,-9,28,6550,7751);
        for(double X:{15.,462.,993.,1300.,2550.}){
            Box(WarmAshlar,X-17,X+17,28,43,6550,7768);
            Box(PaleStone,X-29,X+29,20,60,7683,7759);
        }
        auto Sash=[&](double X,double Z,bool Blind){
            QuartierWindow(X,29,Z,119,222,2,int(X+Z),true);
            Box(CutStone,X-79,X+79,29,56,Z+223,Z+238);
            Box(PaleStone,X-85,X+85,43,62,Z+238,Z+244);
            if(Blind){
                Box(GreenCedar,X-57,X+57,49,53,Z+2,Z+220);
                Box(Pine,X-2,X+2,53,56,Z+2,Z+220);
                for(int J=0;J<19;++J){
                    const double H=Z+10+J*11;
                    Face(Pine,V(X-51,54,H),V(X+51,54,H),V(X+51,55,H+2),V(X-51,55,H+2),V::RightVector);
                }
            }
        };
        for(int J=0;J<3;++J){
            const double Z=6655.+J*365.;
            for(double X:{89.,260.,1132.,1468.,1700.,1932.,2164.,2396.})
                Sash(X,Z,J==2 || (X==1132 && J==1) || (X==1932 && !J));
            Box(WarmAshlar,0,2574,28,46,Z-24,Z-17);
            Box(DeepGlass,518,943,30,34,Z-69,Z+231);
            for(double X:{546.,668.,790.,912.})Box(Pine,X-6,X+6,34,43,Z-74,Z+228);
            Box(Oak,516,944,35,44,Z+158,Z+166);
            if(!J)continue;
            for(double X:{509.,943.}){
                Rod(WarmAshlar,V(X,148,Z-63),V(X,148,Z+170),14.,15);
                for(double C:{Z-66,Z-53,Z+149,Z+163})Rod(PaleStone,V(X,148,C),V(X,148,C+10),21.,16);
            }
            for(int K=0;K<14;++K){
                auto Curve=[&](int A){const double T0=(A-7)/7.;return V(726.+218.*T0,159,Z+171.+63.*(1.-T0*T0));};
                const V U=Curve(K),W=Curve(K+1);
                Face(WarmAshlar,U,W,V(W.X,159,Z+278),V(U.X,159,Z+278),V::RightVector);
                Face(PaleStone,U,W,W-V(0,119,0),U-V(0,119,0),-V::UpVector);
                Rod(CutStone,U,W,5.,7);
            }
        }
        auto Grille=[&](double L,double R,double D,double Z,int CountBars){
            Box(Concrete,L,R,22,D,Z-22,Z);
            Box(PaleStone,L-5,R+5,20,D+7,Z-10,Z+3);
            for(double H:{Z+12,Z+79,Z+85}){
                Rod(Forged,V(L,D,H),V(R,D,H),2.);
                for(double X:{L,R})Rod(Forged,V(X,38,H),V(X,D,H),2.);
            }
            for(int I=0;I<=CountBars;++I){
                const double X=L+(R-L)*I/CountBars;
                Rod(Forged,V(X,D,Z),V(X,D,Z+85),I%5?1.1:2.,5);
                if(I==CountBars)break;
                const double C=X+.5*(R-L)/CountBars;
                for(double Side:{-1.,1.}){
                    const V Mid(C+Side*7,D,Z+44);
                    Rod(Bronze,V(C,D,Z+23),Mid,1.,5);
                    Rod(Bronze,Mid,V(C,D,Z+65),1.,5);
                }
            }
            for(double X:{L+30,(L+R)*.5,R-30}){
                Rod(CutStone,V(X,39,Z-109),V(X,D-24,Z-23),10.,8);
                Box(WarmAshlar,X-14,X+14,29,D-11,Z-35,Z-20);
            }
        };
        Grille(476,975,164,6950,26);Grille(477,976,164,7315,26);
        Grille(1619,2245,146,6980,33);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(632,118,6953),69,151.,48.);
        Box(CutStone,-15,2591,20,70,7717,7777);
        Box(WarmAshlar,-22,2599,12,104,7764,7782);
        for(int J=0;J<29;++J)Box(PaleStone,J*91-9,J*91+11,34,88,7725,7765);
        Box(KilnRed,492,960,-7,48,7772,7924);
        for(double X:{637.,814.})QuartierWindow(X,48,7794,126,119,2,int(X));
        const V Profile[]={{478,66,7781},{508,66,7928},{592,66,7955},{635,66,8012},
                           {730,66,8032},{815,66,8013},{878,66,7953},{947,66,7934},{974,66,7781}};
        for(int J=0;J<8;++J){
            const V P=Profile[J],Q=Profile[J+1];
            if(J>=1 && J<=6)Face(KilnRed,P,Q,V(Q.X,66,7923),V(P.X,66,7923),V::RightVector);
            Rod(WarmAshlar,P,Q,10.,9);
            Face(Ridge,P,Q,Q-V(0,256,0),P-V(0,256,0),V::UpVector);
        }
        for(double X:{1266.,2527.}){
            Rod(Zinc,V(X,63,6160),V(X,63,7711),5.);
            for(int J=0;J<7;++J)Box(Lead,X-8,X+8,35,70,6250+208*J,6256+208*J);
            Patina(TEXT("RustStreak_02"),V(X-14,53,6380),30,119,2,.35);
        }
        Patina(TEXT("SillDrip_02"),V(1468,28,6612),115,52,2,.43);
        Patina(TEXT("WaterStain_02"),V(432,53,6288),72,114,1,.28);
        // Opposite forecourt. Four individual ribbed doors and the glazed
        // counter share one slim roof. Keep a clear lane past the two tables.
        Frame(V(-122040,-48212,0),V(-121339,-47409,0));
        Box(GraniteBase,0,1066,0,4,6100,6448);
        for(int J=0;J<13;++J)for(int I=0;I<48;++I){
            if(J<10 && I>1 && I<20)continue;
            const double X=1.+I*22.16,Z=6161.+J*22.;
            Face((I+7*J)%17?Canvas:Chalk,V(X,6,Z),V(X+21,6,Z),V(X+21,6,Z+21),V(X,6,Z+21),V::RightVector);
        }
        Box(Concrete,-54,1121,-388,96,6437,6453);
        Box(Zinc,-55,1122,-390,98,6450,6458);
        Box(DeepGlass,44,444,7,10,6170,6414);
        for(int J=0;J<5;++J)Box(Alloy,44+J*98,51+J*98,10,18,6170,6418);
        Box(Honey,45,444,12,20,6382,6387);
        Box(WalnutSeat,154,436,7,46,6268,6275);
        if(SLFab::Exists(FUniKit::Novel))QuartierProp(FUniKit::Novel,V(190,32,6275),2.82,-12.,20.);
        if(SLFab::Exists(FUniKit::Folio))QuartierProp(FUniKit::Folio,V(293,32,6275),3.36,7.,20.);
        Letter(TEXT("KIOSK"),V(243,99,6447),19,FColor(56,63,58));
        for(int J=0;J<6;++J){
            const double X=169.+J*44.;
            Box(J%3?RailBlue:Oxblood,X,X+37,10,18,6205,6258);
            Rod(J%2?Honey:Vermilion,V(X+18,18,6234),V(X+18,21,6234),11.,14);
            Rod(Chalk,V(X+18,21,6212),V(X+18,21,6225),2.,6);
        }
        for(int J=0;J<4;++J){
            const double X=489+J*141.;
            Box(Graphite,X,X+98,7,12,6178,6405);
            for(int K=1;K<14;++K)Box(PowderSteel,X+7*K,X+7*K+1.6,11,14,6186,6401);
            Rod(Alloy,V(X+84,19,6283),V(X+84,19,6310),1.6);
            Box(Forged,X+107,X+125,8,18,6359,6380);
            Box(LitShade,X+109,X+123,13,19,6357,6360);
        }
        auto TileMark=[&](const TCHAR* Name,V P,double W,double H,float Amount){
            SLRegion::ApplyPatina(Host,Name,At(P),FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),
                                  W,H,4.,2,Amount);
        };
        TileMark(TEXT("CoffeeStain_02"),V(177,382,6172),24,27,.51f);
        TileMark(TEXT("LeafScatter_02"),V(1302,287,6187),167,156,.52f);
        TileMark(TEXT("PaverCracked_03"),V(706,387,6181),68,79,.57f);
        for(int I=0;I<2;++I){
            const double X=I?420.:122.,Z=I?6174.:6171.;
            Rod(Forged,V(X,362,Z-6),V(X,362,Z+71),3.4);
            Rod(Forged,V(X,362,Z-4),V(X,362,Z+2),22.,18);
            Rod(Oxblood,V(X,362,Z+70),V(X,362,Z+73),36.,32);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X-11,369,Z+73),10.,25.+I*42.);
            for(double S:{-1.,1.}){
                const int FrameId=(S>0.)==bool(I)?TrafficYellow:RedMetal;
                const double C=X+70*S;
                for(double Y:{343.,381.}){
                    Rod(FrameId,V(C-21,Y,Z-5),V(C+21,Y,Z+45),1.7,6);
                    Rod(FrameId,V(C+21,Y,Z-5),V(C-21,Y,Z+45),1.7,6);
                    Rod(FrameId,V(C+17*S,Y,Z+43),V(C+23*S,Y,Z+83),1.7,6);
                }
                for(int J=0;J<4;++J)Box(FrameId,C-18+9*J,C-11+9*J,341,383,Z+44,Z+46);
                for(double H:{60.,73.})Box(FrameId,C+19*S-2,C+19*S+2,341,383,Z+H,Z+H+8);
            }
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chalkboard.SM_Chalkboard"),V(1125,265,6176),104.,-12.,81.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chalkboard.SM_Chalkboard"),V(1210,364,6174),111.,26.,75.);
    }
#endif
