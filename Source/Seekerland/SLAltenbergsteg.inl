    // Altenbergsteg. Axis and camber fitted to swissSURFACE3D 2023, tile 2600-1199.
    // Deck and uphill aprons share their edges, including on headless servers.
    void Altenbergsteg()
    {
        Frame(V(-25766,-37613,0),V(-23700,-42925,0));
        const V O=Origin,U=Along,D=Out,Up=V::UpVector;
        const double L=Span;
        auto H=[&](double X){const double T=X/L;return -60.-3.*T+108.*T*(1.-T);};
        auto P=[&](double X,double Y,double Z){return V(X,Y,H(X)+Z);};
        constexpr int N=28;
        const double Step=L/N;
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        for(int I=0;I<N;++I){
            const double A=Step*I,B=Step*(I+1);
            Face(Slate,P(A,-111,0),P(B,-111,0),P(B,111,0),P(A,111,0),Up);
            if(!Show)continue;
            Face(BridgeSteel,P(A,-111,-9),P(B,-111,-9),P(B,111,-9),P(A,111,-9),-Up);
            Rod(BridgeSteel,P(A,-124,-11),P(A,124,-11),7.,4);
            // Narrow, irregular joints expose the dark bed, never a collision gap.
            for(int J=0;J<10;++J){
                const int K=I*10+J;
                const double X=A+J*Step*.1,R=X+Step*.1-(K%13?.51:1.27);
                const double Z=.62+.07*(K%5);
                const int Id=(K*11)%19<3?Lamella:WalnutSeat;
                FBatch& F=Parts[Id];
                const int Base=F.UV.Num();
                Face(Id,P(X,-108,Z),P(R,-108,Z),P(R,108,Z),P(X,108,Z),Up);
                for(int Q=Base;Q<F.UV.Num();++Q){
                    FVector2D& T=F.UV[Q];
                    T=FVector2D(T.Y*.64+.17*(K%11),T.X+.23*(K%7));
                    F.T[Q]=FProcMeshTangent(D,true);
                }
                for(double S:{-1.,1.}){
                    const V C=P((X+R)*.5,S*87,Z+.1),E(1.2,0,0),G(0,1.2,0);
                    Face(K%8?Graphite:Zinc,C-E,C-G,C+E,C+G,Up);
                }
            }
        }
        // A 27 cm rise at midspan. Tilt four side colliders per bank with the timber.
        for(double S:{-1.,1.})for(int I=0;I<4;++I){
            const V A=P(L*I*.25,S*110,53),B=P(L*(I+1)*.25,S*110,53),C=(A+B)*.5;
            Block(C.X,C.Y,C.Z,(B-A).Size()*.5+.5,5,59,B-A);
        }
        for(double S:{-1.,1.}){
            const double X=S<0.?0.:L,Z=H(X),T=X+S*(S<0.?270.:210.);
            const double E=S<0.?-31.:-61.5;
            const V A(X,-111,Z),B(X,111,Z),C(T,149,E),F(T,-149,E);
            Face(Stone,A,B,C,F,Up);
            Face(Stone,C,F,F-Up*55,C-Up*55,V(S,0,0));
            Face(Stone,A,F,F-Up*160,A-Up*160,-V::RightVector);
            Face(Stone,B,C,C-Up*160,B-Up*160,V::RightVector);
            Box(Stone,X-34,X+34,-151,151,-490,Z-10);
            for(double Y:{-124.,124.}){
                Block(X,Y,Z+191,16,16,199);
                const V SpanDir(T-X,.15*Y,E-Z);
                Block((T+X)*.5,Y*1.075,(Z+E)*.5+48,SpanDir.Size()*.5,7,56,SpanDir);
            }
            Block(X,0,Z+357,9,132,16);
            if(!Show)continue;
            Face(GraniteBase,A+Up*.4,B+Up*.4,C+Up*.4,F+Up*.4,Up);
            for(int J=1;J<5;++J){
                const V W=FMath::Lerp(A,F,J*.2),Q=FMath::Lerp(B,C,J*.2);
                Rod(Graphite,W,Q,.72,4);
            }
            Box(BridgeSteel,X-8,X+8,-131,131,Z+342,Z+371);
            for(double H0:{341.,371.})Box(Zinc,X-11,X+11,-143,143,Z+H0,Z+H0+3);
            for(double Y:{-124.,124.}){
                Box(BridgeSteel,X-12,X+12,Y-10,Y+10,Z,Z+387);
                for(double R:{-11.,11.})Box(Zinc,X+R-1,X+R+1,Y-13,Y+13,Z,Z+386);
                Box(GraniteBase,X-20,X+20,Y-19,Y+19,Z-13,Z+16);
                for(double K:{21.,306.,365.,387.})Box(BridgeSteel,X-16,X+16,Y-15,Y+15,Z+K-4,Z+K);
                Rod(BridgeSteel,V(X,Y,Z+306),V(X,Y*.58,Z+343),3.,6);
                Rod(Forged,V(X,Y-17,Z+390),V(X,Y+17,Z+390),11.,16);
                const V G(T,Y*1.15,E+5);
                Box(Zinc,T-14,T+14,G.Y-11,G.Y+11,E-12,E+17);
                for(double M:{-6.,0.,6.}){
                    const V R(0,M,0);
                    Rod(Zinc,V(X,Y,Z+401)+R,G+R,2.6,5);
                }
                Rod(BridgeSteel,G,G+Up*94,3.8,6);
                Rod(Zinc,V(X,Y,Z+102),G+Up*94,3.,6);
            }
        }
        // Slightly raked granite revetment on the east side of the northern approach.
        constexpr int Bank[11][5]={
            {-197,-143,-93,-64,-63},
            {-199,-170,-119,-74,-64},
            {-211,-180,-139,-80,-63},
            {-211,-198,-160,-90,-57},
            {-209,-190,-159,-109,-62},
            {-199,-165,-122,-87,-64},
            {-186,-147,-99,-69,-64},
            {-172,-134,-108,-68,-64},
            {-148,-99,-82,-66,-64},
            {-151,-97,-70,-65,-64},
            {-151,-103,-70,-65,-64}};
        auto Slab=[&](int I,int K){
            const double Y=170.+I*92.,X=5440.+Y*.172;
            return V(X+(5990.-X)*K*.25,Y,Bank[I][K]);
        };
        for(int I=0;I<10;++I)for(int J=0;J<4;++J){
            const V A=Slab(I,J),B=Slab(I+1,J),C=Slab(I+1,J+1),E=Slab(I,J+1);
            Face(Stone,A,B,C,E,Up);
            if(!J)Face(Stone,A,B,B-Up*75,A-Up*75,-V::ForwardVector);
            if(J==3)Face(Stone,C,E,E-Up*48,C-Up*48,V::ForwardVector);
            if(!I)Face(Stone,A,E,E-Up*75,A-Up*75,-V::RightVector);
            if(I==9)Face(Stone,B,C,C-Up*75,B-Up*75,V::RightVector);
            if(Show){
                const V W=Up*.49;
                Face((I+J)%8?GraniteBase:CutStone,A+W,B+W,C+W,E+W,Up);
                Rod(Graphite,A+W,B+W,.9,4);
                Rod(Graphite,A+W,E+W,.8,4);
            }
        }
        if(!Show){Frame(V::ZeroVector,V::ForwardVector);return;}
        for(double S:{-1.,1.}){
            const double Y=110.*S;
            auto Chain=[&](double X){
                const double T=X/L;
                return V(X,124.*S,H(X)+401.-1172.*T*(1.-T));
            };
            for(int I=0;I<N;++I){
                const double A=Step*I,B=Step*(I+1);
                const V R=Chain(A),Q=Chain(B);
                for(double M:{-6.,0.,6.}){
                    const V G(0,M,0);
                    Rod(BridgeSteel,R+G,Q+G,2.5,5);
                }
                if(I){
                    Rod(Zinc,R,P(A,S*121,-13),1.72,5);
                    Rod(Forged,R-V(0,11,0),R+V(0,11,0),5.2,8);
                    Rod(Zinc,P(A,Y,0),P(A,Y,104),2.3,5);
                }
                for(double K:{-7.,9.,96.,104.})Rod(K<0.?BridgeSteel:Zinc,P(A,Y,K),P(B,Y,K),K<0.?8.:3.,5);
                for(int J=0;J<4;++J){
                    const double X=A+J*Step*.25;
                    // Two staggered rows of crossed flat bars, clipped at the end posts.
                    for(double Offset:{0.,.125}){
                        const double F=X+Offset*Step,T=F+Step*.25;
                        const double U0=FMath::Min(T,L);
                        const double Frac=(U0-F)/(T-F);
                        for(double Dir:{-1.,1.}){
                            const double Y0=Y+Dir*S*1.14;
                            const V M=P(F,Y0,52.+43.*Dir);
                            const V W=P(U0,Y0,52.+(1.-2.*Frac)*43.*Dir);
                            const V G(1.45,0,0);
                            for(double Side:{-1.,1.})Face(Zinc,M-G,W-G,W+G,M+G,V(0,Side,0));
                        }
                    }
                    Rod(BridgeSteel,P(X,Y-4,96),P(X,Y+4,96),1.65,4);
                }
            }
        }
        // Black/yellow bands and a hanging lantern on the west midspan post.
        const V M=P(L*.5,-116,0);
        Rod(BridgeSteel,M-Up*14,M+Up*295,4.7,8);
        for(int I=0;I<8;++I)Rod(I%2?Graphite:TrafficYellow,M+Up*(117+I*9),M+Up*(126+I*9),5.05,8);
        auto Curve=[&](int J){
            const double T=PI*J/18.;
            return M+V(0,58.-58.*FMath::Cos(T),295.+58.*FMath::Sin(T));
        };
        for(int J=0;J<18;++J)Rod(Forged,Curve(J),Curve(J+1),3.,6);
        const V C=Curve(18);
        Rod(Forged,C,C-Up*16,3.,6);
        for(int I=0;I<6;++I){
            auto E=[](int K){return V(FMath::Cos(PI*K/3.),FMath::Sin(PI*K/3.),0);};
            const V A=E(I),B=E(I+1);
            auto Rim=[&](V D0,double W,double Z){return C+D0*W-Up*Z;};
            Face(Forged,Rim(A,4,13),Rim(B,4,13),Rim(B,25,25),Rim(A,25,25),A+B+Up);
            Face(Honey,Rim(A,21,25),Rim(B,21,25),Rim(B,14,57),Rim(A,14,57),A+B);
            Rod(Forged,Rim(A,21,25),Rim(A,14,57),1.3,5);
        }
        Rod(Forged,C-Up*57,C-Up*60,15.,18);
        Glow(C-Up*64,86.f,390.f,2660.f,2500.f);

        // North bank. Walkers approach from +X, with the path markers to their right.
        Rod(Zinc,V(5850,-179,-100),V(5850,-179,224),3.,7);
        Rod(RedMetal,V(5847,-179,65),V(5853,-179,65),27.,26);
        Rod(Chalk,V(5853,-179,65),V(5854,-179,65),20.4,26);
        for(int I=0;I<2;++I){
            const double Y=I?-193.:-164.,Z=171.+I*19;
            Box(TrafficYellow,5847,5854,Y-34,Y+34,Z,Z+15);
            const double S=I?-1.:1.;
            Face(TrafficYellow,V(5854,Y+34*S,Z),V(5854,Y+50*S,Z+7),V(5854,Y+50*S,Z+8),V(5854,Y+34*S,Z+15),V::ForwardVector);
        }
        for(int I=0;I<7;++I)
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),V(6018,288.+I*116,-81),26.+I%3*5,73.*I,112.);
        QuartierProp(TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01"),V(-565,-650,-6),1260,121,970);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(-460,560,-42),405,64,520);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(5840,-470,-178),302,203,352);

        // Weathering on eastern pier faces.
        for(double X:{0.,L})
            Patina(TEXT("WaterStain_03"),V(X,152,-166),62,161,2,.21);

        // Screen against the surveyed riverside wall. Hand-painted flowing bands.
        Frame(O+U*6418.3+D*907.2,O+U*6498.7+D*1279.4);
        Box(Concrete,0,Span,0,8,-121,43);
        Box(CutStone,-2,Span+2,0,13,43,52);
        for(double Z:{76.,141.})Box(WalnutSeat,0,Span,4,11,Z,Z+9);
        for(int I=0;I<31;++I){
            const double X=I*Span/31.;
            Box(I%6?Lamella:WalnutSeat,X,X+10,11,14,54,158.+I%3);
        }
        for(int J=0;J<3;++J){
            auto Wave=[&](double X){
                return V(X,8.7+J*.33,-34.+17.*J+17.*FMath::Sin(X*.062+J*.8)+6.*FMath::Cos(X*.13));
            };
            for(int I=0;I<60;++I){
                const V A=Wave(8.+I*6.),B=Wave(14.+I*6.);
                Face(J?J==1?Chalk:Copper:RailBlue,A,B,B+Up*7,A+Up*7,V::RightVector);
            }
        }
        Patina(TEXT("WaterStain_02"),V(72,9,2),108,84,2,.20);
        Patina(TEXT("WaterStain_01"),V(312,9,-8),99,96,2,.18);
        Frame(V::ZeroVector,V::ForwardVector);
    }
