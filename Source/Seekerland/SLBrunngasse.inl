// Brunngasse 58, 56 and 54. Gassenfassaden, Denkmalpflege Bern 2001–04,
// pp. 77–79 and street photographs. A covered public walk follows the bend.
// Keep both residential doors shut and the communal thresholds accessible.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>=-24469. && Site.X<=-22840. && Site.Y>=-26185. && Site.Y<=-25571.){
                const double D=Site.X< -23772.?Site.Y+25572.+(Site.X+24469.)*393./697.:
                    Site.X< -23303.?Site.Y+25965.+(Site.X+23772.)*157./469.:
                    Site.Y+26122.+(Site.X+23303.)*62./463.;
                if(FMath::Abs(D)<7.)continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-25200 && Y==-37800){
                // Three front walls and two short returns. The survey contains
                // both skins of each party wall. Keep all the upper floors.
                int32 BayCounts[5]={};
                TArray<FIntPoint,TInlineAllocator<39>> Slots;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    auto OnWall=[&](double AX,double AY,double BX,double BY,double Tol,double Stop){
                        double End=-1.e7;
                        for(int K=0;K<3;++K){
                            const FVector Q=P[Indices[I+K]]+FVector(X,Y,0.);
                            if(Q.X<FMath::Min(AX,BX)-1 || Q.X>FMath::Max(AX,BX)+1 ||
                                Q.Y<BY-1 || Q.Y>AY+1 ||
                                FMath::Abs((Q.X-AX)*(BY-AY)-(Q.Y-AY)*(BX-AX))>Tol)return false;
                            End=FMath::Max(End,Q.Y);
                        }
                        return End>Stop;
                    };
                    const int Which=OnWall(-24469,-25572,-23772,-25965,5100,-27000)?0:
                        OnWall(-23772,-25965,-23303,-26122,3165,-27000)?1:
                        OnWall(-23303,-26122,-22840,-26184,2990,-27000)?2:
                        OnWall(-23772,-25965,-24039,-26513,790,-26250)?3:
                        OnWall(-23303,-26122,-24083,-27990,2830,-26466)?4:-1;
                    if(Which>=0){Slots.Emplace(I,Which);++BayCounts[Which];}
                }
                if(BayCounts[0]==4 && BayCounts[1]==15 && BayCounts[2]==4 && BayCounts[3]==6 && BayCounts[4]==10){
                    TArray<int32> Kept;
                    int32 NextBay=0;
                    for(int32 I=0;I+2<Indices.Num();I+=3){
                        if(NextBay>=Slots.Num() || Slots[NextBay].X!=I){Kept.Append(&Indices[I],3);continue;}
                        const int Which=Slots[NextBay++].Y;
                        WellFragments(&Indices[I],Kept,[&](FVector Q,int Edge){
                            if(Edge==0)return Q.Z-3640.;
                            if(Edge==1)return (Which<3?4010.:3990.)-Q.Z;
                            if(Which<3)return 1.;
                            const double D=Q.Y+Y+(Which==3?25965.:26122.);
                            return Edge==2?D+319.:-D-42.;
                        });
                    }
                    Indices=MoveTemp(Kept);
                }
            }
