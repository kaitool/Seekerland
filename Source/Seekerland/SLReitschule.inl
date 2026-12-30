// Schuetzenmatte, Bern. World coordinates are centimetres in the project LV95 frame.
// Sources: Stadt Bern, Bauliche Anpassungen Reitschule (plan, section, front photo),
// Grosse Halle factsheet April 2026, ZBB 3b Schuetzenmatte & Bremspfeiler.
// The survey ends at Y=-50400. The extension is an authored approximation north
// of that exact edge, not a second overlapping copy of the original terrain.
static constexpr int ReitWest=-96000, ReitEast=-73800, ReitNorth=-80600;
static constexpr double ReitGround=3390.;
static double NorthLimit(double X)
{
    return X>=ReitWest+100. && X<=ReitEast-100. ? ReitNorth+100. : MuseumEdge(X);
}
static V HallOrigin(){return V(-83373,-71638,ReitGround);}
void HallFrame(){Frame(HallOrigin(),HallOrigin()+V(731,-682,0));}

// Keep the phone map and the road surface on the same centreline.
inline static const V Neubrueck[]={
    {-94200,-75600,0},{-93489,-74990,0},{-91435,-73307,0},{-89150,-71236,0},
    {-87392,-69376,0},{-85662,-67023,0},{-84849,-65472,0},{-84203,-63760,0},
    {-83746,-61759,0},{-83694,-59582,0},{-84022,-56645,0},{-84558,-53290,0},{-84248,-50400,0}};
inline static const V Schuetzenmatt[]={
    {-92545,-74992,0},{-91345,-74376,0},{-90376,-74342,0},{-87964,-74995,0},
    {-86583,-75450,0},{-85549,-75720,0},{-84444,-75466,0},{-83603,-74862,0},
    {-80173,-71186,0},{-76621,-67379,0},{-74610,-65700,0}};
inline static const V BollwerkNord[]={
    {-84022,-56645,0},{-82747,-57700,0},{-79938,-59930,0},{-77650,-61800,0},{-74610,-65700,0}};

void Schuetzenmatte()
{
    LocalFloor=Stone;
    // Keep metre UVs local for the derivative-filtered aggregate shader.
    const V Centre((ReitWest+ReitEast)*.5,(ReitNorth-50400)*.5,0);
    Frame(Centre,Centre+V::ForwardVector);
    constexpr int EdgeZ[]={5226,5207,5185,5165,5138,5106,5074,5040,5016,4989,4962,4931,4896,4860,4825,4790,4754,4720,4688,4690,4692,4701,
        4000,3995,3991,3986,3972,3980,3982,3977,3995,3988,3992,3999,3995,3997,3990,3996,3999,3997,4000,3996,3991,4003,
        3996,3996,4006,4016,3582,3582,3585,3585,3575,3562,3566,3572,3572,3573,3579,3577,3579,3575,3574,3577,3578,3601,
        3579,3560,3541,3522,3503,3484,3465,3446,3427,3406,3386,3373,3371,3368,3484,3481,3483,3479,3493,3495,3499,3498,
        3498,3501,3517,3527,3534,3535,3538,3539,3543,3543,3530,3516,3503,3504,3521,3499,3509,3513,3518,3522,3526,3530,3534,3535};
    static_assert((UE_ARRAY_COUNT(EdgeZ)-1)*200==ReitEast-ReitWest);
    // Unmodified region.bin vertices at the shared edge. Keep the change of level
    // on the railway side outside the walking line into the Bollwerk.
    auto Terrain=[](double X,double Y,double Z){
        return V(X,Y,FMath::Lerp(ReitGround,Z,FMath::Clamp((Y+56600.)/6200.,0.,1.)));
    };
    // Avoid 2 x 240 m slivers across the flat yard. Fan each 6 m bay out
    // to all three 2 m survey intervals at the toe, without T-junctions.
    constexpr int ToeY=-56600,JoinY=ToeY-600,Row=1800;
    static_assert((ReitEast-ReitWest)%600==0 && (JoinY-ReitNorth)%Row==0);
    auto Flat=[&](double X,double Y){return V(X,Y,ReitGround)-Centre;};
    for(int X=ReitWest;X<ReitEast;X+=600){
        for(int Y=ReitNorth;Y<JoinY;Y+=Row)
            Face(Stone,Flat(X,Y),Flat(X+600,Y),Flat(X+600,Y+Row),Flat(X,Y+Row),V::UpVector);
        const V A=Flat(X,JoinY),D=Flat(X+400,ToeY);
        Face(Stone,Flat(X+600,JoinY),Flat(X+600,ToeY),D,A,V::UpVector);
        Face(Stone,A,D,Flat(X+200,ToeY),Flat(X,ToeY),V::UpVector);
    }
    for(int I=0;I<int(UE_ARRAY_COUNT(EdgeZ))-1;++I){
        const double X=ReitWest+200.*I;
        Face(Stone,Flat(X,ToeY),Flat(X+200,ToeY),
             Terrain(X+200,-50400.,EdgeZ[I+1])-Centre,Terrain(X,-50400.,EdgeZ[I])-Centre,V::UpVector);
    }
    Frame(V::ZeroVector,V::ForwardVector);
    // Low retaining edges along the three new outer boundaries. Keep the whole
    // south edge open. The gap to the stock region is zero even on the embankment.
    Box(Slate,ReitWest,ReitEast,ReitNorth,ReitNorth+128,3320,3510);
    for(double X:{ReitWest+64.,ReitEast-64.}){
        const double H=X<-90000.?EdgeZ[0]:EdgeZ[UE_ARRAY_COUNT(EdgeZ)-1];
        Box(Slate,X-64,X+64,ReitNorth,-56600,3320,3510);
        for(double S:{-1.,1.}){
            const V A(X+S*64,-56600,3330),B(X+S*64,-50400,3330);
            Face(Slate,A,B,B+V(0,0,H-3210),A+V(0,0,180),V(S,0,0));
        }
        Face(Slate,V(X-64,-56600,3510),V(X+64,-56600,3510),
             V(X+64,-50400,H+120),V(X-64,-50400,H+120),V::UpVector);
    }
    // Rising street on the west, lower square under the rail deck. Elevations
    // interpolated from the ZBB longitudinal section, then eased into region.bin.
    constexpr double LaneZ[]={4010,3970,3880,3775,3688,3589,3543,3515,3485,3452,3437,0,0};
    static_assert(UE_ARRAY_COUNT(LaneZ)==UE_ARRAY_COUNT(Neubrueck));
    auto WestSide=[](int I){
        if(I==10)return V(-1,0,0);
        const V Tangent=(Neubrueck[FMath::Min(I+1,12)]-Neubrueck[FMath::Max(0,I-1)]).GetSafeNormal2D();
        return V(-Tangent.Y,Tangent.X,0);
    };
    for(int I=1;I<=10;++I){
        const V A=Neubrueck[I-1]+V(0,0,LaneZ[I-1]),B=Neubrueck[I]+V(0,0,LaneZ[I]);
        const V U=WestSide(I-1),W=WestSide(I);
        Face(Slate,A-U*515,B-W*515,B+W*515,A+U*515,V::UpVector);
        for(double S:{-1.,1.}){
            V P=A+U*(515*S),Q=B+W*(515*S);
            Face(Stone,P,Q,V(Q.X,Q.Y,ReitGround-5),V(P.X,P.Y,ReitGround-5),U*S);
            if(I<6 && FApp::CanEverRender()){
                for(double Z:{53.,98.})Rod(Forged,P+V(0,0,Z),Q+V(0,0,Z),3.2,5);
                for(int K=0;K<9;++K){
                    const V Root=FMath::Lerp(P,Q,K/9.);
                    Rod(PowderSteel,Root,Root+V(0,0,103),3.,5);
                }
            }
        }
    }
    // Cap the high end of the approach.
    const V End=Neubrueck[0]+V(0,0,LaneZ[0]),HalfSpan=WestSide(0)*515;
    Face(Stone,End-HalfSpan,End+HalfSpan,End+HalfSpan-V(0,0,635),End-HalfSpan-V(0,0,635),V(-1,-1,0));
    // Route down from the pavement to the forecourt. No step at either end.
    const V Top=Neubrueck[6]-WestSide(6)*515+V(0,0,LaneZ[6]);
    const V Bottom=Neubrueck[8]-WestSide(8)*515+V(0,0,LaneZ[8]);
    const V Toe=V(Bottom.X,Bottom.Y,ReitGround+1);
    const V Mid=Neubrueck[7]-WestSide(7)*515+V(0,0,LaneZ[7]);
    const V Corner=Toe-WestSide(8)*256;
    const V TopOut=Top-WestSide(6)*236,MidOut=Mid-WestSide(7)*251-V(0,0,60);
    Face(Slate,Top,Mid,MidOut,TopOut,V::UpVector);
    Face(Slate,Mid,Bottom,Corner,MidOut,V::UpVector);
    auto Ground=[](V P){return V(P.X,P.Y,ReitGround-2.);};
    Face(Stone,TopOut,MidOut,Ground(MidOut),Ground(TopOut),-WestSide(6));
    Face(Stone,MidOut,Corner,Ground(Corner),Ground(MidOut),-WestSide(8));
    if(FApp::CanEverRender()){
        // The 65 cm step opposite the brake pier is easy to mistake for a
        // driveable slope. Trace its foot and mark the high edge until it
        // tapers to the square. Both paints share the road batches.
        auto MarkRamp=[&](V A,V B,int I){
            const V P=Ground(A)+V(0,0,2.8),Q=Ground(B)+V(0,0,2.8);
            const V U=-WestSide(I),W=-WestSide(I+1);
            Face(Chalk,P+U*4,Q+W*4,Q+W*13,P+U*13,V::UpVector);
            const double Length=V::Dist2D(A,B);
            const V Dir=(B-A)/Length,Normal(Dir.Y,-Dir.X,0);
            for(double D=42.;D+72.<Length;D+=145.){
                const V Left=A+Dir*D+Normal*.55,Right=Left+Dir*72.;
                if(Right.Z-ReitGround<16.)break;
                const V Drop(0,0,12);
                Face(TrafficYellow,Left,Right,Right-Drop,Left-Drop,Normal);
            }
        };
        MarkRamp(TopOut,MidOut,6);
        MarkRamp(MidOut,Corner,7);
    }
    auto Road=[&](const auto& Path,double Half,const double* Profile=nullptr){
        const int N=int(UE_ARRAY_COUNT(Path));
        auto Across=[&](int I){
            V Dir=(Path[FMath::Min(N-1,I+1)]-Path[FMath::Max(0,I-1)]).GetSafeNormal2D();
            return V(-Dir.Y,Dir.X,0);
        };
        for(int J=1;J<N;++J){
            V A=Path[J-1]+V(0,0,ReitGround+1.3),B=Path[J]+V(0,0,ReitGround+1.3);
            if(B.Y> -56600.)break;
            if(Profile){A.Z=Profile[J-1]+1.3;B.Z=Profile[J]+1.3;}
            const V U=Across(J-1),W=Profile && J==10?WestSide(10):Across(J);
            auto Stripe=[&](int Id,double L,double R,double DZ){
                const V H(0,0,DZ);
                Face(Id,A+U*L+H,B+W*L+H,B+W*R+H,A+U*R+H,V::UpVector);
            };
            Stripe(Asphalt,-Half,Half,0);
            for(double S:{-1.,1.}){
                Stripe(Concrete,S*Half,S*(Half+125),.3);
                Stripe(PaleStone,S*(Half-4),S*(Half+15),.65);
                Stripe(Chalk,S*(Half-37),S*(Half-29),.36);
            }
            const double Length=V::Dist2D(A,B);
            const V Dir=(B-A)/Length,Side(-Dir.Y,Dir.X,0);
            for(double T=110;T<Length-220.;T+=630.){
                const V P=A+Dir*T+V(0,0,.48),Q=P+Dir*185.;
                Face(Chalk,P-Side*5,P+Side*5,Q+Side*5,Q-Side*5,V::UpVector);
            }
        }
    };
    if(FApp::CanEverRender()){Road(Neubrueck,390.,LaneZ);Road(Schuetzenmatt,355.);Road(BollwerkNord,392.);}
    // Follow the 2 m survey samples all the way to the boulevard. Each
    // transverse strip shares points with its neighbour, including the crown.
    auto EndPoint=[&](double X,double Y){
        const double T=FMath::Clamp((X-ReitWest)/200.,0.,double(UE_ARRAY_COUNT(EdgeZ)-1));
        const int I=FMath::Min(int(T),int(UE_ARRAY_COUNT(EdgeZ))-2);
        const double Z=FMath::Lerp(double(EdgeZ[I]),double(EdgeZ[I+1]),T-I);
        V P=Terrain(X,Y,Z);
        const double Weight=FMath::Clamp((-Y-50400.)/6245.,0.,1.);
        P.Z+=1.+47.*Weight;
        return P;
    };
    auto NorthLip=[&](double Y,double DX){
        const double T=(-Y-50400.)/6245.;
        return EndPoint(-84248.+226.*T+FMath::Lerp(640.,390.,T)*DX,Y);
    };
    for(int I=0;I<44;++I){
        const double Y=-50400.-I*(6245./44.),B=Y-6245./44.;
        for(int J=-6;J<6;++J){
            const double A=J/5.,C=(J+1)/5.;
            const V P=NorthLip(Y,A),Q=NorthLip(Y,C),R=NorthLip(B,C),T=NorthLip(B,A);
            Face(Slate,P,Q,R,T,V::UpVector);
            if(FApp::CanEverRender()){
                const V Up(0,0,1.65);
                Face(J==-6||J==5?Concrete:Asphalt,P+Up,Q+Up,R+Up,T+Up,V::UpVector);
            }
        }
    }
    for(double S:{-1.,1.}){
        V A=NorthLip(-56645.,-1.2*S);
        const V Outer=Neubrueck[10]+WestSide(10)*S*515+V(0,0,LaneZ[10]);
        Face(Stone,A,Outer,Ground(Outer),Ground(A),V::RightVector);
        for(int I=1;I<=44;++I){
            const V B=NorthLip(-56645.+I*6245./44.,-1.2*S);
            Face(Stone,A,B,Ground(B),Ground(A),WestSide(10)*S);
            A=B;
        }
    }
    if(!FApp::CanEverRender())return;
    // Swiss yellow crossings, with individual gaps.
    for(int J:{3,10}){
        const V A=Neubrueck[J-1]+V(0,0,LaneZ[J-1]),B=Neubrueck[J]+V(0,0,LaneZ[J]);
        const V Dir=(B-A)/V::Dist2D(A,B),Side(-Dir.Y,Dir.X,0);
        const V C=FMath::Lerp(A,B,J==3?.39:.78)+V(0,0,3.5);
        for(int I=-3;I<=3;++I){
            const V P=C+Side*(I*99.)-Dir*155.,Q=P+Dir*310.;
            Face(TrafficYellow,P-Side*24,Q-Side*24,Q+Side*24,P+Side*24,V::UpVector);
        }
    }
}

