// Standalone exploration. Replicated hunts keep their existing traffic clock.
#include "GameFramework/SpringArmComponent.h"

namespace SLLanes
{
namespace Ride
{
struct FBay
{
    FVector Origin;
    double Yaw;
    const TCHAR* Asset; // nullptr = pedal cycle
    const TCHAR* Keeper;
    const TCHAR* Label;
};

// Clear of the railway piers, the station entrance and the Bollwerk test path.
const FBay Bays[]={
    {{-81840,-68800,3390},47.,nullptr,TEXT("SL.TableService"),TEXT("Hofservice")},
    {{-81584,-65910,3390},47.,TEXT("/Game/VehicleVarietyPack/Meshes/SM_Pickup.SM_Pickup"),TEXT("SL.LoadCrew"),TEXT("Bühnentechnik")},
    {{-80600,-65000,3390},47.,TEXT("/Game/VehicleVarietyPack/Meshes/SM_SportsCar.SM_SportsCar"),TEXT("SL.EventDriver"),TEXT("Fahrdienst")},
    {{-87550,-17890,4158},-104.,nullptr,TEXT("SL.Departures"),TEXT("Pendlerin")}
};

struct FVehicle
{
    TWeakObjectPtr<AActor> Object;
    int BayIndex=INDEX_NONE;
    TWeakObjectPtr<AActor> Keeper;
    TWeakObjectPtr<UBoxComponent> Block;
    TArray<TWeakObjectPtr<USceneComponent>> Wheels;
    FVector Half=FVector::ZeroVector;
    double Travel=0., FrontTravel=0., CrankPhase=0., RetryAt=0.;
    bool Bike=false, Ready=false, Borrowed=false;
    const TCHAR* ModelName=TEXT("Velo");
    FVector Seat=FVector(-20,0,99);
    double Axles=104., Accel=175., Decel=435.;
    double TopSpeed=0.,SteerLock=0.,LateralGrip=0.,Damage=0.,ImpactAfter=0.;
    uint8 Scuffs=0;
    bool Occupied=false, Kerbside=false;
    TWeakObjectPtr<USceneComponent> Driver;
    FTimerHandle LaneTimer;
    double DriverClearAt=0.;
};
struct FTraffic
{
    TWeakObjectPtr<AActor> Unit;
    FVector Half, Previous;
    bool Tracked=false;
    TWeakObjectPtr<UBoxComponent> Guard,CameraHull;
    FVector Velocity=FVector::ZeroVector;
    double MovingUntil=0., SampleWait=0.;
};
// Cosmetic Mass actors are positioned by route timers. Their root velocity
// is not a walking speed, and enabling their physics would fight the route.
struct FWalker
{
    TWeakObjectPtr<AActor> Body;
    FVector Last=FVector::ZeroVector,Velocity=FVector::ZeroVector;
    double Stamp=-1.;
};
// A slow uphill or parking manoeuvre can fail the movement sweep at every
// substep. Notify once per obstruction, even with a held trigger and wheel jitter.
struct FObstacleNotice
{
    double Trying=0.,ClearTime=0.;
    bool Shown=false;
    void Clear(double Dt)
    {
        if((Shown || Trying>0.) && (ClearTime+=Dt)>=.35){
            Trying=0.;Shown=false;
        }
    }
    bool Blocked(double Dt,bool Impact,bool Driving)
    {
        ClearTime=0.;
        if(Shown)return false;
        Trying=Driving?Trying+Dt:0.;
        if(!Impact && Trying<.28)return false;
        Shown=true;
        return true;
    }
};
struct FKerb
{
    FVector Point;
    FRotator Face;
    int Coat;
    TStrongObjectPtr<UStaticMesh> Model;
};
struct FSession
{
    TArray<FKerb> Kerbs;
    TArray<FVehicle> Vehicles;
    TArray<FTraffic> Traffic;
    TArray<FWalker> Walkers;
    TWeakObjectPtr<ASLRunner> Pilot;
    FTransform MeshHome=FTransform::Identity;
    FVector Boom=FVector::ZeroVector, Shoulder=FVector::ZeroVector;
    double Length=0., Speed=0., Steer=0., NextHit=0.;
    int Active=INDEX_NONE, Nearby=INDEX_NONE, Guide=INDEX_NONE, Metres=0;
    double GuideBearing=0.;
    bool Lag=false;
    FVector PreviousFoot=FVector::ZeroVector;
    double BrakeUntil=0., ShiftDelay=0., LookAhead=0., ViewDistance=0.;
    bool UsingPad=false, LookingBack=false;
    bool Manoeuvre=false, Effort=false, RearProbe=false;
    double ProbeAfter=0., ParkingView=0.;
    int BumperCm=INDEX_NONE;
    FObstacleNotice Obstacle;
    TFunction<bool(AActor*,ASLRunner*,FVector,double)> PedestrianImpact;

    // Vehicle indices are stable for the life of this world. Parked vehicles
    // move only on handover. The driving and boarding paths still use the
    // current actor transform for every narrow-phase test.
    TMap<FIntPoint,TArray<int32>> Parking;
    TArray<int32> MovingCars,DoorCandidates;
    FVector DoorOrigin=FVector::ZeroVector;
    bool ParkingDirty=true,DoorsDirty=true;

