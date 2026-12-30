    // Tierparkweg 2. The 1937/38 restaurant after its 2025 refurbishment.
    // BFH's west and south views locate the shingled loggia, half-round
    // stair towers, blue striped valances and braced outer floor joists.
    void Tierparkhaus()
    {
        auto TerraceFrame=[&](){ Frame(V(-23151,142665,0),V(-20178,143667,0)); };
        TerraceFrame();
        const bool ShowGarden=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // The west flight rises from the car park into the existing setback.
        // Its bottom edges are buried in the measured 3.80-4.30 m terrain.
        for(int I=0;I<4;++I){
            const double X=-675.+42.*I,H=401.5+12.*I;
            Box(Stone,X,X+42.,-249.,113.,H-53.,H);
            if(ShowGarden)Box(GraniteBase,X-1.,X+41.8,-250.,114.,H-4.,H+.6);
        }
        Box(Stone,-507.,0.,-278.,114.,375.,437.5);
        Box(Stone,-521.,-435.,123.,369.,365.,483.);
        Box(Stone,-395.,3276.,0.,157.,709.,735.);
        Box(Stone,-395.,0.,-281.,0.,709.,735.);
        Box(Stone,3137.,3276.,-908.,0.,709.,735.);
        Block(-211.,-55.,571.,18.,18.,140.);
        for(double Y:{-70.,109.})Block(-555.,Y,459.,122.,2.5,51.);
        if(!ShowGarden)return;
        auto FlatSkin=[&](int Mat,double L,double R,double Y,double Z,double H){
            Face(Mat,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        // The offset and eaves heights are shared by the three glazed sides.
        auto Loggia=[&](int Bays){
            const double W=Span/Bays;
            Box(WalnutSeat,0.,Span,-12.,5.,706.,813.);
            for(int J=0;J<8;++J){
                const double Z=711.+12.6*J;
                FlatSkin(J%3?Oak:Lamella,0.,Span,6.,Z,Z+1.65);
            }
            Box(Zinc,-3.,Span+3.,-9.,11.,810.,816.);
            Box(Oak,-1.,Span+1.,-13.,10.,1082.,1122.);
            Box(Graphite,-3.,Span+3.,-17.,58.,1113.,1125.);
            Rod(Zinc,V(0,60,1123),V(Span,60,1123),4.5,8);
            for(int J=0;J<Bays;++J){
                const double L=J*W,R=L+W;
                Box(WalnutSeat,L-7.,L+7.,-12.,9.,813.,1090.);
                // Recessed glazing: clear lower pane, darker transom, red-brown wood.
                FlatSkin(ClearPane,L+5.,R-5.,-5.,816.,954.);
                FlatSkin(Glass,L+5.,R-5.,-5.,954.,1090.);
                Box(Oxblood,L+6.,R-6.,-7.,1.,949.,957.);
                for(double X:{L+8.,R-8.})Box(Oxblood,X-2.5,X+2.5,-9.,1.,815.,1087.);
                const double Depth=J%6==2?54.:24.;
                for(int K=0;K<20;++K)
                    FlatSkin(K%2?RailShade:Canvas,L+7.+K*(W-14.)/20.,L+7.+(K+1)*(W-14.)/20.,2.,1083.-Depth,1083.);
                Box(WalnutSeat,L-4.,L+4.,3.,55.,1101.,1114.);
            }
            Box(WalnutSeat,Span-7.,Span+7.,-12.,9.,813.,1090.);
        };
        auto EntryDoor=[&](double X,double Y,double Z){
            Box(Oak,X-100.,X+100.,Y-6.,Y+13.,Z-11.,Z+222.);
            for(double Side:{-1.,1.}){
                const double U=X+47.*Side;
                FlatSkin(DeepGlass,U-38.,U+38.,Y+14.,Z+24.,Z+210.);
                for(double D:{-19.,0.,19.})FlatSkin(Lamella,U+D-1.6,U+D+1.6,Y+15.,Z+24.,Z+210.);
                Box(Brass,X+Side*11.-2.,X+Side*11.+2.,Y+15.,Y+21.,Z+80.,Z+118.);
            }
            Box(Zinc,X-107.,X+107.,Y+1.,Y+29.,Z+221.,Z+226.);
        };
        // Masonry and timber on the 31.37 m southern wall. The gallery is
        // deep enough to see individual tablecloths behind the lower lights.
        PlasterSkin(AgedLime,0.,Span,4.,395.,710.,423.);
        Box(GraniteBase,0.,Span,-6.,7.,381.,465.);
        FlatSkin(DeepGlass,0.,Span,3.,732.,1126.);
        Box(Lamella,-2.,Span+2.,-7.,7.,1126.,1431.);
        for(int J=0;J<23;++J)FlatSkin(Oak,0.,Span,8.,1134.+J*12.8,1136.+J*12.8);
        Box(Lamella,-394.,3276.,-3.,157.,705.,710.);
        Box(Oak,-394.,3276.,128.,152.,684.,710.);
        for(int J=0;J<11;++J){
            const double X=J*285.;
            Box(AgedLime,X+1.,X+32.,-4.,29.,398.,703.);
            Box(WalnutSeat,X+6.,X+25.,20.,160.,675.,704.);
            Rod(Oak,V(X+16.,18.,596.),V(X+16.,131.,687.),11.5,6);
            if(J==5){
                EntryDoor(X+157.,6.,424.);
                continue;
            }
            Box(Oak,X+48.,X+270.,2.,15.,501.,681.);
            FlatSkin(J%3?Glass:DeepGlass,X+57.,X+261.,16.,509.,671.);
            for(int K=1;K<4;++K)FlatSkin(Oak,X+54.+K*51.,X+60.+K*51.,18.,510.,672.);
            FlatSkin(Lamella,X+57.,X+261.,19.,613.,620.);
            Box(Lamella,X+41.,X+277.,3.,32.,495.,504.);
            if(J%3==1)Patina(TEXT("WaterStain_01"),V(X+69.,5.,480.),87.,50.,2,.32);
        }
        for(int J=0;J<14;++J){
            const double X=-395.+(J+.5)*3671./14.;
            if(!J)continue;
            Box(WalnutSeat,X-5.,X+5.,12.,136.,1068.,1091.);
            Rod(Graphite,V(X,73.,1071.),V(X,73.,976.),1.5,5);
            Rod(LitShade,V(X,73.,976.),V(X,73.,954.),14.,14);
            Box(Canvas,X-57.,X+57.,40.,128.,805.,821.);
            for(double DX:{-31.,31.})Box(HonedLimestone,X+DX-12.,X+DX+12.,72.,91.,820.,824.);
            if(J==2 || J==7 || J==12){
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(X-10.,110.,821.),27.,J*27.,12.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X+36.,104.,821.),10.,J*43.);
            }
        }
        Frame(At(V(-395.,157.,0)),At(V(3276.,157.,0)));Loggia(14);
        TerraceFrame();
        Frame(At(V(3276.,157.,0)),At(V(3276.,-908.,0)));Loggia(4);
        TerraceFrame();
        for(double Y:{-167.,52.}){
            Box(Canvas,-350.,-270.,Y-64.,Y+64.,793.,824.);
            Rod(Forged,V(-318.,Y,1087.),V(-318.,Y,985.),1.6,6);
            Rod(LitShade,V(-318.,Y,985.),V(-318.,Y,963.),14.,14);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(-312.,Y-30.,824.),4.,23.,26.);
        }
        Frame(At(V(-395.,-281.,0)),At(V(-395.,157.,0)));Loggia(2);

        // Semicircular stair halls. Fit the curved finishes to the two radii
        // in the footprint, with a dirty splash band fading into limewash.
        TerraceFrame();
        for(int EastSide=0;EastSide<2;++EastSide){
            const V Centre=EastSide?V(3342.,-1150.,0.):V(-490.,-506.,0.);
            const double Radius=EastSide?247.:231.;
            const int N=EastSide?24:16;
            auto CurvePoint=[&](int K,double H,double Offset){
                const double A=(EastSide?-PI:.5*PI)+K*PI/16.;
                return Centre+V((Radius+Offset)*FMath::Cos(A),(Radius+Offset)*FMath::Sin(A),H);
            };
            for(int I=0;I<N;++I){
                auto Strip=[&](int Finish,double Z,double H,double D){
                    const V P=CurvePoint(I,Z,D),Q=CurvePoint(I+1,Z,D);
                    Face(Finish,P,Q,CurvePoint(I+1,H,D),CurvePoint(I,H,D),V(P.X-Centre.X,P.Y-Centre.Y,0.));
                };
                Strip(GraniteBase,353.,449.,3.);
                Strip(AgedLime,447.,530.,0.);
                auto& Dirt=Parts[AgedLime].Paint;
                for(int K=Dirt.Num()-4;K<Dirt.Num();++K){
                    if(Parts[AgedLime].P[K].Z<480.)Dirt[K].R=uint8(70+(I*13)%64);
                }
                Strip(AgedLime,530.,805.,0.);
                Strip(PolishedSill,798.,815.,6.);
                Strip(I%5?Glass:DeepGlass,813.,1077.,1.);
                Strip(Oxblood,933.,939.,3.);
                Strip(Lamella,1075.,1117.,3.);
                Strip(Zinc,1116.,1126.,6.);
                if(I%2==0)Rod(WalnutSeat,CurvePoint(I,811.,2.),CurvePoint(I,1081.,2.),7.,6);
                else Rod(Oxblood,CurvePoint(I,815.,3.),CurvePoint(I,1076.,3.),2.2,5);
            }
        }
        // Close the tangent returns at both ends of the western drum
        // and the short south-facing return on the east stair.
        for(double Y:{-275.,-737.,-903.}){
            const double L=Y<-850.?3270.:-492.,R=Y<-850.?3345.:-380.;
            const double Back=Y==-737.?Y:Y-12.,Front=Back+13.;
            Box(GraniteBase,L,R,Back,Front,358.,449.);
            Box(AgedLime,L,R,Back,Front,449.,808.);
            Box(Lamella,L,R,Back,Front,808.,1124.);
        }
        // Project the name tangent to the drum, clear of the stair approach.
        const V SignNormal(-.72,.694,0.);
        const V SignBase=V(-490.,-506.,0.)+SignNormal*234.;
        Frame(At(SignBase),At(SignBase+V(SignNormal.Y,-SignNormal.X,0.)*100.));
        Box(AgedLime,-89.,89.,-26.,1.,618.,687.);
        Letter(TEXT("RESTAURANT"),V(0.,2.,672.),15.,FColor(58,49,42));
        Letter(TEXT("Dählhölzli"),V(0.,3.,643.),31.,FColor(39,42,41));
        TerraceFrame();
        // Outside drainpipe and its bent rain head at the river corner.
        Rod(Zinc,V(3286.,169.,405.),V(3286.,169.,1076.),4.3,8);
        Rod(Zinc,V(3286.,169.,1076.),V(3286.,208.,1123.),4.3,8);
        for(double Z:{732.,916.,1056.})Box(Forged,3270.,3291.,158.,173.,Z,Z+4.);
        // Short service wall behind the west cylinder.
        Frame(At(V(-270.,-1150.,0)),At(V(-270.,-728.,0)));
        PlasterSkin(WornPlaster,0.,Span,5.,360.,717.,395.);
        Box(Lamella,0.,Span,-5.,6.,714.,1438.);
        for(int K=0;K<51;++K)FlatSkin(Oak,0.,Span,7.,724.+K*14.,726.+K*14.);
        for(double X:{145.,254.,363.})for(double H:{869.,1161.}){
            Box(Oak,X-40.,X+40.,4.,15.,H,H+174.);
            FlatSkin(DeepGlass,X-32.,X+32.,16.,H+8.,H+166.);
            FlatSkin(Oxblood,X-32.,X+32.,17.,H+91.,H+98.);
        }
        Patina(TEXT("WaterStain_01"),V(55.,6.,516.),100.,204.,2,.5);
        TerraceFrame();
        Frame(At(V(-384.,-730.,0)),At(V(-384.,-282.,0)));
        Box(Lamella,0.,Span,-5.,6.,1126.,1399.);
        for(int K=0;K<18;++K)FlatSkin(Oak,0.,Span,7.,1132.+K*14.,1134.+K*14.);
        TerraceFrame();
        Frame(At(V(3137.,0.,0)),At(V(3137.,-914.,0)));
        PlasterSkin(AgedLime,0.,Span,5.,386.,711.,416.);
        Box(GraniteBase,0.,Span,-7.,8.,391.,455.);
        Box(Lamella,0.,Span,-5.,6.,1126.,1432.);
        FlatSkin(DeepGlass,0.,Span,6.,733.,1124.);
        EntryDoor(727.,7.,424.);
        for(double X:{58.,335.,576.}){
            Rod(Oak,V(X,17.,607.),V(X,127.,690.),11.,6);
            Box(Oak,X-9.,X+9.,0.,144.,688.,708.);
        }
        TerraceFrame();
        // Four steps and twin handrails lead onto the entrance landing.
        for(double Y:{-70.,109.}){
            Rod(Forged,V(-673.,Y,492.),V(-506.,Y,532.),2.6,7);
            Rod(Forged,V(-506.,Y,532.),V(-427.,Y,532.),2.6,7);
            for(double X:{-662.,-515.,-430.})
                Rod(Forged,V(X,Y,391.),V(X,Y,532.+FMath::Min(0.,X+506.)*.2395),2.3,7);
        }
        Box(HonedLimestone,-507.,0.,-278.,114.,435.,438.5);
        Box(AgedLime,-229.,-193.,-73.,-37.,436.,701.);
        for(double Side:{-1.,1.}){
            Rod(Oak,V(-211.,-55.,612.),V(-211.+Side*104.,-55.,695.),11.,6);
            Rod(Oak,V(-211.,-55.,612.),V(-211.,-55.+Side*105.,695.),11.,6);
        }
        Box(Lamella,-393.,-3.,-277.,0.,705.,710.);
        for(int I=0;I<8;++I){
            const double Y=-249.+I*55.;
            Box(Lamella,-395.,-3.,Y-5.,Y+5.,685.,706.);
        }
        PlasterSkin(PaintedPlaster,-384.,0.,-278.,408.,706.,442.);
        Box(Lamella,-381.,-3.,-286.,-277.,738.,1124.);
        EntryDoor(-127.,-277.,438.);
        Frame(At(V(-3.,-283.,0)),At(V(-3.,0.,0)));
        PlasterSkin(PaintedPlaster,0.,Span,4.,411.,706.,442.);
        Box(SbbBlue,231.,260.,5.,10.,593.,622.);
        Letter(TEXT("2"),V(245.,11.,607.),23.,FColor::White);
        // Return to street-facing orientation for the freestanding menu.
        TerraceFrame();
        Frame(At(V(-521.,123.,0)),At(V(-521.,369.,0)));
        Box(GraniteBase,0.,Span,-85.,2.,357.,483.);
        Box(CutStone,-4.,Span+4.,-91.,6.,482.,489.);
        Box(Graphite,19.,143.,-48.,-38.,488.,589.);
        Box(Zinc,21.,141.,-38.,-36.,490.,587.);
        Box(Canvas,25.,137.,-36.,-34.,495.,583.);
        Letter(TEXT("Tageskarte"),V(81.,-33.,570.),12.,FColor(36,44,48));
        for(int I=0;I<7;++I){
            const double Z=502.+8.*I;
            FlatSkin(I%3?Grey:Lead,33.,91.+I%3*7.,-33.,Z,Z+1.75);
            FlatSkin(Grey,112.,128.,-33.,Z,Z+1.75);
        }
        Patina(TEXT("WaterStain_01"),V(149.,3.,439.),99.,74.,3,.43);
        Herbs(196.,-33.,489.,36.,71);
        for(double X:{75.,165.})
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(X,46.,386.),62.,X,54.);
    }
