// 2 m cross sections measured in the straight part of the Hirschengraben tram axis.
// Columns are the platform nose, rear edge and the taper into the existing footway.
    void HirschStop(){
        const auto& R=SLRegion::FGrid::TramRoute;
        const V Start(R[12].X,R[12].Y,0.),End(R[15].X,R[15].Y,0.);
        Frame(Start,End);
        const V TrackAxis=Along;
        const V HirschDeck[]={
            {4025.4,4026.6,4026.5},{4035.4,4034.4,4017.5},{4044.3,4042.3,4009.1},{4038.2,4036.2,4000.7},
            {4032.4,4030.4,3999.6},{4026.6,4024.6,3998.6},{4020.8,4018.8,3994.2},{4015.0,4013.0,3987.8},
            {4009.2,4007.2,3982.6},{4003.3,4001.3,3977.5},{3997.5,3995.5,3971.3},{3991.7,3989.7,3962.1},
            {3985.7,3983.7,3952.4},{3979.6,3977.6,3942.4},{3973.5,3971.5,3942.6},{3967.4,3965.4,3940.9},
            {3961.3,3959.3,3939.1},{3955.3,3953.3,3927.5},{3949.2,3947.2,3910.7},{3943.1,3941.1,3904.5},
            {3937.0,3935.0,3898.5},{3930.9,3928.9,3892.2},{3908.5,3906.3,3885.9},{3886.7,3883.3,3879.4}};
        constexpr double Doors[]={3408.,3819.,4484.,4895.,5560.,5971.,6636.};
        const bool Render=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        for(int J=1;J<int(UE_ARRAY_COUNT(HirschDeck));++J){
            const V H=HirschDeck[J-1],K=HirschDeck[J];
            const double A=2700.+200.*(J-1),B=A+200.;
            const V P(A,343.,H.X),Q(B,343.,K.X),L(A,546.,H.Y),M(B,546.,K.Y);
            Face(Slate,P,L,M,Q,V::UpVector);
            Face(Slate,L,V(A,750,H.Z),V(B,750,K.Z),M,V::UpVector);
            Face(Slate,P,Q,Q-V(0,0,46),P-V(0,0,46),-V::RightVector);
            if(!Render || J<=2 || J>21)continue;
            // Interpolate with the same diagonal as the collision surface.
            auto Point=[&](double X,double Y,double Lift){
                const double F=(X-A)/200.,G=(Y-343.)/203.;
                return V(X,Y,H.X+(K.Y-H.X)*FMath::Min(F,G)+(K.X-H.X)*FMath::Max(0.,F-G)+(H.Y-H.X)*FMath::Max(0.,G-F)+Lift);
            };
            auto Inlay=[&](int Mat,double X0,double X1,double Y0,double Y1,double Lift){
                X0=FMath::Max(A,X0); X1=FMath::Min(B,X1); if(X1<=X0)return;
                Face(Mat,Point(X0,Y0,Lift),Point(X0,Y1,Lift),Point(X1,Y1,Lift),Point(X1,Y0,Lift),V::UpVector);
            };
            Inlay(GraniteBase,A,B,343,378,.34);
            Inlay(Concrete,A,B,378,546,.34);
            Inlay(Recess,A,A+1.2,344,545,.61);
            for(double D:{385.,393.,401.})Inlay(Chalk,A,B,D,D+3.3,.71);
            for(double X:Doors)if(X+63.>A && X-63.<B){
                Inlay(Grey,X-63.,X+63.,411,475,.62);
                for(int N=-7;N<=7;++N)Inlay(Canvas,X+8.*N-1.7,X+8.*N+1.7,414,472,.95);
            }
        }
        const V HirschFlags[]={{730,-506,4107.0},{5210,635,3965.0}};
        for(const V& Anchor:HirschFlags){
            Frame(Start,End);
            const V Pole=At(Anchor),To=TrackAxis*(Anchor.Y<0.?1.:-1.);
            Frame(Pole,Pole+To);
            Block(0,0,112,7,7,127);
            Block(0,1,137,37,10,52);
            if(!Render)continue;
            Rod(Zinc,V(0,0,-28),V(0,0,345),5.2,12);
            Rod(Graphite,V(0,0,-9),V(0,0,14),9,12);
            Rod(Alloy,V(0,0,14),V(0,0,18),9.6,12);
            Box(PowderSteel,-128,128,-9,9,235,343);
            Box(Zinc,-130,130,-12,12,343,347);
            Box(PowderSteel,-36,36,-9,9,87,188);
            for(double Side:{1.,-1.}){
                Frame(Pole,Pole+To*Side);
                Box(RedMetal,-126,126,9,10,294,341);
                Box(Canvas,-126,126,9,10,237,294);
                Letter(TEXT("BERNMOBIL"),V(0,10.8,318),24,FColor::White);
                Letter(TEXT("Hirschengraben"),V(0,10.8,267),25,FColor(20,24,26));
                Box(Canvas,-33,33,9,10,90,185);
                Box(Vermilion,-32,32,10,10.6,174,185);
                for(int J=0;J<11;++J){
                    const double Z=168.-J*6.8;
                    Box(J%3?Grey:RailBlue,-28,-18,10,10.55,Z-2.,Z);
                    Box(Grey,-13,28-4*(J%4),10,10.55,Z-1.2,Z);
                }
                for(double X:{-33.,33.})for(double Z:{90.,185.})
                    Rod(Alloy,V(X,10.,Z),V(X,11.,Z),.95,6);
                Face(ShopPane,V(-33,11.4,90),V(33,11.4,90),V(33,11.4,185),V(-33,11.4,185),V::RightVector);
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
