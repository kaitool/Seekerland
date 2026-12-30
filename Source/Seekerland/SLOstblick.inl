// Grosser Muristalden. LV95 2601001 / 1199499, LN02 500 m origin.
// Heights in cm, 2 m samples from the project grid. Source: swisstopo, swissALTI3D 2025.
// Road edges and furniture interpreted from the west pavement, June 2024.
void Ostblick()
{
    const V Saved=Origin,U0=Along,N0=Out;
    const double Len0=Span;
    const V Seat(60450,-2070,3267.6),Axis(-1,4,0);
    Frame(Seat,Seat+Axis);
    Block(0,0,24,98,25,23);
    Block(0,-24,66,98,5,23);
    if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
        // Slatted painted wood and scroll-ended iron side frames.
        for(int J=-2;J<=2;++J)Box(GreenCedar,-98,98,J*10-4.5,J*10+4.5,43.,47.);
        for(int J=0;J<4;++J)Box(GreenCedar,-98,98,-25-J*2.,-21-J*2.,52+J*10,61+J*10);
        for(double X:{-74.,74.}){
            for(double S:{-1.,1.}){
                auto Foot=[&](double T){return V(X,S*(19.-10.*FMath::Sin(T*PI)),T*57.-15.);};
                for(int I=0;I<6;++I)Rod(Forged,Foot(I/6.),Foot((I+1)/6.),2.9,6);
                for(int J=(S>0.?0:1);J<=2;++J)
                    Rod(Zinc,V(X,S*J*10.,47.),V(X,S*J*10.,47.6),.85,14);
            }
            Rod(Forged,V(X,24,41),V(X,-24,41),3.8,6);
            Rod(Forged,V(X,-22,41),V(X,-32,91),3.1,6);
            for(int J=0;J<8;++J){
                auto Armrest=[&](int K){return V(X,21.-45.*K/8.,42.+23.*FMath::Sin(K*.25));};
                Rod(Forged,Armrest(J),Armrest(J+1),2.5,6);
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
        static constexpr int16 H[15][12]={
        {2900,2978,3090,3174,3181,3169,3160,3164,3164,3162,3171,3252},
        {2909,3008,3111,3180,3195,3188,3188,3179,3178,3177,3187,3270},
        {2930,3027,3124,3194,3209,3197,3187,3192,3189,3191,3213,3299},
        {2952,3047,3152,3236,3219,3205,3204,3205,3204,3206,3235,3327},
        {2982,3078,3178,3233,3227,3212,3216,3221,3222,3220,3261,3368},
        {3007,3109,3208,3247,3243,3221,3234,3236,3238,3237,3293,3405},
        {3043,3154,3231,3259,3257,3239,3249,3248,3247,3252,3334,3434},
        {3066,3178,3293,3273,3269,3257,3260,3263,3263,3273,3359,3465},
        {3100,3201,3285,3291,3279,3270,3270,3282,3280,3301,3389,3502},
        {3134,3235,3303,3302,3291,3287,3286,3290,3293,3320,3415,3530},
        {3172,3261,3319,3312,3297,3295,3302,3307,3305,3347,3447,3565},
        {3206,3305,3332,3327,3316,3313,3319,3312,3323,3373,3474,3594},
        {3241,3340,3348,3335,3333,3323,3330,3334,3336,3393,3503,3628},
        {3289,3358,3365,3348,3332,3339,3344,3349,3358,3432,3535,3672},
        {3316,3369,3372,3361,3353,3351,3357,3364,3384,3465,3587,3703},
        };
        // Clip both halves along the actual southwest/northeast diagonal.
        // No second collision mesh or level slab bridging the incline.
        auto Vertex=[](int I,int J){return V(59800+200*I,-3400+200*J,H[J][I]);};
        auto Strip=[&](V A,V B,V C,double L,double R,int Mat,double Rise){
            V Ring[7]={A,B,C};
            int Size=3;
            for(double Side:{1.,-1.}){
                auto Gap=[&](V P){return Side*(P.X+.25*P.Y-59840.-(Side>0?L:R));};
                V Temp[7]; int Used=0;
                for(int K=0;K<Size;++K){
                    const V P=Ring[K],Q=Ring[(K+1)%Size];
                    const double DP=Gap(P),DQ=Gap(Q);
                    if(DP>=0.)Temp[Used++]=P;
                    if(DP*DQ<0.)Temp[Used++]=FMath::Lerp(P,Q,DP/(DP-DQ));
                }
                if(Used<3)return;
                Size=Used;
                for(int K=0;K<Size;++K)Ring[K]=Temp[K];
            }
            const V Up(0,0,Rise);
            for(int K=1;K<Size-1;++K)
                Face(Mat,Ring[0]+Up,Ring[K]+Up,(Ring[K]+Ring[K+1])*.5+Up,Ring[K+1]+Up,V::UpVector);
        };
        for(int J=0;J<14;++J)for(int I=0;I<11;++I){
            const V A=Vertex(I,J),B=Vertex(I+1,J),C=Vertex(I,J+1),D=Vertex(I+1,J+1);
            auto Band=[&](double L,double R,int Mat,double Rise){
                Strip(A,B,C,L,R,Mat,Rise);Strip(D,C,B,L,R,Mat,Rise);
            };
            Band(149,410,Asphalt,.86);
            Band(410,431,Grey,1.8);
            Band(431,448,Concrete,.72);
            Band(448,1119,Asphalt,.55);
            if(J==6 || J==7)Band(-6,149,Cap,.87);
        }
        auto Ground=[](double D,double Y){
            const double X=59840.+D-.25*Y;
            const int I=FMath::Clamp(int((X-59800.)/200.),0,10);
            const int J=FMath::Clamp(int((Y+3400.)/200.),0,13);
            const double S=(X-59800.)/200.-I,T=(Y+3400.)/200.-J;
            const double Z=S+T<=1.?H[J][I]*(1.-S-T)+H[J][I+1]*S+H[J+1][I]*T:
                H[J+1][I+1]*(S+T-1.)+H[J+1][I]*(1.-S)+H[J][I+1]*(1.-T);
            return V(X,Y,Z);
        };
        FRandomStream Foliage(19482);
        // Two surveyed crowns already spawn in the canopy pass. Keep the
        // steel tree grates and leaf drift centred on the existing trunks.
        for(double Y:{-3000.,-1200.}){
            const double Offset=Y< -2000.?410.:460.;
            auto RingPoint=[&](int I,double R,double Rise){
                const double A=I*PI/12.;
                const double D=R*FMath::Cos(A),L=R*FMath::Sin(A);
                return Ground(Offset+D+.25*L,Y+L)+V(0,0,Rise);
            };
            for(int I=0;I<24;++I){
                Face(Oak,RingPoint(I,3,2.1),RingPoint(I,42,2.1),
                     RingPoint(I+1,42,2.1),RingPoint(I+1,3,2.1),V::UpVector);
                Face(Graphite,RingPoint(I,42,2.4),RingPoint(I,67,2.4),
                     RingPoint(I+1,67,2.4),RingPoint(I+1,42,2.4),V::UpVector);
                Rod(Forged,RingPoint(I,43,2.5),RingPoint(I,66,2.5),1.6,5);
                Rod(Lead,RingPoint(I,67,2.6),RingPoint(I+1,67,2.6),1.5,5);
            }
        }
        for(int K=0;K<117;++K){
            const double Y=Foliage.FRandRange(-3340.f,-660.f);
            const V P=Ground(Foliage.FRandRange(-102.f,-17.f),Y);
            for(int J=0;J<4;++J){
                const double A=J*1.57+K*.71;
                const V Bend(14.*FMath::Cos(A),14.*FMath::Sin(A),Foliage.FRandRange(17.f,46.f));
                const V Side(-Bend.Y*.18,Bend.X*.18,0);
                Face((K+J)%3?Thyme:Myrtle,P-Side-V(0,0,5),P+Side-V(0,0,5),
                    P+Bend+Side*.1,P+Bend-Side*.1,V::UpVector);
            }
        }
        for(int I=0;I<103;++I){
            const V P=Ground(Foliage.FRandRange(5.f,144.f),Foliage.FRandRange(-2193.f,-1807.f))+V(0,0,1.4);
            const V D(2.*FMath::Cos(.83*I),2.*FMath::Sin(.83*I),0),E(-D.Y,D.X,0);
            Face(I%3?Grey:Oak,P-D,P+E,P+D,P-E,V::UpVector);
        }
        for(double Y=-3330.;Y<-630.;Y+=105.)
            if(FMath::Abs(Y+3000.)>72. && FMath::Abs(Y+1200.)>72.)
                Rod(Lead,Ground(411,Y)+V(0,0,1.8),Ground(430,Y)+V(0,0,1.8),.7,4);
        // Blue parking marker on a slender post, outboard of the path.
        const V SignBase=Ground(404,-890);
        Frame(SignBase,SignBase+V(4,1,0));
        Rod(Zinc,V(0,0,-12),V(0,0,263),3.,8);
        Box(Alloy,-23,23,3,5,210,269);
        Box(SbbBlue,-21,21,5,6,212,267);
        Box(Canvas,-10,-5,6,6.5,224,255);
        Box(Canvas,-5,8,6,6.5,250,255);
        Box(Canvas,5,10,6,6.5,239,252);
        Box(Canvas,-5,8,6,6.5,237,242);
    }
    Origin=Saved;Along=U0;Out=N0;Span=Len0;
}
