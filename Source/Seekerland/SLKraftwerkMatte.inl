// Matte generator hall, Wasserwerkgasse 15. Survey envelope and section in cm.
// Public room plan, ewb 2024 p. 6, scaled to 22.08 x 13.15 m. The furniture,
// headgear, stair rise and gallery finish are interpretations of photographs.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==-535. && ((Site-FVector(36991,2311.5,0)).SizeSquared2D()<2. ||
                (Site-FVector(37013.5,2266,0)).SizeSquared2D()<2.))continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==25200 && Y==0){
                auto HallVertex=[&](int32 Index){
                    const FVector Q=P[Index]+FVector(X,Y,0.);
                    return (Q.X==36193. && Q.Y==1251.) || (Q.X==34569. && Q.Y==2450.) ||
                        (Q.X==34417. && Q.Y==2562.) || (Q.X==36577. && Q.Y==1776.) ||
                        (Q.X==36967. && Q.Y==2308.) || (Q.X==36943. && Q.Y==2326.) ||
                        (Q.X==35197. && Q.Y==3621.);
                };
                TArray<int32,TInlineAllocator<11>> RemovedHall;
                for(int32 J=0;J+2<Indices.Num();J+=3){
                    const int32* H=Indices.GetData()+J;
                    if(HallVertex(H[0]) && HallVertex(H[1]) && HallVertex(H[2]) &&
                       FMath::Max3(P[H[0]].Z,P[H[1]].Z,P[H[2]].Z)>740.)RemovedHall.Add(J);
                }
                if(RemovedHall.Num()==11)for(int J=10;J>=0;--J)
                    Indices.RemoveAt(RemovedHall[J],3,EAllowShrinking::No);
            }