// Four tracks. The bridge crosses the square diagonally, with the brake pier
// beside the skate bowl rather than a continuous retaining wall across the street.
void SchuetzenViadukt()
{
    const V Base(-81273,-66160,ReitGround);
    Frame(Base,Base+V(402,-916,0));
    constexpr double L=-17250.,R=14940.;
    Box(Slate,L,R,-980,980,476,612);
    for(double A:{-16250.,-13600.,-10950.,-2660.,3240.,7440.,11240.,14320.}){
        Box(Stone,A-235,A+235,-895,895,-35,453);
        Box(Slate,A-270,A+270,-922,922,439,476);
        if(FApp::CanEverRender()){
            Box(Concrete,A-237,A+237,-897,897,2,439);
            Box(GraniteBase,A-244,A+244,-905,905,0,52);
            Wear(V(A,898,260),true,168.);
            ReitPrint(A>0?1:2,V(A,897,184),413,241);
            // Both broad sides of the brake pier face a pedestrian approach.
            if(A==-2660. || A==3240.){
                const V U=Along,W=Out;
                for(double S:{-1.,1.}){
                    Origin=Base+U*(A+S*237);
                    Along=-W*S;Out=U*S;
                    for(int K=0;K<4;++K)ReitPrint(K+(S>0?2:0),V(-661+K*440.,0,160),428,256);
                    ReitPosters(-830,1,147,S>0?7:3);
                }
                Origin=Base;Along=U;Out=W;
            }
        }
    }
    if(!FApp::CanEverRender())return;
    for(double S:{-1.,1.}){
        const double Y=S*986;
        Box(BridgeSteel,L,R,Y-9,Y+9,474,608);
        for(double Z:{475.,602.})Box(Graphite,L,R,Y-16,Y+16,Z,Z+10);
        // Only the front and two short returns protrude from the girder.
        // The flanges cover the ends, the deck covers the back.
        const double Web=Y+S*9,Outer=Y+S*13;
        const V Rise(0,0,602-485);
        for(double A=L+45;A<R;A+=228.){
            const V P(A,Outer,485),Q(A+9,Outer,485);
            Face(PowderSteel,P,Q,Q+Rise,P+Rise,V(0,S,0));
            for(double X:{A,A+9}){
                const V U(X,Web,485),W(X,Outer,485);
                Face(PowderSteel,U,W,W+Rise,U+Rise,V(X==A?-1.:1.,0,0));
            }
        }
        for(double A=L+52;A<R;A+=302.)Box(Forged,A,A+7,Y-4,Y+4,608,728);
        for(double Z:{656.,724.})Box(Forged,L,R,Y-3,Y+3,Z,Z+5);
    }
    for(double Y:{-665.,-222.,222.,665.}){
        Box(GraniteBase,L,R,Y-172,Y+172,612,638);
        for(double S:{-1.,1.}){
            const double G=Y+S*71.75;
            Box(BridgeSteel,L,R,G-6,G+6,638,663);
            Box(Alloy,L,R,G-4,G+4,663,669);
        }
        Rod(Forged,V(L,Y,1220),V(R,Y,1220),1.4,4);
    }
    for(double A=L+1200;A<R;A+=4600.){
        for(double S:{-1.,1.}) Box(Zinc,A-11,A+11,907*S-11,907*S+11,610,1370);
        Box(Zinc,A-9,A+9,-919,919,1330,1364);
        for(double Y:{-665.,-222.,222.,665.})Rod(Forged,V(A,Y,1220),V(A,Y,1333),3.,5);
    }
}

// Local Fab instances are optional. No vendor textures or meshes in source control.
void ReitPrint(int I,V P,double Width,double Height,double Depth=4.,V Projection=V::ZeroVector)
{
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    const TCHAR* Art[]={
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0010_Inst.M_T_0010_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0011_Inst.M_T_0011_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0018_Inst.M_T_0018_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0021_Inst.M_T_0021_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0027_Inst.M_T_0027_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0032_Inst.M_T_0032_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0012_Inst.M_T_0012_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0013_Inst.M_T_0013_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0014_Inst.M_T_0014_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0015_Inst.M_T_0015_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0016_Inst.M_T_0016_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0017_Inst.M_T_0017_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0019_Inst.M_T_0019_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0020_Inst.M_T_0020_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0022_Inst.M_T_0022_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0023_Inst.M_T_0023_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0024_Inst.M_T_0024_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0025_Inst.M_T_0025_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0026_Inst.M_T_0026_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0028_Inst.M_T_0028_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0029_Inst.M_T_0029_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0030_Inst.M_T_0030_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0031_Inst.M_T_0031_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0007_Inst.M_T_0007_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0008_Inst.M_T_0008_Inst"),
        TEXT("/Game/Graffiti_Street_Art/Decals/M_T_0009_Inst.M_T_0009_Inst")};
    auto* Source=LoadObject<UMaterialInterface>(nullptr,Art[I%UE_ARRAY_COUNT(Art)],nullptr,LOAD_NoWarn | LOAD_Quiet);
    if(!Source)return;
    auto* Film=NewObject<UDecalComponent>(Host);
    Host->AddInstanceComponent(Film);
    Film->SetupAttachment(Host->GetRootComponent());
    const V Towards=Projection.IsNearlyZero()?Out:Axis(Projection).GetSafeNormal();
    Film->SetRelativeLocationAndRotation(At(P)-Host->GetActorLocation(),
        FRotationMatrix::MakeFromXY(-Towards,-V::UpVector).Rotator());
    Film->DecalSize=V(Depth,Height*.5,Width*.5);
    Film->SetFadeScreenSize(.015f);
    Film->SetSortOrder(1+I%3);
    Film->SetDecalMaterial(Source);
    Film->RegisterComponent();
}
// A layered paint pass in the facade frame. Scraped backing, wet runs and
// interrupted stencil strokes are mesh sections, not hundreds of decal actors.
void ReitPaint(double X,double Y,double Z,double W,double H,int Seed)
{
    FRandomStream Ink(9041+Seed*67);
    const int Base[]={Oxblood,GreenCedar,DeepGlass,KilnRed,RailBlue,WornPlaster};
    const int Pigment[]={Canvas,RedMetal,CopperShade,Linen,TrafficYellow,Pine};
    const V N=V::RightVector;
    const int F=Base[Seed%6];
    for(int J=0;J<12;++J){
        const double L=X+W*(J/12.-.5),R=L+W/12.+.1;
        const double B=Z+Ink.FRandRange(0,7),T=Z+H-Ink.FRandRange(0,12);
        Face(F,V(L,Y,B),V(R,Y,B+3),V(R,Y,T-7),V(L,Y,T),N);
    }
    for(int J=0;J<27;++J){
        const double A=X+W*Ink.FRandRange(-.47,.44);
        const double B=Z+H*Ink.FRandRange(.12,.91);
        const double Stop=FMath::Max(Z,B-Ink.FRandRange(4,42));
        const double D=Ink.FRandRange(.8,3.7);
        const double Front=Y+.16+J*.008;
        Face(J%4==0?Pigment[Seed%6]:Recess,V(A,Front,B),V(A+D,Front,B+3),
             V(A+.6*D,Front,Stop),V(A,Front,Stop-.7),N);
    }
    ReitPrint(6+(Seed%20),V(X,Y+.4,Z+.51*H),W*1.09,H*1.12);
    if(Seed%2==0)ReitPrint(12+(Seed*7)%14,V(X-.31*W,Y+.45,Z+.24*H),W*.38,H*.41);
}

