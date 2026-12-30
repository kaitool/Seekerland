    // A rook endgame on the 146 x 64 cm park table. One small turned profile
    // for all pieces, drawn into the existing bench and canopy materials.
    void KocherSchach(){
        const V Up=V::UpVector;
        constexpr double Square=4.5;
        const V A1(972,181,2915.4);
        Box(WalnutSeat,970,1010,179,219,2914,2915.3);
        for(int Y=0;Y<8;++Y)for(int X=0;X<8;++X){
            const V A=A1+V(X*Square,Y*Square,0),U(Square,0,0),W(0,Square,0);
            Face((X+Y)%2?Canvas:Oak,A,A+U,A+U+W,A+W,Up);
        }
        // File, rank, piece (pawn, rook, king). Both players face a light
        // square on their right. The front two rows leave room for the cups.
        constexpr int Position[][3]={{6,2,2},{1,5,1},{2,3,0},{6,3,0},{7,2,0},{8,2,0},
                                     {7,7,2},{3,8,1},{2,6,0},{6,7,0},{7,6,0},{8,7,0}};
        constexpr double Body[][2]={{1.39,0},{1.39,.43},{.84,.76},{.53,2.05},{.96,2.36},
                                    {.55,2.53},{.87,3.17},{.65,3.77},{.001,4.04}};
        V Unit[9];
        for(int I=0;I<=8;++I)Unit[I]=V(FMath::Cos(I*UE_DOUBLE_PI/4.),FMath::Sin(I*UE_DOUBLE_PI/4.),0);
        for(int I=0;I<int(UE_ARRAY_COUNT(Position));++I){
            const int* P=Position[I];
            const V Base=A1+V((P[0]-.5)*Square,(P[1]-.5)*Square,0);
            const int Paint=I<6?Canvas:Graphite;
            const double Scale=P[2]==2?1.28:1.;
            for(int J=0;J<8;++J){
                auto Ring=[&](int K,int Side){
                    return Base+Unit[Side]*Body[K][0]+Up*(Body[K][1]*Scale);
                };
                for(int K=0;K<(P[2]==1?4:8);++K)
                    Face(Paint,Ring(K,J),Ring(K,J+1),Ring(K+1,J+1),Ring(K+1,J),Unit[J]+Unit[J+1]);
            }
            if(P[2]==1){
                Rod(Paint,Base+Up*2.35,Base+Up*3.95,1.16,14);
                for(int K=0;K<8;K+=2)
                    Rod(Paint,Base+Unit[K]*.83+Up*3.9,Base+Unit[K]*.83+Up*4.48,.33,14);
            }else if(P[2]==2){
                Box(Paint,Base.X-.19,Base.X+.19,Base.Y-.19,Base.Y+.19,Base.Z+5.,Base.Z+6.4);
                Box(Paint,Base.X-.68,Base.X+.68,Base.Y-.18,Base.Y+.18,Base.Z+5.7,Base.Z+6.);
            }
        }
        const V Table(0,0,2914);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),Table+V(947,188,0),10.,31.,16.);
        if(SLFab::Exists(FCafeKit::Glass))QuartierProp(FCafeKit::Glass,Table+V(1034,180,0),9.,0.,9.);
        if(SLFab::Exists(FCafeKit::Paperback))QuartierProp(FCafeKit::Paperback,Table+V(1037,210,0),3.,-12.,24.);
    }

    // Effingerstrasse, Kocherpark. The survey contains the narrow back building.
    // Rebuild the open timber shelter, seating and forecourt furniture in front of it.
    void KocherLaube()
    {
        Frame(V(-144188,5844,0),V(-145136,5799,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Screen=[&](int Id,double L,double R,double D,double Z,double T){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,T),V(L,D,T),V::RightVector);
        };
        // Each footing meets the graded park terrain.
        auto Wall=[&](double L,double R,double D,double E,double Bottom,double Top){
            Block((L+R)*.5,(D+E)*.5,(Bottom+Top)*.5,(R-L)*.5,(E-D)*.5,(Top-Bottom)*.5);
            if(!Draw)return;
            Box(Concrete,L,R,D,E,Bottom,Top-3);
            Box(CutStone,L-.8,R+.8,D-.8,E+.8,Top-3,Top);
        };
        Wall(-152,-130,-92,389,2827,2943);
        Wall(-142,78,364,385,2828,2939);
        Wall(1206,1228,-127,384,2795,2930);
        Wall(866,1211,362,384,2795,2908);
        Wall(-146,-1,-19,1,2843,2974);
        Wall(948,1210,-21,1,2810,2974);
        // Green slatted benches inside the return walls and beside the path.
        auto Bank=[&](double X,double D,double G,double R,int S){
            Block(X,D,G+13,R,24,31);
            Block(X,D-24*S,G+63,R,4,22);
            if(!Draw)return;
            for(int I=-2;I<=2;++I){
                const double Y=D+9.*I;
                Box(I==-1?GreenCedar:Myrtle,X-R,X+R,Y-4,Y+4,G+42,G+46);
            }
            for(int I=0;I<3;++I){
                const double Y=D-S*(22.+2.5*I);
                Box(GreenCedar,X-R,X+R,Y-2,Y+2,G+52+I*11,G+62+I*11);
            }
            for(int K:{-1,1}){
                const double A=X+(R-17)*K;
                Box(Graphite,A-3,A+3,D-21,D+21,G+37,G+42);
                for(double H:{-15.,15.})Rod(Forged,V(A,D+H,G-17),V(A,D+.78*H,G+39),2.3,6);
                Rod(Forged,V(A,D-18*S,G+39),V(A,D-30*S,G+84),2.3,6);
                for(int I=0;I<3;++I){
                    const double Y=D-S*(22.+2.5*I);
                    Rod(Alloy,V(A,Y,G+57+I*11),V(A,Y+3*S,G+57+I*11),1.1,6);
                }
            }
        };
        Bank(-362,124,2865.88,96,1);
        Bank(-21,64,2874,91,1);
        Bank(885,75,2858,86,1);
        Bank(1030,313,2823,142,-1);
        // The short side walls and three front posts leave two entrances clear.
        Block(473,7,2984,472,7,114);
        Block(171,347,2898,22,22,65);
        Block(1281,400,2999,8,8,196);
        Block(990,199,2864,73,32,50);
        Block(520,165,3122,728,222,15);
        for(double U:{-116.,421.,1173.}){
            const double H=U<0?2855.:U<800?2833.:2817.;
            Block(U,341,(3092+H)*.5,9,9,(3100-H)*.5);
            if(!Draw)continue;
            Box(WornWood,U-8,U+8,333,349,H+11,3106);
            Box(Graphite,U-9,U+9,332,350,H-11,H+14);
            for(int S:{-1,1}){
                Rod(Alloy,V(U+3*S,348,H+8),V(U+3*S,351,H+8),1.15,6);
                Rod(WalnutSeat,V(U,341,3054),V(U+76*S,341,3098),5.1,4);
            }
        }
        if(!Draw)return;
        // Exposed rafters under a zinc skin with standing seams, fascia and gutter.
        Box(WornWood,-197,1244,327,354,3088,3109);
        for(double C:{105.,827.}){
            Box(WornWood,C-81,C+81,262,279,3091,3101);
            Box(Linen,C-75,C+75,266,275,3088,3091);
        }
        Box(Oak,-197,1244,-18,9,3090,3111);
        Box(Lamella,-194,1246,-39,390,3108,3121);
        Box(Zinc,-201,1251,-42,396,3121,3124);
        Box(WalnutSeat,-202,1252,384,396,3105,3122);
        for(int K=0;K<33;++K){
            const double U=-188.+K*44.5;
            Box(K%3?Oak:WornWood,U-3,U+3,-38,389,3098,3109);
            if(K%2==0)Box(Zinc,U-1,U+1,-41,395,3124,3127);
        }
        Rod(Zinc,V(-201,399,3115),V(1251,399,3115),5.1,8);
        Rod(Zinc,V(-138,399,3115),V(-138,394,2851),4.,8);
        // Original graphic layers over a rough panel. The Fab prints are optional.
        Box(WornPlaster,0,949,0,6,2845,3105);
        Box(WornWood,239,670,6,12,2870,3091);
        for(int K=0;K<18;++K)Screen(K%3?WornWood:WalnutSeat,240+24*K,262+24*K,13,2875,3086);
        for(int J=0;J<9;++J){
            const double X=259+J*44,Z=2920+(J*27)%33;
            const V A(X,14,Z),B(X+29,14,Z-2),C(X+51,14,3058-J*4),D(X+22,14,3068-J*4);
            Face(J%3?Oxblood:RedMetal,A,B,C,D,V::RightVector);
            Face(Chalk,A+V(4,.5,2),A+V(8,.5,2),D+V(8,.5,-3),D+V(4,.5,-3),V::RightVector);
        }
        ReitPrint(8,V(461,14.8,2983),323,170);
        ReitPrint(2,V(723,7,2981),109,107);
        ReitPrint(15,V(1030,385,2861),259,67);
        for(double X:{45.,165.,775.,910.})Patina(TEXT("WaterStain_01"),V(X,6.7,2984),62,185,2,.33);
        Patina(TEXT("WaterStain_01"),V(1152,384.8,2865),79,74,3,.46);
        // Galvanized U-frame table. Each cross foot follows the local crossfall.
        Box(GreenCedar,917,1063,167,231,2909,2914);
        for(double X:{945.,1035.}){
            const double H=X<1000?2841.:2839.;
            auto Foot=[&](int K){
                const double A=PI*K/10.;
                return V(X,199-29*FMath::Cos(A),H+29-29*FMath::Sin(A)+3.5*FMath::Cos(A));
            };
            for(int K=0;K<10;++K)Rod(Zinc,Foot(K),Foot(K+1),2.8,6);
            for(int K:{0,10})Rod(Zinc,Foot(K),V(X,Foot(K).Y,2910),2.8,6);
        }
        KocherSchach();
        // The two coping stones are only 21 and 22 cm deep. Centre the bases
        // on those stones, well outside the two covered entrance lines.
        if(SLFab::Exists(FCafeKit::Pot) && SLFab::Exists(FCafeKit::Fern)){
            for(const V& P:{V(-63,374.5,2939),V(1103,373,2908)}){
                QuartierProp(FCafeKit::Pot,P,15.,0.,18.);
                QuartierProp(FCafeKit::Fern,P+V(0,0,12),20.,P.X<0.?19.:-8.,38.);
            }
        }
        // Cylindrical bin with recessed mouth and the park's tapered lantern.
        Rod(Graphite,V(171,347,2837),V(171,347,2927),21,16);
        Rod(Forged,V(171,347,2925),V(171,347,2929),22,16);
        Rod(Recess,V(171,347,2929),V(171,347,2930),18,16);
        for(double X:{153.,189.})Rod(Graphite,V(X,347,2925),V(X,347,2945),2.7,5);
        Rod(Graphite,V(171,347,2945),V(171,347,2949),23,16);
        Rod(Zinc,V(1281,400,2802),V(1281,400,3173),5.,9);
        Rod(Alloy,V(1281,400,2811),V(1281,400,2847),8.,9);
        auto GlassRing=[&](int I,double R,double Z){
            const double A=I*PI/8.;
            return V(1281+R*FMath::Cos(A),400+R*FMath::Sin(A),Z);
        };
        for(int I=0;I<16;++I){
            const V A=GlassRing(I,9,3170),B=GlassRing(I+1,9,3170);
            Face(Linen,A,B,GlassRing(I+1,21,3210),GlassRing(I,21,3210),A-V(1281,400,3170));
        }
        Rod(Zinc,V(1281,400,3210),V(1281,400,3213),22,16);
        // Narrow cut-steel drain at the drip line. Samples are 1 m apart across
        // the uneven survey triangles, relative to the same frame as the path.
        constexpr double Rear[]={2850.19,2845.44,2840.68,2835.93,2831.18,2826.42,2823.89,
            2821.42,2818.96,2816.49,2814.05,2812.04,2812.38,2812.94};
        constexpr double Fore[]={2848.10,2843.35,2838.60,2833.84,2829.09,2824.33,2821.64,
            2819.46,2817.45,2815.45,2813.44,2811.57,2812.00,2812.57};
        for(int I=0;I<13;++I){
            auto Slot=[&](double T,double W,double Lift){
                const double Z=FMath::Lerp(FMath::Lerp(Rear[I],Rear[I+1],T),FMath::Lerp(Fore[I],Fore[I+1],T),W);
                return V(-80.+100.*(I+T),401.+W*17.,Z+Lift);
            };
            Face(Graphite,Slot(0,0,1.56),Slot(1,0,1.56),Slot(1,1,1.56),Slot(0,1,1.56),V::UpVector);
            for(int J=0;J<11;++J){
                const double T=J/11.;
                Face(Zinc,Slot(T,.1,1.92),Slot(T+.035,.1,1.92),Slot(T+.035,.9,1.92),Slot(T,.9,1.92),V::UpVector);
            }
        }
        // Fall leaves along the far lip of the asphalt where it meets gravel.
        constexpr double Bed[]={2834.95,2830.61,2826.26,2822.,2817.83,2813.66,2811.09,2809.09,
            2807.08,2806.21,2805.77,2805.34,2805.63,2806.20};
        FRandomStream Scatter(5931);
        for(int K=0;K<54;++K){
            const int I=(K*7+K%4)%13;
            if(I==3 || I==6 || I==9)continue;
            const double T=Scatter.FRandRange(.06f,.94f),D=Scatter.FRandRange(-13.f,14.f);
            const double Z=FMath::Lerp(Bed[I],Bed[I+1],T)+1.63-D*(I<8?.036:.022);
            const V M(-80.+100.*(I+T),708.+D,Z);
            const double A=Scatter.FRandRange(-3.f,3.f);
            const V L(FMath::Cos(A)*5,FMath::Sin(A)*5,.4),W(-L.Y*.46,L.X*.46,0);
            Face(K%5?Bronze:RedCedar,M-L,M+W,M+L,M-W,V::UpVector);
        }
        const V Clumps[]={{-398,66,2866.9},{-527,88,2862.5},{1313,-74,2861.2},{1427,-46,2853.2},{1539,39,2845.0}};
        int J=0;
        for(const V& P:Clumps){
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),P,36.+J*6.,137.*J,85.);
            ++J;
        }
    }
