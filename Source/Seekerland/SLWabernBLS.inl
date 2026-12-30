// Wabern BLS. Coordinates in the Dorfstrasse frame; the railway crosses
// obliquely. Preserve the measured roofs over both flights and lower the
// clipping plane only within the cutting. No edits to the raw region file.
#if defined(SL_QUARTIER_PORTAL)
            if(S==0 && (X==-50400 || X==-37800) && (Y==189000 || Y==201600)){
                const FVector U=FVector(-5667,8152,0).GetSafeNormal2D();
                const FVector D(-U.Y,U.X,0);
                auto RailFrame=[&](FVector Q){
                    Q+=FVector(X+36300,Y-197800,0);
                    const double V0=Q|D;
                    return FVector((Q|U)-.305*V0,V0,Q.Z);
                };
                TArray<int32> Keep;Keep.Reserve(Indices.Num()+1400);
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* Tri=Indices.GetData()+J;
                    const FVector A=RailFrame(P[Tri[0]]),B=RailFrame(P[Tri[1]]),FarCorner=RailFrame(P[Tri[2]]);
                    if(FMath::Min3(A.X,B.X,FarCorner.X)>=6360. || FMath::Max3(A.X,B.X,FarCorner.X)<=4230. ||
                       FMath::Min3(A.Y,B.Y,FarCorner.Y)>=4140. || FMath::Max3(A.Y,B.Y,FarCorner.Y)<=-2560.){
                        Keep.Append(Tri,3);continue;
                    }
                    WellFragments(Tri,Keep,[&](FVector Q,int Edge){
                        const FVector W=RailFrame(Q);
                        return Edge==0?W.X-4230.:Edge==1?6360.-W.X:Edge==2?W.Y+2560.:4140.-W.Y;
                    });
                }
                Indices=MoveTemp(Keep);
            }