void ReitMarquee()
{
    // The wide red folding shutters belong to the stepped frontage. The
    // adjoining public passage is offset and must never be closed by this set.
    constexpr double Mid=-2945.;
    ReitPaint(Mid-653,2056.7,48,427,107,14);
    ReitPaint(Mid+653,2056.7,48,427,107,11);
    for(int J=-4;J<=4;++J){
        const double X=Mid+J*88.;
        Box(J%3==0?Oxblood:RedMetal,X-43.5,X+43.5,2073,2079,46,341);
        for(double Z:{63.,313.})Box(Graphite,X-45,X-34,2079,2081,Z,Z+9);
    }
    // Original outlined silver piece spanning the seams. Slant each stroke
    // independently and clip the lower tips at the shutter threshold.
    auto Stroke=[&](double A,double B,double C,double D,int Hue){
        const V Delta(C-A,0,D-B),Side=V(-Delta.Z,0,Delta.X).GetSafeNormal();
        for(int K=0;K<4;++K){
            const double Size=K==0?27.:K==1?22.:K==2?15.:2.;
            const V P(Mid+A+(K?0:11),2082+K*.48+A*.0006+B*.0003,B-(K?0:12));
            const V R=Side*Size,U=K==3?Side*10.:V::ZeroVector;
            Face(K==0?TrafficYellow:K==1?Recess:K==2?Hue:Canvas,P-R+U,P+Delta-R+U,
                 P+Delta+R+U,P+R+U,V::RightVector);
        }
    };
    for(int J=0;J<5;++J){
        const double X=-315+122*J,Z=96+14.*(J%2);
        Stroke(X,Z,X+67,Z+171,Linen);
        Stroke(X+49,Z+163,X+122,Z+149,Canvas);
        if(J==1 || J==4){
            Stroke(X+119,Z+156,X+97,Z+78,Linen);
            Stroke(X+100,Z+78,X+38,Z+71,Canvas);
        }
        if(J!=2)Stroke(X+43,Z+83,X+107,Z+5,Linen);
        if(J==2)Stroke(X+1,Z-1,X+102,Z+17,Canvas);
    }
    ReitPrint(21,V(Mid+333,2079,133),144,157);
    ReitPrint(19,V(Mid-346,2079,118),118,134);
    // Sheet metal over the steps, fascia, struts, patched banner and sockets.
    for(int J=0;J<20;++J){
        const double X=Mid-768+J*76.8;
        const V A(X,2080,371),B(X+76.8,2080,371),D(X,2340,344),C(X+76.8,2340,344);
        Face(Lead,A,B,C,D,V::UpVector);
        Face(Forged,A,B,C,D,-V::UpVector);
        Rod(PowderSteel,A,D,2.7,5);
    }
    Rod(Graphite,V(Mid-774,2340,344),V(Mid+774,2340,344),7.,7);
    for(double S:{-1.,1.}){
        const double X=Mid+S*575;
        Rod(Zinc,V(X,2331,16),V(X,2331,346),3.8,7);
        Rod(PowderSteel,V(X,2329,263),V(X,2204,360),4.,6);
        for(int J=0;J<7;++J)Rod(J%2?Chalk:RedMetal,V(X,2331,83+21*J),V(X,2331,88+21*J),4.2,6);
        ReitPosters(Mid+S*430,2082,196,S>0?3:11);
        Wear(V(Mid+S*712,2057,411),true,147.);
    }
    for(int J=0;J<10;++J){
        const double A=Mid-121.+24.2*J;
        const double Y=2353.+5.*FMath::Sin(.84*J),R=2353.+5.*FMath::Sin(.84*(J+1));
        Face(Linen,V(A,Y,311),V(A+24.2,R,308+4*(J%2)),V(A+24.2,R,469),V(A,Y,469),V::RightVector);
    }
    Letter(TEXT("FREIRAUM"),V(Mid,2361,412),35,FColor(34,33,32));
    Letter(TEXT("BLEIBT"),V(Mid,2361,361),40,FColor(180,42,30));
    for(double X:{-3640.,-3210.,-2700.,-2256.}){
        Rod(Amber,V(X,2271,347),V(X,2271,338),7.,7);
    }
    Glow(V(Mid,2265,310),1130.f,535.f,3250.f,2450.f);
}

void ReitPosters(double X,double Y,double Z,int Seed)
{
    // Stagger the torn paper edges. Use one batched quad for each printed area.
    FRandomStream Random(775+Seed);
    const int Paper[]={Canvas,TrafficYellow,RedMetal,RailBlue,Chalk,Copper};
    for(int I=0;I<14;++I){
        const double W=Random.FRandRange(22,41),H=Random.FRandRange(36,58);
        V A(X+Random.FRandRange(-43,28),Y+.12*I,Z+Random.FRandRange(-64,36));
        const V T(W,0,Random.FRandRange(-5,5)),U(-T.Z*H/W,0,H);
        Face(Paper[(Seed+I)%6],A,A+T,A+T+U,A+U,V::RightVector);
        for(int J=0;J<3;++J){
            const V B=A+V(0,.047,0)+T*.1+U*(.19+.13*J),D=T*(J==1?.57:.8),E=U*(J==2?.29:.052);
            Face((I+Seed)%6==2?Chalk:Graphite,B,B+D,B+D+E,B+E,V::RightVector);
        }
    }
}
void ReitWindow(double X,double Y,double Z,double W,double H,int Panes)
{
    const double L=X-W*.5,R=X+W*.5;
    Box(Recess,L-8,R+8,Y,Y+4,Z-9,Z+H+9);
    Box(FactoryGlass,L,R,Y+4,Y+6,Z,Z+H);
    for(double A:{L-10,R+10})Box(WarmAshlar,A-8,A+8,Y,Y+18,Z-14,Z+H+14);
    for(int I=0;I<=Panes;++I){
        const double A=L+I*(W/Panes);
        Box(WornWood,A-3.4,A+3.4,Y+6,Y+12,Z,Z+H);
    }
    for(double Q:{0.,.61,1.})Box(RedCedar,L,R,Y+6,Y+13,Z+H*Q-3,Z+H*Q+3);
    Box(CutStone,L-23,R+23,Y,Y+26,Z-18,Z-6);
    Box(WarmAshlar,L-19,R+19,Y,Y+21,Z+H+7,Z+H+23);
}
// A truncated pyramidal roof with pronounced eaves and an open iron crown.
void ReitTurret(double X,double Y,double Z,double D,double H,bool Crown)
{
    const double R=D*.5,T=Crown?R*.19:4.;
    const V C(X,Y,Z),Top=C+V(0,0,H);
    Box(Graphite,X-R,X+R,Y-R,Y+R,Z-16,Z);
    for(int I=0;I<4;++I){
        auto Corner=[](int K){return V((K==0||K==3)?-1.:1.,K<2?-1.:1.,0);};
        const V A=Corner(I),B=Corner((I+1)%4);
        Face(Graphite,C+A*R,C+B*R,Top+B*T,Top+A*T,V::UpVector);
        Rod(Zinc,C+A*R,Top+A*T,3.,5);
        if(Crown){
            for(int K=0;K<5;++K){
                const V P=Top+FMath::Lerp(A,B,K*.2)*T;
                Rod(Forged,P,P+V(0,0,81),2.,4);
            }
            for(double Rise:{8.,63.})Rod(Forged,Top+A*T+V(0,0,Rise),Top+B*T+V(0,0,Rise),3.,4);
        }
    }
    Rod(Forged,Top,Top+V(0,0,Crown?395.:81.),3.,6);
}
// Hall in sound-check configuration. All stage props share the existing
// static mesh sections. The centre of the deck and the two fire lanes stay free.
void ReitSoundcheck()
{
    HallFrame();
    for(double S:{-1.,1.}){
        Block(S*1190,98,51,107,415,51);
        Block(S*1190,1162,42,92,217,42);
    }
    // Front of house. Offset the mix position to keep a clear central lane
    // from the portal to the stage. Operator faces -Y. Use the same batches
    // as the bar and stage, including faders, rack handles and monitor stands.
    Block(-320,220,52,118,52,52);
    if(!FApp::CanEverRender())return;
    for(double X:{-399.,-241.}){
        for(double Y:{187.,250.})for(double D:{-26.,26.}){
            Rod(Lead,V(X+D-2,Y,7),V(X+D+2,Y,7),5.4,10);
            Box(Alloy,X+D-3,X+D+3,Y-2,Y+2,9,15);
        }
        Box(Graphite,X-34,X+34,179,261,13,92);
        for(double Z:{12.,45.,89.})Box(Alloy,X-35,X+35,178,262,Z,Z+2);
        for(int J=0;J<5;++J){
            const double Z=18.+14.*J;
            Box(Recess,X-28,X+28,261,264,Z,Z+11);
            Box(J==2?RailBlue:Honey,X-24,X-21,264,265,Z+2,Z+6);
            for(int K=0;K<4;++K)Box(Lead,X-13+K*10,X-7+K*10,264,265,Z+2,Z+8);
        }
        for(double S:{-1.,1.})Rod(Alloy,V(X+S*33,260,13),V(X+S*33,260,92),1.7,5);
    }
    Box(WornWood,-437,-203,168,272,92,96);
    Box(Lead,-392,-248,193,265,96,103);
    for(int Strip=0;Strip<24;++Strip){
        const double X=-386.+5.75*Strip,T=240.+10.*FMath::Sin(Strip*2.17);
        Box(Recess,X-1,X+1,227,256,103,103.4);
        Box(Strip%8==7?RedMetal:Chalk,X-2,X+2,T-2,T+2,103.4,105.4);
        for(int K=0;K<3;++K)Rod(K==0?Alloy:K==1?RailBlue:Graphite,
            V(X,198+9*K,103),V(X,198+9*K,106),1.7,6);
        Box(Strip<16?GreenCedar:Honey,X-2,X+2,221,225,103,104);
    }
    for(double X:{-361.,-279.}){
        Rod(PowderSteel,V(X,183,96),V(X,183,128),2.5,6);
        Box(Graphite,X-30,X+30,180,184,113,148);
        Box(DeepGlass,X-28,X+28,184,185,115,146);
        for(int I=0;I<11;++I)Box(I%4?GreenCedar:Honey,X-25+4*I,X-23+4*I,185,186,118,121+I*5%23);
        Rod(Lead,V(X,180,123),V(X+17,176,97),.82,5);
    }
    // Loop the cable at the back of the rack before it enters the taped run.
    for(int K=0;K<34;++K){
        auto Coil=[](int J){return V(-322.+(20.+.12*J)*FMath::Cos(J*.47),204.+20.*FMath::Sin(J*.47),3.+.04*J);};
        Rod(Graphite,Coil(K),Coil(K+1),1.15,5);
    }
    Box(Lead,-1112,-396,204,217,1.74,3.16);
    for(int K=0;K<10;++K)Box(TrafficYellow,-1076+70*K,-1064+70*K,205,216,3.16,3.32);
    // Gaffer crosses at soundcheck, worn heel arcs and paired castor traces
    // near the flight cases. Above the 1.6 cm finish, away from the stair.
    for(double S:{-1.,1.}){
        for(int J=0;J<4;++J){
            const V P(S*(288.+11.*(J%2)),188.-J*483.,1.96);
            const V U(1.,.025*(J-1.5)*S,0),T(-U.Y,U.X,0),H(0,0,.075);
            Face(J==1?Copper:Canvas,P-U*18-T*2,P+U*15-T*2,P+U*14+T*2,P-U*18+T*2,V::UpVector);
            if(J!=2 || S<0.)Face(Canvas,P-T*14-U*2+H,P-T*14+U*2+H,P+T*17+U*2+H,P+T*16-U*2+H,V::UpVector);
        }
        for(double Offset:{-32.,32.}){
            auto Track=[&](int K,double Width){
                const double A=.127*K;
                return V(S*(1081.-(201.+Offset+Width)*FMath::Cos(A)),690.+(201.+Offset+Width)*FMath::Sin(A),1.89);
            };
            for(int K=0;K<12;++K)if((K+int(Offset))%5)
                Face(Grey,Track(K,-.95),Track(K+1,-.92),Track(K+1,.71),Track(K,.72),V::UpVector);
        }
        Wear(V(S*834,672,1.71),false,122.);
        Wear(V(S*381,-1282,1.71),false,149.);
    }
    FRandomStream Scuffs(13576);
    for(int J=0;J<48;++J){
        const V Foot(Scuffs.FRandRange(-653.f,653.f),Scuffs.FRandRange(-1443.f,856.f),1.83+.002*J);
        const double A=Scuffs.FRandRange(0.f,6.28f),R=Scuffs.FRandRange(7.f,18.f);
        auto Heel=[&](int K,double W){
            const double B=A+K*.29;
            return Foot+V((R+W)*FMath::Cos(B),(R+W)*FMath::Sin(B),0);
        };
        for(int K=0;K<3;++K)Face(J%4?Grey:Oak,Heel(K,0),Heel(K+1,0),Heel(K+1,1.3-.3*K),Heel(K,1.6-.3*K),V::UpVector);
    }
    const int Drapes[]={Oxblood,RedCedar,Oxblood,Recess};
    for(int I=0;I<96;++I){
        const double X=-919.+I*19.;
        auto Hem=[&](int K,double Z){
            return V(-919.+K*19.,-2437.+14.*FMath::Cos(K*PI*.5),Z+5.*FMath::Sin(.33*K));
        };
        Face(Drapes[I%4],Hem(I,97),Hem(I+1,97),Hem(I+1,635),Hem(I,635),V::RightVector);
        if(I%4==0)Rod(Brass,V(X,-2437,636),V(X,-2437,652),2.,5);
    }
    Rod(Graphite,V(-919,-2437,653),V(919,-2437,653),6.,8);
    // Four 12 m house rigs (Grosse Halle factsheet, April 2026).
    // Concert trim is a staging choice. Chain motors hang under timber bents.
    for(int J=1;J<=4;++J){
        const double Y=-2460.+J*(4920./9.),Z=543.+32.*J;
        for(double S:{-1.,1.}){
            const double X=S*492.;
            Rod(Forged,V(X,Y,Z+39),V(X,Y,995.-283.*492./1414.),2.,5);
            Box(Graphite,X-19,X+19,Y-12,Y+12,Z+34,Z+70);
            Box(TrafficYellow,X-13,X+13,Y+12,Y+13,Z+47,Z+57);
            Rod(PowderSteel,V(-600,Y+S*16,Z),V(600,Y+S*16,Z),3.,6);
        }
        Rod(PowderSteel,V(-600,Y,Z+39),V(600,Y,Z+39),3.,6);
        for(int K=0;K<24;++K){
            const double X=-600.+50.*K;
            for(double S:{-1.,1.})
                Rod(Zinc,V(X,Y+(K%2?0.:16.*S),Z+(K%2?39.:0.)),
                    V(X+50,Y+(K%2?16.*S:0.),Z+(K%2?0.:39.)),1.8,4);
            if(K%4==0)Rod(Forged,V(X,Y-16,Z),V(X,Y+16,Z),2.2,5);
        }
        Rod(Forged,V(600,Y-16,Z),V(600,Y+16,Z),2.2,5);
        for(int K=-2;K<=2;++K){
            const V P(K*200.,Y,Z-10),D(-K*.18,J==1?.54:-.69,-.82);
            Rod(Graphite,P+V(0,0,10),P,5.,6);
            Rod(Forged,P,P+D*38.,15.,8);
            Rod((J+K)%2?LitShade:Honey,P+D*38.,P+D*41.,10.,14);
        }
    }
    auto Dish=[&](V P,double R){
        Rod(Forged,P,P+V(0,4,0),R,14);
        Rod(Recess,P+V(0,4,0),P+V(0,6,0),R*.83,14);
        Rod(Lead,P+V(0,6,0),P+V(0,8,0),R*.27,9);
    };
    for(double S:{-1.,1.}){
        for(int I=0;I<5;++I){
            const double X=S*838,Z=131+57*I;
            Dish(V(X,-1874,Z),23.);
            Box(PowderSteel,X-43,X+43,-1877,-1870,Z+26,Z+29);
            Box(Amber,X+31,X+35,-1870,-1869,Z-21,Z-19);
        }
        // Two wedge monitors facing the musicians.
        for(double X:{S*218.,S*501.}){
            Box(Recess,X-46,X+46,-1803,-1723,96,121);
            Rod(Lead,V(X-48,-1723,121),V(X+48,-1723,121),2.3,6);
            for(int J=0;J<5;++J)Box(Forged,X-37,X+37,-1724,-1721,99+J*4,100+J*4);
            for(int K=0;K<8;++K){
                auto Cord=[&](int I){return V(X+(S*725.-X)*I/8.,-1755.-39.*FMath::Sin(I*.85),97.7);};
                Rod(Recess,Cord(K),Cord(K+1),1.3,5);
            }
        }
        // Flight cases and bar service on the long sides, away from both doors.
        const double X=S*1190;
        Box(Graphite,X-105,X+105,-315,511,2,95);
        Box(WornWood,X-111,X+111,-323,519,95,104);
        for(int J=-3;J<=3;++J){
            const double Y=96.+J*110;
            Box(Oak,X-102,X+102,Y-52,Y+52,15,92);
            for(int K=0;K<4;++K){
                const V B(X+S*(29.+7.*(J%2)),Y-30+K*14.,104.);
                const int Tint=K==1?Pine:K==2?CopperShade:Bronze;
                Rod(Tint,B,B+V(0,0,20),4.4,7);
                Rod(Tint,B+V(0,0,20),B+V(0,0,29),2.1,7);
                Rod(K%2?Canvas:RedMetal,B+V(0,0,6),B+V(0,0,14),4.6,7);
            }
            if(J%2)Rod(Linen,V(X-S*56,Y,104),V(X-S*56,Y,116),5.,9);
        }
        for(int J=0;J<3;++J){
            const double Y=1021.+142.*J;
            Box(Graphite,X-88,X+88,Y-66,Y+66,13,83);
            for(double Z:{14.,66.,82.})Box(Zinc,X-90,X+90,Y-67,Y+67,Z,Z+2);
            for(double D:{-1.,1.}){
                Rod(PowderSteel,V(X-89,Y+D*65,14),V(X-89,Y+D*65,83),2.,6);
                Rod(PowderSteel,V(X+89,Y+D*65,14),V(X+89,Y+D*65,83),2.,6);
                Rod(Recess,V(X-77,Y+D*49,8),V(X-72,Y+D*49,8),7.,7);
                Rod(Recess,V(X+72,Y+D*49,8),V(X+77,Y+D*49,8),7.,7);
            }
            Box(Canvas,X-22,X+23,Y+66,Y+67,37,58);
        }
        // Inside wall base, masonry courses, ribbed window aprons.
        const double W=S*1417.;
        Box(KilnRed,W-3,W+3,-2494,2494,2,129);
        Box(WornWood,W-7,W+7,-2495,2495,128,139);
        for(int J=0;J<9;++J){
            const double Y=-2190.+J*(4920./9.);
            for(double Z:{331.,482.,622.})Box(WornWood,W-6,W+6,Y-157,Y+157,Z,Z+9);
            Box(GraniteBase,W-8,W+8,Y-149,Y+149,315,331);
            for(double K:{-146.,146.})Box(WornWood,W-5,W+5,Y+K-5,Y+K+5,341,622);
            if(J%2==1){
                Rod(Graphite,V(S*1392,Y,341),V(S*1311,Y,341),4.,6);
                Rod(LitShade,V(S*1311,Y,317),V(S*1311,Y,339),13.,10);
            }
        }
        Glow(V(X-S*86,113,267),1250.f,576.f,S>0?2700.f:4800.f,2750.f);
        Glow(V(S*506,-2121,412),2860.f,701.f,S>0?2650.f:7850.f,4450.f);
    }
    // Kick, snare, cymbals and mic. Keep the central rehearsal marks clear.
    const V Kick(490,-2204,142);
    Rod(Graphite,Kick-V(0,63,0),Kick,46.,18);
    Dish(Kick,45.);
    for(double X:{421.,559.}){
        const V Stand(X,-2251,97);
        Rod(Zinc,Stand,Stand+V(0,0,166),1.6,6);
        Rod(Brass,Stand+V(0,0,157),Stand+V(0,0,160),30.,14);
        Rod(Oxblood,Stand+V(0,0,68),Stand+V(0,0,103),21.,10);
        Rod(Canvas,Stand+V(0,0,103),Stand+V(0,0,104),22.,10);
    }
    for(double X:{-380.,73.}){
        const V P(X,-1904,97);
        Rod(Forged,P,P+V(0,0,151),1.8,6);
        for(int J=0;J<3;++J)Rod(Graphite,P+V(0,0,17),P+V(34*FMath::Cos(J*2.094),34*FMath::Sin(J*2.094),1),1.6,5);
        Rod(Graphite,P+V(0,14,143),P+V(0,-47,159),1.4,6);
        Rod(PowderSteel,P+V(0,-37,157),P+V(0,-56,161),3.7,8);
    }
}

