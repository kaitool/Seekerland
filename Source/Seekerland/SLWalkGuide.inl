// Local, opt-in directions. The guide only observes the player after atlas travel.
enum class EWalkPath : uint8 { Direct, Matte, Welle };
struct FWalkGuide
{
    TWeakObjectPtr<ASLRunner> Walker;
    TArray<FVector> Points;
    TArray<double> Distance;
    const TCHAR* Goal=TEXT("");
    int32 Metres=0;
    double Bearing=0.;

    void Stop(){Walker.Reset();}

    void Update(ASLRunner* P){
        if(Walker.Get()!=P)return;
        const FVector Foot=P->GetActorLocation()-FVector(0,0,P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
        double Best=400.*400.,Progress=0.;
        int32 Segment=INDEX_NONE;
        for(int32 I=1;I<Points.Num();++I){
            const FVector Near=FMath::ClosestPointOnSegment(Foot,Points[I-1],Points[I]);
            const double Gap=FVector::DistSquared(Foot,Near);
            if(Gap>=Best)continue;
            Best=Gap;
            Progress=Distance[I-1]+FVector::Dist(Points[I-1],Near);
            Segment=I;
        }
        if(Segment==INDEX_NONE){Stop();return;}
        if(FVector::Dist2D(Foot,Points.Last())<90. && FMath::Abs(Foot.Z-Points.Last().Z)<45. &&
           P->GetCharacterMovement()->IsMovingOnGround()){
            Stop();
            P->ClientNotice(FString::Printf(TEXT("Ziel erreicht   ·   %s"),Goal));
            return;
        }
        // Look less than a metre ahead so the arrow turns inside each landing.
        const double Ahead=FMath::Min(Progress+85.,Distance.Last());
        while(Segment+1<Points.Num() && Distance[Segment]<Ahead)++Segment;
        const double T=(Ahead-Distance[Segment-1])/(Distance[Segment]-Distance[Segment-1]);
        const FVector Aim=FMath::Lerp(Points[Segment-1],Points[Segment],T);
        Bearing=(Aim-Foot).Rotation().Yaw;
        Metres=FMath::CeilToInt32((FVector::Dist(Aim,Foot)+Distance.Last()-Ahead)*.01);
    }

    void Start(ASLRunner* P,const FStop& From,const FStop& To,EWalkPath Route){
        Walker=P;
        Goal=To.Name;
        Points.Reset();
        Distance.Reset();
        const bool Up=From.Ground.Z<To.Ground.Z;
        const FVector Top=Up?To.Ground:From.Ground,Bottom=Up?From.Ground:To.Ground;
        Points.Add(Top);
        if(Route==EWalkPath::Matte){
            using Stairs=SLRegion::FMatteStairs;
            const FVector Across(-Stairs::Along.Y,Stairs::Along.X,0);
            Stairs::Centreline([&](FVector Q){
                Points.Add(Stairs::Origin+Stairs::Along*Q.X+Across*Q.Y+FVector::UpVector*Q.Z);
            });
        }else if(Route==EWalkPath::Welle){
            // The upper and lower flat sections end at the actual edge strips.
            const FVector Axis=(Bottom-Top).GetSafeNormal2D();
            Points.Add(Top+Axis*340.);
            Points.Add(Bottom-Axis*552.);
        }
        Points.Add(Bottom);
        if(Up)Algo::Reverse(Points);
        Distance.Add(0.);
        for(int32 I=1;I<Points.Num();++I)
            Distance.Add(Distance[I-1]+FVector::Dist(Points[I-1],Points[I]));
        Update(P);
    }
};
