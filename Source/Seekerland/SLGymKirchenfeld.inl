// Gymnasium Kirchenfeld, Kirchenfeldstrasse 25. The same survey frame
// describes ten pilasters, three recessed entrances and the two pavilions.
#if defined(SL_GYM_PLAYGROUND)
            if(Mode==714){
                Paint(8,0,Len,-490,530);
                Paint(7,31,Len-31,-460,-454);
                for(double U=82.;U<Len;U+=171.)Paint(7,U,U+2.,-470,530);
                continue;
            }
            if(Mode==715){
                Paint(8,0,Len,-1230,1230);
                Paint(0,Len*.5-2.5,Len*.5+2.5,-1140,-156.);
                Paint(0,Len*.5-2.5,Len*.5+2.5,156.,1126.);
                // Faded octagonal court centre.
                for(double S:{-1.,1.}){
                    Paint(5,Len*.5-60.,Len*.5+60.,145.*S-2.,145.*S+2.);
                    Paint(5,Len*.5+S*145.-2.,Len*.5+S*145.+2.,-60.,60.);
                    for(double T:{-1.,1.}){
                        const double Left=Len*.5+(S<0.?-145.:60.);
                        const double B0=T*205.+S*T*Len*.5;
                        Paint(5,Left,Left+85.,B0-2.75,B0+2.75,S*T);
                    }
                }
                for(double D:{-749.,745.})Paint(7,0.,Len,D,D+4.);
                continue;
            }
            if(Mode==716){
                Paint(11,0,Len,-285,237,0.,0.,3);
                Paint(8,0,Len,-406,-285);
                Paint(11,0,Len,237,274,0.,0.,2);
                Paint(7,0,Len,274,281);
                continue;
            }
#elif defined(SL_GYM_COURTS)
            if((X==-25200 || X==-12600) && Y==63000){
                const FVector GAxis=FVector(2425,-435,0).GetSafeNormal(),GDepth(-GAxis.Y,GAxis.X,0);
                auto GSite=[&](double U,double D){return FVector(-15193,67338,0)+(U+1232.)*GAxis+D*GDepth;};
                Segment(GSite(-4920,356),GSite(-1574,356),714);
                Segment(GSite(1564,356),GSite(4930,356),714);
                Segment(GSite(-1574,1480),GSite(1564,1480),715);
                Segment(GSite(-4920,2534),GSite(-1574,2534),716);
                Segment(GSite(1564,2534),GSite(4930,2534),716);
            }
#elif defined(SL_QUARTIER_TRIM)
    if(Site.X>-20500. && Site.X< -7000. && Site.Y>65200. && Site.Y<70500.){
        const FVector GS=Site-FVector(-15193,67338,0),GT=FVector(2425,-435,0).GetSafeNormal();
        const double GX=(GS|GT)-1232.,GY=GS.Y*GT.X-GS.X*GT.Y;
        const double GA=FMath::Abs(GX);
        if((GA<1698. && GY>=185. && GY<=280.) ||
           (GA<1238. && FMath::Abs(GY)<3. && Foot>4500.) ||
           (GA>=1660. && GA<=5010. && GY>=-129. && GY<=-70.) ||
           (GA>=4990. && GA<=6520. && FMath::Abs(GY)<15.) ||
           (GA>=1558. && GA<4976. && GY>=875. && GY<=2138. && Foot<3000.))continue;
    }
