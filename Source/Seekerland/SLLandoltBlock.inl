// Landoltstrasse. Surveyed wall runs, street-facing details based on May
// 2024 imagery. Outdoor service court only; the houses and garages stay shut.
#if defined(SL_LANDOLT_PAVING)
                // Clip on both axes before painting. The road is built in three
                // sections, with x=0 at the southern end of the existing #24.
                if(Lo<=-488. && Hi>=-4410.){
                    const double Datum=FVector::DotProduct(Start-FVector(-91077,114416,0),Dir);
                    auto Apron=[&](int Id,double From,double To,double NearY,double FarY){
                        const double First=FMath::Max(0.,From-Datum),Last=FMath::Min(Len,To-Datum);
                        if(First<Last && First<=R && Last>=L && NearY<=Hi+1018. && FarY>=Lo+1018.)
                            Paint(Id,First,Last,NearY-1018.,FarY-1018.);
                    };
                    Apron(3,-4636,-4210,-2340,530);
                    Apron(3,-4660,-3648,-3281,-2340);
                    Apron(3,-4290,-3980,-3372,-3281);
                    Apron(8,-4636,-4210,470,530);
                    Apron(8,-4654,-4636,-2340,470);
                    Apron(8,-4210,-4192,-1960,-205);
                    Apron(8,-4210,-4192,-45,250);
                    Apron(8,-4210,-3996,250,530);
                    Apron(11,-4192,-3290,-1870,-205);
                    Apron(11,-4192,-3290,-45,250);
                    // Gravel return around the three crowns. No second street exit.
                    Apron(8,-4210,-2980,-2230,-2020);
                    Apron(8,-3200,-2980,-2020,-205);
                    Apron(8,-4210,-2980,-205,-45);
                    Apron(8,2620,2810,-5,530);
                    Apron(8,4270,4460,-9,530);
                    Apron(8,-5122,-4888,410,530);
                }
#elif defined(SL_QUARTIER_TRIM)
            if(Site.X>=-93500. && Site.X<=-86800. && Site.Y>=109000. && Site.Y<=120100.){
                const FVector LandAxis=FVector(-692,-1519,0).GetSafeNormal2D();
                if(FMath::Abs(FVector::DotProduct(N,LandAxis))<.035){
                    const FVector Rel=Site-FVector(-91077,114416,0);
                    const double U=FVector::DotProduct(Rel,LandAxis);
                    const double E=Rel.Y*LandAxis.X-Rel.X*LandAxis.Y;
                    if((U>1670. && U<4990. && FMath::Abs(E+5.)<8.) ||
                       (U> -2919. && U< -1666. && FMath::Abs(E-8.)<4.) ||
                       (U> -5839. && U< -4711. && FMath::Abs(E-19.)<5.) ||
                       (U> -612. && U<485. && FMath::Abs(E-2141.)<4.) ||
                       (U> -4693. && U< -3531. && FMath::Abs(E-2143.)<4.) ||
                       (U>3331. && U<4605. && FMath::Abs(E-2112.)<6.) ||
                       (U> -4287. && U< -3981. && FMath::Abs(E+3370.)<4.) ||
                       (U> -3973. && U< -3637. && FMath::Abs(E+3280.)<4.))continue;
                }
            }
