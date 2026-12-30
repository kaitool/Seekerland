// South-facing Schifflaube. The same measured edges govern the wall cuts,
// the suppression of generic trim and the bays. Elevations are absolute cm.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>12320. && Site.X<19340. && Site.Y>2030. && Site.Y<3910.){
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && (X==0 || X==12600) && Y==0){
#else
    void Schifflaube(){
#endif
        struct FMatteLot {
            double X0,Y0,X1,Y1,Sill,Eaves;
            int Bays,Axes,Levels,Open;
        };
        constexpr FMatteLot Row[]={
            {12330,3897,13188,3807, 74,896, 2,5,2,1},
            {13188,3807,13702,3752, 69,1139,2,3,3,0},
            {13702,3752,14115,3711, 61,1114,1,2,3,1},
            {14120,3710,14482,3664, 63,856, 1,2,2,0},
            {14482,3664,15089,3565, 66,874, 2,3,2,1},
            {15135,3558,15716,3430, 53,1184,1,3,3,1},
            {15730,3427,16309,3285, 49,1307,2,3,3,1},
            {16309,3285,16698,3191, 24,1149,1,2,3,0},
            {16719,3184,17079,3073, 45,1131,1,2,3,1},
            {17080,3073,17788,2807, 41,1157,2,4,3,1},
            {17783,2781,18421,2506, 41,953, 2,4,2,0},
            {18434,2532,18976,2285, 46,1328,2,3,3,1},
            {18966,2235,19328,2040, 25,1161,1,2,3,0}
        };
#if defined(SL_QUARTIER_TRIM)
        bool HasLaube=false;
        for(const auto& Lot:Row){
            if(Site.X<Lot.X0-2. || Site.X>Lot.X1+2.)continue;
            const double Dy=(Site.X-Lot.X0)*(Lot.Y1-Lot.Y0)/(Lot.X1-Lot.X0);
            if(FMath::Abs(Site.Y-Lot.Y0-Dy)<2.){HasLaube=true;break;}
        }
        if(HasLaube)continue;
    }
#elif defined(SL_QUARTIER_PORTAL)
        // Only surveyed, coplanar front triangles. Leave party walls, roofs
        // and the short returns at the four changes of alignment intact.
        TArray<int32> Kept;
        Kept.Reserve(Indices.Num()+360);
        for(int J=0;J<Indices.Num();J+=3){
            const int32* Tri=Indices.GetData()+J;
            const FVector Start=P[Tri[0]]+FVector(X,Y,0);
            bool Cut=false;
            if(Start.X>=12328. && Start.X<=19330. && Start.Y>=2038. && Start.Y<=3899.)
                for(const auto& Lot:Row){
                    if(!Lot.Open || Start.X<Lot.X0-2. || Start.X>Lot.X1+2.)continue;
                    const FVector Base(Lot.X0-X,Lot.Y0-Y,Lot.Sill);
                    const FVector Edge(Lot.X1-Lot.X0,Lot.Y1-Lot.Y0,0);
                    const double Width=Edge.Size();
                    const FVector U=Edge/Width,Facing(-U.Y,U.X,0);
                    bool OnFront=true;
                    for(int K=0;K<3;++K){
                        const FVector Q=P[Tri[K]]-Base;
                        if(FMath::Abs(Q|Facing)>1.5 || (Q|U)<-2. || (Q|U)>Width+2.){OnFront=false;break;}
                    }
                    if(!OnFront)continue;
                    WellFragments(Tri,Kept,[&](FVector Point0,int Side0){
                        const FVector Q=Point0-Base;
                        const double Along0=Q|U;
                        return Side0==0?Along0-43.:Side0==1?Width-43.-Along0:Side0==2?Q.Z+85.:303.-Q.Z;
                    });
                    Cut=true;break;
                }
            if(!Cut)Kept.Append(Tri,3);
        }
        Indices=MoveTemp(Kept);
    }
