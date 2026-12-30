// Tram-Museum, Seftigenstrasse 48. Swiss survey in cm. Public open-day
// interpretation based on Bern Welcome / BERNMOBIL historique photographs.
#if defined(SL_QUARTIER_TRIM)
            {
                const double RemE=Site.X+142777.,RemS=Site.Y-125377.;
                const double U=-.704715908*RemE-.709489598*RemS,D=.709489598*RemE-.704715908*RemS;
                if(U>=-32. && U<1710. && D>=-3545. && D<=2. &&
                   (D> -2. || D< -3540. || U< -22. || U>1701.))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(X==-151200 && (Y==113400 || Y==126000) && (S==0 || (S==2 && Y==126000))){
                auto Remise=[&](FVector Q){
                    Q+=FVector(X+142777,Y-125377,0);
                    return FVector(-.704715908*Q.X-.709489598*Q.Y,.709489598*Q.X-.704715908*Q.Y,Q.Z);
                };
                // The original DEM rises by a metre at the back. Trim inside
                // the wall toes on BOTH tiles. The solid slab overlaps each rim.
                TArray<int32> Kept;
                Kept.Reserve(Indices.Num()+900);
                int Gates=0;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    const int32* Tri=Indices.GetData()+I;
                    const FVector A=Remise(P[Tri[0]]),B=Remise(P[Tri[1]]),Third=Remise(P[Tri[2]]);
                    const double L=FMath::Min3(A.X,B.X,Third.X),FarU=FMath::Max3(A.X,B.X,Third.X);
                    const double Back=FMath::Min3(A.Y,B.Y,Third.Y),Front=FMath::Max3(A.Y,B.Y,Third.Y);
                    if(S==0){
                        if(L>=1688. || FarU<=-10. || Back>=-72. || Front<=-3524.){Kept.Append(Tri,3);continue;}
                        WellFragments(Tri,Kept,[&](FVector Q,int Edge){
                            const FVector K=Remise(Q);
                            return Edge==0?K.X+10.:Edge==1?1688.-K.X:Edge==2?K.Y+3524.:-72.-K.Y;
                        });
                    }else if(L>-.1 && FarU<1676. && Back>-.1 && Front<.1){
                        ++Gates;
                        WellFragments(Tri,Kept,[&](FVector Q,int Edge){
                            const FVector K=Remise(Q);
                            return Edge==0?K.X-310.:Edge==1?1368.-K.X:Edge==2?K.Z-4180.:4625.-K.Z;
                        });
                    }else Kept.Append(Tri,3);
                }
                if(S==0 || Gates==3)Indices=MoveTemp(Kept);
            }