// Allow the enclosed equipment to be culled independently of the roof and
// street elevations. Soundcheck also places the five permanent collision boxes.
void CommitReitInterior(UMaterialInterface* StoneMat,UMaterialInterface* Master)
{
    FBuilder Interior;
    Interior.Share(*this);
    Interior.ReitSoundcheck();
    Interior.Commit(StoneMat,Master,8000.f);
}

// Gable and folded timber doors. Keep the lower reveal clear across the
// full collision opening. These details use the same batches as the shell.
void ReitFrontDetails()
{
    Box(CutStone,-1040,1040,2538,2553,712,731);
    Box(Zinc,-1037,1037,2553,2558,710,716);
    for(double S:{-1.,1.}){
        const double X=1246.*S;
        // Tower belt courses, rainwater heads and running joints at the base.
        for(double H:{68.,675.,758.}){
            Box(CutStone,X-209,X+209,2581,2594,H,H+12);
            Box(Zinc,X-209,X+209,2593,2598,H+11,H+15);
        }
        const double Pipe=X-184*S;
        Rod(Zinc,V(Pipe,2602,26),V(Pipe,2602,732),5.3,8);
        Rod(Forged,V(Pipe,2602,3),V(Pipe,2602,85),7.,8);
        Box(Graphite,Pipe-14,Pipe+14,2590,2616,720,744);
        for(double H:{92.,247.,458.,642.})
            Rod(PowderSteel,V(Pipe,2602,H),V(Pipe,2602,H+3.5),7.,8);
        // A narrow boarded vent to each side of the painted lettering.
        const double L=S*537;
        Box(Recess,L-73,L+73,2538,2545,869,1037);
        for(int J=0;J<10;++J){
            const double H=878.+J*15.;
            Face(WornWood,V(L-68,2556,H),V(L+68,2556,H),V(L+68,2545,H+13),V(L-68,2545,H+13),V::RightVector);
        }
        for(double A:{L-73,L+73}) Box(RedCedar,A-6,A+6,2539,2559,859,1042);
        Box(Oak,L-82,L+82,2540,2561,854,868);
        Box(CutStone,L-82,L+82,2540,2561,1038,1052);
        // Riveted hinges, edge strips and worn kick plate on the open leaves.
        const double Inside=167.*S;
        for(int J=0;J<13;++J){
            const double Y=2190.+J*25.;
            Rod(Oak,V(Inside,Y,8),V(Inside,Y,485),1.1,4);
        }
        for(double Z:{39.,240.,464.}){
            Rod(Forged,V(Inside,2190.,Z),V(Inside,2490,Z),3.,5);
            for(double Y:{2200.,2290.,2380.,2470.})
                Rod(Zinc,V(Inside-S*3.,Y,Z),V(Inside-S*5.,Y,Z),2.,5);
        }
        Rod(Alloy,V(Inside,2442,98),V(Inside,2442,136),2.7,6);
        Face(PowderSteel,V(Inside,2188,6),V(Inside,2494,6),V(Inside,2494,31),V(Inside,2188,31),V(-S,0,0));
        // Cast-iron lamps under the canopy.
        Rod(Graphite,V(S*330,2690,676),V(S*330,2690,642),2.5,5);
        Rod(Forged,V(S*330,2690,641),V(S*330,2690,632),20,12);
        Rod(LitShade,V(S*330,2690,632),V(S*330,2690,623),13.,10);
    }
    // A narrow fanlight and the folded zinc roof edge above the open gate.
    Box(Graphite,-337,337,2540,2552,1169,1280);
    for(int J=-3;J<=3;++J){
        const double X=J*94.;
        Box(FactoryGlass,X-42,X+42,2552,2555,1179,1272);
        Box(RedCedar,X-2,X+2,2555,2561,1180,1273);
    }
    Box(CutStone,-351,351,2540,2562,1156,1174);
    Box(Zinc,-545,545,2826,2832,670,694);
    for(int J=-5;J<=5;++J)Box(Forged,J*95.-2,J*95.+2,2832,2835,667,694);
    // Hand-lettered event panel on the side, away from the main lettering.
    Box(WornWood,-892,-536,2540,2561,746,826);
    Box(Oxblood,-885,-543,2561,2565,751,820);
    Letter(TEXT("ABENDKASSE"),V(-714,2568,787),31,FColor(252,226,180));
}

