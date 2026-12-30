// Eigerstrasse 38. The two 45 degree entrances face the lower yard.
// U follows the south wall, D increases uphill toward the playing field.
#if defined(SL_SULGENBACH_BELAG)
            if(Mode==727){
                Paint(8,0,Len,-710,710);
                Paint(6,1250,2724,-710,-666);
                Paint(7,0,Len,-604,-599);
                Paint(7,0,Len,608,614);
                for(double U:{978.,3434.,3500.}){
                    if(U>R || U+52.<L)continue;
                    Paint(1,U,U+52.,-600,-549);
                    for(int K=0;K<7;++K)Paint(2,U+4.+7*K,U+6.+7*K,-598,-551);
                }
                continue;
            }
            if(Mode==728){
                Paint(8,0,1250,-595,595);
                Paint(8,2724,Len,-595,595);
                Paint(6,1208,1250,-349,595);
                Paint(6,2724,2766,-349,595);
                Paint(7,2820,2825,-345,595);
                Paint(7,1146,1151,-345,595);
                continue;
            }
            if(Mode==729){
                Paint(8,0,505,-765,765);
                Paint(8,3470,Len,-765,765);
                Paint(11,505,3470,-765,-484,0.,0.,1);
                Paint(11,505,686,-484,212,0.,0.,1);
                Paint(11,3292,3470,-484,212,0.,0.,2);
                continue;
            }
            if(Mode==730){
                if(Len>4000.){
                    Paint(11,0,Len,-598,598,0.,0.,1);
                    Paint(6,1815,2159,-598,-518);
                }else{
                    Paint(11,0,Len,-1134,1134,0.,0.,3);
                    for(double D:{-1000.,1000.})Paint(5,150,2650,D-2,D+2);
                    for(double U:{150.,1400.,2650.})Paint(5,U-2,U+2,-998,998);
                }
                continue;
            }
#elif defined(SL_SULGENBACH_WEGE)
            if(X==-138600 && (Y==63000 || Y==75600)){
                const FVector South=FVector(1334,627,0).GetSafeNormal(),Uphill(-South.Y,South.X,0);
                auto SchoolSite=[&](double U,double D){return FVector(-135411,72602,0)+South*U+Uphill*D;};
                Segment(SchoolSite(-1250,710),SchoolSite(2944,710),727);
                Segment(SchoolSite(-1250,-595),SchoolSite(2944,-595),728);
                Segment(SchoolSite(-1250,-1955),SchoolSite(2944,-1955),729);
                Segment(SchoolSite(-1250,2018),SchoolSite(2944,2018),730);
                Segment(SchoolSite(-670,3750),SchoolSite(2130,3750),730);
            }
#elif defined(SL_QUARTIER_TRIM)
            // Match only the surveyed school and the courtyard side of the gym.
            if(Foot==1799. && Site.X>-135600. && Site.X< -132450. && Site.Y>70120. && Site.Y<73240.)continue;
            if(Foot==1835. && Site.X>=-133840. && Site.X<=-131750. && Site.Y>=73843. && Site.Y<76225. &&
               (FMath::Abs(Site.X+132746.+.459619*(Site.Y-73853.))<3. ||
                FMath::Abs(Site.Y-73853.-.45982*(Site.X+132746.))<3.))continue;
