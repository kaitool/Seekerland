#include "SLField.h"

#include "Algo/Reverse.h"
#include "Async/Async.h"
#include "Tasks/Task.h"
#include "Modules/ModuleManager.h"
#include "SLWeather.h"
#include "SLFab.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#if !UE_BUILD_SHIPPING
#include "HAL/FileManager.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"
#include "RenderTimer.h"
#include "InputKeyEventArgs.h"
#endif
#include "HAL/IConsoleManager.h"
#include "Components/ChildActorComponent.h"
#include "SLBernStreet.h"
#include "SLRunner.h"
#include "SLWitness.h"
#include "EngineUtils.h"
#include "Engine/StaticMesh.h"
#include "TimerManager.h"
#include "Animation/AnimSequence.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "UObject/StrongObjectPtr.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/LODSyncComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "ImageCore.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "Misc/PackageName.h"
#include "Components/CapsuleComponent.h"
#include "CollisionShape.h"
#include "Engine/Canvas.h"
#include "Engine/PostProcessVolume.h"
#include "CanvasItem.h"
#include "GlobalRenderResources.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "Net/UnrealNetwork.h"
#include "SLChaosCar.h"
#include "SLRide.inl"

namespace
{
FString SwissPosition(const FVector& Position)
{
    const int32 East = FMath::RoundToInt32(2601001.0 + Position.X/100.0);
    const int32 North = FMath::RoundToInt32(1199499.0 - Position.Y/100.0);
    return FString::Printf(TEXT("LV95   E %d   N %d"), East, North);
}

UMaterialInterface* Surface(const TCHAR* Name)
{
    // Upgraded surveys keep V1 intact. Resolve each surface independently.
    const FString Family(Name);
    const FString Revision = Family + TEXT("_V2");
    const FString Folder = TEXT("/Game/Seekerland/Materials/");
    const FString Latest = Family + TEXT("_V3");
    const FString Asset = FPackageName::DoesPackageExist(Folder + Latest) ? Latest :
        (FPackageName::DoesPackageExist(Folder + Revision) ? Revision : Family);
    const FString Path = Folder + Asset + TEXT(".") + Asset;
    return LoadObject<UMaterialInterface>(nullptr,*Path);
}
}

