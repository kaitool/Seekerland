#include "SLRunner.h"
#include "SLFab.h"
#include "BernPreview.h"
#if PLATFORM_MAC && defined(__OBJC__)
#include "Mac/MacSystemIncludes.h"
#endif
#include "Animation/AnimSequence.h"
#include "Animation/Skeleton.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Components/ChildActorComponent.h"
#include "Misc/PackageName.h"
#include "UObject/SoftObjectPath.h"
#include "UnrealClient.h"
#include "TimerManager.h"

#include "SLField.h"
#include "SLFootstepComponent.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraTypes.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/Texture.h"
#include "Engine/Texture2D.h"
#include "UObject/UObjectGlobals.h"
#if WITH_EDITOR
#include "Misc/QueuedThreadPool.h"
#include "TextureCompiler.h"
#include "MaterialShared.h"
#include "Materials/MaterialInterface.h"
#endif
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "ImageCore.h"
#include "ImageUtils.h"
#include "Misc/App.h"
#include "Misc/ConfigCacheIni.h"
#include "Net/UnrealNetwork.h"
#include "TextureResource.h"
#include "Sound/SoundWave.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Engine/AssetManager.h"
#include "SeekerAtmosphere.h"
#include "Kismet/GameplayStatics.h"

// Standalone street encounters only. Extract short, body-relative motion
// curves from the local takes once. Never feed a UE4 sequence to a UEFN rig.
struct FSLContactLibrary
{
    struct FTake
    {
        TArray<FSLContactPose> Keys;
        int32 Peak=0,Side=1;
        double Best=-1.,Hz=30.,Start=0.;
        int32 ProbeIndex=0;
        double LastHip=0.,FastestDrop=0.;
        bool Ready=false;
    };
    static constexpr int32 MotionCount=5;
    FTake Moves[MotionCount];
    int32 Pending=MotionCount,Count=0,Indices[13]={},ExtraSpine[2]={};
    FVector Ahead=FVector::ZeroVector,Lateral=FVector::ZeroVector;

    bool Read(UAnimSequence* Sequence)
    {
        if(!Sequence || !Sequence->GetSkeleton())return true;
        const double Duration=Sequence->GetPlayLength();
        const bool Knock=Pending==4,Victim=Pending==2 || Knock;
        if(!FMath::IsFinite(Duration) || Duration<.35 || Duration>(Knock?30.:5.))return true;
        const FReferenceSkeleton& Bones=Sequence->GetSkeleton()->GetReferenceSkeleton();
        const auto& Rest=Bones.GetRefBonePose();
        constexpr int32 Parent[]={-1,0,1,2,3,4,5,6,7,4,9,10,11};
        FTake& Take=Moves[Pending];
        if(Knock){
            // MC Sample is a 25 s session. Scan just the pelvis at 10 Hz to
            // locate the fall, then evaluate arms and spine only around contact.
            const int Hip=Bones.FindBoneIndex(TEXT("pelvis"));
            if(!Rest.IsValidIndex(Hip))return true;
            const int32 End=FMath::FloorToInt32(Duration*10.);
            for(int Work=0;Work<36 && Take.ProbeIndex<=End;++Work,++Take.ProbeIndex){
                const double Time=Take.ProbeIndex*.1;
                const FAnimExtractContext Probe(FMath::Min(Duration,Time));
                FTransform Motion=Rest[Hip];
                Sequence->GetBoneTransform(Motion,FSkeletonPoseBoneIndex(Hip),Probe,false);
                if(Motion.ContainsNaN())return true;
                const double Height=Motion.GetTranslation().Z;
                if(Take.ProbeIndex>0 && Take.LastHip-Height>Take.FastestDrop){
                    Take.FastestDrop=Take.LastHip-Height;
                    Take.Start=FMath::Clamp(Time-.69,0.,FMath::Max(0.,Duration-1.25));
                }
                Take.LastHip=Height;
            }
            if(Take.ProbeIndex<=End)return false;
        }
        if(Take.Keys.IsEmpty()){
            static const FName Joints[]={
                TEXT("root"),TEXT("pelvis"),TEXT("spine_01"),TEXT("spine_02"),TEXT("spine_03"),
                TEXT("clavicle_l"),TEXT("upperarm_l"),TEXT("lowerarm_l"),TEXT("hand_l"),
                TEXT("clavicle_r"),TEXT("upperarm_r"),TEXT("lowerarm_r"),TEXT("hand_r")};
            FTransform Ref[13];
            Ref[0]=FTransform::Identity;
            for(int32 J=0;J<13;++J){
                const int32 Bone=Bones.FindBoneIndex(Joints[J]);
                if(!Rest.IsValidIndex(Bone))return true;
                // MC uses a five-link spine. Resolve the two extra links between
                // spine_03 and both clavicles before sampling either arm.
                if(Knock && J==5){
                    ExtraSpine[0]=Bones.FindBoneIndex(TEXT("spine_04"));
                    ExtraSpine[1]=Bones.FindBoneIndex(TEXT("spine_05"));
                    if(!Rest.IsValidIndex(ExtraSpine[0]) || !Rest.IsValidIndex(ExtraSpine[1]) ||
                        Bones.GetParentIndex(ExtraSpine[0])!=Indices[4] ||
                        Bones.GetParentIndex(ExtraSpine[1])!=ExtraSpine[0])return true;
                    Ref[4]=Rest[ExtraSpine[1]]*Rest[ExtraSpine[0]]*Ref[4];
                }
                if(J>0 && Bones.GetParentIndex(Bone)!=(Knock && (J==5 || J==9)?ExtraSpine[1]:Indices[Parent[J]]))return true;
                Indices[J]=Bone;
                if(J>0)Ref[J]=Rest[Bone]*Ref[Parent[J]];
            }
            Lateral=(Ref[10].GetLocation()-Ref[6].GetLocation()).GetSafeNormal2D();
            if(Lateral.IsNearlyZero())return true;
            Ahead=Lateral^FVector::UpVector;
            const double Span=Knock?FMath::Min(1.25,Duration):Duration;
            Count=FMath::CeilToInt32(Span*30.)+1;
            Take.Hz=(Count-1.)/Span;
            Take.Keys.Reserve(Count);
        }
        auto Basis=[&](FVector V){return FVector(V|Ahead,V|Lateral,V.Z);};
        // Fixed work ceiling per game tick. The animation callback only interpolates.
        for(int Step=0;Step<7 && Take.Keys.Num()<Count;++Step){
            const int32 Index=Take.Keys.Num();
            const FAnimExtractContext Sample(FMath::Min(Duration,Take.Start+Index/Take.Hz));
            FTransform Chain[13];
            Chain[0]=FTransform::Identity;
            for(int32 J=1;J<13;++J){
                FTransform Local=Rest[Indices[J]];
                Sequence->GetBoneTransform(Local,FSkeletonPoseBoneIndex(Indices[J]),Sample,false);
                if(Local.ContainsNaN())return true;
                Chain[J]=Local*Chain[Parent[J]];
                if(Knock && J==4)for(int32 Link:ExtraSpine){
                    FTransform LinkPose=Rest[Link];
                    Sequence->GetBoneTransform(LinkPose,FSkeletonPoseBoneIndex(Link),Sample,false);
                    if(LinkPose.ContainsNaN())return true;
                    Chain[J]=LinkPose*Chain[J];
                }
            }
            FSLContactPose& Key=Take.Keys.AddDefaulted_GetRef();
            const FVector Line=Basis(Chain[10].GetLocation()-Chain[6].GetLocation());
            const FVector Spine=Basis(Chain[4].GetLocation()-Chain[1].GetLocation());
            Key.Twist=FMath::Clamp(FMath::Atan2(-Line.X,Line.Y),-.78,.78);
            Key.Lean=FMath::Clamp(FMath::Atan2(Spine.X,Spine.Z),-.42,.42);
            for(int32 K=0;K<2;++K){
                const int32 J=6+4*K;
                const FVector Wrist=Chain[J+2].GetLocation(),Elbow=Chain[J+1].GetLocation();
                Key.Upper[K]=Basis(Elbow-Chain[J].GetLocation()).GetSafeNormal();
                Key.Lower[K]=Basis(Wrist-Elbow).GetSafeNormal();
                if(Key.Upper[K].IsNearlyZero() || Key.Lower[K].IsNearlyZero())return true;
                // Use one reach maximum per combo. The victim take is aligned
                // to the fastest torso recoil, not to the first frame of its lead-in.
                if(Index<3 || Index>=Count-3)continue;
                const double Score=Victim?
                    FMath::Abs(Key.Lean-Take.Keys[Index-3].Lean)+.24*FMath::Abs(Key.Twist-Take.Keys[Index-3].Twist):
                    Basis(Wrist-Chain[1].GetLocation()).X+.16*Basis(Wrist-Elbow).X;
                if(Score>Take.Best){Take.Best=Score;Take.Peak=Index;Take.Side=K;}
            }
        }
        if(Take.Keys.Num()<Count)return false;
        Take.Ready=Take.Best>(Victim?.013:28.);
        UE_LOG(LogTemp,Display,TEXT("SL_CONTACT take=%s keys=%d peak=%d side=%d ready=%d from_s=%.2f drop=%.1f"),
            *Sequence->GetName(),Count,Take.Peak,Take.Side,int(Take.Ready),Take.Start,Take.FastestDrop);
        return true;
    }
};

void ASLRunner::RequestContactClips()
{
    if(ContactLibrary || GetNetMode()!=NM_Standalone || !IsLocallyControlled() ||
       !FApp::CanEverRender() || !UAssetManager::IsInitialized())return;
    ContactLibrary=MakeShared<FSLContactLibrary>();
    TArray<FSoftObjectPath> Paths={
        FSoftObjectPath(TEXT("/Game/RamsterZ_FreeAnims_Volume1/AnimationSequence/H2H/H2H_PunchCombo01.H2H_PunchCombo01")),
        FSoftObjectPath(TEXT("/Game/RamsterZ_FreeAnims_Volume1/AnimationSequence/H2H/H2H_PunchCombo02.H2H_PunchCombo02")),
        FSoftObjectPath(TEXT("/Game/RamsterZ_FreeAnims_Volume1/AnimationSequence/Paired/Paired_PushShove_Vic.Paired_PushShove_Vic")),
        FSoftObjectPath(TEXT("/Game/RamsterZ_FreeAnims_Volume1/AnimationSequence/H2H/H2H_PunchCombo03.H2H_PunchCombo03")),
        FSoftObjectPath(TEXT("/Game/MC_Sample/Animations/Fight/am_Ready_Fight_01_Knockdown_A.am_Ready_Fight_01_Knockdown_A")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Combat/foley_punch_01.foley_punch_01")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Combat/foley_punch_02.foley_punch_02")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Combat/foley_punch_03.foley_punch_03"))
    };
    TArray<FSoftObjectPath> Found;
    for(const auto& Path:Paths)if(FPackageName::DoesPackageExist(Path.GetLongPackageName()))Found.Add(Path);
    if(Found.IsEmpty())return;
    UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Found),
        FStreamableDelegate::CreateWeakLambda(this,[this,Paths=MoveTemp(Paths)](){
            if(!ContactLibrary)return;
            ContactAssets.Reset(Paths.Num());
            for(const auto& Path:Paths)ContactAssets.Add(Path.ResolveObject());
            ContactLibrary->Pending=0;
        }));
}

bool ASLRunner::ContactPose(int32 Take,double Seconds,int32 Hand,FSLContactPose& Pose) const
{
    if(!ContactLibrary || Take<0 || Take>=FSLContactLibrary::MotionCount)return false;
    const auto& Strip=ContactLibrary->Moves[Take];
    if(!Strip.Ready)return false;
    const double T=FMath::Clamp(Strip.Peak+Seconds*Strip.Hz,0.,Strip.Keys.Num()-1.);
    const int32 I=FMath::FloorToInt32(T);
    const auto& A=Strip.Keys[I];
    const auto& B=Strip.Keys[FMath::Min(I+1,Strip.Keys.Num()-1)];
    const bool Mirror=Take!=2 && Take!=4 && Hand!=Strip.Side;
    for(int32 K=0;K<2;++K){
        const int32 J=Mirror?1-K:K;
        const FVector Flip(1.,Mirror?-1.:1.,1.);
        Pose.Upper[K]=FMath::Lerp(A.Upper[J],B.Upper[J],T-I)*Flip;
        Pose.Lower[K]=FMath::Lerp(A.Lower[J],B.Lower[J],T-I)*Flip;
    }
    Pose.Twist=FMath::Lerp(A.Twist,B.Twist,T-I)*(Mirror?-1.:1.);
    Pose.Lean=FMath::Lerp(A.Lean,B.Lean,T-I);
    return true;
}

void ASLRunner::PlayContactSound(FVector Location,int32 Variant)
{
    if(GetNetMode()!=NM_Standalone || !IsLocallyControlled())return;
    for(int32 J=0;J<3;++J){
        const int32 Id=FSLContactLibrary::MotionCount+(Variant+J)%3;
        if(!ContactAssets.IsValidIndex(Id))return;
        if(auto* Wave=Cast<USoundWave>(ContactAssets[Id].Get())){
            UGameplayStatics::PlaySoundAtLocation(this,Wave,Location,Variant==2?.58f:.43f,Variant==2?.94f:1.f);
            break;
        }
    }
}

// Replace the cabin pivot and discard the last wall contact before exposing the follow camera.
void USLFollowArm::SnapAfterRide()
{
    Recovery=seeker::BoomRecovery{};
    UpdateDesiredArmLocation(bDoCollisionTest,false,false,0.f);
}

FVector USLFollowArm::BlendLocations(const FVector& Desired, const FVector& Hit, bool bBlocked, float Dt)
{
    const FVector Safe = Super::BlendLocations(Desired, Hit, bBlocked, Dt);
    const auto* Pawn = Cast<APawn>(GetOwner());
    if (!Pawn || !Pawn->IsLocallyControlled()) return Safe;

    // Move only along the ray already swept by USpringArmComponent this frame.
    // Never interpolate between two world positions around a wall corner.
    const FVector Pivot = GetComponentLocation() + TargetOffset;
    const FVector Span = Safe - Pivot;
    const double Length = Span.Size();
    const double Allowed = Recovery.travel(Length, bBlocked, 1. - FMath::Exp(-11. * Dt));
    return Length > .001 && Allowed < Length ? Pivot + Span * (Allowed / Length) : Safe;
}

