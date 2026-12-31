// All distances in cm. Detail faces use the existing station mesh batches.
// Keep the original Slate collision, rails and raised tactile strips intact.
void PerronSurface(int IslandIndex,int Row,V L,V R,V P,V Q){
    const V Up=V::UpVector;
    const double Length=V::Dist2D((L+R)*.5,(P+Q)*.5);
    const int Slabs=FMath::Max(1,FMath::RoundToInt(Length/153.));
    // Use the exact skew section at each end, even where it changes axis
    // at the east concourse. Inset from the actual edge, not the centreline.
    auto Edge=[](V A,V B,double Inset){return A+(B-A).GetSafeNormal2D()*Inset;};
    for(double S:{-1.,1.}){
        auto AtDepth=[&](double T,double D,double Z){
            const V A=FMath::Lerp(L,P,T),B=FMath::Lerp(R,Q,T);
            return (S<0.?Edge(A,B,D):Edge(B,A,D))+Up*Z;
        };
        auto Band=[&](int Id,double T,double U,double D,double E,double Z){
            Face(Id,AtDepth(T,D,Z),AtDepth(U,D,Z),AtDepth(U,E,Z),AtDepth(T,E,Z),Up);
        };
        // Pitched granite nosing, worn lip, dark recess above cable duct.
        Band(HonedLimestone,0.,1.,0.,23.,.54);
        Band(Concrete,0.,1.,23.,98.,.22);
        if(Row==7 && S<0.){
            // One hairline on each transfer platform, away from tactile bands.
            const V Mark=AtDepth(.22+.117*(IslandIndex-2),55.,.32);
            SLRegion::ApplyPatina(Host,IslandIndex%2?TEXT("ConcreteCrack_02"):TEXT("ConcreteCrack_01"),
                At(Mark),FRotationMatrix::MakeFromXZ(-Up,Axis(P-L)).Rotator(),73.,36.,1.5,1,.34f);
        }
        Band(Graphite,0.,1.,97.,99.,.40);
        const V A=AtDepth(0.,0.,0.),B=AtDepth(1.,0.,0.);
        const V N=(R-L).GetSafeNormal2D()*S;
        auto Lip=[&](int Id,V Hi,V Lo){Face(Id,A+Hi,B+Hi,B+Lo,A+Lo,N);};
        Lip(Concrete,Up*.54,N*3.-Up*3.);
        Lip(GraniteBase,N*3.-Up*3.,N*3.-Up*15.);
        Lip(Graphite,N*3.-Up*15.,N*.5-Up*18.);
        for(int K=0;K<Slabs;++K){
            const double T=double(K)/Slabs,U=(K+1.)/Slabs;
            Band(Lead,T,T+1.5/Length,0.,97.,.62);
            // Replacement stones and an occasional chip at a joint.
            const int Seed=(K*7+IslandIndex*11+Row*3+(S<0.?5:0))%23;
            if(Seed==2)Band(GraniteBase,T+2./Length,U,0.,22.,.59);
            if(Seed<4){
                Face(Grey,AtDepth(T,0.,.66),AtDepth(T+10./Length,0.,.66),
                     AtDepth(T+5./Length,3.,.66),AtDepth(T,6.,.66),Up);
            }
        }
    }
    // Offset joints separate four courses over one continuous stone surface.
    auto Tile=[&](int Id,double T,double U,double D,double E,double Z){
        auto Point=[&](double F,double G){
            const V A=FMath::Lerp(L,P,F),B=FMath::Lerp(R,Q,F);
            return FMath::Lerp(Edge(A,B,98.),Edge(B,A,98.),G)+Up*Z;
        };
        Face(Id,Point(T,D),Point(U,D),Point(U,E),Point(T,E),Up);
    };
    Tile(GraniteBase,0.,1.,0.,1.,.24);
    for(int J=0;J<4;++J){
        const double D=.25*J;
        if(J)Tile(Lead,0.,1.,D-.0017,D+.0017,.42);
        for(int K=0;K<Slabs;++K){
            const double T=(K+.5*(J%2))/Slabs;
            Tile(Lead,T,T+1.25/Length,D,D+.25,.42);
        }
    }
    // Flush drainage grate, always in an outer course and away from the
    // centreline, the waiting bay and the raised guidance strips.
    if(Row==8){
        const double T=.75,U=T+54./Length;
        Tile(PowderSteel,T,U,.83,.93,.47);
        for(int K=0;K<8;++K){
            const double F=T+(3.+6.5*K)/Length;
            Tile(Zinc,F,F+2.5/Length,.835,.925,.62);
        }
    }
}

// Rough, sloping shoulders below the sleeper tops. Stop short of the
// platform wall and retain the thin, polished rail heads from FinishRails.
void PerronTrackBed(V U,V W,V Run,V Side,int Sleepers,bool NearBench){
    const V Up=V::UpVector;
    const V Low=Up*12.,Top=Up*5.,Half=Side*104.;
    Face(TrackGravel,U-Half-Top,U+Half-Top,W+Half-Top,W-Half-Top,Up);
    for(double S:{-1.,1.}){
        const V A=Half*S-Top,B=Side*(141.*S)-Low;
        Face(TrackGravel,U+A,W+A,W+B,U+B,Up);
    }
    // At the waiting bays the old single-sided ties floated over the bed.
    // Give each exposed flank depth, keeping the running surface untouched.
    if(!NearBench)return;
    const V Across=Side*121.;
    for(int K=0;K<Sleepers;++K){
        const V M=FMath::Lerp(U,W,(K+.5)/Sleepers);
        for(double S:{-1.,1.}){
            const V A=M+Run*(S*11.),B=M+Across*S;
            Face(Lead,A-Across,A+Across,A+Across-Low,A-Across-Low,Run*S);
            Face(GraniteBase,B-Run*11.,B+Run*11.,B+Run*11.-Low,B-Run*11.-Low,Side*S);
        }
    }
}

