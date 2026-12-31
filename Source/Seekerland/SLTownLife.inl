// Shared cosmetic factory for street pedestrians and the neighbourhood shift.
// Keep Mass and Mover from attaching a second controller to the visual child.
static AActor* MakeResident(ASLFieldState* Field,UClass* Type,UObject* Outfit,const FTransform& Site,AActor*& Holder,FResidentMotion& Crowd)
{
    UWorld* W=Field->GetWorld();
    Holder=W->SpawnActorDeferred<AActor>(AActor::StaticClass(),Site,Field,nullptr,ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if(!Holder) return nullptr;
    auto* Child=NewObject<UChildActorComponent>(Holder);
    Holder->AddInstanceComponent(Child);
    Holder->SetRootComponent(Child);
    Child->SetWorldTransform(Site);
    Child->SetChildActorClass(Type);
    Child->RegisterComponent();
    AActor* A=Child->GetChildActor();
    if(A)
    {
        if(A->HasAuthority() && A->GetIsReplicated()) A->SetReplicates(false);
        A->SetActorEnableCollision(false);
        A->SetActorHiddenInGame(true);
        TInlineComponentArray<UActorComponent*> Motion(A);
        for(auto* C:Motion)
        {
            const FString Kind=C->GetClass()->GetName();
            if(Kind.Contains(TEXT("Mover")) || Kind==TEXT("MassAgentComponent"))
            {
                C->Deactivate();
                if(C->IsRegistered()) C->UnregisterComponent();
            }
        }
    }
    Holder->FinishSpawning(Site);
    if(!IsValid(A) || A!=Child->GetChildActor()) { Holder->Destroy(); return nullptr; }
    A->SetActorTickEnabled(false);
    UFunction* Set=A->FindFunction(TEXT("SetMetaHumanInstance"));
    if (!Set || Set->ParmsSize!=sizeof(UObject*)) { Holder->Destroy(); return nullptr; }
    struct FLook { UObject* Instance; } Choice{Outfit};
    A->ProcessEvent(Set,&Choice);
    Crowd.Pedestrians.RemoveAllSwap([](const TWeakObjectPtr<AActor>& P){ return !P.IsValid(); });
    Crowd.Pedestrians.Add(A);
    SLLanes::Ride::TrackPedestrian(A);
    return A;
}

// Pause the pedestrian route while reacting. Returning to the route restores
// the same point in the walk instead of catching up five seconds in one frame.
struct FTownClock
{
    double Since=-1., Paused=0.;
    static FName Tag(){ static const FName Name(TEXT("SL.React")); return Name; }
    bool Held(AActor* Actor,double Now){
        if(Actor->ActorHasTag(Tag())){ if(Since<0.) Since=Now; return true; }
        if(Since>=0.){ Paused+=Now-Since; Since=-1.; }
        return false;
    }
};

#include "SLStrikeArc.inl"

struct FTownAction
{
    enum class EMove : uint8 { Swing, Slip, Parry, Brace, Stagger, Fold, Down, Flinch, Watch, Monitor, CheckTime, Hail, Browse, Shade, Cover, Stock, Survey, Sprint, Hurt, Deflect };
    static constexpr double ResidentSwingSeconds=.60, DeflectSeconds=.78;
    struct FLayer {
        TWeakObjectPtr<USkeletalMeshComponent> Mesh;
        TWeakObjectPtr<AActor> Subject;
        FDelegateHandle Handle;
        EMove Move;
        double End;
        bool HoldsRoute;
    };
    TArray<FLayer> Layers;
#if UE_BUILD_DEVELOPMENT
    static inline TWeakObjectPtr<AActor> LastPlayerBlow;
#endif
    struct FStrikeContact {
        USkeletalMeshComponent* Mesh=nullptr;
        FVector Offset=FVector::ZeroVector;
        double Score=0.;
    };
    TWeakObjectPtr<AActor> Intended;
    FVector SwingFacing=FVector::ForwardVector, InitialOffset=FVector::ZeroVector;
    FStrikeArc Arc;
    double SwingStart=0.;
    TWeakObjectPtr<ASLRunner> Attacker;
    TMap<TWeakObjectPtr<AActor>,double> Recent;
    double Next=0., Impact=-1., ScanAt=0., StartleAt=0.;
    int32 Hand=0, ComboStep=0;

    // Both rigs expose the same major joints but use different animation
    // skeletons. Work in component space and leave the original clip installed.
    static void Pose(USkeletalMeshComponent* Mesh,EMove Move,FVector Push,double T,
                     const FSLContactPose* Take=nullptr,double Beat=.18,int32 Lead=1)
    {
        const auto* Asset=Mesh->GetSkeletalMeshAsset();
        if(!Asset) return;
        const auto& Ref=Asset->GetRefSkeleton();
        const auto& Source=Mesh->GetComponentSpaceTransforms();
        const int32 N=FMath::Min(Ref.GetNum(),Source.Num());
        const int32 Hip=Ref.FindBoneIndex(TEXT("pelvis"));
        if(Hip<0 || Hip>=N) return;
        const auto& Frame=Mesh->GetComponentTransform();
        const FVector Up=Frame.InverseTransformVectorNoScale(FVector::UpVector);
        const FVector Front=Frame.InverseTransformVectorNoScale(Mesh->GetOwner()->GetActorForwardVector());
        const FVector Side=Up^Front;
        const FVector Away=Frame.InverseTransformVectorNoScale(Push);
        auto WorldDir=[&](const FVector& Local){return Front*Local.X+Side*Local.Y+Up*Local.Z;};
        // Called on the game thread after animation evaluation. Edit only the
        // finalized pose, restoring ordinary double buffering before returning.
        Mesh->SetComponentSpaceTransformsDoubleBuffering(false);
        auto& P=Mesh->GetEditableComponentSpaceTransforms();
        if(&P!=&Source) P=Source;
        auto Turn=[&](int32 I,FQuat Q,double Weight){
            if(I<0 || I>=N || Weight<=0.) return;
            Q=FQuat::Slerp(FQuat::Identity,Q,Weight).GetNormalized();
            const FVector Pivot=P[I].GetLocation();
            for(int32 K=I;K<N;++K){
                if(K!=I && !Ref.BoneIsChildOf(K,I)) continue;
                P[K].SetLocation(Pivot+Q.RotateVector(P[K].GetLocation()-Pivot));
                P[K].SetRotation((Q*P[K].GetRotation()).GetNormalized());
            }
        };
        auto Joint=[&](const TCHAR* Name){return Ref.FindBoneIndex(FName(Name));};
        auto Aim=[&](int32 I,int32 J,FVector Goal,double Weight){
            if(I<0 || J<0 || I>=N || J>=N) return;
            const FVector D=(P[J].GetLocation()-P[I].GetLocation()).GetSafeNormal();
            if(!D.IsNearlyZero()) Turn(I,FQuat::FindBetweenNormals(D,Goal.GetSafeNormal()),Weight);
        };
        auto Ramp=[T](double Begin,double End){return FMath::SmoothStep(Begin,End,T);};
        if(Move==EMove::Sprint){
            // The crowd skeleton ships with a walk only. Use its actual ankle
            // separation for phase so the arm drive follows playback speed.
            const int32 L=Joint(TEXT("foot_l")),R=Joint(TEXT("foot_r"));
            if(L>=0 && L<N && R>=0 && R<N){
                const double Cycle=FMath::Clamp(((P[L].GetLocation()-P[R].GetLocation())|Front)/62.,-1.,1.);
                const double Effort=FMath::SmoothStep(1.86,2.55,T);
                const double HeightDelta=(P[L].GetLocation()-P[R].GetLocation())|Up;
                Turn(Joint(TEXT("spine_01")),FQuat(Side,.15+.13*Effort)*FQuat(Up,Cycle*.16),1.);
                Turn(Joint(TEXT("neck_01")),FQuat(Side,-.09-.09*Effort),1.);
                for(int K=0;K<2;++K){
                    const double S=K?1.:-1.,Drive=S*Cycle;
                    const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                    Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,
                        Front*(Drive*.84-.24)+Side*(S*.21)-Up*.87,.93);
                    Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),
                        Front*.87-Side*(S*.23)+Up*(Drive*.89+.28),.93);
                    // Relative ankle height also works on rigs whose origin
                    // isn't the floor. Fold the heel first, then drive the
                    // airborne knee forward. Leave the planted leg untouched.
                    const double Air=FMath::SmoothStep(1.5,11.,K?-HeightDelta:HeightDelta);
                    const double Knee=.17+.18*Effort;
                    Turn(Joint(K?TEXT("thigh_r"):TEXT("thigh_l")),FQuat(Side,-Knee),Air);
                    Turn(Joint(K?TEXT("calf_r"):TEXT("calf_l")),FQuat(Side,.51+.23*Effort),Air);
                }
            }
        }else if(Move==EMove::Hurt){
            // A short loss of balance, then support the struck arm and
            // gradually release the protective posture before walking on.
            const double S=(Away|Side)>0.?-1.:1.;
            const double W=Ramp(0.,.32)*(1.-Ramp(2.35,3.25));
            const double Jolt=Ramp(0.,.13)*(1.-Ramp(.14,.49));
            Turn(Joint(TEXT("spine_01")),FQuat(Up^Away,.36),Jolt);
            Turn(Joint(TEXT("spine_02")),FQuat(Side,.31)*FQuat(Front,S*.19),W);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.19)*FQuat(Up,S*.23),W);
            for(int K=0;K<2;++K){
                const double D=K?1.:-1.;
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Front*(D==S?.28:.58)-Up,W);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Front*.35-Side*D+Up*(D==S?.3:.58),W);
            }
        }else if(Move==EMove::Parry || Move==EMove::Brace){
            const double Raise=Move==EMove::Brace?1.:Ramp(0.,.08)*(1.-Ramp(.30,.46));
            Turn(Joint(TEXT("spine_02")),FQuat(Side,.19)*FQuat(Up,-.16),Raise);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.13),Raise);
            for(int32 K=0;K<2;++K){
                const FVector Out=Side*(K?1.:-1.);
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Front*.81+Out*.21-Up*.63,Raise);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Front*.19-Out*.36+Up,Raise);
            }
        }else if(Move==EMove::Deflect){
            // Start at punch extension, carry the striking wrist outwards,
            // then draw it back as the shoulder recovers. Keep both feet planted.
            const double Sign=Lead?1.:-1.;
            const double Open=Ramp(0.,.14)*(1.-Ramp(.31,.61));
            const double Reach=1.-Ramp(.14,.49);
            const double Hold=1.-Ramp(.46,DeflectSeconds);
            Turn(Joint(TEXT("spine_01")),FQuat(Up,Sign*(.41*Open-.46*Reach))*FQuat(Side,-.19*Open),Hold);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,-Sign*.22*Open),Hold);
            for(int32 K=0;K<2;++K){
                const FVector Out=Side*(K?1.:-1.);
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                const double Extend=K==Lead?Reach:0., Sweep=K==Lead?Open:0.;
                const FVector Upper=FMath::Lerp(Front*.48+Out*.21-Up*.76,Front+Out*.09-Up*.08,Extend);
                const FVector Lower=FMath::Lerp(Front*.28-Out*.33+Up,Front-Out*.27+Up*.13,Extend);
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Upper+Out*(.93*Sweep),Hold);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Lower+(Out*1.24+Up*.27)*Sweep,Hold);
            }
        }else if(Move==EMove::Slip){
            const double Dip=Ramp(0.,.11)*(1.-Ramp(.19,.42));
            const double Lean=FMath::Clamp(Away|Side,-1.,1.);
            Turn(Joint(TEXT("spine_01")),FQuat(Front,-.38*Lean)*FQuat(Side,.19),Dip);
            Turn(Joint(TEXT("neck_01")),FQuat(Front,.15*Lean),Dip);
            for(int32 K=0;K<2;++K){
                const double Sign=K?1.:-1.;
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Front*.6+Side*(Sign*.23)-Up*.76,Dip);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Front*.29-Side*(Sign*.28)+Up,Dip);
            }
        }else if(Move==EMove::Browse){
            // Scan the display, lean towards a choice, then draw the hand back.
            const double Lean=Ramp(0.,.82)*(1.-Ramp(3.52,4.40));
            const double Reach=Ramp(1.29,1.97)*(1.-Ramp(2.80,3.53));
            const int32 Elbow=Joint(TEXT("lowerarm_r"));
            Turn(Joint(TEXT("spine_01")),FQuat(Side,.095),Lean);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,.24*FMath::Sin(1.93*T))*FQuat(Side,.21),Lean);
            Aim(Joint(TEXT("upperarm_r")),Elbow,Front*.48+Side*.28-Up*.83,Reach);
            Aim(Elbow,Joint(TEXT("hand_r")),Front-Side*.35-Up*.12,Reach);
        }else if(Move==EMove::Cover){
            // Duck into one shoulder, raise a forearm and pull the collar in.
            const double W=Ramp(.12,.84)*(1.-Ramp(3.38,4.39));
            Turn(Joint(TEXT("spine_01")),FQuat(Side,.15)*FQuat(Front,.06),W);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.17)*FQuat(Up,-.20),W);
            const int32 R=Joint(TEXT("lowerarm_r")),L=Joint(TEXT("lowerarm_l"));
            Aim(Joint(TEXT("upperarm_r")),R,Front*.72+Side*.54+Up*.52,W);
            Aim(R,Joint(TEXT("hand_r")),-Side*.89+Up*.48-Front*.17,W);
            Aim(Joint(TEXT("upperarm_l")),L,Front*.36-Side*.19-Up*.95,W);
            Aim(L,Joint(TEXT("hand_l")),Up+Side*.51-Front*.13,W);
        }else if(Move==EMove::Stock){
            // Both hands move together as the shopkeeper straightens one row.
            const double W=Ramp(0.,.72)*(1.-Ramp(3.49,4.40));
            const double Reach=Ramp(.58,1.34)*(1.-Ramp(2.85,3.58));
            const double Across=Ramp(1.35,2.59)-.5;
            Turn(Joint(TEXT("spine_02")),FQuat(Side,.17)*FQuat(Up,.27*Across),W);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.24),W);
            for(int32 K=0;K<2;++K){
                const double Sign=K?1.:-1.;
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,
                    Front*(.35+.6*Reach)+Side*(Sign*.25+Across*.32)-Up*(1.-.53*Reach),W);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),
                    Front+Side*(Across*.25-Sign*.38)+Up*(.88-.74*Reach),W);
            }
        }else if(Move==EMove::Survey){
            // A brief double take. This follows a disturbance without tracking
            // any particular player once the observer has lost sight of it.
            const double W=Ramp(.1,.69)*(1.-Ramp(3.71,4.37));
            const double Sweep=.56*Ramp(.1,.94)-.96*Ramp(1.41,2.27)+.44*Ramp(2.86,3.68);
            Turn(Joint(TEXT("spine_02")),FQuat(Up,.44*Sweep),W);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,Sweep)*FQuat(Side,.09*FMath::Sin(4.*T)),W);
            Turn(Joint(TEXT("head")),FQuat(Up,.21*Sweep),W);
        }else if(Move==EMove::Shade){
            // A second visitor scans the pit from below the brow.
            const double W=Ramp(.23,1.07)*(1.-Ramp(3.32,4.34));
            const int32 Elbow=Joint(TEXT("lowerarm_r")),Head=Joint(TEXT("head"));
            Turn(Joint(TEXT("spine_01")),FQuat(Side,.085),W);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,.18*FMath::Sin(1.95*T))*FQuat(Side,.16),W);
            Aim(Joint(TEXT("upperarm_r")),Elbow,Front*.66+Side*.73+Up*.25,W);
            if(Head>=0 && Head<N && Elbow>=0 && Elbow<N)
                Aim(Elbow,Joint(TEXT("hand_r")),P[Head].GetLocation()+Front*19.+Up*11.-P[Elbow].GetLocation(),W);
        }else if(Move==EMove::CheckTime){
            // Kante D: look up, raise the left wrist, look back up before moving off.
            const double Lift=Ramp(.74,1.49)*(1.-Ramp(2.66,3.32));
            const double Read=Ramp(1.02,1.65)*(1.-Ramp(2.56,3.1));
            const double Sign=Ramp(0.,.49)*(1.-Ramp(3.88,4.42))*(1.-Read);
            const int32 Elbow=Joint(TEXT("lowerarm_l"));
            Turn(Joint(TEXT("spine_01")),FQuat(Side,.09*Read-.08*Sign),1.);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.37*Read-.25*Sign),1.);
            Aim(Joint(TEXT("upperarm_l")),Elbow,Front*.84-Side*.26-Up*.55,Lift);
            Aim(Elbow,Joint(TEXT("hand_l")),Front*.36+Side*.72+Up*.68,Lift);
        }else if(Move==EMove::Hail){
            const double Wave=Ramp(.45,1.23)*(1.-Ramp(2.85,3.67));
            const int32 Elbow=Joint(TEXT("lowerarm_r"));
            Turn(Joint(TEXT("neck_01")),FQuat(Up,.34*FMath::Sin(T*1.55)),Ramp(0.,.4)*(1.-Ramp(3.82,4.41)));
            Aim(Joint(TEXT("upperarm_r")),Elbow,Front*.69+Side*.55+Up*.46,Wave);
            Aim(Elbow,Joint(TEXT("hand_r")),Up+Front*.25+Side*(.28*FMath::Sin(T*7.)),Wave);
        }else if(Move==EMove::Watch || Move==EMove::Monitor){
            const double W=Ramp(0.,.62)*(1.-Ramp(3.62,4.42));
            const int32 Elbow=Joint(TEXT("lowerarm_r"));
            if(Move==EMove::Watch){
                const FVector D=Away.GetSafeNormal();
                const double Point=Ramp(.45,1.29)*(1.-Ramp(3.1,3.9));
                Turn(Joint(TEXT("spine_01")),FQuat(Side,.12),W);
                Turn(Joint(TEXT("neck_01")),FQuat(Side,.10),W);
                Aim(Joint(TEXT("upperarm_r")),Elbow,D-Up*.21,Point);
                Aim(Elbow,Joint(TEXT("hand_r")),D+Up*.13,Point);
            }else{
                const int32 Head=Joint(TEXT("head"));
                Aim(Joint(TEXT("upperarm_r")),Elbow,Front*.6+Side*.55-Up*.28,W);
                if(Head>=0 && Head<N && Elbow>=0 && Elbow<N)
                    Aim(Elbow,Joint(TEXT("hand_r")),P[Head].GetLocation()+Side*11.+Up*7.-P[Elbow].GetLocation(),W);
                Aim(Joint(TEXT("upperarm_l")),Joint(TEXT("lowerarm_l")),Front*.6-Side*.4-Up*.5,W);
                Aim(Joint(TEXT("lowerarm_l")),Joint(TEXT("hand_l")),Front+Up*(.35+.42*FMath::Sin(6.*T)),W);
            }
        }else if(Move==EMove::Fold){
            // No room to stretch out. Drop onto both knees, chin to the chest.
            const double Bend=Ramp(.03,.57);
            Turn(Joint(TEXT("spine_01")),FQuat(Side,.66),Bend);
            Turn(Joint(TEXT("neck_01")),FQuat(Side,.46),Bend);
            for(int32 K=0;K<2;++K){
                const int32 Knee=Joint(K?TEXT("calf_r"):TEXT("calf_l"));
                Aim(Joint(K?TEXT("thigh_r"):TEXT("thigh_l")),Knee,Front*.44-Up,Bend);
                Aim(Knee,Joint(K?TEXT("foot_r"):TEXT("foot_l")),-Front-Up*.12,Bend);
            }
            for(int32 K=Hip;K<N;++K)
                if(K==Hip || Ref.BoneIsChildOf(K,Hip)) P[K].AddToTranslation(-Up*(44.*Bend));
        }else if(Move==EMove::Flinch){
            const double Lift=Ramp(0.,.16)*(1.-Ramp(.43,.93));
            const double Look=FMath::Clamp((Away|Side)*.71,-.65,.65);
            Turn(Joint(TEXT("spine_01")),FQuat(Up,Look*.38)*FQuat(Side,-.16),Lift);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,Look)*FQuat(Side,.17),Lift);
            for(int32 K=0;K<2;++K){
                const double Sign=K?1.:-1.;
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Front*.59+Side*Sign*.6-Up*.65,Lift);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Front*.21-Side*Sign*.32+Up,Lift);
            }
        }else if(Move==EMove::Swing){
            const double Guard=Ramp(0.,Beat*.59)*(1.-Ramp(Beat+.075,.58));
            // The slower counter used to drop its overlay mid-stride.
            // Settle the hips and wrist before the delegate is removed.
            const double Reach=Ramp(Beat*.29,Beat)*(1.-Ramp(Beat+.022,FMath::Min(.58,Beat+.21)));
            const double Pull=Ramp(0.,Beat*.36)*(1.-Ramp(Beat*.36,Beat*.87));
            const double Sign=Lead?1.:-1.;
            const double Follow=Ramp(Beat*.81,Beat+.043)*(1.-Ramp(Beat+.066,FMath::Min(.58,Beat+.28)));
            const double Twist=FMath::Clamp((Take?Take->Twist*.73:0.)+Sign*(.21*Pull-.52*Reach-.16*Follow),-.87,.87);
            // Drive off the rear leg. Move the hip and torso over the stance,
            // retaining both animated sole contacts and the original root.
            // Steer the extending arm towards the torso captured at wind-up.
            // Counters supply a unit direction, player punches a chest offset in cm.
            const bool HasAim=Push.SizeSquared2D()>4. && (Away|Front)>0.;
            const double CrossBody=HasAim?FMath::Clamp(FMath::Atan2(Away|Side,Away|Front),-.67,.67):0.;
            const double High=HasAim?FMath::Clamp((Away|Up)/FMath::Max(64.,Push.Size2D()),-.24,.24):0.;
            const FVector Extend=Front*FMath::Cos(CrossBody)+Side*FMath::Sin(CrossBody);
            const FVector Drive=Extend*(9.*Follow-3.5*Pull)-Up*(3.8*Pull+2.*Reach)-Side*(Sign*3.*Reach);
            for(int K=0;K<2;++K){
                const int Thigh=Joint(K?TEXT("thigh_r"):TEXT("thigh_l"));
                const int Knee=Joint(K?TEXT("calf_r"):TEXT("calf_l"));
                const int Foot=Joint(K?TEXT("foot_r"):TEXT("foot_l"));
                if(Thigh<0 || Knee<0 || Foot<0 || Foot>=N || Knee>=N || Thigh>=N)continue;
                const FVector Ankle=P[Foot].GetLocation();
                const FVector Bend=P[Knee].GetLocation()+Drive*.5+Front*(Pull*5.);
                for(int J=Thigh;J<N;++J)if(J==Thigh || Ref.BoneIsChildOf(J,Thigh))P[J].AddToTranslation(Drive);
                Aim(Thigh,Knee,Bend-P[Thigh].GetLocation(),1.);
                Aim(Knee,Foot,Ankle-P[Knee].GetLocation(),1.);
                const FVector Settle=Ankle-P[Foot].GetLocation();
                for(int J=Foot;J<N;++J)if(J==Foot || Ref.BoneIsChildOf(J,Foot))P[J].AddToTranslation(Settle);
            }
            const int Spine=Joint(TEXT("spine_01"));
            P[Hip].AddToTranslation(Drive);
            if(Spine>=0)for(int J=Spine;J<N;++J)if(J==Spine || Ref.BoneIsChildOf(J,Spine))P[J].AddToTranslation(Drive);
            // Only the slower NPC punches signal their lead shoulder before contact.
            if(Beat>.30){
                const double Load=Ramp(0.,Beat*.42)*(1.-Ramp(Beat*.42,Beat));
                Turn(Joint(TEXT("spine_02")),FQuat(Up,Sign*.19)*FQuat(Side,-.095),Load);
                Turn(Joint(TEXT("neck_01")),FQuat(Up,-Sign*.14),Load);
            }
            Turn(Joint(TEXT("spine_01")),FQuat(Up,Twist*.71+CrossBody*.48*Reach),Guard);
            Turn(Joint(TEXT("spine_03")),FQuat(Up,Twist*.29)*FQuat(Side,(Take?Take->Lean*.64:0.)+.2*Follow),Guard);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,-Twist*.62),Guard);
            // Carry the shoulder through contact, then recover into guard.
            for(int32 K=0;K<2;++K){
                const bool Right=K!=0,Active=K==Lead;
                const int32 Arm=Joint(Right?TEXT("upperarm_r"):TEXT("upperarm_l"));
                const int32 Elbow=Joint(Right?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                const int32 Wrist=Joint(Right?TEXT("hand_r"):TEXT("hand_l"));
                const FVector Outside=Side*(Right?1.:-1.);
                const FVector Upper=Active?Front*(.35-.24*Pull)+Outside*.24-Up:Front*.46+Outside*.1-Up;
                const FVector Lower=Active?Front*.57-Outside*.3+Up:Front*.42-Outside*.51+Up;
                const double Lock=Active?Reach*(Take?.86:1.):0.;
                const int Clavicle=Joint(Right?TEXT("clavicle_r"):TEXT("clavicle_l"));
                Turn(Clavicle,FQuat(Up,-Sign*.23)*FQuat(Side,.07),Active?Follow:0.);
                const double Cover=Active?0.:Reach*.79;
                const FVector CoverUpper=FMath::Lerp(Take?WorldDir(Take->Upper[K]):Upper,Front*.58+Outside*.24-Up*.61,Cover);
                const FVector CoverLower=FMath::Lerp(Take?WorldDir(Take->Lower[K]):Lower,Front*.16-Outside*.37+Up,Cover);
                Aim(Arm,Elbow,FMath::Lerp(CoverUpper,Extend+Outside*.09+Up*(High-.08),Lock),Guard);
                Aim(Elbow,Wrist,FMath::Lerp(CoverLower,Extend-Outside*.27+Up*(High+.13),Lock),Guard);
            }
            static const TCHAR* const Fingers[2][4]={
                {TEXT("index_01_l"),TEXT("middle_01_l"),TEXT("ring_01_l"),TEXT("pinky_01_l")},
                {TEXT("index_01_r"),TEXT("middle_01_r"),TEXT("ring_01_r"),TEXT("pinky_01_r")}};
            for(const TCHAR* Finger:Fingers[Lead]){
                const int32 J=Joint(Finger);
                if(J>=0 && J<N) Turn(J,FQuat(P[J].GetRotation().GetAxisZ(),Sign*1.13),Guard);
            }
            // Keep the source rig's IK goals on the hands for the MetaHuman pass.
            for(int32 K=0;K<2;++K){
                const int32 Target=Joint(K?TEXT("ik_hand_r"):TEXT("ik_hand_l"));
                const int32 Wrist=Joint(K?TEXT("hand_r"):TEXT("hand_l"));
                if(Target>=0 && Target<N && Wrist>=0 && Wrist<N){
                    const FTransform Initial=P[Target];
                    P[Target].Blend(Initial,P[Wrist],Guard);
                }
            }
        }else{
            const bool Falling=Move==EMove::Down;
            const double Brace=Ramp(0.,.14)*(1.-Ramp(.18,Move==EMove::Stagger?.54:.62));
            const double Fall=Falling?Ramp(.065,.64):0.;
            const double Down=Fall*(1.-Ramp(3.85,4.95));
            const double Bounce=Ramp(.63,.715)*(1.-Ramp(.715,.89))*Down;
            const double Buckle=Falling?Ramp(.04,.25)*(1.-Ramp(.25,.58)):0.;
            const double SideSign=(Side|Away)<0.?-1.:1.;
            const FVector Cross=Up^Away;
            const double StartHeight=P[Hip].GetLocation()|Up;
            const double Rise=Falling?Ramp(3.82,4.45)*(1.-Ramp(4.50,5.30)):0.;
            Turn(Joint(TEXT("spine_01")),FQuat(Up^Away,.47),Brace);
            Turn(Joint(TEXT("neck_01")),FQuat(Up^Away,.28),Brace);
            const double Recoil=Take?Ramp(0.,.095)*(1.-Ramp(Falling?.17:.28,Falling?.4:.52)):0.;
            if(Take){
                Turn(Joint(TEXT("spine_02")),FQuat(Up,Take->Twist*.46),Recoil);
                Turn(Joint(TEXT("spine_03")),FQuat(Up^Away,FMath::Abs(Take->Lean)*.37),Recoil);
            }
            Turn(Joint(TEXT("spine_04")),FQuat(Side,.55),Rise);
            Turn(Joint(TEXT("spine_01")),FQuat(Up,SideSign*.29)*FQuat(Side,.27),Buckle);
            Turn(Joint(TEXT("neck_01")),FQuat(Up,SideSign*.48)*FQuat(Side,.18),Down);
            Turn(Joint(TEXT("spine_03")),FQuat(Cross,.145),Bounce);
            const double Weight=FMath::Max3(Brace,Down,Rise);
            for(int K=0;K<2;++K){
                const double S=K?1.:-1.;
                const int32 Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                FVector Upper=Front*.4+Side*S*.54-Up,Lower=Front*.66-Side*S*.21+Up*(.92-Down*1.3);
                if(Take){
                    Upper=FMath::Lerp(Upper,WorldDir(Take->Upper[K]),Recoil*.81);
                    Lower=FMath::Lerp(Lower,WorldDir(Take->Lower[K]),Recoil*.83);
                }
                Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,Upper,Weight);
                Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),Lower,Weight);
                if(Falling){
                    const int32 Knee=Joint(K?TEXT("calf_r"):TEXT("calf_l"));
                    Aim(Joint(K?TEXT("thigh_r"):TEXT("thigh_l")),Knee,-Away*(.44+S*.18)-Up,Weight);
                    Aim(Knee,Joint(K?TEXT("foot_r"):TEXT("foot_l")),Away*.51-Up,Weight);
                }
            }
            if(Down>0.){
                // Let the hips give way first. Keep both hands and one bent leg
                // off the ground while the second leg trails the impact.
                Turn(Hip,FQuat(Away,SideSign*.24)*FQuat(Cross,1.54),Down);
                for(int K=0;K<2;++K){
                    const double S=K?1.:-1.;
                    const bool Bent=S==SideSign;
                    const int Knee=Joint(K?TEXT("calf_r"):TEXT("calf_l"));
                    const int Elbow=Joint(K?TEXT("lowerarm_r"):TEXT("lowerarm_l"));
                    Aim(Joint(K?TEXT("thigh_r"):TEXT("thigh_l")),Knee,
                        -Away+Cross*S*.31+Up*(Bent?.57:.06),Down);
                    Aim(Knee,Joint(K?TEXT("foot_r"):TEXT("foot_l")),
                        -Away+Cross*S*.07-Up*(Bent?.73:.2),Down);
                    Aim(Joint(K?TEXT("upperarm_r"):TEXT("upperarm_l")),Elbow,
                        Cross*S*.88-Away*(Bent?.95:.21)+Up*.05,Down);
                    Aim(Elbow,Joint(K?TEXT("hand_r"):TEXT("hand_l")),
                        Cross*S*.71+Away*(Bent?-.63:.67)+Up*(.06+Bounce*.4),Down);
                }
                double Low=StartHeight;
                for(const TCHAR* Name:{TEXT("head"),TEXT("spine_03"),TEXT("lowerarm_l"),TEXT("lowerarm_r"),
                    TEXT("hand_l"),TEXT("hand_r"),TEXT("foot_l"),TEXT("foot_r"),TEXT("calf_l"),TEXT("calf_r")}){
                    const int J=Joint(Name);
                    if(J>=0 && J<N)Low=FMath::Min(Low,(P[J].GetLocation()|Up)-5.);
                }
                const double Drop=FMath::Min(StartHeight-16.,Low)*Down;
                const FVector Shift=Away*(61.*Down+4.*Bounce)+Up*(6.*Bounce-Drop-10.*Buckle);
                for(int32 K=Hip;K<N;++K)
                    if(K==Hip || Ref.BoneIsChildOf(K,Hip)) P[K].AddToTranslation(Shift);
            }
        }
        Mesh->SetComponentSpaceTransformsDoubleBuffering(true);
    }

    void Start(USkeletalMeshComponent* Mesh,EMove Move,FVector Push,double Now,
               ASLRunner* Source=nullptr,int32 Lead=1,double Beat=.18,bool FinishCombo=false)
    {
        if(!Mesh || !Mesh->GetSkeletalMeshAsset()) return;
        const bool Swing=Move==EMove::Swing;
        const bool HoldsRoute=!Swing && Move!=EMove::Slip && Move!=EMove::Deflect && Mesh->GetOwner()!=Source;
        if(HoldsRoute){
            Mesh->GetOwner()->Tags.AddUnique(FTownClock::Tag());
            if(auto* Clip=Mesh->GetSingleNodeInstance()) Clip->SetPlaying(false);
        }
        TWeakObjectPtr<ASLRunner> Driver=Source;
        int32 TakeId=Swing?Lead:(Move==EMove::Stagger || Move==EMove::Down?2:INDEX_NONE);
        // Pin the take for this action. A late async completion cannot switch
        // from the fallback pose half way through a swing.
        FSLContactPose Probe;
        if(Move==EMove::Down && Source && Source->ContactPose(4,0.,Lead,Probe)){
            TakeId=4;
            UE_LOG(LogTemp,Display,TEXT("SL_FALL source=MC_Sample"));
        }
        else if(Swing && FinishCombo && Source && Source->ContactPose(3,0.,Lead,Probe))TakeId=3;
        else if(!Source || TakeId<0 || !Source->ContactPose(TakeId,0.,Lead,Probe))TakeId=INDEX_NONE;
        double FlinchSeconds=.94;
        if(Move==EMove::Flinch){
            if(auto* R=FindResponse(Mesh->GetOwner()))FlinchSeconds=FMath::Clamp(R->Stop-Now,.2,.94);
        }
        const double PoseDuration=Swing?.58:Move==EMove::Stagger?.54:Move==EMove::Flinch?FlinchSeconds:Move==EMove::Hurt?3.25:
            Move==EMove::Deflect?DeflectSeconds:Move==EMove::Parry?.46:Move==EMove::Brace?.8:Move==EMove::Slip?.42:HoldsRoute?5.3:2.;
        const auto Call=FOnBoneTransformsFinalizedMultiCast::FDelegate::CreateWeakLambda(Mesh,[Mesh,Move,Push,Now,Driver,TakeId,Lead,Beat,PoseDuration](){
            if(!Mesh->GetOwner() || !Mesh->GetWorld())return;
            const double T=Mesh->GetWorld()->GetTimeSeconds()-Now;
            if(Move==EMove::Swing && T>=PoseDuration)return;
            const double Offset=Move==EMove::Swing?FMath::Clamp(T-Beat,-.21,.22):T-.13;
            FSLContactPose Sample;
            const auto* Pawn=Driver.Get();
            const bool Sampled=TakeId>=0 && Pawn && Pawn->ContactPose(TakeId,Offset,Lead,Sample);
            const double Phase=Move==EMove::Flinch?T*.94/PoseDuration:T;
            Pose(Mesh,Move,Push,Phase,Sampled?&Sample:nullptr,Beat,Lead);
        });
        // A missed counter stays punishable until movement resumes, even
        // after the final pose has faded. Keep the player's combo timing.
        const double LayerDuration=Swing && Mesh->GetOwner()!=Source?ResidentSwingSeconds:PoseDuration;
        Layers.Add({Mesh,Mesh->GetOwner(),Mesh->RegisterOnBoneTransformsFinalizedDelegate(Call),Move,
                    Now+LayerDuration,HoldsRoute});
    }

