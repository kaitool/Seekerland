    // Deck is the local slope used by RoadBridge. Keep vertical offsets below
    // the painted lines and leave both zebra crossings flush with the walk.
    template<class TDeck> void BridgeWear(const TDeck& Deck)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V Run=Axis((Deck(0,100,0)-Deck(0,0,0)).GetSafeNormal());
        const V Normal=V::CrossProduct(Along,Run).GetSafeNormal();
        const FRotator Angle=FRotationMatrix::MakeFromXZ(-Normal,Run).Rotator();
        auto Mark=[&](const TCHAR* Name,double X,double Y,double Length,double Width,float Strength){
            SLRegion::ApplyPatina(Host,Name,At(Deck(X,Y,.45)),Angle,Length,Width,1.1,2,Strength);
        };
        Mark(TEXT("TyreTreadPair_02"),2922,780,706,179,.22f);
        Mark(TEXT("TyreTreadPair_02"),2563,-2430,807,184,.16f);
        Mark(TEXT("PatchOverlap_02"),2905,-434,188,207,.54f);
        Mark(TEXT("PatchOverlap_02"),2493,1712,163,114,.38f);
        Mark(TEXT("GrimeCurbLine_01"),3263,1586,562,44,.41f);
        Mark(TEXT("GrimeCurbLine_01"),2238,-789,491,49,.29f);
        Mark(TEXT("LeafScatter_02"),3255,1027,184,53,.53f);

        // Saw cuts and broken bitumen beside repairs, with tapered ends.
        // Use shared non-colliding faces so cracks survive missing decal packs.
        FRandomStream Chips(4842);
        auto Seam=[&](double X,double Y,int Steps,double Drift){
            V P=Deck(X,Y,.76);
            double W=.08;
            for(int J=1;J<=Steps;++J){
                const V Q=Deck(P.X+Drift+Chips.FRandRange(-2.6f,2.6f),
                    P.Y+Chips.FRandRange(10.f,20.f),.76);
                const double Next=J==Steps?.08:Chips.FRandRange(.32f,.96f);
                Face(Graphite,P-V(W,0,0),P+V(W,0,0),Q+V(Next,0,0),Q-V(Next,0,0),V::UpVector);
                P=Q;W=Next;
            }
        };
        Seam(2811,-527,48,.14);Seam(3012,-430,28,-.29);
        Seam(2674,214,55,-.41);Seam(3167,1410,35,.13);
        Seam(2502,1805,28,.46);Seam(2574,-3175,52,-.37);

        // Dressed edge, angled arris and small open joints at the gutter.
        for(double Side:{-1.,1.}){
            const double X=2750.+Side*540.;
            for(double Y=-5870.;Y<4440.;Y+=96.){
                if(Y>2790. && Y<3500.)continue;
                const double End=Y+94.8,H=Chips.FRandRange(5.7f,6.1f);
                const V A=Deck(X,Y,H),B=Deck(X,End,H);
                const V Bevel(2.2*Side,0,1.8),Back(16*Side,0,0);
                Face(CutStone,Deck(X,Y,.48),Deck(X,End,.48),B,A,V(-Side,0,0));
                Face(PolishedSill,A,B,B+Bevel,A+Bevel,V::UpVector);
                Face(CutStone,A+Bevel,B+Bevel,B+Back,A+Back,V::UpVector);
                Face(Graphite,A+Back,B+Back,Deck(X+16*Side,End,2),Deck(X+16*Side,Y,2),V(Side,0,0));
            }
        }
    }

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
            Skin(Graphite,2,Span-2,20,Floor,Low);
            Skin(PowderSteel,2,Span-2,19,High,Floor+321.);
            Skin(Zinc,2,Span-2,24,Low-4,Low);
            Face(BridgeSteel,V(2,3,Low),V(Span-2,3,Low),V(Span-2,24,Low),V(2,24,Low),V::UpVector);
            Face(Graphite,V(2,3,High),V(Span-2,3,High),V(Span-2,24,High),V(2,24,High),-V::UpVector);
            for(int I=0;I<Bays;++I){
                const double L=I*Bay,R=L+Bay;
                const int State=(I*17+Row*11+I/3)%23;
                // Keep the view-dependent room at the back of the reveal.
                Skin(State%5?Glass:DeepGlass,L+1,R-1,3,Low,High);
                const double Mid=(L+R)*.5;
                Box(Graphite,Mid-2.3,Mid+2.3,3.5,18,Low,High);
                Box(PowderSteel,L+6,R-6,4,15,Low+47,Low+51);
                Skin(Zinc,L+6,R-6,15.6,Low+50,Low+51);
                if(State%4!=0){
                    // Sloped blind blades share the same batched finish as the
                    // street planting. Dark backing is visible in the slots.
                    const int Blades=3+(State*7)%18;
                    const double PitchZ=7.,Bottom=High-Blades*PitchZ;
                    Skin(Graphite,L+7,R-7,6,Bottom,High);
                    const int Shade=Row==4 && State==6?Terracotta:State%3?Thyme:Myrtle;
                    for(int K=0;K<Blades;++K){
                        const double Z=High-K*PitchZ;
                        Face(Shade,V(L+7,8,Z),V(R-7,8,Z),
                            V(R-7,12,Z-6.2),V(L+7,12,Z-6.2),Front);
                    }
                    Skin(Alloy,L+7,R-7,13,Bottom-3,Bottom);
                }
            }
        }
        for(int I=0;I<=Bays;++I){
            const double X=FMath::Clamp(I*Bay,18.,Span-18.);
            if(I%4){
                Box(Lead,X-6,X+6,3,27,0,1606);
                continue;
            }
            // Eased arrises on the wide piers. Keep the narrow fins recessed.
            Skin(BridgeSteel,X-12,X+12,42,0,1606);
            for(double S:{-1.,1.}){
                V A(X+12*S,42,0),B(X+18*S,35,0),C(X+18*S,3,0),Z(0,0,1606);
                Face(PolishedSill,A,B,B+Z,A+Z,V(S,1,0));
                Face(Graphite,B,C,C+Z,B+Z,V(S,0,0));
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
                // These bays have no physical interior behind the facade.
                Skin((J+I)%4?Glass:DeepGlass,L+1,R-1,6,72,347);
                if((J+I)%4){
                    const double Stop=76.+((I*5+J)%3)*9.;
                    Skin((I+J)%3?Lime:WarmAshlar,L+9,R-1,11,Stop,347);
                    for(double Z=Stop+36.;Z<344.;Z+=36.)
                        Skin(Grey,L+9,R-1,12,Z,Z+.6);
                    Skin(Zinc,L+9,R-1,13,Stop,Stop+3.);
                }
                Skin(Brass,L+1,R-1,14,151,154);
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