#else
    void LandoltBlock(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Street=[&](){Frame(V(-91077,114416,0),V(-91769,112897,0));};
        Street();
        // A 4.26 m clear driveway between the raised porch and the gate.
        auto Fence=[&](double L,double R,double Y,double Z,bool East=false){
            Block((L+R)*.5,Y,Z-12,(R-L)*.5,13,109);
            if(!Draw)return;
            Box(Concrete,L,R,Y-13,Y+13,Z-125,Z);
            Box(GraniteBase,L-1,R+1,Y-15,Y+15,Z,Z+5);
            const int Steps=FMath::CeilToInt32((R-L)/232.);
            for(int I=0;I<=Steps;++I){
                const double X=FMath::Lerp(L+9,R-9,double(I)/Steps);
                if(I==0 || I==Steps){
                    Box(CutStone,X-9,X+9,Y-14,Y+14,Z-6,Z+91);
                    Box(PolishedSill,X-11,X+11,Y-16,Y+16,Z+91,Z+95);
                }else Rod(Forged,V(X,Y,Z+3),V(X,Y,Z+82),2.2,6);
            }
            for(double H:{23.,52.,81.})Rod(East?GreenCedar:PowderSteel,V(L+12,Y,Z+H),V(R-12,Y,Z+H),1.75,6);
        };
        Fence(-5812,-5136,497,1956);Fence(-4882,-4682,497,1957);
        Fence(-4012,-3210,496,1976);Fence(-3210,-1677,496,1950);
        Fence(1681,2606,503,1967);Fence(2825,4255,503,1975);Fence(4478,4982,503,1977);
        Fence(-600,474,1555,1953,true);Fence(-4664,-3569,1572,1941,true);
        Fence(3350,4585,1561,1970,true);
        Block(-4100,496,1957,86,4,53);
        Frame(V(-88638,119720,0),V(-89108,118697,0));
        for(int I=0;I<4;++I){
            const double D=I?240.+60.*I:0.,Z=1983.-16.*I;
            Box(Stone,720,944,D,I?D+60.:300.,1820,Z);
            if(Draw)Box(Concrete,719,945,D-1,I?D+61.:301.,Z-5,Z+.6);
        }
        Block(163,56,2498,132,55,610);
        Frame(V(-91769,112897,0),V(-92456,111397,0));
        Box(Stone,60,686,50,248,1850,1950);
        if(!Draw)return;
        Box(Concrete,59,687,49,249,1850,1951);
        Cycle(133,108,Forged,1951);Cycle(468,192,RedMetal,1951);

        const V From[]={{-91769,112897,0},{-92456,111397,0},{-89939,116893,0},
                        {-88638,119720,0},{-89330,113088,0},{-87662,116741,0},{-91061,109350,0}};
        const V To[]={{-92456,111397,0},{-93154,109880,0},{-90380,115930,0},
                      {-89108,118697,0},{-88875,114084,0},{-87183,117798,0},{-90539,110509,0}};
        const double Eaves[]={2973,2975,3135,3155,3256,3211,3203};
        for(int I=0;I<7;++I){
            Frame(From[I],To[I]);
            const double L=I==2?-187.:1.,H=Eaves[I]-5.,Sill=I<2?1992.:2012.;
            bool Painted=false;
            if(I==3 || I==5){
                auto* Base=LoadObject<UMaterialInterface>(nullptr,
                    TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall"),nullptr,LOAD_NoWarn|LOAD_Quiet);
                if(auto* Warm=CoatingReady(Base)?UMaterialInstanceDynamic::Create(Base,Host):nullptr){
                    Warm->SetVectorParameterValue(TEXT("BaseColorMultiply"),I==3?
                        FLinearColor(.99f,.57f,.40f):FLinearColor(.99f,.86f,.55f));
                    FBuilder Skin;Skin.Host=Host;Skin.Frame(From[I],To[I]);
                    Skin.PlasterSkin(WornPlaster,L,Span-1,5,Sill,H,Sill+17);
                    Skin.Parts[Chalk]=MoveTemp(Skin.Parts[WornPlaster]);
                    Skin.Commit(Warm,nullptr,18400.f);Painted=true;
                }
            }
            if(!Painted)PlasterSkin(I==4?AgedLime:WornPlaster,L,Span-1.,5,Sill,H,Sill+28);
            Box(Concrete,L,Span-1,.8,6,1820,Sill);
            Box(PolishedSill,L,Span-1,5,10,Sill-4,Sill+2);
            if(I<4){
                Box(WornWood,L,Span-1,0,37,H-17,H-6);
                Rod(Zinc,V(L,38,H-3),V(Span,38,H-3),6.5);
            }
            const double Drain=Span-23.;
            Rod(Zinc,V(Drain,15,1870),V(Drain,15,H-50),4.3);
            Rod(Zinc,V(Drain,15,H-50),V(Drain,I<4?38:15,H-3),4.3);
            for(int J=0;J<5;++J)Box(Lead,Drain-6,Drain+6,4,20,1971+217*J,1975+217*J);
            Patina(TEXT("WaterStain_02"),V(Drain-11,5,2104),58,182,2,.33);
            for(int Row=0;Row<4;++Row){
                const double Z=I<2?2020+246*Row:I<4?2050+283*Row:2050+295*Row;
                if(I<2){
                    for(int K=0;K<6;++K){
                        if(!Row && K==3)continue;
                        const bool Pair=K<3 && (K!=1 || I==1);
                        const double X=K<3?145+306*K:1045+225*(K-3);
                        QuartierWindow(X,6,Z,Pair?180:91,146,Pair?2:1,7*Row+K+I);
                    }
                }else if(I==2){
                    for(int K=0;K<4;++K){
                        const double X=-43.+305.*K;
                        QuartierWindow(X,6,Z,128,158,2,Row*4+K);
                        for(double Side:{-1.,1.}){
                            const double C=X+Side*99;
                            Box(RailBlue,C-30,C+30,7,12,Z,Z+159);
                            for(int J=0;J<10;++J){
                                const double Level=Z+9.+15.4*J;
                                Face(RailShade,V(C-24,13,Level),V(C+24,13,Level),
                                     V(C+24,14,Level+2),V(C-24,14,Level+2),V::RightVector);
                            }
                            for(double Hinge:{19.,136.})Box(Forged,C-17,C+17,12,15,Z+Hinge,Z+Hinge+3);
                        }
                    }
                }else if(I==3){
                    QuartierWindow(482,6,Z,214,158,3,Row+3);
                    if(Row)QuartierWindow(850,6,Z,210,158,3,Row+8);
                    Box(DeepGlass,31,296,6,107,Z-58,Z+182);
                    QuartierWindow(164,107,Z-49,251,219,4,Row+7);
                    Box(Zinc,22,306,3,135,Z+178,Z+190);
                    for(double X:{30.,296.}){
                        Box(Canvas,X-4,X+4,3,114,Z-65,Z+179);
                        Box(Canvas,X-5,X+5,50,56,Z-65,Z+179);
                    }
                    Box(Concrete,23,304,5,127,Row?Z-101.:1820.,Z-58);
                }else{
                    for(int K=0;K<3;++K){
                        const double X=Span*(1.+2.*K)/6.;
                        QuartierWindow(X,6,Z,183,159,3,K+5*Row+2*I);
                        if(I==4 && !Row && K!=1){
                            Box(Louvres,X-89,X+89,14,18,Z+3,Z+156);
                            for(int J=1;J<14;++J)Box(Alloy,X-88,X+88,18,19,Z+11*J,Z+11*J+1.2);
                        }
                        if(I==5){
                            auto Arch=[&](double T){return V(X+101*T,15,Z+163+19*(1.-T*T));};
                            for(int J=-4;J<4;++J)Rod(PaleStone,Arch(J*.25),Arch((J+1)*.25),6.,6);
                        }
                    }
                }
            }
            if(I<2 || I==3){
                const double X=I==3?832:1045,Toe=I==3?1984:1902;
                Box(Forged,X-66,X+66,6,14,Toe,Toe+220);
                Box(DeepGlass,X-58,X+58,14,16,Toe+18,Toe+207);
                for(double Hgt:{25.,115.,179.})Box(Lead,X-59,X+59,16,19,Toe+Hgt,Toe+Hgt+4);
                Rod(Brass,V(X+41,22,Toe+80),V(X+41,22,Toe+135),1.9);
                Box(Zinc,X-86,X+86,6,98,Toe+225,Toe+233);
                Box(Lead,X+77,X+95,6,13,Toe+90,Toe+125);
            }
        }

        // Porch rail, open iron leaves and a small original spray flourish.
        Frame(From[3],To[3]);
        for(double X:{725.,939.}){
            for(double D:{70.,290.,464.})Rod(Forged,V(X,D,D>300?1925:1983),V(X,D,D>300?2026:2076),2.);
            Rod(Alloy,V(X,70,2076),V(X,290,2076),2.5);
            Rod(Alloy,V(X,290,2076),V(X,464,2026),2.5);
            for(double Z:{1941.,2016.})Rod(Forged,V(X,358,Z),V(X,464,Z),1.8);
            for(int I=0;I<9;++I)Rod(Forged,V(X,362+I*12,1941),V(X,362+I*12,2016),1.,5);
        }
        Street();
        for(int I=0;I<28;++I){
            auto Stroke=[](int J){return V(-5524+J*5,511.4,1926+11*FMath::Sin(1.4*J)+6*FMath::Cos(.41*J));};
            Rod(Oxblood,Stroke(I),Stroke(I+1),1.6,5);
        }
        Patina(TEXT("WaterStain_01"),V(-5252,510,1927),111,54,2,.41);
        for(double Z:{1919.,2002.})Box(RedMetal,-4187,-4014,492,499,Z,Z+5);
        for(int J=0;J<14;++J)Box(RedMetal,-4186+J*13,-4183+J*13,493,498,1919,2004);
        Rod(Forged,V(-4203,431,1889),V(-4203,431,2017),3.);
        Rod(Lead,V(-4190,431,1940),V(-4190,431,1990),15.,16);
        Rod(Recess,V(-4190,431,1990),V(-4190,431,1991),13.6,16);
        for(int J=0;J<12;++J){
            V Q(-4190+15*FMath::Sin(J*PI/6),431+15*FMath::Cos(J*PI/6),1940);
            Rod(Alloy,Q,Q+V(0,0,50),.8,5);
        }
        // The cover follows the crossfall, including its two key slots.
        auto Lid=[](double X,double Y){return V(-4520+X,337+Y,1909.35-.0847*X+.029*Y);};
        for(int J=0;J<24;++J){
            const double A0=J*PI/12,A1=(J+1)*PI/12;
            auto Rim=[&](double A,double R){return Lid(R*FMath::Cos(A),R*FMath::Sin(A));};
            Face(Lead,Rim(A0,31),Rim(A1,31),Rim(A1,35),Rim(A0,35),V::UpVector);
            Face(Graphite,Rim(A0,.1),Rim(A1,.1),Rim(A1,31),Rim(A0,31),V::UpVector);
        }
        for(double Side:{-1.,1.})Rod(Recess,Lid(20*Side,-4),Lid(20*Side,4),1.4,6);
        for(V P:{V(-4850,525,1903),V(-2230,525,1909),V(2858,528,1919),V(4900,528,1937)}){
            Rod(Zinc,P,P+V(0,0,534),5.3,10);
            Rod(Alloy,P,P+V(0,0,103),7.2,10);
            Rod(Zinc,P+V(0,0,534),P+V(0,85,548),3.7);
            Box(Lead,P.X-17,P.X+17,P.Y+62,P.Y+131,P.Z+540,P.Z+552);
            Box(LitShade,P.X-14,P.X+14,P.Y+65,P.Y+128,P.Z+537,P.Z+540);
        }

        // Two garage walls from the survey, staggered by 90 cm.
        for(int I=0;I<2;++I){
            if(!I)Frame(V(-92365,119713,0),V(-92494,119437,0));
            else Frame(V(-92415,119390,0),V(-92554,119087,0));
            PlasterSkin(AgedLime,1,Span-1,3,1990,2321,2084);
            Box(Zinc,-3,Span+3,-3,26,2313,2329);
            Box(Recess,17,Span-17,4,10,2016,2268);
            for(int J=0;J<10;++J){
                const double Z=2028.+23.4*J;
                Box(I?PowderSteel:Zinc,21,Span-21,10,13,Z,Z+22);
            }
            for(int J=1;J<5;++J){
                const double X=Span*J*.2;
                Box(Forged,X-19,X+19,14,17,2220,2249);
                Box(FactoryGlass,X-16,X+16,17,18,2223,2246);
            }
            Box(Alloy,Span*.5-13,Span*.5+13,13,18,2125,2130);
            Patina(TEXT("WaterStain_03"),V(Span*.68,3,2294),94,44,1,.35);
        }
        Street();
        // Spacing follows the measured berm, leaving the surveyed crowns free.
        const V Rooted[]={{-5698,354,1896},{-5527,353,1890},{-5364,344,1894},{-5223,356,1899},{-3911,335,1912},{-3754,363,1930},{-3573,372,1945},{-3391,339,1937},{-3206,352,1922},{-3048,338,1911},{-2875,339,1904},{-2706,336,1903},{-2556,357,1906},{-2384,357,1911},{-2215,354,1915},{-2042,355,1914},{-1869,356,1910},{-1720,333,1906},{1805,375,1922},{2270,367,1925},{2500,339,1925},{3030,353,1926},{3725,360,1935},{3991,368,1931},{-480,1740,1900},{-301,1771,1905},{112,1740,1901},{351,1757,1911},{-4300,1768,1886},{-3693,1746,1894},{3980,1760,1924},{4460,1759,1917},{-3915,-300,1942},{-3451,-1475,1991},{-4076,-921,1918},{-2877,-853,1988},{-2811,-2128,2014}};
        for(int I=0;I<int(UE_ARRAY_COUNT(Rooted));++I){
            const V P=Rooted[I];
            const bool Narrow=P.X>1650 && P.Y<500;
            const TCHAR* Plant=Narrow?TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Sapling_02.SM_EuropeanHornbeam_Sapling_02"):
                I%3?TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_04.SM_CommonHazel_Sapling_04"):
                    TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03");
            QuartierProp(Plant,P,Narrow?225.:177.+I%4*7.,I*73.,Narrow?131.:223.);
        }
        // Fourteen blue-zone bays. Subdivide where the triangles change grade
        // and use a 6 cm non-solid paint strip; no cut through the street.
        const V Blue[]={
            {-8680,1088,1902.2},{-8680,1179,1899.9},{-8680,1270,1901.6},
            {-8160,1088,1904},{-8160,1270,1901.5},
            {-7640,1088,1898.7},{-7640,1270,1892.8},
            {-8677,1088,1902.2},{-8420,1088,1902.5},{-8163,1088,1903.9},
            {-8157,1088,1904},{-8028.5,1088,1904.3},{-7964.25,1088,1904.4},{-7900,1088,1903.1},{-7643,1088,1898.7},
            {-5400,1088,1901.4},{-5400,1270,1901.4},
            {-4880,1088,1901.6},{-4880,1133.5,1901.4},{-4880,1179,1904},{-4880,1270,1910.2},
            {-5397,1088,1901.4},{-4883,1088,1901.6},
            {-3560,1088,1909.3},{-3560,1270,1911.3},
            {-3040,1088,1909.9},{-3040,1270,1908.8},
            {-2520,1088,1911.2},{-2520,1270,1912.8},
            {-3557,1088,1909.3},{-3300,1088,1910.6},{-3043,1088,1909.9},
            {-3037,1088,1909.9},{-2780,1088,1909.7},{-2651.5,1088,1909.3},{-2523,1088,1911.2},
            {-420,1088,1913.8},{-420,1270,1915.8},
            {100,1088,1909.1},{100,1270,1910.3},
            {620,1088,1910.7},{620,1179,1906.5},{620,1224.5,1905.2},{620,1270,1908.7},
            {-417,1088,1913.7},{-160,1088,1908.3},{-31.5,1088,1906.7},{97,1088,1909},
            {103,1088,1909.2},{360,1088,1913.9},{424.25,1088,1915.1},{456.38,1088,1915.7},{472.44,1088,1915.1},{488.5,1088,1912.9},{520.62,1088,1909.8},{552.75,1088,1910.1},{617,1088,1910.7},
            {2100,1088,1922},{2100,1270,1922.4},
            {2620,1088,1920.9},{2620,1270,1919.7},
            {2103,1088,1922},{2617,1088,1921},
            {3430,1088,1931.1},{3430,1270,1933.2},
            {3950,1088,1933},{3950,1270,1934.3},
            {4470,1088,1926.6},{4470,1270,1924.5},
            {3433,1088,1931.2},{3497.25,1088,1933.7},{3561.5,1088,1934.9},{3690,1088,1934.8},{3818.5,1088,1934.6},{3882.75,1088,1934.5},{3947,1088,1933.2},
            {3953,1088,1932.9},{4467,1088,1926.6},
            {5330,1088,1944.2},{5330,1270,1947.9},
            {5850,1088,1938.2},{5850,1270,1936.9},
            {6370,1088,1948.6},{6370,1270,1950.2},
            {5333,1088,1944.3},{5590,1088,1938.7},{5847,1088,1938.3},
            {5853,1088,1938.2},{5981.5,1088,1939.8},{6110,1088,1942.9},{6367,1088,1948.6},
            {7480,1088,1962.9},{7480,1270,1964.4},
            {8000,1088,1970.7},{8000,1270,1972.5},
            {8520,1088,1967.6},{8520,1270,1969.1},
            {7483,1088,1963},{7611.5,1088,1966.9},{7740,1088,1968.6},{7997,1088,1970.7},
            {8003,1088,1970.7},{8517,1088,1967.6}
        };
        constexpr int Strokes[]={3,2,2,3,5,2,4,2,2,2,2,3,4,2,2,4,4,9,2,2,2,2,2,2,7,2,2,2,2,3,4,2,2,2,4,2};
        int Offset=0;
        for(int Segment:Strokes){
            for(int J=1;J<Segment;++J){
                const V P=Blue[Offset+J-1],Q=Blue[Offset+J];
                const V W=V::CrossProduct(V::UpVector,Q-P).GetSafeNormal2D()*3.;
                Face(RailShade,P-W,Q-W,Q+W,P+W,V::UpVector);
            }
            Offset+=Segment;
        }
    }
#endif