#include "SLStreetEncounter.inl"

    FStrikeContact SelectContact(ASLRunner* Player,const FResidentMotion& Crowd,double Now,double Late)
    {
        const FVector Chest=Player->GetActorLocation()+FVector(0,0,33);
        FStrikeContact Best;
        for(const auto& Candidate:Crowd.Pedestrians){
            auto* Person=Candidate.Get();
            if(!Person || Person->IsHidden() ||
               FVector::DistSquared2D(Person->GetActorLocation(),Chest)>210.*210.)continue;
            if(Person->ActorHasTag(FTownClock::Tag())){
                const auto* R=FindResponse(Person);
                if(!R)continue;
                // Both missed and deflected punches leave a counter opening.
                if(Now<R->Stop && R->Contact<0. && !Layers.ContainsByPredicate([Person](const FLayer& L){
                    return L.Subject.Get()==Person && (L.Move==EMove::Swing || L.Move==EMove::Deflect);
                }))continue;
            }
            auto* Mesh=FindMesh(Person);
            if(!Mesh)continue;
            const FVector Torso=PunchTorso(Mesh);
            const FVector Offset=Torso-Chest;
            auto ScoreAt=[&](FVector D){
                return Arc.Score(D|SwingFacing,SwingFacing.X*D.Y-SwingFacing.Y*D.X,D.Size2D(),D.Z);
            };
            const bool Locked=Person==Intended.Get();
            if(!Locked && !InitialOffset.IsZero() &&
               !FStrikeArc::Intercepts(Offset.X,Offset.Y,InitialOffset.X,InitialOffset.Y))continue;
            double Score=ScoreAt(Offset);
            if(Locked && Score<0. && (Offset|SwingFacing)>0. && FMath::Abs(Offset.Z)<=55.){
                const double T=FStrikeArc::Rewind(Now-SwingStart,Late,(InitialOffset-Offset).Size());
                Score=ScoreAt(FMath::Lerp(Offset,InitialOffset,T));
            }
            if(Score<0. || (!Locked && Best.Mesh && Score>=Best.Score))continue;
            // Always recheck the present corridor. Cosmetic meshes have no
            // collision, so a visibility ray alone would pass through a crowd.
            const FVector Contact(Torso.X,Torso.Y,FMath::Clamp(Chest.Z,Torso.Z-20.,Torso.Z+20.));
            if(!ClearPunch(Crowd,Player,Person,Chest,Contact))continue;
            if(Locked)return {Mesh,Offset,Score};
            Best={Mesh,Offset,Score};
        }
        return Best;
    }

    void AimBlow(ASLRunner* Player,const FResidentMotion& Crowd,double Now)
    {
#if UE_BUILD_DEVELOPMENT
        LastPlayerBlow.Reset();
#endif
        Intended.Reset();
        InitialOffset=FVector::ZeroVector;
        SwingStart=Now;
        SwingFacing=Player->StrikeFacing();
        const FVector ViewOffset=Player->View->GetComponentLocation()-Player->GetActorLocation();
        const FVector ViewFacing=Player->View->GetForwardVector().GetSafeNormal2D();
        Arc.Shoulder=(ViewFacing|SwingFacing)>.90?
            FMath::Clamp(ViewFacing.X*ViewOffset.Y-ViewFacing.Y*ViewOffset.X,-80.,80.):0.;
        const auto Aim=SelectContact(Player,Crowd,Now,0.);
        if(Aim.Mesh){
            Intended=Aim.Mesh->GetOwner();
            InitialOffset=Aim.Offset;
            UE_LOG(LogTemp,Verbose,TEXT("SL_SWING_AIM target=%u combo=%d"),Intended->GetUniqueID(),ComboStep);
        }
    }

    void Update(ASLFieldState* Field,FResidentMotion& Crowd,double Now)
    {
        for(int32 I=Layers.Num()-1;I>=0;--I){
            const FLayer& Layer=Layers[I];
            if(Now<Layer.End && Layer.Mesh.IsValid()) continue;
            // The outfit may replace its body component while a reaction is active.
            if(Layer.HoldsRoute && !FindResponse(Layer.Subject.Get())){
                if(auto* Actor=Layer.Subject.Get()) Actor->Tags.Remove(FTownClock::Tag());
            }
            if(auto* Mesh=Layer.Mesh.Get()){
                Mesh->UnregisterOnBoneTransformsFinalizedDelegate(Layer.Handle);
                if(Layer.HoldsRoute && !FindResponse(Layer.Subject.Get())){
                    if(auto* Clip=Mesh->GetSingleNodeInstance()) Clip->SetPlaying(true);
                }
            }
            Layers.RemoveAtSwap(I);
        }
        UWorld* W=Field->GetWorld();
        auto* PC=W->GetFirstPlayerController();
        auto* Player=PC?Cast<ASLRunner>(PC->GetPawn()):nullptr;
        if(Player && Player->ActorHasTag(TEXT("SLBlastDeath")) &&
           IncidentState.Victim.Get()==Player && !IncidentState.Posed){
            IncidentState.Posed=true;
            ClearPlayerPose(Player);
            Start(Player->GetMesh(),EMove::Fold,-Player->GetActorForwardVector(),IncidentState.Started,Player);
        }
        auto CannotStrike=[&](){
            return !Player || Field->Phase!=ESLRound::Explore || Player->bPhone || Player->bMap ||
                Player->ActorHasTag(TEXT("SLKnockedOut")) || Player->ActorHasTag(TEXT("SL.TramPassenger")) ||
                Player->bJoinAddress || Player->bSeated || Player->bInRiver || Player->bIsCrouched ||
                Player->Pocket.bOut || Player->ActorHasTag(FName(TEXT("SLMounted"))) ||
                !Player->GetCharacterMovement()->IsMovingOnGround() ||
                Player->GetVelocity().Size2D()>385. || Player->IsHidden();
        };
        // A slow frame can contain both impacts. Resolve the earlier one
        // before its victim cancels the other swing. Keep the usual NPC-first
        // order on exact ties. Respond can append to Responses, so finish the
        // scan before resolving any hit.
        if(Impact>=0. && Now>=Impact && !Responses.IsEmpty()){
            double FirstCounter=Now+1.;
            for(const FResponse& R:Responses)
                if(R.Contact>=0. && R.Contact<=Now)FirstCounter=FMath::Min(FirstCounter,R.Contact);
            if(FirstCounter<=Now && Impact<FirstCounter && !CannotStrike())
                ResolvePlayerBlow(W,Player,Crowd,Now);
        }
        Encounter(W,PC,Player,Crowd,Now,Field->Phase==ESLRound::Explore);
        if(CannotStrike()){
            LowerGuard(); RiposteOpen=-1.; Impact=ChainUntil=SwingEnd=ParryAt=-1.; return;
        }
        // Closing the atlas or arriving can clear bMap before this frame's town timer.
        const bool Pressed=Player->AtlasClickFrame!=GFrameCounter && PC->WasInputKeyJustPressed(EKeys::LeftMouseButton);
        if(!Player->ContactRequested()){
            bool Near=Pressed;
            if(!Near && Now>=ScanAt){
                ScanAt=Now+.22;
                for(const auto& Walker:Crowd.Pedestrians){
                    AActor* Neighbour=Walker.Get();
                    if(Neighbour && !Neighbour->IsHidden() &&
                       FVector::DistSquared(Neighbour->GetActorLocation(),Player->GetActorLocation())<335.*335.){
                        Near=true;break;
                    }
                }
            }
            if(Near)Player->RequestContactClips();
        }
        // A fresh click can also queue a counter immediately after a successful guard.
        if(Pressed && Now<Next && Attacker.Get()==Player &&
           ((Next-Now<=.18 && Now<=SwingEnd) || Now<=RiposteOpen))
            ChainUntil=Next+.09;
        if(Now>=Next && (Pressed || (Now<=ChainUntil && Attacker.Get()==Player))){
            ChainUntil=-1.;
            const bool Continuing=SwingEnd>0. && Now<=SwingEnd+.44 && Attacker.Get()==Player;
            RiposteOpen=-1.;
            ComboStep=Continuing?(ComboStep+1)%3:0;
            Hand=Continuing?1-Hand:1;
            const double Beat=Hand?.213:.171;
            Player->FrameMelee(1.45,true);
            AimBlow(Player,Crowd,Now);
            Start(Player->GetMesh(),EMove::Swing,InitialOffset,Now,Player,Hand,Beat,ComboStep==2);
            Attacker=Player; Impact=Now+Beat; Next=Now+(Hand?.64:.60); SwingEnd=Next;
        }
        if(Impact>=0. && Now>=Impact)ResolvePlayerBlow(W,Player,Crowd,Now);
        Player->CheckMeleeView(Crowd.Pedestrians,Now);
    }

    void ResolvePlayerBlow(UWorld* W,ASLRunner* Player,FResidentMotion& Crowd,double Now)
    {
        if(Impact<0. || Now<Impact)return;
        const double Late=Now-Impact;
        Impact=-1.;
        if(Attacker.Get()!=Player)return;
        if(Late>.21){
            UE_LOG(LogTemp,Verbose,TEXT("SL_SWING_MISS combo=%d reason=late late_ms=%.1f"),ComboStep,Late*1000.);
            return;
        }

        const FVector From=Player->GetActorLocation(),Facing=SwingFacing;
        const auto Hit=SelectContact(Player,Crowd,Now,Late);
        auto* Body=Hit.Mesh;
        if(!Body){
            UE_LOG(LogTemp,Verbose,TEXT("SL_SWING_MISS combo=%d reason=no_target late_ms=%.1f"),ComboStep,Late*1000.);
            AlertWitnesses(W,Player,Crowd,Now,From,Facing,nullptr,nullptr);
        }
        if(!Body) return;
        auto* Person=Body->GetOwner();
#if UE_BUILD_DEVELOPMENT
        LastPlayerBlow=Person;
#endif
        FCollisionQueryParams Trace(NAME_None,false,Player);
        Trace.AddIgnoredActor(Person);
        const FVector Centre=Body->GetComponentLocation()+FVector(0,0,90);
        const double Closest=Hit.Offset.Size2D();
        FVector Direction=Closest>1.?Hit.Offset.GetSafeNormal2D():Facing;
        // Leave space for the recovery. At walls, rails and drops use a shorter stagger.
        const bool Repeated=Recent.FindRef(Person)>Now;
        // A glancing impact can send the body diagonally along a wall.
        // Every candidate must fit the same full collision and support tests.
        auto HasLanding=[&](FVector FallDir){
            const FVector End=Centre+FallDir*159.;
            const FVector Low(0,0,53);
            const FVector Mid=(Centre+End)*.5;
            bool Down=Repeated &&
                !W->SweepTestByChannel(Centre-Low,End-Low,FQuat::Identity,ECC_Visibility,
                    FCollisionShape::MakeSphere(24.f),Trace) &&
                !W->SweepTestByChannel(Centre,End,FQuat::Identity,ECC_Visibility,
                    FCollisionShape::MakeSphere(34.f),Trace) &&
                LaneFree(Crowd,Person,Player,Centre-FVector(0,0,90),Mid-FVector(0,0,90),36.) &&
                LaneFree(Crowd,Person,Player,Mid-FVector(0,0,90),End-FVector(0,0,90),36.);
            // Support at hips and head alone can bridge a gap in the quay.
            // Only a possible knockout pays for the full landing check.
            for(int32 K=1;Down && K<=6;++K){
                const FVector Sample=FMath::Lerp(Centre,End,K/6.);
                FHitResult Floor;
                double Water=0.;
                Down=W->LineTraceSingleByChannel(Floor,Sample,Sample-FVector(0,0,135),ECC_Visibility,Trace) &&
                    Floor.ImpactNormal.Z>.82 && FMath::Abs(Centre.Z-Floor.ImpactPoint.Z-90.)<19. &&
                    !SLRegion::Aare::Surface(Floor.ImpactPoint,false,Water);
            }
            return Down;
        };
        bool Down=Repeated && HasLanding(Direction);
        if(Repeated && !Down){
            const double Bias=(Facing.X*Direction.Y-Facing.Y*Direction.X)>0.?-1.:1.;
            for(double Angle:{24.,-24.,42.,-42.}){
                const FVector Glance=Direction.RotateAngleAxis(Angle*Bias,FVector::UpVector);
                if(!HasLanding(Glance))continue;
                Direction=Glance;Down=true;break;
            }
        }
        UE_LOG(LogTemp,Verbose,TEXT("SL_BLOW target=%u combo=%d range=%.1f repeat=%d down=%d"),
               Person->GetUniqueID(),ComboStep,Closest,int(Repeated),int(Down));
        for(auto It=Recent.CreateIterator();It;++It)
            if(!It.Key().IsValid() || It.Value()<=Now) It.RemoveCurrent();
        Recent.Add(Person,Down?0.:Now+2.6);
        // Check both lines of sight. A close partner can hear a blow behind
        // them and turn towards it even before the attacker takes a step.
        AActor* Friend=Companions.FindRef(Person).Get();
        USkeletalMeshComponent* WitnessBody=nullptr;
        FVector Toward=FVector::ZeroVector;
        if(Friend && Friend!=Person && !Friend->IsHidden() && !Friend->ActorHasTag(FTownClock::Tag())){
            const FVector Look=Centre-Friend->GetActorLocation();
            const double Range=Look.Size2D();
            if(Range<245. || (Range<=472. && (Look|Friend->GetActorForwardVector())>=.24*Range)){
                TInlineComponentArray<USkeletalMeshComponent*> Parts(Friend);
                for(auto* Part:Parts){
                    if(!Part->GetSkeletalMeshAsset() || !Part->GetName().StartsWith(TEXT("VisualMesh")))continue;
                    const FVector Eyes=Part->GetComponentLocation()+FVector(0,0,154);
                    const FVector Target=Centre+FVector(0,0,43);
                    if(FMath::Abs(Eyes.Z-Target.Z)>102. || W->LineTraceTestByChannel(Eyes,Target,ECC_Visibility,Trace) ||
                       !ClearSight(W,Friend,Player,Eyes))continue;
                    WitnessBody=Part;Toward=Look.GetSafeNormal2D();break;
                }
            }
        }
        const auto* Current=FindResponse(Person);
        const bool Joined=WitnessBody && WitnessBody->GetOwner()==Friend;
        const bool Group=Joined || (Current && Current->Mode==EResponse::Pursue);
        // The punch lands on the animation beat. A slow frame should not
        // restart the entire stun after the next combo input is already due.
        // Always present a complete knockdown and recovery.
        const double ReactionAt=Down?Now:Now-Late;
        Respond(Body,Player,Group,Down,ReactionAt,Down?5.3:.54);
        if(!Down){
            if(auto* Impacted=FindResponse(Person)){
                // Keep a second punch in reach even at the edge of the arc.
                const double Lateral=FMath::Abs(Facing.X*Direction.Y-Facing.Y*Direction.X);
                const double Reach=FMath::Min(118.,46./FMath::Max(.01,Lateral));
                Impacted->RecoilLength=FMath::Clamp(Reach-Closest,0.,19.);
                Impacted->RecoilDir=Direction;
                Impacted->RecoilTime=Now;
                Impacted->RecoilDone=0.;
            }
        }
        if(Joined)Player->ClientNotice(TEXT("N   Parade   ·   halten   Deckung   ·   U   Ausweichen"));
        Start(Body,Down?EMove::Down:EMove::Stagger,Direction,ReactionAt,Player);
        if(Down){
            Player->FrameMelee(2.45,false);
            // A partner still closing in can react to seeing the fall.
            // Never cancel a strike they have already committed to.
            if(auto* Mate=FindResponse(Friend);Mate && Mate->Visible &&
               Mate->Mode==EResponse::Pursue && Mate->Contact<0. && Friend &&
               FVector::DistSquared2D(Friend->GetActorLocation(),Centre)<472.*472.){
                Mate->AttackAt=FMath::Max(Mate->AttackAt,Now+1.76+.24*Mate->Nerve);
            }
        }
        Player->PlayContactSound(Centre+FVector(0,0,38),Down?2:Hand);
        if(WitnessBody){
            if(Joined)Respond(WitnessBody,Player,true,false,Now,.31);
            // A partner arriving from behind moves immediately, but first
            // gives the player time to turn and see the opening strike.
            if(Joined && ((Friend->GetActorLocation()-From)|Facing)<0.){
                if(auto* Partner=FindResponse(Friend))Partner->AttackAt=Now+1.55+.31*Partner->Nerve;
            }
            Start(WitnessBody,EMove::Flinch,Toward,Now);
        }
        AlertWitnesses(W,Player,Crowd,Now,Centre,Facing,Person,Friend);
    }
};