// The source rig faces +Y. Rotate chains, preserving bone lengths and finger poses.
// The visible body consumes this pose in the existing UEFN -> MetaHuman retarget pass.
void USLStrokeMesh::FinalizeBoneTransform()
{
    // These two source takes contain root travel without root extraction.
    // Keep all relative body motion, but let CharacterMovement alone move
    // the collision capsule. Never modify the shared animation asset.
    if(bRollInPlace && bNeedToFlipSpaceBaseBuffers){
        auto& Bones=GetEditableComponentSpaceTransforms();
        if(!Bones.IsEmpty()){
            const FVector Shift=-Bones[0].GetLocation();
            for(auto& Bone:Bones)Bone.AddToTranslation(Shift);
        }
    }
    if(Blend>.001 && bNeedToFlipSpaceBaseBuffers && GetSkeletalMeshAsset())
    {
        auto& Pose=GetEditableComponentSpaceTransforms();
        const FReferenceSkeleton& Ref=GetSkeletalMeshAsset()->GetRefSkeleton();
        const int32 N=FMath::Min(Ref.GetNum(),Pose.Num());
        auto Id=[&](const TCHAR* Name){return Ref.FindBoneIndex(FName(Name));};
        auto Turn=[&](int32 Joint,const FQuat& Rotation){
            if(Joint<0 || Joint>=N) return;
            const FVector Origin=Pose[Joint].GetLocation();
            const FQuat Q=FQuat::Slerp(FQuat::Identity,Rotation,Blend).GetNormalized();
            for(int32 K=Joint;K<N;++K){
                if(K!=Joint && !Ref.BoneIsChildOf(K,Joint)) continue;
                Pose[K].SetLocation(Origin+Q.RotateVector(Pose[K].GetLocation()-Origin));
                Pose[K].SetRotation((Q*Pose[K].GetRotation()).GetNormalized());
            }
        };
        auto Aim=[&](int32 A,int32 B,const FVector& Direction){
            if(A<0 || B<0 || A>=N || B>=N) return;
            const FVector Bone=Pose[B].GetLocation()-Pose[A].GetLocation();
            if(!Bone.IsNearlyZero() && !Direction.IsNearlyZero())
                Turn(A,FQuat::FindBetweenNormals(Bone.GetSafeNormal(),Direction.GetSafeNormal()));
        };
        auto Effector=[&](int32 Target,int32 Joint){
            if(Target>=0 && Joint>=0 && Target<N && Joint<N) Pose[Target]=Pose[Joint];
        };
        // Pedals and steering targets in the source skeleton's +Y forward coordinates.
        if(TravelPose!=0){
            const bool Cycle=TravelPose==1;
            const int32 RootHip=Id(TEXT("pelvis"));
            if(RootHip>=0 && RootHip<N){
                const FVector Pelvis=Pose[RootHip].GetLocation();
                const double Twist=Cycle?PedalLoad*FMath::Sin(Phase+.43):0.;
                const double Lean=Cycle?RiderBank:0.;
                const double Drive=Cycle?PedalLoad*(.064+.017*FMath::Cos(2.*Phase)):0.;
                Turn(Id(TEXT("spine_01")),FQuat(FVector::RightVector,Lean*.22+.047*Twist)*
                    FQuat(FVector::ForwardVector,Cycle?-.52-Drive:.07));
                if(Cycle)Turn(Id(TEXT("spine_03")),FQuat(FVector::UpVector,.054*Twist));
                Turn(Id(TEXT("neck_01")),FQuat(FVector::RightVector,Lean*.5-.04*Twist)*
                    FQuat(FVector::ForwardVector,Cycle?.42+Drive*.8:-.06));
                auto Solve=[&](int32 A,int32 B,int32 C,const FVector& Goal,const FVector& Pole){
                    if(A<0||B<0||C<0||A>=N||B>=N||C>=N) return;
                    const FVector Base=Pose[A].GetLocation(),Delta=Goal-Base,Dir=Delta.GetSafeNormal();
                    const double L=FVector::Dist(Base,Pose[B].GetLocation()),R=FVector::Dist(Pose[B].GetLocation(),Pose[C].GetLocation());
                    if(L<1. || R<1. || Dir.IsNearlyZero())return;
                    const double D=FMath::Clamp(Delta.Size(),FMath::Abs(L-R)+.1,L+R-.1);
                    const double X=(D*D+L*L-R*R)/(2.*D);
                    const FVector Bend=(Pole-Dir*FVector::DotProduct(Dir,Pole)).GetSafeNormal();
                    Aim(A,B,X*Dir+FMath::Sqrt(FMath::Max(0.,L*L-X*X))*Bend);
                    Aim(B,C,Base+D*Dir-Pose[B].GetLocation());
                };
                for(int J=0;J<2;++J){
                    const double T=Phase+J*UE_DOUBLE_PI, Side=J?-1.:1.;
                    const int32 Ankle=Id(J?TEXT("foot_r"):TEXT("foot_l")),Hand=Id(J?TEXT("hand_r"):TEXT("hand_l"));
                    // The pedal box is above the undertray even in a low
                    // coupe. Stretch the legs forward as the seat gets lower.
                    const double LowSeat=FMath::Clamp((55.-DriverHipHeight)/33.,0.,1.);
                    const FVector Boot=Cycle?FVector(12.*Side,9.+16.*FMath::Sin(T),-62.+16.*FMath::Cos(T)):
                        FVector(14.*Side,55.+14.*LowSeat,32.-DriverHipHeight);
                    Solve(Id(J?TEXT("thigh_r"):TEXT("thigh_l")),Id(J?TEXT("calf_r"):TEXT("calf_l")),Ankle,Pelvis+Boot,FVector(.09*Side,1.,.33));
                    Aim(Ankle,Id(J?TEXT("ball_r"):TEXT("ball_l")),FVector(0,1,Cycle?-.54:.12));
                    const FVector Grip=Cycle?FVector(24.*Side,49.,9.):FVector(15.*Side,35.,23.);
                    Solve(Id(J?TEXT("upperarm_r"):TEXT("upperarm_l")),Id(J?TEXT("lowerarm_r"):TEXT("lowerarm_l")),Hand,Pelvis+Grip,FVector(.42*Side,-.36,-1.));
                    Effector(Id(J?TEXT("ik_foot_r"):TEXT("ik_foot_l")),Ankle);
                    Effector(Id(J?TEXT("ik_hand_r"):TEXT("ik_hand_l")),Hand);
                }
            }
            Super::FinalizeBoneTransform();
            return;
        }
        const double Roll=.26*Pace*FMath::Sin(Phase+.32);
        Turn(Id(TEXT("spine_01")),FQuat(FVector::UpVector,Roll));
        Turn(Id(TEXT("neck_01")),FQuat(FVector::ForwardVector,.23+.54*Pace));
        Turn(Id(TEXT("head")),FQuat(FVector::UpVector,.54*Pace*FMath::Pow(FMath::Max(0.,FMath::Sin(Phase)),3.)-Roll*.6));
        for(int J=0;J<2;++J){
            const double Side=J?-1.:1.;
            const double T=Phase+J*UE_DOUBLE_PI;
            const double C=FMath::Cos(T),S=FMath::Sin(T);
            const double Recovery=FMath::Max(0.,-S);
            const double Beat=FMath::Sin(3.*T+.4);
            const int32 Arm=Id(J?TEXT("upperarm_r"):TEXT("upperarm_l"));
            const int32 Elbow=Id(J?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
            const int32 Wrist=Id(J?TEXT("hand_r"):TEXT("hand_l"));
            const int32 Hip=Id(J?TEXT("thigh_r"):TEXT("thigh_l"));
            const int32 Knee=Id(J?TEXT("calf_r"):TEXT("calf_l"));
            const int32 Ankle=Id(J?TEXT("foot_r"):TEXT("foot_l"));
            // Paddle while treading, then alternate the reach, catch, pull and recovery.
            Aim(Arm,Elbow,FMath::Lerp(FVector(Side*.83,.46+.23*C,-.50+.17*S),FVector(Side*(.19+.67*Recovery),S*.91,C),Pace));
            Aim(Elbow,Wrist,FMath::Lerp(FVector(Side*(.06+.55*S),.91,-.12+.27*C),FVector(Side*(.1+.29*Recovery),FMath::Sin(T+.48)+.63*Recovery,FMath::Cos(T+.48)+.31*Recovery),Pace));
            Aim(Hip,Knee,FMath::Lerp(FVector(Side*.41,.55+.39*S,-.88),FVector(Side*.085,.25*Beat,-1.),Pace));
            Aim(Knee,Ankle,FMath::Lerp(FVector(-Side*.12,-.62+.3*C,-.8),FVector(Side*.02,.27*FMath::Sin(3.*T-.5)-.16,-1.),Pace));
            Aim(Ankle,Id(J?TEXT("ball_r"):TEXT("ball_l")),FVector(Side*.08,.42,-1.));
            Effector(Id(J?TEXT("ik_foot_r"):TEXT("ik_foot_l")),Ankle);
            Effector(Id(J?TEXT("ik_hand_r"):TEXT("ik_hand_l")),Wrist);
        }
    }
    Super::FinalizeBoneTransform();
}

ASLRunner::ASLRunner(const FObjectInitializer& Initializer)
    : Super(Initializer.SetDefaultSubobjectClass<USLStrokeMesh>(ACharacter::MeshComponentName))
{
    GetMesh()->bEnableUpdateRateOptimizations=false;
    PrimaryActorTick.bCanEverTick = true;
    // Keep individual references in the default object for cooking. Never load the sample level.
    BernMotion = {
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Loop.M_Relaxed_Stand_Idle_Loop")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Relaxed_Walk_Loop_F.M_Relaxed_Walk_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Run/M_Neutral_Run_Loop_F.M_Neutral_Run_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Sprint/M_Neutral_Sprint_Loop_F.M_Neutral_Sprint_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Crouch_Idle_Loop.M_Neutral_Crouch_Idle_Loop")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Crouch/M_Neutral_Crouch_Loop_F.M_Neutral_Crouch_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Run_Lfoot.M_Neutral_Jump_F_Start_Run_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_Loop_Fall.M_Neutral_Jump_Loop_Fall")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin.SKM_UEFN_Mannequin")),
        FSoftObjectPath(TEXT("/Game/MetaHumans/Kellan/BP_Kellan.BP_Kellan_C")),
        FSoftObjectPath(TEXT("/Game/Blueprints/RetargetedCharacters/ABP_GenericRetarget.ABP_GenericRetarget_C")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Interactions/Bench/M_interaction_bench_idle_loop.M_interaction_bench_idle_loop")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Stand_Lfoot.M_Neutral_Jump_F_Start_Stand_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Sprint_Lfoot.M_Neutral_Jump_F_Start_Sprint_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Stand_Light_Lfoot.M_Neutral_Jump_F_Land_Stand_Light_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Run_Light_Lfoot.M_Neutral_Jump_F_Land_Run_Light_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Sprint_Light_Lfoot.M_Neutral_Jump_F_Land_Sprint_Light_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Stand_Heavy_Lfoot.M_Neutral_Jump_F_Land_Stand_Heavy_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Run_Heavy_Lfoot.M_Neutral_Jump_F_Land_Run_Heavy_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Sprint_Heavy_Lfoot.M_Neutral_Jump_F_Land_Sprint_Heavy_Lfoot")),
        FSoftObjectPath(TEXT("/MetaHumanCrowdContent/Animations/AS_MH_Neutral_Stand_Idle_Loop.AS_MH_Neutral_Stand_Idle_Loop")),
        FSoftObjectPath(TEXT("/MetaHumanCrowdContent/Animations/AS_Thumbs_Up.AS_Thumbs_Up")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Relaxed_Walk_Slope_up_Loop_F.M_Relaxed_Walk_Slope_up_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Relaxed_Walk_Slope_down_Loop_F.M_Relaxed_Walk_Slope_down_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Slide/M_Relaxed_Slide_FootOut_Into_Sprint_Lfoot.M_Relaxed_Slide_FootOut_Into_Sprint_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Slide/M_Relaxed_Slide_FootOut_Loop.M_Relaxed_Slide_FootOut_Loop")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Slide/M_Relaxed_Slide_FootOut_Out_Moving_Run.M_Relaxed_Slide_FootOut_Out_Moving_Run")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/LookAtPOI/LookAtPOI_test_relaxed_gesture_come_on_in.LookAtPOI_test_relaxed_gesture_come_on_in")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/LookAtPOI/LookAtPOI_test_relaxed_gesture_agree_v2.LookAtPOI_test_relaxed_gesture_agree_v2")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/LookAtPOI/LookAtPOI_test_relaxed_gesture_disagree_v2.LookAtPOI_test_relaxed_gesture_disagree_v2")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Break_v02.M_Relaxed_Stand_Idle_Break_v02")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Break_v05.M_Relaxed_Stand_Idle_Break_v05")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Break_v09.M_Relaxed_Stand_Idle_Break_v09")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Relaxed_Stand_Idle_Break_v12.M_Relaxed_Stand_Idle_Break_v12")),
        // 34/35: running grades. 36-41: left/right stops for walk, run, sprint.
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Run/M_Relaxed_Run_Slope_up_Loop_F.M_Relaxed_Run_Slope_up_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Run/M_Relaxed_Run_Slope_down_Loop_F.M_Relaxed_Run_Slope_down_Loop_F")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Relaxed_Walk_Stop_F_Lfoot.M_Relaxed_Walk_Stop_F_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Relaxed_Walk_Stop_F_Rfoot.M_Relaxed_Walk_Stop_F_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Run/M_Neutral_Run_Stop_F_Lfoot.M_Neutral_Run_Stop_F_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Run/M_Neutral_Run_Stop_F_Rfoot.M_Neutral_Run_Stop_F_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Sprint/M_Neutral_Sprint_Stop_F_Lfoot.M_Neutral_Sprint_Stop_F_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Sprint/M_Neutral_Sprint_Stop_F_Rfoot.M_Neutral_Sprint_Stop_F_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Stand_Rfoot.M_Neutral_Jump_F_Start_Stand_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Run_Rfoot.M_Neutral_Jump_F_Start_Run_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Sprint_Rfoot.M_Neutral_Jump_F_Start_Sprint_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Walk_Lfoot.M_Neutral_Jump_F_Start_Walk_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Start_Walk_Rfoot.M_Neutral_Jump_F_Start_Walk_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Stand_Light_Rfoot.M_Neutral_Jump_F_Land_Stand_Light_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Run_Light_Rfoot.M_Neutral_Jump_F_Land_Run_Light_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Sprint_Light_Rfoot.M_Neutral_Jump_F_Land_Sprint_Light_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Stand_Heavy_Rfoot.M_Neutral_Jump_F_Land_Stand_Heavy_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Run_Heavy_Rfoot.M_Neutral_Jump_F_Land_Run_Heavy_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Sprint_Heavy_Rfoot.M_Neutral_Jump_F_Land_Sprint_Heavy_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Walk_Light_Lfoot.M_Neutral_Jump_F_Land_Walk_Light_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Walk_Light_Rfoot.M_Neutral_Jump_F_Land_Walk_Light_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Walk_Heavy_Lfoot.M_Neutral_Jump_F_Land_Walk_Heavy_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Walk_Heavy_Rfoot.M_Neutral_Jump_F_Land_Walk_Heavy_Rfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Crouch_Idle_Break_v01.M_Neutral_Crouch_Idle_Break_v01")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Crouch_Idle_Break_v02.M_Neutral_Crouch_Idle_Break_v02")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Crouch_Idle_Break_v04.M_Neutral_Crouch_Idle_Break_v04")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Interactions/Bench/M_interaction_bench_into_F_Lfoot.M_interaction_bench_into_F_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Interactions/Bench/M_interaction_bench_out_to_stand.M_interaction_bench_out_to_stand")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Roll_Lfoot.M_Neutral_Jump_F_Land_Roll_Lfoot")),
        FSoftObjectPath(TEXT("/Game/Characters/UEFN_Mannequin/Animations/Jump/M_Neutral_Jump_F_Land_Roll_Rfoot.M_Neutral_Jump_F_Land_Roll_Rfoot"))
    };
    StepSources = {
        FSoftObjectPath(TEXT("/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_Grass_Surface.PSN_Grass_Surface")),
        FSoftObjectPath(TEXT("/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_Gravel_Surface.PSN_Gravel_Surface")),
        FSoftObjectPath(TEXT("/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_Leaves_Surface.PSN_Leaves_Surface")),
        FSoftObjectPath(TEXT("/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_WaterLight_Surface.PSN_WaterLight_Surface")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_walk_01.Foley_fs_1p_sneaker_concrete_walk_01")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_walk_02.Foley_fs_1p_sneaker_concrete_walk_02")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_walk_03.Foley_fs_1p_sneaker_concrete_walk_03")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_walk_04.Foley_fs_1p_sneaker_concrete_walk_04")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_run_01.Foley_fs_1p_sneaker_concrete_run_01")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_run_02.Foley_fs_1p_sneaker_concrete_run_02")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_run_03.Foley_fs_1p_sneaker_concrete_run_03")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_run_04.Foley_fs_1p_sneaker_concrete_run_04")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_land_01.Foley_fs_1p_sneaker_concrete_land_01")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_land_02.Foley_fs_1p_sneaker_concrete_land_02")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_land_03.Foley_fs_1p_sneaker_concrete_land_03")),
        FSoftObjectPath(TEXT("/Game/Audio/Foley/SoundWaves/Sneaker/Concrete/Foley_fs_1p_sneaker_concrete_land_04.Foley_fs_1p_sneaker_concrete_land_04"))
    };
    for(const TCHAR* Kind:{TEXT("WaterHeavy"),TEXT("SpecialABility"),TEXT("Sparks")}){
        StepSources.Emplace(FString::Printf(TEXT("/Game/A_Surface_Footstep/Niagara_FX/ParticleSystems/PSN_%s_Surface.PSN_%s_Surface"),Kind,Kind));
    }
    StepSources.Emplace(TEXT("/Game/A_Surface_Footstep/Niagara_FX/Materials/MI_Flame.MI_Flame"));
    bReplicates = true;
    bUseControllerRotationYaw = false;
    GetCapsuleComponent()->InitCapsuleSize(35, 90);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    GetMesh()->SetRelativeLocationAndRotation(FVector(0,0,-90), FRotator(0,-90,0));
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
    auto* Move = GetCharacterMovement();
    Move->GetNavAgentPropertiesRef().bCanCrouch = true;
    Move->MaxWalkSpeed = 828.f;
    Move->MaxWalkSpeedCrouched = 122.f;
    Move->MaxAcceleration = 2110.f;
    Move->GroundFriction = 7.8f;
    Move->BrakingDecelerationWalking = 1420.f;
    Move->BrakingFrictionFactor = 1.12f;
    Move->MinAnalogWalkSpeed = 0.f;
    JumpMaxCount=2;
    Move->JumpZVelocity=401.f;
    Move->bMaintainHorizontalGroundVelocity=false;
    Move->SetWalkableFloorAngle(47.f);
    Move->MaxSimulationTimeStep=.025f;
    // Cover a 400 ms frame plus rounding without an oversized final sweep.
    Move->MaxSimulationIterations=18;
    Move->PerchAdditionalHeight=30.f;
    Move->FallingLateralFriction=.13f;
    Move->AirControl = .345f;
    Move->GravityScale = 1.14f;
    Move->MaxStepHeight = 43.f;
    Move->bOrientRotationToMovement = true;
    Move->RotationRate = FRotator(0,480,0);
    Arm = CreateDefaultSubobject<USLFollowArm>(TEXT("Shoulder"));
    Arm->SetupAttachment(RootComponent);
    Arm->bUsePawnControlRotation = true;
    Arm->bDoCollisionTest = true;
    Arm->ProbeSize = 14;
    Arm->TargetArmLength = 255;
    Arm->TargetOffset = FVector(0,0,60);
    Arm->SocketOffset = FVector(0,38,0);
    Arm->bEnableCameraLag = true;
    Arm->bUseCameraLagSubstepping = true;
    Arm->CameraLagMaxTimeStep = 1.f / 90.f;
    Arm->CameraLagSpeed = 15;
    Arm->CameraLagMaxDistance = 25;
    View = CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    View->SetupAttachment(Arm, USpringArmComponent::SocketName);
    View->SetFieldOfView(78);
    // Protect sunlit limestone and allow a slower return into shadow.
    FPostProcessSettings& Grade = View->PostProcessSettings;
    Grade.bOverride_AutoExposureBias = true;
    // Extended luminance range in DefaultEngine.ini. Keep the dusk and station
    // interiors readable, and let sunlit façades meter without chasing the sky.
    Grade.bOverride_AutoExposureMethod=true;
    Grade.AutoExposureMethod=AEM_Histogram;
    Grade.bOverride_AutoExposureMinBrightness=true;
    Grade.AutoExposureMinBrightness=4.f;
    Grade.bOverride_AutoExposureMaxBrightness=true;
    Grade.AutoExposureMaxBrightness=13.5f;
    Grade.bOverride_HistogramLogMin=true;
    Grade.HistogramLogMin=-4.f;
    Grade.bOverride_HistogramLogMax=true;
    Grade.HistogramLogMax=16.f;
    Grade.AutoExposureBias = -.30f;
    Grade.bOverride_ScreenSpaceReflectionQuality=true;
    Grade.ScreenSpaceReflectionQuality=85.f;
    Grade.bOverride_ScreenSpaceReflectionMaxRoughness=true;
    Grade.ScreenSpaceReflectionMaxRoughness=.68f;
    Grade.bOverride_AmbientOcclusionIntensity=true;
    Grade.AmbientOcclusionIntensity=.78f;
    Grade.bOverride_AmbientOcclusionRadiusInWS=true;
    Grade.AmbientOcclusionRadiusInWS=true;
    Grade.bOverride_AmbientOcclusionRadius=true;
    Grade.AmbientOcclusionRadius=52.f;
    Grade.bOverride_AmbientOcclusionFadeDistance=true;
    Grade.AmbientOcclusionFadeDistance=3600.f;
    Grade.bOverride_AmbientOcclusionFadeRadius=true;
    Grade.AmbientOcclusionFadeRadius=1250.f;
    Grade.bOverride_AmbientOcclusionQuality=true;
    Grade.AmbientOcclusionQuality=82.f;
    Grade.bOverride_AutoExposureSpeedUp = true;
    Grade.AutoExposureSpeedUp = 3.5f;
    Grade.bOverride_AutoExposureSpeedDown = true;
    Grade.AutoExposureSpeedDown = 1.4f;
    Grade.bOverride_LocalExposureHighlightContrastScale = true;
    Grade.LocalExposureHighlightContrastScale = .61f;
    Grade.bOverride_LocalExposureShadowContrastScale=true;
    Grade.LocalExposureShadowContrastScale=.68f;
    Grade.bOverride_ColorGammaShadows=true;
    // Open shaded platforms without lifting the black point. Roll off
    // warm limestone highlights before boosting the painted midtones.
    Grade.ColorGammaShadows=FVector4(1.018,1.012,1.,1.086);
    Grade.bOverride_ColorSaturationShadows=true;
    Grade.ColorSaturationShadows=FVector4(1.,1.,1.,.88);
    Grade.bOverride_ColorSaturationMidtones=true;
    Grade.ColorSaturationMidtones=FVector4(1.014,1.02,1.008,1.04);
    Grade.bOverride_ColorSaturationHighlights=true;
    Grade.ColorSaturationHighlights=FVector4(1.,1.,1.,.9);
    Grade.bOverride_AutoExposureLowPercent=true;
    Grade.AutoExposureLowPercent=62.f;
    Grade.bOverride_AutoExposureHighPercent=true;
    Grade.AutoExposureHighPercent=89.f;
    Grade.bOverride_WhiteTemp = true;
    Grade.WhiteTemp = 6620.f;
    Grade.bOverride_ColorSaturation=true;
    Grade.ColorSaturation=FVector4(1.f,1.f,1.f,1.13f);
    // Keep daylight neutral on stone, cool indirect fill and warm window highlights.
    Grade.bOverride_ColorContrast=true;
    Grade.ColorContrast=FVector4(1.f,1.f,1.f,1.025f);
    Grade.bOverride_ColorContrastMidtones=true;
    Grade.ColorContrastMidtones=FVector4(1.f,1.f,1.f,1.055f);
    Grade.bOverride_ColorGainShadows=true;
    Grade.ColorGainShadows=FVector4(.992f,1.006f,1.023f,1.04f);
    Grade.bOverride_ColorGainHighlights=true;
    Grade.ColorGainHighlights=FVector4(1.012f,1.006f,.992f,.97f);
    Grade.bOverride_VignetteIntensity=true;
    Grade.VignetteIntensity=.16f;
    Grade.bOverride_BloomIntensity = true;
    Grade.BloomIntensity = .34f;
    Grade.bOverride_BloomThreshold=true;
    Grade.BloomThreshold=.91f;
    CreateDefaultSubobject<USLFootstepComponent>(TEXT("Footsteps"));
}

