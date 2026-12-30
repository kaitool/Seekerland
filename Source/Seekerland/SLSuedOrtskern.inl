// Wabern, Kirchstrasse 208. Entrance, belfry stair and planted parvis.
// Kirchenvisite exterior photographs; porch fit-out interpreted. Keep the
// existing tower clock, nave, annex, roof survey and stair-side map tree.
#if defined(SL_QUARTIER_TRIM)
            {
                const double DX=Site.X+16792.,DY=Site.Y-199818.;
                const double U=-.831552173*DX-.555446652*DY,D=.555446652*DX-.831552173*DY;
                if((U>0 && U<2417 && FMath::Abs(D)<3.) ||
                   (U>150 && U<1855 && D> -265 && D< -250))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-25200 && Y==189000){
                // A single surveyed plane seals the covered gallery. Fail closed if
                // this tile changes. Retain both jambs, the buried base and the fascia.
                TArray<int32,TInlineAllocator<5>> Porch;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    bool Plane=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Indices[I+J]]+FVector(X,Y,0);
                        if(Q.X< -18334 || Q.X> -16792 || Q.Z<5008 || Q.Z>5777 ||
                           FMath::Abs((Q.X+16792.)*1030.-(Q.Y-199818.)*1542.)>120.){Plane=false;break;}
                    }
                    if(Plane)Porch.Add(I);
                }
                if(Porch.Num()==5){
                    TArray<int32> Kept;
                    Kept.Reserve(Indices.Num()+72);
                    for(int32 I=0;I+2<Indices.Num();I+=3){
                        if(!Porch.Contains(I)){Kept.Append(&Indices[I],3);continue;}
                        WellFragments(&Indices[I],Kept,[&](FVector Q,int Edge){
                            if(Edge==0)return Q.Z-5380.;
                            if(Edge==1)return 5720.-Q.Z;
                            const double U=(Q.X+X+16792.)*(-.831552173)-(Q.Y+Y-199818.)*.555446652;
                            return Edge==2?U-96.:1776.-U;
                        });
                    }
                    Indices=MoveTemp(Kept);
                }
            }
