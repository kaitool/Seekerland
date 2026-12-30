// Grand Palais, Thunstrasse 3, and the kiosk at No. 1. Street photos: Baern isch eso,
// arttv.ch and the 2024 view. The open studio and its exhibition are original.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==2765. && Site.X>=-11930. && Site.X<=-10672. &&
               Site.Y>=32270. && Site.Y<=33286.)continue;
            if(Foot==2715. && Site.X>=-14475. && Site.X<=-13940. &&
               Site.Y>=30965. && Site.Y<=31370.)continue;
#elif defined(SL_QUARTIER_PORTAL)
            // Replace only the two front triangles. The existing gables and roof stay.
            if(S==2 && X==-12600 && Y==25200){
                auto GalleryPoint=[&](int32 Id){
                    const FVector Q=P[Id]+FVector(X,Y,0.);
                    return (Q.X==-11924. && Q.Y==32742. && (Q.Z==2765. || Q.Z==3504.)) ||
                           (Q.X==-10927. && Q.Y==33280. && (Q.Z==2765. || Q.Z==3499.));
                };
                int32 GalleryFirst=INDEX_NONE,GallerySecond=INDEX_NONE,GalleryMatches=0;
                for(int32 K=0;K+2<Indices.Num();K+=3){
                    if(!GalleryPoint(Indices[K]) || !GalleryPoint(Indices[K+1]) || !GalleryPoint(Indices[K+2]))continue;
                    if(!GalleryMatches)GalleryFirst=K;else GallerySecond=K;
                    ++GalleryMatches;
                }
                if(GalleryMatches==2){
                    Indices.RemoveAt(GallerySecond,3,EAllowShrinking::No);
                    Indices.RemoveAt(GalleryFirst,3,EAllowShrinking::No);
                }
            }
