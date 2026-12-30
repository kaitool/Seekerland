// Included in FBuilder. East station and Welle use different survey axes.
// Distances are local centimetres. Heights are walking surfaces in world Z.
inline static const V HallRoute[]={
    {3215,15,4097},{3215,-1550,4097},{3215,-2495,3654},
    // Turn after the meeting point, then pass east of the escalators.
    {3215,-3500,3654},{4140,-3500,3654},{4140,-5240,3654},
    {3100,-5240,3654},{3100,-6030,3654},{3100,-11930,3654},
    {2550,-11930,3654}
};
inline static const V WestReturn[]={
    {0,2180,4090},{-520,2360,4090},{-2304,2360,4090},
    {-2304,2180,4090},{-2078,2180,4090},{-710,2180,4748}
};
static void StationPath(TArray<V>& Points){
    const V East=V(5659,-1393,0).GetSafeNormal2D(),South(-East.Y,East.X,0);
    const V AlongWest=V(964,-268,0).GetSafeNormal2D(),OutWest(-AlongWest.Y,AlongWest.X,0);
    auto Hall=[&](double U,double D,double Z){Points.Add(V(-92110,-21346,Z)+East*U+South*D);};
    auto West=[&](double U,double D,double Z){Points.Add(V(-115764,-21138,Z)+AlongWest*U+OutWest*D);};
    for(const V& Q:HallRoute)Hall(Q.X,Q.Y,Q.Z);
    const auto& Cut=SLRegion::PerronCuts[1];
    const double Floor=Cut.Elevation+3.5;
    Hall(1820,Cut.Upper,Cut.Elevation);
    // Stay on the painted bypass past the columns and the two-sided bench.
    constexpr double Offset=140.;
    auto Approach=[&](double X,double D){
        Hall(X,FMath::Lerp(-10440.,Cut.Upper,(X-1000.)/820.)+D,Floor);
    };
    Approach(1740,0);Approach(1540,Offset);
    Hall(1000,-10440+Offset,Floor);Hall(0,-9620+Offset,Floor);Hall(-500,-9280+Offset,Floor);
    const auto& Rows=SLRegion::ThroughRows;
    West(22000,Rows[10][5]+Offset,Floor);
    West(21000,Rows[9][5]+Offset/3.,Floor);
    West(20500,(Rows[8][5]+Rows[9][5])*.5,Floor);
    for(int J=8;J>=0;--J)
        West(Rows[J][0],Rows[J][5],FMath::Lerp(4090.,Floor,FMath::Min(1.,J*.5)));
    for(const V& Q:WestReturn)West(Q.X,Q.Y,Q.Z);
}

// Three waiting areas along the curve of tracks 3/4. Bench() sets the
// working frame. Its positive Y points back towards the centre of the path.
void PlatformWaiting(){
    const V Home=Origin,Run=Along,Cross=Out;
    const double Width=Span;
    for(int Seat=59;Seat<=61;++Seat){
        const V FaceDir=FRotator(0.,SLRegion::SeatFacing(Seat),0.).Vector();
        Bench(SLRegion::Seats[Seat],1.,V(FaceDir.Y,-FaceDir.X,0));
        Block(172,0,170,8,8,170);
        Block(172,121,299,9,135,36);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
        // Cantilevered wayfinding panel, stainless foot, light and bolted brace.
        Box(Zinc,157,187,-15,15,0,5);
        for(double X:{161.,183.})for(double Y:{-11.,11.})
            Rod(Lead,V(X,Y,5),V(X,Y,7),1.9,6);
        Box(Lead,165,179,-7,7,5,344);
        Box(BridgeSteel,165,179,-14,256,335,344);
        Rod(Zinc,V(172,2,246),V(172,56,335),3.1,8);
        Box(Zinc,163,181,-14,256,263,335);
        Box(SbbBlue,162,182,-12,254,265,333);
        Box(Honey,167,177,21,238,261,263);
        for(double S:{-1.,1.}){
            // The visible face points back towards the approaching walker.
            const bool Westbound=((Along*S)|Run)>0.;
            const double X=172.+S*11.;
            if(auto* Label=Letter(Westbound?TEXT("Welle"):TEXT("Halle"),V(X,153,299),42,FColor::White)){
                Label->SetRelativeRotation((Along*S).Rotation());
                Label->SetCastShadow(false);
                Label->SetCullDistance(4450.f);
            }
            Box(Canvas,X-.5,X+.5,79,81,271,327);
            const V Tip(X,35,319);
            Rod(Canvas,V(X,35,278),Tip,2.8,6);
            for(double D:{-15.,15.})Rod(Canvas,V(X,35+D,303),Tip,2.8,6);
        }
    }
    Origin=Home;Along=Run;Out=Cross;Span=Width;
}

// Lower hall, after CityStairs. The markers use the existing material batches.
// Keep the tactile strips, all stair treads and the platform edge paint intact.
void HallDirections(){
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    auto Patch=[&](int Material,V A,V B,double Half){
        const V Forward=(B-A).GetSafeNormal2D(),Side=V(-Forward.Y,Forward.X,0)*Half;
        Face(Material,A-Side,B-Side,B+Side,A+Side,V::UpVector);
    };
    for(int J=3;J<int(UE_ARRAY_COUNT(HallRoute));++J){
        const V A(HallRoute[J-1].X,HallRoute[J-1].Y,8.55);
        const V B(HallRoute[J].X,HallRoute[J].Y,8.55);
        const double Length=V::Dist2D(A,B);
        const V Run=(B-A).GetSafeNormal2D(),Side(-Run.Y,Run.X,0);
        const int CountMarks=FMath::Max(1,FMath::FloorToInt32(Length/245.));
        for(int K=0;K<CountMarks;++K){
            const V M=A+Run*((K+.5)*Length/CountMarks);
            if((J==4 && K==1) || (J==6 && K==1) || (J==8 && (K==3 || K==14 || K==21))){
                Patch(SbbBlue,M-Run*76.,M+Run*76.,36.);
                const V Surface=M+V(0,0,.4);
                for(double S:{-1.,1.})
                    Patch(Canvas,Surface+Run*40.+Side*(S*18.),Surface+Run*59.,3.);
                if(auto* Text=Letter(TEXT("3 / 4"),Surface-Run*14.,32,FColor::White)){
                    Text->SetRelativeRotation(FRotationMatrix::MakeFromXZ(V::UpVector,Axis(Run)).Rotator());
                    Text->SetCastShadow(false);
                    Text->SetCullDistance(2600.f);
                }
            }else{
                for(double S:{-1.,1.})Patch(GraniteBase,M-Run*24.+Side*(S*5.),M+Run*24.+Side*(S*5.),1.8);
            }
        }
    }
}
