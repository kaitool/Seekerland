// Badgasse 2 / Schifflaube 50-52. Frames meet at the surveyed 62 cm oriel.
// Applied stonework and roof details follow Bern's 2019 restoration photos.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>9190. && Site.X<11740. && Site.Y>2550. && Site.Y<3990.){
                const FVector Bonds[]={{9255,2782.5,-187},{9352.5,3095,-187},{9419,3317,-187},{9483.5,3517,-184},
                    {9652.5,3874.5,208},{9652.5,3874.5,1387},{10084.5,3869.5,-184},{10434.5,3886,-190},
                    {10431.5,3886.5,1071},{11312.5,3776.5,-203},{11302,3712.5,-203}};
                bool Dressed=false;
                for(const FVector& P0:Bonds)if(Foot==P0.Z && (Site-P0).SizeSquared2D()<1.){Dressed=true;break;}
                if(Dressed)continue;
            }
#else
    void Kaffeehalle(){
        const V NW(9191,2581,0),SW(9515,3606,0),Chamfer(9513,3788,0),D0(9792,3961,0);
        const V ReturnPt(9824,3909,0),EndPt(10205,3858,0),G0(10211,3915,0),H0(10652,3858,0);
        const V I0(10886,3827,0),J0(11739,3726,0);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(NW,SW);
        Block(687,30,119,74,22,17);
        Frame(Chamfer,D0);
        Block(164,49,106,80,25,25);
        Block(164,89,97,88,15,17);
        Frame(ReturnPt,EndPt);
        Block(187,53,142,88,16,55);
        if(!Draw)return;
        const V Forward=V::RightVector,Up=V::UpVector;
        // Rebated frame, leaded upper lights and the alternating red voussoirs.
        auto Bay=[&](double X,double R,double Bottom,double Top,bool HasArch,bool Open,double D){
            const double Rise=HasArch?R*.68:11.,L=X-R,H=X+R;
            Box(PolishedSill,L-9,H+9,D+4,D+30,Bottom-10,Bottom);
            Box(DeepGlass,L,H,D+4,D+9,Bottom,Top);
            Box(ShopPane,L,H,D+9,D+9.65,Bottom,Top);
            auto Arc=[&](double T,double W,double Y){
                const double A=(T-.5)*PI;
                return V(X+(R+W)*FMath::Sin(A),D+Y,Top+(Rise+W)*FMath::Cos(A));
            };
            for(int K=0;K<15;++K){
                const double A=K/15.,B=(K+1.)/15.;
                const double W=HasArch?18.:23.;
                V P=Arc(A,0,10),Q=Arc(B,0,10);
                Face(Glass,P,Q,V(Q.X,D+10,Top-1),V(P.X,D+10,Top-1),Forward);
                Face(CutStone,P,Q,Arc(B,0,21),Arc(A,0,21),-Up);
                Face(Stone,Arc(A,0,21),Arc(B,0,21),Arc(B,W,21),Arc(A,W,21),Forward);
                if(K==7 || (!HasArch && (K==6 || K==8)))continue;
                Face(K%4==1?Terracotta:KilnRed,Arc(A+.004,0,21.6),Arc(B,0,21.6),Arc(B,W,21.6),Arc(A+.004,W,21.6),Forward);
            }
            for(double S:{-1.,1.}){
                const double U=X+S*R;
                Box(CutStone,U-5,U+5,D+6,D+18,Bottom,Top);
                Box(WalnutSeat,U-3,U+3,D+13,D+20,Bottom,Top);
                if(!Open)continue;
                const double C=U+S*(R*.5+6.);
                Box(Myrtle,C-R*.48,C+R*.48,D+8,D+15,Bottom+3,Top-3);
                Box(Louvres,C-R*.42,C+R*.42,D+15,D+16,Bottom+12,Top-12);
                for(double Z:{Bottom+24,Top-24}){
                    Box(Forged,C-R*.41,C+R*.41,D+16,D+17,Z,Z+1.5);
                    Rod(Lead,V(U+S*6,D+17,Z-3),V(U+S*6,D+17,Z+5),1.4,5);
                }
            }
            const int N=HasArch?4:2;
            for(int J=1;J<N;++J){
                const double U=L+R*2.*J/N,Ht=Top+Rise*FMath::Sqrt(1.-FMath::Square((U-X)/R));
                Box(HasArch?Stone:WalnutSeat,U-2,U+2,D+10,D+16,Bottom,Ht);
            }
            Box(WalnutSeat,L,H,D+10,D+17,Top-26,Top-20);
            Box(WalnutSeat,L,H,D+10,D+17,Bottom,Bottom+4);
            if(Open && Bottom<890.){
                Rod(Forged,V(L,D+29,Bottom+23),V(H,D+29,Bottom+23),1.3,6);
                for(int J=0;J<=6;++J){
                    const double U=L+J*R/3.;
                    Rod(Forged,V(U,D+28,Bottom),V(U,D+29,Bottom+23),.73,5);
                }
            }
        };
        auto Entry=[&](double X,double G,bool Gable,double Depth){
            Origin+=Depth*Out;
            const double H=G+229.;
            Box(CutStone,X-68,X+68,4,21,G,H+13);
            Box(WalnutSeat,X-53,X+53,21,24,G,H);
            Box(Oak,X-46,X+46,24,26,G+13,H-10);
            Box(Glass,X-32,X+32,26,28,G+86,G+179);
            for(double A:{-1.,1.})for(double B:{-1.,1.}){
                const V C(X+32*A,29,G+132.5+46.5*B);
                Face(Oak,C,C-V(17*A,0,0),C-V(0,0,22*B),C-V(0,0,21*B),Forward);
            }
            for(double A:{-1.,1.}){
                Box(WalnutSeat,X+20*A-17,X+20*A+17,26,27,G+23,G+65);
                Rod(Bronze,V(X+56*A,37,H+14),V(X+56*A,113,H+53),3,7);
            }
            Rod(Brass,V(X+39,29,G+94),V(X+39,29,G+125),1.8,7);
            if(Gable){
                Box(DeepGlass,X-49,X+49,7,18,H+15,H+52);
                for(double S:{-1.,1.}){
                    const V A(X,19,H+95),B(X+118*S,19,H+46),Y(0,115,0);
                    Face(Ridge,A,B,B+Y,A+Y,Up);
                    Rod(Zinc,B,B+Y,3.,7);
                    Rod(CutStone,A+Y,B+Y,5.,7);
                    if(S>0.)Rod(WalnutSeat,A+Y,V(X,134,H+44),3,6);
                }
            }else{
                Face(Ridge,V(X-106,15,H+84),V(X+106,15,H+84),V(X+106,124,H+45),V(X-106,124,H+45),Up);
                Rod(Zinc,V(X-108,124,H+45),V(X+108,124,H+45),3,7);
            }
            Origin-=Depth*Out;
        };

        // Steep half-timbered gables over the corner door and both side wings.
        // All the bars meet their upper rail. The finials sit on the existing ridge.
        auto GableHead=[&](double X,double R,double Spring,double Tip,double D){
            const double S=Spring,T=Tip,X0=X-R,X1=X+R;
            Box(AgedLime,X0,X1,D-20,D,S,T-105);
            Bay(X,55,S+72,T-144,false,false,D);
            Face(Stone,V(X0,D,T-105),V(X1,D,T-105),V(X+6,D,T),V(X-6,D,T),Forward);
            for(double U:{X0,X1}){
                const double Dir=U<X?1.:-1.;
                Rod(Oak,V(U,D+20,S),V(U,D+20,T-102),7,6);
                Rod(Zinc,V(U,D-18,T-100),V(U,D+107,T-100),6,7);
                Rod(Stone,V(U,D+24,S-10),V(U,D+94,T-100),7,7);
                Rod(Oak,V(U,D+19,S+30),V(U+61*Dir,D+19,S+103),4,5);
                Rod(Oak,V(U,D+19,T-102),V(U+58*Dir,D+19,T-154),4,5);
                Face(Ridge,V(X,D-91,T),V(X,D+100,T),V(U-37*Dir,D+100,T-117),V(U-37*Dir,D-91,T-117),Up);
                Rod(Zinc,V(X,D+103,T+2),V(U-37*Dir,D+103,T-114),5,7);
                for(double Z:{S+8,T-100})Rod(Cap,V(X,D+20,Z),V(U,D+20,Z),5,6);
            }
            Rod(Bronze,V(X,D+51,T-6),V(X,D+51,T+104),1.7,7);
            for(double Z:{T+19.,T+57.}){
                Rod(Lead,V(X,D+51,Z),V(X,D+51,Z+11),7.,14);
                Rod(Zinc,V(X,D+51,Z-2),V(X,D+51,Z+13),5.2,14);
                Rod(Zinc,V(X,D+51,Z-4),V(X,D+51,Z+15),3.1,14);
            }
        };
        auto Pipe=[&](double X,double D,double Z){
            Rod(Zinc,V(X,D,47),V(X,D,Z),4.6,9);
            Rod(Zinc,V(X,D,Z),V(X,D+61,Z+37),4.6,9);
            Rod(Graphite,V(X,D,55),V(X,D,189),6,9);
            for(double H:{222.,472.,773.})Rod(Lead,V(X,D,H),V(X,D,H+4),5.6,9);
        };
        Frame(NW,SW);
        Box(AgedLime,0,1208,-3,14,64,1041);
        Box(PaleStone,0,1208,14,16,64,467);
        Box(GraniteBase,0,1208,16,20,64,123);
        Box(CutStone,0,1208,16,31,461,474);
        Box(Cap,0,1208,14,40,1022,1039);
        Box(Slate,612,761,15,52,102,136);
        Bay(1007,99,184,333,true,false,14);
        Bay(526,30,238,335,false,false,14);
        Entry(687,136,false,12.);
        // North end. Vaulted double delivery gate, panelled oak leaves.
        Bay(205,152,142,311,true,false,14);
        for(double U:{130.,280.}){
            Box(WalnutSeat,U-72,U+72,31,34,141,299);
            Box(Oak,U-62,U+62,34,37,151,290);
            for(int K=1;K<7;++K)Box(WornWood,U-63+18*K,U-62+18*K,37,38,153,288);
        }
        for(double U:{99.,237.,377.,689.,1009.})Bay(U,48,497,649,false,U>450,14);
        Bay(689,49,779,938,false,true,14);
        for(double U:{101.,241.,381.})Bay(U,48,779,936,false,false,14);
        Bay(1006,51,785,940,false,false,14);
        GableHead(691,132,1041,1531,18.);
        // Raised rooflight between the two gables.
        Box(RedCedar,914,1097,9,57,1040,1233);
        Bay(1006,49,1055,1187,false,false,57);
        for(double S:{-1.,1.}){
            const V P(1006+115*S,100,1202),Q(1006,100,1340),Y(0,-209,0);
            Face(Ridge,P,Q,Q+Y,P+Y,Up);
            Rod(Zinc,P,Q,3.5,7);
        }
        Rod(Zinc,V(1006,98,1334),V(1006,98,1416),1.4,7);
        Pipe(1193,28,977);
        Patina(TEXT("WaterStain_03"),V(782,16,238),98.,246.,2,.36);
        Patina(TEXT("WaterStain_01"),V(1168,14,753),74.,427.,1,.51);
        Wear(V(602,16,161),true,42.);
        // Weathered corner glazing, paired green shutters and the restored
        // peaked canopy. A black enamel street plate sits near the downpipe.
        Box(Graphite,1089,1174,16,21,380,401);
        Letter(TEXT("Badgasse"),V(1131,22,391),13.,FColor::White);
        Frame(Chamfer,D0);
        Box(AgedLime,0,328,-2,5,42,1368);
        Box(PaleStone,0,328,5,8,42,467);
        Box(GraniteBase,0,328,8,12,42,117);
        Box(CutStone,0,328,6,26,461,474);
        Box(Cap,-6,334,6,29,1015,1033);
        Box(GraniteBase,76,252,15,104,72,114);
        Box(CutStone,84,244,15,74,100,131);
        Box(PolishedSill,81,247,18,77,126,131.8);
        Entry(164,132,true,5.);
        for(double Z:{500.,781.})Bay(164,59,Z,Z+152,false,true,5);
        GableHead(164,154,1033,1534,19.);
        Wear(V(151,51,132),false,29.);
        Patina(TEXT("WaterStain_01"),V(292,8,214),53.,196.,1,.34);

        // South face is stepped twice. Leave the 2.36 m gap to the next house open.
        Frame(ReturnPt,EndPt);
        Box(AgedLime,0,384,-31,8,28,1038);
        Box(PaleStone,0,384,8,10,27,467);
        Box(CutStone,0,384,10,21,461,474);
        Bay(184,96,180,336,true,false,8);
        for(double Z:{506.,788.})Bay(184,62,Z,Z+151,false,true,8);
        Box(RedCedar,63,285,7,61,1036,1243);
        for(double X:{125.,223.})Bay(X,41,1055,1197,false,false,61);
        Face(Ridge,V(53,90,1252),V(297,90,1252),V(297,-165,1342),V(53,-165,1342),Up);
        Rod(Zinc,V(53,90,1252),V(297,90,1252),4.,7);
        Patina(TEXT("WaterStain_01"),V(317,10,322),77.,209.,1,.37);
        Cycle(133,53,RailBlue,94.2,-1.79);
        Frame(G0,H0);
        Box(AgedLime,0,444,-6,6,38,1071);
        Box(PaleStone,0,444,6,9,38,472);
        Bay(217,133,179,320,true,false,7);
        for(double U:{152.,283.}){
            Bay(U,50,513,675,false,false,7);
            Bay(U,50,795,947,false,false,7);
        }
        Box(CutStone,0,444,6,21,463,478);
        Pipe(29,20,984);
        Box(Lime,28,81,9,13,361,390);
        Letter(TEXT("52"),V(54,15,375),19.,FColor(31,38,40));
        GableHead(218,162,1071,1517,27.);
        // End of the row with lower eaves, simple iron bars and timber shutters.
        Frame(I0,J0);
        Box(AgedLime,0,858,-5,6,29,858);
        Box(CutStone,0,858,6,13,33,105);
        Box(Cap,0,858,6,24,391,405);
        Box(Cap,0,858,6,74,839,858);
        Entry(127,105,false,2.);
        for(double U:{325.,511.,697.}){
            Bay(U,66,148,288,true,false,5.);
            Rod(Forged,V(U-73,35,218),V(U+73,35,218),2.1,7);
            for(int K=-5;K<=5;++K)Rod(Forged,V(U+14*K,35,142),V(U+14*K,35,218),.8,5);
            Box(CutStone,U-79,U+79,17,39,136,143);
        }
        for(double U:{127.,325.,511.,697.}){
            Bay(U,44,451,594,false,true,6.);
            for(double J:{-1.,1.})Box(Chalk,U+J*21-1,U+J*21+1,22,23,451,568);
        }
        Pipe(829,17,768);
        Patina(TEXT("WaterStain_03"),V(67,6,643),131.,323.,2,.33);
        Patina(TEXT("WaterStain_01"),V(764,6,328),98.,436.,2,.47);
        Wear(V(353,17,123),true,38.);
        // A herb box protected behind the rail, using locally available foliage.
        Box(Terracotta,463,559,19,33,143,159);
        for(int K=0;K<3;++K)
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                         V(481+30*K,26,157),26.+4.*K,K*139.,33.);

        // A dished two-row stone gutter, reset at every change in direction.
        // Cross sections measured every 60 cm on both sides of the channel.
        auto Gutter=[&](V P0,V P1,double T0,double T1,double Drain,const double* Inner,const double* Outer){
            Frame(P0,P1);
            auto P=[&](double U,double D){
                const int N=FMath::FloorToInt(U/60.);
                const double F0=U/60.-N,K=(D-90.)/45.;
                const double Z=FMath::Lerp(FMath::Lerp(Inner[N],Inner[N+1],F0),FMath::Lerp(Outer[N],Outer[N+1],F0),K);
                return V(U,D,Z+2.66+1.04*FMath::Abs(K*2.-1.));
            };
            for(int K=0;K<2;++K){
                const double L=90.+K*22.5,R=L+21.7;
                for(double U=T0+K*12.;U+26.<T1;U+=26.){
                    const double W=U+25.1;
                    const int J=FMath::FloorToInt(U/26.);
                    Face(J%7==1?GraniteBase:J%7==3?Slate:CutStone,P(U,L),P(W,L),P(W,R),P(U,R),Up);
                }
            }
            auto Strip=[&](int Id,double L,double R,double D,double M,double H){
                const V Q=H*Up;
                Face(Id,P(L,D)+Q,P(R,D)+Q,P(R,M)+Q,P(L,M)+Q,Up);
            };
            Strip(Recess,Drain-26,Drain+26,93,132,1.4);
            for(int J=-5;J<=5;++J)Strip(Lead,Drain+4.6*J-1.1,Drain+4.6*J+1.1,93,132,1.99);
        };
        const double A0[]={132,130.4,131.2,132.4,132,130.5,128,126.3,122.6,118.8,116.7,114.3,111.5,108.4,105.3,103,101.4,99,97.5,96.8,97.1};
        const double A1[]={130.1,128.6,128.4,129.6,128.7,127.3,125.8,123.9,120.3,116.5,113.7,111.1,108.3,105.3,102.2,99.4,97.8,96.2,96.4,96.9,96.2};
        Gutter(NW,SW,4,1190,1111,A0,A1);
        const double C0[]={97.7,95.6,93.4,91.7,90.5,89.1,87.7,87};
        const double C1[]={95,93.4,91.8,90.8,89.6,88.4,87.1,86.5};
        Gutter(ReturnPt,EndPt,26,370,325,C0,C1);
        const double D1[]={87.5,89.1,90.5,92,90.2,88.4,86.6,84.6};
        const double D2[]={87,88.6,90.2,90.9,89.4,87.9,86.3,84.4};
        Gutter(G0,H0,9,420,59,D1,D2);
        const double E0[]={83.5,83.7,83.5,82.8,82.6,83.1,82.1,80.8,79.6,77.8,75.7,73.6,72.3,69.7,67};
        const double E1[]={80.8,81,80.8,80.5,81.1,81.6,80.4,79.1,77.9,76.1,73.9,73,71.9,69.2,66.6};
        Gutter(I0,J0,6,840,795,E0,E1);
    }
#endif
