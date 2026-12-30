// Schwanengasse 9. The entrance sits between the two surveyed party walls.
// Atelier G+S, Umbau Kino Rex, and the cinema's public access description.
// Interior dimensions, upper gallery and programme graphics are original.
#if defined(SL_REX_COURTS)
            Segment(FVector(-98205,-6022,0),FVector(-95880,3334,0),713);
#elif defined(SL_REX_PAVING)
            if(Mode==713){
                // One surveyed block only; clear of TramRoute and Bundesgasse.
                Paint(3,0,Len,-523,771);
                Paint(12,0,Len,-927,-523);
                Paint(12,0,Len,771,1165);
                for(double D:{-200.,200.})for(double Gauge:{-50.,50.}){
                    const double T=D+Gauge;
                    Paint(7,0,Len,T-8,T+8);
                    Paint(2,0,Len,T-3,T+3);
                }
                for(double D:{-523.,771.}){
                    Paint(8,0,Len,D-17,D+17);
                    const double G=D+(D<0.?32.:-32.);
                    Paint(1,0,Len,G-1,G+1);
                    for(double U:{920.,3510.,5744.,8240.}){
                        if(R<U || L>U+52)continue;
                        Paint(1,U,U+52,G-13,G+13);
                        for(int J1=0;J1<8;++J1)Paint(2,U+3+J1*6,U+5+J1*6,G-12,G+12);
                    }
                }
                // Two kerbside parking spaces opposite the entrance.
                for(double U:{4160.,4840.,5520.})Paint(5,U,U+6,486,742);
                for(double D:{486.,737.})Paint(5,4166,5520,D,D+5);
                continue;
            }
#elif defined(SL_QUARTIER_TRIM)
            if(Site.X> -96650. && Site.X< -95500. && Site.Y> -2230. && Site.Y< -790.){
                const FVector U=FVector(825,3319,0).GetSafeNormal2D();
                const FVector Q=Site-FVector(-96545,-3178,0);
                const double RexU=FVector::DotProduct(U,Q);
                if(RexU>1062. && RexU<2365. && FMath::Abs(U.X*Q.Y-U.Y*Q.X)<7. &&
                   FMath::Abs(FVector::DotProduct(U,N))<.025)continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-100800 && Y==-12600){
                const FVector Row=FVector(825,3319,0).GetSafeNormal2D();
                const FVector Offset(X+96545,Y+3178,0);
                TArray<int32> Cinema;
                Cinema.Reserve(Indices.Num()+72);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    bool Entry=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Tri[J]]+Offset;
                        const double D=FVector::DotProduct(Row,Q);
                        if(D<1060. || D>2367. || FMath::Abs(Row.X*Q.Y-Row.Y*Q.X)>5.){Entry=false;break;}
                    }
                    if(!Entry){Cinema.Append(Tri,3);continue;}
                    WellFragments(Tri,Cinema,[&](FVector Q,int Edge){
                        const double D=FVector::DotProduct(Row,Q+Offset);
                        return Edge==0?D-1088.:Edge==1?2340.-D:Edge==2?Q.Z-4070.:4454.-Q.Z;
                    });
                }
                Indices=MoveTemp(Cinema);
            }
