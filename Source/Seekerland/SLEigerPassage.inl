// Eigerstrasse: separate the through lanes from the local road over
// Monbijou. The survey contains one height per XY. Recover both surfaces
// from the trench and pavement samples instead of flattening the bypass.
// West is measured on the Schulhaus frame, east on the bridge's own axis.
// Portal returns, lining and service cabinets are interpretive.
#if defined(SL_EIGER_PROFILE)
struct FEigerSection {
    FVector Origin,Axis,Normal;
    double Start,End;
    bool West;
    explicit FEigerSection(bool InWest):
        Origin(InWest?FVector(-135411,72602,0):FVector(-81930,75476,0)),
        Axis((InWest?FVector(1334,627,0):FVector(33704,-1769,0)).GetSafeNormal2D()),
        Normal(-Axis.Y,Axis.X,0),Start(InWest?-1250.:-25000.),End(InWest?10800.:-11700.),West(InWest){
        if(West)Origin-=4290.*Normal;
    }
    FVector Site(double U,double D=0.)const{return Origin+U*Axis+D*Normal;}
    double Upper(double U)const{return West?2119.-.005*U:2262.-.016*(U+25000.);}
    double Depth(double U)const{
        const double T=FMath::Clamp((West?U-Start:End-U)/(End-Start),0.,1.);
        return (West?552.:550.)*T*(.86+T*(.88-.74*T));
    }
    // The overlay extends to the edges of the original triangles. Retain
    // the adjacent school court and the existing bridge abutment heights.
    void Correct(double X,double Y,FVector& Point,FVector& Surface) const {
        const FVector Rel=FVector(X,Y,0)-Origin;
        const double U=Rel|Axis,D=Rel|Normal;
        const double W=West?
            FMath::Min(FMath::Min((U+4500.)/1000.,(12500.-U)/900.),FMath::Min((D+1970.)/660.,(1840.-D)/550.)):
            FMath::Min3((U+26800.)/900.,(-9950.-U)/900.,(1650.-FMath::Abs(D))/320.);
        if(W<=0.)return;
        const double Alpha=FMath::Min(W,1.);
        const FVector Plane=(FVector::UpVector+Axis*(West?.005:.016)).GetSafeNormal();
        Point.Z=FMath::Lerp(Point.Z,Upper(U),Alpha);
        Surface=FMath::Lerp(Surface,Plane,Alpha).GetSafeNormal();
    }
};
#elif defined(SL_EIGER_GRADES)
                    if(East> -146000. && East< -120000. && South>61500. && South<77000.){
                        static const FEigerSection Approach(true);
                        Approach.Correct(East,South,P.Last(),Normals.Last());
                    }
                    if(East> -111000. && East< -91500. && South>73000. && South<80500.){
                        static const FEigerSection Approach(false);
                        Approach.Correct(East,South,P.Last(),Normals.Last());
                    }
#elif defined(SL_QUARTIER_PORTAL)
            // Clip the two open troughs BEFORE passing the same index buffer
            // to lane generation and to collision. Leave the tram deck intact.
            if(S==0 && (Y==63000 || Y==75600) && X>=-138600 && X<=-100800){
                const FEigerSection Mouth(X<=-126000);
                const FVector Relative=FVector(X,Y,0)-Mouth.Origin;
                TArray<int32> DeckIndices;
                DeckIndices.Reserve(Indices.Num()+240);
                for(int32 J=0;J+2<Indices.Num();J+=3){
                    const int32* Tri=&Indices[J];
                    auto Boundary=[&](FVector Point,int Edge){
                        const FVector Q=Point+Relative;
                        if(Edge<2)return Edge?(Mouth.End-(Q|Mouth.Axis)):((Q|Mouth.Axis)-Mouth.Start);
                        return 404.+(Edge==2?1.:-1.)*(Q|Mouth.Normal);
                    };
                    bool OutsideMouth=false;
                    for(int E=0;E<4;++E)
                        if(Boundary(P[Tri[0]],E)<=0. && Boundary(P[Tri[1]],E)<=0. &&
                           Boundary(P[Tri[2]],E)<=0.){OutsideMouth=true;break;}
                    if(OutsideMouth)DeckIndices.Append(Tri,3);
                    else WellFragments(Tri,DeckIndices,Boundary);
                }
                Indices=MoveTemp(DeckIndices);
            }
