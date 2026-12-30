// PROGR. The two diagonal wings and the raised middle bay follow the Bern survey.
// Court details are an original interpretation, without the December funfair.
    void ProgrHof(){
        Frame(V(-62034,-42246,0),V(-60645,-41075,0));
        // Leave both approaches to the courtyard free. Narrow footprints at the back of the benches.
        static const V Benches[]={{1450,350,3930},{-2432,643,3944},{-1170,1920,3926}};
        static const V Pots[]={{1180,257,3930},{-845,451,3940},{-1830,2840,3923},{1780,1536,3926}};
        for(const auto& P:Benches)Block(P.X,P.Y,P.Z+19,100,20,25);
        for(const auto& P:Pots)Block(P.X,P.Y,P.Z+23,42,42,31);
        Box(Stone,-1810,-1532,106,216,3985,4026);
        for(int J=0;J<4;++J)Box(Stone,-466,-206,12+J*38,50+J*38,3936,4019-J*13);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V F=V::RightVector;
        auto Flat=[&](int Id,double L,double R,double D,double Z,double T){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,T),V(L,D,T),F);
        };
        auto Window=[&](double X,double Y,double R,double Z,double Spring,double Rise,int Key,bool Door=false){
            const int Paint=Key%4==1?FactoryGlass:DeepGlass;
            Flat(Paint,X-R,X+R,Y+2,Z,Spring);
            for(double S:{-1.,1.}){
                const double U=X+S*(R+8.);
                Box(WarmAshlar,U-8,U+8,Y-2,Y+19,Z-7,Spring+1);
                Flat(Oak,U-10,U+10,Y+20,Z,Spring);
                Flat(Cap,U-6,U+6,Y+21,Z,Spring);
            }
            if(Rise>0.){
                const int CountArc=Rise>50.?14:8;
                auto AtArc=[&](int K,double A,double D){
                    const double T=2.*K/CountArc-1.;
                    return V(X+T*(R+A),Y+D,Spring+(Rise+A)*(Rise>50.?FMath::Sqrt(FMath::Max(0.,1.-T*T)):1.-T*T));
                };
                for(int K=0;K<CountArc;++K){
                    const V A=AtArc(K,0,2),B=AtArc(K+1,0,2);
                    Face(Paint,A,B,V(B.X,B.Y,Spring-.5),V(A.X,A.Y,Spring-.5),F);
                    Face(K%4?WarmAshlar:Grey,AtArc(K,0,19),AtArc(K+1,0,19),AtArc(K+1,19,19),AtArc(K,19,19),F);
                    Face(Cap,A,B,AtArc(K+1,0,19),AtArc(K,0,19),-V::UpVector);
                    Rod(Oak,AtArc(K,1,6),AtArc(K+1,1,6),3.1,4);
                }
                Box(WarmAshlar,X-11,X+11,Y,Y+25,Spring+Rise-5,Spring+Rise+29);
            }else{
                Box(WarmAshlar,X-R-22,X+R+22,Y-5,Y+24,Spring,Spring+19);
                Box(Cap,X-R-27,X+R+27,Y-2,Y+31,Spring+19,Spring+27);
            }
            Box(Cap,X-R-25,X+R+25,Y-1,Y+28,Z-13,Z);
            for(double Xbar:{X-R+3.,X,X+R-3.})Flat(Oak,Xbar-3,Xbar+3,Y+6,Z,Spring+(Xbar==X?Rise:0.));
            for(double T:{.33,.68,.99})Flat(Oak,X-R,X+R,Y+7,Z+T*(Spring-Z)-3,Z+T*(Spring-Z)+3);
            if(Door){
                for(double S:{-1.,1.}){
                    const double U=X+S*R*.5;
                    Box(Oak,U-R*.5+1,U+R*.5-1,Y+7,Y+14,Z,Z+260);
                    for(double H:{Z+16,Z+102}){
                        Flat(Bronze,U-R*.39,U+R*.39,Y+15,H,H+76);
                        Flat(Oak,U-R*.34,U+R*.34,Y+16,H+5,H+71);
                    }
                    Flat(Glass,U-R*.37,U+R*.37,Y+17,Z+189,Z+243);
                    Rod(Brass,V(X+S*13,Y+20,Z+89),V(X+S*13,Y+20,Z+139),2.4,6);
                }
            }
        };
        auto Skin=[&](double L,double R,double Y,int N,bool Hall,bool Wing){
            Box(AgedLime,L,R,Y-12,Y+1,3870,5718);
            Box(GraniteBase,L,R,Y-10,Y+6,3860,4022);
            for(int K=0;K<7;++K)Flat(Grey,L,R,Y+1.4,4026.+K*65,4029.+K*65);
            for(double H:{4430.,4890.,5318.,5696.}){
                Box(WarmAshlar,L-5,R+5,Y-15,Y+24,H-12,H+11);
                Box(Cap,L-9,R+9,Y-22,Y+34,H+11,H+23);
            }
            for(double X:{L+31,R-31})for(int K=0;K<25;++K)
                Box(K%5?WarmAshlar:Grey,X-31,X+31,Y-7,Y+21,3970+K*69,4037+K*69);
            for(int J=0;J<N;++J){
                const double X=L+(J+.5)*(R-L)/N;
                const bool Door=!Wing && ((Hall && J==2) || (!Hall && J==0));
                Window(X,Y+3,Hall?96:76,Door?(Hall?4027.:4020.):4074.,4336,32.,J,Door);
                if(Hall){
                    Window(X,Y+3,105,4509,5074,104,J+2);
                    for(double Q:{X-51.,X+51.})Flat(Oak,Q-3,Q+3,Y+10,4509,5138);
                    Box(Grey,X-120,X+120,Y+3,Y+17,5207,5267);
                    Flat(Lime,X-108,X+108,Y+18,5215,5256);
                }else{
                    Window(X,Y+3,69,4518,4799,0,J+2);
                    Window(X,Y+3,66,4961,5216,0,J+3);
                }
                Window(X,Y+3,59,5389,5607,0,J);
            }
            for(double U:{L+72,R-72}){
                Rod(Bronze,V(U,Y+32,3910),V(U,Y+32,5730),6.2,7);
                for(double H:{4033.,4380.,4800.,5139.,5512.})Box(Zinc,U-8,U+8,Y+21,Y+39,H,H+6);
            }
            Wear(V(L+111,Y+6,4086),true,119.);
        };
        Skin(-2788,-554,103,5,true,false);
        Skin(-502,1817,1,7,false,false);
        Letter(TEXT("PROGR"),V(-1671,156,5238),42,FColor(69,57,46));
        Letter(TEXT("OST"),V(-336,38,4284),16,FColor(222,208,162));
        for(const V& P:Benches){
            const double X=P.X,Y=P.Y,Z=P.Z;
            for(double S:{-1.,1.}){
                const double U=X+72*S;
                for(double D:{-16.,16.})Rod(Forged,V(U,Y+D,Z-13),V(U,Y+.8*D,Z+42),2.7,6);
                Rod(Forged,V(U,Y+22,Z+42),V(U,Y-22,Z+42),3.,6);
                Rod(Forged,V(U,Y-17,Z+39),V(U,Y-30,Z+88),2.5,6);
            }
            for(int J=0;J<4;++J)Box(RedCedar,X-102,X+102,Y-20+11*J,Y-11+11*J,Z+43,Z+47);
            for(int J=0;J<3;++J){
                Box(RedMetal,X-102,X+102,Y-27-J*2,Y-23-J*2,Z+56+11*J,Z+65+11*J);
                for(double U:{X-72,X+72})Rod(Zinc,V(U,Y-24-2*J,Z+61+11*J),V(U,Y-22-2*J,Z+61+11*J),1.1,6);
            }
        }
        for(const V& P:Pots){
            Rod(Concrete,P-V(0,0,14),P+V(0,0,56),55.,20);
            Rod(WornWood,P+V(0,0,56),P+V(0,0,57),49.,20);
        }
        Patina(TEXT("WaterStain_02"),V(-2715,124,4068),126,174,2,.30);
        Patina(TEXT("WaterStain_01"),V(1743,7,3989),115,116,2,.28);
        Patina(TEXT("FlyerTearTabs_01"),V(-168,3,4118),35,44,5,.83);
        Patina(TEXT("PosterTorn_03"),V(1082,3,4130),56,73,4,.64);
        Cycle(103,132,Graphite,3938,-4.);
        Cycle(422,113,Oxblood,3932,-2.);
        // Cable catenaries and pennants between the return walls. Avoid a component per flag.
        const int Swatches[]={Canvas,TrafficYellow,Chalk,Myrtle,Canvas,Oxblood,Chalk};
        for(int K=0;K<3;++K){
            auto Wire=[&](double T){
                return V(-3210.+112*K+(5330.+60*K)*T,761.+K*878.+T*(206.-92.*K),
                    4580.+K*31.-(95.+K*12.)*4.*T*(1.-T));
            };
            for(int J=0;J<36;++J){
                const double T=J/36.;
                Rod(Forged,Wire(T),Wire(T+1./36),1.2,4);
                const V A=Wire(T+.003),B=Wire(T+.016),M=(A+B)*.5+V(4,9.*FMath::Sin(J+K*2.),-65);
                for(double S:{-1.,1.})Face(Swatches[(J*5+K)%7],A,B,M,M+(A-B)*.013,F*S);
            }
        }
        // The two wing walls are not normal to the central one.
        const V EastA=At(V(1958,639,0)),EastB=At(V(2544,3008,0));
        const V WestA=At(V(-2823,3757,0)),WestB=At(V(-3326,25,0));
        Frame(EastA,EastB); Skin(0,Span,4,6,false,true);
        Frame(WestA,WestB); Skin(0,Span,3,9,false,true);
    }