    static FIntPoint ParkingCell(const FVector& At){
        return FIntPoint(FMath::FloorToInt(At.X/5400.),FMath::FloorToInt(At.Y/5400.));
    }
    void RefreshParking(){
        if(!ParkingDirty)return;
        Parking.Reset();MovingCars.Reset();
        for(int32 I=0;I<Vehicles.Num();++I){
            if(I==Active)continue;
            const auto& Car=Vehicles[I];
            if(Car.Occupied){MovingCars.Add(I);continue;}
            if(const auto* Actor=Car.Object.Get())
                Parking.FindOrAdd(ParkingCell(Actor->GetActorLocation())).Add(I);
        }
        ParkingDirty=false;DoorsDirty=true;
    }
    template<class F> void ParkedNear(const FVector& At,F Visit){
        RefreshParking();
        const FIntPoint Centre=ParkingCell(At);
        for(int32 X=-1;X<=1;++X)for(int32 Y=-1;Y<=1;++Y){
            if(const auto* Cell=Parking.Find(Centre+FIntPoint(X,Y)))
                for(int32 I:*Cell)Visit(I);
        }
    }
    const TArray<int32>& Candidates(const FVector& Here){
        RefreshParking();
        if(DoorsDirty || FVector::DistSquared2D(Here,DoorOrigin)>FMath::Square(700.)){
            DoorOrigin=Here;
            DoorCandidates.Reset();
            if(Active==INDEX_NONE)DoorCandidates.Append(MovingCars);
            // The 47 m preparation radius plus 7 m of travel fits in the
            // adjacent cells. For unready rentals keep retrying even on a drive.
            ParkedNear(Here,[&](int32 I){
                if(Active!=INDEX_NONE && Vehicles[I].Ready)return;
                const auto* Actor=Vehicles[I].Object.Get();
                if(Actor && FVector::DistSquared2D(Here,Actor->GetActorLocation())<=FMath::Square(5400.))
                    DoorCandidates.Add(I);
            });
            // Original order is the tie breaker for both sides of a rack.
            DoorCandidates.Sort();
            DoorsDirty=false;
        }
        return DoorCandidates;
    }
};

FSession& Session(UWorld* W)
{
    static TMap<TWeakObjectPtr<UWorld>,FSession> Sessions;
    const TWeakObjectPtr<UWorld> Key(W);
    if(auto* Existing=Sessions.Find(Key))return *Existing;
    for(auto It=Sessions.CreateIterator();It;++It)if(!It.Key().IsValid())It.RemoveCurrent();
    return Sessions.Add(Key);
}

void TrackPedestrian(AActor* A)
{
    UWorld* W=A?A->GetWorld():nullptr;
    if(!W || W->GetNetMode()!=NM_Standalone)return;
    auto& Walkers=Session(W).Walkers;
    Walkers.RemoveAllSwap([](const FWalker& Item){return !Item.Body.IsValid();});
    for(const auto& Item:Walkers)if(Item.Body.Get()==A)return;
    Walkers.AddDefaulted_GetRef().Body=A;
}

void SampleWalkers(FSession& S,const FVector& Eye,double Now)
{
    for(auto& Item:S.Walkers){
        auto* A=Item.Body.Get();
        if(!A || A->IsHidden() || FVector::DistSquared2D(Eye,A->GetActorLocation())>FMath::Square(3500.)){
            Item.Stamp=-1.; Item.Velocity=FVector::ZeroVector;
            continue;
        }
        const double Elapsed=Now-Item.Stamp;
        if(Item.Stamp>=0. && Elapsed>=0. && Elapsed<.075)continue;
        const FVector Here=A->GetActorLocation();
        const FVector Delta=Here-Item.Last;
        // Ignore warps when pooled actors get assigned to a new job.
        const double Limit=A->ActorHasTag(TEXT("SL.React"))?715.:185.;
        if(Item.Stamp>=0. && Elapsed>=.075 && Elapsed<.25 && Delta.SizeSquared()<FMath::Square((Limit+135.)*Elapsed+5.)){
            Item.Velocity=Delta.GetClampedToMaxSize2D(Limit*Elapsed)/Elapsed;
            Item.Velocity.Z=0.;
        }else Item.Velocity=FVector::ZeroVector;
        Item.Last=Here; Item.Stamp=Now;
    }
}

// Depending on the crowd blueprint the root is at the feet or at the
// capsule centre. Keep the vertical test separate from projected paths.
constexpr double WalkerRadius=35.;
bool WalkerLevel(double FloorZ,double TopZ,double RootZ)
{
    return RootZ+159.>FloorZ && RootZ-82.<TopZ;
}

bool PedestrianCrossing(const FSession& S,const FVector& From,const FVector& To,double Radius,double Half)
{
    const double Gap=FMath::Square(Radius+WalkerRadius+5.);
    // Enclose both sweeps, including a walker approaching at full speed
    // during the longer check at the landing.
    const double Margin=715.*.85+(Radius+WalkerRadius+5.);
    const double X0=FMath::Min(From.X,To.X)-Margin,X1=FMath::Max(From.X,To.X)+Margin;
    const double Y0=FMath::Min(From.Y,To.Y)-Margin,Y1=FMath::Max(From.Y,To.Y)+Margin;
    const double FloorZ=FMath::Min(From.Z,To.Z),TopZ=FMath::Max(From.Z,To.Z)+2.*Half;
    for(const auto& Item:S.Walkers){
        const auto* A=Item.Body.Get();
        if(!A || A->IsHidden())continue;
        const FVector Root=A->GetActorLocation();
        if(Root.X<X0 || Root.X>X1 || Root.Y<Y0 || Root.Y>Y1 || !WalkerLevel(FloorZ,TopZ,Root.Z))continue;
        auto Crosses=[&](FVector GapAtStart,FVector Change,bool CanLeave){
            GapAtStart.Z=Change.Z=0.;
            const double Approach=-(GapAtStart|Change);
            if(CanLeave && Approach<=0. && (GapAtStart+Change).SizeSquared()>=Gap)return false;
            const double T=FMath::Clamp(Approach/FMath::Max(.0001,Change.SizeSquared()),0.,1.);
            return (GapAtStart+Change*T).SizeSquared()<Gap;
        };
        if(Crosses(Root-From,Item.Velocity*.35-(To-From),true) ||
           Crosses(Root-To,Item.Velocity*.85,false))return true;
    }
    return false;
}

// Clip relative movement in the vehicle's local frame at both ends of
// each physics substep, so the nose and tail also sweep while turning.
bool WalkerInLane(const FSession& S,const FVector& From,const FVector& To,
                  const FVector& StartDir,const FVector& EndDir,const FVector& Half,double Seconds,AActor** HitWalker=nullptr)
{
    const double X=Half.X+WalkerRadius,Y=Half.Y+WalkerRadius;
    const double Range=Half.Size2D()+WalkerRadius+FVector::Dist2D(From,To)+715.*Seconds+20.;
    for(const auto& Item:S.Walkers){
        auto* A=Item.Body.Get();
        if(!A || A->IsHidden())continue;
        const FVector Root=A->GetActorLocation();
        if(FVector::DistSquared2D(Root,From)>Range*Range ||
           !WalkerLevel(FMath::Min(From.Z,To.Z),FMath::Max(From.Z,To.Z)+2.*Half.Z,Root.Z))continue;
        auto Local=[](FVector Q,const FVector& F){
            return FVector(Q.X*F.X+Q.Y*F.Y,Q.Y*F.X-Q.X*F.Y,0.);
        };
        const FVector L=Local(Root-From,StartDir),R=Local(Root+Item.Velocity*Seconds-To,EndDir);
        const double Old=FMath::Max(FMath::Abs(L.X)-X,FMath::Abs(L.Y)-Y);
        if(Old<=0.){
            // A walker can step next to an already stopped car. Let the driver
            // back out without accepting a deeper overlap or crossing the body.
            const double Next=FMath::Max(FMath::Abs(R.X)-X,FMath::Abs(R.Y)-Y);
            if(Next+1.e-6>=Old && (L|(R-L))>=-1.e-6 && R.SizeSquared()>L.SizeSquared())continue;
            if(HitWalker)*HitWalker=A;
            return true;
        }
        double First=0.,Last=1.;
        auto Clip=[&](double P,double D,double Extent){
            if(FMath::Abs(D)<1.e-7)return FMath::Abs(P)<=Extent;
            const double T0=(-Extent-P)/D,T1=(Extent-P)/D;
            First=FMath::Max(First,FMath::Min(T0,T1));
            Last=FMath::Min(Last,FMath::Max(T0,T1));
            return First<=Last;
        };
        if(Clip(L.X,R.X-L.X,X) && Clip(L.Y,R.Y-L.Y,Y)){if(HitWalker)*HitWalker=A;return true;}
    }
    return false;
}

void NotifyWalkerHit(ASLRunner* P,AActor* Walker,double Speed,const FVector& Direction)
{
    auto& S=Session(P->GetWorld());
    if(S.PedestrianImpact)S.PedestrianImpact(Walker,P,Direction,Speed);
}
#include "SLDriveDynamics.inl"

// Alternate only between compatible, already cooked road models. Keep each
// imported mesh at native scale, including its wheels and door proportions.
const TCHAR* ModelPath(int I){
    if(!Bays[I].Asset || !FMath::RandBool())return Bays[I].Asset;
    return I==1?TEXT("/Game/VehicleVarietyPack/Meshes/SM_SUV.SM_SUV"):
                TEXT("/Game/VehicleVarietyPack/Meshes/SM_Hatchback.SM_Hatchback");
}

void Carrier(AActor* A,bool Courier){
    using namespace SLBernStreet;
    auto* Mat=FindObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
    if(!Mat)return;
    FBuilder Kit; Kit.Host=A;
    if(Courier){
        // Open tubular crate fixed to the service bike's luggage rack.
        for(double D:{-16.,16.}){
            for(double X:{-69.,-37.})Kit.Rod(Lead,V(X,D,75),V(X,D,94),.85,5);
            for(double Z:{76.,83.,93.}){
                Kit.Rod(Lead,V(-69,D,Z),V(-37,D,Z),.95,5);
                Kit.Rod(Lead,V(-53+D,-16,Z),V(-53+D,16,Z),.95,5);
            }
        }
        Kit.Box(Oak,-67,-39,-15,15,76,78);
        Kit.Box(Oxblood,-65,-41,-12,12,78,89);
        Kit.Box(Canvas,-66,-40,-2,2,89,90);
    }else{
        // Single weatherproof pannier, buckle and reflective strip.
        Kit.Box(RailBlue,-68,-37,-24,-8,43,73);
        Kit.Box(Graphite,-69,-36,-25,-7,69,75);
        Kit.Box(Canvas,-65,-40,-25,-24,51,54);
        Kit.Box(Graphite,-56,-50,-26,-24,59,71);
        Kit.Box(Alloy,-57,-49,-27,-26,61,64);
    }
    Kit.Commit(Mat,Mat,8200.f);
}

FVehicle& Park(AActor* A,int I,const TArray<USceneComponent*>& Wheels,const FKerb* Site=nullptr)
{
    const FBay* Bay=I==INDEX_NONE?nullptr:&Bays[I];
    auto& Pool=Session(A->GetWorld());
    Pool.ParkingDirty=true;
    auto& Car=Pool.Vehicles.AddDefaulted_GetRef();
    Car.Object=A;
    Car.BayIndex=I;
    if(Bay)A->Tags.AddUnique(FName(Bay->Keeper));
    Car.Bike=!Wheels.IsEmpty();
    Car.Kerbside=Site!=nullptr;
    Car.Occupied=!Site && !Bay;
    Car.Ready=!Bay;
    Car.Half=FVector(95,29,55);
    for(auto* Wheel:Wheels)Car.Wheels.Add(Wheel);
    if(!Car.Bike){
        auto* Model=A->FindComponentByClass<UStaticMeshComponent>();
        const FBox Bounds=Model->GetStaticMesh()->GetBoundingBox();
        const FVector Centre=Bounds.GetCenter();
        Model->SetRelativeLocation(FVector(-Centre.X,-Centre.Y,-Bounds.Min.Z));
        Car.Half=Bounds.GetExtent();
        const FString Name=Model->GetStaticMesh()->GetName();
        const bool Sport=Name==TEXT("SM_SportsCar"), Truck=Name==TEXT("SM_Pickup"), SUV=Name==TEXT("SM_SUV");
        Car.ModelName=Sport?TEXT("Sportwagen"):Truck?TEXT("Pickup"):SUV?TEXT("SUV"):TEXT("Kompaktwagen");
        Car.Seat=FVector(Truck?8.:-12.,-.36*Car.Half.Y,FMath::Clamp(Car.Half.Z*2.-92.,22.,55.));
        Car.Axles=Car.Half.X*(Sport?1.19:Truck?1.31:1.26);
    }else{
        Car.ModelName=I==0?TEXT("Kuriervelo"):TEXT("Cityvelo");
        if(Bay)Carrier(A,I==0);
    }
    TuneRide(Car,Car.Bike?FString():A->FindComponentByClass<UStaticMeshComponent>()->GetStaticMesh()->GetName());
    if(Bay)A->SetActorLocationAndRotation(Bay->Origin,FRotator(0,Bay->Yaw,0));
    if(Site)A->SetActorLocationAndRotation(Site->Point,Site->Face);
    auto* Hull=NewObject<UBoxComponent>(A);
    A->AddInstanceComponent(Hull);
    Hull->SetupAttachment(A->GetRootComponent());
    Hull->SetRelativeLocation(FVector(0,0,Car.Half.Z));
    Hull->SetBoxExtent(Car.Half);
    Hull->SetGenerateOverlapEvents(false);
    Hull->SetCollisionProfileName(FName(TEXT("BlockAllDynamic")));
    Hull->CanCharacterStepUpOn=ECB_No;
    Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Hull->RegisterComponent();
    Car.Block=Hull;
    // Bicycles in close-packed stands are wheeled out before enabling a full footprint.
    if(Site && !Car.Bike)Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    if(Bay){
        A->SetActorHiddenInGame(true);
        for(auto* Wheel:Wheels)Wheel->GetOwner()->SetActorHiddenInGame(true);
    }
    return Car;
}

// Ground probes reject water, walls, kerbs above the step limit and missing cells.
bool Floor(UWorld* W,const FVector& At,const FCollisionQueryParams& Query,FVector& Ground,double Limit)
{
    FHitResult Hit;
    const FVector Lift(0,0,Limit+4.);
    if(!W->LineTraceSingleByChannel(Hit,At+Lift,At-Lift,ECC_Pawn,Query) || Hit.bStartPenetrating ||
       Hit.ImpactNormal.Z<.87 || FMath::Abs(At.Z-Hit.ImpactPoint.Z)>Limit)return false;
    Ground=Hit.ImpactPoint;
    double Level=0.;
    return !SLRegion::Aare::Surface(Ground,false,Level);
}

// Oriented footprint against each articulated tram segment and the moving road fleet.
bool Touch(const FTraffic& T,const FVector& At,const FVector& Along,const FVector& Half,FVector Relative=FVector::ZeroVector)
{
    const auto* Unit=T.Unit.Get();
    if(!Unit || Unit->IsHidden())return false;
    const FVector D=At-Unit->GetActorLocation();
    // Relative is the displacement from the other end of the interval to D.
    // A fast vehicle can start outside the old 13 m radius and still cross it.
    if(D.SizeSquared2D()>FMath::Square(1300.+FMath::Abs(Relative.X)+FMath::Abs(Relative.Y)))return false;
    double EnterTime=0.,LeaveTime=1.;
    const FVector U=Unit->GetActorForwardVector().GetSafeNormal2D();
    const FVector R(-U.Y,U.X,0),Side(-Along.Y,Along.X,0);
    for(const FVector& Axis:{U,R,Along,Side,FVector::UpVector}){
        const double Extent=FMath::Abs(Along|Axis)*Half.X+FMath::Abs(Side|Axis)*Half.Y+
            FMath::Abs(U|Axis)*T.Half.X+FMath::Abs(R|Axis)*T.Half.Y+(Half.Z+T.Half.Z)*Axis.Z;
        const double End=(D|Axis)+(Half.Z-T.Half.Z)*Axis.Z,Shift=Relative|Axis;
        if(FMath::Abs(Shift)<.001){ if(FMath::Abs(End)>Extent)return false; continue; }
        const double L=(End-Extent)/Shift,Rt=(End+Extent)/Shift;
        EnterTime=FMath::Max(EnterTime,FMath::Min(L,Rt));
        LeaveTime=FMath::Min(LeaveTime,FMath::Max(L,Rt));
        if(EnterTime>LeaveTime)return false;
    }
    return true;
}

void Contact(FSession& S,ASLRunner* P,double Dt,double Now)
{
    const FVector Here=P->GetActorLocation();
    auto* Capsule=P->GetCapsuleComponent();
    const bool Passenger=P->ActorHasTag(FName(TEXT("SL.TramPassenger")));
    SampleWalkers(S,Here,Now);
    const FVector Foot=Here-FVector::UpVector*Capsule->GetScaledCapsuleHalfHeight();
    const FVector Motion=FVector::DistSquared(Foot,S.PreviousFoot)<FMath::Square(215.)?Foot-S.PreviousFoot:FVector::ZeroVector;
    S.PreviousFoot=Foot;
    const double Radius=Capsule->GetScaledCapsuleRadius();
    const FVector Bounds(Radius,Radius,Capsule->GetScaledCapsuleHalfHeight());
    for(auto& T:S.Traffic){
        auto* Actor=T.Unit.Get();
        if(!Actor || (!T.Tracked && Actor->IsHidden()))continue;
        const FVector Pos=Actor->GetActorLocation(), Delta=Pos-T.Previous;
        // The route timers need not run on every image. One 60 Hz movement
        // seen at 120 Hz covers two images, while the pilot moves on each.
        const double Span=FMath::Min(.12,T.SampleWait+Dt);
        const bool Sample=T.Tracked && Dt>.0001 && Delta.SizeSquared2D()<FMath::Square(1500.*Span+24.);
        T.Tracked=!Actor->IsHidden();
        T.Previous=Pos;
        if(!Sample || !T.Tracked || Delta.SizeSquared2D()>.01){
            T.SampleWait=0.;
            T.MovingUntil=Now+.16;
            T.Velocity=Sample && T.Tracked?(Delta/Span).GetClampedToMaxSize(1100.):FVector::ZeroVector;
        }else if(Now>T.MovingUntil){
            T.Velocity=FVector::ZeroVector;
            T.SampleWait=0.;
        }else T.SampleWait=Span;
        // Every section passing the player can cover the lens, including the
        // tail after departure. Keep distant cars out of the camera broad phase.
        if(auto* Screen=T.CameraHull.Get()){
            const bool Enabled=Screen->GetCollisionEnabled()!=ECollisionEnabled::NoCollision;
            const bool Near=T.Tracked && FVector::DistSquared2D(Here,Pos)<FMath::Square(Enabled?2400.:2000.);
            if(Enabled!=Near)Screen->SetCollisionEnabled(Near?ECollisionEnabled::QueryOnly:ECollisionEnabled::NoCollision);
        }
        // Stops block pedestrians. Never enable a new hull around an existing pawn.
        if(auto* Guard=T.Guard.Get()){
            const bool On=Guard->GetCollisionEnabled()!=ECollisionEnabled::NoCollision;
            // Do not make the stopped tram solid around an overlapping rider.
            bool ClearToBlock=true;
            if(!On && Now>T.MovingUntil){
                if(S.Active!=INDEX_NONE){
                    const auto& Driven=S.Vehicles[S.Active];
                    auto* Mounted=Driven.Object.Get();
                    ClearToBlock=Mounted && !Touch(T,Mounted->GetActorLocation(),
                        Mounted->GetActorForwardVector().GetSafeNormal2D(),Driven.Half+FVector(3.));
                }else ClearToBlock=!Touch(T,Foot,FVector::ForwardVector,Bounds);
            }
            const bool Solid=Now>T.MovingUntil && ClearToBlock;
            if(On!=Solid) Guard->SetCollisionEnabled(Solid?ECollisionEnabled::QueryOnly:ECollisionEnabled::NoCollision);
        }
        if(Passenger || !Sample || !T.Tracked || Now<S.NextHit || P->bSeated || P->bInRiver ||
           Delta.SizeSquared2D()<FMath::Square(65.*Span))continue;
        if(S.Active!=INDEX_NONE){
            auto& RideCar=S.Vehicles[S.Active];
            auto* Mount=RideCar.Object.Get();
            if(!Mount || !Touch(T,Mount->GetActorLocation(),Mount->GetActorForwardVector().GetSafeNormal2D(),RideCar.Half,Motion-Delta))continue;
            RoadImpact(RideCar,P,(T.Velocity-Motion/Dt).Size2D(),Pos);
            S.Speed=0.; S.BrakeUntil=Now+.35; S.NextHit=Now+1.;
            P->ClientNotice(TEXT("Kontakt mit Verkehr · gebremst"));
            continue;
        }
        if(!Touch(T,Foot,FVector::ForwardVector,Bounds,Motion-Delta))continue;
        const FVector Along=Delta.GetSafeNormal2D(),Side(-Along.Y,Along.X,0);
        // Resolve a glancing side brush differently from a frontal impact.
        const FVector Incoming=(T.Velocity-Motion/Dt).GetClampedToMaxSize2D(1800.);
        const double Sign=((Here-Pos)|Side)<0.?-1.:1.;
        const double Nose=(Here-Pos)|Along;
        const double Front=FMath::SmoothStep(T.Half.X*.55,T.Half.X,Nose);
        const FVector Normal=(Along*Front+Side*(Sign*(1.-Front))).GetSafeNormal2D();
        const double Closing=FMath::Max(0.,Incoming|Normal);
        if(Closing<36.)continue;
        const double Force=FMath::SmoothStep(36.,840.,Closing);
        const double Peak=T.Half.X>250.?405.:T.Half.X>140.?305.:160.;
        const double Push=FMath::Lerp(48.,Peak,Force);
        S.NextHit=Now+FMath::Lerp(.55,1.7,Force);
        const FVector Deflect=(Normal+Side*(.38*Sign)).GetSafeNormal2D();
        P->LaunchCharacter(Deflect*Push+FVector::UpVector*(Push*.42*Force),true,true);
        P->ClientNotice(T.Half.X>500.?TEXT("Vom Bus erfasst"):T.Half.X>250.?TEXT("Vom Tram erfasst"):
            T.Half.X>140.?TEXT("Vom Auto erfasst"):TEXT("Vom Velo gestreift"));
    }
}

bool SurfacePose(UWorld* W,const FVehicle& Car,FVector& At,FRotator& Face,const FCollisionQueryParams& Q,double Limit)
{
    FVector Front,Back;
    if(!Floor(W,At,Q,At,Limit))return false;
    const double Span=Car.Axles*.5;
    const FVector Direction=Face.Vector().GetSafeNormal2D();
    // The bicycle's hubs are at +60 / -44 cm relative to its frame.
    const FVector Mid=At+Direction*(Car.Bike?8.:0.);
    if(!Floor(W,Mid+Direction*Span,Q,Front,Span*.4+8.) ||
       !Floor(W,Mid-Direction*Span,Q,Back,Span*.4+8.))return false;
    const double Rise=(Front.Z-Back.Z)/(2.*Span);
    const double Hubs=(Front.Z+Back.Z)*.5-(Car.Bike?8.*Rise:0.);
    if(FMath::Abs(Hubs-At.Z)>13.)return false;
    Face.Pitch=(Front-Back).Rotation().Pitch;
    Face.Roll=0.;
    if(Car.Bike){
        At.Z=Hubs;
    }else{
        // Sample both sides, not just the centre stripe. A missing verge,
        // steep bank or flooded shoulder must not support half a car.
        FVector Left,Right;
        const double Track=Car.Half.Y*.78;
        const FVector Offset=FVector(-Direction.Y,Direction.X,0)*Track;
        if(!Floor(W,At-Offset,Q,Left,Track*.4+6.) || !Floor(W,At+Offset,Q,Right,Track*.4+6.))return false;
        const double Crown=(Left.Z+Right.Z)*.5;
        if(FMath::Abs(Crown-At.Z)>11.)return false;
        Face.Roll=FMath::RadiansToDegrees(FMath::Atan2(Left.Z-Right.Z,2.*Track*FMath::Sqrt(1.+Rise*Rise)));
        At.Z=(Hubs+Crown)*.5;
    }
    return true;
}

bool Clear(UWorld* W,const FVehicle& Car,const FVector& Before,const FVector& To,const FRotator& Face,
           const FCollisionQueryParams& Q,FHitResult* ContactHit=nullptr)
{
    FVector Half=Car.Half;
    if(Car.Bike)Half.Z=91.;
    Half.Z=FMath::Max(8.,Half.Z-11.);
    const FQuat Rotation=Face.Quaternion();
    const FVector Lift(0,0,Half.Z+22.);
    const FVector End=To+Rotation.RotateVector(Lift);
    if(Before.Equals(To,.0001))
        return !W->OverlapBlockingTestByChannel(End,Rotation,ECC_Pawn,FCollisionShape::MakeBox(Half),Q);
    // An Unreal box sweep translates at fixed orientation. Enclose the arc
    // of the outer nose and tail around the midpoint attitude, including
    // the shift of the raised centre when the bike leans.
    const FQuat Start=Car.Object->GetActorQuat();
    const FQuat Mid=FQuat::Slerp(Start,Rotation,.5);
    const double Angle=Start.AngularDistance(Rotation);
    const double Margin=2.*Half.Size()*FMath::Sin(Angle*.25)+Lift.Z*(1.-FMath::Cos(Angle*.5));
    const auto Box=FCollisionShape::MakeBox(Half+FVector(Margin));
    FHitResult Hit;
    if(W->SweepSingleByChannel(Hit,Before+Start.RotateVector(Lift),End,Mid,ECC_Pawn,Box,Q)){
        if(ContactHit)*ContactHit=Hit;
        return false;
    }
    return !W->OverlapBlockingTestByChannel(End,Rotation,ECC_Pawn,FCollisionShape::MakeBox(Half),Q);
}

int Nearest(FSession& S,UWorld* W,ASLRunner* P)
{
    int Pick=INDEX_NONE;
    // The courtyard arrival is just over twelve metres from the courier
    // bike. The longer hint range never extends the physical door reach.
    double Best=174., GuideRange=1500.;
    S.Guide=INDEX_NONE;
    const double Now=W->GetTimeSeconds();
    const FVector Here=P->GetActorLocation();
    for(int I:S.Candidates(Here)){
        if(I==S.Active)continue;
        auto& Car=S.Vehicles[I];
        AActor* A=Car.Object.Get();
        if(!A || !Car.Block.IsValid() || FVector::DistSquared2D(A->GetActorLocation(),Here)>FMath::Square(4700.))continue;
        if(Car.Ready && (A->IsHidden() || S.Active!=INDEX_NONE || FVector::DistSquared2D(A->GetActorLocation(),Here)>FMath::Square(1900.)))continue;
        if(!Car.Ready && Now<Car.RetryAt)continue;
        FCollisionQueryParams Q(NAME_None,false);
        Q.AddIgnoredActor(A);
        if(!Car.Ready){
            Car.RetryAt=Now+.45;
            FVector Point=A->GetActorLocation();
            FRotator Face=A->GetActorRotation();
            // The active vehicle has no query collision, so reserve its footprint.
            if(S.Active!=INDEX_NONE){
                const auto& Driven=S.Vehicles[S.Active];
                if(const auto* Mount=Driven.Object.Get()){
                    const FVector Diff=Mount->GetActorLocation()-Point;
                    if(FMath::Abs(Diff.Z)<220. && Diff.SizeSquared2D()<
                        FMath::Square(Car.Half.Size2D()+Driven.Half.Size2D()+5.))continue;
                }
            }
            if(!SurfacePose(W,Car,Point,Face,Q,42.) || !Clear(W,Car,Point,Point,Face,Q))continue;
            const FVector Dir=Face.Vector().GetSafeNormal2D();
            if(WalkerInLane(S,Point,Point,Dir,Dir,Car.Half,0.))continue;
            A->SetActorLocationAndRotation(Point,Face);
            A->SetActorHiddenInGame(false);
            for(auto Wheel:Car.Wheels)if(Wheel.IsValid())Wheel->GetOwner()->SetActorHiddenInGame(false);
            Car.Block->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
            Car.Ready=true;
            UE_LOG(LogTemp,Display,TEXT("SL_RIDE ready=%d"),Car.BayIndex);
            if(S.Active!=INDEX_NONE)continue;
        }
        Q.AddIgnoredActor(P);
        const FVector Local=A->GetActorTransform().InverseTransformPosition(Here);
        if(FMath::Abs(Local.Z-90.)>65.)continue;
        const double Gap=FMath::Abs(Local.Y)-Car.Half.Y;
        const double Along=FMath::Max(0.,FMath::Abs(Local.X)-Car.Half.X*.82);
        const double Dist=FMath::Sqrt(Along*Along+Gap*Gap);
        const bool Rack=Car.Kerbside && Car.Bike;
        const bool Side=Rack?Dist<Best:Along<=1. && Gap>=0. && Gap<Best;
        if(!Side && Dist>=GuideRange)continue;
        FHitResult Hit;
        // The fixed rack itself reaches above the saddle. Check the reach
        // above its rail. Walls and closed rooms still occlude a bicycle.
        const FVector Hand=Here+FVector(0,0,Rack?55.:0.);
        const FVector Grip=A->GetActorLocation()+FVector(0,0,Rack?142.:90.);
        if(W->LineTraceSingleByChannel(Hit,Hand,Grip,ECC_Pawn,Q))continue;
        if(Dist<GuideRange){
            GuideRange=Dist; S.Guide=I; S.Metres=FMath::CeilToInt(Dist*.01);
            S.GuideBearing=FRotator::NormalizeAxis((A->GetActorLocation()-Here).Rotation().Yaw-P->GetControlRotation().Yaw);
        }
        if(Side){Best=Dist;Pick=I;}
    }
    return Pick;
}

void Leave(FSession& S,ASLRunner* P,APlayerController* PC,const FVector& At)
{
    auto& Car=S.Vehicles[S.Active];
    if(Car.Bike && Car.Object.IsValid()){
        FRotator Stand=Car.Object->GetActorRotation();
        Stand.Roll=0.;
        Car.Object->SetActorRotation(Stand);
    }
    if(Car.Block.IsValid())Car.Block->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    P->SetActorLocationAndRotation(At,FRotator(0,P->GetActorRotation().Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
    if(auto* Pose=Cast<USLStrokeMesh>(P->GetMesh())){
        Pose->TravelPose=0; Pose->Blend=0.; Pose->Phase=0.;
        Pose->SetRelativeTransform(S.MeshHome);
    }
    P->SetActorEnableCollision(true);
    P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    P->GetCharacterMovement()->bForceNextFloorCheck=true;
    P->EnableInput(PC);
    P->Tags.Remove(FName(TEXT("SLMounted")));
    P->Arm->TargetOffset=S.Boom;P->Arm->SocketOffset=S.Shoulder;
    P->Arm->TargetArmLength=S.Length;P->Arm->bEnableCameraLag=S.Lag;
    UE_LOG(LogTemp,Display,TEXT("SL_RIDE leave=%d"),Car.BayIndex);
    if(Car.BayIndex==INDEX_NONE){
        P->ClientNotice(FString::Printf(TEXT("%s abgestellt"),Car.ModelName));
    }else if(auto* Vehicle=Car.Object.Get()){
        const auto& Home=Bays[Car.BayIndex];
        const FVector Gap=Vehicle->GetActorLocation()-Home.Origin;
        Car.Borrowed=FMath::Abs(Gap.Z)>75. || Gap.SizeSquared2D()>FMath::Square(Car.Bike?150.:250.);
        if(!Car.Borrowed) P->ClientNotice(FString::Printf(TEXT("%s an %s zurückgegeben"),Car.ModelName,Home.Label));
        else P->ClientNotice(FString::Printf(TEXT("%s abgestellt · Rückgabe in %d m"),Car.ModelName,int32(FMath::CeilToInt(Gap.Size()*.01))));
    }
    if(S.LookingBack)PC->SetControlRotation(FRotator(-12.,P->GetActorRotation().Yaw,0.));
    S.LookingBack=false;
    S.Pilot.Reset();
    S.Active=INDEX_NONE;
    S.ParkingDirty=true;
    S.Speed=S.Steer=0.;
}

// Sweep the full path between pavement and seat, then reserve the destination
// for the next half-second. A cyclist may arrive after the door itself clears.
bool DoorCrossing(const FSession& S,const FVector& From,const FVector& To,double Radius,double Half,
                  const AActor* OpenVehicle=nullptr)
{
    if(PedestrianCrossing(S,From,To,Radius,Half))return true;
    const FVector Size(Radius+8.,Radius+8.,Half);
    for(const auto& T:S.Traffic){
        // Entry can start touching the stationary door. Its safety margin
        // must not veto the path away from it. Keep every other hull active.
        if(OpenVehicle && T.Unit.Get()==OpenVehicle)continue;
        if(Touch(T,From,FVector::ForwardVector,Size,T.Velocity*.35-(To-From)) ||
           Touch(T,To,FVector::ForwardVector,Size,T.Velocity*.85))return true;
    }
    return false;
}

void Exit(FSession& S,UWorld* W,ASLRunner* P,APlayerController* PC)
{
    if(FMath::Abs(S.Speed)>24.){P->ClientNotice(TEXT("Zum Aussteigen zuerst bremsen"));return;}
    const auto& Car=S.Vehicles[S.Active];
    if(W->GetTimeSeconds()<Car.DriverClearAt){P->ClientNotice(TEXT("Tür wird frei"));return;}
    auto* A=Car.Object.Get();
    const auto* Capsule=P->GetCapsuleComponent();
    const double Radius=Capsule->GetScaledCapsuleRadius(),Half=Capsule->GetScaledCapsuleHalfHeight();
    FCollisionQueryParams Q(NAME_None,false,P);
    Q.AddIgnoredActor(A);
    const double Door=Car.Half.Y+Radius+30., Rear=Car.Bike?-43.:-Car.Half.X*.42;
    for(const FVector& Local:{FVector(Car.Seat.X,-Door,0),FVector(Car.Seat.X,Door,0),
                              FVector(Rear,-Door,0),FVector(Rear,Door,0),
                              FVector(-Car.Half.X-Radius-30.,0,0),FVector(Car.Half.X+Radius+30.,0,0)}){
        FVector Ground;
        if(!Floor(W,A->GetActorTransform().TransformPosition(Local),Q,Ground,48.))continue;
        const FVector Landing=Ground+FVector(0,0,Half+6.);
        FHitResult Hit;
        if(W->SweepSingleByChannel(Hit,P->GetActorLocation()+FVector(0,0,12),Landing,FQuat::Identity,
            ECC_Pawn,Capsule->GetCollisionShape(),Q))continue;
        if(DoorCrossing(S,A->GetActorLocation(),Ground,Radius,Half))continue;
        Leave(S,P,PC,Landing);
        return;
    }
    P->ClientNotice(TEXT("Ausstieg blockiert · etwas weiterfahren"));
}

// Pull a bike into the aisle without ever placing its rider across a wall.
bool WheelOut(const FSession& S,FVehicle& Car,ASLRunner* P,AActor* Vehicle,const FCollisionQueryParams& Q)
{
    auto* W=P->GetWorld();
    const FVector Rack=Vehicle->GetActorLocation(),Here=P->GetActorLocation();
    const FVector Foot=Here-FVector::UpVector*P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const double Yaw=P->GetControlRotation().Yaw;
    for(double Offset:{0.,85.,-66.})for(double Turn:{0.,90.,-90.,180.}){
        FRotator Face(0,Yaw+Turn,0);
        FVector Point=Foot+Face.Vector()*Offset;
        if(FVector::DistSquared2D(Rack,Point)>FMath::Square(324.))continue;
        if(!SurfacePose(W,Car,Point,Face,Q,35.) || !Clear(W,Car,Point,Point,Face,Q))continue;
        FHitResult Hit;
        if(W->SweepSingleByChannel(Hit,Here,Point+FVector(0,0,96),FQuat::Identity,ECC_Pawn,
            FCollisionShape::MakeCapsule(32.,72.),Q))continue;
        const FVector Dir=Face.Vector().GetSafeNormal2D();
        if(WalkerInLane(S,Point,Point,Dir,Dir,Car.Half,.35))continue;
        if(S.Traffic.ContainsByPredicate([&](const FTraffic& T){return Touch(T,Point,Dir,Car.Half,T.Velocity*.45);}))continue;
        Vehicle->SetActorLocationAndRotation(Point,Face);
        return true;
    }
    return false;
}

void BalanceDriver(USLStrokeMesh* Mesh,const FVector& Travel,double Age);

// Reserve a clear landing first. A rejected attempt leaves driver, guard and lane clock intact.
bool DisplaceDriver(FSession& S,FVehicle& Car,ASLRunner* P,AActor* A,const FCollisionQueryParams& Q)
{
    UWorld* W=P->GetWorld();
    auto* Driver=Cast<USLStrokeMesh>(Car.Driver.Get());
    auto* Idle=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Loop.M_Relaxed_Stand_Idle_Loop"));
    if(!Idle || !Driver)return false;
    const FVector Centre=A->GetActorLocation();
    const double Side=((P->GetActorLocation()-Centre)|A->GetActorRightVector())<0.?-1.:1.;
    const double Door=(Car.Half.Y+92.)*Side;
    FVector Start,Ground;
    bool Found=false;
    for(double D:{Door,-Door})for(double X:{Car.Seat.X,-Car.Half.X*.65,Car.Half.X*.65}){
        if(Found)break;
        const FVector Test=A->GetActorTransform().TransformPosition(FVector(X,D,0));
        if(!Floor(W,Test,Q,Ground,52.))continue;
        const FVector Out=A->GetActorRightVector().GetSafeNormal2D()*FMath::Sign(D);
        if(!Floor(W,Ground-Out*52.,Q,Start,10.))continue;
        FHitResult Hit;
        const FVector Lift(0,0,95.);
        if(W->SweepSingleByChannel(Hit,Centre+Lift,Ground+Lift,FQuat::Identity,ECC_Pawn,
            FCollisionShape::MakeCapsule(34.,85.),Q))continue;
        if(W->SweepSingleByChannel(Hit,Start+Lift,Ground+Lift,FQuat::Identity,ECC_Pawn,
            FCollisionShape::MakeCapsule(34.,85.),Q))continue;
        if(!DoorCrossing(S,Centre,Ground,36.,89.,A))Found=true;
    }
    if(!Found)return false;
    W->GetTimerManager().ClearTimer(Car.LaneTimer);
    for(auto& T:S.Traffic)if(T.Unit.Get()==A){
        if(T.Guard.IsValid())T.Guard->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        T.Tracked=false;T.Unit.Reset();T.Velocity=FVector::ZeroVector;
    }
    Car.Occupied=false;
    Car.DriverClearAt=W->GetTimeSeconds()+.56;
    if(auto* Guest=A->FindComponentByClass<UChildActorComponent>())TrackPedestrian(Guest->GetChildActor());
    A->Tags.AddUnique(TEXT("SL.Taken"));
    Driver->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
    Driver->TravelPose=0;Driver->Blend=0.;Driver->Phase=0.;
    Driver->PlayAnimation(Idle,true);
    const FVector Travel=Ground-Start;
    const FRotator Face(0,(A->GetActorForwardVector()-Travel.GetSafeNormal2D()*.62).Rotation().Yaw-90.,0);
    Driver->SetWorldLocationAndRotation(Start,Face);
    // Bend the source rig before the retargeted child samples it. Keep the
    // landing independent of animation visibility and retire the short overlay.
    const double Epoch=W->GetTimeSeconds();
    const auto Pose=FOnBoneTransformsFinalizedMultiCast::FDelegate::CreateWeakLambda(Driver,[Driver,Travel,Epoch](){
        if(Driver->GetOwner() && Driver->GetWorld())
            BalanceDriver(Driver,Travel,Driver->GetWorld()->GetTimeSeconds()-Epoch);
    });
    const auto Handle=Driver->RegisterOnBoneTransformsFinalizedDelegate(Pose);
    FTimerHandle Release;
    W->GetTimerManager().SetTimer(Release,FTimerDelegate::CreateWeakLambda(Driver,[Driver,Handle](){
        Driver->UnregisterOnBoneTransformsFinalizedDelegate(Handle);
    }),2.2f,false);
    auto Timer=MakeShared<FTimerHandle>();
    W->GetTimerManager().SetTimer(*Timer,FTimerDelegate::CreateWeakLambda(Driver,[Driver,W,Timer,Start,Ground,Epoch](){
        const double T=FMath::Clamp(double(W->GetTimeSeconds()-Epoch)/.52,0.,1.);
        Driver->SetWorldLocation(FMath::Lerp(Start,Ground,FMath::SmoothStep(0.,1.,T)));
        if(T>=1.)W->GetTimerManager().ClearTimer(*Timer);
    }),1.f/60.f,FTimerManagerTimerParameters{true,true,.01f});
    UE_LOG(LogTemp,Display,TEXT("SL_TAKEOVER model=%s driver=clear"),Car.ModelName);
    return true;
}

void Enter(FSession& S,ASLRunner* P,APlayerController* PC)
{
    auto& Car=S.Vehicles[S.Nearby];
    auto* Pose=Cast<USLStrokeMesh>(P->GetMesh());
    auto* Node=Pose?Pose->GetSingleNodeInstance():nullptr;
    auto* Clip=P->CabinSeatClip(11);
    if(!Node || !Clip){P->ClientNotice(TEXT("Fahranimation fehlt"));return;}
    auto* Vehicle=Car.Object.Get();
    if(!Vehicle || !Car.Block.IsValid())return;
    auto* Capsule=P->GetCapsuleComponent();
    const double Half=Capsule->GetScaledCapsuleHalfHeight();
    const FVector Start=P->GetActorLocation();
    const FVector End=Vehicle->GetActorLocation();
    FCollisionQueryParams Query(NAME_None,false,P);
    Query.AddIgnoredActor(Vehicle);
    if(Car.Kerbside && Car.Bike){
        if(!WheelOut(S,Car,P,Vehicle,Query)){
            P->ClientNotice(TEXT("Velo braucht Platz · vom freien Ende her versuchen"));return;
        }
    }else{
        FHitResult Hit;
        if(P->GetWorld()->SweepSingleByChannel(Hit,Start+FVector(0,0,8),End+FVector(0,0,Half+15.),
            FQuat::Identity,ECC_Pawn,Capsule->GetCollisionShape(),Query)){
            P->ClientNotice(TEXT("Zugang versperrt · näher zur Tür"));return;
        }
        if(DoorCrossing(S,Start-FVector(0,0,Half),End,Capsule->GetScaledCapsuleRadius(),Half,Vehicle)){
            P->ClientNotice(TEXT("Querverkehr · kurz warten"));return;
        }
        for(const auto& T:S.Traffic)if(T.Unit.Get()!=Vehicle && Touch(T,Vehicle->GetActorLocation(),Vehicle->GetActorForwardVector().GetSafeNormal2D(),Car.Half,T.Velocity*.35)){
            P->ClientNotice(TEXT("Verkehr kreuzt · kurz warten"));return;
        }
    }
    const bool Takeover=Car.Occupied;
    if(Takeover && !DisplaceDriver(S,Car,P,Vehicle,Query)){
        P->ClientNotice(TEXT("Kein Platz zum Aussteigen · andere Seite versuchen"));return;
    }
    Car.Kerbside=false;
    S.Active=S.Nearby; S.Pilot=P; S.Nearby=S.Guide=INDEX_NONE;
    S.ParkingDirty=true;
    UE_LOG(LogTemp,Display,TEXT("SL_RIDE enter=%d"),Car.BayIndex);
    if(Car.BayIndex==INDEX_NONE)P->ClientNotice(FString::Printf(TEXT("%s · %s"),Car.ModelName,
        Takeover?TEXT("übernommen"):Car.Bike?TEXT("aufgestiegen"):TEXT("eingestiegen")));
    else P->ClientNotice(FString::Printf(TEXT("%s · %s · %s"),Car.ModelName,Bays[Car.BayIndex].Label,
        Car.Borrowed?TEXT("Leihe fortgesetzt"):TEXT("ausgeliehen")));
    Car.Borrowed=true;
    S.MeshHome=Pose->GetRelativeTransform();
    S.Boom=P->Arm->TargetOffset; S.Shoulder=P->Arm->SocketOffset;
    S.Length=P->Arm->TargetArmLength; S.Lag=P->Arm->bEnableCameraLag;
    P->StopJumping();
    P->GetCharacterMovement()->StopMovementImmediately();
    P->GetCharacterMovement()->DisableMovement();
    P->DisableInput(PC);
    P->SetActorEnableCollision(false);
    P->Tags.AddUnique(FName(TEXT("SLMounted")));
    S.ViewDistance=Car.Bike?389.:660.;
    S.LookAhead=S.ShiftDelay=S.Speed=S.Steer=S.BrakeUntil=S.ProbeAfter=S.ParkingView=0.;
    S.LookingBack=S.Manoeuvre=S.Effort=false;
    S.Obstacle=FObstacleNotice{};
    S.BumperCm=INDEX_NONE;
    P->Arm->TargetArmLength=float(S.ViewDistance);
    P->Arm->TargetOffset=FVector(0,0,Car.Bike?63.:105.);
    P->Arm->SocketOffset=FVector::ZeroVector;
    P->Arm->bEnableCameraLag=false;
    Car.Block->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Pose->TravelPose=Car.Bike?1:2; Pose->Blend=1.;
    Node->SetAnimationAsset(Clip,true,1.f);
    Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
    Node->SetPosition(8.5f,false);Node->SetPlaying(true);
}

// Use the same phase and moisture weights as SLWeather's street material.
double StreetGrip(UWorld* W)
{
    const auto* Clock=W->GetGameState();
    const double Seconds=Clock?Clock->GetServerWorldTimeSeconds():W->GetTimeSeconds();
    const auto Rain=SLWeather::AtPhase(float(FMath::Fmod(FMath::Max(0.,Seconds)+232.,420.)));
    return 1.-.24*(.62*Rain.Soil+.38*Rain.Roof);
}

// Look one stopping distance ahead rather than waiting for two hulls to meet.
// Rear traffic must not inhibit pulling away. The normal SAT contact and sweep
// still protect steering around a stopped vehicle and reversing out of a scrape.
bool TrafficBrake(const FSession& S,const FVehicle& Car,const AActor* A,double Decel)
{
    const double Speed=FMath::Abs(S.Speed);
    if(Speed<55.)return false;
    const FVector Origin=A->GetActorLocation(),Along=A->GetActorForwardVector().GetSafeNormal2D();
    const FVector Direction=S.Speed<0.?-Along:Along;
    const double Horizon=.16+Speed/(2.*Decel);
    if(WalkerInLane(S,Origin,Origin+Direction*(Speed*Horizon),Along,Along,Car.Half,Horizon))return true;
    for(const auto& T:S.Traffic){
        auto* Other=T.Unit.Get();
        if(!T.Tracked || !Other || Other==A)continue;
        const FVector Gap=Other->GetActorLocation()-Origin;
        if((Gap|Direction)<Car.Half.X*.45)continue;
        const FVector Closing=Direction*Speed-T.Velocity;
        if((Gap|Closing)<=0.)continue;
        if(Touch(T,Origin,Along,Car.Half+FVector(14.,5.,0.),-Closing*Horizon))return true;
    }
    return false;
}

// Sample the bumper in the direction of travel, including when backing
// slowly past a wall. The display is advisory. Keep Clear's full sweep
// and the live checks for walkers and traffic on every movement step.
void ParkingDistance(FSession& S,const FVehicle& Car,AActor* A,ASLRunner* P,double Now,double Throttle)
{
    if(!S.Manoeuvre || FMath::Abs(S.Speed)>220.){
        S.BumperCm=INDEX_NONE; S.ProbeAfter=0.; return;
    }
    const bool Rear=FMath::Abs(S.Speed)>1.?S.Speed<0.:Throttle!=0.?Throttle<0.:S.LookingBack;
    if(S.RearProbe==Rear && Now<S.ProbeAfter)return;
    S.RearProbe=Rear;
    S.ProbeAfter=Now+.07;
    const FQuat Axis=A->GetActorQuat();
    const FVector Dir=A->GetActorForwardVector()*(Rear?-1.:1.);
    const FVector Start=A->GetActorLocation()+Dir*(Car.Half.X-2.)+A->GetActorUpVector()*59.;
    const FVector Size(2.,Car.Half.Y-2.,30.);
    FCollisionQueryParams Q(NAME_None,false,P);Q.AddIgnoredActor(A);
    FHitResult Hit;
    S.BumperCm=A->GetWorld()->SweepSingleByChannel(Hit,Start,Start+Dir*250.,Axis,ECC_Pawn,
        FCollisionShape::MakeBox(Size),Q)?FMath::RoundToInt(Hit.Distance):INDEX_NONE;
    // Pedestrians and moving traffic have no blocking pawn hull. Include
    // their current footprint in the same sensor, without predicting motion.
    const FVector Origin=A->GetActorLocation(),Forward=Dir.GetSafeNormal2D(),Side(-Forward.Y,Forward.X,0);
    double Range=S.BumperCm==INDEX_NONE?250.:double(S.BumperCm);
    for(const auto& Item:S.Walkers){
        auto* Walker=Item.Body.Get();
        if(!Walker || Walker->IsHidden())continue;
        const FVector Foot=Walker->GetActorLocation();
        if(!WalkerLevel(Origin.Z,Origin.Z+2.*Car.Half.Z,Foot.Z))continue;
        const FVector Delta=Foot-Origin;
        const double Ahead=Delta|Forward;
        const double Overhang=FMath::Max(0.,FMath::Abs(Delta|Side)-Car.Half.Y);
        if(Ahead<=0. || Overhang>WalkerRadius)continue;
        const double Gap=Ahead-Car.Half.X-FMath::Sqrt(WalkerRadius*WalkerRadius-Overhang*Overhang);
        if(Gap<=Range){
            Range=FMath::Max(0.,Gap);
            S.BumperCm=FMath::RoundToInt(Range);
        }
    }
    for(const auto& T:S.Traffic){
        auto* Unit=T.Unit.Get();
        if(!Unit || Unit==A || !T.Tracked || ((Unit->GetActorLocation()-Origin)|Forward)<=0.)continue;
        if(!Touch(T,Origin,Forward,Car.Half,-Forward*Range))continue;
        double Low=0.;
        while(Range-Low>.5){
            const double Mid=(Low+Range)*.5;
            if(Touch(T,Origin,Forward,Car.Half,-Forward*Mid))Range=Mid;
            else Low=Mid;
        }
        S.BumperCm=FMath::RoundToInt(Range);
    }
}

void Step(FSession& S,FVehicle& Car,UWorld* W,ASLRunner* P,double Dt,double Throttle,double Turn,bool Brake,double Grip)
{
    auto* A=Car.Object.Get();
    if(Dt<=0.)return;
    const double Limit=Car.Bike?BikeSpeedCap:Car.TopSpeed;
    const double Reverse=Car.Bike?80.:390.;
    const double Initial=FMath::Clamp(S.Speed,-Reverse,Limit);
    S.ShiftDelay=FMath::Max(0.,S.ShiftDelay-Dt);
    const bool Opposite=Throttle*Initial<0.;
    const bool Slowing=Brake || Opposite || S.ShiftDelay>0.;
    const double Cruise=Car.Bike?766.:Limit;
    const double Gear=Throttle<0.?Reverse:(S.Effort?Limit:Cruise);
    const double MaxSpeed=S.Manoeuvre?FMath::Min(Gear,Car.Bike?110.:150.):Gear;
    const double Target=Slowing?0.:Throttle*MaxSpeed;
    const double Drag=Car.Bike?24.+.000065*Initial*Initial:128.;
    const double Power=Car.Accel*(S.Effort?1.25:1.)*(1.-.18*Car.Damage);
    // A low gear is selected deliberately. Ease down to walking pace
    // even with the controls released, with no instant speed change.
    const bool Limiting=S.Manoeuvre && FMath::Abs(Initial)>MaxSpeed;
    const bool Freewheel=Car.Bike && Initial>0. && Initial>Target;
    const double Rate=Slowing?Car.Decel*Grip:Limiting?.72*Car.Decel*Grip:
        (Throttle==0. || Freewheel)?Drag:Power*Grip;
    S.Speed=FMath::FInterpConstantTo(Initial,Target,Dt,Rate);
    // Pitch comes from the two sampled tyre contacts. Keep brake/hold
    // authoritative and blend gravity away near zero to avoid idle creep.
    const double Grade=FMath::Clamp(A->GetActorForwardVector().Z,-.18,.18);
    if(!Slowing && FMath::Abs(S.Speed)>1.){
        const double Gravity=981.*Grade*FMath::SmoothStep(1.,68.,FMath::Abs(S.Speed));
        const double Adjusted=FMath::Clamp(S.Speed-Gravity*Dt,-Reverse,Limit);
        S.Speed=Adjusted*S.Speed>0.?Adjusted:0.;
        if(S.Manoeuvre){
            // A downhill grade must not push us back across the limit
            // on the final step or make a low gear snap to walking pace.
            const double Ceiling=FMath::Max(MaxSpeed,FMath::Abs(Initial)-Rate*Dt);
            S.Speed=FMath::Clamp(S.Speed,-Ceiling,Ceiling);
        }
    }
    if(Opposite && S.Speed==0.)S.ShiftDelay=Car.Bike?.08:.18;
    S.Speed=FMath::Clamp(S.Speed,-Reverse,Limit);
    const double OldSteer=S.Steer;
    const double Response=FMath::Lerp(Car.Bike?14.:12.,8.,FMath::Abs(S.Speed)/Limit);
    S.Steer+=(Turn-S.Steer)*(1.-FMath::Exp(-Dt*(Turn==0.?16.:Response)));
    if(FMath::Abs(Turn-S.Steer)<.00001)S.Steer=Turn;

    const FVector Before=A->GetActorLocation();
    FRotator Face=A->GetActorRotation();
    const double Arc=(Initial+S.Speed)*.5*Dt;
    if(FMath::Abs(Arc)<.0001){
        S.Obstacle.Clear(Dt);
        if(Car.Bike && FMath::Abs(Face.Roll)>.001){
            Face.Roll*=FMath::Exp(-13.*Dt);A->SetActorRotation(Face);
        }
        if(Car.Bike && S.Steer!=OldSteer && Car.Wheels.IsValidIndex(1) && Car.Wheels[1].IsValid()){
            const double AtRest=FMath::Atan(FMath::Tan(FMath::DegreesToRadians(Car.SteerLock))*S.Steer);
            Car.Wheels[1]->SetRelativeRotation(FRotator(-FMath::RadiansToDegrees(Car.FrontTravel/34.),
                FMath::RadiansToDegrees(AtRest),0));
        }
        return;
    }

    // Integrate the rear contact patch around the instantaneous turning circle.
    // Front wheel angle and lean follow the same curvature. At road speeds the
    // available lateral acceleration limits steering, not the camera heading.
    const double Speed2=FMath::Square(S.Speed);
    // Braking and steering share the tyre's available grip. A small reserve
    // keeps emergency steering possible under full braking.
    const double Demand=FMath::Min(.92,FMath::Abs(S.Speed-Initial)/(Dt*Car.Decel*Grip));
    const double GripLimit=Car.LateralGrip*Grip*FMath::Sqrt(1.-Demand*Demand)/FMath::Max(1.,Speed2);
    const double Lock=FMath::Tan(FMath::DegreesToRadians(Car.SteerLock))/Car.Axles;
    const double Curve=S.Steer*FMath::Min(Lock,GripLimit);
    const double Steering=FMath::RadiansToDegrees(FMath::Atan(Curve*Car.Axles));
    const double Rear=Car.Bike?44.:Car.Axles*.5;
    const FVector OldHeading=Face.Vector().GetSafeNormal2D();
    const double OldBank=Face.Roll;
    FCollisionQueryParams Q(NAME_None,false,P);Q.AddIgnoredActor(A);
    FVector To,NewHeading;
    // The frame centre travels farther than the back hub on a bend. Use
    // the actual three-dimensional bike path for the 33 km/h limit.
    double RearArc=Arc;
    if(Car.Bike){
        const double Rise=FMath::Tan(FMath::DegreesToRadians(Face.Pitch));
        // Leave a sub-millimetre tolerance at full speed to avoid re-probing
        // a flat road just because of world-coordinate roundoff.
        RearArc=FMath::Min(Arc,.999999*BikeSpeedCap*Dt)/FMath::Sqrt(1.+FMath::Square(Rear*Curve)+Rise*Rise);
    }
    auto Advance=[&](){
        const double HalfArc=.5*RearArc*Curve;
        const double Chord=FMath::Abs(HalfArc)<1.e-6?RearArc:RearArc*FMath::Sin(HalfArc)/HalfArc;
        const double Bend=FMath::RadiansToDegrees(2.*HalfArc);
        Face=A->GetActorRotation();
        Face.Yaw+=Bend;
        NewHeading=Face.Vector().GetSafeNormal2D();
        To=Before+FRotator(0,Face.Yaw-Bend*.5,0).Vector()*Chord+(NewHeading-OldHeading)*Rear;
        return SurfacePose(W,Car,To,Face,Q,18.);
    };
    bool Open=Advance();
    if(Open && Car.Bike && FVector::DistSquared(Before,To)>FMath::Square(BikeSpeedCap*Dt)){
        // At a grade change, shorten and re-project once. Never move the
        // bike off its sampled tyre contacts to satisfy a distance clamp.
        RearArc*=.999*BikeSpeedCap*Dt/FVector::Dist(Before,To);
        Open=Advance() && FVector::DistSquared(Before,To)<=FMath::Square(BikeSpeedCap*Dt);
    }
    if(Car.Bike && S.Speed!=0.){
        const double Bank=FMath::RadiansToDegrees(FMath::Atan(Curve*Speed2/981.));
        Face.Roll=OldBank+(Bank-OldBank)*(1.-FMath::Exp(-11.*Dt));
    }
    FHitResult Solid;
    AActor* Walker=nullptr;
    AActor* Struck=nullptr;
    FVector Point=To+NewHeading*(Arc<0.?-Car.Half.X:Car.Half.X)+FVector(0,0,Car.Half.Z);
    if(Open && !Clear(W,Car,Before,To,Face,Q,&Solid)){
        Open=false;
        Struck=Solid.GetActor();
        if(Solid.bBlockingHit && !Solid.bStartPenetrating)Point=Solid.ImpactPoint;
    }
    if(Open && WalkerInLane(S,Before,To,OldHeading,NewHeading,Car.Half,0.,&Walker)){
        Open=false;
        if(Walker)Point=Walker->GetActorLocation();
    }
    if(Open)for(const auto& T:S.Traffic){
        if(T.Unit.Get()==A || !Touch(T,To,NewHeading,Car.Half,To-Before))continue;
        // Allow backing away when a tram has already brushed a stationary vehicle.
        if(!Touch(T,Before,A->GetActorForwardVector().GetSafeNormal2D(),Car.Half) ||
           FVector::DistSquared2D(Before,T.Unit->GetActorLocation())>=FVector::DistSquared2D(To,T.Unit->GetActorLocation())){
            Struck=T.Unit.Get();
            Point=Struck->GetActorLocation();
            Open=false;break;
        }
    }
    if(!Open){
        const bool Impact=FMath::Abs(S.Speed)>175.;
        const bool Warn=S.Obstacle.Blocked(Dt,Impact,!Slowing && Throttle!=0.);
        const double HitSpeed=FMath::Abs(S.Speed);
        S.Speed=0.;
        if(Impact && (Solid.bBlockingHit || Struck || Walker)){
            RoadImpact(Car,P,HitSpeed,Point);
            if(Struck)for(auto& Other:S.Vehicles)if(Other.Object.Get()==Struck){
                RoadImpact(Other,nullptr,HitSpeed,Before);
                break;
            }
        }else if(Warn){
            if(Impact)P->ClientNotice(TEXT("Hindernis · gebremst"));
            else P->ClientNotice(Throttle<0.?TEXT("Weg hinten blockiert · vorwärts versuchen"):
                                              TEXT("Weg vorne blockiert · zurücksetzen"));
        }
        if(Walker && HitSpeed>=85.)NotifyWalkerHit(P,Walker,HitSpeed,(To-Before).GetSafeNormal2D());
        return;
    }
    S.Obstacle.Clear(Dt);
    A->SetActorLocationAndRotation(To,Face);
    if(Car.Bike){
        // On a bend the front hub travels a longer arc. The freehub
        // disconnects the pedals on overrun, braking and rolling back.
        const double RollArc=FMath::Sign(RearArc)*FMath::Sqrt(FMath::Square(RearArc)+FMath::Square(To.Z-Before.Z));
        Car.Travel+=RollArc;
        Car.FrontTravel+=RollArc*FMath::Sqrt(1.+FMath::Square(Car.Axles*Curve));
        if(Throttle>0. && Arc>0. && !Slowing && !Freewheel)
            Car.CrankPhase=FMath::Fmod(Car.CrankPhase+RollArc/68.,2.*UE_DOUBLE_PI);
        for(int K=0;K<Car.Wheels.Num();++K)if(auto* Wheel=Car.Wheels[K].Get()){
            const double Phase=K==2?Car.CrankPhase:(K==1?Car.FrontTravel:Car.Travel)/34.;
            Wheel->SetRelativeRotation(FRotator(-FMath::RadiansToDegrees(Phase),K==1?Steering:0.,0));
        }
    }
}

bool Update(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    auto& S=Session(W);
    const double Dt=FMath::Clamp(double(W->GetDeltaSeconds()),0.,.12);
    const bool PadUse=PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftThumbstick);
    const bool Use=PC->WasInputKeyJustPressed(EKeys::Enter) || PadUse;
    if(Use)S.UsingPad=PadUse;
    if(S.Active!=INDEX_NONE && PC->WasInputKeyJustPressed(EKeys::H)) P->bHideFieldHud=!P->bHideFieldHud;
    if(S.Active!=INDEX_NONE && S.Pilot.Get()!=P){
        auto& Last=S.Vehicles[S.Active];
        if(Last.Block.IsValid())Last.Block->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        S.Active=INDEX_NONE; S.Speed=S.Steer=0.; S.Pilot.Reset();
        S.ParkingDirty=true;
    }
    Contact(S,P,Dt,W->GetTimeSeconds());
    const int Candidate=Nearest(S,W,P);
    if(S.Active==INDEX_NONE){
        const bool CanBoard=!P->bPhone && !P->bMap && !P->bSeated && !P->bInRiver && !P->bIsCrouched &&
            !P->Pocket.bOut && !P->IsHidden() && !P->ActorHasTag(TEXT("SLKnockedOut")) &&
            P->GetCharacterMovement()->IsMovingOnGround() && W->GetTimeSeconds()>=S.NextHit;
        S.Nearby=CanBoard?Candidate:INDEX_NONE;
        if(!CanBoard)S.Guide=INDEX_NONE;
        if(!Use || S.Nearby==INDEX_NONE)return false;
        Enter(S,P,PC);
        if(S.Active==INDEX_NONE)return false;
    }else if(!S.Vehicles[S.Active].Object.IsValid()){
        Leave(S,P,PC,P->GetActorLocation()+FVector(0,0,8));
        return true;
    }else if(Use){
        Exit(S,W,P,PC);
        if(S.Active==INDEX_NONE)return true;
    }
    auto& Car=S.Vehicles[S.Active];
    auto* A=Car.Object.Get();
    const double SteerKeys=int(PC->IsInputKeyDown(EKeys::D))-int(PC->IsInputKeyDown(EKeys::A));
    const bool Forward=PC->IsInputKeyDown(EKeys::W),Reverse=PC->IsInputKeyDown(EKeys::S);
    const double Pedals=int(Forward)-int(Reverse);
    auto Stick=[](double V,double Dead){
        return FMath::Sign(V)*FMath::Clamp((FMath::Abs(V)-Dead)/(1.-Dead),0.,1.);
    };
    const double Wheel=Stick(PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftX),.12);
    const double Triggers=Stick(PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis)-
                                PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis),.05);
    const bool PadBrake=PC->IsInputKeyDown(EKeys::Gamepad_FaceButton_Bottom);
    const bool KeyBrake=PC->IsInputKeyDown(EKeys::SpaceBar) || (Forward && Reverse);
    const bool Low=PC->IsInputKeyDown(EKeys::Z),PadLow=PC->IsInputKeyDown(EKeys::Gamepad_LeftShoulder);
    const bool Push=Car.Bike && (PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift));
    const bool PadPush=Car.Bike && PC->IsInputKeyDown(EKeys::Gamepad_RightShoulder);
    if(SteerKeys!=0. || Pedals!=0. || KeyBrake || Push || Low)S.UsingPad=false;
    else if(Wheel!=0. || Triggers!=0. || PadBrake || PadPush || PadLow)S.UsingPad=true;
    const double Turn=SteerKeys!=0.?SteerKeys:Wheel,Throttle=Pedals!=0.?Pedals:Triggers;
    const double Grip=StreetGrip(W);
    const double Now=W->GetTimeSeconds();
    if(!KeyBrake && !PadBrake && Now>=S.BrakeUntil && TrafficBrake(S,Car,A,Car.Decel*Grip)){
        S.BrakeUntil=Now+.20;
    }
    const bool Brake=KeyBrake || PadBrake || Now<S.BrakeUntil;
    S.Manoeuvre=Low || PadLow;
    S.Effort=(Push || PadPush) && !S.Manoeuvre && !Brake && Throttle>0. && S.Speed>=0.;
    const int Count=FMath::Max(1,FMath::CeilToInt(Dt*60.));
    for(int K=0;K<Count;++K)Step(S,Car,W,P,Dt/Count,Throttle,Turn,Brake,Grip);

    const FRotator Face=A->GetActorRotation();
    const FRotator Yaw(0,Face.Yaw,0);
    const FVector Base=A->GetActorLocation()+FVector(0,0,P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()+3.);
    P->SetActorLocationAndRotation(Base,Yaw,false,nullptr,ETeleportType::TeleportPhysics);
    if(auto* Pose=Cast<USLStrokeMesh>(P->GetMesh())){
        Pose->Phase=Car.CrankPhase;
        const FVector Hip=Pose->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
        const FVector Seat=Car.Seat;
        const FQuat Rotation=Yaw.Quaternion().Inverse()*Face.Quaternion()*FRotator(0,-90,0).Quaternion();
        const FVector Local=Yaw.UnrotateVector(A->GetActorTransform().TransformPosition(Seat)-Base);
        Pose->SetRelativeLocationAndRotation(Local-Rotation.RotateVector(Hip),Rotation);
    }
    // Hold to check the road behind. Looking back never reverses the steering.
    S.LookingBack=PC->IsInputKeyDown(EKeys::C) || PC->IsInputKeyDown(EKeys::Gamepad_RightThumbstick);
    ParkingDistance(S,Car,A,P,Now,Throttle);
    const double Pace=FMath::Min(1.,FMath::Abs(S.Speed)/Car.TopSpeed);
    const double Ease=1.-FMath::Exp(-Dt*6.);
    S.ParkingView+=((S.Manoeuvre?1.:0.)-S.ParkingView)*Ease;
    S.LookAhead+=((S.Speed>0.?S.Steer*Pace*7.:0.)-S.LookAhead)*Ease;
    S.ViewDistance+=((Car.Bike?389.+59.*Pace:660.+91.*Pace)-S.ViewDistance)*Ease;
    P->Arm->TargetArmLength=float(S.ViewDistance);
    PC->SetControlRotation(FRotator((S.LookingBack?-16.:-12.)-15.*S.ParkingView,
        Face.Yaw+(S.LookingBack?180.:S.LookAhead),0.));
    return true;
}