#elif defined(SL_EIGER_INK)
            if(Mode==739 || Mode==740){
                const bool WestSide=Mode==739;
                const double RoadEnd=WestSide?Len:Len-4.;
                const double KerbSouth=WestSide?1278.:1010.;
                const double KerbNorth=WestSide?-1028.:-1010.;
                const double IslandL=WestSide?3250.:0.,IslandR=WestSide?15300.:13300.;
                Paint(3,0,RoadEnd,KerbNorth,KerbSouth);
                Paint(8,0,RoadEnd,WestSide?-1582.:-1210.,KerbNorth);
                Paint(8,0,RoadEnd,KerbSouth,WestSide?1540.:1210.);
                for(double D:{KerbNorth,KerbSouth}){
                    Paint(6,0,RoadEnd,D-12,D+12);
                    Paint(7,0,RoadEnd,D-1.5,D+1.5);
                    for(double U=205.;U<RoadEnd-75.;U+=1183.){
                        if(U>R || U+60<L)continue;
                        const double V0=D<0.?D+12.:D-44.;
                        Paint(1,U,U+58,V0,V0+32);
                        for(int K=0;K<9;++K)Paint(2,U+4+K*6,U+6+K*6,V0+2,V0+30);
                    }
                }
                for(double Sign:{-1.,1.}){
                    Paint(6,IslandL,IslandR,Sign*441.-23.,Sign*441.+23.);
                    for(double U=98.;U<RoadEnd-252.;U+=574.){
                        if(U>R || U+250.<L || (WestSide && U>15100.))continue;
                        const double D=WestSide?(Sign>0.?843.:-822.):Sign*732.;
                        Paint(Sign<0.?5:0,U,U+250,D-6,D+6);
                    }
                }
                if(WestSide){
                    Paint(0,0,3235,-6,6);
                    // Stop bars, cycle boxes and a paired Swiss crossing.
                    for(double D:{524.,930.}){
                        Paint(0,13605,14600,D-8,D+8);
                        Paint(0,14320,14334,D-61,D+61);
                        Paint(0,14440,14484,D-34,D+34);
                    }
                    Paint(0,15133,15185,456,1257);
                    Paint(5,15435,15452,456,1257);
                    for(int J=0;J<8;++J){
                        const double D=-963.+J*127.;
                        Paint(5,15715,16115,D,D+59.);
                    }
                    for(int J=0;J<6;++J){
                        const double D=479.+J*134.;
                        Paint(5,15715,16115,D,D+61.);
                    }
                }else{
                    Paint(0,13340,RoadEnd,-6,6);
                    for(double Sgn:{-1.,1.})Paint(5,13500,RoadEnd,Sgn*699.-7.,Sgn*699.+7.);
                }
                continue;
            }
#elif defined(SL_EIGER_WEGE)
            if((Y==63000 || Y==75600) && X>=-151200 && X<=-88200){
                const FEigerSection LocalWest(true),LocalEast(false);
                Segment(LocalWest.Site(-4500.),LocalWest.Site(14450.),739);
                Segment(LocalEast.Site(-25000.),LocalEast.Site(-2650.),740);
            }
