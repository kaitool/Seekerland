// Marktgasse side. Keep the clock casing clear of the two adjoining roofs
// and leave the surveyed passage and its existing collision untouched.
    void ZytWest(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-31046.5,-15320.5,0),V(-31042,-14614,0));
        auto Rim=[](int K,double R,double D){
            const double A=UE_PI*K/18.;
            return V((129.+R)*FMath::Cos(A),D,4448.+(120.+R)*FMath::Sin(A));
        };
        for(int J=0;J<18;++J){
            const double W=(J==8 || J==9)?36.:27.,D=14.+(J%2)*2.;
            const V A=Rim(J,0,D),B=Rim(J+1,0,D),C=Rim(J+1,W,D),E=Rim(J,W,D);
            Face(J%2?Cap:PaleStone,A,B,C,E,V::RightVector);
            Face(Grey,A,Rim(J,0,1.),Rim(J+1,0,1.),B,V(0,0,4448.)-(A+B)*.5);
            Face(WarmAshlar,B,C,Rim(J+1,W,1.),Rim(J+1,0,1.),B-A);
        }
        for(double S:{-1.,1.}){
            const double U=153.*S;
            Box(PaleStone,U-23,U+23,1,12,4020,4448);
            Box(CutStone,U-25,U+25,1,19,4020,4097);
            Box(Cap,U-25,U+25,2,21,4428,4448);
            for(int J=0;J<7;++J)Box(J%3?Cap:PaleStone,U-21,U+21,12,15,4100.+46.*J,4144.+46.*J);
        }
        Box(Cap,-173,173,2,23,4605,4621);
        PlasterSkin(AgedLime,-432,432,3.5,5140,6308,5140);
        for(double S:{-1.,1.})for(int I=0;I<14;++I){
            const double Z=5140.+83.*I,U=393.*S;
            Box(I%3?PaleStone:Cap,U-38,U+38,1,10.+(I%2)*4.,Z,Z+80.);
        }
        Box(Cap,-432,432,2,22,5121,5140);
        Box(PaleStone,-432,432,1,29,6308,6331);
        Box(Lead,-435,435,1,38,6331,6338);
        constexpr double H=5734.;
        auto Rad=[](double A,double R,double Y){return V(R*FMath::Sin(A),Y,H+R*FMath::Cos(A));};
        auto Ring=[&](int M,double Inner,double Outer,double Y){
            for(int K=0;K<60;++K){
                const double A=UE_PI*K/30.,B=UE_PI*(K+1)/30.;
                Face(M,Rad(A,Inner,Y),Rad(A,Outer,Y),Rad(B,Outer,Y),Rad(B,Inner,Y),V::RightVector);
            }
        };
        // Recessed centre and dark chapter ring, with a projecting bronze rim.
        Ring(Brass,363,369,15); Ring(Recess,288,363,15); Ring(Brass,282,288,15);
        Ring(Bronze,278,282,15); Ring(WarmAshlar,58,278,15); Ring(Bronze,1,58,15);
        for(int J=0;J<60;++J){
            const double A=UE_PI*J/30.,B=UE_PI*(J+1)/30.;
            Face(Bronze,Rad(A,369,4),Rad(A,369,15),Rad(B,369,15),Rad(B,369,4),Rad(A,369,0)-V(0,0,H));
            const double W=J%5?.003:.009;
            const double R=J%5?270.:253.;
            Face(Bronze,Rad(A-W,278,16),Rad(A+W,278,16),Rad(A+W,R,16),Rad(A-W,R,16),V::RightVector);
            if(J%5==0){
                const V Stud=Rad(A+UE_PI/12.,329.,16);
                Rod(Brass,Stud,Stud+V(0,2,0),4.5,14);
            }
        }
        ClockNumerals(H,302,16,35);
        constexpr double Angle=(2.*UE_PI+4.87)/12.;
        Rod(Brass,Rad(Angle,-54,19),Rad(Angle,-236,19),3.2,6);
        for(double R:{0.,212.}){
            const V C=Rad(Angle,R,23);
            for(int K=0;K<16;++K){
                const double A=K*UE_PI/8.;
                const V U(FMath::Sin(A),0,FMath::Cos(A)),T(U.Z,0,-U.X);
                Face(Brass,C+U*9.-T*6.,C+U*9.+T*6.,C+U*(K%2?32.:49.)+T*.5,C+U*(K%2?32.:49.)-T*.5,V::RightVector);
            }
            Rod(Brass,C,C+V(0,3,0),19.,20);
        }
        const V Moon=Rad(Angle,-236,22);
        Rod(Brass,Moon,Moon+V(0,2,0),31.,28);
        Rod(Bronze,Moon+V(7,2,8),Moon+V(7,3,8),23.,24);
    }