namespace
{
// Kellan's material instances already reference these five colour maps.
// Keep the process local to this avatar. Don't flush the world or stall other players.
void WarmKellanColours(UWorld* World, AActor* Person)
{
    if (!World || !FApp::CanEverRender() || World->GetNetMode() == NM_DedicatedServer) return;
    const TCHAR* const Paths[] = {
        TEXT("/Game/MetaHumans/Kellan/Body/Textures/T_Torso_BaseColor.T_Torso_BaseColor"),
        TEXT("/Game/MetaHumans/Kellan/Body/Textures/T_Legs_BaseColor.T_Legs_BaseColor"),
        TEXT("/Game/MetaHumans/Kellan/Body/Textures/T_Body_BaseColor.T_Body_BaseColor"),
        TEXT("/Game/MetaHumans/Kellan/Face/Textures/T_HeadLOD1_BaseColor.T_HeadLOD1_BaseColor"),
        TEXT("/Game/MetaHumans/Kellan/Body/Textures/T_Feet_BaseColor.T_Feet_BaseColor")
    };
    TArray<UTexture*> Colours;
    Colours.Reserve(UE_ARRAY_COUNT(Paths));
    for (const TCHAR* Path : Paths)
        if (UTexture2D* Map = FindObject<UTexture2D>(nullptr, FStringView(Path)))
            Colours.Add(Map);

#if WITH_EDITOR
    // PrestreamTextures would finish every map on each mesh, including masks and normals.
    // Only the standalone -game startup may wait for this small subset before the first tick.
    const bool bStartup = World->WorldType == EWorldType::Game &&
        World->GetNetMode() == NM_Standalone && !World->HasBegunPlay();
    const double Start = FPlatformTime::Seconds();
    FTextureCompilingManager& Compiler = FTextureCompilingManager::Get();
    for (UTexture* Map : Colours)
        Compiler.RequestPriorityChange(Map, EQueuedWorkPriority::Highest);
    if (bStartup) Compiler.FinishCompilation(Colours);
#if PLATFORM_MAC
    // A ready albedo alone does not make the shader ready. Only wait on
    // the player's actual slots and the already loaded first-view surfaces.
    // No full shader/texture flush, no waiting during travel or respawns.
    if(bStartup && Person){
        TArray<FMaterial*> Pending;
        auto IncludeMaterial=[&](UMaterialInterface* Mat){
            if(!Mat)return;
            if(auto* Resource=Mat->GetMaterialResource(GMaxRHIShaderPlatform))
                if(!Resource->IsCompilationFinished())Pending.AddUnique(Resource);
        };
        TInlineComponentArray<USkeletalMeshComponent*> Parts(Person);
        for(auto* Part:Parts)if(Part && Part->GetSkeletalMeshAsset())
            for(int32 Slot=0;Slot<Part->GetNumMaterials();++Slot)IncludeMaterial(Part->GetMaterial(Slot));
        for(const TCHAR* Family : { TEXT("Commons"),TEXT("ClayRoof"),TEXT("Sandstone"),TEXT("Setts"),
            TEXT("Lime"),TEXT("Grey"),TEXT("Shop"),TEXT("DeepGlass"),TEXT("Oak"),TEXT("Pine") }){
            const FString Path=FString::Printf(TEXT("/Game/Seekerland/Materials/M_Bern%s_V3.M_Bern%s_V3"),Family,Family);
            IncludeMaterial(FindObject<UMaterialInterface>(nullptr,FStringView(Path)));
        }
        if(Pending.Num()>0)FMaterial::FinishCompilation(TEXT("Seekerland first view"),Pending);
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_INITIAL_SHADERS jobs=%d"),Pending.Num());
    }
#endif
    UE_LOG(LogTemp, Display, TEXT("SL_AVATAR_COLOURS found=%d expected=%d startup=%d ms=%.2f"),
        Colours.Num(), int32(UE_ARRAY_COUNT(Paths)), int32(bStartup), (FPlatformTime::Seconds()-Start)*1000.);
#endif
    for (UTexture* Map : Colours) Map->SetForceMipLevelsToBeResident(12.f);
}
}

void ASLRunner::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && GetNetMode() != NM_Standalone)
        GetCharacterMovement()->DisableMovement();
    FString MeshPath, AnimPath;
    GConfig->GetString(TEXT("Seekerland.Avatar"), TEXT("Mesh"), MeshPath, GGameIni);
    GConfig->GetString(TEXT("Seekerland.Avatar"), TEXT("Animation"), AnimPath, GGameIni);
    auto* Body = (MeshPath.IsEmpty() || !FPackageName::DoesPackageExist(FSoftObjectPath(MeshPath).GetLongPackageName())) ? nullptr : LoadObject<USkeletalMesh>(nullptr, *MeshPath);
    auto* Anim = (!Body || AnimPath.IsEmpty()) ? nullptr : LoadClass<UAnimInstance>(nullptr, *AnimPath);
    if (Body && Anim)
    {
        GetMesh()->SetSkeletalMesh(Body);
        GetMesh()->SetAnimInstanceClass(Anim);
        bHasAvatar = GetMesh()->GetAnimInstance() != nullptr;
    }

    // The source skeleton owns locomotion. The attached human follows through Epic's IK retargeter.
    if (!bHasAvatar && GetNetMode()!=NM_DedicatedServer && BernMotion.Num() >= 20 &&
        FPackageName::DoesPackageExist(BernMotion[9].GetLongPackageName()))
    {
        for (const auto& Path : BernMotion)
            BernLoaded.Add(FPackageName::DoesPackageExist(Path.GetLongPackageName())?Path.TryLoad():nullptr);
        USkeletalMesh* SourceMesh = Cast<USkeletalMesh>(BernLoaded[8].Get());
        UClass* Visual = Cast<UClass>(BernLoaded[9].Get());
        UClass* Retarget = Cast<UClass>(BernLoaded[10].Get());
        if (SourceMesh && Visual && Visual->IsChildOf(AActor::StaticClass()) && Retarget &&
            Retarget->IsChildOf(UAnimInstance::StaticClass()) && Cast<UAnimSequence>(BernLoaded[0].Get()))
        {
            GetMesh()->SetSkeletalMeshAsset(SourceMesh);
            GetMesh()->SetHiddenInGame(true,false);
            GetMesh()->SetCastShadow(false);
            GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
            UpdateStreetMotion();
            StreetLook = NewObject<UChildActorComponent>(this,TEXT("StreetLook"));
            StreetLook->SetupAttachment(GetMesh());
            StreetLook->SetChildActorClass(Visual);
            StreetLook->RegisterComponent();
            if (AActor* Person = StreetLook->GetChildActor())
            {
                Person->SetActorEnableCollision(false);
                Person->SetActorRelativeTransform(FTransform::Identity);
                TInlineComponentArray<USkeletalMeshComponent*> Pieces(Person);
                for (auto* Part : Pieces)
                {
                    if (!Part || !Part->GetSkeletalMeshAsset()) continue;
                    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                    if (Part->GetName().Equals(TEXT("Body"),ESearchCase::IgnoreCase) ||
                        Part->GetSkeletalMeshAsset()->GetName()==TEXT("m_med_nrw_body"))
                    {
                        Part->ComponentTags.AddUnique(FName(TEXT("RTG_UEFN_to_Metahuman_nrw")));
                        Part->AddTickPrerequisiteComponent(GetMesh());
                        Part->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
                        Part->SetAnimInstanceClass(Retarget);
                        Part->InitAnim(true);
                        bHasAvatar = Part->GetAnimInstance()!=nullptr;
                    }
                }
                if (!bHasAvatar) Person->SetActorHiddenInGame(true);
                UE_LOG(LogTemp,Display,TEXT("SL_STREET human=%d parts=%d clips=%d"),int32(bHasAvatar),Pieces.Num(),BernLoaded.Num()-5);
            }
        }
    }
    if (bHasAvatar && StreetLook)
    {
        if (GetNetMode() == NM_Standalone || IsLocallyControlled()) WarmKellanColours(GetWorld(),StreetLook->GetChildActor());
        Rig.length = Rig.preferred = SavedDistance = 358.;
        Arm->TargetArmLength = 358.f;
        bCloseView = false;
    }
    if (!bHasAvatar)
    {
        bCloseView=true;
        Rig.preferred=Rig.length=12.;
        Rig.shoulder=0.;
        Arm->TargetArmLength=12.f;
        Arm->SocketOffset=FVector::ZeroVector;
    }
    if (!bHasAvatar) UE_LOG(LogTemp, Warning, TEXT("SL: avatar missing or incompatible. Exploration only."));
}


double ASLRunner::GroundGrade() const
{
    const auto* Motor=GetCharacterMovement();
    if(!Motor || !Motor->IsMovingOnGround() || !Motor->CurrentFloor.IsWalkableFloor()) return 0.;
    // Project the uphill direction on the direction of travel, ignoring side slopes.
    const FVector N=Motor->CurrentFloor.HitResult.ImpactNormal;
    return -FVector::DotProduct(N,GetVelocity().GetSafeNormal2D())/FMath::Max(.5,double(N.Z));
}

bool ASLRunner::IsSliding() const
{
    return SlideDuration>0. && GetWorld()->GetTimeSeconds()-SlideStart<SlideDuration &&
        !bSeated && !bIsCrouched && !bPhone && GetCharacterMovement()->IsMovingOnGround();
}

void ASLRunner::StartSlide()
{
    SlideAlong=GetVelocity().GetSafeNormal2D();
    SlideEntry=FMath::Clamp(GetVelocity().Size2D(),410.,828.);
    SlideStart=GetWorld()->GetTimeSeconds();
    SlideDuration=1.12+FMath::Clamp(-GroundGrade()*1.8,-.24,.58);
    if(IsLocallyControlled()) UE_LOG(LogTemp,Display,TEXT("SL_SLIDE entry=%.0f grade=%.3f seconds=%.2f"),SlideEntry,GroundGrade(),SlideDuration);
}

