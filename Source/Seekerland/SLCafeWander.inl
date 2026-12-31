// Monbijoustrasse 114, Wander. The six staggered bays follow the survey;
// the May 2024 street view and Blumenkaffee-Wanderer photographs inform
// the shop, striped shade and folding tables. The interior fit-out is original.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==2475. && FMath::Abs(Site.X+115237.5)<.6 &&
               FMath::Abs(Site.Y-108586.5)<.6 && N.X<-.98)continue;
            if(Site.X>=-117428. && Site.X<=-117109. && Site.Y>=108360. &&
               Site.Y<=110708. && FMath::Abs(N.X)>.96)continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-126000 && Y==100800){
                // Cut the two shop lights only. Keep the perpendicular return,
                // both piers, the lintels and every upper survey triangle.
                auto CafePoint=[&](FVector Q,bool Second){
                    const double E=Q.X+X+(Second?117189.:117139.);
                    const double D=Q.Y+Y-(Second?110149.:110705.);
                    const double Tx=Second?.0616111253:.0489430896;
                    const double Ty=Second?-.9981002301:-.9988015689;
                    return FVector(E*Tx+D*Ty,D*Tx-E*Ty,Q.Z);
                };
                int CafePlanes[2]={};
                TArray<int32> CafeKept;
                CafeKept.Reserve(Indices.Num()+96);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    auto OnPlane=[&](bool Second){
                        for(int J=0;J<3;++J){
                            const FVector Q=CafePoint(P[Tri[J]],Second);
                            if(FMath::Abs(Q.Y)>.5 || Q.X<-.5 || Q.X>(Second?325.:552.))return false;
                        }
                        return true;
                    };
                    const bool Second=OnPlane(true);
                    if(!Second && !OnPlane(false)){CafeKept.Append(Tri,3);continue;}
                    ++CafePlanes[Second?1:0];
                    WellFragments(Tri,CafeKept,[&](FVector P0,int Edge){
                        const FVector Q=CafePoint(P0,Second);
                        return Edge==0?Q.X-(Second?28.:38.):Edge==1?(Second?295.:514.)-Q.X:
                               Edge==2?Q.Z-(Second?3140.:3107.):3340.-Q.Z;
                    });
                }
                if(CafePlanes[0]==2 && CafePlanes[1]==2)Indices=MoveTemp(CafeKept);
            }
