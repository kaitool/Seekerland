// Matte Gross, Muehleplatz 16, and Matte Klein, Schifflaube 3.
// Measured eaves, oriels and clock casing in cm. Elevations from the city
// restoration drawings (pp. 9-11), with the reopened buildings as reference.
#if defined(SL_QUARTIER_TRIM)
    if(Site.X>23450. && Site.X<30200. && Site.Y>-2500. && Site.Y<2010.){
        const bool Gross=Site.X>26800.;
        const FVector MatteRel=Gross?Site-FVector(27086,-960,0):Site-FVector(23504,1053,0);
        const FVector MatteDir=(Gross?FVector(2202,-1453,0):FVector(1656,-1098,0)).GetSafeNormal();
        const double East0=(MatteRel|MatteDir), South0=MatteRel.Y*MatteDir.X-MatteRel.X*MatteDir.Y;
        if(Gross){
            if(Foot>2050. && East0>=1110. && East0<=1500. && South0>=530. && South0<=918.)continue;
            if(East0>=-18. && East0<=2660. && South0>=-5. && South0<=1505. &&
               (East0<20. || East0>2632. || South0<22. || South0>1475.))continue;
        }else if(East0>=-5. && East0<=1992. && South0>=-21. && South0<=1290. &&
            (East0<5. || East0>1980. || South0<6. || South0>1080.))continue;
    }
