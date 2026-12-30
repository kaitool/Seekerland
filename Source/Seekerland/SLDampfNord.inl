// Between Marzili's southern changing rooms and the north machine hall.
// All ground finishes are clipped to the actual terrain triangles.
#if defined(SL_DZ_NORD_BELAG)
            if(Mode==717){
                Paint(8,0,Len+135,0,158);
                Paint(11,0,Len+135,158,347,0.,0.,3);
                Paint(7,0,Len,143,149);
                for(double U=124.;U<Len;U+=249.5)
                    if(U>=L-2. && U<=R)Paint(7,U,U+1.6,0,143);
                for(double U:{388.,2421.,4498.,5710.}){
                    if(U>R || U+57.<L)continue;
                    Paint(1,U,U+57,126,155);
                    for(int K=0;K<9;++K)Paint(2,U+2.+6*K,U+4.+6*K,127,154);
                }
                continue;
            }
            if(Mode==718){
                Paint(8,0,508,0,161);
                Paint(8,859,1111,269,545);
                for(double U:{859.,1102.})Paint(6,U,U+9,307,545);
                Paint(11,90,859,383,531,0.,0.,1);
                Paint(11,1111,1610,332,478,0.,0.,1);
                continue;
            }
            if(Mode==719){
                Paint(11,-715,Len,0,359,0.,0.,3);
                Paint(6,0,Len,0,51);
                Paint(7,5,Len-5,51,56);
                Paint(11,0,772,359,914,0.,0.,1);
                Paint(11,1076,Len,359,914,0.,0.,1);
                continue;
            }
            if(Mode==720){
                Paint(11,0,Len,-114,114);
                for(double S:{-1.,1.})Paint(6,0,Len,114*S-4,114*S+4);
                continue;
            }
#elif defined(SL_DZ_NORD_WEGE)
            if(X==-63000 && Y==50400){
                Segment(FVector(-60018,59850,0),FVector(-54106,60813,0),717);
                Segment(FVector(-54106,60813,0),FVector(-53827,59106,0),718);
                Segment(FVector(-55797,62757,0),FVector(-57461,62489,0),719);
                Segment(FVector(-56652,62256,0),FVector(-56416,60788,0),720);
            }
#elif defined(SL_QUARTIER_TRIM)
            if(Foot==-46. && Site.X>=-60019. && Site.X< -54023. &&
               (FMath::Abs(Site.Y-59850.-.162889*(Site.X+60018.))<3. ||
                FMath::Abs(Site.X+54106.+.163673*(Site.Y-60813.))<3.))continue;
            if(Foot==8. && Site.X>=-57462. && Site.X< -55727. && Site.Y>=62488. && Site.Y<64420. &&
               (FMath::Abs(Site.Y-62757.-.161058*(Site.X+55797.))<3. ||
                FMath::Abs(Site.X+55990.+.159854*(Site.Y-64419.))<3.))continue;
