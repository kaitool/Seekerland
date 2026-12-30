// Freiburgstrasse 7. The campus plan, Uni Bern exterior photographs and
// surveyed canopies inform the two approaches. Only the windbreak is open.
// The link stair and the abstract bronze are original game details.
#if defined(SL_ZMK_PAVING)
            if(Mode==707){
                Paint(8,0,Len,0,1300);
                Paint(11,85,3185,150,760,0.,0.,3);
                Paint(11,3802,4430,22,412,0.,0.,3);
                Paint(3,3832,Len,449,1240);
                for(double U:{3910.,4350.,4790.}){
                    Paint(0,U-4,U+4,488,1160);
                    Paint(0,U,U+418,488,496);
                }
                for(int I=0;I<4;++I)Paint(1,3339,3748,559+6*I,562+6*I);
                continue;
            }
            if(Mode==708){
                Paint(8,0,1790,96,435);
                Paint(11,100,1520,439,853,0.,0.,3);
                Paint(3,1700,4040,25,1368);
                Paint(11,4040,Len,10,1280,0.,0.,3);
                Paint(8,3660,4245,745,1033);
                for(int I=0;I<7;++I){
                    const double U=1880.+258.*I;
                    Paint(5,U,U+7,61,528);
                    if(I<6)Paint(5,U,U+258,61,68);
                }
                continue;
            }
#elif defined(SL_QUARTIER_TRIM)
            if(Site.X> -193000. && Site.X< -188000. && Site.Y> -11100. && Site.Y< -3600.){
                const FVector Rel=Site-FVector(-188385,-10980,0);
                const FVector Unit=FVector(-3056,1384,0).GetSafeNormal2D();
                const double U=FVector::DotProduct(Rel,Unit),D=Rel.Y*Unit.X-Rel.X*Unit.Y;
                if((FMath::Abs(FVector::DotProduct(Unit,N))<.02 && U>0. && U<4361. && D>=-2. && D<82.) ||
                   (FMath::Abs(FVector::DotProduct(Unit,N))>.999 && U>4259. && U<4365. && D<0. && D> -5868.))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-201600 && Y==-12600){
                // Two survey triangles of the projecting door panel only.
                const FVector Unit=FVector(-3056,1384,0).GetSafeNormal2D();
                TArray<int32> Clinic;
                Clinic.Reserve(Indices.Num()+48);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    bool Pane=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Tri[J]]+FVector(X,Y,0);
                        if(FVector::DistSquared2D(Q,FVector(-191501,-9654,0))>1. &&
                           FVector::DistSquared2D(Q,FVector(-191790,-9526,0))>1.)Pane=false;
                    }
                    if(!Pane){Clinic.Append(Tri,3);continue;}
                    WellFragments(Tri,Clinic,[&](FVector Q,int Edge){
                        const double U=FVector::DotProduct(Q+FVector(X+188385,Y+10980,0),Unit);
                        return Edge==0?U-3434.:Edge==1?3654.-U:Edge==2?Q.Z-4364.:4616.-Q.Z;
                    });
                }
                Indices=MoveTemp(Clinic);
            }