const TCHAR* RideSector(double Bearing)
{
    return FMath::Abs(Bearing)<=35.?TEXT("vorn"):FMath::Abs(Bearing)>145.?TEXT("hinten"):
               Bearing<0.?TEXT("links"):TEXT("rechts");
}

FString DepotHint(const FVehicle& Car)
{
    const auto* A=Car.Object.Get();
    if(!A || Car.BayIndex==INDEX_NONE)return {};
    const FVector Home=Bays[Car.BayIndex].Origin-A->GetActorLocation();
    if(FMath::Abs(Home.Z)<=75. && Home.SizeSquared2D()<=FMath::Square(Car.Bike?150.:250.))return TEXT("Rückgabe");
    const double Bearing=FRotator::NormalizeAxis(Home.Rotation().Yaw-A->GetActorRotation().Yaw);
    return FString::Printf(TEXT("Depot %s %d m"),RideSector(Bearing),int32(FMath::CeilToInt(Home.Size()*.01)));
}

FString Prompt(UWorld* W,bool& Driving)
{
    auto& S=Session(W);
    Driving=S.Active!=INDEX_NONE;
    if(Driving){
        const auto& Car=S.Vehicles[S.Active];
        auto* A=Car.Object.Get(); if(!A)return {};
        const TCHAR* Mode=S.Speed<-.1?TEXT("R "):TEXT("");
        const bool Parked=FMath::Abs(S.Speed)<=24.;
        if(W->GetTimeSeconds()<S.BrakeUntil)
            return FString::Printf(TEXT("%s  %.0f km/h · Verkehr · Bremshilfe"),Car.ModelName,FMath::Abs(S.Speed)*.036);
        if(S.Manoeuvre){
            const FString Range=S.BumperCm==INDEX_NONE?TEXT("Rangieren"):
                FString::Printf(TEXT("%s ca. %d cm"),S.RearProbe?TEXT("Hinten"):TEXT("Vorn"),S.BumperCm);
            return FString::Printf(TEXT("%s%.0f km/h · %s · %s"),Mode,FMath::Abs(S.Speed)*.036,*Range,
                Parked?(S.UsingPad?TEXT("L3 Ausstieg"):TEXT("Enter Ausstieg")):
                       (S.UsingPad?TEXT("A Bremse"):TEXT("Leertaste Bremse")));
        }
        if(S.LookingBack)
            return FString::Printf(TEXT("%s  %s%.0f km/h · Blick zurück"),Car.ModelName,Mode,FMath::Abs(S.Speed)*.036);
        if(Car.BayIndex==INDEX_NONE)return FString::Printf(TEXT("%s  %s%.0f km/h · %s"),Car.ModelName,Mode,
            FMath::Abs(S.Speed)*.036,Parked?TEXT("Enter/L3 Ausstieg"):Car.Bike?TEXT("Shift/RB Tempo"):TEXT("C/R3 Rückblick"));
        const FString Depot=DepotHint(Car);
        const TCHAR* Controls=Parked?
            (S.UsingPad?TEXT("RT/LT · LB Rangieren · L3 Ausstieg"):TEXT("WASD · Z Rangieren · Enter Ausstieg")):
            Car.Bike?(S.UsingPad?TEXT("RB Tempo · A Bremse · R3 Rückblick"):TEXT("Shift Tempo · Leertaste · C Rückblick")):
                     (S.UsingPad?TEXT("LB Rangieren · A Bremse · R3 zurück"):TEXT("Z Rangieren · Leertaste · C Rückblick"));
        return FString::Printf(TEXT("%s%.0f km/h · %s · %s"),Mode,FMath::Abs(S.Speed)*.036,Controls,*Depot);
    }
    if(S.Nearby==INDEX_NONE){
        if(!S.Vehicles.IsValidIndex(S.Guide))return {};
        return FString::Printf(TEXT("%s · %d m · %s"),S.Vehicles[S.Guide].ModelName,
            FMath::Max(S.Metres,1),S.Metres<=2?TEXT("Seitlich nähern"):RideSector(S.GuideBearing));
    }
    const auto& Car=S.Vehicles[S.Nearby];
    const TCHAR* Action=Car.BayIndex!=INDEX_NONE?Bays[Car.BayIndex].Label:
        Car.Occupied?TEXT("übernehmen"):Car.Bike?TEXT("aufsteigen"):TEXT("einsteigen");
    return FString::Printf(TEXT("Enter/L3 · %s · %s"),Car.ModelName,Action);
}
} // namespace Ride

