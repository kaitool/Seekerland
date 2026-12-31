#if defined(SL_FLORA_GRASS)
    // The gravel ribbon is drawn above section 0, outside the road painter.
    // Keep the gate, mitred path edges, visitor pair and fountain court open.
    static bool FloraPaving(const FVector& Q){
        // Preserve the gravel court, loose chairs and the pool in Kocherpark.
        if(FMath::Abs(Q.X+146039.)<810. && FMath::Abs(Q.Y-2241.)<705.)return true;
        if(Q.X< -116700. || Q.X> -109800. || Q.Y<37500. || Q.Y>42200.)return false;
        if(Q.X< -115947. || FVector::DistSquared2D(Q,FVector(-110400,41645,0))<FMath::Square(508.) ||
           FVector::DistSquared2D(Q,FVector(-111050,41250,0))<FMath::Square(443.))return true;
        static const FVector Path[]={
            {-116340,38200,0},{-115360,38200,0},{-115060,38300,0},{-114450,38500,0},
            {-113620,39200,0},{-112200,39360,0},{-111660,39900,0},{-111270,40800,0},{-110400,41645,0}};
        for(int K=1;K<int(UE_ARRAY_COUNT(Path));++K)
            if(FMath::PointDistToSegmentSquared(FVector(Q.X,Q.Y,0),Path[K-1],Path[K])<FMath::Square(305.))return true;
        return false;
    }