#else
    void MatteSchule(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Front=V::RightVector,Up=V::UpVector;
        auto Pane=[&](int32 Id,double L,double R,double D,double Z,double H){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,Z+H),V(L,D,Z+H),Front);
        };
        // Four broad granite treads. Never superimpose a square landing on the sloping street.
        auto Stairs=[&](double U,double Half,double D,double Edge,double H){
            Block(U,(D+Edge)*.5,(H-8)*.5,Half,(Edge-D)*.5,(H+8)*.5);
            if(!Draw)return;
            Box(GraniteBase,U-Half,U+Half,D,Edge,-8,H-7);
            Box(PolishedSill,U-Half-1,U+Half+1,D,Edge+1,H-7,H);
            Box(Stone,U-Half+2,U+Half-2,Edge-5,Edge-3,H,H+.33);
        };
        auto Ring=[&](int32 Id,double X,double D,double Z,double A,double B,int N){
            auto Pt=[&](double K,double R){
                const double Angle=2.*PI*K/N;
                return V(X+FMath::Sin(Angle)*R,D,Z+FMath::Cos(Angle)*R);
            };
            for(int J=0;J<N;++J)Face(Id,Pt(J,A),Pt(J,B),Pt(J+1,B),Pt(J+1,A),Front);
        };
        auto Wall=[&](double L,double R,double D,bool Big,bool StoneWing){
            const double H=Big?1676.:1288., Belt=Big?459.:421.;
            Box(StoneWing?CutStone:AgedLime,L,R,D-7,D+6,-25,H-24);
            Box(PaleStone,L,R,D+3,D+11,-23,81);
            Box(GraniteBase,L,R,D+4,D+14,76,85);
            Box(CutStone,L,R,D+5,D+9,85,Belt);
            for(double Z=87;Z<Belt-20;Z+=34.)
                Pane(Stone,L,R,D+9.35,Z,2.2);
            for(double Z:{Belt,H-399.}){
                Box(Stone,L,R,D+4,D+15,Z-9,Z+8);
                Box(PolishedSill,L,R,D+6,D+23,Z+8,Z+14);
                Box(Zinc,L,R,D+6,D+24,Z+14,Z+16);
            }
            Box(AgedLime,L,R,D+3,D+17,H-61,H-39);
            Box(CutStone,L,R,D-7,D+26,H-39,H-20);
            Box(WornWood,L,R,D-9,D+(Big?85.:49.),H-20,H-3);
            for(int Side=0;Side<2;++Side){
                const double A=Side?R:L;
                int K=0;
                for(double Z=Belt+17.;Z<H-72.;Z+=43.,++K){
                    const double W=K%2==0?44.:31.;
                    if(Big)Box(K%3?CutStone:Stone,A-(Side?W:0.),A+(Side?0.:W),D+5,D+11,Z,Z+41.);
                }
            }
        };
        auto Casement=[&](double X,double D,double Z,double H,double W,bool Low,bool Blind,bool Red){
            const double T=Z+H;
            Box(CutStone,X-W-11,X+W+11,D+5,D+15,Z-11,T+13);
            Pane(Blind?Stone:DeepGlass,X-W,X+W,D+16,Z,H);
            Box(PolishedSill,X-W-13,X+W+13,D+7,D+25,Z-11,Z);
            if(Low){
                for(int J=0;J<5;++J){
                    auto Key=[&](int K,bool Top){
                        return V(X+(.4*K-1.)*(W+(Top?23.:11.)),D+18,T+(Top?32.:1.));
                    };
                    const V Gap(.6,0,0);
                    Face(J==2?PaleStone:CutStone,Key(J,false)+Gap,Key(J+1,false)-Gap,
                        Key(J+1,true)-Gap,Key(J,true)+Gap,Front);
                }
            }else Box(PolishedSill,X-W-13,X+W+13,D+10,D+20,T+8,T+15);
            if(Blind)return;
            for(double S:{-1.,0.,1.}){
                const double A=X+S*(W-2.);
                Box(Linen,A-2.8,A+2.8,D+16,D+20,Z,T);
            }
            for(double F:{.0,.35,.70,1.}){
                const double Mid=Z+F*H;
                Pane(Linen,X-W,X+W,D+20.4,Mid-2.8,5.6);
            }
            Pane(Chalk,X-W+5,X+W-5,D+16.3,T-8,5);
            if(Red)for(double S:{-1.,1.}){
                const double A=X+S*(W+31.);
                Box(Oxblood,A-18,A+18,D+8,D+17,Z,T);
                for(double H0=Z+11;H0<T-5;H0+=12.)
                    Face(RedCedar,V(A-15,D+19,H0),V(A+15,D+19,H0),V(A+15,D+17,H0+8),V(A-15,D+17,H0+8),Front);
                for(double H0:{Z+18,T-19})Pane(Forged,A-17,A+17,D+19.5,H0,2);
            }
        };
        auto Pipe=[&](double U,double D,double H,double Offset){
            Rod(Graphite,V(U,D+26,-14),V(U,D+26,H-86),5.4,7);
            Rod(Zinc,V(U,D+26,H-86),V(U,D+Offset,H-8),5.6,7);
            for(double Z=95.;Z<H-124.;Z+=237.)
                Rod(Forged,V(U,D+26,Z),V(U,D+26,Z+4),6.4,7);
            Patina(TEXT("WaterStain_01"),V(U,D+9,224),73,255,2,.54);
        };
        auto DoubleDoor=[&](double X,double D,double Bottom,bool Arched){
            const double Top=Bottom+244.;
            Box(CutStone,X-104,X+104,D+5,D+20,Bottom,Top);
            Pane(Recess,X-84,X+84,D+21,Bottom,244);
            for(double S:{-1.,1.}){
                const double A=X+S*40.;
                Box(Arched?Oxblood:Oak,A-39,A+39,D+21,D+23,Bottom,Top-4);
                for(double Z:{Bottom+17,Bottom+116}){
                    Box(Arched?RedCedar:WalnutSeat,A-31,A+31,D+23,D+26,Z,Z+88);
                    Pane(Arched?Oxblood:Oak,A-27,A+27,D+26.3,Z+5,78);
                }
            }
            Box(Brass,X+6,X+14,D+24,D+29,Bottom+93,Bottom+110);
            Box(Brass,X+7,X+29,D+29,D+32,Bottom+104,Bottom+107);
            if(!Arched){
                Box(PolishedSill,X-112,X+112,D+6,D+26,Top,Top+17);
                Rod(DeepGlass,V(X,D+7,Top+54),V(X,D+11,Top+54),27,18);
                Ring(CutStone,X,D+12,Top+54,26,36,20);
                return;
            }
            auto Crown=[&](double T,double R,double Depth){
                return V(X+R*FMath::Cos(T),D+Depth,Top+R*FMath::Sin(T));
            };
            for(int K=0;K<15;++K){
                const double A=PI*K/15.,B=PI*(K+1)/15.;
                Face(DeepGlass,Crown(A,1,17),Crown(A,85,17),Crown(B,85,17),Crown(B,1,17),Front);
                const double Depth=K==7?25.:20.;
                Face(K==7?PaleStone:CutStone,Crown(A,84,Depth),Crown(A,104,Depth),
                    Crown(B,104,Depth),Crown(B,84,Depth),Front);
                if(K%3==0)Rod(Forged,Crown(A,4,19),Crown(A,85,19),2,5);
            }
            Box(PolishedSill,X-109,X+109,D+6,D+24,Top-5,Top+4);
        };
        // Long sides. The returned sandstone bays step forward about 16 cm.
        for(int Side=0;Side<2;++Side){
            if(Side==0)Frame(V(29288,-2413,0),V(27086,-960,0));
            else Frame(V(27911,290,0),V(30118,-1165,0));
            if(!Side)Block(940,164,70,90,29,48);
            if(!Draw)continue;
            Wall(1,470,0,true,false);Wall(470,Span-470,-16,true,false);Wall(Span-470,Span-1,0,true,false);
            for(int J=0;J<9;++J){
                const bool EndBay=J==0 || J==8;
                const double X=EndBay?(J==0?231.:Span-231.):Span*.5+(J-4)*235.;
                const double D=EndBay?0.:-16.;
                Casement(X,D,139,236,60,true,false,false);
                for(int K=0;K<3;++K)Casement(X,D,553.+K*393.,K==2?226.:247.,60,false,false,false);
            }
            for(double X:{462.,Span-462.})Pipe(X,0,1676,80);
            Rod(Zinc,V(0,85,1671),V(Span,85,1671),7,7);
            if(!Side){
                QuartierProp(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack.SM_Bike_Rack"),V(729,113,16),77,0,187);
                Cycle(886,163,Myrtle,23,.24);
                Patina(TEXT("WaterStain_03"),V(1120,-5,44),211,71,2,.44);
            }
        }
        for(int Side=0;Side<2;++Side){
            if(!Side)Frame(V(27086,-960,0),V(27911,290,0));
            else Frame(V(30118,-1165,0),V(29288,-2413,0));
            const double C=Span*.5;
            for(double X:{C-157,C+157}){
                Stairs(X,116,18,96,101); Stairs(X,116,96,132,85);
                Stairs(X,116,132,168,69); Stairs(X,116,168,204,53);
            }
            if(!Draw)continue;
            Wall(1,411,0,true,false);Wall(411,Span-411,13,true,true);Wall(Span-411,Span-1,0,true,false);
            for(double X:{C-157,C+157})DoubleDoor(X,13,101,true);
            for(int K=0;K<3;++K)for(double X:{C-215,C,C+215})
                Casement(X,13,553.+K*393.,K==2?226.:247.,53,false,false,!Side);
            Box(RailBlue,C-15,C+15,28,33,219,249);
            Letter(Side?TEXT("16"):TEXT("1"),V(C,34,234),18,FColor::White);
            for(double X:{84.,Span-84.})Pipe(X,0,1676,80);
            Patina(TEXT("WaterStain_01"),V(346,9,238),83,282,3,.40);
        }
        // Smaller school. The two entrance risalits differ in depth by 1.78 m.
        for(int Side=0;Side<2;++Side){
            if(!Side)Frame(V(25160,-45,0),V(23504,1053,0));
            else Frame(V(24105,1959,0),V(25760,863,0));
            const double C=Span*.5,D=Side?195.:18.;
            Stairs(C,117,D+5,D+69,Side?75.:61.);
            Stairs(C,117,D+69,D+108,Side?58.:44.);
            if(!Draw)continue;
            Wall(1,C-311,1,false,false);Wall(C-311,C+311,D,false,true);Wall(C+311,Span-1,1,false,false);
            DoubleDoor(C,D,Side?75.:61.,false);
            for(double X:{217.,459.,Span-459.,Span-217.}){
                Casement(X,1,131,199,54,true,Side==1 && (X==217. || X==Span-217.),false);
                for(double Z:{516.,941.})Casement(X,1,Z,232,57,false,Side==1 && (X==217. || X==Span-217.),false);
            }
            for(double Z:{516.,941.}){
                if(Side)Casement(C,D,Z,232,61,false,false,false);
                else for(double X:{C-98,C+98})Casement(X,D,Z,232,58,false,false,false);
            }
            for(double X:{54.,Span-54.})Pipe(X,1,1288,49);
            if(!Side){
                Box(RailBlue,C+138,C+166,D+12,D+15,205,233);
                Letter(TEXT("3"),V(C+152,D+16,219),18,FColor::White);
                Wear(V(C-221,D+9,178),true,73);
            }else{
                for(double S:{-1.,1.}){
                    const double X=C+S*311.;
                    Box(Stone,X-4,X+4,1,D,0,1285);
                    for(double Z:{218.,606.,1024.}){
                        Rod(DeepGlass,V(X+S*4,100,Z),V(X+S*6,100,Z),31,18);
                        Rod(CutStone,V(X+S*4,100,Z),V(X+S*5,100,Z),40,18);
                    }
                }
            }
        }
        if(!Draw)return;
        for(int Side=0;Side<2;++Side){
            if(Side)Frame(V(25760,863,0),V(25160,-45,0));
            else Frame(V(23504,1053,0),V(24105,1959,0));
            Wall(1,Span-1,2,false,false);
            for(double X:{243.,Span*.5,Span-243.}){
                Casement(X,2,138,177,50,true,false,false);
                for(double Z:{516.,941.})Casement(X,2,Z,232,54,false,false,false);
            }
        }
        // Small roof lantern in the measured hip. Clock faces are centred
        // on the four existing 3.68 m tower walls, not on the building centre.
        Frame(V(27086,-960,0),V(29288,-2413,0));
        const V Centre=At(V(1305,725,0)),East=Along,South=Out;
        for(int I=0;I<4;++I){
            const V T=I==0?East:I==1?South:I==2?-East:-South;
            Frame(Centre,Centre+T*100.);
            Box(AgedLime,-188,188,172,190,2171,2619);
            for(double X:{-163.,163.})Box(PolishedSill,X-17,X+17,189,202,2254,2602);
            Box(PaleStone,-202,202,172,207,2241,2263);
            Box(CopperShade,-207,207,172,215,2263,2270);
            for(double X:{-103.,0.,103.})Pane(Louvres,X-28,X+28,191,2191,48);
            Rod(Recess,V(0,191,2434),V(0,196,2434),141,40);
            Ring(Brass,0,197,2434,132,136,48);
            Ring(Brass,0,197,2434,84,87,48);
            ClockNumerals(2434,90,198,10.3);
            Rod(Brass,V(0,198,2434),V(0,209,2434),10,16);
            for(int J=0;J<12;++J){
                const double A=J*PI/6.;
                Pane(Brass,138*FMath::Sin(A)-2,138*FMath::Sin(A)+2,198,2432+138*FMath::Cos(A),4.);
            }
            Box(CopperShade,-209,209,180,211,2592,2618);
            // Flared pressed-metal cap, steep shoulders and projecting finial.
            auto Rim=[&](double R,double H,double Next,double Top){
                Face(CopperShade,V(-R,R,H),V(R,R,H),V(Next,Next,Top),V(-Next,Next,Top),Front);
                Rod(Zinc,V(R,R,H),V(Next,Next,Top),4,6);
            };
            Rim(219,2610,164,2652);Rim(164,2652,83,2742);
            Rim(83,2742,31,2807);Rim(31,2807,8,2847);
        }
        Frame(Centre,Centre+East*100.);
        Rod(Forged,V(0,0,2810),V(0,0,3020),4,8);
        Rod(Brass,V(0,0,2863),V(0,0,2884),14,12);
        Rod(Forged,V(-54,0,2982),V(54,0,2982),2,5);
        Face(Brass,V(-50,1,2963),V(-14,1,2977),V(-14,1,2987),V(-50,1,3002),Front);
        auto Dormer=[&](double U,double D,double H){
            Box(RedCedar,U-76,U+76,D-303,D,H-43,H+159);
            Pane(DeepGlass,U-46,U+46,D+1,H,141);
            for(double X:{U-48,U,U+48})Box(Linen,X-2,X+2,D,D+4,H,H+141);
            Pane(Linen,U-48,U+48,D+4,H+88,4);
            Box(WalnutSeat,U-90,U+90,D-270,D+13,H+145,H+160);
            for(double S:{-1.,1.}){
                const V A(U,D+17,H+214),B(U+S*97,D+17,H+166);
                Face(KilnRed,A,B,B-Front*303.,A-Front*303.,Up);
                Rod(Copper,A,B,6,6);
            }
            Face(RedCedar,V(U-92,D+13,H+160),V(U+92,D+13,H+160),
                V(U+1,D+13,H+211),V(U-1,D+13,H+211),Front);
            Rod(Copper,V(U,D+15,H+206),V(U,D+15,H+229),4,6);
        };
        Frame(V(27911,290,0),V(30118,-1165,0));
        for(double X:{589.,1080.,1560.,2052.})Dormer(X,-213,1881);
        for(int I=0;I<2;++I){
            if(I)Frame(V(27086,-960,0),V(27911,290,0));
            else Frame(V(30118,-1165,0),V(29288,-2413,0));
            Dormer(Span*.5,-235,1879);
        }
        // Two plaster stacks on the neighbouring lower hip.
        Frame(V(23504,1053,0),V(25160,-45,0));
        for(double X:{570.,1425.}){
            Box(AgedLime,X-39,X+39,531,601,1484,1781);
            Box(GraniteBase,X-44,X+44,526,606,1774,1792);
            Box(Forged,X-35,X+35,532,600,1792,1805);
        }
    }
#endif
