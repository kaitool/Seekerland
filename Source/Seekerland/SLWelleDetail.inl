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
