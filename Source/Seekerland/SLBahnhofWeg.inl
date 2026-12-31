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

// First three centres in EastPerrons, in the hall frame. The last point of
// the approach is the upper lip of the corresponding PerronCut (sector B).
inline static const V TransferCentres[]={
    {-11240,-11610,-12460},{-13180,-13530,-14360}
};
inline static const V NorthCentres[]={
    {-14890,-15240,-16010},{-17030,-17440,-18170}
};
static void TransferPath(TArray<V>& Points,bool North=false){
    const V East=V(5659,-1393,0).GetSafeNormal2D(),South(-East.Y,East.X,0);
    const V Run=V(964,-268,0).GetSafeNormal2D(),Side(-Run.Y,Run.X,0);
    auto Leg=[&](int I,bool Return){
        const auto& Cut=SLRegion::PerronCuts[I];
        const V Mid=North?NorthCentres[I-4]:TransferCentres[I-2];
        const double Floor=Cut.Elevation+3.5;
        constexpr double Lane=140.;
        auto West=[&](int J,double D){
            const auto& Row=SLRegion::ThroughRows[J];
            return V(-115764,-21138,Floor)+Run*Row[0]+Side*(Row[6-I]+D);
        };
        auto Hall=[&](double U,double D,double Z){return V(-92110,-21346,Z)+East*U+South*D;};
        // The guide supplies the two stops at row 7. Pass the bench on the
        // south side, then centre the walker before the skewed handrails.
        const V Path[]={
            West(8,0),West(9,Lane/3.),West(10,Lane),
            Hall(-500,Mid.X+Lane,Floor),Hall(0,Mid.Y+Lane,Floor),Hall(1000,Mid.Z+Lane,Floor),
            Hall(1540,FMath::Lerp(Mid.Z,Cut.Upper,540./820.)+Lane,Floor),
            Hall(1740,FMath::Lerp(Mid.Z,Cut.Upper,740./820.),Floor),
            Hall(1820,Cut.Upper,Cut.Elevation),Hall(2550,Cut.Lower,3654),Hall(3100,Cut.Lower,3654)
        };
        constexpr int N=int(UE_ARRAY_COUNT(Path));
        for(int J=0;J<N;++J)Points.Add(Path[Return?N-1-J:J]);
    };
    Leg(North?4:2,false);
    Leg(North?5:3,true);
}

static void NorthPlatformPath(TArray<V>& Points){
    TransferPath(Points,true);
}
#include "SLBahnhofNord.inl"
#include "SLPerrondetail.inl"

