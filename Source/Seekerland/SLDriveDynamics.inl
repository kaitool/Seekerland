// Included inside SLLanes::Ride. Speed is cm/s, acceleration cm/s².
inline constexpr double BikeSpeedCap=33./.036;

void TuneRide(FVehicle& Car,const FString& MeshName)
{
    auto Set=[&](double Kmh,double Power,double Brake,double Lock,double Lateral){
        Car.TopSpeed=Kmh/.036;
        Car.Accel=Power;
        Car.Decel=Brake;
        Car.SteerLock=Lock;
        Car.LateralGrip=Lateral;
    };
    if(Car.Bike){
        if(FCString::Strcmp(Car.ModelName,TEXT("Kuriervelo"))==0)Set(33.,221.,475.,38.,370.);
        else Set(33.,246.,505.,41.,401.);
    }else if(MeshName==TEXT("SM_SportsCar"))Set(84.,615.,1010.,39.,886.);
    else if(MeshName==TEXT("SM_Pickup"))Set(66.,349.,742.,37.,660.);
    else if(MeshName==TEXT("SM_SUV"))Set(72.,399.,817.,38.,701.);
    else Set(75.,453.,875.,41.,774.); // Hatchback
}

// The frame, rack and handlebar belong to the bike. Wheels and pedals
// live on separate actors and keep their existing hub and crank pivots.
static void BendCycle(AActor* A,const FVector& Local,double Amount)
{
    const bool Front=Local.X>=0.;
    const double Side=Local.Y<0.?1.:-1.;
    TInlineComponentArray<USLBernMesh*> Parts(A);
    for(auto* Mesh:Parts){
        for(int I=0;I<Mesh->GetNumSections();++I){
            const auto* Part=Mesh->GetProcMeshSection(I);
            if(!Part || Part->bEnableCollision || Part->ProcVertexBuffer.IsEmpty())continue;
            TArray<FVector> Changed;
            Changed.Reserve(Part->ProcVertexBuffer.Num());
            bool Moved=false;
            for(const auto& Vertex:Part->ProcVertexBuffer){
                FVector Q=Vertex.Position;
                const double Weight=Front?
                    FMath::SmoothStep(10.,30.,Q.X)*FMath::SmoothStep(77.,106.,Q.Z):
                    FMath::SmoothStep(26.,68.,-Q.X)*FMath::SmoothStep(30.,74.,Q.Z);
                Moved|=Weight>0.;
                Q+=(Front?FVector(-9,Side*15,-8):FVector(7,Side*9,-6))*(Weight*Amount);
                Changed.Add(Q);
            }
            if(Moved)Mesh->UpdateMeshSection(I,Changed,{},{},{},{});
        }
    }
}

// Use the scratch material already loaded with the street. Face the
// projector into the body and keep it inside the vehicle's footprint.
// One projection per panel half bounds the cost for a repeatedly hit car.
static void ScuffPanel(FVehicle& Car,AActor* A,const FVector& Local,double Force)
{
    const FVector Extent=Car.Half;
    const bool End=FMath::Abs(Local.X)*Extent.Y>=FMath::Abs(Local.Y)*Extent.X;
    const double Across=End?Local.Y:Local.X;
    const double Side=(End?Local.X:Local.Y)<0.?-1.:1.;
    const uint8 Bit=uint8(1u<<((End?0:4)+(Side<0.?2:0)+(Across<0.?1:0)));
    if(Car.Scuffs&Bit)return;
    auto* Source=FindObject<UMaterialInterface>(nullptr,TEXT("/Game/RestaurantScene/Materials/MI_Scratches.MI_Scratches"));
    if(!Source)return;
    const double Reach=End?Extent.Y:Extent.X;
    const double Width=FMath::Min(Reach*.48,44.+Force*39.);
    const double Position=FMath::Clamp(Across,Width-Reach,Reach-Width);
    const double Height=FMath::Clamp(Local.Z,41.,FMath::Max(41.,Extent.Z*1.12));
    const FVector Centre=End?FVector((Extent.X-22.)*Side,Position,Height):
                             FVector(Position,(Extent.Y-22.)*Side,Height);
    const FVector Normal=End?FVector(Side,0,0):FVector(0,Side,0);
    auto* Mark=NewObject<UDecalComponent>(A);
    A->AddInstanceComponent(Mark);
    Mark->SetupAttachment(A->GetRootComponent());
    Mark->SetRelativeLocationAndRotation(Centre,FRotationMatrix::MakeFromXZ(-Normal,FVector::UpVector).Rotator());
    Mark->DecalSize=FVector(21.9,Width,24.+Force*14.);
    Mark->SetFadeScreenSize(.011f);
    Mark->SetDecalMaterial(Source);
    if(auto* Material=Mark->CreateDynamicMaterialInstance())
        Material->SetScalarParameterValue(TEXT("OpacityMult"),.78f+float(Force)*.22f);
    Mark->RegisterComponent();
    Car.Scuffs|=Bit;
}

// Persistent per vehicle, across dismounts and later handovers. A parked
// vehicle can receive a matching impact without a second driver notice.
void RoadImpact(FVehicle& Car,ASLRunner* P,double Speed,const FVector& ContactPoint)
{
    auto* A=Car.Object.Get();
    if(!A || Speed<175.)return;
    const double Now=A->GetWorld()->GetTimeSeconds();
    if(Now<Car.ImpactAfter)return;
    Car.ImpactAfter=Now+.55;
    const double Force=FMath::Clamp(Speed/(Car.Bike?BikeSpeedCap:1900.),0.,1.);
    const double Amount=FMath::Min(1.-Car.Damage,.08+.63*Force*Force);
    Car.Damage+=Amount;
    const FVector Local=A->GetActorTransform().InverseTransformPosition(ContactPoint);
    if(Car.Bike){
        if(Amount>0.)BendCycle(A,Local,Amount);
    }else ScuffPanel(Car,A,Local,Force);
    if(P)P->ClientNotice(FString::Printf(TEXT("%s · Aufprall · Schaden %.0f %%"),Car.ModelName,Car.Damage*100.));
    UE_LOG(LogTemp,Display,TEXT("SL_IMPACT vehicle=%s kmh=%.1f damage=%.2f panel=%d"),Car.ModelName,Speed*.036,Car.Damage,int(Car.Scuffs));
}