// All districts share the same local pool. The server's search game
// and witness simulation are independent of these client-side background roles.
struct FTownLife
{
    static constexpr int32 BaseCapacity=12;
    static constexpr int32 Capacity=BaseCapacity+4;
    enum class ECue : uint8 { Quiet, Greeting, Reply, Rehearsal, Service, CheckIn, Watch, Monitor, CheckTime, Hail, Browse, Shade };
    struct FRoute
    {
        FName Job;
        FVector A, B;
        double YawA, YawB, WaitA, WaitB, Speed, Offset;
        ECue Cue;
    };
    // A route outlives its current visual actor. Six visits share one closed,
    // deterministic timetable. The last leg returns to the first visit exactly.
    enum class EDuty : uint8 { Regular, Stock, Depot, Museum };
    struct FVisit
    {
        double Begin=0., Fraction=0., Stop=0., Duration=0., Speed=0., Delay=0.;
        int32 Choice=0;
    };
    struct FRoutine
    {
        static constexpr int32 Visits=6;
        FVisit Day[Visits];
        double Period=0.,Paused=0.,Welcome=-100.,AlertUntil=-100.,Voice=0.;
        int32 Preferred=INDEX_NONE, KeeperBay=INDEX_NONE, KeeperIndex=INDEX_NONE;
        double KeeperRetry=0.;
        FVector MinFeet=FVector::ZeroVector,MaxFeet=FVector::ZeroVector;
        double Waited=0.;
        EDuty Duty=EDuty::Regular;
        bool Outdoors=false,Ticket=false;
        int32 TransitStop=INDEX_NONE;
        FVector ReadingPoint=FVector::ZeroVector;
        void SetUp(const FRoute& R,const TCHAR* Name){
            for(int32 I=0;I<int32(UE_ARRAY_COUNT(Ride::Bays));++I)
                if(R.Job==FName(Ride::Bays[I].Keeper)){KeeperBay=I;break;}
            // The largest admission horizon for a new resident is 63 m.
            // Inflate once, including the 2.5 vertical weighting in Nearby.
            const FVector Margin(6301.,6301.,2521.);
            MinFeet=R.A.ComponentMin(R.B)-Margin;
            MaxFeet=R.A.ComponentMax(R.B)+Margin;
            // Do not consume the placement stream when adding pauses. Duplicate
            // stop jobs (northbound/southbound) have independent seed positions.
            uint32 Seed=2166136261u;
            for(const TCHAR* C=Name;*C;++C) Seed=(Seed^uint32(*C))*16777619u;
            Seed^=uint32(FMath::RoundToInt32(R.A.X))^(uint32(FMath::RoundToInt32(R.A.Y))<<9);
            FRandomStream Timing(int32(Seed & 0x7fffffffu));
            Voice=Timing.FRand();
            if(R.A.Equals(R.B,1.))return;
            const double Run=FVector::Dist2D(R.A,R.B);
            const double Trim=FMath::Min(.095,42./FMath::Max(1.,Run));
            for(int J=0;J<Visits;++J){
                auto& Visit=Day[J];
                // First visit reaches each authored mark. Later stops can occur
                // just short of it, always on the original surveyed segment.
                const double Short=J<2?0.:Trim*Timing.FRand();
                Visit.Fraction=(J&1)?1.-Short:Short;
                const double Rest=(J&1)?R.WaitB:R.WaitA;
                Visit.Stop=Rest*(.88+.27*Timing.FRand());
                if(R.Cue==ECue::Rehearsal || R.Cue==ECue::CheckIn) Visit.Stop=FMath::Max(Rest,Visit.Stop);
                Visit.Speed=R.Speed*(.92+.15*Timing.FRand());
                Visit.Choice=Timing.RandRange(0,4);
                Visit.Delay=FMath::Clamp(Visit.Stop-5.05,.63,1.04+Timing.FRand()*2.42);
            }
            for(int J=0;J<Visits;++J){
                auto& Visit=Day[J];
                const double Length=Run*FMath::Abs(Visit.Fraction-Day[(J+1)%Visits].Fraction);
                Visit.Duration=Length/Visit.Speed+FMath::Min(.42,Length/Visit.Speed);
                Visit.Begin=Period;
                Period+=Visit.Stop+Visit.Duration;
            }
        }
    };
    TArray<FRoutine> Diary;
    // These retain their allocation between polls. The route table is much
    // larger than the pool of active residents.
    TArray<int32> Current;
    TArray<uint8> Wanted;
    struct FSlot
    {
        TWeakObjectPtr<AActor> Owner, Person;
        TWeakObjectPtr<USkeletalMeshComponent> Body;
        TWeakObjectPtr<UAnimSequence> Playing;
        FTownClock Clock;
        int32 Route=INDEX_NONE, Buddy=INDEX_NONE, Attempts=0, Band=INDEX_NONE;
        double Created=0., ProbeAt=0., RetryAt=0., Height=90., Last=-1., TraceAt=-1., Floor=0.;
        double AmbientStart=-100., GlanceUntil=-1., GlanceYaw=0.;
        double Stride=1., YieldUntil=-1., CheckPathAt=-1., VisitorYaw=0.;
        bool Grounded=false,Sleeping=false;
        FDelegateHandle Ambient;
        void StopAmbient(){
            if(!Ambient.IsValid()) return;
            if(auto* M=Body.Get()) M->UnregisterOnBoneTransformsFinalizedDelegate(Ambient);
            Ambient.Reset(); AmbientStart=-100.;
        }
        void Park()
        {
            StopAmbient();
            // A newly dressed actor may never have found a floor. Its
            // factory hides it, but its animation components still tick.
            if(AActor* A=Person.Get(); A && Body.IsValid() && !Sleeping){
                A->SetActorHiddenInGame(true);
                TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                for(auto* M:Parts) M->SetComponentTickEnabled(false);
                Sleeping=true;
            }
            Last=-1.; Playing.Reset(); Band=INDEX_NONE;
            Stride=1.; YieldUntil=CheckPathAt=-1.;
        }
    };
    TArray<FRoute> Routes;
    FSlot Slots[Capacity];
    TStrongObjectPtr<UClass> Class;
    TStrongObjectPtr<UObject> Base[4];
    TSharedPtr<FStreamableHandle> Extras[3];
    TSharedPtr<FResidentMotion> Clips;
    int32 Style[Capacity]={0,4,1,5,2,6,3,0};
    double PollAt=0., SpawnAt=0., NextTick=0., OutfitDeadline=0.;
    bool Active=false;
    FTownAction Action;