void ASLRunner::ServerSlide_Implementation()
{
    if(bInRiver || !AllowsMovement() || bSeated || bIsCrouched || !GetCharacterMovement()->IsMovingOnGround() ||
       GetVelocity().Size2D()<470. || GetWorld()->GetTimeSeconds()-SlideStart<2.) return;
    StartSlide();
    ShowSlide();
}

void ASLRunner::ShowSlide_Implementation()
{
    if(!HasAuthority() && !IsLocallyControlled() && GetVelocity().Size2D()>170.) StartSlide();
}

void ASLRunner::Landed(const FHitResult& Hit)
{
    // The movement component still has the impact velocity here, even
    // when the previous render tick was well above the ground.
    if(GetVelocity().Z < -230. && !bInRiver){
        FallRate=FMath::Min(FallRate,double(GetVelocity().Z));
        bAirClip=true;
    }
    Super::Landed(Hit);
}

bool ASLRunner::IsRolling() const
{
    return RollSlot!=INDEX_NONE && GetWorld()->GetTimeSeconds()-RollAt<RollDuration &&
        !bInRiver && !bSeated && !bIsCrouched && !bPhone && !bMap && !bJoinAddress &&
        !ActorHasTag(TEXT("SLMounted")) && GetCharacterMovement()->IsMovingOnGround();
}

bool ASLRunner::RollPath(double Distance) const
{
    const auto* Capsule=GetCapsuleComponent();
    const double Half=Capsule->GetScaledCapsuleHalfHeight();
    FVector Foot=GetActorLocation()-FVector(0,0,Half);
    const FVector Lift(0,0,Half);
    FCollisionQueryParams Query(NAME_None,false,this);
    const auto Space=FCollisionShape::MakeCapsule(Capsule->GetScaledCapsuleRadius()+3.f,float(Half-10.));
    // Follow the grade in short steps. A single sweep along the chord can
    // miss the gap behind a parapet or reject a gentle uphill pavement.
    const int Count=FMath::CeilToInt(Distance/42.);
    for(int I=0;I<Count;++I){
        const FVector Next=Foot+RollAlong*(Distance/Count);
        FHitResult Ground;
        if(!GetWorld()->LineTraceSingleByChannel(Ground,Next+FVector(0,0,22.),Next-FVector(0,0,22.),
                ECC_Visibility,Query) || Ground.ImpactNormal.Z<.94 ||
                FMath::Abs(Ground.ImpactPoint.Z-Foot.Z)>13.)return false;
        double River=0.;
        if(SLRegion::Aare::Surface(Ground.ImpactPoint,false,River) ||
           GetWorld()->SweepTestByChannel(Foot+Lift,Ground.ImpactPoint+Lift,FQuat::Identity,ECC_Pawn,Space,Query))return false;
        Foot=Ground.ImpactPoint;
    }
    return true;
}

// A safe off-board landing has already been chosen by the vehicle. Transfer
// momentum through CharacterMovement so walls, ledges and water still matter.
void ASLRunner::BailOut(const FVector& Velocity)
{
    if(Velocity.ContainsNaN() || ActorHasTag(TEXT("SLMounted")) || bSeated || bInRiver ||
       GetNetMode()!=NM_Standalone)return;
    auto* Move=GetCharacterMovement();
    if(!Move)return;
    EndRoll(); StopJumping(); BufferedJump=0.f; SlideDuration=0.; SprintHopTime=0.f;
    const double Speed=Velocity.Size2D();
    const FVector Direction=Velocity.GetSafeNormal2D();
    const FVector Impulse=Direction*FMath::Min(1150.,Speed)+FVector::UpVector*FMath::Clamp(Velocity.Z,215.,350.);
    if(Speed>120.)SetActorRotation(Direction.Rotation());
    BailUntil=GetWorld()->GetTimeSeconds()+1.9;
    Move->SetMovementMode(MOVE_Falling);
    LaunchCharacter(Impulse,true,true);
    UE_LOG(LogTemp,Display,TEXT("SL_BAIL entry=%.2f launch=%.2f"),Speed,Impulse.Size2D());
}

void ASLRunner::Burst(int32 Index,const FVector& Origin,double Scale)
{
    if(!IsLocallyControlled() || !FApp::CanEverRender() || GetNetMode()==NM_DedicatedServer ||
       !SurfaceFX.IsValidIndex(Index))return;
    auto* System=SurfaceFX[Index].Get();
    if(System && System->IsReadyToRun())
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,System,Origin,GetActorRotation(),
            FVector(Scale),true,true,ENCPoolMethod::AutoRelease,true);
}

bool ASLRunner::StartRoll(bool FromSlide)
{
    const double Now=GetWorld()->GetTimeSeconds();
    auto* Motor=GetCharacterMovement();
    const double Speed=GetVelocity().Size2D();
    if(Now-RollAt<1.35 || !AllowsMovement() || bPhone || bMap || bJoinAddress || bSeated || bInRiver ||
       bIsCrouched || ActorHasTag(TEXT("SLMounted")) || !Motor->IsMovingOnGround() ||
       !Motor->CurrentFloor.IsWalkableFloor() || BufferedJump>0.f || Speed<180. ||
       (FromSlide?!IsSliding():HadImpact<640.))return false;
    int32 Slot=62;
    if(GetNetMode()!=NM_DedicatedServer){
        const auto* Source=GetMesh()->GetSkeletalMeshAsset();
        if(!Source || !GetMesh()->GetSingleNodeInstance() || !StreetLook || !bHasAvatar)return false;
        if(GetMesh()->GetSocketLocation(TEXT("foot_r")).Z<GetMesh()->GetSocketLocation(TEXT("foot_l")).Z)Slot=63;
        auto Compatible=[&](int32 Id){
            const auto* Clip=BernLoaded.IsValidIndex(Id)?Cast<UAnimSequence>(BernLoaded[Id].Get()):nullptr;
            return Clip && Clip->GetSkeleton()==Source->GetSkeleton() && Clip->GetPlayLength()>2.1f;
        };
        if(!Compatible(Slot)){
            Slot=Slot==62?63:62;
            if(!Compatible(Slot))return false;
        }
    }
    RollAlong=GetVelocity().GetSafeNormal2D();
    RollEntry=FMath::Min(Speed,455.);
    const double Duration=FromSlide?.81:.91;
    const double Travel=(RollEntry+FMath::Min(RollEntry,220.))*.5*Duration;
    if(!RollPath(Travel+95.))return false;
    RollAt=Now;RollDuration=Duration;RollSlot=Slot;
    SlideDuration=0.; StopTake=GestureClip=-1;
    if(IsLocallyControlled())UE_LOG(LogTemp,Display,TEXT("SL_ROLL slide=%d slot=%d speed=%.1f impact=%.1f"),
        int32(FromSlide),Slot,Speed,FromSlide?0.:HadImpact);
    return true;
}

void ASLRunner::EndRoll()
{
    RollSlot=INDEX_NONE;
    if(auto* Driver=Cast<USLStrokeMesh>(GetMesh()))Driver->bRollInPlace=false;
}

void ASLRunner::ServerRoll_Implementation()
{
    if(StartRoll(true))ShowRoll();
}

void ASLRunner::ShowRoll_Implementation()
{
    if(!HasAuthority() && !IsLocallyControlled())StartRoll(true);
}

