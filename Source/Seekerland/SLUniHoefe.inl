// Courtyard walls on either side of the Grosse Schanze campus, taken from
// region.bin. The lending cabinets and tea terrace are original street scenes.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>=-109600. && Site.X<=-100450. && Site.Y< -40950. &&
               (FVector::DistSquared(Site,FVector(-109598.5,-40959,5835))<1. ||
                FVector::DistSquared(Site,FVector(-100452.5,-45438.5,5816))<1.))continue;
#else
    struct FUniKit
    {
        static constexpr const TCHAR* Folio=TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Leather_B.SM_BookKit_Leather_B");
        static constexpr const TCHAR* Novel=TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Paperback_D.SM_BookKit_Paperback_D");
        static constexpr const TCHAR* Bench=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_01_Slatted_Teak_Garden_Bench.SM_A_01_Slatted_Teak_Garden_Bench");
        static constexpr const TCHAR* Lantern=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_06_Hanging_Lantern_Bollard_Post.SM_A_06_Hanging_Lantern_Bollard_Post");
        static constexpr const TCHAR* Fountain=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_07_Stone_Garden_Water_Fountain.SM_A_07_Stone_Garden_Water_Fountain");
        static constexpr const TCHAR* Table=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_TblRoundTrav.SM_TerrazzoCafeCounterStarter_TblRoundTrav");
        static constexpr const TCHAR* Chair=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_ChairSculptWd.SM_TerrazzoCafeCounterStarter_ChairSculptWd");
        static constexpr const TCHAR* Cup=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CupSaucerPair.SM_TerrazzoCafeCounterStarter_CupSaucerPair");
    };

    // One open book, with a shallow crease, curved paper and a cloth bookmark.
    // Page grain follows the cover instead of the orientation of the street.
    void UniLesebuch(V P)
    {
        const V Up=V::UpVector,Long(0,23,0);
        for(double Side:{-1.,1.}){
            auto Page=[&](double T,double Offset){
                return P+V(Side*15.*T,-11.5,1.45+2.8*T*(1.-T)+.46*T+Offset);
            };
            for(int J=0;J<7;++J){
                const V A=Page(J/7.,0),B=Page((J+1.)/7.,0);
                Face(Canvas,A,B,B+Long,A+Long,Up);
                Face(Linen,A,B,B-Up*1.24,A-Up*1.24,-V::RightVector);
                Face(Linen,A+Long,B+Long,B+Long-Up*1.24,A+Long-Up*1.24,V::RightVector);
                for(int K=0;K<9;++K){
                    if(J==0 || J==6 || (K==8 && J>3))continue;
                    const V Lift(0,2.+K*2.3,.08),Ink(0,.26,0);
                    Face(K?Lead:Oxblood,A+Lift,B+Lift,B+Lift+Ink,A+Lift+Ink,Up);
                }
            }
            const V End=Page(1.,0);
            Face(Linen,End,End+Long,End+Long-Up*1.24,End-Up*1.24,V::ForwardVector*Side);
            Face(Oxblood,P+V(0,-12,.25),P+V(16*Side,-12,.71),P+V(16*Side,12,.71),P+V(0,12,.25),Up);
        }
        Rod(Vermilion,P+V(0,-15,.5),P+V(0,-11.5,1.7),.47,5);
        Rod(Vermilion,P+V(0,-11.5,1.7),P+V(0,8.,1.7),.47,5);
    }

    // Western side court. Two rows of timber cases with display desks on
    // either side of a returned-book slot. The grade rises by 38 cm.
    void UniBuecherhof()
    {
        Frame(V(-109314,-39930,0),V(-109883,-41988,0));
        const double C=Span*.5;
        Block(673,56,6171,217,47,53);
        Block(1461,56,6180,217,47,56);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        if(!Draw)return;
        Box(AgedLime,0,Span,-3,8,6090,6786);
        Box(GraniteBase,0,Span,8,14,6085,6189);
        for(double Z:{6426.,6736.}){
            Box(WarmAshlar,0,Span,6,21,Z,Z+21);
            Box(Zinc,0,Span,9,27,Z+21,Z+25);
        }
        for(int I=0;I<7;++I){
            const double X=C+(I-3)*292.;
            QuartierWindow(X,10,6482,162,210,3,I+12,true);
            for(double Side:{-1.,1.}){
                Box(SageMetal,X+Side*106-19,X+Side*106+19,12,21,6482,6693);
                for(int J=0;J<13;++J){
                    const V A(X+Side*106-17,22,6493.+J*15.);
                    Face(GreenCedar,A,A+V(34,0,0),A+V(34,1,4),A+V(0,1,4),V::RightVector);
                }
            }
        }
        for(double X:{194.,1941.}){
            QuartierWindow(X,15,6223,184,171,2,int(X),true);
            for(int I=-4;I<=4;++I)Rod(Forged,V(X+I*21,33,6224),V(X+I*21,33,6394),1.25,5);
            for(double Z:{6242.,6373.})Box(Forged,X-95,X+95,32,36,Z,Z+3);
        }
        // Repeated book spines live in the facade batches. Only the volumes
        // within arm's reach use separate, textured models from the book kit.
        constexpr int Bindings[]={Oxblood,GreenCedar,RailBlue,Honey,WalnutSeat,Canvas,SageMetal};
        for(int I=0;I<2;++I){
            const double X=I?1461.:673.,Desk=I?6236.:6224.;
            Box(WalnutSeat,X-215,X+215,12,94,6110,Desk-5);
            Box(HonedLimestone,X-219,X+219,12,105,Desk-5,Desk);
            for(int J=-2;J<=2;++J){
                const double U=X+J*84.;
                Box(J%2?Oak:WornWood,U-40,U+40,94,96,Desk-66,Desk-13);
                Box(Brass,U-11,U+11,96,98,Desk-31,Desk-26);
            }
            Box(Recess,X-212,X+212,8,20,Desk,6394);
            for(int Col=-1;Col<=1;++Col){
                const double U=X+Col*140.;
                Box(Oak,U-72,U-67,18,51,Desk,6394);
                for(int Row=0;Row<4;++Row){
                    const double Z=Desk+Row*37.;
                    Box(WalnutSeat,U-68,U+68,19,50,Z,Z+3);
                    const int Key=I*31+Row*7+Col+3;
                    for(int J=0;J<19;++J){
                        if((J+Key)%17==0)continue;
                        const int Mark=J*19+Key*3;
                        const double Left=U-65.+J*6.8,Top=Z+24.+Mark%11,Back=41.+Mark%5;
                        const V P(Left,Back,Z+3.),Across(6.45,0,0),H(0,0,Top-Z-3.);
                        Face(Bindings[Mark%7],P,P+Across,P+Across+H,P+H,V::RightVector);
                        Face(Linen,P+H,P+H+Across,P+H+Across-V(0,19,0),P+H-V(0,19,0),V::UpVector);
                        if(J%3==0){
                            const V A(Left+.65,Back+.2,Top-7);
                            Face(Brass,A,A+V(5,0,0),A+V(5,0,2),A+V(0,0,2),V::RightVector);
                        }
                    }
                }
            }
            Box(Oak,X+207,X+212,18,51,Desk,6394);
            Box(CopperShade,X-220,X+218,8,59,6394,6403);
            UniLesebuch(V(X+34,78,Desk));
            if(SLFab::Exists(FUniKit::Folio))
                QuartierProp(FUniKit::Folio,V(X-68,78,Desk),3.36,-12.+I*38.,20.);
            if(SLFab::Exists(FUniKit::Novel))
                QuartierProp(FUniKit::Novel,V(X+119,74,Desk),2.82,17.-I*8.,20.);
            if(SLFab::Exists(FCafeKit::Crate))
                QuartierProp(FCafeKit::Crate,V(X-159,76,Desk),17.,0.,49.);
            for(double D:{-1.,1.}){
                Rod(Forged,V(X+D*198,31,6412),V(X+D*198,115,6438),2.2,6);
                Rod(Brass,V(X+D*198,115,6438),V(X+D*198,115,6401),1.5,5);
            }
        }
        Box(SageMetal,921,1213,12,34,6189,6409);
        Box(WalnutSeat,952,1182,34,40,6227,6258);
        Box(Recess,968,1166,40,43,6235,6249);
        Box(Brass,963,1171,42,49,6249,6253);
        Letter(TEXT("BÜCHERHOF"),V(C,36,6349),33,FColor(254,230,174));
        Letter(TEXT("Tauschen   ·   Lesen"),V(C,37,6309),17,FColor(247,242,220));
        // Shallow standing-seam hood. The lowest rolled edge clears even
        // the uphill end of the walk by over 2.4 m.
        for(int I=0;I<17;++I){
            const V A(421.+I*76.,14,6464),B=A+V(0,118,-30);
            Face(CopperShade,A,B,B+V(76,0,0),A+V(76,0,0),V::UpVector);
            Face(SageMetal,A,B,B+V(76,0,0),A+V(76,0,0),-V::UpVector);
            Rod(Zinc,A,B,1.3,5);
        }
        Rod(Copper,V(420,132,6434),V(1714,132,6434),3.5,9);
        for(double X:{399.,1736.}){
            Rod(Lead,V(X,33,6101),V(X,33,6777),5.,8);
            for(double Z:{6201.,6351.,6522.,6672.})Box(Zinc,X-8,X+8,10,39,Z,Z+5);
        }
    }
    // Eastern return. A pair of low stone pads level the uneven ground
    // below the fountain and the tea table, leaving the walk beyond Y=216.
    void UniTeegarten()
    {
        Frame(V(-100075,-45117,0),V(-100830,-45760,0));
        Box(Stone,37,231,20,216,6085,6119);
        Box(Stone,231,782,20,216,6085,6114);
        Block(135,124,6141,64,64,22);
        Block(135,124,6199,19,19,36);
        Block(337,78,6136,69,27,22);
        Block(337,54,6181,69,5,23);
        Block(576,130,6151,38,38,37);
        for(double X:{506.,646.})Block(X,130,6137,22,22,23);
        for(double X:{430.,737.})Block(X,64,6224,7,7,110);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

        Box(GraniteBase,0,Span,-4,12,6000,6214);
        Box(AgedLime,0,Span,-3,6,6214,7768);
        for(int J=0;J<14;++J){
            const double Z=6219.+35.*J;
            Box(J%4?Cap:CutStone,0,Span,6,14,Z,Z+32);
        }
        for(double Z:{6210.,6709.,7178.,7697.}){
            Box(PaleStone,0,Span,4,33,Z,Z+26);
            Box(Zinc,0,Span,19,36,Z+26,Z+29);
        }
        Box(Lead,0,Span,0,47,7744,7768);
        for(int I=0;I<3;++I){
            const double X=164.+332.*I;
            QuartierWindow(X,15,6308,186,301,3,I+18,true);
            for(double Z:{6810.,7281.}){
                QuartierWindow(X,7,Z,164,267,2,I+3,true);
                Box(CutStone,X-99,X+99,7,31,Z+267,Z+286);
                Box(PaleStone,X-109,X+109,6,44,Z+286,Z+294);
                for(double Side:{-1.,1.}){
                    const double U=X+Side*117;
                    Box(SageMetal,U-18,U+18,6,14,Z,Z+267);
                    for(int J=0;J<19;++J){
                        const V A(U-16,14,Z+9.+J*13.);
                        Face(GreenCedar,A,A+V(32,0,0),A+V(32,2,4),A+V(0,2,4),V::RightVector);
                    }
                }
            }
        }

        // Slightly bellied cloth with scalloped valance and folding stays.
        for(double X:{282.,766.}){
            Rod(Forged,V(X,17,6363),V(X,111,6386),2.3,6);
            Rod(Forged,V(X,111,6386),V(X,207,6371),2.3,6);
            Rod(Brass,V(X,111,6386),V(X,111,6392),4.,8);
        }
        for(int I=0;I<16;++I){
            const int Fabric=I%2?Canvas:GreenCedar;
            const double X=268.+32.*I;
            const V Strip(32,0,0);
            auto Cloth=[&](double T){return V(X,26.+T*181.,6442.-71.*T-47.*T*(1.-T));};
            auto Hem=[&](double T){return V(X+32.*T,207,6362.-6.*FMath::Sin(UE_DOUBLE_PI*.5*T));};
            for(int J=0;J<5;++J){
                const V A=Cloth(J*.2),B=Cloth((J+1)*.2),C=Hem(J*.2),D=Hem((J+1)*.2);
                Face(Fabric,A,B,B+Strip,A+Strip,V::UpVector);
                Face(Fabric,A,B,B+Strip,A+Strip,-V::UpVector);
                Face(Fabric,C,D,V(D.X,207,6371),V(C.X,207,6371),V::RightVector);
            }
        }
        Rod(Brass,V(261,207,6371),V(787,207,6371),2.6,8);
        Box(WalnutSeat,445,707,15,41,6315,6360);
        Letter(TEXT("TEEGARTEN"),V(576,42,6338),23,FColor(252,228,181));
        auto Paving=[&](double L,double R,double Z,int N){
            for(int J=0;J<4;++J)for(int I=0;I<N;++I){
                const V P(L+.4+(R-L)*I/N,20.4+49.*J,Z),U((R-L)/N-.8,0,0),D(0,48.2,0);
                Face((I+J)%5?HonedLimestone:PolishedSill,P,P+U,P+U+D,P+D,V::UpVector);
            }
        };
        Paving(37,231,6119.3,4);
        Paving(231,782,6114.3,11);

        // Preserve furniture and collision even in a source-only installation.
        if(SLFab::Exists(FUniKit::Fountain))
            QuartierProp(FUniKit::Fountain,V(135,124,6119.3),122.,9.,156.);
        else{
            Rod(CutStone,V(135,124,6119),V(135,124,6163),75.,24);
            Rod(BasinWater,V(135,124,6163),V(135,124,6164),68.,24);
            Rod(CutStone,V(135,124,6162),V(135,124,6236),17.,16);
            Rod(PaleStone,V(135,124,6210),V(135,124,6219),38.,20);
        }
        if(SLFab::Exists(FUniKit::Bench))
            QuartierProp(FUniKit::Bench,V(337,78,6114.3),91.68,0.,143.);
        else{
            for(double X:{281.,393.})Box(Forged,X-4,X+4,57,99,6114,6154);
            for(int J=0;J<5;++J)Box(WalnutSeat,266,408,53+11*J,62+11*J,6154,6159);
            for(int J=0;J<3;++J)Box(WornWood,266,408,50,56,6160+14*J,6172+14*J);
        }
        for(double X:{443.,724.}){
            const double S=X<500.?1.:-1.;
            if(SLFab::Exists(FUniKit::Lantern))
                QuartierProp(FUniKit::Lantern,V(X,64,6114.3),222.5,S>0.?0.:180.,56.);
            else{
                Rod(Forged,V(X-S*13.,64,6114),V(X-S*13.,64,6325),5.,8);
                Rod(LitShade,V(X-S*13.,64,6311),V(X-S*13.,64,6336),12.,14);
            }
        }
        if(SLFab::Exists(FUniKit::Table))
            QuartierProp(FUniKit::Table,V(576,130,6114.3),74.,0.,86.5);
        else{
            Rod(Forged,V(576,130,6114),V(576,130,6183),8.,10);
            Rod(HonedLimestone,V(576,130,6183),V(576,130,6188.3),43.,28);
        }
        for(double S:{-1.,1.}){
            const double X=576.+70.*S;
            if(SLFab::Exists(FUniKit::Chair))
                QuartierProp(FUniKit::Chair,V(X,130,6114.3),81.2,S*90.,50.);
            else{
                for(double Y:{112.,148.})Box(Forged,X-18,X+18,Y-2,Y+2,6114,6157);
                Box(WalnutSeat,X-21,X+21,108,152,6157,6161);
                Box(WornWood,X+S*19-3,X+S*19+3,108,152,6161,6195);
            }
        }
        if(SLFab::Exists(FUniKit::Cup)){
            QuartierProp(FUniKit::Cup,V(548,129,6188.3),7.4,11.,15.);
            QuartierProp(FUniKit::Cup,V(602,132,6188.3),7.4,159.,15.);
        }
        if(SLFab::Exists(FCafeKit::Kettle))QuartierProp(FCafeKit::Kettle,V(570,110,6188.3),17.8,12.,24.1);
        if(SLFab::Exists(FCafeKit::Jug))QuartierProp(FCafeKit::Jug,V(595,110,6188.3),17.2,-21.,16.);
        if(SLFab::Exists(FUniKit::Folio))QuartierProp(FUniKit::Folio,V(575,153,6188.3),3.36,27.,20.);
    }
#endif