    // Keep narrow shop and platform walks on their surveyed centreline.
    // Anticipate a crossing, stop, then advance the personal clock gradually
    // so clearing the aisle cannot cause a jump to the next counter.
    static double GiveWay(UWorld* W,FSlot& S,AActor* A,const APawn* Visitor,
                          const FVector& To,double Speed,double Now,double Moving)
    {
        const double Dt=Now-S.Last;
        if(!Visitor || S.Last<0. || Dt<=0. || Dt>.2 || !S.Grounded){
            S.Stride=1.; S.YieldUntil=S.CheckPathAt=-1.; return 0.;
        }
        if(Now>=S.CheckPathAt){
            S.CheckPathAt=Now+.08;
            const FVector Start=A->GetActorLocation()-FVector(0,0,S.Height);
            const FVector Gap=Visitor->GetActorLocation()-Start;
            // Include the runner's full sprint and short second-jump boost.
            // A walker already giving way needs a little more room to restart.
            constexpr double Horizon=.38, RunnerLimit=860.;
            const double Clearance=Now<S.YieldUntil?92.:82.;
            const double Reach=Clearance+(Speed+RunnerLimit)*Horizon;
            if(Gap.SizeSquared2D()<FMath::Square(Reach) && FMath::Abs(Gap.Z-90.)<65.){
                const FVector Forward=(To-Start).GetSafeNormal2D();
                const double Ahead=Gap|Forward;
                // Never stop a walker for somebody already behind them or
                // crossing the extension of a short route beyond its end.
                const double Length=FVector::Dist2D(Start,To);
                const FVector Future=Visitor->GetVelocity().GetClampedToMaxSize2D(RunnerLimit);
                const FVector Relative=FVector(Future.X,Future.Y,0.)*Horizon-Forward*FMath::Min(Length,Speed*Horizon);
                const double U=FMath::Clamp(-(Gap|Relative)/FMath::Max(.001,Relative.SizeSquared()),0.,1.);
                if(Ahead>0. && (Gap+Relative*U).SizeSquared2D()<FMath::Square(Clearance)){
                    FCollisionQueryParams Sight(NAME_None,false,A);
                    Sight.AddIgnoredActor(Visitor);
                    if(!W->LineTraceTestByChannel(Start+FVector(0,0,143),
                            Visitor->GetActorLocation()+FVector(0,0,38),ECC_Visibility,Sight)){
                        S.YieldUntil=Now+.24; S.VisitorYaw=Gap.Rotation().Yaw;
                        if(S.Stride<.01 && Future.SizeSquared2D()<25.)S.CheckPathAt=Now+.13;
                    }
                }
            }
        }
        if(Now>=S.YieldUntil && S.Stride>=1.)return 0.;
        const double Elapsed=FMath::Min(Dt,Moving);
        const double Previous=S.Stride;
        S.Stride=FMath::Clamp(Previous+(Now<S.YieldUntil?-Elapsed/.22:Elapsed/.36),0.,1.);
        return Elapsed*(1.-.5*(Previous+S.Stride));
    }

