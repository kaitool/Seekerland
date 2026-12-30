// Local, opt-in directions. The guide only observes the player after atlas travel.
enum class EWalkPath : uint8 { Direct, Matte, Welle, Sulgenau, Reitschule, Station, Shops, Passage, Walder, Kornhaus, Transfer, Markt, NorthPlatform, Monbijou, Hallwyl, Flora, Weiher };

// Keep each path independent of the ordering of atlas stops.
inline const FVector FloraTurns[]={
    {-115060,38300,2584.85},{-114450,38500,2582.58},{-113620,39200,2542.2},
    {-112200,39360,2540},{-111660,39900,2558.6},{-111400,40530,2600.45},
    {-111270,40800,2673.35},{-111133,41080,2770.18}
};
inline const FVector WeiherTurns[]={
    {-49350,9710,349},{-49840,9650,349},{-50400,9630,349}
};
inline const FVector MonbijouTurns[]={
    {-129700,46880,2316.70},{-129050,47560,2243.10},{-128600,48280,2201.67}
};
inline const FVector HallwylTurns[]={
    {-13404.94,60594.95,2892.15},{-14487.95,60669.78,2897.67},{-15041.31,60579.35,2900.52},
    {-15178.7,60311.78,2907.87},{-15193.63,60225.05,2929},{-15216.02,60094.96,2985}
};

// Follow the south side of the two metre-gauge tracks, outside the basin footprints.
inline const FVector MarktTurns[]={
    {-56000,-16895,4151.57},{-53000,-16205,4138.88},{-50000,-15550,4136.75},
    {-46000,-14860,4127.5},{-43100,-14704,4115.9},{-41200,-14560,4107}
};

// From Bahnhofplatz to the gate. Z describes the walking surface, not the
// centre of the character capsule. The opt-in movement test shares these XYs.
inline const FVector ReitPath[]={
    {-88490,-19611,4133},{-87238,-19919,4126},{-85833,-20615,4112},{-85352,-20781,4110},
    {-84952,-21117,4103},{-84771,-21416,4104},{-84659,-21927,4094},{-84697,-22275,4090},
    {-85600,-27000,4047},{-85800,-30100,3995},{-85430,-36000,3877},{-84930,-42000,3759},
    {-84750,-45000,3709},{-84500,-48300,3636},{-83300,-50400,3577},{-82750,-53500,3484},
    {-82100,-56300,3397},{-80300,-59500,3390},{-79600,-63700,3390},{-80000,-66150,3390},
    {-81000,-67400,3390},{-81997,-67590,3390},
};

// Café aisle to the bus. Cross the door at its centre, then pass between
// the tree and menu board and walk along the open side of the shelter.
inline const FVector SulgenauTurns[]={
    {-120314.21,66168.90,2052},{-120989.19,66251.33,2054},
    {-120929.22,66742.43,2062},{-121346.12,66793.35,2061},
    {-121236.17,67693.60,2057},
};
// Follow each door axis before turning. The partition between the two
// shops is solid, and the open leaves extend into the rooms.
inline const FVector FloristTurns[]={
    {-120959.32,66495.96,2058},{-120284.33,66413.52,2063}
};
// The two walks meet under the glass roof. Keep the local height changes
// through the court and the dogleg in front of the old cinema.
inline const FVector NeuengasseTurns[]={
    {-84332.19,-28615.78,3654},{-83550.52,-28808.2,4030},
    {-83401.96,-28844.77,4028.81},{-82865.96,-28976.71,4017.8},
    {-80000,-28340,4024.1},{-78730,-27786,4033.96},
    {-77530,-27531,4046.76},{-77547,-27405,4044.2},
    {-77575,-27199,4063.6},{-77834,-25279,4081.98},
    {-77908,-23627,4099.48},{-77521,-22023,4116.9}
};
inline const FVector PassageSouth[]={
    {-77424,-21622,4115.6},{-77376,-21422,4123.4},
    {-77323,-21203,4123.6},{-77279,-21021,4146.6},
    {-77225,-20799,4183.4},{-77182,-20620,4183.36},
    {-77494,-20033,4188.89},{-77399,-19621,4191.9},
    {-76971,-17769,4194.6},{-76590,-16122,4173},
    {-76495,-15710,4164.05}
};
inline const FVector WalderSill[]={
    {-77742.02,-21952.97,4141},{-77640.92,-21977.37,4118.3},
    {-77517.46,-22007.17,4117.07}
};
inline const FVector SpitalAisle[]={
    {-75159.1,-15948.26,4160.48},{-75219.61,-16205.24,4176},
    {-75249.63,-16332.75,4181},{-75305.79,-16571.23,4181}
};
// The gallery and dining room share a wall. Cross the terrace at the foot
// of the two granite stairs and keep clear of the bistro chairs.
inline const FVector KornhausTurns[]={
    {-33390.84,-23485.65,3924},{-33334.16,-23473.34,3908},
    {-33269.67,-23459.33,3891},{-33226.67,-23449.99,3870.7},
    {-33159.81,-23757.81,3878.1},{-33092.75,-24066.62,3876.45},
    {-32958.83,-24683.24,3876.4},{-33001.83,-24692.58,3898},
    {-33066.32,-24706.59,3908},{-33123,-24718.9,3924}
};
// Each atlas entry owns one immutable route, shared by the list, map and arrow.
struct FWalkRoute
{
    TArray<FVector> Points;
    TArray<double> Distance;
    double ArrivalRadius;