namespace SLLanes
{
    // These are scenic plantings. Do not change the survey or the collision mesh.
    bool Ground(UWorld* W, double X, double Y, FVector& P, const AActor* Skip=nullptr)
    {
        FHitResult Hit;
        FCollisionQueryParams Q(NAME_None,false,Skip);
        for(TActorIterator<ASLRunner> It(W);It;++It) Q.AddIgnoredActor(*It);
        if (!W->LineTraceSingleByChannel(Hit,FVector(X,Y,3810),FVector(X,Y,2650),ECC_Visibility,Q) || Hit.ImpactNormal.Z<.79) return false;
        P=Hit.ImpactPoint;
        return true;
    }
    bool AtSeat(const FVector& P) { return SLRegion::NearestSeat(P)!=INDEX_NONE; }
    // Follow arc length, not X speed, so a turn along the bank doesn't stretch the stride.
    struct FFootway
    {
        static constexpr int First=6;
        static constexpr int Count=UE_ARRAY_COUNT(SLRegion::AarePath)-First;
        double D[Count]={};
        FFootway(){
            for(int J=1;J<Count;++J) D[J]=D[J-1]+FVector::Dist2D(SLRegion::AarePath[First+J-1],SLRegion::AarePath[First+J]);
        }
        FVector Sample(double S) const {
            S=FMath::Clamp(S,0.,D[Count-1]);
            int K=1; while(K<Count-1 && S>D[K]) ++K;
            return FMath::Lerp(SLRegion::AarePath[First+K-1],SLRegion::AarePath[First+K],(S-D[K-1])/(D[K]-D[K-1]));
        }
    };
    // The seated visitor uses the mannequin source and retarget graph, not a walk-only crowd skeleton.
    void Reader(UWorld* W,FVector Seat=FVector(-455.,-2709.,3386.),double Yaw=-5.143)
    {
        auto* Driver=LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin.SKM_UEFN_Mannequin"));
        auto* Clip=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Animations/Interactions/Bench/M_interaction_bench_idle_loop.M_interaction_bench_idle_loop"));
        auto* Look=LoadClass<AActor>(nullptr,TEXT("/Game/MetaHumans/Kellan/BP_Kellan.BP_Kellan_C"));
        auto* Graph=LoadClass<UAnimInstance>(nullptr,TEXT("/Game/Blueprints/RetargetedCharacters/ABP_GenericRetarget.ABP_GenericRetarget_C"));
        if(!Driver || !Clip || !Look || !Graph) return;
        auto* Owner=W->SpawnActor<AActor>(); if(!Owner) return;
        auto* Pose=NewObject<USkeletalMeshComponent>(Owner);
        Owner->AddInstanceComponent(Pose); Owner->SetRootComponent(Pose);
        Pose->SetWorldLocationAndRotation(Seat,FRotator(0,Yaw,0));
        Pose->SetSkeletalMeshAsset(Driver); Pose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Pose->SetCastShadow(false); Pose->SetHiddenInGame(true,false);
        Pose->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
        Pose->RegisterComponent(); Pose->PlayAnimation(Clip,true);
        const bool AtChurch=Seat.X< -80000.;
        if(auto* Node=Pose->GetSingleNodeInstance()){
            Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
            Node->SetPosition(AtChurch?FMath::FRandRange(.4f,7.8f):8.5f,false);
            Node->SetPlayRate(AtChurch?.74f:.91f);
        }
        auto* Child=NewObject<UChildActorComponent>(Owner);
        Owner->AddInstanceComponent(Child); Child->SetupAttachment(Pose); Child->SetChildActorClass(Look); Child->RegisterComponent();
        auto* Guest=Child->GetChildActor(); if(!Guest){Owner->Destroy();return;}
        Guest->SetActorEnableCollision(false); Guest->SetActorHiddenInGame(true);
        TInlineComponentArray<USkeletalMeshComponent*> Pieces(Guest);
        UMaterialInterface* Fabric=nullptr; USkeletalMeshComponent* Jacket=nullptr; bool Bound=false;
        for(auto* Part:Pieces){
            if(!Part || !Part->GetSkeletalMeshAsset())continue;
            const FString Model=Part->GetSkeletalMeshAsset()->GetName();
            if(Model.Contains(TEXT("cargopants"))) Fabric=Part->GetMaterial(0);
            if(Model.Contains(TEXT("hoodie"))) Jacket=Part;
            if(Part->GetName()==TEXT("Body") || Model==TEXT("m_med_nrw_body")){
                Part->ComponentTags.AddUnique(FName(TEXT("RTG_UEFN_to_Metahuman_nrw")));
                Part->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
                Part->AddTickPrerequisiteComponent(Pose); Part->SetAnimInstanceClass(Graph); Part->InitAnim(true);
                Bound=Part->GetAnimInstance()!=nullptr;
            }
        }
        if(!Bound){Owner->Destroy();return;}
        if(AtChurch){
            // Feed the variable nod through the source skeleton, so the jacket
            // and head follow. The pelvis remains anchored to the bench.
            const double Shift=FMath::FRandRange(0.f,24.f);
            const auto Lean=FOnBoneTransformsFinalizedMultiCast::FDelegate::CreateWeakLambda(Pose,[Pose,Shift](){
                if(!Pose->GetWorld() || !Pose->GetSkeletalMeshAsset())return;
                const auto& Ref=Pose->GetSkeletalMeshAsset()->GetRefSkeleton();
                const int32 Chest=Ref.FindBoneIndex(TEXT("spine_02"));
                const auto& Raw=Pose->GetComponentSpaceTransforms();
                const int32 N=FMath::Min(Ref.GetNum(),Raw.Num());
                if(Chest<0 || Chest>=N)return;
                const double T=Shift+Pose->GetWorld()->GetTimeSeconds();
                const double Nod=FMath::SmoothStep(.39,.95,FMath::Sin(.354*T));
                const FQuat Q=FQuat(FVector::ForwardVector,.10+.154*Nod)
                    *FQuat(FVector::RightVector,.042*FMath::Sin(1.63*T)+.061*FMath::Sin(.48*T));
                Pose->SetComponentSpaceTransformsDoubleBuffering(false);
                auto& Bones=Pose->GetEditableComponentSpaceTransforms();
                if(&Bones!=&Raw)Bones=Raw;
                const FVector Root=Bones[Chest].GetLocation();
                for(int32 I=Chest;I<N;++I){
                    if(I!=Chest && !Ref.BoneIsChildOf(I,Chest))continue;
                    Bones[I].SetLocation(Root+Q.RotateVector(Bones[I].GetLocation()-Root));
                    Bones[I].SetRotation(Q*Bones[I].GetRotation());
                }
                Pose->SetComponentSpaceTransformsDoubleBuffering(true);
            });
            Pose->RegisterOnBoneTransformsFinalizedDelegate(Lean);
        }
        if(Fabric && Jacket) Jacket->SetMaterial(0,Fabric);
        UE_LOG(LogTemp,Display,TEXT("SL_SEAT guest=1"));
        FTimerHandle Check;
        W->GetTimerManager().SetTimer(Check,FTimerDelegate::CreateWeakLambda(Guest,[Guest,Child,W,Pose,Seat,Placed=false,Live=true,Reduced=false]()mutable{
            auto* PC=W->GetFirstPlayerController(); const APawn* P=PC?PC->GetPawn():nullptr;
            const double Dist2=P?FVector::DistSquared2D(P->GetActorLocation(),Seat):MAX_dbl;
            const bool Close=Dist2<FMath::Square(Live?7850.:7600.);
            const bool Distant=Placed && Close && Dist2>FMath::Square(Reduced?2750.:3150.);
            if(Distant!=Reduced){
                Reduced=Distant;
                Pose->SetComponentTickInterval(Reduced?.0625f:0.f);
            }
            if(Live!=Close){
                Live=Close; Pose->SetComponentTickEnabled(Close);
                TInlineComponentArray<USkeletalMeshComponent*> Parts(Guest);
                for(auto* Part:Parts) if(Part->GetSkeletalMeshAsset()) Part->SetComponentTickEnabled(Close);
            }
            if(Close && !Placed){
                const FVector Hip=Pose->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
                if(Hip.Z>28 && Hip.Z<86 && FMath::Abs(Hip.Y)<180){
                    Child->SetRelativeLocation(FVector(0.,-Hip.Y,57.-Hip.Z)); Placed=true;
                    UE_LOG(LogTemp,Display,TEXT("SL_SEAT hip=%.1f offset=%.1f"),Hip.Z,Hip.Y);
                }
            }
            Guest->SetActorHiddenInGame(!Placed || !Close);
        }),.35f,FTimerManagerTimerParameters{true,true,.05f+.01f*(Pose->GetUniqueID()%29)});
    }
#include "SLWardrobe.inl"
    void Passenger(UWorld* W, AActor* Owner, bool Bike, int Number, bool TramSeat=false, int Identity=0)
    {
        auto* Driver=LoadObject<USkeletalMesh>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin.SKM_UEFN_Mannequin"));
        auto* Clip=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Animations/Interactions/Bench/M_interaction_bench_idle_loop.M_interaction_bench_idle_loop"));
        const auto Style=CityLook(Identity%8);
        auto* Instance=TramSeat?nullptr:Style.TryLoad();
        auto* Look=LoadClass<AActor>(nullptr,Instance?TEXT("/MetaHumanCrowdContent/Actor_BPs/BP_MassHighRes.BP_MassHighRes_C"):
            TEXT("/Game/MetaHumans/Kellan/BP_Kellan.BP_Kellan_C"));
        auto* Graph=LoadClass<UAnimInstance>(nullptr,TEXT("/Game/Blueprints/RetargetedCharacters/ABP_GenericRetarget.ABP_GenericRetarget_C"));
        const bool Standing=TramSeat && Number==2;
        if(Standing)Clip=LoadObject<UAnimSequence>(nullptr,TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Loop.M_Relaxed_Stand_Idle_Loop"));
        if(!Driver || !Clip || !Look || !Graph) return;

        auto* Pose=NewObject<USLStrokeMesh>(Owner);
        Owner->AddInstanceComponent(Pose); Pose->SetupAttachment(Owner->GetRootComponent());
        Pose->bEnableUpdateRateOptimizations=false; Pose->TravelPose=TramSeat?0:Bike?1:2; Pose->Blend=TramSeat?0.:1.;
        const bool Truck=!TramSeat && (Number==5 || Number==8);
        const bool Coupe=!TramSeat && (Number==4 || Number==7);
        const FVector Seat=Standing?FVector(-151,0,41):TramSeat?FVector(-184,Number?81.:-81.,101):Bike?FVector(-20,0,99):FVector(Truck?8.:-12.,-34,Coupe?23.:Number==0 || Number==9?31.:55.);
        if(!Bike && !TramSeat)Pose->DriverHipHeight=Seat.Z;
        Pose->SetRelativeLocationAndRotation(Seat-FVector(0,0,Standing?0.:56.),FRotator(0,-90.,0));
        Pose->SetSkeletalMeshAsset(Driver); Pose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Pose->SetCastShadow(false); Pose->SetHiddenInGame(true,false);
        Pose->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
        Pose->RegisterComponent(); Pose->PlayAnimation(Clip,true);
        if(auto* Node=Pose->GetSingleNodeInstance()){
            Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
            Node->SetPosition(TramSeat?float(1.3+Number*3.4):8.5f,false); Node->SetPlayRate(TramSeat?.78f:.91f);
        }
        auto* Child=NewObject<UChildActorComponent>(Owner);
        Owner->AddInstanceComponent(Child); Child->SetupAttachment(Pose); Child->SetChildActorClass(Look); Child->RegisterComponent();
        auto* Guest=Child->GetChildActor(); if(!Guest){return;}
        Guest->SetActorEnableCollision(false); Guest->SetActorHiddenInGame(true);
        TInlineComponentArray<USkeletalMeshComponent*> Pieces(Guest);
        if(Instance){
            Guest->SetActorTickEnabled(false);
            TInlineComponentArray<UActorComponent*> Motion(Guest);
            for(auto* C:Motion){
                const FString Kind=C->GetClass()->GetName();
                if(Kind.Contains(TEXT("Mover")) || Kind==TEXT("MassAgentComponent")){
                    C->Deactivate();
                    if(C->IsRegistered())C->UnregisterComponent();
                }
            }
            auto* Set=Guest->FindFunction(TEXT("SetMetaHumanInstance"));
            if(!Set || Set->ParmsSize!=sizeof(UObject*))return;
            struct FLook { UObject* Value; } Choice{Instance};
            Guest->ProcessEvent(Set,&Choice);
            if(auto* Sync=Guest->FindComponentByClass<ULODSyncComponent>())Sync->MinLOD=FMath::Max(2,Sync->MinLOD);
        }
        UMaterialInterface* Fabric=nullptr; USkeletalMeshComponent* Jacket=nullptr; bool Bound=false;
        for(auto* Part:Pieces){
            if(!Part || !Part->GetSkeletalMeshAsset())continue;
            const FString Model=Part->GetSkeletalMeshAsset()->GetName();
            if(Model.Contains(TEXT("cargopants"))) Fabric=Part->GetMaterial(0);
            if(Model.Contains(TEXT("hoodie"))) Jacket=Part;
            if(Part->GetName()==TEXT("Body") || Model==TEXT("m_med_nrw_body")){
                Part->ComponentTags.AddUnique(FName(TEXT("RTG_UEFN_to_Metahuman_nrw")));
                Part->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
                Part->AddTickPrerequisiteComponent(Pose); Part->SetAnimInstanceClass(Graph); Part->InitAnim(true);
                Bound=Part->GetAnimInstance()!=nullptr;
            }
        }
        if(!Instance && !Bound){return;}
        if(Fabric && Jacket && (Bike || Number==0 || Standing)) Jacket->SetMaterial(0,Fabric);
        UE_LOG(LogTemp,Display,TEXT("SL_DRIVER id=%d cycle=%d tram=%d"),Number,int(Bike),int(TramSeat));
        // A newly allocated driver is hidden until its first distance check.
        Pose->SetComponentTickEnabled(false);
        for(auto* Part:Pieces)if(Part->GetSkeletalMeshAsset())Part->SetComponentTickEnabled(false);
        FTimerHandle Adjust;
        W->GetTimerManager().SetTimer(Adjust,FTimerDelegate::CreateWeakLambda(Guest,[Guest,Pose,Seat,Owner,W,Child,Bound,Active=false,Reduced=false,Fit=Standing,Standing,Range=TramSeat?7950.:Bike?5500.:3250.]()mutable{
            const auto* PC=W->GetFirstPlayerController(); const APawn* Local=PC?PC->GetPawn():nullptr;
            if(!Bound){
                TInlineComponentArray<USkeletalMeshComponent*> Clothing(Guest);
                USkeletalMeshComponent* Body=nullptr;
                int Layers=0;
                for(auto* Part:Clothing)if(Part->GetSkeletalMeshAsset()){
                    if(Part->GetName().StartsWith(TEXT("VisualMesh")))Body=Part;
                    if(Part->GetName().StartsWith(TEXT("Outfit")))++Layers;
                }
                if(!Body || Layers<2)return;
                // The crowd blueprint has its own 90 cm capsule offset. Align
                // the feet with the pose driver both in the seat and on exit.
                const FTransform Offset=Body->GetComponentTransform().GetRelativeTransform(Guest->GetActorTransform());
                Child->SetRelativeTransform(Offset.Inverse());
                // A crowd body has no Kellan retarget graph. Solve the
                // pedals, saddle and hands on its own skeleton. Rebind the
                // clothing too, so a second leader cannot freeze the limbs.
                auto* Idle=FindObject<UAnimSequence>(nullptr,TEXT("/MetaHumanCrowdContent/Animations/AS_MH_Neutral_Stand_Idle_Loop.AS_MH_Neutral_Stand_Idle_Loop"));
                if(!Idle)return;
                Pose->SetSkeletalMeshAsset(Body->GetSkeletalMeshAsset());
                Pose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                Pose->PlayAnimation(Idle,true);
                if(auto* Node=Pose->GetSingleNodeInstance())Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                Pose->ComponentTags.AddUnique(TEXT("SL.NativeDriver"));
                for(auto* Part:Clothing){
                    if(Part==Body || Part->GetName().StartsWith(TEXT("Outfit"))){
                        Part->SetLeaderPoseComponent(Pose,true);
                        Part->AddTickPrerequisiteComponent(Pose);
                    }
                    Part->SetComponentTickEnabled(false);
                }
                Bound=Body->LeaderPoseComponent.Get()==Pose;
                if(!Bound)return;
                UE_LOG(LogTemp,Display,TEXT("SL_DRIVER_LOOK dressed=%d native=1"),Layers);
            }
            const bool Displaced=Owner->ActorHasTag(TEXT("SL.Taken"));
            const FVector Point=Displaced?Pose->GetComponentLocation():Owner->GetActorLocation();
            const double Dist2=Local?FVector::DistSquared2D(Local->GetActorLocation(),Point):MAX_dbl;
            const bool Near=(Displaced || !Owner->IsHidden()) && Dist2<FMath::Square(Range+(Active?200.:0.));
            // Keep the rider, bicycle and newly ejected driver at full cadence
            // nearby. Only thin the pose graph, never a vehicle transform.
            const bool Distant=Near && Active && Fit && !Displaced && Dist2>FMath::Square(Reduced?1650.:2050.);
            if(Distant!=Reduced){
                Reduced=Distant;
                Pose->SetComponentTickInterval(Reduced?.045f:0.f);
            }
            if(Active!=Near){
                Active=Near; Pose->SetComponentTickEnabled(Near);
                TInlineComponentArray<USkeletalMeshComponent*> Parts(Guest);
                for(auto* Part:Parts)if(Part->GetSkeletalMeshAsset() && Part->LeaderPoseComponent.Get()!=Pose)
                    Part->SetComponentTickEnabled(Near);
                // Do not show the reference pose on the activation frame.
                if(Near && !Standing && !Displaced){Fit=false;return;}
            }
            if(Near && !Standing && !Displaced){
                const FVector Hip=Pose->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
                if(Hip.Z>28. && Hip.Z<124.){
                    Pose->SetRelativeLocation(Seat-FRotator(0,-90.,0).RotateVector(Hip)); Fit=true;
                }
            }
            Guest->SetActorHiddenInGame(!Near || (!Fit && !Displaced));
        }),.18f,FTimerManagerTimerParameters{true,true,.025f+.005f*(Pose->GetUniqueID()%31)});
    }
#include "SLStreetRoutes.inl"

    // Road traffic uses one transform per vehicle, with articulated passengers as children.
    void StreetTraffic(ASLFieldState* Field)
    {
        using namespace SLBernStreet;
        UWorld* W=Field->GetWorld();
        auto* Master=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
        if(!Master)return;
        constexpr int Moving=10;
        auto LaneCars=MakeShared<TArray<TWeakObjectPtr<AActor>>>();
        LaneCars->SetNum(Moving);
        const bool Solo=W->GetNetMode()==NM_Standalone;
        auto& Pool=Ride::Session(W);
        const int DistrictStart=Moving+(Solo?int(UE_ARRAY_COUNT(Ride::Bays)):0);
        const int KerbStart=DistrictStart+(Solo?ExtraTraffic:0);
        const int Fleet=KerbStart+Pool.Kerbs.Num();
        Pool.Vehicles.Reserve(Fleet);
        if(Solo)Ride::YardWalls(W);
        FBuilder::FPalette Paints;
        for(int Number=0;Number<Fleet;++Number){
            const bool Parked=Number>=Moving && Number<DistrictStart;
            const auto* Site=Number>=KerbStart?&Pool.Kerbs[Number-KerbStart]:nullptr;
            const int Model=Number>=DistrictStart && !Site?TrafficModel(Number-DistrictStart):Number;
            const bool Bike=Site?!Site->Model.IsValid():Parked?!Ride::Bays[Number-Moving].Asset:Model==2 || Model==3;
            const double Dir=Number%2?-1.:1., Side=2750.-Dir*(Bike?451.:179.);
            auto* Vehicle=W->SpawnActor<AActor>();if(!Vehicle)continue;
            auto* Base=NewObject<USceneComponent>(Vehicle);
            Vehicle->AddInstanceComponent(Base);Vehicle->SetRootComponent(Base);Base->SetMobility(EComponentMobility::Movable);Base->RegisterComponent();
            TArray<USceneComponent*> Wheels;
            if(Bike){
                FBuilder Tube;Tube.Host=Vehicle;Tube.Palette=&Paints;
                const V Hub(-44,0,34),Fork(60,0,34),Crank(0,0,28),Saddle(-18,0,82),Head(34,0,85);
                for(double D:{-4.,4.}){
                    const V Gap(0,D,0);
                    Tube.Rod(Lead,Hub+Gap,Crank,1.1);Tube.Rod(Lead,Hub+Gap,Saddle,1.1);
                    Tube.Rod(Alloy,Fork+Gap,Head,1.45);
                    Tube.Rod(Lead,Head+V(0,0,18),V(29,D*6.,108),1.5);
                    Tube.Rod(Recess,V(29,D*4.,108),V(29,D*7.,108),2.1);
                }
                const int Paint=Site?Site->Coat:Dir>0?Vermilion:RailBlue;
                Tube.Rod(Paint,Crank,Saddle,2.2);Tube.Rod(Paint,Saddle,Head,1.9);Tube.Rod(Paint,Head,Crank,2.55);
                Tube.Rod(Lead,Saddle,V(-20,0,90),1.65); Tube.Rod(Alloy,Head,Head+V(0,0,18),1.3);
                // Tapered saddle, rolled edge, domed rear lamp and bell.
                constexpr double Pads[][4]={{-30,2,87,90},{-26,7.6,86,91},{-21,7,86,90},
                    {-15,3.8,87,89.4},{-9,2.4,87,89.5},{-6,1,87.4,89.}};
                for(int J=1;J<int(UE_ARRAY_COUNT(Pads));++J){
                    auto Pad=[&](const double* Layer,double T){
                        return V(Layer[0],Layer[1]*FMath::Sin(T),FMath::Lerp(Layer[2],Layer[3],.5+.5*FMath::Cos(T)));
                    };
                    for(int K=0;K<8;++K){
                        const double U=K*UE_DOUBLE_PI/4.,H=U+UE_DOUBLE_PI/4.;
                        Tube.Face(Recess,Pad(Pads[J-1],U),Pad(Pads[J],U),Pad(Pads[J],H),Pad(Pads[J-1],H),
                            V(0,FMath::Sin(U+.39),FMath::Cos(U+.39)));
                    }
                }
                Tube.Rod(Alloy,V(31,14,106),V(31,14,111),2.1,14);
                Tube.Rod(Brass,V(31,14,110),V(31,14,112),2.4,14);
                Tube.Rod(Lead,V(37,0,83),V(43,0,83),3.8,10);
                Tube.Rod(Honey,V(42,0,83),V(44,0,83),3.,14);
                // Mudguards, rack stays and a rear reflector fixed to the carrier.
                for(int N=0;N<16;++N){
                    auto Arc=[](const V& Centre,double A){return Centre+V(37.*FMath::Sin(A),0,37.*FMath::Cos(A));};
                    const double A=-1.45+N*.144;
                    Tube.Rod(Lead,Arc(Hub,A),Arc(Hub,A+.144),1.65,5);
                    Tube.Rod(Alloy,Arc(Fork,A+.16),Arc(Fork,A+.304),1.35,5);
                }
                for(double S:{-1.,1.}){
                    Tube.Rod(Alloy,Hub+V(0,6*S,0),V(-67,7*S,75),.91,5);
                    Tube.Rod(Alloy,Hub+V(0,6*S,0),V(-31,7*S,75),.91,5);
                    Tube.Rod(Alloy,V(-71,7*S,75),V(-22,7*S,75),1.,5);
                }
                for(double X:{-70.,-55.,-40.,-25.})Tube.Rod(Lead,V(X,-7,75),V(X,7,75),1.1,5);
                Tube.Rod(Lead,V(-68,0,74),V(-71,0,74),4.2,12);
                Tube.Rod(Vermilion,V(-71,0,74),V(-73,0,74),3.55,16);
                if(Model==3){
                    auto Bag=[](int K,double Scale,double Height){
                        const double T=K*UE_DOUBLE_PI/8.,X=FMath::Cos(T),Y=FMath::Sin(T);
                        return V(-53.+16.*Scale*FMath::Sign(X)*FMath::Sqrt(FMath::Abs(X)),
                            -16.+9.*Scale*FMath::Sign(Y)*FMath::Sqrt(FMath::Abs(Y)),Height);
                    };
                    for(int K=0;K<16;++K){
                        const V N=Bag(K,1.,0)-V(-53,-16,0);
                        Tube.Face(Pine,Bag(K,.76,42),Bag(K+1,.76,42),Bag(K+1,.96,69),Bag(K,.96,69),N);
                        Tube.Face(Lead,Bag(K,1.,68),Bag(K+1,1.,68),Bag(K+1,1.,74),Bag(K,1.,74),N);
                        Tube.Face(Lead,Bag(K,1.,74),Bag(K+1,1.,74),Bag(K+1,.002,75),Bag(K,.002,75),V::UpVector);
                        Tube.Face(Chalk,Bag(K,.85,51),Bag(K+1,.85,51),Bag(K+1,.87,54),Bag(K,.87,54),N);
                    }
                    Tube.Box(Brass,-56,-50,-26,-24,65,69);
                }
                Tube.Rod(Lead,Hub+V(0,5,-4),Crank+V(0,5,-9),.7);Tube.Rod(Lead,Hub+V(0,5,4),Crank+V(0,5,9),.7);
                Tube.Commit(Master,Master,10500.f);
                // Rotate only the wheel and crank assemblies. The pedal solver shares their phase.
                for(int K=0;K<3;++K){
                    auto* Spin=W->SpawnActor<AActor>();if(!Spin)continue;
                    auto* Pivot=NewObject<USceneComponent>(Spin); Spin->AddInstanceComponent(Pivot); Spin->SetRootComponent(Pivot);Pivot->RegisterComponent();
                    FBuilder Rim;Rim.Host=Spin;Rim.Palette=&Paints;
                    for(int J=0;J<32;++J){
                        auto Ring=[](int S,double Radius){const double T=S*UE_DOUBLE_PI/16.;return V(Radius*FMath::Sin(T),0,Radius*FMath::Cos(T));};
                        if(K<2){
                            Rim.Rod(Recess,Ring(J,32),Ring(J+1,32),2.1,5);Rim.Rod(Alloy,Ring(J,30),Ring(J+1,30),.7,4);
                            if(J%2==0)Rim.Rod(Alloy,Ring(J,30),V(0,J%4?2.:-2.,0),.22,3);
                        }else Rim.Rod(Lead,Ring(J,9),Ring(J+1,9),1.,4);
                    }
                    if(K==2)for(double D:{-1.,1.}){
                        Rim.Rod(Alloy,V(0,D*6.,0),V(0,D*8.,-D*16.),1.3);
                        Rim.Rod(Recess,V(0,D*8.,-D*16.),V(0,D*17.,-D*16.),1.8);
                    }
                    Rim.Commit(Master,Master,10500.f); Pivot->AttachToComponent(Base,FAttachmentTransformRules::KeepRelativeTransform);
                    Pivot->SetRelativeLocation(K==0?Hub:K==1?Fork:Crank); Wheels.Add(Pivot);
                }
            }else{
                const TCHAR* Path=Parked?Ride::ModelPath(Number-Moving):
                    Model==4 || Model==7?TEXT("/Game/VehicleVarietyPack/Meshes/SM_SportsCar.SM_SportsCar"):
                    Model==5 || Model==8?TEXT("/Game/VehicleVarietyPack/Meshes/SM_Pickup.SM_Pickup"):
                    Model==1 || Model==6?TEXT("/Game/VehicleVarietyPack/Meshes/SM_SUV.SM_SUV"):TEXT("/Game/VehicleVarietyPack/Meshes/SM_Hatchback.SM_Hatchback");
                auto* Asset=Site?Site->Model.Get():LoadObject<UStaticMesh>(nullptr,Path);if(!Asset){ Vehicle->Destroy();continue; }
                auto* Car=NewObject<UStaticMeshComponent>(Vehicle);Vehicle->AddInstanceComponent(Car);Car->SetupAttachment(Base);
                Car->SetCullDistance(18500.f); Car->SetStaticMesh(Asset);Car->SetCollisionEnabled(ECollisionEnabled::NoCollision);Car->SetRelativeLocation(V(0,0,-Asset->GetBoundingBox().Min.Z)); Car->RegisterComponent();
            }
            if(Parked){Ride::Park(Vehicle,Number-Moving,Wheels);continue;}
            if(Site){Ride::Park(Vehicle,INDEX_NONE,Wheels,Site);continue;}
            if(Number<Moving)(*LaneCars)[Number]=Vehicle;
            ObserveTraffic(Vehicle,Bike?92.:210.,Bike?29.:96.,86.);
            Passenger(W,Vehicle,Bike,Model,false,Number);
            auto* Body=Vehicle->FindComponentByClass<USLStrokeMesh>();
            auto* CarState=Solo?&Ride::Park(Vehicle,INDEX_NONE,Wheels):nullptr;
            if(CarState)CarState->Driver=Body;
            if(Number>=DistrictStart){
                DistrictDrive(W,Vehicle,Number-DistrictStart,Wheels,Body,CarState->LaneTimer);
                continue;
            }
            auto Position=[Side](double D){
                constexpr double Profile[][2]={{-17800,5942},{-16000,5832},{-14000,5708},{-12000,5602},{-10000,5487},{-8500,5404},{-6500,5294},{5200,4665},{7000,4559},{8000,4504},{9000,4438},{10000,4377},{11000,4314},{12000,4267},{13000,4233},{14000,4208}};
                int J=1;while(J<15 && D>Profile[J][0])++J;
                const auto& A=Profile[J-1];const auto& B=Profile[J];
                const double Z=FMath::Lerp(A[1],B[1],(D-A[0])/(B[0]-A[0]));
                return V(-115764.+.963460613*Side+.267850046*D,-21138.-.267850046*Side+.963460613*D,Z+.45);
            };
            constexpr double Begins[Moving]={-5400.,9350.,-290.,7610.,-13100.,-13750.,2300.,-6050.,10000.,1650.};
            const double Cruise=Bike?(Dir>0?482.:330.):(Dir>0?738.:698.);
            Vehicle->SetActorLocationAndRotation(Position(Begins[Number]),FRotator(-3.*Dir,Dir>0?74.46:-105.54,0));
            FTimerHandle Handle;
            const V Size=CarState?CarState->Half:V::ZeroVector;
            const int32 FleetSlot=CarState?Ride::TrafficVehicleIndex(Pool,Vehicle):INDEX_NONE;
            W->GetTimerManager().SetTimer(Handle,FTimerDelegate::CreateWeakLambda(Vehicle,[LaneCars,Vehicle,W,Body,Position,Dir,Cruise,Bike,Number,Wheels,Size,FleetSlot,Origin=Begins[Number],At=Begins[Number],Retry=0.,Speed=Cruise,Travel=0.,Last=W->GetTimeSeconds(),Report=0.]()mutable{
                const double Now=W->GetTimeSeconds();
                const auto* PC=W->GetFirstPlayerController();const APawn* Local=PC?PC->GetPawn():nullptr;
                const bool SoloDrive=W->GetNetMode()==NM_Standalone;
                // Distant bridge traffic keeps its route clock. Wake on the
                // first tick near the player, including after an atlas jump.
                const bool FarTick=SoloDrive && Vehicle->IsHidden() && Local &&
                    FVector::DistSquared2D(Vehicle->GetActorLocation(),Local->GetActorLocation())>FMath::Square(9500.);
                if(FarTick && Now-Last<.20)return;
                const double Dt=FMath::Clamp(Now-Last,0.,FarTick?.30:.10);Last=Now;
                const double End=Dir>0?13400.:-17400.,Start=Dir>0?-17400.:13400.;
                if(!SoloDrive){
                    const auto* Timebase=W->GetGameState(); if(!Timebase)return;
                    Travel=FMath::Max(0.,double(Timebase->GetServerWorldTimeSeconds()))*Cruise;
                    At=Start+Dir*FMath::Fmod((Origin-Start)*Dir+Travel,FMath::Abs(End-Start));
                }
                const V P=Position(At),Tangent=(Position(At+Dir*44.)-Position(At-Dir*44.)).GetSafeNormal();
                const bool Visible=Local && V::DistSquared2D(P,Local->GetActorLocation())<FMath::Square(7950.);
                auto Show=[&](bool On){
                    if(Vehicle->IsHidden()!=On)return;
                    if(!On)Ride::RetireTrafficHull(Vehicle);
                    Vehicle->SetActorHiddenInGame(!On);
                    for(auto* Component:Wheels)Component->GetOwner()->SetActorHiddenInGame(!On);
                };
                if(SoloDrive){
                    const auto& FleetNow=Ride::Session(W);
                    const V Flat=Tangent.GetSafeNormal2D();
                    // The bridge profile only changes in Z. Check both halves
                    // of a stationary footprint using the existing parking grid.
                    auto Room=[&](const V& Centre){
                        if(Local){
                            const V Gap=Local->GetActorLocation()-Centre;
                            const double Pad=Local->ActorHasTag(TEXT("SLMounted"))?320.:85.;
                            if(FMath::Abs(Gap.Z)<235. && FMath::Abs(Gap|Flat)<Size.X+Pad &&
                               FMath::Abs(Gap.X*Flat.Y-Gap.Y*Flat.X)<Size.Y+Pad)return false;
                        }
                        for(const auto& Other:FleetNow.Traffic)
                            if(Other.Unit.Get()!=Vehicle && Ride::Touch(Other,Centre,Flat,Size))return false;
                        return ParkedAhead(W,Centre,Flat,Size.X,Size.Y,1.)>0. &&
                               ParkedAhead(W,Centre,-Flat,Size.X,Size.Y,1.)>0. &&
                               !Ride::WalkerInLane(FleetNow,Centre,Centre,Flat,Flat,Size,0.);
                    };
                    if(Visible && Vehicle->IsHidden()){
                        if(Now<Retry)return;
                        if(!Room(P)){Retry=Now+.15;return;}
                    }
                    Show(Visible);
                    double Free=(End-At)*Dir;
                    const bool EntryClear=Now>=Retry;
                    const bool CheckEntry=EntryClear && (End-At)*Dir<40.;
                    TArray<V,TInlineAllocator<4>> Neighbours;
                    if(!Bike)for(int K=Number%2;K<LaneCars->Num();K+=2){
                        if(K==2 || K==3 || K==Number)continue;
                        const auto* Other=(*LaneCars)[K].Get();
                        if(!Other || Other->ActorHasTag(TEXT("SL.Taken")))continue;
                        const V Point=Other->GetActorLocation();
                        if(CheckEntry)Neighbours.Add(Point);
                        const double Ahead=V::DotProduct(Point-P,Tangent);
                        if(Ahead>0.)Free=FMath::Min(Free,FMath::Max(0.,Ahead-585.));
                    }
                    if(CheckEntry){
                        Retry=Now+.35;
                        const auto* Camera=PC?PC->PlayerCameraManager.Get():nullptr;
                        // Require the entire vehicle behind the actual view
                        // plane or beyond its draw range, even after a long wait.
                        auto Outside=[&](const V& Point){
                            if(!Local || V::DistSquared2D(Point,Local->GetActorLocation())>FMath::Square(8200.))return true;
                            if(!Camera)return false;
                            const V Delta=Point+V(0,0,Size.Z)-Camera->GetCameraLocation();
                            return (Delta|Camera->GetCameraRotation().Vector())< -Size.Size()-40.;
                        };
                        // A spectator at the entrance must not stop the whole
                        // lane. Try the original start first, then clear gaps.
                        if(Outside(P))for(double Offset:{0.,1800.,3600.,5400.,7200.,9000.,10800.}){
                            const double Next=Start+Dir*Offset;
                            const V Entry=Position(Next);
                            if(!Outside(Entry))continue;
                            if(Neighbours.ContainsByPredicate([&](const V& Q){
                                return V::DistSquared2D(Q,Entry)<FMath::Square(1450.);
                            }) || !Room(Entry))continue;
                            Show(false);
                            At=Next;Speed=FMath::Min(Cruise,480.);Retry=0.;Vehicle->SetActorLocation(Entry);return;
                        }
                    }
                    // A car can brake for the player but cannot stop in zero
                    // metres. Keep the hard limit for traffic and scenery.
                    double FootGap=Free;
                    if(const APawn* It=Local; It && !It->ActorHasTag(FName(TEXT("SL.TramPassenger")))){
                        const V Delta=It->GetActorLocation()-P; const double Ahead=V::DotProduct(Tangent,Delta);
                        const double Buffer=It->ActorHasTag(FName(TEXT("SLMounted")))?235.:0.;
                        if(Ahead>0. && FMath::Abs(Delta.Z)<270. && FMath::Abs(Delta.X*Tangent.Y-Delta.Y*Tangent.X)<Buffer+(Bike?85.:158.)){
                            FootGap=FMath::Max(0.,Ahead-Buffer-(Bike?165.:323.));
                            // A physical car can brake only over a finite distance.
                            // Cycles and query-only mounts retain the hard stop.
                            if(!FleetNow.Chaos.IsValid() || Ride::TrafficHullIndex(FleetNow,Vehicle)==INDEX_NONE){
                                if(Bike || Buffer>0.)Free=FMath::Min(Free,FootGap);
                            }
                        }
                    }
                    Free=SLLanes::ParkedAhead(W,P,Flat,Size.X,Size.Y,Free);
                    if(Visible)YieldToWalkers(FleetNow,P,Flat,Size,Free);
                    const double Brake=Bike?203.:345.;
                    const double Wanted=FMath::Min(Cruise,FMath::Sqrt(2.*Brake*FMath::Max(0.,FMath::Min(Free,FootGap))));
                    Speed=FMath::FInterpConstantTo(Speed,Wanted,Dt,Wanted<Speed?Brake:142.);
                    if(Ride::TrafficImpactHold(FleetNow,FleetSlot,Now))Speed=0.;
                    double Step=FMath::Min(Speed*Dt,FMath::Max(0.,Free));
                    if(Visible && Step>.001 && Ride::WalkerInLane(FleetNow,P,Position(At+Dir*Step),Flat,Flat,Size,Dt)){
                        Step=0.;Speed=0.;
                    }
                    At+=Dir*Step;Travel+=Step;
                }else Show(Visible);
                FRotator R=Tangent.Rotation();R.Roll=Bike?1.7*FMath::Sin(Travel/68.):0.;
                Vehicle->SetActorLocationAndRotation(Position(At),R);
                if(Visible && Bike){
                    if(Body)Body->Phase=FMath::Fmod(Travel/68.,2.*UE_DOUBLE_PI);
                    for(int K=0;K<Wheels.Num();++K)Wheels[K]->SetRelativeRotation(FRotator(-FMath::RadiansToDegrees(Travel/(K==2?68.:34.)),0,0));
                }
                if(Now>=Report){Report=Now+16.;UE_LOG(LogTemp,Display,TEXT("SL_TRAFFIC id=%d v=%.1f speed=%.1f wheels=%d"),Number,At,Speed,Wheels.Num());}
            }),1.f/90.f,FTimerManagerTimerParameters{true,true,.04f});
            if(CarState)CarState->LaneTimer=Handle;
        }
        int BikeCount=0;
        for(const auto& Item:Pool.Vehicles)BikeCount+=int(Item.Bike);
        if(Solo)UE_LOG(LogTemp,Display,TEXT("SL_FLEET total=%d moving=%d kerb=%d bikes=%d"),
            Pool.Vehicles.Num(),Moving+ExtraTraffic,Pool.Kerbs.Num(),
            BikeCount);
        Pool.Kerbs.Empty();
    }
    // One lifetime per crowd, shared by its weak timers. Never synchronously
    // reload a gesture on a cue after the last actor stopped playing it.
    struct FResidentMotion
    {
        FStreetWardrobe Wardrobe;
        TArray<TWeakObjectPtr<AActor>> Pedestrians;
        TWeakObjectPtr<AActor> StreetPairs[4];
        TStrongObjectPtr<UAnimSequence> Walk, Idle;
        TSharedPtr<FStreamableHandle> Open, Thumbs;
        TWeakObjectPtr<UAnimSequence> OpenSequence, ThumbSequence;

        // The timers run on the game thread and share one crowd per world.
        // Keep other players out of ground probes without enumerating every
        // runner for every street and neighbourhood resident.
        uint64 QueryFrame=MAX_uint64;
        FCollisionQueryParams GroundParams;
        const FCollisionQueryParams& FloorQuery(UWorld* W){
            if(QueryFrame!=GFrameCounter){
                GroundParams.ClearIgnoredSourceObjects();
                for(TActorIterator<ASLRunner> It(W);It;++It)GroundParams.AddIgnoredActor(*It);
                QueryFrame=GFrameCounter;
            }
            return GroundParams;
        }

        void QueueGestures()
        {
            if(!UAssetManager::IsInitialized()) return;
            auto& Stream=UAssetManager::GetStreamableManager();
            Open=Stream.RequestAsyncLoad(FSoftObjectPath(TEXT("/MetaHumanCrowdContent/Animations/AS_Ta_Da.AS_Ta_Da")));
            Thumbs=Stream.RequestAsyncLoad(FSoftObjectPath(TEXT("/MetaHumanCrowdContent/Animations/AS_Thumbs_Up.AS_Thumbs_Up")));
        }

        UAnimSequence* Gesture(bool OpenArms)
        {
            auto& Sequence=OpenArms?OpenSequence:ThumbSequence;
            auto& Handle=OpenArms?Open:Thumbs;
            if(!Sequence.IsValid() && Handle && Handle->HasLoadCompleted()){
                Sequence=Cast<UAnimSequence>(Handle->GetLoadedAsset());
                if(!Sequence.IsValid()) Handle.Reset();
            }
            return Sequence.Get();
        }
    };

#include "SLRecovery.inl"
#include "SLTownLife.inl"

    // The detached UEFN source faces local +Y. Its owner is still the departing
    // vehicle, so only the gaze uses the owner's current transform.
    void Ride::BalanceDriver(USLStrokeMesh* Mesh,const FVector& Travel,double Age)
    {
        const auto* Asset=Mesh->GetSkeletalMeshAsset();
        if(!Asset || Age<0. || Age>=2.12)return;
        const auto& Ref=Asset->GetRefSkeleton();
        const auto& Source=Mesh->GetComponentSpaceTransforms();
        const int32 N=FMath::Min(Ref.GetNum(),Source.Num());
        auto Joint=[&](const TCHAR* Name){return Ref.FindBoneIndex(FName(Name));};
        const int32 Hip=Joint(TEXT("pelvis"));
        if(Hip<0 || Hip>=N)return;
        const auto& Frame=Mesh->GetComponentTransform();
        const FVector Front(0,1,0),Up=FVector::UpVector,Side=Up^Front;
        const FVector Step=Frame.InverseTransformVector(Travel);
        const double Sign=(Step|Side)>0.?1.:-1.;
        auto Ramp=[Age](double A,double B){return FMath::SmoothStep(A,B,Age);};
        Mesh->SetComponentSpaceTransformsDoubleBuffering(false);
        auto& P=Mesh->GetEditableComponentSpaceTransforms();
        if(&P!=&Source)P=Source;
        auto Turn=[&](int32 I,FQuat Q,double Weight){
            if(I<0 || I>=N || Weight<=0.)return;
            Q=FQuat::Slerp(FQuat::Identity,Q,Weight).GetNormalized();
            const FVector Pivot=P[I].GetLocation();
            for(int32 J=I;J<N;++J){
                if(J!=I && !Ref.BoneIsChildOf(J,I))continue;
                P[J].SetLocation(Pivot+Q.RotateVector(P[J].GetLocation()-Pivot));
                P[J].SetRotation((Q*P[J].GetRotation()).GetNormalized());
            }
        };
        auto Aim=[&](int32 I,int32 J,FVector Goal,double Weight){
            if(I<0 || J<0 || I>=N || J>=N || Weight<=0.)return;
            const FVector Dir=(P[J].GetLocation()-P[I].GetLocation()).GetSafeNormal();
            if(!Dir.IsNearlyZero() && !Goal.IsNearlyZero())
                Turn(I,FQuat::FindBetweenNormals(Dir,Goal.GetSafeNormal()),Weight);
        };
        if(Age<.52){
            const double Body=Ramp(0.,.52);
            const FVector Shift=-Up*(13.*Ramp(0.,.12)*(1.-Ramp(.38,.52)))
                -Side*(Sign*3.*FMath::Sin(2.*UE_DOUBLE_PI*Body));
            for(int32 J=Hip;J<N;++J)
                if(J==Hip || Ref.BoneIsChildOf(J,Hip))P[J].AddToTranslation(Shift);
            // Only the swinging foot advances. Cancel root travel at the
            // planted ankle and solve each knee using its actual limb lengths.
            for(int K=0;K<2;++K){
                const int32 Thigh=Joint(K?TEXT("thigh_r"):TEXT("thigh_l"));
                const int32 Knee=Joint(K?TEXT("calf_r"):TEXT("calf_l"));
                const int32 Foot=Joint(K?TEXT("foot_r"):TEXT("foot_l"));
                if(Thigh<0 || Knee<0 || Foot<0 || Thigh>=N || Knee>=N || Foot>=N)continue;
                const double Phase=(K?1.:-1.)==Sign?Ramp(0.,.26):Ramp(.26,.52);
                const FVector Ankle=P[Foot].GetLocation()-Shift+Step*(Phase-Body)+Up*(11.*FMath::Sin(UE_DOUBLE_PI*Phase));
                const FQuat Sole=P[Foot].GetRotation();
                const FVector Root=P[Thigh].GetLocation();
                const double A=FVector::Dist(Root,P[Knee].GetLocation()),B=FVector::Dist(P[Knee].GetLocation(),P[Foot].GetLocation());
                if(A<1. || B<1.)continue;
                const FVector Axis=(Ankle-Root).GetSafeNormal();
                const double Dist=FMath::Clamp((Ankle-Root).Size(),FMath::Abs(A-B)+.01,A+B-.01);
                const double Along=(A*A-B*B+Dist*Dist)/(2.*Dist);
                const FVector Pole=(Front-Axis*(Front|Axis)).GetSafeNormal();
                const double Weight=Ramp(0.,.035)*(1.-Ramp(.485,.52));
                Aim(Thigh,Knee,Axis*Along+Pole*FMath::Sqrt(FMath::Max(0.,A*A-Along*Along)),Weight);
                Aim(Knee,Foot,Ankle-P[Knee].GetLocation(),Weight);
                Turn(Foot,Sole*P[Foot].GetRotation().Inverse(),1.);
            }
        }
        const double Balance=Ramp(0.,.13)*(1.-Ramp(.4,.90));
        const FVector Car=Frame.InverseTransformPosition(Mesh->GetOwner()->GetActorLocation());
        const double Look=-Sign*FMath::Clamp(FMath::Atan2(FMath::Abs(Car|Side),Car|Front),0.,1.18)
            *Ramp(.12,.47)*(1.-Ramp(1.43,2.12));
        Turn(Joint(TEXT("spine_01")),FQuat(Side,.19)*FQuat(Front,Sign*.12),Balance);
        Turn(Joint(TEXT("spine_02")),FQuat(Up,.28*Look),1.);
        Turn(Joint(TEXT("neck_01")),FQuat(Up,.72*Look)*FQuat(Side,-Balance*.10),1.);
        for(int K=0;K<2 && Balance>0.;++K){
            const double D=K?1.:-1.;
            const bool Outer=D==Sign;
            const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
            Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,
                Front*(Outer?.26:.65)+Side*(D*(Outer?.9:.46))-Up*(Outer?.42:.57),Balance);
            Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),
                Front*(Outer?.59:.73)+Side*(D*(Outer?.62:-.22))+Up*(Outer?.12:.47),Balance);
        }
        Mesh->SetComponentSpaceTransformsDoubleBuffering(true);
    }

    struct FStreetFloor {
        TWeakObjectPtr<UPrimitiveComponent> Surface;
        FVector Point=FVector::ZeroVector;
        double Until=0.;

        bool Project(UWorld* W,FResidentMotion& Motion,FVector& Feet,bool Far){
            const double Now=W->GetTimeSeconds();
            // A distant walker may take a few centimetres on a level static
            // street before the next probe. Never extend a hit across a warp,
            // a moving vehicle, a slope or the edge of a streamed-out cell.
            if(Far && Now<Until && FVector::DistSquared2D(Feet,Point)<64. &&
               FMath::Abs(Feet.Z-Point.Z)<45.){
                auto* Tile=Surface.Get();
                if(Tile && Tile->IsRegistered() && Tile->IsQueryCollisionEnabled()){
                    Feet.Z=Point.Z;return true;
                }
            }
            Until=0.;
            FHitResult Hit;
            const FVector Lift(0,0,170);
            if(!W->LineTraceSingleByChannel(Hit,Feet+Lift,Feet-Lift,ECC_Visibility,Motion.FloorQuery(W)) ||
               Hit.bStartPenetrating || Hit.ImpactNormal.Z<=.78)return false;
            Feet=Hit.ImpactPoint;
            if(Far && Hit.ImpactNormal.Z>.999 && Cast<USLBernMesh>(Hit.GetComponent())){
                Surface=Hit.GetComponent();Point=Feet;Until=Now+.065;
            }
            return true;
        }
    };

    // Time spent giving way is deducted from the route, even after leaving the area.
    struct FFootCourtesy
    {
        double Delay=0., Probe=0., Pace=1., Want=1., KeepSide=0.;
        FVector Last=FVector::ZeroVector, Shift=FVector::ZeroVector, Aim=FVector::ZeroVector;
        bool Valid=false;
        void Advance(double Dt,bool Active){
            if(!Active || Dt<=0. || Dt>.25){
                Valid=false; Probe=KeepSide=0.; Pace=Want=1.; Shift=Aim=FVector::ZeroVector;
                return;
            }
            if(!Valid)return;
            Pace=FMath::FInterpConstantTo(Pace,Want,Dt,Want<Pace?4.4:2.6);
            Delay+=Dt*(1.-Pace);
        }
        void Guide(AActor* A,ASLRunner* Guest,const FResidentMotion& Crowd,double Age,double Dt,
                   double Speed,FVector& Feet,FRotator& Facing,double& Rate){
            if(!Valid){Last=Feet; Valid=true; return;}
            if(Rate<.01 && Shift.IsNearlyZero()){
                Last=Feet; Aim=FVector::ZeroVector; Want=1.; Probe=Age; return;
            }
            const FVector Forward=Facing.Vector(), Right(-Forward.Y,Forward.X,0.);
            auto Free=[&](FVector From,FVector& To){
                return FTownAction::GroundStep(Crowd,A,Guest,From,To,31.);
            };
            if(Age>=Probe){
                Probe=Age+.115;
                FVector Ahead=Feet+Forward*108., Centre=Feet;
                const bool Clear=FTownAction::LaneFree(Crowd,A,Guest,Feet,Feet+Forward*(Speed*1.52),31.);
                if(Clear && Age>=KeepSide && (Shift.IsNearlyZero() || Free(Last,Centre)) && Free(Centre,Ahead)){
                    Aim=FVector::ZeroVector; Want=1.;
                }else{
                    // Keep the chosen side until the route ahead and the return are free.
                    Want=0.;
                    const double First=(Aim|Right)<0.?-1.:1.;
                    for(double Sign:{First,-First}){
                        const FVector Offset=Right*(Sign*90.);
                        FVector Side=Feet+Offset, Pass=Side+Forward*124.;
                        if(!Free(Last,Side) || !Free(Side,Pass))continue;
                        if(!Clear)KeepSide=Age+.46;
                        Aim=Offset; Want=.56; break;
                    }
                    if(Want==0.)Aim=Shift;
                }
            }
            const FVector Step=Shift+(Aim-Shift).GetClampedToMaxSize(97.*Dt);
            FVector Next=Feet+Step;
            const bool SideStep=Want<1. || !Step.IsNearlyZero() || !Shift.IsNearlyZero();
            if(SideStep ? !Free(Last,Next) : !FTownAction::LaneFree(Crowd,A,Guest,Last,Next,31.)){
                Probe=Age;
                Delay+=Pace*Dt; Pace=0.; Want=0.; Rate=0.; Feet=Last; return;
            }
            const FVector Travel=Next-Last;
            Rate=FMath::Clamp(Travel.Size2D()/FMath::Max(.001,Speed*Dt),0.,1.38);
            if(Rate>.16 && !Step.Equals(Shift,.01))Facing=Travel.GetSafeNormal2D().Rotation();
            Shift=Step; Last=Feet=Next;
        }
    };

    // Population on measured paths. Tree batches now belong to streamed survey cells.
    void Residents(ASLFieldState* Field)
    {
        UWorld* W=Field->GetWorld();
        Reader(W); StreetTraffic(Field);
        // The driver rig is already resident. Keep the seated idle, without steering offsets.
        if(W->GetNetMode()==NM_Standalone){
            for(auto& Run:SLBernStreet::TramLines(W).Run)if(Run && Run->Car.IsValid()){
                Passenger(W,Run->Car.Get(),false,(Run->South || Run->Bus)?1:0,true);
                Passenger(W,Run->Car.Get(),false,2,true);
            }
        }
        auto* Type=LoadClass<AActor>(nullptr,TEXT("/MetaHumanCrowdContent/Actor_BPs/BP_MassHighRes.BP_MassHighRes_C"));
        auto* Step=LoadObject<UAnimSequence>(nullptr,TEXT("/MetaHumanCrowdContent/Animations/AS_MH_Neutral_Walk_Loop_F.AS_MH_Neutral_Walk_Loop_F"));
        if (!Type || !Step) { UE_LOG(LogTemp,Warning,TEXT("SL_CITY missing crowd assets")); return; }
        const TCHAR* Looks[]={TEXT("MHI_g0_bbody_1_fface_7_v0"),TEXT("MHI_g10_bbody_5_fface_26_v10"),TEXT("MHI_g0_bbody_9_fface_45_v0"),TEXT("MHI_g3_bbody_4_fface_20_v3")};
        const auto CrowdClips=MakeShared<FResidentMotion>();
        CrowdClips->Walk.Reset(Step);
        CrowdClips->Idle.Reset(LoadObject<UAnimSequence>(nullptr,TEXT("/MetaHumanCrowdContent/Animations/AS_MH_Neutral_Stand_Idle_Loop.AS_MH_Neutral_Stand_Idle_Loop")));
        static const FFootway Walk;
        FRandomStream Session(FMath::Rand());
        const double AlleeStart=Session.FRand()*2., BankStart=Session.FRand()*2.;
        const double GroupRail=Session.FRandRange(-455.f,280.f),GroupSquare=Session.FRandRange(-162.f,200.f);
        UE_LOG(LogTemp,Display,TEXT("SL_RESIDENTS promenade=%.3f river=%.3f group=%.1f"),AlleeStart,BankStart,GroupRail);
        // Shuffle a complete set of nearby residents before reusing a look.
        int32 Order[]={0,1,2,3};
        static_assert(UE_ARRAY_COUNT(Order)==UE_ARRAY_COUNT(Looks));
        UObject* CachedLooks[UE_ARRAY_COUNT(Looks)]={};
        for(int32 Style=0;Style<int32(UE_ARRAY_COUNT(Looks));++Style){
            const FString Path=FString::Printf(TEXT("/MetaHumanCrowdContent/Instances/%s.%s"),Looks[Style],Looks[Style]);
            CachedLooks[Style]=LoadObject<UObject>(nullptr,*Path);
        }
        // Stagger the expensive construction of the high-resolution actors.
        // Retain the assets through GC until the final queued spawn.
        struct FStreetQueue
        {
            FTimerHandle Handle;
            TStrongObjectPtr<UClass> Kind;
            TStrongObjectPtr<UObject> Looks[4];
            int32 Next=0;
            double Started=FPlatformTime::Seconds(), MaxMillis=0.;
        };
        const auto Batch=MakeShared<FStreetQueue>();
        Batch->Kind.Reset(Type);
        for(int32 J=0;J<4;++J) Batch->Looks[J].Reset(CachedLooks[J]);
        const double Epoch=W->GetTimeSeconds();
        W->GetTimerManager().SetTimer(Batch->Handle,FTimerDelegate::CreateWeakLambda(Field,
            [Field,W,Batch,AliveWorld=TWeakObjectPtr<UWorld>(W),Order,Session,AlleeStart,BankStart,GroupRail,GroupSquare,CrowdClips,Epoch]() mutable
        {
            if(!AliveWorld.IsValid()) return;
            if(Batch->Next>=49 || Field->GetWorld()!=W || W->bIsTearingDown){
                if(Batch->Next>=49)
                    UE_LOG(LogTemp,Display,TEXT("SL_CROWD_QUEUE seconds=%.3f max_spawn_ms=%.2f"),
                           FPlatformTime::Seconds()-Batch->Started,Batch->MaxMillis);
                FTimerHandle Finished=Batch->Handle;
                W->GetTimerManager().ClearTimer(Finished);
                return;
            }
            const int32 I=Batch->Next++;
            const double Issued=FPlatformTime::Seconds();
            const int32 Slot=I%4;
            Swap(Order[Slot],Order[Session.RandRange(Slot,3)]);
            const int Style=Order[Slot];
            UObject* Outfit=CrowdClips->Wardrobe.Pick(I,Batch->Looks[Style].Get());
            if (!Outfit) return;
            const bool AtRail=I>=6 && I<=10;
            const bool Palace=I==11 || I==12;
            const bool Social=I==9 || I==10 || I==13 || I==14;
            const bool Bridge=I>=15 && I<19;
            const bool WestEnd=I>=19 && I<21;
            const bool Riverside=I>=21 && I<27;
            const bool Avenue=I>=27 && I<31, Platform=I>=31 && I<35, Hall=I>=35;
            const double StartOffset=(I>=41 || Avenue)?AlleeStart:Riverside?BankStart:Session.FRand()*2.;
            const double Scatter=Session.FRandRange(-.045f,.045f);
            // Opposite walkers share a lap time so nobody catches the person ahead.
            const double Speed=Platform?117.:Hall?123.:Avenue?128.:Riverside?122.:I<4?(I%2?133.:116.):111.+((I*7)%35);
            const bool AtCanopy=I==41 || I==8;
            const FVector Centre=AtCanopy?FVector(-86739,-11380,4223):I>=47?FVector(-115764,-21138,4748):I>=41?FVector(-92240,-34600,3654):Hall?FVector(-90100,-25200,3654):Platform?FVector(-115764,-21138,4090):Avenue?FVector(-107061,1426,3986):Riverside?FVector(-27950,14650,170):Bridge?FVector(49500,-21050,1995):WestEnd?FVector(-11930,-9880,3620):AtRail?FVector(-88845,-20269,4106):Palace?FVector(-57500,-5600,4250):FVector(0,I<4?-10100.:I>=13?-4170.:-2050.,3390);
            auto Road=[W,Speed,I,AtRail,Palace,Social,Bridge,WestEnd,Riverside,Avenue,StartOffset,Scatter,GroupRail,GroupSquare,Platform,Hall,AtCanopy,CrowdClips,Ground=FStreetFloor()](double Time,FVector& Pos,FRotator& Rotation,bool Far=false) mutable
            {
                // Rounded ends keep the torso facing into each turn.
                const double Run=AtCanopy?3600.:I>=47?7160.:I>=41?13600.:I>=39?2250.:Hall?(I>=37?3750.:1200.):Platform?5360.:Avenue?9600.:Riverside?Walk.D[FFootway::Count-1]:Bridge?7860.:WestEnd?4010.:I==7?3320.:AtRail?4790.:Palace?3460.:I>=4?5200.:6420.;
                const double TrailPhase[]={.094,.394,.682,1.109,1.351,1.742};
                const double Phase=2.+StartOffset+Scatter+(Avenue?.12+.5*(I-27):Riverside?TrailPhase[I-21]:.175+I*.327);
                const double U=FMath::Fmod(Phase*Run+Time*Speed,2.*Run);
                const double Forward=U<Run?1.:-1.;
                const double Along=FMath::Min(U,2.*Run-U);
                const double Turn=FMath::Min(Along,Run-Along);
                const double Radius=53.;
                const double Ease=FMath::Clamp(Turn/(Radius*1.570796327),0.,1.);
                const double Angle=Ease*1.570796327;
                const double Offset=Forward*Radius*FMath::Sin(Angle);
                double Dist=Along;
                if(Ease<1.) Dist+=(Along<Run*.5?1.:-1.)*(Radius*1.570796327-Radius*FMath::Cos(Angle)-Turn);
                const double Drift=9.*FMath::Sin(Time*.54+I*3.56);
                double X,Y,Z,Heading;
                if(Platform){
                    const int K=I-31;
                    const double South[]={3790.,2180.,735.,-815.},East[]={3480.,1852.,535.,-1088.};
                    const double L=150.+Dist,D=FMath::Lerp(South[K],East[K],L/6000.)+Offset+Drift;
                    X=-115764.+.963460613*L+.267850046*D;Y=-21138.-.267850046*L+.963460613*D;
                    Z=4090.; Heading=-15.536+FMath::RadiansToDegrees(FMath::Atan2(East[K]-South[K],6000.));
                }else if(I>=47){
                    // Pass either side of the lift towers, outside the stair mouths.
                    const double Side=(I==47?-287.:403.)-Offset+Drift,D=-3790.+Dist;
                    X=-115764.+.963460613*Side+.267850046*D;
                    Y=-21138.-.267850046*Side+.963460613*D;
                    Z=4748.;Heading=74.464;
                }else if(AtCanopy){
                    // Two 36 m walks outside tracks D and A. Leave the tactile guidance strip clear.
                    const double R=Offset+Drift,C=.9963253465,B=.0859652;
                    const double L=1040.+C*(Dist+B*R),D=(I==41?9180.:13230.)-1040.*B+C*(R-B*Dist);
                    X=-92110.+L*.971014+D*.239022;Y=-21346.-L*.239022+D*.971014;
                    Z=4223.;Heading=-18.74216;
                }else if(I>=41){
                    // Each lane stays clear of the ticket machines and the first stair nosing.
                    const double Cross=2910.+(I%3)*201.+Offset+Drift,D=-6420.-Dist;
                    X=-92110.+Cross*.971014+D*.239022;Y=-21346.-Cross*.239022+D*.971014;
                    Z=3654.;Heading=-103.83;
                }else if(Hall){
                    // The new stairs occupy both ends of the lower atrium. Keep through traffic
                    // in the east shopping aisle and cross-traffic in front of the meeting point.
                    double L=2240.+Dist,D=(I==35?-2900.:-3460.)+Offset+Drift;
                    Heading=-13.83;Z=3654.;
                    if(I==37 || I==38){
                        L=(I==37?4090.:4333.)+Offset+Drift;
                        D=-1620.-Dist;Heading=-103.83;
                    }else if(I>=39){
                        L=1880.+Dist;
                        D=(I==39?-5855.:-5150.)+Offset+Drift;
                        Z=3647.+(I==39?450.:881.);
                    }
                    X=-92110.+L*.971014+D*.239022;Y=-21346.-L*.239022+D*.971014;
                }else if(Avenue){
                    const double L=600.+Dist,D=Offset+Drift;
                    X=-105700.-.252*L-.967727237*D; Y=-3800.+.967727237*L-.252*D;
                    Z=4142.-.029*L; Heading=104.596;
                }else if(Riverside){
                    const FVector Tangent=(Walk.Sample(Dist+165.)-Walk.Sample(Dist-165.)).GetSafeNormal2D();
                    const FVector Foot=Walk.Sample(Dist)+FVector(-Tangent.Y,Tangent.X,0.)*(Offset+Drift);
                    X=Foot.X; Y=Foot.Y; Z=Foot.Z;
                    Heading=FMath::RadiansToDegrees(FMath::Atan2(Tangent.Y,Tangent.X));
                }else if(Bridge){
                    // Unit tangent of the 171 m crossing. Keep clear of the curb and the lamp posts.
                    const double L=(I<17?260.:8550.)+Dist;
                    const double D=-195.+.004*L+(I%2?450.:-450.)+(Offset+Drift)*.55;
                    X=41000.+.99503719*L-.09950372*D;
                    Y=-21900.+.09950372*L+.99503719*D;
                    Z=2037.-60.*L/17084.79; Heading=5.94;
                }else if(WestEnd){
                    X=-14030.+Dist; Y=-9880.+(I==19?-136.:139.)+Offset+Drift;
                    Z=3740.-.044*Dist; Heading=0.;
                }else if(I==7){
                    // Cross the road between both signal masts, with both turns on the pavement.
                    const double L=2580.+.08*GroupRail-Offset+Drift,D=690.+Dist;
                    X=-92110.+L*.971014+D*.239022;Y=-21346.-L*.239022+D*.971014;
                    Z=4125.;Heading=76.17;
                }else if(AtRail){
                    const double L=Social?GroupRail+(I==9?3984.:4115.):380.+Dist;
                    const double D=Social?(I==9?3390.:3451.):1030.+Offset+Drift;
                    X=-92110.+L*.971014+D*.239022; Y=-21346.-L*.239022+D*.971014; Z=4125.; Heading=-13.83;
                }else if(Palace){
                    X=-59260.+Dist; Y=-5310.-(X+57500.)*.123+(I==11?0.:700.)+Offset+Drift; Z=4250.; Heading=-7.;
                }else if(Social){
                    X=(I==13?640.:762.)+GroupSquare; Y=I==13?-4045.:-3995.; Z=3415.; Heading=0.;
                }else if(I>=4){
                    X=-2460.+Dist; Y=-2100.-X*.09+Offset+Drift+(I==4?-95.:97.); Z=3390.; Heading=-5.14;
                }else{
                    // Two inner loops pass between the two terraces and the bicycle racks.
                    // Keep the near edge clear even when a pedestrian turns around.
                    X=-4360.+Dist; Y=-9990.-X*.067+(I%2?130.:-130.)+Offset+Drift*.7; Z=3390.; Heading=-3.83;
                }
                const double Yaw=Social?(I%2?23.:203.)+6.*FMath::Sin(Time*.93+I):
                    (Forward<0.?180.:0.)+(1.-Ease)*90.*(Along<Run*.5?Forward:-Forward);
                Rotation=FRotator(0,Heading+Yaw,0);
                Pos=FVector(X,Y,Z);
                if(!Ground.Project(W,*CrowdClips,Pos,Far))return false;
                if(Riverside) Pos.Z+=1.85;
                if(Avenue) Pos.Z+=1.05;
                return true;
            };
            FVector P; FRotator R;
            Road(W->GetTimeSeconds()-Epoch,P,R);
            AActor* Holder=nullptr;
            auto* A=MakeResident(Field,Batch->Kind.Get(),Outfit,FTransform(R,P+FVector(0,0,90)),Holder,*CrowdClips);
            Batch->MaxMillis=FMath::Max(Batch->MaxMillis,1000.*(FPlatformTime::Seconds()-Issued));
            if(!A) return;
            if(Social)CrowdClips->StreetPairs[I<11?I-9:I-11]=A;
            const double Start=W->GetTimeSeconds();
            FTimerHandle Timer;
            FTimerDelegate Move=FTimerDelegate::CreateWeakLambda(A,[A,HolderWeak=TWeakObjectPtr<AActor>(Holder),AliveWorld,CrowdClips,Road,Speed,Start,Epoch,W,I,Centre,Social,StartOffset,Visual=TWeakObjectPtr<USkeletalMeshComponent>(),Ready=false,Reported=false,Gesturing=false,Sleeping=false,RetryFloor=0.,ProbeAt=.3,Height=90.,LastTime=-1.,WalkClock=FTownClock(),Courtesy=FFootCourtesy()]() mutable
            {
                if(!AliveWorld.IsValid() || !HolderWeak.IsValid()) return;
                if(WalkClock.Held(A,W->GetTimeSeconds())) return;
                const double Age=W->GetTimeSeconds()-Epoch-WalkClock.Paused;
                if (!Ready)
                {
                    // Hidden residents can finish an outfit after a long cold load.
                    const double LoadAge=W->GetTimeSeconds()-Start;
                    if(LoadAge<ProbeAt) return;
                    ProbeAt=LoadAge+(LoadAge>3.?.5:.12);
                    TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                    USkeletalMeshComponent* Body=nullptr;
                    int32 Dressed=0;
                    for (auto* M:Parts)
                    {
                        if (!M || !M->GetSkeletalMeshAsset()) continue;
                        if (M->GetName().StartsWith(TEXT("VisualMesh"))) Body=M;
                        if (M->GetName().StartsWith(TEXT("Outfit"))) ++Dressed;
                    }
                    if (!Reported && (Dressed>=2 || LoadAge>5.))
                    {
                        Reported=true;
                        for (auto* M:Parts) UE_LOG(LogTemp,Display,TEXT("SL_CITY %d %s %s"),I,*M->GetName(),*GetNameSafe(M->GetSkeletalMeshAsset()));
                    }
                    if (!Body || Dressed<2) return;
                    if(auto* Sync=A->FindComponentByClass<ULODSyncComponent>()) Sync->MinLOD=FMath::Max(2,Sync->MinLOD);
                    Visual=Body;
                    Height=FMath::Clamp(A->GetActorLocation().Z-Body->GetComponentLocation().Z,0.,120.);
                    Body->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
                    Body->bEnableUpdateRateOptimizations=false;
                    Body->SetComponentTickEnabled(true);
                    UAnimSequence* Clip=Social?CrowdClips->Idle.Get():CrowdClips->Walk.Get();
                    if(!Clip) { HolderWeak->Destroy(); return; }
                    Body->PlayAnimation(Clip,true);
                    if (auto* Node=Body->GetSingleNodeInstance())
                    {
                        Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                        Node->SetPlayRate(Social?(.82f+.05f*(I%4)):float(Speed/142.));
                        Node->SetPosition(Clip->GetPlayLength()*FMath::Fmod(.273f*I+float(StartOffset),1.f),false);
                    }
                    Ready=true;
                    UE_LOG(LogTemp,Display,TEXT("SL_CITY walker=%d dressed=%d height=%.1f"),I,Dressed,Height);
                }
                const auto* PC=W->GetFirstPlayerController();
                const APawn* Local=PC?PC->GetPawn():nullptr;
                auto Suspend=[&](){
                    if(Sleeping)return;
                    Sleeping=true;
                    A->SetActorHiddenInGame(true);
                    TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                    for(auto* Part:Parts)Part->SetComponentTickEnabled(false);
                };
                if(Local && FVector::DistSquared2D(Local->GetActorLocation(),Centre)>FMath::Square(I>=21 && I<27?19700.:11400.))
                {
                    Suspend();RetryFloor=0.;
                    return;
                }
                if(Age<RetryFloor)return;
                auto SocialPose=[&](){
                    // Take turns. Leave a pause after each gesture rather than looping it.
                    // A reaction can pause the two walkers for different
                    // lengths of time. Rejoin their shared conversation
                    // clock only after the other speaker has returned.
                    const auto* Friend=CrowdClips->StreetPairs[(I<11?I-9:I-11)^1].Get();
                    const bool Together=Friend && !Friend->IsHidden() &&
                        !Friend->ActorHasTag(FTownClock::Tag()) &&
                        FVector::DistSquared2D(A->GetActorLocation(),Friend->GetActorLocation())<300.*300.;
                    const double Beat=FMath::Fmod(Age+WalkClock.Paused+(I<11?4.8:1.6),I<11?21.:22.7);
                    const double Cue=I%2?0.:10.;
                    const bool OpenArms=I==10 || I==13;
                    const bool InCue=Together && Beat>=Cue && Beat<Cue+(OpenArms?8.:7.);
                    auto* Gesture=InCue?CrowdClips->Gesture(OpenArms):nullptr;
                    const bool Signalling=Gesture!=nullptr;
                    if(Gesturing!=Signalling || A->IsHidden()){
                        auto* Talker=Visual.Get();
                        auto* Act=Signalling?Gesture:CrowdClips->Idle.Get();
                        if(Talker && Act){
                            Talker->PlayAnimation(Act,!Signalling);
                            if(auto* Node=Talker->GetSingleNodeInstance()){
                                Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                                // Use only the source ranges selected in the matching crowd montages.
                                if(Signalling)Node->SetPosition(float((OpenArms?0.:5.7)+(Beat-Cue)),false);
                                Node->SetPlayRate(Signalling?1.f:.88f);
                            }
                            Gesturing=Signalling;
                        }
                    }
                };
                // Pause the path clock with the feet. Integrate two 0.5 s braking ramps
                // analytically so returning from distance culling never skips a stop.
                const double FrameDt=Age-LastTime;
                auto* Guest=PC?Cast<ASLRunner>(PC->GetPawn()):nullptr;
                const bool NearbyWalker=!Social && LastTime>=0. && !A->IsHidden() && Guest &&
                    W->GetNetMode()==NM_Standalone &&
                    (FVector::DistSquared(A->GetActorLocation(),Guest->GetActorLocation())<2400.*2400. ||
                     !Courtesy.Shift.IsNearlyZero());
                Courtesy.Advance(FrameDt,NearbyWalker);
                double Journey=Age-Courtesy.Delay, Rate=1.;
                double Glance=0.;
                if(I>=35 && I<=40){
                    const double Period=I>=39?23.:31., Hold=I>=39?5.:7., Ramp=.5;
                    const double Clock=Journey+(I-34)*3.37, Phase=FMath::Fmod(Clock,Period);
                    const double Cruise=Period-Hold-2.*Ramp, Leg=Cruise+Ramp;
                    const double Brake=FMath::Clamp(Phase-Cruise,0.,Ramp);
                    const double Resume=FMath::Clamp(Phase-(Period-Ramp),0.,Ramp);
                    Rate=1.-Brake/Ramp+Resume/Ramp;
                    Journey=FMath::FloorToDouble(Clock/Period)*Leg+FMath::Min(Phase,Cruise)
                        +Brake-Brake*Brake/(2.*Ramp)+Resume*Resume/(2.*Ramp);
                    const double Pause=Phase-Cruise-Ramp;
                    const double Look=FMath::SmoothStep(0.,.72,Pause)*(1.-FMath::SmoothStep(Hold-.68,Hold,Pause));
                    Glance=(I%2?1.:-1.)*Look*(47.+15.*FMath::Sin(Pause*1.8+I));
                }
                // Vary both the cadence and the direction of the look. Integrating
                // the two ramps keeps the walker on the same arc after a long frame.
                if(W->GetNetMode()==NM_Standalone && !Social && (I<35 || I==41 || I>=47)){
                    const double Seed=FMath::Fmod(StartOffset*.47+.381966*I,1.);
                    const double Cruise=27.+19.*Seed, Hold=2.9+2.7*FMath::Fmod(Seed*7.,1.), Ramp=.58;
                    const double Cycle=Cruise+Hold+2.*Ramp;
                    const double Clock=Journey+Seed*Cruise, Phase=FMath::Fmod(Clock,Cycle);
                    const double Brake=FMath::Clamp(Phase-Cruise,0.,Ramp);
                    const double Resume=FMath::Clamp(Phase-Cycle+Ramp,0.,Ramp);
                    Rate=1.-Brake/Ramp+Resume/Ramp;
                    Journey=FMath::FloorToDouble(Clock/Cycle)*(Cruise+Ramp)+FMath::Min(Phase,Cruise)
                        +Brake+(Resume*Resume-Brake*Brake)/(2.*Ramp)-Seed*Cruise;
                    const double T=Phase-Cruise-Ramp;
                    const double Weight=FMath::SmoothStep(0.,.64,T)*(1.-FMath::SmoothStep(Hold-.68,Hold,T));
                    Glance=Weight*((I%2?1.:-1.)*(31.+22.*Seed)+7.*FMath::Sin(T*2.4));
                }
                FVector Feet; FRotator Facing;
                const bool Far=Local && !Sleeping && LastTime>=0. && FrameDt<.15 &&
                    FVector::DistSquared2D(Local->GetActorLocation(),A->GetActorLocation())>FMath::Square(3000.);
                if(!Road(Journey,Feet,Facing,Far)) {
                    Courtesy.Valid=false;
                    if(Sleeping || LastTime<0. || FrameDt>.35){
                        Suspend();RetryFloor=Age+.12;
                    }
                    return;
                }
                if(Sleeping){
                    TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                    for(auto* Part:Parts) if(Part->GetSkeletalMeshAsset())Part->SetComponentTickEnabled(true);
                    Sleeping=false;LastTime=-1.;
                }
                if(Social)SocialPose();
                if(NearbyWalker && FrameDt>0. && FrameDt<=.25)
                    Courtesy.Guide(A,Guest,*CrowdClips,Age,FrameDt,Speed,Feet,Facing,Rate);
                if(Rate<.12 && Courtesy.Shift.IsNearlyZero())Facing.Yaw+=Glance;
                if(!Social){
                    const bool Waiting=Rate<(Gesturing?.22:.12);
                    if(auto* M=Visual.Get()){
                        if(Waiting!=Gesturing || A->IsHidden()){
                            auto* Action=Waiting?CrowdClips->Idle.Get():CrowdClips->Walk.Get();
                            if(Action){
                                M->PlayAnimation(Action,true);
                                Gesturing=Waiting;
                                if(auto* Node=M->GetSingleNodeInstance()){
                                    Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                                    Node->SetPosition(float(Action->GetPlayLength()*FMath::Fmod(.273*I+StartOffset,1.)),false);
                                }
                            }
                        }
                        if(auto* Node=M->GetSingleNodeInstance())Node->SetPlayRate(Gesturing?(.85f+.04f*(I%5)):float(Rate*Speed/142.));
                    }
                }
                if(auto* M=Visual.Get(); M && LastTime>=0 && Age-LastTime<.15)
                {
                    static const FName Left(TEXT("foot_l")), Right(TEXT("foot_r"));
                    if(M->DoesSocketExist(Left) && M->DoesSocketExist(Right))
                    {
                        const double Sole=FMath::Min(M->GetSocketLocation(Left).Z,M->GetSocketLocation(Right).Z)-9.;
                        const double Measured=A->GetActorLocation().Z-Sole;
                        if(Measured>10. && Measured<170. && FMath::Abs(Height-Measured)>4.) Height=FMath::FInterpTo(Height,Measured,Age-LastTime,5.);
                    }
                }
                FVector Next=Feet+FVector(0,0,Height+1.);
                if(LastTime>=0 && Age-LastTime<.15){
                    Facing=FMath::RInterpTo(A->GetActorRotation(),Facing,float(Age-LastTime),10.f);
                    Next.Z=FMath::FInterpTo(A->GetActorLocation().Z,Next.Z,Age-LastTime,17.);
                }
                LastTime=Age;
                A->SetActorLocationAndRotation(Next,Facing,false);
                if(A->IsHidden())A->SetActorHiddenInGame(false);
            });
            W->GetTimerManager().SetTimer(Timer,Move,1.f/120.f,FTimerManagerTimerParameters{true,true,.35f});
        }),.045f,FTimerManagerTimerParameters{true,true,.12f});
        CrowdClips->QueueGestures();
        TownLife(Field,Type,CrowdClips,CachedLooks,Session);
    }
}