void ReitHall()
{
    HallFrame();
    // Clear floor measures 28.50 x 50.00 m. Outer walls are built around it.
    // The south portal stays open and the stage leaves both side aisles clear.
    constexpr double Half=1425.,End=2500.,Door=162.;
    for(double S:{-1.,1.}){
        const double X=S*(Half+19.);
        Box(Stone,X-19,X+19,-End-38,End+38,-30,730);
        Box(Stone,S<0?-Half:Door,S<0?-Door:Half,End,End+38,-18,730);
    }
    Box(Stone,-Half,Half,-End-38,-End,-30,730);
    for(double X:{-1246.,1246.})Block(X,2560,411,207,22,411);
    Arch(0,2538,494,Door,162,38,730);
    Box(Slate,-887,887,-2440,-1700,0,95);
    for(int I=0;I<5;++I)Box(Slate,-887,-666,-1700+I*32,-1668+I*32,0,95-I*19);
    if(!FApp::CanEverRender())return;
    // Reverse faces line the inside, the lantern continues all the way to the gables.
    auto Roof=[&](V A,V B,V C,V D,int Finish){
        Face(Finish,A,B,C,D,V::UpVector);
        const V H(0,0,9);
        Face(WornWood,A-H,B-H,C-H,D-H,-V::UpVector);
    };
    LocalFloor=WalnutSeat;
    Box(WalnutSeat,-Half+1,Half-1,-End+1,End-1,.2,1.6);
    Box(WornWood,-888,888,-2441,-1701,94,96.2);
    Box(Recess,-922,922,-2475,-2450,95,669);
    // Keep the backboard with the shell for the long view through the portal.
    Box(Recess,-386,386,-2411,-2406,301,579);
    Letter(TEXT("GROSSE HALLE"),V(0,-2403,465),91,FColor(246,223,175));
    Letter(TEXT("R E I T S C H U L E    /    B E R N"),V(0,-2403,371),31,FColor(239,123,74));
    for(double S:{-1.,1.}){
        Roof(V(S*1558,-2610,685),V(S*1558,2610,685),V(S*352,2610,1360),V(S*352,-2610,1360),Graphite);
        Roof(V(S*412,-2580,1580),V(S*412,2580,1580),V(0,2580,1800),V(0,-2580,1800),Graphite);
        Box(FactoryGlass,S*352-7,S*352+7,-2538,2538,1353,1615);
        for(double A=-2530;A<2540;A+=115.)Box(Oak,S*352-14,S*352+14,A,A+9,1340,1610);
        for(double Z:{1350.,1580.})Box(WornWood,S*352-18,S*352+18,-2560,2560,Z,Z+19);
        Rod(Zinc,V(S*1557,-2580,683),V(S*1557,2580,683),8.,7);
        for(double H:{726.,1324.})Rod(WornWood,V(S*(H<800?1400:365),-2499,H),V(S*(H<800?1400:365),2499,H),13.,5);
        // Gable infill, fanlight and timber fascia.
        const double Y=S*2538;
        const V N(0,S,0);
        for(double D:{-1.,1.}){
            const V A(D*1463,Y,730),B(D*352,Y,1358),C(0,Y,1358),E(0,Y,730);
            Face(WarmAshlar,A,B,C,E,N);
            const V H(0,40*S,0);
            Face(WornPlaster,A-H,B-H,C-H,E-H,-N);
            Rod(RedCedar,A+N*9,B+N*9,13.,6);
        }
        Box(FactoryGlass,-352,352,Y-7,Y+7,1353,1608);
        for(int I=-3;I<=3;++I)Box(WornWood,97.*I-5,97.*I+5,Y-13,Y+13,1353,1610);
        Face(Lamella,V(-351,Y,1608),V(351,Y,1608),V(5,Y,1787),V(-5,Y,1787),N);
        // Tall end windows and paired corner towers.
        const double X=S*1246;
        Box(WarmAshlar,X-207,X+207,2538,2581,0,844);

        Box(GraniteBase,X-212,X+212,2578,2588,0,55);
        ReitTurret(X,2365,870,525,421,true);
        for(int K=-3;K<=3;++K)Box(Oak,X+K*56-7,X+K*56+7,2581,2617,788,856);
        ReitWindow(X,2581,315,182,290,2);
        ReitWindow(S*677,2538,311,357,311,5);
        for(double A:{S*241,S*963}){
            Box(WarmAshlar,A-30,A+30,2538,2578,0,720);
            Box(GraniteBase,A-35,A+35,2538,2584,0,74);
        }
        Box(WarmAshlar,S<0?-1037:270,S<0?-270:1037,2538,2541,0,274);
        ReitPaint(S*615,2541.6,7,656,252,S<0?6:9);
        Wear(V(X+67,2581,289),true,221.);
        ReitPrint(S<0?5:3,V(X,2581,162),345,257);
        ReitPosters(S*239,2579,139,S<0?2:5);
        // Park the hinged leaves against the inside reveals.
        Box(RedCedar,S*178-9,S*178+9,2180,2499,5,489);
        for(double Z:{35.,236.,460.})Box(Forged,S*178-11,S*178+11,2180,2499,Z,Z+9);
        for(double A:{-2450.,2220.})Rod(Zinc,V(S*1480,A,6),V(S*1480,A,725),7.,6);
        Rod(WornWood,V(S*235,2566,424),V(S*235,2760,682),13.,5);
        Rod(WornWood,V(S*235,2566,676),V(S*235,2805,676),12.,6);
        // Braced stage wings and a rig of warm spots.
        Box(Graphite,S*838-45,S*838+45,-1990,-1875,96,396);
        Rod(Forged,V(S*812,-1860,96),V(S*812,-1860,576),8.,6);
    }
    Rod(Forged,V(-812,-1860,576),V(812,-1860,576),10.,6);
    for(int J=-3;J<=3;++J){
        V P(200.*J,-1860,558),Q=P+V(0,34,-46);
        Rod(Forged,P,Q,17.,8); Rod(J%2?Amber:LitShade,Q,Q+V(0,2,-3),14.,14);
    }
    Glow(V(0,-1700,414),740.f,790.f,3300.f,3400.f);
    Box(Graphite,-535,535,2535,2820,676,700);
    Box(Oak,-538,538,2812,2827,660,682);
    ReitFrontDetails();
    Letter(TEXT("GROSSE HALLE"),V(0,2546,1009),89,FColor(233,223,201));
    // Nine longitudinal bays. The trusses must be visible from both entrances.
    for(int J=0;J<=9;++J){
        const double Y=-2460.+J*(4920./9.);
        Rod(WornWood,V(-1414,Y,712),V(0,Y,995),12.,6);
        Rod(WornWood,V(0,Y,995),V(1414,Y,712),12.,6);
        Rod(RedCedar,V(0,Y,995),V(0,Y,1771),9.,5);
        for(double S:{-1.,1.}){
            const V Knee(1368*S,Y,740),Peak(352*S,Y,1332);
            Rod(WornWood,Knee,Peak,13.,6);
            Rod(WornWood,V(0,Y,995),Peak,9.,6);
            Rod(Oak,V(851*S,Y,825),V(851*S,Y,1042),9.,5);
            Box(WornWood,1397*S-13,1397*S+13,Y-14,Y+14,0,752);
            Rod(Graphite,V(1397*S,Y,485),V(1130*S,Y,861),9.,5);
            if(J<9){
                Box(FactoryGlass,S*1422-2,S*1422+2,Y+125,Y+414,348,621);
                for(int K=1;K<=4;++K)Box(Lamella,S*1418-3,S*1418+3,Y+65+K*57,Y+72+K*57,348,621);
            }
        }
        if(J%2){
            Rod(Forged,V(0,Y,995),V(0,Y,756),1.6,4);
            Rod(LitShade,V(0,Y,765),V(0,Y,751),29.,14);
        }
    }
    // Painted side returns below the windows and the inner portal fanlight.
    for(double S:{-1.,1.}){
        HallFrame();
        const V Wall=At(V(S*1425,0,0)),Dir=Out*S;
        Frame(Wall,Wall+Dir);
        // Original two-colour paste-up. A windblown horse, above the brick
        // dado. Build the calligraphic strokes in the existing surface batches.
        const double M=S*(-2190.+2.*(4920./9.));
        auto Stripe=[&](int Dye,double Depth,double A,double B,double C,double D,double Start,double EndWidth){
            const V P(M+S*A,Depth,B),Q(M+S*C,Depth,D);
            const V T=V::CrossProduct(Q-P,V::RightVector).GetSafeNormal();
            Face(Dye,P-T*Start,Q-T*EndWidth,Q+T*EndWidth,P+T*Start,V::RightVector);
        };
        const int Paint=S>0?CopperShade:RedMetal;
        for(int J=0;J<8;++J){
            const double Z=156.+J*16.;
            Stripe(J%3?Paint:Oxblood,1.+.06*J,-195.+J*9,Z,154.+62.*FMath::Sin(J*1.9),Z+9,7.,11.);
        }
        auto Mane=[&](int Dye,double Depth,double W){
            auto Pen=[&](double A,double B,double C,double D,double Radius,double Taper){
                Stripe(Dye,Depth,A,B,C,D,Radius+W,Taper+W);
                Depth+=.045;
            };
            Pen(-75,163,-4,264,9,16);
            Pen(-4,263,52,263,16,17);
            Pen(42,262,75,296,9,1);
            Pen(28,265,26,299,8,1);
            Pen(50,266,112,198,15,10);
            Pen(107,199,94,183,13,10);
            Pen(93,185,27,214,8,13);
            Pen(37,221,-8,162,17,11);
            for(int I=0;I<4;++I)Pen(-12+I*23,269-I*23,-180+I*14,288-30*I,9.,.7);
        };
        Mane(Graphite,1.6,5.);
        Mane(Canvas,2.25,0.);
        Stripe(Graphite,3.,47,250,60,243,4.,1.);
        Stripe(Graphite,3.,88,195,98,191,3.,1.);
        for(int J=0;J<11;++J){
            const double X=-146.+29.*J;
            Stripe(J%3?Paint:Canvas,3.1,X,167.,X+1.,146.+(J*7)%13,1.9,.27);
        }
        ReitPaint(S*(-2190.+5.*(4920./9.)),1.1,148,417,146,S>0?9:16);
        ReitPosters(S*(-2190.+8.*(4920./9.)),1.1,209,S>0?2:5);
        for(int J:{1,3,6,7}){
            const double X=S*(-2190.+J*(4920./9.));
            ReitPaint(X,1.1,149,431,143,J+(S>0?4:12));
        }
    }
    HallFrame();
    const V Centre(0,2496,728);
    auto FanPoint=[&](int K,double R){
        const double A=K*PI/16.;
        return Centre+V(R*FMath::Cos(A),0,R*FMath::Sin(A));
    };
    for(int K=0;K<16;++K){
        Face(K%5?FactoryGlass:DeepGlass,FanPoint(K,12),FanPoint(K,282),
             FanPoint(K+1,282),FanPoint(K+1,12),-V::RightVector);
        Rod(Oak,FanPoint(K,285),FanPoint(K+1,285),9.,6);
        if(K%2==0)Rod(Forged,Centre,FanPoint(K,280),4.,5);
    }
    Rod(Brass,Centre,Centre-V(0,9,0),21.,16);
    Box(WornWood,-308,308,2480,2500,711,730);
    // Rotate the long walls so windows, wear and decals face outwards.
    for(double S:{-1.,1.}){
        HallFrame();
        const V P=At(V(S*1463,0,0)),D=-Out*S;
        Frame(P,P+D);
        for(int J=0;J<9;++J){
            const double X=-2186.+J*(4920./9.);
            Box(WarmAshlar,X-271,X+271,0,4,0,707);
            ReitWindow(X,4,347,295,270,4);
            Box(CutStone,X-280,X-246,0,31,0,713);
            Box(GraniteBase,X-246,X+266,4,8,0,38);
            if(S<0 || J%2==0)ReitPaint(X+9,4.6,39,486,254,J+(S<0?3:13));
            if(S<0 && J%3==0)ReitPosters(X-262,31.4,166,J+17);
            if(J%3==1)Wear(V(X+164,5,313),true,176.);
        }
    }
}