// Survey elevations represent the water surface. Keep authoritative capsule collision
// and normal network prediction, offset only the retargeted body to its waterline.
void ASLRunner::UpdateRiver(float Dt)
{
    auto* Motor=GetCharacterMovement();
    const FVector Foot=GetActorLocation()-FVector(0,0,GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
    double SurfaceZ=RiverZ;
    const bool Wet=!bSeated && Motor->IsMovingOnGround() && SLRegion::Aare::Surface(Foot,bInRiver,SurfaceZ);
    // A map jump can finish on dry pavement after a fall or slide. Discard its stale impulse.
    if(Motor->bJustTeleported && Motor->bForceNextFloorCheck && Motor->IsMovingOnGround() && Motor->Velocity.IsNearlyZero()){
        BufferedJump=0.f; SlideDuration=0.; PreviousZSpeed=0.; Landing=0.;
        GroundedAt=-20.; FallRate=0.; bAirClip=false;
    }
    if(Wet!=bInRiver){
        bInRiver=Wet;
        Motor->MaxWalkSpeed=Wet?388.f:828.f;
        Motor->MaxAcceleration=Wet?545.f:2110.f;
        Motor->GroundFriction=Wet?2.45f:7.8f;
        Motor->BrakingDecelerationWalking=Wet?245.f:1420.f;
        BufferedJump=0.f; SlideDuration=0.; PreviousZSpeed=0.; Landing=0.;
        GroundedAt=-20.; FallRate=0.; bAirClip=false;
        BailUntil=-1.;
        if(Wet){
            StopJumping(); if(bIsCrouched) UnCrouch();
            if(!Motor->bJustTeleported){
                Burst(4,FVector(Foot.X,Foot.Y,SurfaceZ+2.),.44+.32*FMath::Min(1.,GetVelocity().Size2D()/828.));
                SwimBurstAt=GetWorld()->GetTimeSeconds()+.35;
            }
        }
        if(IsLocallyControlled()) UE_LOG(LogTemp,Display,TEXT("SL_AARE wet=%d foot=%.1f level=%.1f pos=%s"),int32(Wet),Foot.Z,SurfaceZ,*Foot.ToCompactString());
    }
    if(Wet) RiverZ=SurfaceZ;
    auto* Driver=Cast<USLStrokeMesh>(GetMesh());
    if(!StreetLook || !Driver || (!Wet && Driver->Blend<=0.)) return;
    const double Alpha=1.-FMath::Exp(-9.*Dt);
    const double PaceTarget=FMath::SmoothStep(8.,155.,GetVelocity().Size2D());
    Driver->Pace+=(PaceTarget-Driver->Pace)*Alpha;
    Driver->Blend+=((Wet?1.:0.)-Driver->Blend)*Alpha;
    if(!Wet && (Driver->Blend<.002 || bSeated || FMath::Abs(RiverZ-Foot.Z)>110.)){
        Driver->Pace=0.; Driver->Blend=0.; StreetLook->SetRelativeTransform(FTransform::Identity);return;
    }
    const double SpeedAlpha=FMath::Clamp(GetVelocity().Size2D()/388.,0.,1.);
    const double OldCycle=Driver->Phase;
    Driver->Phase=FMath::Fmod(Driver->Phase+2.*UE_DOUBLE_PI*Dt*(.36+.91*SpeedAlpha),2.*UE_DOUBLE_PI);
    // One splash per actual hand entry, with no trail when treading water.
    if(Wet && SpeedAlpha>.23 && Driver->Blend>.65 && GetWorld()->GetTimeSeconds()>=SwimBurstAt &&
       ((OldCycle<UE_DOUBLE_PI)!=(Driver->Phase<UE_DOUBLE_PI))){
        FVector Hand=Foot+GetActorForwardVector()*55.+GetActorRightVector()*(Driver->Phase<UE_DOUBLE_PI?33.:-33.);
        Hand.Z=SurfaceZ+2.;
        Burst(3,Hand,.19+.22*SpeedAlpha);
        SwimBurstAt=GetWorld()->GetTimeSeconds()+.22;
    }
    const double Cycle=Driver->Phase, A=Driver->Blend, B=Driver->Pace;
    const FQuat Tilt(-FVector::ForwardVector,A*(.28+.94*B));
    const FVector Hip=Driver->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
    const double Bob=2.4*FMath::Sin(Cycle*2.-.33)+1.1*FMath::Sin(Cycle);
    const double Water=RiverZ-Driver->GetComponentLocation().Z;
    const FVector Target(1.85*B*FMath::Sin(Cycle),-27.*B,Water-52.+40.*B+Bob);
    StreetLook->SetRelativeLocationAndRotation(FMath::Lerp(Hip,Target,A)-Tilt.RotateVector(Hip),Tilt);
}

namespace
{
// Each pair is left/right, with the contact time from the source take in seconds.
// A cooked sequence may omit the editor's Foley marker.
struct FSLFootContact { int32 Slot; float Seconds; };
constexpr FSLFootContact SLFootTakes[3][4][2] = {
    // stand, walk, run, sprint
    { {{12,.3770f},{42,.1135f}}, {{45,.5722f},{46,.5434f}}, {{6,.3167f},{43,.3211f}}, {{13,.3496f},{44,.3496f}} },
    { {{14,.5378f},{47,.5147f}}, {{53,.5056f},{54,.5055f}}, {{15,.4995f},{48,.5207f}}, {{16,.5043f},{49,.4785f}} },
    { {{17,.9782f},{50,1.0300f}}, {{55,1.0070f},{56,1.0171f}}, {{18,1.0032f},{51,1.0163f}}, {{19,.9891f},{52,.9961f}} }
};

constexpr bool SLIsLift(int32 Slot)
{
    return Slot==6 || Slot==12 || Slot==13 || (Slot>=42 && Slot<=46);
}

constexpr bool SLIsLanding(int32 Slot)
{
    return (Slot>=14 && Slot<=19) || (Slot>=47 && Slot<=56);
}

float SLTakeStart(const UAnimSequence& Sequence, int32 Slot, float StridePhase)
{
    const float Length=Sequence.GetPlayLength();
    if(Slot==62 || Slot==63){
        // The right-foot take labels the later shoulder contact as another
        // landing. Start at the first foot contact, also in stripped cooks.
        float First=Length;
        static const FName Contact(TEXT("FoleyEvent: Land"));
        for(const auto& Mark:Sequence.Notifies)
            if(Mark.NotifyName==Contact && Mark.GetTriggerTime()>.5f)
                First=FMath::Min(First,Mark.GetTriggerTime());
        return (First<Length?First:Slot==62?1.02172f:1.02850f)-.018f;
    }
    if(Slot>=36 && Slot<=41){
        // Walk: end of exclusion interval. Run/sprint: centre of branch-in window.
        constexpr float Entry[]={.8747f,.9085f,.7153f,.7299f,.5082f,.5883f};
        return FMath::Min(Entry[Slot-36],Length);
    }
    if(!SLIsLift(Slot) && !SLIsLanding(Slot)) return StridePhase*Length;
    static const FName LiftMark(TEXT("FoleyEvent: Jump"));
    static const FName TouchMark(TEXT("FoleyEvent: Land"));
    const bool Lift=SLIsLift(Slot);
    const auto Entry=[&](float Contact){
        return FMath::Clamp(Contact-(Lift?.055f:.018f),0.f,Length);
    };
    for(const auto& Mark:Sequence.Notifies){
        if(Mark.NotifyName==(Lift?LiftMark:TouchMark) && Mark.GetTriggerTime()>0.f && Mark.GetTriggerTime()<Length)
            return Entry(Mark.GetTriggerTime());
    }
    for(const auto& Group:SLFootTakes)
        for(const auto& Pair:Group)
            for(const auto& Take:Pair)
                if(Take.Slot==Slot) return Entry(Take.Seconds);
    return 0.f;
}
}

void ASLRunner::UpdateStreetMotion()
{
    if (BernLoaded.Num() < 27) return;
    auto* Node = GetMesh()->GetSingleNodeInstance();
    if (!Node) return;
    const double Speed = GetVelocity().Size2D();
    int32 Index = 0;
    float Rate = 1.f;
    const double Now=GetWorld()->GetTimeSeconds();
    const bool Air=GetCharacterMovement()->IsFalling();
    const double Delta=GetWorld()->GetDeltaSeconds();
    PitchGrade=FMath::FInterpTo(PitchGrade,Speed>25.?GroundGrade():0.,Delta,8.);
    if(Air) FallRate=FMath::Min(FallRate,double(GetVelocity().Z));
    const bool Bail=Now<BailUntil;
    const bool JustLanded=bAirClip && !Air && (FallRate<-230. || Bail) && !bInRiver;
    if(JustLanded){
        GroundedAt=Now; HadImpact=-FallRate;
        if(Bail){
            BailUntil=-1.;
            // Horizontal energy matters after a low exit as well as vertical speed.
            HadImpact=FMath::Sqrt(HadImpact*HadImpact+FMath::Square(Speed*1.3));
            if(Speed>240.)HadImpact=FMath::Max(640.,HadImpact);
        }
        if(HadImpact>=640.)StartRoll(false);
    }
    if(!Air || bInRiver) FallRate=0.;
    bAirClip=Air;
    const double Elapsed=Now-GroundedAt;
    const bool Heavy=HadImpact>560.;
    const auto Clip=[this](int32 Slot)->UAnimSequence*{
        return BernLoaded.IsValidIndex(Slot)?Cast<UAnimSequence>(BernLoaded[Slot].Get()):nullptr;
    };
    const auto LowerRight=[this](){
        return GetMesh()->GetSocketLocation(TEXT("foot_r")).Z<GetMesh()->GetSocketLocation(TEXT("foot_l")).Z;
    };
    const auto PickContact=[&](int32 Group){
        const int32 Gait=Speed<50.?0:Speed<215.?1:Speed<478.?2:3;
        const auto& Pair=SLFootTakes[Group][Gait];
        const int32 Side=int32(LowerRight());
        if(Clip(Pair[Side].Slot)) return Pair[Side].Slot;
        if(Clip(Pair[1-Side].Slot)) return Pair[1-Side].Slot;
        return SLFootTakes[Group][2][0].Slot;
    };
    const bool StandContact=StreetClip==14 || StreetClip==17 || StreetClip==47 || StreetClip==50;
    const double ContactDuration=StandContact?(Heavy?.51:.27):(Heavy?.285:.152);
    const double Previous=SeatOffset;
    SeatOffset=FMath::FInterpTo(SeatOffset,bSeated?1.:0.,double(GetWorld()->GetDeltaSeconds()),13.);
    if(StreetLook && !bInRiver && (SeatOffset>0. || Previous>0.)){
        // Source local Y points forward. The capsule stays in front of the collision bench.
        const FVector Hip=GetMesh()->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
        const bool Fit=Hip.Z>28. && Hip.Z<86. && FMath::Abs(Hip.Y)<180.;
        const double Height=Fit?57.-Hip.Z:0.;
        const double Reach=Fit?-67.-Hip.Y:-50.;
        StreetLook->SetRelativeLocation(FVector(0.,Reach*SeatOffset,Height*SeatOffset));
        if(Previous<.98 && SeatOffset>=.98 && IsLocallyControlled()) UE_LOG(LogTemp,Display,TEXT("SL_SEAT player height=%.1f reach=%.1f"),Hip.Z,Reach);
    }
    if(bInRiver) Index=0;
    else if(bSeated) Index=11;
    else if(Air){
        if(GetVelocity().Z<=-32. || (GetVelocity().Z<=0. && !SLIsLift(StreetClip))) Index=7;
        else Index=SLIsLift(StreetClip)?StreetClip:PickContact(0);
    }
    else if(IsRolling())Index=RollSlot;
    else if(IsSliding() && Speed>110.){
        const double Since=Now-SlideStart;
        Index=Since<.36?24:(SlideDuration-Since<.32?26:25);
    }
    else if(!bIsCrouched && (JustLanded || (SLIsLanding(StreetClip) && Elapsed<ContactDuration))){
        // Lock the take until recovery ends. Slowing down must never replay contact.
        Index=JustLanded?PickContact(Heavy?2:1):StreetClip;
    }
    else if (bIsCrouched) { Index = Speed>9. ? 5 : 4; if (Index==5) Rate=float(Speed/125.); }
    else if (Speed > (StreetClip==3 ? 478. : 530.)) { Index=3; Rate=float(Speed/662.); }
    else if (Speed > ((StreetClip==2 || StreetClip==34 || StreetClip==35) ? 181. : 215.)) {
        const double Threshold=(StreetClip==34 || StreetClip==35)?.046:.088;
        Index=PitchGrade>Threshold?34:PitchGrade<-Threshold?35:2;
        Rate=float(Speed/355.);
    }
    else if (Speed > 10.) {
        const double Threshold=(StreetClip==22 || StreetClip==23)?.042:.078;
        Index=PitchGrade>Threshold?22:PitchGrade<-Threshold?23:1;
        Rate=float(Speed/149.);
    }
    // Select the stop on the lower shoe. Do not replay the stop on speed
    // threshold changes. New intent, slides, water or jumps cancel it at once.
    const auto* Motor=GetCharacterMovement();
    const bool CanBrake=!Air && !bInRiver && !bSeated && !bIsCrouched && !bPhone &&
        !IsSliding() && !IsRolling() && Elapsed>.52 && GestureClip<0 && AllowsMovement() &&
        IsLocallyControlled() && Motor->IsMovingOnGround() && !Motor->bJustTeleported &&
        Motor->GetCurrentAcceleration().SizeSquared2D()<1.;
    if(!CanBrake || Speed>LastTravelSpeed+8.)StopTake=-1;
    else if(StopTake<0 && LastTravelSpeed>94. && LastTravelSpeed-Speed>5. && Delta<.12){
        const bool Right=LowerRight();
        const int StopIndex=(LastTravelSpeed>480.?40:LastTravelSpeed>206.?38:36)+int(Right);
        if(BernLoaded.IsValidIndex(StopIndex)){
            if(const auto* Stop=Cast<UAnimSequence>(BernLoaded[StopIndex].Get())){
                StopTake=StopIndex;
                StopUntil=Now+FMath::Min(double(Stop->GetPlayLength())/1.12,1.05);
            }
        }
    }
    LastTravelSpeed=(!Air && !bInRiver && !bSeated && !bIsCrouched && !bPhone && !IsSliding() && !IsRolling() && !Motor->bJustTeleported)?Speed:0.;
    if(StopTake>=0 && Now<StopUntil){Index=StopTake; Rate=1.12f;}
    else StopTake=-1;
    if(GestureClip>=27){
        if(Index!=0 || bPhone || bInRiver || !AllowsMovement() || Now>=GestureUntil) GestureClip=-1;
        else if(BernLoaded.IsValidIndex(GestureClip)) Index=GestureClip;
    }
    // Keep a hidden player low throughout the break. Only sample on expiry.
    const bool Low=Index==4;
    const bool WasLow=StreetClip==4 || (StreetClip>=57 && StreetClip<=59);
    if((Index!=0 && !Low) || Low!=WasLow || bPhone || bInRiver || !AllowsMovement() ||
       Speed>4. || Motor->bJustTeleported){
        IdleDue=Now+7.+(GetUniqueID()%7); IdleVariant=-1; IdleFinish=0.;
    }else{
        if(IdleDue<=0.) IdleDue=Now+8.;
        if(Now>=IdleDue){
            TArray<int32,TInlineAllocator<4>> Options;
            for(int32 I=Low?57:30; I<=(Low?59:33); ++I)
                if(Clip(I)) Options.Add(I);
            if(Options.Num()>1) Options.RemoveSingle(IdleVariant);
            IdleVariant=Options.IsEmpty()?-1:Options[FMath::RandHelper(Options.Num())];
            const auto* Rest=Clip(IdleVariant);
            IdleFinish=Now+(Rest?Rest->GetPlayLength():0.);
            IdleDue=IdleFinish+FMath::FRandRange(8.f,17.f);
        }
        if(IdleVariant>=0 && Now<IdleFinish) Index=IdleVariant;
    }
    UAnimSequence* Sequence=Clip(Index);
    if(!Sequence && Index>=11){
        Index=bSeated?0:Air?(GetVelocity().Z>0.?6:7):bIsCrouched?(Speed>9.?5:4):
            Speed>478.?3:Speed>170.?2:Speed>10.?1:0;
        Sequence=Clip(Index);
    }
    if (!Sequence) return;
    const bool Roll=Index==62 || Index==63;
    if(auto* Driver=Cast<USLStrokeMesh>(GetMesh()))Driver->bRollInPlace=Roll;
    if(Index==24 || Index==26) Rate=Sequence->GetPlayLength()/(Index==24?.36f:.32f);
    if (StreetClip != Index || Node->GetCurrentAsset() != Sequence)
    {
        float Phase = 0.f;
        const auto IsStride=[](int32 I){return (I>=1 && I<=3) || I==22 || I==23 || I==34 || I==35;};
        if (IsStride(StreetClip) && IsStride(Index) && Node->GetLength()>.01f)
            Phase = Node->GetCurrentTime()/Node->GetLength();
        const double ClipStart=FPlatformTime::Seconds();
        Node->SetAnimationAsset(Sequence,Index<=5 || Index==7 || Index==11 || Index==22 || Index==23 || Index==25 || Index==34 || Index==35,1.f);
        Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
        const float Entry=SLTakeStart(*Sequence,Index,Phase);
        if(Roll){
            // End on the first running footfall, before the authored run-out.
            const float RunOut=Index==62?2.08427f:2.06157f;
            RollPlayRate=(RunOut-Entry)/float(RollDuration);
        }
        Node->SetPosition(Entry,false);
        Node->SetPlaying(true);
        StreetClip = Index;
        UE_LOG(LogTemp,Display,TEXT("SL_STREET clip=%s switch_ms=%.3f"),*Sequence->GetName(),
            (FPlatformTime::Seconds()-ClipStart)*1000.);
    }
    if(Roll)Rate=RollPlayRate;
    Node->SetPlayRate(FMath::Clamp(Rate,.65f,(Index==24 || Index==26)?4.f:Roll?1.5f:1.32f));
}

#if !UE_BUILD_SHIPPING
void ASLRunner::SampleBernFrame(bool Mounted,bool Down)
{
    // Standalone editor -game and packaged development builds share this sampler.
    // Exclude PIE worlds, which can share static state between concurrent clients.
    if (IsLocallyControlled() && GetWorld()->WorldType == EWorldType::Game)
    {
        // Avoid mixed samples across fast travel, changing levels, the map or focus loss.
        static int32 Frames = 0;
        static double StartTime = 0.;
        static double Previous = 0.;
        static TArray<double> Durations;
        static FVector FirstLocation=FVector::ZeroVector, PreviousLocation=FVector::ZeroVector;
        static double Travel=0., PeakMs=0.;
        static FVector Slowest=FVector::ZeroVector;
        static TWeakObjectPtr<ASLRunner> Tracked;
        enum class ETravel : uint8 { Foot, BusOrTram, Bike, Car, Downed };
        static ETravel LastMode=ETravel::Foot;
        static constexpr const TCHAR* Labels[]={TEXT("foot"),TEXT("transit"),TEXT("bike"),TEXT("car"),TEXT("down")};
        ETravel Mode=Down?ETravel::Downed:ETravel::Foot;
        if(Mounted){
            const auto* Pose=Cast<USLStrokeMesh>(GetMesh());
            Mode=ActorHasTag(TEXT("SL.TramPassenger"))?ETravel::BusOrTram:
                Pose && Pose->TravelPose==1?ETravel::Bike:ETravel::Car;
        }
        const auto* Field=GetWorld()->GetGameState<ASLFieldState>();
        if(!Field || !Field->bSurveyLoaded || bPhone || bJoinAddress || !FApp::HasFocus() ||
           GetWorld()->GetTimeSeconds()<=8.){
            Frames=0; Durations.Reset();return;
        }
        const FVector Here=GetActorLocation();
        const double Now=FPlatformTime::Seconds();
        const TCHAR* Label=Labels[uint8(Mode)];
        // Include the actual boarding/exit interval, separate from each mode's statistics.
        if(Frames>0 && Tracked.Get()==this && Mode!=LastMode){
            UE_LOG(LogTemp,Display,TEXT("SL_MODE_CHANGE from=%s to=%s ms=%.2f x=%.0f y=%.0f partial_frames=%d"),
                Labels[uint8(LastMode)],Label,(Now-Previous)*1000.,Here.X,Here.Y,Durations.Num());
        }
        // Compare consecutive positions. A fast tram can cover over 85 m during one window.
        if(Tracked.Get()!=this || Mode!=LastMode ||
           (Frames>0 && FVector::DistSquared(Here,PreviousLocation)>FMath::Square(1250.))){
            Tracked=this; LastMode=Mode; Frames=0; Durations.Reset();
        }
        if (Frames == 0) {
            StartTime=Now; FirstLocation=Here; Travel=0.; PeakMs=0.; Slowest=Here;
        } else {
            const double Elapsed=(Now-Previous)*1000.;
            if(Elapsed>50.){
                UE_LOG(LogTemp,Display,TEXT("SL_HITCH ms=%.2f clip=%d airborne=%d speed=%.0f x=%.0f y=%.0f mode=%s"),
                    Elapsed,StreetClip,int(bAirClip),GetVelocity().Size2D(),Here.X,Here.Y,Label);
            }
            Durations.Add(Elapsed);
            if(Elapsed>PeakMs){PeakMs=Elapsed; Slowest=Here;}
            Travel+=FVector::Dist(Here,PreviousLocation);
        }
        PreviousLocation=Here;
        Previous = Now;
        if (Frames == 240)
        {
            Durations.Sort();
            int32 Over50=0,Over100=0;
            for(double Ms:Durations){Over50+=Ms>50.; Over100+=Ms>100.;}
            UE_LOG(LogTemp, Display, TEXT("SL_BERN_TIMING frames=240 mean_fps=%.2f median_ms=%.2f p95_ms=%.2f max_ms=%.2f x=%.0f y=%.0f p99_ms=%.2f over50=%d over100=%d start_x=%.0f start_y=%.0f metres=%.1f peak_x=%.0f peak_y=%.0f peak_z=%.0f mode=%s"),
                240. / (Now - StartTime), (Durations[119] + Durations[120]) * .5, Durations[227], Durations.Last(),Here.X,Here.Y,
                Durations[237],Over50,Over100,FirstLocation.X,FirstLocation.Y,Travel*.01,Slowest.X,Slowest.Y,Slowest.Z,Label);
            // The end of this interval is the start of the next. No blind frame at the seam.
            Durations.Reset(); Frames=0; StartTime=Now; FirstLocation=Here;
            Travel=0.; PeakMs=0.; Slowest=Here;
        }
        ++Frames;
    }
}
#endif

void ASLRunner::Tick(float Dt)
{
    Super::Tick(Dt);
    if(SprintHopTime>0.f){
        auto* Motor=GetCharacterMovement();
        SprintHopTime=FMath::Max(0.f,SprintHopTime-Dt);
        if(Motor->IsMovingOnGround() || bInRiver || bSeated || !AllowsMovement() ||
           ActorHasTag(FName(TEXT("SLMounted"))) || (IsLocallyControlled() && !bSprintIntent))SprintHopTime=0.f;
        if(SprintHopTime<=0.f && !bInRiver){
            Motor->MaxWalkSpeed=828.f;
            if(Motor->Velocity.Size2D()>828. && Motor->Velocity.Size2D()<857.){
                const FVector Flat=Motor->Velocity.GetSafeNormal2D()*828.;
                Motor->Velocity.X=Flat.X;Motor->Velocity.Y=Flat.Y;
            }
        }
    }
    const bool Mounted=ActorHasTag(TEXT("SLMounted")),Down=ActorHasTag(TEXT("SLKnockedOut"));
    if(RollSlot!=INDEX_NONE && (Mounted || Down || !IsRolling() || !AllowsMovement() ||
       GetVelocity().Size2D()<105. || GetCharacterMovement()->bJustTeleported))EndRoll();
#if !UE_BUILD_SHIPPING
    SampleBernFrame(Mounted,Down);
#endif
    if(Mounted || Down || GetCharacterMovement()->bJustTeleported){
        MeleeUntil=WindupUntil=-1.;MeleeBlend=0.;
        MirrorBlend=0.;bMirrorMelee=bManualMelee=false;
        if(Down)Arm->SocketOffset.Z=0.;
    }
    if(Mounted)return;
    if(Down){
        // Input and locomotion remain locked. Lower the collision-tested boom with
        // the body, without changing the preferred zoom or controller rotation.
        if(IsLocallyControlled()){
            const double Ease=1.-FMath::Exp(-6.*Dt);
            FallBlend+=(1.-FallBlend)*Ease;
            Arm->TargetOffset.Z+=(-22.-Arm->TargetOffset.Z)*Ease;
            Arm->TargetArmLength=FMath::Lerp(Arm->TargetArmLength,FMath::Max(332.f,Arm->TargetArmLength),float(Ease));
            Arm->SocketOffset.Y*=1.-Ease;
        }
        return;
    }
    FallBlend=0.;
    if(ContactLibrary && ContactLibrary->Pending<FSLContactLibrary::MotionCount){
        const int32 Take=ContactLibrary->Pending;
        if(ContactAssets.IsValidIndex(Take) && ContactLibrary->Read(Cast<UAnimSequence>(ContactAssets[Take].Get()))){
            ContactAssets[Take]=nullptr;
            ++ContactLibrary->Pending;
        }
    }
    UpdateRiver(Dt);
    if(RollSlot!=INDEX_NONE && (bInRiver || !RollPath(68.)))EndRoll();
    if(SlideDuration>0. && (!IsSliding() || GetVelocity().Size2D()<110. || !AllowsMovement())) SlideDuration=0.;
    if (StreetLook && bHasAvatar) UpdateStreetMotion();
    if(!bStepsQueued && StreetLook && IsLocallyControlled()){
        bStepsQueued=true;
        PrepareSteps();
    }
    if (!IsLocallyControlled())
    {
        SetLocalOcclusion(nullptr);
        return;
    }
    auto* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (auto* PC=Cast<APlayerController>(GetController()); PC && Field && Field->bSurveyLoaded && !bPhone)
    {
        auto Press=[PC](const FKey& K){return PC->WasInputKeyJustPressed(K);};
        if(!bJoinAddress && Press(EKeys::E)) ServerBench(bSeated);
        if(!bJoinAddress && !bMap && !bSeated && !bInRiver && !bIsCrouched && GetVelocity().Size2D()<10.){
            if(Press(EKeys::BackSpace)) ServerGesture(0);
            else if(Press(EKeys::Period)) ServerGesture(1);
            else if(Press(EKeys::Comma)) ServerGesture(2);
        }
        const FName Bern(TEXT("/Game/Seekerland/Generated/Bern"));
        if(GetNetMode()!=NM_Standalone)
        {
            if(Press(EKeys::T) || Press(EKeys::Gamepad_Special_Left)){
                ClientNotice_Implementation(TEXT("Einsteigen ist nur in der freien Erkundung möglich"));
                UE_LOG(LogTemp,Display,TEXT("SL_BOARD unavailable mode=LAN phase=%d"),int(Field->Phase));
            }
            if(Press(EKeys::O)){UGameplayStatics::OpenLevel(this,Bern,true);return;}
            if(Field->Phase==ESLRound::Hunting && !Pocket.bOut && Press(EKeys::U)) ServerAction(-3);
        }
        else if(bJoinAddress)
        {
            static const FKey Digits[]={EKeys::Zero,EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
            for(int I=0;I<10;++I) if(Press(Digits[I]) && JoinAddress.Len()<15) JoinAddress+=FString::FromInt(I);
            if(Press(EKeys::Period) && JoinAddress.Len()<15) JoinAddress+=TEXT(".");
            if(Press(EKeys::BackSpace) && !JoinAddress.IsEmpty()) JoinAddress.LeftChopInline(1);
            if(Press(EKeys::J)) bJoinAddress=false;
            if(Press(EKeys::Enter))
            {
                TArray<FString> Parts;
                bool Valid=JoinAddress.ParseIntoArray(Parts,TEXT("."),false)==4;
                for(const FString& Part:Parts)
                {
                    const int32 V=FCString::Atoi(*Part);
                    Valid=Valid && V>=0 && V<256 && Part==FString::FromInt(V);
                }
                if(Valid && (Parts[0]==TEXT("10") || JoinAddress.StartsWith(TEXT("192.168.")) || JoinAddress==TEXT("127.0.0.1") ||
                    (Parts[0]==TEXT("172") && FCString::Atoi(*Parts[1])>=16 && FCString::Atoi(*Parts[1])<=31)))
                {
                    bJoinAddress=false;
                    SessionNote=TEXT("Verbindung wird aufgebaut …"); SessionNoticeUntil=GetWorld()->GetRealTimeSeconds()+12.;
                    PC->ClientTravel(JoinAddress+TEXT(":7777"),TRAVEL_Absolute);
                }
                else {SessionNote=TEXT("Lokale IPv4 prüfen"); SessionNoticeUntil=GetWorld()->GetRealTimeSeconds()+3.;}
            }
            return;
        }
        else if(Press(EKeys::K)) {UGameplayStatics::OpenLevel(this,Bern,true,TEXT("listen"));return;}
        else if(Press(EKeys::J)) {bJoinAddress=true;JoinAddress.Reset();return;}
    }
    if (!bPhone && Field && Field->bSurveyLoaded)
    {
        if (auto* Local = Cast<APlayerController>(GetController()))
        {
            // Delayed shot for hands-free action photography. Only the local game viewport.
            if (Local->WasInputKeyJustPressed(EKeys::P))
            {
                FTimerHandle Photo;
                GetWorld()->GetTimerManager().SetTimer(Photo,FTimerDelegate::CreateWeakLambda(this,[]()
                {
                    FScreenshotRequest::RequestScreenshot(false);
                }),3.f,false);
            }
            // Ignore the initial cursor warp when macOS grants the game pointer capture.
            // The reset changes view orientation only, never the runner's position.
            if (GetNetMode()==NM_Standalone && (GetWorld()->GetTimeSeconds() < .85 || Local->IsInputKeyDown(EKeys::R)))
            {
                if (GetWorld()->GetMapName().EndsWith(TEXT("Bern")))
                    Local->SetControlRotation(FRotator(-7., Local->IsInputKeyDown(EKeys::R)?GetActorRotation().Yaw:-179., 0.));
            }
            else
            {
                const int32 X = int32(Local->IsInputKeyDown(EKeys::Right)) - int32(Local->IsInputKeyDown(EKeys::Left));
                const int32 Y = int32(Local->IsInputKeyDown(EKeys::Up)) - int32(Local->IsInputKeyDown(EKeys::Down));
                if (X || Y)
                {
                    FRotator Look = Local->GetControlRotation().GetNormalized();
                    Look.Yaw += 60. * Dt * X;
                    Look.Pitch = FMath::Clamp(Look.Pitch + 42. * Dt * Y, -80., 80.);
                    Local->SetControlRotation(Look);
                }
            }
        }
    }
    // Paid destinations in a network hunt stay behind an explicit click and a server check.
    if(auto* PC=Cast<APlayerController>(GetController())){
        const bool Travel=bMap && bPhone && Field && Field->Phase==ESLRound::Hunting &&
            Field->bSurveyLoaded && GetNetMode()!=NM_Standalone && !Pocket.bOut;
        if(Travel && !bTripCursor){
            bPreviousCursor=PC->bShowMouseCursor;
            FInputModeGameAndUI Mode;
            Mode.SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            PC->SetInputMode(Mode);PC->bShowMouseCursor=true;bTripCursor=true;
        }else if(Travel && PC->WasInputKeyJustPressed(EKeys::LeftMouseButton)){
            int W=0,H=0;float MX=0.,MY=0.;PC->GetViewportSize(W,H);
            const float Scale=FMath::Min(W/1000.f,H/650.f);
            if(Scale>.01f && PC->GetMousePosition(MX,MY)){
                const float MouseX=MX/Scale-W/Scale+387.f,MouseY=MY/Scale;
                for(int I=0;I<9;++I){
                    const float X=22.f+164.f*(I/5),Y=453.f+21.f*(I%5);
                    if(MouseX>=X-3.f && MouseX<X+156.f && MouseY>=Y-3.f && MouseY<Y+16.f){
                        ServerAction(100+I);bPhone=bMap=false;break;
                    }
                }
            }
        }
        if(bTripCursor && (!Travel || !bMap)){
            PC->SetInputMode(FInputModeGameOnly());PC->bShowMouseCursor=bPreviousCursor;bTripCursor=false;
        }
    }
    if (!bSentReady && bHasAvatar && Field && Field->bSurveyLoaded)
    {
        ServerReady();
        bSentReady = true;
    }
    UpdateCameraRig(Dt);
}

bool ASLRunner::IsFocusing() const { return bFocusHeld && !bPhone && !Pocket.bOut; }
void ASLRunner::FocusIn() { bFocusHeld = true; }
void ASLRunner::FocusOut() { bFocusHeld = false; }
void ASLRunner::ToggleInertia() { if(bMap)return; Rig.damped = !Rig.damped; }

void ASLRunner::FrameMelee(double Hold,bool bPlayerAttack)
{
    if(GetNetMode()!=NM_Standalone || !IsLocallyControlled())return;
    const double Now=GetWorld()->GetTimeSeconds();
    if(Now>=MeleeUntil){
        bMirrorMelee=bManualMelee=false;
        MeleeCheckAt=Now;
    }
    MeleeUntil=FMath::Max(MeleeUntil,Now+Hold);
    if(!bPlayerAttack)return;
    // Commit to the player's initial look direction. The swing can be sidestepped.
    // Movement owns yaw while running. Never turn to follow a target behind us.
    WindupUntil=-1.;
    const double Turn=FRotator::NormalizeAxis(GetControlRotation().Yaw-GetActorRotation().Yaw);
    if(GetVelocity().SizeSquared2D()<FMath::Square(95.) && FMath::Abs(Turn)<=74.){
        WindupUntil=Now+.16;
        StrikeYaw=GetActorRotation().Yaw+Turn;
    }
}

void ASLRunner::CheckMeleeView(const TArray<TWeakObjectPtr<AActor>>& Crowd,double Now)
{
    // Crowd visuals do not block engine traces. Check the horizontal corridor to
    // a standing opponent and to the space behind them where they might fall.
    // Once chosen, keep this side until the exchange ends or the player overrides it.
    if(Now>=MeleeUntil || bMirrorMelee || bManualMelee || Now<MeleeCheckAt ||
       bCloseView || IsFocusing() || Arm->TargetArmLength<245.f || !IsLocallyControlled())return;
    MeleeCheckAt=Now+.10;
    const FRotator Look=GetControlRotation().GetNormalized();
    if(FMath::Abs(Look.Pitch)>40.)return;
    const FVector Forward=FRotator(0,Look.Yaw,0).Vector();
    const FVector Right(-Forward.Y,Forward.X,0.);
    const FVector Centre=GetActorLocation();
    const double Boom=Arm->TargetArmLength;
    const double Lateral=(Rig.right?38.:-38.)*(1.+.0074*Boom);
    bool Blocked=false;
    for(const auto& Weak:Crowd){
        AActor* Other=Weak.Get();
        if(!Other || Other->IsHidden() || Other==this)continue;
        const FVector Delta=Other->GetActorLocation()-Centre;
        if(FMath::Abs(Delta.Z)>145. || Delta.SizeSquared2D()>FMath::Square(Boom+65.))continue;
        const double X=Delta|Forward,Y=(Delta|Right)*(Rig.right?1.:-1.);
        if(X>32. || X< -Boom)continue;
        const double Near=FMath::Abs(Lateral)*(85.-X)/(85.+Boom);
        const double Far=FMath::Abs(Lateral)*(155.-X)/(155.+Boom);
        if(Y>=-Far-36. && Y<=-Near+36.)return;
        if(Y>=Near-36. && Y<=Far+36.)Blocked=true;
    }
    if(!Blocked)return;
    const FVector Pivot=Arm->GetComponentLocation()+Arm->TargetOffset;
    const FVector Opposite=Pivot-Look.Vector()*Boom+Look.RotateVector(FVector(0,-Lateral,48));
    FCollisionQueryParams Trace(NAME_None,false,this);
    if(GetWorld()->SweepTestByChannel(Pivot,Opposite,FQuat::Identity,ECC_Camera,
        FCollisionShape::MakeSphere(Arm->ProbeSize),Trace))return;
    bMirrorMelee=true;
    UE_LOG(LogTemp,Display,TEXT("SL_MELEE_VIEW other_shoulder=1 side=%.1f"),-Lateral);
}

void ASLRunner::UpdateCameraRig(float Dt)
{
    const FVector Eye = GetPawnViewLocation();
    FHitResult Ceiling;
    const bool bRoof = GetWorld()->LineTraceSingleByChannel(Ceiling, Eye, Eye + FVector(0,0,145),
        ECC_Camera, FCollisionQueryParams(NAME_None, false, this));
    const double Alpha = 1. - FMath::Exp(-13. * Dt);
    Rig.update(Alpha, bRoof ? Ceiling.Distance : 145., IsFocusing());

    // Use the real capsule and crouched eye height. Keep the sweep origin
    // inside the capsule even on the frame its half-height changes.
    const double Top = FMath::Max(0., double(GetCapsuleComponent()->GetScaledCapsuleHalfHeight()) - Arm->ProbeSize);
    const double WantedZ = bInRiver ? (RiverZ+39.-GetActorLocation().Z) : Eye.Z - GetActorLocation().Z;
    const double V = GetVelocity().Size2D();
    const bool OnGround = !bInRiver && GetCharacterMovement()->IsMovingOnGround();
    const double Sprint = FMath::SmoothStep(358.,824.,V);
    const double Moving = FMath::SmoothStep(12.,155.,V);
    const bool Touchdown=OnGround && PreviousZSpeed < -186.;
    if (Touchdown)
    {
        Landing=FMath::Clamp(-PreviousZSpeed/570.,0.,1.);
    }
    PreviousZSpeed = OnGround ? 0. : GetVelocity().Z;
    if (BufferedJump>0.f)
    {
        if(OnGround && !bPhone && AllowsMovement() && CanJump()) { Jump(); BufferedJump=0.f; }
        else BufferedJump-=Dt;
    }
    const double CycleLength=FMath::Lerp(70.,174.,FMath::SmoothStep(100.,828.,V));
    const double OldStep=Stride;
    const bool Rolling=IsRolling();
    if(OnGround && !IsSliding() && !Rolling) Stride+=FMath::Min(.8,double(Dt)*V/CycleLength);
    DetectStep(V,OnGround && (!Rolling || Touchdown),Touchdown,FMath::FloorToInt(Stride)!=FMath::FloorToInt(OldStep));
    const double Ease = 1.-FMath::Exp(-10.*Dt);
    FootBlend+=((OnGround && !IsSliding() && !Rolling ? Moving : 0.)-FootBlend)*Ease;
    PaceFov+=((bIsCrouched || bPhone ? 0. : Sprint)-PaceFov)*(1.-FMath::Exp(-6.5*Dt));
    Landing*=FMath::Exp(-13.*Dt);
    const double Wave=Stride*PI;
    const double Amount=Rig.damped && !bPhone ? (1.-Rig.focus)*FootBlend : 0.;
    // Keep the horizon level. Only lower the boom pivot during the tuck.
    const double Phase=Rolling?(GetWorld()->GetTimeSeconds()-RollAt)/RollDuration:0.;
    const double Tuck=Rig.damped && Rolling?26.*FMath::SmoothStep(0.,.32,Phase)*(1.-FMath::SmoothStep(.54,1.,Phase)):0.;
    const double Lift=Amount*(.64+.70*Sprint)*FMath::Cos(Wave*2.)-(Rig.damped?3.6*Landing:0.)-Tuck;
    const double Sway=Amount*(.5+.49*Sprint)*FMath::Sin(Wave);
    if (bCloseView) Rig.shoulder*=1.-Alpha;
    Arm->TargetOffset.Z = FMath::Clamp(Arm->TargetOffset.Z + (WantedZ+Lift-Arm->TargetOffset.Z)*Alpha, bInRiver?-72.:0., Top);
    // Pre-compress the boom on the stair approach. The roof trace alone reacts
    // only after crossing the lintel. Keep wheel zoom and shoulder choice intact.
    double Enclosure=0.,Underpass=0.;
    const FVector PawnBase=GetActorLocation()-FVector(0,0,GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
    if(!bCloseView && !bInRiver && PawnBase.Z>=3600. && PawnBase.Z<4180.){
        const double X=PawnBase.X+92110.,Y=PawnBase.Y+21346.;
        const double U=.971014*X-.239022*Y,D=.239022*X+.971014*Y;
        const double Lateral=1.-FMath::SmoothStep(300.,396.,FMath::Abs(D+5200.));
        const double HeightLimit=3835.+376.*FMath::Clamp((U-9290.)/805.,0.,1.);
        Enclosure=Lateral*FMath::SmoothStep(4480.,5080.,U)*(1.-FMath::SmoothStep(9670.,10480.,U))
            *(1.-FMath::SmoothStep(HeightLimit-65.,HeightLimit,PawnBase.Z));
        // The lower concourse and the platforms overlap in plan. Blend in
        // before the lintel, and release the boom as we climb out of a well.
        if(U>1400. && U<4000. && D< -5100. && D> -21200.){
            const double Lane=FMath::SmoothStep(1400.,1790.,U)*(1.-FMath::SmoothStep(3600.,4000.,U));
            const double Tunnel=FMath::SmoothStep(5100.,5900.,-D)*(1.-FMath::SmoothStep(20700.,21200.,-D));
            Underpass=Lane*Tunnel*(1.-FMath::SmoothStep(3780.,4050.,PawnBase.Z));
        }
    }
    // The south arcade has only about 210 cm of headroom. Shorten the
    // boom before either portal and ease out again in the open court.
    double Passage=0.;
    if(!bCloseView && !bInRiver && PawnBase.X>-78700. && PawnBase.X< -74400. &&
       PawnBase.Y>-28200. && PawnBase.Y< -14800. && PawnBase.Z>3900. && PawnBase.Z<4400.){
        auto Corridor=[&](double X,double Y,double DX,double DY,double Half){
            const FVector Axis=FVector(DX,DY,0).GetSafeNormal2D();
            const double A=PawnBase.X-X,B=PawnBase.Y-Y;
            const double Along=A*Axis.X+B*Axis.Y,Side=FMath::Abs(B*Axis.X-A*Axis.Y);
            const double Beyond=FMath::Max(-Along,Along-FMath::Sqrt(DX*DX+DY*DY));
            return (1.-FMath::SmoothStep(Half,Half+112.,Side))*(1.-FMath::SmoothStep(65.,495.,Beyond));
        };
        Passage=FMath::Max(
            Corridor(-76553,-15949,-941,-4084,155.),
            Corridor(-77563,-27265,-271,1986,135.));
        Passage=FMath::Max(Passage,Corridor(-77876,-21921,359,-86,116.));
        Passage=FMath::Max(Passage,Corridor(-75220,-16205,-253,-1077,167.));
        Passage*=FMath::SmoothStep(3900.,4020.,PawnBase.Z)*(1.-FMath::SmoothStep(4210.,4400.,PawnBase.Z));
    }
    const double Stairs=(bCloseView || bInRiver)?0.:SLRegion::FMatteStairs::CameraCover(PawnBase);
    const double ArcadeLength=FMath::Lerp(Rig.length,FMath::Min(212.,Rig.length),Enclosure);
    const double StationLength=FMath::Lerp(ArcadeLength,FMath::Min(185.,ArcadeLength),Underpass);
    const double StairLength=FMath::Lerp(StationLength,FMath::Min(142.,StationLength),Stairs);
    Arm->TargetArmLength = float(FMath::Lerp(StairLength,FMath::Min(118.,StairLength),Passage));
    Enclosure=FMath::Max(Passage,FMath::Max3(Enclosure,Stairs,Underpass));
    const double Now=GetWorld()->GetTimeSeconds();
    const bool Fighting=OnGround && !bPhone && !bMap && !bSeated && !bIsCrouched && !Rolling && Now<MeleeUntil;
    if(WindupUntil>0.){
        if(!Fighting || Now>WindupUntil || V>=95.)WindupUntil=-1.;
        else SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(),FRotator(0,StrikeYaw,0),Dt,540.f));
    }
    // Widen the shoulder angle during actual swings, including the follow-through.
    // SocketOffset is swept by the spring arm. Tight cover and zoom take priority.
    double Frame=0.;
    if(Fighting || MeleeBlend>0.){
        const double Desired=Fighting && !bCloseView && !IsFocusing() ? 1. : 0.;
        MeleeBlend+=(Desired-MeleeBlend)*(1.-FMath::Exp(-(Desired>MeleeBlend?11.:4.5)*Dt));
        if(Desired==0. && MeleeBlend<.001)MeleeBlend=0.;
        const double Space=bRoof?FMath::SmoothStep(40.,128.,double(Ceiling.Distance)):1.;
        Frame=bCloseView?0.:MeleeBlend*(1.-Enclosure)*Space*(1.-Rig.focus)
            *FMath::SmoothStep(140.,245.,double(Arm->TargetArmLength));
    }
    // The avatar uses a longer boom than the default rig. Keep approximately
    // the same angle past its shoulders at either distance.
    const double Mirror=Fighting && bMirrorMelee && !bCloseView && !IsFocusing()?1.:0.;
    if(MirrorBlend>0. || Mirror>0.){
        MirrorBlend+=(Mirror-MirrorBlend)*(1.-FMath::Exp(-(Mirror>0.?21.:6.)*Dt));
        if(Mirror==0. && MirrorBlend<.001)MirrorBlend=0.;
    }
    Arm->SocketOffset.Y = (bCloseView ? 0. : Rig.shoulder*(1.-2.*MirrorBlend)*(1.-.57*Enclosure+.0074*Arm->TargetArmLength*Frame))+Sway;
    Arm->SocketOffset.Z=Frame*48.;
    // Do not drag the previous camera origin across a survey jump.
    Arm->bEnableCameraLag = Rig.damped && !GetCharacterMovement()->bJustTeleported;
    Arm->CameraLagSpeed = float((bCloseView ? 29 : 17) + 20*Rig.focus);
    Arm->CameraLagMaxDistance = float((bCloseView ? 5 : 18)*(1.-.75*Rig.focus));
    View->SetFieldOfView(float(Rig.fov+6.5*PaceFov*(1.-Rig.focus)));
#if !UE_BUILD_SHIPPING
    const int32 Gait = bInRiver ? (V<12.?6:V>269.?8:7) : !OnGround ? 5 : V<10. ? 0 : bIsCrouched ? 1 : V<185. ? 2 : V<535. ? 3 : 4;
    if(Gait!=LastGait && (Gait>=5 || Gait==0 || (Gait==1&&V>111.) || (Gait==2&&V>149.&&bSlowIntent) || (Gait==3&&V>338.&&!bSprintIntent) || (Gait==4&&V>732.)))
    {
        UE_LOG(LogTemp,Display,TEXT("SL_GAIT mode=%d cmps=%.1f pos=%s"),Gait,V,*GetActorLocation().ToCompactString());
        LastGait=Gait;
    }
#endif
}

void ASLRunner::BeginCabinRide()
{
    MeleeUntil=WindupUntil=-1.;MeleeBlend=0.;
    MirrorBlend=0.;bMirrorMelee=bManualMelee=false;
    Arm->SocketOffset.Z=0.;
    EndRoll();
    StopJumping();
    BufferedJump=0.f; SlideDuration=0.; SeatOffset=0.; LastTravelSpeed=0.;
    GestureClip=IdleVariant=StreetClip=StopTake=-1;
    bSprintIntent=bSlowIntent=bFocusHeld=false;
    SetLocalOcclusion(nullptr);
    if(StreetLook && bHasAvatar)StreetLook->SetRelativeTransform(FTransform::Identity);
    if(auto* Driver=Cast<USLStrokeMesh>(GetMesh())){
        Driver->TravelPose=0; Driver->Blend=Driver->Pace=0.;
    }
    SetCabinHidden(true);
}

// The cabin camera does not run CalcCamera on the character. Explicitly
// update its separate retargeted actor even when boarding in first person.
void ASLRunner::SetCabinHidden(bool Hide)
{
    if(IsHidden()!=Hide)SetActorHiddenInGame(Hide);
    if(StreetLook && bHasAvatar)
        if(auto* Human=StreetLook->GetChildActor())
            if(Human->IsHidden()!=Hide)Human->SetActorHiddenInGame(Hide);
}

UAnimSequence* ASLRunner::CabinSeatClip(int32 Slot) const
{
    return BernLoaded.IsValidIndex(Slot)?Cast<UAnimSequence>(BernLoaded[Slot].Get()):nullptr;
}

void ASLRunner::CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult)
{
    Super::CalcCamera(DeltaTime, OutResult);
    auto* PC = Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    if(bInRiver) OutResult.Location.Z=FMath::Max(OutResult.Location.Z,RiverZ+22.);
    else if(OutResult.Location.Z<431. && OutResult.Location.Z> -540.){
        // On sloping beaches the pawn can already be on dry ground while the
        // boom is still over the river. Use water under the lens, not under the feet.
        FVector Probe=OutResult.Location;
        Probe.Z-=22.;
        double LensWater=0.;
        if(SLRegion::Aare::Surface(Probe,false,LensWater))
            OutResult.Location.Z=FMath::Max(OutResult.Location.Z,LensWater+22.);
    }
    const FVector Offset = OutResult.Location - GetActorLocation();
    const double Half = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    if(MeleeBlend>.001 && Arm->SocketOffset.Z>0. && !bCloseView && FallBlend<=0.){
        // Keep hands and the floor in frame without changing the control rotation.
        const double Back=FMath::SmoothStep(65.,160.,Offset.Size2D());
        const double Tilt=FMath::RadiansToDegrees(FMath::Atan2(Arm->SocketOffset.Z*1.36,double(Arm->TargetArmLength)));
        const double Pitch=FRotator::NormalizeAxis(OutResult.Rotation.Pitch);
        OutResult.Rotation.Pitch=Pitch-Back*Tilt*FMath::SmoothStep(-80.,-56.,Pitch);
    }
    if(FallBlend>0. && Offset.SizeSquared2D()>FMath::Square(65.)){
        const FRotator Look=(-Offset-FVector(0,0,Half*.58)).Rotation();
        OutResult.Rotation=FQuat::Slerp(OutResult.Rotation.Quaternion(),Look.Quaternion(),FallBlend).Rotator();
    }
    const double Radius = OccludedView.IsValid() ? 52. : 43.;
    const bool bInside = Offset.SizeSquared2D() < Radius*Radius && FMath::Abs(Offset.Z) < Half + 18.;
    SetLocalOcclusion(bInside ? PC : nullptr);
    if (StreetLook && bHasAvatar)
        if (auto* Human = StreetLook->GetChildActor())
            if (Human->IsHidden() != bInside) Human->SetActorHiddenInGame(bInside);
}

