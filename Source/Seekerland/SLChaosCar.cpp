#include "SLChaosCar.h"

#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Materials/MaterialInterface.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "CollisionShape.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "SLFab.h"

namespace SLChassis
{
    enum EKind { Hatch, SUV, Pickup, Sport };
    struct FSpec
    {
        const TCHAR* Name;
        const TCHAR* Skeleton;
        const TCHAR* Curve;
        EVehicleDifferential Diff;
        float Kg, Nm, Redline, FinalDrive, CentreX, CentreZ;
        float Front, Rear, WidthF, WidthR, Spring, Raise, Drop, Rollbar;
        int32 Materials[4]; // skeletal slot -> painted static slot
    };
    constexpr TCHAR Tuner[]=TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Tuner/Physics/CT_TorqueCurve_TunerCar.CT_TorqueCurve_TunerCar");
    constexpr TCHAR Utility[]=TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Interceptor/Physics/CT_TorqueCurve_Interceptor.CT_TorqueCurve_Interceptor");
    constexpr TCHAR Exotic[]=TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Exotic/Physics/CT_TorqueCurve_Exotic.CT_TorqueCurve_Exotic");
    constexpr FSpec Specs[]={
        {TEXT("SM_Hatchback"),TEXT("/Game/VehicleVarietyPack/Skeletons/SK_Hatchback.SK_Hatchback"),Tuner,
            EVehicleDifferential::FrontWheelDrive,1180,209,6900,3.88f,13,49,
            27.08f,27.08f,17,17,270,10,12,.37f,{3,0,2,1}},
        {TEXT("SM_SUV"),TEXT("/Game/VehicleVarietyPack/Skeletons/SK_SUV.SK_SUV"),Utility,
            EVehicleDifferential::AllWheelDrive,1910,344,6250,4.12f,26,68,
            35.52f,35.52f,22,22,390,13,17,.32f,{1,3,2,0}},
        {TEXT("SM_Pickup"),TEXT("/Game/VehicleVarietyPack/Skeletons/SK_Pickup.SK_Pickup"),Utility,
            EVehicleDifferential::RearWheelDrive,1780,310,5900,3.91f,28,62,
            30.98f,30.99f,18,18,345,12,16,.26f,{0,1,2,3}},
        {TEXT("SM_SportsCar"),TEXT("/Game/VehicleVarietyPack/Skeletons/SK_SportsCar.SK_SportsCar"),Exotic,
            EVehicleDifferential::RearWheelDrive,1480,453,8750,3.97f,-17,42,
            33.01f,37.68f,27,37,415,8,9,.54f,{3,2,1,0}}
    };
    const FName Bones[]={TEXT("Wheel_Front_Left"),TEXT("Wheel_Front_Right"),
                         TEXT("Wheel_Rear_Left"),TEXT("Wheel_Rear_Right")};

    void ConfigureWheel(UChaosVehicleWheel& Wheel,EKind Kind,bool Front)
    {
        const auto& C=Specs[Kind];
        Wheel.AxleType=Front?EAxleType::Front:EAxleType::Rear;
        Wheel.WheelRadius=Front?C.Front:C.Rear;
        Wheel.WheelWidth=Front?C.WidthF:C.WidthR;
        Wheel.WheelMass=Kind==Hatch?16.f:Kind==Sport?20.f:25.f;
        Wheel.bAffectedBySteering=Front;
        Wheel.bAffectedByBrake=true;
        Wheel.bAffectedByHandbrake=!Front;
        Wheel.bABSEnabled=true;
        Wheel.bTractionControlEnabled=true;
        Wheel.MaxSteerAngle=Front?40.f:0.f;
        Wheel.MaxBrakeTorque=Front?2050.f:1520.f;
        Wheel.MaxHandBrakeTorque=Front?0.f:3650.f;
        Wheel.FrictionForceMultiplier=2.54f;
        Wheel.CorneringStiffness=Kind==Sport?1120.f:880.f;
        Wheel.SideSlipModifier=Front?.98f:Kind==Pickup?.81f:.91f;
        Wheel.SlipThreshold=60.f;
        Wheel.SkidThreshold=60.f;
        Wheel.SuspensionMaxRaise=C.Raise;
        Wheel.SuspensionMaxDrop=C.Drop;
        Wheel.SpringRate=C.Spring;
        Wheel.SpringPreload=Kind==Sport?160.f:95.f;
        Wheel.SuspensionDampingRatio=Kind==Sport?.62f:.54f;
        Wheel.WheelLoadRatio=.78f;
        Wheel.RollbarScaling=C.Rollbar;
        Wheel.SweepShape=ESweepShape::Raycast;
        Wheel.SweepType=ESweepType::SimpleSweep;
    }

