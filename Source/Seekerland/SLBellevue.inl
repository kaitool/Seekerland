    // Kochergasse 3-5. Measured frontage, recessed porte-cochere and atrium below
    // the existing hip roof. Lobby furnishings are an interpretation of press photos.
    void Bellevue()
    {
        Frame(V(-39181,-2011,0),V(-40181,-2011,0));
        constexpr double F=4206.;
        const V Up=V::UpVector,N=V::RightVector;
        // Replaces the six facade triangles, including both shoulders. Collision
        // and the two clear approaches to the door are shared by client and server.
        Box(Stone,-1465,-737,-63,8,3792,5958);
        Box(Stone,737,1470,-63,8,3792,5958);
        Box(Stone,-737,737,-63,8,4620,5958);
        Box(Slate,-738,738,-2558,48,3855,F);
        // Ease the kerb transition between the two flag piers.
        Face(Slate,V(-124,48,F),V(124,48,F),V(124,180,F-8),V(-124,180,F-8),Up);
        for(double S:{-1.,1.}){
            const double X=S*750.;
            Box(Stone,X-13,X+13,-2558,-34,3855,4934);
            Box(Stone,158*S-24,158*S+24,-28,26,F,4620);
            Box(Stone,588*S-24,588*S+24,-1454,-1406,F,4890);
            Block(S*431,-2050,F+37,135,172,40);
        }
        Box(Stone,-758,758,-2559,-2523,3855,4960);
        Box(Stone,-746,746,-1445,-36,4617,4634);
        Box(Stone,-746,746,-1460,-1432,4628,4940);
        Box(Stone,492,712,-1285,-744,F,F+106);
        Block(0,-2042,F+46,86,86,47);
        // No glass across the walking line. Both side panels have solid frames.
        for(double S:{-1.,1.})Block(432*S,-471,F+201,304,7,201);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }
        auto Panel=[&](int M,double L,double R,double Y,double B,double T){
            Face(M,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),N);
        };
        auto FloorPanel=[&](int M,double L,double R,double A,double B,double Z){
            Face(M,V(L,A,Z),V(R,A,Z),V(R,B,Z),V(L,B,Z),Up);
        };
        // Sandstone base on the sloping kerb. Five French windows above the flags.
        for(int K=-7;K<=6;++K){
            const bool Main=FMath::Abs(K)<5;
            const double X=Main?K*311.:K<0?-1654.+(K+5)*406.:1652.+(K-5)*384.;
            const double W=Main?155.:192.,Y=Main?12.:(K<0?-34.:-39.);
            const double Base=4188.+.022*X;
            if(FMath::Abs(K)>2){
                Box(GraniteBase,X-W,X+W,Y-17,Y+12,Base-96,Base+72);
                Box(WarmAshlar,X-W,X+W,Y-16,Y+9,Base+72,4630);
                Box(CutStone,X-88,X+88,Y+8,Y+22,Base+121,4547);
                QuartierWindow(X,Y+23,Base+128,142,208,3,K+11);
                if(K==-4||K==3)Patina(TEXT("WaterStain_03"),V(X,Y+13,Base+32),229,109,2,.22f);
            }
            Box(AgedLime,X-W,X+W,Y-15,Y,4630,5923);
            for(int I=0;I<3;++I){
                const double H=4717.+I*392.;
                Panel(K%4==I?LitRoom:DeepGlass,X-75,X+75,Y+4,H,H+232);
                for(double S:{-1.,1.}){
                    Box(CutStone,X+S*82-8,X+S*82+8,Y,Y+22,H-6,H+250);
                    Panel(Canvas,X+S*35-3,X+S*35+3,Y+6,H+2,H+230);
                }
                Panel(Chalk,X-74,X+74,Y+8,H+174,H+181);
                Box(PaleStone,X-94,X+94,Y,Y+26,H+234,H+252);
                Box(PolishedSill,X-96,X+96,Y,Y+49,H-15,H);
                if(FMath::Abs(K)<=2){
                    for(int J=-6;J<=6;++J)Panel(Forged,X+14*J-1.6,X+14*J+1.6,Y+43,H,H+83);
                    for(double Z:{H+10,H+83})Box(Bronze,X-91,X+91,Y+41,Y+46,Z,Z+5);
                    for(double S:{-1.,1.})Box(Forged,X+S*89-2,X+S*89+2,Y+7,Y+44,H+80,H+85);
                }
            }
        }
        for(double Z:{5794.,5860.,5916.})Box(CutStone,-2686,2240,-51,34,Z,Z+24);
        for(int I=-2;I<=2;++I)QuartierWindow(I*311.,-69.,6006.,139.,178.,3,I+4);
        // Seven bands of milky canopy glass in a dark iron lattice.
        Box(Forged,-1290,1290,-41,398,4621,4634);
        for(int I=0;I<7;++I){
            const double Y=12.+54*I;
            for(int J=0;J<32;++J){
                const double X=-1280.+J*80.;
                const int M=I==6||!I?Alloy:I==1?(J%2?Brass:Amber):Linen;
                Face(M,V(X,Y,4620),V(X+77,Y,4620),V(X+77,Y+51,4620),V(X,Y+51,4620),-Up);
            }
            Box(Graphite,-1292,1292,Y-3,Y+1,4614,4622);
        }
        for(int J=-16;J<=16;++J){
            const double X=J*80.;
            Box(Forged,X-2,X+2,9,397,4615,4621);
            Rod(Bronze,V(X-12,397,4633),V(X,397,4652),2.,4);
            Rod(Bronze,V(X,397,4652),V(X+12,397,4633),2.,4);
        }
        Box(Bronze,-1290,1290,394,399,4650,4655);
        for(double X:{-630.,-210.,210.,630.}){
            Rod(Forged,V(X,362,4616),V(X,362,4566),2.);
            for(int J=0;J<10;++J){
                auto R=[&](int I){return V(FMath::Cos(I*PI*.2),FMath::Sin(I*PI*.2),0);};
                V P(X,362,4569);
                Face(Graphite,P+R(J)*7,P+R(J+1)*7,P+R(J+1)*23-Up*28,P+R(J)*23-Up*28,R(J));
            }
            Rod(Honey,V(X,362,4546),V(X,362,4539),18,14);
        }
        for(double X:{-379.,-153.,153.,379.})Box(Bronze,X-3,X+3,391,399,4631,4688);
        Letter(TEXT("HOTEL BELLEVUE PALACE"),V(0,403,4680),66.,FColor(249,225,169));
        for(double S:{-1.,1.}){
            const double X=158.*S;
            Box(HonedLimestone,X-26,X+26,-30,28,F,4619);
            Box(GraniteBase,X-33,X+33,-41,39,F,4276);
            Box(Brass,X-21,X+21,27,31,4319,4350);
            for(double J:{-1.,1.}){
                const V H(X,23,4498),A=H+V(81*J,101,81);
                Rod(Brass,H,A,2.,7);
                auto Flag=[&](double W,double L){
                    return A+V(J*W,26.*FMath::Sin(W*.02)+.14*L,-L+.1*W);
                };
                constexpr double Cuts[]={0.,18.,37.,53.,72.,90.};
                for(int I=0;I<5;++I)for(int K=0;K<5;++K){
                    const int M=((I==2&&K>0&&K<4)||(K==2&&I>0&&I<4))?Chalk:Vermilion;
                    const double L=Cuts[I],R=Cuts[I+1],B=Cuts[K],T=Cuts[K+1];
                    for(double Side:{-1.,1.})Face(M,Flag(L,B),Flag(R,B),Flag(R,T),Flag(L,T),N*Side);
                }
            }
            Box(ShopPane,432*S-303,432*S+303,-473,-468,F+9,4588);
            for(int J=0;J<=4;++J){
                const double L=(129+151*J)*S;
                Box(Bronze,L-4,L+4,-483,-459,F,4617);
            }
            for(double H:{4213.,4496.,4592.})Box(Brass,432*S-304,432*S+304,-484,-458,H,H+6);
            Box(Brass,126*S-4,126*S+4,-559,-476,4210,4511);
            for(double Y:{-690.,-1342.})
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(638*S,Y,F+1),146.,26.+S*54.,86.);
        }
        for(int J=0;J<10;++J)for(int K=0;K<18;++K){
            const double L=-736.+J*147.,A=-2523.+K*146.5;
            FloorPanel(HonedLimestone,L,L+146.2,A,FMath::Min(A+145.7,47.),F+.55);
        }
        Face(GraniteBase,V(-124,48,F+.6),V(124,48,F+.6),V(124,180,F-7.4),V(-124,180,F-7.4),Up);
        FloorPanel(Oxblood,-110,110,-1361,47,F+1.1);
        for(double X:{-103.,101.})FloorPanel(Brass,X,X+2,-1354,47,F+1.4);
        for(int I=-2;I<=2;++I)for(double Y:{-167.,-647.,-1092.})
            Rod(Honey,V(I*246,Y,4618),V(I*246,Y,4612),9.,14);
        Box(WalnutSeat,490,714,-1287,-741,F+2,4315);
        Box(LitShade,488,491,-1284,-744,F+9,4302);
        Box(PolishedSill,480,716,-1292,-737,4310,4319);
        for(double Y:{-884.,-1133.}){
            Box(Bronze,542,553,Y-25,Y+25,4327,4366);
            Box(Graphite,544,551,Y-2,Y+2,4319,4330);
        }
        // Sky-lit salon. The inner lantern stays beneath every raw roof triangle.
        Box(Chalk,-737,737,-2524,-2517,F,4959);
        for(int I=-2;I<=2;++I){
            const double X=I*280.;
            Panel(I?Oxblood:Glass,X-96,X+96,-2515,F+2,4618);
            for(double S:{-1.,1.}){
                const double P=X+113*S;
                Rod(CutStone,V(P,-2481,F),V(P,-2481,4737),19.,12);
                Box(HonedLimestone,P-24,P+24,-2514,-2457,4719,4743);
                for(int K=0;K<3;++K)
                    Box(I?Oxblood:Brass,X+S*(85+K*6)-3,X+S*(85+K*6)+3,-2514,-2494,F,4621);
            }
            for(int J=0;J<12;++J){
                auto P=[&](int K){return V(X+94*FMath::Cos(K*PI/12.),-2514.,4618.+94*FMath::Sin(K*PI/12.));};
                const V H(X,-2514.,4618.);
                Face(DeepGlass,P(J),P(J+1),H+(P(J+1)-H)*.001,H+(P(J)-H)*.001,N);
                Rod(Brass,P(J),P(J+1),4.,5);
                if(J%3==0)Rod(Brass,H,P(J),2.,4);
            }
        }
        for(double S:{-1.,1.}){
            const double X=726*S;
            Box(Canvas,X-12,X+12,-2520,-1441,F+1,4880);
            Box(PolishedSill,X-35,X+35,-2520,-1441,4800,4863);
            Box(Honey,X-30,X+30,-2520,-1450,4863,4871);
            for(double Y:{-1665.,-2050.,-2400.}){
                Box(Oxblood,X-19,X+19,Y-89,Y+89,F,4650);
                Box(Cap,X-36,X+36,Y-102,Y+102,4650,4666);
                for(double J:{-1.,1.})Rod(PaleStone,V(X-S*34,Y+J*98,F),V(X-S*34,Y+J*98,4799),16.);
            }
            Box(HonedLimestone,S*588-28,S*588+28,-1459,-1402,F,4879);
            Box(PolishedSill,S*588-39,S*588+39,-1469,-1392,4568,4598);
            const double T=S*431;
            FloorPanel(Oxblood,T-172,T+172,-2235,-1865,F+1.4);
            QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Coffee_Exec_03.SM_Table_Coffee_Exec_03"),V(T,-2050,F+2),48.,0.,102.);
            for(double J:{-1.,1.})QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_OfficeChair_Guest_Exec_01.SM_OfficeChair_Guest_Exec_01"),V(T,-2050+J*119,F+2),87.,-J*90.,96.);
            QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Ottoman_Exec_01.SM_Ottoman_Exec_01"),V(T+S*114,-2050,F+2),44.,17.,75.);
        }
        Rod(WalnutSeat,V(0,-2042,F+1),V(0,-2042,4290),19.,16);
        Rod(PolishedSill,V(0,-2042,4289),V(0,-2042,4299),88.,24);
        Rod(Brass,V(0,-2042,4299),V(0,-2042,4346),18.,18);
        for(int I=0;I<18;++I){
            const double A=I*2.4;
            const V P(59*FMath::Cos(A),-2042+52*FMath::Sin(A),4400.+(I%5)*17.);
            Rod(Myrtle,V(0,-2042,4346),P,1.3,4);
            for(int J=0;J<4;++J){
                const double H=PI*.5*J;
                const V B=P+V(10*FMath::Cos(H),-4,10*FMath::Sin(H)),W(-FMath::Sin(H),0,FMath::Cos(H));
                Face(I%3?Vermilion:Linen,P-W,B-W*5.,B+W*5.,P+W,N);
            }
        }
        auto Pane=[&](V A,V B,V P,V Q,int Steps){
            Face(LitShade,A,B,Q,P,-Up);
            const V T=Up*4.;
            for(int I=0;I<=Steps;++I){
                const double W=double(I)/Steps;
                Rod(Forged,A+(B-A)*W-T,P+(Q-P)*W-T,2.3,4);
            }
            for(int I=0;I<=7;++I){
                const double W=double(I)/7.;
                Rod(I==1||I==6?Brass:Graphite,A+(P-A)*W-T,B+(Q-B)*W-T,3.,4);
            }
        };
        const V Centre(0,-2005,0);
        for(double S:{-1.,1.}){
            Pane(Centre+V(-749,S*566,4864),Centre+V(749,S*566,4864),Centre+V(-409,S*190,5080),Centre+V(409,S*190,5080),24);
            Pane(Centre+V(S*749,-566,4864),Centre+V(S*749,566,4864),Centre+V(S*409,-190,5080),Centre+V(S*409,190,5080),18);
        }
        Pane(V(-409,-2195,5080),V(409,-2195,5080),V(-409,-1815,5080),V(409,-1815,5080),16);
        for(int I=-1;I<=1;++I){
            const V Hub=Centre+V(255*I,0,5068);
            for(int J=0;J<24;++J){
                auto Rim=[&](int K){return Hub+V(117*FMath::Cos(K*PI/12.),117*FMath::Sin(K*PI/12.),0);};
                Rod(Brass,Rim(J),Rim(J+1),3.,4);
                if(J%2==0)Rod(Bronze,Hub,Rim(J),2.,4);
            }
        }
        Glow(V(0,-184,4510),550.f,616.f,3220.f,2900.f);
        Glow(V(63,-1004,4551),1200.f,731.f,3180.f,2900.f);
        Glow(V(0,-2062,4720),3600.f,1096.f,4230.f,3550.f);
        Frame(V::ZeroVector,V::ForwardVector);
    }