    static bool WatchBus(UWorld* W,FSlot& S,const FRoutine& Routine,const FVector& Feet,double Now,double& Yaw)
    {
        if(W->GetNetMode()!=NM_Standalone)return false;
        const auto& Run=SLBernStreet::TramLines(W).Run[2];
        if(!Run || !Run->Bus || !Run->Path)return false;
        const bool Arriving=Run->Next==Routine.TransitStop && Run->MetresTo(Routine.TransitStop)<18;
        if(!Arriving && Run->Here!=Routine.TransitStop)return false;
        const auto* Coach=Run->Car.Get();
        if(!Coach || Coach->IsHidden())return false;
        const FVector Door=Coach->GetActorTransform().TransformPosition(FVector(63.5,Run->Side()*128.,157.));
        // Sample visibility at the floor probe cadence. Track the moving
        // door smoothly between samples, from the street-facing mark only.
        if(Now>=S.TraceAt){
            S.GlanceUntil=-1.;
            const FVector Eyes=Feet+FVector(0,0,157);
            FCollisionQueryParams Sight(NAME_None,false,S.Person.Get());
            Sight.AddIgnoredActor(Coach);
            if(((Door-Eyes)|FRotator(0,Yaw,0).Vector())>0. &&
               !W->LineTraceTestByChannel(Eyes,Door,ECC_Visibility,Sight))
                S.GlanceUntil=Now+.45;
        }
        if(Now>=S.GlanceUntil)return false;
        Yaw=(Door-Feet).Rotation().Yaw;
        return true;
    }