    void ConfigureEngine(UChaosWheeledVehicleMovementComponent& Move,const FSpec& C,bool Fast)
    {
        Move.Mass=C.Kg;
        Move.bEnableCenterOfMassOverride=true;
        Move.CenterOfMassOverride=FVector(C.CentreX,0,C.CentreZ);
        Move.DragCoefficient=Fast?.29f:.36f;
        Move.DownforceCoefficient=Fast?.26f:.08f;
        Move.bMechanicalSimEnabled=true;
        Move.bSuspensionEnabled=true;
        Move.bWheelFrictionEnabled=true;
        Move.bReverseAsBrake=false;
        Move.bThrottleAsBrake=false;
        Move.DifferentialSetup.DifferentialType=C.Diff;
        Move.DifferentialSetup.FrontRearSplit=.54f;
        auto& Engine=Move.EngineSetup;
        Engine.MaxRPM=C.Redline;
        Engine.MaxTorque=C.Nm;
        Engine.EngineIdleRPM=Fast?1040.f:860.f;
        Engine.EngineBrakeEffect=Fast?.09f:.12f;
        Engine.EngineRevUpMOI=Fast?3.4f:5.f;
        Engine.EngineRevDownRate=Fast?990.f:720.f;
        auto* Torque=Engine.TorqueCurve.GetRichCurve();
        Torque->Reset();
        if(auto* Curve=SLFab::Load<UCurveFloat>(C.Curve)){
            float Min=0,Max=0;
            Curve->FloatCurve.GetValueRange(Min,Max);
            if(Curve->FloatCurve.GetNumKeys()>=2 && FMath::IsFinite(Max) && Max>0.f)
                *Torque=Curve->FloatCurve;
        }
        if(!Torque->GetNumKeys()){
            Torque->AddKey(0.f,.55f);
            Torque->AddKey(C.Redline*.44f,1.f);
            Torque->AddKey(C.Redline*.78f,.93f);
            Torque->AddKey(C.Redline,.71f);
        }
        auto& Box=Move.TransmissionSetup;
        Box.bUseAutomaticGears=true;
        Box.bUseAutoReverse=false;
        Box.FinalRatio=C.FinalDrive;
        Box.ForwardGearRatios={3.65f,2.34f,1.66f,1.26f,1.02f,.83f};
        Box.ReverseGearRatios={3.28f};
        Box.ChangeUpRPM=.86f*C.Redline;
        Box.ChangeDownRPM=.36f*C.Redline;
        Box.GearChangeTime=Fast?.14f:.24f;
        Box.TransmissionEfficiency=.94f;
        auto& Steering=Move.SteeringSetup;
        Steering.SteeringType=ESteeringType::Ackermann;
        auto* Angles=Steering.SteeringCurve.GetRichCurve();
        Angles->Reset();
        // UE samples steering in mph. Keep the tight full lock for parking.
        Angles->AddKey(0.f,1.f);
        Angles->AddKey(12.f,.92f);
        Angles->AddKey(32.f,.52f);
        Angles->AddKey(65.f,.19f);
        Angles->AddKey(120.f,.073f);
        Angles->AddKey(190.f,.034f);
        // A squared stick followed by a falling steering curve used to
        // consume nearly the whole first third of travel at road speeds.
        Move.SteeringInputRate.InputCurveFunction=EInputFunctionType::LinearFunction;
        Move.SteeringInputRate.RiseRate=Fast?4.6f:C.Kg<1300.f?4.1f:3.5f;
        Move.SteeringInputRate.FallRate=6.8f;
        Move.BrakeInputRate.RiseRate=8.f;
        Move.BrakeInputRate.FallRate=11.f;
    }
}

USLHatchFrontWheel::USLHatchFrontWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Hatch,true);
}

USLHatchRearWheel::USLHatchRearWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Hatch,false);
}

USLSUVFrontWheel::USLSUVFrontWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::SUV,true);
}

USLSUVRearWheel::USLSUVRearWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::SUV,false);
}

