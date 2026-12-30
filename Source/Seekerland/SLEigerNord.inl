// Titanic II, Monbijoustrasse 72. The south beam follows the surveyed 129.39 m
// edge. The short returns have independent axes; the tower remains separate.
#if defined(SL_QUARTIER_TRIM)
            if((Foot==1730. || Foot==3827.) && Site.X>=-134001. && Site.X<=-122269. &&
               Site.Y>=65103. && Site.Y<=72208.){
                const FVector2D TSite(Site.X,Site.Y);
                static const FVector2D Titanium[]={{-128135.,69476.5},{-133489.,65601.},
                    {-133859.,66425.5},{-122400.,71162.5},{-128309.5,69250.}};
                bool TFound=false;
                for(const auto& W: Titanium)if((TSite-W).SizeSquared()<4.){TFound=true;break;}
                if(TFound)continue;
            }
#else
    void EigerNord(){
        Frame(V(-134000,66746,0),V(-122270,72207,0));
        // Keep collision on the raised stone base, not on the upper sunshades.
        Block(5628.,16.,2193.,5628.,16.,295.);
        Frame(V(-133258,65104,0),V(-134000,66746,0));
        Block(Span*.5,12.,2177.,Span*.5,12.,307.);
        Frame(V(-122270,72207,0),V(-122530,70118,0));
        auto Pier=[&](V A,V B,double R){
            const V C=(A+B)*.5;
            Block(C.X,C.Y,C.Z,V::Dist(A,B)*.5,R*.7,R*.7,B-A);
            if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer)Rod(Concrete,A,B,R,12);
        };
        Pier(V(325,33,1938),V(257,92,2760),44.);
        Pier(V(891,30,1938),V(857,91,2760),38.);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-134000,66746,0),V(-122270,72207,0));
        auto Front=[&](int Mat,double L,double R,double D,double Z,double H){
            Face(Mat,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        auto Band=[&](int Mat,double L,double R,double DA,double DB,double HA,double HB){
            const V A(L,DA,HA),B(R,DA,HA),C(R,DB,HB),D(L,DB,HB);
            Face(Mat,A,B,C,D,V::UpVector);
            Face(Mat,A,B,C,D,-V::UpVector);
        };
        auto Strut=[&](V A,V B,double Radius){
            Rod(BridgeSteel,A,B,Radius,5);
        };
        // Inclined glazing behind the pilotis, plus a thin reflective outer
        // pane. The coloured backing also works without the optional glass pack.
        auto Curtain=[&](double L,double R,double H,int Cells,int Rows,double Offset){
            const double Rise=(2758.-H)/Rows;
            auto P=[&](double U,double Z,double D){return V(U,Offset+(Z-H)*.068+D,Z);};
            for(int K=0;K<Cells;++K){
                const double X=FMath::Lerp(L,R,double(K)/Cells),Y=FMath::Lerp(L,R,double(K+1)/Cells);
                const int Shade=K%11==1?GreenCedar:K%4==1?Glass:DeepGlass;
                Face(Shade,P(X,H,0),P(Y,H,0),P(Y,2758,0),P(X,2758,0),V::RightVector);
                Face(Forged,P(X,H,5.),P(X+4.,H,5.),P(X+4.,2758.,5.),P(X,2758.,5.),V::RightVector);
            }
            for(int K=0;K<Rows;++K){
                const double Z=H+Rise*K;
                Front(Graphite,L,R,P(L,Z,6.).Y,Z,Z+4.);
            }
            Face(ShopPane,P(L,H,3.),P(R,H,3.),P(R,2758.,3.),P(L,2758.,3.),V::RightVector);
        };
        // Anthracite stone with flush joints. Reveal cheeks, lintel and
        // recessed shutter slats keep the small lower windows legible at a rake.
        auto Plinth=[&](double Width,double Offset,double Floor){
            Box(Graphite,0,Width,-4,Offset,Floor,2468);
            for(double Z=2461.;Z>Floor+47.;Z-=49.)Front(BridgeSteel,0,Width,Offset+.45,Z-1.,Z);
            for(double X=96.;X<Width;X+=96.)Front(Lead,X-1.,X,Offset+.75,Floor,2465.);
            Box(BridgeSteel,0,Width,Offset-2,96,2450,2472);
            Box(GraniteBase,0,Width,Offset-3,99,2466,2487);
            for(double Z:{2534.,2583.})Rod(Zinc,V(0,98,Z),V(Width,98,Z),2.,6);
            for(double U=37.;U<Width;U+=226.)Strut(V(U,98,2487),V(U,98,2583),2.);
        };
        auto Vent=[&](double X,double D,int I){
            const double Z=2208.;
            Front(Recess,X-55,X+55,D+1.,Z,Z+109.);
            for(int K=0;K<11;++K)
                Front(I%3?Zinc:Lead,X-49,X+49,D+2.,Z+6.+K*9.,Z+12.+K*9.);
            for(double U:{X-56.,X+56.})Box(BridgeSteel,U-3,U+3,D,D+9,Z-3,Z+112);
            Box(GraniteBase,X-60,X+60,D,D+11,Z-5,Z);
            Box(Lead,X-60,X+60,D,D+10,Z+109,Z+114);
            if(I%7==1)Patina(TEXT("SillDrip_02"),V(X,D,Z-41),118,67,2,.42);
        };
        Plinth(11256,32,1880);
        for(int K=0;K<26;++K)Vent(2400.+K*350.,32.,K);
        for(int K=0;K<5;++K)Vent(200.+K*405.,32.,K+5);
        Curtain(0,11256,2486,63,3,6.);
        Curtain(11256,Span,1930,9,7,3.);
        for(double X=174.;X<11235.;X+=626.){
            Rod(Concrete,V(X,69,2486),V(X,69,2761),19.,10);
            Rod(Zinc,V(X,69,2487),V(X,69,2498),22.,10);
            Rod(BridgeSteel,V(X,69,2750),V(X,69,2760),24.,10);
        }
        for(double U:{135.,1727.,3301.,5292.,7748.,9732.})
            Patina(TEXT("RisingDamp_01"),V(U,32,2118.-.005*U),178,105,2,.43);
        Box(BridgeSteel,0,Span,-3,96,2757,2778);
        Box(Alloy,0,Span,91,98,2771,2782);

        // Aluminium cassettes on each cheek. The right-hand seam steps west
        // one narrow panel on each floor, beside the cantilevered bow.
        auto EndPlate=[&](double L,double R,double Z){
            Front(Graphite,L,R,16,Z,Z+349.);
            const int N=FMath::Max(1,FMath::RoundToInt32((R-L)/163.));
            for(int K=0;K<N;++K){
                const double U=FMath::Lerp(L,R,double(K)/N),W=FMath::Lerp(L,R,double(K+1)/N);
                for(int J=0;J<4;++J)Front(Alloy,U+.55,W-.55,18.,Z+87.25*J+.55,Z+87.25*(J+1)-.55);
            }
        };
        Box(Alloy,-8,6,-4,20,2778,3827);
        Box(Alloy,Span-6,Span+2,-4,20,2778,3827);
        const double StartX=655.;
        for(int I=0;I<3;++I){
            const double Z=2778.+349.*I,StopX=11315.-124.*I;
            EndPlate(0,StartX,Z);EndPlate(StopX,Span,Z);
            Front(DeepGlass,StartX,StopX,15,Z,Z+349);
            // Group adjacent slats by workstation blind height, so an open
            // window and a closed one never have the same light response.
            for(int K=0;K<17;++K){
                const double L=StartX+K*621.,R=K==16?StopX:L+621.;
                const int Shade=(K*13+I*5)%11;
                const double H=Z+(Shade==0?181.:Shade<4?82.:46.);
                if(Shade<4)Front(ShopPane,L,R,19,Z+30,H);
                for(double J=H;J<Z+303.;J+=10.)
                    Front(Shade==2?Lead:Zinc,L,R,23.,J,J+7.);
                for(double U=L+155.;U<R;U+=155.)Front(Forged,U-1.6,U+1.6,26,Z+30,Z+307);
            }
            Front(BridgeSteel,StartX,StopX,28.,Z+305,Z+349);
            for(double H=Z+309;H<Z+349.;H+=6.)Front(Lead,StartX,StopX,29.,H,H+2.);
            Box(PowderSteel,StartX,StopX,14,119,Z,Z+12);
            Front(Alloy,StartX,StopX,120,Z+8,Z+13);
            for(double H:{41.,69.,98.})Rod(Zinc,V(StartX,115,Z+H),V(StopX,115,Z+H),1.5,5);

            // Three sunshades per floor. Rolled front lip and a longitudinal
            // light slot cast finer shadows without a mesh of drilled holes.
            for(double H:{184.,229.,274.}){
                const double T=Z+H;
                Band(Alloy,StartX,StopX,56,107,T,T-10);
                for(int J=0;J<2;++J){
                    const double L=J?3080.:StartX,R=J?StopX:1470.;
                    Band(Alloy,L,R,112,160,T-11,T-20);
                    Front(Canvas,L,R,160,T-25,T-20);
                }
                Front(Canvas,1470.,3080.,107,T-15,T-10);
            }
            for(int J=0;J<=34;++J){
                const double U=J==34?StopX:StartX+J*310.5;
                Strut(V(U,115,Z+8),V(U,115,Z+101),2.);
                const double D=U>1470. && U<3080.?112.:168.;
                Strut(V(U,86,Z+7),V(U,D,Z+13),3.2);
                Strut(V(U,D,Z+13),V(U,D,Z+(J==34?335.:362.)),1.6);
                for(double H:{184.,229.,274.})Strut(V(U,D-45,Z+H-12),V(U,D,Z+H-21),2.);
            }
        }
        // Roof shade, with open slots and a perforated silhouette.
        for(int J=0;J<9;++J)Band(Alloy,StartX,11067.,3.+18.*J,15.+18.*J,3861,3861);
        for(double X=StartX;X<11067.;X+=310.5){
            Strut(V(X,0,3857),V(X,176,3857),3.);
            Strut(V(X,39,3818),V(X,166,3857),2.3);
            Strut(V(X,168,3810),V(X,168,3857),2.);
        }
        // Two external maintenance flights. Pulled-back sunshades and stays
        // leave a 68 cm slot between the deck balustrade and the stair rail.
        for(int I=0;I<2;++I){
            const double U=1650.+702.*I,H=3488.-349.*I;
            for(int J=0;J<18;++J){
                const double L=U+31.*J,Z=H-(J+1)*349./18.;
                Band(BridgeSteel,L,L+31.,121,183,Z,Z);
                Front(Alloy,L,L+31.,183,Z-4.,Z);
            }
            for(double D:{121.,183.}){
                const V A(U,D,H-16.),B(U+558.,D,H-365.);
                Strut(A,B,6.);
                for(double Z:{62.,111.})Strut(A+V(0,0,Z),B+V(0,0,Z),2.);
                for(int K=0;K<=6;++K){
                    const V P=FMath::Lerp(A,B,K/6.);
                    Strut(P,P+V(0,0,111),2.);
                }
            }
        }
        for(int K=0;K<3;++K){
            const double U=1506.+702.*K,H=3488.-349.*K;
            Box(Lead,U,U+144.,118,185,H-9.,H);
            for(double Z:{46.,95.})Strut(V(U,183,H+Z),V(U+144.,183,H+Z),2.);
            for(double X:{U,U+144.})Strut(V(X,183,H),V(X,183,H+95),2.);
        }

        // Ribbed west return. Survey has a 12 cm offset at the splice, so
        // sit proud of both sections. The three stacks share brass collars.
        Frame(V(-133258,65104,0),V(-134000,66746,0));
        Plinth(Span,24,1805);
        for(int J=0;J<6;++J)Vent(147.+J*289.,24.,J);
        Curtain(0,Span,2486,10,3,14.);
        for(double U:{161.,549.,938.,1283.,1641.})
            Rod(Concrete,V(U,72,2480),V(U,72,2770),18.,9);
        Box(Zinc,0,Span,6,31,2757,3827);
        Box(BridgeSteel,0,Span,-4,98,2757,2778);
        for(double Z=2763.;Z<3825.;Z+=9.)Front(Lead,0,Span,32.,Z,Z+2.3);
        for(int I=0;I<3;++I){
            const double H=2862.+I*349.;
            for(double U:{128.,804.,1451.}){
                const double W=U<200.?122.:203.;
                Front(Graphite,U-W,U+W,34,H,H+188);
                for(double Z=H+5.;Z<H+185.;Z+=8.)
                    Front(U==804.?Zinc:Alloy,U-W+3,U+W-3,35.,Z,Z+6.8);
                for(int J=1;J<4;++J)Front(BridgeSteel,U-W+2.*W*J/4.,U-W+2.*W*J/4.+3.,36.,H,H+188);
            }
        }
        for(int J=0;J<4;++J){
            const double X=582.+148.*J;
            Box(Alloy,X-6,X+6,32,95,2836,3904);
        }
        for(int J=0;J<12;++J)Band(BridgeSteel,578,1030,44,112,3105.+57.*J,3094.+57.*J);
        for(int J=0;J<3;++J){
            const double X=1395.+120.*J;
            Rod(Graphite,V(X,-117,3822),V(X,-117,4205),42.,16);
            Rod(Forged,V(X,-117,4205),V(X,-117,4212),44.,16);
            for(double Z:{3955.,3986.,4017.})
                Rod(Brass,V(X,-117,Z),V(X,-117,Z+11.),48.,12);
        }
        for(double Z:{3955.,3986.,4017.})Box(Brass,1395,1635,-74,-67,Z,Z+11.);
        // At Monbijoustrasse the cassettes lean outwards. The head of each
        // horizontal ribbon sits under its own projecting steel lip.
        Frame(V(-122270,72207,0),V(-122530,70118,0));
        Curtain(0,Span,1900,12,7,2.);
        Box(BridgeSteel,0,Span,-2,95,2757,2778);
        auto Bow=[](double X,double Z,double D){return V(X,15.+.163*(Z-2778.)+D,Z);};
        auto Skin=[&](int Mat,double L,double R,double Z,double H,double D){
            Face(Mat,Bow(L,Z,D),Bow(R,Z,D),Bow(R,H,D),Bow(L,H,D),V::RightVector);
        };
        Skin(BridgeSteel,0,Span,2778,3827,0);
        for(int I=0;I<12;++I)for(int J=0;J<12;++J)
            Skin(Alloy,Span*J/12.+.7,Span*(J+1)/12.-.7,2778.7+I*87.4,2777.3+(I+1)*87.4,1.5);
        for(double U:{0.,Span}){
            const V N=U<1.?-V::ForwardVector:V::ForwardVector;
            Face(Zinc,V(U,0,2778),Bow(U,2778,2.),Bow(U,3827,2.),V(U,0,3827),N);
        }
        Face(Lead,V(0,0,3827),V(Span,0,3827),Bow(Span,3827,2.),Bow(0,3827,2.),V::UpVector);
        for(int I=0;I<3;++I){
            const double Z=2877.+I*349.,R=I==2?Span-5.:1778.,D=I==2?87.:13.;
            Skin(DeepGlass,994.,R,Z,Z+176,D);
            Skin(ShopPane,994.,R,Z,Z+176,D+3.);
            for(double U=994.;U<R;U+=131.)Skin(Forged,U,U+4.,Z,Z+176,D+5.);
            for(double U:{994.,R}){
                const V N=U==994.?-V::ForwardVector:V::ForwardVector;
                Face(BridgeSteel,Bow(U,Z,2.),Bow(U,Z,D+4.),Bow(U,Z+176,D+4.),Bow(U,Z+176,2.),N);
            }
            const double Depth=Bow(0,Z+176,0).Y;
            Band(Lead,989.,R,Depth,Depth+D+39.,Z+176,Z+177);
            Band(Forged,994.,R,Bow(0,Z,2.).Y,Bow(0,Z,D+5.).Y,Z,Z);
        }

        // Recessed plant storey along the actual upper edge of the survey.
        Frame(V(-132915,67106,0),V(-123704,71394,0));
        Front(Lead,0,Span,6,3827,4157);
        for(int J=0;J<45;++J){
            const double L=Span*J/45.,R=Span*(J+1)/45.;
            Front(J%4==1?BridgeSteel:Zinc,L+1.,R-1.,8,3835,4148);
            if(J%4==1)for(double Z=3888;Z<4090;Z+=17.)Front(Forged,L+18,R-18,9,Z,Z+5.);
        }
        Box(Alloy,0,Span,-3,16,4149,4158);

        // No surveyed crowns in this verge. Match the school-road frame
        // exactly rather than extrapolating the small wall bearing difference.
        Frame(V(-135411,72602,0),V(-134077,73229,0));
        const TCHAR* Trees[]={
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Forest_04.SM_NorwayMaple_Forest_04"),
            TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Forest_02.SM_NorwayMaple_Forest_02")};
        for(int J=0;J<9;++J){
            const double U=600.+950.*J,G=2119.-.005*U;
            QuartierProp(Trees[J%3],V(U,-5540,G-76.),909.+47.*(J%4),J*117.+12.,427.);
        }
    }
#endif