// Long ranges around the courtyard, in the same frame as the riding hall.
void ReitRanges()
{
    HallFrame();
    struct FWing { double L,R,Rear,Front,Eave,Peak; };
    const FWing Wings[]={
        {-1380,430,-4330,-2538,592,943},       // cinema / remise
        {-3480,-1380,-5010,-3520,644,1030},    // Tojo
        {-3630,-2540,-3520,-800,715,995},      // print shop
        {-3840,-2050,-800,2050,648,1260}};     // Sous le Pont / Dachstock
    for(const auto& W:Wings){
        Box(Stone,W.L,W.R,W.Rear,W.Front,-20,W.Eave);
        if(!FApp::CanEverRender())continue;
        const double X=(W.L+W.R)*.5;
        for(double S:{-1.,1.}){
            const double Edge=S<0?W.L-56:W.R+56;
            const V A(Edge,W.Rear-48,W.Eave-30),B(Edge,W.Front+48,W.Eave-30);
            const V C(X,W.Front+48,W.Peak),D(X,W.Rear-48,W.Peak);
            Face(Graphite,A,B,C,D,V::UpVector);
            Face(WornWood,A-V(0,0,7),B-V(0,0,7),C-V(0,0,7),D-V(0,0,7),-V::UpVector);
            Rod(Zinc,A,B,7.,7);Rod(RedCedar,B,C,12.,6);
            for(double Y=W.Rear+42;Y<W.Front;Y+=193.)
                Rod(PowderSteel,V(Edge,Y,W.Eave-28),V(X,Y,W.Peak+2),2.6,4);
            const double Y=S<0?W.Rear:W.Front;
            Face(AgedLime,V(W.L,Y,W.Eave),V(W.R,Y,W.Eave),V(X+6,Y,W.Peak),V(X-6,Y,W.Peak),V(0,S,0));
        }
        Rod(Zinc,V(X,W.Rear-48,W.Peak),V(X,W.Front+48,W.Peak),11.,6);
    }
    // Stone arch with stepped merlons. The bottom 3.50 m of the opening are clear.
    constexpr double Centre=-1756.,Radius=207.;
    Box(Stone,-2050,Centre-Radius,1990,2110,-24,612);
    Box(Stone,Centre+Radius,-1463,1990,2110,-24,612);
    Arch(Centre,2110,350,Radius,204,120,612);
    // Three shallow steps terminate short of the gateway.
    for(int I=0;I<3;++I)Box(Slate,-3820,-2184,2050,2376-I*46,0,15.+15*I);
    if(!FApp::CanEverRender())return;
    for(int K=-2;K<=2;++K){
        const double X=Centre+K*111.,Z=820.-FMath::Abs(K)*92.;
        Box(WarmAshlar,X-56,X+56,1990,2110,610,Z);
        ReitTurret(X,2050,Z,133,K?58.:118.,false);
    }
    Box(RedCedar,Centre-9,Centre+9,2110,2117,623,795);
    for(double S:{-1.,1.}){
        ReitPosters(Centre+S*248,2111,152,S<0?2:4);
        Rod(Forged,V(Centre,2091,354),V(Centre+S*148,2091,491),4.,6);
    }
    Rod(Forged,V(Centre-Radius,2091,350),V(Centre+Radius,2091,350),7.,7);
    Rod(Forged,V(Centre,2091,354),V(Centre,2091,554),4.,6);
    for(int K=0;K<5;++K){
        auto Star=[&](int J){return V(Centre+FMath::Sin(J*2.*PI/5.)*50,2121,604+FMath::Cos(J*2.*PI/5.)*50);};
        Rod(Vermilion,Star(K),Star(K+2),5.,5);
    }
    Letter(TEXT("REITSCHULE"),V(Centre,2119,383),35,FColor(245,226,186));
    // Painted half timber: repeated lozenges and rings, tall projecting central gable.
    Box(WornPlaster,-3840,-2050,2050,2056,43,648);
    for(double Z:{376.,413.,604.})Box(RedCedar,-3850,-2048,2057,2074,Z,Z+19);
    constexpr double Mid=-2945.;
    for(int K=-4;K<=4;++K){
        const double X=Mid+K*194.;
        Box(RedCedar,X-103,X-91,2057,2076,410,614);
        if(FMath::Abs(K)<2)continue;
        if(K%2){
            auto Ring=[&](int J){return V(X+65*FMath::Sin(J*PI/8),2072,527+65*FMath::Cos(J*PI/8));};
            for(int J=0;J<16;++J)Rod(RedCedar,Ring(J),Ring(J+1),9.,5);
            Rod(RedCedar,V(X,2072,422),V(X,2072,466),9.,5);
        }else{
            for(double S:{-1.,1.})Rod(RedCedar,V(X,2072,491),V(X+92*S,2072,599),10.,5);
            Rod(RedCedar,V(X,2072,425),V(X,2072,495),10.,5);
        }
    }
    for(double S:{-1.,1.}){
        const double X=Mid+S*590.;
        for(double D:{-115.,115.}){
            ReitWindow(X+D,2056,164,92,158,2);
            for(int I=-2;I<=2;++I)Box(Forged,X+D+I*17-1.3,X+D+I*17+1.3,2070,2075,162,323);
        }
        ReitPrint(S>0?2:0,V(X,2056,103),516,112);
        const V A(Mid+S*410,2203,629),B(Mid+S*134,2203,1056),C(Mid,2203,1124);
        Rod(WornWood,A,B,23.,7);Rod(WornWood,B,C,23.,7);
        for(const auto& Line:{TPair<V,V>(A,B),TPair<V,V>(B,C)}){
            const V H(0,-520,0);
            Face(Graphite,Line.Key,Line.Value,Line.Value+H,Line.Key+H,V::UpVector);
        }
        Face(PaintedPlaster,V(Mid,2152,590),V(Mid+S*384,2152,590),
             V(Mid+S*112,2152,1050),V(Mid,2152,1112),V::RightVector);
        Rod(RedCedar,V(Mid+S*310,2174,593),V(Mid+S*93,2174,1038),14.,5);
        Rod(RedCedar,V(Mid+S*261,2167,625),V(Mid+S*261,2167,405),12.,5);
        Rod(WornWood,V(Mid+S*271,2067,321),V(Mid+S*342,2198,615),15.,5);
        Rod(RedCedar,V(Mid,2182,1034),V(Mid+S*181,2182,873),11.,5);
        ReitWindow(Mid+S*73,2152,627,105,234,2);
    }
    Box(WornWood,Mid-294,Mid+294,2056,2153,405,612);
    Box(WornWood,Mid-22,Mid+22,2153,2173,583,1114);
    ReitPrint(3,V(Mid,2154,507),440,180);
    ReitMarquee();
    // Festival bunting from the Dachstock eave to the hall's west turret.
    // Temporary anniversary dressing, original two-tone rosettes.
    {
        const V Hook(-2535,2203,629),Eye(-1484,2594,861);
        auto Wire=[&](double T){
            return FMath::Lerp(Hook,Eye,T)-V(0,0,175.*T*(1.-T));
        };
        for(int J=0;J<24;++J)Rod(Forged,Wire(J/24.),Wire((J+1)/24.),1.25,4);
        const int Dye[]={RailBlue,Vermilion,TrafficYellow,Myrtle,RedMetal,RailBlue,TrafficYellow,Vermilion};
        for(int I=0;I<8;++I){
            const double T=(I+.5)/8.,Drop=97.+7.*(I%3);
            auto Cloth=[&](int J,int K){
                const double U=J/6.,H=K/8.,Phase=I*1.92+U*6.2+H*1.4;
                return Wire(T+(U-.5)/12.)+
                    V(H*(16.+6.*FMath::Cos(Phase)),H*(26.+13.*FMath::Sin(Phase)),
                      H*(4.*FMath::Sin(Phase)-Drop));
            };
            for(int J=0;J<6;++J)for(int K=0;K<8;++K){
                const int Ring=FMath::Abs(2*J-5)+FMath::Abs(2*K-7);
                const int Ink=Ring==4?Canvas:Ring==2?Graphite:Dye[I];
                const V A=Cloth(J,K),B=Cloth(J+1,K),C=Cloth(J+1,K+1),D=Cloth(J,K+1);
                Face(Ink,A,B,C,D,V::RightVector);
                Face(Ink,A,B,C,D,-V::RightVector);
            }
            for(double S:{-1.,1.}){
                const V Clip=Wire(T+S/24.);
                Rod(Zinc,Clip+V(0,0,2),Clip-V(0,0,5),2.,5);
            }
        }
    }
    Letter(TEXT("DACHSTOCK"),V(Mid-447,2083,396),30,FColor(252,231,195));
    for(double X:{-3768.,-2132.}){
        Box(RedCedar,X-64,X+64,1938,2071,605,827);
        Box(Canvas,X-47,X+47,2071,2076,680,811);
        ReitTurret(X,2005,842,219,223,false);
        Rod(Zinc,V(X,2082,47),V(X,2082,613),6.,6);
    }
    // Open-sided pitched passage, with a raised strip of glazing along the ridge.
    for(double S:{-1.,1.}){
        const V Edge(Centre+S*303,-790,457),Peak(Centre+S*67,-790,581),T(0,2780,0);
        Face(Graphite,Edge,Peak,Peak+T,Edge+T,V::UpVector);
        const V H(0,0,8);
        Face(WornWood,Edge-H,Peak-H,Peak+T-H,Edge+T-H,-V::UpVector);
        Rod(RedCedar,Peak-H,Peak+T-H,11.,6);
    }
    Box(ClearPane,Centre-67,Centre+67,-790,1988,580,583);
    for(int I=0;I<9;++I){
        const double Y=1930-I*331.;
        for(double S:{-1.,1.}){
            Rod(Oak,V(Centre+S*299,Y,438),V(Centre,Y,598),10.,5);
            Rod(WornWood,V(Centre+S*278,Y,321),V(Centre+S*165,Y,504),9.,5);
        }
        Rod(Forged,V(Centre-283,Y,421),V(Centre+283,Y,421),2.,5);
        for(int J=-4;J<=4;++J){
            const double X=Centre+J*54;
            const int Tints[]={TrafficYellow,Copper,Canvas,RedMetal,RailBlue};
            const V A(X-19,Y,420),B(X+19,Y,420),C(X+4,Y+5,369),D(X+1,Y+5,369);
            Face(Tints[(J+I+4)%5],A,B,C,D,V::RightVector);
            Face(Tints[(J+I+4)%5],A,B,C,D,-V::RightVector);
        }
        if(I%2==0){
            Rod(Forged,V(Centre,Y,420),V(Centre,Y,345),1.4,4);
            for(int K=0;K<8;++K){
                auto Globe=[&](int M,double Angle){
                    const double R=25.*FMath::Cos(Angle);
                    return V(Centre+R*FMath::Cos(M*PI/4),Y+R*FMath::Sin(M*PI/4),321+24*FMath::Sin(Angle));
                };
                for(int J=-2;J<2;++J){
                    const double A=J*.728,B=A+.728;
                    Face(LitShade,Globe(K,A),Globe(K+1,A),Globe(K+1,B),Globe(K,B),Globe(K,A)-V(Centre,Y,321));
                }
            }
            if(I%4==0)Glow(V(Centre,Y,305),342.f,461.f,2800.f,2320.f);
        }
    }
    // Shopfronts facing into the lane. +X points out of the west range.
    for(int K=0;K<2;++K){
        HallFrame();
        const V A=At(K?V(-2540,-800,0):V(-2050,1960,0)),D=-Out;
        Frame(A,A+D);
        PlasterSkin(WornPlaster,0,2698,2,0,610,24);
        for(int J=0;J<6;++J){
            const double X=220+J*449;
            ReitWindow(X,2,371,217,155,3);
            if(J%3==0){
                Box(Recess,X-95,X+95,2,7,0,274);
                Box(Oak,X-80,X+80,7,13,0,247);
                Box(Glass,X-60,X+60,13,16,95,226);
                ReitPosters(X-151,4,156,J+K);
                Letter(K?(J?TEXT("KINO"):TEXT("DRUCKEREI")):(J?TEXT("SOUS LE PONT"):TEXT("RÖSSLI")),V(X,18,296),28,FColor(255,235,191));
            }else{
                ReitPaint(X,2.75,12,446,273,J+7*K);
                if(J%2)ReitPosters(X+138,4,117,J+K*6);
                if(!(J%2))Wear(V(X-49,3.2,312),true,169.);
                if(!K && J==5){
                    // Paired enamel menu cases flush against the restaurant wall.
                    for(double S:{-1.,1.}){
                        const double U=X-28+S*54.;
                        Box(Forged,U-51,U+51,4,14,101,214);
                        Box(S>0?GreenCedar:Oxblood,U-47,U+47,14,15,105,210);
                        Letter(S>0?TEXT("MITTAG"):TEXT("ABEND"),V(U,16,194),14,FColor(252,230,189));
                        for(int Row=0;Row<3;++Row){
                            const double Z=164.-Row*22;
                            Box(Canvas,U-34,U+34,15,15.6,Z,Z+17);
                            for(int K2=0;K2<2;++K2)
                                Box(Graphite,U-29,U+13-8*K2+3*Row,15.6,16,Z+4+6*K2,Z+6+6*K2);
                            Box(RedMetal,U+21,U+29,15.6,16,Z+6,Z+13);
                        }
                    }
                }
            }
        }
    }
    HallFrame();
    Box(WornPlaster,-2540,-1380,-3520,-3516,0,644);
    ReitWindow(-2230,-3516,304,309,214,4);
    ReitWindow(-1660,-3516,304,309,214,4);
    Box(RedCedar,-2111,-1844,-3516,-3508,0,249);
    Letter(TEXT("TOJO THEATER"),V(-1977,-3505,271),36,FColor(250,225,185));
    ReitPaint(-2324,-3515.5,6,392,267,18);
    ReitPaint(-1611,-3515.5,7,427,268,19);
    ReitPosters(-2139,-3506,126,12);
    ReitPrint(17,V(-1977,-3508,101),262,185);
}