USLPickupFrontWheel::USLPickupFrontWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Pickup,true);
}

USLPickupRearWheel::USLPickupRearWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Pickup,false);
}

USLSportFrontWheel::USLSportFrontWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Sport,true);
}

USLSportRearWheel::USLSportRearWheel(const FObjectInitializer& Init) : UChaosVehicleWheel(Init)
{
    SLChassis::ConfigureWheel(*this,SLChassis::Sport,false);
}

int32 ASLChaosCar::ModelIndex(const FString& Name)
{
    for(int32 I=0;I<UE_ARRAY_COUNT(SLChassis::Specs);++I)
        if(Name==SLChassis::Specs[I].Name)return I;
    return INDEX_NONE;
}

TSharedPtr<FStreamableHandle> ASLChaosCar::Preload(int32 Index)
{
    if(Index<0 || Index>=UE_ARRAY_COUNT(SLChassis::Specs))return {};
    const auto& Car=SLChassis::Specs[Index];
    TArray<FSoftObjectPath> Assets;
    for(const TCHAR* Path:{Car.Skeleton,Car.Curve})
        if(SLFab::Exists(Path))Assets.AddUnique(FSoftObjectPath(Path));
    if(Assets.IsEmpty())return {};
    return UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Assets));
}

ASLChaosCar::ASLChaosCar()
{
    // UE 5.9 PreTickGT only calls UpdateState for an APawn owner. Keep
    // possession on the runner and let the standalone solver read our inputs.
    AutoPossessAI=EAutoPossessAI::Disabled;
    AutoPossessPlayer=EAutoReceiveInput::Disabled;
    bReplicates=false;
    PrimaryActorTick.bCanEverTick=false;
    Body=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Chassis"));
    SetRootComponent(Body);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Body->SetGenerateOverlapEvents(false);
    Body->SetCanEverAffectNavigation(false);
    Body->SetVisibility(false,false);
    Body->SetCastShadow(false);
    Visual=CreateDefaultSubobject<UPoseableMeshComponent>(TEXT("Coachwork"));
    Visual->SetupAttachment(Body);
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Visual->SetGenerateOverlapEvents(false);
    Visual->SetCanEverAffectNavigation(false);
}