#else
    void KinoRex(){
        const V AxisX=V(825,3319,0).GetSafeNormal2D(),Centre=V(-96545,-3178,0)+1714.*AxisX;
        Frame(Centre,Centre+AxisX*100.);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // Threshold follows the slope across the frontage. No cuts to the ground mesh.
        Box(Stone,-630,630,-476,16,4074,4140);
        Box(Stone,-627,630,16,50,4070,4124);
        Box(Stone,281,631,50,84,4060,4109);
        Box(Stone,-630,630,-1692,-476,4080,4156);
        Box(Slate,-636,636,-470,51,4450,4467);
        Box(Slate,-636,636,-1695,-465,4780,4803);
        Box(Slate,-633,633,-475,-466,4444,4780);
        Box(Slate,-633,633,-1694,-1672,4140,4784);
        // Door leaves are parked open with a 236 cm centre aisle.
        Block(0,-456,4429,631,9,23);
        Block(0,-1290,4209,298,43,53);
        Block(32,-1186,4195,196,18,39);
        Box(Stone,-630,630,-1673,-1120,4438,4462);
        Block(0,-1124,4513,432,5,51);
        for(double S:{-1.,1.}){
            const double X=S*537.;
            Box(Slate,633*S-15,633*S+15,-1679,15,4056,4780);
            Block(369*S,-456,4273,251,7,133);
            Block(119*S,-391,4267,4,58,127);
            Block(423*S,-143,4177,79,68,37);
            // Solid stair cores and stepped parapets also run on dedicated servers.
            for(int J=0;J<18;++J){
                const double Z=4173.+J*17.,Y=-580.-30.*J;
                Box(Stone,X-83,X+83,Y-30,Y,4156,Z);
                Box(Slate,S*444-6,S*444+6,Y-30,Y,4156,Z+91);
                if(!Draw)continue;
                Box(ConcourseGranite,X-82,X+82,Y-30,Y+.7,Z-3,Z+.28);
                Box(Alloy,X-81,X+81,Y-3,Y+1,Z-2,Z+.63);
                if(J%3==0)Rod(Alloy,V(S*463,Y-11,Z),V(S*463,Y-11,Z+99),1.8,6);
            }
        }
        if(!Draw)return;
        Box(HonedLimestone,-618,618,-1671,-476,4148,4156.45);
        Box(ConcourseGranite,-618,618,-1670,-1120,4453,4462.6);
        Box(LitShade,-618,618,-1671,-1120,4434,4438);
        Box(PaintedPlaster,-617,617,-1673,-1668,4156,4780);
        Box(Graphite,-622,622,-463,46,4445,4451);
        Box(Canvas,-618,618,-1672,-468,4772,4781);
        // Slab joints on a 50 cm grid. The runner crosses the reveal.
        Box(ConcourseGranite,-618,618,-476,16,4136,4140.44);
        for(int J=-12;J<=12;++J)Box(Lead,J*50-.35,J*50+.35,-476,16,4140.35,4140.58);
        for(int J=0;J<10;++J)Box(Lead,-618,618,14-50*J,14.75-50*J,4140.35,4140.6);
        Box(Oxblood,-105,105,-475,16,4140.5,4141.3);
        Box(Oxblood,-105,105,-652,-476,4156.46,4157.1);
        for(double S:{-1.,1.})Box(Vermilion,100*S-1,100*S+1,-474,16,4141.15,4141.52);
        for(int I=0;I<5;++I)for(int J=0;J<11;++J){
            const V P(-553.+J*110.6,-405.+I*98.,4445.);
            Rod((I*11+J*5)%6?LitShade:Recess,P,P-V(0,0,1.4),6.2,14);
        }
        Box(Lead,-616,616,-463,-448,4402,4446);
        for(int J=-5;J<=5;++J){
            if(!J)continue;
            const double X=J*122.;
            Box(Alloy,X-4,X+4,-464,-447,4140,4405);
            if(J==-1 || J==5)continue;
            Box(ClearPane,X+4,X+118,-456,-455,4143,4402);
            for(double Z:{4233.,4238.})Box(Linen,X+4,X+118,-457,-454,Z,Z+2);
        }
        for(double S:{-1.,1.}){
            const double X=119*S;
            Box(ClearPane,X-1,X+1,-448,-332,4145,4396);
            for(double Z:{4145.,4233.,4395.})Box(Alloy,X-3,X+3,-448,-331,Z-2,Z+2);
            Box(Alloy,X-3,X+3,-336,-330,4143,4397);
            Rod(Alloy,V(X-9,-342,4243),V(X+9,-342,4243),5.,14);
            Rod(Alloy,V(S*463,-577,4265),V(S*463,-1121,4573),3.);
        }
        Box(ClearPane,-434,434,-1128,-1122,4462,4559);
        Rod(Alloy,V(-441,-1125,4562),V(441,-1125,4562),3.5);
        for(int I=-3;I<=3;++I)Box(Zinc,141*I-2,141*I+2,-1128,-1120,4462,4562);
        Box(Oxblood,-355,355,-1667,-1655,4470,4760);
        for(int I=-7;I<=7;++I)Box(RedMetal,46*I-4,46*I+4,-1658,-1651,4471,4759);
        Letter(TEXT("R E X   2"),V(0,-1649,4638),41,FColor(255,236,188));
        for(double S:{-1.,1.}){
            for(double Z:{4156.,4462.}){
                const double X=(Z>4400?493.:368.)*S;
                Box(WalnutSeat,X-63,X+63,-1668,-1656,Z,Z+215);
                Box(Brass,X-61,X+61,-1656,-1652,Z+92,Z+99);
                Box(Lead,X-3,X+3,-1655,-1652,Z,Z+214);
                Box(LitShade,X-38,X+38,-1666,-1652,Z+219,Z+239);
            }
        }
        // Counter, ticket end and the mirrored bottle shelves.
        Box(Oxblood,-296,296,-1332,-1248,4156,4240);
        Box(Brass,-299,299,-1333,-1245,4240,4257);
        Box(PolishedSill,-303,303,-1336,-1242,4257,4263);
        Box(DeepGlass,-299,299,-1666,-1650,4229,4417);
        Box(Oak,-294,294,-1664,-1599,4156,4245);
        Box(Graphite,-268,-217,-1301,-1275,4263,4292);
        Box(Glass,-264,-221,-1275,-1274,4269,4288);
        for(int J=0;J<3;++J){
            const double Z=4245.+J*53.;
            Box(Alloy,-294,294,-1653,-1600,Z,Z+4);
            Box(LitShade,-285,285,-1644,-1637,Z+5,Z+12);
            for(int I=0;I<20;++I){
                const double X=-271.+I*28.+FMath::Sin(double(I*J))*5.;
                if((I+J)%7==1)continue;
                const int Id=(I+J)%3?Pine:CopperShade;
                const double H=Z+21+(I*3+J*7)%10;
                Rod(Id,V(X,-1622,Z+4),V(X,-1622,H),5.,7);
                Rod(Id,V(X,-1622,H),V(X,-1622,H+9),2.,7);
                Box(I%2?Canvas:Honey,X-3,X+3,-1619,-1616,Z+9,Z+16);
            }
        }
        Letter(TEXT("KASSE"),V(-239,-1244,4249),12,FColor(42,34,29));
        Letter(TEXT("R E X   1"),V(-368,-1651,4385),14,FColor(48,39,30));
        for(int I=0;I<4;++I){
            const double X=-140.+I*115.;
            Rod(Alloy,V(X,-1186,4156),V(X,-1186,4227),3.,8);
            Rod(Lead,V(X,-1186,4156),V(X,-1186,4159),19.,16);
            Rod(WalnutSeat,V(X,-1186,4227),V(X,-1186,4233),18.,18);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(92,-1278,4263),17.,-12.,25.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(233,-1284,4263),32.,63.,19.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(-148,-1274,4263),3.,12.,44.);
        // Pavement café furniture. Wire chairs face the shared pedestal.
        for(double S:{-1.,1.}){
            const V C(S*423,-143,4141);
            Rod(Graphite,C-V(0,0,1),C+V(0,0,3),21.,18);
            Rod(PowderSteel,C,C+V(0,0,71),3.6);
            Rod(Forged,C+V(0,0,71),C+V(0,0,74),34.,28);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),C+V(-11,4,74),9.,18.*S,17.);
            for(double A:{.29,2.46,4.63}){
                const V D(S*FMath::Cos(A),FMath::Sin(A),0.),U(-D.Y,D.X,0.),H(0,0,1);
                const V Seat=C+D*67.+H*44.;
                for(double Side:{-1.,1.}){
                    for(double Leg:{-1.,1.})Rod(Zinc,Seat+Side*U*17.+D*(Leg*18.)-45.*H,Seat+Side*U*14.+D*(Leg*15.),1.25,6);
                    Rod(Forged,Seat+Side*U*17.+D*14.,Seat+Side*U*18.+D*21.+H*36.,1.6,6);
                }
                for(int K=-3;K<=3;++K){
                    const V W=Seat+U*(K*5.5);
                    Rod(Forged,W-D*17.,W+D*17.,1.7,5);
                    Rod(Forged,W+D*15.,W+D*21.+H*36.,.92,5);
                }
                for(double T:{-17.,17.})Rod(Forged,Seat+T*D-U*18.,Seat+T*D+U*18.,1.45,6);
                const V Top=Seat+D*21.+H*36.;
                Rod(Forged,Top-U*18.,Top+U*18.,1.9,6);
            }
        }
        // Recessed side cases with original geometric poster artwork.
        for(int Side=0;Side<2;++Side){
            const double S=Side?1.:-1.;
            const V Start=At(V(S*618,-219,0)),T=S*Out;
            Frame(Start,Start+T*100.);
            Box(HonedLimestone,-232,232,-1,2,4140,4445);
            for(int I=-47;I<=47;++I)Box(I%7?Canvas:Chalk,I*4.9-.44,I*4.9+.44,2,3,4142,4444);
            Box(Brass,-212,212,3,10,4218,4388);
            Box(LitShade,-208,208,10,11,4222,4384);
            for(int J=0;J<5;++J){
                const double X=-161.+80.*J;
                const int N=J+Side*5;
                const int Paper[]={RailBlue,Amber,RedMetal,Pine,Myrtle,Graphite,RedCedar,Linen,OchreBrick,DeepGlass};
                Box(Paper[N],X-35,X+35,11,12,4231,4376);
                if(N==9){
                    Letter(TEXT("REX"),V(X,14,4319),20,FColor(235,82,60));
                    Letter(TEXT("HEUTE"),V(X,14,4270),9,FColor::White);
                    continue;
                }
                Rod(Paper[(N+3)%9],V(X,12,4338),V(X,13,4338),27.,18);
                Rod(N%2?Brass:Chalk,V(X-26,14,4308),V(X+26,14,4358-N*4),3.,6);
                Box(Linen,X-33,X+33,12,13,4234,4276);
                for(int K=0;K<7;++K)Box(K?Graphite:RedMetal,X-28,X+28-(K*N)%19,13,14,4268-5*K,4270-5*K);
            }
            Patina(TEXT("WallScuffs_02"),V(3,3,4173),183,46,1,.29);
            Frame(Centre,Centre+AxisX*100.);
        }
        // Warm strip of hand-set programme titles beneath a deeply ribbed sign.
        for(double S:{-1.,1.}){
            const double X=S*630.;
            Box(GraniteBase,X-19,X+19,3,19,4055,4466);
            Box(WarmAshlar,X-21,X+21,4,23,4417,4471);
            Patina(TEXT("RisingDamp_01"),V(X,19,4180),37,90,1,.33);
        }
        Box(Lead,-636,636,0,58,4441,4518);
        Box(LitShade,-613,613,58,60,4447,4508);
        Letter(TEXT("AARELICHT     DER LETZTE KURS     NACHTZUG"),V(0,62,4478),45,FColor(26,24,28));
        Box(HonedLimestone,-649,649,.5,14,4518,5933);
        for(int J=-16;J<=16;++J)Box(PaleStone,J*38.-.82,J*38.+.82,14,15,4518,4723);
        for(int J=0;J<13;++J)Box(Alloy,-640+J*98,-544+J*98,2,63,4512,4524);
        // Continuous bent-tube strokes. The shadows sit behind the red lacquer.
        auto Tube=[&](double U,std::initializer_list<FVector2D> Points){
            V Last=V::ZeroVector;
            for(auto P:Points){
                const V End(U+P.X,28,4557+P.Y);
                if(!Last.IsNearlyZero()){
                    const V D=(End-Last).GetSafeNormal();
                    Rod(Graphite,Last-V(0,8,5)-2.*D,End-V(0,8,5)+2.*D,7.3,5);
                    Rod(RedMetal,Last-2.*D,End+2.*D,6.7,7);
                    Rod(Vermilion,Last+V(0,5,1),End+V(0,5,1),2.8,5);
                }
                Last=End;
            }
        };
        Tube(-502,{{104,79},{82,70},{60,74},{57,87},{75,98},{110,105},{129,100},{127,85},{105,66},{77,59},{48,62},{35,75},{40,92},{69,112},{103,118},{126,118},{112,125},{80,125},{45,115},{15,95},{0,68},{-2,41},{10,21},{33,10},{66,9},{97,20},{128,38},{163,68}});
        Tube(-344,{{6,68},{-3,39},{-3,20},{10,13},{33,22},{69,67},{53,9},{81,41},{117,65},{125,58},{116,28},{120,15},{142,17},{176,37},{202,49},{216,66},{202,72},{182,64},{163,41},{165,22},{190,10},{225,13},{263,36}});
        Tube(-330,{{1,95},{8,101}});
        Tube(-143,{{0,89},{32,111}});
        Tube(32,{{7,4},{34,111}});
        Tube(32,{{1,89},{28,116},{61,128},{109,129},{136,118},{139,96},{123,79},{89,69},{22,65},{58,42},{119,14},{169,9},{211,16},{239,33},{254,56},{250,69},{235,74},{211,66},{195,50},{194,29},{207,17},{243,10},{286,16},{361,67}});
        Tube(316,{{-6,66},{19,57},{81,17},{105,14},{152,36}});
        Tube(325,{{-6,8},{86,68}});
        for(int J=0;J<4;++J){
            const double Z=4729.+J*300.;
            Box(WarmAshlar,-648,648,14,24,Z-7,Z+8);
            for(int I=-1;I<=1;++I){
                const double X=440.*I;
                QuartierWindow(X,19,Z+13,I?121:181,212,I?2:3,J*3+I+1);
                if((J+I)%2)Patina(TEXT("SillDrip_02"),V(X+17,14,Z-39),82,58,1,.28);
            }
            for(double X:{-328.,-146.,146.,328.})Box(PaleStone,X-4,X+4,14,16,Z+8,Z+286);
        }
        Box(Zinc,-652,652,0,109,5920,5940);
        auto Smudge=[&](const TCHAR* Name,V P,double W,double H,float Alpha){
            SLRegion::ApplyPatina(Host,Name,At(P),FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),W,H,4.,2,Alpha);
        };
        Smudge(TEXT("PaverCracked_03"),V(276,-63,4141),48,43,.52f);
        Smudge(TEXT("CoffeeStain_02"),V(-448,-258,4141),35,32,.45f);
        Smudge(TEXT("GumStains_03"),V(-216,-51,4141),65,62,.44f);
        Glow(V(0,-833,4590),1750.f,773.f,3450.f,2600.f);
        Glow(V(0,-1206,4380),820.f,440.f,3060.f,2390.f);
        Glow(V(0,-252,4372),690.f,644.f,3620.f,2470.f);
    }
#endif
