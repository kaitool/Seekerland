    template<typename FVisitor>
    static void KioskWalls(FVisitor&& Kiosk)
    {
        Kiosk(V(-82.65,1025.33,0),V(-83.32,1625.06,0),TEXT("Kiosk    Bern HB Welle"));
        Kiosk(V(221.10,-2874.82,0),V(-110.51,-2858.03,0),TEXT("Kaffee   |   Brezel"));
    }

    void WelleDetail()
    {
        // Welle 547.48 m. These panels follow the surveyed accessible deck polygons.
        // The underlying deck owns all floor collision. Leave the stair openings clear.
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            auto Pave=[&](int Id,double L,double R,double A,double B,double Z){
                Face(Id,V(L,A,Z),V(R,A,Z),V(R,B,Z),V(L,B,Z),V::UpVector);
            };
            Pave(Concrete,-654,-112,-4430,4370,.52);
            Pave(Concrete,261,656,-4430,4370,.52);
            Pave(Concrete,-112,261,-4430,-2880,.52);
            Pave(Concrete,-112,261,-2538,1021,.52);
            Pave(Concrete,-112,261,1630,4370,.52);
            Pave(Concrete,656,1658,2787,3413,.52);
            for(double Y=-4270.;Y<4340.;Y+=286.){
                Pave(Lead,-654,-112,Y,Y+1.1,.68);
                Pave(Lead,261,656,Y,Y+1.1,.68);
                if((Y< -2881. || Y> -2538.) && (Y<1019. || Y>1630.))Pave(Lead,-112,261,Y,Y+1.1,.68);
            }
            auto Drain=[&](double X,double A,double B){
                if(A+10.>=B)return;
                Pave(Zinc,X-9,X+9,A,B,.74);
                for(double D:{-5.,0.,5.})Pave(Recess,X+D-1.,X+D+1.,A,B,.89);
                for(double Y=A+32.;Y<B-2.;Y+=56.)Pave(Alloy,X-8,X+8,Y,Y+2.,1.06);
            };
            Drain(637,-4420,2764); Drain(637,3437,4350);
            double Last=-4418.;
            for(int I=0;I<6;++I){
                if(I==2){Drain(-639,Last,-1844);Last=-1324.;}
                Drain(-639,Last,Island(I)-154.);Last=Island(I)+154.;
            }
            Drain(-639,Last,4355.);

            // White attention fields beside the six open stairs, separated by the
            // actual west rail returns. They end before the longitudinal guides.
            // Midpoints of the six transverse fields in Welle(), not the slightly
            // offset lift centres. Each short spur terminates at its own guide.
            constexpr double Junction[]={-4261.5,-2378.5,-822.,734.5,2238.,3801.};
            for(int I=0;I<6;++I){
                const double Y=Island(I),Door=Y+132.;
                for(double T:{-16.,16.})for(int J=-1;J<=1;++J){
                    const double D=Junction[I]+T+J*6.;
                    Pave(Canvas,-553,-349,D-1.55,D+1.55,1.13);
                }
                Pave(GraniteBase,-652,-553,Y-142,Y+142,.81);
                Pave(Zinc,-654,-649,Y-145,Y+145,.95);
                for(int N=0;N<14;++N){
                    const double X=-644.+N*6.4;
                    Pave(Canvas,X,X+3.1,Y-137,Y+137,1.13);
                }
                // Two lift sills, inset guide channels and a flamed stone apron.
                Pave(HonedLimestone,-22,194,Door+13,Door+111,.86);
                Pave(Zinc,-6,178,Door+13,Door+32,1.06);
                for(double D:{17.,24.})Pave(Graphite,-5,177,Door+D,Door+D+2.3,1.28);
                for(double X:{13.,86.,159.})Pave(Grey,X,X+.95,Door+33,Door+110,1.04);
                for(int J=-3;J<=3;++J)
                    Pave(Canvas,52,120,Door+71+8*J,Door+74+8*J,1.31);
                for(double D:{0.,6.,12.})Pave(Canvas,122,375,Door+65+D,Door+68+D,1.26);
                // Lower return panels, door seals and small wear plates below the buttons.
                for(double X:{44.,128.})Box(BridgeSteel,X-39,X+39,Door+11,Door+12.5,3,19);
                Box(Graphite,84,88,Door+11,Door+12,4,211);
                Box(Zinc,182,210,Door+11,Door+12,15,78);
                for(int J=0;J<4;++J)Box(Lead,187,205,Door+12,Door+12.7,64+J*3,65+J*3);
            }
            // Station approach from Schanzenbruecke. Stone nosings, flexible
            // movement joints and an inset service plate. The middle lane stays clear.
            for(double Y:{2791.,3355.}){
                Pave(GraniteBase,657,1656,Y,Y+53.,.81);
                for(int J=1;J<10;++J)Pave(Graphite,656.+100*J,657.+100*J,Y,Y+53.,1.08);
            }
            for(double X:{686.,1598.}){
                Pave(Graphite,X,X+14.,2789,3410,1.17);
                for(double D:{0.,11.})Pave(Zinc,X+D,X+D+3.,2789,3410,1.39);
            }
            Pave(Graphite,1294,1376,2865,2947,.89);
            Pave(BridgeSteel,1298,1372,2869,2943,1.11);
            for(int J=0;J<8;++J)Pave(Zinc,1303+J*8.,1305+J*8.,2874,2938,1.31);
            for(double X:{1300.,1364.})Pave(Recess,X,X+5,2899,2913,1.46);

            // Rubber arcs at turns and broken fragments at a few expansion joints.
            // A repeatable distribution leaves the two white guide tracks untouched.
            FRandomStream Footwear(54748);
            for(int I=0;I<32;++I){
                const double X=(I%2? -197.:502.)+Footwear.FRandRange(-36.f,36.f);
                const double Y=-4270.+I*269.+Footwear.FRandRange(-50.f,50.f);
                const double R=Footwear.FRandRange(7.f,18.f),T=Footwear.FRandRange(0.f,6.28f);
                auto Mark=[&](int J,double W){
                    return V(X+(R+W)*FMath::Cos(T+.29*J),Y+(R+W)*FMath::Sin(T+.29*J),.91);
                };
                for(int J=0;J<4;++J)
                    Face(I%3?Grey:Graphite,Mark(J,0),Mark(J+1,0),Mark(J+1,J==3?.22:1.1),Mark(J,.8),V::UpVector);
                if(I%4==0){
                    const double V0=-4270.+I*286.;
                    Face(Grey,V(X,V0,.87),V(X+13,V0-1.4,.87),V(X+16,V0+1,.87),V(X+8,V0+2.6,.87),V::UpVector);
                }
            }
            // Glass-fronted yellow departure sheets clipped to the lift mullions.
            // Cases stay inside the footprint of the two outer steel posts.
            for(int I:{1,3,4}){
                const double Y=Island(I)-9.;
                Box(BridgeSteel,220,228,Y-63,Y+63,96,216);
                Box(Amber,228,229,Y-59,Y+59,100,212);
                Box(SbbBlue,229,230,Y-59,Y+59,195,212);
                auto Print=[&](int Id,double X,double L,double R,double B,double T){
                    Face(Id,V(X,L,B),V(X,R,B),V(X,R,T),V(X,L,T),V::ForwardVector);
                };
                for(int C=0;C<3;++C){
                    const double T=Y-54+C*37.;
                    Print(Honey,229.5,T,T+34,103,193);
                    for(int N=0;N<15;++N){
                        const double Z=188.-5.8*N;
                        const int Ink=N%5?Graphite:SbbBlue;
                        Print(Ink,230.,T+1,T+7,Z-1.6,Z);
                        Print(Ink,230.,T+9,T+33-(N+2*C)%5,Z-1.2,Z);
                    }
                }
                Face(ShopPane,V(231,Y-59,100),V(231,Y+59,100),V(231,Y+59,212),V(231,Y-59,212),V::ForwardVector);
                const V Run=Along,Cross=Out;
                Along=-Cross; Out=Run;
                Letter(TEXT("Abfahrt   /   Départ"),V(-Y,232,203.5),10.,FColor::White);
                Along=Run; Out=Cross;
            }
        }
        // Street-level observations: accessible retail counters, brushed steel, light boxes.
        // Survey walls are retained behind both cabinets, including on dedicated servers.
        {
            auto Kiosk=[&](V A,V B,const TCHAR* Title){
                const V Home=Origin,Run=Along,Cross=Out;
                const double Width=Span;
                Frame(At(A),At(B));
                const double L=4.,R=Span-4.,M=Span*.5;
                Block(M,18.,52.,M-4.,18.,53.);
                if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                    auto Front=[&](int Id,double X,double Y,double D,double Z,double Top){
                        Face(Id,V(X,D,Z),V(Y,D,Z),V(Y,D,Top),V(X,D,Top),V::RightVector);
                    };
                    Box(Recess,L,R,1,4,0,313);
                    Box(BridgeSteel,L,R,5,31,10,94);
                    for(double X=L+6.;X<R-2.;X+=6.)Front(Lead,X,X+1.6,31.7,12,92);
                    Box(Zinc,L,R,3,36,94,101);
                    Box(Alloy,L-2,R+2,1,56,249,278);
                    Box(BridgeSteel,L,R,1,10,278,314);
                    Front(SbbBlue,L,R,57,253,274);
                    Front(Canvas,L,R,58,253,255);
                    Letter(Title,V(M,59,264),14.,FColor::White);
                    for(double X=M-80.;X<=M+80.;X+=80.){
                        Box(Lead,X-23,X+23,6,52,245,249);
                        Box(Honey,X-21,X+21,8,50,244,245);
                    }
                    for(double X:{L+3.,R-3.})Box(Zinc,X-3,X+3,4,34,98,249);
                    for(double X:{L+8.,R-89.}){
                        for(int Row=0;Row<5;++Row){
                            const double Z=101.+Row*26.;
                            Box(Oak,X,X+81,5,28,Z,Z+3);
                            for(int N=0;N<6;++N){
                                const double P=X+2.+13.*N;
                                const int Shade=(N/2+Row)%4;
                                Front(Shade==0?Vermilion:Shade==1?Myrtle:Shade==2?Brass:RailBlue,
                                      P,P+11,20,Z+3,Z+17+(N*3+Row)%7);
                                Front(Canvas,P+1,P+10,21,Z+7,Z+11);
                            }
                        }
                        Front(ShopPane,X,X+81,30,103,231);
                    }
                    Front(Lead,L+92,R-92,5,103,243);
                    Front(Recess,L+99,R-99,6,177,236);
                    for(int Row=0;Row<5;++Row){
                        const double Z=184.+Row*9.;
                        Front(Linen,L+108,L+132+Row%3*7,7,Z,Z+2.);
                        Front(Linen,R-124,R-107,7,Z,Z+2.);
                    }
                    // Glazed bakery case and espresso machine on the recessed shelf.
                    Box(WalnutSeat,M-66,M+15,8,34,101,107);
                    for(double X:{M-65.,M+14.})Box(Zinc,X-1,X+1,9,33,107,159);
                    for(int Row=0;Row<2;++Row){
                        const double Z=107.+24.*Row;
                        Box(Alloy,M-64,M+13,10,32,Z,Z+2);
                        for(int J=0;J<5;++J){
                            const double X=M-56.+J*15.;
                            const double Radius=4.6+((J+Row)%3)*.42;
                            Rod(Row?Amber:Oak,V(X,14.,Z+2+Radius),V(X,27.,Z+2+Radius),Radius,14);
                            Rod(Linen,V(X-2,16,Z+2+2*Radius),V(X+2,22,Z+2+2*Radius),.82,4);
                        }
                        Front(Canvas,M-59,M-44,33,Z+1,Z+6);
                        Box(Honey,M-63,M+13,22,30,Z+22,Z+23);
                    }
                    Box(PowderSteel,M-66,M+15,8,34,155,159);
                    Front(ShopPane,M-64,M+13,34,107,155);
                    // Distinct product mix at the two counters. Pretzels hang on the
                    // northern rack, the longer counter has a lit magazine display.
                    if(Span<400.){
                        for(int J=0;J<3;++J){
                            const double U=M-46.+J*21.;
                            Rod(Zinc,V(U,7,175),V(U,23,175),1.2,6);
                            auto Knot=[&](int N){
                                const double T=N*PI/7.;
                                return V(U+8.5*FMath::Sin(T),21+.62*FMath::Sin(2*T),
                                         170.5+6.7*FMath::Cos(T)-2.6*FMath::Cos(2*T));
                            };
                            for(int N=0;N<14;++N)Rod(Oak,Knot(N),Knot(N+1),1.45,5);
                            for(double S:{-1.,1.})Rod(Amber,Knot(S>0.?2:12),Knot(S>0.?9:5),1.15,5);
                        }
                    }else{
                        for(int J=0;J<5;++J){
                            const double U=M-160+J*18.;
                            Front(J%2?RailBlue:Vermilion,U,U+17,13,108,138);
                            Front(Canvas,U+1,U+16,14,130,136);
                            Front(Linen,U+2,U+15,14,113,119+J);
                        }
                        Box(Zinc,M-161,M-70,12,19,104,109);
                    }
                    // Card reader in front of the display, within the 36 cm counter lip.
                    Box(BridgeSteel,M-83,M-67,30.4,35.4,101,105);
                    Box(Graphite,M-83,M-67,31,35,104,121);
                    Front(Myrtle,M-82,M-68,35.4,112,120);
                    for(int Row=0;Row<3;++Row)for(int N=0;N<3;++N){
                        const double X=M-81.+N*4.3,Z=105.+Row*2.3;
                        Front(N==2 && !Row?Myrtle:Grey,X,X+3.,35.4,Z,Z+1.5);
                    }
                    Box(PowderSteel,M+22,M+64,9,31,101,106);
                    Box(BridgeSteel,M+23,M+63,10,16,105,145);
                    Box(Alloy,M+22,M+64,9,32,132,149);
                    Front(Recess,M+27,M+59,33,135,145);
                    for(double X:{M+33.,M+53.}){
                        Rod(Forged,V(X,24,132),V(X,24,125),2.4,6);
                        Rod(Canvas,V(X,24,106),V(X,24,118),5.,14);
                        Rod(Oak,V(X,24,118),V(X,24,118.4),4.,14);
                        Rod(Honey,V(X,33,140),V(X,34,140),2.,14);
                    }
                }
                Origin=Home;Along=Run;Out=Cross;Span=Width;
            };
            KioskWalls(Kiosk);
        }
        // At the solid back of the lifts: four sorted streams, a service hatch and key lock.
        for(int IslandId:{1,2,4,5}){
            const double D=Island(IslandId)-142.;
            // No units against a kiosk wall.
            if(D>-2880. && D< -2480.)continue;
            Block(86,D-29.,48.,76.,28.,48.);
            if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
            Box(BridgeSteel,10,162,D-56,D-2,2,92);
            Box(Zinc,9,163,D-57,D-1,92,96);
            Box(Lead,14,158,D-53,D-6,0,4);
            for(int J=0;J<4;++J){
                const double X=29.+38.*J;
                const int Tint[]={RailBlue,SbbBlue,Myrtle,Amber};
                Rod(Recess,V(X,D-29,96),V(X,D-29,96.5),13.,16);
                Box(Alloy,X-18.6,X+18.6,D-58,D-56,6,90);
                Box(Tint[J],X-7.,X+7.,D-58.7,D-58,7,89);
                Box(Canvas,X-5,X+5,D-59,D-58.7,72,78);
            }
            Box(Concrete,56,116,D-7,D,121,190);
            Box(Zinc,58,114,D-8,D-7,123,189);
            Box(RedMetal,68,96,D-8.5,D-8,177,183);
            Box(Forged,108,110,D-11,D-8,139,151);
        }
    }