bool ASLChaosCar::Start(UStaticMeshComponent* Shell,const FSLCarTune& Tune,FVector InitialVelocity)
{
    using namespace SLChassis;
    if(!Shell || !Shell->GetStaticMesh() || Drive)return false;
    const FString Name=Shell->GetStaticMesh()->GetName();
    Kind=ModelIndex(Name);
    if(Kind==INDEX_NONE)return false;
    const auto& C=Specs[Kind];
    auto* Rig=SLFab::Load<USkeletalMesh>(C.Skeleton);
    if(!Rig || !Rig->GetPhysicsAsset() || Rig->GetPhysicsAsset()->FindBodyIndex(TEXT("Vehicle_ROOT"))==INDEX_NONE)
        return false;
    Origin=Shell->GetComponentTransform().GetRelativeTransform(Shell->GetOwner()->GetActorTransform());
    PreviousSafe=Safe=Shell->GetComponentTransform();
    FTransform Spawn=Safe;
    Spawn.AddToTranslation(FVector(0,0,5));
    SetActorTransform(Spawn,false,nullptr,ETeleportType::TeleportPhysics);
    Body->SetSkeletalMeshAsset(Rig);
    Visual->SetSkinnedAssetAndUpdate(Rig);
    for(int32 I=0;I<4;++I){
        const int32 Bone=Body->GetBoneIndex(Bones[I]);
        if(Bone==INDEX_NONE)return false;
        Hubs[I]=Rig->GetRefSkeleton().GetRefBonePose()[Bone];
        // Some optional paint/glass shaders have only static mesh permutations.
        // Keep this rig's original material unless the skeletal shader exists.
        if(auto* Paint=Shell->GetMaterial(C.Materials[I]);Paint && Paint->GetUsageByFlag(MATUSAGE_SkeletalMesh))
            Visual->SetMaterial(I,Paint);
    }
    Body->SetCollisionProfileName(TEXT("Vehicle"));
    Body->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Body->SetCollisionResponseToChannel(ECC_Pawn,ECR_Ignore);
    Body->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
    Body->SetCollisionResponseToChannel(ECC_Visibility,ECR_Ignore);
    // UE combines the component flag and each skeletal body flag with AND.
    Body->BodyInstance.bNotifyRigidBodyCollision=true;
    Body->SetNotifyRigidBodyCollision(true);
    Body->SetUseCCD(true);
    Body->SetSimulatePhysics(true);
    if(!Body->IsSimulatingPhysics())return false;

    UClass* WheelTypes[][2]={
        {USLHatchFrontWheel::StaticClass(),USLHatchRearWheel::StaticClass()},
        {USLSUVFrontWheel::StaticClass(),USLSUVRearWheel::StaticClass()},
        {USLPickupFrontWheel::StaticClass(),USLPickupRearWheel::StaticClass()},
        {USLSportFrontWheel::StaticClass(),USLSportRearWheel::StaticClass()}
    };
    Drive=NewObject<UChaosWheeledVehicleMovementComponent>(this);
    AddInstanceComponent(Drive);
    Drive->SetIsReplicated(false);
    Drive->SetRequiresControllerForInputs(false);
    ConfigureEngine(*Drive,C,Kind==Sport);
    const auto Extent=Shell->GetStaticMesh()->GetBoundingBox().GetExtent();
    HalfExtent=Extent;
    Drive->ChassisWidth=2.f*Extent.Y;
    Drive->ChassisHeight=2.f*Extent.Z;
    Drive->WheelSetups.SetNum(4);
    for(int32 I=0;I<4;++I){
        auto& Setup=Drive->WheelSetups[I];
        Setup.WheelClass=WheelTypes[Kind][I/2];
        Setup.BoneName=Bones[I];
        Setup.AdditionalOffset=FVector::ZeroVector;
    }
    // Bern street decks use BlockAll. Never drive on top of a pawn, loose
    // fragment, passing vehicle or the decorative shell.
    Drive->SetWheelTraceAllChannels(ECR_Ignore);
    Drive->SetWheelTraceResponseToChannel(ECC_WorldStatic,ECR_Block);
    Drive->SetUpdatedComponent(Body);
    Drive->RegisterComponent();
    if(!Drive->PhysicsVehicleOutput() || Drive->Wheels.Num()!=4 || Drive->GetNumWheels()!=4)return false;
    Drive->SetTargetGear(1,true);
    Parked=Shell;
    Shell->SetVisibility(false,false);
    Control(Tune,0.,0.,1.,false,false,false);
    SeedVelocity(InitialVelocity);
    UE_LOG(LogTemp,Display,TEXT("SL_CHAOS start=%s mass=%.0f wheels=%d drive=%d rpm=%.0f"),
        *Name,C.Kg,Drive->Wheels.Num(),int32(C.Diff),C.Redline);
    return true;
}

