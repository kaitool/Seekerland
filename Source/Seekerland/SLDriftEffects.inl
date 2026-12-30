// Included by SLRunner.cpp. No dependency on the demo's vehicle Blueprint,
// Chaos simulation, game mode or input mappings.
#include "UObject/StrongObjectPtr.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundAttenuation.h"
#include "NiagaraComponent.h"
#include "Curves/CurveFloat.h"

namespace SLLanes::Ride::DriftFx
{
    enum EClip { Skid, Bump, Crunch, Crush, Count };
    static const TCHAR* const Sources[]={
        TEXT("/Game/ChaosDrift/Audio/Tires/SW_TireSqueak.SW_TireSqueak"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_1.SW_Impact_1"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_2.SW_Impact_2"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_3.SW_Impact_3")
    };
    static constexpr TCHAR SmokePath[]=TEXT("/Game/ChaosDrift/Effects/FXS_TireSmoke.FXS_TireSmoke");
    static constexpr TCHAR TorquePath[]=TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Exotic/Physics/CT_TorqueCurve_Exotic.CT_TorqueCurve_Exotic");
    static TStrongObjectPtr<UNiagaraSystem> Smoke;
    static TStrongObjectPtr<UCurveFloat> Torque;
    static float PeakNm=0.f;
    static_assert(UE_ARRAY_COUNT(Sources)==Count);
    static TStrongObjectPtr<USoundWave> Clips[Count];

    static void Prepare()
    {
        static bool Queued=false;
        if(Queued)return;
        Queued=true;
        TArray<FSoftObjectPath> Available;
        for(const TCHAR* Name:Sources)if(SLFab::Exists(Name))Available.Emplace(Name);
        if(SLFab::Exists(TorquePath))Available.Emplace(TorquePath);
        if(SLFab::Exists(SmokePath) &&
           SLFab::Exists(TEXT("/Game/ChaosDrift/Materials/Effects/M_Dust_Dynamic_Rotate.M_Dust_Dynamic_Rotate")) &&
           SLFab::Exists(TEXT("/Game/ChaosDrift/Textures/Effects/T_Dust.T_Dust")))Available.Emplace(SmokePath);
        if(Available.IsEmpty())return;
        UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Available),
            FStreamableDelegate::CreateLambda([](){
                if(auto* Curve=Cast<UCurveFloat>(FSoftObjectPath(TorquePath).ResolveObject())){
                    float MinRPM,MaxRPM,MinNm,MaxNm;
                    Curve->GetTimeRange(MinRPM,MaxRPM);
                    Curve->GetValueRange(MinNm,MaxNm);
                    if(MinRPM<=1150.f && MaxRPM>=8200.f && FMath::IsFinite(MaxNm) && MaxNm>0.f){
                        Torque.Reset(Curve);
                        PeakNm=MaxNm;
                    }
                }
                Smoke.Reset(Cast<UNiagaraSystem>(FSoftObjectPath(SmokePath).ResolveObject()));
                for(int Index=0;Index<Count;++Index){
                    auto* Wave=Cast<USoundWave>(FSoftObjectPath(Sources[Index]).ResolveObject());
                    if(IsValid(Wave) && !Wave->bLooping)Clips[Index].Reset(Wave);
                }
                int Ready=0;
                for(auto& Clip:Clips)if(Clip.IsValid())++Ready;
                UE_LOG(LogTemp,Display,TEXT("SL_FAB_DRIFT sounds=%d smoke=%d torque=%d peak=%.1f"),
                    Ready,Smoke.IsValid()?1:0,Torque.IsValid()?1:0,PeakNm);
            }));
    }

    // The pack supplies torque vs engine rpm. The six road-speed ranges
    // and shift blend are our approximation for the 300 km/h trim. Never
    // exceed the acceleration bound used to subdivide collision sweeps.
    double ExoticPull(double Kmh)
    {
        if(!Torque.IsValid() || PeakNm<=0.f)return 1.;
        constexpr double ShiftKmh[]={64.,102.,146.,194.,245.,300.};
        constexpr int Last=UE_ARRAY_COUNT(ShiftKmh)-1;
        auto Pull=[&](int Gear){
            const float RPM=float(FMath::Clamp(Kmh*8000./ShiftKmh[Gear],1150.,8200.));
            const float Nm=Torque->GetFloatValue(RPM);
            if(!FMath::IsFinite(Nm))return 1.;
            return FMath::Clamp(double(Nm)/PeakNm*(1.-.24*Gear/Last),.56,1.);
        };
        for(int Gear=0;Gear<Last;++Gear){
            const double Edge=ShiftKmh[Gear];
            if(Kmh<Edge-2.)return Pull(Gear);
            if(Kmh<Edge+2.){
                const double Mix=FMath::SmoothStep(Edge-2.,Edge+2.,Kmh);
                return FMath::Lerp(Pull(Gear),Pull(Gear+1),Mix)*(1.-.4*Mix*(1.-Mix));
            }
        }
        return Pull(Last);
    }

    static bool HasTyre(){return Clips[Skid].IsValid() || Smoke.IsValid();}

    static USoundAttenuation* LocalAttenuation()
    {
        static TStrongObjectPtr<USoundAttenuation> SoundRange;
        if(!SoundRange.IsValid()){
            SoundRange.Reset(NewObject<USoundAttenuation>(GetTransientPackage()));
            auto& Range=SoundRange->Attenuation;
            Range.bSpatialize=true;
            Range.bAttenuate=true;
            Range.AttenuationShape=EAttenuationShape::Sphere;
            Range.AttenuationShapeExtents=FVector(710.,0.,0.);
            Range.DistanceAlgorithm=EAttenuationDistanceModel::Linear;
            Range.FalloffDistance=2300.f;
        }
        return SoundRange.Get();
    }

    void Impact(ASLRunner* Driver,const FVector& Point,double Speed)
    {
        // The solver caps soft contacts and calls RoadImpact twice for
        // two cars. Only the controlled side plays a hard collision.
        if(!Driver || !Driver->IsLocallyControlled() || Speed<=740.)return;
        const double Severity=FMath::SmoothStep(740.,2450.,Speed);
        auto* Clip=Clips[Severity<.24?Bump:Severity<.66?Crunch:Crush].Get();
        for(int Index=Bump;!Clip && Index<Count;++Index)Clip=Clips[Index].Get();
        if(Clip)UGameplayStatics::PlaySoundAtLocation(Driver,Clip,Point,FRotator::ZeroRotator,
            float(.22+.45*Severity),float(1.03-.11*Severity),0.f,LocalAttenuation(),nullptr,Driver,nullptr);
    }

    static void Tyre(const AActor* Mount,const FVector& Wheel,double Pace,double Strength)
    {
        auto* Clip=Clips[Skid].Get();
        if(!Clip)return;
        // Update one attached voice while the tyres are loaded. The scheduled
        // stop also covers dismounts, hard stops and missed contact probes.
        static TWeakObjectPtr<UAudioComponent> Playing;
        auto* Root=Mount->GetRootComponent();
        if(!Root)return;
        auto* Voice=Playing.Get();
        if(!Voice || !Voice->IsPlaying() || Voice->GetAttachParent()!=Root){
            Voice=UGameplayStatics::SpawnSoundAttached(Clip,Root,NAME_None,Wheel,
                FRotator::ZeroRotator,EAttachLocation::KeepWorldPosition,true,
                .1f,1.f,0.f,LocalAttenuation(),nullptr,true);
            if(!Voice)return;
            Playing=Voice;
        }
        Voice->SetVolumeMultiplier(float(.08+.19*Strength));
        Voice->SetPitchMultiplier(float(.84+.17*Pace+.07*Strength));
        Voice->StopDelayed(.29f);
    }

    static bool SmokePuff(const AActor* Mount,const FHitResult& Hit,double Strength)
    {
        if(!Smoke.IsValid() || Strength<.42 || !Smoke->IsReadyToRun() ||
           !Smoke->IsValid() || !Smoke->IsAllowedByScalability())return false;
        // This emitter was built to run continuously on a car. Limit it to
        // two short-lived wisps on the road and explicitly retire both.
        static TWeakObjectPtr<UNiagaraComponent> Wisps[2];
        auto& Slot=Wisps[0].IsValid()?Wisps[1]:Wisps[0];
        if(Slot.IsValid())return false;
        auto* FX=UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mount,Smoke.Get(),
            Hit.ImpactPoint+Hit.ImpactNormal*4.,FRotator(0.,Mount->GetActorRotation().Yaw+180.,0.),
            FVector(.55),false,false,ENCPoolMethod::None,true);
        if(!FX)return false;
        Slot=FX;
        FX->SetVariableFloat(TEXT("User.LifeTimeMin"),.19f);
        FX->SetVariableFloat(TEXT("User.LifetimeMax"),.52f);
        FX->SetVariableFloat(TEXT("User.SpriteSizeMin"),18.f);
        FX->SetVariableFloat(TEXT("User.SpriteSizeMax"),float(41.+32.*Strength));
        FX->SetVariableLinearColor(TEXT("User.TireSmokeColor"),FLinearColor(.32f,.33f,.35f,float(.19*Strength)));
        FX->Activate(true);
        auto& Timers=Mount->GetWorld()->GetTimerManager();
        FTimerHandle Stop,Release;
        Timers.SetTimer(Stop,FTimerDelegate::CreateWeakLambda(FX,[FX](){FX->Deactivate();}),.14f,false);
        Timers.SetTimer(Release,FTimerDelegate::CreateWeakLambda(FX,[FX](){FX->DestroyComponent();}),.78f,false);
        return true;
    }
}