#else
    void EigerPassage(){
        using FSide=SLRegion::FEigerSection;
        const FSide WestEnd(true),EastEnd(false);
        Frame(V::ZeroVector,V(100,0,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Z=V::UpVector;
        struct FSample {
            V Centre,Right;
            double Wall;
            V P(double D,double H=0.)const{return Centre+D*Right+H*V::UpVector;}
        };
        // Use one connected strip. The end cross-sections are identical
        // to the two cuts including the 4.04 m offset on either side.
        auto Join=[&](const FSample& A,const FSample& B,int I,bool Roof){
            auto Strip=[&](int Mat,double L,double R,double H){
                Face(Mat,A.P(L,H),B.P(L,H),B.P(R,H),A.P(R,H),Z);
            };
            Strip(Slate,-404.,404.,0.);
            if(Roof)Face(Slate,A.P(-404,465),A.P(404,465),B.P(404,465),B.P(-404,465),-Z);
            if(Draw){
                Strip(Asphalt,-401.,401.,.77);
                Strip(Chalk,-6.,6.,1.42);
                if(Roof){
                    Face(Graphite,A.P(-405,464),B.P(-405,464),B.P(405,464),A.P(405,464),-Z);
                    if(I%2==0)for(double D:{-284.,284.}){
                        const V T0=A.P(D,454),T1=B.P(D,454);
                        Rod(BridgeSteel,T0,T1,6.,5);
                        Rod(LitShade,FMath::Lerp(T0,T1,.18)-6.*Z,FMath::Lerp(T0,T1,.82)-6.*Z,4.,6);
                    }
                }
            }
            for(double Side:{-1.,1.}){
                const V N=-Side*A.Right;
                const double D=404.*Side,HA=Roof?466.:A.Wall+15.,HB=Roof?466.:B.Wall+15.;
                Face(Slate,A.P(D,-8),B.P(D,-8),B.P(D,HB),A.P(D,HA),N);
                if(!Draw)continue;
                Strip(Chalk,Side*333.-6.,Side*333.+6.,1.46);
                Strip(GraniteBase,Side*374.-25.,Side*374.+25.,6.);
                Face(Concrete,A.P(D-Side,0),B.P(D-Side,0),B.P(D-Side,HB),A.P(D-Side,HA),N);
                // Narrow horizontal relief tracks the cap on the ramps.
                for(double H=32.;H<FMath::Min(HA,HB)-10.;H+=Roof?42.:16.){
                    const V L=A.P(D-2.*Side,HA-H),R=B.P(D-2.*Side,HB-H);
                    Face(Graphite,L,R,R-2.*Z,L-2.*Z,N);
                }
                if(Roof){
                    Rod(Zinc,A.P(D-7*Side,82),B.P(D-7*Side,82),2.5,5);
                    if(I%6==3){
                        const V L=A.P(D-4*Side,146),R=FMath::Lerp(L,B.P(D-4*Side,146),.24);
                        Face(RedMetal,L,R,R+85.*Z,L+85.*Z,N);
                        Face(Chalk,L+56.*Z+N,R+56.*Z+N,R+65.*Z+N,L+65.*Z+N,N);
                    }
                }else{
                    const V L=A.P(422.*Side,HA+1.),R=B.P(422.*Side,HB+1.);
                    Face(CutStone,A.P(D,HA+.4),B.P(D,HB+.4),B.P(452.*Side,HB+.4),A.P(452.*Side,HA+.4),Z);
                    for(double H:{9.,93.})Rod(Forged,L+H*Z,R+H*Z,3.,5);
                    for(int J=0;J<14;++J){
                        const V Base=FMath::Lerp(L,R,J/14.);
                        Face(J?PowderSteel:BridgeSteel,Base,Base+Z*94.,Base+Z*94.+(R-L)*(J?.014:.026),Base+(R-L)*(J?.014:.026),N);
                        Face(BridgeSteel,Base,Base+Z*94.,Base+Z*94.+(R-L)*.014,Base+(R-L)*.014,-N);
                    }
                }
                if(I%9==2 && (Roof || A.Wall>174.)){
                    const V Spot=A.P(D-3.*Side,FMath::Min(HA,HB)-69.);
                    const TCHAR* Name=Side>0.?TEXT("Efflorescence_02"):TEXT("WaterStain_03");
                    SLRegion::ApplyPatina(Host,Name,Spot,FRotationMatrix::MakeFromXY(-N,-Z).Rotator(),113.,122.,9.,1,.52f);
                }
            }
        };
        auto Ramp=[&](const FSide& Arm){
            const int Intervals=Arm.West?48:52;
            auto RampSample=[&](int I){
                const double U=FMath::Lerp(Arm.Start,Arm.End,double(I)/Intervals),Drop=Arm.Depth(U);
                return FSample{Arm.Site(U)+(Arm.Upper(U)-Drop)*Z,Arm.Normal,Drop};
            };
            for(int I=0;I<Intervals;++I)Join(RampSample(I),RampSample(I+1),I,false);
            for(int I=0;I<Intervals;I+=4){
                const FSample A=RampSample(I),B=RampSample(I+4);
                for(double Side:{-1.,1.}){
                    const V Rail=(A.P(422.*Side,A.Wall)+B.P(422.*Side,B.Wall))*.5;
                    Block(Rail.X,Rail.Y,Rail.Z+53.,.5*V::Dist2D(A.Centre,B.Centre)+2.,14.,54.,Arm.Axis);
                }
            }
            const FSample Lip=RampSample(Arm.West?Intervals:0);
            const V N=Arm.West?-Arm.Axis:Arm.Axis;
            Face(Slate,Lip.P(-404,465),Lip.P(404,465),Lip.P(404,Lip.Wall),Lip.P(-404,Lip.Wall),N);
            Block(Lip.Centre.X,Lip.Centre.Y,Lip.Centre.Z+Lip.Wall+52.,426.,6.,52.,Arm.Normal);
            if(!Draw)return;
            Face(Concrete,Lip.P(-408,464)+N,Lip.P(408,464)+N,Lip.P(408,Lip.Wall)+N,Lip.P(-408,Lip.Wall)+N,N);
            Rod(Zinc,Lip.P(-424,Lip.Wall+104),Lip.P(424,Lip.Wall+104),4.,6);
            for(int J=-20;J<=20;++J)Rod(BridgeSteel,Lip.P(J*21.,Lip.Wall),Lip.P(J*21.,Lip.Wall+104),2.,5);
            const V T=Lip.P(0,502)+2.*N;
            for(double D:{-187.,187.})Rod(LitShade,T+(D-54)*Lip.Right,T+(D+54)*Lip.Right,4.,6);
        };
        Ramp(WestEnd);Ramp(EastEnd);
        // Cubic tangents point along the incoming road at each portal.
        const V L=WestEnd.Site(WestEnd.End),R=EastEnd.Site(EastEnd.Start);
        auto Tunnel=[&](double T){
            const double H=T*T*(3.-2.*T);
            const V P=L+(R-L)*H+17500.*T*(1.-T)*((1.-T)*WestEnd.Axis-T*EastEnd.Axis);
            const V Tangent=((R-L)*(6.*T*(1.-T))+17500.*((1.-4.*T+3.*T*T)*WestEnd.Axis+
                         (3.*T*T-2.*T)*EastEnd.Axis)).GetSafeNormal2D();
            return FSample{P+Z*(1513.+199.*H-284.*T*(1.-T)),V(-Tangent.Y,Tangent.X,0),0.};
        };
        for(int K=0;K<76;++K)Join(Tunnel(K/76.),Tunnel((K+1)/76.),K,true);
    }
#endif
