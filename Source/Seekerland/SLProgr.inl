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
        // Turnhalle. Keep the historic facade visible through a narrow winter garden.
        // The east opening leads from the red landing to the covered tables.
        constexpr double Deck=4041.,Landing=4026.;
        Box(Slate,-2764,-1840,134,502,3902,Deck);
        Box(Stone,-1840,-1515,216,504,3902,Landing);
        for(int I=0;I<5;++I)
            Box(Stone,-1840,-1515,504.+45*I,549.+45*I,3902,Landing-16.*(I+1));
        Block(-2302,499,4165,460,4,128);
        Block(-2760,316,4165,4,180,128);
        for(double Y:{185.,451.})Block(-1845,Y,4165,4,50,128);
        // Narrow apron handrails occupy just the two outer strips.
        for(double X:{-1831.,-1524.}){
            for(int J=0;J<3;++J)Block(X,505.+J*108.,Landing+30.-J*35.,4,4,49);
        }
        struct FBistroSpot { double X,Y,Z,Yaw; };
        static constexpr FBistroSpot Cafe[]={
            {-2520,311,Deck,3},{-2125,316,Deck,-11},
            {-2280,975,3929,32},{-2500,1680,3927,-28},
            {-790,1520,3935,-18},{-1220,800,3931,9},{-1180,2640,3926,-5}};
        for(const auto& T:Cafe)
            Block(T.X,T.Y,T.Z+38.,90.,29.,40.,FRotator(0,T.Yaw,0).Vector());
        Block(-2600,2070,3954,125,35,30);
        Block(-460,1268,3971,36,116,32);
        // Pitch the roof away from the render and close its high side.
        Face(Slate,V(-2772,128,4361),V(-1833,128,4361),V(-1833,517,4311),V(-2772,517,4311),V::UpVector);
        Face(Slate,V(-2772,128,4356),V(-1833,128,4356),V(-1833,517,4306),V(-2772,517,4306),-V::UpVector);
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
        // White steel ribs, clear upper panels and a fluted solid kicking board.
        constexpr double Bay=924./11.;
        for(int I=0;I<=11;++I){
            const double X=-2764.+I*Bay;
            Box(Chalk,X-2,X+2,491,507,Deck-5,4313);
            Rod(Zinc,V(X,134,4361),V(X,517,4312),2.6,5);
            if(I==11)break;
            for(double Sign:{-1.,1.})
                Face(ShopPane,V(X,499,4116),V(X+Bay,499,4116),V(X+Bay,499,4307),V(X,499,4307),F*Sign);
            Box(I%3?Chalk:Linen,X,X+Bay,493,502,Deck,4116);
            for(int K=0;K<7;++K){
                const double D=X+6+K*12;
                Flat(Grey,D-1.1,D+1.1,503,Deck,4116);
            }
            // Timber skirt follows the slope to the rear of the bench.
            for(int J=0;J<6;++J)
                Box((I+J)%4?WornWood:Oak,X+.7,X+Bay-.7,502,506,3922+20.*J,3940.8+20.*J);
            if(I%2==1)Box(LitShade,X+16,X+68,414,443,4281,4284);
        }
        for(double Z:{4117.,4265.,4307.})Box(Chalk,-2767,-1837,491,506,Z-2,Z+2);
        for(double X:{-2764.,-1840.}){
            for(int I=0;I<5;++I){
                const double Y=134.+92*I,H=4360.-11.75*I;
                Box(Chalk,X-3,X+3,Y-3,Y+3,Deck,H);
                if(I==4)break;
                if(X<-2000. || I==0 || I==3){
                    Box(Chalk,X-2,X+2,Y,Y+92,Deck,4116);
                    for(double S:{-1.,1.})
                        Face(ShopPane,V(X,Y,4116),V(X,Y+92,4116),V(X,Y+92,H-12),V(X,Y,H),V(S,0,0));
                }
            }
        }
        // One opening at Y 226..410 on the east. Landing to deck rise is 15 cm.
        Box(Chalk,-1844,-1835,224,411,4284,4331);
        Box(Zinc,-2773,-1832,507,518,4299,4315);
        Rod(Forged,V(-2644,515,3934),V(-2644,515,4511),11,14);
        for(double Z:{4030.,4152.,4260.,4496.})Rod(Zinc,V(-2644,515,Z),V(-2644,515,Z+5),12.3,12);
        Rod(Forged,V(-2644,515,4512),V(-2644,515,4517),18,16);
        Box(Oxblood,-1824,-1517,139,163,4328,4388);
        Letter(TEXT("TURNHALLE"),V(-1671,165,4358),36,FColor(250,241,219));
        for(int I=0;I<5;++I){
            const double Y=504.+I*45,Z=Landing-16.*(I+1);
            Box(RedMetal,-1841,-1514,Y,Y+45,Z-4,Z+.55);
            Flat(Oxblood,-1840,-1515,Y+45.5,Z-17,Z-4);
            for(double U:{-1801.,-1729.,-1654.,-1582.})
                Box(Zinc,U,U+29.+I*3.,Y+43,Y+45,Z+.59,Z+.8);
        }
        for(double X:{-1831.,-1524.}){
            for(int J=0;J<3;++J)
                Rod(Forged,V(X,505.+J*108.,Landing-18.-J*36.),V(X,505.+J*108.,Landing+88.-J*36.),2.2,6);
            Rod(RedMetal,V(X,497,Landing+91),V(X,732,Landing+12),3.1,7);
        }
        // Each table is a single, narrow obstruction. Chair slats stay in this mesh.
        int TableIndex=0;
        for(const auto& T:Cafe){
            const V A=FRotator(0,T.Yaw,0).Vector(),B=V::UpVector^A,P(T.X,T.Y,T.Z);
            auto Offset=[&](double X,double Y,double Z){return P+A*X+B*Y+V(0,0,Z);};
            Rod(Myrtle,P,P+V(0,0,72),3,7);
            Rod(GreenCedar,P+V(0,0,72),P+V(0,0,75),34,20);
            for(double S:{-1.,1.}){
                Rod(Myrtle,Offset(-22*S,-22,1),Offset(22*S,22,1),2.,6);
                auto Seat=[&](double X,double Y,double Z){return Offset((57.+X)*S,Y,Z);};
                for(double Y:{-17.,17.}){
                    Rod(Myrtle,Seat(-17,Y,-6),Seat(23,Y,77),1.6,5);
                    Rod(Myrtle,Seat(18,Y,-6),Seat(-16,Y,43),1.6,5);
                }
                for(int J=0;J<5;++J){
                    const double X=-18.+J*7.5;
                    Face(GreenCedar,Seat(X,-20,44),Seat(X,20,44),Seat(X+6,20,44),Seat(X+6,-20,44),V::UpVector);
                }
                for(double Z:{60.,72.})for(double D:{-1.,1.}){
                    const double X=15.+(Z-60.)*.42;
                    Face(TableIndex==5?TrafficYellow:Myrtle,Seat(X,-19,Z),Seat(X,19,Z),Seat(X+3,19,Z+7),Seat(X+3,-19,Z+7),A*D);
                }
            }
            if(TableIndex%3!=1)
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),Offset(13,8,75),10.,T.Yaw-70.,15.);
            if(TableIndex==0 || TableIndex==3)
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),Offset(-10,-5,75),2.,T.Yaw+12.,30.);
            ++TableIndex;
        }
        // Asymmetric timber troughs. One contains two uneven hazel crowns.
        for(int I=0;I<2;++I){
            const V A=I?V(-460,1268,3941):V(-2600,2070,3932);
            const double X=A.X,Y=A.Y,Z=A.Z,U=I?36.:125.,D=I?116.:35.;
            for(int J=0;J<5;++J)
                Box((J+I)%3?WornWood:WalnutSeat,X-U,X+U,Y-D,Y+D,Z-11.+14*J,Z+1.9+14*J);
            for(double S:{-1.,1.})for(double R:{-1.,1.})
                Box(Forged,X+S*U-2,X+S*U+2,Y+R*D-2,Y+R*D+2,Z-9,Z+58);
            Box(Recess,X-U+4,X+U-4,Y-D+4,Y+D-4,Z+56,Z+59);
            const V Offset=I?V(0,56,0):V(54,0,0);
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                         A+Offset+V(0,0,54),127.,I?61.:-33.,148.);
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),
                         A-Offset+V(0,0,54),105.,I?-8.:108.,127.);
        }
        Patina(TEXT("RustStreak_02"),V(-2656,506,3987),27,95,4,.56);
        Patina(TEXT("SillDrip_02"),V(-2250,502,4093),98,54,5,.45);
        Patina(TEXT("PosterLayered_01"),V(-1960,503,4080),48,58,5,.66);
        for(const V& P:Benches){
            const double X=P.X,Y=P.Y,Z=P.Z;
            for(double S:{-1.,1.}){
                const double U=X+72*S;
                for(double D:{-16.,16.})Rod(Forged,V(U,Y+D,Z-13),V(U,Y+.8*D,Z+42),2.7,6);
                Rod(Forged,V(U,Y+22,Z+42),V(U,Y-22,Z+42),3.,6);
                Rod(Forged,V(U,Y-17,Z+39),V(U,Y-30,Z+88),2.5,6);
            }
            for(int J=0;J<4;++J)Box(X== -2432?(J%2?TrafficYellow:Myrtle):RedCedar,X-102,X+102,Y-20+11*J,Y-11+11*J,Z+43,Z+47);
            for(int J=0;J<3;++J){
                Box(X== -2432?(J%2?Myrtle:TrafficYellow):RedMetal,X-102,X+102,Y-27-J*2,Y-23-J*2,Z+56+11*J,Z+65+11*J);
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
                if(J%3==1){
                    const V Socket=Wire(T+.023);
                    Rod(Forged,Socket,Socket-V(0,0,12),1.7,5);
                    Rod(Amber,Socket-V(0,0,20),Socket-V(0,0,12),4.4,7);
                }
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