// Use the same landing for local exploration, authority and the owning client.
static void FinishBernTravel(ASLRunner* P,APlayerController* PC,const FRotator& Facing)
{
    auto* Motor=P->GetCharacterMovement();
    P->StopJumping();
    Motor->StopMovementImmediately();
    if(!P->bSeated){
        Motor->SetMovementMode(MOVE_Walking);
        Motor->bJustTeleported=true;
        Motor->bForceNextFloorCheck=true;
        P->UpdateRiver(.95f);
    }
    if(PC){
        // Only discard rotation accumulated before the camera cut.
        if(PC->IsLocalController()) PC->RotationInput=FRotator::ZeroRotator;
        PC->SetControlRotation(Facing);
        if(PC->PlayerCameraManager)PC->PlayerCameraManager->SetGameCameraCutThisFrame();
    }
}

void ASLRunner::ClientArrive_Implementation(FVector Destination,FRotator Facing)
{
    if(HasAuthority() || !IsLocallyControlled()) return;
    if(!SLRegion::Focus(GetWorld(),Destination)) { ClientNotice_Implementation(TEXT("Ziel wird geladen")); return; }
    SetBase(static_cast<FMovementBaseInterfaceData*>(nullptr));
    SetActorLocationAndRotation(Destination,FRotator(0,Facing.Yaw,0),false,nullptr,ETeleportType::TeleportPhysics);
    FinishBernTravel(this,Cast<APlayerController>(GetController()),Facing);
    bPhone=false;
    bMap=false;
    UE_LOG(LogTemp,Display,TEXT("SL_ARRIVE x=%.0f y=%.0f"),Destination.X,Destination.Y);
}