#else
    void GrandPalais(){
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V A(-11924,32742,0),B(-10927,33280,0),Up=V::UpVector;
        Frame(A,B);
        // The terrain peaks at 3112 cm inside. Both treads, jambs and open leaves
        // use the same collision layout on the dedicated server and on clients.
        Block(566,-264,3041,566,265,77);
        Block(566,30,3081,122,30,37);
        Block(566,86,3070,122,26,29);
        Block(242,0,3285,242,13,220);
        Block(890,0,3285,242,13,220);
        Block(566,0,3436,84,13,69);
        for(double X:{489.,643.})Block(X,-49,3241,5,40,123);
        Block(197,-392,3160,52,51,42);
        Block(942,-395,3153,42,44,35);
        auto GreenBench=[&](double X,double Y,double Z,double GradeX){
            Block(X,Y,Z+22.,103,24,23);
            if(!Draw)return;
            for(double Side:{-1.,1.}){
                const double U=X+Side*79.,Toe=Z+Side*GradeX-6.;
                for(double W:{Y-18.,Y+18.})Rod(Forged,V(U,W,Toe),V(U,W,Z+42.),2.8,6);
                Box(Forged,U-3,U+3,Y-25,Y+23,Z+40,Z+43);
                Rod(Forged,V(U,Y-21,Z+40),V(U,Y-32,Z+87),3.,6);
                Rod(Forged,V(U,Y+19,Z+42),V(U,Y+19,Z+64),2.,6);
                Rod(Forged,V(U,Y+19,Z+64),V(U,Y-26,Z+64),2.,6);
            }
            for(int J=0;J<4;++J){
                Box(GreenCedar,X-105,X+105,Y-22+J*12,Y-12+J*12,Z+43,Z+46);
                Box(GreenCedar,X-105,X+105,Y-21-J*2,Y-18-J*2,Z+51+J*10,Z+59+J*10);
            }
        };
        GreenBench(793,54,3081.4,-1.);
        GreenBench(-770,190,3039.9,-3.);
        if(Draw){
            // Both narrow gables keep their surveyed roofline.
            for(int J=0;J<2;++J){
                if(J)Frame(B,V(-10678,32813,0));else Frame(V(-11673,32276,0),A);
                Box(WornPlaster,0,Span,-4,7,3020,3499);
                Box(Concrete,0,Span,7,11,3010,3130);
                for(double X:{12.,171.,349.,Span-11.})Box(Grey,X-7,X+7,7,14,3129,3480);
                for(double Z:{3188.,3371.,3455.})Box(Grey,0,Span,7,16,Z,Z+12);
                const double Pipe=J?26.:Span-26.;
                Rod(Zinc,V(Pipe,25,3045),V(Pipe,25,3479),4.5,8);
                for(double Z:{3164.,3395.})Rod(Forged,V(Pipe,25,Z),V(Pipe,25,Z+6.),5.5,8);
                const double U=Span*.5;
                Box(Graphite,U-53,U+53,8,16,3508,3571);
                for(int K=0;K<7;++K)Box(PowderSteel,U-52,U+52,16,21,3510.+K*8,3514.+K*8);
                Patina(TEXT("WaterStain_01"),V(J?97.:426.,7,3166),97,114,1,.27);
            }
            Frame(A,B);
            Box(WalnutSeat,0,1132,-528,2,3020,3118);
            for(int J=1;J<29;++J){
                const double U=J*39.;
                Box(WornWood,U-.4,U+.4,-527,-2,3118,3118.25);
            }
            Box(WarmAshlar,444,688,0,60,3038,3118);
            Box(WarmAshlar,444,688,60,112,3038,3099);
            for(int J=0;J<2;++J){
                const double D=J?60.:112.,Z=J?3118.:3099.;
                Box(Bronze,444,688,D-1,D+1,Z-4,Z);
            }
            Box(WornPlaster,1,1131,-527,-520,3118,3465);
            Box(PaintedPlaster,-1,6,-522,0,3118,3465);
            Box(PaintedPlaster,1125,1131,-522,0,3118,3465);
            Box(Canvas,1,1131,-525,6,3465,3474);
            // The three white double doors. Two fixed glazed frames flank a clear passage.
            for(int J=0;J<4;++J){
                const double L[]={0.,214.,648.,1066.},R[]={66.,484.,918.,1133.};
                Box(WornPlaster,L[J],R[J],-10,8,3049,3370);
                Box(Concrete,L[J],R[J],4,15,3030,3120);
                Box(Grey,L[J],R[J],8,17,3186,3199);
            }
            for(double X:{22.,224.,356.,475.,657.,781.,907.,1109.}){
                Box(Grey,X-8,X+8,7,17,3109,3462);
                Box(Lead,X-10,X+10,12,18,3102,3135);
            }
            Box(WornPlaster,0,1133,-10,7,3367,3505);
            Box(Grey,-12,1146,7,21,3370,3387);
            Box(Canvas,-42,1175,0,93,3460,3479);
            Box(Chalk,-42,1175,8,90,3479,3493);
            Rod(Zinc,V(-40,94,3493),V(1175,94,3493),7.);
            for(double U=0;U<1140;U+=62.)Box(Grey,U-4,U+4,19,85,3453,3461);
            for(double X:{140.,566.,992.}){
                const bool Open=X==566.;
                const double Half=Open?82.:74.;
                for(double S:{-1.,1.}){
                    const double U=X+S*Half;
                    Box(Canvas,U-5,U+5,-14,17,3114,3369);
                    if(Open){
                        const double W=U-S*5.;
                        Box(ShopPane,W-1,W+1,-89,-9,3123,3359);
                        for(double D:{-88.,-50.,-10.})Box(Canvas,W-3,W+3,D-2,D+2,3118,3365);
                        for(double Z:{3120.,3178.,3300.,3360.})Box(Canvas,W-3,W+3,-90,-8,Z,Z+5.);
                        Rod(Brass,V(W-S*5,-82,3214),V(W-S*5,-82,3254),1.6);
                    }else{
                        Box(Canvas,U-5,U+5,-6,16,3115,3366);
                        Box(Canvas,X+S*37-2,X+S*37+2,-5,15,3121,3360);
                    }
                }
                if(!Open){
                    Box(ShopPane,X-Half,X+Half,-2,2,3118,3365);
                    Box(Canvas,X-4,X+4,-5,16,3118,3365);
                    for(double Z:{3120.,3178.,3300.,3360.})Box(Canvas,X-Half,X+Half,-7,15,Z,Z+5.);
                    Box(GraniteBase,X-Half,X+Half,-12,17,3048,3118);
                }
            }
            for(double U:{15.,235.,455.,675.,895.,1115.})
                Rod(Forged,V(U,75,3478),V(U,75,3524),1.2,5);
            for(double Z:{3513.,3523.})Rod(Forged,V(12,75,Z),V(1118,75,Z),1.4,5);
            Box(Lead,243,889,12,27,3396,3459);
            Letter(TEXT("Grand Palais"),V(566,29,3427),51,FColor(254,251,234));
            Box(Graphite,553,579,18,20,3372,3389);
            Letter(TEXT("3"),V(566,21,3380),14,FColor::White);
            Box(PowderSteel,697,869,18,26,3214,3368);
            Box(Canvas,702,864,26,28,3219,3363);
            Letter(TEXT("FARBE"),V(783,30,3341),23,FColor(51,49,46));
            for(int K=0;K<6;++K)Box(K%3==1?SbbBlue:K%3?Vermilion:TrafficYellow,714+24*K,733+24*K,28,29,3233,3277.+8*K);
            Patina(TEXT("WaterStain_01"),V(294,8,3138),94,91,1,.32);
            Patina(TEXT("PosterTorn_03"),V(419,8,3285),76,117,2,.49);
            // Original small exhibition. The walking lane stays clear down the middle.
            Box(Graphite,146,248,-442,-343,3118,3202);
            Box(Canvas,901,983,-438,-351,3118,3188);
            for(int J=0;J<4;++J){
                const double Z=3202.+J*26.;
                Rod(J%2?Brass:Vermilion,V(197,-393,Z),V(197,-393,Z+26.),45.-6.*J,16);
                Rod(J%2?RailBlue:Zinc,V(909+J*13,-413,3188),V(958-J*13,-366,3278.+J*20),7.,14);
            }
            for(int J=0;J<3;++J){
                const double X=323.+J*241.;
                Box(WornWood,X-86,X+86,-520,-515,3207,3393);
                Box(Canvas,X-82,X+82,-515,-513,3211,3389);
                for(int I=0;I<8;++I){
                    const int Tone=(I+J)%3;
                    const double U=X-70.+18.*I,H=3300.+48.*FMath::Sin(.7*I+2.*J);
                    Box(Tone==2?TrafficYellow:Tone?SbbBlue:Vermilion,U,U+13,-513,-511,H-20,H+20);
                }
            }
            Box(Forged,90,1030,-286,-280,3451,3465);
            for(double U:{195.,323.,564.,805.,940.}){
                Rod(Graphite,V(U,-283,3456),V(U,-306,3436),8.,12);
                Rod(Linen,V(U,-306,3436),V(U,-309,3433),6.,14);
            }
            Glow(V(566,-330,3380),1020.f,548.f,3450.f,4350.f);
            Cycle(-231,68,Oxblood,3053.5,-.81);
            Cycle(-419,71,Pine,3051.85,3.31);
            QuartierProp(TEXT("/Game/Table_and_Chair/Meshs/SM_Chair.SM_Chair"),V(-597,166,3037),81,47.,60.);
            QuartierProp(TEXT("/Game/Table_and_Chair/Meshs/SM_Chair.SM_Chair"),V(-490,186,3041),81,131.,60.);
            QuartierProp(TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),V(210,457,3044),995,18.,631.);
            QuartierProp(TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),V(1040,459,3062),924,127.,606.);
            for(V Base:{V(96,427,3047),V(283,476,3048),V(321,431,3052),V(761,464,3063),V(842,425,3067),V(923,466,3068),V(1164,475,3068)})
                QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),Base-Up*2.,19.+FMath::Fmod(Base.X,12.),Base.X*1.7,64.);
        }
        // Thunstrasse 1. Shaded display opening, folding newspaper racks and canopy.
        Frame(V(-14467,31188,0),V(-14140,31363,0));
        Block(181,27,3056,179,23,52);
        for(double X:{29.,364.})Block(X,114,3056,29,22,49);
        if(!Draw)return;
        Box(GreenCedar,-4,375,-8,13,2985,3272);
        Box(Pine,371,460,-186,-176,2979,3270);
        Box(Pine,453,465,-240,-179,2979,3270);
        Box(Pine,-4,6,-243,0,2966,3270);
        Box(Pine,365,375,-179,0,2981,3270);
        Box(Pine,-4,460,-247,-236,2981,3270);
        Box(Lead,-18,467,-255,113,3262,3277);
        Box(Chalk,-18,467,13,113,3259,3262);
        Box(Pine,-19,468,110,117,3242,3275);
        Letter(TEXT("KIOSK"),V(183,119,3258),26,FColor::White);
        Box(Recess,23,347,13,15,3106,3238);
        Box(Oak,8,360,13,51,3094,3108);
        for(int J=0;J<3;++J){
            const double Z=3119.+37.*J;
            Box(WalnutSeat,28,341,15,32,Z-4,Z);
            for(int I=0;I<14;++I){
                const double U=32.+22.*I;
                const int Ink[]={Canvas,RailBlue,Vermilion,Amber,Myrtle};
                Box(Ink[(I*3+J)%5],U,U+19,16,24,Z,Z+23.+I%7);
                Box(Linen,U+1,U+18,24,25,Z+15,Z+18);
            }
        }
        for(double U:{25.,112.,258.,345.})Box(GreenCedar,U-3,U+3,15,36,3107,3240);
        for(double U:{29.,364.}){
            const double Z=U<100.?3000.:3013.;
            for(double S:{-1.,1.})Rod(Zinc,V(U+S*27.,138,Z-5),V(U+S*27.,98,Z+108),2.,6);
            Box(Graphite,U-28,U+28,130,137,Z+9,Z+105);
            for(int I=0;I<3;++I){
                const double H=Z+12.+29.*I;
                Box(I==0?SbbBlue:I==1?Vermilion:Canvas,U-24,U+24,137,138,H,H+26);
                Box(I==2?Graphite:Canvas,U-21,U+22,138,139,H+18,H+23);
                Box(Alloy,U-27,U+27,137,146,H-3,H);
            }
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(292,34,3108),4.,13.,31.);
    }
#endif
