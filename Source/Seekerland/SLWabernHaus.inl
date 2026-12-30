    // Wabern, beside the Gurtenbahn pedestrian approach. The surveyed roof and
    // solid footprint stay intact. Local X follows the long uphill elevation.
    void WabernHaus()
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-38335,203620,0),V(-39107,204464,0));
        const V O=Origin,U=Along,D=Out,Up=V::UpVector;
        const double L=Span;
        auto Post=[&](double X,double A,double B){
            Box(Oxblood,X-6,X+6,4,13,A,B);
            Box(RedCedar,X-5,X+5,13,13.7,A+2,B-2);
            for(double Z:{A+7.,B-7.}){
                const V K(X,14,Z),W(1.4,0,0);
                Face(Graphite,K-W,K-Up*1.4,K+W,K+Up*1.4,V::RightVector);
            }
        };
        auto Tie=[&](double X,double T,double Y,double Z){
            const V A(X,9,T),B(Y,9,Z),W(6,0,0);
            Face(RedCedar,A-W,A+W,B+W,B-W,V::RightVector);
            for(double I:{.10,.90}){
                const V K=FMath::Lerp(A,B,I);
                Rod(Graphite,K,K+V(0,1.4,0),1.6,6);
            }
        };
        // The pale reveals, dark projecting sash and individual textured upper
        // lights remain separate even if the dirty-glass material is unavailable.
        auto Light=[&](double X,double Z,double W,double H,int Style){
            const bool High=Style>=4;
            const int Finish=High?Pine:Style%2?Oxblood:Chalk;
            const double A=X-W*.5,B=X+W*.5,T=Z+H;
            Box(WalnutSeat,A-6,B+6,5,15,Z-6,T+6);
            Box(Recess,A-1,B+1,15,16,Z-1,T+1);
            Box(Style%3?DeepGlass:FactoryGlass,A,B,16,17,Z,T);
            for(double K:{A,X,B})Box(Finish,K-2.45,K+2.45,17,22,Z,T);
            for(double K:{Z,T,T-H*.27})Box(Finish,A-3,B+3,17,22,K-2,K+2);
            for(int I=1;I<4;++I){
                const double K=Z+H*.1825*I;
                Box(Finish,A,B,17,18.9,K-.92,K+.92);
            }
            if(High){
                const int Hue[]={RailShade,Amber,CopperShade,Glass,RedCedar,Haze};
                for(int J=0;J<5;++J)for(int I=0;I<2;++I){
                    const double K=A+W*J*.2,S=T-H*(I+1)*.135;
                    Box(Hue[(J+3*I+Style)%6],K+1,K+W*.2-1,17.1,17.6,S+1,S+H*.135-1);
                }
                Box(Finish,A-1,B+1,17.6,19.7,T-H*.135-1,T-H*.135+1);
            }
            Box(PolishedSill,A-8,B+8,4,27,Z-9,Z-4);
            Box(Lead,A-8,B+8,26,27.5,Z-11,Z-8);
            for(double K:{A+9.,B-9.})Box(BridgeSteel,K-2,K+2,8,19,Z-18,Z-10);
        };
        // Sloping street side: cellar sills rise with the actual terrain.
        Box(PaintedPlaster,1,L-1,-1,5,6614,7124);
        Box(Concrete,1,L-1,5,7,6610,6681);
        for(double Z:{6681.,6866.,6972.,7110.})Box(Oxblood,0,L,5,11,Z,Z+11);
        for(double X:{6.,59.,196.,265.,355.,494.,568.,650.,784.,880.,955.,1084.,L-6.})
            Post(X,6681,7121);
        for(int I=0;I<4;++I)Light(126.+I*298.,6893,94,191,4+I);
        Light(128,6701,91,139,1);Light(320,6696,69,144,2);Light(439,6696,68,144,0);
        Light(713,6748,89,89,3);Light(1016,6800,78,41,1);
        Tie(204,6878,257,6969);Tie(783,6971,871,7108);Tie(954,6879,886,6971);
        Box(RedCedar,521,620,5,16,6660,6855);
        for(int J=0;J<5;++J)Box(WalnutSeat,527+18*J,543+18*J,16,17,6665,6848);
        Box(Glass,538,603,17,19,6770,6842);
        for(double X:{559.,582.})Box(Oxblood,X-1,X+1,19,21,6770,6842);
        Box(Brass,596,600,17,22,6737,6756);
        Rod(Brass,V(598,22,6750),V(585,24,6750),1.5,5);
        Patina(TEXT("WaterStain_03"),V(272,6,6757),110,159,2,.18);
        // Set all feet individually, keeping the rail inside the facade margin.
        auto Railing=[](double X){return V(X,50,6654.+.202*(X-570.));};
        for(int I=0;I<5;++I){
            const V A=Railing(570.+I*112.),B=Railing(682.+I*112.);
            for(double Z:{13.,95.})Rod(BridgeSteel,A+Up*Z,B+Up*Z,2.3,6);
            for(int J=0;J<7;++J){
                const V Q=FMath::Lerp(A,B,J/7.);
                Rod(Zinc,Q+Up*(J?13.:-7.),Q+Up*95,J?1.08:2.,5);
            }
        }
        Rod(BridgeSteel,Railing(1130)-Up*8,Railing(1130)+Up*95,2.,6);

        // Front eave from the two survey vertices at Z 7044. Tapered copper lip,
        // projecting rafter tails, shifted courses and one small gabled dormer.
        auto Eave=[](double X){return 122.37+.0141*X;};
        for(int I=0;I<18;++I){
            const double X=I*80.-98.;
            Rod(WalnutSeat,V(X,-2,7123.+X*.0104),V(X,Eave(X),7032),6.,4);
        }
        for(double Z:{7033.,7041.})Rod(Z>7040?Zinc:WalnutSeat,V(-118,121,Z),V(1276,141,Z),6.,7);
        for(double X:{29.,1111.}){
            Rod(Zinc,V(X,25,6636),V(X,25,7015),5.,8);
            Rod(Zinc,V(X,25,7015),V(X,Eave(X),7039),5.,8);
            for(double Z:{6827.,6988.})Rod(Graphite,V(X,25,Z-2),V(X,25,Z+2),6.,7);
        }
        auto Tile=[&](double X,double T){
            return V(X,Eave(X)-T*290.7,7048.2+214.9*T);
        };
        for(int J=0;J<15;++J)for(int I=0;I<64;++I){
            const double A=FMath::Max(-118.,-118.+22.*I-11.*(J%2));
            const double B=FMath::Min(1275.,-96.+22.*I-11.*(J%2));
            if(B<=A+.8)continue;
            const double K=J/15.,T=(J+1.)/15.;
            const V Lip=Up*(1.4+.2*((I+J)%3));
            Face((I*11+J*17)%41?Terracotta:Oxblood,Tile(A,K)+Lip,Tile(B-.48,K)+Lip,Tile(B-.48,T),Tile(A,T),Up);
        }
        Rod(Terracotta,V(-22,-363,7439),V(1111,-355,7439),7.,8);
        Box(RedCedar,499,645,-173,14,7122,7249);
        Face(WalnutSeat,V(499,14,7249),V(645,14,7249),V(573,14,7302),V(571,14,7302),V::RightVector);
        Box(DeepGlass,520,624,14,16,7138,7236);
        for(double X:{518.,545.,572.,599.,626.})Box(Chalk,X-1.7,X+1.7,16,20,7138,7236);
        for(double Z:{7138.,7186.,7236.})Box(Chalk,516,628,16,20,Z-2,Z+2);
        Box(Zinc,510,634,14,29,7132,7137);
        for(double S:{-1.,1.}){
            const double X=572.+S*91.;
            Face(Terracotta,V(572,36,7307),V(X,36,7242),V(X,-190,7242),V(572,-245,7307),Up);
            Rod(WalnutSeat,V(572,36,7303),V(X,36,7238),4.,4);
        }
        Rod(Zinc,V(572,39,7308),V(572,-245,7308),4.,6);

        // Northern gable under the clipped hip. Three bays on each full storey.
        Frame(O-D*678.,O);
        Box(PaintedPlaster,0,678,-1,5,6645,7131);
        Box(Concrete,0,678,4,8,6609,6683);
        Face(PaintedPlaster,V(0,5,7131),V(678,5,7131),V(509,5,7255),V(141,5,7255),V::RightVector);
        for(double H0:{6682.,6867.,6974.,7119.})Box(Oxblood,-4,682,5,12,H0,H0+12);
        for(double X:{5.,52.,177.,272.,397.,492.,617.,673.})Post(X,6682,7131);
        for(int I=0;I<3;++I){
            const double X=115.+220.*I;
            Light(X,6707,93,137,I+1);
            Light(X,6897,102,184,5+I);
            for(double K:{X-46.,X+46.}){
                Box(RedCedar,K-4,K+4,5,11,6850,6867);
                Box(RedCedar,K-4,K+4,5,11,7087,7119);
            }
        }
        for(double X:{223.,445.}){
            Post(X,6686,7251);
            Tie(X-39,6696,X-7,6812);Tie(X+39,6696,X+7,6812);
            Tie(X-38,7109,X-7,6988);Tie(X+38,7109,X+7,6988);
        }
        Box(Oxblood,139,509,5,13,7243,7255);
        Light(327,7145,88,82,0);
        for(double X:{152.,257.,394.,485.})Post(X,7132,7249);
        Tie(8,7133,158,7245);Tie(668,7133,492,7245);
        for(double X:{10.,669.}){
            Rod(Oxblood,V(X,11,7035),V(X,102,7121),6.,4);
            Rod(WalnutSeat,V(X,4,7123),V(X,108,7123),7.,4);
        }
        Rod(WalnutSeat,V(-258,105,7076),V(139,110,7252),7.,4);
        Rod(WalnutSeat,V(139,110,7252),V(508,115,7252),7.,4);
        Rod(WalnutSeat,V(508,115,7252),V(799,118,7037),7.,4);
        Rod(Terracotta,V(139,110,7259),V(315,22,7436),6.,7);
        Rod(Terracotta,V(509,115,7259),V(315,22,7436),6.,7);
        Patina(TEXT("WaterStain_01"),V(23,6,6837),65,191,2,.21);
        Patina(TEXT("WaterStain_02"),V(575,9,6681),147,68,2,.22);

        // A recessed service court separates the gable from the lower flat wing.
        Frame(O+U*381.3-D*678.1,O-D*677.4);
        Box(WornPlaster,0,381,0,6,6621,7189);
        for(double X:{9.,128.,254.,371.})Post(X,6657,7188);
        for(double Z:{6686.,6882.,7107.})Box(Oxblood,0,380,6,11,Z,Z+11);
        Light(193,6918,90,142,2);
        Box(Concrete,0,381,6,8,6620,6679);
        Patina(TEXT("WaterStain_03"),V(303,7,6777),134,166,2,.24);
        Frame(O+U*382.-D*929.3,O+U*381.-D*678.1);
        Box(PaintedPlaster,0,251,0,7,6602,7072);
        Box(GraniteBase,0,251,7,10,6602,6681);
        Box(Graphite,9,242,6,11,6658,6928);
        for(double X:{13.,238.})Box(Zinc,X-4,X+4,11,18,6657,6932);
        for(int I=0;I<24;++I){
            const double Z=6661.+10.85*I;
            Box(I%7?BridgeSteel:Lead,18,233,11,14,Z,Z+10.35);
            Box(Zinc,18,233,14,15,Z+9,Z+10);
        }
        Box(Lead,7,244,6,25,6922,6947);
        Box(Zinc,6,246,7,32,6947,6950);
        for(double X:{39.,208.})Box(Graphite,X,X+4,17,25,6915,6922);
        for(int I=0;I<11;++I)Box(Lead,48,200,7,11,6991.+I*4.,6993.+I*4.);
        Box(Graphite,113,137,14,18,6682,6688);
        for(int I=0;I<4;++I){
            const double X=29.+I*51.;
            Box(Graphite,X-2,X+42,14,17,6845,6872);
            Box(FactoryGlass,X,X+40,17,18,6847,6870);
        }
        Frame(O+U*389.1-D*1281.5,O+U*385.4-D*929.9);
        Box(WornPlaster,-3,Span+2,0,6,6621,7202);
        Box(Concrete,-3,Span+2,6,9,6617,6695);
        Box(Lead,-7,Span+4,0,19,7194,7209);
        Box(RedCedar,212,315,7,16,6653,6870);
        Box(WalnutSeat,218,309,16,18,6655,6863);
        Box(FactoryGlass,228,299,18,20,6780,6851);
        for(double K:{252.,275.})Box(Chalk,K-1,K+1,20,22,6780,6851);
        Rod(Brass,V(230,20,6763),V(245,20,6763),1.65,6);
        Box(Concrete,0,205,8,10,6695,6822);
        Light(105,6880,99,122,1);
        Light(260,6945,106,91,3);
        Rod(Zinc,V(16,15,6650),V(16,15,7197),5.,8);
        for(double Z:{6714.,6872.,7071.})Rod(Lead,V(16,15,Z),V(16,15,Z+4),6.,7);
        Patina(TEXT("WaterStain_03"),V(269,7,7129),128,127,2,.19);
        Frame(V::ZeroVector,V::ForwardVector);
    }