void ASLRunner::SetLocalOcclusion(APlayerController* Viewer)
{
    if (OccludedView.Get() == Viewer) return;
    // The view's hidden list leaves remote characters and the selfie capture alone.
    const TWeakObjectPtr<UPrimitiveComponent> Body(GetMesh());
    if (auto* Old = OccludedView.Get()) Old->HiddenPrimitiveComponents.Remove(Body);
    OccludedView.Reset();
    if (Viewer && !Viewer->HiddenPrimitiveComponents.Contains(Body))
    {
        Viewer->HiddenPrimitiveComponents.Add(Body);
        OccludedView = Viewer;
    }
}

void ASLRunner::EndPlay(const EEndPlayReason::Type Reason)
{
    SetLocalOcclusion(nullptr);
    ContactLibrary.Reset();
    ContactAssets.Reset();
    Super::EndPlay(Reason);
}

void ASLRunner::ServerReady_Implementation()
{
    bReady = bHasAvatar || GetNetMode()==NM_DedicatedServer;
    UE_LOG(LogTemp,Display,TEXT("SL_DUEL ready=%d"),int32(bReady));
}

void ASLRunner::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ASLRunner,bSeated);
    DOREPLIFETIME_CONDITION(ASLRunner, Pocket, COND_OwnerOnly);
}

