// Altenbergstrasse 4. Landhaus lettering and chamfer from the street;
// Pêle-Mêle bar references: Bern Welcome, Hotelbar. The screened return
// and garden service door are an interpretation for the playable route.
#if defined(SL_QUARTIER_TRIM)
            if((Site.X>=52526 && Site.X<=53290 && FMath::Abs((Site.X-52526)*1026-(Site.Y+37816)*764)<1300) ||
               (Site.X>=53317 && Site.X<=53613 && FMath::Abs((Site.X-53317)*51-(Site.Y+36754)*296)<345) ||
               (Site.X>=53613 && Site.X<=54751 && FMath::Abs((Site.X-53613)*780+(Site.Y+36703)*1125)<1700))continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==50400 && Y==-37800){
                TArray<int32,TInlineAllocator<9>> Wings;
                int32 Bands[3]={};
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    int32 Mask=7;
                    for(int K=0;K<3;++K){
                        const FVector Q=P[Indices[I+K]]+FVector(X,Y,0);
                        if(Q.X<52526 || Q.X>53290 || FMath::Abs((Q.X-52526)*1026-(Q.Y+37816)*764)>=1300)Mask&=6;
                        if(Q.X<53317 || Q.X>53613 || FMath::Abs((Q.X-53317)*51-(Q.Y+36754)*296)>=345)Mask&=5;
                        if(Q.X<53613 || Q.X>54751 || FMath::Abs((Q.X-53613)*780+(Q.Y+36703)*1125)>=1700)Mask&=3;
                    }
                    if(Mask){Wings.Add(I);++Bands[Mask==1?0:Mask==2?1:2];}
                }
                if(Bands[0]==2 && Bands[1]==5 && Bands[2]==2){
                    TArray<int32> Kept;
                    for(int32 I=0;I+2<Indices.Num();I+=3){
                        if(!Wings.Contains(I)){Kept.Append(&Indices[I],3);continue;}
                        WellFragments(&Indices[I],Kept,[](FVector Q,int Edge){
                            return Edge==0?Q.Z-518.:Edge==1?805.-Q.Z:1.;
                        });
                    }
                    Indices=MoveTemp(Kept);
                }
            }
