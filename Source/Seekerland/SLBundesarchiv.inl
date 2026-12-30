// Federal Archives, Archivstrasse 24. Sandstone east elevation and garden.
// Frontage profiles in cm from the surveyed risalit and restoration photographs.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==1866. && Site.X>-39250. && Site.X< -37980. && Site.Y>66125. && Site.Y<70648.){
                const FVector2D Centres[]={{-38718,69322},{-38402,68212},{-39240,70637},
                    {-38467.5,68687},{-38531,68911.5},{-37984.5,66134.5},{-38249,67090}};
                bool Original=false;
                for(const auto& C0:Centres)
                    if(FMath::Square(Site.X-C0.X)+FMath::Square(Site.Y-C0.Y)<1.){Original=true;break;}
                if(Original)continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            // The old stair is present in the height samples as a sloping hump.
            // Adjust only the four interior vertices beneath the new stone entrance.
            if(S==0 && X==-50400 && Y==63000){
                const FVector Side=FVector(456,-1618,0).GetSafeNormal();
                const FVector East(-Side.Y,Side.X,0);
                for(int J=0;J<P.Num();++J){
                    const FVector Q=P[J]+FVector(X+38567,Y-68777,0.);
                    const double U=Q|Side,D=Q|East;
                    if(FMath::Abs(U)>=470. || D<=35. || D>=520. || Q.Z<=2130. || Q.Z>=2245.)continue;
                    P[J].Z=2173.+.004*U-.011*D;
                    Normals[J]=(FVector::UpVector-.004*Side+.011*East).GetSafeNormal();
                    Tangents[J]=FProcMeshTangent(FVector::CrossProduct(FVector::RightVector,Normals[J]).GetSafeNormal(),false);
                }
            }
