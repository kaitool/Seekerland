    // Upper Stadtbach, Wildhainweg 20/21. South and west elevations from the
    // municipal portfolio photo (2023 p.9). Local Y points away from no.21.
    void WildhainNord()
    {
        const V A(-155602,-44386,0),B(-153228,-45141,0),Up=V::UpVector;
        Frame(A,B);
        const V U=Along,D=Out;
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // The existing layer-1 terrace at 6249 has open edges. Close its street
        // and courtyard sides. Keep the original walkable triangles as the floor.
        auto Skirt=[&](V P,V Q,int Bays){
            Frame(P,Q);
            Face(Stone,V(0,0,5730),V(Span,0,5730),V(Span,0,6249),V(0,0,6249),V::RightVector);
            if(!Show)return;
            Box(WornPlaster,0,Span,0,5,5770,6247);
            Box(GraniteBase,0,Span,5,9,5790,5995);
            Box(CutStone,-3,Span+3,0,12,6223,6249);
            Box(Zinc,-4,Span+4,-6,13,6248,6251);
            for(int I=0;I<Bays;++I){
                if(Bays==6 && (I==2 || I==3))continue;
                const double C=Span*(I+.5)/Bays,W=Span*.34/Bays;
                Box(Graphite,C-W,C+W,5,10,6033,6190);
                Box(FactoryGlass,C-W+6,C+W-6,10,11,6040,6184);
                Box(BridgeSteel,C-2,C+2,11,13,6040,6184);
                Box(Lead,C-W-4,C+W+4,6,21,6027,6034);
            }
            if(Bays)Patina(TEXT("WaterStain_02"),V(Span*.36,6,6160),86,126,2,.23);
        };
        const V P=A-U*3.4+D*967.5,Q=A-U*3.1+D*2177.5,R=A+U*643.1+D*967.4;
        Skirt(P,Q,6);
        Skirt(R,P,3);
        Skirt(A+U*643.3,R,5);
        const V Tip=A+U*2491.5+D*1170.1,Corner=A+U*2605.+D*1780.2;
        Skirt(Tip,B,0);
        Skirt(A+U*2894.5+D*1170.3,Tip,0);
        Skirt(Corner,A+U*2894.5+D*1170.3,0);
        Skirt(A+U*2605.4+D*2402.6,Corner,2);
        Skirt(Q,A+U*93.7+D*2176.8,0);
        Skirt(A+U*94.4+D*2230.5,A+U*973.+D*2229.8,0);
        Skirt(A+U*972.6+D*2065.9,A+U*1908.7+D*2065.6,0);
        Frame(A,B);
        // A short game stair on the public approach. The top lands on the
        // surveyed terrace. No second collision slab above the garden.
        for(int I=0;I<16;++I){
            const double X=-489.+30.5*I,Z=5984.+(I+1)*265./16.;
            Box(Stone,X,X+30.5,1390,1550,5900,Z);
            if(Show){
                Box(GraniteBase,X-.7,X+30.5,1389,1551,Z-3.,Z+.45);
                Box(Zinc,X-.8,X+1.,1389,1551,Z+.45,Z+.65);
            }
        }
        for(double Y:{1392.,1548.}){
            const V Start(-480,Y,6000),End(-8,Y,6249);
            const V M=(Start+End)*.5;
            Block(M.X,M.Y,M.Z+43,(End-Start).Size()*.5,4,51,End-Start);
            if(!Show)continue;
            for(int I=0;I<=8;++I){
                const V T=FMath::Lerp(Start,End,I*.125);
                Rod(BridgeSteel,T-Up*13,T+Up*94,2.2,6);
            }
            for(double Z:{41.,94.})Rod(Z>90.?Zinc:Graphite,Start+Up*Z,End+Up*Z,2.3,6);
        }
        auto Edge=[&](V M,V N){
            const V C=(M+N)*.5;
            const double Len=(N-M).Size();
            Block(C.X,C.Y,6296,Len*.5,5,49,N-M);
            if(!Show)return;
            const int Count0=FMath::CeilToInt(Len/14.);
            for(int I=0;I<=Count0;++I){
                const V T=FMath::Lerp(M,N,double(I)/Count0);
                Rod(I%8?Graphite:BridgeSteel,T+Up*(I%8?6261.:6248.),T+Up*6342,I%8?.93:2.,4);
            }
            for(double H:{6261.,6342.})Rod(BridgeSteel,M+Up*H,N+Up*H,2.5,6);
        };
        Edge(V(7,968,0),V(7,1388,0));Edge(V(7,1552,0),V(7,2177,0));
        Edge(V(7,976,0),V(651,976,0));Edge(V(651,976,0),V(651,8,0));
        Block(1908,595,6420,23,23,178);
        Box(Stone,-121,-3,-747,-541,6150,6191);
        Box(Stone,-79,-3,-747,-541,6191,6208);
        if(!Show){Frame(V::ZeroVector,V::ForwardVector);return;}

        // Four storeys: shadow-box reveals, flared sills, varied venetian
        // blinds. The narrow openings of the west return follow their own grid.
        auto Grid21=[&](int Bays,bool West){
            const double Pitch=Span/Bays;
            Box(Concrete,0,Span,0,9,5800,6254);
            Box(AgedLime,0,Span,4,13,6252,7483);
            Box(Graphite,-2,Span+2,4,45,7482,7489);
            Box(Zinc,-3,Span+3,-2,47,7489,7493);
            for(int J=0;J<4;++J){
                const double Z=6253.+307.*J;
                Box(PaleStone,0,Span,11,43,Z,Z+42);
                for(int I=0;I<Bays;++I){
                    if(West && J==0 && (I==3 || I==4))continue;
                    const int Key=(I*37+J*19+I*J*13)%31;
                    const double C=(I+.5)*Pitch,W=West?27.:Pitch*.376;
                    const double Lo=Z+74.,Hi=Z+271.;
                    const double H=West?22.:44.;
                    Box(DeepGlass,C-W,C+W,13,16,Lo,Hi);
                    if(Key%6==1)Box(Glass,C-W+3,C+W-3,16,16.6,Lo+5,Hi-6);
                    for(double S:{-1.,1.}){
                        const double X=C+W*S;
                        Box(Graphite,X-2,X+2,14,20,Lo,Hi);
                        Box(PaleStone,X-(S<0.?9.:0.),X+(S>0.?9.:0.),13,H,Lo,Hi);
                    }
                    if(!West){
                        Box(CutStone,C-Pitch*.5,C-Pitch*.5+16.,12,46,Z+8,Z+306);
                        Box(CutStone,C+Pitch*.5-16.,C+Pitch*.5,12,46,Z+8,Z+306);
                        Face(PaleStone,V(C-W,17,Lo),V(C+W,17,Lo),V(C+W,H,Z+42),V(C-W,H,Z+42),Up);
                        Box(Zinc,C-W-1,C+W+1,15,27,Lo-3,Lo+1);
                    }
                    const double Drop=Key%6==0?137.:Key%5==0?83.:Key%3==1?42.:8.;
                    Box(Key%2?WalnutSeat:Lamella,C-W+2,C+W-2,16.8,19,Hi-Drop,Hi);
                    for(double K=Hi-7.;K>Hi-Drop;K-=8.2)
                        Face(Oak,V(C-W+2,19.1,K),V(C+W-2,19.1,K),V(C+W-2,19.6,K+1),V(C-W+2,19.6,K+1),V::RightVector);
                    Box(Graphite,C-W,C+W,19,22,Hi-Drop-2,Hi-Drop);
                }
            }
        };
        Grid21(16,false);
        Frame(A-D*1284.,A);Grid21(8,true);
        Box(Lead,474,802,12,135,6508,6518);
        Box(PowderSteel,527,740,9,21,6205,6494);
        for(double X:{534.,634.}){
            Box(FactoryGlass,X,X+94,21,23,6230,6488);
            Box(ShopPane,X,X+94,23,24,6230,6488);
            const double T=X<600?618.:644.;
            Rod(Zinc,V(T,29,6310),V(T,29,6366),1.45,6);
        }
        Letter(TEXT("21"),V(775,19,6412),28,FColor(28,34,36));

        // The opposite 1968 building retains its real massing. Ribbon lights
        // are an interpretation; they do not duplicate the listed grid.
        Frame(V(-156577,-43417,0),V(-157014,-44851,0));
        Box(WornPlaster,0,Span,-1,9,6097,7446);
        Box(Concrete,0,Span,9,14,6060,6364);
        for(int J=0;J<3;++J){
            const double H=6445.+333.*J;
            Box(Graphite,29,Span-29,9,16,H,H+186);
            for(int I=0;I<10;++I){
                const double L0=34.+(Span-68)*I*.1,R0=L0+(Span-68)*.1;
                Box((I+3*J)%4?FactoryGlass:Glass,L0+3,R0-3,16,18,H+4,H+181);
                Box(Zinc,L0-2,L0+3,16,21,H,H+186);
                if((I+J*7)%4==1)Box(Louvres,L0+3,R0-3,18,21,H+72,H+181);
            }
            Box(PolishedSill,23,Span-23,7,27,H-6,H);
        }
        Box(Lead,-2,Span+2,-4,22,7444,7451);
        Patina(TEXT("WaterStain_03"),V(163,10,6754),157,182,2,.22);
        Patina(TEXT("WaterStain_01"),V(1228,15,6310),172,108,2,.20);
        Frame(A,B);

        // Clip the asphalt, apron and two drainage strips against the same
        // six-metre terrain triangles. Shared gradient, no floating road slab.
        constexpr int Zs[7][5]={
            {6361,6481,6506,6424,6351},{6348,6262,6197,6110,6077},
            {6390,6196,6182,5866,5882},{6293,6141,6131,5878,5865},
            {6194,6127,6049,5983,5926},{6193,6192,5981,5990,5935},
            {6143,5903,5944,5938,5771}};
        auto Survey=[&](int X,int Y){
            const V Delta=V(-157200.+X*600,-45600.+Y*600,0)-A;
            return V(Delta|U,Delta|D,Zs[Y][X]);
        };
        auto Surface=[&](int Mat,double X0,double X1,double Y0,double Y1){
            auto Sub=[&](V T0,V T1,V T2){
                V F[9]={T0,T1,T2};int K=3;
                for(int S=0;S<4 && K;++S){
                    auto Test=[&](V T){return S==0?T.X-X0:S==1?X1-T.X:S==2?T.Y-Y0:Y1-T.Y;};
                    V G[9];int J=0;
                    V V0=F[K-1];double H=Test(V0);
                    for(int I=0;I<K;++I){
                        const V V1=F[I];const double T=Test(V1);
                        if((H<0.)!=(T<0.))G[J++]=V0+(V1-V0)*(H/(H-T));
                        if(T>=0.)G[J++]=V1;
                        H=T;V0=V1;
                    }
                    K=J;for(int I=0;I<K;++I)F[I]=G[I];
                }
                if(K<3)return;
                V Mid=V::ZeroVector;
                for(int I=0;I<K;++I){F[I].Z+=1.36;Mid+=F[I];}
                Mid/=double(K);
                for(int I=0;I<K;++I)
                    Face(Mat,F[I],(F[I]+F[(I+1)%K])*.5,Mid,(F[I]+F[(I+K-1)%K])*.5,Up);
            };
            for(int I=0;I<4;++I)for(int J=0;J<6;++J){
                const V T=Survey(I+1,J),W=Survey(I,J+1);
                Sub(Survey(I,J),T,W);Sub(T,Survey(I+1,J+1),W);
            }
        };
        Surface(Asphalt,-960,-481,-865,2010);
        Surface(GraniteBase,-989,-960,-865,2010);
        Surface(GraniteBase,-481,-458,-865,2010);
        Surface(Concrete,-458,-9,-804,-353);
        Surface(Concrete,-458,-395,1337,1390);
        Surface(Concrete,-458,-395,1550,1607);
        // Terrace garden, inset gravel and weathered retaining strips. Keep
        // the connection between the west flight and the court clear.
        Box(HonedLimestone,16,1135,1350,1608,6248,6250);
        Box(HonedLimestone,991,1219,101,1350,6248,6250);
        for(double X:{156.,308.,460.,612.,764.,916.}){
            Box(GraniteBase,X,X+1.7,1351,1607,6250,6250.35);
        }
        Box(Concrete,40,936,1025,1302,6248,6271);
        Box(Graphite,58,918,1043,1284,6271,6273);
        Box(Concrete,1325,2320,92,990,6248,6274);
        Box(Graphite,1342,2303,108,973,6274,6276);
        for(int I=0;I<7;++I)
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),V(1453.+I*121.,869.-I%2*75.,6270.),42.+I%3*9,49.*I,168.);
        const TCHAR* Bush=TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02");
        for(int I=0;I<5;++I)
            QuartierProp(Bush,V(133.+I*178.,1154.+(I%2)*29.,6262.),147.+(I*47)%50,43.*I,224.);
        QuartierProp(TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),V(1908,595,6258),779,31,691);
        for(int I=0;I<4;++I)QuartierProp(Bush,V(1493.+I*185,288.+(I%2)*113.,6261),241.+I*32,52.*I,312.);
        QuartierProp(Bush,V(315,242,5862),292,21,355);
        QuartierProp(Bush,V(386,723,5860),207,163,284);
        Frame(V::ZeroVector,V::ForwardVector);
    }
