    // Taubenstrasse 6. Romanesque revival facade and covered side lane.
    // The nave, porch roof and spire are surveyed. Keep all three roof silhouettes.
    void Dreifaltigkeit()
    {
        Frame(V(-93147,14802,0),V(-93944,13795,0));
        const V Up=V::UpVector,Fwd=V::RightVector;
        // The scan already contains the mound under the porch, rising 63 cm.
        // A narrow sill projects into the sloping pavement rather than flattening it.
        Box(Stone,-253,244,76,459,3658,3764);
        Box(Stone,-170,170,72,117,3763,4063);
        for(int I=0;I<3;++I)Box(Slate,-182,182,459+42*I,501+42*I,3660,3748-16*I);
        for(double S:{-1.,1.}){
            const double X=-5+211*S;
            Box(Stone,X-41,X+41,349,449,3764,3842);
            Rod(Stone,V(X,401,3841),V(X,401,4188),26.,16);
        }
        Arch(-5,441,4201,178,177,335,4405);
        // The left-hand opening leads downhill between the apse and the next building.
        Arch(-1505,21,4079,202,202,53,4367);
        Box(Stone,-1743,-1707,-38,21,3585,4367);
        Box(Stone,-1303,-1268,-38,21,3585,4367);
        Box(Stone,661,1060,118,348,3670,3741);
        Box(Stone,1342,1646,13,154,3684,3773);
        Block(824,226,3782,131,70,43);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }

        auto Panel=[&](int M,double A,double B,double D,double Z,double T){
            Face(M,V(A,D,Z),V(B,D,Z),V(B,D,T),V(A,D,T),Fwd);
        };
        auto Arc=[&](int M,double X,double D,double Z,double R,double W,bool Full=false,int Seg=12){
            auto P=[&](int J,double A){
                const double T=(Full?2.:1.)*PI*J/Seg;
                return V(X+A*FMath::Cos(T),D,Z+A*FMath::Sin(T));
            };
            for(int J=0;J<Seg;++J)Face(M,P(J,R),P(J+1,R),P(J+1,R+W),P(J,R+W),Fwd);
        };
        auto Lancet=[&](double X,double D,double B,double T,double R){
            Panel(DeepGlass,X-R,X+R,D,B,T);
            Arc(Recess,X,D+.25,T,.01,R);
            for(double S:{-1.,1.})Box(PaleStone,X+S*(R+4)-4,X+S*(R+4)+4,D-2,D+6,B,T);
            Arc(CutStone,X,D+6,T,R,9);
            Box(PolishedSill,X-R-14,X+R+14,D-5,D+11,B-10,B);
        };
        // Horizontal limestone courses follow the sloped shoulders and the central gable.
        auto Field=[&](double L,double R,double D,double A,double B,double Base){
            Face(OchreBrick,V(L,D,Base),V(R,D,Base),V(R,D,B),V(L,D,A),Fwd);
            for(double Z=3816;Z<FMath::Min(A,B)-14;Z+=81.)Panel(HonedLimestone,L,R,D+1,Z,Z+13);
            Box(GraniteBase,L,R,D-25,D+8,Base,3810);
            Box(CutStone,L,R,D-4,D+13,3804,3820);
            Rod(PaleStone,V(L,D+7,A),V(R,D+7,B),12.,6);
            const int N=FMath::RoundToInt32((R-L)/51.);
            for(int J=0;J<N;++J){
                const double T=(J+.5)/N,X=L+(R-L)*T,Z=A+(B-A)*T-51.;
                Arc(WarmAshlar,X,D+5,Z,.01,20.,false,6);
                Arc(PaleStone,X,D+7,Z,19.,6.,false,6);
                Panel(Cap,X-24,X-18,D+6,Z-19,Z+1);
            }
        };
        Field(-1269,-620,72,4686,4943,3612);
        Field(-620,0,108,5475,5784,3646);
        Field(0,620,108,5784,5475,3646);
        Field(620,1267,98,4936,4646,3655);
        for(double S:{-1.,1.}){
            for(int J=0;J<=3;++J){
                const double X=S*(623.+200.*J),H=4930.-J*88.,D=S<0.?80.:106.;
                Box(WarmAshlar,X-19,X+19,D-11,D+9,3813,H-17);
                if(J==3)continue;
                for(int K=0;K<2;++K){
                    const double Q=X+S*(61.+78.*K);
                    Arc(CutStone,Q,D+4,4030,34,6);
                    Panel(PaleStone,Q-37,Q-32,D+4,3820,4031);
                    Panel(PaleStone,Q+32,Q+37,D+4,3820,4031);
                }
            }
            for(double X:{S*392.,S*560.}){
                Box(CutStone,X-27,X+27,98,131,3787,5449);
                for(int J=0;J<19;++J)Panel(HonedLimestone,X-27,X+27,132,3820+81*J,3834+81*J);
                Box(PaleStone,X-38,X+38,101,141,5410,5441);
                Box(GraniteBase,X-41,X+41,98,138,3650,3821);
            }
            Patina(TEXT("WaterStain_01"),V(S*470,109,3905),90,172,2,.24f);
            Lancet(S*110,112,5491,5571,13);
        }
        Lancet(0,112,5450,5619,16);
        Box(PaleStone,-612,612,106,134,5363,5384);
        // Twelve-light rose. Each opening has a tapered tail and a rounded end.
        constexpr double H=4966.;
        Arc(CutStone,0,116,H,.01,295,true,60);
        Arc(GraniteBase,0,119,H,238,15,true,60);
        Arc(PolishedSill,0,121,H,252,13,true,60);
        Arc(PaleStone,0,124,H,280,13,true,60);
        Arc(DeepGlass,0,122,H,.01,48,true,32);
        Arc(HonedLimestone,0,126,H,49,12,true,36);
        for(int K=0;K<12;++K){
            const double T=K*PI/6.;
            const V R(FMath::Cos(T),0,FMath::Sin(T)),Side(-R.Z,0,R.X),Hub(0,120,H);
            auto Tip=[&](int I,double A){
                const double B=PI*I/10.;
                return Hub+R*(183.+A*FMath::Sin(B))+Side*(A*FMath::Cos(B));
            };
            Face(Recess,Hub+R*61.-Side*8.,Hub+R*61.+Side*8.,Tip(0,43),Tip(10,43),Fwd);
            for(int J=0;J<10;++J){
                Face(DeepGlass,Tip(J,43),Tip(J+1,43),Tip(J+1,.01),Tip(J,.01),Fwd);
                Face(HonedLimestone,Tip(J,43),Tip(J+1,43),Tip(J+1,49),Tip(J,49),Fwd);
            }
            for(double S:{-1.,1.})
                Rod(Cap,Hub+R*62.+Side*(S*10.),Hub+R*184.+Side*(S*45.),3.4,5);
            for(int J=0;J<6;++J){
                const double A=T+J*PI/36.;
                Arc(Recess,272*FMath::Cos(A),125,H+272*FMath::Sin(A),.01,5,true,6);
            }
        }
        // Sheltered dark oak portal. Alternating mouldings project towards the viewer.
        Box(GraniteBase,-252,244,99,459,3763,3765);
        for(int I=0;I<3;++I){
            const double Y=501.+42*I,Z=3748.-16*I;
            Box(PolishedSill,-182,182,Y-42,Y+1,Z-4,Z+.6);
        }
        Box(DeepGlass,-113,113,107,120,3765,4089);
        Arc(Recess,0,121,4089,.01,114);
        for(int I=0;I<6;++I){
            const double A=117.+I*12.,Y=129.+I*6.;
            Arc(I%2?HonedLimestone:WarmAshlar,0,Y,4089,A,13.,false,24);
            for(double S:{-1.,1.}){
                Rod(I%2?PaleStone:CutStone,V(A*S,Y,3765),V(A*S,Y,4089),7.,6);
                Box(Cap,S*A-8,S*A+8,Y-9,Y+10,4070,4090);
            }
        }
        for(double S:{-1.,1.}){
            const double X=55*S,P=211*S-5;
            Box(Oak,X-54,X+54,117,124,3765,4063);
            for(int I=0;I<3;++I){
                const double B=3782+I*92;
                Box(Bronze,X-44,X+44,124,128,B,B+79);
                Box(WalnutSeat,X-39,X+39,127,129,B+6,B+73);
            }
            Rod(Brass,V(14*S,133,3861),V(14*S,133,3906),2.6);
            Box(GraniteBase,P-42,P+42,346,451,3766,3845);
            Rod(HonedLimestone,V(P,401,3844),V(P,401,4182),27.,18);
            for(double Z:{3845.,3860.,4144.,4161.,4177.})
                Rod(CutStone,V(P,401,Z),V(P,401,Z+10),Z==4177.?47.:34.,16);
            for(int J=-2;J<=2;++J)
                Arc(PaleStone,P+J*14,444,4160,.01,6.,true,8);
            Box(PaleStone,P-47,P+47,347,450,4184,4204);
            Box(CutStone,P-40,P+40,99,350,4190,4404);
            Rod(PaleStone,V(P,443,4403),V(0,443,4550),12.,6);
        }
        Box(CutStone,-122,122,126,150,4061,4088);
        Arc(CutStone,-5,454,4201,179,12,false,24);
        Face(WarmAshlar,V(-260,444,4402),V(250,444,4402),V(.5,444,4569),V(-.5,444,4569),Fwd);
        for(int J=0;J<4;++J)Arc(Cap,27*FMath::Cos(J*PI*.5),447,4474+27*FMath::Sin(J*PI*.5),13,7,true,12);
        Arc(PaleStone,0,449,4474,.01,14,true,14);
        Box(Forged,-4,4,434,442,4562,4664);
        Box(Forged,-34,34,434,443,4630,4638);
        Glow(V(0,309,4176),185.f,417.f,2970.f,2650.f);
        // Preserve the side passage and return the soffit to the back of the connector.
        for(int J=0;J<16;++J){
            auto Q=[&](int I){double A=I*PI/16.;return V(-1505+202*FMath::Cos(A),-32,4079+202*FMath::Sin(A));};
            const V A=Q(J),B=Q(J+1),D(0,-610,0);
            Face(PaleStone,A,B,B+D,A+D,V(-1505,-32,4079)-A);
        }
        for(double X:{-1717.,-1293.}){
            Box(CutStone,X-13,X+13,-24,30,3610,4079);
            Box(Cap,X-21,X+21,-28,35,4045,4080);
        }
        Box(Forged,-1307,-1261,-421,-388,3913,3944);
        Box(LitShade,-1309,-1282,-418,-391,3918,3939);
        Glow(V(-1353,-402,3928),180.f,319.f,3050.f,2090.f);
        // Campanile paired reveals, three bell openings per exposed face.
        auto Bell=[&](double X,double D){
            Panel(OchreBrick,X-313,X+313,D,4650,6816);
            for(int J=0;J<26;++J)Panel(PaleStone,X-313,X+313,D+1,4658+81*J,4671+81*J);
            for(double S:{-1.,1.}){
                const double P=X+S*276.;
                Box(CutStone,P-28,P+28,D-9,D+10,4653,6795);
            }
            for(double Z:{4678.,5990.,6107.,6731.,6793.})
                Box(HonedLimestone,X-317,X+317,D-12,D+17,Z,Z+22);
            for(int J=-1;J<=1;++J){
                Lancet(X+J*158.,D+5,6202,6537,55);
                for(int K=0;K<3;++K)Panel(Bronze,X+J*158.-53,X+J*158.+53,D+7,6231+K*63,6239+K*63);
            }
            Lancet(X,D+5,5007,5167,16);
            Lancet(X,D+5,5648,5794,16);
        };
        Bell(1472,16);
        Panel(OchreBrick,1272,1744,18,3700,4660);
        Lancet(1492,29,3761,4101,120);
        Box(Oak,1377,1607,30,34,3761,4096);
        Box(Bronze,1490,1495,33,36,3762,4095);
        for(int I=0;I<4;++I)Arc(CutStone,1492,40+I,4101,129+I*11,9);
        Box(PowderSteel,1022,1132,111,123,3810,3950);
        Box(Canvas,1029,1126,123,124,3817,3927);
        Letter(TEXT("Dreifaltigkeit"),V(1077,125,3938),10.,FColor::White);
        Patina(TEXT("WaterStain_02"),V(-924,81,3743),281,130,2,.25f);
        Patina(TEXT("WaterStain_03"),V(1433,20,4450),193,308,2,.2f);
        Patina(TEXT("PosterTorn_03"),V(1077,125,3872),93,105,3,.63f);
        Box(Concrete,660,1061,117,349,3669,3741.6);
        for(int I=0;I<5;++I){
            const V P(676+I*71,319,3742.);
            Face(TrafficYellow,P,P+V(5,0,0),P+V(76,-151,0),P+V(71,-151,0),Up);
        }
        QuartierProp(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack.SM_Bike_Rack"),V(853,162,3742),78.,0.,279.);
        const V O=Origin,U=Along,D=Out;
        for(int J=0;J<2;++J){
            const V P=O+U*(722.+149.*J)+D*304.;
            Frame(P,P+U*71.-D*151.);
            Cycle(0,0,J?RailBlue:Pine,3742.);
        }
        Frame(O-D*321.,O-D*221.);
        Bell(0,-1145);
        Frame(O-D*321.,O-D*421.);
        Bell(0,1815);
        Frame(O+U*1472.,O+U*1372.);
        Bell(0,661);
        Frame(V::ZeroVector,V::ForwardVector);
    }
