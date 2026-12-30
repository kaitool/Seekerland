// Belpstrasse 23. The survey already contains the 14.97 m front,
// east return and skew canopy. Keep the covered pedestrian link open.
// Artisa and SRF exterior views for facade rhythm / soffit / doors.
// Sills, roller positions, paving grades and planting are approximations.
#if defined(SL_QUARTIER_TRIM)
            if((Foot==2343. && FMath::Abs(Site.X+143089.5)<1. && FMath::Abs(Site.Y-20820.)<1.) ||
               (FMath::Abs(Site.X+141923.5)<1. && FMath::Abs(Site.Y-20609.5)<1. &&
                (Foot==2343. || Foot==2823. || Foot==3303. || Foot==3783.)))continue;
#else
    void HaslerMarkt()
    {
        const V A(-142727,20165,0),B(-143452,21475,0),C(-141120,21054,0);
        const V Up=V::UpVector,N=V::RightVector;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(A,B);
        // Folded pavement over the saddle. Slabs never extend under the building.
        const double Xs[]={-890,-700,-500,-300,0,300,630,850};
        const double Zs[]={2693,2670,2651,2641,2641,2644,2648,2652};
        for(int I=1;I<8;++I){
            const V L(Xs[I-1],0,Zs[I-1]),R(Xs[I],0,Zs[I]);
            auto Pave=[&](V P,V Q,V D){
                Face(Slate,P,Q,Q+D,P+D,Up);
                if(!Draw)return;
                P+=.7*Up;Q+=.7*Up;
                Face(ConcourseGranite,P,Q,Q+D,P+D,Up);
                Face(GraniteBase,P+D,Q+D,Q+D-31.*Up,P+D-31.*Up,D);
                if(I==1)Face(GraniteBase,P,P+D,P+D-31.*Up,P-31.*Up,-V::ForwardVector);
                if(I==7)Face(GraniteBase,Q,Q+D,Q+D-31.*Up,Q-31.*Up,V::ForwardVector);
                if(D.Y>0.)Rod(Lead,P,Q,.63,4);
                Rod(Lead,P+D*.52,Q+D*.52,.56,4);
                Rod(Lead,P,P+D,.54,4);
            };
            Pave(L,R,V(0,310,-20.15));
            if(R.X<=0.)Pave(L,R,V(0,-300,0));
        }
        for(const V& P:{V(-826,159,2680),V(-835,-212,2688)}){
            Block(P.X,P.Y,2792,9,9,130);
            if(Draw){
                Rod(Graphite,P-24.*Up,V(P.X,P.Y,2920),9,12);
                Rod(Alloy,P-22.*Up,P+24.*Up,10.5,12);
            }
        }
        Block(1190,322,2640,296,17,56);
        // Underside catches jumps consistently on clients and dedicated servers.
        Face(Slate,V(-947,246,2910),V(1015,47,2910),V(1010,0,2910),V(0,0,2910),-Up);
        Face(Slate,V(-1014,-414,2893),V(-947,246,2910),V(0,0,2910),V(0,-517,2893),-Up);
        if(!Draw)return;

        // Dark folded metal follows the real roof edge from (-947,246)
        // to (1015,47). Only underside and edge are new, no second roof.
        const V M(-947,246,2946),Q(1015,47,2946),T(-1014,-414,2898),J(0,-517,2898);
        const V D=M-37.*Up,E=Q-37.*Up,R=T-6.*Up,S=J-6.*Up;
        Face(Graphite,M,Q,E,D,N);
        Face(Graphite,T,M,D,R,-V::ForwardVector);
        Face(Lead,T,J,S,R,-N);
        Face(Lead,Q,V(1010,0,2943),V(1010,0,2909),E,V::ForwardVector);
        Face(Graphite,D,E,V(1010,0,2909),V(0,0,2909),-Up);
        Face(Graphite,R,D,V(0,0,2909),S,-Up);
        Rod(Zinc,M,Q,1.6,6);
        for(int I=1;I<12;++I){
            const V P=FMath::Lerp(M,Q,I/12.);
            Rod(Lead,P,P-37.*Up,.72,5);
        }
        Frame(At(V(-947,246,0)),At(V(1015,47,0)));
        Letter(TEXT("citypop"),V(589,2,2928),27,FColor(243,245,238));
        Letter(TEXT("coop"),V(1465,2,2928),35,FColor(255,139,35));
        Frame(A,B);
        for(int I=0;I<6;++I){
            const V P(-656+I*251,71-I*13,2908);
            Rod(LitShade,P-2.*Up,P+Up,6,16);
        }

        auto Panel=[&](int Id,double L,double Right,double Y,double H,double Top){
            Face(Id,V(L,Y,H),V(Right,Y,H),V(Right,Y,Top),V(L,Y,Top),N);
        };
        for(int Side=0;Side<2;++Side){
            if(Side)Frame(C,A);
            const double W=Span,FootZ=Side?2480.:2612.;
            PlasterSkin(PaintedPlaster,0,W,2,FootZ,4256,FootZ);
            Box(GraniteBase,1,W-1,1,12,FootZ,2695);
            Box(HonedLimestone,1,W-1,2,18,2695,2701);
            for(int F=0;F<4;++F){
                const double H=2956.+F*306.;
                Box(PolishedSill,0,W,1,11,H-6,H);
                for(int K=0;K<(Side?8:6);++K){
                    const double X=Side?120.+226*K:K==5?1317.:154.+186*K;
                    const double Z=H+47.;
                    const int Seed=F*9+K*7+Side;
                    Panel(Lead,X-69,X+69,4,Z,Z+206);
                    Panel(Seed%5?DeepGlass:FactoryGlass,X-60,X+60,6,Z+8,Z+196);
                    Panel(ClearPane,X-58,X+58,7,Z+148,Z+193);
                    Panel(Alloy,X-2,X+2,9,Z+8,Z+145);
                    Panel(PowderSteel,X-62,X+62,10,Z+143,Z+148);
                    for(double U:{X-67,X+67})Box(PolishedSill,U-3,U+3,3,17,Z,Z+206);
                    Box(Zinc,X-72,X+72,3,24,Z-4,Z+2);
                    if(Seed%4==1 || Seed%7==0)
                        Panel(Louvres,X-61,X+61,12,Z+52.+(Seed%6)*17.,Z+197);
                }
            }
            // Continuous side lights; the main entry faces the courtyard,
            // under the canopy. The glass doors stay closed.
            for(int K=0;K<(Side?6:5);++K){
                const double X=Side?122.+219.*K:142.+191.*K;
                Panel(Lead,X-83,X+83,4,2700,2898);
                Panel(K%3?FactoryGlass:DeepGlass,X-78,X+78,5,2702,2891);
                Panel(ShopPane,X-78,X+78,6,2702,2891);
                Panel(DeepGlass,X-78,X+78,8,2840,2889);
                Panel(PowderSteel,X-2,X+2,10,2701,2896);
                Panel(Alloy,X-80,X+80,11,2837,2841);
                for(double U:{X-82,X+82})Box(Zinc,U-3,U+3,2,17,2700,2897);
            }
            if(!Side){
                Panel(Lead,1084,1390,5,2703,2899);
                for(int I=0;I<3;++I){
                    Panel(FactoryGlass,1090+100*I,1184+100*I,7,2706,2893);
                    Panel(ShopPane,1090+100*I,1184+100*I,9,2706,2893);
                }
                Patina(TEXT("WaterStain_02"),V(1102,3,3971),99.,331.,4,.26);
                Patina(TEXT("WaterStain_01"),V(42,3,3414),56.,206.,4,.23);
            }
        }
        Box(Graphite,1386,1808,1,22,2641,2885);
        for(int K=0;K<2;++K){
            const double X=1528.+K*112.;
            Panel(DeepGlass,X-53,X+53,23,2649,2860);
            Panel(ShopPane,X-53,X+53,24,2649,2860);
            Panel(Amber,X-53,X+53,26,2737,2741);
            const double Pin=X+(K?-41.:41.);
            Rod(Alloy,V(Pin,31,2710),V(Pin,31,2784),1.8,8);
        }
        Box(Amber,1700,1728,22,25,2644,2870);
        Panel(Lead,1750,1792,25,2737,2780);
        Letter(TEXT("23"),V(1770,26,2761),18,FColor::White);
        Glow(V(1596,74,2869),420.f,277.f,3580.f,3220.f);
        Frame(A,B);
        // Low boundary wall along the planted strip, outside the through path.
        Box(Concrete,894,1486,305,339,2575,2691);
        Box(CutStone,890,1490,301,343,2691,2697);
        for(int K=0;K<4;++K)Box(Lead,1012+117*K,1013+117*K,339,340,2580,2691);
        Patina(TEXT("WaterStain_03"),V(1299,339.5,2660),167,61,3,.48);
        for(int I=0;I<8;++I){
            const double X=929.+73.*I;
            const V P(X,220+(I%3)*12,2604);
            QuartierProp(I%3?TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_02.ground_05_02"):
                         TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"),
                         P+Up*12.,70.+(I%4)*11.,I*137.,106.);
        }
    }
#endif
