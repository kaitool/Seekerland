// Klösterlistutz 16. Terrace on the high ENE side, not at the river-level rear.
// Elevation and kitchen outline from the Bern mesh; Bern Welcome and May 2018
// street photos for the Stöckli, arch heads, café lettering and barrel tables.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==-150. && ((Site-FVector(57532.5,-27891,0)).SizeSquared2D()<2. ||
                (Site-FVector(57218,-28840,0)).SizeSquared2D()<2. ||
                (Site-FVector(57299,-28562,0)).SizeSquared2D()<2.))continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==50400 && Y==-37800){
                int32 Cut=INDEX_NONE;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    int Mask=0;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Indices[I+J]]+FVector(X,Y,0.);
                        if(Q==FVector(57657,-27470,1649))Mask|=1;
                        if(Q==FVector(57629,-27565,-150))Mask|=2;
                        if(Q==FVector(57405,-28321,754))Mask|=4;
                    }
                    if(Mask==7){
                        if(Cut!=INDEX_NONE){Cut=INDEX_NONE;break;}
                        Cut=I;
                    }
                }
                if(Cut!=INDEX_NONE)Indices.RemoveAt(Cut,3,EAllowShrinking::No);
            }
#else
    void Kloesterli()
    {
        Frame(V(57657,-27470,0),V(57158,-29006,0));
        const V Up=V::UpVector,N=V::RightVector;
        // The missing triangular patch runs from X=0 to 887.2, Y=0..23.3.
        // Both shoulders, lintel, sill and the room shell are solid on the server.
        constexpr double F=837.;
        Box(Stone,0,360,-18,30,-151,1649);
        Box(Stone,528,888,-18,30,-151,1649);
        Box(Stone,360,528,-18,30,-151,F);
        Box(Stone,360,528,-18,30,1087,1649);
        Arch(444,30,1043,84,23,48,1087);
        Box(Stone,0,23,-599,-18,720,1260);
        Box(Stone,772,796,-599,-18,720,1260);
        Box(Stone,0,796,-610,-582,720,1260);
        Box(Stone,23,772,-582,-18,1258,1271);
        Box(Slate,0,796,-599,-18,710,F);
        // Hand-laid forecourt follows the 2.5% fall at the kitchen. Feather
        // into the public path outside the planters, no table at the door.
        auto Level=[](double X){return 837.-.025*FMath::Max(0.,X-620.);};
        for(double L:{0.,620.}){
            const double R=L==0.?620.:1550.;
            V A(L,30,Level(L)),B(R,30,Level(R)),C(R,460,B.Z),D(L,460,A.Z);
            Face(Slate,A,B,C,D,Up);
            Face(Slate,D,C,C+V(0,105,-21),D+V(0,105,-21),Up);
            const V E=L==0.?A:B,H=L==0.?D:C;
            Face(Stone,D+V(0,105,-21),C+V(0,105,-21),C+V(0,105,-87),D+V(0,105,-87),N);
            Face(Stone,E,H,H-Up*154.,E-Up*154.,L==0.?-V::ForwardVector:V::ForwardVector);
        }
        Box(Stone,888,1562,-12,30,700,845);
        Box(Stone,102,618,-446,-386,F,F+106);
        Box(Stone,354,364,-173,13,F,1043);
        for(double X:{93.,268.,584.,861.,1200.,1510.})
            Block(X,425,Level(X)+64,22,25,65);
        Block(177,408,F+30,85,5,30);
        Block(1047,408,Level(1047)+29,463,5,41);
        Block(119,-193,F+41,77,102,42);
        Block(174,320,F+51,96,60,51);
        for(double X:{702.,1025.,1364.})Block(X,322,Level(X)+40,107,61,41);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }
        auto Panel=[&](int M,double L,double R,double Y,double B,double T){
            Face(M,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),N);
        };
        // Frost-worn sandstone bands, whitewashed plaster and recessed lights.
        Panel(AgedLime,0,888,31,1087,1649);
        Panel(AgedLime,0,360,31,F,1087);
        Panel(AgedLime,528,888,31,F-9,1087);
        Face(AgedLime,V(888,31,809),V(1562,31,809),V(1562,31,1140),V(888,31,1461),N);
        for(double X:{0.,862.}){
            Box(CutStone,X,X+26,27,44,811,1649);
            Rod(Zinc,V(X+12,50,821),V(X+12,50,1650),4.);
            Patina(TEXT("WaterStain_02"),V(X<10?57:828,32,992),61,268,2,.24);
        }
        Box(CutStone,0,888,28,44,1087,1101);
        Box(CutStone,0,888,28,46,1382,1404);
        Rod(Zinc,V(888,40,1465),V(1562,40,1144),5.);
        auto LightBay=[&](double X,double Z,double W,double H,bool Shutters){
            Box(CutStone,X-W-8,X+W+8,31,44,Z-9,Z+H+7);
            Panel(DeepGlass,X-W,X+W,44.5,Z,Z+H);
            Panel(ShopPane,X-W+4,X-2,45,Z+3,Z+H-6);
            for(double P:{-W,0.,W})Box(Linen,X+P-2,X+P+2,45,48,Z,Z+H);
            for(int J=1;J<3;++J)Box(Linen,X-W,X+W,45,48,Z+H*J/3.,Z+H*J/3.+3);
            Box(PolishedSill,X-W-13,X+W+13,36,54,Z-9,Z-4);
            if(Shutters)for(double S:{-1.,1.}){
                double T=X+S*(W*1.5+8);
                Box(Myrtle,T-W*.48,T+W*.48,42,50,Z,Z+H);
                for(int J=1;J<12;++J)Panel(Pine,T-W*.4,T+W*.4,51,Z+H*J/13.,Z+H*J/13.+2);
            }
        };
        for(double X:{167.,721.}){
            LightBay(X,909,52,113,true);
            LightBay(X,1186,54,161,true);
        }
        for(double X:{178.,444.,710.})LightBay(X,1457,45,139,false);
        LightBay(444,1131,77,217,false);
        LightBay(1021,1155,42,118,false);
        Box(CutStone,343,360,27,45,F,1043);
        Box(CutStone,528,545,27,45,F,1043);
        Box(WalnutSeat,353,365,-174,28,F,1044);
        Rod(Brass,V(367,-147,926),V(367,-147,951),2.);
        Letter(TEXT("KLÖSTERLI"),V(173,40,1141),28,FColor(135,55,29));
        Letter(TEXT("WEINCAFE"),V(718,40,1141),28,FColor(135,55,29));
        // Service bay and the little oval window in the triangular former stable.
        LightBay(1021,835,83,205,false);
        for(int J=0;J<24;++J){
            auto Rim=[&](int K){return V(1379+55*FMath::Cos(K*PI/12.),41,976+66*FMath::Sin(K*PI/12.));};
            V A=Rim(J),B=Rim(J+1),P(1379,41,976);
            Face(LitRoom,A,B,P+(B-P)*.01,P+(A-P)*.01,N);
            Rod(CutStone,A,B,7.,5);
        }
        Patina(TEXT("WaterStain_03"),V(1211,32,963),129,288,2,.25);
        // The tall dark wine library and the cascades of pendant bulbs are
        // visible through the opening. One batch per finish, no per-bottle tick.
        Panel(WarmAshlar,23,772,-580,F,1258);
        for(double X:{24.,771.}){
            const V In=X<50.?V::ForwardVector:-V::ForwardVector;
            for(int J=0;J<8;++J){
                const double Z=837+52*J;
                for(int I=0;I<6;++I){
                    const double A=FMath::Max(-579.,-577.+I*116.-53.*(J%2));
                    const double B=FMath::Min(-19.,-462.+I*116.-53.*(J%2));
                    if(B>A)Face((I+3*J)%5?WarmAshlar:CutStone,
                        V(X,A,Z),V(X,B,Z),V(X,B,Z+51),V(X,A,Z+51),In);
                }
            }
        }
        for(int J=0;J<5;++J)Box(WornWood,24,771,-553+J*116,-540+J*116,1244,1258);
        Box(WalnutSeat,94,626,-449,-382,941,947);
        Panel(Oak,102,618,-385,F,941);
        for(int I=0;I<17;++I)Panel(WalnutSeat,108+I*30,134+I*30,-384,F+8,938);
        Panel(WalnutSeat,105,611,-579,874,1243);
        for(int I=0;I<=8;++I)Box(Forged,103+63*I,107+63*I,-578,-548,874,1243);
        for(int J=0;J<8;++J){
            const double Z=875+52*J;
            Box(WalnutSeat,103,611,-578,-546,Z,Z+4);
            if(J==7)break;
            Panel(Amber,111,605,-574,Z+44,Z+47);
            for(int I=0;I<24;++I){
                if((5*I+J*3)%7<2 || (J==0 && (I==3||I==4||I==9||I==16||I==20||I==21)))continue;
                const double X=126+I*20+(I/3)*2-5;
                const V A(X,-559,Z+4);
                const int M=(I+3*J)%4?Myrtle:Oxblood;
                Rod(M,A,A+Up*24.,5.6,6);
                Rod(M,A+Up*23.,A+Up*(34+I%4),2.,5);
                Panel(I%5?Linen:Honey,X-4,X+4,-553,Z+10,Z+20);
            }
        }
        for(int J=0;J<10;++J){
            V H(132+51*J,-344+J%3*25,1120+22*(J*3%5));
            Rod(Forged,H,H+Up*(1259-H.Z),.65,4);
            Rod(LitShade,H-Up*8.,H+Up*8.,8.,12);
        }
        Glow(V(357,-333,1104),1450.f,478.f,2970.f);
        Glow(V(445,-94,1021),430.f,302.f,3160.f);
        Box(Graphite,23,74,-307,-82,F,F+46);
        Box(Graphite,23,35,-307,-82,F+43,F+98);
        auto Wine=[&](V Q){
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),Q,33.,31.,14.);
            for(double S:{-1.,1.}){
                const V B=Q+V(17*S,3,0);
                Rod(Alloy,B,B+Up*10.,.65,5);
                Rod(ClearPane,B+Up*9.,B+Up*19.,4.2,8);
                Rod(Oxblood,B+Up*9.,B+Up*13.,3.8,14);
            }
        };
        Wine(V(182,-412,947));
        for(double X:{172.,296.,456.,536.})
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_3.SM_Winebottle_3"),V(X,-561,880),33.,X,14.);
        // Exterior: a coopered high table, timber cubes and three low tables.
        V Cask(174,320,F);
        for(double K:{0.,49.}){
            Rod(Oak,Cask+Up*K,Cask+Up*(K+50),31.,14);
            Rod(Forged,Cask+Up*(K+9),Cask+Up*(K+13),32.,12);
        }
        Rod(WalnutSeat,Cask+Up*98.,Cask+Up*103.,49.,20);
        for(double X:{81.,229.})Box(WornWood,X,X+38,300,338,F,F+63);
        Wine(Cask+Up*103.);
        for(double X:{130.,702.,1025.,1364.}){
            const double Y=X==130.?-196.:322.,Z=Level(X);
            Box(WalnutSeat,X-45,X+45,Y-53,Y+53,Z+72,Z+77);
            Rod(Forged,V(X,Y,Z-.5),V(X,Y,Z+73),6.);
            for(double S:{-1.,1.}){
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X+27*S,Y,Z+77),4.,0.,24.);
                if(Y>0)QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"),V(X+78*S,Y,Level(X+78*S)),90.,S>0.?180.:0.,58.);
            }
            Wine(V(X,Y+31,Z+77));
        }
        // Tall folded parasols behind dark herb tubs. Keep the entrance lane
        // and the crosswalk between the tables and the façade unobstructed.
        for(double X:{93.,268.,584.,861.,1200.,1510.}){
            const double Z=Level(X);
            Box(Graphite,X-25,X+25,410,454,Z-2,Z+54);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),V(X,431,Z+51),47.,X,56.);
            Rod(Zinc,V(X,408,Z-1),V(X,408,Z+299),2.6);
            for(int J=0;J<10;++J){
                auto Fold=[&](int K,bool Top){
                    const double A=K*PI*.2,R=Top?3.:(K%2?26.:17.);
                    return V(X+R*FMath::Cos(A),408+R*FMath::Sin(A),Z+(Top?293.:97.+6.*(K%2)));
                };
                Face(J%2?Canvas:WornWood,Fold(J,false),Fold(J+1,false),Fold(J+1,true),Fold(J,true),Fold(J,false)-V(X,408,Z+100));
            }
            Rod(Bronze,V(X,408,Z+153),V(X,408,Z+160),21.,12);
        }
        for(double X:{93.,584.,861.,1200.}){
            const double R=X==93.?268.:X==584.?861.:X==861.?1200.:1510.;
            for(int J=0;J<8;++J){
                auto Cord=[&](double T){
                    const double L=X+(R-X)*T;
                    return V(L,408,Level(L)+84-65*T*(1.-T));
                };
                Rod(Linen,Cord(J*.125),Cord((J+1)*.125),1.7,5);
            }
        }
        // Weathered granite border and paver fan at the threshold.
        for(int J=0;J<29;++J){
            const double X=14+52*J;
            Face(GraniteBase,V(X,446,Level(X)+1),V(X+50,446,Level(X+50)+1),
                 V(X+50,460,Level(X+50)+1),V(X,460,Level(X)+1),Up);
        }
        for(int I=0;I<5;++I){
            const int K=12+3*I;
            for(int J=0;J<K;++J){
                auto Tile=[&](double A,double B){return V(444+B*FMath::Cos(A),32+B*FMath::Sin(A),F+.7);};
                const double L=PI*J/K+.006,R=PI*(J+1)/K-.006,H=35+10*I;
                Face((I+J)%3?HonedLimestone:PolishedSill,Tile(L,H),Tile(R,H),Tile(R,H+9),Tile(L,H+9),Up);
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