    FWalkRoute(const FStop& From,const FStop& To,EWalkPath Route){
        const bool Passage=Route==EWalkPath::Passage || Route==EWalkPath::Walder;
        const bool Up=(Route==EWalkPath::Sulgenau || Route==EWalkPath::Shops || Passage) ? From.Ground.Y>To.Ground.Y :
            Route==EWalkPath::Kornhaus ? From.Ground.Y<To.Ground.Y :
            (Route==EWalkPath::Transfer || Route==EWalkPath::NorthPlatform) ? From.Ground.Y<To.Ground.Y :
            Route==EWalkPath::Flora ? From.Ground.X>To.Ground.X :
            (Route==EWalkPath::Hallwyl || Route==EWalkPath::Weiher) ? From.Ground.X<To.Ground.X :
            (Route==EWalkPath::Markt || Route==EWalkPath::Monbijou) ? From.Ground.X>To.Ground.X :
            Route==EWalkPath::Station ? From.Ground.X<To.Ground.X : From.Ground.Z<To.Ground.Z;
        // Keep the entire bus arrival circle at least two metres off the
        // centreline. A player standing in the braking zone stops the bus.
        ArrivalRadius=Route==EWalkPath::Sulgenau && !Up ? 64. : 90.;
        if(Route==EWalkPath::Walder && Up)ArrivalRadius=48.;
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
        }else if(Route==EWalkPath::Sulgenau){
            for(const auto& Turn:SulgenauTurns)Points.Add(Turn);
        }else if(Route==EWalkPath::Shops){
            Points.Add(SulgenauTurns[0]);Points.Add(SulgenauTurns[1]);
            for(const auto& Turn:FloristTurns)Points.Add(Turn);
        }else if(Passage){
            if(Route==EWalkPath::Walder)Points.Append(WalderSill);
            else Points.Append(NeuengasseTurns);
            // The southern portal is the end of one walk and a bend in the other.
            const int32 Count=int32(UE_ARRAY_COUNT(PassageSouth))-(Route==EWalkPath::Passage?1:0);
            Points.Append(PassageSouth,Count);
            if(Route==EWalkPath::Walder)Points.Append(SpitalAisle);
        }else if(Route==EWalkPath::Kornhaus){
            Points.Append(KornhausTurns);
        }else if(Route==EWalkPath::Transfer){
            SLBernStreet::FBuilder::TransferPath(Points);
        }else if(Route==EWalkPath::NorthPlatform){
            SLBernStreet::FBuilder::NorthPlatformPath(Points);
        }else if(Route==EWalkPath::Markt){
            Points.Append(MarktTurns);
        }else if(Route==EWalkPath::Monbijou){
            Points.Append(MonbijouTurns);
        }else if(Route==EWalkPath::Hallwyl){
            Points.Append(HallwylTurns);
        }else if(Route==EWalkPath::Flora){
            Points.Append(FloraTurns);
        }else if(Route==EWalkPath::Weiher){
            Points.Append(WeiherTurns);
        }else if(Route==EWalkPath::Station){
            SLBernStreet::FBuilder::StationPath(Points);
        }else if(Route==EWalkPath::Reitschule){
            // The gate is the last travel target, added as Bottom below.
            for(int I=0;I<int(UE_ARRAY_COUNT(ReitPath))-1;++I)Points.Add(ReitPath[I]);
        }
        Points.Add(Bottom);
        if(Up)Algo::Reverse(Points);
        Distance.Add(0.);
        for(int32 I=1;I<Points.Num();++I)
            Distance.Add(Distance[I-1]+FVector::Dist(Points[I-1],Points[I]));
    }
};
struct FWalkGuide
{
    TWeakObjectPtr<ASLRunner> Walker;
    const FWalkRoute* Route=nullptr;
    const TCHAR* Goal=TEXT("");
    int32 Metres=0;
    double Bearing=0.;

    void Stop(){Walker.Reset();Route=nullptr;}

    void Update(ASLRunner* P){
        if(Walker.Get()!=P || !Route)return;
        const auto& Points=Route->Points;
        const auto& Distance=Route->Distance;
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
        if(Segment==INDEX_NONE){
            UE_LOG(LogTemp,Display,TEXT("SL_GUIDE off_route destination=%s"),Goal);
            Stop();
            P->ClientNotice(TEXT("Weg verlassen   ·   M öffnet die Karte"));
            return;
        }
        if(FVector::Dist2D(Foot,Points.Last())<Route->ArrivalRadius && FMath::Abs(Foot.Z-Points.Last().Z)<45. &&
           P->GetCharacterMovement()->IsMovingOnGround()){
            UE_LOG(LogTemp,Display,TEXT("SL_GUIDE arrived destination=%s"),Goal);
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

    void Start(ASLRunner* P,const FWalkRoute& Path,const TCHAR* Destination){
        Walker=P;
        Route=&Path;
        Goal=Destination;
        UE_LOG(LogTemp,Display,TEXT("SL_GUIDE start destination=%s metres=%.1f"),Goal,Path.Distance.Last()*.01);
        Update(P);
    }
};
