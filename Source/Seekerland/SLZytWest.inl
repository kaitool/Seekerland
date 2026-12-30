// Marktgasse side. Keep the clock casing clear of the two adjoining roofs
// and leave the surveyed passage and its existing collision untouched.
    void ZytWest(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-31046.5,-15320.5,0),V(-31042,-14614,0));
        // Measured paving at the north/south feet of the vault every 69 cm.
        // Values run eastward from the portal, in mm above the 40 m datum.
        constexpr int16 Paving[4][21]={
            {542,540,526,513,491,484,477,475,478,481,485,488,491,498,502,505,506,510,513,501,491},
            {540,541,536,522,493,473,466,463,465,469,472,475,478,492,495,499,497,500,503,489,478},
            {553,544,553,563,566,562,558,558,554,551,551,555,558,561,565,568,571,574,578,564,543},
            {558,557,567,577,580,577,573,569,566,562,563,566,569,572,576,579,582,586,589,570,549}
        };
        for(int Bank=0;Bank<2;++Bank){
            const double S=Bank?1.:-1.;
            for(int J=0;J<20;++J){
                auto AtEdge=[&](double Across,double T,double WearDepth){
                    auto Level=[&](int N){
                        const auto& Row=Paving[Bank*2+N];
                        return FMath::Lerp(double(Row[J]),double(Row[J+1]),T);
                    };
                    const double H0=4000.+.1*FMath::Lerp(Level(0),Level(1),Across);
                    return V(S*(94.+32.*Across),-69.*(J+T),H0+WearDepth);
                };
                auto Setts=[&](int Material,double U,double W,double A,double B,double Z){
                    Face(Material,AtEdge(U,A,Z),AtEdge(W,A,Z),AtEdge(W,B,Z),AtEdge(U,B,Z),V::UpVector);
                };
                Setts(GraniteBase,.01,.19,.007,.993,1.32);
                Setts((J+Bank)%6?HonedLimestone:WarmAshlar,.21,1.,.007,.993,1.37);
                // Shadowed shoe course with a pitched upper return.
                const double Back=-69.*(J+1),Front=-69.*J;
                auto Jamb=[&](int Mat,double D,double A,double B,double Z,double H){
                    Face(Mat,V(D*S,A,Z),V(D*S,B,Z),V(D*S,B,H),V(D*S,A,H),V(-S,0,0));
                };
                Jamb(GraniteBase,124.4,Back+.44,Front-.44,4020,4119);
                Face(CutStone,V(124.4*S,Back,4119),V(124.4*S,Front,4119),
                     V(127.5*S,Front,4125),V(127.5*S,Back,4125),V(-S,0,1));
                // Offset the joints every second course. Match the vault's existing ribs.
                constexpr double Lift[]={4122.,4179.,4239.,4295.,4352.,4412.,4446.};
                for(int K=0;K<6;++K){
                    const double D=126.1+.17*((J+K*2)%4);
                    const double Shift=K%2?33.:0.;
                    const double L=J==19?Back:Back-Shift;
                    const double R=J==0?Front:Front-Shift;
                    Jamb((J+3*K+Bank)%9?WarmAshlar:HonedLimestone,D,L+.4,R-.4,Lift[K]+.5,Lift[K+1]-.5);
                }
            }
        }
        auto Rim=[](double K,double R,double D){
            const double A=UE_PI*K/18.;
            return V((129.+R)*FMath::Cos(A),D,4448.+(120.+R)*FMath::Sin(A));
        };
        for(int J=0;J<18;++J){
            const double W=(J==8 || J==9)?36.:27.,D=14.+(J%2)*2.;
            const V A=Rim(J,0,D),B=Rim(J+1,0,D),C=Rim(J+1,W,D),E=Rim(J,W,D);
            Face((J==8 || J==9)?WarmAshlar:J%3?HonedLimestone:CutStone,A,B,C,E,V::RightVector);
            const double Outer=W-2.;
            Face(CutStone,Rim(J+.05,Outer,D+.62),Rim(J+.95,Outer,D+.62),
                 Rim(J+.95,W,D+.62),Rim(J+.05,W,D+.62),V::RightVector);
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
        Box(HonedLimestone,-172,172,2,16,4621,4631);
        // Narrow field above the arch. Adjacent roof meets this wall at Z=4891.
        for(int K=0;K<5;++K){
            const double Z=4631.+K*48.;
            for(int I=0;I<4;++I){
                const double A=I==0?-173.:-173.+86.5*I-(K%2)*26.;
                const double B=I==3?173.:-173.+86.5*(I+1)-(K%2)*26.;
                const double D=4.+(I*2+K)%3;
                Face((I+2*K)%6?WarmAshlar:HonedLimestone,V(A+.5,D,Z+.5),V(B-.5,D,Z+.5),
                     V(B-.5,D,Z+47.5),V(A+.5,D,Z+47.5),V::RightVector);
            }
        }
        PlasterSkin(AgedLime,-432,432,3.5,5140,6308,5140);
        for(double S:{-1.,1.})for(int I=0;I<14;++I){
            const double Z=5140.+83.*I,U=393.*S;
            Box(I%3?PaleStone:Cap,U-38,U+38,1,10.+(I%2)*4.,Z,Z+80.);
        }
        Box(Cap,-432,432,2,22,5121,5140);
        Box(PaleStone,-432,432,1,29,6308,6331);
        Box(Lead,-435,435,1,38,6331,6338);
        // Deep slotted frieze just under the drip edge, and stepped corner corbels.
        Box(Graphite,-396,396,4,14,6236,6295);
        for(int K=-41;K<=41;++K){
            const double U=8.35*K;
            Box(HonedLimestone,U-2.2,U+2.2,13,18,6237,6295);
        }
        for(double S:{-1.,1.}){
            const double X=S*391.;
            Box(CutStone,X-38,X+38,13,21,6218,6240);
            Box(WarmAshlar,X-42,X+42,12,27,6240,6290);
            Box(HonedLimestone,X-44,X+44,13,33,6290,6308);
            for(double Y:{-25.,25.})Box(HonedLimestone,X+Y-4,X+Y+4,25,30,6244,6286);
        }
        Box(HonedLimestone,-353,353,5,17,6228,6237);
        Box(CutStone,-354,354,9,24,6295,6308);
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
        // Ochre circles on the western face. Gilt hands sit in front of the painted rings.
        Ring(Bronze,269.,274.,15.6);
        Ring(HonedLimestone,174.,181.,15.6);
        Ring(Brass,63.,67.,15.7);
        Ring(CutStone,53.,58.,15.7);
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
        // A slender open counterpoise on the long hand. Keep the dial's static time.
        constexpr double LongHand=4.87;
        const V Tangent(FMath::Cos(LongHand),0,-FMath::Sin(LongHand));
        const V Counter=Rad(LongHand,-96.,21.);
        for(double S:{-1.,1.}){
            const V Shoulder=Counter+Tangent*(S*11.);
            Rod(Brass,Rad(LongHand,-49.,21.),Shoulder,1.7,6);
            Rod(Brass,Shoulder,Rad(LongHand,-137.,21.),1.7,6);
        }
        constexpr double Angle=(2.*UE_PI+4.87)/12.;
        Rod(Brass,Rad(Angle,-54,19),Rad(Angle,-262,19),3.2,6);
        for(double R:{0.,212.}){
            const V C=Rad(Angle,R,23);
            for(int K=0;K<16;++K){
                const double A=K*UE_PI/8.;
                const V U(FMath::Sin(A),0,FMath::Cos(A)),T(U.Z,0,-U.X);
                Face(Brass,C+U*9.-T*6.,C+U*9.+T*6.,C+U*(K%2?32.:49.)+T*.5,C+U*(K%2?32.:49.)-T*.5,V::RightVector);
            }
            Rod(Brass,C,C+V(0,3,0),19.,20);
            Rod(Bronze,C+V(0,3,0),C+V(0,5,0),13.5,20);
            Rod(Brass,C+V(0,5,0),C+V(0,7,0),11.,20);
        }
        const V Moon=Rad(Angle,-236,22);
        // Leave the crescent open. The dial shows through between the tips.
        auto Horn=[&](int J,double Radius){
            const double A=J*UE_PI/24.;
            return Moon+V(Radius*FMath::Cos(A),0,-Radius*FMath::Sin(A));
        };
        for(int K=0;K<24;++K){
            const V A=Horn(K,33.),B=Horn(K+1,33.);
            const V C=Horn(K+1,32.-14.*FMath::Sin((K+1)*UE_PI/24.));
            const V D=Horn(K,32.-14.*FMath::Sin(K*UE_PI/24.));
            Face(Brass,A,B,C,D,V::RightVector);
            Face(Bronze,A,B,B-V(0,3,0),A-V(0,3,0),(A+B)*.5-Moon);
            Face(Brass,C,D,D-V(0,3,0),C-V(0,3,0),Moon-(C+D)*.5);
        }
    }
