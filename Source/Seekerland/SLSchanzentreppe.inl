// Schanzenstrasse at Stadtbachstrasse. East end of the court between
// StadtbachCourt() and the Welle. Retain the survey mesh and the two mature
// trees. Steps fit swissSURFACE3D's break of slope; rail design is approximate.
#if defined(SL_SCHANZEN_COURTS)
            Segment(FVector(-122148,-28270,0),FVector(-117702,-29620,0),721);
            Segment(FVector(-114856,-28137,0),FVector(-116610,-34450,0),722);
#elif defined(SL_SCHANZEN_PAVING)
            if(Mode==721){
                Paint(6,0,Len,0,748);
                Paint(6,0,1510,-136,0);
                Paint(6,3010,Len,-74,0);
                Paint(11,3050,Len,-264,-74);
                Paint(7,0,Len,748,765);
                Paint(11,0,Len,765,1015);
                continue;
            }
            if(Mode==722){
                Paint(12,1160,5230,-866,-544);
                Paint(8,1160,5230,-570,-544);
                Paint(12,1430,1770,-988,-866);
                Paint(11,1770,5140,-1121,-866);
                Paint(1,1160,5230,-574,-571);
                continue;
            }
#elif defined(SL_QUARTIER_TRIM)
            if(Site.X> -122380. && Site.X< -116400. && Site.Y> -33000. && Site.Y< -28000.){
                const FVector TerraceAxis=FVector(1433,-435,0).GetSafeNormal2D();
                const FVector Q=Site-FVector(-120703,-28709,0);
                const double Cx=FVector::DotProduct(Q,TerraceAxis),Cy=Q.Y*TerraceAxis.X-Q.X*TerraceAxis.Y;
                if(FMath::Abs(FVector::DotProduct(TerraceAxis,N))<.035 &&
                   ((Cx> -1550. && Cx<3050. && FMath::Abs(Cy+278.)<8.) ||
                    (Cx>0. && Cx<1500. && FMath::Abs(Cy)<34.) ||
                    (Cx>3095. && Cx<4300. && FMath::Abs(Cy+346.)<7.)))continue;
                const FVector East=FVector(-523,-1910,0).GetSafeNormal2D();
                const FVector E0=Site-FVector(-116797,-30909,0);
                const double Ex=FVector::DotProduct(E0,East),Ey=E0.Y*East.X-E0.X*East.Y;
                if(FMath::Abs(FVector::DotProduct(East,N))<.04 &&
                   ((Ex>0. && Ex<1982. && FMath::Abs(Ey)<6.) ||
                    (Ex> -630. && Ex< -38. && FMath::Abs(Ey+74.)<13.)))continue;
            }