void ASLFieldState::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    if (!GetWorld() || !GetWorld()->IsGameWorld() || !GetWorld()->GetMapName().EndsWith(TEXT("Bern"))) return;
    const bool bRiverSoil=FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernUfer_V3"));
    UMaterialInterface* GroundFinish=bRiverSoil?Surface(TEXT("M_BernUfer")):nullptr;
    if(!GroundFinish)GroundFinish=Surface(TEXT("M_BernCommons"));
    UMaterialInterface* RoadFinish=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernFahrbahn_V3")))
        RoadFinish=Surface(TEXT("M_BernFahrbahn"));
    UMaterialInterface* Marking=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernMarkierung_V4")))
        Marking=Surface(TEXT("M_BernMarkierung_V4"));
    UMaterialInterface* Sidewalk=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernTrottoir_V4")))
        Sidewalk=Surface(TEXT("M_BernTrottoir_V4"));
    if(!Sidewalk && FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernTrottoir_V3")))
        Sidewalk=Surface(TEXT("M_BernTrottoir"));
    UMaterialInterface* Setts=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernGassen_V5")))
        Setts=Surface(TEXT("M_BernGassen_V5"));
    if(!Setts && FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernGassen_V4")))
        Setts=Surface(TEXT("M_BernGassen_V4"));
    if(!Setts && FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernGassen_V3")))
        Setts=Surface(TEXT("M_BernGassen"));
    UMaterialInterface* Panes=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernFenstertiefe_V4")))
        Panes=Surface(TEXT("M_BernFenstertiefe_V4"));
    if(!Panes && FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernFenstertiefe_V3")))
        Panes=Surface(TEXT("M_BernFenstertiefe"));
    UMaterialInterface* Masonry=nullptr;
    if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer &&
       FPackageName::DoesPackageExist(TEXT("/Game/Seekerland/Materials/M_BernHaustein_V3")))
        Masonry=Surface(TEXT("M_BernHaustein"));
    if(!Masonry)Masonry=Surface(TEXT("M_BernSandstone"));
    bSurveyLoaded = SLWeather::BuildSurvey(this, GroundFinish,
                              Surface(TEXT("M_BernClayRoof")), Masonry, RoadFinish, Marking, Sidewalk, Setts, Panes);
    if (bSurveyLoaded)
    {
        // Standalone has no lobby. Draw the correct HUD even before GameMode's first tick.
        if(GetNetMode()==NM_Standalone)Phase=ESLRound::Explore;
        // Keep bright skies within the cached lighting range without changing camera exposure.
        if(FApp::CanEverRender() && !GIsEditor)
            if(auto* Cache=IConsoleManager::Get().FindConsoleVariable(TEXT("r.EyeAdaptation.CachedLightingPreExposure")))
                Cache->Set(8.f,ECVF_SetByProjectSetting);
        if(FApp::CanEverRender() && GetNetMode()!=NM_DedicatedServer){
            FActorSpawnParameters Spawn;
            Spawn.ObjectFlags|=RF_Transient;
            Spawn.Owner=this;
            if(auto* Look=GetWorld()->SpawnActor<APostProcessVolume>(Spawn)){
                Look->bUnbound=true;
                Look->Priority=-10.f; // authored local volumes can still override it
                Look->BlendWeight=1.f;
                Look->bEnabled=true;
                ASLRunner::ConfigureBernView(Look->Settings);
                Look->Tags.Add(TEXT("SL.BernLook"));
            }
        }
        SLBernStreet::Build(this, Surface(TEXT("M_BernSetts")));
        if (GetNetMode()!=NM_DedicatedServer)
        {
            SetActorHiddenInGame(false);
            // Standalone: initialise after the runner, before the first playable frame.
            if(GetNetMode()==NM_Standalone && !GetWorld()->HasBegunPlay()){
                GetWorld()->OnWorldBeginPlay.AddWeakLambda(this,[this](){ SLLanes::Residents(this); });
            }else{
                FTimerHandle Delay;
                GetWorld()->GetTimerManager().SetTimer(Delay,FTimerDelegate::CreateWeakLambda(this,[this]() {SLLanes::Residents(this);}),.1f,false);
            }
        }
    }
    else UE_LOG(LogTemp, Error, TEXT("SL: missing or invalid Geo/Bern/preview.bin"));
}

void ASLFieldState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASLFieldState, Phase);
    DOREPLIFETIME(ASLFieldState, SecondsLeft);
    DOREPLIFETIME(ASLFieldState, RadiusCm);
    DOREPLIFETIME(ASLFieldState, SecondsToShrink);
}

ASLGameMode::ASLGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;
    DefaultPawnClass = ASLRunner::StaticClass();
    GameStateClass = ASLFieldState::StaticClass();
    HUDClass = ASLHud::StaticClass();
}

void ASLGameMode::FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation)
{
    // Correct old Bern starts without touching the static start actors or the saved map.
    FRotator Heading = StartRotation;
    APawn* Runner = NewPlayer->GetPawn();
    if (Runner && GetWorld()->GetMapName().EndsWith(TEXT("Bern")) &&
        FMath::IsNearlyEqual(double(Heading.Yaw),170.,.02))
    {
        const FVector Spot = Runner->GetActorLocation();
        if (Spot.Equals(FVector(3200,-8400,3480),1.) || Spot.Equals(FVector(3400,-8000,3490),1.))
        {
            Heading.Yaw = -100.;
            Runner->SetActorRotation(Heading);
        }
    }
    // The solo walk starts at the open end of the lane north of the cathedral.
    // Leave the calibrated two-player start transforms untouched.
    if (Runner && GetNetMode() == NM_Standalone && GetWorld()->GetMapName().EndsWith(TEXT("Bern")))
    {
        const FVector Start = Runner->GetActorLocation();
        if (Start.Equals(FVector(3200,-8400,3480),2.) || Start.Equals(FVector(3400,-8000,3490),2.))
        {
            const FRotator West(0.,-176.,0.);
            if (Runner->TeleportTo(FVector(2500,-10000,3505), West)) Heading = West;
        }
    }
    Super::FinishRestartPlayer(NewPlayer,Heading);
    // The controller publishes each frame's pressed keys in its own tick.
    // Read T and map clicks afterwards, including while pawn input is disabled on board.
    if(GetNetMode()==NM_Standalone && NewPlayer->IsLocalPlayerController())
        AddTickPrerequisiteActor(NewPlayer);
}

void ASLGameMode::PreLogin(const FString& Options, const FString& Address,
                          const FUniqueNetIdRepl& Id, FString& Error)
{
    Super::PreLogin(Options,Address,Id,Error);
    const auto* Field = GetGameState<ASLFieldState>();
    if (Error.IsEmpty() && (GetNumPlayers() >= 2 || (Field && Field->Phase != ESLRound::Waiting)))
        Error = TEXT("Dieses Duell ist bereits belegt.");
}

APlayerController* ASLGameMode::Login(UPlayer* NewPlayer, ENetRole RemoteRole, const FString& Portal,
                                      const FString& Options, const FUniqueNetIdRepl& Id, FString& Error)
{
    const auto* Field = GetGameState<ASLFieldState>();
    if (GetNumPlayers() >= 2 || (Field && Field->Phase != ESLRound::Waiting && Field->Phase != ESLRound::Explore))
    {
        Error = TEXT("Dieses Duell ist bereits belegt.");
        return nullptr;
    }
    return Super::Login(NewPlayer,RemoteRole,Portal,Options,Id,Error);
}

void ASLGameMode::Logout(AController* Exiting)
{
    if(Exiting && GetNetMode()==NM_Standalone)RemoveTickPrerequisiteActor(Exiting);
    if (Exiting)
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get(); P && P->GetController() == Exiting) P->Rules.forfeit();
    Super::Logout(Exiting);
}


