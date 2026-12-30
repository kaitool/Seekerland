    // Dorfstrasse 22/24, Wabern. Keep the surveyed walls and hipped roof.
    // Public frontage and garden references: Heitere Fahne, Bern Welcome and Pfarrblatt.
    void HeitereFahne(){
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V A(-37211,196476,0),B(-36618,195301,0),C(-38460,194351,0);
        const V Up=V::UpVector,Front=V::RightVector;
        constexpr double Deck=5965.;
        Frame(B,C);
        // The surveyed terrace has a buried slab and a 60 cm hollow against the annex.
        // One continuous landing, with the street-side entrance left open.
        Block(655,735,Deck-65.,735,735,65);
        Block(550,985,Deck+177.,76,76,177);
        Block(-70,1110,Deck+45,10,360,45);
        Block(655,1460,Deck+45,735,10,45);
        Block(1450,730,6062,80,730,202);
        Block(1052,1193,Deck+154,6,6,154);
        const V Tables[]={{182,273,Deck},{678,257,Deck},{164,1090,Deck},{865,1112,Deck}};
        for(V P:Tables)Block(P.X,P.Y,Deck+34.,47.,72.,34.);
        if(!Draw)return;
        Frame(A,B);
        auto Shutter=[&](double X,double Z,int Style){
            QuartierWindow(X,12,Z,132,165,3,Style);
            for(double S:{-1.,1.}){
                const double U=X+S*105.;
                Box(Oxblood,U-31,U+31,10,21,Z,Z+165);
                for(int K=0;K<18;++K){
                    const double H=Z+8.+8.55*K;
                    Face(RedCedar,V(U-26,25,H),V(U+26,25,H),V(U+26,21,H+7),V(U-26,21,H+7),Front);
                }
                for(double H:{Z+18.,Z+144.})Box(Forged,U-18,U+18,25,26,H,H+3);
            }
        };
        auto Round=[&](double X,double W,double Z,double H,double R,bool Door){
            const int Pane=Door?WalnutSeat:DeepGlass;
            const double Head=Z+H;
            auto Arc=[&](double T,double Extra,double Y){
                return V(X+(W+Extra)*FMath::Sin(T),Y,Head+(R+Extra)*FMath::Cos(T));
            };
            Box(Pane,X-W,X+W,11,16,Z,Head);
            for(int K=0;K<16;++K){
                const double T=PI*(K-8)/16.,Q=T+PI/16.;
                const V P=Arc(T,0,16),L=Arc(Q,0,16);
                Face(DeepGlass,P,L,V(L.X,16,Head),V(P.X,16,Head),Front);
                Face(Canvas,Arc(T,0,25),Arc(Q,0,25),Arc(Q,7,25),Arc(T,7,25),Front);
                Face(PaleStone,Arc(T,7,25),Arc(Q,7,25),Arc(Q,14,25),Arc(T,14,25),Front);
                Face(Concrete,Arc(T,14,25),Arc(Q,14,25),Arc(Q,14,7),Arc(T,14,7),Up);
            }
            const int Bars=Door?3:7;
            for(int K=-Bars;K<=Bars;++K){
                const double U=X+W*K/Bars;
                const double Top=Head+R*FMath::Sqrt(FMath::Max(0.,1.-double(K*K)/(Bars*Bars)));
                if(K%2==0 && FMath::Abs(K)<Bars)
                    Box(Canvas,U-1.8,U+1.8,16,21,Door?Head:Z,Top);
                else if(FMath::Abs(K)<Bars)Box(Canvas,U-1,U+1,16,20,Head,Top);
                else Box(PaleStone,U-6,U+6,11,26,Z-5,Head+2);
            }
            Box(Canvas,X-W,X+W,16,24,Head-3,Head+4);
            Box(Canvas,X-W*.88,X+W*.88,16,21,Head+R*.44,Head+R*.44+3.);
            if(Door){
                for(double S:{-1.,1.}){
                    const double U=X+27*S;
                    Box(LitShade,U-20,U+20,16,19,Z+94.,Head-9.);
                    Box(Oak,U-19,U+19,16,20,Z+12.,Z+76.);
                    Rod(Brass,V(X+S*7,26,Z+83),V(X+S*7,26,Z+114),2.);
                    for(double Hinge:{83.,114.})Rod(Brass,V(X+S*7,14,Z+Hinge),V(X+S*7,26,Z+Hinge),2.);
                }
            }else{
                Box(PolishedSill,X-W-12,X+W+12,3,36,Z-9,Z);
                Box(ShopPane,X-W+6,X+W-6,21.5,22,Z+3,Head-5);
            }
        };
        auto Skin=[&](double W){
            Box(WornPlaster,0,W,-6,9,5892,6245);
            Box(AgedLime,0,W,-6,10,6245,6565);
            Box(CutStone,0,W,8,17,5870,5974);
            Box(Oxblood,0,W,7,16,6241,6246);
            Box(WornWood,-8,W+8,5,86,6544,6554);
            Box(Oxblood,-9,W+9,83,96,6541,6562);
            Rod(Zinc,V(-7,97,6554),V(W+7,97,6554),5.);
            for(double U=34;U<W;U+=73)Box(WalnutSeat,U-4,U+4,10,85,6537,6545);
        };
        Skin(1316);
        Shutter(283,6300,2);Shutter(1018,6300,4);
        Round(286,143,6003,151,57,false);
        Round(1010,142,6003,151,57,false);
        Round(648,57,5950,192,55,true);
        Box(CutStone,563,733,13,95,5915,5951);
        for(double S:{-1.,1.}){
            const V L(648,15,6283),P(648+S*123.,15,6197);
            Face(Ridge,P,L,L+Front*146,P+Front*146,Up);
            Face(WornWood,P-Up*5.,L-Up*5.,L+Front*146-Up*5.,P+Front*146-Up*5.,-Up);
            Rod(RedCedar,P+Front*146,L+Front*146,7.);
            Rod(Oak,P-Front*5.-Up*61.,P+Front*95.,4.);
        }
        Rod(Forged,V(447,7,6488),V(447,186,6488),3.);
        Rod(Forged,V(447,11,6402),V(447,148,6488),2.);
        for(double D:{64.,159.})Rod(Lead,V(447,D,6488),V(447,D,6430),2.);
        Box(Graphite,441,453,52,171,6342,6431);
        for(double S:{-1.,1.}){
            Rod(Brass,V(447+S*6,111,6387),V(447+S*8,111,6387),27,18);
            Rod(Oxblood,V(447+S*8,111,6387),V(447+S*9,111,6387),22,18);
        }
        Letter(TEXT("HEITERE"),V(1010,15,6268),31,FColor(37,38,38));
        Letter(TEXT("24"),V(1270,13,6210),19,FColor(38,36,33));
        // Distinctive house-shaped event cabinet and flag, above the damp line.
        Box(WalnutSeat,1189,1291,10,28,6027,6122);
        Face(WalnutSeat,V(1189,28,6122),V(1291,28,6122),V(1241,28,6171),V(1239,28,6171),Front);
        for(double S:{-1.,1.}){
            Rod(RedMetal,V(1240+S*51.,29,6027),V(1240+S*51.,29,6122),3.);
            Rod(RedMetal,V(1240+S*51.,29,6122),V(1240,29,6172),3.);
        }
        Rod(RedMetal,V(1190,30,6121),V(1178,30,6227),3.);
        Face(Vermilion,V(1178,30,6227),V(1306,30,6234),V(1305,30,6233),V(1183,30,6193),Front);
        for(int J=0;J<8;++J){
            const double U=1198.+(J%4)*21.,Z=6047.+(J/4)*34.;
            Box(J%3?Canvas:OchreBrick,U,U+17,28,29,Z,Z+25);
            Box(J%2?Oxblood:RailBlue,U,U+17,29,30,Z+17,Z+23);
        }
        Rod(Zinc,V(1309,21,5940),V(1309,21,6488),5.);
        Rod(Zinc,V(1309,21,6488),V(1309,97,6554),5.);
        Patina(TEXT("WaterStain_02"),V(67,9,6065),87,147,1,.35);
        Box(WornPlaster,-1058,0,-7,8,5950,6223);
        Box(RedCedar,-1058,0,5,31,6196,6228);
        Round(-889,101,5984,159,48,true);
        Box(Oak,-892,-886,20,25,5984,6142);
        Box(WornWood,-1046,-739,10,148,6197,6212);
        for(double X:{-1028.,-754.})Box(CutStone,X-11,X+11,115,137,5950,6197);
        for(double X:{-560.,-217.}){
            QuartierWindow(X,9,6045,174,131,4,2);
            for(int J=-4;J<=4;++J)Rod(Forged,V(X+J*18.,27,6044),V(X+J*18.,27,6179),1.35,5);
            for(double Z:{6060.,6164.})Box(Forged,X-91,X+91,26,29,Z,Z+3.);
        }
        // Dormer cheek walls die into the existing hip plane.
        Box(AgedLime,564,748,-341,-95,6714,6877);
        QuartierWindow(656,-92,6751,104,102,2,7);
        Face(Oak,V(564,-95,6877),V(748,-95,6877),V(657,-95,6961),V(655,-95,6961),Front);
        for(double S:{-1.,1.}){
            const V RidgeEnd(656,-66,6965),Lip=RidgeEnd+V(S*114.,0,-99);
            Face(Ridge,Lip,RidgeEnd,RidgeEnd-Front*352.,Lip-Front*352.,Up);
            Rod(RedCedar,Lip,RidgeEnd,6.);
        }
        Cycle(-440,65,Oxblood,5973.59,-8.7);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(90,187,5956),126,134,82);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(1070,212,5917),95,21,66);
        Frame(B,C);
        Skin(2072);
        for(int J=0;J<4;++J){
            const double X=213.+J*452.;
            Shutter(X,6304,2+3*J);
            if(J<3)Shutter(X,6013,8+J);
        }
        Box(Graphite,240,528,29,37,6188,6272);
        Letter(TEXT("HEITERE"),V(384,39,6246),29,FColor(251,223,160));
        Letter(TEXT("FAHNE"),V(384,39,6214),27,FColor(251,223,160));
        Box(GraniteBase,-80,1390,0,1470,5840,Deck-4.);
        Box(ConcourseGranite,-80,1390,0,1470,Deck-4.,Deck);
        for(int J=0;J<2;++J){
            const double L=J?1450.:710.;
            auto Rail=[&](double U,double Z){return V(-70.+(J?U:0.),1460.-(J?0.:U),Deck+Z);};
            for(double U=0;U<L;U+=44.)Rod(CutStone,Rail(U,0),Rail(U,87),7.,6);
            Rod(GraniteBase,Rail(0,86),Rail(L,86),11.,6);
            Rod(PaleStone,Rail(0,94),Rail(L,94),7.,6);
        }
        Box(WalnutSeat,1370,1530,0,1460,5860,6264);
        for(double X:{1052.,1368.})Rod(Oak,V(X,1193,Deck),V(X,1193,6270),6.);
        Box(WornWood,1040,1530,6,1208,6264,6279);
        Box(RedCedar,1037,1049,6,1208,6255,6281);
        for(int J=0;J<4;++J){
            const double X=Tables[J].X,Y=Tables[J].Y;
            Box(J==1?RedCedar:RedMetal,X-54,X+54,Y-34,Y+34,Deck+73,Deck+77);
            for(double S:{-1.,1.}){
                for(double D:{-1.,1.}){
                    Rod(Forged,V(X+S*40,Y+D*24,Deck),V(X+S*40,Y-D*24,Deck+74),1.8,6);
                    Rod(Forged,V(X+D*20,Y+S*38,Deck),V(X+D*20,Y+S*88,Deck+82),1.4,6);
                    Rod(Forged,V(X+D*20,Y+S*83,Deck),V(X+D*20,Y+S*42,Deck+45),1.4,6);
                }
                Box(WalnutSeat,X-21,X+21,Y+S*61-19,Y+S*61+19,Deck+43,Deck+46);
                for(double H:{64.,74.})Box(J%2?RedMetal:WalnutSeat,X-22,X+22,Y+S*83-4,Y+S*83+4,Deck+H,Deck+H+7);
            }
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X+22,Y+9,Deck+77),11,84.*J,17);
            if(J%2)QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(X-26,Y,Deck+77),31,27.,15);
        }
        // The little striped maritime beacon is the garden's centrepiece.
        const V Hub(550,985,Deck);
        auto Ring=[&](int J,double Radius,double Z){
            const double T=2.*PI*J/20.;
            return Hub+V(Radius*FMath::Cos(T),Radius*FMath::Sin(T),Z);
        };
        auto Stripe=[&](int J,int K){
            const double H=K*43.75+58.*FMath::Sin(K*PI/8.)*FMath::Cos(J*PI/10.+.3);
            return Ring(J,102.-H*.075,H);
        };
        for(int J=0;J<20;++J){
            const V Radial=Ring(J,1,0)-Hub;
            for(int K=0;K<8;++K)Face(K%2?Vermilion:Canvas,Stripe(J,K),Stripe(J+1,K),Stripe(J+1,K+1),Stripe(J,K+1),Radial);
            Face(Graphite,Ring(J,95,348),Ring(J+1,95,348),Ring(J+1,95,357),Ring(J,95,357),Radial);
            Face(Forged,Ring(J,95,357),Ring(J+1,95,357),Ring(J+1,63,357),Ring(J,63,357),Up);
            Rod(Lead,Ring(J,93,379),Ring(J+1,93,379),2.,5);
            if(J%2==0){
                Rod(Zinc,Ring(J,93,356),Ring(J,93,379),1.5,5);
                Rod(Graphite,Ring(J,57,355),Ring(J,57,467),3.,6);
            }
            Face(Ridge,Ring(J,78,465),Ring(J+1,78,465),Ring(J+1,7,524),Ring(J,7,524),Up);
        }
        // Small painted plank door following the taper of the tower.
        auto Hatch=[&](double X,double Z){
            const double R=102.-Z*.075;
            return Hub+V(-FMath::Sqrt(R*R-X*X)-3.,X,Z);
        };
        for(int K=0;K<10;++K){
            const double L=-39.+K*7.8,R=L+7.8;
            auto ArchHeight=[](double X){return 109.+FMath::Sqrt(FMath::Max(0.,1521.-X*X));};
            const V H=Hatch(L,ArchHeight(L)),I=Hatch(R,ArchHeight(R));
            Face(K%3?WalnutSeat:Oak,Hatch(L,0),Hatch(R,0),I,H,-V::ForwardVector);
            Rod(Canvas,H,I,3.7,6);
        }
        for(double S:{-39.,39.})Rod(Canvas,Hatch(S,0),Hatch(S,109),4.,6);
        Rod(Brass,Hatch(27,74),Hatch(27,74)-V(5,0,0),4.,14);
        Rod(Forged,Hub+Up*350.,Hub+Up*358.,79.,20);
        Rod(Zinc,Hub+Up*356.,Hub+Up*458.,6.);
        Rod(Linen,Hub+Up*392.,Hub+Up*438.,26.,16);
        Rod(Lead,Hub+Up*518.,Hub+Up*552.,6.,14);
        Glow(Hub+Up*411.,220.f,387.f,2620.f);
        // Festoon lights attach to masonry and posts, rising clear of the routes.
        for(V End:{V(109,17,6450),V(893,17,6448),V(1345,1184,6376),V(-65,1451,6404)}){
            if(End.Y>100.)Rod(Forged,V(End.X,End.Y,Deck),End,3.5);
            auto Cord=[&](double T){return FMath::Lerp(Hub+Up*531.,End,T)-Up*(288.*T*(1.-T));};
            for(int J=0;J<9;++J){
                const V Tip=Cord(J/9.);
                Rod(Graphite,Tip,Cord((J+1)/9.),.86,4);
                if(J)Rod(J%4?Linen:Amber,Tip-Up*5.,Tip-Up*13.,4.,6);
            }
        }
        for(double X:{45.,381.,718.,1181.}){
            Box(WornWood,X-39,X+39,1368,1414,Deck,Deck+45);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_04.flower_01_04"),V(X,1391,Deck+42),52,X*2.1,73);
        }
    }