#else
        const V Front=V::RightVector,Up=V::UpVector;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        int LotIndex=-1;
        for(const auto& Lot:Row){
            ++LotIndex;
            Frame(V(Lot.X0,Lot.Y0,Lot.Sill),V(Lot.X1,Lot.Y1,Lot.Sill));
            const double H=Lot.Eaves-Lot.Sill,C=Span*.5,Pitch=Span/Lot.Bays;
            const int32 Ashlar=LotIndex%3==0?WarmAshlar:LotIndex%3==1?CutStone:PaleStone;
            const double Spring=209.+5.*(LotIndex%3),Rise=Lot.Bays==1?43.:54.;
            const bool Parked=LotIndex==0 || LotIndex==9;
            if(Lot.Open){
                // The paired arches share a sheltered space behind the pier.
                Block(C,-97, -32,C-42,102,32);
                Block(C,-198,149,C-40,14,155);
                Block(C,-96,302,C-40,105,12);
                Block(C,-24,272,C-40,35,22);
                for(double U:{45.,Span-45.})Block(U,-95,139,10,106,154);
                if(Lot.Bays==2)Block(C,-23,140,55,34,153);
                if(Parked)Block(Pitch*.5,-151,58,90,24,58);
            }
            if(!Draw)continue;
            auto Panel0=[&](int32 Id,double L,double R,double D,double Z0,double Z1){
                Face(Id,V(L,D,Z0),V(R,D,Z0),V(R,D,Z1),V(L,D,Z1),Front);
            };
            if(Lot.Open){
                Box(GraniteBase,42,Span-42,-204,5,-65,0);
                Box(AgedLime,41,Span-41,-215,-197,-3,312);
                Box(Stone,41,Span-41,-200,-53,290,307);
                for(double U:{45.,Span-45.})Box(CutStone,U-10,U+10,-200,-56,-3,295);
                for(int I=0;I<Lot.Bays;++I){
                    const double U=(I+.5)*Pitch;
                    Box(CutStone,U-63,U+63,-198,-188,0,225);
                    Panel0(WalnutSeat,U-52,U+52,-187,1,214);
                    Panel0(DeepGlass,U-41,U+41,-186,99,203);
                    for(double V0:{U-14,U+14})Box(Oak,V0-1,V0+1,-186,-183,98,205);
                    Box(Oak,U-43,U+43,-186,-183,149,152);
                    Box(Brass,U+39,U+47,-187,-181,79,85);
                    Box(Brass,U+29,U+44,-181,-178,82,84);
                }
                if(Parked)Cycle(Pitch*.5-54,-150,LotIndex?Oxblood:Myrtle,0.);
                if(LotIndex==5 || LotIndex==8){
                    Box(Terracotta,66,104,-180,-142,0,27);
                    Box(KilnRed,64,106,-182,-140,24,30);
                    Box(WalnutSeat,68,102,-178,-144,30,31);
                    QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),V(85,-161,30),36,32,46);
                }
            }
            // Low voussoirs with recessed joints, darker soffits and a proud key.
            for(int I=0;I<=Lot.Bays;++I){
                const double L=FMath::Max(1.,I*Pitch-55.),R=FMath::Min(Span-1.,I*Pitch+55.);
                Box(Ashlar,L,R,-56,8,-62,310);
                Box(GraniteBase,L,R,-53,12,-62,38);
                Box(PolishedSill,L,R,-51,14,Spring-12,Spring);
                for(double Z=66;Z<Spring-14;Z+=34.)Panel0(Stone,L,R,8.3,Z,Z+1.);
                if(I==0)Patina(TEXT("WaterStain_01"),V(30,8,123),46,157,2,.46);
            }
            for(int I=0;I<Lot.Bays;++I){
                const double U=(I+.5)*Pitch,R=Pitch*.5-55.;
                if(!Lot.Open){
                    Panel0(Recess,U-R,U+R,2,-61,Spring+Rise+4);
                    for(int K=0;K<14;++K){
                        const double L=U+R*(K/7.-1.);
                        Panel0(K%4?Myrtle:GreenCedar,L+.55,L+R/7.-.55,3,-60,Spring+Rise+3);
                    }
                    Box(Forged,U-2,U+2,3,5,-42,Spring+4);
                    for(double Z:{47.,Spring-36.})for(double Side:{-1.,1.}){
                        const double Mid=U+Side*(R-23.);
                        Box(Forged,Mid-23,Mid+23,3,6,Z,Z+5);
                        Rod(Lead,V(Mid,6,Z+2.5),V(Mid,8,Z+2.5),1.8,6);
                    }
                    Box(Brass,U+9,U+16,3,8,87,95);
                }
                auto ArchPoint=[&](double T,double W,double D){
                    return V(U-(R+W)*FMath::Cos(T),D,Spring+(Rise+W)*FMath::Sin(T));
                };
                const int N=Lot.Bays==1?17:13;
                for(int K=0;K<N;++K){
                    const double T0=K*PI/N,T1=(K+1)*PI/N;
                    const V A=ArchPoint(T0,0,8),B=ArchPoint(T1,0,8);
                    Face(Ashlar,A,B,V(B.X,8,310),V(A.X,8,310),Front);
                    Face(CutStone,A,A-64.*Front,B-64.*Front,B,V(U,0,Spring-55)-(A+B)*.5);
                    Face(Ashlar,B-64.*Front,A-64.*Front,V(A.X,-56,309),V(B.X,-56,309),-Front);
                    const double D=K==N/2?18.:13.+K%2,W=K==N/2?31.:21.;
                    const V P0=ArchPoint(T0+.006,0,D),P1=ArchPoint(T1-.006,0,D);
                    const V P2=ArchPoint(T1-.006,W,D),P3=ArchPoint(T0+.006,W,D);
                    Face(K==N/2?PolishedSill:K%4?Ashlar:PaleStone,P0,P1,P2,P3,Front);
                    Face(Ashlar,P0,P1,P1-(D-8)*Front,P0-(D-8)*Front,-Up);
                    Face(Ashlar,P2,P3,P3-(D-8)*Front,P2-(D-8)*Front,Up);
                }
            }
            const int32 PlasterFinish=LotIndex%4==2?WarmAshlar:LotIndex%3?AgedLime:WornPlaster;
            const double Storey=(H-313.)/Lot.Levels;
            Box(PlasterFinish,1,Span-1,-2,5,311,H-4);
            Box(Ashlar,1,Span-1,4,16,304,318);
            Box(WornWood,0,Span,1,38,H-14,H-2);
            Rod(Zinc,V(2,40,H-4),V(Span-2,40,H-4),5,8);
            for(int K=0;K<Lot.Levels;++K){
                const double S=339.+Storey*K+Storey*.092,T=S+Storey*.635;
                for(int I=0;I<Lot.Axes;++I){
                    const double X=(I+.5)*Span/Lot.Axes,W=Lot.Axes==5?41.:44.;
                    const int Variation=I+K*5+LotIndex*7;
                    const bool Grille=LotIndex==0 || LotIndex==9 || LotIndex==10;
                    Panel0(Variation%7==3?Glass:DeepGlass,X-W,X+W,6,S,T);
                    Box(PolishedSill,X-W-7,X+W+7,4,22,S-8,S);
                    Box(Ashlar,X-W-6,X+W+6,5,14,T,T+7);
                    for(double Side:{-1.,1.}){
                        const double Edge=X+Side*(W-1.);
                        Box(Linen,Edge-2,Edge+2,6,11,S,T);
                        if(Grille)continue;
                        const bool Closed=(Side<0 && Variation%13==7);
                        const double Size=Closed?W:FMath::Min(W,Span/Lot.Axes*.5-W-10.);
                        const double A=Closed?X-W:X+Side*(W+4.)+(Side<0?-Size:0.);
                        const int32 Shutter=LotIndex%3==1?Canvas:Louvres;
                        Box(Shutter,A,A+Size,Closed?13.:6.,15,S+2,T-2);
                        for(double Z=S+11;Z<T-6;Z+=11.)
                            Face(Shutter,V(A+3,16,Z),V(A+Size-3,16,Z),V(A+Size-3,15,Z+6),V(A+3,15,Z+6),Front);
                        for(double Z:{S+18.,T-17.})Panel0(Forged,A+3,A+Size-3,16.1,Z,Z+1.8);
                    }
                    Box(Linen,X-1.7,X+1.7,6,11,S,T);
                    for(double F:{0.,.36,.69,1.})Panel0(Linen,X-W,X+W,11.3,S+F*(T-S)-1.4,S+F*(T-S)+1.4);
                    if(Grille){
                        for(double Z:{S-5.,S+22.}){
                            Box(Forged,X-W-6,X+W+6,38,40,Z,Z+1.7);
                            for(double Side:{-1.,1.}){
                                const double A=X+Side*(W+5.);
                                Box(Forged,A-1,A+1,5,40,Z,Z+1.7);
                            }
                        }
                        for(int J=-4;J<=4;++J){
                            const double A=X+J*W*.245;
                            Rod(Forged,V(A,39,S-4),V(A,39,S+23),.82,4);
                        }
                        if(K==0 && I%3!=2)Herbs(X,20,S,W-7,1+3*Variation);
                    }
                }
            }
            if(LotIndex%3!=2){
                const double A=14.;
                Rod(Graphite,V(A,20,-51),V(A,20,H-51),5,8);
                Rod(Graphite,V(A,20,H-51),V(A,40,H-4),5,8);
                for(double Z=31.;Z<H-70.;Z+=239.)
                    Rod(Forged,V(A,20,Z),V(A,20,Z+4),6,8);
                Patina(TEXT("WaterStain_03"),V(A+5,5,H-134),39,228,3,.37);
            }
        }
    }
#endif
