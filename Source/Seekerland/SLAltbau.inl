    // Maulbeerstrasse 14. Sommerleist (1929), projecting hall (1939).
    // Surveyed fronts and roof levels, details after Bauinventar Stadt Bern.
    void Altbau()
    {
        Frame(V(-119066,425,0),V(-116509,1075,0));
        // Seven granite treads over the sloping pavement. Collision on the
        // landings and two balustrades, never on the decorative nosings.
        Box(Stone,1155,1483,0,96,3700,3848);
        for(int J=1;J<=7;++J)
            Box(Stone,1155,1483,62+34*J,96+34*J,3696,3848-16*J);
        for(double X:{1161.,1477.}){
            Rod(Slate,V(X,40,3938),V(X,96,3938),3,6);
            Rod(Slate,V(X,96,3938),V(X,334,3826),3,6);
            for(int I:{0,3,7})Rod(Slate,V(X,90+I*34,3843-I*16),V(X,90+I*34,3938-I*16),2,6);
        }
        for(double X:{1126.,1512.})Block(X,34,3900,20,33,240);
        Block(-2414,124,3714,144,92,67);
        Block(-1160,124,3726,88,92,67);
        Block(-843,127,3738,32,91,63);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }
        auto Sheet=[&](int M,double L,double R,double Y,double B,double T){
            Face(M,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),V::RightVector);
        };
        for(int J=0;J<=7;++J){
            const double Z=3848-16*J,Y=96+34*J;
            Box(PolishedSill,1155,1483,J?Y-34:15,Y+1,Z-14,Z+1);
            Box(Alloy,1167,1471,Y-6,Y-3,Z+1,Z+1.5);
        }
        // Surveyed triangle below the last riser. Open joints drain to the street.
        auto Paver=[](double U,double D){return V(U,D,3727.4-.0265*(U-1199)-.226*(D-320));};
        for(int J=0;J<4;++J)for(int I=0;I<8;++I){
            const double X=1159+40*I,D=333+20*J;
            Face((I+J*3)%7?ConcourseGranite:GraniteBase,Paver(X,D),Paver(X+39,D),
                 Paver(X+39,D+19),Paver(X,D+19),V::UpVector);
        }
        // Natural-stone base and joints. Return the deep portal into the door frame.
        Sheet(GraniteBase,0,2638,3,3660,4200);
        for(int J=0;J<9;++J){
            const int Z=3670+58*J;
            Sheet(Graphite,0,2638,4,Z,Z+1.4);
            for(int X=J%2?61:125;X<2636;X+=125)Sheet(Graphite,X,X+1,4,Z+1.4,Z+58);
        }
        Box(CutStone,0,2638,0,31,4186,4208);
        Box(PolishedSill,0,2638,0,38,4208,4213);
        Sheet(Recess,1145,1493,6,3848,4146);
        Sheet(FactoryGlass,1182,1456,9,3856,4139);
        for(double X:{1182.,1319.,1456.})Box(PowderSteel,X-4,X+4,10,15,3850,4140);
        for(double Z:{3854.,4074.,4140.})Box(PowderSteel,1179,1459,9,16,Z-4,Z+4);
        for(double X:{1296.,1342.}){
            Rod(Alloy,V(X,20,3922),V(X,20,3982),2);
            for(double Z:{3925.,3979.})Rod(Alloy,V(X,8,Z),V(X,20,Z),1.6,6);
        }
        for(double X:{1126.,1512.})Box(HonedLimestone,X-20,X+20,0,67,3702,4164);
        Box(HonedLimestone,1106,1532,0,67,4146,4173);
        Sheet(RailBlue,1538,1580,7,3949,3980);
        Letter(TEXT("14"),V(1559,9,3964),21,FColor::White);
        Box(BridgeSteel,1518,1528,64,212,4026,4156);
        const V U=Along,D=Out;
        for(double S:{1.,-1.}){
            Along=D*(-S);Out=U*S;
            const double Y=1523*S+7;
            Sheet(RailBlue,-140*S-70,-140*S+70,Y,4030,4152);
            Letter(TEXT("MUUBEERI"),V(-140*S,Y+2,4117),20,FColor::White);
            Letter(TEXT("BoulderBad"),V(-140*S,Y+2,4068),17,FColor(250,223,92));
        }
        Along=U;Out=D;
        // Steel barred openings. Short roller grille and a dark service gate at the east end.
        auto Casement=[&](double X,double Z,double H,int M,double Y=0.){
            Sheet(M,X-48,X+48,Y+9,Z,Z+H);
            for(double A:{X-48,X,X+48})Sheet(PaleStone,A-2.6,A+2.6,Y+11,Z,Z+H);
            for(double A:{Z,Z+H*.26,Z+H*.52,Z+H*.78,Z+H})
                Sheet(PaleStone,X-49,X+49,Y+12,A-1.7,A+1.7);
        };
        for(int K:{0,1,3}){
            const double X=295+512*K;
            Sheet(Recess,X-179,X+179,7,3842,4146);
            for(int J=-1;J<=1;++J)Casement(X+114*J,3848,276,FactoryGlass);
            Box(PolishedSill,X-189,X+189,0,29,3831,3844);
            for(double A:{X-176,X+176})Box(CutStone,A-6,A+6,5,22,3844,4146);
            for(int I=-8;I<=8;++I)Sheet(Forged,X+20*I-1,X+20*I+1,18,3844,4145);
            Box(PowderSteel,X-173,X+173,13,21,4052,4058);
        }
        Sheet(Recess,2135,2555,6,3680,4152);
        for(double X:{2149.,2345.,2541.})Box(Graphite,X-5,X+5,5,12,3700,4070);
        for(double Z:{3751.,4021.})Sheet(Graphite,2144,2546,12.5,Z,Z+8);
        for(int I=0;I<8;++I)Sheet(Graphite,2136,2554,8,4074+9*I,4079+9*I);
        for(double X:{2130.,2560.})Box(CutStone,X-6,X+6,0,25,3700,4160);
        Box(BridgeSteel,2135,2555,9,42,4147,4161);
        Patina(TEXT("WaterStain_03"),V(538,5,3804),96,185,2,.21);
        Patina(TEXT("WaterStain_01"),V(2604,5,3930),68,274,2,.26);

        // Paired relief piers separate the three sashes in every bay.
        // Project the middle row as five faceted lozenges on each pier.
        PlasterSkin(WornPlaster,0,2638,5,4213,5254,4210);
        for(int K=0;K<5;++K){
            const double X=295+512*K;
            for(int F=0;F<3;++F){
                const double Z=4280+334*F;
                Sheet(Recess,X-209,X+209,7,Z,Z+230);
                for(int J=-1;J<=1;++J){
                    const double C=X+151*J;
                    Casement(C,Z+6,195,(J+K*2+F)%5?FactoryGlass:Glass);
                    Sheet(Louvres,C-50,C+50,10,Z+205,Z+228);
                }
                Box(PolishedSill,X-221,X+221,2,31,Z-13,Z+1);
                Box(CutStone,X-217,X+217,3,19,Z+229,Z+238);
                for(double S:{-1.,1.}){
                    Box(CutStone,X+S*211-7,X+S*211+7,1,19,Z,Z+229);
                    const double A=X+S*75.5;
                    Box(CutStone,A-24,A+24,7,15,Z,Z+230);
                    for(int I=0;I<5;++I){
                        const double H=Z+23+46*I;
                        if(F==1){
                            const V Edge[]={V(A-22,15,H),V(A,15,H+17),V(A+22,15,H),V(A,15,H-17)};
                            const V Peak(A,29,H);
                            for(int N=0;N<4;++N){
                                const V P=Edge[N],Q=Edge[(N+1)%4];
                                Face(HonedLimestone,P,Q,Peak+(Q-P)*.001,Peak,V::RightVector);
                            }
                        }
                        else Box(HonedLimestone,A-19,A+19,15,25,H-8,H+8);
                    }
                }
            }
        }
        for(double X:{501.,1633.,2254.})
            Patina(TEXT("WaterStain_02"),V(X,6,4561),91,85,2,.19);
        Box(HonedLimestone,580,2058,3,128,4914,4936);
        Box(Zinc,580,2058,3,130,4936,4940);
        for(double X:{587.,2051.})Rod(PowderSteel,V(X,9,5032),V(X,124,5032),2.5,6);
        for(int J=0;J<=61;++J){
            const double X=587+J*24;
            Rod(PowderSteel,V(X,124,4940),V(X,124,5032),J%4?1.3:2.3,5);
        }
        for(double Z:{4950.,5032.})Rod(PowderSteel,V(587,124,Z),V(2051,124,Z),2.5,6);
        Box(CutStone,-29,2638,-2,94,5240,5275);
        Box(Zinc,-29,2638,-1,97,5275,5280);
        PlasterSkin(AgedLime,-29,2638,-76,5276,5590,5280);
        for(int J=0;J<9;++J){
            const double X=115+298*J;
            Sheet(Recess,X-112,X+112,-74,5331,5518);
            for(double S:{-52.,52.})Casement(X+S,5336,174,FactoryGlass,-81);
            Box(PolishedSill,X-117,X+117,-79,-61,5320,5332);
        }
        Box(CutStone,-29,2638,-87,-45,5588,5602);
        Box(Zinc,-29,2638,-87,-42,5602,5606);
        Box(BridgeSteel,-27,2638,80,86,5376,5381);
        for(int J=0;J<=25;++J)Box(Forged,-24+106*J,-21+106*J,82,85,5279,5376);

        // Ribbon oriel with swept returns. The eave is in region.bin at
        // depth 151..158. Glazing is set inside the rolled zinc drip.
        PlasterSkin(AgedLime,-3295,-10,2,3615,4340,3670);
        Sheet(GraniteBase,-3295,-10,4,3590,3737);
        auto Bay=[&](V A,V B,int I){
            const V AlongBay=(B-A).GetSafeNormal(),N(-AlongBay.Y,AlongBay.X,0);
            auto Band=[&](int M,double Z,double Top,double Offset){
                const V P=A+N*Offset,Q=B+N*Offset;
                Face(M,P+V(0,0,Z),Q+V(0,0,Z),Q+V(0,0,Top),P+V(0,0,Top),N);
            };
            Band(CutStone,3938,4036,0);
            Band(PowderSteel,4036,4051,2);
            Band(I%9?FactoryGlass:DeepGlass,4051,4295,0);
            Band(BridgeSteel,4164,4170,2);
            Rod(Graphite,A+V(0,0,4040),A+V(0,0,4295),3,6);
            Band(PowderSteel,4295,4308,3);
            Band(AgedLime,4308,4346,0);
            Band(Zinc,4346,4353,5);
            Face(Concrete,A+V(0,0,3938),B+V(0,0,3938),
                 V(B.X,1,3938),V(A.X,1,3938),-V::UpVector);
            Face(Zinc,A+V(0,0,4353),B+V(0,0,4353),
                 V(B.X,1,4353),V(A.X,1,4353),V::UpVector);
        };
        auto Post=[](int J){return V(-3130+78*J,159,0);};
        for(int J=0;J<38;++J)Bay(Post(J),Post(J+1),J);
        for(double S:{-1.,1.}){
            auto Arc=[&](int I){
                const double A=PI*I/12.;
                return V((S<0?-3130.:-166.)+S*153*FMath::Sin(A),6+153*FMath::Cos(A),0);
            };
            for(int J=0;J<6;++J){
                const V A=Arc(J),B=Arc(J+1);
                if(S<0)Bay(B,A,J);else Bay(A,B,J);
            }
        }
        Patina(TEXT("WaterStain_03"),V(-1569,3,3824),262,149,2,.24);
        Patina(TEXT("WaterStain_01"),V(-1059,160,3988),171,85,2,.22);
        Patina(TEXT("WaterStain_02"),V(-2536,160,3985),247,78,2,.26);
        // Changeable posters below the projecting band.
        const int Ink[]={Myrtle,RailBlue,Oxblood,Graphite,Terracotta};
        for(int J=0;J<5;++J){
            const double X=-2860+600*J;
            Box(Zinc,X-115,X+115,1,7,3778,3923);
            Sheet(Ink[J],X-111,X+111,8,3782,3919);
            for(int K=-1;K<2;++K){
                const double A=X+64*K,H=3853+24*FMath::Sin(1.5*J+K);
                Face((J+K)%2?Linen:Honey,V(A-31,10,H-28),V(A+4,10,H+34),
                     V(A+26,10,H+21),V(A+8,10,H-16),V::RightVector);
            }
        }
        // Paired axle elevations from the street triangles (not roof heights).
        const double Rack[][4]={{-2530,5,3695.92,3668.39},{-2427,-7,3693.5,3667.62},
            {-2300,-3,3696.89,3675.61},{-1224,6,3700.11,3681.45},
            {-1100,-3,3707.24,3687.53},{-835,-11,3719.87,3700.78}};
        const int Paints[]={Pine,Oxblood,Canvas,BridgeSteel,Amber,Lead};
        const V Start=Origin;
        int Index=0;
        for(const auto& R:Rack){
            const double Angle=R[1]*PI/180.;
            const V P=Start+U*R[0]+D*83.;
            Frame(P,P+U*FMath::Sin(Angle)+D*FMath::Cos(Angle));
            Cycle(0,0,Paints[Index++],R[2],R[3]-R[2]);
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