#else
    void PeleMele()
    {
        const V A(52526,-37816,0),B(53290,-36790,0),C(53317,-36754,0);
        const V D(53613,-36703,0),E(54751,-37492,0),Up=V::UpVector,N=V::RightVector;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(A,B);
        // Faceted floor meets the two sides of the splayed entrance.
        for(double H:{540.,829.}){
            const V Side=H<600?Up:-Up;
            Face(Slate,V(0,-1243,H),V(1325,-1243,H),V(1325,0,H),V(0,0,H),Side);
            Face(Slate,V(1325,-1243,H),V(1579,-1243,H),V(1543,-206,H),V(1325,0,H),Side);
        }
        Box(Stone,-1,56,-1270,0,295,835);
        Box(Stone,10,1580,-1270,-1242,195,835);
        Box(Stone,358,387,-1091,-524,540,830);
        Box(Stone,482,1000,-866,-780,540,643);
        Block(741,-727,577,232,33,38);
        // West terrace with an exposed stone apron and a second way out.
        Box(Slate,0,1211,0,304,262,540);
        Box(Stone,0,22,0,304,537,620);
        Box(Stone,0,925,273,304,540,605);
        for(int J=0;J<7;++J)Box(Stone,932,1148,304+34*J,338+34*J,365,525-15*J);
        for(double X:{938.,1142.})Block(X,423,523,128,5,46,V(0,238,-105));
        Block(1202,162,585,9,142,48);
        for(double X:{245.,645.}){
            Block(X,85,582,112,43,43);
            Block(X,-240,582,112,47,43);
        }
        for(double Y:{-640.,-970.})Block(1383,Y,582,47,112,43);
        Frame(C,D);
        Box(Stone,-4,65,-31,6,378,820);
        Box(Stone,235,304,-31,6,378,820);
        Box(Stone,65,235,-31,6,779,832);
        for(int J=0;J<4;++J)Box(Stone,47,253,35*J,35*J+35,359,540-17*J);
        auto Panel=[&](int M,double L,double R,double Y,double Z,double H){
            Face(M,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),N);
        };
        // Rebuilt reveals and solid window stops on both sides. Retain all
        // upper survey walls and the sloping attic mesh.
        for(int K=0;K<2;++K){
            if(K)Frame(D,E);else Frame(A,B);
            const double Xs[]={K?207.:205.,K?478.:518.,K?751.:685.,K?1024.:1040.};
            double Last=-2;
            for(int I=0;I<4;++I){
                const double X=Xs[I],R=!K && I==3?91.:61.;
                const bool Door=!K && I==3;
                Box(Stone,Last,X-R,-33,4,216,834);
                if(!Door){
                    Box(Stone,X-R,X+R,-33,4,216,607);
                    Block(X,-14,695,R,18,90);
                }
                Box(Stone,X-R,X+R,-33,4,782,834);
                Last=X+R;
                if(!Draw)continue;
                for(double S:{-1.,1.})Box(WalnutSeat,X+R*S-4,X+R*S+4,-34,10,Door?540:607,787);
                Box(Oak,X-R,X+R,-31,12,776,789);
                if(!Door){
                    Panel(ShopPane,X-R,X+R,-4,607,776);
                    Face(ShopPane,V(X-R,-5,607),V(X+R,-5,607),V(X+R,-5,776),V(X-R,-5,776),-N);
                    Box(Oak,X-2,X+2,-9,6,607,775);
                    Box(Oak,X-R,X+R,-9,6,729,734);
                    Box(PolishedSill,X-R-9,X+R+9,-34,20,595,608);
                }
            }
            Box(Stone,Last,Span+3,-33,4,216,834);
            if(!Draw)continue;
            Panel(AgedLime,0,Span,6,833,1581);
            for(int J=0;J<9;++J)Panel(GraniteBase,Last,Span-3,4.5,556+31*J,557+31*J);
            Box(CutStone,0,Span,4,27,831,853);
            for(int I=0;I<4;++I){
                const double X=Xs[I];
                for(int J=0;J<2;++J){
                    const double H=930.+J*321;
                    Box(HonedLimestone,X-72,X+72,6,24,H-14,H+207);
                    QuartierWindow(X,24,H,103,194,2,9+I+J);
                    Box(Louvres,X-53,X+53,33,38,H+(J==0 && I==2?103:172),H+194);
                    if(!J)Box(CutStone,X-81,X+81,16,42,H+207,H+223);
                }
                for(int J=0;J<2;++J)Box(CutStone,X-75,X+75,25,40,911+321*J,923+321*J);
            }
            Box(KilnRed,0,Span,6,15,1507,1544);
            Box(HonedLimestone,0,Span,8,52,1544,1556);
            Rod(Zinc,V(0,61,1569),V(Span,61,1569),7.);
            for(double X:{42.,Span-42.}){
                Rod(Copper,V(X,24,462),V(X,24,1540),5.);
                Patina(TEXT("WaterStain_02"),V(X,7,1080),81,408,2,.24);
            }
            for(double X:{111.,359.,885.}){
                Rod(Forged,V(X,5,749),V(X,36,749),2.8);
                Rod(LitRoom,V(X,31,749),V(X,49,749),12,16);
            }
            Letter(K?TEXT("L A N D H A U S"):TEXT("R E S T A U R A N T"),V(630,10,884),39,FColor(52,65,70));
            for(int J=0;J<56;++J){
                const double L=64.+20*J;
                const int Cloth=J%4?Myrtle:Linen;
                Face(Cloth,V(L,17,822),V(L+20,17,822),V(L+20,127,802),V(L,127,802),Up);
                Panel(Cloth,L,L+20,127,788,802);
            }
            Rod(Alloy,V(63,126,801),V(1185,126,801),2.8);
        }
        Frame(D,E);
        for(double X:{160.,522.,871.})Block(X,300,X<300?526.:X<700?535.:547.,42,40,39);
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        // Triangular dormers seated in the scanned mansard; projecting
        // cheeks continue back into the roof instead of floating above it.
        for(int K=0;K<2;++K){
            if(K)Frame(D,E);else Frame(A,B);
            for(int I=0;I<(K?4:3);++I){
                const double X=K?207.+I*272.:205.+I*418.;
                Box(Graphite,X-71,X+71,-136,-27,1601,1780);
                QuartierWindow(X,-27,1629,85,126,2,8);
                Face(PowderSteel,V(X-80,-26,1778),V(X+80,-26,1778),V(X+1,-26,1829),V(X-1,-26,1829),N);
                for(double S:{-1.,1.})
                    Face(Graphite,V(X,-14,1830),V(X+S*82,-14,1781),V(X+S*82,-152,1781),V(X,-152,1830),Up);
            }
        }
        Frame(C,D);
        Panel(AgedLime,0,300,6,832,1577);
        for(double X:{35.,265.}){
            Box(CutStone,X-27,X+27,4,22,510,1549);
            for(int J=0;J<18;++J)Panel(GraniteBase,X-27,X+27,23,538+55*J,539+55*J);
        }
        for(double X:{66.,234.})Box(WalnutSeat,X-6,X+6,-25,13,540,786);
        Box(WalnutSeat,60,240,-21,12,775,790);
        Letter(TEXT("Pêle-Mêle"),V(150,14,814),26,FColor(239,228,184));
        QuartierWindow(150,6,909,117,216,2,7);
        QuartierWindow(150,6,1251,111,194,2,4);
        Box(PolishedSill,22,278,6,108,881,904);
        for(double X:{57.,243.})Rod(CutStone,V(X,12,818),V(X,89,887),11);
        for(double H:{913.,976.}){
            Rod(Forged,V(28,104,H),V(272,104,H),2.);
            for(double X:{28.,272.})Rod(Forged,V(X,104,H),V(X,16,H),2.);
        }
        for(int J=0;J<=20;++J){
            const double X=28.+12.2*J;
            Rod(Forged,V(X,104,904),V(X,104,976),1.3,6);
            if(J%2)Rod(Brass,V(X,104,959),V(X,108,959),4.8,14);
        }
        for(int J=0;J<4;++J)Box(PolishedSill,47,253,35*J+31,35*J+38,537-17*J,541-17*J);
        Frame(D,E);
        for(double X:{160.,522.,871.}){
            const double H=X<300?526.:X<700?535.:547.;
            Box(GraniteBase,X-44,X+44,257,343,H-60,H+26);
            QuartierProp(TEXT("/Game/A_Surface_Footstep/Geometry/SM_Bush.SM_Bush"),V(X,300,H+25),130.,X,114.);
        }
        Frame(A,B);
        // Vine screen and tables, leaving a clear path behind the chairs.
        Box(GraniteBase,0,1210,304,305,270,538);
        Face(ConcourseGranite,V(20,5,540.8),V(1210,5,540.8),V(1210,303,540.8),V(20,303,540.8),Up);
        for(int I=0;I<10;++I){
            const double X=47.+92*I;
            QuartierProp(TEXT("/Game/A_Surface_Footstep/Geometry/SM_Bush.SM_Bush"),V(X,287,604),88.+I%4*7,39.*I,119.);
            if(I%3==0)Rod(Forged,V(X,287,596),V(X,287,753),2.);
        }
        Rod(Myrtle,V(47,287,748),V(875,287,748),3.);
        for(double X:{938.,1142.}){
            Rod(Forged,V(X,304,626),V(X,542,521),3.);
            for(int J=0;J<4;++J)Rod(Forged,V(X,304+79*J,529-35*J),V(X,304+79*J,626-35*J),2.);
        }
        Rod(Forged,V(1202,14,625),V(1202,304,625),3.);
        for(int J=0;J<9;++J)Rod(Forged,V(1202,14+36*J,540),V(1202,14+36*J,625),1.8,6);
        auto TableSet=[&](double X,double Y,bool Turn){
            const double R=Turn?42.:59.,T=Turn?59.:42.;
            Box(Oak,X-R,X+R,Y-T,Y+T,614,619);
            for(double S:{-1.,1.}){
                for(double H:{-1.,1.})Rod(WalnutSeat,V(X+S*(R-8),Y+H*(T-8),540),V(X+S*(R-8),Y+H*(T-8),614),3.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"),V(X+(Turn?0.:S*84.),Y+(Turn?S*84.:0.),540),
                    90.,(Turn?90.:0.)+(S<0.?0.:180.),53.);
            }
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X-13,Y,619),11.,53.,15.);
        };
        for(double X:{245.,645.}){TableSet(X,85,false);TableSet(X,-240,false);}
        TableSet(1383,-640,true);TableSet(1383,-970,true);
        // Open bar, bottle rail, four chrome stools, side passage behind
        // the partition. Table and stool bodies were reserved on the server.
        Face(WalnutSeat,V(44,-1241,541),V(1320,-1241,541),V(1320,-27,541),V(44,-27,541),Up);
        Face(WalnutSeat,V(1320,-1241,541),V(1542,-1241,541),V(1509,-219,541),V(1320,-27,541),Up);
        Box(PowderSteel,481,1001,-867,-779,541,644);
        Box(Graphite,475,1007,-879,-761,644,651);
        for(int J=0;J<4;++J){
            const double X=547.+126*J;
            Rod(Recess,V(X,-724,607),V(X,-724,614),20,16);
            for(int K=0;K<4;++K){
                const double T=PI*.5*K;
                const V Off(FMath::Cos(T),FMath::Sin(T),0),P(X,-724,541);
                Rod(Alloy,P+Off*21.,P+Up*66.+Off*14.,1.55,6);
                Rod(Alloy,P+Off*19.+Up*25.,P+V(-Off.Y,Off.X,0)*19.+Up*25.,1.3,5);
            }
        }
        Box(AgedLime,389,1212,-1242,-1239,541,826);
        for(double Z:{632.,694.,752.}){
            Box(WalnutSeat,483,950,-1239,-1215,Z,Z+5);
            for(int I=0;I<6;++I)
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2.SM_Winebottle_2"),V(553+53*I,-1227,Z+5),34.,I*57.,13.);
        }
        Box(Oak,94,320,-1241,-1224,635,788);
        Panel(Graphite,101,313,-1223,641,781);
        Letter(TEXT("PLAT DU JOUR"),V(207,-1220,751),18,FColor(230,223,194));
        for(int J=0;J<6;++J)Panel(Linen,125,248+J%3*13,-1221,657+12*J,659+12*J);
        for(double X:{177.,1140.})Glow(V(X,-460,765),1370.f,661.f,3050.f);
        Glow(V(710,-975,785),910.f,507.f,2940.f);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