#else
    void KraftwerkMatte()
    {
        const V A(36193,1251,0),B(34569,2450,0),Up=V::UpVector,N=V::RightVector,R=V::ForwardVector;
        Frame(A,B);
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        constexpr double F=149.,G=489.;
        // Känzeli, two unobstructed doorways and a closed service core at the far end.
        Box(Slate,-421,2208,-1315,0,-85,F);
        Box(Stone,0,76,-1315,-1210,-356,825);
        Box(Stone,0,76,-1030,-325,-356,825);
        Box(Stone,0,76,-145,0,-356,825);
        for(double Y:{-1120.,-235.}){
            Box(Stone,0,76,Y-90,Y+90,421,825);
            Box(Stone,0,76,Y-90,Y+90,-356,129);
        }
        Box(Stone,2130,2208,-1315,0,-356,825);
        Box(Stone,1670,2130,-976,-386,F,528);
        Box(Stone,2042,2130,-1242,-976,F,455);
        // Doors in the short gable. The existing hip edges and pitched roof remain.
        for(double S:{-1.,1.}){
            const V P(0,-651,1156),Q(0,-651,825),E(0,-651+S*666,825);
            Face(Stone,E,Q,P,P+S*.5*N,-R);
            Face(Stone,E,Q,P,P+S*.5*N,R);
            V T=2130.*R;
            Face(Stone,E+T,Q+T,P+T,P+T+S*.5*N,-R);
        }
        Box(Slate,-421,2208,0,416,-46,F);
        for(int J=0;J<5;++J)Box(Slate,304,514,416+38*J,454+38*J,24,136-15*J);
        Block(1364,404,199,844,8,50);
        for(double X:{299.,519.})Block(X,511,153,5,99,56,V::ZeroVector);
        const double Bays[]={280,509,975,1204,1673,1902};
        const V Back=At(V(2208,-1315,0)),Toe=At(V(0,-1315,0));
        for(int Side=0;Side<2;++Side){
            if(Side)Frame(Back,Toe);
            const double Eave=Side?827.:834.;
            Box(Stone,0,2208,-74,0,-417,246);
            double Prev=0.;
            for(int J=0;J<6;++J){
                const double X=Side?2208-Bays[5-J]:Bays[J];
                Box(Stone,Prev,X-70,-74,0,246,Eave);
                Arch(X,0,595,70,19,74,Eave);
                Block(X,-38,430,70,4,184);
                if(Show){
                    Box(CutStone,X-81,X+81,-82,12,233,246);
                    Face(ShopPane,V(X-70,-38,245),V(X+70,-38,245),V(X+70,-38,596),V(X-70,-38,596),N);
                    for(int I=-2;I<=2;++I){
                        const double T=X+35*I,W=I==0?4.:1.8;
                        Box(Forged,T-W,T+W,-42,-34,246,614-4.75*I*I);
                    }
                    for(int I=0;I<=7;++I){
                        const double Z=246+49.8*I;
                        Box(PowderSteel,X-70,X+70,-41,-35,Z,Z+(I==5?7.:3.));
                    }
                    for(int I=0;I<8;++I){
                        auto Arc=[&](int K){return V(X-70+17.5*K,-38,614.-19.*FMath::Square(.25*K-1.));};
                        V P=Arc(I),Q=Arc(I+1);
                        Face(ShopPane,P,Q,V(Q.X,-38,594),V(P.X,-38,594),N);
                        Rod(Forged,P,Q,2.6,4);
                    }
                    Face(WarmAshlar,V(Prev,1,246),V(X-70,1,246),V(X-70,1,Eave),V(Prev,1,Eave),N);
                    Box(WarmAshlar,X-70,X+70,0,2,635,Eave);
                    if(J%2==0)Patina(TEXT("WaterStain_03"),V(X-82,2,402),91,310,2,.19);
                }
                Prev=X+70;
            }
            Box(Stone,Prev,2208,-74,0,246,Eave);
            if(Show){
                Box(WarmAshlar,Prev,2208,0,2,246,Eave);
                Box(GraniteBase,0,2208,0,4,-345,210);
                Box(CutStone,0,2208,0,8,206,238);
                Box(Oak,-163,2339,0,154,743,752);
                Rod(Zinc,V(-163,160,748),V(2339,160,748),8.);
                for(int J=0;J<26;++J)Box(WornWood,91*J,91*J+11,-26,139,730,745);
                for(double X:{746.,1440.}){
                    Rod(Zinc,V(X,14,133),V(X,14,702),6.);
                    Rod(Zinc,V(X,14,702),V(X,156,745),6.);
                    Patina(TEXT("WaterStain_01"),V(X+15,2,471),104,472,2,.21);
                }
            }
        }
        Frame(A,B);
        // Keep the way between the 4 m turbine ring and the end wall clear.
        const V Hub(433,-723,F);
        Rod(Stone,Hub,Hub+Up*49.,201.,28);
        Rod(Stone,Hub+Up*49.,Hub+Up*201.,124.,24);
        for(double X:{406.,778.,1170.,1443.})for(double Y:{-372.,-996.}){
            Block(X,Y,382,6,6,234);
            if(Show)Rod(PowderSteel,V(X,Y,F),V(X,Y,843),6.,8);
        }
        Rod(Stone,V(505,-190,F),V(505,-190,G+102),7.,14);
        Box(Slate,505,1620,-190,-74,G-13,G);
        Box(Slate,615,1620,-372,-190,G-13,G);
        auto Helix=[](int J,double Radius){
            const double T=J/22.,H=2.5*PI*(T-1.);
            return V(505+Radius*FMath::Cos(H),-190+Radius*FMath::Sin(H),149+340*T);
        };
        for(int J=0;J<22;++J){
            const V P=Helix(J,7.),Q=Helix(J,108.),H=Helix(J+1,108.),I=Helix(J+1,7.);
            const V D=Up*(340./22.);
            Face(Slate,P+D,Q+D,H,I,Up);
            Face(Stone,P,Q,Q+D,P+D,V(Q.Y-P.Y,P.X-Q.X,0));
            if(Show){
                Rod(Forged,Q+Up*89.,H+Up*89.,2.4,5);
                Rod(Forged,Q,Q+Up*89.,1.6,5);
            }
        }
        Block(1117,-365,G+44,502,5,45);
        Block(1616,-221,G+44,5,144,45);
        Block(615,-281,G+44,5,85,45);
        for(double X:{394.,1089.,1787.})Block(X,90,200,154,54,52);
        for(double X:{930.,1240.,1550.,1860.})Block(X,1020,97,15,15,25);
        Block(1897,-219,F+39,159,99,40);
        if(!Show){Frame(V::ZeroVector,V::ForwardVector);return;}
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Table.SM_Table"),V(1934,-230,F+1),76.,0.,124.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_UtilityCart.SM_UtilityCart"),V(1778,-241,F+1),91.,90.,89.);
        for(double X:{1870.,1942.,2014.})
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"),V(X,-145,F+1),90.,-90.,61.);
        Box(Oak,1855,1956,-983,-974,F,381);
        Box(PowderSteel,1864,1947,-985,-983,F+14,371);
        Letter(TEXT("15"),V(126,10,456),32.,FColor(47,41,33));
        auto Rail=[&](V P,V Q,int Steps){
            for(double Z:{47.,96.})Rod(PowderSteel,P+Up*Z,Q+Up*Z,2.1,6);
            for(int I=0;I<=Steps;++I){
                V T=P+(Q-P)*(double(I)/Steps);
                Rod(Alloy,T-Up*3.,T+Up*96.,I%4?1.1:2.4,5);
            }
        };
        Rail(V(615,-365,G),V(1616,-365,G),24);
        Rail(V(1616,-365,G),V(1616,-77,G),8);
        Rail(V(615,-365,G),V(615,-190,G),5);
        for(double Y:{-77.,-1240.}){
            V P(75,Y,835),Q(2145,Y,835),H(0,-652,1140);
            Face(Oak,P,Q,H+R*2145.,H+R*75.,-Up);
        }
        for(double X:{90.,406.,778.,1170.,1443.,1756.,2118.}){
            V Crown(X,-652,1118),Centre(X,-652,793);
            Rod(PowderSteel,Crown,Centre,4.,5);
            Box(BridgeSteel,X-7,X+7,-1241,-75,779,795);
            for(double Y:{-79.,-1236.}){
                const V P(X,Y,818);
                Rod(Forged,P,Crown,7.,4);
                Rod(Forged,(P+Crown)*.5,Centre,4.,4);
                Rod(Forged,P,Centre,4.,4);
            }
            if(X==406. || X==1443.){
                Rod(Forged,Centre,Centre-Up*117.,1.7);
                Rod(LitShade,Centre-Up*117.,Centre-Up*132.,21.,16);
                Glow(Centre-Up*160.,2400.f,882.f,3700.f);
            }
        }
        // White octagonal tiles with dark cabochons. One visual batch per finish.
        Face(HonedLimestone,V(76,-1241,F+.4),V(2130,-1241,F+.4),
             V(2130,-74,F+.4),V(76,-74,F+.4),Up);
        for(int I=0;I<46;++I)for(int J=0;J<26;++J){
            if(I>35 && J<20)continue;
            const V P(91+44*I,-94-44*J,F+.95);
            Face(Graphite,P+N*6.,P+R*6.,P-N*6.,P-R*6.,Up);
        }
        for(double Y:{-1120.,-235.}){
            Box(WalnutSeat,-9,3,Y-90,Y-85,F,421);
            Box(WalnutSeat,-9,3,Y+85,Y+90,F,421);
            Box(WalnutSeat,-9,3,Y-92,Y+92,421,433);
            for(double S:{-1.,1.}){
                const double H=Y+88*S;
                Box(Pine,-89,1,H-3,H+3,F,417);
                for(double Z:{162.,244.,393.})Box(WornWood,-88,1,H-4,H+4,Z,Z+10);
                Rod(Brass,V(-73,H-6*S,244),V(-73,H-6*S,270),2.);
            }
        }
        V Fan(-6,-650,847);
        for(int J=0;J<20;++J){
            auto Rim=[&](double T){return Fan+V(0,198*FMath::Cos(T*PI/20.),151*FMath::Sin(T*PI/20.));};
            const V P=Rim(J),Q=Rim(J+1);
            Face(DeepGlass,P,Q,Fan+(Q-Fan)*.01,Fan+(P-Fan)*.01,-R);
            Rod(CutStone,P,Q,11.);
            if(J%2==0)Rod(Forged,Fan,P,3.5,4);
        }
        Rod(CutStone,Fan-N*200.,Fan+N*200.,9.);
        // Surviving machine interpreted as a static museum piece.
        auto Drum=[&](int M,double Z,double T,double Radius){
            Rod(M,Hub+Up*Z,Hub+Up*T,Radius,28);
        };
        Drum(GraniteBase,-1,51,202);Drum(BridgeSteel,50,67,175);
        Drum(Forged,67,190,128);Drum(PowderSteel,188,205,147);
        Drum(Zinc,205,225,93);Drum(Myrtle,225,292,74);Drum(Brass,292,298,51);
        for(int I=0;I<32;++I){
            V D(FMath::Cos(I*PI/16.),FMath::Sin(I*PI/16.),0);
            const V P=Hub+D*130.;
            Rod(I%4?Myrtle:BridgeSteel,P+Up*68.,P+Up*188.,8.,5);
            Rod(Brass,P+Up*204.,P+Up*210.,3.,6);
        }
        auto Wheel=[&](V P,double W){
            for(int J=0;J<20;++J){
                auto Ray=[&](int K){return P+(R*FMath::Cos(K*PI*.1)+Up*FMath::Sin(K*PI*.1))*W;};
                Rod(Forged,Ray(J),Ray(J+1),2.8,5);
                if(J%4==0)Rod(Graphite,P,Ray(J),1.8,4);
            }
            Rod(Alloy,P-N*8.,P+N*8.,6.,14);
            Rod(WalnutSeat,Ray(2),Ray(2)+N*11.,2.,6);
        };
        Rod(CopperShade,Hub+V(-60,12,260),Hub+V(-60,131,260),7.);
        Wheel(Hub+V(-60,132,260),33.);
        // Three sets of cast iron winches between the window pairs and rail.
        for(double X:{394.,1089.,1787.}){
            Box(GraniteBase,X-160,X+160,37,137,F,173);
            Box(Forged,X-151,X+151,47,128,173,184);
            Rod(PowderSteel,V(X-150,79,242),V(X+150,79,242),7.);
            for(double S:{-1.,1.}){
                const double T=X+116*S;
                Box(Forged,T-9,T+9,48,110,182,251);
                Wheel(V(T,121,242),37.);
                Rod(Forged,V(T,89,243),V(T,122,242),4.);
                Rod(BridgeSteel,V(X+29*S,79,242),V(X+89*S,79,242),22.);
                for(int K=0;K<6;++K){
                    const V P(X+(34+9*K)*S,79,242);
                    Rod(WornWood,P,P+R*3.,23.,10);
                }
            }
        }
        for(double X:{745.,1441.}){
            Box(Forged,X+45,X+82,2,29,603,637);
            Box(LitShade,X+47,X+80,28,34,606,632);
        }
        Rail(V(519,403,F),V(2208,403,F),76);
        for(double X:{299.,519.})Rail(V(X,416,F),V(X,606,74),6);
        for(double X:{572.,733.,1795.,2044.}){
            Box(Lead,X-25,X+25,402,409,192,228);
            Box(Linen,X-22,X+22,409,411,194,226);
            Box(Vermilion,X-22,X+22,411,412,218,226);
        }
        int Index=0;
        for(double X:{930.,1240.,1550.,1860.}){
            const double H[]={64,67,76,78};
            V P(X,1020,H[Index++]);
            Rod(CutStone,P-Up*11.,P+Up*46.,19.,16);
            Rod(WarmAshlar,P+Up*45.,P+Up*52.,17.,16);
            Rod(GraniteBase,P+Up*52.,P+Up*55.,12.,16);
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