// Platforms 5/6 through 12/13. Work in the same oblique sections as ThroughPerrons,
// so the last soffit meets EastPerrons without a crack or a second end beam.
// Supports and the timetable case are on the north side of the walking lane.
void TransferPlatforms(){
    const bool Visible=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    const V Home=Origin,Run=Along,Cross=Out,Up=V::UpVector;
    const double Width=Span;
    const auto& Rows=SLRegion::ThroughRows;
    constexpr double Half[]={310,320,320,329};
    constexpr double JoinHalf[]={460,391,390,414};
    for(int I:{2,3,4,5}){
        const double Floor=SLRegion::PerronCuts[I].Elevation+3.5;
        auto Bay=[&](int J,double S){
            if(J==11){
                const double D=(I>=4?NorthCentres[I-4].X:TransferCentres[I-2].X)+S*JoinHalf[I-2];
                return V(22845.41015-.99955593*500.-.02979838*D,
                         6135.32518-.02979838*500.+.99955593*D,Floor-Home.Z);
            }
            return V(Rows[J][0],Rows[J][6-I]+S*Half[J-7],Floor-Home.Z);
        };
        for(int J=7;J<=10;++J){
            const V A=Bay(J,0),B=Bay(J+1,0);
            if(Visible){
                // The skew wall on 9/10 ends 8.98 m beyond row 7. Start the
                // roof east of its corner, keeping all edge bands continuous.
                auto Start=[&](double S){
                    return I==4 && J==7?FMath::Lerp(Bay(J,S),Bay(J+1,S),.48):Bay(J,S);
                };
                const V L=Start(-1),R=Start(1),P=Bay(J+1,-1),Q=Bay(J+1,1);
                PerronSurface(I,J,Bay(J,-1),Bay(J,1),P,Q);
                PerronCeiling(L,R,P,Q);
                const V H=Up*414.,T=Up*439.;
                Face(Grey,L+H,R+H,Q+H,P+H,-Up);
                Face(Lead,L+T,R+T,Q+T,P+T,Up);
                if(J==7)Face(Zinc,L+H,R+H,R+T,L+T,-V::ForwardVector);
                for(double S:{-1.,1.}){
                    const V X=Start(S),Y=Bay(J+1,S),N=V(0,S,0);
                    Face(Lead,X+H,Y+H,Y+T,X+T,N);
                    // Continuous edge lights with a recessed metal return.
                    const V D=N*21.,E=Up*11.;
                    Face(Alloy,X+H,Y+H,Y+H-E,X+H-E,N);
                    Face(Honey,X+H-E,Y+H-E,Y+H-D-E,X+H-D-E,-Up);
                    Face(Alloy,X+H-D,Y+H-D,Y+H-D-E,X+H-D-E,-N);
                    // Cable trunking on the platform wall, below the coping.
                    Face(Zinc,X-Up*24.,Y-Up*24.,Y-Up*24.+N*9.,X-Up*24.+N*9.,Up);
                    Face(Lead,X-Up*24.+N*9.,Y-Up*24.+N*9.,Y-Up*38.+N*9.,X-Up*38.+N*9.,N);
                    // Only the canopy starts late at 9/10. Match the full
                    // sleeper run and the changing bisectors of ThroughPerrons.
                    auto Track=[&](int K){
                        V Delta;
                        if(K==11){
                            const V Mid=I>=4?NorthCentres[I-4]:TransferCentres[I-2];
                            Delta=V(500.,Mid.Y-Mid.X,0.);
                        }else if(K==10)Delta=Bay(11,0)-Bay(9,0);
                        else Delta=V(Rows[K+1][0]-Rows[K-1][0],Rows[K+1][6-I]-Rows[K-1][6-I],0.);
                        V Rail=Bay(K,S)+N*(173.*Delta.Size2D()/Delta.X);
                        Rail.Z=4019.-Home.Z;
                        return Rail;
                    };
                    const V U=Track(J),W=Track(J+1);
                    const int Sleepers=FMath::RoundToInt(V::Dist2D(U,W)/63.);
                    const V F=(W-U).GetSafeNormal2D(),Side(-F.Y,F.X,0);
                    PerronTrackBed(U,W,F,Side,Sleepers,J==7);
                    if(J==7 && I<4){
                        // A pair of balises between the rails.
                        for(int K:{9,15}){
                            V M=FMath::Lerp(U,W,(K+.5)/Sleepers);
                            M.Z=4026.-Home.Z;
                            const V D1=F*15.,D2=Side*24.;
                            Face(Amber,M-D1-D2,M+D1-D2,M+D1+D2,M-D1+D2,Up);
                            for(double Sign:{-1.,1.}){
                                const V C=M+D1*Sign,D3=M+D2*Sign;
                                Face(Lead,C-D2,C+D2,C+D2-Up*7.,C-D2-Up*7.,F*Sign);
                                Face(Lead,D3-D1,D3+D1,D3+D1-Up*7.,D3-D1-Up*7.,Side*Sign);
                            }
                        }
                    }
                }
            }
            Frame(At(A),At(B));
            auto Support=[&](double X){
                Block(X,-148,204,14,14,205);
                if(!Visible)return;
                // Match the round piers of sector B, including a short
                // scuff sleeve and a flush collar at the top of the shoe.
                Box(GraniteBase,X-14,X+14,-162,-134,0,8);
                Rod(PowderSteel,V(X,-148,8),V(X,-148,75),13.8,12);
                Rod(Zinc,V(X,-148,75),V(X,-148,400),12.,12);
                Rod(Alloy,V(X,-148,73),V(X,-148,79),14.,14);
                Box(BridgeSteel,X-11,X+11,-245,245,398,414);
                Rod(Zinc,V(X,-148,298),V(X,86,399),6.,6);
                Rod(Zinc,V(X,-148,322),V(X,-233,399),6.,6);
            };
            Support(J==7 && I>=4?1330.:Span*.5);
            if(J==7 && I>=4)NorthWaiting(I,Visible);
            else if(J==7){
                const double X=Span*.5;
                // Recessed yellow departure sheets in a double-sided case.
                Block(X-105,-148,124,91,11,72);
                Block(X-189,-148,26,6,6,26);
                if(Visible){
                    Box(Lead,X-195,X-183,-154,-142,0,54);
                    Box(Alloy,X-196,X-14,-159,-137,52,196);
                    for(double S:{-1.,1.}){
                        const double Y=-148.+S*12.;
                        auto Panel=[&](int Mat,double L,double R,double Z,double Top,double Depth){
                            const V A0(X+L,Y+S*Depth,Z),B0(X+R,Y+S*Depth,Z);
                            const V Rise=Up*(Top-Z);
                            Face(Mat,A0,B0,B0+Rise,A0+Rise,V(0,S,0));
                        };
                        Panel(Recess,-192,-18,56,192,0.);
                        Panel(SbbBlue,-189,-21,162,189,.4);
                        for(double L:{-188.,-132.,-76.}){
                            Panel(Honey,L,L+54,60,159,.4);
                            for(int K=0;K<7;++K)Panel(Lead,L+4,L+50,148-13*K,149-13*K,.8);
                        }
                        if(auto* Text=Letter(TEXT("Bern    Abfahrt"),V(X-105,Y+S,175),17,FColor::White)){
                            Text->SetRelativeRotation((Out*S).Rotation());
                            Text->SetCastShadow(false);
                            Text->SetCullDistance(1750.f);
                        }
                    }
                }
            }
            if(J==8){
                // Three sorting bins, set back from the edge markings.
                const double X=Span*.5+97.;
                Block(X,-148,50,73,25,50);
                if(Visible && !PerronRecycling(X)){
                    Box(Lead,X-70,X+70,-168,-128,0,8);
                    for(int K=-1;K<=1;++K){
                        const double C=X+K*49.;
                        const V Base(C,-148,0);
                        Rod(Zinc,Base+Up*8.,Base+Up*76.,23.5,12);
                        Rod(K<0?RailBlue:K>0?Graphite:Amber,Base+Up*76.,Base+Up*81.,23.5,12);
                        Rod(Alloy,Base+Up*81.,Base+Up*98.,23.5,16);
                        Rod(Recess,Base+Up*98.,Base+Up*99.,16.,16);
                    }
                }
            }
            if(J==7 || J==9){
                const double X=J==7?(I>=4?1160.:510.):Span*.5-245.;
                Block(X,0,305,10,178,43);
                if(Visible){
                    PerronBoard(X,J==7);
                    for(double S:{-1.,1.}){
                        Rod(Alloy,V(X,S*110.,348),V(X,S*110.,414),3.,6);
                        const int Low=I==5?12:I*2+1;
                        const FString Text=J==7?
                            FString::Printf(TEXT("%d     C     %d"),S<0?Low+1:Low,S<0?Low:Low+1):
                            (S<0?TEXT("B    /    Halle"):TEXT("C    /    Welle"));
                        if(auto* Label=Letter(*Text,V(X+S*11.,0,305),J==7?(I>=4?44.:52.):37.,FColor::White)){
                            Label->SetRelativeRotation((Along*S).Rotation());
                            Label->SetCastShadow(false);
                            Label->SetCullDistance(4850.f);
                        }
                    }
                }
            }
            Origin=Home;Along=Run;Out=Cross;Span=Width;
        }
    }
    // The same 47 cm seat height and stand-up clearance as Bench(), with
    // timber slats and a central armrest under the sector signs.
    for(int Seat:{62,63}){
        const V Facing=FRotator(0.,SLRegion::SeatFacing(Seat),0.).Vector();
        const V P=SLRegion::Seats[Seat];
        Frame(P,P+V(Facing.Y,-Facing.X,0));
        Block(0,0,24,93,24,22);
        if(Visible){
            for(double X:{-74.,74.}){
                Box(Lead,X-7,X+7,-21,21,0,4);
                Box(BridgeSteel,X-4,X+4,-6,6,4,40);
                Box(Lead,X-4,X+4,-25,25,39,43);
                Rod(Zinc,V(X,-20,40),V(X,-31,90),3.,6);
            }
            for(double X:{-84.,0.,84.}){
                // One continuous elbow, sharing the end rings of both
                // straight sections so daylight cannot show at the bend.
                auto Tube=[&](int J,int K){
                    const double A=FMath::Clamp(J-1,0,4)*UE_DOUBLE_PI/8.;
                    const double B=K*UE_DOUBLE_PI/4.;
                    const double R=7.+2.4*FMath::Cos(B);
                    return V(X+2.4*FMath::Sin(B),J==6?-25.:10.+R*FMath::Cos(A),
                             J==0?44.:57.+R*FMath::Sin(A));
                };
                for(int J=0;J<6;++J)for(int K=0;K<8;++K){
                    const V A=Tube(J,K),B=Tube(J,K+1);
                    Face(Alloy,A,B,Tube(J+1,K+1),Tube(J+1,K),A-Tube(J,K+4));
                }
            }
            for(int N=0;N<5;++N){
                const double Y=-24.+10.*N,D=-22.-2.*N;
                Box(WalnutSeat,-94,94,Y,Y+8,43,47);
                Box(WalnutSeat,-94,94,D-3,D,53+8*N,59+8*N);
            }
            Rod(WalnutSeat,V(-94,24,45),V(94,24,45),2.,8);
            Rod(WalnutSeat,V(-94,-31.5,91),V(94,-31.5,91),1.5,8);
        }
    }
    Origin=Home;Along=Run;Out=Cross;Span=Width;
}

