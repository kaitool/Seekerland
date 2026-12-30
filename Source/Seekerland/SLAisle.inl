// Local coordinates relative to the boarding coach. A single signed distance
// keeps both directions continuous and captures all six joints of a consist.
constexpr double CoachPitch=538.,HalfCoach=269.,BusEnd=401.,CabEnd=203.;
static double CabinX(const FJourney& J){return J.Aisle-(J.Coach-3)*CoachPitch;}

// Interpolate the two *actual* bogie transforms across a gangway. A raw
// attach switch on a curve used to introduce a sideways jump and yaw snap.
static FTransform CabinFrame(const FJourney& J)
{
    const FTransform Base=J.Run->Coach(J.Coach)->GetActorTransform();
    const double X=CabinX(J);
    if(J.Run->Bus || FMath::Abs(X)<185.)return Base;
    const int Direction=X<0.?-1:1;
    const auto* Other=J.Run->Coach(J.Coach+Direction);
    if(!Other)return Base;
    const FTransform Adjacent=Other->GetActorTransform();
    const double T=FMath::SmoothStep(185.,2.*HalfCoach-185.,FMath::Abs(X))*
                   (1.-FMath::SmoothStep(0.,.72,J.SeatAlpha));
    const FVector Here=Base.TransformPosition(FVector(X,0,0));
    const FVector There=Adjacent.TransformPosition(FVector(X-Direction*CoachPitch,0,0));
    const FQuat Rotation=FQuat::Slerp(Base.GetRotation(),Adjacent.GetRotation(),T);
    return FTransform(Rotation,FMath::Lerp(Here,There,T)-Rotation.RotateVector(FVector(X,0,0)));
}

static bool WalkCabin(FJourney& J,APlayerController* PC,ASLRunner* P,double Dt)
{
    if(!J.Run->Coach(J.Coach))return false;
    const bool Bus=J.Run->Bus;
    const bool Free=!J.Sitting && J.SeatAlpha<.01;
    auto Axis=[&](const FKey& Positive,const FKey& Negative,const FKey& Stick){
        if(!Free)return 0.;
        const double Value=PC->GetInputAnalogKeyState(Stick);
        const double Pad=FMath::Abs(Value)<.16?0.:FMath::Sign(Value)*(FMath::Abs(Value)-.16)/.84;
        return FMath::Clamp(double(PC->IsInputKeyDown(Positive))-double(PC->IsInputKeyDown(Negative))+Pad,-1.,1.);
    };
    const double Ahead=Axis(EKeys::W,EKeys::S,EKeys::Gamepad_LeftY);
    const double Side=Axis(EKeys::D,EKeys::A,EKeys::Gamepad_LeftX);
    if(Free && (Ahead!=0. || Side!=0.)){
        // First forward press from a window looks down the aisle. A/D can
        // also walk lengthwise while the player looks out a side window.
        if(!J.Walking && FMath::Abs(Ahead)>.12 && FMath::Abs(FMath::Abs(J.Yaw)-90.)<27.){
            J.Yaw=J.Run->Outward?180.:0.;J.Pitch=-4.;J.Reframe();
        }
        J.Walking=true;
    }else if(Free)J.Walking=false;
    const double Limit=Bus?BusEnd:3.*CoachPitch+CabEnd;
    const double Speed=PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift)?302.:184.;
    const double Angle=FMath::DegreesToRadians(J.Yaw);
    const double Norm=FMath::Max(1.,FMath::Sqrt(Ahead*Ahead+Side*Side));
    const double Travel=(Ahead*FMath::Cos(Angle)-Side*FMath::Sin(Angle))*Speed/Norm;
    const double Strafe=(Ahead*FMath::Sin(Angle)+Side*FMath::Cos(Angle))*Speed/Norm;
    const double Before=J.Aisle;
    J.Aisle=FMath::Clamp(J.Aisle+Travel*Dt,-Limit,Limit);
    const int Next=Bus?3:3+FMath::FloorToInt((J.Aisle+HalfCoach)/CoachPitch);
    if(Next!=J.Coach){
        auto* Unit=J.Run->Coach(Next);
        if(!Unit || !J.View->AttachToActor(Unit,FAttachmentTransformRules::KeepWorldTransform))return false;
        if(J.Attached && !P->AttachToActor(Unit,FAttachmentTransformRules::KeepWorldTransform))return false;
        J.Coach=Next;
    }
    // 47 cm bus poles, 59 cm tram poles. Keep the eye and shoulders in
    // the free lane. Widening at the door cannot trap a pedestrian returning.
    const double Width=Bus?16.:23.;
    if(Free){
        J.Lateral=FMath::Clamp(J.Lateral+Strafe*Dt,-Width,Width);
        if(FMath::Abs(Strafe)<12. && FMath::Abs(Travel)>10.)
            J.Lateral=FMath::FInterpTo(J.Lateral,0.,Dt,6.);
    }
    J.Paces+=FMath::Abs(J.Aisle-Before)*.047;
    J.Bob=FMath::FInterpTo(J.Bob,J.Aisle!=Before?1.:0.,Dt,9.);
    return true;
}

