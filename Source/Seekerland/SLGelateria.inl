    // Laboratorio Marzili, Marzilistrasse 32. Replaces exactly the two
    // surveyed storefront faces; the upper wall and cellar stay closed.
    void Gelateria(FPalette& LocalPaint){
        Frame(V(-64909,43070,0),V(-64365,42121,0));
        Box(Stone,-481,1094,-570,0,-85,327);
        Box(Stone,-481,1094,-570,-553,327,601);
        for(double X:{-481.,1074.})Box(Stone,X,X+20,-554,0,327,601);
        Box(Stone,-481,1094,-570,5,600,620);
        Box(Stone,-481,1094,-31,2,620,1261);
        Face(Stone,V(0,0,1260),V(1094,0,1260),V(1094,0,1285),V(0,0,1261),V::RightVector);
        Box(Stone,-481,-413,-33,22,327,601);
        Box(Stone,31,1094,-6,16,327,370);
        for(double X:{31.,550.,1069.})Box(Stone,X,X+21,-6,16,370,600);
        for(double X:{301.,819.})Block(X,3,484,249,4,115);
        // Folded leaves, service case and back counter. Keep the crossing
        // between the two public display bays clear of display furniture.
        Block(-400,42,459,12,59,132);
        Block(11,42,459,19,59,132);
        Block(-4,-249,389,385,50,62);
        Block(283,-516,374,710,36,48);
        Block(1026,-267,416,46,215,90);
        Block(136,194,320,105,41,37);
        Box(Stone,1117,1482,16,163,96,244);
        Block(1210,370,254,15,15,44);
        Block(1450,370,402,8,8,198);
        Box(Stone,-441,40,0,82,218,327);
        Box(Stone,-441,40,82,116,218,311);
        // Three continuous granite risers with a rounded return into the lane.
        for(int J=0;J<=3;++J){
            const double D=250+34*J,H=295-19*J,R=102+J*34;
            Box(Stone,-356,1088,J?D-34:0,D,163,H);
            if(!J)Box(Stone,-458,-356,-24,148,212,H);
            auto Corner=[&](int I,double W){
                return V(-356-W*FMath::Cos(PI*I/20.),148+W*FMath::Sin(PI*I/20.),H);
            };
            for(int I=0;I<10;++I){
                const V A=Corner(I,R),B=Corner(I+1,R),Drop(0,0,105);
                Face(Stone,A,B,Corner(I+1,J?R-34:.1),Corner(I,J?R-34:.1),V::UpVector);
                Face(Stone,A,B,B-Drop,A-Drop,A-V(-356,148,H));
            }
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }
        // Local tints are private to this builder, including the rose case.
        if(Palette)LocalPaint=*Palette;
        Palette=&LocalPaint;
        auto* Stucco=Cast<UMaterialInterface>(FSoftObjectPath(TEXT("/Game/RestaurantScene/Materials/MI_WallPaint.MI_WallPaint")).ResolveObject());
        if(Stucco && CoatingReady(Stucco)){
            auto Tint=[&](int M,FLinearColor C){
                auto* Finish=UMaterialInstanceDynamic::Create(Stucco,Host);
                Finish->SetVectorParameterValue(TEXT("BaseColorMultiply"),C);
                Finish->SetScalarParameterValue(TEXT("DirtTransitionMaxOpacity"),.13f);
                LocalPaint.Swatches[M]=Finish;
            };
            Tint(PaintedPlaster,FLinearColor(1.18f,.63f,.46f));
            Tint(Hill,FLinearColor(1.18f,.21f,.38f));
        }
        auto Pane=[&](int M,double L,double R,double D,double B,double T){
            Face(M,V(L,D,B),V(R,D,B),V(R,D,T),V(L,D,T),V::RightVector);
        };
        for(int J=0;J<=3;++J){
            const double D=250+34*J,H=295-19*J;
            Box(ConcourseGranite,-356,1088,J?D-34:1,D+1,H-14,H+.65);
            Box(PolishedSill,-356,1088,D-5,D+2,H-4,H+.9);
        }
        for(int J=0;J<2;++J)Box(HonedLimestone,-441,40,J?82:0,83+34*J,303-J*16,327.7-J*16);
        // Large neutral floor slabs, frieze at the sill, blue and cream
        // lozenges echoing the tiles in the serving room.
        Box(ConcourseGranite,-460,1073,-552,0,326,327.5);
        for(int J=0;J<6;++J)for(int I=0;I<16;++I){
            const double X=-438+29*I,Y=-18-29*J;
            Face((I+J)%2?RailBlue:Graphite,V(X,Y,327.8),V(X+14,Y-14,327.8),V(X+28,Y,327.8),V(X+14,Y+14,327.8),V::UpVector);
            Face(Chalk,V(X+7,Y,328),V(X+14,Y-7,328),V(X+21,Y,328),V(X+14,Y+7,328),V::UpVector);
        }
        // Upper flats: eight bays, two projecting round-ended balconies per floor.
        PlasterSkin(PaintedPlaster,-481,1507,6,613,1261,612);
        Box(Chalk,-484,1510,-27,51,1249,1266);
        Rod(Zinc,V(-484,54,1260),V(1510,54,1260),5);
        for(int F=0;F<2;++F){
            for(int I=0;I<8;++I){
                const bool Balcony=I==2 || I==6;
                const double X=-357+I*248,Z=640+F*302,B=Balcony?Z+5:Z+55,T=Z+245;
                Pane(FactoryGlass,X-68,X+68,10,B,T);
                for(double U:{X-68,X,X+68})Box(PaleStone,U-3,U+3,8,18,B,T);
                Box(PaleStone,X-72,X+72,7,22,B-6,B);
                Box(PaleStone,X-72,X+72,7,20,T,T+6);
                const int Slats=(3*I+F)%6==2?14:(I+3*F)%4==1?7:2;
                for(int J=0;J<Slats;++J)Pane(BridgeSteel,X-65,X+65,20,T-6*J-5,T-6*J);
                if(!Balcony)continue;
                Box(CopperShade,X-83,X+83,9,28,T+7,T+19);
                Box(PaintedPlaster,X-109,X+109,2,135,Z-14,Z+66);
                Box(PolishedSill,X-109,X+109,2,136,Z+66,Z+70);
                for(double S:{-1.,1.}){
                    const double L=X+109*S;
                    Rod(PaintedPlaster,V(L,111,Z-14),V(L,111,Z+66),24,16);
                    Rod(Forged,V(L,11,Z+92),V(L,135,Z+92),1.9,5);
                }
                Rod(Forged,V(X-110,135,Z+92),V(X+110,135,Z+92),1.9,6);
                for(int J=-5;J<=5;++J)Rod(Forged,V(X+J*21,134,Z+69),V(X+J*21,134,Z+92),1.2,5);
                if(!F)for(int J=-1;J<=1;++J)
                    QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(X+J*55,79,Z+64),80.,66.*J,69.);
            }
        }
        Rod(Zinc,V(1094,22,208),V(1094,22,1260),5.5);
        Patina(TEXT("WaterStain_01"),V(1022,7,663),114,78,2,.2);
        Patina(TEXT("WaterStain_02"),V(-152,7,912),96,104,2,.13);
        // Open concertina doors on the left, two fixed display panes.
        Pane(Grey,-481,-413,24,295,600);Pane(Grey,32,1094,18,294,371);
        for(double X:{40.,560.,1080.})
            Box(BridgeSteel,X-13,X+14,-12,22,369,600);
        for(double X:{52.,572.}){
            for(double S:{-1.,1.})Face(ShopPane,V(X,6,370),V(X+497,6,370),
                V(X+497,6,596),V(X,6,596),V(0,S,0));
            Box(Zinc,X-3,X+502,-23,28,368,375);
        }
        for(double X:{-405.,-393.,-1.,12.,24.}){
            for(double S:{-1.,1.})Face(ShopPane,V(X,-10,372),V(X,96,372),V(X,96,594),V(X,-10,594),V(S,0,0));
            Box(BridgeSteel,X-3,X+3,-10,96,329,372);
            for(double Y:{-8.,95.})Box(BridgeSteel,X-3,X+3,Y-3,Y+3,330,599);
            Box(BridgeSteel,X-3,X+3,-8,96,590,599);
        }
        Rod(Brass,V(-383,81,408),V(-383,81,478),2.2);
        Box(PaleStone,-482,1092,0,62,596,616);
        for(int I=0;I<3;++I){
            const double L=-477+I*522;
            Box(BridgeSteel,L,L+514,22,55,570,578);
            Rod(RedMetal,V(L,55,572),V(L+514,55,572),6.5);
            for(int J=0;J<32;++J){
                const double X=L+16*J;
                Pane(RedMetal,X,X+16,56,558,572);
                for(int K=0;K<4;++K){
                    auto Edge=[&](int N){return V(X+4*N,56,559-4*FMath::Sin(PI*N/4.));};
                    const V A=Edge(K),B=Edge(K+1);
                    Face(RedMetal,A,B,V(B.X,56,560),V(A.X,56,560),V::RightVector);
                    Rod(Canvas,A,B,.65,4);
                }
            }
        }
        Letter(TEXT("GELATERIA DI BERNA"),V(-215,65,607),26,FColor(172,66,70));
        Letter(TEXT("32"),V(-449,26,498),22,FColor::White);
        Patina(TEXT("WaterStain_03"),V(883,19,336),171,63,2,.27);
        // Trough and returning handrails. Preserve an unobstructed stair
        // line down the centre of the entrance.
        Box(Concrete,31,241,153,235,295,351);
        Box(GraniteBase,37,235,159,229,351,354);
        for(int J=0;J<3;++J)QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
            V(68+J*68,194,350),81.,J*131.,73.);
        for(double X:{22.,250.}){
            Rod(Lead,V(X,137,295),V(X,137,377),2.4);
            Rod(Lead,V(X,137,377),V(X,250,377),2.4);
            Rod(Lead,V(X,250,377),V(X,355,319),2.4);
            Rod(Lead,V(X,349,235),V(X,349,322),2.4);
        }
        // Raised bed in front of the last pair of residential bays.
        PlasterSkin(WornPlaster,1097,1505,7,140,619,228);
        Box(GraniteBase,1115,1484,14,166,239,248);
        for(int J=0;J<5;++J)Herbs(1158+J*71,92,249,34,11+J);
        Rod(RedMetal,V(1210,370,210),V(1210,370,282),12,14);
        Rod(Zinc,V(1210,370,281),V(1210,370,292),15,14);
        Rod(Lead,V(1190,370,267),V(1230,370,267),7,14);
        Rod(BridgeSteel,V(1450,370,203),V(1450,370,729),6.5);
        Rod(Zinc,V(1450,370,729),V(1450,485,753),4);
        Box(PowderSteel,1433,1467,468,528,742,755);
        Box(Canvas,1436,1464,470,526,738,742);
        // Staff wall with an enamel border, narrow glass shelving, cups
        // and fixtures. The existing Fab props resolve asynchronously.
        Box(Chalk,-461,1075,-553,-548,327,600);
        Box(Chalk,-462,-458,-554,0,327,600);
        Box(Chalk,1068,1074,-554,0,327,600);
        Box(Canvas,-460,1070,-551,0,596,600);
        Box(WalnutSeat,-426,992,-550,-480,327,418);
        Box(HonedLimestone,-431,997,-551,-475,418,425);
        Pane(FactoryGlass,-433,1006,-546,430,502);
        Box(Glass,-414,984,-546,-509,440,443);
        for(int I=0;I<36;++I){
            const double X=-436+40*I;
            Face(Cap,V(X,-545,527),V(X+19,-545,544),V(X+38,-545,527),V(X+19,-545,510),V::RightVector);
            Face(Lime,V(X+7,-544,527),V(X+19,-544,538),V(X+31,-544,527),V(X+19,-544,516),V::RightVector);
        }
        for(double X:{-235.,24.,340.}){
            Box(WalnutSeat,X-66,X+66,-549,-537,497,580);
            Pane(Graphite,X-61,X+61,-535,502,575);
            Letter(X<0?TEXT("Sorbetti"):X<50?TEXT("Gelati"):TEXT("Caffe"),V(X,-533,559),16,FColor::White);
            for(int J=0;J<4;++J)Pane(Chalk,X-38,X+34-J%3*8,-533,511+9*J,512+9*J);
        }
        Box(WalnutSeat,983,1068,-482,-52,327,408);
        for(double Z:{408.,464.,520.})Box(HonedLimestone,976,1068,-482,-52,Z,Z+4);
        for(int I=0;I<12;++I){
            const double Y=-460+I*34;
            Rod(I%3?Canvas:Terracotta,V(1020,Y,524),V(1020,Y,552-I%4*3),9,14);
        }
        for(double X:{-187.,232.,696.}){
            Rod(Forged,V(X,-233,595),V(X,-233,545),1,5);
            Rod(Brass,V(X,-233,528),V(X,-233,547),15,16);
            Rod(Honey,V(X,-233,521),V(X,-233,530),12,16);
        }
        Glow(V(-55,-232,514),960,575,3440,2930);
        Glow(V(722,-234,504),650,495,3550,2490);
        const TCHAR* Cup=TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug");
        for(int I=0;I<8;++I)QuartierProp(Cup,V(461+36*I,-526,443),12.,22.*I,19.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(715,-507,425),22.,11.,29.);
        // Fluted stainless pans and peaked folds under a sloping glass hood.
        Box(Zinc,-389,381,-299,-199,327,402);
        Box(Hill,-386,378,-299,-197,343,391);
        for(double Z:{333.,337.,341.})Pane(Graphite,-382,374,-196,Z,Z+1);
        Box(DeepGlass,-386,378,-296,-204,400,403);
        for(double Y:{-298.,-205.})Box(Alloy,-389,381,Y-3,Y+3,401,407);
        for(int J=0;J<2;++J)for(int I=0;I<15;++I){
            const double X=-355+50*I,Y=-227-43*J;
            Box(Alloy,X-23,X+23,Y-19,Y+19,403,406);
            const int Flavours[]={Chalk,Hill,Oak,Lime,Thyme,Canvas,Amber};
            auto Swirl=[&](int N,double D){
                const double Height=408+7*FMath::Sin(PI*N/8.)+2.6*FMath::Cos(2.7*N+I);
                return V(X-21+5.25*N,Y+D,Height);
            };
            for(int K=0;K<8;++K)Face(Flavours[(I+4*J)%7],Swirl(K,-17),Swirl(K+1,-17),Swirl(K+1,17),Swirl(K,17),V::UpVector);
            if(J){
                Rod(Graphite,V(X,Y,406),V(X,Y-6,434),1.3,5);
                Box(Graphite,X-15,X+15,Y-7,Y-5,428,440);
                Pane(Canvas,X-11,X+10,Y-4,432,434);
            }
        }
        const V A(-389,-198,396),B(381,-198,396),D(0,-40,55);
        for(double S:{1.,-1.})Face(ShopPane,A,B,B+D,A+D,V(0,S,S));
        Box(Alloy,-389,381,-252,-236,450,453);
        for(double X:{-389.,-4.,381.})Rod(Zinc,V(X,-198,396),V(X,-238,451),2.2,6);
        Frame(V::ZeroVector,V::ForwardVector);
    }