#else
    void DampfNord(){
        const bool Visible=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Front=[&](int Mat,double A,double B,double Y,double Low,double High){
            Face(Mat,V(A,Y,Low),V(B,Y,Low),V(B,Y,High),V(A,Y,High),V::RightVector);
        };
        const TCHAR* Leaves=TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02");
        const TCHAR* Grass=TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_01_SM.lowGrass_04_01_SM");
        if(Visible){
            // Four changing bays per concrete frame. Shorter gates follow
            // the camber instead of extending into the hill or floating above it.
            Frame(V(-60018,59850,0),V(-54106,60813,0));
            constexpr double Sills[]={279,285,291,298,302,300,292,286,286,283,277,270,273,275,277,279,284,293,296,294,291,286,282,270,254};
            const double Pitch=Span/48.;
            Box(Concrete,-6,Span+6,-8,143,515,535);
            Box(Lead,-8,Span+8,141,147,513,537);
            Box(Graphite,0,Span,0,140,511,515);
            for(int I=0;I<48;++I){
                const double A=I*Pitch,B=A+Pitch;
                const double H=FMath::Lerp(Sills[I/2],Sills[I/2+1],(I%2)*.5+.25)+8.;
                Front(GraniteBase,A,B,5.,221,H+1.);
                Front(Recess,A,B,6.,H,511);
                const int Blue=I%11==3?RailShade:RailBlue;
                for(int J=0;J<10;++J){
                    const double U=A+4.+(Pitch-8.)*.1*J;
                    Front(Blue,U,U+(Pitch-8.)*.1-1.1,8.,H+2.,482.);
                    Front(RailShade,U,U+7.,9.,484.,509.);
                }
                const double Q=A+(I%2?23.:Pitch-23.);
                Front(Alloy,Q-2.8,Q+2.8,9,H+87,H+103);
                Rod(Zinc,V(Q,9,H+98),V(Q,16,H+98),3.2,14);
                for(double K:{28.,145.})Front(Lead,I%2?B-16:A+4,I%2?B-4:A+16,9.3,H+K,H+K+4.);
                for(int J=0;J<4;++J)Box(Forged,A+5.+J*31.,A+9.+J*31.,11,140,503,511);
                if(I%2==0){
                    Box(HonedLimestone,A-8,A+8,1,34,223,506);
                    Box(Concrete,A-8,A+8,4,143,494,515);
                }
                if(I%10==4)Patina(TEXT("WaterStain_01"),V(A,34,H+54),18,135,2,.39);
            }
            Box(Concrete,Span-8,Span+8,0,143,494,515);
            Box(HonedLimestone,Span-8,Span+8,1,34,220,506);
            // River end. A portrait notice case under the sloping return.
            Frame(V(-54106,60813,0),V(-54024,60312,0));
            Front(Recess,0,Span,5,205,497);
            for(int J=0;J<44;++J)Front(J%9?RailBlue:RailShade,11.5*J,11.5*J+10.3,6,214,494);
            for(double U:{10.,171.,336.,497.})Box(HonedLimestone,U-8,U+8,1,18,211,497);
            Box(Concrete,0,Span,1,80,496,509);
            Rod(Zinc,V(15,20,497),V(15,20,236),5.);
            Box(BridgeSteel,210,298,7,19,314,453);
            Front(DeepGlass,216,292,20,320,447);
            Front(RailBlue,218,290,21,418,440);
            Letter(TEXT("MARZILI"),V(254,22,429),13,FColor::White);
            for(int J=0;J<4;++J){
                Front(J==0?TrafficYellow:Alloy,224,281-J*5,21.2,402-19*J,406-19*J);
                Front(Slate,224,268-J*4,21.2,395-19*J,397-19*J);
            }
        }
        // Three-support drying frame on the lawn. Both ends leave
        // both approaches open. Keep it clear of the path and surveyed tree at 4183/686.
        Frame(V(-60018,59850,0),V(-54106,60813,0));
        for(double U:{4310.,4550.,4790.}){
            Block(U,936.,347.,4.,4.,87.);
            if(Visible){
                Rod(Chalk,V(U,936,258),V(U,936,434),3.5);
                Rod(Chalk,V(U,906,433),V(U,966,433),3.);
                Rod(Zinc,V(U,936,260),V(U,936,281),5.2);
            }
        }
        Block(4550.,936.,433.,240.,30.,2.);
        if(Visible){
            for(double D:{907.,936.,965.})Rod(Chalk,V(4310,D,433),V(4790,D,433),1.65,5);
            for(double S:{-1.,1.}){
                const V A(4421.,965.+S*2.,435.),B(4494.,965.+S*2.,435.);
                const V C(4489.,965.+S*7.,370.-S*9.),D(4416.,965.+S*7.,367.-S*9.);
                Face(Canvas,A,B,C,D,V(0,S,0));
                const V Lift(0,.5*S,0);
                Face(Vermilion,D+(A-D)*.09+Lift,C+(B-C)*.09+Lift,C+(B-C)*.18+Lift,D+(A-D)*.18+Lift,V(0,S,0));
            }
        }

        // A gap between clipped shrubs at the Aare. The eleven stone noses
        // stay above the corrected terrain. Final drop into the wet mask is 12 cm.
        Frame(V(-54106,60813,0),V(-54024,60312,0));
        for(int I=0;I<11;++I){
            const double D=545.+55.*I,H=209.-12.9*I;
            Block(985,D+27.5,H-15.,109,27.5,15);
            if(Visible){
                Box(GraniteBase,876,1094,D,D+55,H-32,H-.7);
                Box(I<8?CutStone:Slate,876,1094,D+.3,D+54.8,H-3.,H);
                Box(PaleStone,880,1090,D+49,D+53,H,H+.6);
            }
        }
        for(double U:{883.,1087.}){
            auto Post=[&](double D,double H){return V(U,D,209.+H-.234545*(D-545.));};
            for(int K=0;K<5;++K){
                const double D=536.+146.*K;
                if(Visible){
                    Rod(Zinc,Post(D,-20),Post(D,95),2.5);
                    Rod(BridgeSteel,Post(D,-19),Post(D,6),4.,6);
                }
                if(!K)continue;
                const V Mid=Post(D-73.,44.);
                Block(U,Mid.Y,Mid.Z,4.,74.,51.);
            }
            if(Visible){
                for(double H:{43.,95.})Rod(Zinc,Post(536,H),Post(1120,H),2.7);
                Rod(Zinc,Post(536,95),Post(494,86),2.7);
                Rod(Zinc,Post(494,86),Post(494,61),2.7);
            }
        }
        if(Visible){
            auto Hedge=[&](double A,double B,double D,double H0,double H1){
                FRandomStream Rng(int32(A*17.));
                for(double U=A;U<B;U+=46.){
                    const double H=FMath::Lerp(H0,H1,(U-A)/(B-A));
                    const double Top=H+54.+Rng.FRandRange(-3.f,4.f);
                    const double End=FMath::Min(B,U+48.),E=D+Rng.FRandRange(-4.f,4.f);
                    Box(Myrtle,U,End,E-28,E+27,H-6.,Top);
                    for(int K=0;K<16;++K){
                        const double S=K%2?1.:-1.;
                        const V P(U+Rng.FRandRange(1.f,43.f),E+29.*S,Top-Rng.FRandRange(-3.f,49.f));
                        const V AxisU(5.,S*1.2,K%3-1.),AxisH(-2.,S*2.,6.);
                        Face(K%4?Thyme:Pine,P-AxisU,P+AxisH,P+AxisU,P-AxisH,V(0,S,0));
                    }
                }
            };
            Hedge(98,822,452,214,208);
            Hedge(1157,1586,405,204,200);
            for(int I=0;I<7;++I)
                QuartierProp(I%2?Grass:Leaves,V(154.+94.*I,416,211.-I*1.4),34,67.*I,68.);
            // Informational board faces the path, not the water.
            Rod(Forged,V(1175,357,185),V(1175,357,374),3.);
            Box(Myrtle,1137,1213,351,357,305,382);
            Frame(V(-54024,60312,0),V(-54106,60813,0));
            const double T=Span-1175.;
            Letter(TEXT("AARE"),V(T,-350,367),14,FColor::White);
            for(int K=0;K<3;++K)Front(Chalk,T-27,T+26.-K*7,-350,346.-10.*K,349.-10.*K);
        }

        // Glazed and blind bays. Each front shares the same terracotta band,
        // tapered voussoirs, sill section and transom height.
        if(Visible){
            auto MillBay=[&](double U,double Radius,double H,double Spring,int Rows,bool Blind,int Bay){
                const double L=U-Radius,R=U+Radius;
                const int Surface=Blind?OchreBrick:FactoryGlass;
                Front(Surface,L,R,20,H,Spring+.6);
                auto Arc=[&](double I,double W,double D){
                    const double A=I*PI/16.;
                    return V(U-W*FMath::Cos(A),D,Spring+W*FMath::Sin(A));
                };
                for(int K=0;K<16;++K){
                    const V P=Arc(K,Radius,20),Q=Arc(K+1,Radius,20);
                    Face(Surface,P,Q,V(Q.X,20,Spring-.25),V(P.X,20,Spring-.25),V::RightVector);
                    Face(K==8?Cap:K%5?KilnRed:Terracotta,Arc(K+.035,Radius,34),Arc(K+.965,Radius,34),
                        Arc(K+.965,Radius+19.,34),Arc(K+.035,Radius+19.,34),V::RightVector);
                    Face(GraniteBase,P,Q,Arc(K+1,Radius,34),Arc(K,Radius,34),V(U,20,Spring)-P);
                    if(!Blind && K>0 && K%4==0)Rod(Forged,V(U,27,Spring),Arc(K,Radius,27),1.9,5);
                }
                for(double X:{L-7.,R+7.}){
                    Box(OchreBrick,X-7,X+7,10,33,H,Spring);
                    Box(PaleStone,X-11,X+11,11,36,Spring-5,Spring);
                }
                if(!Blind){
                    if(Rows>5)MillPane(U,Radius,H,Spring,5,Rows,Bay);
                    for(int K=0;K<=5;++K){
                        const double X=L+2.*Radius*K/5.;
                        Front(Forged,X-1.9,X+1.9,28,H,Spring);
                    }
                    for(int K=1;K<=Rows;++K){
                        const double Z=H+(Spring-H)*K/Rows;
                        Front(K%3?BridgeSteel:Forged,L,R,29,Z-2.,Z+2.);
                    }
                }
                Box(PaleStone,L-17,R+17,9,41,H-14,H);
                Front(Slate,L-14,R+14,41.4,H-13,H-11);
            };
            for(int I=0;I<2;++I){
                if(I)Frame(V(-55990,64419,0),V(-55728,62780,0));
                else Frame(V(-55797,62757,0),V(-57461,62489,0));
                const double Top=I?1291.:1324.;
                Box(AgedLime,0,Span,-2,14,218,389);
                Box(PaleStone,0,Span,10,20,387,403);
                Front(OchreBrick,0,Span,11,403,Top);
                for(double H:{405.,597.,795.,989.,1180.,1264.})
                    Front(KilnRed,0,Span,12,H,H+H*.004+6.);
                for(double U:{18.,Span-18.}){
                    Box(GraniteBase,U-18,U+18,10,19,403,Top);
                    for(double H=409.;H<Top-27.;H+=49.)Front(OchreBrick,U-16,U+16,20,H,H+26);
                }
                for(int J=0;J<5;++J){
                    const double U=171.+(Span-342.)*.25*J;
                    Front(Recess,U-55,U+55,16,322,361);
                    for(int K=0;K<6;++K)Front(Lead,U-54,U+54,17,324+6*K,327+6*K);
                    Patina(TEXT("WaterStain_01"),V(U+31.,14,301),73,61,2,.4);
                    if(I)MillBay(U,102,496,1084,10,J==4,J+2);
                    else {
                        MillBay(U,90,450,680,5,false,J);
                        const double L=U-67.,R=U+67.;
                        Box(GraniteBase,L-12,R+12,11,29,898,1140);
                        Front(DeepGlass,L,R,30,911,1125);
                        for(int K=1;K<=3;++K)Front(Alloy,L+33.*K-1.6,L+33.*K+1.6,31,911,1125);
                        Front(Alloy,L,R,32,1057,1062);
                        if(J==1 || J==3){
                            const double Low=J==1?1000.:962.;
                            Front(Oxblood,L,R,34,Low,1127);
                            for(double H=Low;H<1126.;H+=7.)Front(WornWood,L,R,35,H,H+1.1);
                        }
                        Box(Cap,L-16,R+16,11,41,887,904);
                    }
                }
                const double Q=Span-55.;
                Rod(Lead,V(Q,33,250),V(Q,33,Top-39),6.5);
                Rod(Lead,V(Q,33,Top-39),V(Q,66,Top),6.5);
                for(double H=330.;H<Top-52.;H+=174.)Rod(Zinc,V(Q,33,H),V(Q,33,H+6),8.2);
                if(I){
                    Box(WornWood,0,Span,-2,74,1281,1302);
                    Rod(Zinc,V(0,74,1290),V(Span,74,1290),7.);
                    for(double U=32.;U<Span;U+=107.)
                        Rod(WornWood,V(U,12,1239),V(U,66,1284),6.,4);
                    Box(KilnRed,1399,1471,-162,-98,1294,1572);
                    Box(Terracotta,1393,1477,-168,-92,1565,1581);
                    Box(Slate,1401,1469,-160,-100,1581,1585);
                }else{
                    const V P(0,13,1324),Q0(571,13,1710),R0(1097,13,1710),S(Span,13,1324);
                    Face(OchreBrick,P,Q0,R0,S,V::RightVector);
                    for(double U:{650.,834.,1018.})MillBay(U,55,1364,1518,3,false,0);
                    Rod(WornWood,P+V(-24,20,0),Q0+V(0,20,0),21.,4);
                    Rod(WornWood,R0+V(0,20,0),S+V(24,20,0),21.,4);
                    Box(WornWood,564,1104,3,61,1696,1726);
                }
            }
        }
        // Perforated fence inset from MarziliUfer. Leave both ends open;
        // no collision volumes are attached to the grass or the shrubs.
        Frame(V(-55990,64419,0),V(-55728,62780,0));
        Block(880,304,347,756,3,92);
        if(Visible){
            for(int K=0;K<=7;++K){
                const double U=124.+K*216.;
                Rod(Forged,V(U,304,250),V(U,304,447),3.4,6);
                Rod(BridgeSteel,V(U,304,435),V(U,304,444),4.,6);
            }
            for(double Z:{291.,434.})Rod(Forged,V(124,304,Z),V(1636,304,Z),1.9,6);
            auto Wire=[&](V A,V B){
                const V Side(.69,0,0);
                for(double S:{1.,-1.})
                    Face(Forged,A-Side,A+Side,B+Side,B-Side,V(0,S,0));
            };
            for(int I=0;I<84;++I){
                const V A(124.+18.*I,304,291),B=A+V(18,0,143);
                Wire(A,B);Wire(A+V(18,.4,0),B-V(18,-.4,0));
            }
            for(int I=0;I<10;++I){
                const double U=190.+151.*I;
                QuartierProp(I%2?Leaves:Grass,V(U,321, I>8?270.:274.),36.+9.*(I%3),I*47.,88.);
            }
            // Coiling shoots and patchy ivy along two trunks inside the mesh.
            for(double U:{479.,1302.}){
                const double Z=U<800.?281.:284.;
                QuartierProp(TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),
                              V(U,222,Z-5.),861.,U*.41,553.);
                for(int J=0;J<3;++J){
                    V Prev(U,289.,Z);
                    for(int K=0;K<17;++K){
                        const double T=K*.84+1.8*J;
                        const V Q(U+27.*FMath::Sin(T)+J*33.-29.,307.+3.*J,Z+10.+K*(J+8.));
                        Rod(Pine,Prev,Q,1.,4);
                        const V Tip(8.*FMath::Cos(T),1.,8.),Rim(7.,-3.,-3.*FMath::Sin(T));
                        Face(K%4?Myrtle:Thyme,Q-Tip,Q+Rim,Q+Tip,Q-Rim,V::RightVector);
                        Prev=Q;
                    }
                }
            }
        }
    }
#endif