// Free survey travel in exploration, paid and authority-checked travel during a hunt.
namespace SLPlaces
{
    struct FStop { FVector Ground; double Yaw; const TCHAR* Name; double Pitch=0.; bool bStationFloor=false,bShopFloor=false; };
    static const FStop Stops[]={
        {{2500,-10000,3389},-179.,TEXT("Münstergasse"),-6},
        {{574,-2594,3383},-82.,TEXT("Münsterplattform"),5},
        {{-14200,-9880,3740},1.,TEXT("Altstadt West"),-6},
        {{-57100,-8200,4237},97.4,TEXT("Bundesplatz"),13.3},
        {{-88013,-17978,4158.2},-103.83,TEXT("Bahnhofplatz"),6.3,true},
        {{39800,-22200,2050},5.7,TEXT("Nydegg"),2},
        {{-25400,11300,165.5},-37.23,TEXT("Aare · Münsterblick"),1.8},
        {{3000,155400,546},-63.,TEXT("Aare · Wabern"),-8},
        {{-20400,205200,5504},-37.,TEXT("Wabern"),2},
        {{-39100,18800,222},-35.,TEXT("Aareweg West"),-6},
        {{-7970,-7870,3577.7},-139.,TEXT("Mosesbrunnen"),3},
        {{-8380,-6870,3598.85},-6.82,TEXT("Münsterplatz"),7.5},
        {{-6260,-7860,3522.8},139.,TEXT("Westfassade"),8},
        {{-9340,-8870,3641.15},-2.,TEXT("Brunnenblick"),5},
        {{-22200,11300,140},-90.,TEXT("Aaretreppe"),0},
        {{-22200,8750,21},-28.,TEXT("Aareschwimmen"),-7},
        {{-111293,-17897,4712},134.,TEXT("Schanzenbrücke"),16},
        {{-115223,-18071,4748},-105.52,TEXT("Welle Bern"),7.5},
        {{-88364,-18303,4156},76.17,TEXT("Baldachin"),5.2},
        {{-89585,-12133,4223},14.5,TEXT("Tramperron"),4},
        {{-105417,-4863,4168},102.95,TEXT("Bubenbergdenkmal"),9},
        {{-108081,5345,3886},104.60,TEXT("Widmannbrunnen"),3},
        {{-89941,-24733,3654},-103.83,TEXT("Bahnhofhalle"),10,true},
        {{-118251,-16510,4090},-16.4,TEXT("Perron 1 / 2"),2},
        {{-26100,-15340,3946.1},179.8,TEXT("Zytglogge"),2},
        {{-18200,-15545,3759.45},178.,TEXT("Kramgasse"),2},
        {{-61480,-11100,4204.8},-99.,TEXT("Bärenplatz"),2},
        {{50500,-30900,410},87.,TEXT("Untertorbrücke"),2},
        {{-101370,-38900,6008.35},-123.,TEXT("Grosse Schanze"),13.},
        {{-15472,31479,3000.65},92.,TEXT("Helvetiaplatz"),7.},
        {{-51070,39566,216.09},-43.,TEXT("Marzili"),-11.},
        {{44650,-17850,-103},-62.,TEXT("Mattenenge"),12.},
        {{33050,-23030,2237.65},22.,TEXT("Nydeggasse"),3.},
        {{54430,-11800,-8},-118.,TEXT("Bärenpark"),5.},
        {{-156870,60760,2460.3},-83,TEXT("Eigerplatz"),5},
        {{66733,-46469,6611.68},-104.9,TEXT("Rosengarten"),11.1},
        {{-21950,145210,403.58},-75,TEXT("Dählhölzli"),3},
        {{34800,142390,560.33},-111,TEXT("Eichholz"),-9},
        {{-58508,75281,1928.6},-10,TEXT("Monbijoubrücke"),-3},
        {{-47513,21767,422.6},25.5,TEXT("Dalmazibrücke"),-3},
        {{3905,-19871,3296.1},-69.8,TEXT("Rathausplatz"),11},
        {{-30500,-3430,3965.1},0,TEXT("Casinoplatz"),12},
        {{-149002,29910,2485.8},54,TEXT("Hasler"),2},
        {{15900,-18515,3104.42},-14.4,TEXT("Gerechtigkeitsgasse"),8.},
        {{-85900,12950,4574.25},57.,TEXT("Kleine Schanze"),4.},
        {{-53319,48418,274},-129.,TEXT("Marzilibad"),3.},
        {{31125,-5299,-55.63},56.11,TEXT("Mühlenplatz"),-3.},
        {{59930,-17937,2029.64},109.,TEXT("Bärengraben"),-16.},
        {{-182620,-17670,4435.45},102.5,TEXT("Inselplatz"),9.},
        {{3329,-5842,3411.05},-7.7,TEXT("Mattentreppe"),-15.},
        {{-30300,-22720,3817},-150.,TEXT("Kornhausplatz"),10.},
        {{-157500,63800,2561.53},-20.,TEXT("Eigerplatz Süd"),5.},
        {{-162400,71700,3163.32},-39.,TEXT("Schwarzenburgstr."),5.},
        {{-121540,-8380,4004},26,TEXT("Laupenstrasse"),8},
        {{-116382,-22613,4748},164.46,TEXT("Passage 49/50"),-2},
        {{-13549,12163,167},-28,TEXT("Schwellenmätteli"),-8},
        {{-56300,-35664,3878},-72,TEXT("Waisenhausplatz"),8},
        {{-88473,-23889,3654},76.2,TEXT("Christoffelpassage"),-4},
        {{-13892,-15321,3681},90,TEXT("Einsteinhaus"),6},
        {{-11400,-15520,3632},0,TEXT("Simsonbrunnen"),6},
        {{935,-15720,3411},-4,TEXT("Kreuzgassbrunnen"),5},
        {{22920,4430,123},-102.33,TEXT("Tychsteg"),-5},
        {{13879,-12035,3074},78.29,TEXT("Erlacherhof"),6},
        {{-61770,-14270,4194},3,TEXT("Bärenplatz Ost"),4},
        {{51964,68855,5283.56},28.37,TEXT("Thunplatz"),8},
        {{-161723,54270,2426},-160,TEXT("Depot Eigerplatz"),5},
        {{-119571,-27558,5704},-106.9,TEXT("Obergericht"),19},
        {{47172,69066,5178},52.57,TEXT("Le Pavillon"),12},
        {{-70912,-8505,4230},-84.4,TEXT("Schauplatzgasse"),14},
        {{61095,-14447,2125},105.14,TEXT("Altes Tramdepot"),8},
        {{-161520,49480,2458},-127,TEXT("Hotel City"),11},
        {{-70063,12335,1458.56},-67,TEXT("Marzilibahn"),23},
        {{-29119,-29852,3937.11},-167.73,TEXT("Stadttheater"),18},
        {{-29555,-31422,3989.45},-77.46,TEXT("Kornhausbrücke"),4},
        {{-12556,49228,3032.84},115,TEXT("Kommunikation"),2},
        {{-25439,48511,2797},52,TEXT("Naturmuseum"),7},
        {{35908,-8206,-65.74},-36,TEXT("Wöschhüsi"),3},
        {{56437,-33166,471.63},121.8,TEXT("Felsenburg"),21},
        {{-56700,-5650,4251},0,TEXT("Nationalbank"),14},
        {{-57700,-6400,4236.5},180,TEXT("Kantonalbank"),10},
        {{-166960,21990,2656.25},26,TEXT("WKS"),18},
        {{-110358,-36398,6077.33},-132.7,TEXT("Hochschule 6"),11},
        {{-61400,-13600,4208},14,TEXT("Blumenmarkt"),-4},
        {{-65638,16059,578.135},-131.5,TEXT("Talstation"),0},
        {{-86410,-27820,4029.3},-45,TEXT("Bollwerk"),15},
        {{-113725,-33710,5409.15},-90,TEXT("Bauschacht"),-16},
        {{50400,-31100,410},-119.3,TEXT("Altenberg"),0},
        {{-82865.96,-28976.71,4017.80},166.17,TEXT("Neuengasse"),-9},
        {{-85439.15,-28343.3,3654},-13.83,TEXT("Unterführung"),-3},
        {{-41905,133707,491.3},138,TEXT("Schönausteg"),-3},
        {{-86040,-38260,3818.4},0,TEXT("Aarbergergasse"),16},
        {{-45288,139917,510.96},-91,TEXT("Schönauufer"),-4},
        {{-84330,-37720,3830.85},18.92,TEXT("Passerelle"),12},
        {{-44994,140280,506.38},90,TEXT("Pumpwerk"),-8},
        {{-121339,-42355,6155.46},124,TEXT("UniS"),11},
        {{-25432,29985,3025.31},-100.6,TEXT("Alpines Museum"),6},
        {{-164575.22,118504.68,5007.73},139,TEXT("Weissenbühl"),21},
        {{-168260.15,119105.16,5055},23,TEXT("Perron 2"),7},
        {{-162785,117819,4933.1},143,TEXT("Bahnhofinsel"),7},
        {{-159500,115320,4752.33},142.79,TEXT("Südbahnhofstr."),8},
        {{-56520,70020,253.6},-109,TEXT("Dampfzentrale"),12},
        {{-61600,66300,247.5},11,TEXT("Haupteingang"),10},
        {{-53730,57000,240.15},95,TEXT("Marziliufer"),-5},
        {{43150,135245,492.6},-97,TEXT("Kiesufer"),-7},
        {{-21848,26297,3164.96},169.5,TEXT("Schulwarte"),10},
        {{-55250,67200,276.83},-122,TEXT("Maschinenhalle"),12},
        {{-108455,6105,3869.72},-79.,TEXT("Hirschengraben"),-5.},
        {{-122195.77,67167.60,2059.41},27.27,TEXT("Sulgenau"),0},
        {{-116578.01,109687.15,3027.61},9.59,TEXT("Wander"),2},
        {{-58882.83,67745.04,298.32},-1.,TEXT("Dampf · Garten"),4.},
        {{3500,-7790,3386.3},-174.02,TEXT("Münsterchor"),41.},
        {{-88204.73,-21998.35,3672.62},51.,TEXT("Confiserie"),-3.},
        {{-81997,-67590,3390},-133.,TEXT("Reitschule"),6.},
        {{-83712.22,-24279.89,4068.41},-13.87,TEXT("Schweizerhof"),0.},
        {{-90698.49,113095.24,1913.26},155.51,TEXT("Landoltstrasse 24"),0.},
        {{-45184,-25644,4043.18},-50.68,TEXT("Französische Kirche"),15.},
        {{-105303,-38264,6050.2},-89.,TEXT("Uni Länggasse"),10.},
        {{60660,-1870,3271.9},-166.,TEXT("Muristalden"),-5.},
        {{-34770,122708,1522.5},58.,TEXT("Ka-We-De"),9.},
        {{-62328,-40493,3902.0},-83.,TEXT("PROGR"),12.},
        {{38600,-25100,1577.5},2.29,TEXT("Nydeggkirche"),14.9},
        {{-117003,24020,2922.5},157.46,TEXT("Monbijoustrasse 22"),14.82},
        {{-69352,69910,299.07},-94.,TEXT("Lichtspiel"),12.},
        {{-187431,24702,2793.09},11.56,TEXT("Brunnhof"),0.},
        {{-118335,1772,3687.3},-62,TEXT("BoulderBad"),15},
        {{-41520,78230,1946.8},-1.08,TEXT("Schulhaus Kirchenfeld"),9.66},
        {{-146900,79527,3299.56},32,TEXT("Villa Stucki"),12},
        {{-71489,94040,281.1},-91.95,TEXT("Gaskessel"),11.3},
        {{87050,84188,5460.73},28,TEXT("Petruskirche"),10},
        {{-25069,143222,370.01},-18.05,TEXT("Restaurant Dählhölzli"),6.48},
        {{-63592,43226,223.45},-151.1,TEXT("Gelateria Marzili"),9},
        {{-149485,-31312,4463.4},27.35,TEXT("Wildhainweg 3"),12},
        {{-76063,-35741,3911.93},51.12,TEXT("Ryfflihof"),12.5},
        {{-180617,88649,4553.66},16.5,TEXT("Restaurant Süder"),15},
        {{-41967,205952,7043.9},120,TEXT("Gurtenbahn"),7},
        {{-11328,35290,3075.26},-47.87,TEXT("Restaurant Kirchenfeld"),9.3},
        {{-23504,-43429,-74},111.25,TEXT("Altenbergsteg"),-4},
        {{29561,152818,849.69},-125.62,TEXT("Camping Eichholz"),-1.43},
        {{-37243,200165,6359.15},123.5,TEXT("Wabern BLS"),4.4},
        {{-144746,4146,2793.72},85.48,TEXT("Kocherpark"),0.8},
        {{-36150,196060,5923.45},-153.2,TEXT("Heitere Fahne"),7},
        {{-155918,-43037,6021.51},-55.13,TEXT("Wildhainweg 21"),14},
        {{-11562,33288,3064.69},-63.8,TEXT("Grand Palais"),8},
        {{-146139,1241,2872},80.62,TEXT("Kocherbrunnen"),-10.92},
        {{-149261,-31465,4462},-44.88,TEXT("Wildhainweg 7"),14.5},
        {{-162898,116906,4898.38},-82.57,TEXT("Bahnhoefli"),8},
        {{-67076,-49547,3524},-49.46,TEXT("Kunstmuseum"),11},
        {{-93729,-10488,4229},-103.72,TEXT("Generationenhaus"),11},
        {{44507,-32914,365.79},-33.62,TEXT("Laeuferbrunnen"),1.98},
        {{-158760,49880,2460.27},83,TEXT("Eigerpärkli"),-10},
        {{-92044,13927,3686.14},141.57,TEXT("Dreifaltigkeitskirche"),15},
        {{-116691,110351,3058.15},-177.2,TEXT("Blumenkaffee Wanderer"),6},
        {{-39181,-3300,4194.4},90,TEXT("Bellevue Palace"),10},
        {{8075,5490,84.45},-45.66,TEXT("Kaffeehalle"),11.77},
        {{8175,5050,82.5},-111,TEXT("Zum Zähringer"),9},
        {{-35593,69615,2198.46},-164.26,TEXT("Bundesarchiv"),14.2},
        {{58090,-28080,808.95},162,TEXT("Klösterli"),4.2},
        {{-88553,118134,1902.64},155.51,TEXT("Landolthof"),3.4},
        {{16490,3910,40.9},-48.49,TEXT("Schifflaube"),6.92},
        {{37122,1462,139.11},150.1,TEXT("Kraftwerk Matte"),5},
        {{-192085,-10545,4346.98},65.6,TEXT("Zahnklinik"),10},
        {{31050,-3470,-16.7},143.5,TEXT("Matteschulen"),14.8},
        {{-75152,-15919,4161.06},-103.25,TEXT("Spitalgasse 34"),3.25},
        {{-123559,-48918,6141.87},138.5,TEXT("Falkenplatz"),12.4},
        {{22364,-1955,62.55},-39.69,TEXT("Mattesport"),-0.49},
        {{-23401,-25636,3684.74},-108.51,TEXT("Brunngasse"),9.4},
        {{-13539,69510,2902.1},-100.7,TEXT("Gymnasium"),14.8},
        {{-97917,-1071,4090.24},-13.96,TEXT("Kino Rex"),5},
        {{-10634,-9923,3641.22},87.63,TEXT("Buchhandlung"),7},
        {{-56487,61228,267.99},93.8,TEXT("Dampf Nord"),14.7},
        {{53394,-36319,467.11},-80.22,TEXT("Pêle-Mêle"),8.2},
        {{-116099,-29482,5379.31},163.11,TEXT("Schanzentreppe"),9},
        {{-133767,74730,2138.4},-101.7,TEXT("Schulhaus Sulgenbach"),13.6},
        {{16546,24027,1442.07},74,TEXT("Waldbrunnen"),-9},
        {{-135034,69641,2125.45},-23.7,TEXT("Eigerstrasse"),10.3},
        {{-77406,-22024,4115.7},166.43,TEXT("Von-Werdt-Passage"),4.5},
        {{-32893,-23378,3860.28},-167.75,TEXT("Kornhaus Foyer"),5.},
        {{-70872,-35692,4037.3},-72.05,TEXT("Café Aarbergerhof"),5.},
        {{40046,-9825,-61.3},-53.7,TEXT("Matte-Lade"),11.2},
        {{-17265,199185,5430},123.75,TEXT("Kirchplatz Wabern"),8.},
        {{-142709,124182,4192.67},135.19,TEXT("Tramremise Weissenbühl"),6.},
        {{-91121.98,-30301.75,3654},-103.83,TEXT("Hauptunterführung"),0.,true},
        {{-106272.21,-22090.17,4076.5},159.23,TEXT("Perron 3/4"),0.,true},
        {{-77876.16,-21920.6,4141},166.43,TEXT("Chocolaterie Walder"),-6.,false,true},
        {{-75473.1,-17281.79,4188},-103.25,TEXT("Spitalgasse · Backwaren"),-4.,false,true},
        {{-33846.14,-24875.95,3924},-167.75,TEXT("Kornhaus · Vinoteca"),-5.,false,true},
        {{-34113.98,-23642.70,3924},-77.75,TEXT("Kornhaus · Stadtmodell"),-11.,false,true},
        {{-57550,-17060,4173.1},-47.2,TEXT("Anna-Seiler-Brunnen"),5.},
        {{-40250,-14460,4105.2},-135.9,TEXT("Schützenbrunnen"),5.},
        {{-99643.11,-30352.68,4076.5},-39.53,TEXT("Perron 7/8"),-6.,true},
        {{-99127.49,-28498.02,4076.5},-39.64,TEXT("Perron 5/6"),-6.,true},
        {{-100714.50536,-34206.52367,4077.5},-38.31878,TEXT("Perron 12/13"),-6.,true},
        {{-100122.55676,-32077.27572,4075.5},-38.80408,TEXT("Perron 9/10"),-6.,true},
        {{-13197.99,60559.32,2891.96},75.889,TEXT("Velodach Hallwyl"),-4.},
        {{-15100.41,61120.21,2900.06},-99.768,TEXT("Nationalbibliothek"),5.},
        {{-127900,49100,2175.33},21.5,TEXT("Monbijoupark · Grillplatz"),-5.5},
        {{-129930,46250,2329.53},164.95,TEXT("Monbijoupark · Brunnen"),-6.},
        {{-115360,38200,2613.67},180.,TEXT("Florapark · Gittertor"),3.},
        {{-111050,41250,2809.83},31.29,TEXT("Florapark · Florabrunnen"),5.},
        {{-49000,10050,321.5},-158.4,TEXT("Weihergasse · Hof"),3.},
        {{-50820,9910,349},-90.,TEXT("Jugendherberge · Terrasse"),4.}
    };
    int32 Nearby(const FVector& P)
    {
        double Best=FMath::Square(14500.); int32 Index=-1;
        for(int I=0;I<int(UE_ARRAY_COUNT(Stops));++I)
        {
            const double D=FVector::DistSquared2D(Stops[I].Ground,P);
            if(D<Best){Best=D;Index=I;}
        }
        return Index;
    }
    bool Visit(UWorld* W,APlayerController* PC,ASLRunner* P,int I,const FStop* LocalStart=nullptr,
               TOptional<FVector>* ReadyPlatform=nullptr)
    {
        if(!W || !PC || !P || I<0 || (!LocalStart && I>=int32(UE_ARRAY_COUNT(Stops)))) return false;
        if(LocalStart && (W->GetNetMode()!=NM_Standalone || !PC->IsLocalController()))return false;
        const auto& Stop=LocalStart?*LocalStart:Stops[I];
        const FVector D=Stop.Ground;
        // Only the alternative landings for this one platform share a focus.
        // The 28 m streaming apron covers all candidates. Still trace and
        // check the player, pedestrians and door separately for every one.
        if(!ReadyPlatform || !ReadyPlatform->IsSet() ||
           FVector::DistSquared2D(ReadyPlatform->GetValue(),D)>FMath::Square(250.)){
            if(!SLRegion::Focus(W,D))return false;
            if(ReadyPlatform && SLRegion::GridFor(W))*ReadyPlatform=D;
        }
        FHitResult Hit;
        FCollisionQueryParams Params(NAME_None,false,P);
        const bool Exact=LocalStart || Stop.bShopFloor;
        if(Exact){
            // Probe only the chosen level, even with a roof or another route directly above.
            if(!W->LineTraceSingleByChannel(Hit,D+FVector(0,0,64),D-FVector(0,0,64),ECC_Pawn,Params) ||
               Hit.bStartPenetrating || Hit.ImpactNormal.Z<.87 || FMath::Abs(Hit.ImpactPoint.Z-D.Z)>40.)return false;
            const auto* Shape=P->GetCapsuleComponent();
            if(SLLanes::Ride::DoorCrossing(SLLanes::Ride::Session(W),Hit.ImpactPoint,Hit.ImpactPoint,
                 Shape->GetScaledCapsuleRadius(),Shape->GetScaledCapsuleHalfHeight()))return false;
        }else if(Stop.bStationFloor){
            const auto* Capsule=P->GetCapsuleComponent();
            const FCollisionResponseParams Responses(Capsule->GetCollisionResponseToChannels());
            auto Probe=[&](const FStop& S,FHitResult& H){
                const FVector Target=S.Ground;
                const bool Found=W->LineTraceSingleByChannel(H,Target+FVector(0,0,155),Target-FVector(0,0,185),
                    Capsule->GetCollisionObjectType(),Params,Responses);
                const bool Valid=Found && P->GetCharacterMovement()->IsWalkable(H) && FMath::Abs(H.ImpactPoint.Z-Target.Z)<=24.;
                UE_LOG(LogTemp,Display,TEXT("SL_STATION_FLOOR name=%s expected=%.1f actual=%.1f found=%d ok=%d"),
                    S.Name,Target.Z,Found ? H.ImpactPoint.Z : 0.,int32(Found),int32(Valid));
                return Valid;
            };
#if !UE_BUILD_SHIPPING
            // The station and plaza share one streaming radius. Inspect the second
            // destination without moving the player or charging another trip.
            for(const auto& Other : Stops) if(Other.bStationFloor && &Other != &Stop &&
                FVector::DistSquared2D(Other.Ground,D)<FMath::Square(8000.)){
                FHitResult OtherHit;
                Probe(Other,OtherHit);
            }
#endif
            if(!Probe(Stop,Hit)) return false;
        }else if(!W->LineTraceSingleByChannel(Hit,D+FVector(0,0,155),D-FVector(0,0,185),ECC_Visibility,Params) || Hit.ImpactNormal.Z<.69) return false;
        const FRotator R(0,Stop.Yaw,0);
        // Align the lower hemisphere with the tangent plane, including the crouched capsule.
        const auto* Cap=P->GetCapsuleComponent();
        const double Gap=.5*(UCharacterMovementComponent::MIN_FLOOR_DIST+UCharacterMovementComponent::MAX_FLOOR_DIST);
        const double Slope=Cap->GetScaledCapsuleRadius()*(1./FMath::Min(1.,Hit.ImpactNormal.Z)-1.);
        const double Lift=Cap->GetScaledCapsuleHalfHeight()+Gap+Slope;
        const FVector Landing=Hit.ImpactPoint+FVector(0,0,Lift);
        if(Exact || Stop.bStationFloor){
            const FCollisionResponseParams Responses(Cap->GetCollisionResponseToChannels());
            if(W->OverlapBlockingTestByChannel(Landing,FQuat::Identity,Cap->GetCollisionObjectType(),
                Cap->GetCollisionShape(),Params,Responses)) return false;
        }
        if(!P->TeleportTo(Landing,R) &&
           (Exact || Stop.bStationFloor || !P->TeleportTo(Landing+FVector(0,0,10),R)))return false;
        if(P->bSeated) P->ServerBench(true);
        const FRotator Look(Stop.Pitch,Stop.Yaw,0);
        FinishBernTravel(P,PC,Look);
        if(P->HasAuthority() && !PC->IsLocalController())
        {
            P->SetBase(static_cast<FMovementBaseInterfaceData*>(nullptr));
            P->ForceNetUpdate();
            P->ClientArrive(P->GetActorLocation(),Look);
        }

        P->bPhone=false; P->bMap=false;
        UE_LOG(LogTemp,Display,TEXT("SL_VISIT index=%d ground=%.0f name=%s"),I,Hit.ImpactPoint.Z,Stop.Name);
        return true;
    }
#include "SLWalkGuide.inl"
    // Standalone exploration atlas. Keep travel authority and fares in Act() for network sessions.
    struct FAtlas {
        static constexpr int Rows=8;
        static constexpr int Total=int(UE_ARRAY_COUNT(Stops));
        TWeakObjectPtr<APlayerController> Owner;
        TArray<int> Order;
        int Sort=0,Offset=0,Hovered=INDEX_NONE,TabHit=INDEX_NONE,ArrowHit=0;
        int KeyRow=INDEX_NONE;
        FVector2D LastMouse=FVector2D(-1.,-1.);
        bool CloseHit=false,BusHit=false,WasVisible=false,PinsDirty=true;
        int SharedLine=3,LineHit=INDEX_NONE;
        double RetryUntil=0.,NextProbe=0.;
        int Pending=INDEX_NONE;
        FVector2D Pins[Rows],Anchors[Rows];
        int Visible()const{return FMath::Min(Rows,Order.Num()-Offset);}
        int Pages()const{return (Order.Num()+Rows-1)/Rows;}
        static FVector2D Project(FVector P){
            return FVector2D(46.+(P.X+200100.)*.00156,113.+(P.Y+50100.)*.00156);
        }
        static constexpr int Timetable=3,Footpaths=4;
        static constexpr const TCHAR* Tabs[]={TEXT("Neueste"),TEXT("Nähe"),TEXT("A – Z"),TEXT("ÖV"),TEXT("Wege")};
        static constexpr int TabX=544,TabPitch=83,TabWidth=78;
        bool Transit()const{return Sort==Timetable;}
        bool Walking()const{return Sort==Footpaths;}
        // Each pair faces into the same walk. Keep these IDs outside the network fare table.
        FWalkGuide Guide;
        struct FWalk { FStop Start; const TCHAR* Direction; EWalkPath Path; };
        static inline const FWalk Walks[]={
            {{{3329,-5842,3411.05},-7.7,TEXT("Mattentreppe oben"),-15.},TEXT("Zur Badgasse  ·  183 Stufen abwärts"),EWalkPath::Matte},
            {{{6640,-1133,480.375},172.3,TEXT("Mattentreppe unten"),-6.},TEXT("Zum Münster  ·  183 Stufen aufwärts"),EWalkPath::Matte},
            {{{-15759.05,-16132.04,3731.06},-2.33,TEXT("Kramgasse West"),-4.},TEXT("Unter den Lauben nach Osten"),EWalkPath::Direct},
            {{{-14762.06,-16172.53,3716.30},177.67,TEXT("Kramgasse Ost"),-4.},TEXT("Nach Westen zum Schaukasten"),EWalkPath::Direct},
            {{{14340.86,-17197.92,3191.83},-18.26,TEXT("Gerechtigkeitsgasse West"),-4.},TEXT("Unter den Lauben nach Osten"),EWalkPath::Direct},
            {{{15350.90,-17531.26,3159.59},161.74,TEXT("Gerechtigkeitsgasse Ost"),-4.},TEXT("Nach Westen zum Schaukasten"),EWalkPath::Direct},
            {{{-115537,-18939,4748},164.46,TEXT("Welle · Gleis 3/4"),-18.},TEXT("Zum Perron  ·  38 Stufen abwärts"),EWalkPath::Welle},
            {{{-117714,-18333,4090},-15.54,TEXT("Gleis 3/4"),9.},TEXT("Zur Welle  ·  38 Stufen aufwärts"),EWalkPath::Welle},
            {{{-120358.24,65808.33,2052},83.04,TEXT("Café Sulgenau"),-5.},TEXT("Durch die Tür zum Bus 19"),EWalkPath::Sulgenau},
            {{{-121153.26,67884.96,2056},-113.43,TEXT("Sulgenau · Bus 19"),-5.},TEXT("Am Wartehaus vorbei ins Café"),EWalkPath::Sulgenau},
            {{{-88013,-17978,4158.2},-106.28,TEXT("Bahnhofplatz"),-8.},TEXT("Über das Bollwerk zur Reitschule"),EWalkPath::Reitschule},
            {{{-81997,-67590,3390},10.79,TEXT("Reitschule"),-8.},TEXT("Vom Tor zurück zum Bahnhofplatz"),EWalkPath::Reitschule},
            {{{-88013,-17978,4158.2},-103.26,TEXT("Bahnhofplatz · Haupteingang"),-5.},TEXT("Durch die Halle und über Gleis 3/4 zur Welle"),EWalkPath::Station},
            {{{-115575.11,-18927.84,4748},164.46,TEXT("Welle · Bahnhofweg"),-18.},TEXT("Durch die Unterführung zum Bahnhofplatz"),EWalkPath::Station},
            {{{-120358.24,65808.33,2052},83.04,TEXT("Sulgenau · Cafétheke"),-5.},TEXT("Über das Trottoir zum Blumenladen"),EWalkPath::Shops},
            {{{-120233.87,66826.76,2063},-96.96,TEXT("Sulgenau · Blumenladen"),-5.},TEXT("Durch beide Türen ins Café"),EWalkPath::Shops},
            {{{-89332.91,-27384.82,3654},-13.83,TEXT("Bahnhofhalle · Ost"),-5.},TEXT("Über die Neuengasse durch die Passage"),EWalkPath::Passage},
            {{{-76495,-15710,4164.05},-102.98,TEXT("Spitalgasse 36"),-5.},TEXT("Durch den Glashof zur Bahnhofhalle"),EWalkPath::Passage},
            {{{-77876.16,-21920.6,4141},-13.57,TEXT("Walder · Theke"),-6.},TEXT("Durch die Passage zur Backwarenabteilung"),EWalkPath::Walder},
            {{{-75473.1,-17281.79,4188},76.75,TEXT("Spitalgasse 34 · Laden"),-4.},TEXT("An den Vitrinen vorbei zur Chocolaterie"),EWalkPath::Walder},
            {{{-34113.98,-23642.70,3924},12.25,TEXT("Kornhaus · Stadtmodell"),-7.},TEXT("Über die Terrasse zur Vinoteca"),EWalkPath::Kornhaus},
            {{{-33846.14,-24875.95,3924},12.25,TEXT("Kornhaus · Vinoteca"),-7.},TEXT("Zum Stadtmodell im Forum"),EWalkPath::Kornhaus},
            {{{-99127.49,-28498.02,4076.5},-39.64,TEXT("Perron 5/6"),-6.},TEXT("Durch die Unterführung zu Gleis 7/8  ·  52 Stufen"),EWalkPath::Transfer},
            {{{-99643.11,-30352.68,4076.5},-39.53,TEXT("Perron 7/8"),-6.},TEXT("Durch die Unterführung zu Gleis 5/6  ·  52 Stufen"),EWalkPath::Transfer},
            {{{-57550,-17060,4173.1},6.08,TEXT("Anna-Seiler-Brunnen"),-4.},TEXT("Die Marktgasse hinab zum Schützenbrunnen"),EWalkPath::Markt},
            {{{-40250,-14460,4105.2},-173.99,TEXT("Schützenbrunnen"),-4.},TEXT("Zum Anna-Seiler-Brunnen am Käfigturm"),EWalkPath::Markt},
            {{{-100122.55676,-32077.27572,4075.5},-38.80408,TEXT("Perron 9/10"),-6.},TEXT("Durch die Hauptunterführung zu Gleis 12/13"),EWalkPath::NorthPlatform},
            {{{-100714.50536,-34206.52367,4077.5},-38.31878,TEXT("Perron 12/13"),-6.},TEXT("Durch die Hauptunterführung zu Gleis 9/10"),EWalkPath::NorthPlatform},
            {{{-129930,46250,2329.53},69.94,TEXT("Monbijoupark · Brunnen"),-7.},TEXT("Durch den Park zum Grillplatz"),EWalkPath::Monbijou},
            {{{-127900,49100,2175.33},-130.49,TEXT("Monbijoupark · Grillplatz"),-5.},TEXT("Zurück zum Parkbrunnen"),EWalkPath::Monbijou},
            {{{-13030.73,60941.49,2898.12},-137.199,TEXT("Velodach Hallwyl"),-5.},TEXT("Über den Vorplatz zur Bibliothek"),EWalkPath::Hallwyl},
            {{{-15231.46,60005.28,2985},80.229,TEXT("Nationalbibliothek"),-8.},TEXT("Über die Freitreppe zum Velodach"),EWalkPath::Hallwyl},
            {{{-115360,38200,2613.67},18.435,TEXT("Florapark · Gittertor"),-6.},TEXT("Durch den Park zum Florabrunnen"),EWalkPath::Flora},
            {{{-111050,41250,2809.83},-116.02,TEXT("Florapark · Florabrunnen"),-5.},TEXT("Zum Gittertor im Westen"),EWalkPath::Flora},
            {{{-49000,10050,321.5},-135.83,TEXT("Weihergasse · Hof"),-5.},TEXT("Über die Terrasse zum Vordach"),EWalkPath::Weiher},
            {{{-50820,9620,349},1.364,TEXT("Jugendherberge · Terrasse"),-5.},TEXT("Zurück in den Hof"),EWalkPath::Weiher}
        };
        static_assert(UE_ARRAY_COUNT(Walks)%2==0 && Rows%2==0);
        const FWalk& Walk(int Row)const{return Walks[Offset+Row];}
        const FWalkRoute& RouteFor(int Row)const{
            // Built only on first use. The guide can keep a reference while
            // the atlas is closed, independently of the visible page.
            static const TArray<FWalkRoute> Routes=[](){
                TArray<FWalkRoute> Result;
                Result.Reserve(UE_ARRAY_COUNT(Walks));
                for(int I=0;I<int(UE_ARRAY_COUNT(Walks));++I)
                    Result.Emplace(Walks[I].Start,Walks[I^1].Start,Walks[I].Path);
                return Result;
            }();
            return Routes[Offset+Row];
        }
        int ActiveRow()const{
            if(Pending!=INDEX_NONE)return Order.IndexOfByKey(Pending)-Offset;
            return KeyRow==INDEX_NONE ? Hovered : KeyRow;
        }
        static constexpr const TCHAR* TramStops[]={TEXT("Tramperron"),TEXT("Hirschengraben"),
            TEXT("Kocherpark"),TEXT("Hasler"),TEXT("Eigerplatz"),TEXT("Wander"),TEXT("Sulgenau"),TEXT("Tramremise Weissenbühl")};
        // The neighbourhood viewpoints are across the road from the bus stops.
        // Keep both choices, including when the list is sorted or paged.
        bool HasBusLink(int Place)const{
            return !Transit() && !Walking() && (FCString::Strcmp(Stops[Place].Name,TramStops[5])==0 ||
                                  FCString::Strcmp(Stops[Place].Name,TramStops[6])==0);
        }
        static constexpr int BusX=755,BusWidth=116;
        const SLBernStreet::FTramRun* Line(UWorld* W,int Row) const {
            if(!Transit() || Row<0 || Row>=7 || !W)return nullptr;
            // Bahnhof and Hirschengraben each have two different platforms.
            const int ServiceIndex=Row<2 && SharedLine==5?3:Row>=5?2:(Row<2 && SharedLine==9?0:1);
            auto& Run=SLBernStreet::TramLines(W).Run[ServiceIndex];
            return Run && Run->Car.IsValid()?Run.Get():nullptr;
        }
        FStop Destination(UWorld* W,int Row,double Side=292.,double Shift=0.)const{
            if(Walking())return Walk(Row).Start;
            const FStop& Default=Stops[Order[Offset+Row]];
            auto* Service=Line(W,Row);
            if(!Service)return Default;
            const int Stop=Row<5?Row:Row-5;
            const auto& Frame=Service->Platforms[Stop];
            // At Eigerplatz the shelter bench almost meets a 35 cm capsule 292 cm from track centre.
            if(Row==4)Side=FMath::Min(280.,Side);
            return {Frame.Base+Frame.Along*(63.5+Shift)+Frame.Out*Side,(-Frame.Out).Rotation().Yaw,Service->Name(Stop),-3.};
        }
        bool Go(UWorld* W,APlayerController* PC,ASLRunner* P,int Target){
            const int Row=Order.IndexOfByKey(Target)-Offset;
            if(Row<0 || Row>=Visible())return false;
            if(Walking())return Visit(W,PC,P,Target,&Walk(Row).Start);
            if(Transit() && Row>=0 && Row<7){
                const auto* Service=Line(W,Row);
                if(!Service)return false;
                TOptional<FVector> ReadyPlatform;
                if(Service->Bus){
                    // The deeper tram offsets intersect the shelter bench or rear glass.
                    // Move along the painted pad if a pedestrian occupies its centre.
                    for(double Shift:Service->BusShifts){
                        for(int K=UE_ARRAY_COUNT(Service->BusOffsets)-1;K>=0;--K){
                            const FStop Near=Destination(W,Row,Service->BusOffsets[K],Shift);
                            if(Visit(W,PC,P,Target,&Near,&ReadyPlatform))return true;
                        }
                    }
                    return false;
                }
                for(double Side:{292.,240.,364.,435.}){
                    if(Row==4 && Side>292.)break;
                    const FStop Near=Destination(W,Row,Side);
                    if(Visit(W,PC,P,Target,&Near,&ReadyPlatform))return true;
                }
                return false;
            }
            return Visit(W,PC,P,Target);
        }
        void Filter(int Kind,FVector Where){
            PinsDirty=true;
            Pending=KeyRow=INDEX_NONE;Sort=Kind;Offset=0;Order.Reset(Total);
            if(Walking()){
                for(int I=0;I<int(UE_ARRAY_COUNT(Walks));++I)Order.Add(Total+I);
                return;
            }
            if(Transit()){
                for(const TCHAR* Label:TramStops)
                    for(int I=0;I<Total;++I)if(FCString::Strcmp(Stops[I].Name,Label)==0){Order.Add(I);break;}
                return;
            }
            for(int I=Total-1;I>=0;--I)Order.Add(I);
            if(Sort==1)Order.StableSort([Where](int A,int B){
                return FVector::DistSquared2D(Stops[A].Ground,Where)<FVector::DistSquared2D(Stops[B].Ground,Where);
            });
            if(Sort==2)Order.StableSort([](int A,int B){
                return FCString::Stricmp(Stops[A].Name,Stops[B].Name)<0;
            });
        }
        void Move(int Step){
            PinsDirty=true;
            const int N=Pages();
            Pending=KeyRow=INDEX_NONE;
            if(N>0)Offset=Rows*((Offset/Rows+N+Step)%N);
        }
        void Layout(APlayerController* PC){
            const int N=Visible();
            // Static pins move only on a page or sort change. Platforms can
            // become available after opening the atlas, so keep those live.
            if(PinsDirty || Transit())for(int J=0;J<N;++J){
                const FVector2D Home=Project(Destination(PC->GetWorld(),J).Ground);
                Anchors[J]=Home;
                // Spread only overlapping symbols, keeping a fine leader to each true position.
                for(int K=0;K<=96;++K){
                    const double T=2.39996323*K,R=K==0?0.:27.+8.*FMath::Sqrt(double(K));
                    FVector2D Candidate=Home+FVector2D(R*FMath::Cos(T),R*FMath::Sin(T));
                    Candidate.X=FMath::Clamp(Candidate.X,60.,500.);
                    Candidate.Y=FMath::Clamp(Candidate.Y,89.,567.);
                    bool Free=true;
                    for(int L=0;L<J;++L)if((Pins[L]-Candidate).SizeSquared()<30.*30.){Free=false;break;}
                    Pins[J]=Candidate;
                    if(Free)break;
                }
            }
            PinsDirty=false;
            Hovered=TabHit=LineHit=INDEX_NONE;ArrowHit=0;CloseHit=BusHit=false;
            int32 Width=0,Height=0;float MX=0.f,MY=0.f;
            PC->GetViewportSize(Width,Height);
            if(Width<=0 || Height<=0 || !PC->GetMousePosition(MX,MY))return;
            const FVector2D Mouse(MX,MY);
            if((LastMouse-Mouse).SizeSquared()>1.){LastMouse=Mouse;KeyRow=INDEX_NONE;}
            const float Scale=FMath::Min(Width/1000.f,Height/650.f);
            const double X=(MX-.5*Width)/Scale+500.,Y=(MY-.5*Height)/Scale+325.;
            for(int J=0;J<N;++J){
                const double Top=140.+51.*J;
                if((X>=544. && X<954. && Y>=Top && Y<Top+47.) ||
                    (Pins[J]-FVector2D(X,Y)).SizeSquared()<=14.*14.)Hovered=J;
            }
            if(Hovered!=INDEX_NONE && HasBusLink(Order[Offset+Hovered])){
                const double Top=146.+51.*Hovered;
                BusHit=X>=BusX && X<BusX+BusWidth && Y>=Top && Y<Top+35.;
            }
            for(int K=0;K<int(UE_ARRAY_COUNT(Tabs));++K){
                const int Left=TabX+K*TabPitch;
                if(X>=Left && X<Left+TabWidth && Y>=86. && Y<122.)TabHit=K;
            }
            if(Pages()>1 && Y>=559. && Y<599.)ArrowHit=X>=544. && X<666.?-1:X>=832. && X<954.?1:0;
            if(Transit() && Y>=558. && Y<594.){
                if(X>=698. && X<778.)LineHit=5;
                if(X>=786. && X<866.)LineHit=3;
                if(X>=874. && X<954.)LineHit=9;
            }
            CloseHit=X>=826. && X<954. && Y>=30. && Y<72.;
        }
        void Release(){
            if(auto* PC=Owner.Get()){
                PC->bShowMouseCursor=WasVisible;
                if(!WasVisible)PC->SetInputMode(FInputModeGameOnly());
            }
            Owner.Reset();Pending=KeyRow=Hovered=INDEX_NONE;

        }
        bool Handle(ASLRunner* P,APlayerController* PC,UWorld* W){
            if(!P->bMap || !P->bPhone || !PC->IsLocalController() || W->GetNetMode()!=NM_Standalone){
                if(Owner.IsValid())Release();
                return false;
            }
            if(Owner.Get()!=PC){
                Guide.Stop();
                Release();Owner=PC;WasVisible=PC->bShowMouseCursor;
                FInputModeGameAndUI Mode;
                Mode.SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                PC->SetInputMode(Mode);PC->bShowMouseCursor=true;
                Filter(0,P->GetActorLocation());
                Layout(PC);
                return true;
            }
            Layout(PC);
            const bool Click=PC->WasInputKeyJustPressed(EKeys::LeftMouseButton);
            if(Click)P->AtlasClickFrame=GFrameCounter;
            if((Click && CloseHit) || PC->WasInputKeyJustPressed(EKeys::Escape)){
                P->bPhone=P->bMap=false;Release();return true;
            }
            if(Click && TabHit!=INDEX_NONE){
                Pending=INDEX_NONE;

                Filter(TabHit,P->GetActorLocation());Layout(PC);return true;
            }
            // Keep keyboard/controller travel in the local atlas. LAN uses its
            // own map and server-side fare checks. A stale pointer must not
            // override a keyboard choice while a landing is being retried.
            const auto Press=[PC](const FKey& Key){return PC->WasInputKeyJustPressed(Key);};
            const int TabStep=int(Press(EKeys::Right)||Press(EKeys::Gamepad_DPad_Right))-
                              int(Press(EKeys::Left)||Press(EKeys::Gamepad_DPad_Left));
            if(TabStep){
                constexpr int Count=UE_ARRAY_COUNT(Tabs);
                Filter((Sort+Count+TabStep)%Count,P->GetActorLocation());
                Layout(PC);KeyRow=Visible()?0:INDEX_NONE;return true;
            }
            if(Click && Transit() && LineHit!=INDEX_NONE){
                Pending=INDEX_NONE; SharedLine=LineHit;
                Layout(PC);return true;
            }
            if(Transit() && Press(EKeys::Zero)){
                Pending=INDEX_NONE;SharedLine=SharedLine==3?9:SharedLine==9?5:3;Layout(PC);return true;
            }
            const int PageStep=int(Press(EKeys::PageDown))-int(Press(EKeys::PageUp));
            if(Pages()>1 && PageStep){
                Move(PageStep);Layout(PC);KeyRow=0;return true;
            }
            const int RowStep=int(Press(EKeys::Down)||Press(EKeys::Gamepad_DPad_Down))-
                              int(Press(EKeys::Up)||Press(EKeys::Gamepad_DPad_Up));
            if(RowStep && Visible()){
                const int At=ActiveRow();
                int Next=At==INDEX_NONE ? (RowStep>0 ? 0 : Visible()-1) : At+RowStep;
                Pending=INDEX_NONE;
                if(Next<0 || Next>=Visible()){
                    Move(RowStep);Layout(PC);Next=RowStep>0?0:Visible()-1;
                }
                KeyRow=Next;
                return true;
            }
            const int Turn=Pages()<=1?0:Click?ArrowHit:int(PC->WasInputKeyJustPressed(EKeys::MouseScrollDown))-
                int(PC->WasInputKeyJustPressed(EKeys::MouseScrollUp));
            if(Turn){Pending=INDEX_NONE;Move(Turn);Layout(PC);return true;}
            const double Now=W->GetRealTimeSeconds();
            static const FKey Digits[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,
                                       EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight};
            static_assert(UE_ARRAY_COUNT(Digits)==Rows);
            int Pick=INDEX_NONE;
            if(Press(EKeys::Enter) || Press(EKeys::Gamepad_FaceButton_Bottom))Pick=ActiveRow();
            for(int J=0;J<Visible();++J)if(Press(Digits[J])){Pick=J;break;}
            if(Click && Hovered!=INDEX_NONE){
                KeyRow=INDEX_NONE;
                const int Place=Order[Offset+Hovered];
                if(BusHit){
                    Filter(Timetable,P->GetActorLocation());
                    Layout(PC);
                }
                Pending=Place;RetryUntil=Now+3.;NextProbe=Now;
            }else if(Pick>=0 && Pick<Visible()){
                KeyRow=Pick;Pending=Order[Offset+Pick];RetryUntil=Now+3.;NextProbe=Now;
            }
            if(Pending==INDEX_NONE)return false;
            if(Now>=NextProbe){
                const int Target=Pending;
                if(Go(W,PC,P,Target)){
                    const int Row=Order.IndexOfByKey(Target)-Offset;
                    const auto* Service=Line(W,Row);
                    FString Arrival;
                    if(Walking()){
                        Guide.Start(P,RouteFor(Row),Walk(Row^1).Start.Name);
                        Arrival=Walk(Row).Direction;
                    }else if(Service){
                        const int StopId=Row<5?Row:Row-5;
                        const bool Open=Service->AtDoor() && Service->Here==StopId;
                        Arrival=FString::Printf(TEXT("%d   %s   ·   T  %s"),Service->Number(),Service->Name(StopId),
                            Open?TEXT("Einsteigen"):TEXT("Bei Ankunft einsteigen"));
                    }else Arrival=Stops[Target].Name;
                    Release();P->ClientNotice(Arrival);return true;
                }
                NextProbe=Now+.24;
                if(Now>=RetryUntil){
                    UE_LOG(LogTemp,Warning,TEXT("SL_ATLAS blocked tab=%d page=%d destination=%d"),Sort,1+Offset/Rows,Target);
                    Pending=INDEX_NONE;
                    P->ClientNotice(TEXT("Ziel blockiert · anderen Ort wählen"));
                }
            }
            return true;
        }
    };
    inline FAtlas Atlas;
#include "SLTramRide.inl"
#include "SLMuseumVisit.inl"
#if !UE_BUILD_SHIPPING
#include "SLReitRoute.inl"
#include "SLDriveTrial.inl"
#include "SLChaosTrial.inl"
#include "SLStreetTrial.inl"
#include "SLMeleeTrial.inl"
#include "SLBlastTrial.inl"
#include "SLCabinTrial.inl"
#endif
    void Update(ASLFieldState* Field, UWorld* World)
    {
        auto* PC=World->GetFirstPlayerController();
        auto* Player=PC?Cast<ASLRunner>(PC->GetPawn()):nullptr;
        if(Tram::Trip.Run && (!Player || Tram::Trip.Rider.Get()!=Player || Player->bJoinAddress)){
            Tram::Leave(Tram::Trip,PC,Tram::Trip.Return);
        }
        // Absolute fuses also run on foot, while a menu is open and on public transport.
        if(Player && World->GetNetMode()==NM_Standalone && Field->Phase==ESLRound::Explore &&
           SLLanes::Ride::UpdateBlasts(Player,PC,World)){
            if(Tram::Trip.Run)Tram::Leave(Tram::Trip,PC,Tram::Trip.Return);
            SLLanes::BeginRecovery(Player,PC,World->GetTimeSeconds(),true);
        }
        if(!Player || Player->bJoinAddress){
#if !UE_BUILD_SHIPPING
            Trial.Cancel();
#endif
            Tram::CancelWaiting(World);
            Atlas.Guide.Stop();
            if(Atlas.Owner.IsValid() && Atlas.Owner->GetWorld()==World)Atlas.Release();
            return;
        }
#if !UE_BUILD_SHIPPING
        static const bool ChassisRun=FParse::Param(FCommandLine::Get(),TEXT("SLChaosTrial"));
        static const bool DrivingRun=FParse::Param(FCommandLine::Get(),TEXT("SLDriveTrial"));
        static const bool StreetRun=FParse::Param(FCommandLine::Get(),TEXT("SLStreetTrial"));
        static const bool CabinRun=FParse::Param(FCommandLine::Get(),TEXT("SLCabinTrial"));
        static const bool MeleeRun=FParse::Param(FCommandLine::Get(),TEXT("SLMeleeTrial"));
        static const bool BlastRun=FParse::Param(FCommandLine::Get(),TEXT("SLBlastTrial"));
        if((ChassisRun || DrivingRun || StreetRun || CabinRun || MeleeRun || BlastRun) && World->WorldType==EWorldType::Game && World->GetNetMode()==NM_Standalone &&
           Field->Phase==ESLRound::Explore && World->GetMapName().EndsWith(TEXT("Bern")) && World->GetTimeSeconds()>(CabinRun?3.5:5.)){
            if(ChassisRun)ChaosTrial(World);
            else if(DrivingRun)DriveTrial(Player,PC,World);
            else if(StreetRun)StreetTrial(Player,PC,World);
            else if(MeleeRun)MeleeTrial(Player,PC,World);
            else if(BlastRun)BlastTrial(Player,PC,World);
            else CabinTrial(Player,PC,World);
        }
        static const bool ReitRun=FParse::Param(FCommandLine::Get(),TEXT("SLReitTest")) ||
            FParse::Param(FCommandLine::Get(),TEXT("SLReitWalkOnly")) ||
            FParse::Param(FCommandLine::Get(),TEXT("SLReitschule"));
        if(ReitRun && World->WorldType==EWorldType::Game && World->GetNetMode()==NM_Standalone &&
           Field->Phase==ESLRound::Explore && World->GetMapName().EndsWith(TEXT("Bern"))){
            if(Trial.Tick(Player,PC,World)){
                SLLanes::Ride::Nearest(SLLanes::Ride::Session(World),World,Player);
                return;
            }
        }else Trial.Cancel();
#endif
        if(World->GetNetMode()==NM_Standalone && Field->Phase==ESLRound::Explore){
            if(SLLanes::RecoverAtHospital(Player,PC,World)){
                Tram::CancelWaiting(World);
                Atlas.Guide.Stop();
                if(Atlas.Owner.IsValid())Atlas.Release();
                return;
            }
            Museum::Look(Player,PC,World);
            if(Tram::Update(Player,PC,World) || SLLanes::Ride::Update(Player,PC,World)){
                Atlas.Guide.Stop();
                if(Atlas.Owner.IsValid())Atlas.Release();
                if(Player->bMap){
                    Player->bPhone=Player->bMap=false;
                    Player->ClientNotice(TEXT("Vor der Schnellreise aussteigen"));
                }
                return;
            }
            if(Atlas.Handle(Player,PC,World))return;
            Atlas.Guide.Update(Player);
        }
        const FVector Pos=Player->GetActorLocation();
        if(Pos.X< -199800. || Pos.X>99600. || Pos.Y<SLBernStreet::FBuilder::NorthLimit(Pos.X) || Pos.Y>249600. || Pos.Z< -2000.)
        {
            const int SafeStop=Pos.Y>180000.?8:Pos.Y>105000.?7:0;
            if(!Visit(World,PC,Player,SafeStop) && SafeStop!=0) Visit(World,PC,Player,0);
            Player->ClientNotice(TEXT("Kartenrand · zurück am Einstieg"));
            return;
        }
        if(Player->bPhone)return;
        if(PC->WasInputKeyJustPressed(EKeys::E) && FVector::Dist2D(Pos,FVector(1350,-4570,3439))<268.) Player->ClientNotice(TEXT("Kaffee am Münster   ·   Merci!"));
    }
}

