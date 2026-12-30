// Row 7, looking east. Keep the shelter behind the north edge of the
// pedestrian lane. The track numbers skip 11, as in EastPerrons.
void NorthWaiting(int IslandIndex,bool Visible){
    // A single collision box for the glazed back, leaning rail and map.
    // The adjacent roof post is already part of TransferPlatforms.
    Block(1565,-149,106,221,21,106);
    if(!Visible)return;
    const V Up=V::UpVector,Front(0,1,0);
    Box(Concrete,1309,1351,-258,258,383,398);
    // Three narrow ribs turn off the axial guidance strip at the map.
    // They stop short of the shelter, leaving the platform-edge strips bare.
    for(double D:{-9.,0.,9.}){
        const V P(180,D-1.5,1.),Q(2010,D-1.5,1.);
        Face(Chalk,P,Q,Q+Front*3.,P+Front*3.,Up);
        const V A(1675+D,-97,1.),B(1675+D,-11,1.),W(3,0,0);
        Face(Chalk,A,B,B+W,A+W,Up);
    }
    Box(Lead,1344,1786,-169,-157,0,12);
    Box(Zinc,1344,1786,-169,-157,204,212);
    for(double X:{1349.,1570.,1781.})
        Box(Alloy,X-5,X+5,-169,-157,12,204);
    // Two contrasting safety bands cross the transparent panel. Keep the
    // hand support clear of the station plan and its raised marker.
    for(double S:{-1.,1.}){
        const V A(1354,-163+S,12),B(1565,-163+S,12);
        Face(ClearPane,A,B,B+Up*192.,A+Up*192.,Front*S);
        for(double H:{68.,142.}){
            const V C=A+Up*H+Front*S,D=B+Up*H+Front*S;
            Face(Canvas,C,D,D+Up*6.,C+Up*6.,Front*S);
        }
    }
    for(double X:{1349.,1570.})Box(BridgeSteel,X-4,X+4,-157,-135,89,96);
    Rod(Alloy,V(1345,-135,93),V(1574,-135,93),6.,8);
    Box(Zinc,1575,1776,-168,-149,12,204);
    // The six positions on the main passage are scaled from the actual
    // lower stair lips. The red marker identifies the current platform.
    auto Patch=[&](int Id,double A,double B,double H,double Top,double Depth){
        const double Y=-149.+Depth;
        Face(Id,V(A,Y,H),V(B,Y,H),V(B,Y,Top),V(A,Y,Top),Front);
    };
    Patch(SbbBlue,1579,1772,16,200,.5);
    Patch(Canvas,1584,1767,63,157,1.);
    Patch(Lead,1594,1757,113,117,1.5);
    const auto& Cuts=SLRegion::PerronCuts;
    for(int J=0;J<6;++J){
        const double X=1595.+161.*(Cuts[0].Lower-Cuts[J].Lower)/(Cuts[0].Lower-Cuts[5].Lower);
        const bool Here=J==IslandIndex;
        Patch(Here?Vermilion:SbbBlue,X-3,X+3,85,132,2.);
        if(Here){
            Patch(Vermilion,X-9,X+9,119,137,2.5);
            Patch(Canvas,X-4,X+4,124,132,3.);
        }
    }
    for(double H:{76.,148.})Patch(GraniteBase,1591,1760,H,H+2.,1.5);
    if(auto* Label=Letter(IslandIndex==4?TEXT("Bern    9 / 10"):TEXT("Bern   12 / 13"),
                          V(1675,-147,179),22.,FColor::White)){
        Label->SetRelativeRotation(Out.Rotation());
        Label->SetCastShadow(false);
        Label->SetCullDistance(2100.f);
    }
    // A pole-free waiting space next to the rail, with a clear path out
    // towards both the underpass and the Welle.
    for(double X:{1825.,2015.}){
        const V P(X,-165,1.),Q(X,-49,1.);
        Face(Chalk,P,Q,Q+V(4,0,0),P+V(4,0,0),Up);
    }
    Face(Chalk,V(1829,-165,1.),V(2015,-165,1.),V(2015,-161,1.),V(1829,-161,1.),Up);
}
