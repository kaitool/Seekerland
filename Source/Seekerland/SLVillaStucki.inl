    // Villa Stucki, Seftigenstrasse 11. West entrance and lower garden
    // share the surveyed hipped roof but differ by nearly a metre at grade.
    void VillaStucki(){
        const V O(-144278,82043,0),P(-144650,82858,0);
        Frame(O,P);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Panel=[&](int M,double A,double B,double D,double Z,double H){
            Face(M,V(A,D,Z),V(B,D,Z),V(B,D,Z+H),V(A,D,Z+H),V::RightVector);
        };
        auto Front=[&](double L,double R,double Y){
            Panel(Lime,L,R,Y,3278,853);
            Panel(GraniteBase,L,R,Y+1,3160,152);
            for(double Z:{3311.,3662.,3720.,4118.})
                Box(CutStone,L,R,Y-6,Y+19,Z-6,Z+9);
            Box(HonedLimestone,L,R,Y-9,Y+52,4131,4148);
            Rod(Zinc,V(L,Y+54,4147),V(R,Y+54,4147),6,7);
            for(double C:{L+19,R-19}){
                Panel(Graphite,C-19,C+19,Y+2,3317,803);
                for(int I=0;I<20;++I)Box(CutStone,C-19,C+19,Y,Y+12,3318+I*40,3356.5+I*40);
            }
        };
        auto Window=[&](double X,double D,double Z,bool Door=false){
            const double B=Door?Z-69:Z;
            Panel(Recess,X-74,X+74,D+2,B,Z+237-B);
            Panel(FactoryGlass,X-62,X+62,D+4,B,Z+229-B);
            for(double S:{-1.,1.}){
                const double A=X+109*S;
                Box(CutStone,X+S*69-7,X+S*69+7,D+1,D+16,B,Z+243);
                Panel(Canvas,X+61*S-3,X+61*S+3,D+7,B,Z+229-B);
                Box(Pine,A-31,A+31,D+3,D+13,B,Z+233);
                Panel(GreenCedar,A-25,A+25,D+14,B+7,Z+130-B);
                for(int J=0;J<14;++J)Panel(Myrtle,A-25,A+25,D+15,Z+139+6*J,3.5);
                for(double Q:{B+26,Z+210})Panel(Forged,A-13*S-16,A-13*S+16,D+16,Q,3);
            }
            Panel(Canvas,X-3,X+3,D+8,B,Z+229-B);
            for(double A:{B,Z+78,Z+163,Z+229})Panel(Canvas,X-62,X+62,D+9,A,5);
            Box(CutStone,X-93,X+93,D,D+25,Z+233,Z+256);
            Box(PolishedSill,X-86,X+86,D,D+27,B-8,B+1);
            if(!Door){
                Box(CutStone,X-73,X+73,D,D+12,Z-55,Z-10);
                Panel(Grey,X-63,X+63,D+13,Z-49,34);
                Panel(Cap,X-58,X+58,D+14,Z-45,26);
            }
        };
        auto Dormer=[&](double X,double Y,double Z){
            Box(Lime,X-61,X+61,Y-211,Y,Z-42,Z+107);
            Panel(Recess,X-44,X+44,Y+2,Z-18,122);
            Panel(Glass,X-39,X+39,Y+3,Z-14,111);
            Panel(Canvas,X-2,X+2,Y+5,Z-14,110);
            Panel(Canvas,X-39,X+39,Y+6,Z+54,4);
            for(double S:{-1.,1.}){
                const V A(X+68*S,Y+15,Z+105),B(X,Y+15,Z+149),Run(0,-237,0);
                Face(Zinc,A,B,B+Run,A+Run,V::UpVector);
                Face(CutStone,V(X+68*S,Y,Z+105),V(X,Y,Z+149),V(X,Y,Z+99),V(X+68*S,Y,Z+99),V::RightVector);
                Rod(Chalk,A,B,4,6);
            }
        };
        // Two scrolls grow back towards each upright inside the iron rails.
        auto Rail=[&](double A,double B,double Y,double Z,int Num){
            for(double H:{9.,81.,89.})Rod(Forged,V(A,Y,Z+H),V(B,Y,Z+H),H>83?2.4:1.4,5);
            for(int J=0;J<=Num;++J){
                const double X=A+(B-A)*J/Num;
                Rod(Forged,V(X,Y,Z),V(X,Y,Z+89),1.65,5);
                if(J==Num)break;
                for(double S:{-1.,1.}){
                    auto Curl=[&](int I){
                        const double T=.69*I,R=20-1.32*I;
                        return V(X+18-R*FMath::Cos(T),Y,Z+45+S*(18+R*FMath::Sin(T)));
                    };
                    for(int I=0;I<8;++I)Rod(Forged,Curl(I),Curl(I+1),1,4);
                }
            }
        };
        Box(Stone,-568,-292,1636,1746,3268,3343);
        for(int J=0;J<3;++J)Box(Stone,-568,-292,1746+J*34,1780+J*34,3268,3330-J*13);
        Block(-1380,2010,3312,119,74,54);
        if(Draw){
            Front(-1838,-649,1607);Front(-649,-116,1642);
            Box(CutStone,-655,-643,1606,1644,3268,4148);
            for(double X:{-1463.,-1161.,-859.}){
                Window(X,1607,3412);Window(X,1607,3750);
                Dormer(X,1619,4258);
                Panel(Recess,X-35,X+35,1610,3273,32);
                for(int I=-3;I<=3;++I)Panel(Forged,X+I*9-1,X+I*9+1,1611,3273,32);
            }
            Window(-430,1642,3750);
            Dormer(-430,1707,4290);
            for(double X:{-1815.,-671.})Rod(Zinc,V(X,1632,3264),V(X,1632,4147),5);
            Rod(CutStone,V(-1732,1607,3892),V(-1732,1625,3892),42,20);
            Rod(WarmAshlar,V(-1732,1624,3892),V(-1732,1629,3892),33,18);
            Patina(TEXT("WaterStain_02"),V(-1030,1608,3359),117,84,2,.18);
            Patina(TEXT("WaterStain_03"),V(-1680,1608,3435),109,240,2,.22);
            // Walnut doors, segmental fanlight and wrought glass canopy.
            Panel(Oak,-528,-332,1645,3343,203);
            for(double X:{-479.,-381.}){
                Panel(WalnutSeat,X-42,X+42,1646,3358,63);
                Panel(DeepGlass,X-40,X+40,1647,3431,106);
                Box(CutStone,X-31,X+31,1646,1658,3343,3352);
            }
            Rod(Brass,V(-418,1653,3434),V(-418,1653,3475),2.4,7);
            auto ArchP=[](int I,double R){return V(-430+R*FMath::Cos(PI*I/16.),1648,3546+R*FMath::Sin(PI*I/16.));};
            for(int I=0;I<16;++I){
                Face(DeepGlass,ArchP(I,98),ArchP(I+1,98),ArchP(I+1,.1),ArchP(I,.1),V::RightVector);
                Rod(CutStone,ArchP(I,104),ArchP(I+1,104),8,6);
                if(I%4==0)Rod(WornWood,ArchP(I,0),ArchP(I,98),2,5);
            }
            for(int I=-2;I<=2;++I){
                const double X=-430+65*I;
                Rod(Forged,V(X,1640,3679),V(X,1830,3656),2.3,6);
                if(I==-2 || I==2){
                    Rod(Forged,V(X,1646,3504),V(X,1791,3661),2,6);
                    Rod(Forged,V(X,1646,3504),V(X,1646,3672),3,6);
                }
            }
            const V A(-562,1642,3679),B(-298,1642,3679),H(0,188,-23);
            for(double S:{-1.,1.})Face(ShopPane,A,B,B+H,A+H,V(0,0,S));
            Rod(Forged,A+H,B+H,3,6);
            Box(WalnutSeat,-276,-180,1640,1648,3434,3464);
            Letter(TEXT("Villa Stucki"),V(-228,1650,3449),14,FColor::White);
            // Loose gravel falls across the cafe seating and into the lawn.
            auto Gravel=[](double X,double Y){return V(X,Y,3271.5+(X+1330)*.014+(Y-1950)*.003);};
            const V W=Gravel(-1380,2010);
            Box(WalnutSeat,-1460,-1300,1976,2044,3340,3345);
            for(double X:{-1444.,-1316.})for(double Y:{1987.,2033.})
                Rod(Forged,Gravel(X,Y)-V(0,0,3),V(X,Y,3341),2.3,5);
            for(double S:{1.,-1.})for(double X:{-1420.,-1340.}){
                const double Y=2010+S*62;
                for(int I=-2;I<=2;++I)Box(Oak,X-19,X+19,Y+8*I-3,Y+8*I+3,3311,3315);
                for(double U:{-17.,17.})for(double T:{-17.,17.}){
                    const V Foot=Gravel(X+U,Y+T*S)-V(0,0,4);
                    Rod(Forged,Foot,V(X+U,Y+T*S,T<0?3313:3355),1.6,5);
                }
                for(double Z:{3337.,3349.})Box(Oak,X-19,X+19,Y+S*17-2,Y+S*17+2,Z,Z+8);
            }
            Rod(Oak,W-V(0,0,4),W+V(0,0,276),3,7);
            auto Rim=[&](int J){return W+V(168*FMath::Cos(PI*J/6.),168*FMath::Sin(PI*J/6.),228);};
            for(int J=0;J<12;++J){
                const V Tip=W+V(0,0,276),L=Rim(J),R=Rim(J+1);
                for(double S:{1.,-1.})Face(J%3?Canvas:Chalk,L,R,Tip+(R-L)*.001,Tip,V(0,0,S));
                Rod(Oak,Tip,R,1.4,5);
            }
            Cycle(-1084,1690,Pine,3278.13,2.16);
        }
        // Garden faces east. A shallow fan of stone stairs widens down the hill.
        Frame(O,O+(O-P));
        Box(Stone,263,1867,-3,356,3161,3343);
        auto Fan=[](int J,int I){
            const double T=.114*(I-5),R=205+J*34;
            return V(1280+R*FMath::Sin(T),187+R*FMath::Cos(T),3343-17*J);
        };
        for(int J=0;J<=8;++J){
            auto Back=[&](int I){return J?Fan(J-1,I)-V(0,0,17):V(Fan(0,I).X,356,3343);};
            for(int I=0;I<10;++I){
                const V L=Fan(J,I),R=Fan(J,I+1),Drop(0,0,J==8?48:17);
                Face(Slate,Back(I),Back(I+1),R,L,V::UpVector);
                Face(Slate,L,R,R-Drop,L-Drop,V::RightVector);
            }
            for(int I:{0,10}){
                const V L=Back(I),R=Fan(J,I),Side(I?1: -1,0,0);
                Face(Stone,L,R,V(R.X,R.Y,3160),V(L.X,L.Y,3160),Side);
                if(!(J%2))Rod(Forged,R,R+V(0,0,87),2.1,6);
                if(J)Rod(Forged,Fan(J-1,I)+V(0,0,87),R+V(0,0,87),2.6,6);
            }
        }
        Block(559,181,3381,88,48,39);
        if(Draw){
            Front(1,1283,5);Front(1345,1805,96);
            for(double X:{190.,487.,784.,1081.}){
                Window(X,5,3412,X>300);Window(X,5,3750);
                if(X<900)Dormer(X,-38,4250);
            }
            Window(1575,96,3412,true);Window(1575,96,3750,true);
            Box(CutStone,1424,1726,90,221,3650,3679);
            Rail(1432,1720,216,3679,8);
            for(double X:{1432.,1720.}){
                Rod(Forged,V(X,96,3768),V(X,216,3768),2.4,6);
                Rod(CutStone,V(X,103,3565),V(X,202,3659),10,6);
            }
            // A cafe set keeps the strip along the outer railing open.
            Rod(Forged,V(559,181,3342),V(559,181,3416),4);
            Rod(WalnutSeat,V(559,181,3414),V(559,181,3419),43,20);
            for(double S:{-1.,1.}){
                const double X=559+S*65;
                for(double U:{-16.,16.})for(double Y:{164.,198.})
                    Rod(Forged,V(X+U,Y,3343),V(X+U,Y,U*S>0?3428:3387),1.4,5);
                for(int J=-2;J<=2;++J)Box(Oak,X+J*7-3,X+J*7+3,161,201,3384,3388);
                for(double Z:{3411.,3423.})Box(WalnutSeat,X+16*S-2,X+16*S+2,161,201,Z,Z+7);
            }
            Rod(Oak,V(559,181,3418),V(559,181,3622),2.6);
            for(int J=0;J<10;++J){
                auto Shade=[](int N){return V(559+135*FMath::Cos(.2*PI*N),181+135*FMath::Sin(.2*PI*N),3575);};
                const V A=Shade(J),B=Shade(J+1),T(559,181,3622);
                for(double S:{1.,-1.})Face(Canvas,A,B,T+(B-A)*.001,T,V(0,0,S));
                Rod(Oak,T,A,1.6,6);
            }
            Rail(264,1164,349,3343,25);
            Rail(1396,1864,349,3343,13);
            for(double X:{267.,1862.}){
                Rod(Forged,V(X,0,3432),V(X,349,3432),2.7,6);
                for(int J=1;J<=8;++J)Rod(Forged,V(X,41*J,3343),V(X,41*J,3432),1.8,5);
            }
            Box(HonedLimestone,263,1867,330,358,3310,3342);
            Patina(TEXT("WaterStain_01"),V(1175,359,3324),138,29,2,.22);
            Patina(TEXT("WaterStain_02"),V(1713,359,3326),89,26,2,.17);
            Patina(TEXT("WaterStain_03"),V(917,6,4064),135,85,2,.19);
            for(int J=0;J<16;++J){
                const double X=1865+J*39;
                const V A(X,18,3640),B(X+39,18,3640),Run(0,246,-56);
                for(double S:{1.,-1.})Face(J%2?Graphite:Chalk,A,B,B+Run,A+Run,V(0,0,S));
                Panel(J%2?Graphite:Chalk,X,X+39,264,3563,21);
            }
            for(double X:{1865.,2489.})Rod(PowderSteel,V(X,15,3420),V(X,260,3584),2.5,6);
            // South return and its chamfered projecting bay.
            const V U=Along,D=Out;
            Frame(O+U*1283+D*28,O+U*1345+D*90);
            Front(0,Span,6);
            Frame(O+U*1806+D*90,O+U*1864+D*30);
            Front(0,Span,6);
            Frame(O-U*110-D*1233,O-U*110-D*619);
            Front(0,614,6);
            for(double X:{159.,455.}){
                Window(X,6,3412);Window(X,6,3750);
            }
            Frame(O-U*110-D*619,O-D*515);
            Front(0,Span,6);
            Frame(O-D*515,O);
            Front(0,515,6);
            Window(258,6,3412);Window(258,6,3750);
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