#else
    void Sulgenbach(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Sheet=[&](int M,double L,double R,double D,double Z,double H){
            Face(M,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        auto Wing=[&](int Course){
            const bool Corner=Course==1;
            const double H=Corner?2151.:2199.;
            Box(AgedLime,-1,Span+1,-2,10,2010,H);
            Box(HonedLimestone,-1,Span+1,-1,12,H,2540);
            for(double Z=H+17.;Z<2536.;Z+=25.)
                Sheet(GraniteBase,1,Span-1,12.8,Z,Z+1.7);
            Sheet(Corner?HonedLimestone:AgedLime,0,Span,8.,2540,3443);
            if(!Corner)for(double U:{18.,Span-18.})Box(CutStone,U-16,U+16,7,16,2540,3442);
            for(double Z:{2541.,2973.,3415.}){
                if(Corner && Z<3400.)continue;
                Box(CutStone,-2,Span+2,3,24,Z-18,Z+10);
                Box(PolishedSill,-3,Span+3,4,31,Z+10,Z+17);
                Sheet(Slate,0,Span,24.2,Z-17,Z-14);
            }
            Box(WornWood,-2,Span+2,-6,46,3432,3451);
            Rod(Zinc,V(0,45,3453),V(Span,45,3453),6.4,7);
        };
        auto Opening=[&](double U,double W,double Sill,double Top,int Shade,int Rows){
            const double L=U-W,R=U+W;
            Sheet(Slate,L-10,R+10,15,Sill-2,Top+12);
            for(double X:{L-7.,R+7.})Box(CutStone,X-7.,X+7.,10,29,Sill,Top+13.);
            Box(HonedLimestone,L-17,R+17,12,32,Top,Top+14);
            Box(PolishedSill,L-17,R+17,10,36,Sill-12,Sill);
            Sheet(GraniteBase,L-15,R+15,36.4,Sill-11,Sill-8);
            if(Shade<93){
                Sheet(DeepGlass,L,R,16,Sill,Top);
                const int Columns=Rows>5?4:3;
                for(int J=0;J<=Columns;++J){
                    const double X=L+J*2.*W/Columns;
                    Sheet(Chalk,X-1.9,X+1.9,20,Sill,Top);
                }
                for(int J=1;J<Rows;++J){
                    const double Z=Sill+(Top-Sill)*J/Rows;
                    Sheet(Chalk,L,R,21,Z-2,Z+2);
                }
            }
            if(Shade>0){
                const double H=Top-(Top-Sill)*Shade*.01;
                Sheet(Linen,L,R,24,H,Top);
                for(double Z=H+3.;Z<Top-2.;Z+=14.)Sheet(Cap,L,R,24.8,Z,Z+.84);
                Box(Alloy,L,R,24,27,H,H+4);
            }
        };
        auto WindowsOn=[&](int N,int Seed){
            for(int K=0;K<N;++K){
                const double X=(K+.5)*Span/N;
                for(int I=0;I<3;++I){
                    const double Z=2264.+422.*I;
                    const int Pattern=(K*3+I*7+Seed)%9;
                    const int Drop=Pattern<2?100:Pattern<5?22+Pattern*13:0;
                    Opening(X,59.,Z,Z+223.,Drop,4);
                }
                if(K%2==0){
                    Sheet(Recess,X-38,X+38,11,2149,2173);
                    for(int J=-3;J<=3;++J)Sheet(Lead,X+J*10-1,X+J*10+1,12,2149,2173);
                }
            }
        };
        auto Down=[&](double U){
            Rod(Lead,V(U,39,2060),V(U,39,3385),5.6);
            Rod(Lead,V(U,39,3385),V(U,46,3453),5.6);
            for(double Z=2200.;Z<3400.;Z+=249.)Rod(Zinc,V(U,39,Z),V(U,39,Z+6.),7.4,6);
            Patina(TEXT("WaterStain_02"),V(U,10,2144),39,104,3,.53);
        };
        // Paired chamfered doors below tall gridded stairwell windows.
        for(int I=0;I<2;++I){
            if(I)Frame(V(-135121,71466,0),V(-135034,71710,0));
            else Frame(V(-133631,72369,0),V(-133388,72285,0));
            const double C=Span*.5,G=I?2128.:2146.;
            Block(C,38,G-19,97,38,19);
            if(!Draw)continue;
            Wing(1);
            Box(CutStone,C-97,C+97,-1,76,G-38,G);
            Box(GraniteBase,C-91,C+91,5,32,G,G+244);
            Box(Oak,C-76,C+76,32,35,G,G+229);
            for(double S:{-1.,1.}){
                const double X=C+37.*S;
                Sheet(WornWood,X-31,X+31,36,G+13,G+92);
                Sheet(WalnutSeat,X-26,X+26,37,G+18,G+87);
                Sheet(DeepGlass,X-31,X+31,36,G+107,G+219);
                for(int J=-1;J<=1;++J)Sheet(Forged,X+J*15-1,X+J*15+1,37,G+108,G+219);
                Rod(Brass,V(C+S*8,40,G+94),V(C+S*8,40,G+126),1.9,6);
            }
            Box(PolishedSill,C-99,C+99,4,37,G+237,G+253);
            for(double Z:{2503.,2923.})Opening(C,78.,Z,Z+322.,0,6);
            for(double U:{C-38.,C+38.})Opening(U,23,3305.,3376.,0,2);
            Patina(TEXT("WallScuffs_02"),V(C+104,12,G+89),39,138,2,.43);
        }
        if(Draw){
            Frame(V(-135411,72602,0),V(-134077,73229,0));
            Wing(0);
            // Blank centre bay and oculus on the broad south return.
            for(int I=0;I<3;++I){
                const double Z=2264.+422.*I;
                for(double X:{212.,435.,1039.,1262.})Opening(X,60,Z,Z+223,I==1?82:100,4);
                if(I<2){
                    Box(CutStone,625,849,8,26,Z-9,Z+237);
                    Sheet(HonedLimestone,637,837,27,Z+5,Z+221);
                    Box(PolishedSill,614,860,9,33,Z+224,Z+243);
                }
            }
            Rod(CutStone,V(737,8,3221),V(737,31,3221),89.,24);
            Rod(GraniteBase,V(737,31,3221),V(737,32,3221),72.,24);
            Rod(HonedLimestone,V(737,32,3221),V(737,33,3221),64.,24);
            Box(PolishedSill,661,813,11,40,3119,3134);
            Down(42.);Down(1430.);
            Patina(TEXT("RisingDamp_01"),V(745,10,2153),221,90,2,.41);
            Patina(TEXT("SillDrip_02"),V(440,12,2217),133,64,2,.44);
            for(int I=0;I<2;++I){
                if(I)Frame(V(-134999,71726,0),V(-135411,72602,0));
                else Frame(V(-134077,73229,0),V(-133665,72352,0));
                Wing(0);WindowsOn(4,4+I);Down(I?49.:Span-49.);
                Patina(TEXT("PlasterPeelBrickM_01"),V(502,10,2157),160,75,3,.29);
                // The existing roof survey resolves three dormers on the east slope.
                if(!I)for(double U:{308.,546.,776.}){
                    Box(AgedLime,U-84,U+84,-125,-19,3458,3570);
                    Sheet(Slate,U-62,U+62,-17,3470,3562);
                    Sheet(Glass,U-53,U+53,-16,3476,3554);
                    Sheet(Chalk,U-1.8,U+1.8,-15,3476,3554);
                    Box(Lead,U-94,U+94,-175,-3,3571,3579);
                }
                if(I)Frame(V(-135575,71210,0),V(-135105,71432,0));
                else Frame(V(-133371,72250,0),V(-132900,72473,0));
                Wing(0);WindowsOn(2,5+I);
                if(I)Frame(V(-135338,70709,0),V(-135575,71210,0));
                else Frame(V(-132900,72473,0),V(-132664,71972,0));
                Wing(0);Opening(Span*.5,67,2264,2487,38,4);
                for(int K=0;K<2;++K)Opening(Span*.5,67,2686+422*K,2909+422*K,0,4);
                if(I)Frame(V(-134889,70139,0),V(-135191,70779,0));
                else Frame(V(-132814,71901,0),V(-132512,71262,0));
                Wing(0);WindowsOn(3,2*I);Down(Span-40.);
                if(I)Frame(V(-134014,70553,0),V(-134889,70139,0));
                else Frame(V(-132512,71262,0),V(-133387,70848,0));
                Wing(0);WindowsOn(4,3*I);Down(I?53.:Span-53.);
            }
            Frame(V(-133381,70835,0),V(-134007,70539,0));
            Wing(0);WindowsOn(3,3);
            Box(CutStone,180,515,5,25,3408,3446);
            for(double U:{55.,Span-55.}){
                const V A(U,18,3422),B(Span*.5,18,3543);
                Rod(WornWood,A,B,12.,4);
                Rod(Zinc,A+V(0,0,12),B+V(0,0,12),4.5,4);
            }
            Rod(WornWood,V(Span*.5,19,3440),V(Span*.5,19,3541),8.,4);
            Box(SbbBlue,40,72,16,21,2358,2385);
            Letter(TEXT("38"),V(56,22,2371),18,FColor::White);

            // Measured rooftop lantern. Four independent clock faces stay
            // oriented to the walls instead of using a billboard in front of it.
            Frame(V(-135411,72602,0),V(-134077,73229,0));
            const V Centre=At(V(720,-1683,0)),LongAxis=Along,NarrowAxis=Out;
            for(int Side=0;Side<4;++Side){
                const V Direction=Side==0?LongAxis:Side==1?-NarrowAxis:Side==2?-LongAxis:NarrowAxis;
                const V CentreFace=Centre+V(-Direction.Y,Direction.X,0)*(Side%2?117.:101.);
                Frame(CentreFace-Direction*100.,CentreFace+Direction*100.);
                Box(Linen,-1,201,-6,4,3888,4322);
                for(double X:{1.,199.})Box(Forged,X-6,X+6,0,8,3889,4324);
                for(int K=0;K<8;++K)Sheet(Lead,43,157,6,3937+14*K,3947+14*K);
                const V Pivot(100,9,4203);
                Rod(Brass,Pivot-V(0,5,0),Pivot,85.,28);
                Rod(Chalk,Pivot,Pivot+V(0,1.,0),79.,28);
                for(int J=0;J<12;++J){
                    const double T=J*PI/6.;
                    const V Aim(FMath::Sin(T),0,FMath::Cos(T));
                    Rod(Forged,Pivot+Aim*57.+V(0,3,0),Pivot+Aim*73.+V(0,3,0),J%3?2.8:4.,4);
                }
                Rod(Forged,Pivot+V(0,5,0),Pivot+V(-39,5,19),3.3,5);
                Rod(Forged,Pivot+V(0,6,0),Pivot+V(51,6,31),2.6,5);
                Rod(Brass,Pivot,Pivot+V(0,10,0),5.,14);
                Box(Forged,-18,218,-4,23,4320,4338);
            }
            Frame(V(-135411,72602,0),V(-134077,73229,0));
            Rod(Forged,V(716,-1681,4546),V(716,-1681,4627),3.5);
            Rod(Brass,V(716,-1681,4578),V(716,-1681,4588),10.,10);

            // Wood mullions, concrete piers and shaded high lights on the gym.
            Frame(V(-132746,73853,0),V(-133833,76218,0));
            Box(AgedLime,0,Span,-2,12,2080,3045);
            Box(GraniteBase,0,Span,-2,17,2080,2385);
            for(int I=0;I<9;++I){
                const double U=177.+211.*I;
                Sheet(FactoryGlass,U-87,U+87,17,2406,2930);
                for(int J=-2;J<=2;++J)Sheet(WornWood,U+J*43.-3,U+J*43.+3,18,2406,2932);
                for(int J=0;J<7;++J)Sheet(WornWood,U-89,U+89,19,2406+86*J,2412+86*J);
                for(double X:{U-97.,U+97.})Box(CutStone,X-11,X+11,12,27,2390,2943);
                Box(PolishedSill,U-98,U+98,12,29,2390,2406);
            }
            for(double U:{2110.,2382.})Opening(U,79,2682,2931,0,4);
            Box(WornWood,-4,Span+4,-8,61,3035,3062);
            Rod(Zinc,V(0,59,3060),V(Span,59,3060),7.,7);
            for(double U:{31.,Span-31.})Rod(Lead,V(U,51,2090),V(U,51,3060),6.);
            Patina(TEXT("WaterStain_03"),V(33,17,2252),61,181,3,.43);
            Frame(V(-131763,74305,0),V(-132746,73853,0));
            Box(AgedLime,0,Span,-1,12,2110,3059);
            for(double U:{211.,521.,831.})Opening(U,78,2723,2932,14,4);
            for(double U:{10.,Span-10.}){
                const V A(U,47,3047),B(Span*.5,47,3240);
                Rod(WornWood,A,B,17,4);
                Rod(Zinc,A+V(0,0,13),B+V(0,0,13),5,4);
                Rod(WornWood,A-V(0,18,145),A,9,4);
                Rod(WornWood,A-V(0,18,118),A*.72+B*.28,8,4);
            }
        }

        Frame(V(-135411,72602,0),V(-134077,73229,0));
        // Avoid spanning the hillside with one platform. The surveyed rise
        // eases at both ends of the outdoor stair.
        constexpr double Rise[]={2158.,2170.,2186.,2202.,2218.,2234.,2250.,2266.,2282.,
                                 2297.,2310.,2324.,2341.,2358.,2369.,2378.,2387.,2394.};
        for(int J=0;J<18;++J){
            const double D=1500.+J*62.,H=Rise[J];
            Block(738,D+31.,H-30.,164,31,30);
            if(Draw){
                Box(GraniteBase,574,902,D,D+62,H-60,H-3);
                Box(CutStone,574,902,D+.2,D+61.8,H-4,H);
                Box(PolishedSill,578,898,D+2,D+5,H,H+.4);
            }
        }
        for(double X:{583.,893.}){
            for(int K=0;K<6;++K){
                const int J=K*3;
                Block(X,1593.+J*62.,Rise[J+1]+43.,4,93,50);
                if(!Draw)continue;
                V A(X,1528.+J*62.,Rise[J]+94.);
                const V B=K==5?V(X,2610,Rise[17]+94.):V(X,1714.+J*62.,Rise[J+3]+94.);
                Rod(Lead,A-V(0,0,112),A,2.7,6);
                Rod(Zinc,A,B,3.1,7);
                if(K==5)Rod(Lead,B-V(0,0,112),B,2.7,6);
            }
        }
        // Concrete table and perforated steel net on the gym side.
        Block(1840,500,2190,137,76,5);
        for(double X:{1758.,1922.})Block(X,500,2150,17,48,36);
        if(Draw){
            for(double X:{1758.,1922.})Box(Concrete,X-17,X+17,452,548,2101,2185);
            Box(CutStone,1703,1977,424,576,2185,2194);
            Box(Myrtle,1703,1977,424,576,2194,2195);
            for(double X:{1705.,1975.})Box(Chalk,X-1,X+1,424,576,2195,2195.3);
            for(double D:{425.,500.,575.})Box(Chalk,1703,1977,D-1,D+1,2195,2195.3);
            for(int K=0;K<42;++K)Box(Zinc,1839,1841,416+K*4,417+K*4,2195,2211);
            Box(Alloy,1839,1841,414,586,2210,2212);
            for(double D:{417.,583.})Rod(Lead,V(1840,D,2188),V(1840,D,2212),2.);
        }

        // Recesses in the street railing line up with the outer passages.
        Block(740,-2717,2184,1360,6,61);
        if(!Draw)return;
        Box(GraniteBase,-620,2100,-2726,-2708,2110,2156);
        Box(HonedLimestone,-622,2102,-2729,-2705,2156,2163);
        for(double Z:{2171.,2241.})Rod(BridgeSteel,V(-620,-2717,Z),V(2100,-2717,Z),2.,6);
        for(int J=0;J<=170;++J){
            const double U=-620.+16.*J;
            Rod(BridgeSteel,V(U,-2717,2161),V(U,-2717,J%10?2241.:2246.),J%10?1.4:3.1,4);
        }
        auto Clip=[&](double A,double B,double D,double Low,double High){
            for(double U=A;U<B;U+=60.){
                const double Z=FMath::Lerp(Low,High,(U-A)/(B-A));
                Box(Pine,U,FMath::Min(U+62.,B),D-34,D+34,Z-13.,Z+52.);
                for(int J=0;J<18;++J){
                    const double S=J%2?1.:-1.;
                    const V P(U+FMath::Fmod(13.*J,58.),D+36.*S,Z+FMath::Fmod(19.*J+U-A,54.));
                    const V T(8.,S,2.),H(-1.,0,7.);
                    Face(J%4?Myrtle:Thyme,P-T,P+H,P+T,P-H,V(0,S,0));
                }
            }
        };
        Clip(-566,2052,-2645,2126,2131);
        Clip(-1013,35,1494,2144,2160);
        Clip(35,507,1494,2160,2149);
        Clip(972,2440,1494,2149,2145);
        const TCHAR* Maple=TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02");
        QuartierProp(Maple,V(-646,-2534,2118),872,70,445);
        QuartierProp(Maple,V(2142,-2535,2118),906,139,434);
        const TCHAR* Pot=TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot");
        QuartierProp(Pot,V(1919,-1124,2125),93,16,73);
        QuartierProp(Pot,V(-371,-1122,2109),89,81,68);
        for(int I=0;I<8;++I)
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_01_SM.lowGrass_04_01_SM"),
                         V(1150.+171.*I,1541,I<4?2153.:2143.),23,118.*I,54);
        auto GroundMark=[&](const TCHAR* Key,V P,double W,double H,float Alpha){
            SLRegion::ApplyPatina(Host,Key,At(P),FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),
                                  W,H,7.,3,Alpha);
        };
        GroundMark(TEXT("LeafScatter_03"),V(-1058,521,2127),176,114,.62f);
        GroundMark(TEXT("ChalkHopscotch_02"),V(345,943,2135),118,245,.67f);
        GroundMark(TEXT("ConcreteCrack_02"),V(1534,561,2125),139,101,.46f);
        GroundMark(TEXT("MudSplash_02"),V(1603,-563,2129),95,116,.37f);
        GroundMark(TEXT("LeafPile_01"),V(2245,1431,2144),79,114,.57f);
        GroundMark(TEXT("GumStains_02"),V(2490,205,2120),75,92,.36f);
    }
#endif
