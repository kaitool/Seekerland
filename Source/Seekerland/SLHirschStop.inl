// 2 m cross sections measured in the straight part of the Hirschengraben tram axis.
// Columns are the platform nose, rear edge and the taper into the existing footway.
    void HirschStop(){
        const auto& R=SLRegion::FGrid::TramRoute;
        const V Start(R[12].X,R[12].Y,0.),End(R[15].X,R[15].Y,0.);
        Frame(Start,End);
        const V TrackAxis=Along;
        const V HirschDeck[]={
            {4025.4,4026.6,4026.5},{4035.4,4034.4,4017.5},{4044.3,4042.3,4009.1},{4038.2,4036.2,4000.7},
            {4032.4,4030.4,3999.6},{4026.6,4024.6,3998.6},{4020.8,4018.8,3994.2},{4015.0,4013.0,3987.8},
            {4009.2,4007.2,3982.6},{4003.3,4001.3,3977.5},{3997.5,3995.5,3971.3},{3991.7,3989.7,3962.1},
            {3985.7,3983.7,3952.4},{3979.6,3977.6,3942.4},{3973.5,3971.5,3942.6},{3967.4,3965.4,3940.9},
            {3961.3,3959.3,3939.1},{3955.3,3953.3,3927.5},{3949.2,3947.2,3910.7},{3943.1,3941.1,3904.5},
            {3937.0,3935.0,3898.5},{3930.9,3928.9,3892.2},{3908.5,3906.3,3885.9},{3886.7,3883.3,3879.4}};
        constexpr double Doors[]={3408.,3819.,4484.,4895.,5560.,5971.,6636.};
        const bool Render=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        for(int J=1;J<int(UE_ARRAY_COUNT(HirschDeck));++J){
            const V H=HirschDeck[J-1],K=HirschDeck[J];
            const double A=2700.+200.*(J-1),B=A+200.;
            const V P(A,343.,H.X),Q(B,343.,K.X),L(A,546.,H.Y),M(B,546.,K.Y);
            Face(Slate,P,L,M,Q,V::UpVector);
            Face(Slate,L,V(A,750,H.Z),V(B,750,K.Z),M,V::UpVector);
            Face(Slate,P,Q,Q-V(0,0,46),P-V(0,0,46),-V::RightVector);
            if(!Render)continue;
            // Same four vertices and same diagonal as each of the two physical ramps.
            // The outer apron runs into the existing footway below grade.
            const V LiftDeck(0,0,.34),Edge(0,-.26,0);
            Face(Asphalt,L+LiftDeck,V(A,750,H.Z+.34),V(B,750,K.Z+.34),M+LiftDeck,V::UpVector);
            Face(GraniteBase,P+Edge+LiftDeck,Q+Edge+LiftDeck,Q+Edge-V(0,0,30),P+Edge-V(0,0,30),-V::RightVector);
            if(J<=2 || J>21){
                Face(Concrete,P+LiftDeck,L+LiftDeck,M+LiftDeck,Q+LiftDeck,V::UpVector);
                continue;
            }
            // The outer triangle F >= G carries the slotted inlets. No floating
            // horizontal decals on the roughly 3 percent longitudinal slope.
            auto Apron=[&](double X,double D,double Up){
                return V(A+X,546+D,H.Y+(K.Y-H.Y)*(X/200.)+(K.Z-K.Y)*(D/204.)+Up);
            };
            auto Strip=[&](int Id,double X0,double X1,double D0,double D1,double Up){
                Face(Id,Apron(X0,D0,Up),Apron(X1,D0,Up),Apron(X1,D1,Up),Apron(X0,D1,Up),V::UpVector);
            };
            Strip(Lead,24,199,1,3,.54);
            if(J==5 || J==10 || J==17 || J==20){
                Strip(GraniteBase,109,191,46,106,.63);
                Strip(Graphite,116,184,52,100,.89);
                for(int K2=0;K2<13;++K2)Strip(Zinc,119+K2*5,121+K2*5,54,98,1.1);
                Strip(PowderSteel,117,183,75,78,1.29);
                // Fallen leaflets catch at the uphill edge under the horse chestnuts.
                FRandomStream Seed(1238+J);
                for(int N=0;N<5;++N){
                    const double X=Seed.FRandRange(94.f,108.f),D=52.+N*7.,Z=.74+N*.08;
                    const double Length=Seed.FRandRange(5.f,10.f);
                    const V Root=Apron(X,D,Z),Tip=Apron(X+Length,D+2,Z+.37);
                    const V Side=Apron(X+.51*Length,D-2.,Z+.9);
                    Face(N%2?Thyme:Oak,Root,Side,Tip,Apron(X+.4*Length,D+3.,Z+.4),V::UpVector);
                }
            }
            // Interpolate with the same diagonal as the collision surface.
            auto Point=[&](double X,double Y,double Lift){
                const double F=(X-A)/200.,G=(Y-343.)/203.;
                return V(X,Y,H.X+(K.Y-H.X)*FMath::Min(F,G)+(K.X-H.X)*FMath::Max(0.,F-G)+(H.Y-H.X)*FMath::Max(0.,G-F)+Lift);
            };
            auto Inlay=[&](int Mat,double X0,double X1,double Y0,double Y1,double Lift){
                X0=FMath::Max(A,X0); X1=FMath::Min(B,X1); if(X1<=X0)return;
                Face(Mat,Point(X0,Y0,Lift),Point(X0,Y1,Lift),Point(X1,Y1,Lift),Point(X1,Y0,Lift),V::UpVector);
            };
            Inlay(GraniteBase,A,B,343,378,.34);
            Inlay(Concrete,A,B,378,546,.34);
            Inlay(Recess,A,A+1.2,344,545,.61);
            Inlay(HonedLimestone,A+1.2,B,343,345,.63);
            // Occasional spalled joints and bituminous repairs at the boarding edge.
            if(J%3!=0){
                const double D=348.+(J*13)%24;
                Face(Grey,Point(A+1,D,.79),Point(A+2,D-4,.79),
                    Point(A+5+J%4,D-.4,.79),Point(A+2,D+1.,.79),V::UpVector);
            }
            if(J==7 || J==14 || J==21){
                Face(Asphalt,Point(A+17,496,.57),Point(A+147,489,.57),
                    Point(A+154,544,.57),Point(A+21,544,.57),V::UpVector);
                Inlay(Lead,A+24,A+148,538,539,.82);
            }
            for(double D:{385.,393.,401.})Inlay(Chalk,A,B,D,D+3.3,.71);
            for(double X:Doors)if(X+63.>A && X-63.<B){
                Inlay(Grey,X-63.,X+63.,411,475,.62);
                for(int N=-7;N<=7;++N)Inlay(Canvas,X+8.*N-1.7,X+8.*N+1.7,414,472,.95);
            }
        }
        // Cantilever shelter. Keep the glass outside the tram and tree envelopes.
        const V HirschRoof[]={{2240,-590,4054.64},{2440,-590,4047.63},{2640,-590,4044.87},{2840,-590,4040.77}};
        Block(2540,-590,4176,308,13,141);
        Block(2540,-517.5,4319,308,97.5,11);
        // Two slatted seats share one envelope behind the walking line.
        Block(2640,-554,4063,188,23,26);
        if(Render){
            for(int J=0;J<4;++J){
                const V P=HirschRoof[J];
                const double X=P.X;
                Box(PowderSteel,X-6,X+6,-596,-584,P.Z-4,4312);
                Box(Zinc,X-8,X+8,-600,-580,P.Z-3,P.Z+22);
                Box(BridgeSteel,X-5,X+5,-608,-427,4298,4311);
                Rod(Zinc,V(X,-588,4240),V(X,-479,4301),3.,7);
                Box(Alloy,X-2,X+2,-606,-427,4311,4329);
                if(J==3)continue;
                const double L=X+6,Right=X+194;
                Box(Graphite,L,Right,-595,-585,4075,4081);
                Box(Graphite,L,Right,-595,-585,4274,4281);
                for(double D:{-1.,1.}){
                    const double Y=-590.+D*1.4;
                    Face(ShopPane,V(L,Y,4081),V(Right,Y,4081),V(Right,Y,4274),V(L,Y,4274),V(0,D,0));
                    for(double Z:{4143.,4193.})for(int M=0;M<11;++M){
                        const double T=L+5+M*16.5;
                        Face(Canvas,V(T,Y+D,Z),V(T+10,Y+D,Z),V(T+10,Y+D,Z+3),V(T,Y+D,Z+3),V(0,D,0));
                    }
                }
                Box(PowderSteel,L+9,Right-9,-516,-498,4293,4301);
                Box(Honey,L+14,Right-14,-513,-501,4291,4293);
                Box(Alloy,L+92,L+96,-608,-426,4306,4326);
            }
            for(int J=0;J<6;++J){
                const double X=2240.+100.*J;
                const V A(X,-606,4312),B(X+100,-606,4312),C(X+100,-426,4324),D(X,-426,4324),Gap(0,0,.8);
                Face(ShopPane,A,B,C,D,V::UpVector);
                Face(ShopPane,A-Gap,B-Gap,C-Gap,D-Gap,-V::UpVector);
            }
            Box(BridgeSteel,2234,2846,-615,-605,4299,4317);
            Box(Zinc,2234,2846,-427,-420,4311,4330);
            Rod(Alloy,V(2840,-600,4040),V(2840,-600,4306),3.5,7);
            for(double X:{2240.,2840.})Box(Lead,X-8,X+8,-608,-426,4310,4330);
            // Sampled rear and front edges at 50 cm stations, entirely behind
            // the painted kerb. Dark stone below the seat, a scuffed steel drip edge.
            const V Plinth[]={
                {2240,4054.29,4052.08},{2290,4052.95,4051.38},{2340,4051.19,4050.67},
                {2390,4049.44,4049.74},{2440,4047.68,4047.99},{2490,4045.93,4046.23},
                {2540,4045.53,4045.29},{2590,4045.22,4044.95},{2640,4044.71,4043.92},
                {2690,4043.69,4042.90},{2740,4042.67,4041.87},{2790,4041.64,4040.85},
                {2840,4040.62,4039.82}};
            for(int I=1;I<int(UE_ARRAY_COUNT(Plinth));++I){
                const V A=Plinth[I-1],B=Plinth[I];
                auto Tile=[&](V P,double D,double Z){
                    return V(P.X,D,FMath::Lerp(P.Y,P.Z,(D+577.)/68.)+Z);
                };
                Face(GraniteBase,Tile(A,-577,.96),Tile(A,-509,.96),Tile(B,-509,.96),Tile(B,-577,.96),V::UpVector);
                Face(I==4 || I==10?Grey:Zinc,Tile(A,-514,1.19),Tile(A,-509,1.19),
                     Tile(B,-509,1.19),Tile(B,-514,1.19),V::UpVector);
                const V T=FMath::Lerp(A,B,.022);
                Face(Graphite,Tile(A,-576,1.28),Tile(A,-515,1.28),Tile(T,-515,1.28),Tile(T,-576,1.28),V::UpVector);
            }
            // Timber, brushed fixings, replaceable front slat. The feet follow the
            // surveyed fall while both seats have a level top 41 to 49 cm high.
            for(double X:{2540.,2740.}){
                for(double S:{-1.,1.}){
                    const double U=X+S*64.;
                    const double Z=X<2600.?(S<0.?4046.5:4044.8):(S<0.?4043.7:4041.);
                    Box(PowderSteel,U-3,U+3,-576,-534,4079,4085);
                    Rod(BridgeSteel,V(U,-565,Z),V(U,-548,4081),3.5,7);
                    Box(Zinc,U-7,U+7,-572,-558,Z-1,Z+2.8);
                    Rod(Alloy,V(U,-565,4089),V(U,-574,4119),2.,6);
                }
                for(int N=0;N<5;++N){
                    const double Y=-576.+N*9.;
                    Box(N==4?Lamella:WalnutSeat,X-88,X+88,Y,Y+8.,4085,4089);
                    for(double D:{-64.,64.})
                        Box(Zinc,X+D-.75,X+D+.75,Y+3.25,Y+4.75,4089,4089.3);
                }
                for(double Z:{4104.,4115.})Box(WalnutSeat,X-88,X+88,-574,-570,Z,Z+9);
                Box(Lamella,X-84,X+84,-532,-531,4087,4088);
            }
            // Printed network case behind the first pane. Keep boarding sightlines open.
            Box(PowderSteel,2280,2400,-588,-581,4131,4257);
            Box(Canvas,2284,2396,-581,-580,4135,4253);
            Box(Vermilion,2284,2396,-580,-579,4236,4253);
            Letter(TEXT("BERNMOBIL"),V(2340,-578,4244),12.,FColor::White);
            for(int I=0;I<3;++I){
                const double Z=4161.+I*21.;
                const int Shade=I==0?Myrtle:I==1?RailBlue:Vermilion;
                Rod(Shade,V(2290,-579,Z),V(2317,-579,Z),1.2,4);
                Rod(Shade,V(2317,-579,Z),V(2336,-579,4188.+I*3.),1.2,4);
                Rod(Shade,V(2336,-579,4188.+I*3.),V(2351,-579,4188.+I*3.),1.2,4);
                Rod(Shade,V(2351,-579,4188.+I*3.),V(2387,-579,4219.-I*24.),1.2,4);
                for(double X:{2294.,2306.,2318.})Box(Graphite,X-1,X+1,-578,-577,Z-2,Z+2);
            }
            Face(ShopPane,V(2284,-576,4135),V(2396,-576,4135),V(2396,-576,4253),V(2284,-576,4253),V::RightVector);
        }
        const V HirschFlags[]={{730,-506,4107.0},{5210,635,3965.0}};
        for(const V& Anchor:HirschFlags){
            Frame(Start,End);
            const V Pole=At(Anchor),To=TrackAxis*(Anchor.Y<0.?1.:-1.);
            Frame(Pole,Pole+To);
            Block(0,0,112,7,7,127);
            Block(0,1,137,37,10,52);
            if(!Render)continue;
            Rod(Zinc,V(0,0,-28),V(0,0,345),5.2,12);
            Rod(Graphite,V(0,0,-9),V(0,0,14),9,12);
            Rod(Alloy,V(0,0,14),V(0,0,18),9.6,12);
            Box(PowderSteel,-114,114,-9,9,235,331);
            Box(Zinc,-116,116,-12,12,331,334);
            Box(Graphite,-71,71,-6,6,343,372);
            for(double X:{-35.,35.})Box(Zinc,X-2,X+2,-4,4,333,345);
            Box(PowderSteel,-36,36,-9,9,87,188);
            for(double Side:{1.,-1.}){
                Frame(Pole,Pole+To*Side);
                // BERNMOBIL stop plan: C on the eastern kerb, B on the central island.
                // Show directions only. This is not a running timetable.
                Box(Graphite,-108,108,9,10,242,326);
                Box(Zinc,-104,104,10,10.5,293,294);
                Letter(Anchor.Y<0.?TEXT("Kante C"):TEXT("Kante B"),V(0,7,358),23,FColor::White);
                Letter(TEXT("Hirschengraben"),V(0,11,309),20,FColor(236,236,232));
                const TCHAR* Direction=Anchor.Y<0.?TEXT("9   Wankdorf Bhf"):TEXT("9   Wabern");
                if(Host->GetNetMode()==NM_Standalone)
                    Direction=Anchor.Y<0.?TEXT("9   Bahnhof"):TEXT("3   Bahnhof / Eigerplatz");
                Letter(Direction,V(0,11,270),Anchor.Y>0.?15.:21.,FColor(255,177,54));
                for(double Z:{241.,326.})Box(Lead,-112,112,9,12,Z,Z+1.5);
                Box(Canvas,-33,33,9,10,90,185);
                Box(Vermilion,-32,32,10,10.6,174,185);
                for(int J=0;J<11;++J){
                    const double Z=168.-J*6.8;
                    Box(J%3?Grey:RailBlue,-28,-18,10,10.55,Z-2.,Z);
                    Box(Grey,-13,28-4*(J%4),10,10.55,Z-1.2,Z);
                }
                for(double X:{-33.,33.})for(double Z:{90.,185.})
                    Rod(Alloy,V(X,10.,Z),V(X,11.,Z),.95,6);
                Face(ShopPane,V(-33,11.4,90),V(33,11.4,90),V(33,11.4,185),V(-33,11.4,185),V::RightVector);
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