void ASLChaosCar::Control(const FSLCarTune& Tune,double Pedal,double Turn,double Grip,bool Brake,bool Hand,bool Slow)
{
    const auto& C=SLChassis::Specs[Kind];
    // Both axles share the weather film. The parking lever bypasses ABS
    // only on the rear wheels and lets them slide under lateral load.
    const double Film=FMath::Square(FMath::Clamp(Grip,.65,1.));
    const double Friction=FMath::Clamp(2.54*Film*Tune.Lateral/780.*(1.-.16*Tune.Damage),.82,3.8);
    if(FMath::Abs(LastFriction-Friction)>.015 || Hand!=HandActive){
        for(int32 I=0;I<4;++I){
            const bool Rear=I>=2;
            if(Rear && Hand!=HandActive){
                Drive->SetABSEnabled(I,!Hand);
                Drive->SetTractionControlEnabled(I,!Hand);
            }
            Drive->SetWheelFrictionMultiplier(I,Friction*(Rear && Hand?.64:1.));
        }
        HandActive=Hand;
        LastFriction=Friction;
    }
    const double BaseAccel[]={453.,399.,349.,615.};
    const double Power=C.Nm*(Tune.Accel/BaseAccel[Kind])*(1.-.59*Tune.Damage);
    if(FMath::Abs(Power-LastPower)>.1){
        Drive->SetMaxEngineTorque(Power);
        LastPower=Power;
    }
    if(LastLock!=Tune.Lock){
        for(int32 I=0;I<2;++I)Drive->SetWheelMaxSteerAngle(I,Tune.Lock);
        LastLock=Tune.Lock;
    }
    if(LastDecel!=Tune.Decel){
        // kg * m/s² * tyre radius in m, 60/40 brake bias plus ABS margin.
        for(int32 I=0;I<4;++I)Drive->SetWheelMaxBrakeTorque(I,
            C.Kg*Tune.Decel*.0001*(I<2?C.Front*.36:C.Rear*.24));
        LastDecel=Tune.Decel;
    }
    const bool WrongWay=Pedal!=0. && FMath::Sign(Pedal)*ForwardSpeed < -28.;
    const bool Halt=Brake || WrongWay;
    if(!Halt && Pedal!=0.){
        if(Pedal<0. && Drive->GetTargetGear()>=0)Drive->SetTargetGear(-1,true);
        if(Pedal>0. && Drive->GetTargetGear()<=0)Drive->SetTargetGear(1,true);
        if(!Body->IsAnyRigidBodyAwake())Body->WakeAllRigidBodies();
    }
    const double Limit=Slow?150.:ForwardSpeed < -28.?880.:Tune.Limit*(1.-.37*Tune.Damage);
    const double Over=FMath::Abs(ForwardSpeed)-Limit;
    // Keep parking controllable at the first millimetres of trigger travel.
    // Chaos squares the throttle after interpolation, so scale by sqrt.
    const double Ramp=Slow?34.:72.;
    const double Demand=FMath::Abs(Pedal)*FMath::Clamp(-Over/Ramp,0.,1.);
    const double Gas=Halt || Hand?0.:FMath::Sqrt(Demand*(Slow?.34:1.));
    Drive->SetThrottleInput(Gas);
    Drive->SetBrakeInput(Halt?1.:FMath::Clamp(Over/(Slow?52.:118.),0.,1.));
    Drive->SetHandbrakeInput(Hand);
    const double Stick=FMath::Clamp(Turn,-1.,1.);
    const double Precision=FMath::Lerp(.84,.53,FMath::SmoothStep(800.,3600.,FMath::Abs(ForwardSpeed)));
    Drive->SetSteeringInput(Stick*FMath::Lerp(Precision,1.,FMath::Abs(Stick)));
}

bool ASLChaosCar::ReadPose(FTransform& Pose)
{
    if(!Drive || !Drive->PhysicsVehicleOutput() || !Body->IsSimulatingPhysics() ||
       Drive->GetNumWheels()!=4 || Drive->Wheels.Num()!=4)return false;
    Pose=Origin.Inverse()*Body->GetComponentTransform();
    Velocity=Body->GetPhysicsLinearVelocity();
    ForwardSpeed=Velocity|Body->GetForwardVector();
    RPM=Drive->GetEngineRotationSpeed();
    Gear=Drive->GetCurrentGear();
    Grounded=0;Slip=Travel=Steering=0.;ABS=HasPatch=false;
    if(Drive->PhysicsVehicleOutput()->Wheels.Num()<4)return true;
    for(int32 I=0;I<4;++I){
        const auto& Contact=Drive->GetWheelState(I);
        if(Contact.bIsValid && Contact.bInContact){
            ++Grounded;
            ABS|=Contact.bABSActivated;
            const double Scrub=FMath::Max(Contact.bIsSlipping?FMath::Abs(Contact.SlipMagnitude):0.f,
                                           Contact.bIsSkidding?FMath::Abs(Contact.SkidMagnitude):0.f);
            const double Load=FMath::SmoothStep(45.,375.,Scrub);
            if(!HasPatch || Load>Slip || (I==2 && Slip==0.)){
                Patch=Contact.ContactPoint;
                HasPatch=true;
            }
            Slip=FMath::Max(Slip,Load);
        }
        const auto* Wheel=Drive->Wheels[I].Get();
        const double Angle=Wheel->GetSteerAngle();
        if(I<2)Steering+=.5*Angle/FMath::Max(1.,LastLock);
        const double Offset=Wheel->GetSuspensionOffset();
        Travel=FMath::Max(Travel,FMath::Abs(Offset));
        // A brake hold still needs contact and ABS telemetry. Avoid marking
        // the poseable mesh dirty four times per frame for stationary hubs.
        const FVector State(Wheel->GetRotationAngle(),Angle,Offset);
        if(DrawnWheels && State.Equals(LastWheelPose[I],.025))continue;
        LastWheelPose[I]=State;
        FTransform Hub=Hubs[I];
        Hub.AddToTranslation(FVector(0,0,Offset));
        Hub.SetRotation(FRotator(State.X,Angle,0).Quaternion()*Hub.GetRotation());
        Visual->SetBoneTransformByName(SLChassis::Bones[I],Hub,EBoneSpaces::ComponentSpace);
    }
    DrawnWheels=true;
    if(Grounded==4 && Body->GetUpVector().Z>.91 && FMath::Abs(Velocity.Z)<220. && Pending.Delta<=0. &&
       FVector::DistSquared2D(Safe.GetLocation(),Body->GetComponentLocation())>FMath::Square(520.)){
        PreviousSafe=Safe;
        Safe=Body->GetComponentTransform();
    }
    return true;
}