bool KerbVehicle(AActor* Host,FVector Point,FRotator Face,int Coat,UStaticMesh* Model)
{
    UWorld* W=Host?Host->GetWorld():nullptr;
    if(!W || !W->IsGameWorld() || W->GetNetMode()!=NM_Standalone)return false;
    Ride::Session(W).Kerbs.Add(Ride::FKerb{Point,Face,Coat,TStrongObjectPtr<UStaticMesh>(Model)});
    return true;
}

void ObserveTraffic(AActor* Unit,double X,double Y,double Z)
{
    auto* W=Unit->GetWorld();
    if(!W || W->GetNetMode()!=NM_Standalone)return;
    auto& T=Ride::Session(W).Traffic.AddDefaulted_GetRef();
    T.Unit=Unit; T.Half=FVector(X,Y,Z); T.Previous=Unit->GetActorLocation();
    if(X>140. && X<250.){
        if(auto* Model=Unit->FindComponentByClass<UStaticMeshComponent>(); Model && Model->GetStaticMesh()){
            const FBox B=Model->GetStaticMesh()->GetBoundingBox();
            T.Half=B.GetExtent();
            Model->SetRelativeLocation(FVector(-B.GetCenter().X,-B.GetCenter().Y,-B.Min.Z));
        }
    }
    auto* Hull=NewObject<UBoxComponent>(Unit);
    Unit->AddInstanceComponent(Hull);Hull->SetupAttachment(Unit->GetRootComponent());
    Hull->SetBoxExtent(T.Half); Hull->SetRelativeLocation(FVector(0,0,T.Half.Z));
    Hull->SetCanEverAffectNavigation(false); Hull->CanCharacterStepUpOn=ECB_No;
    Hull->SetGenerateOverlapEvents(false);
    Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Hull->SetCollisionObjectType(ECC_WorldDynamic);
    Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
    Hull->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);
    Hull->RegisterComponent();T.Guard=Hull;
    // The two transit hull sizes are 269 cm (each tram module) and 590 cm
    // (bus). Use an independent camera query, never a solid moving pawn hull.
    // Overlap at articulations and allow for one timetable step at the nose.
    if(X>=269.){
        auto* Screen=NewObject<UBoxComponent>(Unit);
        Unit->AddInstanceComponent(Screen);Screen->SetupAttachment(Unit->GetRootComponent());
        Screen->SetBoxExtent(FVector(X+140.,135.,167.));
        Screen->SetRelativeLocation(FVector(0,0,167));
        Screen->SetCanEverAffectNavigation(false);Screen->CanCharacterStepUpOn=ECB_No;
        Screen->SetGenerateOverlapEvents(false);
        Screen->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Screen->SetCollisionObjectType(ECC_WorldDynamic);
        Screen->SetCollisionResponseToAllChannels(ECR_Ignore);
        Screen->SetCollisionResponseToChannel(ECC_Camera,ECR_Block);
        Screen->RegisterComponent();T.CameraHull=Screen;
    }
}
// Project each unoccupied parked footprint onto the approaching lane.
double ParkedAhead(UWorld* W,const FVector& P,const FVector& Tangent,double Nose,double Width,double Free)
{
    auto& Fleet=Ride::Session(W);
    const FVector Across(-Tangent.Y,Tangent.X,0);
    Fleet.ParkedNear(P,[&](int32 I){
        const auto& Car=Fleet.Vehicles[I];
        auto* A=Car.Object.Get();
        if(I==Fleet.Active || Car.Occupied || !A || !Car.Ready)return;
        const FVector D=A->GetActorLocation()-P;
        if(D.SizeSquared2D()>FMath::Square(4400.) || FMath::Abs(D.Z)>195.)return;
        const double Ahead=D|Tangent;
        if(Ahead<0.)return;
        const FVector Forward=A->GetActorForwardVector().GetSafeNormal2D();
        const double C=FMath::Abs(Tangent|Forward), L=FMath::Abs(Across|Forward);
        if(FMath::Abs(D|Across)>Width+Car.Half.Y*C+Car.Half.X*L+12.)return;
        Free=FMath::Min(Free,FMath::Max(0.,Ahead-Nose-Car.Half.X*C-Car.Half.Y*L-50.));
    });
    return Free;
}
} // namespace SLLanes