static double FreeSeat(const FJourney& J)
{
    const double X=CabinX(J),Centre=J.Run->Bus?-94.:-75.;
    if(X<(Centre-184.)*.5)return -184.;
    return X>(Centre+184.)*.5?184.:Centre;
}

static double SeatSide(const FJourney& J)
{
    // Passenger() occupies -184/+81 on line 3 and bus 19, -184/-81
    // otherwise. In that row C turns the head without moving into the NPC.
    return J.SeatX==-184. && J.Coach==3?J.Run->Side():J.LensSide;
}

// Keep the jump local to the current coach. Test a capsule along the entire
// arc, rejecting water, traffic, walls, overhead obstructions and ledges.
// The passenger stays attached and keeps any stop request if no exit is free.
static bool JumpCabin(FJourney& J,APlayerController* PC,ASLRunner* P,UWorld* W)
{
    auto* Car=J.Run->Coach(J.Coach);
    if(!Car || J.Run->Here!=INDEX_NONE || FMath::Abs(J.Run->LastSpeed)<30.)return false;
    const auto& Fleet=SLLanes::Ride::Session(W);
    const auto* Capsule=P->GetCapsuleComponent();
    const auto Shape=Capsule->GetCollisionShape();
    const double Radius=Capsule->GetScaledCapsuleRadius(),Half=Capsule->GetScaledCapsuleHalfHeight();
    const FVector Lift(0,0,Half+6.),Forward=Car->GetActorForwardVector().GetSafeNormal2D();
    const FVector Right(-Forward.Y,Forward.X,0);
    const double Gravity=FMath::Max(100.,-double(P->GetCharacterMovement()->GetGravityZ()));
    FCollisionQueryParams Query(NAME_None,false,P);
    Query.AddIgnoredActor(Car);
    const double Preferred=J.Run->Train?J.Run->Side():J.Window;
    const double Along=J.Run->Bus?380.:186.;
    const double X=FMath::Clamp(FMath::Lerp(CabinX(J),J.SeatX,J.SeatAlpha),-Along,Along);
    const FVector Foot=Car->GetActorTransform().TransformPosition(FVector(X,0,41));
    for(double Sign:{Preferred,-Preferred}){
        // Never jump towards the other live rail at the station.
        if(J.Run->Train && Sign!=J.Run->Side())continue;
        // The Welle deck stands 13 cm above the train floor. Start a full
        // capsule inboard of the coping and clear the lip on the way out.
        const FVector Out=Right*Sign,Door=Foot+Out*(124.+Radius+(J.Run->Train?55.:22.));
        const FVector OverSill=Foot+Lift+FVector(0,0,J.Run->Train?18.:0.);
        FVector Start;
        if(!SLLanes::Ride::Floor(W,Door,Query,Start,68.) ||
           W->SweepTestByChannel(OverSill,Start+Lift,FQuat::Identity,ECC_Pawn,Shape,Query) ||
           SLLanes::Ride::DoorCrossing(Fleet,Door,Start,Radius,Half,Car))continue;
        for(double Carry:{.87,.58,.32}){
            const FVector Planar=Forward*(J.Run->LastSpeed*Carry)+Out*188.;
            constexpr double Vertical=238.;
            const FVector Velocity=Planar+FVector(0,0,Vertical);
            FVector Ground;
            if(!SLLanes::Ride::Floor(W,Start+Planar*(2.*Vertical/Gravity),Query,Ground,61.))continue;
            const double Disc=Vertical*Vertical-2.*Gravity*(Ground.Z-Start.Z);
            if(Disc<=0.)continue;
            const double Time=(Vertical+FMath::Sqrt(Disc))/Gravity;
            if(!SLLanes::Ride::Floor(W,Start+Planar*Time,Query,Ground,61.) ||
               SLLanes::Ride::DoorCrossing(Fleet,Start,Ground,Radius,Half,Car))continue;
            FVector Last=Start+Lift;
            bool Blocked=false;
            for(int K=1;K<=5;++K){
                const double T=Time*K/5.;
                const FVector At=K==5?Ground+Lift:Start+Lift+Velocity*T-FVector(0,0,.5*Gravity*T*T);
                if(W->SweepTestByChannel(Last,At,FQuat::Identity,ECC_Pawn,Shape,Query)){
                    Blocked=true;break;
                }
                Last=At;
            }
            if(Blocked)continue;
            J.Facing=PlatformLook(P,Start+Lift,Planar.Rotation());
            UE_LOG(LogTemp,Display,TEXT("SL_TRANSIT jump line=%d car=%d speed=%.1f"),
                J.Run->Number(),J.Coach+1,J.Run->LastSpeed);
            Leave(J,PC,Start+Lift);
            P->BailOut(Velocity);
            return true;
        }
    }
    return false;
}