// Three waiting areas along the curve of tracks 3/4. Bench() sets the
// working frame. Its positive Y points back towards the centre of the path.
void PlatformWaiting(){
    TransferPlatforms();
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
    // Follow the very same vertices as the atlas. Skip both stairs and their
    // lips. Leave a gap around the tactile lines at the lower landings.
    TArray<V> Transfer;
    Transfer.Reserve(44);
    TransferPath(Transfer);
    const int NorthStart=Transfer.Num();
    NorthPlatformPath(Transfer);
    auto Local=[&](V Q){
        const V D=Q-Origin;
        return V(D|Along,D|Out,D.Z+(Q.Z<3700.?1.55:.85));
    };
    for(int J=1;J<Transfer.Num();++J){
        if(J==NorthStart)continue; // separate routes, no marking across the tracks
        const V A=Local(Transfer[J-1]),B=Local(Transfer[J]);
        if(FMath::Abs(B.Z-A.Z)>1.)continue;
        const V D=(B-A).GetSafeNormal2D();
        const double Length=V::Dist2D(A,B);
        const bool Tunnel=A.Z<100.;
        if(Tunnel && FMath::Abs(D.Y)<.9)continue; // existing tactile crossbars
        for(double X=Tunnel?420.:85.;X<Length-(Tunnel?370.:60.);X+=165.){
            const V Centre=A+D*X;
            Patch(GraniteBase,Centre-D*27.,Centre+D*27.,3.);
        }
    }
    for(int I:{2,3,4,5}){
        const V Forward(0,I%2?-1.:1.,0);
        const V Centre=V(3100,SLRegion::PerronCuts[I].Lower,8.55)-Forward*230.;
        Patch(SbbBlue,Centre-Forward*76.,Centre+Forward*76.,53.);
        const V Ink=Centre+V(0,0,.4),Corner=Ink+Forward*42.;
        Patch(Canvas,Corner-Forward*18.,Corner,3.);
        Patch(Canvas,Corner,Corner-V(31,0,0),3.);
        for(double S:{-1.,1.})Patch(Canvas,Corner-V(17,S*14.,0),Corner-V(33,0,0),3.);
        const TCHAR* Labels[]={TEXT("5 / 6"),TEXT("7 / 8"),TEXT("9 / 10"),TEXT("12 / 13")};
        if(auto* Text=Letter(Labels[I-2],Ink-Forward*26.,I<4?31:26,FColor::White)){
            Text->SetRelativeRotation(FRotationMatrix::MakeFromXZ(V::UpVector,Axis(Forward)).Rotator());
            Text->SetCastShadow(false);
            Text->SetCullDistance(2300.f);
        }
    }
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