void ASLRunner::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("SLForward"), this, &ASLRunner::Forward);
    Input->BindAxis(TEXT("SLRight"));
    Input->BindKey(EKeys::SpaceBar,IE_Pressed,this,&ASLRunner::JumpPressed);
    Input->BindKey(EKeys::SpaceBar,IE_Released,this,&ASLRunner::JumpReleased);
    Input->BindKey(EKeys::Gamepad_FaceButton_Bottom,IE_Pressed,this,&ASLRunner::JumpPressed).bConsumeInput=false;
    Input->BindKey(EKeys::Gamepad_FaceButton_Bottom,IE_Released,this,&ASLRunner::JumpReleased);
    Input->BindKey(EKeys::G,IE_Pressed,this,&ASLRunner::ToggleCrouch);
    Input->BindKey(EKeys::C,IE_Pressed,this,&ASLRunner::ToggleView);
    Input->BindKey(EKeys::H,IE_Pressed,this,&ASLRunner::ToggleFieldHud);
    Input->BindKey(EKeys::L,IE_Pressed,this,&ASLRunner::ToggleEvening);
    Input->BindAxis(TEXT("SLYaw"), this, &ASLRunner::YawInput);
    Input->BindAxis(TEXT("SLPitch"), this, &ASLRunner::PitchInput);
    Input->BindAxis(TEXT("SLStickX"), this, &ASLRunner::StickX);
    Input->BindAxis(TEXT("SLStickY"), this, &ASLRunner::StickY);
    Input->BindAxis(TEXT("SLZoom"), this, &ASLRunner::Zoom);
    Input->BindAction(TEXT("SLFocus"), IE_Pressed, this, &ASLRunner::FocusIn);
    Input->BindAction(TEXT("SLFocus"), IE_Released, this, &ASLRunner::FocusOut);
    Input->BindAction(TEXT("SLInertia"), IE_Pressed, this, &ASLRunner::ToggleInertia);
    Input->BindAction(TEXT("SLMap"), IE_Pressed, this, &ASLRunner::Map);
    Input->BindAction(TEXT("SLPhone"), IE_Pressed, this, &ASLRunner::Phone);
    Input->BindAction(TEXT("SLTag"), IE_Pressed, this, &ASLRunner::TagTarget);
    Input->BindAction(TEXT("SLShoulder"), IE_Pressed, this, &ASLRunner::Shoulder);
    Input->BindAction(TEXT("SLCrouch"), IE_Pressed, this, &ASLRunner::ToggleCrouch);
    Input->BindAction(TEXT("SLPrev"), IE_Pressed, this, &ASLRunner::Prev);
    Input->BindAction(TEXT("SLNext"), IE_Pressed, this, &ASLRunner::Next);
    Input->BindAction(TEXT("SLConfirm"), IE_Pressed, this, &ASLRunner::Confirm);
    Input->BindAction(TEXT("SLCloser"), IE_Pressed, this, &ASLRunner::Closer);
    Input->BindAction(TEXT("SLFurther"), IE_Pressed, this, &ASLRunner::Further);
    Input->BindAction(TEXT("SLFov"), IE_Pressed, this, &ASLRunner::Fov);
}

bool ASLRunner::AllowsMovement() const
{
    const ASLFieldState* State = GetWorld()->GetGameState<ASLFieldState>();
    return State && State->bSurveyLoaded && !Pocket.bOut && !ActorHasTag(FName(TEXT("SLKnockedOut"))) &&
        (State->Phase == ESLRound::Hunting || State->Phase == ESLRound::Explore);
}