#else
    void Brunngasse()
    {
        const V G[]={{-24469,-25572,0},{-23772,-25965,0},{-23303,-26122,0},{-22840,-26184,0}};
        const V B[]={{-24645,-25850,0},{-23918,-26265,0},{-23429,-26424,0},{-22877,-26510,0}};
        const V Apron[]={{28,57,0},{21,55,0},{14,55,0},{8,58,0}};
        const double Z[]={3716.,3704.,3698.,3695.};
        const V Up=V::UpVector,N=V::RightVector;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(V::ZeroVector,V::ForwardVector);
        // Shared vertices through both bends. The alley falls by 21 cm.
        for(int J=0;J<3;++J){
            const V L=G[J]+Up*Z[J],R=G[J+1]+Up*Z[J+1];
            const V A=B[J]+Up*Z[J],C=B[J+1]+Up*Z[J+1];
            const V D=L+Apron[J],E=R+Apron[J+1];
            Face(Slate,A,C,R,L,Up);
            // The eastern pavement dips near the middle of No. 54.
            const int CountSet=J?8:12;
            auto Curb=[&](double H){return FMath::Lerp(D,E,H)-Up*(J==2?8.*(1.-FMath::Abs(2.*H-1.)):0.);};
            for(int K=0;K<CountSet;++K){
                const double H=double(K)/CountSet,V1=double(K+1)/CountSet;
                const V P=FMath::Lerp(L,R,H),Q=FMath::Lerp(L,R,V1),U=Curb(H),W=Curb(V1);
                Face(Slate,P,Q,W,U,Up);
                Face(Stone,U,W,W-Up*92.,U-Up*92.,N);
                if(Draw)Face(HonedLimestone,P+Up*.8,Q+Up*.8,W+Up*.8,U+Up*.8,Up);
            }
            Face(Stone,B[J]+Up*3980.,B[J+1]+Up*3980.,G[J+1]+Up*3980.,G[J]+Up*3980.,-Up);
            if(Draw){
                const V T=Up*.8;
                Face(ConcourseGranite,A+T,C+T,R+T,L+T,Up);
                for(int K=1;K<CountSet;++K){
                    const double H=double(K)/CountSet;
                    const V P=FMath::Lerp(L,R,H)+Up*1.2,Q=Curb(H)+Up*1.2;
                    const V W=(R-L).GetSafeNormal()*1.6;
                    Face(GraniteBase,P,P+W,Q+W,Q,Up);
                }
            }
        }
        for(int K:{0,3}){
            Frame(G[K],B[K]);
            Box(Stone,-1,Span+1,-7,7,3580,4001);
        }
        auto Pane=[&](int M,double L,double R,double Y,double A,double C){
            Face(M,V(L,Y,A),V(R,Y,A),V(R,Y,C),V(L,Y,C),N);
        };
        for(int J=0;J<3;++J){
            Frame(G[J],G[J+1]);
            const double S=Span;
            const int Bays=J?1:2;
            const double W=S/Bays;
            for(int K=0;K<Bays;++K){
                const double X=W*(K+.5),R=W*.5-(J==1?59.:43.);
                Arch(X,9,3888,R,84,78,4026);
                for(double Side:{-1.,1.}){
                    const double Edge=X+Side*W*.5;
                    const double L=Side<0?Edge:X+R,H=Side<0?X-R:Edge;
                    Box(Stone,L,H,-69,9,3600,4026);
                    if(!Draw)continue;
                    Box(GraniteBase,L,H,-71,12,3640,Z[J]+45);
                    const V Foot(X+Side*(R-10),12,Z[J]+43),Head(X+Side*R,12,3891);
                    Face(CutStone,Foot,Foot+V(Side*23,0,0),Head+V(Side*23,0,0),Head,N);
                    Patina(TEXT("WaterStain_02"),V((L+H)*.5,10,Z[J]+102),H-L,132,2,.34);
                }
                if(Draw)Box(HonedLimestone,X-13,X+13,15,26,3969,4004);
            }
            Frame(B[J],B[J+1]);
            Box(Stone,-10,Span+10,-25,0,3570,4012);
            if(!Draw)continue;
            // Deep side-lit shop windows on 54/58; twin doors on 56.
            const double F=Z[J+1];
            Pane(J==1?CutStone:AgedLime,0,Span,1,F,3980);
            for(double U:{Span-111.,117.}){
                if(U<150 && J!=1)continue;
                Box(CutStone,U-75,U+75,2,16,F,F+235);
                Pane(Recess,U-65,U+65,17,F,F+221);
                for(double Side:{-1.,1.}){
                    const double X=U+Side*31.;
                    Box(WalnutSeat,X-30,X+30,17,22,F,F+188);
                    Pane(Oak,X-25,X+25,23,F+23,F+71);
                    Pane(DeepGlass,X-25,X+25,23,F+105,F+173);
                    Rod(Brass,V(U+Side*10,27,F+82),V(U+Side*10,27,F+114),2);
                }
                Pane(Glass,U-60,U+60,18,F+193,F+216);
            }
            if(J!=1){
                const double L=42,R=Span-211;
                Box(Oak,L,R,3,32,F+33,F+213);
                Pane(LitShade,L+7,R-7,33,F+42,F+205);
                Box(PolishedSill,L-6,R+6,1,66,F+27,F+42);
                for(int K=0;K<3;++K){
                    const double X=L+(R-L)*(K+.5)/3.;
                    Box(WalnutSeat,X-34,X+34,34,58,F+42,F+83+(K==1?12:0));
                    QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),
                        V(X,46,F+83+(K==1?12:0)),32.,X,14.);
                }
                Pane(ShopPane,L+5,R-5,62,F+42,F+205);
                for(int K=0;K<4;++K){
                    const double X=L+(R-L)*K/3.;
                    Box(Bronze,X-3,X+3,31,64,F+42,F+210);
                }
            }
            Rod(LitRoom,V(Span*.5,154,3979),V(Span*.5,154,3971),17,16);
            Glow(V(Span*.5,112,3909),J==1?280.f:520.f,337.f,3080.f);
            Frame(G[J],G[J+1]);
            Pane(J==1?CutStone:AgedLime,0,S,3,4026,J?4860:4964);
            Box(HonedLimestone,0,S,3,17,4010,4027);
            Letter(J==0?TEXT("58"):J==1?TEXT("56"):TEXT("54"),V(S-30,16,3880),14,FColor(63,58,53));
            Patina(TEXT("WaterStain_01"),V(S-29,4,4206),55,333,2,.24);
            auto Window=[&](double X,double H,double R,bool AmberBlind){
                Box(CutStone,X-R-8,X+R+8,3,17,H-8,H+178);
                Pane(DeepGlass,X-R,X+R,18,H,H+166);
                if(AmberBlind)Pane(Honey,X-R+2,X-4,19,H+12,H+164);
                Box(Linen,X-2,X+2,19,23,H,H+166);
                for(double T:{55.,113.})Box(Linen,X-R,X+R,19,23,H+T,H+T+3);
                Box(HonedLimestone,X-R-10,X+R+10,3,25,H-12,H-4);
                Box(PolishedSill,X-R-12,X+R+12,6,33,H-4,H);
            };
            auto Guard=[&](double L,double R,double H,int Num){
                for(double X:{L,R})Rod(Forged,V(X,12,H+52),V(X,36,H+52),1.9,6);
                for(double DZ:{0.,52.})Rod(Forged,V(L,36,H+DZ),V(R,36,H+DZ),1.9,6);
                for(int K=0;K<=Num;++K){
                    const double X=L+(R-L)*K/Num;
                    Rod(Forged,V(X,36,H),V(X,36,H+52),1.1,5);
                    if(K==Num)break;
                    auto Scroll=[&](double T){
                        const double A=T*8.,Radius=1.-.86*T;
                        return V(X+(R-L)*(.5-.49*Radius*FMath::Cos(A))/Num,36,H+26+23*Radius*FMath::Sin(A));
                    };
                    for(int Q=0;Q<9;++Q)Rod(Forged,Scroll(Q/9.),Scroll((Q+1)/9.),1.,4);
                }
            };
            for(int K=0;K<3;++K){
                const double H=4054.+K*(J?264.:301.);
                if(J==0)for(int T=0;T<4;++T)Window(100+200*T,H,51,(T+K)%3!=0);
                if(J==1){
                    for(double X:{144.,350.})Window(X,H,54,false);
                    if(K!=1)for(double X:{144.,350.})Guard(X-63,X+63,H,4);
                    else {
                        Box(PolishedSill,77,417,5,36,H-7,H);
                        Guard(77,417,H,10);
                    }
                }
                if(J==2){
                    Window(65,H,32,false);Window(185,H,32,false);
                    if(K<2){Window(310,H,34,false);Window(393,H,34,false);}
                    else{
                        Pane(Recess,260,449,4,H-8,H+182);
                        for(double X:{254.,355.,454.})Box(WornWood,X-6,X+6,5,25,H-6,H+184);
                        Box(Oak,249,459,5,28,H+176,H+189);
                        Guard(258,451,H,6);
                    }
                }
            }
            const double Pipe=S-12,Eave=J==0?4878.:J==1?4817.:4839.;
            Rod(Copper,V(Pipe,24,F),V(Pipe,24,Eave-58),5.5);
            Rod(Copper,V(Pipe,24,Eave-58),V(Pipe,112,Eave-3),5.5);
            for(int K=0;K<5;++K)Rod(Zinc,V(Pipe,24,F+128+K*205),V(Pipe,24,F+135+K*205),7.5);
        }
        Frame(G[0],G[1]);
        Block(207,-34,3750,106,34,41);
        if(Draw){
            // A folding pair at the first opening; leave the through walk free.
            const double H=3714.;
            Rod(Myrtle,V(207,-34,H+71),V(207,-34,H+75),32,20);
            for(double S:{-1.,1.}){
                Rod(Myrtle,V(207+S*19,-34,H),V(207-S*19,-34,H+72),2.8);
                const double X=207+S*71;
                for(double D:{-51.,-18.}){
                    Rod(Forged,V(X-17*S,D,H),V(X+21*S,D,H+79),2);
                    Rod(Forged,V(X+19*S,D,H),V(X-17*S,D,H+44),2);
                }
                for(int K=0;K<5;++K)Box(Oak,X-20+K*8,X-13+K*8,-54,-14,H+42,H+45);
                for(double DZ:{61.,73.})Box(Oak,X+S*18-2,X+S*18+2,-54,-14,H+DZ,H+DZ+7);
            }
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(194,-29,H+75),11.,33.,16.);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(219,-38,H+75),2.,18.,31.);
            Frame(G[2],G[3]);
            Rod(Forged,V(406,5,4126),V(406,134,4126),3.);
            Rod(Forged,V(406,5,4171),V(406,84,4126),2.);
            Rod(Forged,V(406,122,4126),V(406,122,4096),2.);
            Rod(Forged,V(406,122,4097),V(406,122,4092),21,16);
            Rod(LitShade,V(406,122,4091),V(406,122,4052),15,16);
            Rod(Forged,V(406,122,4054),V(406,122,4049),17,16);
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