#else
    void Bundesarchiv(){
        Frame(V(-38567,68777,0),V(-38111,67159,0));
        const V Up=V::UpVector,Front=V::RightVector;
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // Full width landing and seven risers. Keep the dark anti-slip strips
        // separate from collision, with the thin white line down the centre.
        Block(0,149,2231,239,70,79);
        for(int J=0;J<7;++J){
            const double H=2292.-18.*J,D=219.+35.*J;
            Block(0,D+17.5,(H+2150.)*.5,289,17.5,(H-2150.)*.5);
            if(!Show)continue;
            Box(J%3==1?CutStone:GraniteBase,-289,289,D,D+35,2148,H);
            Box(PolishedSill,-290,290,D+31,D+36,H-2,H+.12);
            Box(Cap,-1.5,1.5,D,D+35,H,H+.4);
            for(double S:{-1.,1.})Box(Graphite,69*S-54,69*S+54,D+21,D+29,H,H+.34);
        }
        struct FSeat {double X,D,G;};
        constexpr FSeat SeatsHere[]={{-577.,287.,2168.1},{577.,287.,2172.2}};
        for(const auto& Q:SeatsHere)Block(Q.X,Q.D,Q.G+18,166,27,28);
        for(double S:{-1.,1.}){
            Block(S*198,169,2502,41,41,210);
            Block(S*307,357,2214,6,102,82);
            Block(S*356,301,2200,19,21,51);
        }
        Block(-310,2040,2314,22,111,164);
        for(double S:{-1.,1.}){
            Block(247*S,376,2241,18,17,21);
            Block(423*S,1496,2280,4,4,138);
        }
        if(!Show)return;
        Box(GraniteBase,-239,239,79,219,2149,2310);
        for(int J=-2;J<=2;++J)Box(PolishedSill,J*95-47,J*95+47,83,219,2310,2310.6);
        Wear(V(47,172,2311),false,75.);
        // Rusticated ground floor, salt-darkened lower courses, stepped cornices.
        auto Wing=[&](double L,double R,double D,bool Mid){
            Box(Stone,L,R,D-95,D,2090,Mid?4410:4206);
            Box(GraniteBase,L,R,D,D+6,2090,2372);
            Box(HonedLimestone,L,R,D,D+18,2357,2387);
            for(int J=0;J<12;++J){
                const double Z=2387.+J*40.;
                Box(J%5?Stone:CutStone,L,R,D,D+13,Z,Z+36.2);
            }
            Box(HonedLimestone,L,R,D,D+26,2866,2917);
            Box(Cap,L,R,D+15,D+38,2915,2927);
            if(!Mid){
                Box(CutStone,L,R,D,D+39,3946,3972);
                Box(Stone,L,R,D,D+56,4053,4082);
                Box(Cap,L,R,D,D+80,4145,4192);
                Box(Zinc,L,R,D+19,D+88,4192,4199);
                for(double X=L+29;X<R-16;X+=63.)
                    Box(CutStone,X-16,X+16,D,D+59,4108,4145);
            }
        };
        for(double S:{-1.,1.})Wing(1932*S-1022,1932*S+1022,-132,false);
        Wing(-844,844,15,true);
        Box(Stone,-244,229,12,78,2295,4443);
        // Wedge-cut arches and a straight glazing bar below the curved fanlight.
        auto RoundLight=[&](double X,double D,double Sill,double Spring,double R,double Rise,bool Grille,int Segs){
            auto P=[&](double T,double W,double Depth){
                const double A=(T-.5)*PI;
                return V(X+(R+W)*FMath::Sin(A),D+Depth,Spring+(Rise+W)*FMath::Cos(A));
            };
            const double W=Grille?54.:24.;
            Box(DeepGlass,X-R,X+R,D+1,D+5,Sill,Spring);
            Box(ShopPane,X-R,X+R,D+5,D+5.6,Sill,Spring);
            for(int J=0;J<Segs;++J){
                const double A=(J+.016)/Segs,B=(J+.987)/Segs;
                const double H=J==Segs/2?W+8.:W;
                const int Id=J==Segs/2?HonedLimestone:J%4==2?CutStone:Stone;
                Face(Glass,P(A,0,5),P(B,0,5),V(X+.03,D+5,Spring),V(X-.03,D+5,Spring),Front);
                Face(Id,P(A,0,20),P(B,0,20),P(B,H,20),P(A,H,20),Front);
                Face(CutStone,P(A,0,3),P(B,0,3),P(B,0,20),P(A,0,20),-Up);
                Face(Cap,P(A,H,-1),P(B,H,-1),P(B,H,20),P(A,H,20),Up);
                if(J%3==1)Rod(Forged,V(X,D+9,Spring),P((J+.5)/Segs,0,9),1.55,5);
            }
            for(double S:{-1.,1.}){
                const double U=X+S*R;
                Box(CutStone,U-8,U+8,D,D+19,Sill,Spring);
                Box(Lead,U-2,U+2,D+8,D+14,Sill,Spring);
            }
            Box(Forged,X-R,X+R,D+7,D+12,Spring-4,Spring+3);
            Box(HonedLimestone,X-R-16,X+R+16,D,D+30,Sill-12,Sill);
            if(!Grille)return;
            for(int K=-4;K<=4;++K){
                const double U=X+R*K*.2;
                Rod(Forged,V(U,D+17,Sill),V(U,D+17,Spring),1.22,5);
            }
            for(double Z:{Sill+22.,Spring-63.})Box(Graphite,X-R,X+R,D+15,D+19,Z,Z+3);
        };
        // Tall iron sash windows, limestone socles and wrought guard baskets.
        auto Balusters=[&](double X,double D,double G,double W){
            Box(CutStone,X-W,X+W,D,D+26,G,G+9);
            Box(Cap,X-W,X+W,D,D+29,G+81,G+93);
            const int N=FMath::Max(2,FMath::FloorToInt(W/15.));
            for(int K=0;K<N;++K){
                const V C(X-W+(K+.5)*2.*W/N,D+13,G);
                Rod(HonedLimestone,C+7.*Up,C+83.*Up,5.3,6);
                Rod(CutStone,C+13.*Up,C+33.*Up,9.,6);
                Rod(CutStone,C+66.*Up,C+75.*Up,8.,6);
            }
        };
        auto ArchedBay=[&](double X,double D){
            RoundLight(X,D,2441,2635,101.,102.,true,15);
            Box(Lead,X-54,X+54,D-5,D+3,2224,2290);
            Box(Recess,X-49,X+49,D+3,D+4,2228,2285);
            for(int K=-3;K<=3;++K){
                const double U=X+K*23.,Bow=22.-K*K*1.99;
                Rod(Forged,V(U,D+23,2444),V(U,D+23+Bow,2481),1.6,6);
                Rod(Forged,V(U,D+23+Bow,2481),V(U,D+23,2584),1.55,6);
                Rod(Lead,V(X+K*12,D+5,2228),V(X+K*12,D+5,2285),1.62,5);
                if(K<3){
                    const double K1=K+1.;
                    Rod(Graphite,V(U,D+23+Bow,2481),V(U+23,D+45-K1*K1*1.99,2481),1.5,6);
                }
            }
        };
        for(double S:{-1.,1.}){
            for(int I=0;I<4;++I){
                const double X=S*(1170.+492.*I),D=-116.;
                ArchedBay(X,D);
                RoundLight(X,D,3033,3807,136,44,false,13);
                for(double H:{3036.,3459.}){
                    Box(Lead,X-136,X+136,D+10,D+16,H+147,H+151);
                    for(double U:{X-83,X,X+83})Box(Lead,U-2,U+2,D+9,D+15,H,H+369);
                }
                for(double U:{X-170,X+170}){
                    Box(CutStone,U-14,U+14,D-17,D+20,2995,3900);
                    Box(Cap,U-19,U+19,D-17,D+30,3890,3914);
                }
                Box(CutStone,X-159,X+159,D,D+30,3397,3431);
                Balusters(X,D+5,2926,143);
                // Bent iron cantilever at each floor break.
                for(int K=0;K<10;++K){
                    auto Point=[&](double T,double H){
                        return V(X-137.+274.*T,D+24+144.*T*(1.-T),H);
                    };
                    Rod(Forged,Point(K*.1,3378),Point(K*.1,3466),2.,6);
                    for(double H:{3376.,3466.})Rod(Forged,Point(K*.1,H),Point((K+1)*.1,H),2.9,6);
                }
                Box(Stone,X-29,X+29,D+51,D+64,3397,3453);
                Rod(Cap,V(X,D+63,3425),V(X,D+71,3425),21.,15);
                Patina(TEXT("WaterStain_01"),V(X+179,D+20,3060),58.,222.,1,.32);
            }
            for(double Y:{920.,2914.}){
                const double U=Y*S;
                Box(CutStone,U-54,U+54,-193,-76,2159,4122);
                for(double Z=2222.;Z<3971.;Z+=43.)Box(Stone,U-55,U+55,-76,-64,Z,Z+39.);
            }
            ArchedBay(S*541,31);
            Patina(TEXT("WaterStain_03"),V(699*S,28,2505),135.,325.,1,.47);
            for(double Y:{258.,773.}){
                const double U=Y*S;
                Box(CutStone,U-55,U+55,13,108,2916,4143);
                for(double Z:{2932.,3004.,4034.,4106.})
                    Box(Cap,U-75,U+75,13,124,Z,Z+27);
                for(int K=-3;K<=3;++K){
                    const V Stem(U+K*15,108,4049);
                    Rod(Stone,Stem,Stem+V(K*5,19,48),8,7);
                }
            }
        }
        // Three bays, paired lower lights, tall upper arches, small attic lights.
        for(double X:{-527.,0.,527.}){
            const double D=X==0.?79.:19.;
            RoundLight(X,D,3043,3243,125,126,false,15);
            for(double S:{-1.,1.}){
                RoundLight(X+S*58.,D+25,3043,3211,53,53,false,9);
                Box(DeepGlass,X+S*74-54,X+S*74+54,D,D+8,3931,4060);
                Box(Lead,X+S*74-2,X+S*74+2,D+8,D+12,3931,4060);
                Box(Lead,X+S*74-56,X+S*74+56,D+8,D+12,3991,3995);
            }
            Rod(HonedLimestone,V(X,D+47,3036),V(X,D+47,3211),7,10);
            RoundLight(X,D,3495,3743,115.,115.,false,15);
            Box(Cap,X-162,X+162,D,D+28,3471,3493);
            Box(Cap,X-162,X+162,D,D+34,3894,3915);
            Box(Lead,X-2,X+2,D+8,D+13,3495,3744);
            Box(Lead,X-113,X+113,D+8,D+12,3631,3636);
            if(X!=0.)Balusters(X,D+10,2927,153);
            for(double S:{-1.,1.}){
                const double U=X+S*135;
                Rod(HonedLimestone,V(U,D+28,3493),V(U,D+28,3754),12.,10);
                Rod(Stone,V(U,D+28,3749),V(U,D+28,3782),17.,10);
                Rod(Cap,V(U,D+16,3840),V(U,D+41,3840),31,16);
                Rod(Stone,V(U,D+40,3840),V(U,D+48,3840),19,16);
            }
        }
        // Recessed oak leaves with drawn brass pulls and a wrought fanlight.
        RoundLight(0,81,2296,2596,133.,120.,false,21);
        for(double S:{-1.,1.}){
            const double X=S*65.;
            Box(WalnutSeat,X-64,X+64,93,101,2297,2596);
            Box(Oak,X-56,X+56,101,104,2310,2588);
            Box(WalnutSeat,X-50,X+50,104,107,2319,2388);
            Box(DeepGlass,X-39,X+39,104,106,2416,2559);
            Box(ShopPane,X-38,X+38,106,107,2417,2558);
            for(int U=-2;U<=2;++U){
                const V Foot(X+U*15,108,2417);
                Rod(Forged,Foot,Foot+141.*Up,1.,6);
            }
            Rod(Brass,V(X*.28,114,2397),V(X*.28,114,2457),2.,8);
            for(double Z:{2398.,2456.})Rod(Bronze,V(X*.28,104,Z),V(X*.28,113,Z),2.,7);
            // Horizontal ring joints with a fine bead above the square pedestal.
            const V Centre(198*S,169,2296);
            Box(GraniteBase,Centre.X-46,Centre.X+46,122,216,2239,2360);
            Box(HonedLimestone,Centre.X-48,Centre.X+48,120,218,2355,2371);
            Rod(CutStone,Centre+75.*Up,Centre+481.*Up,37.,16);
            for(int J=0;J<9;++J){
                const double H=83.+J*44.;
                Rod(HonedLimestone,Centre+H*Up,Centre+(H+40.)*Up,40.5-.29*J,16);
            }
            for(double Z:{2372.,2377.,2758.,2777.})
                Rod(Cap,V(Centre.X,169,Z),V(Centre.X,169,Z+8),43.,16);
            Box(HonedLimestone,Centre.X-55,Centre.X+55,114,224,2785,2811);
            Box(Stone,Centre.X-58,Centre.X+58,111,227,2811,2824);
            Patina(TEXT("WaterStain_01"),V(Centre.X,216,2326),81.,44.,1,.28);
        }
        Box(Stone,-290,290,77,242,2823,2901);
        Box(Cap,-304,304,74,255,2893,2932);
        for(int J=-4;J<=4;++J)Box(HonedLimestone,J*60-14,J*60+14,178,254,2867,2893);
        Balusters(0,215,2931,265);
        Box(Graphite,-176,-143,77,97,2460,2487);
        Letter(TEXT("24"),V(-159,98,2473),17.,FColor::White);
        // Pediment, carved dentils, central shield and stone foliate scrolls.
        Box(CutStone,-841,841,0,127,4142,4337);
        Box(Cap,-943,943,-6,164,4335,4411);
        for(int J=-13;J<=13;++J)Box(Stone,J*65-15,J*65+15,117,178,4291,4343);
        Box(CutStone,-810,810,127,128,4310,4321);
        Face(Stone,V(-884,125,4411),V(884,125,4411),V(10,125,4829),V(-10,125,4829),Front);
        for(double S:{-1.,1.}){
            auto Cornice=[&](double T){return V(S*921*T,148,4842.-428.*T);};
            const V P=Cornice(0.),Q=Cornice(1.),Depth(0,236,0);
            Face(Zinc,P-Depth,Q-Depth,Q,P,Up);
            Rod(Cap,P,Q,25.,6);
            for(int K=1;K<=14;++K){
                const V M=Cornice(K/15.);
                Box(CutStone,M.X-14,M.X+14,108,154,M.Z-61,M.Z-15);
            }
            for(int K=0;K<13;++K){
                auto Wreath=[&](double T){return V(S*(98.+336.*T),137.,4463.+62.*FMath::Sin(PI*T));};
                const V M=Wreath(K/13.);
                Rod(CutStone,M,Wreath((K+1)/13.),9.,6);
                Rod(HonedLimestone,M,M+V(17*S,8,31.-K),7.,6);
            }
        }
        Rod(CutStone,V(0,127,4569),V(0,153,4569),119,24);
        Rod(HonedLimestone,V(0,152,4569),V(0,164,4569),96,24);
        Box(Cap,-19,19,164,179,4494,4644);
        Box(Cap,-75,75,164,179,4550,4588);
        Rod(Zinc,V(0,65,4815),V(0,65,5058),3.5,7);
        // Triple-foot timber benches, bins, paired planters and the sloping
        // wrought handrails keep the central walking line clear.
        for(const auto& Q:SeatsHere){
            for(int I=-1;I<=1;++I){
                const double X=Q.X+I*136.;
                Box(Lead,X-6,X+6,Q.D-19,Q.D+20,Q.G-13,Q.G+42);
                Box(Graphite,X-10,X+10,Q.D-27,Q.D+27,Q.G+34,Q.G+40);
            }
            for(int I=0;I<7;++I){
                const double D=Q.D+I*8.-27.;
                Box(Myrtle,Q.X-166,Q.X+166,D,D+7.3,Q.G+40,Q.G+46);
                for(int J=-1;J<=1;++J){
                    const V P(Q.X+J*136.,D+3.,Q.G+46.);
                    Rod(Alloy,P,P+.26*Up,.82,5);
                }
            }
            for(int I=0;I<3;++I)
                Box(GreenCedar,Q.X-166,Q.X+166,Q.D-29,Q.D-23,Q.G+46+I*8,Q.G+53+I*8);
            const double S=Q.X<0.?-1.:1.,X=356.*S,G=2169.+1.5*S;
            Box(Alloy,X-19,X+19,280,322,G-7,G+71);
            Box(Zinc,X-21,X+21,279,324,G+70,G+76);
            Box(Graphite,X-17,X+17,284,318,G+76,G+77);
            Box(Recess,X-14,X+14,322,323,G+50,G+64);
            const V A(307*S,246,2371),B(307*S,456,2264);
            Rod(Forged,A,B,2.1,7);
            Rod(Forged,A-135.*Up,A,2.2,7);
            Rod(Forged,B-105.*Up,B,2.2,7);
            Rod(Brass,B,B+5.*Up,3.3,14);
            const V Pot(247*S,376,2220);
            Rod(GraniteBase,Pot,Pot+31.*Up,16.5,14);
            Rod(CutStone,Pot+29.*Up,Pot+37.*Up,23.,14);
            Rod(Recess,Pot+35.*Up,Pot+37.4*Up,19.,14);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),Pot+36.*Up,36.,S*58.,62.);
            for(int I=0;I<14;++I){
                const double T=I*2.4+S;
                const V End=Pot+V((9+I)*FMath::Cos(T),(9+I)*FMath::Sin(T),60.+(I*13)%15);
                Rod(Myrtle,Pot+36.*Up,End,1.1,5);
                for(int J=0;J<4;++J){
                    const V Petal(4*FMath::Cos(T+J*PI*.5),4*FMath::Sin(T+J*PI*.5),1.);
                    const V Cross=V::CrossProduct(Up,Petal)*.58;
                    Face(I%3?Vermilion:Oxblood,End,End+Petal+Cross,End+1.5*Petal,End+Petal-Cross,Up);
                }
            }
            const V L(423*S,1496,S>0.?2159.38:2163.11);
            Rod(Graphite,L-7.*Up,L+242.*Up,3.7,8);
            Rod(Lead,L+239.*Up,L+253.*Up,7,14);
            Rod(LitShade,L+252.*Up,L+305.*Up,15.,14);
            Rod(Cap,L+281.*Up,L+306.*Up,19.,14);
            Rod(Zinc,L+306.*Up,L+310.*Up,21.,14);
        }
        // Black and white marker seen edge-on from the centre of the garden.
        Box(Graphite,-332,-288,1929,2151,2150,2480);
        for(int I=0;I<6;++I){
            const double Z=2174.+51.*I;
            for(int J=0;J<4;++J)if((I+J)%2==0){
                const double D=1929.+J*55.5;
                Box(Chalk,-332.5,-287.5,D,D+55.5,Z,Z+51.);
            }
            if(I%2==0)Box(Chalk,-332,-288,2151,2151.6,Z,Z+51.);
        }
        // Keep the tall mapped crowns. Additional understorey sits away from both paths.
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),
                     V(-1937,1325,2146),375.,149.,507.);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                     V(1651,1349,2219),464.,-23.,580.);
        QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_01.flower_04_01"),
                     V(-679,1400,2159),58.,37.,102.);
    }
#endif