void ASLChaosCar::NotifyHit(UPrimitiveComponent* MyComp,AActor* Other,UPrimitiveComponent* OtherComp,
    bool bSelfMoved,FVector Location,FVector Normal,FVector NormalImpulse,const FHitResult& Hit)
{
    APawn::NotifyHit(MyComp,Other,OtherComp,bSelfMoved,Location,Normal,NormalImpulse,Hit);
    if(MyComp!=Body || !Drive || !Other || Other==this)return;
    const double Delta=NormalImpulse.Size()/FMath::Max(1.f,Drive->Mass);
    const double Approach=FMath::Max(Delta,-(Velocity|Normal));
    if(Normal.Z>.72 && Approach<650.)return;
    // Consume the strongest hit on the gameplay thread, outside the callback.
    if(Approach>Pending.Delta && Approach>90.)Pending={Other,Location,Normal,Velocity,Approach};
}

void ASLChaosCar::SeedVelocity(FVector V)
{
    Velocity=V;
    ForwardSpeed=V|Body->GetForwardVector();
    // Match the initial wheel spin to the existing lane velocity. Only used
    // on handover, in the trial fixture, or when recovering a stranded car.
    FWheeledSnaphotData State;
    State.Transform=Body->GetComponentTransform();
    State.LinearVelocity=V;
    const auto& C=SLChassis::Specs[Kind];
    for(int32 I=0;I<4;++I){
        auto& W=State.WheelSnapshots.AddDefaulted_GetRef();
        W.WheelRadius=I<2?C.Front:C.Rear;
        W.WheelAngularVelocity=ForwardSpeed/W.WheelRadius;
        W.SuspensionOffset=W.WheelRadius+C.Raise;
    }
    Drive->SetSnapshot(State);
}

void ASLChaosCar::Kick(const FVector& Change)
{
    Body->AddImpulse(Change,NAME_None,true);
}

bool ASLChaosCar::Recover()
{
    // Try the nearest known four-wheel contact, then the one before that.
    // A new obstacle or unloaded street tile can invalidate either pose.
    FCollisionQueryParams Q(NAME_None,false,this);
    for(FTransform Target:{Safe,PreviousSafe}){
        const FTransform Ground=Origin.Inverse()*Target;
        const FVector Base=Ground.GetLocation();
        const FVector Up=Ground.GetRotation().GetUpVector();
        FHitResult Road;
        if(!GetWorld()->LineTraceSingleByChannel(Road,Base+Up*55.,Base-Up*70.,ECC_Vehicle,Q) ||
           Road.ImpactNormal.Z<.85 || !Road.GetComponent() ||
           Road.GetComponent()->GetCollisionObjectType()!=ECC_WorldStatic)continue;
        const FVector Centre=Road.ImpactPoint+Up*(HalfExtent.Z+25.);
        const auto Shape=FCollisionShape::MakeBox(HalfExtent);
        if(GetWorld()->OverlapBlockingTestByChannel(Centre,Ground.GetRotation(),ECC_Vehicle,Shape,Q) ||
           GetWorld()->OverlapBlockingTestByChannel(Centre,Ground.GetRotation(),ECC_Pawn,Shape,Q))continue;
        Target.AddToTranslation(Road.ImpactPoint-Base+Up*9.);
        SetActorTransform(Target,false,nullptr,ETeleportType::TeleportPhysics);
        SeedVelocity(FVector::ZeroVector);
        Pending={};
        Body->WakeAllRigidBodies();
        ++Recoveries;
        return true;
    }
    return false;
}

void ASLChaosCar::Park()
{
    if(auto* Shell=Parked.Get())Shell->SetVisibility(true,false);
    Destroy();
}
