// Aare shore. The two pockets use the surveyed gravel grades and the old
// bank wall. The boating gear and hydraulic display are local interpretations.
    static constexpr const TCHAR* BankLantern=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_06_Hanging_Lantern_Bollard_Post.SM_A_06_Hanging_Lantern_Bollard_Post");

    void ShoreLight(V Base,double Yaw){
        Rod(GraniteBase,Base-V(0,0,23),Base,18.,16);
        if(SLFab::Exists(BankLantern)){
            // The imported post has an off-centre stem. QuartierProp anchors
            // the bounds centre, so move it 13.13 cm towards the hanging lamp.
            QuartierProp(BankLantern,Base+FRotator(0,Yaw,0).Vector()*13.1338,222.51,Yaw,55.72);
        }else{
            Rod(PowderSteel,Base,Base+V(0,0,185),4.1,9);
            Rod(Brass,Base+V(0,0,185),Base+V(0,0,190),13.,12);
            Rod(LitShade,Base+V(0,0,190),Base+V(0,0,215),10.,10);
            Rod(Graphite,Base+V(0,0,215),Base+V(0,0,219),13.,14);
        }
    }

    void KiesuferRast(){
        Frame(V(43513,134500,0),V(43613,134500,0));
        // The two paths fork 5 m west of the rack. Keep their gravel clear.
        Block(0,0,567,197,43,69);
        Block(241,0,621,14,14,115);
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            ShoreLight(V(241,0,515),180.);
            for(double U:{-111.,111.}){
                Box(WornWood,U-5,U+5,-50,-40,491,654);
                Rod(Zinc,V(U,-45,653),V(U,-45,658),8.,10);
                for(double H:{531.,600.}){
                    Box(Oak,U-5,U+5,-43,41,H-8,H);
                    Rod(Lead,V(U,-31,H+1),V(U,31,H+1),2.4,7);
                    Rod(Zinc,V(U,-41,H-30),V(U,23,H-6),2.,6);
                }
            }
            // Smooth cross-sections with a raised bow, pronounced keel and
            // a contrasting spray rail. Shared end rings keep the seam shut.
            for(int Boat=0;Boat<2;++Boat){
                const int Paint=Boat?Vermilion:RailBlue;
                const double H=Boat?618.:549.;
                auto Hull=[&](double U,double A){
                    const double T=FMath::Clamp(U/198.,-1.,1.);
                    const double R=.022+.978*FMath::Pow(FMath::Max(0.,1.-T*T),.68);
                    return V(U,34.*R*FMath::Cos(A),H+15.5*R*FMath::Sin(A)+17.*T*T+4.*T*T*T);
                };
                auto Normal=[&](double U,double A){
                    const V Circ=Hull(U,A+.015)-Hull(U,A-.015);
                    const V Run=Hull(U+.2,A)-Hull(U-.2,A);
                    return V::CrossProduct(Circ,Run).GetSafeNormal();
                };
                constexpr int Sections=22,Sides=12;
                // A rolling pair of rings evaluates each position and normal
                // once. Adjacent panels share their seam even across paint IDs.
                struct FSection { V Point[Sides],N[Sides]; };
                FSection Rings[2];
                for(int J=0;J<=Sections;++J){
                    auto& Right=Rings[J%2];
                    const double U=-198.+18.*J;
                    for(int K=0;K<Sides;++K){
                        const double A=UE_DOUBLE_PI*2.*K/Sides;
                        Right.Point[K]=Hull(U,A);
                        Right.N[K]=Normal(U,A);
                    }
                    if(J==0 || J==Sections){
                        const V Centre=Hull(U,0.)-V(34.*.022,0.,0.);
                        for(int K=0;K<Sides;++K){
                            const V A=Right.Point[K],B=Right.Point[(K+1)%Sides];
                            Face(Graphite,A,B,FMath::Lerp(B,Centre,.999),FMath::Lerp(A,Centre,.999),V(U,0,0));
                        }
                    }
                    if(!J)continue;
                    const auto& Left=Rings[(J-1)%2];
                    for(int K=0;K<Sides;++K){
                        const int Next=(K+1)%Sides;
                        const int Mat=K<6?Paint:K==6 || K==11?Linen:PowderSteel;
                        const V P=Left.Point[K],Q=Right.Point[K],T=Right.Point[Next],D=Left.Point[Next];
                        const V Side=Left.N[K]+Left.N[Next]+Right.N[K]+Right.N[Next];
                        const int32 First=Parts[Mat].N.Num();
                        Face(Mat,P,Q,T,D,Side);
                        if(Parts[Mat].N.Num()!=First+4)continue;
                        const bool Flipped=V::DotProduct(V::CrossProduct(T-P,Q-P),Side)<0.;
                        auto& Ns=Parts[Mat].N;
                        Ns[First]=Axis(Left.N[K]); Ns[First+2]=Axis(Right.N[Next]);
                        Ns[First+1]=Axis(Flipped?Left.N[Next]:Right.N[K]);
                        Ns[First+3]=Axis(Flipped?Right.N[K]:Left.N[Next]);
                    }
                }
                // A low, oval coaming follows the deck rather than floating
                // above the sloped ends. The cockpit is sealed for storage.
                auto Coaming=[&](int K){
                    const double A=UE_DOUBLE_PI*K/12.;
                    const double U=-12.+44.*FMath::Cos(A),Y=21.*FMath::Sin(A);
                    return Hull(U,FMath::Acos(Y/Hull(U,0.).Y))+V(0,0,2.3);
                };
                for(int K=0;K<24;++K){
                    const V A=Coaming(K),B=Coaming(K+1);
                    Rod(Graphite,A,B,1.9,5);
                    const V Seal(-12.,0.,H+17.2);
                    Face(Recess,A,B,FMath::Lerp(B,Seal,.999),FMath::Lerp(A,Seal,.999),V::UpVector);
                }
                for(double End:{-1.,1.}){
                    for(double Sign:{-1.,1.}){
                        const V A=Hull(End*69,1.57+Sign*.63),B=Hull(End*118,1.57-Sign*.63);
                        Rod(Lead,A+V(0,0,1.8),B+V(0,0,1.8),.85,5);
                        Rod(Alloy,A,A+V(0,0,2.3),2.5,6);
                    }
                    Rod(Graphite,Hull(End*154,1.57),Hull(End*173,1.57),1.9,6);
                }
            }
            // Spare paddles stored flat against the rack.
            for(int K=0;K<2;++K){
                const double H=570.+K*15.;
                Rod(WalnutSeat,V(-101,39,H),V(102,39,H),1.65,7);
                for(double S:{-1.,1.}){
                    auto Blade=[&](double U,double Z){return V(S*(U+97),40,H+Z);};
                    for(double F:{-1.,1.}){
                        Face(K?Honey:Thyme,Blade(0,-1),Blade(33,-6),Blade(33,6),Blade(0,1),F*V::RightVector);
                        Face(K?Honey:Thyme,Blade(33,-6),Blade(41,-4),Blade(41,4),Blade(33,6),F*V::RightVector);
                    }
                }
            }
            if(SLFab::Exists(FCafeKit::Crate))QuartierProp(FCafeKit::Crate,V(-10,0,503.9),17.5,3.,49.3);
            if(SLFab::Exists(FCafeKit::Fern)){
                QuartierProp(FCafeKit::Fern,V(205,-33,502),25.,28.,49.);
                QuartierProp(FCafeKit::Fern,V(247,30,503),21.,116.,40.);
            }
        }
        Frame(V(42490,134605,0),V(42590,134605,0));
        Block(0,0,538,71,28,49);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(GraniteBase,-83,83,-36,36,476,494);
        Box(PolishedSill,-85,85,-38,38,494,496);
        const TCHAR* Teak=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_01_Slatted_Teak_Garden_Bench.SM_A_01_Slatted_Teak_Garden_Bench");
        if(SLFab::Exists(Teak))QuartierProp(Teak,V(0,0,496),91.7,180.,143.);
        else{
            for(double U:{-56.,56.})Box(Lead,U-3,U+3,-18,23,496,537);
            for(int K=0;K<5;++K)Box(WalnutSeat,-72,72,-22+K*10,-13+K*10,537,541);
            for(int K=0;K<4;++K)Box(Oak,-72,72,20,24,541+11*K,551+11*K);
        }
        if(SLFab::Exists(FCafeKit::Fern))for(double S:{-1.,1.})
            QuartierProp(FCafeKit::Fern,V(95*S,17,486+S*2),36.,S*26.,70.);
    }

    void PumpwerkGarten(){
        // A little valve display on the landward side of the Schönau wall.
        // The display is outside the water trough and both existing outlets.
        Frame(V(-45334,140664,0),V(-45434,140664,0));
        Block(0,0,614,97,42,80);
        Block(114,0,669,15,14,120);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(CutStone,-93,93,-45,45,515,567);
        Box(GraniteBase,-96,96,-46,46,567,575);
        ShoreLight(V(114,0,561),0.);
        for(double S:{-1.,1.}){
            Box(BridgeSteel,56*S-6,56*S+6,-13,17,575,613);
            Rod(CopperShade,V(87*S,0,575),V(87*S,0,598),10.,14);
            // A swept quarter-torus closes the outside of the pipe elbow.
            auto Bend=[&](int K,int J,double Radius){
                const double A=K*UE_DOUBLE_PI/18.,B=J*UE_DOUBLE_PI/5.;
                const double R=17.+Radius*FMath::Cos(B);
                return V(S*(70.+R*FMath::Cos(A)),Radius*FMath::Sin(B),598.+R*FMath::Sin(A));
            };
            for(int K=0;K<9;++K)for(int J=0;J<10;++J){
                const V P=Bend(K,J,10.);
                Face(Copper,P,Bend(K,J+1,10.),Bend(K+1,J+1,10.),Bend(K+1,J,10.),P-Bend(K,J,0.));
            }
            Rod(CopperShade,V(70*S,0,615),V(4*S,0,615),10.,12);
            Rod(PowderSteel,V(53*S,0,615),V(46*S,0,615),16.,16);
            Rod(PowderSteel,V(46*S,0,615),V(53*S,0,615),16.,16);
            for(int J=0;J<8;++J){
                const double A=J*UE_DOUBLE_PI/4.;
                Rod(Brass,V(55*S,13.*FMath::Cos(A),615.+13.*FMath::Sin(A)),
                    V(44*S,13.*FMath::Cos(A),615.+13.*FMath::Sin(A)),2.,6);
            }
        }
        Rod(BridgeSteel,V(0,-15,615),V(0,15,615),19.,18);
        Rod(Brass,V(0,14,615),V(0,32,615),4.6,12);
        auto Rim=[](int K,double R){const double A=K*UE_DOUBLE_PI/12.;return V(R*FMath::Cos(A),31.,615.+R*FMath::Sin(A));};
        for(int J=0;J<24;++J){
            Rod(RedMetal,Rim(J,25),Rim(J+1,25),2.4,6);
            if(J%4==0)Rod(Vermilion,Rim(J,3),Rim(J,25),1.8,6);
        }
        Rod(Brass,V(0,31,615),V(0,35,615),5.8,14);
        Rod(CopperShade,V(0,0,633),V(0,0,661),4.,8);
        Rod(Brass,V(0,-6,672),V(0,6,672),15.,18);
        Rod(Linen,V(0,6,672),V(0,7,672),13.,18);
        auto Dial=[](int J,double R){const double A=(J-6)*UE_DOUBLE_PI/8.;return V(R*FMath::Sin(A),7.4,672.+R*FMath::Cos(A));};
        for(int J=0;J<=12;++J)Rod(J>9?Vermilion:Graphite,Dial(J,J%3?10.:8.),Dial(J,12.),.6,4);
        Rod(Oxblood,Dial(7,-3.),Dial(7,10.),.95,5);
        if(SLFab::Exists(FCafeKit::Fern)){
            QuartierProp(FCafeKit::Fern,V(81,64,535),33.,62.,64.);
            QuartierProp(FCafeKit::Fern,V(127,48,539),29.,-14.,54.);
            QuartierProp(FCafeKit::Fern,V(-120,24,540),22.,133.,42.);
        }
    }