void ReitCourt()
{
    HallFrame();
    // Collision on the table, fixed tree seats and long planters. Keep furniture
    // out of the straight route from the spawn through the arch to the theatre.
    Box(Slate,-3437,-3163,3074,3226,67,76);
    for(double X:{-3380.,-3220.})Box(Slate,X-10,X+10,3097,3203,0,68);
    for(double Y:{-3120.,-2060.,-1210.})Box(Stone,-2504,-2345,Y-141,Y+141,0,49);
    for(double X:{-2680.,-2175.})Block(X,2771,23,63,33,23);
    // A shallow asymmetric concrete transition, keep the north half open as an exit.
    const V Bowl(-3748,5853,0);
    auto Rim=[&](int K,int J){
        const double A=K*PI/18.,T=J*.2;
        const double Rise=FMath::SmoothStep(-.65,.28,FMath::Sin(A+.94));
        const double R=(.67+.33*T)*(1.+.092*FMath::Sin(3*A));
        return Bowl+V(717*R*FMath::Cos(A),643*R*FMath::Sin(A),1.+113*Rise*(1.-FMath::Cos(T*PI*.5)));
    };
    for(int K=0;K<36;++K){
        for(int J=0;J<5;++J){
            Face(Slate,Rim(K,J),Rim(K+1,J),Rim(K+1,J+1),Rim(K,J+1),V::UpVector);
            if(FApp::CanEverRender()){
                const V T(0,0,.65);
                Face(Concrete,Rim(K,J)+T,Rim(K+1,J)+T,Rim(K+1,J+1)+T,Rim(K,J+1)+T,V::UpVector);
            }
        }
        const V P=Rim(K,5),Q=Rim(K+1,5);
        Face(Slate,P,Q,V(Q.X,Q.Y,-4),V(P.X,P.Y,-4),P-Bowl);
        if(FApp::CanEverRender())Rod(Zinc,P,Q,3.,5);
    }
    // West edge of Schützenmatte. Keep the entry to the bowl open.
    // Separate the concrete ledge from the rail, with a crossing at both ends.
    Block(-3648,4548,50,395,12,50);
    if(FApp::CanEverRender()){
        Box(Concrete,-4043,-3253,4536,4560,-4,16);
        Box(Zinc,-4043,-3253,4535,4561,16,18);
        for(int N=0;N<=5;++N){
            const double X=-4043.+N*158.;
            Rod(PowderSteel,V(X,4548,18),V(X,4548,103),2.65,7);
            Box(Graphite,X-6,X+6,4542,4554,18,21);
            if(N==5)break;
            for(double Z:{26.,101.})Rod(PowderSteel,V(X,4548,Z),V(X+158,4548,Z),2.3,7);
            Rod(Zinc,V(X,4547,26),V(X+158,4547,101),1.6,5);
            Rod(Zinc,V(X,4549,101),V(X+158,4549,26),1.6,5);
        }
        // Short scuffs follow the actual transition instead of a flat decal.
        FRandomStream Track(3941);
        for(int I=0;I<43;++I){
            const int K=Track.RandRange(0,35),J=Track.RandRange(1,4);
            const double T=Track.FRandRange(.09f,.79f),W=Track.FRandRange(.014f,.056f);
            auto Shoe=[&](int Step,double F){
                return FMath::Lerp(Rim(K,Step),Rim(K+1,Step),F)+V(0,0,.83+.012*I);
            };
            Face(I%6?Grey:Chalk,Shoe(J,T),Shoe(J,T+W),Shoe(J+1,T+W+.11),Shoe(J+1,T+.11),V::UpVector);
        }
    }
    if(!FApp::CanEverRender())return;
    LocalFloor=Asphalt;
    Face(Asphalt,V(-2540,-3516,.71),V(-1463,-3516,.71),V(-1463,-798,.71),V(-2540,-798,.71),V::UpVector);
    Face(Asphalt,V(-2050,-798,.71),V(-1463,-798,.71),V(-1463,2053,.71),V(-2050,2053,.71),V::UpVector);
    // Preserve the weathered asphalt all the way through the gate.
    // Two broken courses of pale pavers in the lane. Individual repair
    // lengths stop at the mouth of the courtyard. No continuous metal strips.
    FRandomStream Lane(426);
    for(double S:{-1.,1.}){
        const double X=-1756.+S*118.;
        double Y=-794.;
        while(Y<1920.){
            const double L=Lane.FRandRange(35.f,64.f),D=Lane.FRandRange(6.7f,9.3f);
            const int Chip=Lane.RandRange(0,12);
            if(Chip!=5){
                const int Finish=Chip<2?CutStone:Chip<6?Grey:Concrete;
                Face(Finish,V(X-D,Y,1.14),V(X+D,Y+.9,1.14),V(X+D-1,Y+L-1.8,1.14),V(X-D,Y+L-1,1.14),V::UpVector);
                if(Chip%3==0)Face(Grey,V(X-D,Y+3,1.31),V(X-D+3,Y+2,1.31),V(X-D+1,Y+13,1.31),V(X-D,Y+11,1.31),V::UpVector);
            }
            Y+=L;
        }
    }
    // Returnable kegs tucked between the hall piers by Sous le Pont.
    for(int J=0;J<3;++J){
        const V P(-1515,-598.+J*53.,1.);
        auto Ring=[&](int Finish,double Low,double High,double R){
            Rod(Finish,P+V(0,0,Low),P+V(0,0,High),R,16);
        };
        Ring(PowderSteel,1,53,19.);
        for(double H:{0.,14.,38.,52.})Ring(Zinc,H,H+2.4,20.);
        Ring(J==1?GreenCedar:RedMetal,24,28,19.2);
        Ring(Graphite,54.4,54.9,16.);
        Ring(Zinc,54.9,55.3,13.);
        Ring(Brass,55.3,57.,4.);
        for(double D:{-1.,1.})Box(Forged,P.X+D*19.4-1.,P.X+D*19.4+1.,P.Y-6,P.Y+6,46,51);
    }
    for(double Y:{-2760.,-600.,1340.,2622.}){
        Rod(Graphite,V(-1756,Y,1),V(-1756,Y,2),30,16);
        Rod(Zinc,V(-1756,Y,2),V(-1756,Y,2.3),23,14);
        for(int J=-2;J<=2;++J)Box(Forged,-1770,-1742,Y+6*J-1,Y+6*J+1,2.3,2.6);
    }
    // A block of storm drains leads to the downpipes. Thin chips, paper and
    // spent leaves collect along the walls instead of filling the walking line.
    FRandomStream Sweep(6187);
    for(int J=0;J<9;++J){
        const double X=J<4?-1490.:J<7?-2499.:-1990.;
        const double Y=J<4?1510.-J*1184.:J<7?-1152.-(J-4)*832.:416.-(J-7)*795.;
        for(int K=0;K<21;++K){
            const double A=Sweep.FRandRange(-PI,PI),R=Sweep.FRandRange(2.,12.);
            const V P(X+Sweep.FRandRange(-15,20),Y+Sweep.FRandRange(-123,127),1.55+.051*K);
            const V D(R*FMath::Cos(A),R*FMath::Sin(A),.65),Side(-D.Y*.44,D.X*.44,.95);
            const int Tint=K%7?K%3?Oak:Thyme:K%2?Canvas:Oxblood;
            Face(Tint,P-D,P+Side,P+D,P-Side,V::UpVector);
        }
        if(J%2==0)Wear(V(X,Y,.94),false,93.);
    }
    // Represent the 4–5 mm grate relief as a surface above the dark inset.
    auto GrateBar=[this](double L,double R,double Back,double Front,double Z){
        Face(Forged,V(L,Back,Z),V(R,Back,Z),V(R,Front,Z),V(L,Front,Z),V::UpVector);
    };
    for(double Y:{-820.,-1810.,-2530.,-3360.}){
        Box(Recess,-1541,-1498,Y-27,Y+27,.8,1.7);
        for(int K=0;K<9;++K)GrateBar(-1541,-1498,Y-26.+K*6,Y-23.+K*6,2.18);
    }
    // The forecourt drains into a narrow channel along the facade.
    // Keep a gap opposite each door. None of the slot covers block movement.
    for(int Side:{-1,1}){
        for(int J=0;J<11;++J){
            const double X=Side*(285.+J*103.);
            Box(GraniteBase,X-51,X+51,2640,2676,.09,.62);
            Box(Recess,X-49,X+49,2646,2670,.62,.95);
            for(int K=0;K<12;++K)
                GrateBar(X-48+8*K,X-44+8*K,2646,2670,1.38);
        }
    }
    for(int J=0;J<92;++J){
        const double X=Sweep.FRandRange(-1435.f,1415.f);
        if(FMath::Abs(X)<235.) continue;
        const V P(X,Sweep.FRandRange(2605.f,2695.f),1.51+.011*J);
        const V D(Sweep.FRandRange(2,8),Sweep.FRandRange(-7,7),.16),Q(-.4*D.Y,.4*D.X,.58);
        Face(J%8?J%3?Thyme:Oak:Canvas,P-D,P+Q,P+D,P-Q,V::UpVector);
    }
    // Weathered outdoor table, painted centre line and perforated metal net.
    Box(CopperShade,-3437,-3163,3074,3226,75.5,77);
    for(double Y:{3076.,3224.,3150.})Box(Canvas,-3437,-3163,Y-1,Y+1,77,77.3);
    for(double X:{-3435.,-3165.})Box(Canvas,X-1,X+1,3074,3226,77,77.3);
    for(int J=0;J<=36;++J)Box(Forged,-3300.5,-3299.5,3069+4.5*J,3070+4.5*J,77,92);
    for(double Z:{81.,86.,91.})Box(Zinc,-3301,-3299,3067,3234,Z,Z+1.3);
    Wear(V(-3355,3167,77),false,61.);
    Cycle(-3760,2510,RedMetal,1);Cycle(-3553,2511,Pine,1);
    Cycle(480,2664,Copper,1);Cycle(701,2664,Graphite,1);
    if(!FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/CityProps/SM_Bench"))){
        for(double X:{-2680.,-2175.})Box(Concrete,X-64,X+64,2737,2805,1,47);
    }
    // Small outdoor tables against the long wall. The clear aisle is 3.4 m wide.
    for(int J=0;J<4;++J){
        const double Y=-1380.-J*511.,X=-1644.;
        Rod(Graphite,V(X,Y,0),V(X,Y,75),4.,6);
        Rod(Lamella,V(X,Y,71),V(X,Y,76),44.,16);
        Rod(Canvas,V(X+15,Y+6,76),V(X+15,Y+6,86),4.8,14);
        Rod(Oak,V(X+15,Y+6,86),V(X+15,Y+6,86.4),3.8,14);
        for(double S:{-1.,1.}){
            const int Paint=(J%2==0)==(S>0.)?RedMetal:GreenCedar;
            const double Q=Y+S*67;
            for(int K=0;K<4;++K)Box(Paint,X-21,X+21,Q-19+10*K,Q-11+10*K,42,45);
            for(double D:{-18.,18.}){
                Rod(PowderSteel,V(X+D,Q-S*23,1),V(X+D,Q+S*26,86),1.6,5);
                Rod(PowderSteel,V(X+D,Q+S*21,1),V(X+D,Q-S*19,43),1.6,5);
            }
            Box(Paint,X-21,X+21,Q+S*23-2,Q+S*23+2,72,85);
        }
    }
    for(double Y:{-3120.,-2060.,-1210.}){
        Box(Lamella,-2506,-2343,Y-143,Y+143,2,50);
        Box(Oak,-2499,-2350,Y-135,Y+135,50,52);
        for(int K=-2;K<=2;++K){
            Rod(Forged,V(-2352,Y+K*65,50),V(-2352,Y+K*65,116),2.,5);
            for(int J=0;J<6;++J){
                const double A=K*.8+J*PI/3;
                const V P(-2424,Y+K*53,51),D(54*FMath::Cos(A),47*FMath::Sin(A),42.+J*6.);
                const V T(-D.Y*.24,D.X*.24,0);
                Face(J%2?Myrtle:Thyme,P,P+D*.65+T,P+D,P+D*.65-T,V::UpVector);
            }
        }
        Rod(Forged,V(-2352,Y-139,116),V(-2352,Y+139,116),3.,6);
    }
    // A screen-printed programme clipped to the middle planter's steel rail.
    {
        const V Mount=At(V(-2352,-2060,116)),Run=-Out;
        Frame(Mount,Mount+Run);
        for(double A:{-65.,65.}){
            Rod(Forged,V(A,0,-2),V(A,0,85),2.,6);
            Box(Zinc,A-5,A+5,-4,4,-4,4);
        }
        Box(WornWood,-85,85,2,6,7,90);
        Box(Graphite,-87,87,-2,9,90,93);
        const int Inks[]={RailBlue,RedMetal,TrafficYellow};
        const TCHAR* Venues[]={TEXT("KINO"),TEXT("TOJO"),TEXT("DACHSTOCK")};
        for(int K=0;K<3;++K){
            const double X=(K-1)*54.,Z=K==1?10.:13.;
            Box(Inks[K],X-25,X+25,6,6.7,Z,Z+73);
            Letter(Venues[K],V(X,7.6,Z+62),K==2?7.:10.,K==2?FColor(28,30,31):FColor(246,239,216));
            for(double D:{-20.,20.})Box(Zinc,X+D-2,X+D+2,6.7,7.5,Z+68,Z+71);
            for(int T=0;T<3;++T)Box(Graphite,X-20,X+18-T*5,6.7,7,Z+6+3*T,Z+7+3*T);
        }
        // Film sprockets, theatre curtain and vinyl record.
        Box(Recess,-75,-33,6.7,7,34,61);
        Box(Canvas,-70,-38,7,7.3,39,56);
        for(int J=0;J<7;++J)for(double H:{35.,58.})
            Box(Chalk,-73+J*5.8,-70+J*5.8,7,7.3,H,H+2);
        for(double S:{-1.,1.})for(int J=0;J<3;++J)
            Rod(J%2?Oxblood:Canvas,V(S*(4+J*6),7,60),V(S*(12+J*4),7,29),2.2,5);
        Rod(Graphite,V(54,6.7,48),V(54,7.2,48),18.,18);
        Rod(RedMetal,V(54,7.2,48),V(54,7.7,48),6.,14);
        HallFrame();
    }
    // String lights with sag between the masonry anchors. The forecourt
    // has daylight openings; the bulbs are emissive, not individual lights.
    for(int J=0;J<4;++J){
        const double Y=-968.-J*682.;
        auto Cable=[&](int I){
            const double T=I/19.;
            return V(-2538.+1071.*T,Y-(J%2?251.:-116.)*T,540.-345.*T*(1.-T));
        };
        for(int I=0;I<19;++I){
            const V P=Cable(I);
            Rod(Recess,P,Cable(I+1),.96,4);
            if(I%2){
                Rod(Forged,P,P-V(0,0,9),2.2,5);
                Rod((I+J)%3?LitShade:Amber,P-V(0,0,9),P-V(0,0,18),5.,8);
            }
        }
        if(J%2)Glow(Cable(9)-V(0,0,39),750.f,612.f,2650.f,2650.f);
    }
    // Additional rear arcade and street elevation on the west ranges.
    const V Start=At(V(-3840,-800,0)),Side=Out;
    Frame(Start,Start+Side);
    for(int J=0;J<7;++J){
        const double X=206.+J*404.;
        Box(WarmAshlar,X-198,X+198,0,4,0,640);
        ReitWindow(X,4,316,215,227,3);
        Box(CutStone,X-199,X-172,0,24,0,640);
        // Neubrueckstrasse. Mesh guards below low graffiti-covered shutters.
        Box(J%3?DeepGlass:Recess,X-80,X+80,4,10,22,96);
        for(double T:{-83.,83.})Box(Forged,X+T-3,X+T+3,4,16,17,101);
        for(double Z:{17.,96.})Box(CutStone,X-90,X+90,4,19,Z,Z+6);
        const double Pitch=J%3?13.:8.;
        for(double Z=27.;Z<95.;Z+=Pitch)Box(Graphite,X-80,X+80,10,15,Z,Z+(J%3?1.5:4.6));
        if(J%3)for(int K=-7;K<=7;++K)Box(Zinc,X+K*10.-.9,X+K*10.+.9,11,16,22,96);
        for(double S:{-1.,1.}){
            const double U=X+S*67.;
            Box(J%2?GreenCedar:RedCedar,U-66,U+66,4,14,112,279);
            for(int K=0;K<6;++K)Box(WornWood,U-65+22*K,U-63+22*K,14,15,113,277);
            for(double Z:{129.,260.})Box(Forged,U+S*35-27,U+S*35+27,15,18,Z,Z+5);
        }
        ReitPrint(J,V(X,15,187),268,143);
    }
    Box(RedCedar,0,2850,4,17,578,605);
    HallFrame();
    const V Back=At(V(-1380,-5010,0)),D=Along;
    Frame(Back,Back-D);
    for(int J=0;J<8;++J){
        ReitWindow(134+J*259,0,282,133,209,2);
        if(J%2)ReitPrint(J,V(123+J*259,0,128),253,197);
    }
}

