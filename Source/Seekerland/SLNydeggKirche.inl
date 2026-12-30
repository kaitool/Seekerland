// Nydegghof, lengths in cm. Dress the existing survey mesh, including its
// eight-sided roof. No extra collision and no per-window scene components.
    void NydeggKirche(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Wall=[&](V A,V B){Frame((A+B)*.5,B);};
        auto Panel=[&](int Mat,double X,double W,double D,double Z,double H){
            Face(Mat,V(X-W,D,Z),V(X+W,D,Z),V(X+W,D,H),V(X-W,D,H),V::RightVector);
        };
        auto Disc=[&](int Mat,double X,double Z,double Y,double R,int N=24){
            Rod(Mat,V(X,Y-1,Z),V(X,Y,Z),R,N);
        };
        // Two lights under a common pointed head, trefoil and dressed reveals.
        auto Lancet=[&](double X,double Sill,double Head,double W,bool Belfry=false){
            const double Spring=Head-1.5*W;
            Panel(Recess,X,W,7,Sill,Spring);
            for(double S:{-1.,1.}){
                const double U=X+W*S;
                for(int K=0;K<5;++K){
                    const double Z=FMath::Lerp(Sill,Spring,K*.2);
                    Box(K==2?HonedLimestone:WarmAshlar,U+S*7.-7.,U+S*7.+7.,5,18,Z,Z+.2*(Spring-Sill)-.6);
                }
                const double M=X+.49*W*S;
                Panel(Belfry?Recess:DeepGlass,M,.43*W,8,Sill+3,Spring);
                auto HeadPoint=[&](int K,double D,double Shift){
                    const double T=K/9.;
                    return V(X+S*((W+Shift)*(1.-T*T)+.025+T*(1.-T)*.34*W),D,
                             Spring+(Head-Spring+Shift)*T);
                };
                for(int K=0;K<9;++K){
                    const V A=HeadPoint(K,8,0),B=HeadPoint(K+1,8,0);
                    Face(Belfry?Recess:DeepGlass,A,B,V(X,8,B.Z),V(X,8,A.Z),V::RightVector);
                    Face(CutStone,A,B,B+V(0,10,0),A+V(0,10,0),V(-S,0,-1));
                    Face(K==7?HonedLimestone:WarmAshlar,HeadPoint(K,18,0),HeadPoint(K+1,18,0),
                         HeadPoint(K+1,18,15),HeadPoint(K,18,15),V::RightVector);
                }
                for(int K=0;K<10;++K){
                    auto ArchPt=[&](double T){
                        return V(M+.46*W*FMath::Cos(T),15,Spring+.53*W*FMath::Sin(T));
                    };
                    Rod(HonedLimestone,ArchPt(K*UE_PI/10.),ArchPt((K+1)*UE_PI/10.),3.4,5);
                }
                if(Belfry){
                    for(double Z=Sill+8;Z<Spring-3;Z+=14.)
                        Face(Graphite,V(M-.42*W,15,Z-5),V(M+.42*W,15,Z-5),
                             V(M+.42*W,9,Z+5),V(M-.42*W,9,Z+5),V(0,1,1));
                }else{
                    Panel(Lead,M,1.,10,Sill+3,Spring);
                    for(int K=1;K<7;++K){
                        const double Z=FMath::Lerp(Sill,Spring,K/7.);
                        Panel(Forged,M,.44*W,11,Z-1,Z+1);
                        const V P(M,11.6,Z),HalfPane(6,0,0),D(0,0,11);
                        Face(K%3?RailShade:Amber,P-HalfPane,P+D,P+HalfPane,P-D,V::RightVector);
                    }
                }
            }
            Box(HonedLimestone,X-4.,X+4.,8,18,Sill,Spring+4.);
            for(int K=0;K<3;++K){
                const double A=2.*UE_PI*K/3.,U=X+.136*W*FMath::Sin(A),Z=Spring+W*(.78+.136*FMath::Cos(A));
                Disc(WarmAshlar,U,Z,14,.174*W,16);
                Disc(DeepGlass,U,Z,16,.116*W,16);
            }
            Box(WarmAshlar,X-W-19,X+W+19,4,23,Sill-11,Sill);
            Box(CutStone,X-W-13,X+W+13,4,16,Sill-17,Sill-11);
        };
        // The courtyard drops away from the Nydeggasse towards the Aare.
        auto Nave=[&](V A,V B,double Low,double Plinth,int CountLights,double Lip,double EndZ){
            Wall(A,B);
            Panel(GraniteBase,0,Span,3,Low,Plinth);
            Box(CutStone,-Span,Span,3,11,Plinth,Plinth+14);
            Panel(WarmAshlar,0,Span,4,Plinth+14,2332);
            Box(HonedLimestone,-Span,Span,3,19,2310,2331);
            for(int J=0;J<CountLights;++J)
                Lancet(Span*((2.*J+1.)/CountLights-1.),1837,2247,69.);
            const double U=Span-41.;
            Rod(CopperShade,V(U,16,Low),V(U,16,2270),5.7,8);
            Rod(CopperShade,V(U,16,2268),V(U,Lip,EndZ),5.7,8);
            for(double Z=Plinth+63.;Z<2267;Z+=198.)
                Rod(Bronze,V(U,16,Z),V(U,16,Z+4),7.2,8);
        };
        Nave(V(42922,-26012,0),V(41118,-24534,0),1520,1741,4,104,2323);
        Nave(V(42085,-23426,0),V(43618,-24783,0),1111,1736,4,140,2307);
        Nave(V(41088,-23931,0),V(41479,-23474,0),1580,1770,1,104,2324);
        Nave(V(41491,-23473,0),V(42075,-23417,0),1740,2050,0,127,2324);
        // Brass grilles under the eaves above the high street.
        for(double X:{-97.,97.}){
            Panel(Recess,X,61,7,2092,2255);
            for(int J=-3;J<=3;++J)Panel(Bronze,X+J*15,1.6,10,2094,2253);
            for(double Z:{2135.,2176.,2217.})Panel(Brass,X,60,11,Z,Z+2);
        }
        Nave(V(41118,-24534,0),V(41088,-23931,0),1510,1710,0,105,2324);
        // Eight recessed panels in the bronze double door. Closed in this pass.
        Box(CutStone,-119,119,4,23,1606,1664);
        Panel(Recess,0,111,7,1664,1941);
        for(double S:{-1.,1.}){
            const double X=48.*S,U=S*112.;
            Box(HonedLimestone,U-14,U+14,5,20,1664,1946);
            Panel(CopperShade,X,47,10,1665,1929);
            for(int K=0;K<4;++K){
                const double Z=1681.+62.*K;
                Panel(Bronze,X,37,12,Z,Z+48);
                Panel(WalnutSeat,X,34,13,Z+3,Z+45);
                for(int J=-1;J<=1;++J){
                    const double M=X+J*19.;
                    const double Height=Z+27.+8.*FMath::Cos(J+K+S);
                    Disc(Bronze,M,Height,16,5.5,14);
                    Rod(Bronze,V(M+2.,15,Height-3.),V(M-5.,15,Z+9),3.,6);
                }
                for(double D:{-41.,41.})Disc(Brass,X+D,Z+23,14,1.65,14);
            }
            Rod(Brass,V(S*9.,13,1788),V(S*9.,22,1788),3.,7);
            Rod(Brass,V(S*9.,22,1788),V(S*29.,22,1788),2.1,6);
        }
        Box(WarmAshlar,-130,130,4,24,1930,1951);
        Box(HonedLimestone,-139,139,4,28,1951,1959);
        Disc(HonedLimestone,0,2118,13,78);
        Disc(DeepGlass,0,2118,15,62);
        for(int I=0;I<8;++I){
            const double T=I*UE_PI/4.;
            const double U=FMath::Sin(T),Z=FMath::Cos(T);
            Rod(WarmAshlar,V(0,17,2118),V(64*U,17,2118+64*Z),2.4,6);
        }
        Disc(WarmAshlar,0,2118,20,18);
        Disc(RailBlue,0,2118,22,12);
        // The swept eaves have different overhangs on the two long walls.
        Frame(V::ZeroVector,V::ForwardVector);
        const V Eaves[]={{42844,-26138,2305},{41021,-24587,2324},{40979,-23881,2324},
                         {41437,-23365,2324},{42131,-23281,2324},{43961,-24899,2304}};
        const V RidgeWest(41843,-24186,3079),RidgeEast(43423,-25531,3079);
        auto CapTiles=[&](V A,V B){
            const int CountTiles=FMath::Max(1,FMath::RoundToInt32(V::Dist(A,B)/41.));
            for(int K=0;K<CountTiles;++K){
                const V P=FMath::Lerp(A,B,double(K)/CountTiles);
                const V Q=FMath::Lerp(A,B,(K+1.)/CountTiles);
                Rod(K%4?Oxblood:Terracotta,P,Q,10.+K%3,6);
            }
        };
        CapTiles(RidgeWest,RidgeEast);
        for(int K=0;K<5;++K){
            const V A=Eaves[K],B=Eaves[K+1],Drop(0,0,7);
            const V N=V::CrossProduct(V::UpVector,B-A).GetSafeNormal2D();
            Rod(CopperShade,A-Drop,B-Drop,9,10);
            Face(WornWood,A-Drop,B-Drop,B-Drop-N*132.,A-Drop-N*132.,-V::UpVector);
            const int Ribs=FMath::Max(1,FMath::RoundToInt32(V::Dist2D(A,B)/76.));
            for(int J=0;J<Ribs;++J){
                const V O=FMath::Lerp(A,B,(J+.5)/Ribs)-Drop;
                Rod(Bronze,O-V(0,0,8),O-N*29.+V(0,0,16),2.,5);
                Rod(WalnutSeat,O-N*12.-Drop,O-N*116.-Drop,5.,5);
            }
        }
        for(V P:{V(41122,-24538,2417),V(41095,-23922,2426),V(41491,-23473,2423),V(42085,-23426,2445)})
            CapTiles(P,RidgeWest);
        // Short polygonal choir above the retaining wall on the Matte side.
        const V ApseRing[]={{43653,-25249,0},{43854,-25417,0},{43883,-25684,0},{43618,-26002,0},{43460,-26016,0}};
        for(int I=0;I<4;++I){
            Wall(ApseRing[I],ApseRing[I+1]);
            const double Reach=I==3?Span-27.:Span;
            Panel(Masonry,0,Reach,5,883,1650);
            Box(GraniteBase,-Reach,Reach,4,18,1649,1691);
            Panel(WarmAshlar,0,Reach,6,1691,2324);
            if(I<3)Lancet(0,1815,2234,57.);
        }
        // Four tower elevations. Keep the angle of the measured steeple.
        const V Tower[]={{42733,-26315,0},{43071,-25773,0},{43594,-26099,0},{43255,-26641,0}};
        for(int I=0;I<4;++I){
            Wall(Tower[I],Tower[(I+1)%4]);
            const double Foot=I==1?2398.:1140.;
            Panel(HonedLimestone,0,Span,1.7,Foot,3785);
            for(int K=0;K<46;++K){
                const double Z=1160.+K*57.;
                if(Z<Foot)continue;
                const double Shift=(K%2?58.:-30.)+19.*FMath::Sin(K*1.42);
                for(int J=0;J<4;++J){
                    const double A=J==0?-Span:Span*(.5*J-1.)+Shift;
                    const double B=J==3?Span:Span*(.5*(J+1)-1.)+Shift;
                    Panel((K+J*7)%9?CutStone:GraniteBase,(A+B)*.5,(B-A)*.5-.65,3.8,Z,Z+55.8);
                }
            }
            for(double Z:{2820.,3050.,3733.}){
                const double Gap=Z<3000.?161.:0.;
                for(double S:{-1.,1.}){
                    const double X=S*(Gap+Span)*.5,W=(Span-Gap)*.5;
                    Box(WarmAshlar,X-W,X+W,2,14,Z,Z+13);
                    Box(HonedLimestone,X-W,X+W,3,22,Z+13,Z+19);
                }
            }
            if(I>1){
                for(double Z:{1840.,2390.}){
                    Panel(Recess,0,13,7,Z,Z+128);
                    Box(WarmAshlar,-19,19,2,12,Z-7,Z);
                }
            }
            Panel(Recess,0,18,8,3632,3707);
            Lancet(0,3115,3578,81.,true);
            Box(WarmAshlar,-Span-8,Span+8,1,22,3754,3784);
            Box(CopperShade,-Span-13,Span+13,1,34,3784,3791);
            constexpr double H=2896.;
            Disc(CutStone,0,H,19,159,60);
            Disc(Brass,0,H,21,151,60);
            Disc(Recess,0,H,22,147,60);
            Disc(Brass,0,H,23,101,60);
            Disc(WarmAshlar,0,H,24,97,60);
            ClockNumerals(H,107,26,13);
            Disc(Bronze,0,H,32,13);
            Disc(Brass,0,H,34,9);
        }
        // Folded copper sheets follow the surveyed octagon and roof point.
        Frame(V(43166,-26217,0),V(43167,-26217,0));
        const V Flare[]={{-184,-36,3929},{-105,-155,3929},{35,-183,3929},{155,-104,3929},
                         {183,36,3929},{104,155,3929},{-36,183,3929},{-155,104,3929}};
        const V Neck[]={{-125,-24,4176},{-71,-105,4176},{24,-124,4176},{104,-71,4176},
                        {124,24,4176},{70,105,4176},{-25,124,4176},{-105,71,4176}};
        const V Apex(0,0,6031);
        for(int J=0;J<8;++J){
            const int K=(J+1)%8;
            auto Widen=[](V P){return P+P.GetSafeNormal2D()*3.5;};
            const V R=Widen(Neck[J]),T=Widen(Neck[K]),F=Widen(Flare[J]),G=Widen(Flare[K]);
            const V N=(R+T).GetSafeNormal2D();
            const V A0=Tower[(4-J/2)%4]-Origin+V(0,0,3791);
            const V A1=Tower[3-J/2]-Origin+V(0,0,3791);
            const V E0=FMath::Lerp(A0,A1,(J%2)*.5),E1=FMath::Lerp(A0,A1,(J%2+1)*.5);
            Face(Copper,E0,E1,G,F,V::UpVector);
            Rod(CopperShade,E0,F,2.4,5);
            Face(CopperShade,F,G,T,R,N);
            Face(J%3?Copper:CopperShade,R,T,FMath::Lerp(T,Apex,.999),FMath::Lerp(R,Apex,.999),N);
            Rod(CopperShade,R,Apex,1.75,5);
            Rod(CopperShade,F,R,2.4,5);
            if(J%2)continue;
            // Red vent housings sprout from the skirt, with flared caps and finials.
            const V C=N*190.+V(0,0,3922);
            for(int I=0;I<6;++I){
                auto Corner=[&](int L){return V(FMath::Cos(UE_PI*L/3.),FMath::Sin(UE_PI*L/3.),0);};
                const V A=Corner(I),B=Corner(I+1),Z(0,0,104);
                Face(Oxblood,C+A*53.,C+B*53.,C+B*53.+Z,C+A*53.+Z,A+B);
                for(int P=0;P<3;++P){
                    const V Q=C+V(0,0,23.+P*26.);
                    Rod(Bronze,Q+(A*.73+B*.27)*54.,Q+(A*.27+B*.73)*54.,4.7,5);
                }
                Face(Copper,C+A*65.+Z,C+B*65.+Z,C+B*23.+Z*1.8,C+A*23.+Z*1.8,A+B);
                Face(CopperShade,C+A*23.+Z*1.8,C+B*23.+Z*1.8,C+B*2.+Z*3.,C+A*2.+Z*3.,A+B);
            }
            Rod(Brass,C+V(0,0,309),C+V(0,0,342),2.8,6);
            Rod(Bronze,C+V(0,0,328),C+V(0,0,338),9.,14);
        }
        Rod(Brass,Apex-V(0,0,16),Apex+V(0,0,128),4.,7);
        Rod(Brass,Apex+V(0,0,21),Apex+V(0,0,46),18.,16);
        for(double S:{-1.,1.}){
            Face(Brass,Apex+V(0,-78,64),Apex+V(0,10,85),Apex+V(0,10,93),Apex+V(0,-78,111),V(S,0,0));
            Face(Brass,Apex+V(0,10,86),Apex+V(0,93,88),Apex+V(0,93,94),Apex+V(0,10,92),V(S,0,0));
        }
    }