void PerronCeiling(V L,V R,V P,V Q){
    const V Up=V::UpVector;
    // Timber acoustic liner between folded, light-catching steel channels.
    // The first bay of track 9 is clipped at the same wall as the roof skin.
    auto Panel=[&](double D,double Z,double E,double H,int Id,V Normal){
        Face(Id,FMath::Lerp(L,R,D)+Up*Z,FMath::Lerp(P,Q,D)+Up*Z,
                FMath::Lerp(P,Q,E)+Up*H,FMath::Lerp(L,R,E)+Up*H,Normal);
    };
    Panel(.29,413.,.71,413.,Lamella,-Up);
    for(double S:{-1.,1.}){
        const double Edge=.5+S*.21;
        const V Outward=(R-L).GetSafeNormal2D()*S;
        Panel(Edge,413.,Edge+.015*S,405.,Zinc,-Outward);
        Panel(Edge+.015*S,405.,Edge+.045*S,405.,Linen,-Up);
        Panel(Edge+.045*S,405.,Edge+.06*S,413.,Alloy,Outward);
        Panel(Edge+.06*S,413.,Edge+.245*S,413.,Concrete,-Up);
    }
    const double Length=V::Dist2D((L+R)*.5,(P+Q)*.5);
    const int Bays=FMath::Max(1,FMath::RoundToInt(Length/177.));
    for(int J=0;J<Bays;++J){
        const double T=double(J)/Bays;
        const V A=FMath::Lerp(L,P,T)+Up*410.,B=FMath::Lerp(R,Q,T)+Up*410.;
        Rod(PowderSteel,FMath::Lerp(A,B,.05),FMath::Lerp(A,B,.95),4.,5);
    }
}

// Quarter-round extruded enamel case. The outline and narrow return are
// shared by both faces. Omit vertical rules which used to cut through '10'.
bool PerronRecycling(double X){
    if(!SLFab::Exists(SLFab::Recycling))return false;
    // Above the visual tile, inside the existing 146 x 50 x 100 cm block.
    QuartierProp(SLFab::Recycling,V(X,-148,.52),98.,0.,142.,48.);
    return true;
}

void PerronBoard(double X,bool WithClock){
    constexpr double Radius=9.;
    const V Hub(X,0,305),Front=V::ForwardVector;
    auto Edge=[&](V A,V B){
        const V N=(A+B)*.5-Hub;
        Face(PowderSteel,A-Front*8.,B-Front*8.,B+Front*8.,A+Front*8.,N);
        for(double S:{-1.,1.}){
            const V D=Front*S;
            auto Inset=[&](V P){return Hub+V(0,(P.Y-Hub.Y)*.98,(P.Z-Hub.Z)*.92)+D*9.;};
            Face(Zinc,A+D*8.,B+D*8.,Inset(B),Inset(A),D);
        }
    };
    for(double S:{-1.,1.}){
        Edge(Hub+V(0,S*178,-34),Hub+V(0,S*178,34));
        Edge(Hub+V(0,-169,S*43),Hub+V(0,169,S*43));
        const V N=Front*S,C=Hub+N*9.,D(0,174.44,0),H(0,0,31.28);
        Face(SbbBlue,C-D-H,C+D-H,C+D+H,C-D+H,N);
        for(double K:{-1.,1.}){
            auto Corner=[&](int J){
                const double A=J*UE_DOUBLE_PI/6.;
                return Hub+V(0,S*(169.+Radius*FMath::Cos(A)),K*(34.+Radius*FMath::Sin(A)));
            };
            for(int J=0;J<3;++J)Edge(Corner(J),Corner(J+1));
            auto Point=[&](int J){
                const V P=Corner(J);
                return Hub+V(0,P.Y*.98,(P.Z-Hub.Z)*.92)+N*9.;
            };
            for(int J=0;J<3;++J){
                const V A=Point(J),B=Point(J+1);
                Face(SbbBlue,A,B,V(B.X,-B.Y,B.Z),V(A.X,-A.Y,A.Z),N);
            }
        }
    }
    Box(Honey,X-6,X+6,-165,165,260,262);
    if(WithClock){
        // One pool at each of the four waiting bays, not one per roof panel.
        SLFab::Strip(Host,At(V(X,0,256)),Out,296.f,10.f,12800.f,495.f,3680.f,1860.f);
        // Turn the existing Welle dial to face the length of the platform.
        // Its local centre is (-536,0,320). Retain 8 cm to the board.
        const V Saved=Origin,Fwd=Along,Side=Out;
        Origin=At(V(X,228.-536.,0.));Along=-Side;Out=Fwd;
        WelleClock(0.,V(-536,0,414));
        Origin=Saved;Along=Fwd;Out=Side;
    }
}