#elif defined(SL_QUARTIER_PORTAL)
    if(S==2 && X==-25200 && Y==63000){
        const FVector GT=FVector(2425,-435,0).GetSafeNormal();
        const FVector GA=FVector(-15193-X,67338-Y,0)+1232.*GT,GN(-GT.Y,GT.X,0);
        TArray<int32> Kept;
        Kept.Reserve(Indices.Num()+100);
        int Hits[3]={};
        for(int J=0;J<Indices.Num();J+=3){
            const int32* Tri=Indices.GetData()+J;
            const FVector P0=P[Tri[0]]-GA;
            const double U0=P0|GT;
            const int Bay=U0< -220.?0:U0>220.?2:1;
            const double Mid=-370.5+360.*Bay;
            bool Front0=FMath::Abs(U0-Mid)<122. && FMath::Abs((P0|GN)-199.)<2.;
            for(int K=1;K<3 && Front0;++K){
                const FVector Q=P[Tri[K]]-GA;
                Front0=FMath::Abs((Q|GT)-Mid)<122. && FMath::Abs((Q|GN)-199.)<2.;
            }
            if(!Front0){Kept.Append(Tri,3);continue;}
            ++Hits[Bay];
            WellFragments(Tri,Kept,[&](FVector Q,int Clip){
                const double Delta=((Q-GA)|GT)-Mid;
                return Clip==0?Delta+104.:Clip==1?104.-Delta:Clip==2?Q.Z-2980.:3500.-Q.Z;
            });
        }
        if(Hits[0]==2 && Hits[1]==2 && Hits[2]==2)Indices=MoveTemp(Kept);
    }
