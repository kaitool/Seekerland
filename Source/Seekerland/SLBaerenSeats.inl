// Three crown centres from the existing 2 m raster. Keep the surveyed trees.
// The 67 cm stand-up offset in ServerBench clears the rounded steel subframe.
    void BaerenTreeSeats(){
        const V BankBases[]={{-61200,-10400,4221},{-62000,-10200,4227},{-61800,-9600,4221}};
        for(const V& Root:BankBases){
            Frame(Root,Root+V(133,1529,0));
            for(int J=0;J<4;++J){
                const double A=J*UE_PI/4.;
                Block(0,0,14.,130.,52.,32.,V(FMath::Cos(A),FMath::Sin(A),0.));
            }
            if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
            for(int J=0;J<8;++J){
                const double A=J*UE_PI/4.;
                const V U(FMath::Cos(A),FMath::Sin(A),0.),T(-U.Y,U.X,0.);
                auto Q=[&](double Radius,double Side,double H){return U*Radius+T*Side+V(0,0,H);};
                // Radial cuts and gaps between boards, with a bevel on the outside lip.
                for(int I=0;I<6;++I){
                    const double L=76.+I*9.72,R=L+9.,B=.41421356*L-.48,E=.41421356*R-.48;
                    const V P0=Q(L,-B,47.),P1=Q(L,B,47.),P2=Q(R,E,47.),P3=Q(R,-E,47.);
                    const V Depth(0,0,4.8),Edge(0,0,.65);
                    Face(WalnutSeat,P0,P1,P2-U*.6,P3-U*.6,V::UpVector);
                    Face(WalnutSeat,P2-U*.6,P3-U*.6,P3-Edge,P2-Edge,U+V::UpVector);
                    Face(WalnutSeat,P3-Edge,P2-Edge,P2-Depth,P3-Depth,U);
                    Face(WalnutSeat,P0,P1,P1-Depth,P0-Depth,-U);
                    Face(WalnutSeat,P0,P3,P3-Depth,P0-Depth,-T);
                    Face(WalnutSeat,P1,P2,P2-Depth,P1-Depth,T);
                }
                for(double S:{-1.,1.}){
                    Rod(PowderSteel,Q(78,S*27.,39),Q(131,S*27.,39),3.4,6);
                    const V Foot=Q(109,S*27.,-23);
                    Rod(PowderSteel,Foot,Q(109,S*27.,40),3.4,7);
                    Rod(BridgeSteel,Q(110,S*27.,23),Q(129,S*27.,39),1.9,6);
                    for(double D:{82.,128.})Rod(Zinc,Q(D,S*27.,46.8),Q(D,S*27.,47.24),.67,14);
                }
                const V A0=Q(73,-30.236,64),B0=Q(73,30.236,64);
                Rod(Zinc,A0,B0,1.78,8);
                Rod(PowderSteel,A0,A0-V(0,0,26),1.86,8);
                Rod(PowderSteel,Q(118,-48.88,34),Q(118,48.88,34),2.4,7);
            }
        }
    }