// Batch canopy instances by species. Reuse the already cooked local Fab trees.
// Some trunks in the city concept are elms. The meshes here are stand-ins.
inline static const V ReitTrees[]={
        {-84528,-67039,958},{-84104,-66190,893},{-83662,-65359,826},
        {-82578,-60623,749},{-82539,-59763,978},{-82555,-58885,806},
        {-83308,-67929,784},{-87350,-72280,713},
        {-90400,-67140,1250},{-89930,-66900,1040},{-91150,-67640,1370},
        {-92970,-66150,1450},{-93560,-65200,982},{-92450,-64750,1120},
        {-89900,-63450,1320},{-90650,-62500,918},{-92100,-61800,1270},
        {-89050,-60780,910},{-88900,-59550,812},{-88800,-58450,1050},
        {-79200,-61850,809},{-78320,-62600,940},{-77100,-63800,833}};
static void ReitCanopy(AActor* Owner,UStaticMesh* Plant,int J)
{
    if(!IsValid(Owner) || !Plant || !Owner->GetRootComponent())return;
    auto* Batch=NewObject<UInstancedStaticMeshComponent>(Owner);
    Owner->AddInstanceComponent(Batch);
    Batch->SetupAttachment(Owner->GetRootComponent());
    Batch->SetMobility(EComponentMobility::Static);
    Batch->SetStaticMesh(Plant);
    Batch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Batch->SetCanEverAffectNavigation(false);
    Batch->SetGenerateOverlapEvents(false);
#if PLATFORM_MAC
    // Same SimpleWind field meshes as BernPreview. Limit near geometry on
    // Metal, leaving normal LOD selection and shadows on the approach.
    Batch->bOverrideMinLOD=true;
    Batch->MinLOD=3;
    Batch->SetWorldPositionOffsetDisableDistance(5100);
    Batch->SetCullDistances(17600,21700);
#else
    Batch->SetCullDistances(18200,32500);
#endif
    const auto Bounds=Plant->GetBoundingBox();
    TArray<FTransform> Transforms;
    Transforms.Reserve((UE_ARRAY_COUNT(ReitTrees)+2)/3);
    for(int I=J;I<int(UE_ARRAY_COUNT(ReitTrees));I+=3){
        const V P=ReitTrees[I];
        const double Scale=P.Z/FMath::Max(1.,Bounds.Max.Z-Bounds.Min.Z);
        const V Foot(P.X,P.Y,ReitGround);
        const double Width=Scale*(I<8?.72:.96);
        Transforms.Emplace(FRotator(0,I*137.,0),
            Foot-Owner->GetActorLocation()-V(0,0,Bounds.Min.Z*Scale+8),V(Width,Width,Scale));
    }
    Batch->AddInstances(Transforms,false,false,false);
    Batch->RegisterComponent();
}
void ReitGrove()
{
    Frame(V::ZeroVector,V::ForwardVector);
    for(int I=0;I<8;++I){
        const V Foot(ReitTrees[I].X,ReitTrees[I].Y,ReitGround);
        Rod(GraniteBase,Foot,Foot+V(0,0,6),81,16);
        Rod(Oak,Foot+V(0,0,6),Foot+V(0,0,7),65,16);
    }
    if(!FApp::CanEverRender())return;
    const TCHAR* Paths[]={
        TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),
        TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),
        TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01")};
    // Never capture the stack builder. Keep a weak owner across travel.
    for(int J=0;J<3;++J){
        const FSoftObjectPath Path(Paths[J]);
        if(auto* Plant=Cast<UStaticMesh>(Path.ResolveObject())){
            ReitCanopy(Host,Plant,J);
            continue;
        }
        const TWeakObjectPtr<AActor> Owner(Host);
        UAssetManager::GetStreamableManager().RequestAsyncLoad(Path,
            FStreamableDelegate::CreateLambda([Owner,Path,J](){
                if(Owner.IsValid())ReitCanopy(Owner.Get(),Cast<UStaticMesh>(Path.ResolveObject()),J);
            }));
    }
}
