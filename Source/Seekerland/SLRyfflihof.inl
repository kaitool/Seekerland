    // North entrance, Aarbergergasse 53. Three eaves from the survey, not the
    // rectangular Neuengasse frontage. Bern Bauinventar, parcel 949 (1961-64).
    // Segmental arch and recessed glass doors after Coop's site photo 2192.
    void Ryfflihof()
    {
        Frame(V(-73594,-33833,0),V(-76558,-34742,0));
        // Surveyed terrain stays exposed and collidable along the whole passage.
        // No step across the 1 m longitudinal fall. Keep the existing shell shut.
        constexpr double Pier[]={-145,420,986,1458,1930,2402,2794,3186};
        constexpr double Toe[]={4007,3996,3985,3955,3943,3933,3912,3906};
        constexpr double Shop[]={4010,3991,3984,3963,3943,3937,3924};
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Block(1520,12,4100,1693,15,250);
        Block(1520,101,4460,1693,74,110);
        for(int I=0;I<8;++I){
            const double U=Pier[I],H=Toe[I];
            Block(U,155,H+123,29,20,139);
            if(!Draw)continue;
            Box(GraniteBase,U-30,U+30,134,176,H-30,H+47);
            Box(CutStone,U-29,U+29,135,175,H+47,4350);
            for(int J=0;J<3;++J){
                const double Z=H+52+J*67;
                Face(Lead,V(U-29,175.6,Z),V(U+29,175.6,Z),V(U+29,175.6,Z+.7),V(U-29,175.6,Z+.7),V::RightVector);
            }
            if(I==2 || I==5 || I==7)Patina(TEXT("WaterStain_01"),V(U-6,175.8,H+101),42,100,2,.34);
        }
        if(!Draw)return;
        auto Sheet=[&](int Id,double L,double R,double D,double Z,double T){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,T),V(L,D,T),V::RightVector);
        };
        // Cut voussoirs on a shallow circular segment with a full-depth soffit.
        for(int I=0;I<7;++I){
            const double A=Pier[I]+29.,B=Pier[I+1]-29.,C=(A+B)*.5,W=(B-A)*.5;
            const double H=Shop[I],Spring=H+225.,Rise=W*.32,Rad=(W*W+Rise*Rise)/(2.*Rise);
            auto ArcZ=[&](double X){return Spring+Rise-Rad+FMath::Sqrt(Rad*Rad-(X-C)*(X-C));};
            for(int J=0;J<15;++J){
                const double U=A+(B-A)*J/15.,D=A+(B-A)*(J+1)/15.;
                const double S=ArcZ(U),T=ArcZ(D);
                const V P(U,175,S),Q(D,175,T),Rear(0,40,0);
                Face(CutStone,P,Q,V(D,175,4350),V(U,175,4350),V::RightVector);
                Face(CutStone,P-Rear,Q-Rear,V(D,135,4350),V(U,135,4350),-V::RightVector);
                Face(WarmAshlar,P,Q,Q-Rear,P-Rear,-V::UpVector);
                const V Lift(0,0,J==7?25:15),Bevel(0,J==7?5:2,0);
                const V E=P+Bevel+V(.42,0,0),F=Q+Bevel-V(.42,0,0);
                Face(J==7?PaleStone:HonedLimestone,E,F,F+Lift,E+Lift,V::RightVector);
                Face(CutStone,P,Q,F,E,-V::UpVector);
                Face(CutStone,P+Lift,Q+Lift,F+Lift,E+Lift,V::UpVector);
            }
            ++Arches;
            const bool Door=I==3;
            const double L=Pier[I],R=Pier[I+1],T=H+233;
            Sheet(Recess,L,R,4,H-52,4350);
            Sheet(Door?Glass:I%2?DeepGlass:LitShade,L+6,R-6,6,H+32,T);
            Box(Graphite,L+1,R-1,5,26,H-49,H+(Door?4:34));
            Box(WalnutSeat,L,R,7,27,T,4350);
            for(int J=0;J<=4;++J){
                const double X=L+(R-L)*J/4.;
                if(J<4 || I==6)Box(Bronze,X-3,X+3,8,28,H-24,T);
                if(J<4){
                    const double Y=X+(R-L)/8.;
                    Box(Brass,Y-16,Y+16,67,76,4346,4350);
                    Box(LitShade,Y-14,Y+14,68,75,4345,4346);
                }
            }
            if(Door){
                Sheet(DeepGlass,L+7,R-7,7,H+4,T-7);
                for(double X:{C-11,C+11}){
                    Rod(Alloy,V(X,30,H+84),V(X,30,H+151),1.6,6);
                    for(double K:{90.,145.})Rod(Alloy,V(X,23,H+K),V(X,30,H+K),1.3,5);
                }
                Box(Graphite,C-139,C+139,27,34,T,T+35);
                Letter(TEXT("RYFFLIHOF"),V(C,35,T+17),30,FColor(255,107,34));
                Sheet(Honey,C-184,C+184,23,H+91,H+94);
                Sheet(Linen,C+145,C+191,23,H+110,H+178);
                Letter(TEXT("53"),V(C+168,25,H+151),21,FColor(63,55,44));
            }else{
                // Real shelves behind one continuous glass surface. Group book
                // spines and parcels, leaving alternating open space in the display.
                for(int K=0;K<2;++K){
                    const double Z=H+63+68*K;
                    Box(WalnutSeat,A,B,7,23,Z-5,Z);
                    for(int J=0;J<6;++J){
                        const int Seed=I*31+J*17+K*41;
                        if(Seed%5==0)continue;
                        const double X=A+(B-A)*(J+.5)/6.,D=9.+Seed%11;
                        const int Finish[]={Oxblood,Chalk,OchreBrick,Myrtle,Canvas};
                        Box(Finish[Seed%5],X-D,X+D,8,18,Z,Z+22+Seed%21);
                        Sheet(Brass,X-D,X+D,19,Z+14,Z+16);
                    }
                }
                if(I==2 || I==4){
                    Box(PolishedSill,C-68,C+68,7,24,H+164,H+168);
                    for(int J:{-1,1})QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(C+J*30,15.5,H+168),12.,J*90.,15.);
                }
            }
            Sheet(ShopPane,L+3,R-3,24,H+(Door?4:34),T-1);
        }
        // The three existing overhanging roofs end at 5482 / 5427 / 5172.
        // Fit the friezes under those edges rather than adding another roof.
        Box(HonedLimestone,-174,3215,-2,177,4350,4369);
        Box(PolishedSill,-174,3215,92,181,4369,4374);
        auto Wing=[&](double A,double B,double Eaves,int N,int Style){
            const double Pitch=(B-A)/N,Storey=(Eaves-4401.)/3.;
            Box(Style==2?AgedLime:Style?WornPlaster:PaintedPlaster,A,B,-2,112,4374,Eaves-38);
            Box(WarmAshlar,A,B,-1,129,Eaves-38,Eaves-22);
            Box(WornWood,A,B,0,154,Eaves-22,Eaves-4);
            Box(Zinc,A,B,132,161,Eaves-6,Eaves);
            for(int J=0;J<N;++J){
                const double U=A+(J+.5)*Pitch;
                for(int K=0;K<3;++K){
                    const double Z=4414+Storey*K,H=Storey*(.67-.053*K);
                    const double W=Style==2?114:133;
                    QuartierWindow(U,112,Z,W,H,2,J+6*K+Style*7,false);
                    for(double S:{-1.,1.}){
                        const double X=U+S*(W*.5+10);
                        Box(CutStone,X-6,X+6,112,126,Z,Z+H+6);
                        if(!Style && J>0 && J<N-1){
                            const double F=X+S*32;
                            Box(Louvres,F-25,F+25,113,122,Z+1,Z+H-2);
                            for(double Q:{Z+16,Z+H-19})Sheet(Pine,F-25,F+25,123,Q,Q+4);
                        }
                    }
                    for(double F:{.24,.48,.73})Sheet(Canvas,U-W*.5,U+W*.5,120.5,Z+F*H,Z+F*H+2.4);
                    Box(Style==1?HonedLimestone:CutStone,U-W*.5-16,U+W*.5+16,112,130,Z+H+5,Z+H+16);
                    if(Style==1 && K==0){
                        Box(PolishedSill,U-91,U+91,112,137,Z+H+16,Z+H+21);
                        for(int Q=-3;Q<=3;++Q)Rod(Forged,V(U+Q*19,139,Z),V(U+Q*19,139,Z+61),.94,5);
                        Rod(Forged,V(U-72,139,Z+61),V(U+72,139,Z+61),2.,6);
                        for(int S:{-1,1})Rod(Forged,V(U+S*70,116,Z+61),V(U+S*70,139,Z+61),2.,6);
                    }
                }
            }
            const double X=B-17;
            Rod(Zinc,V(X,121,4374),V(X,121,Eaves-61),4.6,8);
            Rod(Zinc,V(X,121,Eaves-61),V(X,156,Eaves-3),4.7,8);
            for(int J=0;J<3;++J){
                const double Z=4482+Storey*J;
                Rod(Forged,V(X,121,Z),V(X,121,Z+6),5.5,8);
            }
            Patina(TEXT("WaterStain_01"),V(X-8,112.8,4463),42,163,1,.43);
        };
        Wing(-174,986,5482,4,0);
        Wing(986,2402,5427,5,1);
        Wing(2402,3215,5172,3,2);
        // Hanging blade sign aligned with the passage, visible from either end.
        const V AxisU=Along,AxisD=Out;
        for(double D:{57.,106.})Rod(Bronze,V(1420,D,4303),V(1420,D,4350),1.6,6);
        Box(Oxblood,1414,1426,42,121,4263,4304);
        for(int S:{-1,1}){
            Out=AxisU*S;Along=-AxisD*S;
            Letter(TEXT("city"),V(-81.*S,1420.*S+7.,4283),23,FColor(254,225,193));
            Along=AxisU;Out=AxisD;
        }
    }