    void Plan(UWorld* W,FRandomStream& Rng)
    {
        const FVector Up=FVector::UpVector;
        const FVector East=FVector(5659,-1393,0).GetSafeNormal(),South=Up^East;
        auto Station=[&](double U,double D,double Z){return FVector(-92110,-21346,Z)+U*East+D*South;};
        const FVector Nave=(4000.*South-16.*East).GetSafeNormal();
        auto Church=[&](double U,double D,double Z){return Station(5287,4890,Z)+Nave*U+(Up^Nave)*D;};
        Reader(W,Church(2832,123,4201),Nave.Rotation().Yaw);
        const FVector Across=FVector(731,-682,0).GetSafeNormal();
        auto Hall=[&](double U,double D,double Z=1.8){
            return SLBernStreet::FBuilder::HallOrigin()+Across*U+(Up^Across)*D+Up*Z;
        };
        const double H=Across.Rotation().Yaw;
        auto Job=[&](const TCHAR* Name,FVector A,FVector B,double YawA,double YawB,
                     double WaitA,double WaitB,ECue Cue=ECue::Quiet){
            Routes.Add(FRoute{FName(Name),A,B,YawA,YawB,WaitA+Rng.FRand()*3.,WaitB+Rng.FRand()*4.,
                97.+Rng.FRand()*33.,Rng.FRand()*89.,Cue});
            Diary.AddDefaulted_GetRef().SetUp(Routes.Last(),Name);
        };
        auto Pair=[&](const TCHAR* First,const TCHAR* Second,FVector A,FVector B){
            const double Clock=Rng.FRand()*27.,Yaw=(B-A).Rotation().Yaw;
            Job(First,A,A,Yaw,Yaw,0,0,ECue::Greeting); Routes.Last().Offset=Clock;
            Job(Second,B,B,Yaw+180.,Yaw+180.,0,0,ECue::Reply); Routes.Last().Offset=Clock;
        };
        // A rehearsal and a sound check. The wide centre line stays clear to the stage.
        Job(TEXT("SL.Rehearsal"),Hall(-260,-2100,96.6),Hall(350,-2100,96.6),H+83,H+108,7,15,ECue::Rehearsal);
        Job(TEXT("SL.SoundCheck"),Hall(-550,720),Hall(-550,-1190),H-78,H-41,12,8,ECue::Monitor);
        Job(TEXT("SL.HallVisitor"),Hall(580,500),Hall(580,-1370),H+58,H-121,5,22);
        // Move between the mixer banks, then reach towards the controls.
        Job(TEXT("SL.MixEngineer"),Hall(-359,308),Hall(-282,308),H-90,H-90,19,12,ECue::Browse);
        Job(TEXT("SL.FoyerGuest"),Hall(-952,408),Hall(-952,-235),H+178,H+166,9,15,ECue::Monitor);
        // Western lane: the lunch/evening cases and the poster beside Roessli.
        const double Board=Rng.FRandRange(-29.f,29.f);
        Job(TEXT("SL.MenuReader"),Hall(-1918,-477+Board),Hall(-1902,1153-Board),H+180,H+180,15,12,ECue::Browse);
        Diary.Last().Outdoors=true;
        const double Court=Rng.FRandRange(-38.f,38.f);
        Job(TEXT("SL.TableService"),Hall(-2100+Court,-1380),Hall(-2100+Court,-2913),H,H,3,4);
        Pair(TEXT("SL.TojoGuest"),TEXT("SL.TojoHost"),Hall(-2210,-3270+Court),Hall(-2062,-3300+Court));
        Pair(TEXT("SL.TableSpectator"),TEXT("SL.TableGuest"),Hall(-3518,3150+Court),Hall(-3075,3150+Court));

        // Two arrivals between the window and the west pier, outside the shop
        // and passage axes. They share timing but not the same animation phase.
        const double Line=Rng.FRandRange(-43.f,43.f);
        Pair(TEXT("SL.BoxOffice"),TEXT("SL.GigGuest"),Hall(-1090+Line,2875),Hall(-949+Line,2943));

        // Church bench, taxi shelter and departure board. Keep the crossing clear.
        const double C=Nave.Rotation().Yaw;
        Job(TEXT("SL.BenchVisitor"),Church(3460,285,4212),Church(2945,240,4203),C+87,C-133,8,14);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.ChurchVisitor"),Church(560,245,4165),Church(1500,237,4181),C+82,C-49,7,6);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.TaxiQueue"),Station(1520,3565,4137),Station(1915,3680,4141),77,-78,17,6,ECue::Hail);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.Departures"),Station(1070,9640,4226),Station(1760,9593,4226),-32.59,177.32,7,12,ECue::CheckTime);
        Pair(TEXT("SL.MeetGuide"),TEXT("SL.MeetGuest"),Station(2500,6020,4175),Station(2600,6130,4175));

        // Lower concourse, K=6. Keep the customer's line between case and window.
        const double Bread=Rng.FRandRange(-18.f,18.f), CounterYaw=East.Rotation().Yaw;
        Job(TEXT("SL.Bakery"),Station(4860-232,-4110-390+Bread,3655.32),Station(4860-232,-4110+366-Bread,3655.32),
            CounterYaw,CounterYaw,12,11,ECue::Browse);

        const FVector Desk(-81907.39,-24579.43,4103.60);
        Job(TEXT("SL.Concierge"),Desk,Desk,166.12,166.12,0,0,ECue::Service);
        // Reception, restaurant and watch shop share the measured arcade frame.
        auto Place=[](FVector O,FVector T,double X,double D,double Z){
            T.Normalize();
            return O+T*X+FVector(-T.Y,T.X,0)*D+FVector(0,0,Z);
        };
        auto Hotel=[&](double X,double D,double Z=4104.){
            return Place({-83839,-26628,0},{1176,4761,0},X,D,Z);
        };
        Job(TEXT("SL.CheckIn"),Hotel(2710,-587),Hotel(2660,-1048),82,-123,6,14,ECue::CheckIn);
        Job(TEXT("SL.Watches"),Hotel(603,-805),Hotel(888,-935),-104,76,8,6,ECue::Service);
        Job(TEXT("SL.Brasserie"),Hotel(3845,-828,4148),Hotel(3845,-1210,4148),-104,-104,5,9,ECue::Service);
        auto Home=[&](double X,double D,double Z=1913.){
            return Place({-91077,114416,0},{-692,-1519,0},X,D,Z);
        };
        const double Neighbour=Rng.FRandRange(-65.f,65.f);
        Job(TEXT("SL.DoorVisitor"),Home(1085,613),Home(1085,101,1948),-24,155,4,7);
        Pair(TEXT("SL.Neighbour"),TEXT("SL.NeighbourGuest"),Home(290+Neighbour,642),Home(458+Neighbour,671));
        Job(TEXT("SL.Errands"),Home(1252,705),Home(1600,703),149,-21,5,11);
        Diary.Last().Outdoors=true;
        auto Shop=[&](double X,double D,double Z){
            return Place({-120759,65414,0},{239,1957,0},X,D,Z);
        };
        const double Break=Rng.FRandRange(-46.f,46.f);
        Pair(TEXT("SL.CoffeeBreak"),TEXT("SL.CafeRegular"),Shop(384+Break,211,2048),Shop(545+Break,244,2050));
        Job(TEXT("SL.Florist"),Shop(1243,203,2062),Shop(1765,213,2060),-7,-7,8,7,ECue::Service);

        // Local ticket sales, posted timetable and waiting edge at two different stops.
        for(bool Southbound:{false,true}){
            const FVector Anchor=Southbound?FVector(-116227,109000,2996):FVector(-121620.9,67850,2056);
            const FVector T=FVector(Southbound?.178:.122,1,0).GetSafeNormal();
            auto Stop=[&](double U,double D){
                const FVector Delta=T*(U+(Southbound?1000.:0.))+(Up^T)*D;
                return Anchor+Delta+Up*((Southbound?.046:-.005)*Delta.Y);
            };
            const double Angle=T.Rotation().Yaw;
            // Keep the aisle at D=-400 open. Even the .85 s prediction at
            // 185 cm/s must stay clear of both diagonal steps off the bus.
            Job(TEXT("SL.TicketBuyer"),Stop(419,-486),Stop(633,-489),Angle+94,Angle-90,13,10);
            Diary.Last().Outdoors=true;
            Diary.Last().TransitStop=Southbound?0:1;Diary.Last().Ticket=true;
            Diary.Last().ReadingPoint=Stop(628,-550); // TicketMachine display
            Job(TEXT("SL.Timetable"),Stop(-236,-496),Stop(-345,-504),Angle+87,Angle-90,7,6);
            Diary.Last().Outdoors=true;
            Diary.Last().TransitStop=Southbound?0:1;
            Diary.Last().ReadingPoint=Stop(-356,-598); // shelter timetable
        }

        // Restrict each visitor to a single level, including the two separate stair landings.
        Job(TEXT("SL.RimWatch"),{59097,-17955,2029},{59710,-17990,2028},47.23,62.52,10,21,ECue::Watch);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.PitLookout"),{60110,-18004,2031},{60821,-17664,2033},75.06,102.54,14,17,ECue::Shade);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.ArchWatch"),{54944,-19443,910},{55572,-19423,910},88,97,14,11);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.RiverWatch"),{54031,-16707,-8},{54320,-16705,-8},70,109,6,15);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.BearTrail"),{54424,-12730,-8},{54495,-11355,-8},18,125,8,6);
        Diary.Last().Outdoors=true;
        // The pickup bay is south-east of the concrete bowl. Keep the service lane
        // behind the parked vehicles clear of the through route to the hall.
        if(W->GetNetMode()==NM_Standalone){
            Job(TEXT("SL.LoadCrew"),Hall(-2380,5445),Hall(-2376,4757),H+177,H+221,14,9);
            Diary.Last().Outdoors=true;
            Job(TEXT("SL.EventDriver"),Hall(-2305,6750),Hall(-2220,6095),H+181,H+241,12,17);
            Diary.Last().Outdoors=true;
        }
        // Service aisles use the constructed floors. Reuse the same actor pool
        // and the existing sightline check rather than spawning permanent staff.
        Job(TEXT("SL.ForumDesk"),{-34805.09,-22957.77,3924.3},{-34725.5,-23324.23,3924.3},12.25,12.25,15,11,ECue::Service);
        Job(TEXT("SL.Vinoteca"),{-34430.34,-24513.68,3924.3},{-34266.92,-25266.14,3924.3},12.25,12.25,8,13,ECue::Service);
        Job(TEXT("SL.AarbergerService"),{-70674.45,-37786.32,4000},{-70619.29,-37956.61,4000},17.946,-72.054,13,10,ECue::Service);
        Job(TEXT("SL.MatteGrocer"),{40634,-10894,-22.8},{40826,-10750,-22.8},-53.13,-53.13,11,8,ECue::Browse);
        Diary.Last().Duty=EDuty::Stock;
        // Depot windows and museum wayfinding. Both visitor routes stay
        // on the measured outside aprons, with a clear public door axis.
        Job(TEXT("SL.DepotGuest"),{-143745,124199,4190.87},{-143391,123847,4199},135.19,-109.,14,8,ECue::Browse);
        Diary.Last().Duty=EDuty::Depot;Diary.Last().Outdoors=true;
        Job(TEXT("SL.MuseumGuide"),{-142761,125171,4192.85},{-142466,124901,4191.51},138.,-3.,12,8,ECue::CheckTime);
        Diary.Last().Duty=EDuty::Museum;Diary.Last().Outdoors=true;
        // Follow the clear service aisle, behind the chair and outside the visitor loop.
        Job(TEXT("SL.Archivist"),{-143308.30,125663.71,4204},{-143829.07,126180.97,4204},-44.81,-134.81,16,12,ECue::Browse);
        Job(TEXT("SL.BelpPassage"),{-142946,19694,2609},{-142404,19994,2641},29.,-151.,6,8,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        // Gerberngasse 21, in the surveyed frame of the two shop arches.
        // The friends stand in front of the neighbouring wall at u=-290/-168.
        // The customer stays between the high table and the bicycle, outside
        // both openings. These three jobs reuse existing nearby pool slots.
        Pair(TEXT("SL.MatteLocal"),TEXT("SL.MatteFriend"),{40565.6,-11652.8,-39.04},{40458.8,-11580.4,-39.63});
        Diary.Last(1).Outdoors=Diary.Last().Outdoors=true;
        Job(TEXT("SL.MatteShopper"),{39882.6,-10768.8,-42.8},{39741.,-10615.,-50.2},-95.,-151.,7,12,ECue::Browse);
        Diary.Last().Outdoors=true;
        // Reuse nearby actors. Every walk stays on its own pavement.
        Job(TEXT("SL.WabernReader"),{-15701,199726,5365.46},{-15900,199592,5365.98},137.6,109.9,12,9,ECue::Browse);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.ChoirArrival"),{-43883,-28348,3953},{-44347,-25922,4031},8,-21,8,13,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.CampusReader"),{-106179,-39900,6093},{-104302,-40471,6089},-106,74,11,14,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        Pair(TEXT("SL.Scholar"),TEXT("SL.Tutor"),{-105380,-39300,6070},{-105236,-39340,6070});
        Job(TEXT("SL.OldTownView"),{60740,-2600,3216.5},{60328,-950,3343.93},-168,178,18,11);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.SkateVisitor"),{-33495,122311,1577},{-34182,122847,1544},43,59,6,12,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        Pair(TEXT("SL.SwimCoach"),TEXT("SL.SwimClub"),{-34915,123271,1490},{-35038,123392,1476});
        // Work in each straight bay of the surveyed curve. The board and
        // social stops are behind the guide lane, clear of its bends, bins
        // and the area used to stand up from the two steel benches.
        const FVector TrackAxis=FVector(964,-268,0).GetSafeNormal2D();
        auto Platform=[&](int Island,int Bay,double Along,double Side){
            const auto& L=SLRegion::ThroughRows[Bay];
            const auto& R=SLRegion::ThroughRows[Bay+1];
            const FVector AcrossTrack=Up^TrackAxis;
            const FVector Origin=FVector(-115764,-21138,SLRegion::PerronCuts[Island].Elevation+3.5)
                +TrackAxis*L[0]+AcrossTrack*L[6-Island];
            const FVector Axis=(TrackAxis*(R[0]-L[0])+AcrossTrack*(R[6-Island]-L[6-Island])).GetSafeNormal2D();
            return Origin+Axis*Along+(Up^Axis)*Side;
        };
        for(int I:{2,3}){
            Job(I==2?TEXT("SL.Bern56"):TEXT("SL.Bern78"),Platform(I,7,240,119),Platform(I,7,1880,119),
                -40,141,5,7,ECue::CheckTime);
            Job(I==2?TEXT("SL.Bern56Change"):TEXT("SL.Bern78Change"),Platform(I,8,145,132),Platform(I,8,940,132),
                139,-41,8,4);
            Job(I==2?TEXT("SL.Bern56Board"):TEXT("SL.Bern78Board"),Platform(I,9,150,-68),Platform(I,9,955,-68),
                -43,136,9,6,ECue::Monitor);
            Pair(I==2?TEXT("SL.Bern56Arrival"):TEXT("SL.Bern78Arrival"),
                 I==2?TEXT("SL.Bern56Guest"):TEXT("SL.Bern78Guest"),Platform(I,7,1580,-124),Platform(I,7,1750,-129));
        }
        Job(TEXT("SL.Bern34Change"),Platform(1,7,350,119),Platform(1,7,1950,119),-39,141,5,7,ECue::CheckTime);
        Job(TEXT("SL.Bern34Wait"),Platform(1,8,160,132),Platform(1,8,850,132),-39,141,7,8);
        // Leave bay 7 to the map and its waiting space. A commuter checks
        // the time on the south side of bay 8. The next traveller reads the
        // hanging hall / Welle sign from either end of bay 9.
        for(int Island:{4,5}){
            Job(Island==4?TEXT("SL.Bern910Change"):TEXT("SL.Bern1213Change"),
                Platform(Island,8,215,148),Platform(Island,8,845,148),-40,139,6,8,ECue::CheckTime);
            Job(Island==4?TEXT("SL.Bern910Board"):TEXT("SL.Bern1213Board"),
                Platform(Island,9,185,-70),Platform(Island,9,855,-70),-13,130,8,10,ECue::Monitor);
        }
        // The two walks stay outside the guide lane, away from the stairs and racks.
        Job(TEXT("SL.ParkWalk"),{-128360,48180,2210.93},{-127760,48740,2195.73},140.,-160.,8,11,ECue::Watch);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.LibraryReader"),{-16768.36,60757.94,2903.61},{-16135.7,60647,2895.66},-100.,163.,9,7,ECue::Browse);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.FloraWalk"),{-113540,39330,2535.55},{-112400,39460,2538.83},172.,54.,9,8,ECue::Watch);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.HostelGuest"),{-50480,9446,349},{-49710,9446,349},174.,74.,11,9,ECue::Watch);
        Diary.Last().Outdoors=true;
        // The upper vestibule and the concourse are 443 cm apart. Keep
        // the automatic doors and the tactile strips clear on both levels.
        Job(TEXT("SL.WestTicket"),Station(2320,-814,4097),Station(2320,-385,4097),
            CounterYaw-90,CounterYaw+90,13,5,ECue::Browse);
        Job(TEXT("SL.EastTicket"),Station(3530,-827,4097),Station(3530,-372,4097),
            CounterYaw-90,CounterYaw+90,11,6,ECue::CheckTime);
        Pair(TEXT("SL.StationHost"),TEXT("SL.StationArrival"),
            Station(2820,-652,4097),Station(2988,-624,4097));
        Job(TEXT("SL.CoffeeQueue"),Station(2780,-2443,3654),Station(2975,-2443,3654),
            CounterYaw+90,CounterYaw+90,10,16,ECue::Browse);
        Job(TEXT("SL.HallBoard"),Station(2320,-2680,3654),Station(2760,-2680,3654),
            CounterYaw-62,CounterYaw-90,7,10,ECue::Monitor);
        Job(TEXT("SL.InformationQueue"),Station(2320,-4350,3654),Station(2510,-4350,3654),
            CounterYaw-90,CounterYaw-90,11,7,ECue::CheckTime);
        Pair(TEXT("SL.TransferHost"),TEXT("SL.TransferGuest"),
            Station(3380,-3290,3654),Station(3530,-3280,3654));
        Job(TEXT("SL.Confectionery"),Station(1950,-1480,3654),Station(1950,-2020,3654),
            CounterYaw+180,CounterYaw+180,8,12,ECue::Browse);
        // Two independent trips along opposite walls of the east passage.
        Job(TEXT("SL.NeuengasseCourier"),Station(5310,-5056,3654),Station(7940,-5056,3654),
            CounterYaw+180,CounterYaw,4,7,ECue::CheckTime);
        Job(TEXT("SL.TakeawayGuest"),Station(6220,-5310,3654),Station(6900,-5310,3654),
            CounterYaw-90,CounterYaw-90,7,12,ECue::Browse);
        // Additional shifts along measured straight pavement segments of
        // the Markt-, Neuengasse-, Spital- and Bollwerk walks. Endpoint
        // heights follow the same survey as the guide. No new permanent rigs.
        Job(TEXT("SL.MarktErrand"),{-55920,-16877,4151.23},{-53320,-16279,4140.24},106.,-75.,6,8,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.MarktWindow"),{-49940,-15540,4136.61},{-46200,-14895,4127.96},103.,98.,9,12,ECue::Browse);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.BollwerkCommuter"),{-85420,-36120,3874.64},{-84940,-41880,3761.36},150.,-37.,8,4,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.NeuengasseReader"),{-79920,-28305,4024.77},{-78820,-27826,4033.20},-74.,-66.,7,10,ECue::Browse);
        Diary.Last().Outdoors=true;
        Job(TEXT("SL.SpitalLunch"),{-77384,-19544,4192.01},{-76994,-17870,4194.47},-21.,-6.,8,6,ECue::CheckTime);
        Diary.Last().Outdoors=true;
        // Keep adjacent speakers distinct.
        for(int32 I=0;I<7;++I) Swap(Style[I],Style[Rng.RandRange(I,6)]);
        Style[7]=Style[0]; Style[8]=Style[3]; Style[9]=Style[5];
        Style[10]=Style[2]; Style[11]=Style[4];
        for(int I=BaseCapacity;I<Capacity;++I)Style[I]=Style[(I-BaseCapacity)*2];
    }

    void Nearby(const FVector& P,const FVector& Eye,const FVector& Forward)
    {
        // Poll only. A conversation is one admission/eviction, never two singles.
        struct FGroup { int32 First,Count; double Cost,Range; bool Keep; };
        TArray<FGroup,TInlineAllocator<64>> Groups;
        Current.SetNumUninitialized(Routes.Num());
        for(auto& Value:Current)Value=INDEX_NONE;
        for(int32 I=0;I<Capacity;++I)
            if(Slots[I].Route!=INDEX_NONE) Current[Slots[I].Route]=I;
        const FVector Feet=P-FVector(0,0,90);
        for(int32 I=0;I<Routes.Num();){
            const int32 Count=Routes[I].Cue==ECue::Greeting?2:1;
            const bool Resident=Current[I]!=INDEX_NONE;
            double Range=1.e12;
            bool Keep=false,InFront=false;
            for(int32 J=I;J<I+Count;++J){
                const FRoute& R=Routes[J];
                // Never cull a resident or a conversation partner before the
                // visibility and reaction checks. An off-route person can be
                // far from the position where the walk was suspended.
                if(!Resident && Current[J]==INDEX_NONE && Count==1){
                    const auto& Bounds=Diary[J];
                    if(Feet.X<Bounds.MinFeet.X || Feet.X>Bounds.MaxFeet.X ||
                       Feet.Y<Bounds.MinFeet.Y || Feet.Y>Bounds.MaxFeet.Y ||
                       Feet.Z<Bounds.MinFeet.Z || Feet.Z>Bounds.MaxFeet.Z)continue;
                }
                const FVector Near=R.A==R.B?R.A:FMath::ClosestPointOnSegment(Feet,R.A,R.B);
                FVector Delta=Near-Feet;
                Delta.Z*=2.5; // discriminate between platform and lower arcade
                Range=FMath::Min(Range,Delta.Size());
                InFront|=((Near-Eye)|Forward)>0.;
                if(Current[J]==INDEX_NONE) continue;
                AActor* A=Slots[Current[J]].Person.Get();
                if(!A) continue;
                if(A->ActorHasTag(FTownClock::Tag())) Keep=true;
                if(!A->IsHidden()){
                    const FVector View=A->GetActorLocation()-Eye;
                    const double Dist=View.Size();
                    if(Dist<1450. || (Dist<4000. && (View|Forward)>.34*Dist)) Keep=true;
                }
            }
            const double Horizon=InFront?(Resident?7100.:6300.):(Resident?4000.:3200.);
            if(Keep || Range<=Horizon)
                Groups.Add(FGroup{I,Count,Range-(Resident?480.:0.),Range,Keep});
            I+=Count;
        }
        Groups.Sort([](const FGroup& A,const FGroup& B){
            if(A.Keep!=B.Keep) return A.Keep;
            return A.Cost!=B.Cost?A.Cost<B.Cost:A.First<B.First;
        });
        Wanted.SetNumUninitialized(Routes.Num());
        for(auto& Value:Wanted)Value=0;
        int32 Left=Capacity,Distant=0;
        for(const FGroup& G:Groups){
            if(Left<G.Count) continue;
            // Reserve the last four places for nearby activity. Existing
            // conversations and in-flight reactions are never split.
            if(!G.Keep && G.Range>3200. && (Left-G.Count<Capacity-BaseCapacity || Distant+G.Count>4))continue;
            if(G.Range>3200.)Distant+=G.Count;
            Left-=G.Count;
            for(int32 J=G.First;J<G.First+G.Count;++J) Wanted[J]=1;
        }
        Active=Left<Capacity;
        for(FSlot& S:Slots){
            if(S.Route==INDEX_NONE || Wanted[S.Route]) continue;
            if(AActor* A=S.Person.Get()) A->Tags.Remove(Routes[S.Route].Job);
            S.Park(); S.Route=S.Buddy=INDEX_NONE;
        }
        for(const FGroup& G:Groups){
            if(!Wanted[G.First] || Current[G.First]!=INDEX_NONE) continue;
            for(int32 J=G.First;J<G.First+G.Count;++J){
                FRoutine& Routine=Diary[J];
                // Favour the same visual actor, then the same outfit. Keep
                // conversation partners distinct whenever the pool permits.
                int32 SlotId=INDEX_NONE,Best=-1;
                const int32 Partner=J>G.First?Current[G.First]:INDEX_NONE;
                for(int32 I=0;I<Capacity;++I){
                    if(Slots[I].Route!=INDEX_NONE)continue;
                    const int32 Own=Routine.Preferred;
                    const int32 Score=(Partner==INDEX_NONE || Style[Partner]!=Style[I]?4:0)
                        +(I==Own?2:Own!=INDEX_NONE && Style[I]==Style[Own]?1:0);
                    if(Score>Best){SlotId=I;Best=Score;}
                }
                if(SlotId==INDEX_NONE)continue;
                if(Routine.Preferred==INDEX_NONE)Routine.Preferred=SlotId;
                FSlot& S=Slots[SlotId];
                Current[J]=SlotId;
                S.Route=J; S.Clock=FTownClock(); S.Clock.Paused=Routine.Paused;
                S.GlanceUntil=-1.; S.Grounded=false; S.TraceAt=-1.;
            }
            if(G.Count==2){
                const int32 A=Current[G.First], B=Current[G.First+1];
                if(A!=INDEX_NONE && B!=INDEX_NONE){Slots[A].Buddy=B;Slots[B].Buddy=A;}
            }
        }
    }
    // At most one actor per interval. Never wait for a costume from a timer.
    USkeletalMeshComponent* Prepare(ASLFieldState* Field,int32 Id,double Now)
    {
        FSlot& S=Slots[Id];
        if(USkeletalMeshComponent* Body=S.Body.Get(); Body && S.Person.IsValid()) return Body;
        if(!S.Person.IsValid()){
            if(Now<SpawnAt || Now<S.RetryAt || !Class.IsValid()) return nullptr;
            // Slow streaming may miss an entire cycle. Cool down before another
            // cycle, keeping the shared cap of one spawn per 160 ms.
            if(S.Attempts>=3){
                S.Attempts=0; S.RetryAt=Now+15.+.2*Id;
                return nullptr;
            }
            const int32 Look=Style[Id];
            UObject* Choice=nullptr;
            if(!S.Attempts && Look>=4){
                const auto& Request=Extras[Look-4];
                if(Request && !Request->HasLoadCompleted() && Now<OutfitDeadline) return nullptr;
                if(Request && Request->HasLoadCompleted()) Choice=Request->GetLoadedAsset();
            }
            if(!Choice) Choice=Base[(Look+S.Attempts)%4].Get();
            if(!S.Attempts)Choice=Clips->Wardrobe.Pick(Id+49,Choice);
            SpawnAt=Now+.16; ++S.Attempts;
            if(!Choice) return nullptr;
            AActor* Holder=nullptr;
            const FTransform Site(FRotator::ZeroRotator,Routes[S.Route].A+FVector(0,0,90));
            if(AActor* A=MakeResident(Field,Class.Get(),Choice,Site,Holder,*Clips)){
                S.Owner=Holder; S.Person=A; S.Created=Now; S.ProbeAt=Now+.32;
                S.Clock=FTownClock(); S.Clock.Paused=Diary[S.Route].Paused;
                S.Playing.Reset(); S.Last=-1.; S.TraceAt=-1.; S.Grounded=false; S.Sleeping=false;
            }
            return nullptr;
        }
        if(Now<S.ProbeAt) return nullptr;
        S.ProbeAt=Now+(Now-S.Created>3.?.5:.12);
        AActor* A=S.Person.Get();
        TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
        USkeletalMeshComponent* Mesh=nullptr; int32 Dressed=0;
        for(auto* M:Parts){
            if(!M->GetSkeletalMeshAsset()) continue;
            const FString Name=M->GetName();
            if(Name.StartsWith(TEXT("VisualMesh"))) Mesh=M;
            if(Name.StartsWith(TEXT("Outfit"))) ++Dressed;
        }
        if(!Mesh || Dressed<2){
            if(Now-S.Created>35.){
                if(AActor* Holder=S.Owner.Get()) Holder->Destroy();
                S.Person.Reset();
            }
            return nullptr;
        }
        if(auto* Sync=A->FindComponentByClass<ULODSyncComponent>()) Sync->MinLOD=FMath::Max(2,Sync->MinLOD);
        S.StopAmbient(); S.Body=Mesh; S.Attempts=0;
        S.Height=FMath::Clamp(A->GetActorLocation().Z-Mesh->GetComponentLocation().Z,0.,120.);
        Mesh->VisibilityBasedAnimTickOption=EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
        Mesh->bEnableUpdateRateOptimizations=false;
        return Mesh;
    }

    void Update(ASLFieldState* Field)
    {
        UWorld* W=Field->GetWorld();
        const double Now=W->GetTimeSeconds();
        if(W->GetNetMode()==NM_Standalone) Action.Update(Field,*Clips,Now);
        if(Now<NextTick) return;
        NextTick=Now+.014;
        if(Now>=PollAt){
            PollAt=Now+.3;
            Action.Companions.Reset();
            // These four speakers live outside the pool of neighbourhood routes.
            for(int32 PairId=0;PairId<4;++PairId){
                const auto& Speaker=Clips->StreetPairs[PairId];
                const auto& Listener=Clips->StreetPairs[PairId^1];
                if(Speaker.IsValid() && Listener.IsValid())Action.Companions.Add(Speaker,Listener);
            }
            auto* PC=W->GetFirstPlayerController();
            const APawn* Pawn=PC?PC->GetPawn():nullptr;
            const FVector Location=Pawn?Pawn->GetActorLocation():FVector::ZeroVector;
            const auto* Camera=PC?PC->PlayerCameraManager.Get():nullptr;
            Nearby(Location,Camera?Camera->GetCameraLocation():Location,
                   Camera?Camera->GetCameraRotation().Vector():FVector::ZeroVector);
            for(const auto& S:Slots){
                if(S.Route!=INDEX_NONE && S.Buddy!=INDEX_NONE && S.Person.IsValid() &&
                   Slots[S.Buddy].Person.IsValid())Action.Companions.Add(S.Person,Slots[S.Buddy].Person);
            }
        }
        if(!Active) return;
        const bool Explore=W->GetNetMode()==NM_Standalone && Field->Phase==ESLRound::Explore;
        auto* View=W->GetFirstPlayerController();
        auto* Local=Explore?View:nullptr;
        const FVector Observer=View && View->PlayerCameraManager?View->PlayerCameraManager->GetCameraLocation():
            View && View->GetPawn()?View->GetPawn()->GetActorLocation():FVector::ZeroVector;
        const APawn* Visitor=Local?Local->GetPawn():nullptr;
        if(Visitor && (Visitor->IsHidden() || Visitor->ActorHasTag(TEXT("SLMounted")) ||
           Visitor->ActorHasTag(TEXT("SL.TramPassenger"))))Visitor=nullptr;
        const double ServerSeconds=Field->GetServerWorldTimeSeconds();
        const bool Dusk=Field->ActorHasTag(TEXT("SL_Dusk"));
        for(int32 Id=0;Id<Capacity;++Id){
            FSlot& S=Slots[Id];
            if(S.Route==INDEX_NONE) continue;
            auto* Body=Prepare(Field,Id,Now);
            AActor* A=S.Person.Get();
            if(!Body || !A){S.StopAmbient();continue;}
            const bool Reacting=S.Clock.Held(A,Now);
            const double Distance2=FVector::DistSquared(Observer,A->GetActorLocation());
            // Keep full animation for contact and immediate neighbours.
            // Offscreen residents still advance their route clock. A camera
            // cut restores their regular pose cadence on the next render.
            const bool Unseen=!Reacting && Distance2>FMath::Square(1150.) && !A->WasRecentlyRendered(.36f);
            const int32 Band=Unseen?3:Reacting || Distance2<FMath::Square(1850.)?0:Distance2<FMath::Square(3900.)?1:2;
            const float Interval=Band==3?.125f:Band==2?.083f:Band==1?.042f:0.f;
            if(S.Band!=Band){
                S.Band=Band;
                TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                for(auto* M:Parts)if(M->GetSkeletalMeshAsset())M->SetComponentTickInterval(Interval);
                Body->VisibilityBasedAnimTickOption=Band>=2?EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered:
                    EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
            }
            if(Reacting){S.StopAmbient();continue;}
            if(S.Last>=0. && Now-S.Last<Interval)continue;
            const FRoute& R=Routes[S.Route];
            FRoutine& Routine=Diary[S.Route];
            if(S.Clock.Paused>Routine.Paused+.025){
                Routine.Paused=S.Clock.Paused;
                Routine.AlertUntil=Now+25.;
            }
            const double Clock=Now-S.Clock.Paused+R.Offset-Routine.Waited;
            FVector Feet=R.A;
            double Yaw=R.YawA,Rate=0.,Cue=-1.,Rest=0.,Pace=R.Speed;
            if(R.Cue==ECue::Greeting || R.Cue==ECue::Reply){
                // Four exchanges use the same reference clock on both sides of
                // the conversation. A longer listening pause follows a short one.
                const double Beat=FMath::Fmod(Now+R.Offset,57.);
                const bool Answer=R.Cue==ECue::Reply;
                Cue=Beat-(Answer?(Beat>=28.?41.5:12.5):(Beat>=28.?28.:0.));
                Yaw+=4.*FMath::Sin(Clock*.66+Routine.Voice*6.28);
                // A partner may still be looking for the attacker or on
                // their way back. Don't carry on talking to an empty spot.
                auto* Friend=S.Buddy==INDEX_NONE?nullptr:Slots[S.Buddy].Person.Get();
                if(!Friend || Friend->IsHidden() || Friend->ActorHasTag(FTownClock::Tag()) ||
                   FVector::DistSquared2D(Feet,Friend->GetActorLocation())>FMath::Square(330.)){
                    Cue=-1.;
                    Yaw+=32.*FMath::Sin(Clock*1.37+Routine.Voice*6.28);
                }
            }else if(R.A.Equals(R.B,1.) || Routine.Period<=0.){
                Rest=30.;
            }else{
                // Resolve even a long absence with at most six comparisons.
                const double Phase=FMath::Fmod(Clock,Routine.Period);
                int32 Part=0;
                while(Part+1<FRoutine::Visits && Routine.Day[Part+1].Begin<=Phase)++Part;
                const auto& Visit=Routine.Day[Part];
                const auto& Destination=Routine.Day[(Part+1)%FRoutine::Visits];
                const bool Back=(Part&1)!=0;
                const double T=Phase-Visit.Begin,Hold=Visit.Stop,Leg=Visit.Duration;
                const FVector From=FMath::Lerp(R.A,R.B,Visit.Fraction);
                const FVector To=FMath::Lerp(R.A,R.B,Destination.Fraction);
                Feet=From;Yaw=Back?R.YawB:R.YawA;Pace=Visit.Speed;
                Rest=Hold-T;
                const double EventTime=T-Visit.Delay;
                const bool AtPlatform=Routine.TransitStop!=INDEX_NONE;
                // Allow a full turn away from the arriving bus before walking.
                const double TurnTime=AtPlatform?.78:.48;
                bool WatchingBus=false;
                if(AtPlatform && Rest>TurnTime){
                    // Visits may stop short of the authored mark.
                    if(Back)Yaw=(Routine.ReadingPoint-Feet).Rotation().Yaw;
                    else WatchingBus=WatchBus(W,S,Routine,Feet,Now,Yaw);
                }
                if(Hold-Visit.Delay>=5. && EventTime>=0. && EventTime<4.45 &&
                   S.Grounded && R.Cue!=ECue::Rehearsal && R.Cue!=ECue::CheckIn && R.Cue!=ECue::Service){
                    using Motion=FTownAction::EMove;
                    // Choices are tied to this stop, never to a frame or pool slot.
                    const int32 Choice=(Visit.Choice+FMath::FloorToInt32(Clock/Routine.Period))%5;
                    const double Entry=Now-EventTime;
                    if(FMath::Abs(S.AmbientStart-Entry)>.04)S.StopAmbient();
                    if(!S.Ambient.IsValid()){
                        Motion Kind=Motion::Survey;
                        bool DoGesture=true;
                        FVector AimAt=Feet+FRotator(0,Yaw,0).Vector()*430.+FVector(0,0,124);
                        if(AtPlatform){
                            Kind=Back?(Routine.Ticket?Motion::Browse:Motion::Monitor):Motion::CheckTime;
                            // Finish a gesture in progress, but don't start
                            // checking the time while looking at the bus.
                            DoGesture=!WatchingBus && EventTime<.2;
                        }else if(Routine.Duty==EDuty::Stock){
                            Kind=Back?Motion::Stock:Motion::Browse;
                        }else if(Routine.Duty==EDuty::Depot){
                            Kind=Back?(Choice<2?Motion::Survey:Motion::CheckTime):Motion::Browse;
                        }else if(Routine.Duty==EDuty::Museum){
                            Kind=Back?Motion::Watch:(Choice==2?Motion::Survey:Motion::CheckTime);
                        }else if(R.Cue==ECue::Hail){
                            Kind=Back?Motion::CheckTime:Motion::Hail;
                        }else if(R.Cue==ECue::Watch || R.Cue==ECue::Shade){
                            AimAt=FVector(60539,-16396,1706);
                            Kind=R.Cue==ECue::Watch || Choice<2 || Dusk?Motion::Watch:Motion::Shade;
                        }else if(R.Cue==ECue::Monitor)Kind=Choice==4?Motion::CheckTime:Motion::Monitor;
                        else if(R.Cue==ECue::Browse)Kind=Back && Choice<2?Motion::CheckTime:Motion::Browse;
                        else if(R.Cue==ECue::CheckTime)Kind=Choice<2?Motion::Survey:Motion::CheckTime;
                        else DoGesture=Choice==1;
                        if(Routine.Outdoors){
                            // Same seven-minute sample and offset as SLWeather. Only
                            // the shower merits cover, not the later wet pavement.
                            const double Seconds=FMath::Max(0.,ServerSeconds-EventTime);
                            const auto Light=SLWeather::AtPhase(float(FMath::Fmod(Seconds+232.,420.)));
                            if(Light.SkyScale<.866f && Choice!=0){
                                Kind=Motion::Cover;DoGesture=true;
                            }else if(!Dusk && Light.SunLux>23700.f && Choice==3 &&
                                     (R.Cue==ECue::Quiet || R.Cue==ECue::Shade)){
                                Kind=Motion::Shade;DoGesture=true;
                            }else if(Kind==Motion::Shade && Light.SunLux<16000.f)Kind=Motion::Watch;
                        }
                        if(Routine.AlertUntil>Entry){
                            Kind=Motion::Survey;DoGesture=true;
                        }
                        if(DoGesture){
                            S.AmbientStart=Entry;
                            const auto Call=FOnBoneTransformsFinalizedMultiCast::FDelegate::CreateWeakLambda(Body,[Body,Kind,AimAt,Entry](){
                                auto* Owner=Body->GetOwner();
                                if(!Owner || Owner->IsHidden() || !Body->GetWorld() || Owner->ActorHasTag(FTownClock::Tag()))return;
                                const double Time=Body->GetWorld()->GetTimeSeconds()-Entry;
                                if(Time>=0. && Time<4.45)FTownAction::Pose(Body,Kind,AimAt-Owner->GetActorLocation(),Time);
                            });
                            S.Ambient=Body->RegisterOnBoneTransformsFinalizedDelegate(Call);
                        }
                    }
                }else S.StopAmbient();
                if(Rest<=TurnTime) Yaw=(To-From).Rotation().Yaw;
                if(T>=Hold){
                    const double Ramp=FMath::Min(.42,Leg*.5);
                    const double Wait=GiveWay(W,S,A,Visitor,To,Pace,Now,T-Hold);
                    Routine.Waited+=Wait;
                    const double U=T-Hold-Wait,Left=Leg-U;
                    Rate=S.Stride*FMath::Clamp(FMath::Min(U,Left)/Ramp,0.,1.);
                    const double D=U<Ramp?.5*U*U/Ramp:Left<Ramp?Leg-Ramp-.5*Left*Left/Ramp:U-.5*Ramp;
                    Feet=FMath::Lerp(From,To,FMath::Clamp(D/(Leg-Ramp),0.,1.));
                    if(S.Stride<.12 && Now<S.YieldUntil)Yaw=S.VisitorYaw;
                }else{
                    S.Stride=1.; S.YieldUntil=S.CheckPathAt=-1.;
                    if(Back && (R.Cue==ECue::Rehearsal || R.Cue==ECue::CheckIn)) Cue=T-2.;
                }
            }
            if(Routine.KeeperBay!=INDEX_NONE && W->GetNetMode()==NM_Standalone){
                auto& Fleet=Ride::Session(W);
                // Vehicle indices survive handover. Never cache a pointer to a
                // movable array element or scan every parked car every frame.
                if(!Fleet.Vehicles.IsValidIndex(Routine.KeeperIndex) ||
                   Fleet.Vehicles[Routine.KeeperIndex].BayIndex!=Routine.KeeperBay){
                    Routine.KeeperIndex=INDEX_NONE;
                    if(Now>=Routine.KeeperRetry){
                        Routine.KeeperRetry=Now+.4;
                        for(int32 Index=0;Index<Fleet.Vehicles.Num();++Index){
                            const auto& Vehicle=Fleet.Vehicles[Index];
                            if(Vehicle.BayIndex!=Routine.KeeperBay)continue;
                            Routine.KeeperIndex=Index;
                            break;
                        }
                    }
                }
                if(Routine.KeeperIndex!=INDEX_NONE){
                    auto& Vehicle=Fleet.Vehicles[Routine.KeeperIndex];
                    Vehicle.Keeper=A;
                    if(Rate<=.12 && Vehicle.Object.IsValid()){
                        const FVector Relative=Vehicle.Object->GetActorLocation()-Feet;
                        if(Relative.SizeSquared2D()<FMath::Square(536.)){
                            Yaw=Relative.Rotation().Yaw;
                            if(Fleet.Active==Routine.KeeperIndex)Cue=FMath::Fmod(Clock,13.);
                        }
                    }
                }
            }
            if(Now>=S.TraceAt){
                // Distant idle feet stay on the same support. Stagger those
                // checks while retaining full cadence at doors and stops.
                const bool IdleFar=Rate<=.01 && Rest>1.35 && Band>=2 && S.Grounded &&
                    Routine.TransitStop==INDEX_NONE && R.Cue!=ECue::Service;
                S.TraceAt=Now+(IdleFar?.86+.025*(Id%7):Rate>.01?.09:.36)+Interval;
                FCollisionQueryParams Params=Clips->FloorQuery(W);
                Params.AddIgnoredActor(A);
                FHitResult Hit;
                const FVector Lift(0,0,58);
                S.Grounded=W->LineTraceSingleByChannel(Hit,Feet+Lift,Feet-Lift,ECC_Visibility,Params) &&
                           Hit.ImpactNormal.Z>.78 && FMath::Abs(Hit.ImpactPoint.Z-Feet.Z)<40.;
                if(S.Grounded) S.Floor=Hit.ImpactPoint.Z+FMath::Clamp(Feet.Z-Hit.ImpactPoint.Z,0.,1.8);
                // Reuse the scheduled floor check. Face the visitor only at rest with clear sight.
                if(S.Grounded && R.Cue==ECue::Service && Rest>1. && Visitor){
                    const FVector Look=Visitor->GetActorLocation()-Feet;
                    const double Angle=FRotator::NormalizeAxis(Look.Rotation().Yaw-Yaw);
                    if(FMath::Abs(Look.Z-90.)<65. && Look.SizeSquared2D()<FMath::Square(382.) &&
                       FMath::Abs(Angle)<73. && !W->LineTraceTestByChannel(Feet+FVector(0,0,157),
                           Visitor->GetActorLocation()+FVector(0,0,60),ECC_Visibility,Params)){
                        S.GlanceYaw=Yaw+Angle; S.GlanceUntil=Now+.55;
                        if(Rest>7.6 && Now-Routine.Welcome>22.) Routine.Welcome=Now;
                    }
                }
            }
            if(!S.Grounded || (S.Buddy!=INDEX_NONE && (!Slots[S.Buddy].Grounded ||
               !Slots[S.Buddy].Body.IsValid() || !Slots[S.Buddy].Person.IsValid()))){
                S.Park(); continue;
            }
            if(R.Cue==ECue::Service && Rest>.5){
                if(Now<S.GlanceUntil) Yaw=S.GlanceYaw;
                if(Now-Routine.Welcome<7.) Cue=Now-Routine.Welcome;
            }
            if(A->IsHidden() || S.Sleeping){
                TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
                for(auto* M:Parts) if(M->GetSkeletalMeshAsset()) M->SetComponentTickEnabled(true);
                S.Sleeping=false;
                A->Tags.AddUnique(R.Job);
                if(S.Last<0.) UE_LOG(LogTemp,Verbose,TEXT("SL_ROLE job=%s slot=%d"),*R.Job.ToString(),Id);
            }
            const bool Show=R.Cue==ECue::Rehearsal, Walking=Rate>.12;
            auto* Gesture=Cue>=0. && Cue<(Show?8.:7.) ? Clips->Gesture(Show) : nullptr;
            auto* Clip=Gesture?Gesture:Walking?Clips->Walk.Get():Clips->Idle.Get();
            if(Clip!=S.Playing.Get()){
                Body->PlayAnimation(Clip,!Gesture); S.Playing=Clip;
                if(auto* Node=Body->GetSingleNodeInstance()){
                    Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                    const double Start=Gesture?(Show?0.:5.7)+Cue:Clip->GetPlayLength()*FMath::Fmod(Routine.Voice+R.Offset,1.);
                    Node->SetPosition(float(Start),false);
                }
            }
            if(auto* Node=Body->GetSingleNodeInstance()){
                const float WantedRate=Gesture?1.f:Walking?float(Rate*Pace/142.):float(.83+.195*Routine.Voice);
                if(!FMath::IsNearlyEqual(Node->GetPlayRate(),WantedRate))Node->SetPlayRate(WantedRate);
            }
            FRotator Facing(0,Yaw,0);
            const double Dt=Now-S.Last;
            if(S.Last>=0. && Dt<.2){
                static const FName L(TEXT("foot_l")), Right(TEXT("foot_r"));
                if(Band==0 && Body->DoesSocketExist(L) && Body->DoesSocketExist(Right)){
                    const double Sole=FMath::Min(Body->GetSocketLocation(L).Z,Body->GetSocketLocation(Right).Z)-9.;
                    const double Offset=A->GetActorLocation().Z-Sole;
                    if(Offset>10. && Offset<170. && FMath::Abs(Offset-S.Height)>4.)
                        S.Height=FMath::FInterpTo(S.Height,Offset,Dt,5.);
                }
                Facing=FMath::RInterpConstantTo(A->GetActorRotation(),Facing,float(Dt),255.f);
            }
            Feet.Z=S.Floor+S.Height+1.;
            if(S.Last>=0. && Dt<.2) Feet.Z=FMath::FInterpTo(A->GetActorLocation().Z,Feet.Z,Dt,19.);
            A->SetActorLocationAndRotation(Feet,Facing,false);
            if(A->IsHidden()) A->SetActorHiddenInGame(false);
            S.Last=Now;
        }
    }
};