void ASLRunner::Forward(float V)
{
    bSprintIntent = bSlowIntent = false;
    if (!AllowsMovement() || bJoinAddress || bSeated) return;
    auto* PC = Cast<APlayerController>(GetController());
    if (!PC) return;
    if(IsRolling()){
        if(V<-.25f)EndRoll();
        else{
            const double T=FMath::Clamp((GetWorld()->GetTimeSeconds()-RollAt)/RollDuration,0.,1.);
            const double Pace=FMath::Lerp(RollEntry,FMath::Min(220.,RollEntry),T);
            AddMovementInput(RollAlong,float(Pace/828.));
            return;
        }
    }
    if(IsSliding()){
        if(V<-.25f) SlideDuration=0.;
        else {
            const double T=FMath::Clamp((GetWorld()->GetTimeSeconds()-SlideStart)/SlideDuration,0.,1.);
            const double Pace=FMath::Lerp(SlideEntry,320.,T*(2.-T));
            const double Side=GetInputAxisValue(TEXT("SLRight"));
            const FVector Lateral(-SlideAlong.Y,SlideAlong.X,0.);
            AddMovementInput((SlideAlong+Lateral*Side*.24).GetSafeNormal2D(),float(Pace/828.));
            return;
        }
    }
    // One-key forward sprint also works on keyboards without a usable Shift chord.
    const bool SingleWalk=PC->IsInputKeyDown(EKeys::Z) && !bPhone;
    const bool FastForward=PC->IsInputKeyDown(EKeys::X) && !bPhone && !IsFocusing() && !bIsCrouched;
    if((FastForward || SingleWalk) && V>=0.f) V=1.f;
    // Preserve analogue travel and normalise diagonals before selecting the speed band.
    const FVector Axis = FVector(V,GetInputAxisValue(TEXT("SLRight")),0.).GetClampedToMaxSize(1.);
    bool GenericShift=false, GenericAlt=false;
#if PLATFORM_MAC && defined(__OBJC__)
    // Device-independent modifiers cover keyboards that omit the left/right side bits.
    if(!Axis.IsNearlyZero() && FApp::HasFocus())
    {
        const NSEventModifierFlags Flags=[NSEvent modifierFlags];
        GenericShift=(Flags & NSEventModifierFlagShift)!=0;
        GenericAlt=(Flags & NSEventModifierFlagOption)!=0;
    }
#endif
    bSlowIntent = SingleWalk || GenericAlt || bPhone || IsFocusing() || PC->IsInputKeyDown(EKeys::LeftAlt) || PC->IsInputKeyDown(EKeys::RightAlt);
    bSprintIntent = !bSlowIntent && !bIsCrouched && Axis.X > .32 &&
        (FastForward || GenericShift || PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift) ||
         PC->IsInputKeyDown(EKeys::Gamepad_LeftThumbstick));
    // Match the velocity limit to the signed gradient. Filtering avoids
    // alternating impulses across stairs or the seams between road tiles.
    if(GetNetMode()==NM_Standalone && SprintHopTime<=0.f && !bInRiver){
        auto* Legs=GetCharacterMovement();
        const double Downhill=Legs->IsMovingOnGround() && bSprintIntent?
            FMath::SmoothStep(.035,.36,-GroundGrade()):0.;
        const double Target=828.+182.*Downhill;
        Legs->MaxWalkSpeed=Downhill>0.?float(FMath::FInterpTo(double(Legs->MaxWalkSpeed),Target,
            double(GetWorld()->GetDeltaSeconds()),3.6)):828.f;
    }
    const float Scale = bInRiver ? (bSprintIntent?1.f:(bSlowIntent?105.f:219.f)/388.f) :
        (bIsCrouched || bSprintIntent ? 1.f : (bSlowIntent ? 155.f : 345.f)/828.f);
    AddMovementInput(FRotator(0.,GetControlRotation().Yaw,0.).RotateVector(Axis),Scale);
}
void ASLRunner::OnJumped_Implementation()
{
    Super::OnJumped_Implementation();
    EndRoll();
    if(JumpCurrentCount==2 && !bInRiver && !bSeated && !bPhone){
        Burst(5,GetActorLocation()-FVector::UpVector*(GetCapsuleComponent()->GetScaledCapsuleHalfHeight()-6.),.31);
        BailUntil=-1.;
    }
    // A single short horizontal impulse on take two, never a vertical launch or a stacked bonus.
    auto* Motor=GetCharacterMovement();
    const double FlatSpeed=Motor->Velocity.Size2D();
    if(JumpCurrentCount==2 && SprintHopTime<=0.f && !bInRiver && !bSeated && !bPhone &&
       FlatSpeed>=640. && FlatSpeed<=828.1 && (bSprintIntent || (HasAuthority() && !IsLocallyControlled()))){
        constexpr double Bonus=100./3.6;
        const FVector Flat=Motor->Velocity.GetSafeNormal2D()*FMath::Min(FlatSpeed+Bonus,828.+Bonus);
        Motor->MaxWalkSpeed=float(828.+Bonus);
        Motor->Velocity.X=Flat.X;Motor->Velocity.Y=Flat.Y;
        SprintHopTime=.45f;
    }
    SlideDuration=0.;
    GroundedAt=-20.; FallRate=0.; HadImpact=0.;
    StreetClip=-1;
    BufferedJump=0.f;
    if(IsLocallyControlled()) UE_LOG(LogTemp,Display,TEXT("SL_LIFT count=%d z=%.1f"),JumpCurrentCount,GetActorLocation().Z);
}

void ASLRunner::ServerBench_Implementation(bool Leave)
{
    if(!AllowsMovement()) return;
    auto* Motor=GetCharacterMovement();
    if(Leave){
        if(bSeated){
            bSeated=false;
            Motor->SetMovementMode(MOVE_Walking);
            ForceNetUpdate();
            UE_LOG(LogTemp,Display,TEXT("SL_SEAT stand"));
        }
        return;
    }
    if(bInRiver || bSeated || bIsCrouched || !Motor->IsMovingOnGround()) return;
    const FVector Origin=GetActorLocation();
    const int Seat=SLRegion::NearestSeat(Origin);
    if(Seat==INDEX_NONE) return;
    if(GetNetMode()==NM_Standalone && (!BernLoaded.IsValidIndex(11) || !BernLoaded[11])) { ClientNotice(TEXT("Sitzanimation fehlt")); return; }
    const FRotator Face(0,SLRegion::SeatFacing(Seat),0);
    const FVector Goal=SLRegion::Seats[Seat]+Face.Vector()*67.-Face.RotateVector(FVector::RightVector)*(Seat==1?43.:0.);
    FCollisionQueryParams Q(NAME_None,false,this);
    FHitResult Hit;
    if(GetWorld()->LineTraceSingleByChannel(Hit,Origin,Goal+FVector(0,0,91),ECC_Visibility,Q) ||
       !GetWorld()->LineTraceSingleByChannel(Hit,Goal+FVector(0,0,119),Goal-FVector(0,0,69),ECC_Visibility,Q) ||
       Hit.ImpactNormal.Z<.8 || FMath::Abs(Hit.ImpactPoint.Z-Goal.Z)>28.) { ClientNotice(TEXT("Platz besetzt oder blockiert"));return; }
    if(!TeleportTo(Hit.ImpactPoint+FVector(0,0,92.2),Face))return;
    Motor->StopMovementImmediately();
    Motor->DisableMovement();
    bSeated=true;
    ForceNetUpdate();
    ClientNotice(TEXT("E  ·  Aufstehen"));
    UE_LOG(LogTemp,Display,TEXT("SL_SEAT bench=%d"),Seat);
}

void ASLRunner::JumpPressed()
{
    if (bInRiver || bPhone || !AllowsMovement()) return;
    if (bIsCrouched) { UnCrouch(); return; }
    if(bSeated){ServerBench(true);return;}
    if (CanJump()) Jump();
    else if (GetCharacterMovement()->IsFalling() && GetVelocity().Z<0.) BufferedJump=.125f;
}
void ASLRunner::JumpReleased() { StopJumping(); }
void ASLRunner::ToggleFieldHud() { bHideFieldHud = !bHideFieldHud; }
void ASLRunner::ToggleView()
{
    if (bPhone) return;
    if (!bCloseView) SavedDistance=FMath::Max(110.,Rig.preferred);
    bCloseView=!bCloseView;
    Rig.preferred=bCloseView ? 12. : SavedDistance;
}
void ASLRunner::ToggleEvening()
{
    if (bPhone || GetNetMode()!=NM_Standalone) return;
    bEvening=!bEvening;
    if (auto* State=GetWorld()->GetGameState<ASLFieldState>())
    {
        const FName Evening(TEXT("SL_Dusk"));
        if(bEvening) State->Tags.AddUnique(Evening);
        else State->Tags.Remove(Evening);
    }
}

// Short mono contact transients accompany the local survey view until a rig supplies notifies.
#include "SLStepMotion.inl"
void ASLRunner::YawInput(float V) { if (!bPhone && (GetNetMode() != NM_Standalone || (GetWorld()->GetTimeSeconds() >= .85 && FMath::Abs(V) < 76.f))) AddControllerYawInput(V); }
void ASLRunner::PitchInput(float V) { if (!bPhone && (GetNetMode() != NM_Standalone || (GetWorld()->GetTimeSeconds() >= .85 && FMath::Abs(V) < 60.f))) AddControllerPitchInput(V); }
void ASLRunner::StickX(float V) { YawInput(V * 95 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::StickY(float V) { PitchInput(V * 65 * GetWorld()->GetDeltaSeconds()); }
void ASLRunner::Zoom(float V)
{
    if (bPhone || V==0.f) return;
    Rig.preferred=FMath::Clamp(Rig.preferred-25.*V,12.,420.);
    bCloseView=Rig.preferred<105.;
}
void ASLRunner::Closer()
{
    if (bPhone) { ReadClue(-1); return; }
    if(auto* PC=Cast<APlayerController>(GetController());PC && PC->IsInputKeyDown(EKeys::Right)) return;
    Zoom(1);
}
void ASLRunner::Further()
{
    if (bPhone) { ReadClue(1); return; }
    if(auto* PC=Cast<APlayerController>(GetController());PC && PC->IsInputKeyDown(EKeys::Left)) return;
    Zoom(-1);
}
void ASLRunner::Fov() { if(bMap)return; Rig.wideFov = Rig.wideFov < 80 ? 90 : 74; }
void ASLRunner::Shoulder()
{
    if(GetWorld()->GetTimeSeconds()<MeleeUntil){
        bManualMelee=true;
        if(bMirrorMelee){bMirrorMelee=false;return;}
    }
    Rig.right=!Rig.right;
}
void ASLRunner::ToggleCrouch()
{
    if(bInRiver || bSeated || bJoinAddress || bPhone || IsRolling()) return;
    if(IsSliding()){
        if(!HasAuthority() && !StartRoll(true))return;
        ServerRoll();
        return;
    }
    if(bIsCrouched){ UnCrouch(); return; }
    if(AllowsMovement() && GetCharacterMovement()->IsMovingOnGround() && GetVelocity().Size2D()>525.
        && GetWorld()->GetTimeSeconds()-SlideStart>2.){
        if(!HasAuthority()) StartSlide();
        ServerSlide();
        return;
    }
    Crouch();
}
void ASLRunner::Phone() { if(bJoinAddress) return; bPhone = bMap || !bPhone; bMap = false; }
void ASLRunner::Map() { if(bJoinAddress) return; bMap = !bMap; bPhone = bMap; }
void ASLRunner::ClientPing_Implementation(FVector2D LocalMetres, double ServerExpiry)
{
    const auto* State = GetWorld()->GetGameState<ASLFieldState>();
    if (!State) return;
    const double Remaining = ServerExpiry - State->GetServerWorldTimeSeconds();
    if (Remaining <= 0 || ServerExpiry <= LastPingDeadline) return;
    LastPingDeadline = ServerExpiry;
    LivePoint = LocalMetres;
    LivePointUntil = GetWorld()->GetRealTimeSeconds() + FMath::Min(Remaining, 1.5);
}
void ASLRunner::Prev() { if (bPhone && !bMap) Choice = (Choice+seeker::FieldCount-1)%seeker::FieldCount; }
void ASLRunner::Next() { if (bPhone && !bMap) Choice = (Choice+1)%seeker::FieldCount; }
void ASLRunner::Confirm()
{
    if (!bPhone || bMap || Pocket.bOut) return;
    const ASLFieldState* Field = GetWorld()->GetGameState<ASLFieldState>();
    if (!Field || Field->Phase != ESLRound::Hunting)
    {
        ClientNotice_Implementation(TEXT("Teilen ist nur im Duell möglich"));
        return;
    }
    ServerAction(seeker::slotFor(Choice));
}
void ASLRunner::TagTarget() { if (!bPhone && !Pocket.bOut) ServerAction(-1); }

void ASLRunner::ServerGesture_Implementation(uint8 Kind)
{
    const double Now=GetWorld()->GetTimeSeconds();
    if(Kind>2 || Now<NextGesture || bSeated || bInRiver || bIsCrouched || !AllowsMovement() ||
        !GetCharacterMovement()->IsMovingOnGround() || GetVelocity().Size2D()>=10.) return;
    NextGesture=Now+1.;
    ShowGesture(Kind);
}

void ASLRunner::ShowGesture_Implementation(uint8 Kind)
{
    if(Kind>2 || GetNetMode()==NM_DedicatedServer || !BernLoaded.IsValidIndex(27+Kind)) return;
    auto* Sequence=Cast<UAnimSequence>(BernLoaded[27+Kind].Get());
    if(!Sequence || Sequence->GetPlayLength()<=0.f) return;
    GestureClip=27+Kind; GestureUntil=GetWorld()->GetTimeSeconds()+Sequence->GetPlayLength();
    if(StreetClip==GestureClip) StreetClip=-1;
    UE_LOG(LogTemp,Display,TEXT("SL_GESTURE kind=%d length=%.2f"),int(Kind),Sequence->GetPlayLength());
}

void ASLRunner::ServerAction_Implementation(int32 Id)
{
    const double Now = GetWorld()->GetRealTimeSeconds();
    if ((Id != -1 && Id != -3 && !(Id>=100 && Id<109) && !seeker::supported(Id)) || Now < NextInput) return;
    if (Id == 0)
    {
        if (Now < NextCapture) return;
        NextCapture = Now + 5.0;
    }
    NextInput = Now + .25;
    if (auto* GM = GetWorld()->GetAuthGameMode<ASLGameMode>()) GM->Act(this, Id);
}

void ASLRunner::Sync(double Now)
{
    Pocket.Hearts = Rules.hearts;
    Pocket.Cash = Rules.cash;
    Pocket.bOut = !Rules.alive();
    Pocket.OutsideCountdown = Rules.outsideSince < 0 ? -1 : FMath::CeilToInt32(Rules.outsideSince+20-Now);
    auto Wait = [&](int32 Id) { return FMath::Max(0,FMath::CeilToInt32(FMath::Max(Rules.ready[Id],Rules.publishAt)-Now)); };
    Pocket.Waits.SetNum(seeker::FieldCount);
    for (int32 Index = 0; Index < seeker::FieldCount; ++Index)
        Pocket.Waits[Index] = Wait(seeker::FieldContracts[Index]);
    if (Pocket.bOut && !IsHidden())
    {
        SetActorEnableCollision(false);
        GetCharacterMovement()->DisableMovement();
        SetActorHiddenInGame(true);
    }
}

void ASLRunner::ClientClue_Implementation(const FString& Body, const TArray<uint8>& Photo)
{
    FSLClue Entry;
    Entry.Message = Body;
    Entry.Received = GetWorld()->GetRealTimeSeconds();
    if (!Photo.IsEmpty())
    {
        Entry.Photo = FImageUtils::ImportBufferAsTexture2D(TArrayView64<const uint8>(Photo.GetData(), Photo.Num()));
        if (!Entry.Photo) Entry.Message = TEXT("Foto konnte nicht geladen werden");
    }
    Inbox.Insert(MoveTemp(Entry), 0);
    if (Inbox.Num() > 8) Inbox.Pop(EAllowShrinking::No);
    // Do not interrupt someone reviewing an older clue.
    OpenClue = bPhone && !bMap && OpenClue > 0 ? FMath::Min(OpenClue + 1, Inbox.Num() - 1) : 0;
    ClientNotice_Implementation(TEXT("Neuer Hinweis im Handy"));
}

void ASLRunner::ReadClue(int32 Offset)
{
    if (bMap || Inbox.IsEmpty()) return;
    OpenClue = (OpenClue + Offset + Inbox.Num()) % Inbox.Num();
}

void ASLRunner::ClientNotice_Implementation(const FString& Body)
{
    Notice = Body;
    NoticeUntil = GetWorld()->GetRealTimeSeconds() + 3;
}

// Rendering listen server only. No image bytes or transforms accepted from the client.
bool ASLRunner::TakeSelfie(TArray<uint8>& Out)
{
    if (!HasAuthority() || !bHasAvatar || IsRunningDedicatedServer() || !FApp::CanEverRender()) return false;
    FVector Face = GetActorLocation() + FVector(0,0,bIsCrouched ? 27 : 65);
    if(bInRiver) Face.Z=RiverZ+18.;
    const FVector Lens = Face + 105*GetActorForwardVector() + FVector(0,0,13);
    if (GetWorld()->LineTraceTestByChannel(Face,Lens,ECC_Visibility,FCollisionQueryParams(NAME_None,true,this))) return false;
    auto* RT = NewObject<UTextureRenderTarget2D>(this);
    RT->InitCustomFormat(240,160,PF_B8G8R8A8,false);
    RT->UpdateResourceImmediate(true);
    auto* Capture = NewObject<USceneCaptureComponent2D>(this);
    Capture->bCaptureEveryFrame = false;
    Capture->bCaptureOnMovement = false;
    Capture->TextureTarget = RT;
    Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
    Capture->FOVAngle = 77;
    Capture->SetWorldLocationAndRotation(Lens, (Face-FVector(0,0,14)-Lens).Rotation());
    Capture->RegisterComponent();
    Capture->CaptureScene();
    TArray<FColor> Pixels;
    const bool bRead = RT->GameThread_GetRenderTargetResource()->ReadPixels(Pixels);
    Capture->DestroyComponent();
    if (!bRead || Pixels.Num() != 240*160) return false;
    int32 Low = 255, High = 0;
    for (const FColor& Pixel : Pixels)
    {
        Low = FMath::Min(Low, int32(Pixel.G));
        High = FMath::Max(High, int32(Pixel.G));
    }
    if (High-Low < 8) return false;
    TArray64<uint8> Bytes;
    const FImageView Image(Pixels.GetData(),240,160,EGammaSpace::sRGB);
    if (!FImageUtils::CompressImage(Bytes,TEXT("jpg"),Image,72) ||
        Bytes.Num() <= 0 || Bytes.Num() > 24576) return false;
    Out.Append(Bytes.GetData(), int32(Bytes.Num()));
    return true;
}
