    // Thunstrasse 5. Two separate entrances and the mansard as seen on the
    // restaurant's contact and history pages. Dimensions follow the survey in cm.
    void RestaurantKirchenfeld()
    {
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Panel=[&](int Id,double L,double R,double D,double Z,double H){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        auto Frontage=[&](bool West){
            const double X=Span*.5,B=West?3110.:3162.,Pitch=West?217.:345.;
            // Short steps only at the thresholds. Do not level the graded pavement.
            Block(X,24,B-19,72,24,19);
            if(!West)Block(X,65,3122,77,17,24);
            if(!Draw)return;
            Box(GraniteBase,0,Span,-4,10,3050,3195);
            Box(WarmAshlar,0,Span,-4,8,3195,3542);
            for(int J=0;J<8;++J){
                const double Z=3195+43.*J;
                Box(HonedLimestone,0,Span,8,12,Z+2,Z+43);
            }
            Box(CutStone,0,Span,8,22,3539,3548);
            Box(PaleStone,0,Span,-4,28,3548,3555);
            Box(PaintedPlaster,0,Span,-2,10,3555,3926);
            Box(CutStone,0,Span,10,23,3850,3862);
            Box(HonedLimestone,0,Span,-3,35,3908,3926);
            Box(Zinc,0,Span,1,41,3926,3931);
            Rod(Zinc,V(0,39,3932),V(Span,39,3932),5,8);
            const double Pipe=West?14.:Span-23.;
            Rod(Zinc,V(Pipe,20,3077),V(Pipe,20,3913),4.2,8);
            Rod(Zinc,V(Pipe,20,3913),V(Pipe,39,3932),4.2,8);
            for(int J=0;J<4;++J)Rod(Forged,V(Pipe,20,3200+200*J),V(Pipe,20,3205+200*J),5,8);
            Patina(TEXT("WaterStain_01"),V(Pipe+(West?12:-12),12.8,3266),48,138,1,.39);
            // Paired leaves, stone aprons and recessed cross casements.
            for(int J=-1;J<=1;++J){
                const double U=X+J*Pitch,W=West?51.:61.;
                for(int K=J?0:1;K<2;++K){
                    const double Z=K?(West && !J?3562.:3620.):3231.,T=K?3826.:3468.;
                    ++Windows;
                    Panel(Recess,U-W-6,U+W+6,13,Z-3,T+3);
                    Panel((K+J==1)?Glass:DeepGlass,U-W,U+W,14,Z,T);
                    if(!K)Panel(J<0?LitRoom:LitShade,U-W+3,U+W-3,15,Z+4,Z+71);
                    Panel(ShopPane,U-W,U+W,16,Z,T);
                    for(int S:{-1,1}){
                        const double F=U+W*S;
                        Box(CutStone,F-7,F+7,12,25,Z-3,T+9);
                        Panel(Chalk,F-3,F+3,26,Z,T);
                    }
                    Box(Linen,U-3,U+3,17,22,Z,T);
                    Panel(Chalk,U-W,U+W,23,Z+(T-Z)*.68,Z+(T-Z)*.68+5);
                    Box(PaleStone,U-W-9,U+W+9,12,26,T,T+9);
                    Box(PolishedSill,U-W-11,U+W+11,10,31,Z-8,Z);
                    if(!West || J)Box(HonedLimestone,U-W+5,U+W-5,12,18,Z-42,Z-14);
                }
                // Small relief brackets directly under the eaves.
                for(double D:{-56.,56.}){
                    Box(CutStone,U+D-9,U+D+9,11,24,3867,3901);
                    Box(PaleStone,U+D-12,U+D+12,11,31,3898,3909);
                }
                // Each dormer buries its cheeks in the existing sloping roof.
                const double R=West?52.:62.;
                Box(WarmAshlar,U-R-9,U+R+9,-98,28,3931,4123);
                Panel(Glass,U-R,U+R,29,3950,4112);
                Panel(Chalk,U-2,U+2,30,3950,4112);
                for(double Z:{4003.,4057.})Panel(Chalk,U-R,U+R,30,Z,Z+4);
                Box(CutStone,U-R-15,U+R+15,-76,34,4115,4126);
                Face(PaleStone,V(U-R-12,31,4126),V(U+R+12,31,4126),V(U+1,31,4151),V(U-1,31,4151),V::RightVector);
                for(int S:{-1,1}){
                    const double F=U+S*(R+20);
                    Face(Zinc,V(U,37,4155),V(F,37,4126),V(F,-100,4126),V(U,-100,4155),V::UpVector);
                    Rod(Zinc,V(U,37,4155),V(F,37,4126),3.8,6);
                }
            }
            // Oak panels, upper transom, menus, brass pull and oval sign.
            Box(GraniteBase,X-72,X+72,0,48,B-45,B);
            if(!West)Box(GraniteBase,X-77,X+77,48,82,3100,3146);
            Box(Oak,X-66,X+66,12,21,B,3486);
            for(int S:{-1,1}){
                const double U=X+S*72;
                Box(CutStone,U-7,U+7,12,30,B,3495);
                const double D=X+S*25;
                Box(WalnutSeat,D-21,D+21,21,25,B+10,B+77);
                Panel(Oak,D-17,D+17,26,B+16,B+71);
                const double M=X+S*(West?111:152);
                Box(Graphite,M-22,M+22,12,26,B+124,B+159);
                Panel(Linen,M-18,M+18,27,B+128,B+155);
                for(int K=0;K<5;++K)Panel(Bronze,M-13,M+13-3*(K%3),28,B+134+4*K,B+135+4*K);
            }
            Box(WalnutSeat,X-44,X+44,21,24,B+94,B+239);
            Panel(Glass,X-38,X+38,25,B+101,B+232);
            Panel(ShopPane,X-38,X+38,26,B+101,B+232);
            Panel(DeepGlass,X-52,X+52,24,B+253,3475);
            Box(Brass,X-53,X-48,21,25,B+84,B+121);
            Rod(Bronze,V(X-51,26,B+114),V(X-34,26,B+114),2.,7);
            if(!West){
                Box(SbbBlue,32,113,12,16,3446,3467);
                Letter(TEXT("Thunstrasse"),V(72,17,3456),12,FColor::White);
                Box(Graphite,X-41,X+41,10,32,3504,3528);
                for(int K=0;K<24;++K){
                    auto Oval=[&](int I,double W,double H){
                        const double A=2.*PI*I/24.;
                        return V(X+W*FMath::Cos(A),33,3516+H*FMath::Sin(A));
                    };
                    Face(Linen,Oval(K,86,22),Oval(K+1,86,22),Oval(K+1,.02,.01),Oval(K,.02,.01),V::RightVector);
                    Face(Oxblood,Oval(K,89,24),Oval(K+1,89,24),Oval(K+1,86,22),Oval(K,86,22),V::RightVector);
                }
                Letter(TEXT("KIRCHENFELD"),V(X,34,3516),19,FColor(91,43,36));
                return;
            }
            // Bowed wrought iron above the side entrance. Four paired volutes.
            Box(HonedLimestone,X-154,X+154,12,111,3541,3561);
            for(int S:{-1,1}){
                const double U=X+S*117;
                Box(CutStone,U-15,U+15,12,57,3468,3541);
                Box(PaleStone,U-19,U+19,14,92,3510,3541);
                Rod(Forged,V(X+S*148,16,3655),V(X+S*148,110,3655),2.4,7);
            }
            auto Bow=[&](double U,double T){return V(U,109+17*FMath::Sin(T*PI),3561+94*T);};
            for(double T:{0.,1.})Rod(Forged,Bow(X-148,T),Bow(X+148,T),2.3,7);
            for(int J=-2;J<=2;++J){
                const double U=X+J*74;
                for(int K=0;K<5;++K)Rod(Forged,Bow(U,K*.2),Bow(U,(K+1)*.2),1.5,5);
                if(J==2)break;
                for(int K=0;K<4;++K)Rod(Forged,Bow(U+37,K*.25),Bow(U+37,(K+1)*.25),1.2,4);
                for(int S:{-1,1}){
                    const double C=U+37+S*17.;
                    auto Curl=[&](int I){
                        const double A=PI*I/5.,R=18.-I;
                        return Bow(C-S*R*FMath::Cos(A),.5+R*FMath::Sin(A)/43.);
                    };
                    for(int I=0;I<14;++I)Rod(Forged,Curl(I),Curl(I+1),1.26,4);
                }
            }
        };
        Frame(V(-9935,33109,0),V(-10234,33665,0));
        Frontage(true);
        Frame(V(-10234,33665,0),V(-9220,34214,0));
        Frontage(false);
        if(Draw){
            Box(GraniteBase,-11,1,-1,11,3072,3195);
            Box(CutStone,-13,1,-1,13,3195,3548);
            Box(PaleStone,-29,1,-1,29,3548,3555);
            Box(HonedLimestone,-11,1,-1,11,3555,3908);
            Box(CutStone,-35,1,-1,35,3908,3926);
            Rod(Zinc,V(-39,39,3932),V(0,39,3932),5,8);
            Rod(Zinc,V(-39,0,3932),V(-39,39,3932),5,8);
        }
        // Keep the existing track corridor and the through route clear.
        for(int S:{-1,1}){
            const double U=Span*.5+S*167,Z=S<0?3124.:3141.;
            Block(U,53,Z+22,21,21,30);
            if(!Draw)continue;
            Rod(CutStone,V(U,53,Z-10),V(U,53,Z+11),18,14);
            Rod(HonedLimestone,V(U,53,Z+8),V(U,53,Z+31),14,14);
            Rod(PaleStone,V(U,53,Z+29),V(U,53,Z+49),22,14);
            Rod(CutStone,V(U,53,Z+45),V(U,53,Z+52),25,14);
            Rod(Oak,V(U,53,Z+51),V(U,53,Z+53),21,14);
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(U,53,Z+46),83.,S*73.,72.);
        }
        for(int K=0;K<3;++K){
            const double U=-682+K*278,Z=K==2?3090.:3074.;
            Block(U,-63,Z+39,6,6,48);
            if(!Draw)continue;
            Rod(Forged,V(U,-63,Z-7),V(U,-63,Z+86),5.2,14);
            for(double B:{43.,71.})Rod(Chalk,V(U,-63,Z+B),V(U,-63,Z+B+10),5.6,10);
            if(K==1)continue;
            Rod(Zinc,V(U,-63,Z+85),V(U,-63,Z+237),3.3,8);
            Rod(Zinc,V(U,-62,Z+211),V(U,-65,Z+211),30,20);
            Rod(RedMetal,V(U,-61,Z+211),V(U,-58,Z+211),30,20);
            Rod(Chalk,V(U,-58,Z+211),V(U,-57,Z+211),24,20);
        }
        // Summer Pärkli on the park side of the pavilion, not on the tram street.
        // Keep a continuous aisle between the tables and the west door.
        for(int I=0;I<2;++I){
            const double U=I?-1313.:-887.,D=-952.,Z=I?3039.:3037.;
            Block(U,D,Z+31,86,52,43);
            Block(U,D-98,Z+109,6,6,126);
            if(!Draw)continue;
            Box(PowderSteel,U-49,U+49,D-46,D+46,Z+69,Z+74);
            Box(Linen,U-51,U+51,D-42,D+42,Z+74,Z+75);
            for(int S:{-1,1}){
                Box(Linen,U+S*50-1,U+S*50+1,D-42,D+42,Z+54,Z+74);
                Box(Forged,U-28,U+28,D+S*34-2,D+S*34+2,Z+6,Z+9);
                for(int J:{-1,1})Box(Forged,U+31*J-2,U+31*J+2,D+34*S-2,D+34*S+2,Z-11,Z+69);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(U+28*S,D,Z+75),3.,20.,27.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(U+13*S,D+S*26,Z+75),10.,52.*S,15.);
                // Lightweight tubular chairs, raked backs.
                const double F=U+69*S;
                Box(Graphite,F-17,F+17,D-19,D+19,Z+41,Z+44);
                for(int J:{-1,1}){
                    Rod(Forged,V(F-14*S,D+J*18,Z-9),V(F-16*S,D+J*18,Z+44),1.55,6);
                    Rod(Forged,V(F+17*S,D+J*18,Z-9),V(F+21*S,D+J*18,Z+78),1.55,6);
                }
                Box(Graphite,F+19*S-1,F+19*S+1,D-17,D+17,Z+54,Z+75);
                Rod(Forged,V(F+21*S,D-19,Z+78),V(F+21*S,D+19,Z+78),1.7,6);
            }
            const V Pole(U,D-98,Z);
            Rod(Forged,Pole-V(0,0,8),Pole+V(0,0,265),2.6,8);
            Rod(Graphite,Pole-V(0,0,10),Pole+V(0,0,4),25,16);
            auto Rim=[&](int K,double R,double H){return Pole+V(R*FMath::Cos(PI*K*.25),R*FMath::Sin(PI*K*.25),H);};
            for(int K=0;K<8;++K){
                const V A=Rim(K,167,224),B=Rim(K+1,167,224),C=Rim(K+1,5,258),E=Rim(K,5,258);
                for(int S:{-1,1})Face(I?Canvas:Graphite,A,B,C,E,V::UpVector*S);
                Rod(Oak,Pole+V(0,0,252),A,1.5,5);
            }
        }
        // Retain the surveyed 11 m and 9.2 m trees at (-10600,31800) and (-11000,31200).
    }