#else
    void GymKirchenfeld(){
        Frame(V(-15193,67338,0),V(-12768,66903,0));
        const V Front=V::RightVector,Up=V::UpVector;
        const V East=Along,South=Out,Base=At(V(1232,0,0));
        Frame(Base,Base+East*100.);
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Panel=[&](int32 Id,double L,double R,double D,double Z,double H){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,Z+H),V(L,D,Z+H),Front);
        };
        auto Tread=[&](double L,double R,double A,double B,double H){
            Block((L+R)*.5,(A+B)*.5,(H+2770.)*.5,(R-L)*.5,(B-A)*.5,(H-2770.)*.5);
            if(!Show)return;
            Box(GraniteBase,L,R,A,B,2768,H-6);
            Box(PolishedSill,L,R,A,B+.7,H-6,H);
            Box(Stone,L,R,B-7,B-5,H,H+.2);
            for(double U=L+115;U<R-2;U+=131.)Box(GraniteBase,U,U+.7,A,B,H,H+.12);
        };
        Tread(-1630,1610,191,395,3058);
        for(int I=0;I<7;++I)Tread(-1630,1610,395.+39*I,434.+39*I,3043.-15*I);
        Tread(-1070,545,668,710,2936);Tread(1190,1610,668,710,2936);
        auto Grid=[&](double X,double D,double Z,double H,double W,int Rows){
            Panel(DeepGlass,X-W,X+W,D,Z,H);
            for(int I=-2;I<=2;++I){
                const double A=X+(W-2.)*.5*I;
                Box(Linen,A-2,A+2,D,D+3,Z,Z+H);
            }
            for(int K=0;K<=Rows;++K){
                const double B=Z+K*H/Rows;
                Panel(Linen,X-W,X+W,D+3.4,B-2.2,4.4);
            }
        };
        for(int I=-4;I<=4;++I){
            const double X=-10.5+360.*I;
            const bool Entry=FMath::Abs(I)<=1;
            if(Entry){
                Block(X,102,3008,112,95,50);
                Block(X,4,3260,111,16,210);
                Block(X,100,3474,112,105,29);
                for(double S:{-1.,1.})Block(X+S*106,101,3254,6,106,207);
            }else Block(X,259,3080,91,32,22);
            if(!Show)continue;
            // Doors are set two metres into the original bays.
            const double D=Entry?28.:207.;
            if(Entry){
                Box(HonedLimestone,X-108,X+108,3,192,2960,3058);
                Box(WarmAshlar,X-113,X+113,-9,16,3034,3502);
                Box(Stone,X-112,X+112,5,213,3446,3501);
                for(double S:{-1.,1.}){
                    const double A=X+106.*S,U=X+47.*S;
                    Box(AgedLime,A-6,A+6,6,210,3057,3447);
                    Box(WalnutSeat,U-46,U+46,16,28,3058,3341);
                    for(double Z:{3094.,3175.,3256.})Panel(DeepGlass,U-32,U+32,29,Z,66);
                    Box(Brass,X+S*15-2,X+S*15+2,29,36,3148,3212);
                }
            }else{
                if(I==3)Panel(CutStone,X-103,X+103,D,3126,218);
                else Grid(X,D,3126,218,96,4);
                for(int K=0;K<5;++K)Box(Myrtle,X-91,X+91,229+13*K,241+13*K,3094,3100);
                for(int K=0;K<4;++K)Box(Myrtle,X-91,X+91,224,230,3110+11*K,3118+11*K);
                for(double S:{-1.,1.})Box(Forged,X+60*S-3,X+60*S+3,234,287,3058,3094);
            }
            auto Arch=[&](double T,double R,double Depth){return V(X+R*FMath::Cos(T),Depth,3342.+R*FMath::Sin(T));};
            for(int K=0;K<18;++K){
                const double A=K*PI/18.,B=(K+1)*PI/18.;
                Face(I==3?CutStone:DeepGlass,Arch(A,.1,D),Arch(A,99,D),Arch(B,99,D),Arch(B,.1,D),Front);
                Face(CutStone,Arch(A,98,215),Arch(A,114,215),Arch(B,114,215),Arch(B,98,215),Front);
                if(I!=3 && K%3==0)Rod(Linen,Arch(A,7,D+3),Arch(A,98,D+3),2.4,6);
                if(Entry){
                    const V P0=Arch(A,99,212),P1=Arch(B,99,212);
                    Face(AgedLime,P0,P1,Arch(B,99,D),Arch(A,99,D),V(X,212,3300)-P0);
                    Face(CutStone,P0,P1,V(P1.X,212,3508),V(P0.X,212,3508),Front);
                }
            }
            Box(Linen,X-99,X+99,D,D+4,3338,3346);
            Box(HonedLimestone,X-120,X+120,197,259,3501,3519);
            Grid(X,207,3528,544,98,8);
            Box(Linen,X-97,X+97,207,218,3784,3800);
            for(int K=0;K<6;++K){
                const double A=X-102+34*K;
                for(double S:{-1.,1.}){
                    Rod(Forged,V(A+17,253,3519),V(A+17+S*17,253,3556),1.45,4);
                    Rod(Forged,V(A+17+S*17,253,3556),V(A+17,253,3593),1.45,4);
                }
            }
            Box(Forged,X-107,X+107,250,256,3591,3597);
            Panel(WarmAshlar,X-112,X+112,205,4110,123);
            for(int J=0;J<3;++J){
                const double A=X+66.*(J-1);
                Rod(PaleStone,V(A,204,4172),V(A,211,4172),27,16);
                Rod(CutStone,V(A,211,4172),V(A,217,4172),16,16);
            }
        }
        // Outside the three doors. Raised forecourt, not a street-height prop.
        for(double X:{-552.,529.}){
            Block(X,338,3107,21,21,49);
            if(!Show)continue;
            Rod(Graphite,V(X,338,3057),V(X,338,3152),21,18);
            Rod(Zinc,V(X,338,3141),V(X,338,3144),22,18);
            Rod(Recess,V(X,338,3152),V(X,338,3154),16,16);
        }
        for(double X:{-1077.,1056.}){
            for(int J=0;J<3;++J){
                const double D=1030.+J*435.,H=J==0?2910.:2912.;
                Block(X,D,H+35,119,35,35);
                for(double S:{-1.,1.})Block(X,D+S*74,H+22,119,17,22);
                if(!Show)continue;
                Box(Zinc,X-119,X+119,D-36,D+36,H+68,H+74);
                for(double S:{-1.,1.}){
                    const double U=X+S*90;
                    Box(PowderSteel,X-119,X+119,D+74*S-16,D+74*S+16,H+42,H+46);
                    Rod(Lead,V(U,D-74,H+5),V(U,D+74,H+5),4,7);
                    for(double T:{-1.,1.}){
                        Rod(Alloy,V(U,D+29*T,H+3),V(U,D+22*T,H+69),3,6);
                        Rod(Alloy,V(U,D+74*T,H+4),V(U,D+74*T,H+43),3,6);
                    }
                }
                for(int K=-10;K<=10;++K)for(double Offset:{-18.,0.,18.})
                    Box(PowderSteel,X+11*K-1.8,X+11*K+1.8,D+Offset-1.8,D+Offset+1.8,H+74,H+74.3);
            }
        }
        // The south basin is a shallow circular segment, 23 m across. A calm
        // shader with rain rings keeps this surface separate from the river current.
        auto Pool=[&](double T){return V(45.+1150.*T,2642.+536.*(1.-T*T),2911.);};
        for(int I=0;I<16;++I){
            const V A=Pool((I-8)/8.),B=Pool((I-7)/8.);
            const V M=(A+B)*.5;
            const double BackD=M.Y;
            if(BackD>2643.)Block(M.X,(2642.+BackD)*.5,2844,72,(BackD-2642.)*.5,67);
            Block(M.X,M.Y,2848,V::Dist(A,B)*.5,15,75,B-A);
            if(!Show)continue;
            const V Slab=V::CrossProduct(Up,B-A).GetSafeNormal()*15.;
            Face(GraniteBase,A+Slab-146.*Up,B+Slab-146.*Up,B+Slab+7.*Up,A+Slab+7.*Up,Slab);
            Face(CutStone,A-Slab,B-Slab,B-Slab+12.*Up,A-Slab+12.*Up,-Slab);
            Face(PolishedSill,A-Slab+12.*Up,B-Slab+12.*Up,B+Slab+12.*Up,A+Slab+12.*Up,Up);
            Face(PolishedSill,A+Slab+5.*Up,B+Slab+5.*Up,B+Slab+12.*Up,A+Slab+12.*Up,Slab);
            const V A0(A.X,2641,2911),B0(B.X,2641,2911);
            Face(BasinWater,A0,B0,B,A,Up);
        }
        Block(45,2641,2855,1154,18,68);
        for(double D:{985.,2022.}){
            Block(1495,D,2953,21,21,46);Block(-1505,D,2953,21,21,46);
        }
        if(!Show)return;
        for(int I=0;I<12;++I){
            const double L=-1105.+I*2300./12.;
            Box(CutStone,L,L+191.6,2624,2659,2785,2914);
            Box(PolishedSill,L,L+191.,2621,2662,2914,2923);
        }
        for(int I=0;I<10;++I){
            const double X=360.*I-1630.;
            Box(PaleStone,X-63,X+63,263,278,2894,4354);
            Box(HonedLimestone,X-66,X+66,267,286,2900,3242);
            for(int J=0;J<11;++J){
                const double U=X-56.+11.*J;
                Face(Stone,V(U,278,3242),V(U+2,281,3242),V(U+2,281,4279),V(U,278,4279),Front);
                Face(PaleStone,V(U+2,281,3242),V(U+7,278,3242),V(U+7,278,4279),V(U+2,281,4279),Front);
            }
            Box(PolishedSill,X-66,X+66,255,284,4274,4285);
            for(int K=0;K<6;++K){
                const double A=K/6.,B=(K+1)/6.;
                auto Curl=[&](double F,double S){return V(X+S*(63.+28.*F*F),279.+22.*F*F,4285.+99.*F);};
                Face(HonedLimestone,Curl(A,-1),Curl(A,1),Curl(B,1),Curl(B,-1),Front);
                for(double S:{-1.,1.})Face(PaleStone,Curl(A,S),Curl(B,S),Curl(B,S)-31.*Front,Curl(A,S)-31.*Front,S*V::ForwardVector);
                for(double S:{-.72,-.36,0.,.36,.72})Rod(CutStone,Curl(A,S),Curl(B,S),2.4,4);
            }
            if(I%3==0)Patina(TEXT("WaterStain_01"),V(X,286,3156),78,167,2,.37);
        }
        Box(PaleStone,-1695,1675,195,300,4383,4510);
        Box(PolishedSill,-1720,1700,196,314,4510,4544);
        Box(Stone,-1753,1733,193,325,4544,4561);
        Box(Zinc,-1755,1735,195,327,4561,4573);
        Letter(TEXT("G  Y  M  N  A  S  I  V  M"),V(-10,302,4448),52,FColor(52,46,42));
        Box(WarmAshlar,-1233,1233,-4,5,4572,5043);
        for(int J=0;J<12;++J)Grid((J-5.5)*190.,13,4617,257,62,3);
        Box(Zinc,-1280,1280,-3,66,5032,5054);
        for(int J=-34;J<=34;++J)Box(PaleStone,37*J-10,37*J+10,1,42,4998,5034);
        Rod(Zinc,V(0,-630,5266),V(0,-630,5771),4,6);
        // Feathered silhouettes on the two acroteria.
        for(double S:{-1.,1.}){
            const double X=1586.*S;
            Box(Stone,X-78,X+78,126,265,4572,4604);
            auto Relief=[&](double U,double H){return V(X+S*U,220,4604.+H);};
            Rod(Bronze,Relief(-48,49),Relief(28,61),27,9);
            Rod(Bronze,Relief(29,62),Relief(46,116),17,8);
            Rod(CopperShade,Relief(42,114),Relief(66,111),14,8);
            for(double U:{-44.,34.})Rod(Bronze,Relief(U,47),Relief(U+7,0),9,7);
            for(int K=0;K<7;++K){
                const V A=Relief(13.,52.+K*3),B=Relief(-92.+K*9,85.+K*9);
                Face(CopperShade,A,B,B+11.*Up,A+18.*Up,Front);
                Rod(Bronze,A,B,3.5,6);
            }
        }
        // Window ranks on the classroom wings, recessed behind the colonnade.
        for(double S:{-1.,1.}){
            const double A=S*1680.,B=S*4994.;
            const double D=S>0?-117.:-120.;
            Box(WarmAshlar,FMath::Min(A,B),FMath::Max(A,B),D-8,D+6,2580,4405);
            for(int J=0;J<12;++J){
                const double X=S*(1827.+J*274.);
                for(int K=0;K<3;++K){
                    const double H=3080.+K*438.;
                    Grid(X,D+10,H,276,69,4);
                    Box(PolishedSill,X-76,X+76,D+5,D+26,H-8,H);
                    if((J+3*K)%7==1)Panel(Linen,X-67,X+67,D+15,H+113,163);
                }
                Rod(CutStone,V(X,D+5,3872),V(X,D+14,3872),36,16);
                Rod(PaleStone,V(X,D+15,3872),V(X,D+20,3872),24,16);
                Box(KilnRed,X-71,X+71,-347,-159,4450,4535);
                Panel(DeepGlass,X-39,X+39,-157,4454,76);
                for(double T:{-1.,1.}){
                    const V Q(X,-143,4580),R(X+T*91,-143,4535);
                    Face(KilnRed,Q,R,R-200.*Front,Q-200.*Front,Up);
                }
            }
            Rod(Zinc,V(A,-60,4416),V(B,-60,4416),7,7);
        }
        auto Bin=[&](double X,double D,double Z){
            Rod(Graphite,V(X,D,Z-7),V(X,D,Z+90),23,18);
            Rod(Zinc,V(X,D,Z+86),V(X,D,Z+93),24,18);
            Rod(Recess,V(X,D,Z+93),V(X,D,Z+94),18,16);
        };
        // Berna25 and the western pavilion. The three-quarter glass ridges
        // stop before the solid end bays. Keep both gable doorways unobstructed.
        for(int I=0;I<2;++I){
            const double S=I?1.:-1.,X=I?1564.:-1574.,R=I?2124.:2131.;
            const double D=I?884.:889.;
            const double L=I?1564.:-4960.,Right=I?4966.:-1574.;
            Frame(Base,Base+100.*East);
            Box(WarmAshlar,L,Right,R-13,R+8,2680,3315);
            for(int K=0;K<17;++K){
                const double A=FMath::Lerp(L,Right,K/17.);
                Panel(CutStone,A,A+2,R+9,2680,635);
                if(I && K<12)Grid(A+97,R+13,2970,211,88,2);
            }
            for(double H:{2951.,3063.,3175.,3287.})Panel(CutStone,L,Right,R+10,H,2);
            if(I){
                Box(Zinc,L,Right-934,R+6,R+40,3181,3198);
                Letter(TEXT("BERNA25"),V(2690,R+13,3247),51,FColor(55,56,49));
            }
            // Green perimeter either side of the surveyed lantern.
            for(double V0:{D+92,R-108}){
                for(int K=0;K<5;++K){
                    const double U=X+S*(260.+K*475.);
                    QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                                 V(U,V0,3315),50.+6*(K%3),89.*K,168);
                }
            }
            Frame(Base+X*East+(I?D:R)*South,Base+X*East+(I?R:D)*South);
            const double C0=Span*.5;
            for(int K=0;K<6;++K){
                const double U=Span*K/6.;
                Box(PaleStone,U,U+Span/6.-1.5,-2,6,2690,3314);
                for(double H:{2965.,3077.,3189.,3301.})Panel(CutStone,U,U+Span/6.,7,H,2);
            }
            Box(Zinc,0,Span,4,17,3301,3323);
            Box(DeepGlass,C0-112,C0+112,6,11,2907,3297);
            for(int K=-2;K<=2;++K)Box(Alloy,C0+K*54-2,C0+K*54+2,11,15,2908,3297);
            for(double H:{2926.,3166.})Box(Alloy,C0-110,C0+110,11,15,H,H+5);
            for(double T:{-1.,1.}){
                const V A(C0,63,3474),B(C0+T*154.,63,3324);
                Face(FactoryGlass,A,B,B-Front*2480.,A-Front*2480.,Up);
                Face(ShopPane,A+.7*Up,B+.7*Up,B-Front*2480.+.7*Up,A-Front*2480.+.7*Up,Up);
                Face(Glass,V(C0,63,3324),B,A,A-2.*Up,Front);
                for(int J=0;J<=16;++J)Rod(Alloy,A-155.*J*Front,B-155.*J*Front,3,6);
                Rod(Zinc,B,B-Front*2480.,4,6);
                Rod(Alloy,V(C0+T*14.,27,3002),V(C0+T*14.,27,3050),2,5);
            }
            Bin(103.,69.,2910.);Bin(Span-103.,69.,2913.);
        }
        Frame(Base,Base+100.*East);
        // Green backing follows the bow of the stone rim, with open paths at each end.
        for(int K=0;K<27;++K){
            const double T=(K-13.)/13.;
            const V P=Pool(T)+V(0,58,-37);
            const double Z=2811.+16.*T+42.*T*T;
            Box(Myrtle,P.X-45,P.X+45,P.Y-19,P.Y+19,Z-41,Z+45);
            for(int J=0;J<9;++J){
                const double X=P.X-44+11*J,H=Z+46.+5.*FMath::Sin(J*3.+K);
                const V A(X,P.Y,H);
                Face(J%3?Thyme:Myrtle,A-24.*Front,A+V(7,-23,13),A+V(14,-23,0),A-29.*Up,Front);
            }
        }
        for(int K=0;K<2;++K){
            const double X=K?1441.:-1395.,Z=K?2834.:2786.;
            Rod(Graphite,V(X,3310,Z-47),V(X,3310,Z+556),6,8);
            for(int J=0;J<6;++J){
                auto Bend=[&](int L){
                    return V(X,3390.-80.*FMath::Cos(PI*L/12.),Z+556.+80.*FMath::Sin(PI*L/12.));
                };
                Rod(Graphite,Bend(J),Bend(J+1),5,6);
            }
            Box(Graphite,X-15,X+15,3384,3461,Z+627,Z+641);
            Box(Linen,X-13,X+13,3386,3459,Z+624,Z+627);
        }
        const TCHAR* Maple=TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02");
        QuartierProp(Maple,V(3175,2661,2914),877,27,608);
        QuartierProp(Maple,V(-2395,2640,2909),830,142,588);
    }
#endif
