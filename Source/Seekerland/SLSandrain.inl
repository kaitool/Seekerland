// Sandrainstrasse 3/7, Ryff factory. South courtyard elevations in the
// local LV95 survey frame. Details interpreted from Filmhaus, Ginto and
// Open House Bern photographs. Existing walls and roof remain load bearing.
void Sandrain()
{
    Frame(V(-69874,68445,0),V(-69440,68479,0));
    const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    const V Up=V::UpVector;
    // Five flights in the 5.56 m return. The treads, landings and top rails
    // use the same collision batch as the street. No individual step actors.
    auto Guard=[&](V A,V B,int N){
        Rod(Slate,A+Up*96.,B+Up*96.,2.6,6);
        if(!Draw)return;
        Rod(GreenCedar,A+Up*89.,B+Up*89.,1.7,5);
        Rod(Forged,A+Up*16.,B+Up*16.,1.9,5);
        for(int K=0;K<=N;++K){
            const V Q=FMath::Lerp(A,B,double(K)/N);
            Rod(Forged,Q,Q+Up*96.,K%3?1.15:1.75,5);
            if(K==N)continue;
            const V U=(B-A).GetSafeNormal2D()*5.6;
            const V P=Q+(B-A)*(.5/N);
            for(int J=0;J<4;++J){
                auto Wave=[&](int I){return P+Up*(16.+18.*I)+U*(I%2?1.:-1.);};
                Rod(GreenCedar,Wave(J),Wave(J+1),1.,4);
            }
            Rod(Brass,P+Up*88.,P+Up*94.,2.5,5);
        }
    };
    Box(Slate,374,492,25,146,251,288);
    Box(Slate,374,492,146,184,249,280);
    for(int I=0;I<5;++I){
        const bool Front=(I%2)!=0;
        const double D=Front?153.:25.,Start=288.+I*186.,H=Start+186.;
        auto AtStep=[&](int K){return Front?68.+K*25.5:374.-K*25.5;};
        for(int J=0;J<12;++J){
            const double L=FMath::Min(AtStep(J),AtStep(J+1)),Z=Start+15.5*(J+1);
            Box(Slate,L,L+25.5,D,D+120,Z-16,Z);
            if(!Draw)continue;
            Box(BridgeSteel,L,L+25.5,D,D+120,Z-1.,Z+.18);
            const double X=Front?L:L+22.5;
            Face(Zinc,V(X,D,Z+.37),V(X+3,D,Z+.37),V(X+3,D+120,Z+.37),V(X,D+120,Z+.37),Up);
        }
        for(double E:{D,D+120.}){
            const V A(AtStep(0),E,Start),B(AtStep(12),E,H);
            if(E>25.)Guard(A,B,13);
            if(Draw)Rod(GreenCedar,A,B,6.,5);
        }
        if(!Front){
            Box(Slate,-43,68,25,273,H-13,H);
            Guard(V(-43,273,H),V(68,273,H),5);
            if(I==4)Guard(V(68,153,H),V(68,273,H),5);
            if(Draw){
                Box(GreenCedar,-42,67,274,279,H-11,H+94);
                Box(BridgeSteel,-33,58,279,281,H+2,H+81);
                for(int J=0;J<4;++J){
                    const double T=J*PI*.5;
                    Rod(Brass,V(13,282,H+42),V(13+16.*FMath::Cos(T),282,H+42+16.*FMath::Sin(T)),3.6,6);
                }
                Box(Oak,-54,-48,38,147,H,H+198);
                Box(DeepGlass,-48,-45,46,139,H+77,H+189);
                Box(Zinc,-45,-43,127,131,H+87,H+118);
            }
        }else{
            Box(Slate,374,491,25,187,H-13,H);
            Box(Slate,374,405,187,273,H-13,H);
            Guard(V(374,273,H),V(405,273,H),1);
            auto Bend=[&](int J){
                const double T=J*PI/12.;
                return V(405.+86.*FMath::Sin(T),187.+86.*FMath::Cos(T),H);
            };
            for(int J=0;J<6;++J){
                const V A=Bend(J),B=Bend(J+1),O(405,187,H);
                const V Mid=O+((A+B)*.5-O).GetSafeNormal()*86.;
                Face(Slate,O,A,Mid,B,Up);
                Face(Slate,A,B,B-Up*13.,A-Up*13.,A-O);
                Guard(A,B,1);
            }
            Guard(V(491,187,H),V(491,25,H),7);
        }
    }
    if(!Draw)return;
    // Segmental arch, pale metal casements, dropped roller shades and a dark sill.
    auto Bay=[&](double X,double D,double Z,double W,int Seed){
        const double L=X-W,R=X+W;
        Box(Recess,L-6,R+6,D,D+3,Z,Z+189);
        Box(FactoryGlass,L,R,D+3,D+5,Z+4,Z+188);
        Box(PolishedSill,L-13,R+13,D,D+23,Z-12,Z);
        for(int J=-2;J<=2;++J){
            const double U=X+J*.5*W;
            Box(Lime,U-2,U+2,D+5,D+9,Z,Z+187);
        }
        for(double H:{54.,151.,185.})Box(Lime,L,R,D+5,D+9,Z+H,Z+H+4);
        if(Seed%5==1){
            Box(Linen,L,R,D+10,D+13,Z+118,Z+188);
            Box(Alloy,L,R,D+13,D+15,Z+116,Z+120);
        }
        for(int J=0;J<10;++J){
            auto Arch=[&](int K,double T){
                const double F=K*.2-1.;
                return V(X+(W+6.+T*.23)*F,D+8.,Z+189.+(1.-F*F)*19.+T);
            };
            Face(J%4?OchreBrick:WarmAshlar,Arch(J,0),Arch(J+1,0),Arch(J+1,20),Arch(J,20),V::RightVector);
            const V A=Arch(J,0),B=Arch(J+1,0);
            Face(DeepGlass,A,B,V(B.X,D+8,Z+188),V(A.X,D+8,Z+188),V::RightVector);
        }
    };
    for(int I=0;I<2;++I){
        const double L=I?949.:-57.,R=I?3579.:498.;
        Box(OchreBrick,L,R,-5,3,233,1510);
        PlasterSkin(WornPlaster,L,R,4,224,362,291);
        for(double H:{662.,1050.,1472.})Box(KilnRed,L,R,3,6,H,H+11);
        for(int J=0;J<(I?7:2);++J)for(int K=0;K<3;++K)
            Bay(I?1130.+J*377.:96.+J*251.,6,399.+K*385.,I?97.:78.,K+J);
        Rod(CopperShade,V(L,60,1499),V(R,60,1499),8.,7);
    }
    // West annex: wide horizontal courses and timber folding doors.
    Box(OchreBrick,-680,-56,554,560,269,1434);
    Box(OchreBrick,-59,-54,-1,557,266,1433);
    for(double H:{682.,1053.,1407.}){
        Box(Concrete,-683,-54,560,570,H,H+27);
        for(int J=0;J<4;++J)Box(Grey,-680,-54,570,572,H+4+J*6,H+6+J*6);
    }
    for(double X:{-525.,-214.}){
        for(double Z:{767.,1139.}){
            Box(DeepGlass,X-106,X+106,560,566,Z,Z+211);
            for(double U:{-106.,0.,106.})Box(Oak,X+U-3,X+U+3,566,571,Z,Z+211);
            Box(Oak,X-106,X+106,566,572,Z+165,Z+172);
            Box(GraniteBase,X-119,X+119,561,579,Z-10,Z);
        }
    }
    Box(Recess,-641,-102,560,564,287,653);
    for(int J=0;J<6;++J){
        const double X=-636.+J*89.;
        Box(WalnutSeat,X,X+86,564,572,294,644);
        Box(FactoryGlass,X+9,X+77,572,574,381,555);
        Box(Glass,X+9,X+77,572,574,570,628);
    }

    // The shallow projecting lift has radiused masonry corners in the survey.
    const V Shell[]={{498,0,0},{498,160,0},{502,173,0},{512,191,0},{526,206,0},
        {539,215,0},{552,220,0},{882,220,0},{901,211,0},{919,198,0},{931,181,0},{941,161,0},{941,0,0}};
    for(int I=1;I<int(UE_ARRAY_COUNT(Shell));++I){
        const V A=Shell[I-1],B=Shell[I],N(A.Y-B.Y,B.X-A.X,0),Q=N.GetSafeNormal()*4.;
        auto Skin=[&](int Id,double L,double H,double D){
            const V U=A+Q*D,W=B+Q*D;
            Face(Id,U+Up*L,W+Up*L,W+Up*H,U+Up*H,N);
        };
        Skin(OchreBrick,248,1840,1.);
        Skin(Concrete,242,326,1.26);
        Skin(KilnRed,663,676,1.52);
        Skin(BridgeSteel,1840,1868,1.4);
    }
    for(double Z:{766.,1147.,1542.})Bay(722,225,Z,86,1);
    Box(Recess,638,808,224,226,256,503);
    for(double X:{646.,725.}){
        Box(BridgeSteel,X,X+77,226,230,257,496);
        Box(DeepGlass,X+5,X+72,230,231,270,489);
        Box(Zinc,X+67,X+69,231,232,272,486);
    }
    for(double X:{624.,806.})Box(OchreBrick,X,X+16,222,248,256,519);
    for(int K=0;K<19;++K)Box(K%3?OchreBrick:WarmAshlar,624+K*10,633.5+K*10,224,246,502,528);
    Box(PowderSteel,536,617,207,229,332,438);
    for(int K=0;K<4;++K)for(int J=0;J<2;++J){
        const double X=539+J*38.,Z=336.+K*20.;
        Box(Canvas,X,X+36,229,230,Z,Z+18);
        Box(J==K?Myrtle:Grey,X+5,X+31,230,230.5,Z+7,Z+10);
    }
    Letter(TEXT("FILMHAUS"),V(576,230,425),12,FColor::White);
    Box(PowderSteel,652,796,226,232,532,561);
    Letter(TEXT("LICHTSPIEL"),V(724,233,546),19,FColor::White);

    // Timber soffit over the five flights. The columns meet the outer
    // beam without entering the walking line around either half landing.
    Box(Lamella,-55,496,110,314,1475,1488);
    Box(Zinc,-54,498,109,319,1488,1494);
    Box(CopperShade,-55,498,314,320,1476,1496);
    for(int J=0;J<7;++J)Box(Oak,-51+J*85,-44+J*85,116,312,1465,1475);
    for(double X:{362.,485.}){
        Rod(GreenCedar,V(X,277,267),V(X,277,1475),5.,8);
        Rod(BridgeSteel,V(X,277,262),V(X,277,295),8.,8);
        for(double Z:{655.,1027.,1471.})Rod(GreenCedar,V(X,277,Z-92),V(X,211,Z),4.,6);
    }
    for(double Z:{474.,846.,1218.})Rod(Forged,V(-52,259,Z-115),V(43,259,Z-6),4.,6);
    auto Cover=[](double X,double D){return V(X,D,610.-(D-210.)*.12);};
    for(int J=0;J<5;++J){
        const double X=475.+J*95.;
        const V A=Cover(X,210),B=Cover(X+95,210),C=Cover(X+95,430),D=Cover(X,430);
        Face(ShopPane,A,B,C,D,Up);Face(ShopPane,A-Up,B-Up,C-Up,D-Up,-Up);
        Rod(BridgeSteel,A,D,3.,7);
        Rod(Zinc,D,C,5.,7);
        if(J==4)Rod(BridgeSteel,B,C,3.,7);
    }
    for(double X:{573.,858.}){
        Rod(Forged,Cover(X,222)-Up*116.,Cover(X,390),3.,6);
        Rod(GreenCedar,Cover(X,222)-Up*116.,Cover(X,222),3.,6);
    }
    Rod(Zinc,V(946,22,272),V(946,22,1495),6.,8);
    for(double H:{590.,937.,1284.})Rod(Forged,V(946,3,H),V(946,28,H),7.,6);
    // The survey slopes down towards the lift. Keep the pavement, stone joints
    // and steel grate at the same grade as the collision triangles.
    auto P=[](double X,double D,double H){return V(X,D,260.1+.135*(D-228.)+.0005*(X-720.)+H);};
    auto Strip=[&](int Id,double L,double R,double A,double B,double H){
        Face(Id,P(L,A,H),P(R,A,H),P(R,B,H),P(L,B,H),Up);
    };
    Strip(Concrete,581,878,232,478,.46);
    for(int J=0;J<6;++J)Strip(Grey,583.+J*58.,584.+J*58.,236,477,.64);
    Strip(GraniteBase,581,878,428,471,.76);
    Strip(Graphite,686,773,433,466,1.);
    for(int J=0;J<16;++J)Strip(Zinc,689.+J*5.3,691.+J*5.3,434,465,1.18);
    for(double D:{256.,332.,406.})Strip(Grey,581,877,D,D+.8,.66);
    // Narrow glazed bays continue along the east wing. Support shoes are
    // on brick piers, not free-standing posts in the court.
    for(int I=0;I<7;++I){
        const double X=950.+I*374.;
        const V A(X,4,652),B(X,267,610);
        for(int J=0;J<4;++J){
            const V D(93.5*J,0,0),E=D+V(93.5,0,0);
            Face(ShopPane,A+D,B+D,B+E,A+E,Up);
            Face(ShopPane,A+D-Up,B+D-Up,B+E-Up,A+E-Up,-Up);
            Rod(Zinc,A+D,B+D,1.9,5);
        }
        const V Shoe(X,4,551);
        Rod(PowderSteel,Shoe,A,5.,7);
        Rod(BridgeSteel,Shoe,FMath::Lerp(A,B,.78),3.,7);
        Rod(BridgeSteel,A,B,3.,7);
        Rod(Zinc,B,B+V(374,0,0),5.,6);
        if(I==6)Rod(BridgeSteel,A+V(374,0,0),B+V(374,0,0),3.,7);
    }
    // Slender red and white warning sleeve at the stair toe. A pair of
    // warm lamp covers picks up the directory and the entry alcove.
    for(const V& B : {V(370,165,271),V(485,277,270)}){
        Rod(Vermilion,B,B+Up*109.,4.1,7);
        Box(Canvas,B.X-7,B.X+7,B.Y+4,B.Y+7,B.Z+19,B.Z+98);
        for(int J=0;J<3;++J){
            const V T=B+V(-7,7.3,20+J*24.);
            Face(Vermilion,T,T+V(14,0,9),T+V(14,0,21),T+Up*12.,V::RightVector);
        }
    }
    for(double X:{573.,855.}){
        Box(Forged,X-8,X+8,225,235,555,582);
        Box(Honey,X-6,X+6,235,239,558,579);
        for(int J=0;J<3;++J)Box(Graphite,X-7,X+7,239,240,561+7*J,562+7*J);
    }
    Frame(V::ZeroVector,V::ForwardVector);
}
