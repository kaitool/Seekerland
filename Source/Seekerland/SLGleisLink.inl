// Westbound rail, Hirschengraben to Kocherpark, centimetres. Use exactly
// the same bisectors as the clipped rail heads on the bend into Effingerstrasse.
inline void ConnectTracks(FNorthLine& Link){
    auto Axis=[](int I)->V{
        return I<4?SLRegion::FGrid::TramRoute[I+13]:SLRegion::FGrid::Effinger[I-4];
    };
    auto Centre=[&](int I){
        const V M=Axis(I),A=(M-Axis(I-1)).GetSafeNormal2D(),B=(Axis(I+1)-M).GetSafeNormal2D();
        return M+V(-A.Y-B.Y,A.X+B.X,0)*(200./(1.+V::DotProduct(A,B)));
    };
    // Along-segment samples of the road bed from region.bin. The 66/82 m
    // straights have several separate grade changes at the tile boundaries.
    struct FGrade {int I; double T,Z;};
    constexpr FGrade Profile[]={
        {1,0,3962},{1,0.13,3950},{1,0.6,3920.5},{2,0,3887},{3,0,3822.2},
        {3,0.62,3786.7},{4,0,3759.8},{5,0,3757.2},{6,0,3752.9},{7,0,3748.3},
        {8,0,3743.3},{9,0,3738.1},{10,0,3732.9},{11,0,3727.7},{12,0,3722.8},
        {13,0,3718},{13,0.46,3694.1},{14,0,3672.3},{14,0.055,3665.1},{14,0.15,3642.4},
        {14,0.2,3635.9},{14,0.305,3614.62},{14,0.6,3562.4},{14,0.7,3547.5},{14,0.81,3527.2},
        {14,0.88,3516.6},{15,0,3491.8},{15,0.34,3422.2},{15,0.45,3397.5},{15,0.56,3368.8},
        {15,0.77,3323},{15,0.85,3307.3},{15,0.895,3302.8},{15,0.93,3293.5},{15,0.96,3282.2},
        {16,0,3274.2},{16,0.15,3254},{16,0.234,3253}};
    for(const FGrade& G:Profile){
        V P=Centre(G.I);
        if(G.T>0.)P=FMath::Lerp(P,Centre(G.I+1),G.T);
        P.Z=G.Z;
        Link.Push(P);
    }
    // Keep the existing South approach exactly, including the platform anchor.
    const V Approach[]={{-129378,7930,3244},{-131992,7767,3176},{-132989,7704,3141}};
    for(const V& P:Approach)Link.Push(P);
    Link.Station=0.;Link.Hirsch=Link.Dist.Last();
}
