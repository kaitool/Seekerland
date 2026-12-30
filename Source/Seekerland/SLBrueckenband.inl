// West-facing station block opposite the Welle. The source triangulation
// spans three different sill levels over the platforms. The upper floors
// follow one datum, independently of the road deck. No new walking surfaces.
    void Brueckenband()
    {
        if(!FApp::CanEverRender())return;
        Frame(V(-114152,-30543,5245),V(-109329,-13156,5245));
        const V Front(0,1,0);
        auto Skin=[&](int Id,double L,double R,double Y,double Z,double H){
            Face(Id,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),Front);
        };
        // Continuous window ribbons, deep reveals with sun blinds at
        // different heights and a folded return under every projecting sill.
        constexpr int Bays=48;
        const double Bay=Span/Bays;
        for(int Row=0;Row<5;++Row){
            const double Floor=Row*321.;
            const double Low=Floor+69.,High=Floor+279.;
            Skin(GraniteBase,2,Span-2,3,Floor,Low);
            Skin(PowderSteel,2,Span-2,4,High,Floor+321.);
            Skin(Zinc,2,Span-2,24,Low-10,Low);
            Face(BridgeSteel,V(2,3,Low),V(Span-2,3,Low),V(Span-2,24,Low),V(2,24,Low),V::UpVector);
            Face(Graphite,V(2,4,High),V(Span-2,4,High),V(Span-2,24,High),V(2,24,High),-V::UpVector);
            for(int I=0;I<Bays;++I){
                const double L=I*Bay,R=L+Bay;
                const int State=(I*17+Row*11+I/3)%23;
                const int Pane=State<3?RailShade:State<11?FactoryGlass:RailBlue;
                Skin(Pane,L+1,R-1,5,Low,High);
                if(State%4!=0){
                    const double Drop=19.+(State*31)%122;
                    Skin(State%5?SageMetal:Lamella,L+6,R-6,8,High-Drop,High);
                    Skin(Alloy,L+6,R-6,10,High-Drop-4,High-Drop);
                }
                Skin(Lead,L+1,R-1,14,Low+47,Low+53);
                Skin(PowderSteel,L+Bay*.5-4,L+Bay*.5+4,15,Low,High);
            }
        }
        for(int I=0;I<=Bays;++I){
            const double X=FMath::Clamp(I*Bay,18.,Span-18.);
            if(I%4){
                Box(Lead,X-7,X+7,3,21,0,1606);
                continue;
            }
            // Eased arrises on the wide piers. Keep the narrow fins recessed.
            Skin(HonedLimestone,X-12,X+12,42,0,1606);
            for(double S:{-1.,1.}){
                V A(X+12*S,42,0),B(X+18*S,35,0),C(X+18*S,3,0),Z(0,0,1606);
                Face(PolishedSill,A,B,B+Z,A+Z,V(S,1,0));
                Face(GraniteBase,B,C,C+Z,B+Z,V(S,0,0));
            }
        }
        Box(BridgeSteel,0,Span,1,48,1606,1634);
        Box(Zinc,0,Span,3,52,1606,1612);

        // The lower showroom exists only between the two surveyed steps.
        // Curve its metal brow over groups of three windows. The arc is
        // tangent to the next group at the joint and casts a real shadow.
        Frame(V(-113384,-27774,4824),V(-111042,-19333,4824));
        const double Pitch=Span/8.;
        Skin(GraniteBase,0,Span,3,0,72);
        Skin(BridgeSteel,0,Span,5,347,421);
        for(int I=0;I<8;++I){
            const double X=I*Pitch;
            for(int J=0;J<3;++J){
                const double L=X+Pitch*J/3,R=L+Pitch/3;
                Skin((J+I)%4?ShopPane:DeepGlass,L+1,R-1,6,72,347);
                Skin(Brass,L+1,R-1,9,151,156);
                Box(Lead,L,L+9,4,26,66,350);
                Skin(Zinc,L,L+8,27,70,348);
            }
            auto Eave=[&](int K){
                const double T=K/12.;
                const double Arc=.5-.5*FMath::Cos(2.*UE_DOUBLE_PI*T);
                return V(X+Pitch*T,56.+72.*Arc,357.+25.*Arc);
            };
            for(int K=0;K<12;++K){
                const V A=Eave(K),B=Eave(K+1),H(0,0,20);
                const V C(B.X,6,359),D(A.X,6,359);
                Face(Lamella,A,B,C,D,-V::UpVector);
                Face(Zinc,A+H,B+H,C+H,D+H,V::UpVector);
                Face(BridgeSteel,A,B,B+H,A+H,Front);
                Rod(Alloy,A+H,B+H,3.,6);
            }
            if(I==1 || I==6){
                const double U=X+Pitch*.5;
                Box(SbbBlue,U-182,U+182,11,26,221,319);
                Box(Vermilion,U-182,U-153,26,30,221,319);
                Letter(TEXT("Bern"),V(U+12,28,271),75,FColor::White);
            }
        }
    }