#else
// Florapark. Fountain at OSM way 636659489, transformed to the Bern grid.
// The gate, the two flanking grilles and the gently bending path are estimates.
// The raised ground at Schwarztorstrasse belongs to the original terrain mesh.
void Flora()
{
    const V Gate(-116100,38200,2663), Spring(-110400,41645,2845);
    const V Up=V::UpVector;
    const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    Frame(Gate,Gate+V::ForwardVector);
    for(double S:{-1.,1.}){
        Block(0,S*186,120,31,31,144);
        Block(0,S*338,77,10,121,125);
    }
    // X points toward the viewer. Leave the roof overhang free at eye level.
    Frame(Spring,Spring+V(-650,-395,0));
    Block(0,0,13,149,149,21);
    Block(42,0,63,69,120,29);
    Block(124,0,63,16,57,29);
    Block(0,0,198,38,38,165);
    Block(0,0,370,183,183,36);
    auto Radial=[](double I){
        const double T=PI*I/12.;
        return V(FMath::Cos(T),FMath::Sin(T),0);
    };
    for(int I=2;I<24;I+=4){
        const V P=Radial(I)*167.;
        Block(P.X,P.Y,182,17,17,149);
    }
    if(!Draw)return;
    Frame(V(Gate.X,Gate.Y,0),V(Gate.X+1,Gate.Y,0));
    // Consecutive mitred path strips clipped against the two ground cells.
    // Keep edges on their source triangle and offset upward by 1.25 cm.
    static constexpr double PathPoints[][3]={
        {-240,80,2682.45},{-134.74,-130.52,2684.56},{-240,-128,2685.57},{240.07,140.07,2634.24},{-32.95,-132.95,2675.19},
        {-240,128,2679.73},{300,141.57,2631.09},{300,-140.91,2659.34},{328.85,142.3,2629.87},{472.51,-145.03,2652.85},
        {715.33,152.01,2599.74},{734.42,34.42,2612.13},{553.05,-146.95,2647.04},{866.18,200,2582.79},{900,200,2580.25},
        {764.67,-152.01,2627.25},{900,-105.12,2609.75},{1030.03,-60.07,2591.95},{1006.94,200,2581.85},{1086.46,-40.52,2592.07},
        {1500,200,2589.25},{1345.62,45.62,2592.72},{1500,96.93,2591.48},{1544.19,111.62,2591.46},{1705.77,200,2585.48},
        {1722.09,170.74,2586.18},{1758.49,200,2584.51},{891.84,208.16,2580.01},{900,210.76,2580.11},{993.54,240.52,2581.11},
        {1345.73,354.27,2584.88},{1500,404.09,2583.81},{1577.91,429.26,2581.71},{1733.44,566.56,2575.2},{1947.82,352.18,2576.98},
        {1997.87,800,2559.97},{2100,800,2557.25},{2100,474.5,2568.64},{2216.09,567.82,2563.05},{2504.96,800,2547.8},
        {2052.12,847.88,2557.89},{2100,890.16,2556.5},{2276.86,1046.29,2546.06},{2300,1000,2545.25},{2409.63,1163.5,2544.6},
        {2425.84,1125.84,2543.99},{2470.32,1170.32,2543.55},{2448.12,1074.06,2540.44},{2690,1195,2532.57},{2480,1000,2543.45},
        {2700,1196.12,2532.42},{2700,1000,2541.25},{2529.35,885.32,2544.1},{2700,853.41,2542.72},{2612.88,843.56,2543.69},
        {2550.37,836.5,2545.4},{2900,1000,2535.25},{2760.21,860.21,2540.84},{2703.48,1196.52,2532.3},{2796.52,1206.97,2538.35},
        {3146.26,1246.26,2536.48},{3300,1263.54,2537.7},{3300,921.2,2538.85},{3102.28,898.86,2537.27},{3422.68,1277.32,2537.45},
        {3730.19,969.81,2537.97},{3821.9,1322.17,2541.82},{3900,1160,2541.25},{3900,989,2539.83},{3900,1394.96,2543.21},
        {3978.1,997.83,2541.07},{3902.61,1397.39,2543.27},{4135.62,1164.38,2544.82},{3905.41,1400,2543.31},{4358.44,1400,2548.6},
        {4213.18,1686.82,2555.99},{4427.24,1472.76,2551.71},{4316.06,1782.7,2560.89},{4500,1659.97,2559.35},{4500,1549.69,2555.49},
        {4412.86,2000,2569.94},{4500,2000,2571.25},{4563.94,1617.3,2559.77},{4652.21,1847.79,2570.49},{4710.49,2000,2580.72},
        {4439.72,2060.28,2572.76},{4500,2195.6,2583.96},{4583.13,2382.2,2599.83},{4816.87,2277.8,2603.57},{4626.13,2473.87,2607.73},
        {4818.63,2281.37,2603.88},{4685.31,2600,2646.39},{4830,2600,2674.6},{4947.85,2542.8,2685.28},{4978.15,2600,2703.49},
        {4712.15,2657.2,2669.45},{4814.79,2885.21,2760.52},{5020.35,2679.65,2736.54},{4840.32,2941.92,2773.58},{5093.68,2818.08,2769.28},
        {4913.32,3174.67,2824.69},{5100,3004.39,2806.11},{5100,2825.37,2771.2},{4947.96,3200,2832.34},{5100,3200,2844.25},
        {5186.68,2925.33,2807.01},{5313.62,2986.38,2842.83},{5700,3200,2849.25},{5700,3172.22,2848.83},{5718.76,3181.24,2848.81},
        {5757.75,3200,2848.67},{5035.78,3264.22,2840.72},{5100,3311.17,2844.81},{5382.37,3517.63,2848.19},{5571.73,3656.08,2845},
        {5700,3445,2846.39},{5828.27,3233.92,2847.57},
    };
    static constexpr uint8 Tri[]={
        0,1,2,3,4,1,3,1,0,3,0,5,6,7,4,6,4,3,7,6,8,7,8,9,10,11,12,10,12,9,
        10,9,8,13,14,11,13,11,10,15,12,11,14,16,15,14,15,11,16,14,17,14,18,19,14,19,17,18,20,21,
        18,21,19,20,22,21,22,20,23,20,24,25,20,25,23,24,26,25,27,14,13,14,27,28,14,28,29,14,29,18,
        29,30,20,29,20,18,20,30,31,20,31,32,20,32,24,32,33,34,32,34,26,32,26,24,34,33,35,34,35,36,
        34,36,37,37,36,38,36,39,38,40,36,35,36,40,41,36,41,42,36,42,43,44,45,43,44,43,42,46,45,44,
        47,43,45,48,47,45,48,45,46,49,43,47,50,51,49,50,49,47,50,47,48,52,43,49,51,53,54,51,54,52,
        51,52,49,39,36,43,39,43,52,39,52,55,52,54,55,53,51,56,53,56,57,51,50,58,51,58,56,59,56,58,
        60,56,59,61,62,63,61,63,56,61,56,60,57,56,63,62,61,64,62,64,65,65,64,66,65,66,67,65,67,68,
        66,69,67,68,67,70,67,69,71,67,71,72,67,72,70,72,71,73,72,73,74,75,76,74,75,74,73,76,75,77,
        76,77,78,76,78,79,77,80,81,77,81,78,79,78,82,78,81,83,78,83,82,83,81,84,85,81,80,81,85,86,
        81,86,87,81,87,88,81,88,84,87,89,90,87,90,88,90,89,91,90,91,92,90,92,93,92,94,93,95,92,91,
        96,97,94,96,94,92,96,92,95,97,96,98,97,98,99,98,100,101,98,101,102,98,102,99,100,103,104,100,104,101,
        102,101,105,101,104,106,101,106,105,106,104,107,106,107,108,108,107,109,109,107,110,111,104,103,104,111,112,104,112,113,
        104,113,107,107,113,114,107,114,115,107,115,116,107,116,110,
    };
    static_assert(UE_ARRAY_COUNT(PathPoints)<=256 && UE_ARRAY_COUNT(Tri)%3==0);
    auto Vertex=[](int32 I){
        const auto& P=PathPoints[Tri[I]];
        return V(P[0],P[1],P[2]);
    };
    for(int32 I=0;I<int32(UE_ARRAY_COUNT(Tri));I+=3){
        const V A=Vertex(I),B=Vertex(I+1),C=Vertex(I+2);
        Face(HonedLimestone,A,B,C,FMath::Lerp(C,A,.01),Up);
    }

    // Open ironwork with graduated spearheads and limestone finials.
    Frame(Gate,Gate+V::ForwardVector);
    for(double S:{-1.,1.}){
        const double Y=S*186.;
        Box(GraniteBase,-33,33,Y-33,Y+33,-28,43);
        Box(WarmAshlar,-26,26,Y-26,Y+26,43,239);
        Box(HonedLimestone,-32,32,Y-32,Y+32,239,254);
        Box(WarmAshlar,-24,24,Y-24,Y+24,254,262);
        Rod(Brass,V(0,Y,262),V(0,Y,277),9,14);
        const double L=S<0?-461.:212.,R=S<0?-212.:461.;
        Box(WarmAshlar,-13,13,L,R,-49,40);
        for(double H:{61.,153.,180.})Box(Forged,-3,3,L,R,H,H+5.);
        for(int I=0;I<13;++I){
            const double U=S*(222+19*I),H=218.-2.*I;
            Box(Forged,-1.7,1.7,U-1.7,U+1.7,40,H);
            for(double X:{-2.,2.})
                Face(Brass,V(X,U,H-9),V(X,U+5,H),V(X,U,H+10),V(X,U-5,H),V(X,0,0));
        }
        for(int I=0;I<6;++I){
            const V Foot(4,S*(241+38*I),156);
            for(double D:{-1.,1.}){
                const V Knee=Foot+V(0,D*15,13);
                Rod(Forged,Foot,Knee,1.8,5);
                Rod(Forged,Knee,Foot+Up*26.,1.8,5);
            }
        }
    }

    // Rotunda. Six columns, gilded soffit and folded copper cupola.
    Frame(Spring,Spring+V(-650,-395,0));
    Rod(GraniteBase,-Up*12.,Up*15.,212,24);
    Rod(HonedLimestone,Up*15.,Up*34.,197,24);
    Rod(Honey,Up*335.,Up*330.,209,24);
    Rod(WarmAshlar,Up*335.,Up*356.,209,24);
    for(int I=0;I<24;++I){
        const V U=Radial(I),W=Radial(I+1);
        const V A=U*227.+Up*356.,B=W*227.+Up*356.;
        const V C=W*149.+Up*402.,D=U*149.+Up*402.;
        const int32 Finish=I%3==0?CopperShade:Copper;
        Face(Finish,A,B,C,D,Up);
        Face(Finish,D,C,W*13.+Up*432.,U*13.+Up*432.,Up);
        Face(CopperShade,A,B,B-Up*9.,A-Up*9.,U+W);
        Face(CopperShade,A-Up*9.,B-Up*9.,W*209.+Up*347.,U*209.+Up*347.,-Up);
        if(I%2==0){
            Rod(CopperShade,A,D,1.9,5);
            Rod(CopperShade,D,U*13.+Up*432.,1.9,5);
        }
        // Open, semicircular trough facing the approach.
        if(I<6 || I>=18){
            auto Band=[&](int32 Id,double R0,double Z0,double R1,double Z1,V Normal){
                Face(Id,U*R0+Up*Z0,W*R0+Up*Z0,W*R1+Up*Z1,U*R1+Up*Z1,Normal);
            };
            Band(CutStone,127,33,140,85,U);
            Band(HonedLimestone,140,85,140,92,U);
            Band(HonedLimestone,140,92,124,92,Up);
            Band(CutStone,124,92,124,79,-U);
            Band(BasinWater,124,80,24,80,Up);
        }
    }
    Rod(Brass,Up*431.,Up*450.,14,14);
    for(int I=2;I<24;I+=4){
        const V P=Radial(I)*167.;
        auto Shaft=[&](int32 Id,double A,double B,double R){Rod(Id,P+Up*A,P+Up*B,R,14);};
        Shaft(CutStone,34,52,22);
        Shaft(HonedLimestone,52,301,15);
        Shaft(CutStone,301,310,19);
        Shaft(WarmAshlar,310,331,24);
        for(double S:{-1.,1.}){
            const V End=P+Up*318.+V(20,S*19,0);
            Rod(HonedLimestone,End-V(40,0,0),End,8,14);
        }
    }
    Box(CutStone,-28,0,-139,139,34,91);
    Rod(HonedLimestone,Up*34.,Up*113.,35,16);
    for(double S:{-1.,1.}){
        // Bronze relief and projecting spout. The two jets meet the water.
        const V Mouth(52,S*20,101);
        Rod(Bronze,V(21,S*20,102),V(34,S*20,102),11,14);
        for(double D:{-1.,1.}){
            const V Brow(32,S*20+D*5,107);
            Rod(Brass,Brow,Brow+V(4,0,0),2,6);
        }
        Rod(Brass,V(18,S*20,101),Mouth,4.5,14);
        Rod(BasinWater,Mouth,Mouth+V(6,0,-21),1.8,6);
    }
    // Stylised stone figure in draped folds holding a spray of roses.
    Rod(WarmAshlar,Up*113.,Up*135.,28,16);
    for(int I=0;I<12;++I){
        const V U=Radial(2*I),W=Radial(2*I+2);
        Face(I%2?HonedLimestone:PaleStone,U*25.+Up*135.,W*25.+Up*135.,
            W*14.+Up*215.,U*14.+Up*215.,U+W);
    }
    Rod(HonedLimestone,Up*208.,Up*251.,17,14);
    Rod(WarmAshlar,Up*251.,Up*262.,7,10);
    Rod(PaleStone,Up*260.,V(3,0,282),11,14);
    Rod(CutStone,V(-5,0,265),V(-3,0,286),10,14);
    for(double S:{-1.,1.}){
        const V Elbow(7,S*23,224);
        Rod(HonedLimestone,V(0,S*13,245),Elbow,6,8);
        Rod(HonedLimestone,Elbow,V(22,S*3,231),5,8);
    }
    for(double S:{-1.,0.,1.}){
        const V Bud(25,10+S*7,245+S*4);
        Rod(Bronze,V(20,-10,218),Bud,1.3,5);
        Rod(Terracotta,Bud,Bud+V(3,0,6),5,14);
    }
}
#endif