#else
    void TramMuseum(){
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V OriginNE(-142777,125377,4204),EndNW(-143958,124188,4204);
        Frame(OriginNE,EndNW);
        const V Up=V::UpVector,Front=V::RightVector,Right=V::ForwardVector;
        auto Solid=[&](int Mat,double L,double R,double B,double D,double Z,double H){
            Block((L+R)*.5,(B+D)*.5,(Z+H)*.5,(R-L)*.5,(D-B)*.5,(H-Z)*.5);
            if(Draw)Box(Mat,L,R,B,D,Z,H);
        };
        Solid(Concrete,-23,1701,-3540,34,-164,0);
        Solid(Concrete,294,1384,34,650,-47,-5);
        for(double X:{-6.,1685.})Solid(GraniteBase,X-17,X+17,-3540,-9,0,121);
        Solid(GraniteBase,-23,1701,-3540,-3508,0,121);
        Solid(GraniteBase,286,325,-51,30,0,422);
        Solid(GraniteBase,1353,1392,-51,30,0,422);
        Solid(WalnutSeat,52,205,-385,-326,0,84);
        Block(1438,-3095,42,34,34,42);
        const double Track[]={481.,839.,1197.},Nose[]={-734.,-894.,-647.},Length[]={1195.,1400.,895.};
        for(int I=0;I<3;++I){
            const double X=Track[I],D=Nose[I],W=I==2?100.:109.;
            const double CarLength=Length[I]-47.;
            Block(X,D-CarLength*.5,156,W,CarLength*.5,156);
            Block(X,D+22,73,12,22,38);
            Block(X-99,D+86,47,25,21,47);
        }
        Solid(Lamella,1530,1658,-785,-717,0,84);
        Solid(CutStone,74,339,-2778,-2708,0,49);
        Solid(CutStone,1164,1496,-2688,-2620,0,49);
        if(!Draw)return;
        PlasterSkin(PaintedPlaster,-40,310,4,-59,422,0);
        PlasterSkin(PaintedPlaster,1368,1724,4,-59,422,0);
        Box(PaintedPlaster,-44,1723,-10,18,421,557);
        Box(Graphite,-97,1780,-8,83,548,565);
        Box(Lamella,-97,1780,-2,80,541,548);
        for(int J=0;J<28;++J)Box(Oak,-55+66*J,-47+66*J,18,76,531,545);
        Letter(TEXT("TRAM"),V(587,20,482),59,FColor(34,29,25));
        Letter(TEXT("MUSEUM"),V(995,20,482),59,FColor(34,29,25));
        Box(RedMetal,728,771,19,22,460,503);
        for(double X:{303.,1372.}){
            Box(PowderSteel,X-22,X+22,-52,36,3,421);
            for(double Z:{84.,195.,312.})Box(Graphite,X-24,X+24,36,39,Z,Z+6);
        }
        Box(PowderSteel,311,1367,-39,38,413,435);
        for(int I=0;I<5;++I)Box(Graphite,327,1350,-12,1,416+I*4,417+I*4);
        for(double X:{27.,1634.}){
            Rod(Zinc,V(X,18,-27),V(X,18,542),5);
            for(int J=0;J<4;++J)Box(Graphite,X-6,X+6,4,23,J*132+30,J*132+34);
            Patina(TEXT("WaterStain_01"),V(X<100?91.:1582.,5,84),108,167,2,.26);
        }
        Box(WornPlaster,-15,291,-12,-1,-5,540);
        Box(WornPlaster,1389,1690,-12,-1,-5,540);
        // Interior skins keep the survey's outward-facing triangles intact.
        for(double X:{-16.,1695.}){
            const double S=X<0.?1.:-1.;
            Face(AgedLime,V(X,-3538,110),V(X,0,110),V(X,0,558),V(X,-3538,558),Right*S);
            for(int J=0;J<6;++J){
                const double D=-3425.+J*561.,A=X+3*S;
                for(double F:{X-S*24.,A}){
                    const int Mat=F==A?LitShade:FactoryGlass;
                    Face(Mat,V(F,D,342),V(F,D+330,342),V(F,D+330,449),V(F,D,449),Right*(F==A?S:-S));
                }
                Box(CutStone,X-32,X+32,D-7,D+337,335,342);
                for(int K=0;K<5;++K)Box(PowderSteel,X-28,X+28,D+82.5*K-2,D+82.5*K+2,342,451);
            }
        }
        Box(PaintedPlaster,-19,1699,-3539,-3523,112,553);
        Box(Lamella,-20,1700,-3538,-16,548,556);
        for(int J=0;J<8;++J){
            const double D=-151.-J*463.;
            Box(PowderSteel,-10,1686,D-6,D+6,466,475);
            for(int K=0;K<12;++K){
                const double X=-9.+141.*K;
                Rod(PowderSteel,V(X,D,K%2?548:470),V(X+141,D,K%2?470:548),3,5);
            }
            for(double X:{222.,662.,1017.,1462.}){
                Rod(Graphite,V(X,D,469),V(X,D,443),1.3,5);
                Box(PowderSteel,X-8,X+8,D-133,D+90,438,444);
                Box(LitRoom,X-6,X+6,D-132,D+89,435,438);
            }
        }
        Glow(V(836,-525,398),4300.f,827.f,4120.f,3250.f);
        Glow(V(894,-3000,388),3300.f,744.f,3930.f,3100.f);
        // Static displays. Metre-gauge tracks continue beneath the apron.
        // Lengths including buffers from the fleet sheets, bodywork stylised.
        const TCHAR* Numbers[]={TEXT("647"),TEXT("621"),TEXT("37")};
        const TCHAR* Names[]={TEXT("Restaurant"),TEXT("Ostring"),TEXT("Extrawagen")};
        for(int I=0;I<3;++I){
            const double X=Track[I],D=Nose[I],B=D-Length[I]+47.,W=I==2?100.:109.;
            const double Rn=I==2?12.:32.,F=D-Rn;
            const int Green=I==1?Myrtle:GreenCedar;
            for(double T:{X-50.,X+50.}){
                Box(Graphite,T-6,T+6,-3463,34,.1,.36);
                Box(Zinc,T-3,T+3,-3463,34,.36,1.);
                Box(Graphite,T-6,T+6,34,644,-4.9,-4.7);
                Box(Zinc,T-3,T+3,34,644,-4.7,-4.);
            }
            Box(Graphite,X-W+22,X+W-22,B+19,F,45,73);
            Box(Green,X-W,X+W,B,F,72,166);
            Box(Canvas,X-W,X+W,B,F,166,177);
            Box(Oak,X-W+8,X+W-8,B+4,F,176,185);
            Box(Canvas,X-W,X+W,B,F,284,307);
            Box(Zinc,X-W-3,X+W+3,B-2,F,305,311);
            Box(PowderSteel,X-W+18,X+W-18,B+49,F-35,311,332);
            Box(DeepGlass,X-W,X+W,B,B+6,177,284);
            for(double S:{-1.,1.}){
                const double A=X+S*W;
                const int Panes=I==2?7:11;
                const double Bay=(F-B)/Panes;
                Face(ShopPane,V(A,B,176),V(A,F,176),V(A,F,286),V(A,B,286),Right*S);
                for(int J=0;J<=Panes;++J){
                    const double Y=B+Bay*J;
                    Box(Canvas,A-3,A+3,Y-4,Y+4,173,285);
                    if(J==0 || J==Panes-1){
                        Box(WalnutSeat,A-2,A+2,Y+4,Y+Bay-4,73,170);
                        Rod(Brass,V(A+S*5,Y+15,91),V(A+S*5,Y+15,232),1.7,5);
                        Box(Zinc,A-10,A+10,Y+3,Y+Bay-3,49,54);
                    }
                }
                Box(Brass,A-1,A+1,B,F,159,161);
                Box(WalnutSeat,A-S*48.-19,A-S*48.+19,B+140,F-151,181,198);
                Box(WalnutSeat,A-S*31.-3,A-S*31.+3,B+140,F-151,198,224);
                for(double Y:{B+Length[I]*.31,B+Length[I]*.69})
                    Rod(Brass,V(A-S*62,Y,181),V(A-S*62,Y,284),1.3,5);
                // Round the cab with five short fascia segments on each side.
                auto Corner=[&](int J,double Z){
                    const double T=PI*.1*J;
                    return V(X+S*(W-Rn+Rn*FMath::Cos(T)),F+Rn*FMath::Sin(T),Z);
                };
                for(int J=0;J<5;++J){
                    auto Band=[&](int Mat,double L,double H){
                        Face(Mat,Corner(J,L),Corner(J+1,L),Corner(J+1,H),Corner(J,H),Right*S+Front);
                    };
                    Band(Green,72,166);Band(Canvas,166,177);Band(ShopPane,177,284);
                    Band(Canvas,284,306);Band(Zinc,306,311);
                    for(double Z:{72.,177.,311.}){
                        const V K(X+S*(W-Rn),F,Z);
                        Face(Z==311.?Zinc:Green,Corner(J,Z),Corner(J+1,Z),K+(Corner(J+1,Z)-K)*.001,K+(Corner(J,Z)-K)*.001,Z==72.?-Up:Up);
                    }
                }
                for(int J:{0,5})Rod(Canvas,Corner(J,175),Corner(J,285),4,6);
            }
            const double E=W-Rn;
            Box(Green,X-E,X+E,F-.2,D,72,166);
            Box(Canvas,X-E,X+E,F,D,166,177);
            Box(Canvas,X-E,X+E,F,D,284,306);
            Box(Zinc,X-E,X+E,F,D+1,306,311);
            Face(ShopPane,V(X-E,D,177),V(X+E,D,177),V(X+E,D,284),V(X-E,D,284),Front);
            const int Lights=I==1?2:3;
            for(int J=1;J<Lights;++J){
                const double U=X-E+2.*E*J/Lights;
                Box(Canvas,U-3,U+3,D-4,D+3,176,285);
            }
            Box(Oak,X-E,X+E,D-45,D-36,179,197);
            for(int J=0;J<(I==2?2:4);++J){
                const double Y=I==2?D-285.-J*278.:(J<2?D-155.:B+155.)+(J%2?64.:-64.);
                Rod(Graphite,V(X-53,Y,34),V(X+53,Y,34),8,6);
                for(double S:{-1.,1.}){
                    Rod(Graphite,V(X+S*45,Y,34),V(X+S*56,Y,34),33,14);
                    Rod(Zinc,V(X+S*56,Y,34),V(X+S*61,Y,34),15,14);
                    Box(Graphite,X+S*62-6,X+S*62+6,Y-25,Y+25,43,58);
                }
            }
            Rod(Zinc,V(X,D,136),V(X,D+14,136),16,16);
            Rod(LitShade,V(X,D+14,136),V(X,D+16,136),12,16);
            Rod(Forged,V(X,F,46),V(X,D+41,46),6,7);
            Rod(Graphite,V(X,D+38,46),V(X,D+47,46),12,14);
            for(int J=0;J<8;++J){
                auto Hose=[&](int K){return V(X-23.*FMath::Cos(K*PI/8.),D+7,113.-74.*FMath::Sin(K*PI/8.));};
                Rod(Graphite,Hose(J),Hose(J+1),2.7,5);
            }
            Letter(Numbers[I],V(X+44,D+1,113),22,FColor(246,211,99));
            Box(Graphite,X-70,X+70,D-43,D+4,311,344);
            Box(I==1?RedMetal:RailBlue,X-67,X+67,D+4,D+6,314,341);
            Letter(Names[I],V(X,D+7,328),18,FColor::White);
            const double Y=F-242;
            for(double S:{-1.,1.}){
                Rod(Forged,V(X+S*33,Y,332),V(X+S*41,Y+S*112,374),2.5,5);
                Rod(Forged,V(X+S*41,Y+S*112,374),V(X,Y,411),2.3,5);
            }
            Rod(Forged,V(X-74,Y,411),V(X+74,Y,411),3,5);
            // Freestanding enamel vehicle history cards.
            Box(Graphite,X-123,X-75,D+66,D+106,0,5);
            Rod(Graphite,V(X-99,D+86,5),V(X-99,D+86,88),3,6);
            Box(PowderSteel,X-125,X-73,D+69,D+104,86,90);
            Box(Canvas,X-123,X-75,D+71,D+102,90,91);
            Box(Lead,X-125,X-73,D+101,D+104,64,86);
            Letter(I==0?TEXT("647   1935"):I==1?TEXT("621   1960"):TEXT("37   1910"),
                   V(X-99,D+105,75),7,FColor(255,231,186));
            for(int J=0;J<5;++J)Box(J?Graphite:RailBlue,X-119,X-89+J,D+76+4*J,D+77+4*J,91,91.2);
        }
        // Open-day programme, a platform clock, the staff desk and trolley.
        Box(Graphite,1426,1618,5,26,78,208);
        Box(Canvas,1434,1610,26,27,85,201);
        Letter(TEXT("Fahrten"),V(1520,29,182),21,FColor(28,48,63));
        for(int J=0;J<4;++J){
            Box(J?RailBlue:RedMetal,1444,1490,27,28,99+16*J,107+16*J);
            Box(PowderSteel,1501,1598,27,28,99+16*J,102+16*J);
        }
        Rod(Graphite,V(143,3,264),V(143,29,264),62,36);
        Rod(Canvas,V(143,29,264),V(143,32,264),57,36);
        for(int J=0;J<12;++J){
            const V A(FMath::Cos(J*PI/6.),0,FMath::Sin(J*PI/6.));
            Rod(Graphite,V(143,34,264)+A*44,V(143,34,264)+A*54,1.8,5);
        }
        Rod(Graphite,V(143,36,264),V(118,36,283),3);
        Rod(Graphite,V(143,36,264),V(181,36,287),2);
        QuartierProp(TEXT("/Game/HomeLife/Props/Meshes/SM_HL_FoldingChair.SM_HL_FoldingChair"),V(135,-453,0),82,86,61);
        QuartierProp(TEXT("/Game/dumpsters/Meshes/SM_papers.SM_papers"),V(124,-356,84),7,14,48);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_UtilityCart.SM_UtilityCart"),V(1438,-3095,0),90,0,71);
        for(int I=0;I<3;++I){
            const double U=332.+I*495.;
            Box(Oak,U-207,U+207,-3525,-3497,39,291);
            Box(Canvas,U-201,U+201,-3497,-3494,45,285);
            Letter(I==0?TEXT("1910   Be 2/2"):I==1?TEXT("1935   BRe 4/4"):TEXT("1960   Be 4/4"),V(U,-3492,247),28,FColor(45,49,40));
            // Profile drawings of the three generations; no copied photographs.
            const double W=106.+I*26.;
            Box(Myrtle,U-W,U+W,-3494,-3491,127,161);
            Box(DeepGlass,U-W,U+W,-3494,-3491,164,191);
            for(int J=-3;J<=3;++J)Box(Canvas,U+J*W/4.-2,U+J*W/4.+2,-3491,-3490,164,191);
            for(double K:{-.61,.61})Rod(Graphite,V(U+W*K,-3494,126),V(U+W*K,-3488,126),12,15);
            Box(RedMetal,U-142,U+142,-3494,-3491,79,83);
            for(int J=0;J<4+I;++J){
                const double X=U-142+284.*J/(3+I);
                Rod(Graphite,V(X,-3491,81),V(X,-3486,81),7,15);
            }
        }
        // At the far end of the visitor loop a bronze ticket punch on the counter.
        Box(Forged,1566,1622,-773,-735,84,90);
        Box(Brass,1578,1610,-769,-740,90,117);
        Box(Graphite,1585,1605,-742,-737,100,105);
        Rod(Brass,V(1594,-757,116),V(1594,-741,130),3.8);
        Rod(Oak,V(1588,-741,130),V(1613,-741,130),4,14);
        for(double U:{80.,1580.}){
            Patina(TEXT("WaterStain_03"),V(U,-3523,212),129,174,2,.26);
        }
        Box(WalnutSeat,72,341,-2779,-2706,46,52);
        Box(WalnutSeat,1163,1498,-2689,-2618,46,52);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