#else
    void WabernBLS()
    {
        Frame(V(-36300,197800,0),V(-41967,205952,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Rail=[](double T,double D,double Z){return V(T+.305*D,D,Z);};
        const V RailNormal=V(1.,-.305,0).GetSafeNormal2D();
        auto Band=[&](int Id,double L,double R,double A,double B,double Z){
            Face(Id,Rail(L,A,Z),Rail(R,A,Z),Rail(R,B,Z),Rail(L,B,Z),V::UpVector);
        };
        // The bank profiles are intersections with the original terrain edges.
        // Every boundary point has a matching sample on the adjacent cell.
        auto Join=[&](const auto& Edge,bool Across,double Fixed,V In){
            for(int I=1;I<int(UE_ARRAY_COUNT(Edge));++I){
                auto Point=[&](int J){
                    const auto& E=Edge[J];
                    return Across?Rail(E.X,Fixed,E.Y):Rail(Fixed,E.X,E.Y);
                };
                const V P=Point(I-1),Q=Point(I);
                const V B(P.X,P.Y,5924),C(Q.X,Q.Y,5924);
                Face(Stone,P,Q,C,B,In);
                if(Draw){
                    const V Shift=In*.55;
                    Face(Concrete,P+Shift,Q+Shift,C+Shift,B+Shift,In);
                    if((P.Z+Q.Z)*.5>6190){
                        Face(GraniteBase,B+Shift*2,C+Shift*2,C+Shift*2+V(0,0,143),B+Shift*2+V(0,0,143),In);
                        Rod(Zinc,P+V(0,0,3),Q+V(0,0,3),3.7,6);
                    }
                }
            }
        };
        const FVector2D Bank0[]={
            {-2560,6058.72},{-2231.2,6128.69},{-2124.7,6111.56},{-1760,5993.98},{-1711.89,5992.95},
            {-1521.79,6131.99},{-1325.27,6098.2},{-1247.58,5998.54},{-1119.86,5999.36},{-1020.03,6000.99},
            {-932.91,6034.92},{-918.89,6002.49},{-870.88,6019.92},{-659.97,6046.7},{-516.96,6064.84},
            {-413.6,6073.35},{-315.99,6147.45},{0,6014.96},{18.25,6007.31},{58.59,6009.54},
            {85.95,6009.57},{105.72,6009.49},{170,6012.57},{286.91,6018.19},{508.57,6015.59},
            {852.84,6014.37},{880.81,6018.38},{889.82,6019.27},{1336.9,6085.5},{1492.72,6023.83},
            {1792.98,6026.54},{2000,6025.23},{2095.62,6024.63},{2249.07,6026.2},{2698.53,6022.93},
            {2705.15,6022.19},{2725.72,6022.64},{3161.23,6022.67},{3301.43,6023.3},{3617.32,6029.42},
            {3904.33,6021.78},{4073.4,6023.16},{4140,6022.54}
        };
        Join(Bank0,false,4230.,RailNormal);
        const FVector2D Bank1[]={
            {-2560,6685.82},{-2266.98,6647.4},{-2210.58,6648.7},{-2140.57,6648.92},{-1803.75,6651.68},
            {-1764.14,6651.75},{-1707.72,6655.54},{-1537.67,6670.22},{-1450.44,6671.82},{-1179.46,6687.48},
            {-994.35,6622.07},{-934.76,6598},{-538.27,6460.3},{-331.86,6398.58},{-82.18,6308.55},
            {0,6277.94},{170,6214.86},{271.04,6177.29},{373.9,6144.78},{693.42,6014.1},
            {829.98,6009.76},{873.95,6008.35},{1286.07,6498.27},{1476.85,6443.18},{1742.15,6344.08},
            {2000,6244.39},{2079.75,6213.62},{2198.24,6176},{2566.29,6021.42},{2666.52,6018.07},
            {2682.66,6017.4},{2737.9,6022},{3185.84,6390.3},{3285.56,6472.3},{3627.02,6135.41},
            {3705.15,6090.15},{3888.46,6240.33},{4104.15,6177.29},{4140,6161.37}
        };
        Join(Bank1,false,6360.,-RailNormal);
        const FVector2D Bank2[]={
            {4230,6058.72},{4250,6047.45},{4359.89,5985.8},{4950,5951.81},{4988.95,5949.57},
            {5090.62,5944.48},{5322.49,5945.27},{5821.36,5948.21},{5910,6041.07},{6040.11,6177.29},
            {6342.14,6686.42},{6350,6686.15},{6360,6685.82}
        };
        Join(Bank2,true,-2560.,V::RightVector);
        const FVector2D Bank3[]={
            {4230,6022.54},{4250,6022.5},{4580.04,6021.83},{4781.81,6020.75},{4870.28,6012.41},
            {4950,6004.73},{5512.54,5950.61},{5680.23,5951.69},{5910,5991.02},{5921.44,5992.96},
            {6111.29,6009.47},{6243.27,6026.92},{6350,6149.86},{6360,6161.37}
        };
        Join(Bank3,true,4140.,-V::RightVector);
        Band(Stone,4229.5,6360.5,-2560.5,4140.5,5942.);
        if(Draw){
            Band(Grey,4230,6360,-2560,4140,5942.8);
            // Two running lines. The U coordinates incorporate the crossing
            // angle so the perpendicular gauge is 1435 mm.
            const double HalfGauge=71.75*FMath::Sqrt(1.+.305*.305);
            for(double C:{5185.,5652.}){
                for(int I=0;I<111;++I){
                    const double D=-2540.+I*60.;
                    Band(Concrete,C-127,C+127,D-12,D+12,5947);
                    Face(GraniteBase,Rail(C-127,D+12,5943),Rail(C+127,D+12,5943),
                         Rail(C+127,D+12,5947),Rail(C-127,D+12,5947),V::RightVector);
                    for(double S:{-1.,1.})Band(Forged,C+S*HalfGauge-14,C+S*HalfGauge+14,D-7,D+7,5948.);
                }
                for(double S:{-1.,1.}){
                    const double T=C+S*HalfGauge;
                    Band(Forged,T-7,T+7,-2560,4140,5949.);
                    Band(Alloy,T-3.4,T+3.4,-2560,4140,5962.);
                    for(double K:{-1.,1.}){
                        const double U=T+K*1.5;
                        Face(Lead,Rail(U,-2560,5948),Rail(U,4140,5948),Rail(U,4140,5962),Rail(U,-2560,5962),RailNormal*K);
                    }
                }
            }
        }
        // One pair of independent platforms. Do not run a bridge across the tracks below.
        for(int Side=0;Side<2;++Side){
            const double L=Side?5900.:4230.,R=Side?6360.:4930.,T=Side?L:R;
            const double S=Side?1.:-1.,Front=Side?-165.:-230.;
            Band(Stone,L,R,Front,4140,6032);
            auto PlatformWall=[&](int Id,double U,double Z,double H){
                Face(Id,Rail(U,Front,Z),Rail(U,4140,Z),Rail(U,4140,H),Rail(U,Front,H),-RailNormal*S);
            };
            PlatformWall(Stone,T,5925,6032);
            Face(Stone,Rail(L,Front,5938),Rail(R,Front,5938),Rail(R,Front,6032),Rail(L,Front,6032),-V::RightVector);
            if(Draw){
                PlatformWall(GraniteBase,T-S,5943,6031);
                Band(Concrete,L,R,Front,4140,6032.6);
                Band(PolishedSill,T,T+S*38,Front,4140,6033.);
                Band(Chalk,T+S*45,T+S*55,Front,4140,6033.1);
                for(int J=0;J<6;++J)Band(PaleStone,T+S*(65+4*J),T+S*(67+4*J),Front,4140,6033.4);
                for(int J=0;J<43;++J)Band(Lead,T,T+S*38,J*96.,J*96.+1.,6033.3);
                for(double D:{2260.,3100.,3960.}){
                    const double U=T+S*301;
                    Rod(PowderSteel,Rail(U,D,6032),Rail(U,D,Side?6458.:6454.),7.,8);
                    const V A=Rail(U,D,6310);
                    // Enamel nameboards on the original canopy line.
                    Box(SbbBlue,A.X-113,A.X+113,D-4,D+4,6251,6296);
                    Letter(TEXT("Wabern"),V(A.X,D+5,6273),30.,FColor::White);
                }
            }
        }
        // BLS Wabern. The road rises above the tracks; the railway DEM
        // is deliberately kept independent of the road and of both landings.
        struct FCross { double U,Centre,Low,Walk,High; };
        static constexpr FCross DeckProfile[]={
            {2820,-568,6409,6373,6393},
            {3200,-624,6457,6416,6436},
            {3520,-733,6487,6460,6475},
            {3840,-802,6519,6510,6512},
            {4210,-840,6556,6567,6556},
            {4780,-862,6608,6619,6608},
            {5500,-886,6666,6677,6666},
            {5870,-887,6696,6707,6696},
            {6250,-873,6727,6738,6727},
            {6600,-810,6755,6766,6755},
            {6930,-700,6783,6794,6783},
            {7230,-593,6801,6811,6801}
        };
        const V Lift(0,0,.74),Drop(0,0,61);
        auto Strip=[&](V A,V B,V C,V D,int Finish){
            Face(Stone,A,B,C,D,V::UpVector);
            if(Draw)Face(Finish,A+Lift,B+Lift,C+Lift,D+Lift,V::UpVector);
        };
        auto Return=[&](V A,V B,V Side,double H){
            const V Down(0,0,H);
            Face(Stone,A,B,B-Down,A-Down,Side);
            if(Draw){
                A+=Side*.61;B+=Side*.61;
                Face(Concrete,A,B,B-Down,A-Down,Side);
            }
        };
        auto Lane=[](const FCross& G,double S){
            return V(G.U,G.Centre+230.*S,S<0.?G.Low:G.High);
        };
        auto End=[](const FCross& G,double S){
            return S<0.?V(G.U,G.Centre-436,G.Low+11):V(G.U,0,G.Walk);
        };
        for(int I=1;I<int(UE_ARRAY_COUNT(DeckProfile));++I){
            const FCross& A=DeckProfile[I-1];const FCross& B=DeckProfile[I];
            Strip(Lane(A,-1),Lane(B,-1),Lane(B,1),Lane(A,1),Asphalt);
            Face(Stone,End(A,-1)-Drop,End(A,1)-Drop,End(B,1)-Drop,End(B,-1)-Drop,-V::UpVector);
            for(double S:{-1.,1.}){
                const V Edge=V::RightVector*S,Up(0,0,11);
                const V Q=Lane(A,S),R=Lane(B,S),L=End(A,S),T=End(B,S);
                Return(Q+Up,R+Up,-Edge,12.);
                Strip(Q+Up,R+Up,T,L,Concrete);
                Return(L,T,Edge,61.);
                if(I==1 || I==int(UE_ARRAY_COUNT(DeckProfile))-1){
                    const bool Back=I==1;
                    Return(Back?Q:R,Back?L:T,Back?-V::ForwardVector:V::ForwardVector,62.);
                    if(S<0.)Return(Lane(Back?A:B,-1),Lane(Back?A:B,1),Back?-V::ForwardVector:V::ForwardVector,62.);
                }
                if(!Draw)continue;
                const V Raise(0,0,12.1);
                Face(CutStone,Q+Raise,R+Raise,R+Raise+Edge*14,Lane(A,S)+Raise+Edge*14,V::UpVector);
                for(double U=38.;U<B.U-A.U;U+=92.){
                    const V E=FMath::Lerp(Q,R,U/(B.U-A.U))+Raise+V(0,0,.35);
                    Rod(Lead,E,E+Edge*14,.74,4);
                }
                if((S<0. && (I==2 || I==6 || I==10)) || (S>0. && (I==3 || I==9))){
                    const V Centre=(Q+R)*.5-Edge*26+V(0,0,1.2),Slope=(R-Q).GetSafeNormal();
                    const V Open=Slope*20,Flank=Edge*15;
                    Face(Forged,Centre-Open-Flank,Centre+Open-Flank,Centre+Open+Flank,Centre-Open+Flank,V::UpVector);
                    for(int K=-4;K<=4;++K){
                        const V Grate=Centre+Slope*(4.*K)+V(0,0,1.25);
                        Rod(Zinc,Grate-Flank,Grate+Flank,.82,5);
                    }
                }
            }
            const V L=End(A,-1),R=End(B,-1);
            if(I>=2 && I<=7){
                const V Up(0,0,74),Side(0,19,0);
                Face(Stone,L,R,R+Up,L+Up,V::RightVector);
                Face(Stone,L+Up,R+Up,R+Up+Side,L+Up+Side,V::UpVector);
                Face(Stone,L+Side,R+Side,R+Side+Up,L+Side+Up,V::RightVector);
                if(Draw){
                    Rod(BridgeSteel,L+V(0,9,106),R+V(0,9,106),2.85,7);
                    for(int K=0;K<4;++K){
                        const V Post=FMath::Lerp(L,R,K*.25)+V(0,9,72);
                        Rod(PowderSteel,Post,Post+V(0,0,34),2.6,6);
                    }
                    const V Skin(0,19.5,0);
                    Face(GraniteBase,L+Skin,R+Skin,R+Skin+Up,L+Skin+Up,V::RightVector);
                    Face(PolishedSill,L+Up+Lift,R+Up+Lift,R+Up+Lift+Side,L+Up+Lift+Side,V::UpVector);
                }
            }
            if(Draw && (I==3 || I==8)){
                const V P=Lane(B,-1)+V(0,0,1.7),Q=Lane(B,1)+V(0,0,1.7);
                Rod(Lead,P,Q,1.35,5);
                Rod(Zinc,P+V(5,0,0),Q+V(5,0,0),1.3,5);
            }
        }
        // Reinforced abutments return into the excavated bank. The rail
        // envelope continues beneath the road and remains free of columns.
        for(double T:{4304.,6298.}){
            const double Top=T<5000?6495.:6662.;
            const V A=Rail(T,-1282,5936),B=Rail(T,-5,5936),Up(0,0,Top-5936.);
            const V In=RailNormal*(T<5000?1.:-1.);
            Face(Stone,A,B,B+Up,A+Up,In);
            if(Draw){
                const V K=In*.5;
                Face(Concrete,A+K,B+K,B+K+Up,A+K+Up,In);
                for(int I=0;I<6;++I){
                    const V Q=FMath::Lerp(A,B,(I+.5)/6.);
                    Rod(Lead,Q+K,Q+K+Up,1.35,4);
                    SLRegion::ApplyPatina(Host,I%2?TEXT("WaterStain_02"):TEXT("Tap_LeakStain"),
                        At(Q+K+Up-V(0,0,102)),FRotationMatrix::MakeFromXY(-Axis(In),-V::UpVector).Rotator(),
                        137.,191.,3.,4,.41f);
                }
            }
        }
        auto WalkHeight=[](double U){
            for(int J=1;J<int(UE_ARRAY_COUNT(DeckProfile));++J){
                const auto& A=DeckProfile[J-1];const auto& B=DeckProfile[J];
                if(U<=B.U)return FMath::Lerp(A.Walk,B.Walk,(U-A.U)/(B.U-A.U));
            }
            return DeckProfile[UE_ARRAY_COUNT(DeckProfile)-1].Walk;
        };
        // Stepped, not a solid ramp. The transitions to the street are ruled
        // surfaces following the crossfall; both exit onto the same rail datum.
        for(int Side=0;Side<2;++Side){
            const double T=Side?6140.:4580.,L=T-125.,R=T+125.;
            const double Top=WalkHeight(T),Pitch=Side?36.:42.;
            const int Steps=Side?42:34,Run=Side?14:12;
            const double Rise=(Top-6032.)/Steps;
            const V Q(L,0,WalkHeight(L)),P(R,0,WalkHeight(R));
            Strip(Q,P,Rail(R,120,Top),Rail(L,120,Top),Concrete);
            for(double S:{-1.,1.}){
                const V Start=S<0.?Q:P,B=Rail(T+S*125,120,Top),N=S*RailNormal;
                Face(Stone,Start,B,V(B.X,120,6032),V(Start.X,0,6032),N);
                if(Draw){
                    const V K=N*.59;
                    Face(CutStone,Start+K,B+K,V(B.X,120,6032)+K,V(Start.X,0,6032)+K,N);
                    Rod(Alloy,Start+V(0,0,99),B+V(0,0,99),2.7,8);
                    Rod(PowderSteel,Start,Start+V(0,0,99),3.,6);
                }
            }
            double D=120.;
            for(int I=0;I<Steps;++I){
                const bool Landing=(I+1)%Run==0 && I+1!=Steps;
                const double EndD=D+Pitch+(Landing?92.:0.);
                const double High=Top-I*Rise,Low=Top-(I+1)*Rise;
                Return(Rail(L,D,High),Rail(R,D,High),V::RightVector,Rise+.06);
                Band(Stone,L,R,D,EndD,Low);
                if(Draw){
                    Band(Landing?Concrete:CutStone,L,R,D,EndD,Low+.74);
                    Band(PolishedSill,L,R,EndD-5.,EndD,Low+1.05);
                    if(!I || I==Steps-2 || Landing || (I && I%Run==0))
                        Band(Chalk,L+10,R-10,EndD-11.,EndD-5.,Low+1.14);
                    if(Landing)for(int N=0;N<7;++N)
                        Band(HonedLimestone,L+6,R-6,D+8+N*5,D+10+N*5,Low+1.12);
                }
                for(double S:{-1.,1.}){
                    const double Edge=T+125.*S;
                    const V A=Rail(Edge,D,High),B=Rail(Edge,D+Pitch,Low),C=Rail(Edge,EndD,Low);
                    const V K=RailNormal*S,W(0,0,98),BaseA=V(A.X,A.Y,6031.),BaseC=V(C.X,C.Y,6031.);
                    // Side infill and 98 cm guard. The clear width is 2.39 m perpendicular to the slope.
                    const V CapUp(0,0,46);
                    Face(Stone,A+CapUp,C+CapUp,BaseC,BaseA,K);
                    Face(Stone,A+CapUp,C+CapUp,C+CapUp+K*8,A+CapUp+K*8,V::UpVector);
                    if(!Draw)continue;
                    const V Lip=K*.61;
                    Face(GraniteBase,A+Lip+CapUp,C+Lip+CapUp,BaseC+Lip,BaseA+Lip,K);
                    for(double H:{54.,98.}){
                        const V Bar(0,0,H);
                        Rod(Alloy,A+Bar,B+Bar,2.65,7);
                        if(Landing)Rod(Alloy,B+Bar,C+Bar,2.65,7);
                    }
                    if(I%3==0 || Landing || I+1==Steps)Rod(PowderSteel,C-V(0,0,1),C+W,3.7,6);
                }
                D=EndD;
            }
            for(double PD:{2260.,3100.,3960.}){
                const V Q0=Rail(Side?6201.:4629.,PD,6239.);
                Block(Q0.X,Q0.Y,Q0.Z,7,7,207);
            }
            // Fascia numbers and a light suspended below each measured roof.
            if(Draw){
                Box(SbbBlue,T-50,T+50,30,37,Top+238,Top+298);
                if(auto* Panel=Letter(Side?TEXT("2"):TEXT("1"),V(T+22,29,Top+269),42.,FColor::White))
                    Panel->SetRelativeRotation((-Out).Rotation());
                const V Tip(T-20,28,Top+253);
                Rod(Chalk,Tip,Tip+V(0,0,29),2.1,6);
                for(double S:{-1.,1.})Rod(Chalk,Tip,Tip+V(10*S,0,11),2.1,6);
                for(double S:{-1.,1.}){
                    const double H=T+42*S;
                    Rod(Lead,V(H,34,Top+298),V(H,34,Side?7119.:7024.),1.56,6);
                    for(double U:{167.,893.,1540.}){
                        const double Offset=T+S*138.-(Side?6207.:4625.);
                        const double F=FMath::Clamp((U+.283*Offset-(Side?-23.:175.))/(Side?2014.:1723.),0.,1.);
                        const V A=Rail(T+S*138,U,(Side?7121.:7028.)-F*(Side?660.:571.)-6.);
                        Rod(BridgeSteel,V(A.X,A.Y,6032),A,4.,7);
                        Rod(Honey,A-S*V(9,0,0),A-S*V(39,0,0),1.9,7);
                    }
                }
            }
        }
        if(Draw){
            // The two canopy roofs are survey geometry. Pick up the four
            // sloping edges below the survey skin; leave the sky between them open.
            for(int Side=0;Side<2;++Side){
                const double C=Side?6207.:4625.,Height=Side?7121.:7028.,Eave=Side?6461.:6457.;
                auto Truss=[&](double Offset,double T){
                    const double D=FMath::Lerp(Side?-23.:175.,Side?1991.:1898.,T)-Offset*.283;
                    return Rail(C+Offset+(Side?0.:19.*T),D,FMath::Lerp(Height,Eave,T)-8.);
                };
                for(double Offset:{-266.,0.,266.}){
                    const V A=Truss(Offset,0.),B=Truss(Offset,1.);
                    Rod(BridgeSteel,A,B,7.,6);
                    Rod(Lead,B,Rail(C+Offset+(Side?0.:37.),4140,Eave-8),7.,6);
                }
                for(int K=0;K<=9;++K){
                    const double T=K/9.;
                    const V A=Truss(-265.,T),B=Truss(265.,T);
                    Rod(Zinc,A,B,5.8,6);
                    if(K%3!=1)continue;
                    const V M=Truss(0.,T);
                    Rod(PowderSteel,M-V(69,0,7),M+V(69,0,-7),4.,6);
                    Rod(Honey,M-V(63,0,11),M+V(63,0,-11),2.5,7);
                }
                for(double D:{2260.,3100.,3960.}){
                    const double T=Side?6201.:4629.;
                    const V Post=Rail(T,D,Eave-12.);
                    Rod(BridgeSteel,Post-V(227,0,0),Post+V(227,0,0),8.,6);
                    for(double S:{-1.,1.})Rod(Zinc,Post-V(0,0,63),Post+V(S*113,0,-4),4.,6);
                    const V LightBar=Post+V(Side?-101.:101.,0,-13.);
                    Rod(PowderSteel,LightBar-V(0,64,0),LightBar+V(0,64,0),5.,5);
                    Rod(Honey,LightBar-V(0,58,5),LightBar+V(0,58,-5),3.2,5);
                }
            }
            // The wire runs below the bridge deck. Maintain at least 4.8 m
            // above the rail and leave both platform access routes unobstructed.
            for(double T:{5185.,5652.}){
                Rod(CopperShade,Rail(T,-2560,6444),Rail(T,4140,6444),.91,5);
                const V P=Rail(T,-749,6444);
                const V Hook(P.X,P.Y,WalkHeight(P.X)-61.);
                Rod(Graphite,P,Hook,3.3,6);
                Rod(Zinc,Hook-V(0,22,0),Hook+V(0,22,0),4.,6);
                for(double D:{1420.,3640.}){
                    const V A=Rail(T,D,6444);
                    Rod(Lead,A,A+V(0,0,42),1.8,6);
                    Rod(Alloy,A+V(0,0,42),Rail(T+(T<5400.?-278.:287.),D,6472),3.,7);
                }
            }
            for(double D:{-1970.,-1456.,675.,2920.,3790.}){
                for(double T:{5185.,5652.}){
                    const V P=Rail(T,D,5944.);
                    SLRegion::ApplyPatina(Host,T<5400.?TEXT("Tap_LeakStain"):TEXT("WaterStain_02"),
                        At(P),FRotationMatrix::MakeFromXY(-V::UpVector,Axis(V(.305,1.,0.))).Rotator(),
                        93.,148.,5.,3,.27f);
                }
            }
        }
        // Galvanised screen between the stair mouths, following the rising
        // crown. Offset angled struts echo the irregular lattice in Wabern.
        for(int SpanId=0;SpanId<3;++SpanId){
            const double From=SpanId==0?3270.:SpanId==1?4705.:6265.;
            const double To=SpanId==0?4455.:SpanId==1?6015.:6890.;
            const int N=FMath::CeilToInt((To-From)/124.);
            const auto P=[&](double I){
                const double X=FMath::Lerp(From,To,I/N);
                return V(X,-3,WalkHeight(X));
            };
            for(int J=0;J<N;++J){
                const V A=P(J),B=P(J+1),Up(0,0,122);
                Block((A.X+B.X)*.5,-4.,(A.Z+B.Z)*.5+60.,(B.X-A.X)*.5,4.,63.);
                if(!Draw)continue;
                const V Bottom(0,0,15),Front(0,-3,0);
                Face(ClearPane,A+Bottom,B+Bottom,B+Up,A+Up,-V::RightVector);
                Rod(BridgeSteel,A,A+Up,3.8,6);
                if(J==N-1)Rod(BridgeSteel,B,B+Up,3.8,6);
                Rod(PowderSteel,A+Up,B+Up,3.1,7);
                Rod(PowderSteel,A+Bottom,B+Bottom,2.5,5);
                const double Skew=.31+.05*((J*7)%9);
                Rod(Alloy,A+Front+Bottom,P(J+Skew)+Up+Front,1.3,5);
                Rod(Alloy,P(J+1.-Skew)+Bottom+Front,B+Up+Front,1.5,5);
                Rod(Chalk,P(J+.12)+Up+Front,P(J+.78)+Front+Bottom,1.1,5);
            }
        }
        for(double X:{5122.,5528.}){
            const double Base=WalkHeight(X);
            Block(X,-184,Base+23,93,26,23);
            if(!Draw)continue;
            for(double S:{-1.,1.}){
                const double T=X+S*71;
                Box(HonedLimestone,T-11,T+11,-210,-158,Base-11,Base+38);
                Rod(Zinc,V(T,-207,Base+31),V(T,-216,Base+83),2.7,6);
            }
            for(int J=0;J<6;++J)Box(J==2?WornWood:WalnutSeat,X-95,X+95,-210+J*9,-202+J*9,Base+38,Base+43);
            for(int J=0;J<3;++J)Box(WalnutSeat,X-95,X+95,-216-J*2,-211-J*2,Base+53+J*10,Base+61+J*10);
        }
    }
#endif