static void TownLife(ASLFieldState* Field,UClass* Type,const TSharedRef<FResidentMotion>& Clips,
                     UObject* const (&Looks)[4],FRandomStream& Rng)
{
    if(!Clips->Idle.IsValid() || !Clips->Walk.IsValid()) return;
    UWorld* W=Field->GetWorld();
    const auto Crew=MakeShared<FTownLife>();
    Crew->Clips=Clips; Crew->Class.Reset(Type);
    if(W->GetNetMode()==NM_Standalone){
        TWeakPtr<FTownLife> WeakCrew=Crew;
        SLLanes::Ride::Session(W).PedestrianImpact=[WeakCrew,Owner=TWeakObjectPtr<ASLFieldState>(Field)]
            (AActor* Walker,ASLRunner* Driver,FVector Direction,double Speed){
                const auto Live=WeakCrew.Pin();
                if(!Live || !Owner.IsValid() || Owner->Phase!=ESLRound::Explore)return false;
                return Live->Action.VehicleHit(*Live->Clips,Walker,Driver,Direction,Speed);
            };
    }
    for(int Index=0;Index<4;++Index) Crew->Base[Index].Reset(Looks[Index]);
    Crew->Plan(W,Rng);
    Crew->OutfitDeadline=W->GetTimeSeconds()+4.;
    if(UAssetManager::IsInitialized()){
        const TCHAR* Extra[]={TEXT("MHI_g1_bbody_8_fface_44_v1"),TEXT("MHI_g2_bbody_3_fface_17_v2"),
                              TEXT("MHI_g11_bbody_6_fface_32_v11")};
        for(int I=0;I<3;++I){
            const FString Path=FString::Printf(TEXT("/MetaHumanCrowdContent/Instances/%s.%s"),Extra[I],Extra[I]);
            Crew->Extras[I]=UAssetManager::GetStreamableManager().RequestAsyncLoad(FSoftObjectPath(Path));
        }
    }
    FTimerHandle Update;
    W->GetTimerManager().SetTimer(Update,FTimerDelegate::CreateWeakLambda(Field,[Field,Crew](){
        Crew->Update(Field);
    }),1.f/240.f,FTimerManagerTimerParameters{true,true,.2f});
}
