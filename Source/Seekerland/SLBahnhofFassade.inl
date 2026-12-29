// FBuilder::Station. Offsets from the surveyed facade datum in centimetres.
// If the thin translucent skin cannot render, the interior remains visible.
if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
    auto Pane=[&](int32 Id,double L,double R,double Y,double B,double T){
        Face(Id,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),V::RightVector);
    };
    auto Soffit=[&](int32 Id,double L,double R,double B,double F,double Z){
        Face(Id,V(L,B,Z),V(R,B,Z),V(R,F,Z),V(L,F,Z),-V::UpVector);
    };
    const double First=(Span-5760.)*.5;
    // Behind the skin: recessed offices, window stools and banks of venetian blinds.
    for(int I=0;I<32;++I){
        const double L=First+180.*I,R=L+180.;
        for(int J=0;J<3;++J){
            const double Z=831.+402.*J;
            const int Seed=I*13+J*37+I*J;
            const bool Lowered=J==0?(I<5 || (I>=10&&I<22)):
                J==1?(I<14 || I>=24):(I>=16&&I<23);
            const int Rows=Lowered?17-Seed%4:((I+J*3)%9==1?7:0);
            const EFinish Blue=(I/3+J)%4==0?RailShade:((I/4+J)%3==0?Glass:RailBlue);
            Pane(Lowered?Glass:Blue,L,R,6,Z,Z+401);
            Pane(DeepGlass,L,R,9,Z+12,Z+70);
            Pane(Lead,L,R,12,Z+70,Z+78);
            Pane(Alloy,L,R,13,Z+78,Z+82);
            Pane(Lead,L,R,17,Z+359,Z+396);
            Soffit(Alloy,L,R,8,68,Z+359);
            if(!Lowered){
                const double X=L+28.+Seed%49;
                Pane(Seed%4?RailShade:Alloy,X,X+8.,21,Z+82,Z+355);
                if(Seed%3==1){
                    Pane(Lead,L+35,R-47,34,Z+84,Z+122);
                    Pane(Glass,L+40,R-52,35,Z+89,Z+118);
                    Pane(Chalk,L+25,R-14,39,Z+82,Z+86);
                }
                if(Seed%5==1)Soffit(Honey,L+22,R-22,22,40,Z+356);
            }
            for(int K=0;K<Rows;++K){
                const double T=Z+350-17.*K;
                Face(Seed%4?Lead:Forged,V(L+4,56,T),V(R-4,56,T),
                     V(R-4,67,T-11),V(L+4,67,T-11),V::RightVector);
                Pane(Zinc,L+4,R-4,68,T-13,T-11);
            }
            if(Rows)Pane(Alloy,L+4,R-4,69,Z+351.-17.*Rows,Z+357.-17.*Rows);
            Box(Lead,L,L+7,8,76,Z,Z+400);
            Pane(Alloy,L+1,L+5,77,Z+12,Z+398);
            Pane(ShopPane,L+1,R-1,104,Z+14,Z+395);
        }
    }
    // Stainless hangers, point fixings, maintenance ledges and projecting parapet.
    for(int I=0;I<=32;++I){
        const double X=First+180.*I;
        Box(Alloy,X-2,X+2,91,108,816,2050);
        for(double Z:{876.,1186.,1278.,1588.,1680.,1990.}){
            Box(Lead,X-4,X+4,61,110,Z-5,Z+5);
            Pane(Chalk,X-11,X+11,111,Z-3,Z+3);
            Pane(Forged,X-2,X+2,112,Z-2,Z+2);
        }
        Rod(Alloy,V(X,85,2071),V(X,85,2184),3.5,5);
        Rod(Lead,V(X,-55,2071),V(X,83,2183),3.,5);
        if(I<32)Pane(ShopPane,X+2,X+178,86,2084,2179);
    }
    for(double Z:{836.,1238.,1640.,2042.}){
        Box(Lead,0,Span,8,113,Z-7,Z+7);
        Pane(Alloy,0,Span,115,Z+1,Z+7);
        Pane(Recess,0,Span,114,Z-7,Z-4);
        for(int I=0;I<32;++I){
            const double X=First+180.*I;
            Rod(Zinc,V(X,95,Z-6),V(X,62,Z-39),2.,4);
        }
    }
    Rod(Alloy,V(0,83,2183),V(Span,83,2183),6.);
    // Double-height entrance. Keep the timetable visible from across the street.
    Box(Lead,C-789,C+789,-175,91,741,781);
    for(int I=-8;I<=8;++I){
        const double X=C+90.*I;
        Box(Alloy,X-3,X+3,-172,93,724,743);
        if(I%2)Soffit(Honey,X+7,X+61,-138,55,740);
    }
    for(double S:{-1.,1.}){
        const double X=C+S*391.;
        Pane(Glass,X-349,X+349,-155,512,667);
        for(int I=-3;I<=3;++I){
            const double U=X+I*96.;
            Box(Lead,U-3,U+3,-156,-85,510,708);
            Pane(Alloy,U-2,U+2,-84,517,670);
        }
        Pane(Forged,X-350,X+350,-72,509,531);
        Box(Zinc,X-340,X+340,55,88,293,305);
        Soffit(Honey,X-288,X+288,61,82,292);
    }
    // West retail frontage and upper dining room.
    Box(RedMetal,220,252,58,297,7,283);
    Box(RedMetal,168,1447,254,291,262,288);
    Box(RedMetal,1428,1460,57,297,7,273);
    for(double X:{490.,816.,1142.}){
        Box(Lead,X-5,X+5,62,82,8,262);
        Pane(ShopPane,X-153,X+153,77,19,257);
        Pane(Alloy,X-151,X+151,84,101,106);
    }
    for(int I=0;I<10;++I){
        const double X=94.+199.*I,D=I%2?55.:61.;
        Pane(I%3?RailBlue:Glass,X,X+195,D,404,748);
        Pane(Lead,X,X+195,65,735,772);
        Pane(ShopPane,X+4,X+191,84,406,747);
        Box(Alloy,X-3,X+3,54,88,401,777);
        Pane(Chalk,X+9,X+186,73,448,453);
        if(I%3==2)Pane(Honey,X+16,X+172,72,712,716);
    }
    for(double S:{-1.,1.}){
        const double U=C+S*1855.;
        if(S>0.){
            // Shop windows behind the imported awnings, with a centred pair of closed doors.
            Box(PowderSteel,U-945,U+945,56,68,5,17);
            Box(Graphite,U-946,U+946,56,70,251,332);
            for(int I=-6;I<6;++I){
                const double L=U+157.*I,R=L+157.;
                const bool Door=I==-1 || I==0;
                Pane(ShopPane,L+3,R-3,64,17,251);
                Pane(PowderSteel,L-3,L+3,69,14,252);
                if(Door){
                    const double T=U+(I<0?-14.:14.);
                    Pane(Alloy,L+3,R-3,68,17,23);
                    Rod(Brass,V(T,77,88),V(T,77,153),2.,6);
                    for(double H:{92.,149.})Rod(Brass,V(T,64,H),V(T,77,H),1.6,5);
                }else{
                    const double T=L+78.5,H=172.+(I+6)%3*11.;
                    Pane(WalnutSeat,L+3,R-3,60,17,83);
                    Pane(CutStone,L+3,R-3,61,83,88);
                    Pane(Alloy,T-1,T+1,58,H+16,253);
                    Face(Forged,V(T-16,60,H),V(T+16,60,H),V(T+8,60,H+17),V(T-8,60,H+17),V::RightVector);
                    Pane(Honey,T-14,T+14,61,H-3,H);
                }
            }
            Pane(PowderSteel,U+939,U+945,69,14,252);
            Box(PowderSteel,U-942,U+942,256,278,296,337);
            Soffit(Honey,U-930,U+930,261,267,295);
            Letter(TEXT("Restaurant"),V(U-622,280,316),24,FColor::White);
            Letter(TEXT("Bar"),V(U,280,316),24,FColor::White);
            Letter(TEXT("Take Away"),V(U+622,280,316),24,FColor::White);
        }
        for(int I=-2;I<=2;++I){
            if(S>0. && I==0)continue;
            const double X=U+405.*I;
            Pane(Lead,X-198,X+198,48,79,85);
            Pane(Zinc,X-198,X+198,51,204,210);
            Pane(Honey,X-151,X+151,54,289,294);
            for(int J=0;J<7;++J){
                const double K=X-149.+J*48.;
                Box((J+I)%3?Oak:Canvas,K,K+33,52,59,87,105+7*((J+I+2)%5));
            }
        }
    }
}
// Back of the machine clears its canopy post by 3.5 cm. The same blocking
// volume must be present on a dedicated server without rendering the fascia.
for(const V& Post:{V(3435,5575,85.46),V(3530,6655,99.09)}){
    const double X=Post.X,Y=Post.Y,Z=Post.Z;
    Block(X,Y+7,Z+102.5,34,30,104.5);
    if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
        auto Pane=[&](int32 Id,double L,double R,double D,double B,double T){
            Face(Id,V(L,D,B),V(R,D,B),V(R,D,T),V(L,D,T),V::RightVector);
        };
        Box(Forged,X-30,X+30,Y-23,Y+30,Z-2,Z+16);
        Box(RedMetal,X-33,X+33,Y-23,Y+31,Z+14,Z+202);
        Pane(Vermilion,X-32,X+32,Y+32,Z+19,Z+200);
        Pane(Recess,X-28,X+28,Y+33,Z+70,Z+157);
        Pane(RailBlue,X-25,X+10,Y+34,Z+113,Z+148);
        for(int I=0;I<3;++I)Pane(Canvas,X-22,X+6,Y+35,Z+121+I*9,Z+124+I*9);
        Pane(Honey,X+14,X+24,Y+34,Z+104,Z+121);
        Box(Alloy,X-25,X+24,Y+33,Y+37,Z+72,Z+81);
        Pane(Recess,X-20,X+20,Y+38,Z+74,Z+78);
        Box(Lead,X-34,X+34,Y-23,Y+37,Z+202,Z+207);
        Pane(Canvas,X-19,X+19,Y+33,Z+175,Z+179);
        Pane(Canvas,X-2,X+2,Y+33.4,Z+166,Z+188);
    }
}