void ASLGameMode::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* Field = GetGameState<ASLFieldState>();
    if (!Field || !Field->bSurveyLoaded || GetNetMode()!=NM_Standalone)
    {
        auto& Atlas=SLPlaces::Atlas;
#if !UE_BUILD_SHIPPING
        if(SLPlaces::Trial.Owner.IsValid() && SLPlaces::Trial.Owner->GetWorld()==GetWorld())SLPlaces::Trial.Cancel();
#endif
        if(Atlas.Owner.IsValid() && Atlas.Owner->GetWorld()==GetWorld())Atlas.Release();
        if(!Field || !Field->bSurveyLoaded)return;
    }
    if (GetNetMode() == NM_Standalone)
    {
        Field->Phase = ESLRound::Explore;
        SLPlaces::Update(Field,GetWorld());
        return;
    }
    if (Field->Phase == ESLRound::Waiting)
    {
        Roster.Reset();
        for (auto It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            auto* PC = It->Get();
            auto* Runner = PC ? Cast<ASLRunner>(PC->GetPawn()) : nullptr;
            if (Runner && Runner->bReady) Roster.Add(Runner);
        }
        if (Roster.Num() != 2) return;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get()) P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        for(int I=0;I<2;++I) if(auto* P=Roster[I].Get())
            if(auto* PC=Cast<APlayerController>(P->GetController())) SLPlaces::Visit(GetWorld(),PC,P,I==0?0:3);
        Epoch = GetWorld()->GetRealTimeSeconds();
        NextSignal=0.;
        UE_LOG(LogTemp,Display,TEXT("SL_DUEL hunting participants=%d"),Roster.Num());
        Field->Phase = ESLRound::Hunting;
    }
    if (Field->Phase == ESLRound::Hunting) Advance(GetWorld()->GetRealTimeSeconds()-Epoch);
}

void ASLGameMode::Advance(double Elapsed)
{
    auto* Field = GetGameState<ASLFieldState>();
    if (!Field || Field->Phase != ESLRound::Hunting) return;
    const double Now = FMath::Clamp(Elapsed,0.0,seeker::Limit);
    Field->SecondsLeft = FMath::CeilToInt32(seeker::Limit-Now);
    Field->SecondsToShrink = FMath::Max(0, FMath::CeilToInt32(60.0-Now));
    // Regional test only. The national wall requires a validated transit graph.
    const double U = FMath::Clamp((Now-60.0)/(seeker::Limit-60.0),0.0,1.0);
    Field->RadiusCm = FMath::RoundToInt32(331000.0 - U*329800.0);
    Investigate(Now);
    ASLRunner* Last = nullptr;
    int32 Survivors = 0;
    for (const auto& Ref : Roster)
    {
        if (ASLRunner* P = Ref.Get())
        {
            if (!P->GetController()) P->Rules.forfeit();
            const FVector At=P->GetActorLocation();
            if(At.X< -199800. || At.X>99600. || At.Y<SLBernStreet::FBuilder::NorthLimit(At.X) || At.Y>249600. || At.Z< -2000.)
            {
                FVector Back=At; Back.X=FMath::Clamp(Back.X,-199200.,99000.); Back.Y=FMath::Clamp(Back.Y,SLBernStreet::FBuilder::NorthLimit(Back.X)+600.,249000.);
                if(At.Z>= -2000.) { P->GetCharacterMovement()->StopMovementImmediately(); P->SetActorLocation(Back,false,nullptr,ETeleportType::TeleportPhysics); }
                else if(auto* PC=Cast<APlayerController>(P->GetController())) SLPlaces::Visit(GetWorld(),PC,P,0);
            }
            const double D = FVector::Dist2D(P->GetActorLocation(), ASLFieldState::Centre());
            P->Rules.wall(Now, D > Field->RadiusCm);
            P->Sync(Now);
            if (P->Rules.alive()) { Last = P; ++Survivors; }
        }
    }
    const auto Outcome = seeker::result(Now,Survivors);
    if (Outcome != seeker::Result::Running)
    {
        Field->Phase = Last && Outcome == seeker::Result::Winner ? ESLRound::Finished : ESLRound::Draw;
        if (Field->Phase == ESLRound::Finished) Last->Pocket.bWon = true;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get()) P->GetCharacterMovement()->DisableMovement();
        return;
    }
    if (Now >= NextSignal)
    {
        NextSignal = Now + 1;
        for (const auto& Ref : Roster)
            if (ASLRunner* P = Ref.Get(); P && P->Rules.live(Now))
            {
                const FVector Pos = P->GetActorLocation();
                for (const auto& Other : Roster)
                    if (Other.IsValid() && Other.Get()!=P && Other->Rules.alive())
                        Other->ClientPing(FVector2D(Pos.X*.01,Pos.Y*.01),
                            Field->GetServerWorldTimeSeconds() + FMath::Min(1.5, P->Rules.liveUntil - Now));
            }
    }
}

void ASLGameMode::Signal(ASLRunner* Sender, const FString& Body, const TArray<uint8>& Image)
{
    for (const auto& Ref : Roster)
        if (ASLRunner* P = Ref.Get(); P && P != Sender && P->Rules.alive())
            P->ClientClue(Body,Image);
}

void ASLGameMode::Act(ASLRunner* Sender, int32 Action)
{
    auto* Field = GetGameState<ASLFieldState>();
    if (!Sender || !Field || Field->Phase != ESLRound::Hunting ||
        !Roster.ContainsByPredicate([Sender](const auto& Ref){ return Ref.Get()==Sender; })) return;
    const double Now = GetWorld()->GetRealTimeSeconds()-Epoch;
    Advance(Now);
    if (Field->Phase != ESLRound::Hunting || !Sender->Rules.active(Now)) return;
    if(Action>=100 && Action<109)
    {
        const int I=Action-100;
        if(Sender->bSeated){Sender->ClientNotice(TEXT("Zum Reisen aufstehen"));return;}
        const auto& Dest=SLPlaces::Stops[I];
        if(Now<20. || Now-Sender->LastTravel<75.) {Sender->ClientNotice(TEXT("Fahrt noch gesperrt"));return;}
        if(Sender->Rules.cash<10) {Sender->ClientNotice(TEXT("Billett kostet CHF 10"));return;}
        if(FVector::Dist2D(Dest.Ground,ASLFieldState::Centre())+500.>=Field->RadiusCm || FVector::Dist2D(Dest.Ground,Sender->GetActorLocation())<5000.)
        {Sender->ClientNotice(TEXT("Ziel zu nah oder ausserhalb der Zone"));return;}
        auto* PC=Cast<APlayerController>(Sender->GetController());
        if(!PC || !SLPlaces::Visit(GetWorld(),PC,Sender,I)) {Sender->ClientNotice(TEXT("Keine Fahrt möglich"));return;}
        Sender->Rules.cash-=10; Sender->LastTravel=Now; Sender->Sync(Now);
        Sender->ClientNotice(FString::Printf(TEXT("%s   ·   − CHF 10"),Dest.Name));
        UE_LOG(LogTemp,Display,TEXT("SL_TRIP destination=%d balance=%d"),I+1,Sender->Rules.cash);
        return;
    }
    if(Action==-3)
    {
        if(Now<20. || Now<Sender->NextBearing) {Sender->ClientNotice(TEXT("Peilung noch gesperrt"));return;}
        if(Sender->Rules.cash<25){Sender->ClientNotice(TEXT("Peilung kostet CHF 25"));return;}
        for(const auto& Ref:Roster) if(auto* Target=Ref.Get();Target && Target!=Sender && Target->Rules.alive())
        {
            const FVector D=Target->GetActorLocation()-Sender->GetActorLocation();
            const TCHAR* Sector[]={TEXT("N"),TEXT("NO"),TEXT("O"),TEXT("SO"),TEXT("S"),TEXT("SW"),TEXT("W"),TEXT("NW")};
            Sender->Rules.cash-=25; Sender->NextBearing=Now+60.; Sender->Sync(Now);
            const FString SignalText=FString::Printf(TEXT("Peilung   %s   ·   ca. %d m"),Sector[seeker::compass8(D.Rotation().Yaw)],25*FMath::RoundToInt32(D.Size2D()/2500.));
            Sender->ClientClue(SignalText,TArray<uint8>()); Sender->ClientNotice(SignalText);
            Target->ClientNotice(TEXT("Deine Richtung wurde gepeilt"));
            UE_LOG(LogTemp,Display,TEXT("SL_BEARING balance=%d"),Sender->Rules.cash);
            return;
        }
        return;
    }
    if (Action == -1)
    {
        const FVector Eye = Sender->GetPawnViewLocation();
        const FVector Facing = Sender->GetControlRotation().Vector();
        FHitResult Hit;
        const FCollisionQueryParams Params(NAME_None, true, Sender);
        if (!GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye+Facing*700.0, ECC_Visibility, Params)) return;
        if (Hit.GetActor() && !Cast<ASLRunner>(Hit.GetActor()))
        {
            if (auto* Resident = Hit.GetActor()->FindComponentByClass<USLWitness>())
                Mistake(Sender, Resident, Now);
            return;
        }
        auto* Other = Cast<ASLRunner>(Hit.GetActor());
        if (!Other || !Roster.ContainsByPredicate([Other](const auto& Ref){ return Ref.Get()==Other; })) return;
        const FVector Delta = Other->GetActorLocation() - Sender->GetActorLocation();
        const double Dot = FVector::DotProduct(Delta.GetSafeNormal2D(),Facing.GetSafeNormal2D());
        if (seeker::tag(Sender->Rules, Other->Rules, Now, Delta.Size2D()*.01,
                        FMath::Abs(Delta.Z)*.01, FMath::Clamp(Dot,-1.0,1.0),true))
            Advance(Now);
        return;
    }
    if (!seeker::supported(Action) || Now < Sender->Rules.publishAt || Now < Sender->Rules.ready[Action]) return;
    if (!Roster.ContainsByPredicate([Sender](const auto& Ref) {
            auto* Recipient = Ref.Get();
            return Recipient && Recipient != Sender && Recipient->GetController() && Recipient->Rules.alive();
        })) return;
    TArray<uint8> Frame;
    FString Clue;
    const FVector Position = Sender->GetActorLocation();
    if (Position.X< -199800 || Position.X>99600 || Position.Y<SLBernStreet::FBuilder::NorthLimit(Position.X) || Position.Y>249600) return;
    switch (Action)
    {
    case 0:
        if (!Sender->TakeSelfie(Frame))
        {
            Sender->ClientNotice(TEXT("Kein brauchbares Foto. Keine Gutschrift."));
            return;
        }
        Clue = TEXT("Selfie aus dem Duell");
        break;
    case 1: Clue = TEXT("Aktueller Kanton  ·  Bern"); break; // Entire regional fixture lies in BE.
    case 2:
    case 39:
        Clue = SwissPosition(Position);
        break;
    case 5:
    {
        const int32 E = seeker::grid20(2601001.0 + Position.X * .01);
        const int32 N = seeker::grid20(1199499.0 - Position.Y * .01);
        Clue = FString::Printf(TEXT("20-m-Feld ab E %d / N %d"), E, N);
        break;
    }
    case 12: Clue=FString::Printf(TEXT("LV95 Ost   %d"),FMath::RoundToInt32(2601001.+Position.X*.01));break;
    case 13: Clue=FString::Printf(TEXT("LV95 Nord   %d"),FMath::RoundToInt32(1199499.-Position.Y*.01));break;
    case 18: Clue=FString::Printf(TEXT("%d m vom Zonenrand"),FMath::RoundToInt32(FMath::Abs(FVector::Dist2D(Position,ASLFieldState::Centre())-Field->RadiusCm)*.01));break;
    case 28:
    {
        const FVector Delta = Position - ASLFieldState::Centre();
        const TCHAR* Dirs[] = {TEXT("N"), TEXT("NO"), TEXT("O"), TEXT("SO"),
                               TEXT("S"), TEXT("SW"), TEXT("W"), TEXT("NW")};
        const TCHAR* Sector = Delta.Size2D() < 100.0 ? TEXT("Mitte") : Dirs[seeker::compass8(Delta.Rotation().Yaw)];
        const TCHAR* Look = Dirs[seeker::compass8(Sender->GetControlRotation().GetNormalized().Yaw)];
        Clue = FString::Printf(TEXT("Sektor %s   ·   Blick nach %s"), Sector, Look);
        break;
    }
    case 34:
        Clue = FString::Printf(TEXT("%d m bis zur Zonenmitte"),
            FMath::RoundToInt32(FVector::Dist2D(Position, ASLFieldState::Centre()) * .01));
        break;
    default: return;
    }
    const int32 Reward = Sender->Rules.publish(Action, Now, !Clue.IsEmpty());
    if (Reward > 0)
    {
        if (Action == 2 || Action == 39) NextSignal = Now;
        UE_LOG(LogTemp,Display,TEXT("SL_CONTRACT id=%d reward=%d balance=%d"),Action,Reward,Sender->Rules.cash);
        Signal(Sender,Clue,Frame);
        Sender->Sync(Now);
        Sender->ClientNotice(FString::Printf(TEXT("Hinweis geteilt   + CHF %d"),Reward));
    }
}

void ASLGameMode::Mistake(ASLRunner* Sender, USLWitness* Victim, double Now)
{
    if (Victim->Role != ESLWitnessRole::Civilian || Victim->bRemoved || Now < Sender->Rules.tagAt) return;
    auto* Civilian = Victim->GetOwner();
    const FVector Delta = Civilian->GetActorLocation() - Sender->GetActorLocation();
    if (Delta.Size2D()>550 || FMath::Abs(Delta.Z)>300) return;
    Sender->Rules.tagAt = Now + 1.25;
    Sender->ClientNotice(TEXT("Verwechslung mit einer Zivilperson"));
    FSLIncident Case;
    Case.Subject = Sender;
    // All characters in this fixture share an outfit category. Only direct
    // police witnesses with continuous visual contact can make an arrest.
    Case.Evidence.begin(Now,1);
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        auto* Witness = It->FindComponentByClass<USLWitness>();
        if (!Witness || Witness==Victim) continue;
        double Range, Dot, VictimRange, VictimDot;
        if (!Witness->See(Sender, Range, Dot) || !Witness->See(Civilian, VictimRange, VictimDot)) continue;
        const auto Role = Witness->Role == ESLWitnessRole::Camera ? seeker::Observer::Camera :
            Witness->Role == ESLWitnessRole::Police ? seeker::Observer::Police : seeker::Observer::Civilian;
        if (Case.Evidence.observe(Now,Witness->GetUniqueID(),Role,FMath::Max(Range,VictimRange),
                                  FMath::Min(Dot,VictimDot),true,Witness->Visibility,Witness->Reliability))
        {
            if (Role == seeker::Observer::Police) Case.DirectOfficers.Add(Witness);
            Witness->OnObservedIncident(Sender->GetActorLocation());
        }
    }
    Victim->bRemoved = true;
    Civilian->SetActorEnableCollision(false);
    Civilian->SetActorHiddenInGame(true);
    Civilian->SetLifeSpan(.25f);
    if (Case.Evidence.stage(Now)!=seeker::Stage::None) Incidents.Add(MoveTemp(Case));
}

void ASLGameMode::Investigate(double Now)
{
    for (int32 I = Incidents.Num()-1; I>=0; --I)
    {
        FSLIncident& Case = Incidents[I];
        ASLRunner* Subject = Case.Subject.Get();
        if (!Subject || !Subject->Rules.alive() || Case.Evidence.stage(Now)==seeker::Stage::Expired)
        {
            Incidents.RemoveAtSwap(I);
            continue;
        }
        for (int32 J=Case.DirectOfficers.Num()-1; J>=0; --J)
        {
            USLWitness* Officer = Case.DirectOfficers[J].Get();
            double Range, Dot;
            if (!Officer || !Officer->See(Subject, Range, Dot) || Officer->Visibility<.25f ||
                Officer->Reliability<.7f || Range>=23*(.35+.65*Officer->Visibility))
            {
                Case.DirectOfficers.RemoveAtSwap(J);
                continue;
            }
            if (Case.Evidence.police(Now, Officer->GetUniqueID(), 1, Range, Dot, true,
                                     Officer->Visibility,Officer->Reliability))
            {
                Subject->Rules.cause = seeker::Exit::Arrest;
                Subject->ClientNotice(TEXT("Von der Polizei festgenommen"));
                break;
            }
            if (Case.Evidence.stage(Now)==seeker::Stage::Pursuit)
                Officer->OnVisibleSuspect(Subject->GetActorLocation());
        }
    }
}

void ASLHud::PrepareMap()
{
    bTriedMap=true;
    // ImageUtils can decode on a worker once the wrapper is loaded on the
    // game thread. The worker owns its bytes, never the HUD or its world.
    if(!FModuleManager::Get().LoadModule(TEXT("ImageWrapper")))return;
    bLoadingMap=true;
    const FString Folder=FPaths::ProjectContentDir()/TEXT("Geo/Bern");
    const bool Atlas=GetWorld()->GetNetMode()==NM_Standalone;
    const TWeakObjectPtr<ASLHud> Weak(this);
    UE::Tasks::Launch(TEXT("Bern.AtlasImage"),[Weak,Folder,Atlas](){
        const bool Regional=Atlas || FPaths::FileExists(Folder/TEXT("region.bin"));
        const FString Path=Folder/(Regional?TEXT("region.png"):TEXT("field.png"));
        FImage Image;
        const bool Decoded=FImageUtils::LoadImage(*Path,Image);
        AsyncTask(ENamedThreads::GameThread,[Weak,Regional,Decoded,Image=MoveTemp(Image)](){
            ASLHud* Hud=Weak.Get();
            if(!Hud || Hud->IsActorBeingDestroyed() || !Hud->GetWorld() || Hud->GetWorld()->bIsTearingDown)return;
            Hud->bRegionalMap=Regional;
            if(Decoded)Hud->PhoneMap=FImageUtils::CreateTexture2DFromImage(Image);
            Hud->bLoadingMap=false;
        });
    },UE::Tasks::ETaskPriority::BackgroundNormal);
}