#else
    void SitemWest(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Front=[&](){Frame(V(-188385,-10980,0),V(-191441,-9596,0));};
        auto Side=[&](){Frame(V(-192269,-9221,0),V(-189856,-3892,0));};
        Front();
        Box(Stone,3410,3678,-328,133,4250,4388);
        Box(Slate,3407,3433,-329,96,4320,4623);
        Box(Slate,3655,3681,-329,96,4320,4623);
        Box(Slate,3429,3659,-335,-318,4320,4623);
        Box(Slate,3372,3716,-329,540,4616,4636);
        Block(1635,742,4393,1540,13,41);
        Block(4108,405,4378,299,11,33);
        Side();
        // A direct connection across the steepest grade change, leaving
        // the original terrain beside the steps free for the full length.
        for(int I=0;I<=18;++I){
            const double X=980.+34.*I,Z=4390.-18.05*I;
            Box(Stone,I?X:779.,X+34,178,439,3975,Z);
            if(Draw){
                Box(Concrete,I?X-.4:778.,X+34.7,177,440,Z-5,Z+.65);
                Box(PolishedSill,X+30,X+34.7,180,437,Z+.65,Z+1.1);
            }
        }
        Box(Stone,4412,4696,72,480,3810,4072);
        Box(Slate,4337,4775,65,640,4305,4325);
        // Fourteen wedge treads. Share endpoints with each riser and extend
        // the inner and outer cheek down into the measured sloping bank.
        auto Fan=[](double Radius,int I,double Z){
            const double A=I*.098;
            return V(4140+Radius*FMath::Cos(A),480+Radius*FMath::Sin(A),Z);
        };
        for(int I=0;I<14;++I){
            const double Z=4060.-11.*I;
            auto Band=[&](int Id,double R0,double R1,double Rise){
                Face(Id,Fan(R0,I,Z+Rise),Fan(R1,I,Z+Rise),
                    Fan(R1,I+1,Z+Rise),Fan(R0,I+1,Z+Rise),V::UpVector);
            };
            Band(Stone,305,535,0);
            const V L=Fan(305,I+1,Z),R=Fan(535,I+1,Z);
            Face(Stone,L,R,Fan(535,I+1,3820),Fan(305,I+1,3820),Fan(420,I+1,Z)-Fan(420,I,Z));
            for(double Radius:{305.,535.}){
                const V Outside=Fan(Radius,I,Z)-V(4140,480,Z);
                Face(Stone,Fan(Radius,I,Z),Fan(Radius,I+1,Z),
                     Fan(Radius,I+1,3820),Fan(Radius,I,3820),Radius<410.?-Outside:Outside);
            }
            if(!Draw)continue;
            Band(Concrete,307.,533.,.7);
            Band(GraniteBase,304.,320.,1.3);
            Band(GraniteBase,520.,536.,1.3);
            for(double Radius:{313.,527.}){
                Rod(PolishedSill,Fan(Radius,I,Z+18),Fan(Radius,I+1,Z+7),8.,8);
                Rod(Alloy,Fan(Radius,I,Z+96),Fan(Radius,I+1,Z+85),2.25);
                if(!(I%3) || I==13)Rod(Lead,Fan(Radius,I,Z+2),Fan(Radius,I,Z+96),2.,7);
            }
        }
        // A cambered shoe takes up the last 26 cm of crossfall. No high
        // outside lip when the player comes diagonally off the parking area.
        for(int J=0;J<(Draw?2:1);++J){
            const double T=J?.7:0.;
            Face(J?Concrete:Stone,Fan(305,14,3911+T),Fan(535,14,3896+T),
                Fan(535,15,3896+T),Fan(305,15,3911+T),V::UpVector);
        }
        Face(Stone,Fan(305,15,3911),Fan(535,15,3896),Fan(535,15,3820),
             Fan(305,15,3820),-V::ForwardVector);
        if(!Draw)return;
        for(double R:{313.,527.})Rod(Lead,Fan(R,14,3880),Fan(R,14,4002),2.);
        for(double Y:{187.,430.}){
            for(double X:{795.,980.,1150.,1320.,1490.,1592.}){
                const double Z=4390.-FMath::Max(0.,X-980.)*18.05/34.;
                Rod(Forged,V(X,Y,Z-4),V(X,Y,Z+93),2.1);
            }
            Rod(Lead,V(795,Y,4483),V(980,Y,4483),2.6);
            Rod(Lead,V(980,Y,4483),V(1592,Y,4158.1),2.6);
        }
        // Recessed sash rows with shadowed reveals and varied shutter drops.
        auto Lights=[&](double Left,double Right,double Y,double Z,int N,int Seed){
            const double W=(Right-Left)/N;
            Box(Recess,Left,Right,Y,Y+2,Z,Z+191);
            Box(Zinc,Left-5,Right+5,Y+1,Y+23,Z-5,Z+1);
            for(int J=0;J<N;++J){
                const int K=J*17+Seed*11;
                const double L=Left+J*W,R=L+W;
                Face(K%6?Glass:DeepGlass,V(L+6,Y+3,Z+3),V(R-6,Y+3,Z+3),
                     V(R-6,Y+3,Z+189),V(L+6,Y+3,Z+189),V::RightVector);
                Box(Canvas,L,L+11,Y+1,Y+16,Z+1,Z+193);
                Box(Canvas,L+9,R,Y+3.2,Y+9,Z+121,Z+128);
                if(K%7==0 || K%11==1){
                    const double Low=Z+11+(K%5)*26;
                    Box(Louvres,L+11,R,Y+10,Y+12,Low,Z+190);
                    Box(Alloy,L+11,R,Y+13,Y+14,Low,Low+4);
                }
            }
            Box(Canvas,Right-8,Right,Y+1,Y+16,Z,Z+192);
        };
        Front();
        PlasterSkin(PaintedPlaster,0,3355,5,4380,5911,4410);
        PlasterSkin(PaintedPlaster,3731,4361,5,4350,5911,4400);
        PlasterSkin(PaintedPlaster,3384,3704,85,4636,5911,4660);
        Box(Concrete,0,3355,0,7,4240,4413);
        Box(Concrete,3731,4361,0,7,4250,4413);
        for(int I=0;I<4;++I)Lights(67,3298,8,4435+347*I,23,I);
        Lights(4,4358,86,5944,31,14);
        for(double Z:{5903.,6152.})Box(Zinc,-17,4378,0,122,Z,Z+21);
        for(int J=0;J<16;++J)Rod(Alloy,V(J*284.,120,6171),V(J*284.,8,6204),2.5,6);
        Letter(TEXT("Zahnmedizinische Kliniken der Universität Bern"),V(2360,23,4685),39,FColor(58,104,138));
        Letter(TEXT("zmk bern"),V(3544,93,4762),70,FColor(48,126,174));
        // An abstract, broken circular bronze and staff stand in for the artwork.
        auto Coil=[](double A){return V(4090+129*FMath::Cos(A),38+15*FMath::Sin(A*2.),5300+149*FMath::Sin(A));};
        for(int J=0;J<25;++J)Rod(CopperShade,Coil(.2*J-3.),Coil(.2*J-2.8),11.+.37*J,8);
        Rod(Bronze,V(3948,50,5154),V(4232,50,5580),9.,10);
        for(double A:{-2.35,-.72})Rod(Bronze,Coil(A),V(Coil(A).X,5,Coil(A).Z),6.);
        Patina(TEXT("WaterStain_02"),V(4116,5,5016),203,232,1,.27);

        // Shaded public windbreak, dark terrazzo, noticeboard and inner screen.
        Box(ConcourseGranite,3412,3676,-318,134,4388,4389);
        Box(DeepGlass,3433,3655,-318,-316,4389,4616);
        for(double X:{3434.,3544.,3654.})Box(Lead,X-3,X+3,-316,-310,4389,4616);
        for(double Z:{4478.,4494.})Box(Canvas,3434,3654,-315,-312,Z,Z+3);
        for(double X:{3434.,3654.}){
            Box(FactoryGlass,X-2,X+2,-311,82,4389,4615);
            Box(Alloy,X-5,X+5,79,104,4388,4617);
            Rod(Zinc,V(X+FMath::Sign(X-3544.)*44,518,4348),V(X+FMath::Sign(X-3544.)*44,518,4616),6.);
        }
        Box(Lead,3370,3718,67,542,4615.7,4637);
        for(double Y:{-190.,145.,445.})Box(Honey,3502,3586,Y-11,Y+11,4615,4616);
        Box(Zinc,3436,3441,-239,-133,4488,4574);
        for(int I=0;I<3;++I)Box(I==1?RailShade:Canvas,3441,3442,-232+32*I,-204+32*I,4500,4566);
        Box(RedMetal,3746,3785,478,492,4344,4588);
        Letter(TEXT("7"),V(3765,493,4554),30,FColor::White);
        Box(GraniteBase,92,3179,726,759,4310,4436);
        Box(CutStone,92,3179,724,761,4436,4442);
        Box(Concrete,3801,4445,390,422,4290,4413);
        Patina(TEXT("WaterStain_01"),V(3894,422,4388),117,46,2,.47);

        Side();
        // A translucent stair screen between masonry piers. Each group of
        // glass blocks catches a slightly different reflection.
        PlasterSkin(PaintedPlaster,0,1375,102,4240,5903,4375);
        Box(DeepGlass,138,1228,103,108,4322,5747);
        for(int J=0;J<9;++J){
            const double X=146.+119.*J;
            Box(Canvas,X,X+6,108,118,4322,5747);
            for(int K=0;K<9;++K){
                const double Z=4327.+157.*K;
                Face((J+3*K)%5?FactoryGlass:RailShade,V(X+6,110,Z),V(X+118,110,Z),
                    V(X+118,110,Z+153),V(X+6,110,Z+153),V::RightVector);
                for(int N=1;N<=2;++N)Box(Chalk,X+37*N,X+37*N+2,111,113,Z,Z+154);
            }
        }
        for(int J=0;J<36;++J){
            const double Z=4327.+39.25*J;
            Box(Chalk,144,1219,114,116,Z,Z+(J%4?2.:6.));
        }
        Lights(31,1318,104,5944,9,16);
        for(double Z:{5903.,6152.})Box(Zinc,-82,1397,89,174,Z,Z+21);
        PlasterSkin(PaintedPlaster,1377,4371,6,4033,5781,4093);
        PlasterSkin(PaintedPlaster,4738,5864,6,3983,5781,4071);
        Box(Concrete,1377,4364,1,10,3810,4088);
        Box(GraniteBase,4737,5865,1,10,3720,3988);
        for(int J=0;J<5;++J){
            Lights(1425,4334,11,4108+329*J,20,21+J);
            Lights(4800,5827,11,4108+329*J,7,30+J);
        }
        Box(Zinc,1374,5867,3,102,5770,5791);
        Box(FactoryGlass,4405,4709,79,82,4072,4305);
        for(double X:{4408.,4470.,4556.,4642.,4705.})Box(Alloy,X-3,X+3,83,95,4072,4305);
        for(double X:{4547.,4565.})Rod(Lead,V(X,100,4146),V(X,100,4210),2.);
        Box(Alloy,4336,4776,63,643,4304,4327);
        Letter(TEXT("Auditorium"),V(4556,644,4315),16,FColor(49,64,76));
        Rod(LitShade,V(4556,335,4305),V(4556,335,4301),15.,16);
        Box(ConcourseGranite,4412,4696,76,480,4072,4072.6);
        for(double X:{4360.,4758.})Rod(Chalk,V(X,536,3900),V(X,536,4307),6.,10);
        for(double X:{4453.,4667.}){
            Rod(Alloy,V(X,480,4156),V(X,156,4156),2.2);
            Rod(Alloy,V(X,156,4072),V(X,156,4156),2.2);
        }
        Patina(TEXT("WaterStain_01"),V(4328,10,4042),63,83,2,.42);
        for(V P:{V(4200,320,3979),V(4710,810,3942),V(4840,320,3980),V(5080,555,3926)})
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03"),
                P,145,P.X,171);
        for(V P:{V(4200,555,3930),V(4710,1094,3850),V(4840,555,3995),V(5300,320,3927)})
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
                P,43,P.X*.25,98);
        Front();
        const V Hedge[]={{205,610,4373},{403,610,4380},{601,610,4377},{799,610,4374},
            {997,610,4365},{1195,610,4366},{1393,610,4372},{1591,610,4379},
            {1789,610,4379},{1987,610,4374},{2185,610,4369},{2383,610,4365},
            {2581,610,4367},{2779,610,4370},{2977,610,4373},{3175,610,4371}};
        for(const V& P:Hedge)
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Seedling_01.SM_CommonHazel_Seedling_01"),
                P,104.+FMath::Sin(P.X)*11.,P.X*.83,204.);
        QuartierProp(TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Sapling_02.SM_EuropeanHornbeam_Sapling_02"),
            V(4150,215,4360),278,33,216);
        for(V P:{V(3900,215,4357),V(4150,315,4358),V(4350,215,4363)}){
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"),P,57,P.X,133);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_01_SM.lowGrass_04_01_SM"),P,34,P.X*2.,144);
        }
    }
#endif