#else
    void Schanzentreppe(){
        Frame(V(-120703,-28709,0),V(-119270,-29144,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto OffsetY=[](double X){return FMath::Clamp((X-4060.)*.33,0.,76.);};
        auto Tread=[&](double L,double R,double H,bool Landing){
            const V A(L,390.+OffsetY(L),H),B(R,390.+OffsetY(R),H);
            const V Width(0,258,0),D(0,0,141),Up=V::UpVector;
            Face(Stone,A,B,B+Width,A+Width,Up);
            for(double S:{0.,1.}){
                const V P=A+S*Width,Q=B+S*Width;
                Face(Stone,P,Q,Q-D,P-D,S>0.?V::RightVector:-V::RightVector);
                const V Edge=S>0.?V::RightVector:-V::RightVector;
                Face(Stone,P,Q,Q+Up*15.,P+Up*15.,Edge);
                Face(Stone,P,Q,Q+Up*15.,P+Up*15.,-Edge);
                if(!Draw)continue;
                const V W=Edge*9.,U=Up*15.;
                Face(GraniteBase,P+W,Q+W,Q+U+W,P+U+W,Edge);
                Face(PolishedSill,P+W+U,P-W+U,Q-W+U,Q+W+U,Up);
            }
            for(const V& P:{A,B})
                Face(Stone,P,P+Width,P+Width-D,P-D,P.X==L?-V::ForwardVector:V::ForwardVector);
            Bench(At(V(2725,670,5709)),1.,-Along*100.);
        Frame(V(-120703,-28709,0),V(-119270,-29144,0));
        for(double X:{1570.,3020.})Block(X,746,X<2000?5903.:5863.,6,6,167);
        if(!Draw)return;
            const V E(0,0,.48);
            Face(Landing?ConcourseGranite:CutStone,A+E,B+E,B+Width+E,A+Width+E,Up);
            const V F=B+V(.6,0,.63);
            Face(PolishedSill,F,F+Width,F+Width-5.*Up,F-5.*Up,V::ForwardVector);
            const V K=F-V(5,0,0);
            Face(Landing?Chalk:Graphite,K,K+Width,F+Width,F,Up);
        };
        Tread(3136,3500,5725,true);
        Box(Stone,3072,3136,518,648,5663,5708.5);
        for(int I=0;I<8;++I)Tread(3500.+38*I,3538.+38*I,5708.5-16.5*I,false);
        Tread(3804,3990,5593,true);
        for(int I=0;I<12;++I)Tread(3990.+42*I,4032.+42*I,5576.5-16.5*I,false);
        // A chamfered turn below the landing skirts the tree at (-116400,-29600).
        for(double Y:{390.,648.}){
            const V PostsHere[]={{3330,Y,5725},{3493,Y,5725},{3645,Y,5659},{3797,Y,5593},
                {3984,Y,5593},{4059,Y,5560},{4189,Y+42.57,5510.5},{4282,Y+73.26,5477.5},
                {4388,Y+76,5428},{4493,Y+76,5395}};
            V Last=V::ZeroVector;
            for(int I=0;I<int(UE_ARRAY_COUNT(PostsHere));++I){
                const V P=PostsHere[I],Top=P+V(0,0,97);
                if(Draw){
                    Rod(Zinc,P+V(0,0,13),Top,2.7);
                    Rod(Lead,P+V(0,0,14),P+V(0,0,17),6.5,14);
                }
                if(I){
                    const V Mid=(Last+Top)*.5;
                    Block(Mid.X,Mid.Y,Mid.Z-46.,V::Dist2D(Last,Top)*.5+1.,3.,46.,(Top-Last).GetSafeNormal2D());
                    if(Draw){
                        Rod(Alloy,Last,Top,3.3);
                        Rod(Zinc,Last-V(0,0,39),Top-V(0,0,39),1.8);
                    }
                }
                Last=Top;
            }
        }
        if(!Draw)return;
        // The hand-modelled entrance is retained. Extend its stepped string
        // courses with an ochre-grey masonry return and the white cellar plinth.
        auto Pane=[&](double X,double Y,double Z,int Row,int Style){
            const double W=Row==3?47.:63.;
            const double Rise=Row==0?61.:Row==1?24.:0.;
            const double H=Z+(Row==0?215.:Row==3?85.:209.);
            auto Front=[&](int Id,double L,double R,double D,double B,double T){
                Face(Id,V(L,Y+D,B),V(R,Y+D,B),V(R,Y+D,T),V(L,Y+D,T),V::RightVector);
            };
            Front(Recess,X-W-6,X+W+6,3,Z-4,H);
            const int Tint=(Style+Row)%4?DeepGlass:Glass;
            Front(Tint,X-W,X+W,5,Z,H);
            for(double S:{-1.,1.}){
                const double U=X+S*(W+7.);
                Box(WarmAshlar,U-8,U+8,Y,Y+17,Z-4,H+3);
                Box(Canvas,X+S*(W-2.)-2,X+S*(W-2.)+2,Y+5,Y+9,Z,H);
            }
            Box(PolishedSill,X-W-23,X+W+23,Y,Y+30,Z-13,Z+1);
            if(!Rise)Box(CutStone,X-W-17,X+W+17,Y,Y+17,H,H+10);
            else for(int I=0;I<12;++I){
                auto ArchP=[&](int K,double R){
                    const double A=PI*K/12.;
                    return V(X+(W+R)*FMath::Cos(A),Y+14,H+(Rise+R)*FMath::Sin(A));
                };
                const V A=ArchP(I,0.),B=ArchP(I+1,0.);
                Face(Tint,V(A.X,Y+5,H-1),V(B.X,Y+5,H-1),B-V(0,9,0),A-V(0,9,0),V::RightVector);
                Face(I%5?WarmAshlar:CutStone,A,B,ArchP(I+1,17.),ArchP(I,17.),V::RightVector);
                Rod(Canvas,A,B,2.8,5);
                if(I>0 && !(I%3))Rod(Canvas,V(X,Y+9,H),A,1.7,5);
            }
            if(Row==3){
                for(int I=-5;I<=5;++I)Front(Forged,X+8*I-1,X+8*I+1,11,Z,H);
                Front(Forged,X-W,X+W,12,Z+41,Z+45);
            }else{
                for(int I=-1;I<=1;++I)Front(Canvas,X+I*31-1.9,X+I*31+1.9,9,Z,H);
                for(int I=1;I<=4;++I)Front(Chalk,X-W,X+W,10,Z+(H-Z)*I*.25-3,Z+(H-Z)*I*.25);
            }
            ++Windows;
        };
        auto Wing=[&](double W,double Y,double Base,bool Low,int CountX){
            const double Eaves=Low?6777.:7287.;
            Box(WarmAshlar,0,W,Y-14,Y,Base,Eaves);
            Box(HonedLimestone,0,W,Y,Y+2,Base,5948);
            Box(CutStone,0,W,Y+1,Y+23,5938,5957);
            Box(PaleStone,0,W,Y,Y+24,6350,6367);
            for(int J=0;J<8;++J)Box(GraniteBase,0,W,Y,Y+1.2,5980.+J*46,5981.+J*46);
            for(int I=0;I<CountX;++I){
                const double X=(I+.5)*W/CountX;
                Pane(X,Y+2,5818,3,I);
                Pane(X,Y,6010,0,I);
                Pane(X,Y,6440,1,I);
                if(!Low)Pane(X,Y,6905,2,I);
                if(I%2==0)Patina(TEXT("SillDrip_02"),V(X,Y,6402),89,44,1,.32);
                if(I>0)Patina(TEXT("RisingDamp_01"),V(I*W/CountX,Y+2,5815),82,171,1,.28);
            }
            for(double X:{13.,W-13.})for(int I=0;I<12;++I){
                const double Z=5948.+(Eaves-5948.)*I/12.;
                Box(CutStone,X-12,X+12,Y,Y+13,Z,Z+(Eaves-5948.)/12.-1.8);
            }
            Box(CutStone,-11,W+11,Y-6,Y+34,Eaves-33,Eaves-15);
            Box(WarmAshlar,-17,W+17,Y-17,Y+64,Eaves-14,Eaves);
            Box(Zinc,-20,W+20,Y-21,Y+72,Eaves,Eaves+6);
            Rod(Lead,V(-18,Y+68,Eaves+8),V(W+18,Y+68,Eaves+8),7.);
        };
        Frame(V(-117833,-29942,0),V(-116696,-30287,0));
        Wing(Span,8,5430,true,4);
        Box(CutStone,0,Span,-605,-549,7196,7240);
        Box(Zinc,0,Span,-605,-511,7240,7264);
        Rod(Lead,V(0,-515,7280),V(Span,-515,7280),14.);
        const V Pipe[]={{34,83,7280},{34,81,7264},{34,46,7240},{34,35,7219},
                        {34,35,6868},{34,55,6832},{34,101,6816},{34,101,6780}};
        // Shortened eaves above the lower extension, with elbows at the joint.
        for(int I=1;I<8;++I)Rod(Forged,Pipe[I-1]-V(0,598,0),Pipe[I]-V(0,598,0),6.);
        Rod(Forged,V(31,29,5650),V(31,29,6780),6.);
        for(int I=0;I<4;++I)Rod(Zinc,V(31,29,5812.+I*257.),V(31,29,5816.+I*257.),8.);
        Frame(V(-116797,-30909,0),V(-117320,-32819,0));
        Wing(Span,7,5442,false,6);
        for(double X:{41.,Span-41.}){
            Rod(Forged,V(X,28,5490),V(X,28,7214),6.);
            Rod(Forged,V(X,28,7214),V(X,75,7276),6.);
            for(int I=0;I<8;++I)Rod(Zinc,V(X,28,5540.+I*223),V(X,28,5545.+I*223),7.8);
        }
        Frame(V(-116696,-30287,0),V(-116867,-30851,0));
        Wing(Span,5,5411,true,2);
        Frame(V(-120703,-28709,0),V(-119270,-29144,0));
        // Small hipped dormer cheeks on the two surveyed roof slopes.
        for(double X:{-921.,-626.,-331.,1828.,2123.,2418.}){
            Box(CutStone,X-81,X+81,-522,-240,7295,7493);
            Box(PolishedSill,X-84,X+84,-275,-219,7317,7332);
            Box(Glass,X-48,X+48,-241,-237,7334,7478);
            for(int I=-1;I<=1;++I)Box(Linen,X+48*I-3,X+48*I+3,-238,-231,7335,7481);
            for(int I=0;I<4;++I)Box(Linen,X-49,X+49,-238,-230,7336+47*I,7340+47*I);
            for(double S:{-1.,1.}){
                const V A(X+95*S,-216,7493),B(X,-216,7543);
                Face(Ridge,A,B,B-V(0,376,0),A-V(0,376,0),V::UpVector);
                Face(PaleStone,A,B,V(X,-216,7492),V(X+95*S,-216,7491),V::RightVector);
                Rod(Zinc,A,B,5.5);
            }
        }
        // Kerb, narrow perennial band and a pair of younger trees beside the plinth.
        const double BedZ[]={5741.,5738.,5733.,5727.,5722.,5717.,5713.,5709.,5705.,5702.,5699.};
        for(int I=0;I<10;++I){
            const double X=1500.+150.*I,H=BedZ[I],K=BedZ[I+1];
            const V A(X,752,H+15),B(X+149.,752,K+15),W(0,17,0),Drop(0,0,27);
            Face(GraniteBase,A-Drop,A,B,B-Drop,-V::RightVector);
            Face(PolishedSill,A,B,B+W,A+W,V::UpVector);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                V(X+19,804,H-4),39.+I%4*4,I*113.,111.);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_01.flower_04_01"),
                V(X+72,798,(H+K)*.5-3),47.+I%3*6,I*77.,106.);
        }
        for(double X:{1570.,3020.}){
            const double H=X<2000?5741.:5701.;
            Box(Lead,X-14,X+14,733,759,H-12,H+22);
            Box(Alloy,X-5,X+5,741,751,H+14,H+343);
            Box(Zinc,X-16,X+16,636,755,H+332,H+345);
            Box(LitShade,X-13,X+13,641,723,H+329,H+332);
        }
        for(V P:{V(1820,-134,5774),V(2800,-100,5756)})
            QuartierProp(TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Sapling_02.SM_EuropeanHornbeam_Sapling_02"),
                P,432.,P.X,297.);
        for(V P:{V(1600,-125,5772),V(1900,-125,5776),V(2200,-125,5773),V(2500,-125,5764),
                 V(2735,-125,5759),V(3050,-125,5754),V(3250,42,5741),V(3520,-81,5742)})
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Seedling_01.SM_CommonHazel_Seedling_01"),
                P,95.+FMath::Sin(P.X)*13.,P.X,149.);
        for(V P:{V(3240,208,5729),V(3450,159,5706),V(3530,215,5669),V(3740,306,5592),V(3910,237,5560),
                 V(4010,292,5499),V(4090,220,5491),V(4160,176,5482),V(4315,254,5426),V(4398,163,5418),
                 V(3810,12,5693),V(4155,-68,5595),V(4560,-210,5429),V(3690,161,5659)})
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_02.ground_05_02"),
                P,68.+12.*FMath::Cos(P.Y),P.X*7.,149.);
        auto Age=[&](const TCHAR* Key,V P,double W,double H,float Opacity){
            SLRegion::ApplyPatina(Host,Key,At(P),FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),
                                  W,H,5.,2,Opacity);
        };
        Age(TEXT("LeafScatter_02"),V(2840,695,5708),121,97,.54f);
        Age(TEXT("GumStains_03"),V(1940,70,5770),76,82,.43f);
        Age(TEXT("LeafScatter_03"),V(3270,522,5726),107,99,.47f);
        Age(TEXT("ConcreteCrack_01"),V(3890,481,5594),92,85,.35f);
        Age(TEXT("MudSplash_02"),V(4615,589,5381),87,99,.40f);
    }
#endif