#else
    // Shared tabletop assets for the station, park, Reithalle and Wanderer.
    // These paths are inert unless the respective district requests the mesh.
    struct FCafeKit {
        static constexpr const TCHAR* Espresso=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_EspressoDual.SM_TerrazzoCafeCounterStarter_EspressoDual");
        static constexpr const TCHAR* Kettle=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_GooseneckKtl.SM_TerrazzoCafeCounterStarter_GooseneckKtl");
        static constexpr const TCHAR* Tarts=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_TartPlatterSt.SM_TerrazzoCafeCounterStarter_TartPlatterSt");
        static constexpr const TCHAR* Jug=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CarafePourSet.SM_TerrazzoCafeCounterStarter_CarafePourSet");
        static constexpr const TCHAR* Fern=TEXT("/Game/ParisianStreet/Meshes/SM_Fern_clump_A.SM_Fern_clump_A");
        static constexpr const TCHAR* Pot=TEXT("/Game/ParisianStreet/Meshes/SM_PlanterKit_Pot_A.SM_PlanterKit_Pot_A");
        static constexpr const TCHAR* Crate=TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Milkcrate.SM_BookKit_Milkcrate");
        static constexpr const TCHAR* Glass=TEXT("/Game/ParisianStreet/Meshes/SM_SeatingKit_GlassPicardie_A.SM_SeatingKit_GlassPicardie_A");
        static constexpr const TCHAR* Paperback=TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Paperback_C.SM_BookKit_Paperback_C");
        static constexpr const TCHAR* Atlas=TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Leather_A.SM_BookKit_Leather_A");
    };
    // East side of the Wander stop. Surveyed wall and roof, visual reference
    // May 2024. Sliders, curtains, panel joints and the rail are reconstructed.
    void WanderOst(bool Fine)
    {
        if(!Host)return;
        Frame(V(-115604,106518,0),V(-114871,110655,0));
        auto Grade=[&](double U,double D){return 2996.+.046*(At(V(U,D,0)).Y-109000.);};
        const double RailBegin=697.,RailEnd=Span-15.;
        if(!Fine){
            // The existing annex interrupts the light well at the lower end.
            // Short segments keep the collider within a few cm of the handrail.
            for(int J=0;J<12;++J){
                const double Step=(RailEnd-RailBegin)/12., U=RailBegin+Step*(J+.5);
                Block(U,106,Grade(U,106)+49.,Step*.5,4.,57.);
            }
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Sheet=[&](int Id,double L,double R,double D,double B,double H){
            Face(Id,V(L,D,B),V(R,D,B),V(R,D,H),V(L,D,H),V::RightVector);
        };
        if(!Fine){
            // A continuous basement strip under the level metal fascia. The pavement slopes.
            Sheet(Recess,0,Span,2.,2870.,4222.);
            for(int J=0;J<21;++J){
                const double L=Span*J/21.,R=Span*(J+1)/21.;
                Sheet(FactoryGlass,L+4,R-4,6,2866,3095);
                Box(Concrete,L,L+8,1,21,2871,3106);
                if(J%4==1)Sheet(RedMetal,L+7,R-7,7,3022,3041);
            }
            Box(BridgeSteel,0,Span,1,26,3090,3102);
            Box(BridgeSteel,-5,Span+5,1,32,4213,4230);
            for(double X:{6.,Span-6.})Box(Alloy,X-5,X+5,1,24,3100,4213);
        }
        constexpr int Panels=5;
        for(int Row=0;Row<4;++Row)for(int Bay=0;Bay<Panels;++Bay){
            const double Pitch=(Span-28.)/Panels;
            const double Left=14.+Bay*Pitch,Right=Left+Pitch;
            const double Z=3102.+Row*278.,Sill=Z+80.,Head=Z+239.;
            const bool Reverse=(Bay==1 || Bay==4);
            const double L=Left+(Reverse?32.:345.),R=L+460.;
            const double A=Left+(Reverse?522.:46.),B=A+230.;
            const double Low=Z+119.,High=Z+189.;
            const int Seed=5*Row+Bay;
            // No glass underneath the cladding, and no repeated bay on the survey mesh.
            if(!Fine){
                for(int J=0;J<4;++J){
                    const double X=Left+J*Pitch/4.;
                    Sheet(SageMetal,X+1,X+Pitch/4.-1,13,Z+1,Sill);
                    Sheet(SageMetal,X+1,X+Pitch/4.-1,13,Head,Z+276);
                }
                Sheet(SageMetal,Left+1,FMath::Min(A,L),13,Sill,Head);
                Sheet(SageMetal,Reverse?R:B,Reverse?A:L,13,Sill,Head);
                Sheet(SageMetal,FMath::Max(B,R),Right-1,13,Sill,Head);
                Sheet(SageMetal,A,B,13,Sill,Low);
                Sheet(SageMetal,A,B,13,High,Head);
                Sheet(FactoryGlass,A,B,6,Low,High);
                Sheet(Seed%4==0?DeepGlass:FactoryGlass,L,R,5,Sill,Head);
                Box(BridgeSteel,L,R,3,24,Sill-5,Sill);
                Box(Alloy,A-3,B+3,5,18,Low-5,Low);
                for(double X:{L,L+154.,L+307.,R})Box(PowderSteel,X-3,X+3,4,14,Sill,Head);
                for(double X:{A,A+85.,B})Box(PaleStone,X-3,X+3,4,16,Low,High);
                if((Seed%5)==2)Sheet(Linen,L+3,L+151.,6,Sill+4,Head-34.);
                // Wall-mounted tracks keep a real gap behind each sliding blind.
                for(double H:{Sill+1,Head-2})Box(Alloy,L-30,R+26,12,29,H,H+3.);
                const double Offset=((Bay*11+Row*7)%9)*28.;
                for(double X:{L+Offset,L+Offset+200.})Box(BridgeSteel,X-2,X+2,24,30,Sill,Head);
            }else{
                const double X=L+((Bay*11+Row*7)%9)*28.;
                for(int J=0;J<17;++J){
                    const double H=Sill+5.+J*8.85;
                    const V A0(X,30,H),A1(X+200.,30,H),Flare(0,5.4,-4.9);
                    Face(J%4?BridgeSteel:Alloy,A0,A1,A1+Flare,A0+Flare,V::RightVector);
                }
                if(Row==0 && Bay%2==1)Patina(TEXT("SillDrip_02"),V(A+105,13,Low-19),155,36,12,.36);
            }
        }
        for(int J=0;J<24;++J){
            const double X0=FMath::Lerp(RailBegin,RailEnd,J/24.);
            const double X1=FMath::Lerp(RailBegin,RailEnd,(J+1)/24.);
            auto Rail=[&](double X,double H){return V(X,106,Grade(X,106)+H);};
            if(!Fine){
                Rod(BridgeSteel,Rail(X0,102),Rail(X1,102),2.9,7);
                Rod(BridgeSteel,Rail(X0,12),Rail(X1,12),1.8,5);
                Rod(BridgeSteel,Rail(X0,-3),Rail(X0,102),2.45,6);
                if(J==23)Rod(BridgeSteel,Rail(X1,-3),Rail(X1,102),2.45,6);
            }else for(int I=1;I<10;++I){
                const double X=FMath::Lerp(X0,X1,I*.1);
                Rod(Alloy,Rail(X,12),Rail(X,102),.92,4);
            }
        }
        if(Fine){
            // Grilles over the light well, behind the existing rail. Leave
            // the entire bypass between the rail and the bus shelter clear.
            for(int J=0;J<24;++J){
                const double A=FMath::Lerp(RailBegin,RailEnd,J/24.);
                const double B=FMath::Lerp(RailBegin,RailEnd,(J+1)/24.);
                auto Grate=[&](double U,double D,double H){return V(U,D,Grade(U,D)+H);};
                Face(BridgeSteel,Grate(A,21,1.6),Grate(B,21,1.6),Grate(B,101,1.6),Grate(A,101,1.6),V::UpVector);
                for(int K=0;K<8;++K){
                    const double X=FMath::Lerp(A,B,K/8.),W=K?2.4:5.;
                    Face(Alloy,Grate(X,21,2.1),Grate(X+W,21,2.1),Grate(X+W,101,2.1),Grate(X,101,2.1),V::UpVector);
                }
            }
            // Keep tactile ribs behind the kerb and short of the line 19
            // boarding symbol. +U runs uphill, positive depth points west.
            const V Base(-116227,109000,0);
            Frame(Base,Base+V(178,1000,0));
            auto Band=[&](int Id,double L,double R,double B,double F,double H){
                auto Point=[&](double U,double D){return V(U,D,Grade(U,D)+H);};
                Face(Id,Point(L,B),Point(R,B),Point(R,F),Point(L,F),V::UpVector);
            };
            for(double U:{720.,1091.5,1463.}){
                Band(BridgeSteel,U-63,U+63,-428,-365,1.6);
                for(int K=-8;K<=8;++K)
                    Band(Alloy,U+7*K-1.6,U+7*K+1.6,-424,-369,2.2);
            }
        }
    }

    // Keep the soil, edging and trunks on the same datum as the graded tram corridor.
    void MonbijouTrees(bool South)
    {
        const V T=V(South?.178:.122,1.,0.).GetSafeNormal();
        const double G=South?.046:-.005;
        const V Slope=V(0,-G,1).GetSafeNormal();
        auto Bed=[&](double X,double Y,int Index){
            const V Centre(X,Y,South?2996.+G*(Y-109000.):2056.+G*(Y-67850.));
            Frame(Centre,Centre+T*100.);
            // Only the central stake cluster is solid. The surrounding setts stay walkable.
            Block(0,0,South?79.:43.,South?36.:31.,South?18.:31.,South?81.:45.);
            if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
            auto P=[&](double U,double D,double H){
                const double Dy=U*Along.Y+D*Out.Y;
                // North pit at Sulgenau straddles a survey break. The 66000 row
                // drops to 2036 cm inside the cafe. Keep the doorstep unchanged.
                if(!South && Index==0){
                    const double Dx=U*Along.X+D*Out.X;
                    const double Drop=FMath::Clamp(FMath::Min(X+Dx+121200.,66600.-Y-Dy),0.,600.);
                    H-=29.25*Drop/600.;
                }
                return V(U,D,H+G*Dy);
            };
            auto Tile=[&](int Id,double U,double D,double Size,double H){
                Face(Id,P(U,D,H),P(U+Size,D,H),P(U+Size,D+Size,H),P(U,D+Size,H),V::UpVector);
            };
            for(int I=-4;I<4;++I)for(int J=-4;J<4;++J){
                const bool Soil=I>=-2 && I<2 && J>=-2 && J<2;
                Tile(Soil?WornWood:Graphite,16.*I,16.*J,16.,Soil?1.96:1.58);
                if(Soil)continue;
                const int Pattern=(79+I*7+J*11+Index*3)%13;
                Tile(Pattern==1?GraniteBase:Pattern<4?Concrete:ConcourseGranite,
                     16.*I+.46,16.*J+.46,15.08,2.05+.024*Pattern);
            }
            if(South){
                for(double S:{-1.,1.}){
                    Rod(Oak,P(S*32,0,-2),P(S*32,0,162),4.,7);
                    Rod(Graphite,P(S*32,0,132),P(S*32,0,140),4.25,8);
                    for(double D:{-1.,1.})Rod(Graphite,P(S*32,0,136),P(0,D*10,134),1.5,5);
                }
            }else{
                for(double S:{-29.,29.})for(double D:{-29.,29.}){
                    Rod(Forged,P(S,D,-1),P(S,D,84),1.75,6);
                    if(S<0.)Rod(Forged,P(S,D,82),P(-S,D,82),2.,6);
                    if(D<0.)Rod(Forged,P(S,D,82),P(S,-D,82),2.,6);
                }
            }
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),
                P(Index%2?18.:-15.,16.,1.6),17.+Index,81.*Index,29.);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
                P(Index%2?-17.:17.,-17.,1.6),14.+Index,113.*Index,23.);
            const auto Angle=FRotationMatrix::MakeFromXZ(-Slope,Along*(Index%2?1.:-1.)).Rotator();
            SLRegion::ApplyPatina(Host,Index%2?TEXT("LeafScatter_02"):TEXT("LeafScatter_01"),
                At(P(Index%2?-66.:69.,-21,2)),Angle,96,117,3.,13,.54f);
            if(Index==1)SLRegion::ApplyPatina(Host,TEXT("RootHeave_02"),At(P(78,15,1.8)),Angle,94,71,3.,11,.39f);
        };
        if(South){
            Bed(-115953,107174,0); Bed(-115737,108385,1);
            Bed(-115627,109005,2); Bed(-115276,110974,3);
        }else{
            Bed(-121177,66617,0); Bed(-120884,69019,1);
        }
    }

    // Apron between the six-metre survey triangles and the west edge of
    // the Monbijou footway. Only the two shop fronts share this finish.
    void WanderPaving()
    {
        auto Point=[&](double U,double D){
            const V Q=At(V(U,D,0));
            // Residual heights relative to the sloping road plane. Both
            // changes of diagonal at the 110400 row are visible here.
            const double X=FMath::Max(0.,-117000.-Q.X),Y=Q.Y-110400.;
            const double Rise=Y>0. ? .025*X-.01*Y+.031*FMath::Max(0.,X-Y)
                                   : .056*X-.024*FMath::Max(0.,X-600.-Y);
            return V(U,D,2996.+.046*(Q.Y-109000.)+Rise+1.35);
        };
        const V Road(-116227,109000,0),Normal=V(-1.,.178,0).GetSafeNormal();
        auto Edge=[&](double U){
            return (V::DotProduct(At(V(U,0,0))-Road,Normal)-840.)/(-V::DotProduct(Out,Normal));
        };
        auto Course=[&](double L,double R,double Back){
            // Cut the last tile at the oblique boundary. The main pavement
            // and cycle marking come from BernPreview and own everything beyond.
            const double A=Edge(L),B=Edge(R);
            for(double D=Back;D<FMath::Min(A,B);D+=39.){
                const bool Last=D+47.>=FMath::Min(A,B);
                const double H=Last?A:D+38.5,K=Last?B:D+38.5;
                const int Id=(int(L/25.)+int(D/39.)*3)%11==3?Concrete:HonedLimestone;
                Face(Id,Point(L,D),Point(R,D),Point(R,K),Point(L,H),V::UpVector);
                if(Last)break;
            }
        };
        for(int I=0;I<18;++I)Course(2.+30.5*I,32.+30.5*I,9.);
        for(int I=0;I<11;++I)Course(557.+28.5*I,585.+28.5*I,-61.);
    }

    void WanderEntrance()
    {
        // Timber sliding leaves stacked over the fixed left light. Reuse
        // the existing pane to avoid sorting a second translucent surface.
        for(double X:{90.,182.,271.})
            Box(Oak,X-3,X+3,2,12,3108,3313);
        for(double Z:{3108.,3299.})Box(Oak,87,274,2,12,Z,Z+7);
        Box(Brass,87,274,12,13,3110,3127);
        for(double Z:{3190.,3234.})Rod(Brass,V(262,4,Z),V(262,22,Z),1.7,6);
        Rod(Brass,V(262,22,3187),V(262,22,3237),2.1,8);
        Box(Pine,274,475,8,13,3315,3333);
        Box(Brass,274,475,13,15,3315,3318);
        // Contrasting nosings follow the three existing stone treads.
        for(int I=0;I<3;++I){
            const double D=58.+40.*I,Z=3107.-16.*I;
            Box(PolishedSill,274,474,D-7,D+.3,Z-3,Z+.5);
            Box(Brass,277,471,D-11,D-9,Z,Z+.45);
        }
        Box(Graphite,299,449,-84,-9,3108,3108.55);
        for(int I=0;I<9;++I)Box(Oak,302,446,-80+8*I,-75+8*I,3108.55,3109);

        // Folded fabric scallops under the existing striped valance.
        for(int I=0;I<20;++I){
            const double X=11.+I*26.5;
            const int Cloth=I%2?Linen:Canvas;
            for(int J=0;J<4;++J){
                auto Edge=[&](int K){return V(X+6.625*K,219,3289.-6.*FMath::Sin(PI*K/4.));};
                const V A=Edge(J),B=Edge(J+1),P(A.X,219,3289.2),Q(B.X,219,3289.2);
                Face(Cloth,P,Q,B,A,V::RightVector);
                Face(Cloth,P,A,B,Q,-V::RightVector);
            }
        }

        // Hanging enamel flower at the recessed second bay. The brackets
        // reach the soffit above the display crates, clear of the entrance.
        for(double U:{707.,769.})Rod(Brass,V(U,-39,3328),V(U,-39,3351),1.8,6);
        Box(Brass,692,784,-42,-37,3244,3330);
        Box(Pine,695,781,-37,-36,3247,3327);
        const V Centre(738,-35,3287);
        for(int I=0;I<8;++I){
            const double A=I*PI/4.;
            const V L(34.*FMath::Cos(A),0,34.*FMath::Sin(A)),W(-L.Z*.28,0,L.X*.28);
            Face(Linen,Centre,Centre+L*.68+W,Centre+L,Centre+L*.68-W,V::RightVector);
        }
        Rod(Terracotta,Centre,Centre+V(0,2,0),10.,16);
    }

    void WanderWorkshop()
    {
        // Two pressed-flower studies, on the wall beside the newspaper stand.
        for(double D:{-360.,-169.}){
            Box(Oak,30,34,D-56,D+56,3218,3327);
            Box(Chalk,34,34.6,D-52,D+52,3222,3323);
            const double S=D< -250.?1.:-1.;
            const V Bud(35.6,D+12*S,3293);
            Rod(Myrtle,V(35.6,D-15*S,3232),Bud,.95,5);
            for(double K:{-1.,1.}){
                const V A(35.8,D-4*S,3257),B=A+V(0,27*K,11);
                Face(Pine,A,A+V(0,13*K,12),B,A+V(0,15*K,1),V::ForwardVector);
            }
            for(int I=0;I<7;++I){
                const double T=I*2.*PI/7.;
                const V L(0,19.*FMath::Cos(T),19.*FMath::Sin(T)),W(0,-L.Z*.38,L.Y*.38);
                Face(S>0?Vermilion:Terracotta,Bud,Bud+L*.58+W,Bud+L,Bud+L*.58-W,V::ForwardVector);
            }
            Rod(Brass,Bud,Bud+V(.6,0,0),5.,14);
        }

        // Leave the three plant pots and their shelf clear. Paper bags on
        // the middle shelves have a pinched top and a folded paper closure.
        const bool HasMugs=SLFab::Exists(SLFab::Stoneware);
        for(double X:{100.,243.,741.}){
            for(int I=-2;I<=2;++I){
                if(HasMugs && X==741. && FMath::Abs(I)<=1)continue;
                const double U=X+20.*I,H=3218.+(int(X)+I*3)%8;
                const int Paper=(I+int(X))%3?Linen:Oak;
                Box(Paper,U-8,U+8,-542,-524,3194,H-5);
                Face(Paper,V(U-8,-524,H-5),V(U+8,-524,H-5),V(U+8,-532,H),V(U-8,-532,H),V::RightVector);
                Box(Pine,U-8,U+8,-534,-531,H,H+3);
                Box(I%2?Terracotta:Pine,U-4,U+4,-524,-523.6,3200,3209);
            }
            for(int I=0;I<2;++I){
                const double U=X-50.+I*52.;
                Box(Oak,U,U+47,-547,-520,3152,3180);
                for(double Z:{3161.,3170.})Box(WalnutSeat,U,U+47,-520,-519,Z,Z+1.);
                Box(Brass,U+16,U+31,-520,-518,3174,3177);
            }
        }
        // Walnut battens and a foot rail on the recessed counter face.
        Box(Pine,374,768,-394,-392,3113,3197);
        for(int I=0;I<26;++I)Box(WalnutSeat,379+15*I,385+15*I,-392,-390,3114,3196);
        for(double U:{392.,572.,752.})Rod(Brass,V(U,-392,3124),V(U,-384,3124),1.7,6);
        Rod(Brass,V(392,-384,3124),V(752,-384,3124),2.1,8);
        // Wrapping station with rolls, a cutting edge and ribbon spools.
        Box(Oak,632,747,-451,-396,3205,3209);
        for(double U:{636.,743.})Box(Pine,U-3,U+3,-448,-438,3209,3258);
        for(int I=0;I<2;++I){
            const double H=3220.+25.*I;
            Rod(Alloy,V(630,-443,H),V(750,-443,H),2.,6);
            Rod(I?Linen:Terracotta,V(643,-443,H),V(736,-443,H),9.,12);
        }
        Box(Alloy,638,741,-410,-407,3209,3212);
        for(int I=0;I<3;++I){
            const V A(661+19*I,-422,3209);
            Rod(I?Pine:Vermilion,A,A+V(0,0,11),6.,10);
            Rod(Linen,A+V(0,0,11),A+V(0,0,12),7.,14);
        }
    }

    void CafeWander()
    {
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Left[]={{-117139,110705,0},{-117189,110149,0},{-117248,109820,0},
                        {-117303,109492,0},{-117363,109163,0},{-117425,108837,0}};
        const V Right[]={{-117112,110154,0},{-117169,109825,0},{-117227,109497,0},
                         {-117283,109169,0},{-117341,108843,0},{-117390,108362,0}};
        Frame(Left[0],Right[0]);
        // A continuous open floor sits above the hill. The two shop windows
        // face different directions, so each collision plane uses its own frame.
        Box(Stone,16,548,-566,0,3020,3107);
        Box(Stone,548,860,-566,-73,3010,3107);
        Box(Stone,273,475,0,58,3036,3107);
        Box(Stone,273,475,58,98,3036,3091);
        Box(Stone,273,475,98,138,3036,3075);
        Block(430,-315,3346,414,248,5);
        Block(286,-34,3346,268,36,5);
        Block(23,-282,3229,7,284,127);
        Block(850,-320,3229,10,248,127);
        Block(438,-560,3229,421,8,127);
        Block(159,1,3223,121,4,117);
        Block(491,1,3223,23,4,117);
        Block(571,-420,3156,200,39,49);
        Block(117,-240,3145,52,44,38);
        Block(148,37,3086,108,22,17);
        Block(729,-18,3062,110,22,19);
        Block(738,-143,3127,83,19,20);
        Block(103,145,3104,32,32,36);
        Block(196,211,3101,32,32,36);
        Frame(Left[1],Right[1]);
        Block(161,1,3240,134,4,100);
        Frame(Left[2],Right[2]);
        for(int I=0;I<3;++I)
            Box(Stone,30,210,42.*I,42.*I+42.,2990,3081.-I*16.);
        if(!Draw)return;

        // Keep the dirt masks from the installed plaster and tint this facade only.
        auto* Base=LoadObject<UMaterialInterface>(nullptr,
            TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall"),nullptr,LOAD_NoWarn|LOAD_Quiet);
        auto* Blush=CoatingReady(Base)?UMaterialInstanceDynamic::Create(Base,Host):nullptr;
        if(Blush)Blush->SetVectorParameterValue(TEXT("BaseColorMultiply"),FLinearColor(.96f,.52f,.36f));
        const TCHAR* Olive=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_05_Terracotta_Planter_Olive_Tree.SM_A_05_Terracotta_Planter_Olive_Tree");
        const TCHAR* Bistro=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_02_Round_Patio_Bistro_Table.SM_A_02_Round_Patio_Bistro_Table");
        const TCHAR* Saucer=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CupSaucerPair.SM_TerrazzoCafeCounterStarter_CupSaucerPair");
        const TCHAR* BistroSeat=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_03_Woven_Cafe_Bistro_Chair.SM_A_03_Woven_Cafe_Bistro_Chair");
        const bool HasBistroSeat=SLFab::Exists(BistroSeat);
        const bool HasOlive=SLFab::Exists(Olive);
        const bool HasSaucer=SLFab::Exists(Saucer);
        FBuilder Skin;Skin.Host=Host;
        for(int I=0;I<6;++I){
            Frame(Left[I],Right[I]);
            const double X=Span*.5;
            if(Blush){
                Skin.Frame(Left[I],Right[I]);
                Skin.PlasterSkin(WornPlaster,0,Span,5,3370,4245,3370);
            }else PlasterSkin(WornPlaster,0,Span,5,3370,4245,3370);
            Box(Terracotta,Span-23,Span,4,18,3371,4232);
            if(I>0){
                Frame(Right[I-1],Left[I]);
                Box(Terracotta,0,Span,0,4,3370,4243);
                Box(Chalk,0,Span,0,5,2940,3370);
                Frame(Left[I],Right[I]);
            }
            Box(Concrete,-4,Span+6,-16,98,4226,4245);
            Box(Lead,-5,Span+6,94,101,4231,4254);
            Box(Graphite,-3,Span+4,0,63,3350,3367);
            Box(Zinc,-3,Span+4,61,67,3362,3373);
            for(int J=0;J<3;++J){
                const bool Balcony=I==0 || I==2;
                const double Z=3408.+J*278.,W=I==0?187.:I==5?142.:112.;
                const double Bottom=Balcony?Z:Z+37.;
                Box(Recess,X-W-9,X+W+9,5,11,Bottom-7,Z+218);
                Box((I+J)%4?DeepGlass:Glass,X-W,X+W,11,13,Bottom,Z+211);
                for(int K=0;K<=3;++K){
                    const double Bar=X-W+K*W*2./3.;
                    Box(Oak,Bar-4,Bar+4,11,21,Bottom,Z+213);
                }
                Box(Oak,X-W,X+W,12,20,Z+157,Z+163);
                Box(Zinc,X-W-10,X+W+10,4,30,Bottom-8,Bottom);
                if(J==2 && (I==1 || I==3 || I==5)){
                    const int N=I==1?11:17;
                    for(int K=0;K<N;++K)Box(Alloy,X-W-3,X+W+3,22,25,Z+202-10*K,Z+211-10*K);
                }
                if(Balcony){
                    const double R=I==0?218.:125.,D=I==0?137.:91.;
                    Box(Concrete,X-R,X+R,4,D+7,Z-22,Z);
                    Box(Chalk,X-R,X+R,D-2,D+4,Z+5,Z+79);
                    for(double S:{-1.,1.}){
                        const double U=X+S*R;
                        Box(Chalk,U-3,U+3,6,D,Z,Z+79);
                        Rod(Lead,V(U,D,Z),V(U,D,Z+93),2.6);
                    }
                    for(int K=-7;K<=7;++K)Box(Alloy,X+K*R/8.-1.,X+K*R/8.+1.,D+4,D+6,Z+5,Z+79);
                    Rod(Alloy,V(X-R,D,Z+93),V(X+R,D,Z+93),2.6);
                    if(!I)Herbs(X-77,D+4,Z+77,55,644+J);
                    // The first balcony is deep enough for a full round table.
                    if(!I && !J){
                        if(SLFab::Exists(Bistro))QuartierProp(Bistro,V(X+40,75,Z),76.,0.,92.);
                        if(HasOlive)QuartierProp(Olive,V(X+149,75,Z),128.,0.,86.);
                    }
                }
            }
            if(!I || I==2)Patina(TEXT("WaterStain_03"),V(36,5,3604),49,287,2,.28);
            if(I>=2){
                Box(PaintedPlaster,1,Span-1,.3,6,2930,3350);
                if(I==2){
                    Box(DeepGlass,36,202,7,12,3081,3317);
                    for(double U:{40.,151.,198.})Box(Alloy,U-4,U+4,10,16,3081,3318);
                    Box(Chalk,206,Span-8,6,16,3070,3318);
                    Box(RedMetal,219,275,16,39,3110,3155);
                    Box(Bronze,225,270,39,40,3142,3147);
                    Box(RailBlue,214,306,16,18,3178,3298);
                    Patina(TEXT("PosterTorn_03"),V(260,18,3237),85,111,3,.53);
                    Letter(TEXT("114"),V(101,20,3303),18,FColor::White);
                }else{
                    Box(DeepGlass,15,Span-15,6,9,3047,3314);
                    for(int J=0;J<3;++J)Box(Alloy,X+(J-1)*(X-17)-4,X+(J-1)*(X-17)+4,9,17,3046,3314);
                    Box(Lead,15,Span-15,9,16,3245,3251);
                    Box(PolishedSill,9,Span-9,6,26,3038,3047);
                }
            }
        }
        if(Blush){
            Skin.Parts[Chalk]=MoveTemp(Skin.Parts[WornPlaster]);
            Skin.Commit(Blush,nullptr,17400.f);
        }

        // Full-height panes look into the actual room. No opaque display cards.
        for(int I=0;I<2;++I){
            Frame(Left[I],Right[I]);
            const double L=I?28.:38.,R=I?295.:514.,Z=I?3140.:3107.;
            Box(Chalk,0,L,.5,8,3015,3350);Box(Chalk,R,Span,.5,8,3015,3350);
            Box(Chalk,L,R,.5,8,3340,3350);
            if(I){
                Box(HonedLimestone,L,R,.5,9,3020,Z);
                Box(ShopPane,L,R,-1,1,Z,3340);
            }else{
                Box(ShopPane,L,280,-1,1,Z,3340);
                Box(ShopPane,468,R,-1,1,Z,3340);
                Box(ShopPane,280,468,-1,1,3319,3340);
                Box(Lead,280,468,1,8,3313,3319);
                for(double U:{280.,468.})Box(Alloy,U-5,U+5,-8,11,Z,3340);
            }
            for(double U:{L,R})Box(Chalk,U-5,U+5,-6,9,Z,3340);
            Box(Lead,L,I?R:280.,1,9,3314,3319);
            Box(Chalk,L,R,1,10,3336,3345);
        }
        Frame(Left[0],Right[0]);
        WanderPaving();
        WanderEntrance();
        for(int I=0;I<20;++I){
            const double X=11.+I*26.5;
            const V A(X,16,3345),B(X,218,3304),U(26.5,0,0);
            Face(I%2?Linen:Canvas,A,A+U,B+U,B,V::UpVector);
            Face(I%2?Linen:Canvas,A,B,B+U,A+U,-V::UpVector);
            Box(I%2?Linen:Canvas,X,X+26.5,217,220,3289,3304);
        }
        for(double X:{18.,534.})Rod(Zinc,V(X,8,3239),V(X,218,3302),2.3);
        Box(Pine,18,264,11,14,3283,3310);
        Letter(TEXT("BLUMENKAFFEE  WANDERER"),V(141,15,3296),13,FColor::White);
        Box(Chalk,502,536,86,90,3053,3160);
        for(int I=0;I<4;++I)Letter(*FString::Chr(TEXT("OPEN")[I]),V(519,91,3143-I*23),20,FColor(33,63,47));
        for(double X:{506.,532.})Rod(Oak,V(X,88,3149),V(X,44,3048),2.);

        auto Crate=[&](V Q,int K){
            const double H=K%2?33.:46.;
            Box(Oak,Q.X-31,Q.X+31,Q.Y-23,Q.Y+23,Q.Z,Q.Z+H);
            for(int J=0;J<3;++J)
                Box(WalnutSeat,Q.X-32,Q.X+32,Q.Y+23,Q.Y+25,Q.Z+J*H/3.,Q.Z+(J+1)*H/3.-2.);
            if(K==1 && HasOlive){
                QuartierProp(Olive,Q+V(0,0,H),65.,-5.,43.);
                return;
            }
            QuartierProp(K%2?TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"):
                     TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_04.flower_01_04"),
                     Q+V(0,0,H-3),69.+K*2.,67.*K,68.);
        };
        Crate(V(68,36,3066),1);Crate(V(144,40,3063),2);Crate(V(226,38,3061),3);
        Crate(V(647,-17,3045),4);Crate(V(733,-23,3039),5);Crate(V(810,-19,3035),6);
        Crate(V(686,-140,3108),7);Crate(V(790,-146,3108),8);

        // Keep the original stepped positions. The canvas chairs face +Y in
        // mesh space, with a backrest 19 cm behind the footprint centre.
        for(const V& P:{V(103,145,3068),V(196,211,3065)}){
            Rod(Pine,P+V(0,0,70),P+V(0,0,74),32.,20);
            for(double S:{-1.,1.})Rod(Graphite,P+V(-22*S,0,-5),P+V(22*S,0,71),1.5);
            if(HasSaucer && P.X<150.)QuartierProp(Saucer,P+V(9,5,74),8.,17.,17.);
            else QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),P+V(9,5,74),11.,17.,15.);
        }
        for(const V& P:{V(45,130,3071),V(159,110,3066),V(97,211,3069),V(242,174,3063),V(214,267,3064)}){
            const bool First=P.X<166.;
            const V D=(V(First?103.:196.,First?145.:211.,P.Z)-P).GetSafeNormal2D(),Side(-D.Y,D.X,0),Up=V::UpVector;
            if(HasBistroSeat){
                QuartierProp(BistroSeat,P-V(0,0,2),79.,D.Rotation().Yaw-90.,42.);
                continue;
            }
            for(double S:{-1.,1.}){
                const V BasePt=P+Side*S*18.;
                Rod(Pine,BasePt-D*19.-Up*4.,BasePt+D*17.+Up*45.,1.7);
                Rod(Pine,BasePt+D*19.-Up*4.,BasePt-D*21.+Up*80.,1.7);
            }
            for(int I=-2;I<=2;++I){
                const V Q=P+D*I*7.+Up*45.;
                Face(Pine,Q-Side*20.-D*3.,Q+Side*20.-D*3.,Q+Side*20.+D*3.,Q-Side*20.+D*3.,Up);
            }
            for(double Z:{64.,73.})Rod(Pine,P-D*18.-Side*20.+Up*Z,P-D*18.+Side*20.+Up*Z,3.);
        }

        // Mint rear wall, timber floor, white open shelves and a counter.
        Box(WalnutSeat,28,548,-551,0,3107,3108);
        Box(WalnutSeat,548,840,-551,-78,3107,3108);
        Box(Pine,22,842,-556,-550,3107,3347);
        Box(AgedLime,22,30,-553,0,3107,3347);
        Box(AgedLime,838,846,-553,-73,3107,3347);
        Box(Chalk,22,840,-554,-72,3340,3351);
        Box(Chalk,22,552,-72,0,3340,3351);
        Box(AgedLime,372,770,-458,-394,3108,3199);
        Box(WalnutSeat,371,771,-459,-381,3199,3205);
        Rod(WalnutSeat,V(371,-382.9,3202),V(771,-382.9,3202),2.5,16);
        Rod(Brass,V(371,-381.3,3199),V(771,-381.3,3199),.85,7);
        Box(Chalk,72,162,-280,-201,3108,3183);
        Box(Oak,396,596,-550,-542,3227,3328);
        for(double X:{396.,591.})Box(WalnutSeat,X,X+5,-542,-538,3227,3328);
        for(double Z:{3227.,3323.})Box(WalnutSeat,401,591,-542,-538,Z,Z+5);
        Box(Graphite,401,591,-542,-540,3233,3323);
        Letter(TEXT("Kaffee   &   Kuchen"),V(496,-539,3302),16,FColor::White);
        Box(Brass,426,566,-540,-539,3288,3289);
        Letter(TEXT("Espresso     Milchkaffee"),V(496,-538.8,3276),10.,FColor(241,233,215));
        Letter(TEXT("Minztee     Zitronenkuchen"),V(496,-538.8,3259),10.,FColor(241,233,215));

        // Three work areas on the same slab. Florist to the left, coffee in
        // the middle and ribbon spools on the cutting mat at the right end.
        const TCHAR* Machine=FCafeKit::Espresso;
        const TCHAR* Rack=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_PourOverRack.SM_TerrazzoCafeCounterStarter_PourOverRack");
        const TCHAR* Jug=FCafeKit::Jug;
        const TCHAR* Kettle=FCafeKit::Kettle;
        // Select a mesh only if it can be placed immediately. Cold packages
        // never enqueue a second prop over the batched counter geometry.
        auto Ready=[](const TCHAR* Path){
            auto* Mesh=Cast<UStaticMesh>(FSoftObjectPath(Path).ResolveObject());
            return Mesh && Mesh->GetRenderData();
        };
        auto Turned=[&](int Id,V P,double A,double B,double R){
            Rod(Id,P+V(0,0,A),P+V(0,0,B),R,16);
        };
        auto Demitasse=[&](V P,bool Plate){
            if(Plate){
                Turned(Chalk,P,0,.72,6.8);
                P.Z+=.72;
            }
            Turned(Chalk,P,0,1.1,2.5);
            Turned(Canvas,P,1.1,5.7,3.55);
            Turned(Chalk,P,5.7,6.2,3.8);
            Turned(Oak,P,6.2,6.28,3.17);
            Turned(Graphite,P,6.28,6.32,2.72);
            V Last=P+V(3.3,0,5.);
            for(int I=1;I<=6;++I){
                const double T=I*PI/6.;
                const V Next=P+V(3.3+2.6*FMath::Sin(T),0,3.5+1.5*FMath::Cos(T));
                Rod(Chalk,Last,Next,.48,6); Last=Next;
            }
        };
        auto Beans=[&](V P){
            Turned(ClearPane,P,0,13.,6.5);
            Turned(Oak,P,.4,7.1,6.);
            for(int I=0;I<15;++I){
                const double T=I*2.4,R=I%3==0?2.7:5.1;
                const V Q=P+V(R*FMath::Cos(T),R*FMath::Sin(T),7.3+.36*(I%3));
                Rod(I%2?WalnutSeat:Graphite,Q,Q+V(-FMath::Sin(T),FMath::Cos(T),.4),.71,6);
            }
            Turned(Brass,P,13.,14.,6.7);
            Turned(Bronze,P,14.,14.6,6.1);
        };
        if(Ready(Machine))QuartierProp(Machine,V(557,-426,3205),42.,0.,76.);
        else {
            // Two brass groups, pressure gauge, grate, switches and steam wands.
            Box(Graphite,522,592,-450,-403,3205,3207);
            Box(Alloy,519,595,-452,-400,3207,3213);
            Box(BridgeSteel,520,594,-451,-431,3213,3244);
            Box(Graphite,522,592,-430,-402,3213,3213.5);
            for(int I=0;I<23;++I)Box(Alloy,524+3*I,525+3*I,-430,-403,3213.5,3214);
            Box(PowderSteel,519,595,-452,-403,3235,3246);
            Box(Alloy,520,594,-403,-402,3236,3245);
            Rod(Brass,V(557,-402,3240),V(557,-401,3240),3.6,16);
            Rod(Canvas,V(557,-401,3240),V(557,-400.6,3240),2.92,16);
            Rod(Graphite,V(557,-400.4,3240),V(555,-400.4,3242),.28,5);
            for(double S:{-1.,1.}){
                const double X=557+S*14.;
                Box(Graphite,X-7,X+7,-402,-401,3239,3243);
                for(int I=-2;I<=2;++I)
                    Rod(I?Chalk:Honey,V(X+I*2.5,-401,3241),V(X+I*2.5,-400,3241),.89,14);
                Turned(Alloy,V(X,-414,3229),0.,6.,6.1);
                Turned(Brass,V(X,-414,3229),-2.,0.,4.8);
                Rod(Graphite,V(X,-413,3229),V(X+S*8,-395,3227),1.55,14);
                Rod(Alloy,V(X,-414,3227),V(X,-414,3224),.81,14);
                Demitasse(V(X,-414,3214),false);
                const double U=557+S*32.;
                Rod(Graphite,V(U,-402,3240),V(U,-395,3240),2.4,14);
                Rod(Alloy,V(U,-411,3235),V(U+S*3,-407,3217),.86,14);
                Rod(Brass,V(U,-450,3249),V(U,-408,3249),.68,8);
                for(double Y:{-450.,-408.})Rod(Brass,V(U,Y,3246),V(U,Y,3249),.61,8);
                for(int I=0;I<3;++I)Demitasse(V(557+S*(6.+I*10),-418,3246),false);
            }
        }
        // Grinder in the gap between the two stations, with a glass hopper.
        Box(Graphite,497,516,-448,-410,3205,3208);
        Box(Alloy,498,515,-447,-426,3208,3236);
        Box(PowderSteel,500,513,-426,-420,3223,3234);
        Box(DeepGlass,501,512,-420,-419,3226,3233);
        Box(Canvas,503,510,-419,-418.7,3229,3230);
        Turned(Brass,V(506,-423,3219),0,4,3.);
        Turned(Graphite,V(506,-436,3236),0,4,5.);
        Beans(V(506,-436,3240));
        if(Ready(Rack))QuartierProp(Rack,V(466,-442,3205),30.,0.,54.);
        else for(double X:{456.,474.})Beans(V(X,-438,3205));
        if(Ready(Jug))QuartierProp(Jug,V(468,-405,3205),19.,-17.,18.);
        else Beans(V(468,-405,3205));
        if(Ready(Kettle))QuartierProp(Kettle,V(613,-432,3205),18.,-10.,25.);
        else Beans(V(613,-432,3205));
        for(double X:{509.,525.,541.})Demitasse(V(X,-391,3205),true);
        for(double X:{382.,405.}){
            const V P(X,X==382.?-404.:-430.,3205);
            Turned(Brass,P,0,.8,6.);
            Turned(Alloy,P,.8,5.,1.2);
            Turned(Chalk,P,5.,6.,10.);
            for(int I=0;I<3;++I){
                const V Cake=P+V(4.9*FMath::Cos(I*2.094),4.9*FMath::Sin(I*2.094),6.);
                Turned(I?Oak:Terracotta,Cake,0.,3.1,3.6);
                Turned(Canvas,Cake,3.1,4.,3.35);
                Turned(Vermilion,Cake,4.,5.,1.1);
            }
            Turned(ClearPane,P,6.,13.,9.7);
            Turned(Brass,P,13.,14.5,1.4);
        }
        const V Vase(426,-408,3205);
        Turned(Bronze,Vase,0.,1.2,10.);
        Turned(Brass,Vase,1.2,23.,11.);
        Turned(Brass,Vase,23.,25.,9.7);
        Turned(Bronze,Vase,25.,25.2,8.);
        for(int I=0;I<8;++I){
            const V Tip=V(426,-408,3250+2*I)+V(19.*FMath::Cos(I*2.4),16.*FMath::Sin(I*2.4),0);
            const V Stem(426,-408,3228),Mid=FMath::Lerp(Stem,Tip,.54);
            Rod(Myrtle,Stem,Tip,.72,5);
            const V Leaf(11.*FMath::Cos(I*2.4),9.*FMath::Sin(I*2.4),7.),Side(-Leaf.Y*.3,Leaf.X*.3,0);
            Face(Thyme,Mid,Mid+Leaf*.5+Side,Mid+Leaf,Mid+Leaf*.48-Side,V::RightVector);
            for(int J=0;J<5;++J){
                const V Petal(5.*FMath::Cos(J*1.257),5.*FMath::Sin(J*1.257),1.8),W(-Petal.Y*.38,Petal.X*.38,0);
                Face(I%2?Canvas:Vermilion,Tip,Tip+Petal*.7+W,Tip+Petal,Tip+Petal*.7-W,V::UpVector);
            }
        }
        for(double X:{100.,243.,741.}){
            for(double Z:{3148.,3190.,3232.,3274.})Box(Chalk,X-62,X+62,-550,-518,Z,Z+4);
            for(double S:{-1.,1.})Box(Chalk,X+S*60-2,X+S*60+2,-550,-518,3108,3278);
            Box(Linen,X-55,X+55,-522,-520,3272,3274);
            const TCHAR* Pot=FCafeKit::Pot;
            const TCHAR* Fern=FCafeKit::Fern;
            if(X==243. && SLFab::Exists(Pot) && SLFab::Exists(Fern)){
                QuartierProp(Pot,V(X-30,-533,3236),18.,0.,23.);
                QuartierProp(Fern,V(X-30,-532,3251),17.,0.,33.);
            }else QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(X,-534,3236),34.,X,27.);
        }
        WanderWorkshop();
        if(SLFab::Exists(SLFab::Stoneware)){
            for(int I=-1;I<=1;++I)
                QuartierProp(SLFab::Stoneware,V(741.+20.*I,-533,3194),12.,-27.+I*34.,15.);
        }
        if(SLFab::Exists(SLFab::Napkin))
            QuartierProp(SLFab::Napkin,V(152,-534,3236),2.4,-8.,21.);
        // Florist's rolled kraft paper fits below the lowest drawer. The
        // original shelf and floor remain usable with the optional set absent.
        if(SLFab::Exists(FCafeKit::Crate)){
            QuartierProp(FCafeKit::Crate,V(101,-534,3108),14.8,0.,41.);
            for(int I=0;I<4;++I){
                const V Foot(87.+I*9.,I%2?-539.:-530.,3111.);
                const V Tip=Foot+V(.7*(I-1),0,26.+(I*7)%10);
                Rod(I%2?WarmAshlar:Canvas,Foot,Tip,3.8,14);
                Rod(Oak,Tip,Tip+V(0,0,.09),2.9,14);
            }
        }
        if(Ready(FCafeKit::Glass))
            QuartierProp(FCafeKit::Glass,V(608,-401,3205),8.,24.,8.);
        else Turned(ClearPane,V(608,-401,3205),0.,9.,4.);
        for(double X:{238.,251.})Demitasse(V(X,-529,3236),false);
        for(double X:{58.,76.})Beans(V(X,-535,3236));
        const TCHAR* Tarts=FCafeKit::Tarts;
        if(Ready(Tarts))QuartierProp(Tarts,V(280,-534,3236),6.,0.,36.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(117,-245,3183),4.,-12.,44.);
        if(Ready(Saucer))QuartierProp(Saucer,V(581,-390,3205),8.,0.,16.);
        else Demitasse(V(581,-390,3205),true);

        // A brass pendant, enamel reflector and luminous opal globe. Keep the
        // point light local to the ceiling and the key below the opaque shade.
        const V Socket(496,-348,3310);
        Turned(Brass,Socket,28.,30.,6.);
        Turned(Bronze,Socket,3.,28.,.56);
        Turned(Brass,Socket,-2.,3.,2.4);
        for(int I=0;I<20;++I){
            const double T=I*PI/10.,U=(I+1)*PI/10.;
            const V A(FMath::Cos(T),FMath::Sin(T),0),B(FMath::Cos(U),FMath::Sin(U),0);
            const V Rim=Socket-V(0,0,6.);
            Face(Brass,Socket+A*2.,Socket+B*2.,Rim+B*12.,Rim+A*12.,A+V(0,0,2));
            Face(Canvas,Rim+A*12.,Rim+B*12.,Socket+B*2.,Socket+A*2.,-A-V(0,0,2));
        }
        Turned(Honey,Socket,-6.,-6.6,12.);
        Turned(Honey,Socket,-6.6,-10.,3.5);
        Turned(Honey,Socket,-10.,-11.4,2.75);
        Glow(V(496,-348,3300),1220.f,128.f,2580.f,1850.f);
        SLFab::Spot(Host,At(V(496,-348,3297)),At(V(515,-422,3205)),6200.f,314.f,2820.f,1560.f,true);
        SLFab::Spot(Host,At(V(496,-348,3297)),At(V(496,-540,3280)),2400.f,305.f,3100.f,1750.f);
    }
#endif