void ASLHud::DrawHUD()
{
    Super::DrawHUD();
    const auto* P = PlayerOwner ? Cast<ASLRunner>(PlayerOwner->GetPawn()) : nullptr;
    const auto* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!Field || !P || !Canvas || Canvas->SizeX <= 0 || Canvas->SizeY <= 0) return;
    if(!bTriedMap && (Field->bSurveyLoaded || P->bMap))PrepareMap();
    const float S = FMath::Min(Canvas->SizeX/1000.f, Canvas->SizeY/650.f);
    const float W = Canvas->SizeX/S;
    const FLinearColor Ink(.006f,.014f,.019f,.83f), White(.96f,.95f,.91f), Red(1.f,.17f,.085f);
    const auto Label = [&](const FString& Value,float X,float Y,float Size,FLinearColor Tint)
    { DrawText(Value,Tint,X*S,Y*S,nullptr,Size*S,false); };
    const auto& Bag = P->Pocket;
    const bool Explore = Field->Phase == ESLRound::Explore && Field->bSurveyLoaded;
    const FLinearColor Quiet(.64f,.71f,.73f);
    if(Explore && P->ActorHasTag(TEXT("SLKnockedOut"))){
        if(P->ActorHasTag(TEXT("SLBlastDeath"))){
            const float Left=W*.5f-145.f;
            DrawRect(Ink,Left*S,456*S,290*S,72*S);
            DrawRect(Red,Left*S,456*S,4*S,72*S);
            Label(TEXT("Gestorben"),Left+18,466,1.52f,White);
            Label(TEXT("Rettung zum Inselspital"),Left+19,498,.96f,Quiet);
            return;
        }
        const float X0=W*.5f-129;
        DrawRect(Ink,X0*S,482*S,258*S,56*S);
        DrawRect(Red,X0*S,482*S,4*S,56*S);
        Label(TEXT("K. O.    /    Inselspital"),X0+20,496,1.33f,White);
        return;
    }
    SLLanes::Ride::FBlastWarning Alarm;
    const bool Warning=Explore && GetWorld()->GetNetMode()==NM_Standalone && SLLanes::Ride::BlastWarning(P,Alarm);
    const auto ShowAlarm=[&](){
        if(!Warning)return;
        const float X=W*.5f-146.f;
        const FLinearColor Tint=Alarm.Danger?Red:FLinearColor(.24f,.91f,.72f);
        const float Time=float(Alarm.Seconds/SLLanes::Ride::BlastDelay);
        const int Radius=FMath::RoundToInt(SLLanes::Ride::BlastRadius*.01);
        DrawRect(Ink,X*S,76*S,292*S,66*S);
        DrawRect(Tint,X*S,139*S,292*S*Time,3*S);
        Label(FString::Printf(TEXT("Explosion in %.1f s"),FMath::Max(.1,Alarm.Seconds)),X+14,85,1.19f,Tint);
        const FString Action=Alarm.Inside?TEXT("Enter / L3    Sofort aussteigen!"):
            Alarm.Danger?FString::Printf(TEXT("Wegrennen!    %.1f m / %d m"),Alarm.Metres,Radius):
            FString::Printf(TEXT("%.1f m    Abstand halten"),Alarm.Metres);
        Label(Action,X+14,113,.94f,White);
    };
    // Full-canvas local atlas. The phone below remains the paid multiplayer map.
    if(Explore && P->bMap && P->bPhone && GetWorld()->GetNetMode()==NM_Standalone){
        const auto& Map=SLPlaces::Atlas;
        if(Map.Owner.Get()!=PlayerOwner || Map.Order.IsEmpty())return;
        const int Selection=Map.ActiveRow();
        const float OX=(W-1000.f)*.5f,OY=(Canvas->SizeY/S-650.f)*.5f;
        const FLinearColor Base(.008f,.017f,.021f,1.f),Sea(.016f,.036f,.041f,1.f);
        const FLinearColor Accent(.20f,.91f,.66f,1.f),Pale(.53f,.68f,.69f),Focus(.044f,.115f,.115f);
        auto Panel=[&](float A,float B,float DX,float DY,FLinearColor Color){
            DrawRect(Color,(OX+A)*S,(OY+B)*S,DX*S,DY*S);
        };
        auto Print=[&](const FString& Text,float A,float B,FLinearColor Color,float Scale=1.f){
            Label(Text,OX+A,OY+B,Scale,Color);
        };
        auto Stroke=[&](FVector2D A,FVector2D B,FLinearColor Color,float Size){
            DrawLine((OX+A.X)*S,(OY+A.Y)*S,(OX+B.X)*S,(OY+B.Y)*S,Color,Size*S);
        };
        auto Disc=[&](FVector2D Centre,float Radius,FLinearColor Color){
            for(int D=-int(Radius);D<=int(Radius);D+=2){
                const float Half=FMath::Sqrt(FMath::Max(.01f,Radius*Radius-D*D));
                Panel(Centre.X-Half,Centre.Y+D,2*Half,2.1f,Color);
            }
        };
        DrawRect(FLinearColor(0.f,.006f,.01f,.6f),0,0,Canvas->SizeX,Canvas->SizeY);
        Panel(23,19,954,610,Base);
        Panel(46,44,22,22,Red);Panel(56,48,3,14,White);Panel(50,54,15,3,White);
        Print(TEXT("BERN"),82,39,White,1.77f);
        Print(Map.Walking()?FString::Printf(TEXT("%d Wege   /   Hin und zurück"),Map.Order.Num()/2):
              FString::Printf(TEXT("%d Orte   /   Freies Erkunden"),Map.Total),180,47,Pale,1.02f);
        Print(TEXT("Pfeiltasten   Auswahl    ·    Eingabe   Los"),544,48,Pale,.85f);
        Panel(826,30,128,42,Map.CloseHit?Focus:Sea);
        Print(TEXT("Schliessen   M"),844,44,Map.CloseHit?Accent:White,.96f);
        Panel(46,79,468,502,Sea);
        if(PhoneMap){
            DrawTextureSimple(PhoneMap.Get(),(OX+46)*S,(OY+113)*S,468*S/float(PhoneMap->GetSizeX()),false);
            Panel(46,113,468,468,FLinearColor(.01f,.03f,.04f,.17f));
        }else Print(bLoadingMap?TEXT("Karte lädt …"):TEXT("Kartenbild fehlt"),122,92,Pale,.9f);
        auto Project=[](const FVector& Point){return SLPlaces::FAtlas::Project(Point);};
        using FNorth=SLBernStreet::FBuilder;
        auto Trace=[&](const auto& Route){
            for(int J=1;J<int(UE_ARRAY_COUNT(Route));++J){
                const auto A=Project(Route[J-1]),B=Project(Route[J]);
                if(A.Y>=79. && B.Y>=79. && A.Y<581. && B.Y<581.)Stroke(A,B,Pale,1.3f);
            }
        };
        const FLinearColor LineNine(.98f,.48f,.13f),LineThree(.23f,.83f,.77f),LineBus(.55f,.69f,1.f),LineFive(1.f,.43f,.49f);
        if(Map.Transit()){
            for(const auto& Service:SLBernStreet::TramLines(GetWorld()).Run)if(Service && Service->Car.IsValid()){
                const auto* Rail=Service->Path;
                const FLinearColor Route=Service->Train?LineFive:Service->Bus?LineBus:Service->South?LineThree:LineNine;
                FVector2D Prev=Project(Service->Platforms[0].Base);
                for(int K=1;K<Rail->Points.Num();++K){
                    if(Rail->Dist[K]<=Rail->Station)continue;
                    const auto End=Project(Rail->Dist[K]<=Rail->Hirsch?Rail->Points[K]:Service->Platforms.Last().Base);
                    Stroke(Prev,End,Base,5.3f);Stroke(Prev,End,Route,2.8f);
                    Prev=End;if(Rail->Dist[K]>=Rail->Hirsch)break;
                }
                const auto Now=Project(Service->Car->GetActorLocation());
                Disc(Now,6.5f,Base);Disc(Now,4.f,Route);
            }
        }else if(Map.Walking()){
            // Draw the actual path under the numbered pins, even where its
            // end points had to be spread apart to stay selectable.
            for(int J=0;J<Map.Visible();J+=2){
                const auto& Path=Map.RouteFor(J).Points;
                const bool Chosen=Selection==J || Selection==J+1;
                const FLinearColor Tint=Chosen?Accent:Pale;
                FVector2D Prev=Map.Anchors[J];
                auto Link=[&](FVector2D Next){
                    Stroke(Prev,Next,Base,4.f);Stroke(Prev,Next,Tint,Chosen?2.5f:1.3f);Prev=Next;
                };
                for(int K=1;K<Path.Num();++K)Link(Project(Path[K]));
            }
        }else{
            Trace(FNorth::Neubrueck);Trace(FNorth::Schuetzenmatt);Trace(FNorth::BollwerkNord);
        }
        Panel(46,88,59,20,Base);Print(TEXT("NORD"),54,91,Pale,.85f);
        const auto Here=Project(P->GetActorLocation());
        Disc(Here,7,Base);Disc(Here,5,White);
        const FVector View=FRotator(0,P->GetControlRotation().Yaw,0).Vector();
        Stroke(Here,Here+FVector2D(View.X,View.Y)*15.,White,2.f);
        for(int J=0;J<Map.Visible();++J){
            const auto A=Map.Anchors[J],B=Map.Pins[J];
            if((A-B).SizeSquared()>9.){Stroke(A,B,Base,2.8f);Stroke(A,B,White,1.f);Disc(A,2,White);}
        }
        for(int J=0;J<int(UE_ARRAY_COUNT(Map.Tabs));++J){
            const bool Selected=J==Map.Sort;
            const float Left=Map.TabX+J*Map.TabPitch;
            Panel(Left,86,Map.TabWidth,36,Selected?Accent:Map.TabHit==J?Focus:Sea);
            float TextW=0,TextH=0;GetTextSize(Map.Tabs[J],TextW,TextH,nullptr,1.f);
            const float Size=FMath::Min(1.f,(Map.TabWidth-8.f)/FMath::Max(TextW,1.f));
            Print(Map.Tabs[J],Left+.5f*(Map.TabWidth-TextW*Size),96,Selected?Base:White,Size);
        }
        for(int J=0;J<Map.Visible();++J){
            const int I=Map.Order[Map.Offset+J];
            const auto Stop=Map.Destination(GetWorld(),J);
            const auto* Service=Map.Line(GetWorld(),J);
            const auto Pin=Map.Pins[J];
            const bool Active=Selection==J;
            const bool Paired=Map.Walking() && Selection==(J^1);
            const float Y=140.f+51.f*J;
            Panel(544,Y,410,47,Active?Focus:Sea);
            if(Active || Paired)Panel(544,Y,3,47,Active?Accent:Pale);
            Disc(Pin,14,Paired?Accent:Base);Disc(Pin,11,Active?Accent:White);
            Print(FString::FromInt(J+1),Pin.X-4,Pin.Y-7,Base,.98f);
            Print(FString::FromInt(J+1),560,Y+14,Active?Accent:Pale,1.06f);
            const FString Place=Service?FString::Printf(TEXT("%d    %s"),Service->Number(),Stop.Name):FString(Stop.Name);
            if(Service)Panel(588,Y+6,17,2,Service->Train?LineFive:Service->Bus?LineBus:Service->South?LineThree:LineNine);
            float TW=0,TH=0;
            GetTextSize(Place,TW,TH,nullptr,1.f);
            const bool BusLink=Map.HasBusLink(I);
            Print(Place,590,Y+7,White,FMath::Min(1.12f,(BusLink?155.f:264.f)/FMath::Max(TW,1.f)));
            if(BusLink){
                const bool Hot=Map.BusHit && Map.Hovered==J;
                Panel(Map.BusX,Y+6,Map.BusWidth,35,Hot?LineBus:Base);
                Print(TEXT("Bus 19  >"),Map.BusX+18,Y+14,Hot?Base:LineBus,.97f);
            }
            const int Metres=FMath::RoundToInt32(FVector::Dist2D(P->GetActorLocation(),Stop.Ground)*.01);
            if(Service){
                const int StopId=J<5?J:J-5;
                const bool Arrived=Service->Here==StopId;
                // A platform already behind the car is next served on the
                // return leg. At a terminal show the departure direction.
                const bool Forward=StopId==Service->End()?false:StopId==0?true:
                    (Arrived || Service->Upcoming(StopId))?Service->Outward:!Service->Outward;
                const TCHAR* Terminus=Service->Name(Forward?Service->End():0);
                const FString Detail=Arrived?
                    FString::Printf(TEXT("Nach %s   ·   %s   ·   %d s"),Terminus,
                        Service->AtDoor()?TEXT("Tür offen"):Service->Wait>.85?TEXT("Öffnet"):TEXT("Schliesst"),
                        FMath::CeilToInt32(Service->Wait)):
                    FString::Printf(TEXT("Nach %s   ·   noch %d m"),Terminus,Service->MetresTo(StopId));
                GetTextSize(Detail,TW,TH,nullptr,1.f);
                Print(Detail,590,Y+27,Arrived?Accent:Pale,FMath::Min(.85f,280.f/FMath::Max(TW,1.f)));
            }else if(Map.Walking()){
                const int Length=FMath::RoundToInt32(Map.RouteFor(J).Distance.Last()*.01);
                const FString Detail=FString::Printf(TEXT("%d m   ·   %s"),Length,Map.Walk(J).Direction);
                GetTextSize(Detail,TW,TH,nullptr,1.f);
                Print(Detail,590,Y+27,Active?Accent:Pale,FMath::Min(.85f,280.f/FMath::Max(TW,1.f)));
            }else Print(FString::Printf(TEXT("%d m"),Metres),590,Y+27,Pale,.85f);
            Print(Map.Pending==I?TEXT("Lädt ..."):Active?TEXT("Los  >"):TEXT(">"),Active?883:928,Y+15,Active?Accent:Pale);
        }
        if(Map.Transit()){
            Print(TEXT("Linie für 1 und 2"),546,559,White,.9f);
            Print(TEXT("0   Wechseln"),546,578,Pale,.78f);
            for(int Number:{5,3,9}){
                const int X=Number==5?698:Number==3?786:874;
                const bool Selected=Number==Map.SharedLine;
                const FLinearColor Tint=Number==5?LineFive:Number==3?LineThree:LineNine;
                Panel(X,558,80,36,Selected?Tint:Map.LineHit==Number?Focus:Sea);
                Print(Number==5?TEXT("Zug 5"):Number==3?TEXT("Tram 3"):TEXT("Tram 9"),X+13,568,Selected?Base:White,.98f);
            }
        }else{
            Panel(544,559,122,40,Map.ArrowHit<0?Focus:Sea);Panel(832,559,122,40,Map.ArrowHit>0?Focus:Sea);
            Print(TEXT("<   Zurück"),566,571,White);Print(TEXT("Weiter   >"),857,571,White);
            Print(FString::Printf(TEXT("%d   /   %d"),1+Map.Offset/Map.Rows,Map.Pages()),722,571,Pale);
        }
        if(P->NoticeUntil>GetWorld()->GetRealTimeSeconds())Print(P->Notice,46,595,Accent,.91f);
        else if(Map.Walking())Print(FString::Printf(TEXT("1 bis %d   Start    ·    Grüner Ring   Ziel    ·    Bild auf / ab   Blättern"),Map.Visible()),46,595,Pale,.85f);
        else if(Map.Transit())Print(TEXT("1 bis 8   Halt     T   Einstieg / Ausstieg     E   Sitzen     C   Fenster"),46,595,Pale,.85f);
        else Print(FString::Printf(TEXT("1 bis %d   Ort wählen    ·    Mausrad oder Bild auf / ab   Blättern"),Map.Visible()),46,595,Pale,.85f);
        Print(TEXT("© swisstopo"),872,606,Pale,.72f);
        ShowAlarm();
        return;
    }
    ShowAlarm();
    if (Explore && P->bHideFieldHud && !P->bPhone && !P->bJoinAddress) return;
    if (Explore && !P->bPhone)
    {
        const float H=Canvas->SizeY/S;
        const FLinearColor Mint(.24f,.91f,.72f),Amber(1.f,.72f,.19f),Slate(.07f,.12f,.14f);
        // One translucent fan per surface. Reuse the same vertex storage for every panel.
        FCanvasTriangleItem Shape{FCanvasUVTri(),GWhiteTexture};
        Shape.BlendMode=SE_BLEND_Translucent;
        Shape.TriangleList.SetNum(20);
        auto Card=[&](float X,float Y,float Width,float Height){
            constexpr float R=9.f;
            constexpr float Arc[]={0.f,.38268343f,.70710678f,.92387953f,1.f};
            const FVector2D Mid((X+Width*.5f)*S,(Y+Height*.5f)*S);
            FVector2D Previous(X+Width-R,Y);
            int Index=0;
            auto Edge=[&](float U,float V){
                auto& Tri=Shape.TriangleList[Index++];
                Tri.V0_Pos=Mid; Tri.V1_Pos=Previous*S; Tri.V2_Pos=FVector2D(U*S,V*S);
                Tri.V0_Color=Tri.V1_Color=Tri.V2_Color=Ink;
                Previous=FVector2D(U,V);
            };
            for(int K=1;K<=4;++K)Edge(X+Width-R+R*Arc[K],Y+R-R*Arc[4-K]);
            for(int K=0;K<=4;++K)Edge(X+Width-R+R*Arc[4-K],Y+Height-R+R*Arc[K]);
            for(int K=0;K<=4;++K)Edge(X+R-R*Arc[K],Y+Height-R+R*Arc[4-K]);
            for(int K=0;K<=4;++K)Edge(X+R-R*Arc[4-K],Y+R-R*Arc[K]);
            Edge(X+Width-R,Y);
            Canvas->DrawItem(Shape);
        };
        auto Fit=[&](const FString& Value,float X,float Y,float Width,float Size,FLinearColor Colour){
            float TW=0,TH=0;
            GetTextSize(Value,TW,TH,nullptr,1.f);
            Label(Value,X,Y,FMath::Min(Size,Width/FMath::Max(1.f,TW)),Colour);
        };
        auto Hint=[&](const FString& Value,float X,float Y,float Limit,FLinearColor Colour){
            float TW=0,TH=0;
            GetTextSize(Value,TW,TH,nullptr,1.f);
            const float Size=FMath::Min(.95f,(Limit-26.f)/FMath::Max(TW,1.f));
            Card(X,Y,TW*Size+26.f,32.f);
            Label(Value,X+13,Y+8,Size,Colour);
        };
        const bool Solo=GetWorld()->GetNetMode()==NM_Standalone;
        const auto& Tram=SLPlaces::Tram::Trip;
        const auto* Ride=Solo?&SLLanes::Ride::Session(GetWorld()):nullptr;
        bool Driving=Ride && Ride->Pilot.Get()==P && Ride->Vehicles.IsValidIndex(Ride->Active);
        const bool Passenger=Solo && Tram.Run;
        const bool Help=!P->bJoinAddress && PlayerOwner->IsInputKeyDown(EKeys::I);
        const float Left=W-351.f;
        if(P->bJoinAddress){
            Card(Left,18,333,111);
            Label(TEXT("LAN   ·   Lokale Adresse des Hosts"),Left+16,32,1.f,Mint);
            Label(P->JoinAddress+TEXT("_"),Left+16,57,1.45f,White);
            Label(TEXT("Eingabe   Beitreten       J   Zurück"),Left+16,99,.93f,Quiet);
        }else if(Help){
            Card(Left,18,333,Driving && Ride->Chaos.IsValid()?256:Driving || Passenger?234:350);
            float Row=32;
            auto Group=[&](const TCHAR* Name){
                Label(Name,Left+16,Row,.94f,Mint); Row+=27;
            };
            auto Key=[&](const TCHAR* Keys,const TCHAR* Action){
                Fit(Keys,Left+16,Row,113,.93f,White);
                Fit(Action,Left+138,Row,179,.93f,Quiet);
                Row+=22;
            };
            if(Driving){
                const auto& Vehicle=Ride->Vehicles[Ride->Active];
                Group(Vehicle.ModelName);
                if(Vehicle.Bike){
                    Key(TEXT("W   ·   RT"),TEXT("Treten bis 33 km/h"));
                    Key(TEXT("S   ·   LT"),TEXT("Bremsen, erneut zurück"));
                    Key(TEXT("A / D   ·   Stick"),TEXT("Lenken, auch im Stand"));
                }else{
                    Key(TEXT("W / S   ·   RT / LT"),TEXT("Vorwärts / rückwärts"));
                    Key(TEXT("Bild ↑ / ↓"),TEXT("Modell im Stand wechseln"));
                    Key(TEXT("A / D   ·   Stick"),TEXT("Lenken"));
                    Key(TEXT("Leertaste   ·   A"),TEXT("Bremsen"));
                    if(Ride->Chaos.IsValid())Key(TEXT("Ctrl links   ·   X"),TEXT("Handbremse"));
                }
                Key(TEXT("C oder R3 / H"),TEXT("Rückblick / Anzeige"));
                Key(TEXT("Z   ·   LB"),TEXT("Rangieren"));
                if(Vehicle.Bike)Key(TEXT("Shift   ·   RB"),TEXT("Schneller beschleunigen"));
                Key(TEXT("Enter   ·   L3"),Vehicle.Bike?TEXT("Anhalten und absteigen"):
                    FMath::Abs(Ride->Speed)>24.?TEXT("Anhalten und aussteigen"):TEXT("Im Stand aussteigen"));
                Key(TEXT("Shift+Enter · RB+L3"),TEXT("In Fahrt abspringen"));
            }else if(Passenger){
                Group(TEXT("TRAM UND BUS"));
                Key(TEXT("T"),TEXT("Halt anfordern / löschen"));
                Key(TEXT("T bei offener Tür"),TEXT("Aussteigen"));
                Key(TEXT("Ziffer am Halt"),TEXT("Ziel wählen / löschen"));
                Key(TEXT("E"),TEXT("Sitzen / aufstehen"));
                Key(TEXT("C"),TEXT("Fensteransicht"));
                Key(TEXT("H"),TEXT("Anzeige ein / aus"));
            }else{
                Group(TEXT("ZU FUSS"));
                Key(TEXT("WASD"),TEXT("Gehen"));
                Key(TEXT("Shift + W   ·   X"),TEXT("Sprinten"));
                Key(TEXT("2× Leertaste"),TEXT("Doppelsprung"));
                Key(TEXT("G / G erneut   ·   E"),TEXT("Rutschen / rollen   ·   sitzen"));
                Key(TEXT("M   ·   T"),TEXT("Karte / ÖV-Einstieg"));
                Key(TEXT("Eingabe   ·   L3"),TEXT("Auto oder Velo nehmen"));
                Key(TEXT("C   ·   L   ·   H"),TEXT("Kamera / Licht / Anzeige"));
                Key(TEXT("Linksklick"),TEXT("Schlagen"));
                Key(TEXT("N   ·   U"),TEXT("Parieren / ausweichen"));
                Row+=9;
                Group(TEXT("LAN   ·   VERSTECKEN UND AUFSPÜREN"));
                Key(TEXT("K"),TEXT("LAN eröffnen"));
                Key(TEXT("J"),TEXT("Beitreten"));
            }
        }else if(GetWorld()->GetTimeSeconds()<11. && !Passenger && !Driving){
            Hint(TEXT("M   Karte     ·     I halten   Hilfe"),W-253,18,235,Quiet);
        }
        if(!P->bPhone && P->SessionNoticeUntil>GetWorld()->GetRealTimeSeconds())
            Hint(P->SessionNote,Left,Help?376.f:137.f,333,White);
        if(P->NoticeUntil>GetWorld()->GetRealTimeSeconds())
            Hint(P->Notice,18,158,540,White);
        if(Solo && !P->bJoinAddress){
            const auto& Guide=SLPlaces::Museum::Visit;
            const double Age=GetWorld()->GetTimeSeconds()-Guide.Stamped;
            if(!Driving && !Passenger && Guide.Owner.Get()==P && (Guide.Card!=INDEX_NONE || (Age>=0. && Age<4.))){
                const TCHAR* Exhibits[]={TEXT("647    /    Wagon-Restaurant"),TEXT("621    /    Standardtram"),TEXT("37    /    Zweiachser"),TEXT("E    Billett lochen")};
                const TCHAR* Subtitles[]={TEXT("1935     BRe 4/4     ·     einst Wagen 147"),TEXT("1960     Be 4/4     ·     zweite Serie"),TEXT("1910     Be 2/2     ·     Berner Stadttram"),TEXT("Erinnerungsbillett     ·     gratis")};
                const bool Printed=Age>=0. && Age<4.;
                const float X=W-311, Y=Canvas->SizeY/S-117.f;
                const FLinearColor Paper(.92f,.85f,.67f), Print(.029f,.044f,.042f), Seal(.61f,.062f,.023f);
                DrawRect(Paper,X*S,Y*S,290*S,94*S);
                DrawRect(Seal,X*S,Y*S,6*S,94*S);
                for(int I=0;I<10;++I)DrawRect(Print,(X+255)*S,(Y+4+I*9)*S,1.3f*S,4*S);
                Label(TEXT("TRAM-MUSEUM     WEISSENBÜHL"),X+17,Y+11,.79f,Seal);
                if(Printed){
                    Label(TEXT("Bern     /     Tageskarte"),X+17,Y+35,1.06f,Print);
                    Label(TEXT("SOUVENIR      ·      kein Fahrausweis"),X+17,Y+67,.76f,Print);
                    for(int I=0;I<3;++I)if(Age>.1*I)DrawRect(Ink,(X+268)*S,(Y+24+I*19)*S,10*S,10*S);
                }else{
                    Label(Exhibits[Guide.Card],X+17,Y+35,1.04f,Print);
                    Label(Subtitles[Guide.Card],X+17,Y+67,.79f,Print);
                }
            }
            if(!Tram.Tip.IsEmpty() && !Tram.Run && !Driving){
                Hint(Tram.Tip,18,58,538,White);
                if(Tram.HasMarker){
                    FVector2D Pixel;
                    if(PlayerOwner->ProjectWorldLocationToScreen(Tram.Marker,Pixel,true) &&
                       Pixel.X>44.*S && Pixel.X<Canvas->SizeX-44.*S &&
                       Pixel.Y>154.*S && Pixel.Y<Canvas->SizeY-74.*S){
                        const float X=float(Pixel.X/S),Y=float(Pixel.Y/S);
                        Card(X-41,Y-32,82,24);
                        Fit(TEXT("EINSTIEG"),X-30,Y-27,60,.83f,Amber);
                        DrawLine((X-7)*S,(Y-5)*S,X*S,(Y+2)*S,Amber,2.f*S);
                        DrawLine((X+7)*S,(Y-5)*S,X*S,(Y+2)*S,Amber,2.f*S);
                    }
                }
            }
            if(Tram.Run){
                const auto& Line=*Tram.Run;
                const FLinearColor Tint=Line.Bus?FLinearColor(.55f,.69f,1.f):Line.South?Mint:FLinearColor(.98f,.48f,.13f);
                const float Y=H-112.f;
                Card(18,Y,538,94);
                Fit(Tram.Tip,31,Y+9,512,1.02f,White);
                // Locate the cursor between the actual stop labels, in either direction.
                // Unequally spaced platforms keep the same number keys as the atlas.
                const float Slot=512.f/(Line.End()+1);
                auto StopX=[&](int K){return 31.f+Slot*(Line.Outward?K:Line.End()-K);};
                int Segment=0;
                while(Segment+1<Line.End() && Line.Mark(Segment+1)<Line.Distance)++Segment;
                const double Span=FMath::Max(1.,Line.Mark(Segment+1)-Line.Mark(Segment));
                const float Alpha=float(FMath::Clamp((Line.Distance-Line.Mark(Segment))/Span,0.,1.));
                const float Cursor=FMath::Lerp(StopX(Segment),StopX(Segment+1),Alpha)+Slot*.5f;
                const float StartX=31.f+Slot*.5f;
                DrawRect(Slate,StartX*S,(Y+35)*S,(512.f-Slot)*S,2*S);
                DrawRect(Tint,StartX*S,(Y+35)*S,(Cursor-StartX)*S,2*S);
                for(int K=0;K<=Line.End();++K){
                    const bool Selected=Tram.PlannedStop==K || (Tram.Request && Tram.ExitStop==K);
                    const float X=StopX(K);
                    const FLinearColor Colour=Selected?Amber:K==Line.Next?Tint:Line.Upcoming(K)?White:Quiet;
                    const FString Name=FString::Printf(TEXT("%d  %s"),Line.StopKey(K),Line.Name(K));
                    float TW=0,TH=0;
                    GetTextSize(Name,TW,TH,nullptr,1.f);
                    const float Size=FMath::Min(.91f,(Slot-7.f)/FMath::Max(1.f,TW));
                    DrawRect(Colour,(X+Slot*.5f-3)*S,(Y+33)*S,6*S,6*S);
                    Label(Name,X+(Slot-TW*Size)*.5f,Y+45,Size,Colour);
                }
                DrawRect(White,(Cursor-1.5f)*S,(Y+31)*S,3*S,10*S);
                Fit(Line.Bus?FString(TEXT("WASD   Gang")):
                    FString::Printf(TEXT("WASD   Wagen %d / 7"),Tram.Coach+1),31,Y+68,199,.9f,Tint);
                Fit(Tram.Sitting?TEXT("E   Aufstehen"):TEXT("E   Hinsetzen"),241,Y+68,101,.85f,Quiet);
                Fit(Line.Here==INDEX_NONE?TEXT("Shift + Enter   Absprung"):TEXT("Ziffer   Ausstiegsziel wählen"),354,Y+68,189,.85f,Quiet);
                return;
            }
            if(Driving){
                const auto& Car=Ride->Vehicles[Ride->Active];
                const float X=W-261.f,Y=H-116.f;
                const auto* Sim=Ride->Chaos.Get();
                const double Speed=Sim?Sim->Velocity.Size2D():FMath::Abs(Ride->Speed);
                const int Kmh=FMath::RoundToInt(Speed*.036);
                const int Percent=FMath::FloorToInt(FMath::Clamp(Car.Damage,0.,1.)*100.);
                const FLinearColor Wear=Percent>=65?Red:Percent>0?Amber:Quiet;
                const bool Braking=GetWorld()->GetTimeSeconds()<Ride->BrakeUntil;
                Card(X,Y,243,98);
                const FString Model=Car.Package?FString::Printf(TEXT("%s %02d"),Car.ModelName,Car.Package):FString(Car.ModelName);
                Fit(Model,X+15,Y+11,117,.89f,Mint);
                Fit(FString::Printf(TEXT("Schaden  %d %%"),Percent),X+137,Y+11,91,.84f,Wear);
                // Use the large face at its native scale instead of magnifying a small glyph atlas.
                auto* DialFont=GEngine->GetLargeFont();
                const FString Reading=FString::FromInt(Kmh);
                float TW=0,TH=0;
                GetTextSize(Reading,TW,TH,DialFont,1.f);
                const float Scale=FMath::Min(42.f/FMath::Max(1.f,TW),30.f/FMath::Max(1.f,TH));
                DrawText(Reading,White,(X+14)*S,(Y+29)*S,DialFont,Scale*S,false);
                const FString Unit=Sim && Sim->Gear>0?FString::Printf(TEXT("km/h  D%d"),Sim->Gear):
                    Ride->Speed<-.1?TEXT("km/h   R"):TEXT("km/h");
                Fit(Unit,X+62,Y+42,62,.9f,Quiet);
                DrawRect(Slate,(X+15)*S,(Y+65)*S,213*S,2.5f*S);
                const float Progress=float(FMath::Clamp(Speed/FMath::Max(1.,Car.TopSpeed),0.,1.));
                if(Progress>0.f)DrawRect(Braking?Amber:Mint,(X+15)*S,(Y+65)*S,213*Progress*S,2.5f*S);
                FString Mode;
                if(Ride->StopToExit)Mode=Ride->UsingPad?TEXT("L3   Abbrechen"):TEXT("Enter   Abbrechen");
                else if(Braking)Mode=TEXT("Bremshilfe");
                else if(Ride->Manoeuvre)Mode=Ride->BumperCm==INDEX_NONE?FString(TEXT("Rangieren")):
                    FString::Printf(TEXT("%s  %d cm"),Ride->RearProbe?TEXT("Hinten"):TEXT("Vorn"),Ride->BumperCm);
                else if(Ride->LookingBack)Mode=TEXT("Rückblick");
                else if(Car.Bike)Mode=SLLanes::Ride::BikeHint(*Ride);
                else if(Speed<=24.)Mode=Ride->UsingPad?TEXT("L3   Ausstieg"):TEXT("Enter   Ausstieg");
                else if(Sim && Sim->ABS)Mode=TEXT("ABS");
                else if(Sim && Sim->Grounded==0)Mode=TEXT("In der Luft");
                else if(Sim)Mode=FString::Printf(TEXT("%d U/min"),int32(FMath::RoundToInt(Sim->RPM/50.))*50);
                if(!Mode.IsEmpty())Fit(Mode,X+126,Y+42,102,.89f,Braking?Amber:White);
                FString Footer;
                if(Ride->StopToExit)Footer=Car.Bike?TEXT("Velo bremst zum Absteigen"):TEXT("Auto bremst zum Aussteigen");
                else if(Car.Bike && Speed<=24.)Footer=Ride->UsingPad?
                    TEXT("Stick drehen   ·   L3 absteigen"):TEXT("A/D drehen   ·   Enter absteigen");
                else if(Speed>=100. && (PlayerOwner->IsInputKeyDown(EKeys::LeftShift) ||
                        PlayerOwner->IsInputKeyDown(EKeys::RightShift) ||
                        PlayerOwner->IsInputKeyDown(EKeys::Gamepad_RightShoulder)))
                    Footer=Ride->UsingPad?TEXT("RB + L3   Abspringen"):TEXT("Shift + Enter   Abspringen");
                else Footer=SLLanes::Ride::DepotHint(Car);
                Fit(Footer.IsEmpty()?FString(TEXT("I halten   Fahrhilfe")):Footer,X+15,Y+75,213,.88f,Quiet);
                return;
            }
            const FString Tip=Tram.Tip.IsEmpty()?SLLanes::Ride::Prompt(GetWorld(),Driving):FString();
            if(!Tip.IsEmpty())Hint(Tip,18,58,400,White);
            if(const auto& Walk=SLPlaces::Atlas.Guide; !Driving && Walk.Walker.Get()==P){
                // The stop, seat and temporary arrival hints use three separate rows.
                const float WalkY=(!Tram.Tip.IsEmpty() || !Tip.IsEmpty())?206.f:58.f;
                const double Angle=FMath::DegreesToRadians(Walk.Bearing-P->GetControlRotation().Yaw);
                const FVector2D Forward(FMath::Sin(Angle),-FMath::Cos(Angle)),Side(-Forward.Y,Forward.X);
                const FVector2D Centre(37,WalkY+17),Point=Centre+Forward*10.;
                Card(18,WalkY,315,34);
                for(double Sign:{-1.,1.}){
                    const FVector2D Wing=Centre+Side*(Sign*8.);
                    DrawLine(Wing.X*S,Wing.Y*S,Point.X*S,Point.Y*S,Mint,2.5f*S);
                }
                const FVector2D Tail=Centre-Forward*10.;
                DrawLine(Tail.X*S,Tail.Y*S,Point.X*S,Point.Y*S,Mint,2.5f*S);
                Fit(FString::Printf(TEXT("%s   ·   %d m"),Walk.Goal,Walk.Metres),57,WalkY+9,262,.92f,White);
            }
        }
        if(P->GetVelocity().SizeSquared2D()<FMath::Square(120.) && P->GetCharacterMovement()->IsMovingOnGround() &&
            !P->bPhone && !P->bJoinAddress && !P->bSeated && SLLanes::AtSeat(P->GetActorLocation()))
            Hint(TEXT("E   Auf die Bank setzen"),18,98,222,White);

        // East/south world axes to north-up bearing. Keep one quiet strip at rest.
        const int32 Azimuth=(FMath::RoundToInt(FRotator::ClampAxis(P->GetControlRotation().Yaw+90.))+360)%360;
        static const TCHAR* const Directions[]={TEXT("N"),TEXT("NO"),TEXT("O"),TEXT("SO"),
                                                TEXT("S"),TEXT("SW"),TEXT("W"),TEXT("NW")};
        const float Speed=float(P->GetVelocity().Size2D());
        const TCHAR* Caption=TEXT("Bern");
        if(P->bSeated)Caption=TEXT("E   Aufstehen");
        else if(P->bInRiver)Caption=Speed<12.f?TEXT("Treiben"):Speed>186.f?TEXT("Kraulen"):TEXT("Schwimmen");
        else if(Speed<10.f){
            const FVector Where=P->GetActorLocation();
            if(SLLanes::AtHospitalExit(Where))Caption=TEXT("Inselspital");
            else if(const int32 Near=SLPlaces::Nearby(Where);Near>=0)Caption=SLPlaces::Stops[Near].Name;
        }
        Card(18,18,225,32);
        Fit(Caption,31,26,123,.94f,White);
        Fit(FString::Printf(TEXT("%s   %03d°"),Directions[((Azimuth+22)/45)%8],Azimuth),166,26,65,.9f,Mint);
        if(Help && !P->bSeated){
            const bool InAir=P->GetCharacterMovement()->IsFalling();
            const TCHAR* Gait=P->bInRiver?Caption:InAir?TEXT("Sprung"):P->bIsCrouched?TEXT("Geduckt"):
                Speed>480.f?TEXT("Sprint"):Speed>190.f?TEXT("Laufen"):Speed>10.f?TEXT("Gehen"):
                P->bEvening?TEXT("Abendlicht"):TEXT("Erkundung");
            Hint(FString::Printf(TEXT("%s   ·   %.1f km/h"),Gait,Speed*.036f),18,H-50.f,243,Quiet);
        }
    }
    else if(!Explore)
    {
        DrawRect(Ink,22*S,22*S,355*S,85*S);
        Label(TEXT("SEEKERLAND    /    BERN"),38,34,1.25f,White);
    }
    FString Status;
    if (!Field->bSurveyLoaded) Status = TEXT("Geländedaten fehlen");
    else if (!P->bHasAvatar) Status = TEXT("Erkundung  ·  Spielfigur fehlt");
    else if (Field->Phase == ESLRound::Waiting) Status = TEXT("Warte auf zweite Person");
    else if (Field->Phase == ESLRound::Explore) Status = TEXT("Freie Erkundung");
    else if (Field->Phase == ESLRound::Draw) Status = TEXT("Unentschieden");
    else if (Field->Phase == ESLRound::Finished) Status = Bag.bWon ? TEXT("Du hast gewonnen") : TEXT("Ausgeschieden");
    else Status = FString::Printf(TEXT("%d Herzen      CHF %d      %02d:%02d:%02d"),
        Bag.Hearts,Bag.Cash,Field->SecondsLeft/3600,Field->SecondsLeft/60%60,Field->SecondsLeft%60);
    if (!Explore) Label(Status,38,68,1.12f,White);
    if (Field->Phase == ESLRound::Hunting)
    {
        const int32 Gap = FMath::CeilToInt32((FVector::Dist2D(P->GetActorLocation(),ASLFieldState::Centre())-Field->RadiusCm)/100);
        DrawRect(Ink,22*S,110*S,355*S,40*S);
        if (Bag.OutsideCountdown >= 0)
            Label(FString::Printf(TEXT("%d m bis zur Zone   ·   Herz in %d s"),Gap,Bag.OutsideCountdown),38,121,1.1f,Red);
        else Label(FString::Printf(TEXT("Sicher   ·   %d m bis zum Rand"),FMath::Max(0,-Gap)),38,121,1.1f,White);
    }
    if(!Explore && !P->bPhone)
    {
        const float Left=W-294.f;
        DrawRect(Ink,Left*S,22*S,272*S,116*S);
        DrawRect(Red,Left*S,22*S,2*S,116*S);
        if(Field->Phase==ESLRound::Hunting)
        {
            const int LeftGrace=Field->SecondsLeft-10780;
            Label(LeftGrace>0 ? FString::Printf(TEXT("Versteckzeit   ·   %d s"),LeftGrace):FString(TEXT("Jagdrunde   /   F   Fangen")),Left+15,33,1.13f,White);
            Label(TEXT("Tab   Hinweise gegen CHF"),Left+15,61,.99f,White);
            Label(TEXT("M     Billett    10      U     Peilen    25"),Left+15,85,.95f,Quiet);
            Label(TEXT("O     Runde verlassen"),Left+15,109,.84f,Quiet);
        }
        else
        {
            Label(Field->Phase==ESLRound::Waiting?TEXT("LAN   /   1 gegen 1"):TEXT("Runde beendet"),Left+15,34,1.15f,White);
            Label(TEXT("Beide suchen und verstecken sich."),Left+15,63,.94f,White);
            Label(TEXT("O    Zurück zur freien Erkundung"),Left+15,103,.94f,Quiet);
        }
    }
    if ((!Explore || P->bPhone) && P->NoticeUntil > GetWorld()->GetRealTimeSeconds())
    {
        DrawRect(Ink,22*S,158*S,355*S,40*S);
        Label(P->Notice,38,170,1,White);
    }
    if (!P->bPhone)
    {
        if (P->IsFocusing() && Field->bSurveyLoaded)
        {
            // The shoulder view has parallax. Mark the eye ray, never the identity of the target.
            const FVector Eye = P->GetPawnViewLocation();
            const FVector End = Eye + P->GetControlRotation().Vector() * 700.0;
            FHitResult Hit;
            const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
                Hit, Eye, End, ECC_Visibility, FCollisionQueryParams(NAME_None, true, P));
            FVector2D Screen;
            if (PlayerOwner->ProjectWorldLocationToScreen(bBlocked ? Hit.ImpactPoint : End, Screen, true))
            {
                DrawRect(Ink, Screen.X - 3*S, Screen.Y - 3*S, 6*S, 6*S);
                DrawRect(White, Screen.X - 1.5f*S, Screen.Y - 1.5f*S, 3*S, 3*S);
            }
        }
        return;
    }
    const float X = W-387;
    DrawRect(Ink,X*S,22*S,365*S,605*S);
    DrawRect(Red,X*S,22*S,68*S,5*S);
    if (P->bMap)
    {
        const bool Regional=bRegionalMap;
        if(bLoadingMap){Label(TEXT("Karte lädt …"),X+22,139,1,White);return;}
        Label(Regional?TEXT("Bern   /   Wabern"):TEXT("Bern    /    Nord oben"),X+22,45,1.6f,White);
        Label(SwissPosition(P->GetActorLocation()),X+22,92,1.1f,White);
        if (!PhoneMap) { Label(TEXT("Kartendaten fehlen"),X+22,139,1,Red); return; }
        // Reserve 30 logical pixels for the northern extension above the survey raster.
        const float MapWidth=Regional?290.f:320.f;
        DrawTextureSimple(PhoneMap.Get(),(X+182-MapWidth*.5f)*S,(450-MapWidth)*S,S*MapWidth/float(PhoneMap->GetSizeX()),false);
        const auto Project = [X,S,Regional](FVector2D M)
        {
            if(Regional) return FVector2D(X+37+(M.X+2001.)*290./3000.,160+(M.Y+501.)*290./3000.) * S;
            return FVector2D(X+182+M.X*320./504.,290+M.Y*320./504.) * S;
        };
        if(Regional)
        {
            using NorthGrid=SLBernStreet::FBuilder;
            const auto NorthCorner=Project({NorthGrid::ReitWest*.01,NorthGrid::ReitNorth*.01});
            const auto End=Project({NorthGrid::ReitEast*.01,-501.});
            DrawRect(FLinearColor(.12f,.19f,.18f),NorthCorner.X,NorthCorner.Y,End.X-NorthCorner.X,End.Y-NorthCorner.Y);
            const auto MuseumA=Project({-688.,-518.}),MuseumB=Project({-650.,-501.});
            DrawRect(FLinearColor(.12f,.19f,.18f),MuseumA.X,MuseumA.Y,MuseumB.X-MuseumA.X,MuseumB.Y-MuseumA.Y);
            auto Lane=[&](const auto& Path){
                for(int J=1;J<int(UE_ARRAY_COUNT(Path));++J){
                    const auto A=Project({Path[J-1].X*.01,Path[J-1].Y*.01});
                    const auto B=Project({Path[J].X*.01,Path[J].Y*.01});
                    DrawLine(A.X,A.Y,B.X,B.Y,FLinearColor(.47f,.86f,.86f,.78f),S);
                }
            };
            Lane(NorthGrid::Neubrueck); Lane(NorthGrid::Schuetzenmatt); Lane(NorthGrid::BollwerkNord);
            const auto Hall=NorthGrid::HallOrigin();
            const auto Aisle=Project({Hall.X*.01,Hall.Y*.01});
            DrawLine(Aisle.X-2*S,Aisle.Y-2*S,Aisle.X+2*S,Aisle.Y+2*S,FLinearColor(.93f,.64f,.32f),3.f*S);
            if(Explore)for(const auto& Road:SLRegion::FGrid::DistrictRoads()){
                for(int J=1;J<Road.Route.Num();++J){
                    const auto A=Project(FVector2D(Road.Route[J-1].X,Road.Route[J-1].Y)*.01);
                    const auto B=Project(FVector2D(Road.Route[J].X,Road.Route[J].Y)*.01);
                    DrawLine(A.X,A.Y,B.X,B.Y,FLinearColor(.47f,.86f,.86f,.72f),1.1f*S);
                }
            }
            if(Explore){
                auto Crossing=[&](FVector2D P0,FVector2D P1){
                    const auto A=Project(P0*.01),B=Project(P1*.01);
                    DrawLine(A.X,A.Y,B.X,B.Y,Ink,3.5f*S);
                    DrawLine(A.X,A.Y,B.X,B.Y,White,1.7f*S);
                };
                Crossing({41000,-22095},{58000,-20327});
                Crossing({46667,-30377},{54167,-31777});
                Crossing({-26050,500},{-21528,25200});
                Crossing({-49000,21400},{-42300,24600});
                Crossing({-84576,75615},{-45580,73568});
                Crossing({-46749,138071},{-41515,133356});
                Crossing({-86300,-38600},{-84165,-37868});
                Crossing({-33792,-21827},{-29718,-40591});
            }
            for(int I=1;I<int(UE_ARRAY_COUNT(SLRegion::AarePath));++I){
                auto Mark=[&](FVector V){return Project(FVector2D(.01*V.X,.01*V.Y));};
                const auto A=Mark(SLRegion::AarePath[I-1]),B=Mark(SLRegion::AarePath[I]);
                DrawLine(A.X,A.Y,B.X,B.Y,FLinearColor(1.f,.72f,.25f),1.8f*S);
            }
            constexpr int Count=9;
            const int Rows=(Count+1)/2;
            const int NearestPlace=SLPlaces::Nearby(P->GetActorLocation());
            for(int Entry=0;Entry<Count;++Entry)
            {
                const int I=Entry;
                const auto& Stop=SLPlaces::Stops[I];
                const FVector2D Centre=Project(FVector2D(Stop.Ground.X*.01,Stop.Ground.Y*.01));
                const FLinearColor C=NearestPlace==I?FLinearColor(.1f,1.f,.64f):White;
                const float Mark=(NearestPlace==I?3.5f:2.25f)*S;
                DrawRect(Ink,Centre.X-Mark-S,Centre.Y-Mark-S,2*(Mark+S),2*(Mark+S));
                DrawRect(NearestPlace==I?C:Red,Centre.X-Mark,Centre.Y-Mark,2*Mark,2*Mark);
                const float Y=453+float(Entry%Rows)*21.f;
                Label(Stop.Name,X+22+(Entry/Rows)*164,Y,.83f,C);
            }
        }
        const auto Ring = [&](float Radius, const FLinearColor& Tint)
        {
            FVector2D A;
            for (int I=0; I<=96; ++I)
            {
                const float Theta = float(I)*2*UE_PI/96.f;
                const auto B = Project(FVector2D(32+Radius*FMath::Cos(Theta),-84+Radius*FMath::Sin(Theta)));
                auto Inside=[&](FVector2D Q){return Q.X>=(X+22)*S && Q.X<=(X+342)*S && Q.Y>=130*S && Q.Y<=450*S;};
                if (I && Inside(A) && Inside(B)) DrawLine(A.X,A.Y,B.X,B.Y,Tint,S*1.8f);
                A = B;
            }
        };
        if (Field->Phase==ESLRound::Hunting)
        {
            Ring(Field->RadiusCm*.01f, White);
            Ring(12.f, FLinearColor(.3f,.85f,.69f));
        }
        const auto Dot = [&](FVector2D Metres, FLinearColor Tint)
        {
            if (!Regional && (FMath::Abs(Metres.X)>252 || FMath::Abs(Metres.Y)>252)) return;
            const auto Centre = Project(Metres);
            DrawRect(Ink,Centre.X-6*S,Centre.Y-6*S,12*S,12*S);
            DrawRect(Tint,Centre.X-4*S,Centre.Y-4*S,8*S,8*S);
        };
        const FVector Loc = P->GetActorLocation();
        Dot(FVector2D(Loc.X*.01,Loc.Y*.01),White);
        const bool Live = P->LivePointUntil>GetWorld()->GetRealTimeSeconds() && Field->Phase==ESLRound::Hunting;
        if (Live) Dot(P->LivePoint,Red);
        if (Regional || (FMath::Abs(Loc.X) < 23400 && FMath::Abs(Loc.Y) < 23400))
        {
            const FVector2D Origin = Project(FVector2D(Loc.X*.01,Loc.Y*.01));
            const FVector Face = FRotator(0,P->GetControlRotation().Yaw,0).Vector();
            const FVector2D Forward(Face.X,Face.Y), Right(-Face.Y,Face.X);
            const FVector2D Tip = Origin+Forward*12.*S;
            for (double Sign : {-1.,1.})
            {
                const FVector2D Base = Origin + (Forward*7. + Right*(Sign*4.))*S;
                DrawLine(Base.X,Base.Y,Tip.X,Tip.Y,Red,2*S);
            }
        }
        if(Regional)
        {
        Label(TEXT("Ziel anklicken   ·   CHF 10   ·   75 s Pause"),X+22,568,.85f,White);
            Label(Live ? TEXT("Rot   Live-Standort    ·    © swisstopo") : TEXT("3 × 3 km    ·    Nord oben    ·    © swisstopo"),X+22,Explore?610:594,.82f,Quiet);
            return;
        }
        Label(Field->Phase==ESLRound::Hunting ? TEXT("Weiss  ·  Du und die sichere Zone") :
              TEXT("Weiss  ·  Deine Position"),X+22,465,1.f,White);
        Label(Live ? TEXT("Rot  ·  Freigegebener Standort") : TEXT("Kein Live-Standort"),X+22,493,1.f,Live?Red:White);
        Label(TEXT("M  ·  Schliessen     Tab  ·  Hinweise"),X+22,541,1,White);
        Label(TEXT("Gelände und Gebäude © swisstopo"),X+22,585,.9f,White);
        return;
    }
    Label(FString::Printf(TEXT("Hinweise    /    CHF %d"),Bag.Cash),X+22,49,1.38f,White);
    Label(FString::Printf(TEXT("%d / %d"), P->Choice+1, seeker::FieldCount),X+282,53,1,White);
    Label(SwissPosition(P->GetActorLocation()),X+22,92,1.1f,White);
    const int32 First = FMath::Clamp(P->Choice - 1, 0, seeker::FieldCount - 3);
    for (int32 I=0; I<3; ++I)
    {
        const float Y = 130+I*51;
        const int32 Slot = First + I;
        const int32 Wait = Bag.Waits.IsValidIndex(Slot) ? Bag.Waits[Slot] : 0;
        const auto& Term = seeker::Catalog[seeker::FieldContracts[Slot]];
        if (P->Choice==Slot) DrawRect(Red,(X+12)*S,Y*S,340*S,43*S);
        const auto Colour = P->Choice==Slot ? Ink : White;
        Label(UTF8_TO_TCHAR(Term.title),X+23,Y+12,1.1f,Colour);
        Label(Wait ? FString::Printf(TEXT("%d:%02d"),Wait/60,Wait%60) : FString::Printf(TEXT("CHF %d"),Term.reward),
              X+260,Y+12,1.1f,Colour);
    }
    Label(Field->Phase == ESLRound::Hunting ? TEXT("↑ ↓   Wählen     Eingabe   Weitergeben") : TEXT("Teilen ist nur im Duell möglich"),X+22,293,1,White);
    if (P->Inbox.IsValidIndex(P->OpenClue))
    {
        const FSLClue& Entry = P->Inbox[P->OpenClue];
        const int32 Age = FMath::Max(0, FMath::FloorToInt32(GetWorld()->GetRealTimeSeconds() - Entry.Received));
        const FString Since = Age < 60 ? FString::Printf(TEXT("vor %d s"), Age)
            : FString::Printf(TEXT("vor %d min"), Age/60);
        Label(FString::Printf(TEXT("Hinweis %d / %d    ·    %s"), P->OpenClue+1, P->Inbox.Num(), *Since),
              X+22,325,1.12f,Red);
        Label(Entry.Message, X+22,353,1.05f,White);
        if (Entry.Photo) DrawTextureSimple(Entry.Photo.Get(),(X+22)*S,380*S,S,false);
        if (P->Inbox.Num()>1) Label(TEXT("Links / rechts   ·   Blättern"), X+22,548,.95f,White);
    }
    else
    {
        Label(TEXT("POSTEINGANG"),X+22,334,1,Red);
        Label(TEXT("Noch keine Meldung"),X+22,362,1.04f,White);
    }
    if (Field->Phase == ESLRound::Hunting)
    {
        Label(FString::Printf(TEXT("Zone  %d m   /   Ziel  12 m"),Field->RadiusCm/100),X+22,577,1.04f,White);
        Label(Field->SecondsToShrink ? FString::Printf(TEXT("Verkleinerung in %d s"), Field->SecondsToShrink)
                                      : FString(TEXT("Zone wird kleiner")),X+22,600,1,White);
    }
    else Label(TEXT("M  ·  Karte      Tab  ·  Schliessen"),X+22,590,1,White);
}