#else
    void SuedOrtskern(){
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(V(-16792,199818,0),V(-18334,198788,0));
        const V Up=V::UpVector,Front=V::RightVector;
        // Broad tread runs on the two sides of the hollow in the survey.
        // Box collision mirrors the visible top faces on a headless server.
        auto Solid=[&](int Mat,double L,double R,double B,double F,double Z,double H){
            Block((L+R)*.5,(B+F)*.5,(Z+H)*.5,(R-L)*.5,(F-B)*.5,(H-Z)*.5);
            if(Draw)Box(Mat,L,R,B,F,Z,H);
        };
        Solid(GraniteBase,-475,1820,-250,460,5270,5430);
        Solid(WornPlaster,94,1780,-252,-223,5410,5736);
        for(double X:{96.,1776.})Solid(CutStone,X-19,X+19,-223,18,5430,5720);
        for(double X:{516.,936.,1356.})Solid(CutStone,X-15,X+15,-15,15,5430,5720);
        Solid(Lamella,65,1810,-250,72,5717,5741);
        auto Flight=[&](double L,double R,int N,double Run,double Rise){
            for(int I=0;I<N;++I){
                const double D=460.+I*Run,Z=5430.-(I+1)*Rise;
                Solid(CutStone,L,R,D,D+Run,5280,Z);
                if(!Draw)continue;
                Box(PolishedSill,L,R,D+Run-3,D+Run+1,Z-4,Z+.2);
                for(int J=1;J<3;++J){
                    const double U=L+(R-L)*(J/3.)+(I%2?22.:-15.);
                    Box(Graphite,U-.38,U+.38,D+.2,D+Run-3,Z,Z+.15);
                }
            }
        };
        Flight(-310,-16,6,46,14);
        Flight(982,1462,3,42,14);
        Solid(Masonry,-986,-348,488,579,5300,5462);
        Solid(Masonry,39,912,464,568,5300,5472);
        Solid(PowderSteel,-900,-579,513,531,5462,5600);
        Solid(WalnutSeat,187,428,-220,-176,5458,5475);
        for(double U:{-329.,3.})Block(U,592,5402,146,19,18,V(0,276,-91));
        if(!Draw)return;
        Box(PolishedSill,-475,1820,445,461,5416,5430.25);
        // Flat UV cut-stone flags, shallow staggered seams above the solid slab.
        for(int J=0;J<10;++J){
            const double D=-222.+J*68.;
            for(int K=0;K<21;++K){
                const double A=-475.+K*115.-(J%2?53.:0.);
                const double L=FMath::Max(-475.,A),R=FMath::Min(A+113.8,1820.);
                if(R-L<3. || (J<5 && L<54.))continue;
                const double Z=5430.31;
                Face((K+J*7)%11?HonedLimestone:Concrete,V(L,D,Z),V(R,D,Z),V(R,D+66.8,Z),V(L,D+66.8,Z),Up);
            }
        }
        // Gable above the pent roof. Offset the cut-stone lights in deep reveals.
        for(int K=0;K<2;++K){
            const double A=K?1089.:159.,B=K?1853.:1089.;
            const double H=K?6664.:6365.,G=K?6419.:6664.;
            Face(PaintedPlaster,V(A,-237,5865),V(B,-237,5865),V(B,-237,G),V(A,-237,H),Front);
            Face(Lamella,V(A,-270,H),V(B,-270,G),V(B,-151,G),V(A,-151,H),-Up);
            Face(PowderSteel,V(A,-270,H+9),V(A,-151,H+9),V(B,-151,G+9),V(B,-270,G+9),Up);
            Face(Graphite,V(A,-151,H-9),V(A,-151,H+10),V(B,-151,G+10),V(B,-151,G-9),Front);
        }
        for(int I=0;I<3;++I){
            const double U=1012.+77.*I;
            Box(CutStone,U-34,U+34,-239,-219,6052,6340);
            Box(Recess,U-24,U+24,-220,-218,6060,6331);
            Box(DeepGlass,U-20,U+20,-218,-217,6067,6325);
            for(double Z:{6154.,6239.})Box(Bronze,U-20,U+20,-217,-215,Z,Z+2);
            Box(PolishedSill,U-36,U+36,-224,-204,6045,6054);
        }
        Patina(TEXT("WaterStain_03"),V(1086,-236,5975),265,133,2,.22);
        Box(Lamella,55,2417,2,79,5739,5750);
        Rod(Graphite,V(54,80,5745),V(2425,80,5745),8);
        for(int I=0;I<37;++I){
            const double A=76.+64.*I;
            Box(Oak,A,A+7,2,72,5722,5739);
        }
        for(double A:{131.,1800.,2372.}){
            Rod(Zinc,V(A,38,5400),V(A,38,5704),5);
            Rod(Zinc,V(A,38,5704),V(A,80,5745),5);
            for(double Z:{5472.,5624.})Box(Graphite,A-6,A+6,1,44,Z,Z+3);
        }
        PlasterSkin(WornPlaster,1796,2416,6,5282,5737,5320);
        Box(CutStone,1796,2416,1,11,5250,5370);
        QuartierWindow(2080,7,5459,232,191,4,1);
        Patina(TEXT("WaterStain_01"),V(2077,7,5404),224,101,2,.27);
        // Each outer return lands on the surveyed gable. Raking wood soffits.
        for(double X:{159.,1853.}){
            const double H=X<500.?6365.:6419.;
            Face(PaintedPlaster,V(X,-270,5865),V(X,-237,5865),V(X,-237,H),V(X,-270,H),V(X-1000.,0,0));
        }
        for(int J=0;J<28;++J){
            const double U=105.+J*61.;
            Box(Oak,U,U+6,-222,63,5710,5717);
        }
        for(double X:{516.,936.,1356.}){
            Box(GraniteBase,X-19,X+19,-19,19,5430,5478);
            Box(PolishedSill,X-20,X+20,-20,20,5706,5717);
            Patina(TEXT("WaterStain_02"),V(X,15.5,5518),29,74,2,.22);
        }
        for(double X:{725.,1147.}){
            Box(Recess,X-157,X+157,-223,-218,5430,5685);
            Box(CutStone,X-166,X+166,-226,-202,5682,5698);
            for(double U:{X-150.,X+150.}){
                Box(CutStone,U-9,U+9,-220,-202,5430,5684);
            }
            for(double S:{-1.,1.}){
                const double C=X+S*58.;
                Box(WalnutSeat,C-56,C+56,-219,-210,5432,5650);
                for(int J=-3;J<4;++J){
                    const double U=C+14.*J;
                    Box(Oak,U-.72,U+.72,-211,-208,5445,5650);
                }
                Box(Brass,C-55,C+55,-210,-207,5434,5446);
                Box(DeepGlass,C-41,C+41,-209,-206,5560,5634);
                const double U=X+S*14.;
                for(double H:{5514.,5548.})Rod(Brass,V(U,-210,H),V(U,-195,H),1.5);
                Rod(Brass,V(U,-195,5512),V(U,-195,5550),1.9);
            }
            Box(FactoryGlass,X-137,X+137,-217,-211,5655,5678);
            for(double U:{X-62.,X+62.})Box(Oak,U-2,U+2,-212,-210,5654,5680);
            Rod(Graphite,V(X,-92,5719),V(X,-92,5698),13,14);
            Rod(LitRoom,V(X,-92,5698),V(X,-92,5695),11,14);
            Box(Recess,X-132,X+132,-183,-106,5430.45,5431);
        }
        for(double U:{213.,403.})Box(Graphite,U-4,U+4,-219,-181,5430,5459);
        Box(WalnutSeat,187,428,-222,-215,5483,5514);
        for(double U:{305.,1564.})QuartierWindow(U,-222,5531,206,131,4,6);
        // Broad steps with continuous inclined cheek stones, not floating rails.
        for(double U:{-329.,3.}){
            const double L=U-19.,R=U+19.;
            Face(Concrete,V(L,460,5466),V(R,460,5466),V(R,736,5375),V(L,736,5375),Up);
            for(double C:{L,R})Face(CutStone,V(C,460,5300),V(C,460,5466),V(C,736,5375),V(C,736,5300),V(C-U,0,0));
            Box(CutStone,L,R,732,736,5300,5375);
            Box(CutStone,L,R,459,462,5300,5466);
        }
        Box(CutStone,-996,-348,479,586,5455,5468);
        Box(CutStone,32,922,461,576,5469,5479);
        for(double X:{-873.,-606.})Box(Graphite,X-4,X+4,511,532,5467,5614);
        Box(CopperShade,-912,-568,505,543,5600,5609);
        Box(DeepGlass,-892,-586,530,533,5504,5595);
        for(int J=0;J<6;++J){
            const double X=-883.+48.*J;
            Box(J%3?Canvas:OchreBrick,X,X+43,533,534,5511,5587);
            for(int K=0;K<5;++K)Box(Bronze,X+4,X+27+(K+J)%4*3,534,534.5,5522+K*6,5523+K*6);
        }
        Letter(TEXT("Reformierte Kirche Wabern"),V(-739,535,5488),18,FColor(245,234,202));
        for(int J=0;J<7;++J)
            QuartierProp(TEXT("/Game/A_Surface_Footstep/Geometry/SM_Bush.SM_Bush"),
                V(104.+124.*J,517+8*(J%2),5474),68+(J*13)%19,55.*J,114);
        for(double U:{-941.,-498.,212.,612.,850.})
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
                V(U,U<0.?547.:560.,U<0.?5466.:5477.),27,17.*U,47);
        Patina(TEXT("WaterStain_03"),V(-801,579,5424),217,74,2,.27);
        Patina(TEXT("WaterStain_01"),V(811,568,5410),163,109,2,.24);
        // Thin mast and weather vane above the surveyed belfry apex.
        const V Pole(-193,-144,8243);
        Rod(Graphite,Pole-Up*9.,Pole+Up*247.,3.5);
        Rod(Copper,Pole+V(-52,0,190),Pole+V(52,0,190),2.1);
        for(int J=0;J<5;++J){
            const double X=-39.+J*11.;
            Rod(Copper,Pole+V(X,0,190),Pole+V(X+13,0,219+J*7),5,6);
        }
        Rod(Bronze,Pole+Up*141.,Pole+Up*163.,10,14);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
