    // Petruskirche, Brunnadernstrasse 40. World centimetres from the
    // existing roof, nave and four individual (slightly skew) tower faces.
    void Petrus(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // The raw 6.70 m waiting shelter is filtered out of region geometry.
        Frame(V(85310,83996,0),V(85234,84662,0));
        Block(334,-175,5556,334,4,112);
        Block(6,-95,5559,4,84,110);
        Block(665,-95,5555,4,84,115);
        Block(348,-130,5468,191,26,41);
        Block(-222,-139,5510,53,21,69);
        Block(337,-88,5678,341,103,5);
        Origin=At(V(-84,-101,5442));
        TicketMachine(TEXT("Petruskirche"),TEXT(""),false);
        auto Tile=[&](int M,double X,double R,double Y,double B,double T){
            Face(M,V(X,Y,B),V(R,Y,B),V(R,Y,T),V(X,Y,T),V::RightVector);
        };
        if(Draw){
            Frame(V(85310,83996,0),V(85234,84662,0));
            for(int J=0;J<=6;++J){
                const double X=6+110*J;
                Box(BridgeSteel,X-3,X+3,-181,-171,5424,5682);
                Rod(Alloy,V(X,-185,5671),V(X,10,5682),3.2,6);
                if(J==6)break;
                const V A(X,-185,5672),B(X+110,-185,5672),Rise(0,195,11);
                for(double S:{-1.,1.})
                    Face(ShopPane,A,B,B+Rise,A+Rise,V(0,0,S));
            }
            for(double S:{-1.,1.})Face(ShopPane,V(8,-173,5465),V(665,-173,5465),
                V(665,-173,5671),V(8,-173,5671),V(0,S,0));
            for(double X:{6.,666.}){
                for(double S:{-1.,1.})Face(ShopPane,V(X,-171,5464),V(X,-12,5464),
                    V(X,-12,5678),V(X,-171,5671),V(S,0,0));
                Box(BridgeSteel,X-3,X+3,-14,-8,5420,5681);
            }
            Box(Zinc,0,672,8,14,5674,5687);
            for(int J=0;J<5;++J)Box(WalnutSeat,157,539,-152+10*J,-143+10*J,5476,5480);
            for(double Z:{5495.,5509.,5523.})Box(WalnutSeat,157,539,-156,-151,Z,Z+11);
            for(double X:{176.,350.,519.})Box(PowderSteel,X-3,X+3,-159,-115,5427,5476);
            Box(Oxblood,120,312,-171,-163,5629,5656);
            Letter(TEXT("Petruskirche"),V(216,-161,5643),21,FColor::White);
            Box(BridgeSteel,-275,-169,-160,-118,5437,5579);
            Box(Alloy,-278,-166,-163,-115,5579,5583);
            for(int J=0;J<7;++J)Tile(Graphite,-260,-224,-117,5459+J*5,5461+J*5);
            auto Strip=[](double X,double Y){
                return V(X,Y,5437.28-.0204*X-.0315*Y);
            };
            for(int J=0;J<5;++J)for(int K=0;K<12;++K){
                const double X=23+14*J,Y=-81+14*K;
                Face(PaleStone,Strip(X,Y),Strip(X+13,Y),Strip(X+13,Y+13),Strip(X,Y+13),V::UpVector);
            }
            const double Soil[]={5455.5,5453.,5450.6,5448.1,5445.7,5443.8,5441.8,5441.8,5441.8,5441.9,5441.6,5439.6};
            for(int J=0;J<12;++J)
                QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                    V(-390+98*J,-290,Soil[J]-10),154.-7*(J%3),137.*J,164.);
            const V Foot[]={{88244,85709,0},{87917,85996,0},{88268,86363,0},{88575,86080,0}};
            for(int J=0;J<4;++J){
                Frame(Foot[J],Foot[(J+1)%4]);
                const double X=Span*.5;
                PlasterSkin(AgedLime,0,Span,6,5390,8955,5520);
                Tile(GraniteBase,0,Span,8,5370,5590);
                for(double A:{0.,Span-19})Box(PaleStone,A,A+19,0,16,5580,8955);
                for(double Z:{5590.,6280.,6970.,7560.,8870.})Box(PaleStone,18,Span-18,5,16,Z,Z+19);
                Patina(TEXT("WaterStain_03"),V(X-37.,8,6910),165,109,2,.16);
                if(J%2){
                    Tile(Recess,X-18,X+18,9,7110,7260);
                    for(int H=0;H<7;++H)Tile(Zinc,X-17,X+17,10,7117+H*21,7121+H*21);
                }
                // Two sound openings per side. Splay the blades beneath
                // shallow radiused heads, leaving the dial band free.
                for(double S:{-1.,1.}){
                    auto Edge=[&](int I,bool Outer){
                        const double A=(I-5)*.2;
                        return V(X+A*108,11,8217+S*((Outer?603:187)-A*A*32));
                    };
                    for(int I=0;I<10;++I){
                        Face(Recess,Edge(I,false),Edge(I+1,false),Edge(I+1,true),Edge(I,true),V::RightVector);
                        for(bool Outer:{true,false})Rod(Grey,Edge(I,Outer),Edge(I+1,Outer),5.2,5);
                    }
                    for(int K=0;K<24;++K){
                        const double Z=8217+S*(167+K*18.);
                        const double W=K<2?104:K>22?65:K>21?98:107;
                        Face(Zinc,V(X-W,13,Z),V(X+W,13,Z),V(X+W,21,Z-8),V(X-W,21,Z-8),V::RightVector);
                    }
                    for(double U:{-107.,-36.,36.,107.}){
                        const double Z=8217+S*(365-U*U*.0027);
                        Box(CutStone,X+U-3,X+U+3,9,24,Z-216,Z+216);
                    }
                }
                // Applied hour indices and two counterweighted hands at 10:10.
                for(int K=0;K<12;++K){
                    const double T=K*PI/6.;
                    const V A(FMath::Sin(T),0,FMath::Cos(T)),B(FMath::Cos(T),0,-FMath::Sin(T));
                    const V P=V(X,24,8217)+A*122;
                    Face(Graphite,P-B*5,P+B*5,P+A*44+B*5,P+A*44-B*5,V::RightVector);
                    Rod(Forged,P+A*22-V(0,20,0),P+A*22,3.5,5);
                }
                for(double T:{-55.,60.}){
                    const V A(FMath::Sin(T*PI/180.),0,FMath::Cos(T*PI/180.));
                    const V B(A.Z*6,0,-A.X*6),C(X,T<0?28:32,8217),Tip=C+A*(T<0?112.:154.);
                    Face(Forged,C-A*31-B,C-A*31+B,Tip+B*.3,Tip-B*.3,V::RightVector);
                }
                Rod(Brass,V(X,4,8217),V(X,38,8217),12,16);
            }
            Frame(V(91235,83115,0),V(88591,85371,0));
            // Curved eave and the ridge finial.
            for(double D:{46.,-624.})for(int I=0;I<4;++I){
                const double Pos[]={3886,4012,4146,4299,4474},Height[]={8922,8995,9056,9011,8922};
                const double Shift=D<0?-24.:0.;
                Rod(Zinc,V(Pos[I]+Shift,D,Height[I]),V(Pos[I+1]+Shift,D,Height[I+1]),7,7);
            }
            Rod(Graphite,V(4143,-273,9040),V(4143,-273,9210),3.5);
            Rod(Brass,V(4143,-273,9154),V(4143,-273,9175),15,14);
            Rod(Brass,V(4084,-273,9189),V(4202,-273,9189),3,6);
            // Four deep round lights and their stepped steel muntins.
            PlasterSkin(PaintedPlaster,0,3475,5,5925,6487,6000);
            Box(WornWood,0,3475,2,55,6460,6485);
            Rod(Zinc,V(0,59,6481),V(3475,59,6481),6);
            for(int J=0;J<4;++J){
                const double X=1480+534*J;
                auto Ring=[&](int N,double R,double D){return V(X+R*FMath::Cos(PI*N/16.),D,6220+R*FMath::Sin(PI*N/16.));};
                for(int I=0;I<32;++I){
                    Face(FactoryGlass,Ring(I,96,8),Ring(I+1,96,8),Ring(I+1,.1,8),Ring(I,.1,8),V::RightVector);
                    Face(CutStone,Ring(I,96,7),Ring(I+1,96,7),Ring(I+1,96,22),Ring(I,96,22),V(X,7,6220)-Ring(I,96,7));
                    Face(HonedLimestone,Ring(I,96,22),Ring(I+1,96,22),Ring(I+1,104,22),Ring(I,104,22),V::RightVector);
                    Face(Grey,Ring(I,104,22),Ring(I+1,104,22),Ring(I+1,104,4),Ring(I,104,4),Ring(I,104,4)-V(X,7,6220));
                }
                for(double U:{-68.,-36.,36.,68.}){
                    const double R=FMath::Sqrt(96.*96.-U*U);
                    Tile(PaleStone,X+U-2,X+U+2,13,6220-R,6220+R);
                }
                for(double Z:{6168.,6272.})Tile(PaleStone,X-36,X+36,14,Z-3,Z+3);
                for(double U:{-66.,66.})Tile(PaleStone,X+U-30,X+U+30,14,6217,6223);
                Tile(PaleStone,X-2,X+2,15,6168,6272);
                if(J%2==0)Rod(Zinc,V(X+267,34,5933),V(X+267,34,6477),6);
            }
        }
        // The regional mesh closes off the original portico at the eave.
        // Preserve its collision hull and carry the covered path out in front.
        Frame(V(90093,83591,0),V(87956,85535,0));
        Box(Stone,75,2887,-3,258,5422,5568);
        for(int J=0;J<4;++J)Box(Stone,1780,2260,258+J*34,292+J*34,5430,5554-J*14);
        for(double X:{147.,687.,1227.,1767.,2307.,2847.})
            Box(Stone,X-10,X+10,221,241,5568,5847);
        for(double X:{470.,1080.,2590.})Block(X,57,5611,96,28,44);
        for(double X:{938.,2566.})Block(X,253,5613,X<1500?829:281,4,46);
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        // Cut paving on the landing, recessed air bricks and stained footing.
        Tile(GraniteBase,75,2887,259,5423,5567);
        for(int I=0;I<39;++I)for(int J=0;J<5;++J){
            const double U=78+I*72,Y=2+J*51;
            Face((I*3+J)%11?ConcourseGranite:HonedLimestone,V(U,Y,5568.6),V(U+71,Y,5568.6),
                V(U+71,Y+50,5568.6),V(U,Y+50,5568.6),V::UpVector);
        }
        for(int J=0;J<4;++J){
            const double H=5554-J*14,D=292+J*34;
            Box(PolishedSill,1780,2260,D-33,D+1,H-5,H+.65);
        }
        for(double X:{287.,434.,757.,904.,1320.,1467.}){
            Tile(Recess,X-51,X+51,261,5511,5544);
            for(int J=-5;J<=5;++J)Tile(Alloy,X+J*9-1,X+J*9+1,263,5511,5544);
        }
        Patina(TEXT("WaterStain_02"),V(1147,260,5513),216,93,2,.27);
        Tile(WarmAshlar,73,2887,6,5568,5914);
        for(int I=0;I<6;++I){
            const double Z=5573+I*57;
            Tile(Grey,73,2887,7,Z,Z+1.2);
            for(int X=I%2?101:176;X<2887;X+=151)Tile(Grey,X,X+1,7,Z+1.2,Z+57);
        }
        Patina(TEXT("WaterStain_01"),V(1570,8,5618),142,82,2,.21);
        // Copper drip line, exposed rafters and warm boarded soffit.
        const V A(67,0,5917),B(2891,0,5917),D(0,306,-56);
        Face(Terracotta,A,B,B+D,A+D,V::UpVector);
        Face(WalnutSeat,A,B,B+D,A+D,-V::UpVector);
        for(int X=84;X<2890;X+=44)
            Rod(Oak,V(X,0,5910),V(X,306,5854),6.5,5);
        Rod(Zinc,A+D,B+D,7,7);
        Box(WornWood,67,2888,218,247,5834,5863);
        for(double X:{148.,1228.,2847.}){
            Rod(Zinc,V(X,254,5854),V(X,254,5558),5.8,6);
            for(double Z:{5605.,5788.})Rod(Lead,V(X,254,Z),V(X,254,Z+4),7,7);
        }
        // Groups of shallow carved folds indicate the narrative reliefs.
        for(int K=0;K<4;++K){
            const double M=365+544*K+(K==3?563:0);
            for(int I=-2;I<=2;++I){
                const double X=M+I*67,H=5776+28*FMath::Sin(2.*I+K);
                const V P(X-29,8,5659),Q(X+32,8,5659),T(X+7,26,H),U(X-9,30,5673);
                Face(CutStone,P,U,T,V(X-22,8,H-16),V::RightVector);
                Face(HonedLimestone,U,Q,V(X+27,8,H-23),T,V::RightVector);
                Face(WarmAshlar,U,T,V(X+21,15,H-25),V(X+5,17,5662),V::RightVector);
                Rod(CutStone,V(X-5,9,H+10),V(X+1,24,H+12),16,14);
                Rod(CutStone,V(X+5,19,H-31),V(X+36,10,H-28+I*7),7,5);
            }
        }
        Tile(Recess,1790,2248,9,5568,5873);
        for(int J=0;J<4;++J){
            const double X=1857+108*J;
            Tile(FactoryGlass,X-49,X+49,12,5594,5861);
            for(double W:{X-51,X+51})Box(WalnutSeat,W-4,W+4,10,25,5569,5866);
            for(double W:{X-27,X,X+27})Tile(Oak,W-1.5,W+1.5,15,5594,5861);
            for(double Z:{5646.,5703.,5760.,5826.})Tile(Oak,X-48,X+48,16,Z,Z+3);
            Box(WalnutSeat,X-51,X+51,11,23,5569,5595);
            Box(WalnutSeat,X-51,X+51,11,23,5798,5811);
            const double Pull=X+(J%2?-33:33);
            Rod(Brass,V(Pull,27,5659),V(Pull,27,5705),2.6);
        }
        Tile(WornWood,1787,2251,20,5860,5885);
        Letter(TEXT("PETRUSKIRCHE"),V(2019,22,5872),18,FColor(237,223,192));
        for(double X:{470.,1080.,2590.}){
            for(double U:{X-73,X+73}){
                Rod(Forged,V(U,75,5568),V(U,75,5611),2.4,5);
                Rod(Forged,V(U,75,5611),V(U,34,5611),2.4,5);
                Rod(Forged,V(U,34,5611),V(U,24,5650),2.4,5);
            }
            for(int J=0;J<5;++J)Box(WalnutSeat,X-95,X+95,32+10*J,41+10*J,5610,5615);
            for(int J=0;J<3;++J)Box(WornWood,X-95,X+95,28-J*3,33-J*3,5621+J*11,5630+J*11);
        }
        for(int J=0;J<2;++J){
            const double L=J?2283.:109.,R=J?2848.:1767.;
            const int CountBars=J?4:11;
            for(double Z:{5583.,5624.,5657.})Rod(Alloy,V(L,253,Z),V(R,253,Z),1.8,6);
            for(int K=0;K<=CountBars;++K){
                const double X=L+(R-L)*K/CountBars;
                Rod(Alloy,V(X,253,5568),V(X,253,5658),1.7,6);
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
