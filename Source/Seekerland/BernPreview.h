#pragma once
#include "CoreMinimal.h"
#include "Tasks/Task.h"
#include "UObject/StrongObjectPtr.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "Materials/Material.h"
#include "MaterialShared.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "SLBernMesh.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Serialization/MemoryReader.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Components/DecalComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"

namespace SLRegion
{
    // One local frame for terrain cuts, stair construction and the follow camera.
    struct FMatteStairs
    {
        static inline const FVector Origin{4140,-5740,0},AxisPoint{4274,-4749,0};
        static inline const FVector Along=(AxisPoint-Origin).GetSafeNormal2D();
        static constexpr double A1=3132.8,A2=2136.8,A3=1439.6,A4=642.8;
        template<class F> static void Flights(F&& Flight){
            using V=FVector;
            Flight(V(-210,476,3415),V(-210,-26,A1),17,0);
            Flight(V(-118,-118,A1),V(1670,-200,A2),60,1);
            Flight(V(1860,-708,A2),V(3120,-758,A3),42,2);
            Flight(V(3276,-758,A3),V(4808,-868,A4),48,3);
            Flight(V(4900,-960,A4),V(4900,-1560,377.2),16,4);
        }
        template<class F> static void Centreline(F&& Add){
            FVector End=FVector::ZeroVector;
            Flights([&](FVector A,FVector B,int32,int32 Part){
                // Turn inside the landings instead of cutting across the walls.
                if(Part==1)Add(FVector(End.X,A.Y,A.Z));
                if(Part==2){
                    const double Mid=.5*(End.X+A.X);
                    Add(FVector(Mid,End.Y,A.Z));
                    Add(FVector(Mid,A.Y,A.Z));
                }
                if(Part==4)Add(FVector(A.X,End.Y,A.Z));
                Add(A);
                Add(B);
                End=B;
            });
        }
        static double CameraCover(const FVector& Feet){
            if(Feet.X<3000. || Feet.X>7000. || Feet.Y< -6500. || Feet.Y> -500.)return 0.;
            const FVector Q=Feet-Origin;
            const FVector Local(Q|Along,Q.Y*Along.X-Q.X*Along.Y,Q.Z);
            // Include the level links between runs. A trace straight up misses the
            // descending roof behind a player climbing out of a bend.
            double Best=290.*290.;
            FVector Previous=FVector::ZeroVector;
            bool First=true;
            Centreline([&](FVector B){
                if(!First){
                    const FVector Near=FMath::ClosestPointOnSegment(Local,Previous,B);
                    Best=FMath::Min(Best,FVector::DistSquared(Local,Near));
                }
                First=false;
                Previous=B;
            });
            return 1.-FMath::SmoothStep(150.,290.,FMath::Sqrt(Best));
        }
    };

    // Local Fab material dependencies are optional. A streamed-out cell cannot receive late marks.
    inline const TCHAR* InstalledPatina(const TCHAR* Short){
        // Native site palette. Use only the material instances referenced by this map.
        if(FCString::Strcmp(Short,TEXT("ChalkHopscotch_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_ChalkHopscotch_02");
        if(FCString::Strcmp(Short,TEXT("CoffeeStain_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_CoffeeStain_01");
        if(FCString::Strcmp(Short,TEXT("CoffeeStain_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_CoffeeStain_02");
        if(FCString::Strcmp(Short,TEXT("CoffeeStain_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_CoffeeStain_03");
        if(FCString::Strcmp(Short,TEXT("ConcreteCrack_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_ConcreteCrack_01");
        if(FCString::Strcmp(Short,TEXT("ConcreteCrack_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_ConcreteCrack_02");
        if(FCString::Strcmp(Short,TEXT("DrainChannel_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Utility/MI_Decal_Utility_DrainChannel_02");
        if(FCString::Strcmp(Short,TEXT("DrainChannel_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Utility/MI_Decal_Utility_DrainChannel_03");
        if(FCString::Strcmp(Short,TEXT("Efflorescence_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_Efflorescence_02");
        if(FCString::Strcmp(Short,TEXT("FlyerTearTabs_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_FlyerTearTabs_01");
        if(FCString::Strcmp(Short,TEXT("GrimeCurbLine_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Asphalt/MI_Decal_Asphalt_GrimeCurbLine_01");
        if(FCString::Strcmp(Short,TEXT("GumStains_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_GumStains_02");
        if(FCString::Strcmp(Short,TEXT("GumStains_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_GumStains_03");
        if(FCString::Strcmp(Short,TEXT("LeafPile_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafPile_01");
        if(FCString::Strcmp(Short,TEXT("LeafPile_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafPile_02");
        if(FCString::Strcmp(Short,TEXT("LeafPile_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafPile_03");
        if(FCString::Strcmp(Short,TEXT("LeafScatter_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafScatter_01");
        if(FCString::Strcmp(Short,TEXT("LeafScatter_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafScatter_02");
        if(FCString::Strcmp(Short,TEXT("LeafScatter_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_LeafScatter_03");
        if(FCString::Strcmp(Short,TEXT("ManholeRound_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Utility/MI_Decal_Utility_ManholeRound_01");
        if(FCString::Strcmp(Short,TEXT("ManholeRound_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Utility/MI_Decal_Utility_ManholeRound_02");
        if(FCString::Strcmp(Short,TEXT("ManholeRound_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Utility/MI_Decal_Utility_ManholeRound_03");
        if(FCString::Strcmp(Short,TEXT("MudSplash_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_MudSplash_02");
        if(FCString::Strcmp(Short,TEXT("PaperLitter_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_PaperLitter_02");
        if(FCString::Strcmp(Short,TEXT("PatchOverlap_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Asphalt/MI_Decal_Asphalt_PatchOverlap_02");
        if(FCString::Strcmp(Short,TEXT("PaverCracked_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_PaverCracked_01");
        if(FCString::Strcmp(Short,TEXT("PaverCracked_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_PaverCracked_02");
        if(FCString::Strcmp(Short,TEXT("PaverCracked_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_PaverCracked_03");
        if(FCString::Strcmp(Short,TEXT("PlasterPeelBrickM_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_PlasterPeelBrickM_01");
        if(FCString::Strcmp(Short,TEXT("PlasterPeelBrickM_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_PlasterPeelBrickM_02");
        if(FCString::Strcmp(Short,TEXT("PosterLayered_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_PosterLayered_01");
        if(FCString::Strcmp(Short,TEXT("PosterTorn_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_PosterTorn_01");
        if(FCString::Strcmp(Short,TEXT("PosterTorn_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_PosterTorn_03");
        if(FCString::Strcmp(Short,TEXT("Pothole_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Asphalt/MI_Decal_Asphalt_Pothole_02");
        if(FCString::Strcmp(Short,TEXT("RisingDamp_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_RisingDamp_01");
        if(FCString::Strcmp(Short,TEXT("RootHeave_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_RootHeave_02");
        if(FCString::Strcmp(Short,TEXT("RustRing_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Sidewalk/MI_Decal_Sidewalk_RustRing_01");
        if(FCString::Strcmp(Short,TEXT("RustStreak_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_RustStreak_02");
        if(FCString::Strcmp(Short,TEXT("SeamRepair_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Asphalt/MI_Decal_Asphalt_SeamRepair_01");
        if(FCString::Strcmp(Short,TEXT("SillDrip_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_SillDrip_02");
        if(FCString::Strcmp(Short,TEXT("TyreTreadPair_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Asphalt/MI_Decal_Asphalt_TyreTreadPair_02");
        if(FCString::Strcmp(Short,TEXT("WallScuffs_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_WallScuffs_02");
        if(FCString::Strcmp(Short,TEXT("WaterStain_01"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_WaterStain_01");
        if(FCString::Strcmp(Short,TEXT("WaterStain_02"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_WaterStain_02");
        if(FCString::Strcmp(Short,TEXT("WaterStain_03"))==0)return TEXT("/Game/CityDecalPack/Materials/Wall/MI_Decal_Wall_WaterStain_03");
        return nullptr;
    }
    inline bool Usable(UMaterialInterface* M);
    inline void ApplyPatina(AActor* Host,const TCHAR* Short,const FVector& Spot,const FRotator& Angle,
                            double Width,double Height,double Depth,int32 Layer,float Amount){
        if(!Host || !FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer || Amount<=0.f)return;
        const TCHAR* Local=InstalledPatina(Short);
        const bool Native=Local && FPackageName::DoesPackageExist(FString(Local));
        const FString Base=Native?FString(Local):FString(TEXT("/Game/Seekerland/CityProps/M_Paint_Site_"))+Short;
        if(!Native && !FPackageName::DoesPackageExist(Base))return;
        const FSoftObjectPath Path(Base+TEXT(".")+FPackageName::GetShortName(Base));
        const TWeakObjectPtr<AActor> Weak(Host);
        auto Place=[Weak,Path,Spot,Angle,Width,Height,Depth,Layer,Amount,Native](){
            auto* Owner=Weak.Get();
            auto* Film=Cast<UMaterialInterface>(Path.ResolveObject());
            if(!Owner || !Owner->GetRootComponent() || !Film || Owner->IsActorBeingDestroyed())return;
            if(Native && (!Film->GetMaterial() || Film->GetMaterial()->MaterialDomain!=MD_DeferredDecal || !Usable(Film)))return;
            auto* Mark=NewObject<UDecalComponent>(Owner);
            Owner->AddInstanceComponent(Mark);
            Mark->SetupAttachment(Owner->GetRootComponent());
            // World-space survey marks can also belong to a rotated wall.
            const FTransform& Parent=Owner->GetActorTransform();
            Mark->SetRelativeLocationAndRotation(Parent.InverseTransformPosition(Spot),
                Parent.InverseTransformRotation(Angle.Quaternion()));
            Mark->DecalSize=FVector(Depth,Height*.5,Width*.5);
            Mark->SetSortOrder(Layer);
            Mark->SetFadeScreenSize(Native?.011f:.018f);
            Mark->SetDecalMaterial(Film);
            if(auto* Instance=Mark->CreateDynamicMaterialInstance())
                Instance->SetScalarParameterValue(Native?TEXT("Opacity"):TEXT("PatinaAmount"),FMath::Clamp(Amount,0.f,1.f));
            Mark->RegisterComponent();
        };
        if(Path.ResolveObject())Place();
        else if(UAssetManager::IsInitialized())UAssetManager::GetStreamableManager().RequestAsyncLoad(
            Path,FStreamableDelegate::CreateLambda(Place));
    }
inline constexpr const TCHAR* StationAsphalt=TEXT("/Game/VehicleVarietyPack/Materials/Masters/M_Floor.M_Floor");
inline const TCHAR* StreetAsphalt(){
#if PLATFORM_MAC
    // The freeway pack builds three 8k virtual textures on the first visit.
    return TEXT("/Game/A_Surface_Footstep/Environment_Assets/Materials/M_Asphalt.M_Asphalt");
#else
    return TEXT("/Game/UnrealDrive_CitySample/Materials/MI_Asphalt/MI_Asphalt_Raw.MI_Asphalt_Raw");
#endif
}
inline bool Usable(UMaterialInterface* M){
    if(!M)return false;
    // -game on macOS uses the editor renderer. Do not cache a failed or
    // unfinished shader in a facade palette for the rest of the session.
    if(!PLATFORM_MAC && !FPlatformProperties::RequiresCookedData())return true;
    auto* Resource=M->GetMaterialResource(GMaxRHIShaderPlatform);
    return Resource && Resource->IsGameThreadShaderMapComplete();
}
// The survey graphs are owned and validated by sl_prepare_ground. The editor
// can finish their shaders after the persistent road and facade sections are
// created. Keep the original material proxy so it picks up that completion.
// Cooked builds and third-party palettes still reject incomplete shaders.
inline bool SurveyFinish(UMaterialInterface* M){
    return M && (!FPlatformProperties::RequiresCookedData() || Usable(M));
}
// Cedar panels use the supplier's non-destructive material instance parameter.
// A failed shader on Metal must leave a painted timber fallback, never a default grid.
inline UMaterialInterface* CedarPanel(bool Red){
    auto* Wood=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/CitySampleBuildings/Material/MI/Wood/MI_Bldg_Wood_Cedar.MI_Bldg_Wood_Cedar"),nullptr,LOAD_NoWarn | LOAD_Quiet);
    if(!Usable(Wood))return nullptr;
    auto* Paint=UMaterialInstanceDynamic::Create(Wood,GetTransientPackage());
    if(Paint)Paint->SetVectorParameterValue(TEXT("Color Tint/Mult(A) M1"),Red?FLinearColor(.46f,.11f,.095f):FLinearColor(.20f,.62f,.40f));
    return Paint;
}
// One surveyed centreline for the render strip, server and local movement.
inline const FVector SuvaFront[]={
    {-117442,-6146,0},{-117979,-6174,0},{-118488,-6172,0},{-119083,-6101,0},{-119684,-5914,0},
    {-120280,-5609,0},{-120878,-5167,0},{-121232,-4786,0},{-121598,-4290,0},{-121891,-3747,0},{-122296,-2814,0}};
inline const FVector SuvaBase[]={
    {-117433,-6279,0},{-118069,-6317,0},{-118422,-6312,0},{-118774,-6277,0},{-119121,-6212,0},
    {-119462,-6117,0},{-119793,-5994,0},{-120113,-5844,0},{-120419,-5667,0},{-120708,-5464,0},
    {-120967,-5249,0},{-121208,-5014,0},{-121429,-4760,0},{-121628,-4489,0},{-121805,-4203,0},
    {-121959,-3903,0},{-122434,-2874,0}};
inline const FVector SuvaAttic[]={
    {-117451,-5999,0},{-117895,-6018,0},{-118654,-6004,0},{-118991,-5945,0},{-119498,-5799,0},
    {-119988,-5580,0},{-120494,-5263,0},{-120968,-4839,0},{-121328,-4396,0},{-121662,-3862,0},{-122149,-2750,0}};
namespace Aare
{
inline const FVector Main[]={ {-42000,-49900,-444},{-26000,-40500,-444},{-10000,-35900,-435},{2000,-36200,-425},{22000,-39700,-410},{38000,-40200,-402},{46500,-37000,-393},{50000,-32000,-374},{51000,-24000,-365},{51000,-16000,-361},{51000,-8000,-356},{46000,0,-335},{40000,3900,-327},{32000,8300,-325},{24000,12900,-326},{16000,13500,-305},{4000,15800,-277},{-8000,15000,-277} };
inline const FVector Upper[]={ {24000,3250,21},{16000,5400,21},{0,7900,21},{-24500,8700,21},{-31000,9600,37},{-34360,10440,58},{-36600,11000,58},{-40900,16000,58},{-45500,22800,58},{-46900,25500,58},{-48400,31500,58},{-47000,35500,58},{-49400,50000,58},{-50600,58000,58},{-51800,66000,58},{-53100,74000,67},{-54300,82000,70},{-55600,90000,75},{-56500,98000,80},{-56100,106000,85},{-55200,114000,94},{-52500,122000,101},{-49000,130000,121},{-46000,133900,128},{-42000,138600,137},{-38000,142000,145},{-30000,146500,166},{-22000,148900,178},{-14000,150700,198},{-6000,151700,204},{2000,151700,218},{10000,149100,232},{18000,144300,251},{26000,139500,279},{34000,134200,298},{42000,131200,315},{50000,130600,319},{58000,132600,325},{62000,135000,328},{66000,139000,331},{70000,146900,342},{74200,158000,342},{77600,166000,342},{82600,174000,355},{90300,182000,387},{97500,190000,401},{99800,192200,408} };
inline constexpr double MainWidth=3150., UpperWidth=2920.;
// Half widths of the two banks by Dalmazi and Marzili. Gameplay and mesh share them.
inline double SectionWidth(double Y,double Fallback){
    return Y==16000.?4400.:Y==22800.?3500.:Y==25500.?4000.:Y==31500.?6500.:Y==35500.?3920.:Fallback;
}
inline double Lift(double Y){ return 5.+5.*FMath::SmoothStep(48000.,52000.,Y); }
// U,V run with and across the lane ropes. L/R and A/B enclose water,
// X/Y and C/D enclose the non-overlapping paving slabs, all in cm.
struct FBath{double L,R,A,B,X,Y,C,D;};
inline const FVector Badi(-53680,47760,0),BadiAxis=FVector(-800,4936,0).GetSafeNormal();
inline constexpr FBath Pools[]={
    {-2140,-890,1060,2310,-2620,-455,490,2920},
    {-100,4900,-220,1444,-455,5480,-730,2060},
    {5900,7070,705,3205,5480,7310,120,3710},
    {7590,8750,1290,3790,7310,9330,650,4310}};
inline bool Bath(FVector P,double M){
    if(P.Y<43800 || P.Y>58000 || P.X< -61000 || P.X> -52000)return false;
    P-=Badi;
    const double U=P|BadiAxis,V0=P.Y*BadiAxis.X-P.X*BadiAxis.Y;
    for(const auto& Q:Pools)if(U>Q.L-M && U<Q.R+M && V0>Q.A-M && V0<Q.B+M)return true;
    return false;
}
// Survey breakpoints, lower reach and foot of the Matteschwelle, all in local cm.
// Road outside edge, coping and wet mask follow the same north bank. Points
// run inland of the rounded DSM drop, leaving the Tychsteg threshold dry.
inline const FVector TychQuay[]={
    {8540,5504,0},{9940,5372,0},{12100,4970,0},{14000,4565,0},{16000,4209,0},{17500,3739,0},{18950,3360,0},{20600,2997,0},{22180,2640,0}
};
inline double TychNorth(double X){
    int32 I=1;
    while(I+1<int32(UE_ARRAY_COUNT(TychQuay)) && X>TychQuay[I].X)++I;
    const FVector A=TychQuay[I-1],B=TychQuay[I];
    return FMath::Lerp(A.Y,B.Y,(X-A.X)/(B.X-A.X))-12.;
}
inline double TychCut(double X,double Original){
    return FMath::Lerp(Original,TychNorth(X),FMath::SmoothStep(7100.,8540.,X));
}
inline constexpr double WeirRow[]={0.,.16,.35,.56,.72,.86,1.};
inline double WeirLip(double X,bool Width=false){
    constexpr double A[]={-16500.,-13400.,-11100.,-8000.,-5200.,4400.,6900.,16500.,17300.,18100.,20200.};
    constexpr double B[]={11359.,11264.,11000.,10250.,9800.,8700.,8520.,6500.,6300.,5900.,7290.};
    constexpr double D[]={2100.,2100.,1740.,1570.,1600.,1480.,1450.,1650.,1650.,1180.,2290.};
    int J=1;while(J<10 && X>A[J])++J;
    const double* Q=Width?D:B;
    return FMath::Lerp(Q[J-1],Q[J],(X-A[J-1])/(A[J]-A[J-1]));
}
inline double WeirLow(double X){
    return -272.+3.*FMath::Clamp((-X-8300.)/2700.,0.,1.)-28.*FMath::Clamp((X-3803.)/11745.,0.,1.)-21.*FMath::Clamp((X-15548.)/7478.,0.,1.);
}
inline double WeirLevel(double X,double Y){
    const double F=FMath::Clamp((Y-WeirLip(X))/WeirLip(X,true),0.,1.);
    const double K=FMath::Clamp((-X-11500.)/1900.,0.,1.);
    const double Z[]={26.,-36.,-59.,-80.-30.*K,-101.-34.*K,-189.-12.*K,WeirLow(X)};
    int J=1;while(J<6 && F>WeirRow[J])++J;
    return FMath::Lerp(Z[J-1],Z[J],(F-WeirRow[J-1])/(WeirRow[J]-WeirRow[J-1]));
}
inline bool Surface(const FVector& Foot,bool Wet,double& Level)
{
    if(Foot.X>=-16500. && Foot.X<=20200. && Foot.Y>=WeirLip(Foot.X)-85.){
        const double X=Foot.X;
        const double Limit=X< -7790.47?18143.:X<3803.?11857.+(X+7790.47)*.06893:X<15548.?12656.-(X-3803.)*.19357:10383.-(X-15548.)*.06397;
        if(Foot.Y<=Limit+85.){
            const double W=WeirLevel(X,Foot.Y);
            if(Foot.Z>W+(Wet?11.:1.5) || Foot.Z<W-155.)return false;
            Level=W;return true;
        }
    }
    if(Foot.Z>215. && Foot.Z<(Wet?270.:260.) && Bath(Foot,Wet?-3.:-16.)){Level=268.;return true;}
    double Best=1.e12;
    auto Reach=[&](const FVector* Path,int32 Count,double Width)
    {
        if(Path==Upper && Foot.X>=7100. && Foot.X<=24000. && Foot.Y<TychCut(Foot.X,4989.6453-.156636818*(Foot.X+237.14))+(Wet?15.:45.))return;
        for(int32 I=1;I<Count;++I){
            const FVector A=Path[I-1],D=Path[I]-A;
            const double U=((Foot.X-A.X)*D.X+(Foot.Y-A.Y)*D.Y)/D.SizeSquared2D();
            if((I==1 && U<0.) || (I==Count-1 && U>1.)) continue;
            const double Blend=FMath::Clamp(U,0.,1.);
            const FVector Q=A+D*Blend;
            const double Limit=(Path==Upper?FMath::Lerp(SectionWidth(A.Y,Width),SectionWidth(Path[I].Y,Width),Blend):Width)-(Wet?30.:82.);
            const double R=FVector::DistSquared2D(Q,Foot);
            if(R>=Limit*Limit || R>=Best) continue;
            const double Z=Q.Z+Lift(Foot.Y);
            // Ignore overpasses and raised embankments, allow the capsule's floor gap.
            if(Foot.Z>Z+(Wet?11.:1.5) || Foot.Z<Z-82.) continue;
            Best=R; Level=Z;
        }
    };
    Reach(Main,UE_ARRAY_COUNT(Main),MainWidth);
    Reach(Upper,UE_ARRAY_COUNT(Upper),UpperWidth);
    return Best<1.e12;
}
}

// Derived from region.bin cross sections in LV95-local centimetres. The trail is
// a playable interpretation, not an imported municipal trail or bench inventory.
inline const FVector AarePath[]={
    {-42200,24900,433},{-41700,23400,362},{-41200,22200,294},{-40700,20800,246},
    {-40100,19900,234},{-39100,18800,222},{-38200,18000,216},{-36700,16950,213},
    {-35000,15920,206},{-33300,15000,206},{-31500,13880,199},{-30000,12950,191},
    {-28700,12280,187},{-27400,11790,181},{-26400,11400,175},{-25400,11300,166},
    {-24100,11400,154},{-22300,11290,141},{-20500,11300,122},{-17700,11450,110}
};
inline const FVector Seats[]={
    {-2230,-2549,3408},{-400,-2714,3386},{541,-2799,3383},{2455,-2971,3386},
    {-2230,-1259,3374},{-1322,-1341,3372},{541,-1509,3363},{2455,-1681,3353},
    {-37600,17840,213},{-35200,16310,206},{-31400,14080,196},{-25000,11600,159},
    {-23300,11620,145},{-20900,11560,124},{-18600,11670,113},
    {-106524,-2031,4099},{-107028,-95,4037},{-107532,1840,3969},{-108036,3776,3907},
    {-105894,-1660,4074},{-106398,276,4021},{-106902,2211,3959},{-107406,4147,3911},
    {32850,141300,497.5},{42100,136000,500.5},{-85129,14460,4580},{-185180,-13498,4329},
    {-61266.89,-10320.36,4221},{-61120.36,-10333.11,4221},{-62009.01,-10303.61,4227},{-61896.39,-10209.01,4227},
    {-61866.89,-9520.36,4221},{-61879.64,-9666.89,4221},{-61733.11,-9679.64,4221},{-61720.36,-9533.11,4221},
    {60450,-2070,3267.6},
    {-143820.53,5737.30,2865.88},
    {-11252,33166,3081.4},{-12692,32544,3039.9},
    {-61150.99,-41043.79,3930},
    {-64307.85,-43321.96,3944},
    {-64166.08,-41532.19,3926},
    {-158385,50845,2449},
    {-158509,51132,2446},
    {-158630,51415,2445},
    {-159525,51425,2446},
    {-159477,51640,2444},
    {-159685,50778,2459},
    {-159761,50494,2466},
    {-159831,50212,2462},
    {-159207,49554,2472},
    {45253,-32927,366.45},
    {-38447,69410,2168.07},{-38134,68299,2172.24},
    {-123192,-46292,6169.48},{-123295,-46401,6167.47},{-123424,-46554,6167.0},
    {-144883.91,127179.38,4204},{-145612.87,126319.20,4204},
    // Tracks 3/4. Alternating sides, each 155 cm off the walkway centre.
    {-106602.19,-21799.22,4076.5},{-103076.69,-23889.25,4076.5},{-99414.66,-26017.04,4076.5},
    // Waiting areas on tracks 5/6 and 7/8. Face the open side of the platform.
    {-98829.21,-28937.38,4076.5},{-99343.91,-30791.41,4076.5},
    {-130277,46074,2334} // South-facing bench by the Monbijoupark fountain.
};
inline double SeatFacing(int Seat){
    constexpr double TreeYaw[]={130.02864,40.02864,-94.97136,-4.97136,130.02864,-139.97136,-49.97136,40.02864};
    constexpr double PlatformYaw[]={-110.77385,59.75532,-127.83,50.35511,50.47456};
    constexpr int ParkSeat=59+UE_ARRAY_COUNT(PlatformYaw);
    static_assert(ParkSeat+1==UE_ARRAY_COUNT(Seats));
    if(Seat==ParkSeat)return 90.;
    if(Seat>=59 && Seat<ParkSeat)return PlatformYaw[Seat-59];
    if(Seat==57 || Seat==58)return 135.1934;
    constexpr double LocalYaw39[]={130.1326,130.1326,130.1326,-158,-158,-158,-13,-13,-13,-13,-13,98,-130.01};
    if(Seat>=54 && Seat<=56)return -41.5;
    if(Seat==52 || Seat==53)return 15.739;
    if(Seat>=39 && Seat<52)return LocalYaw39[Seat-39];
    if(Seat==37 || Seat==38)return 118.351;
    if(Seat==36)return -87.28;
    if(Seat==35)return -165.96375653;
    if(Seat>=27 && Seat<35)return TreeYaw[Seat-27];
    if(Seat==26)return -114.29152;
    if(Seat==25)return 72.275;
    if(Seat==23)return -135.;
    if(Seat==24)return -80.;
    return Seat>=15?(Seat<19?14.596:-165.404):(Seat<4?84.857:-95.143);
}
inline int NearestSeat(const FVector& P)
{
    int Index=INDEX_NONE;
    double BestSquared=240.*240.;
    for(int I=0;I<int(UE_ARRAY_COUNT(Seats));++I){
        const double D=FVector::DistSquared2D(P,Seats[I]);
        if(D<BestSquared && FMath::Abs(P.Z-Seats[I].Z-92.)<60.) {BestSquared=D; Index=I;}
    }
    return Index;
}

// Best fit plane from 555 terrain samples in the paving footprint, LN02 cm.
inline double FederalDatum(double U,double D){return 4200.696+.00626694*U+.01013824*D;}
// Local coordinates in centimetres, lower and upper landing centre and measured platform Z.
// West concourse to the oblique east portals. First column is station distance.
// Subsequent columns follow islands 12/13, 9/10, 7/8, 5/6 and 3/4 in the Welle frame.
inline constexpr double West49[][3]={
    {5000,-2260,286},{6070,-2146,320},{7500,-2080,330},{9000,-2034,335},
    {11180,-2015,365},{13480,-2094,410},{14562,-2192,438},{16030,-2362,478},
    {16870,-2491,502},{17980,-2698,510},{19100,-2928,520},{20532,-3350,520},
    {22000,-3750,520},{24500,-4462,528},{27000,-5180,528},{29500,-5870,528},
    {32000,-6560,520},{33100,-6860,520}};
inline constexpr double ThroughRows[][6]={
    {6000,-5025,-2875,-1088,535,1852},
    {7400,-5010,-2960,-1290,300,1810},
    {8800,-5310,-3230,-1575,92,1680},
    {10000,-5610,-3475,-1810,-55,1570},
    {12000,-6180,-4050,-2310,-530,1160},
    {14000,-6940,-4740,-2920,-1070,635},
    {16000,-7760,-5540,-3700,-1830,-55},
    {18000,-8560,-6350,-4560,-2635,-875},
    {20000,-9400,-7210,-5450,-3530,-1700},
    {21000,-9870,-7700,-5940,-4050,-2185},
    {22000,-10405,-8285,-6520,-4625,-2755},
    {23000,-11020,-8885,-7210,-5340,-3410}};
struct FPerronCut { double Lower,Upper,Elevation; };
inline constexpr FPerronCut PerronCuts[]={
    {-9770,-9080,4054},{-11930,-11200,4073},{-14060,-13265,4073},
    {-15835,-15100,4073},{-17450,-16750,4072},{-19600,-18905,4074}};
struct FCell
{
    int64 Offset=0;
    FVector Centre=FVector::ZeroVector;
    TWeakObjectPtr<AActor> Owner;
    bool bCore=false,bLandmark=false,bStaticPreview=false,Planted=false,Detailed=false,WearPending=false;
};
#define SL_EIGER_PROFILE
#include "SLEigerPassage.inl"
#undef SL_EIGER_PROFILE
struct FGrid
{
    TArray<uint8> Bytes;
    TWeakObjectPtr<UWorld> WeakWorld;
    TWeakObjectPtr<UMaterialInterface> Materials[3];
    // Road sections may all be streamed out at the same time. The transient
    // shared wetness instance has no world outer and lives with this grid.
    TStrongObjectPtr<UMaterialInterface> CarriageFinish,MarkingFinish,FootwayFinish,SettsFinish,PaneFinish,FlatFinish;
    // The loaded sections own their materials. Let the weak cache expire with them.
    TWeakObjectPtr<UMaterialInterface> FacadeFinish[13];
    double NextDistantWorkAt=0.;
    // Timers for streaming and for committing visual layers can fire in either order.
    // After an expensive tile, postpone optional work, never the collision apron.
    uint64 LastWorkFrame=MAX_uint64;
    double NextOptionalAt=0.;
    // Physics and render work from the previous tile may only surface on
    // the following frame. Give a long frame a short recovery window, but
    // always allow progress on a machine running persistently below 30 Hz.
    double NextRecoveryAt=0.;
    void PaceVisuals(const UWorld* W,double Now){
        if(W && W->GetDeltaSeconds()>.034f && Now>=NextRecoveryAt){
            NextOptionalAt=FMath::Max(NextOptionalAt,Now+.040);
            NextRecoveryAt=Now+FMath::Max(.180,2.*W->GetDeltaSeconds());
        }
    }
    void EndTileWork(double Before,double After){
        LastWorkFrame=GFrameCounter;
        const double Cost=After-Before;
        if(Cost>=.008)NextOptionalAt=FMath::Max(NextOptionalAt,After+FMath::Clamp(2.*Cost,.035,.120));
    }
    TSharedPtr<FStreamableHandle> StreetWarmup;
    TArray<FCell> Cells;
    TArray<uint8> Cover;
    TMap<FIntPoint,TArray<FVector>> Crowns;
    // Survey coordinates across and along Hirschengraben, in centimetres.
    inline static const FVector Allee[]={
            {-500,160,686},{-510,1020,753},{-520,1930,839},{-510,2800,874},{-530,3720,832},{-555,4650,874},
            {-585,5510,864},{-510,6400,1214},{-595,7860,809},{-610,9170,890},{-625,10100,717},{-580,11130,846},
            {655,175,824},{590,1110,804},{495,2020,802},{550,2860,809},{535,3760,857},{490,4650,861},
            {450,5580,871},{455,6460,900},{540,7310,1315},{455,8340,856},{440,9200,871},{395,10110,854},{355,11080,870}};
    static FVector2D HirschUV(const FVector& P){
        const double X=P.X+105700.,Y=P.Y+3800.,Scale=1./FMath::Sqrt(118090000.);
        return FVector2D((-2800.*X+10500.*Y)*Scale,(-10500.*X-2800.*Y)*Scale);
    }
    static bool InAllee(double X,double Y){
        const double A=X+105550.,B=Y+4400.;
        const double Cross=(4*A+B)/FMath::Sqrt(17.),Length=(4*B-A)/FMath::Sqrt(17.);
        return FMath::Abs(Cross)<960. && Length>0. && Length<11500.;
    }
    void ReadCanopy(const FString& Dir)
    {
        if(!FApp::CanEverRender() || !FFileHelper::LoadFileToArray(Cover,*(Dir/TEXT("crowns.bin")))) return;
        int32 Num=0;
        if(Cover.Num()>=8) FMemory::Memcpy(&Num,Cover.GetData()+4,4);
        if(Num<1 || Num>120000 || Cover.Num()!=2250008+Num*5 || FMemory::Memcmp(Cover.GetData(),"SLC1",4)) {Cover.Reset();return;}
        for(int I=0;I<Num;++I)
        {
            const uint8* D=Cover.GetData()+2250008+5*I;
            const int X=(D[0]+256*D[1]-1000)*200, Y=(D[2]+256*D[3]-250)*200;
            // Place the tree behind the fountain; reject two secondary crown peaks over park benches.
            if((X==-89800 && Y==113800) || (X==-87600 && Y==119600)){
                const FVector Stem=X==-89800?FVector(-89614,113715,0):FVector(-87048,119348,0);
                Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(Stem.X/12600.),FMath::FloorToInt(Stem.Y/12600.))).Emplace(Stem.X,Stem.Y,D[4]*20.);
                continue;
            }
            if(X==45000 && Y==-33200){
                Crowns.FindOrAdd(FIntPoint(3,-3)).Emplace(45326,-33374,D[4]*20.);
                continue;
            }
            if((X==-159200 && Y==50800) || (X==-159600 && Y==50000))continue;
            if(FMath::Abs(X+24100)<1350 && Y>-300 && Y<13500 && D[4]>110) continue;
            // The two canopy peaks straddle the stair tower of the Bollwerk footbridge.
            if((X==-83800 && Y==-38200)||(X==-83200 && Y==-38000))continue;
            // Give three crown centres on the new trail clearance on the uphill side.
            if(InAllee(X,Y))continue;
            const bool InTrail=(X==-27400 && Y==11600)||(X==-32400 && Y==14400)||(X==-33400 && Y==15200);
            // The surveyed trunks would intersect the lift or overhang its steps.
            int PlotY=Y+(InTrail?500:0);
            if(X==55400 && Y==-6400)PlotY=-7170;
            if(X==57000 && Y==-6400)PlotY=-7050;
            if(X==56200 && Y==-5800)PlotY=-5470;
            // Move stems clear of the track and its footways before bucketing.
            if(Y>=21600 && Y<=24800 && X>=-170800 && X<=-148600){
                static const int Offset[][4]={{-170800,21800,-170773,22153},{-170200,21600,-170161,22105},
                    {-169000,21800,-168983,22015},{-154000,23200,-153981,23101},
                    {-150000,24200,-149665,23914},{-148600,24800,-148720,25437}};
                bool Moved=false;
                for(const auto& T:Offset)if(X==T[0] && Y==T[1]){
                    Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(T[2]/12600.),FMath::FloorToInt(T[3]/12600.))).Emplace(T[2],T[3],D[4]*20.);
                    Moved=true;break;
                }
                if(Moved)continue;
            }
            if(X==-175200 && Y==-16000){
                Crowns.FindOrAdd(FIntPoint(-14,-2)).Emplace(-174915,-17085,D[4]*20.);
                continue;
            }
            if(X>=-174000 && X<=-111600 && Y>=-17400 && Y<=-6900){
                const FVector Test(X,Y,0);
                FVector Stem=Test;
                double Best=790.*790.;
                for(int K=1;K<int(UE_ARRAY_COUNT(Laupen));++K){
                    const FVector P=FMath::ClosestPointOnSegment(Test,Laupen[K-1],Laupen[K]);
                    const double R=FVector::DistSquared2D(P,Test);
                    if(R>=Best)continue;
                    Best=R;
                    const FVector T=(Laupen[K]-Laupen[K-1]).GetSafeNormal2D();
                    Stem=P+(R>.01?(Test-P).GetSafeNormal2D():FVector(-T.Y,T.X,0))*((X==-157200 && Y==-10000)?-825.:825.);
                }
                if(Best<790.*790.){
                    Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(Stem.X/12600.),FMath::FloorToInt(Stem.Y/12600.))).Emplace(Stem.X,Stem.Y,D[4]*20.);
                    continue;
                }
            }
            if(X>=-61000 && X<=-57000 && Y<=-24000 && Y>=-39200){
                int PX=X,PY=Y;
                if(X==-61000&&Y==-24400){PX=-61580;PY=-24512;}
                if(X==-60200&&Y==-24000){PX=-60024;PY=-23975;}
                if(X==-60800&&Y==-25200){PX=-61325;PY=-25380;}
                if(X==-57000&&Y==-39200){PX=-56675;PY=-39005;}
                if(PX!=X){
                    Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(PX/12600.),FMath::FloorToInt(PY/12600.))).Emplace(PX,PY,D[4]*20.);
                    continue;
                }
            }
            // Retain surveyed trees along both streets. Slide encroaching trunks to the nearest pavement.
            auto AtPavement=[&](TConstArrayView<FVector> Street,double Margin,double Target){
                const FVector Test(X,Y,0);
                FVector Stem=Test;
                double Best=Margin*Margin;
                for(int K=1;K<Street.Num();++K){
                    const FVector P=FMath::ClosestPointOnSegment(Test,Street[K-1],Street[K]);
                    const double R=FVector::DistSquared2D(P,Test);
                    if(R>=Best)continue;
                    Best=R;
                    const FVector T=(Street[K]-Street[K-1]).GetSafeNormal2D();
                    Stem=P+(R>.01?(Test-P).GetSafeNormal2D():FVector(-T.Y,T.X,0))*Target;
                }
                if(Best>=Margin*Margin)return false;
                Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(Stem.X/12600.),FMath::FloorToInt(Stem.Y/12600.))).Emplace(Stem.X,Stem.Y,D[4]*20.);
                return true;
            };
            if(X>=-160000 && X<=-136000 && Y>=6900 && Y<=57120 && AtPavement(Belp,570.,626.))continue;
            if(X>=-171000 && X<=-160000 && Y>=8300 && Y<=56500 && AtPavement(Ziegler,620.,655.))continue;
            Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(X/12600.),FMath::FloorToInt(PlotY/12600.))).Emplace(X,PlotY,D[4]*20.);
        }
        // Crown local maxima from swissSURFACE3D less the terrain surface. Exclude the pavilion.
        for(FVector Q:Allee){
            const double East=-105550.+(4.*Q.X-Q.Y)/FMath::Sqrt(17.);
            const double South=-4400.+(Q.X+4.*Q.Y)/FMath::Sqrt(17.);
            Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(East/12600.),FMath::FloorToInt(South/12600.))).Emplace(East,South,Q.Z);
        }
        // Young street trees around Inselplatz and the two Monbijou stops. Keep established inventory
        // trees when the newer planting position is already covered by a surveyed stem.
        for(const FVector& P : {FVector(-121177,66617,940),FVector(-120884,69019,914),
                FVector(-115737,108385,935),FVector(-115276,110974,892),
                FVector(-115953,107174,575),FVector(-115627,109005,612),
                FVector(-186512,-12903,564),FVector(-185622,-13322,512),FVector(-184674,-13740,570),
                FVector(-183784,-14215,610),FVector(-182912,-14558,563),FVector(-178552,-15303,542),
                FVector(-177736,-15152,520),FVector(-176959,-14926,630),FVector(-176105,-14737,586)}){
            const int32 I=FMath::FloorToInt(P.X/12600.),J=FMath::FloorToInt(P.Y/12600.);
            bool Occupied=false;
            for(int A=I-1;A<=I+1 && !Occupied;++A)for(int B=J-1;B<=J+1 && !Occupied;++B)
                if(const auto* Trees=Crowns.Find(FIntPoint(A,B)))
                    for(const auto& Tree:*Trees)if(FVector::DistSquared2D(Tree,P)<230.*230.){Occupied=true;break;}
            if(!Occupied)Crowns.FindOrAdd(FIntPoint(I,J)).Add(P);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_CANOPY measured=%d cells=%d"),Num,Crowns.Num());
    }
    inline static constexpr const TCHAR* TreePaths[]={TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03"),
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_01.SM_NorwayMaple_Field_01"),
            TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Sapling_02.SM_NorwayMaple_Sapling_02"),
            TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01"),
            TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
            TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),
            TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_01.flower_04_01")};
    inline static constexpr const TCHAR* WearPaths[]={
        TEXT("/Game/dumpsters/Meshes/SM_papers.SM_papers"),
        TEXT("/Game/RestaurantScene/Materials/MI_DirtStrip.MI_DirtStrip"),
        TEXT("/Game/RestaurantScene/Materials/MI_Stains.MI_Stains")};
    // Keep the small, fixed palettes resident across unload/revisit. Trigger
    // this after the synchronous start ring and before enabling the timers.
    TSharedPtr<FStreamableHandle> DistrictWarmup;
    bool bDistrictStreaming=false;
    void WarmDistrict(){
        bDistrictStreaming=true;
        if(!FApp::CanEverRender() || !UAssetManager::IsInitialized())return;
        TArray<FSoftObjectPath> Paths;
        auto Include=[&](const TCHAR* Name){
            const FSoftObjectPath Path(Name);
            if(FPackageName::DoesPackageExist(Path.GetLongPackageName()))Paths.Add(Path);
        };
        for(const TCHAR* Path:WearPaths)Include(Path);
        if(!Crowns.IsEmpty())for(const TCHAR* Path:TreePaths)Include(Path);
        if(!Paths.IsEmpty())DistrictWarmup=UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Paths));
    }
    bool DistrictReady() const {
        return !DistrictWarmup || DistrictWarmup->HasLoadCompleted() || DistrictWarmup->WasCanceled();
    }
    template<class T> T* DistrictAsset(const TCHAR* Path) const {
        // A cancelled or unavailable preload must never force a synchronous
        // package load during movement. Only boot and static previews may load.
        if(bDistrictStreaming)return FindObject<T>(nullptr,Path);
        return LoadObject<T>(nullptr,Path,nullptr,LOAD_NoWarn | LOAD_Quiet);
    }
    // The immutable index owns the pending bit. Re-evaluate the closest
    // eligible decal pass on each sweep instead of draining a stale stack.
    int32 NextWear=INDEX_NONE;
    TArray<TWeakObjectPtr<UInstancedStaticMeshComponent>> DelayedGroves;
#include "SLDampfGarten.inl"
    void PlantCell(FCell& C,bool Slice=false)
    {
        C.Planted=true;
        auto* Actor=C.Owner.Get();
        if(!Actor || Crowns.IsEmpty()) return;
        auto* Mesh=Cast<UProceduralMeshComponent>(Actor->GetRootComponent());
        if(!Mesh || !Mesh->GetProcMeshSection(0)) return;
        const FVector O=Mesh->GetComponentLocation();
        const auto* Points=Crowns.Find(FIntPoint(FMath::RoundToInt32(O.X/12600.),FMath::RoundToInt32(O.Y/12600.)));
        if(!Points) return;
        constexpr int Species=11;
        TArray<FTransform> Beds[Species];
        UStaticMesh* Trees[Species]={};
        bool Missing[Species]={};
        int LowCount=0;
        const auto& Paths=TreePaths;
        static_assert(UE_ARRAY_COUNT(Paths)==Species);
        auto ResolveTree=[&](int Id){
            if(Trees[Id] || Missing[Id])return;
            Trees[Id]=DistrictAsset<UStaticMesh>(Paths[Id]);
            Missing[Id]=!Trees[Id];
        };
        FCollisionQueryParams Ray(NAME_None,true); Ray.bReturnFaceIndex=true;
        for(const FVector& Q:*Points)
        {
            // The survey gives canopy centres on a 2 m grid. Keep both mature trunks;
            // offset the small hazel behind the shared bench and clear the sight line.
            if(InRoad(FVector(Q.X,Q.Y,0.),40.))continue;
            // The small crown here falls on the paved cafe forecourt, outside the beds.
            if(Q.X==59000. && Q.Y== -16800.)continue; // Surveyed climbing spruce in the pit
            if(Q.X==2400. && Q.Y==-5600. && Q.Z<300.)continue;
            const bool BySeat=Q.X==-400. && Q.Y==-2800.;
            const bool OverSeat=(Q.X==200. && Q.Y==-2600.) || (Q.X==800. && Q.Y==-2800.);
            const bool InStair=Q.Y==-23800. && (Q.X==38400. || Q.X==39200.);
            const FVector Top(Q.X,Q.Y-(BySeat?205.:InStair?400.:0.),21200.);
            FHitResult H;
            if(!Mesh->LineTraceComponent(H,Top,Top-FVector(0,0,24600),Ray) || H.ImpactNormal.Z<.62 || H.FaceIndex>=Mesh->GetProcMeshSection(0)->ProcIndexBuffer.Num()/3) continue;
            const double Z=H.ImpactPoint.Z;
            // Ignore crowns intersecting the decks, retain the lower canopy in the Aare valley.
            if(Q.X>=-49800. && Q.X<=-49000. && FMath::Abs(Q.Y-21400.-.477612*(Q.X+49000.))<530.)continue;
            if(Q.X> -84580. && Q.X< -45520. && FMath::Abs(Q.Y-75476.+.0525*(Q.X+81930.))<1177.+.25*FMath::Min(Q.Z,2390.) && Z+FMath::Min(Q.Z,2390.)>1470.)continue;
            if(Q.Y>0 && Q.Y<25000 && FMath::Abs(Q.X+26140.-.183*Q.Y)<925. && FMath::Abs(Z+Q.Z-(3783.-.0225*Q.Y))<360.) continue;
            // The Matte is below the usual riverbank threshold. Retain only measured crowns clear of the channel.
            if((Q.X==-29800. && Q.Y==-32800.) || (Q.X==-29600. && Q.Y==-33600.) || (Q.X==-29000. && Q.Y==-35000.) ||
               (Q.X==-28400. && Q.Y==-37800.) || (Q.X==-25800. && Q.Y==-48200.))continue;
            if((Q.X==-113400. && Q.Y==-34800.) || (Q.X==-115000. && Q.Y==-36000.) ||
               (Q.X==-115400. && Q.Y==-34800.))continue;
            const bool MillShade=(Q.X==32200.&&Q.Y==-5200.)||(Q.X==30800.&&Q.Y==-4200.)||
                (Q.X==32800.&&Q.Y==-5000.)||(Q.X==31000.&&Q.Y==-3600.)||(Q.X==32000.&&Q.Y==-4600.);
            if((Z<70. && Q.Y<39000. && !MillShade) || (Z<149. && Q.Y>=39000. && Q.Y<117000.) || (Z<270. && Q.Y>=117000. && Q.X<14200.) || (Z<436. && Q.X>=14200. && Q.Y>117000.)) continue;
            if(Q.X>1050. && Q.X<2100. && Q.Y> -2460. && Q.Y< -1710.) continue;
            if(Q.X>39800 && Q.X<58800 && FMath::Abs(Q.Y+26000.-.10*Q.X)<1040.) continue;
            if(Q.X>46400 && Q.X<54800 && FMath::Abs(Q.Y+30200.+.187*(Q.X-46700.))<720.) continue;
            // Keep bridge and tram corridors clear of canopy detections on overhead structures.
            if(Q.X< -82000. && Q.X> -121000. && Q.Y< -6400. && Q.Y> -29400.){
                const double U=.971014*(Q.X+92110.)-.239022*(Q.Y+21346.);
                const double L=.239022*(Q.X+92110.)+.971014*(Q.Y+21346.);
                const double Side=.96345*(Q.X+115764.)-.26785*(Q.Y+21138.);
                const double Run=.26785*(Q.X+115764.)+.96345*(Q.Y+21138.);
                if((U>880. && U<5050. && L>4900. && L<13520.) ||
                   (U> -3200. && U<8000. && FMath::Abs(L+.0859652*U-11058.)<420.) ||
                   (Side> -720. && Side<3630. && Run> -6500. && Run<5200.)) continue;
            }
            if(Q.X<-98000. && Q.X>-128000.){
                const double U=.963460613*(Q.X+115764.)-.267850046*(Q.Y+21138.);
                const double D=.267850046*(Q.X+115764.)+.963460613*(Q.Y+21138.);
                if((U>2130. && U<3360. && D>-18700. && D<14200.) ||
                    (U>-5600. && U<6400. && D>-5870. && D<4450.))continue;
            }
            const bool Promenade=InAllee(Q.X,Q.Y);
            const int BaseType=Promenade || Q.Z>870.?0:Q.Z>440.?1:2;
            const int Mix=FMath::Abs(FMath::RoundToInt32(Q.X/200.)*37+FMath::RoundToInt32(Q.Y/200.)*73)%7;
            int K=BaseType+((!BySeat && !OverSeat && Mix<3)?3:0);
            // Avoid upscaling the 2.2 m maple sapling to a mature crown on the Wabern green.
            if(K==5 && Q.Z>=340. && Q.Y>155000. && !InRoad(Q,320.))K=1;
            if(!BySeat && !OverSeat && BaseType==0 && (Mix==2 || Mix==5 || (Promenade && Mix==1)))
                K=Promenade || Mix==5?7:6;
            // Young avenue trees at Wander need a clear stem over the cycle bypass.
            if(Q.X==-115953. && Q.Y==107174.)K=3;
            if(Q.X==-115627. && Q.Y==109005.)K=0;
            ResolveTree(K);
            if(!Trees[K] && K>=3){K=BaseType; ResolveTree(K);}
            if(!Trees[K]) continue;
            const auto Box=Trees[K]->GetBoundingBox();
            const double Scale=FMath::Min(Q.Z,2390.)/FMath::Max(1.,Box.Max.Z-Box.Min.Z);
            FRandomStream RNG(FMath::RoundToInt32(Q.X*71.+Q.Y*223.));
            const double Width=Scale*(Promenade?FMath::Min(.89,780./Q.Z):RNG.FRandRange(.76f,1.05f)*(BySeat?.68:OverSeat?.62:1.));
            Beds[K].Emplace(FRotator(0.,RNG.FRand()*360.,0.),H.ImpactPoint-O-FVector(0,0,Box.Min.Z*Scale+11.),FVector(Width,Width,Scale));
            // Keep short tufts tight to trunks, on the survey mesh, never in the aisle.
            if(Promenade && H.FaceIndex>=0 && Mix!=0 && Mix!=4){
                if(!Trees[9] && !Missing[9]){
                    Trees[9]=FindObject<UStaticMesh>(nullptr,Paths[9]);
                    Missing[9]=!Trees[9];
                }
                if(Trees[9]){
                    const auto Turf=Trees[9]->GetBoundingBox();
                    const FVector Span=Turf.GetSize();
                    const int Tufts=1+Mix%3;
                    for(int N=0;N<Tufts;++N){
                        const double Angle=RNG.FRand()*2.*PI;
                        const FVector Probe=Top+FVector(FMath::Cos(Angle),FMath::Sin(Angle),0.)*RNG.FRandRange(29.f,51.f);
                        const FVector2D HG=HirschUV(Probe);
                        if(HG.Y< -704. || HG.Y>612. || FMath::Abs(HG.Y)<383. || HG.X< -463. ||
                           HG.X>11090. || InRoad(Probe,65.))continue;
                        bool AtSeat=false;
                        for(int I=15;I<23;++I)if(FVector::DistSquared2D(Probe,Seats[I])<125.*125.){AtSeat=true;break;}
                        if(AtSeat)continue;
                        FHitResult RootHit;
                        if(!Mesh->LineTraceComponent(RootHit,Probe,Probe-FVector(0,0,24600),Ray) || RootHit.FaceIndex<0 ||
                            RootHit.FaceIndex>=Mesh->GetProcMeshSection(0)->ProcIndexBuffer.Num()/3 ||
                            RootHit.ImpactNormal.Z<.94 || FMath::Abs(RootHit.ImpactPoint.Z-Z)>13.)continue;
                        const double Size=FMath::Min(RNG.FRandRange(6.f,13.f)/FMath::Max(Span.Z,1.),
                            31./FMath::Max3(1.,Span.X,Span.Y));
                        const FQuat Tilt=FQuat::FindBetweenNormals(FVector::UpVector,RootHit.ImpactNormal);
                        const FQuat Spin(FVector::UpVector,Angle);
                        Beds[9].Emplace(Tilt*Spin,RootHit.ImpactPoint-O-RootHit.ImpactNormal*(Turf.Min.Z*Size+.65),FVector(Size));
                    }
                }
            }
            // Seed small clearings around a subset of tall crowns, using the same 2 m cover raster.
            if(Promenade || Q.Y<=0. || Q.Z<=870. || Mix%3 || LowCount>=60 || Cover.Num()<2250008)continue;
            const auto Distance=[](const auto& Line,const FVector& Test,double& Level){
                double Best=1.e12;
                for(int I=1;I<int(UE_ARRAY_COUNT(Line));++I){
                    const FVector D=Line[I]-Line[I-1];
                    const double U=FMath::Clamp(((Test.X-Line[I-1].X)*D.X+(Test.Y-Line[I-1].Y)*D.Y)/D.SizeSquared2D(),0.,1.);
                    const FVector Near=Line[I-1]+D*U;
                    const double Dist=FVector::DistSquared2D(Near,Test);
                    if(Dist<Best){Best=Dist;Level=Near.Z;}
                }
                return FMath::Sqrt(Best);
            };
            double Level=0.;
            const double FromRiver=Distance(Aare::Upper,Q,Level);
            if(FromRiver<2650. || FromRiver>5200.) continue;
            const int Amount=RNG.RandRange(3,6);
            const double Phase=RNG.FRand()*2.*PI;
            for(int I=0;I<Amount && LowCount<60;++I){
                const double Angle=Phase+I*1.29+RNG.FRand()*.65,Radius=RNG.FRandRange(95.f,280.f);
                const FVector Probe=Top+FVector(FMath::Cos(Angle),FMath::Sin(Angle),0.)*Radius;
                const int GX=FMath::RoundToInt32(Probe.X/200.)+1000,GY=FMath::RoundToInt32(Probe.Y/200.)+250;
                if(GX<=0 || GY<=0 || GX>=1499 || GY>=1499)continue;
                const int Cell=8+GX+1500*GY;
                if(Cover[Cell]<86)continue;
                int Close=0;
                for(int Delta:{-1500,-1,1,1500})if(Cover[Cell+Delta]>85)++Close;
                if(Close<2 || (Probe.X> -40000. && Probe.X< -35000. && Probe.Y>16000. && Probe.Y<20000.))continue;
                double Ignore=0.;
                if(Distance(AarePath,Probe,Ignore)<360. || InRoad(FVector(Probe.X,Probe.Y,0.),115.))continue;
                const double BankDist=Distance(Aare::Upper,Probe,Level);
                if(BankDist<2970. || BankDist>4900.)continue;
                FHitResult Hit;
                if(!Mesh->LineTraceComponent(Hit,Probe,Probe-FVector(0,0,24600),Ray) || Hit.FaceIndex<0 ||
                    Hit.FaceIndex>=Mesh->GetProcMeshSection(0)->ProcIndexBuffer.Num()/3 || Hit.ImpactNormal.Z<.85 ||
                    Hit.ImpactPoint.Z<Level+Aare::Lift(Probe.Y)+45. || NearestSeat(Hit.ImpactPoint+FVector(0,0,92))!=INDEX_NONE)continue;
                const int Type=I==0 && Mix==0?2:I==1 && Mix==3?10:8+((I+Mix)%2);
                ResolveTree(Type);
                if(!Trees[Type])continue;
                const double Size=RNG.FRandRange(.68f,1.21f)*(Type==2?.45:1.);
                const double Sink=Trees[Type]->GetBoundingBox().Min.Z*Size+4.;
                const FQuat Spin(FVector::UpVector,Angle);
                const FQuat Tilt=Type==2?FQuat::Identity:FQuat::FindBetweenNormals(FVector::UpVector,Hit.ImpactNormal);
                Beds[Type].Emplace(Tilt*Spin,Hit.ImpactPoint-O-FVector(0,0,Sink),FVector(Size));
                ++LowCount;
            }
        }
        DZGartenWiese(Mesh,O,Trees,Beds,Paths);
        // Reuse the existing local foliage batch. Anchor roots at the surface of the four planters.
        if((O.X== -63000. || O.X== -75600.) && O.Y== -50400.){
            static const FVector Pots[]={{-61297.5,-41288.9,3987},{-62970.7,-42445.8,3997},
                                         {-65263.7,-41254.2,3980},{-61663.1,-39924.3,3983}};
            for(int I=0;I<4;++I)for(int J=0;J<4;++J){
                if(Pots[I].X<O.X || Pots[I].X>=O.X+12600.)continue;
                const int Type=J==3?10:8;
                ResolveTree(Type);
                if(!Trees[Type])continue;
                const auto Bounds=Trees[Type]->GetBoundingBox();
                const FVector Size=Bounds.GetSize();
                const double Radius=J==3?0.:24.,Angle=I*1.47+J*2.094;
                const double S=FMath::Min(59./FMath::Max(1.,FMath::Max(Size.X,Size.Y)),83./FMath::Max(1.,Size.Z));
                const FQuat Twist(FVector::UpVector,Angle);
                FVector Pivot=Bounds.GetCenter();Pivot.Z=Bounds.Min.Z;
                const FVector Foot=Pots[I]+FVector(FMath::Cos(Angle)*Radius,FMath::Sin(Angle)*Radius,-3.);
                Beds[Type].Emplace(Twist,Foot-O-Twist.RotateVector(Pivot*S),FVector(S));
            }
        }
        for(int K=0;K<Species;++K) if(Trees[K] && Beds[K].Num())
        {
            auto* Cluster=NewObject<UInstancedStaticMeshComponent>(Actor);
            Actor->AddInstanceComponent(Cluster); Cluster->SetupAttachment(Mesh);
            Cluster->SetStaticMesh(Trees[K]); Cluster->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Cluster->SetCanEverAffectNavigation(false); Cluster->SetCastShadow(K<8 && K%3!=2);
            // Keep the near canopy animated. Distant leaf motion costs several passes on Metal.
            Cluster->SetWorldPositionOffsetDisableDistance(K>=8?1850:K%3==2?3500:7800);
            if(K>=8)Cluster->SetCullDistances(2400,3800);
            else if((K==6 || K==7) && O.Y>=126000.)Cluster->SetCullDistances(12900,16400);
            else Cluster->SetCullDistances(K>=6 || K%3==0?17600:K%3==1?9400:5100,K>=6 || K%3==0?21700:K%3==1?12400:7350);
#if PLATFORM_MAC
            // SimpleWind has extremely dense near LODs on Metal. Keep normal
            // distance selection beyond this floor, including the far impostors.
            const bool Tall=K==0 || K==3 || K==6 || K==7;
            if(Tall || K==1 || K==4){
                const bool Dense=Beds[0].Num()+Beds[3].Num()+Beds[6].Num()+Beds[7].Num()>=32;
                Cluster->bOverrideMinLOD=true;
                Cluster->MinLOD=(K==4 || (Dense && K>=6))?4:(K==1 && !Dense)?2:3;
                if(Dense){
                    Cluster->SetWorldPositionOffsetDisableDistance(Tall?5100:3500);
                    if(Tall && O.Y<126000.)Cluster->SetCullDistances(15500,18900);
                    if(Tall && O.Y>=126000.)Cluster->SetCullDistances(12900,16400);
                }
            }
#endif
            if(K>=6)UE_LOG(LogTemp,Display,TEXT("SL_GROVE mesh=%s count=%d"),*Trees[K]->GetName(),Beds[K].Num());
            Cluster->AddInstances(Beds[K],false,false,false);
            if(Slice) DelayedGroves.Emplace(Cluster);
            else Cluster->RegisterComponent();
        }
        if(C.bCore || FMath::Abs(O.Y-151200)<10.) UE_LOG(LogTemp,Display,TEXT("SL_WOOD x=%.0f y=%.0f trees=%d low=%d new=%d"),O.X,O.Y,Beds[0].Num()+Beds[3].Num(),Beds[1].Num()+Beds[2].Num()+Beds[4].Num()+Beds[5].Num(),Beds[3].Num()+Beds[4].Num()+Beds[5].Num());
    }
    // Derive joinery from the measured wall in each cell. No additional collision shapes.
    struct FInk {
        TArray<FVector> Points;
        TArray<int32> Triangles;
        TArray<FVector2D> Crossfall,StrokeEnds;
        TArray<int32> BlueStarts; // First and past-last vertex of each blue parking stroke.
    };
    using FInkSlots=FInk[13];
    using FPanelSlots=FProcMeshSection[13];
    struct FDecor{
        FPanelSlots Panels;
        FInkSlots Marks;
        int32 Cursor=0, X=0, Y=0;
        bool Street=false;
    };
    // One bounded job per world. Workers retain only snapshots, never a world, actor or grid.
    TSharedPtr<FDecor,ESPMode::ThreadSafe> Decor;
    UE::Tasks::FTask DecorTask;
    TWeakObjectPtr<UProceduralMeshComponent> DecorBase,DecorLayer;
    // A travel apron can span four tiles. Keep the original ground triangles
    // (before plaza extraction) for the visual pass. A live owner queues once.
    struct FRoadWork {
        TWeakObjectPtr<UProceduralMeshComponent> Base;
        TArray<FVector> Points;
        TArray<int32> Indices;
        int32 X=0,Y=0;
        double Distance2=0.;
    };
    TArray<FRoadWork> RoadQueue;
    bool RoadReady() const {
        return !RoadQueue.IsEmpty() && RoadQueue[0].Distance2<=FMath::Square(75000.);
    }
    void PrioritiseRoads(TConstArrayView<FVector> Players){
        // Keep live snapshots for a quick return. Beyond the eviction radius
        // they never delay a new street or prevent the terrain pass advancing.
        RoadQueue.RemoveAll([](const FRoadWork& Job){
            auto* Base=Job.Base.Get();
            return !Base || !Base->IsRegistered() || !IsValid(Base->GetOwner());
        });
        for(auto& Job:RoadQueue){
            Job.Distance2=1.e18;
            const FVector Centre(Job.X+6300.,Job.Y+6300.,0.);
            for(const FVector& P:Players)Job.Distance2=FMath::Min(Job.Distance2,FVector::DistSquared2D(P,Centre));
        }
        if(RoadQueue.Num()>1)RoadQueue.StableSort([](const FRoadWork& A,const FRoadWork& B){return A.Distance2<B.Distance2;});
    }
    void QueueRoad(UProceduralMeshComponent* Base,TArray<FVector>& Points,
                   TArray<int32>& Indices,int32 X,int32 Y){
        const bool First=!RoadReady();
        auto& Pending=RoadQueue.AddDefaulted_GetRef();
        Pending.Base=Base; Pending.Points=MoveTemp(Points); Pending.Indices=MoveTemp(Indices);
        Pending.X=X; Pending.Y=Y;
        if(First && RoadQueue.Num()>1)RoadQueue.Swap(0,RoadQueue.Num()-1);
    }
    // A cell may be evicted before the worker starts. Keep the exact data
    // read by ShapePanels, without retaining the mesh, tangents or four UVs.
    struct FPanelSnapshot {
        TArray<double> Heights;
        TArray<FVector> Walls,RoofFaces;
        TArray<uint32> WallIndices;
        FPanelSnapshot(const FProcMeshSection& Ground,const FProcMeshSection& Wall,const FProcMeshSection* Roof){
            const int32 Count=Ground.ProcVertexBuffer.Num()>=4096?4096:22*22;
            if(Ground.ProcVertexBuffer.Num()<Count)return;
            Heights.Reserve(Count);
            for(int32 I=0;I<Count;++I)Heights.Add(Ground.ProcVertexBuffer[I].Position.Z);
            // Corners needs even the vertices removed from the wall index list.
            Walls.Reserve(Wall.ProcVertexBuffer.Num());
            for(const auto& V:Wall.ProcVertexBuffer)Walls.Add(V.Position);
            WallIndices=Wall.ProcIndexBuffer;
            // Roof details only inspect the remaining triangles in winding order.
            if(Roof){
                RoofFaces.Reserve(Roof->ProcIndexBuffer.Num());
                for(uint32 I:Roof->ProcIndexBuffer)RoofFaces.Add(Roof->ProcVertexBuffer[I].Position);
            }
        }
    };
    static void ShapePanels(FPanelSlots& Panels,const FVector& Origin,const FProcMeshSection* Ground,
                            const FProcMeshSection* Wall,const FProcMeshSection* Roof,const FPanelSnapshot* Snapshot=nullptr)
    {
        // The immediate preview path reads the registered sections in place.
        const int32 Samples=Snapshot?Snapshot->Heights.Num():Ground->ProcVertexBuffer.Num();
        const int32 Step=Samples>=4096?200:600;
        const int32 Side=12600/Step+1;
        if(Samples<Side*Side)return;
        auto Grade=[&](const FVector& P){
            const int32 X=FMath::Clamp(FMath::RoundToInt32(P.X/Step),0,Side-1);
            const int32 Y=FMath::Clamp(FMath::RoundToInt32(P.Y/Step),0,Side-1);
            return Snapshot?Snapshot->Heights[X+Y*Side]:Ground->ProcVertexBuffer[X+Y*Side].Position.Z;
        };
        // Spend a fixed quad budget on street fronts before filling the back courts.
        constexpr int32 Budget=10400,OrnamentLimit=1750;
        int32 Ornament=0;
        int32 Total=0;
        TSet<FIntVector> Done;
        auto Quad=[&](int Id,FVector Q0,FVector Q1,FVector Q2,FVector Q3){
            auto& R=Panels[Id];const uint32 H=uint32(R.ProcVertexBuffer.Num());
            const FVector Axis=(Q1-Q0).GetSafeNormal(),Normal=((Q3-Q0)^Axis).GetSafeNormal();
            if(Normal.IsNearlyZero())return;
            const FVector Across=Normal^Axis;
            const bool Glazed=(Id==0 || Id==4) && FMath::Abs(Normal.Z)<.04;
            int CornerId=0;
            const FVector2D Opening=Glazed?FVector2D(FVector::Dist(Q0,Q1)*.01,FVector::Dist(Q0,Q3)*.01):FVector2D::ZeroVector;
            for(const FVector& Corner:{Q0,Q1,Q2,Q3}){
                auto& Vertex=R.ProcVertexBuffer.AddDefaulted_GetRef();
                Vertex.Position=Corner; Vertex.Normal=Normal;
                Vertex.Tangent=FProcMeshTangent(Axis,false);
                Vertex.UV0=FVector2D(.01*(Corner|Axis),.01*(Corner|Across));
                if(Glazed){
                    Vertex.UV1=FVector2D(CornerId==1 || CornerId==2?1.:0.,CornerId>=2?1.:0.);
                    Vertex.UV2=FVector2D(Axis.X,Axis.Y);
                    Vertex.UV3=Opening;
                    Vertex.Color=FColor(123,0,Id==4?255:0,255);
                    ++CornerId;
                }
                R.SectionLocalBox+=Corner;
            }
            R.ProcIndexBuffer.Append({H,H+1,H+2,H,H+2,H+3});++Total;
        };
        // Fit small roof details inside a single measured triangle. The projected incircle
        // bounds the entire flashing, including the back of each pitched dormer.
        const int32 RoofCount=Snapshot?Snapshot->RoofFaces.Num():Roof?Roof->ProcIndexBuffer.Num():0;
        if(RoofCount>=3){
            struct FRidgeSite { FVector Centre,N; double Radius; uint32 Seed; };
            TArray<FRidgeSite,TInlineAllocator<64>> Candidates;
            for(int Index=0;Index+2<RoofCount;Index+=3){
                auto Vtx=[&](int I){return Snapshot?Snapshot->RoofFaces[Index+I]:
                    Roof->ProcVertexBuffer[Roof->ProcIndexBuffer[Index+I]].Position;};
                const FVector A=Vtx(0),B=Vtx(1),C=Vtx(2);
                const FVector Area=(C-A)^(B-A);
                if(Area.Z<97000.)continue;
                const FVector N=Area.GetSafeNormal();
                if(N.Z<.63 || N.Z>.976)continue;
                const double WA=FVector::Dist2D(B,C),WB=FVector::Dist2D(A,C),WC=FVector::Dist2D(A,B);
                const double Perimeter=WA+WB+WC,Radius=Area.Z/Perimeter;
                if(Radius<94. || Perimeter>8900.)continue;
                const FVector Centre=(A*WA+B*WB+C*WC)/Perimeter,WorldP=Centre+Origin;
                // Do not dress rail sheds, the Federal Palace, the cathedral, museum turrets
                // or steep faces below street level. Those have their own architectural pass.
                if(Centre.X<180 || Centre.Y<180 || Centre.X>12420 || Centre.Y>12420 ||
                    Centre.Z<Grade(Centre)+620. || Centre.Z>Grade(Centre)+2820. ||
                    (WorldP.X> -56560. && WorldP.X< -52760. && WorldP.Y> -42650. && WorldP.Y< -40100.) ||
                    (WorldP.X> -116710. && WorldP.X< -114200. && WorldP.Y> -7050. && WorldP.Y< -5940.) ||
                    (WorldP.X> -127000. && WorldP.X< -80300. && WorldP.Y> -47500. && WorldP.Y< -11700.) ||
                    (WorldP.X> -70400. && WorldP.X< -43900. && WorldP.Y> -6800. && WorldP.Y<7000.) ||
                    (WorldP.X> -8400. && WorldP.X<6400. && WorldP.Y> -14200. && WorldP.Y< -2000.) ||
                    (WorldP.X> -24600. && WorldP.X< -15500. && WorldP.Y>37200. && WorldP.Y<50700.))continue;
                const uint32 Seed=uint32(FMath::RoundToInt32(WorldP.X))*73856093u ^ uint32(FMath::RoundToInt32(WorldP.Y))*19349663u;
                if(WorldP.X>43310. && WorldP.X<45400. && FMath::Abs(WorldP.Y+42137.-.37465*(WorldP.X-43486.))<580.)continue;
                Candidates.Add({Centre,N,Radius,Seed});
            }
            Candidates.Sort([](const FRidgeSite& A,const FRidgeSite& B){return A.Radius==B.Radius?A.Seed<B.Seed:A.Radius>B.Radius;});
            TArray<FVector,TInlineAllocator<12>> Seen;
            for(const FRidgeSite& Site:Candidates){
                if(Seen.Num()>=12 || Total+21>=Budget)break;
                const FVector M=Site.Centre,Global=M+Origin;
                if(Seen.ContainsByPredicate([&](const FVector& A){return FVector::DistSquared2D(A,M)<760.*760.;}))continue;
                Seen.Add(M);
                const FVector Up=FVector::UpVector,Down=Site.N.GetSafeNormal2D(),Axis(Down.Y,-Down.X,0);
                const double Pitch=Site.N.Size2D()/Site.N.Z;
                auto At=[&](double X,double Y,double Z){return M+Axis*X+Down*Y+Up*Z;};
                auto On=[&](double X,double Y,double H){return At(X,Y,H-Y*Pitch);};
                auto Tile=[&](int Id,double L,double R,double A,double B,double H){
                    Quad(Id,On(L,B,H),On(R,B,H),On(R,A,H),On(L,A,H));
                };
                const bool Old=Global.X> -76600. && Global.X<49400. && Global.Y> -32600. && Global.Y< -2700.;
                if(Site.Radius>=129. && Pitch>=.59 && (Old?Site.Seed%3!=0:Site.Seed%6==0)){
                    const double Front=76.,Top=58.*Pitch,Bottom=-Front*Pitch,Ridge=Top+34.;
                    auto Frontage=[&](int Id,double W,double D,double Z,double H){
                        Quad(Id,At(-W,D,Z),At(W,D,Z),At(W,D,H),At(-W,D,H));
                    };
                    Frontage(1,54,Front,Bottom-2.,Top);
                    Frontage(4,41,Front+2,Bottom+9,Top-6);
                    Frontage(1,2,Front+4,Bottom+8,Top-5);
                    Frontage(1,43,Front+4,Top-24,Top-20);
                    Frontage(8,58,Front+5,Bottom,Bottom+7);
                    Quad(1,At(-54,Front,Top),At(54,Front,Top),At(2,Front,Ridge),At(-2,Front,Ridge));
                    for(double S:{-1.,1.}){
                        const double X=S*54.;
                        const FVector A=At(X,Front,Bottom-1),B=At(X,Front,Top),C=At(X,-58,Top);
                        if(S>0.)Quad(7,A,C-Up*2.,C,B); else Quad(7,A,B,C,C-Up*2.);
                        const FVector E=At(S*61,Front+6,Top),F=At(S*61,-58,Top);
                        const FVector H=At(0,Front+6,Ridge),J=At(0,-Ridge/Pitch,Ridge);
                        if(S>0.)Quad(8,H,E,F,J);else Quad(8,E,H,J,F);
                    }
                }else if(Site.Seed%3==0){
                    // Continuous flashed base follows the pitch. Chimney cap stays level.
                    const double H=110.+Site.Seed%64;
                    Tile(8,-54,54,-44,44,3);
                    auto BoxCourse=[&](int Id,double X,double Y,double Top,double Z,bool Follow){
                        auto Base=[&](double A,double B){return Follow?On(A,B,-3):At(A,B,Z);};
                        const FVector Q[]={At(-X,Y,Top),At(X,Y,Top),At(X,-Y,Top),At(-X,-Y,Top)};
                        const FVector B[]={Base(-X,Y),Base(X,Y),Base(X,-Y),Base(-X,-Y)};
                        for(int I=0;I<4;++I)Quad(Id,B[I],B[(I+1)%4],Q[(I+1)%4],Q[I]);
                        Quad(Id,Q[0],Q[1],Q[2],Q[3]);
                    };
                    BoxCourse(Site.Seed%2?11:1,37,29,H,0,true);
                    BoxCourse(3,42,34,H+9,H-4,false);
                    BoxCourse(5,27,19,H+25,H+9,false);
                    BoxCourse(6,35,25,H+31,H+25,false);
                }else{
                    Tile(Site.Seed%2?8:6,-51,51,-67,67,3);
                    Tile(4,-43,43,-58,58,5);
                    Tile(3,-43,43,-2,2,7);
                    Tile(6,-2,2,-59,59,7.5);
                }
            }
        }
        // Core cells use the roof details above but have hand-built facades.
        // Do not build an eaves index for walls that no pass will visit.
        const bool Core=FMath::Abs(Origin.X+6300.)<25200. && FMath::Abs(Origin.Y+6300.)<25200.;
        if(Core)return;
        const auto& WallIndices=Snapshot?Snapshot->WallIndices:Wall->ProcIndexBuffer;
        if(WallIndices.IsEmpty())return;
        const int32 WallCount=Snapshot?Snapshot->Walls.Num():Wall->ProcVertexBuffer.Num();
        auto WallPoint=[&](int32 I)->const FVector& {
            return Snapshot?Snapshot->Walls[I]:Wall->ProcVertexBuffer[I].Position;
        };
        auto Key=[](const FVector& P){return FIntPoint(FMath::RoundToInt32(P.X),FMath::RoundToInt32(P.Y));};
        TMap<FIntPoint,double> Corners;
        Corners.Reserve(WallCount/6);
        for(int32 I=0;I<WallCount;++I){
            const FVector& V=WallPoint(I);
            double& TopZ=Corners.FindOrAdd(Key(V),V.Z);
            TopZ=FMath::Max(TopZ,V.Z);
        }
        const FVector Plazas[]={{-89000,-13400,0},{-106500,-1050,0},{-57300,-6100,0},{39800,-22200,0},{-20700,205000,0},{-37000,-10300,0}};
        // Only omit visual trim on walls covered from sill to eaves by a complete opposing face.
        // Match both triangles by their shared 3D diagonal. Preserve all ambiguous cases.
        using FPartyKey=TPair<FVector2D,FVector2D>;
        struct FPartyWall { FVector Low=FVector::ZeroVector,High=FVector::ZeroVector; double Foot=0,Top=0; int Mask=0; };
        TMap<FPartyKey,FPartyWall> Party;
        {
            const auto& Ix=WallIndices;
            Party.Reserve(Ix.Num()/6);
            for(int K=0;K+2<Ix.Num();K+=3){
                auto Pt=[&](int J){return WallPoint(Ix[K+J%3]);};
                for(int J=0;J<3;++J){
                    const FVector A=Pt(J),B=Pt(J+1),D=Pt(J+2);
                    const FVector2D L(A.X,A.Y),R(B.X,B.Y),Q(D.X,D.Y);
                    if((Q!=L && Q!=R) || L==R)continue;
                    const double Dist=FVector::DistSquared2D(A,B);
                    if(Dist<188.*188. || Dist>7350.*7350.)continue;
                    const bool Bottom=D.Z>=FMath::Max(A.Z,B.Z)+65.;
                    if(!Bottom && D.Z>FMath::Min(A.Z,B.Z)-65.)continue;
                    const FVector E=Q==L?B:A,Low=Bottom?E:D,High=Bottom?D:E;
                    auto& H=Party.FindOrAdd(Bottom?FPartyKey(R,L):FPartyKey(L,R));
                    const int Bit=Bottom?1:2;
                    if((H.Mask&Bit) || (H.Mask && (H.Low!=Low || H.High!=High)))H.Mask=4;
                    H.Mask|=Bit; H.Low=Low; H.High=High;
                    if(Bottom)H.Foot=FMath::Max(A.Z,B.Z);else H.Top=FMath::Min(A.Z,B.Z);
                    break;
                }
            }
        }
        // Classify each bottom edge once. Keep just its two source indices
        // and trim flags in survey order, so duplicate suppression and both
        // detail budgets still run street first, then long and short courts.
        if(Total>=Budget)return;
        struct FPanelEdge { uint32 Start,End; bool Rail,Allee,Market; };
        TArray<FPanelEdge> Edges[3];
        for(int K=0;K+2<WallIndices.Num();K+=3){
            // A valid tip is at least 65 cm above both endpoints, hence
            // unique. Select its opposite edge in the original winding.
            const uint32* Tri=WallIndices.GetData()+K;
            const double Z[]={WallPoint(Tri[0]).Z,WallPoint(Tri[1]).Z,WallPoint(Tri[2]).Z};
            const int Tip=Z[0]>=Z[1] && Z[0]>=Z[2]?0:Z[1]>=Z[2]?1:2;
            const int J=(Tip+1)%3,L=(Tip+2)%3;
            const double Foot=FMath::Max(Z[J],Z[L]);
            if(FMath::Abs(Z[J]-Z[L])>12. || Z[Tip]<Foot+65.)continue;
            const FVector& A=WallPoint(Tri[J]);
            const FVector& B=WallPoint(Tri[L]);
            const double Len=FVector::Dist2D(A,B);
            if(Len<188. || Len>7350.)continue;
            const FVector T=(B-A).GetSafeNormal2D(),N(-T.Y,T.X,0.),Mid=(A+B)*.5,Site=Mid+Origin;
#define SL_QUARTIER_TRIM
#include "SLQuartiere.inl"
#include "SLGurtenbahn.inl"
#include "SLWerdt.inl"
#include "SLEigerNord.inl"
#include "SLSulgenbach.inl"
#include "SLSchanzentreppe.inl"
#include "SLPeleMele.inl"
#include "SLDampfNord.inl"
#include "SLBuchhandlung.inl"
#include "SLInselExit.inl"
#include "SLHaslerMarkt.inl"
#include "SLTramMuseum.inl"
#include "SLMatteGasse.inl"
#include "SLPassageLokal.inl"
#include "SLSuedOrtskern.inl"
#include "SLKinoRex.inl"
#include "SLGymKirchenfeld.inl"
#include "SLBrunngasse.inl"
#include "SLMatteTurnhalle.inl"
#include "SLFalkenplatz.inl"
#include "SLSpital34.inl"
#include "SLMatteSchule.inl"
#include "SLSitemWest.inl"
#include "SLKraftwerkMatte.inl"
#include "SLSchifflaube.inl"
#include "SLLandoltBlock.inl"
#include "SLKloesterli.inl"
#include "SLBundesarchiv.inl"
#include "SLZaehringer.inl"
#include "SLKaffeehalle.inl"
#include "SLCafeWander.inl"
#include "SLLaeuferbrunnen.inl"
#include "SLBahnhoefli.inl"
#include "SLGrandPalais.inl"
#undef SL_QUARTIER_TRIM
            if(Foot==3792. && Site.Y>=-1973. && Site.Y<=-1960. && Site.X> -41032. && Site.X< -37103.)continue;
            if(Foot==3414. || Foot==3260. || Foot==3026. || Foot==3069. || Foot==3006.){
                const double Xd=Site.X+93147.,Yd=Site.Y-14802.;
                const double U1=-.6206032*Xd-.7841248*Yd,D1=.7841248*Xd-.6206032*Yd;
                if(U1> -1280. && U1<1745. && D1> -30. && D1<120.)continue;
            }
            if(FMath::Abs(Site.X+158949.5)<1. && FMath::Abs(Site.Y-48284.)<1.)continue;
            if(Foot==3829. && Site.X> -95520. && Site.X< -93200. && Site.Y> -13370. && Site.Y< -12790. &&
               FMath::Abs(.2372165*(Site.X+94510.)+.9714568*(Site.Y+11635.)+1400.)<61.)continue;
            if(Foot==4177. && Site.X> -148960. && Site.X< -145000. && Site.Y> -33780. && Site.Y< -32500. &&
               (N.Y>.95 || N.X<-.95))continue;
            if((Foot==5707. && Site.X> -156050. && Site.X< -153150. && Site.Y> -46400. && Site.Y< -44300.) ||
               (Foot==5901. && Site.X> -157050. && Site.X< -156520. && Site.Y> -44880. && Site.Y< -43390.))continue;
            if(Site.Y>195298. && Site.Y<197430. && FMath::Abs(Site.X+36618.+.50468*(Site.Y-195301.))<8.)continue;
            if(Site.X>-38465. && Site.X< -36613. && FMath::Abs(Site.Y-195301.-.515744*(Site.X+36618.))<8.)continue;
            if(Foot==2582. && FMath::Abs(Site.X+144662.)<2. && FMath::Abs(Site.Y-5821.5)<2.)continue;
            if((Foot==429. && ((FMath::Abs(Site.X-28585.)<2. && FMath::Abs(Site.Y-151856.5)<2.) || (FMath::Abs(Site.X-28990.5)<2. && FMath::Abs(Site.Y-151847.5)<2.))) || (Foot==403. && FMath::Abs(Site.X-28054.)<2. && FMath::Abs(Site.Y-151105.)<2.))continue;
            if(Foot==2717. && ((FMath::Abs(Site.X+9704.5)<2. && FMath::Abs(Site.Y-33951.5)<2.) ||
               (FMath::Abs(Site.X+10186.5)<2. && FMath::Abs(Site.Y-33577.)<2.)))continue;
            if(FMath::Abs(Foot-3645.)<2. && Site.X> -76558. && Site.X< -73594. &&
               FMath::Abs(Site.Y+33833.-.30668*(Site.X+73594.))<5.)continue;
            if(Site.X>-148462. && Site.X< -146924. && Site.Y>-30554. && Site.Y< -28032.){
                const double E=Site.X+148460.,D=Site.Y+30250.;
                if(FMath::Abs(2215.*E-468.*D)<11320. || FMath::Abs(255.*E+1218.*D)<27400.)continue;
            }
            if(Foot==-85. && (Site-FVector(-64262.,41942.,0.)).SizeSquared2D()<9.)continue;
            if(Site.X>88000. && Site.X<90400. && Site.Y>83700. && Site.Y<86300. &&
               (Foot==5172. || Foot==5129. || Foot==5099.))continue;
            if(Foot==111. && Site.X> -23500. && Site.X< -19900. && Site.Y>141500. && Site.Y<143400.){
                static const FVector2D TierparkSkins[]={{-21664.5,143166},{-20032.5,143234},{-23243.5,142335.5},
                                                       {-23107.5,142530.5},{-23106.5,141689}};
                bool HitRun=false;
                for(const auto& Q:TierparkSkins)if((FVector2D(Site.X,Site.Y)-Q).SizeSquared()<4.){HitRun=true;break;}
                if(HitRun)continue;
            }
            if(Foot==1126. && FMath::Abs(Site.X+23353.5)<2. && FMath::Abs(Site.Y-142063.)<2.)continue;
            if(Site.X> -74310. && Site.X< -68830. && Site.Y>90160. && Site.Y<92990. && Foot>=18. && Foot<=23.)continue;
            if(Site.X> -145700. && Site.X< -143500. && Site.Y>80200. && Site.Y<82000. && (Foot==2949. || Foot==3263.))continue;
            // Detailed skins only on the surveyed runs replaced below.
            if(Site.X> -122100. && Site.X< -117700. && Site.Y> -360. && Site.Y<760. && N.Y>.96 &&
               ((Foot==3443. && FMath::Abs(Site.X+117787.5)<2.) ||
                (Foot==5275. && FMath::Abs(Site.X+117782.)<2.) ||
                (Foot==3380. && (FMath::Abs(Site.X+120493.)<2. || FMath::Abs(Site.X+122084.)<2.))))continue;
            if(Foot==1900. && Site.X> -37000. && Site.X< -36095. && Site.Y>74680. && Site.Y<81500.)continue;
            if((Foot==2331. || Foot==2913.) && Site.X> -161500. && Site.X< -158180. && Site.Y>=23300. &&
               Site.Y<24700. && (N.Y<-.96 || N.X<-.96))continue;
            if(Site.X> -116145. && Site.X< -109300. && N.Y>.92 &&
               FMath::Abs(.26531392*(Site.X+112723.)+.96416208*(Site.Y+38962.))<85.)continue;
            if(Foot==2303. && Site.X>=-165380. && Site.X<=-162710. && Site.Y>=23300. && Site.Y<=26025.)continue;
            if((FMath::Abs(Site.X+179258.5)<3. && FMath::Abs(Site.Y+13974.)<3.) ||
                (FMath::Abs(Site.X+177735.)<3. && FMath::Abs(Site.Y+12578.)<3.) ||
                (FMath::Abs(Site.X+186717.5)<3. && FMath::Abs(Site.Y+9305.5)<3.))continue;
            if(Site.X>=47510. && Site.X<=48815. && Site.Y>=69838. && Site.Y<=70826.){
                const double VillaDepth=359.*(Site.X-48083.5)+469.*(Site.Y-70257.5);
                if(VillaDepth> -1800. && VillaDepth<68000.)continue;
            }
            if((Site-FVector(-162667.5,50792.5,0)).SizeSquared2D()<9.)continue;
            if((Site-FVector(-165034,53074,0)).SizeSquared2D()<9. || (Site-FVector(-163743,51625,0)).SizeSquared2D()<9.)continue;
            if(FMath::Abs(Site.X+112985.)<3. && FMath::Abs(Site.Y+16205.5)<3.)continue;
            if(Site.X>-71575. && Site.X<-69550. && FMath::Abs(Site.Y+9661.-(Site.X+71139.)*13./921.+17.5)<21.)continue;
            // Dining room facing the wooden terrace, Weihergasse 4.
            if(Site.X> -51170. && Site.X< -49160. && FMath::Abs(Site.Y-9256.)<9.)continue;
            // Four surveyed walls have hand-built window ribbons at Hallwylstrasse 15.
            if(Site.X> -21700. && Site.X< -8800. && Site.Y>58800. && Site.Y<61200.){
                const double CourtLine=.169655*(Site.X+17992.)+.985503*(Site.Y-60238.);
                if((Site.X< -17981. && FMath::Abs(CourtLine-272.)<28.) ||
                   (Site.X> -12550. && FMath::Abs(CourtLine-201.)<28.) ||
                   (Site.X>=-17992. && Site.X< -12600. && FMath::Abs(CourtLine)<15.))continue;
            }
            const double CourtU=.956884*(Site.X+120703.)-.290471*(Site.Y+28709.);
            const double CourtD=.290471*(Site.X+120703.)+.956884*(Site.Y+28709.);
            if(CourtU> -1545. && CourtU<3045. && ((CourtD> -283. && CourtD< -270.)||(CourtD> -25. && CourtD<5.)))continue;
            if(Site.X> -156300 && Site.X< -151750 && Site.Y>59500 && Site.Y<64500){
                static const FVector2D EigerSkins[]={{-153816.5,62454},{-153814,64141},{-152749.5,63678.5},{-152051,62334},{-152461,61434.5},{-155861,60396},{-155160.5,61791.5}};
                bool Matched=false;
                for(const auto& Q:EigerSkins)if((FVector2D(Site.X,Site.Y)-Q).SizeSquared()<9.){Matched=true;break;}
                if(Matched)continue;
            }
            if(Site.X> -19350. && Site.X< -18600. && Site.Y>24495. && Site.Y<27025. && N.X<-.95)continue;
            if(FMath::Abs(Site.X-59346.)<2. && FMath::Abs(Site.Y+12870.)<2.)continue;
            if(Site.X>58150. && Site.X<61560. && Site.Y> -17910. && Site.Y< -15220.)continue; // Pit retaining walls
            if(Site.X>-27500. && Site.X< -26700. && Site.Y>-4950. && Site.Y< -1900. && N.X<-.7)continue;
            if(Site.X> -122500. && Site.X< -114200. && Site.Y> -11400. && Site.Y< -2650.){
                if((Site.X> -116700. && Site.X< -114225. && Site.Y> -6240. && Site.Y< -5990.) ||
                   (Site.X> -119820. && Site.X< -118210. && Site.Y> -9100. && Site.Y< -8900.) ||
                   (Site.X> -119820. && Site.X< -119620. && Site.Y> -11380. && Site.Y< -9055.) ||
                   (Site.X> -117430. && Site.X< -117060. && Site.Y> -6390. && Site.Y< -6350.))continue;
                if(Site.Y> -6400. && Site.X< -117430.){
                    const FVector Test(Site.X,Site.Y,0);
                    auto Suva=[&](TConstArrayView<FVector> Chain){
                        for(int I=1;I<Chain.Num();++I)
                            if(FVector::DistSquared2D(Test,FMath::ClosestPointOnSegment(Test,Chain[I-1],Chain[I]))<16.)return true;
                        return false;
                    };
                    if(Suva(SuvaFront)||Suva(SuvaBase)||Suva(SuvaAttic))continue;
                }
            }
            if(Site.X> -56450. && Site.X< -52860. && FMath::Abs((Site.Y+41472.)-.315406*(Site.X+56429.))<36.)continue;
            if(FMath::Abs(Site.X+59812.5)<2. && FMath::Abs(Site.Y+23271.)<2.)continue;
            if(Site.X>-108390. && Site.X< -107675. && Site.Y> -5720. && Site.Y< -4740.)continue;
            const double FacadeU=.9071*(Site.X+157367.)+.4209*(Site.Y-56921.);
            const double FacadeV=.9071*(Site.Y-56921.)-.4209*(Site.X+157367.);
            if(FacadeU>=-590. && FacadeU<=2856. && FacadeV>=-12. && FacadeV<78.)continue;
            if(FMath::Abs(Site.X-66645.)<4. && FMath::Abs(Site.Y+47665.5)<4.)continue;
            if(Site.X> -60200. && Site.X< -58500. && Site.Y> -14475. && Site.Y< -13850. && FMath::Abs(N.Y)>.98)continue;
            if((Site-FVector(-60267,-17533.5,0)).SizeSquared2D()<9. || (Site-FVector(-60174.5,-18240.5,0)).SizeSquared2D()<9. ||
               (Site-FVector(-59858.5,-17844,0)).SizeSquared2D()<9.)continue;
            if((Site-FVector(-30355.5,-15452.5,0)).SizeSquared2D()<4. || (Site-FVector(-30354.5,-15197.5,0)).SizeSquared2D()<4. ||
               (Site-FVector(-59726.5,-17625,0)).SizeSquared2D()<4. || (Site-FVector(-59677,-18001.5,0)).SizeSquared2D()<4.)continue;
            // Exclude only the measured faces with authored windows, including the clock gate.
            if(Foot==3761. && N.X<-.998 && ((Site-FVector(-31044,-14903.5,0)).SizeSquared2D()<4. ||
                (Site-FVector(-31049,-15737.5,0)).SizeSquared2D()<4.))continue;
            if(FMath::Abs(Site.X+103004.5)<4. && FMath::Abs(Site.Y+41507.)<4.)continue;
            if(Site.X> -29690. && Site.X< -29635. && Site.Y> -16040. && Site.Y< -14618. && N.X>.98)continue;
            const double NX=(Site.X-41000.+.1*(Site.Y+21900.))*.99503719, NY=(Site.Y+21900.-.1*(Site.X-41000.))*.99503719;
            if(((NX>2900.&&NX<3830.)||(NX>16210.&&NX<17160.))&&((NY>551.&&NY<617.)||(NY> -928.&&NY< -855.))&&Len>300.)continue;
            if(Site.X> -17070. && Site.X< -16335. && Site.Y>199700. && Site.Y<200440. && Len<=560.)continue;
            if((FMath::Abs(Site.X+19106.)<3. && FMath::Abs(Site.Y-38657.5)<3.) ||
               (FMath::Abs(Site.X+19958.5)<3. && FMath::Abs(Site.Y-38470.)<3.))continue;
            if(FMath::Abs(Site.X)<25200. && FMath::Abs(Site.Y)<25200.)continue;
            if(Foot==-60. && ((Site-FVector(54768.5,-31305.5,0)).SizeSquared2D()<4. ||
               (Site.X>=55150. && Site.X<55720. && FMath::Abs(Site.Y+31271.-(Site.X-55792.)*476./768.)<2.)))continue;
            if((Site-FVector(-23702.5,49317,0)).SizeSquared2D()<9. || (Site-FVector(-23747.5,49067.5,0)).SizeSquared2D()<9.)continue;
            if((Foot==-342. && Site.X>43480 && Site.X<45283 && FMath::Abs(Site.Y+42137.-.37465*(Site.X-43486.))<3.) ||
               (Foot==-416. && Site.X>48100 && Site.X<49180 && FMath::Abs(Site.Y+39968.-.96539*(Site.X-48102.))<3.) ||
               (Foot==-399. && FMath::Abs(Site.X-49715.)<2. && FMath::Abs(Site.Y+38480.)<2.))continue;
            if((Site.Y>=-31978. && Site.Y<=-29833. && FMath::Abs(Site.X+84612.-.00514*(Site.Y+29835.))<16.) ||
               (Site.X>=-84617. && Site.X<=-83257. && FMath::Abs(Site.Y+29835.-.18283*(Site.X+84612.))<16.))continue;
            if((Site-FVector(-23546,51325.5,0)).SizeSquared2D()<9. ||
               (Site-FVector(-21476,48531,0)).SizeSquared2D()<9.)continue;
            if(N.X<-.95 && Site.X>-52910. && Site.X<-52688. && Site.Y>-7600. && Site.Y<-3700.)continue;
            if(N.X>.95 && Site.X>-62850. && Site.X<-62000. && Site.Y>-8330. && Site.Y<-4450.)continue;
            if(Foot==2683. && Site.X>-13950. && Site.X<-12900. && Site.Y>51090. && Site.Y<51800.)continue;
            if(Foot==-334. && ((Site-FVector(36766,-8729,0)).SizeSquared2D()<4. ||
                (Site-FVector(36705.5,-9082,0)).SizeSquared2D()<4. ||
                (Site-FVector(36951.5,-9269,0)).SizeSquared2D()<4.))continue;
            const double StageU=.212505*(Site.X+31855.)-.97716*(Site.Y+30447.);
            const double StageD=.97716*(Site.X+31855.)+.212505*(Site.Y+30447.);
            if(FMath::Abs(StageU)<1175. && StageD> -9. && StageD<150.)continue;
            if((Foot==3411. && Site.X> -84100. && Site.X< -83300. && Site.Y> -43290. && Site.Y< -39670.) ||
               (Foot==3574. && Site.X> -84375. && Site.X< -83760. && Site.Y> -37120. && Site.Y< -35710.))continue;
            if(Site.X> -167200. && Site.X< -164000. && Site.Y>118300. && Site.Y<121100.){
                const double U=.60469422*(Site.X+166328.)+.79645772*(Site.Y-119057.);
                const double G=.60469422*(Site.Y-119057.)-.79645772*(Site.X+166328.);
                if(U>0. && U<2347. && ((G> -3. && G<264.) || (G> -1090. && G< -990.)))continue;
            }
            // Dampfzentrale. Suppress only the factory walls with an authored exterior.
            if(Foot==32. && FVector::DistSquared2D(Site,FVector(-59957.,65722.,0.))<1.)continue;
            if((Foot==8. || Foot==35.) && Site.X>-60100. && Site.X< -55950. && Site.Y>64400. && Site.Y<67700.){
                if(FMath::Abs(Site.Y-67334.-.1609*(Site.X+58290.))<11. ||
                   FMath::Abs(Site.X+56581.+.16151*(Site.Y-67609.))<10. ||
                   (Site.Y>=66223. && FMath::Abs(Site.X+59876.+.16005*(Site.Y-66223.))<10.))continue;
            }
            // Keep generated window rows off the three museum walls and the UniS entrance.
            if((Foot==2365. && FVector::DistSquared2D(Site,FVector(-27246,28594.5,0))<9.) ||
               (Foot==2315. && FVector::DistSquared2D(Site,FVector(-24367,28058,0))<9.) ||
               (Foot==2372. && FVector::DistSquared2D(Site,FVector(-23323,26570.5,0))<9.))continue;
            if((Foot==5759. && Site.X> -126800. && Site.X< -122220. && Site.Y> -41295. && Site.Y< -40365.) ||
               (Foot==5674. && (FVector::DistSquared2D(Site,FVector(-121672,-40612,0))<9. ||
                               FVector::DistSquared2D(Site,FVector(-122160,-40628,0))<9.)))continue;
            const double KornU=.21222*(Site.X+33792.)-.97722*(Site.Y+21827.);
            const double KornD=.97722*(Site.X+33792.)+.21222*(Site.Y+21827.);
            if((KornU>=-3. && KornU<=5937. && FMath::Abs(KornD)<60.) || (KornD>=-1911. && KornD<=3. && FMath::Abs(KornU)<56.))continue;
            if(FVector::DistSquared2D(Site,FVector(-57493,229,0))<1740.*1740.)continue;
            if(Site.X>-60590 && Site.X<-54918 && Site.Y>-2800 && Site.Y<-1550 && N.Y<-.94)continue;
            const double U0=.971014*(Site.X+92110.)-.239022*(Site.Y+21346.);
            const double V0=.239022*(Site.X+92110.)+.971014*(Site.Y+21346.);
            if((U0> -45 && U0<5860 && V0> -6080 && V0<51) || (U0>5150 && U0<5400 && V0>4800 && V0<9000))continue;
            const bool RailFace=U0> -500. && U0<6300. && V0> -21200. && V0< -7790.;
            // Bespoke west ribbon above the Schanzenbrücke. Do not project
            // stock shutters onto the two short ends of that same wall.
            if(Site.Y> -30543. && Site.Y< -13156. && N.X<-.95 &&
               FMath::Abs(Site.X+114152.-(Site.Y+30543.)*(4823./17387.))<2.)continue;
            if(!RailFace && Len>5900.)continue;
            const FVector2D PromenadeUV=HirschUV(Site);
            const bool AlleeSide=PromenadeUV.X>-450. && PromenadeUV.X<11150. &&
                FMath::Abs(PromenadeUV.Y)>1300. && FMath::Abs(PromenadeUV.Y)<3200. &&
                (N.X*10500.+N.Y*2800.)*FMath::Sign(PromenadeUV.Y)>8640.;
            bool Markt=false,Front=RailFace || AlleeSide;
            if(Site.X> -84000. && Site.X<31000. && Site.Y> -30000. && Site.Y< -6800.){
                auto Faces=[&](const auto& Path,double Range){
                    for(int I=1;I<int(UE_ARRAY_COUNT(Path));++I){
                        FVector Route=Path[I]-Path[I-1],Offset=Site-Path[I-1];Offset.Z=0.;
                        const double Param=(Offset|Route)/Route.SizeSquared2D();
                        if(Param<0. || Param>1.)continue;
                        const FVector Ray=Route*Param-Offset;
                        const double Dist=Ray.Size2D();
                        if(Dist>150. && Dist<Range && (N|Ray)>.78*Dist)return true;
                    }
                    return false;
                };
                Markt=Site.X>=-56500. && Site.X<=-35500. && FMath::Abs(N.Y)>.94 && Faces(MarktLine,1020.);
                Front=Faces(SpitalLine,1380.) || Faces(MarktLine,1380.) || Faces(KramLine,1380.) ||
                    Faces(Alley1,1000.) || Faces(Alley2,1000.) || Faces(Alley3,1000.) || Faces(Alley4,1000.) ||
                    Faces(Alley5,1000.) || Faces(Alley6,1000.) || Faces(Alley7,1000.);
            }

            if(!Front)for(const auto& Road:DistrictRoads()){
                if(!Road.Near(Site.X,Site.Y,890.))continue;
                for(int Piece=1;Piece<Road.Route.Num();++Piece){
                    const FVector V0Road=Road.Route[Piece-1],RoadDir=Road.Route[Piece]-V0Road;
                    const FVector Offset(Site.X-V0Road.X,Site.Y-V0Road.Y,0);
                    const FVector Ray=RoadDir*FMath::Clamp((Offset|RoadDir)/RoadDir.SizeSquared2D(),0.,1.)-Offset;
                    const double Dist=Ray.Size2D();
                    if(Dist>150. && Dist<Road.Outer+890. && (N|Ray)>.78*Dist){Front=true;break;}
                }
                if(Front)break;
            }
            for(const FVector& Target:Plazas){
                const FVector Ray=Target-Site;
                if(Ray.SizeSquared2D()<9400.*9400. && (N|Ray)>.52*Ray.Size2D()){Front=true;break;}
            }
            Edges[Front?0:Len>=680.?1:2].Add(FPanelEdge{Tri[J],Tri[L],RailFace,AlleeSide,Markt});
        }
        for(int Pass=0;Pass<3;++Pass)
        for(const FPanelEdge& Face:Edges[Pass]){
            if(Total>=Budget)return;
            const FVector& A=WallPoint(Face.Start);
            const FVector& B=WallPoint(Face.End);
            const double Foot=FMath::Max(A.Z,B.Z),Len=FVector::Dist2D(A,B);
            const FVector T=(B-A).GetSafeNormal2D(),N(-T.Y,T.X,0.),Mid=(A+B)*.5,Site=Mid+Origin;
            const bool Front=Pass==0,RailFace=Face.Rail,AlleeSide=Face.Allee,Markt=Face.Market;
            const double Base=FMath::Max(Foot,Grade(Mid+N*121.));
            const double Eaves=FMath::Min(Corners.FindChecked(Key(A)),Corners.FindChecked(Key(B)));
            const double Height=Eaves-Base;
            if(Base>Foot+1260. || Height<268.)continue;
            if(const auto* H=Party.Find(FPartyKey(FVector2D(A.X,A.Y),FVector2D(B.X,B.Y)));
               H && H->Mask==3 && H->Foot<=Base && H->Top>=Eaves)continue;
            const FIntVector Tag(FMath::RoundToInt32(Site.X/5.),FMath::RoundToInt32(Site.Y/5.),FMath::RoundToInt32(N.X*10.)*32+FMath::RoundToInt32(N.Y*10.));
            if(Done.Contains(Tag))continue;
            Done.Add(Tag);
            const int Style=FMath::Abs(FMath::RoundToInt32(.12*Site.X+.23*Site.Y));
            const int Levels=FMath::Clamp(FMath::RoundToInt32((Height-15.)/328.),1,11);
            // Keep each run of shutters coherent. Vary the joinery by district rather than
            // alternating unrelated colours between neighbouring windows.
            const bool West=Site.X< -102000. && Site.Y> -14000.;
            const bool Craft=Site.X>16000. && Site.Y> -14200. && Site.Y<7800.;
            const bool Garden=Site.Y>96000. && Site.X<18000.;
            const int Lintel=((West || Garden) && Style%5==1)?12:1;
            const int Shutter=Craft && Style%4==0?7:Style%(West?3:5)==1?10:9;
            const bool Leaves=Style%(Craft?5:3)!=0 && Levels<8;
            const double BaySize=RailFace?275.:250.+13.*(Style%5);
            const int Bays=FMath::Clamp(FMath::RoundToInt32(Len/BaySize),1,20);
            const double Rise=(Height-15.)/Levels,Pitch=Len/Bays;
            const bool MarktHaus=Markt && Height>=880. && Base>Foot+30. && Len>=410.;
            const bool StreetTrim=MarktHaus || AlleeSide;
            const bool Rich=Front && (Total<6350 || StreetTrim);
            auto P=[&](double X,double Y,double Z){return A+T*X+N*Y+FVector(0.,0.,Z-A.Z);};
            auto Strip=[&](int Id,double Y,double L,double R,double Z,double H){
                Quad(Id,P(L,Y,Z),P(R,Y,Z),P(R,Y,H),P(L,Y,H));
            };
            if(Total+5>=Budget)continue;
            if(RailFace){
                const int NumBars=FMath::Max(1,FMath::RoundToInt32(Len/157.));
                const double W=Len/NumBars;
                for(int F=0;F<Levels && Total+6+NumBars*2<Budget;++F){
                    const double Z=Base+F*Rise;
                    Strip(3,3,0,Len,Z,Z+Rise); Strip(4,9,0,Len,Z+55,Z+Rise-43);
                    Strip(1,18,0,Len,Z+45,Z+55);Strip(1,18,0,Len,Z+Rise-43,Z+Rise-38);
                    for(int Q=0;Q<NumBars;++Q){
                        const double U=W*Q;Strip(3,17,U,U+6,Z,Z+Rise);
                        if((Style+Q+F)%5==0)Strip(1,13,U+7,U+W-1,Z+Rise-85,Z+Rise-44);
                    }
                }
                continue;
            }
            Strip(1,12,0,Len,Eaves-29,Eaves-12);
            Quad(1,P(0,1,Eaves-40),P(Len,1,Eaves-40),P(Len,12,Eaves-29),P(0,12,Eaves-29));
            if(Levels>1)Strip(1,11,0,Len,Base+Rise-12,Base+Rise+4);
            // Lower stonework follows the slope. Keep small features in a separate budget
            // so the last wall of a dense sector still gets windows.
            const bool Detail=(Rich || (Pass==1 && Style%3==1)) && Ornament+80<=OrnamentLimit;
            const int BeforeDress=Total;
            if(Detail){
                const double A0=Grade(P(12,65,Base)),B0=Grade(P(Len-12,65,Base));
                const double Band=40.+Style%25;
                if(FMath::Max(FMath::Abs(A0-Base),FMath::Abs(B0-Base))<145.){
                    Quad(11,P(1,1.4,A0-26),P(Len-1,1.4,B0-26),P(Len-1,1.4,B0+Band),P(1,1.4,A0+Band));
                    Quad(1,P(1,2,A0+Band),P(Len-1,2,B0+Band),P(Len-1,2,B0+Band+6),P(1,2,A0+Band+6));
                    const int Stones=FMath::Min(22,FMath::RoundToInt32(Len/85.));
                    for(int J0=1;J0<Stones;++J0){
                        const double U=Len*J0/Stones,H=FMath::Lerp(A0,B0,double(J0)/Stones);
                        Strip(5,1.9,U-.65,U+.65,H-4,H+Band);
                    }
                }
                if(Len>430. && Levels>1){
                    const double U=Style%2?18.:Len-18.,Floor=Grade(P(U,65,Base));
                    if(FMath::Abs(Floor-Base)<145.){
                        // Discolouration under the gutter, cast collar rings and shoe.
                        Quad(3,P(U-9,.9,Floor+14),P(U+11,.9,Floor+39),P(U+17,.9,Eaves-45),P(U-15,.9,Eaves-45));
                        const int Metal=Style%3?8:6;
                        const double Lip=34.+Style%17;
                        // A folded trough with a projecting lip and a three-sided downpipe.
                        Strip(Metal,Lip+5.,0,Len,Eaves-16,Eaves-6);
                        Quad(Metal,P(0,Lip-9,Eaves-18),P(Len,Lip-9,Eaves-18),P(Len,Lip+5,Eaves-16),P(0,Lip+5,Eaves-16));
                        auto Tube=[&](double X0,double Y0,double X1,double Y1){
                            Quad(Metal,P(X0,Y0,Floor+30),P(X1,Y1,Floor+30),P(X1,Y1,Eaves-58),P(X0,Y0,Eaves-58));
                            Quad(Metal,P(X0,Y0,Eaves-58),P(X1,Y1,Eaves-58),P(X1,Y1+Lip-13,Eaves-17),P(X0,Y0+Lip-13,Eaves-17));
                        };
                        Tube(U-6.,6.,U-3.,12.); Tube(U-3.,12.,U+3.,12.); Tube(U+3.,12.,U+6.,6.);
                        for(double L0=Floor+71.;L0<Eaves-60.;L0+=276.)Strip(6,13,U-7,U+7,L0,L0+5.5);
                        Strip(6,13,U-7,U+7,Floor-7,Floor+46);
                    }
                }
                Ornament+=Total-BeforeDress; Total=BeforeDress;
            }

            // Chamfered bays, projecting cornices and balcony rails interrupt the flat survey walls.
            // These layers are purely visual and stay above the walkable street clearance.
            if((Rich || (Pass==1 && Len>940. && Style%4==0)) && Levels>=2 && Pitch>=202. && Total+190<Budget){
                auto ReturnBand=[&](int Mat,double L,double R,double H,double Y,double Thick){
                    Strip(Mat,Y,L,R,H-Thick,H);
                    Quad(Mat,P(L,Y,H),P(R,Y,H),P(R,1,H),P(L,1,H));
                    Quad(Mat,P(L,1,H-Thick),P(R,1,H-Thick),P(R,Y,H-Thick),P(L,Y,H-Thick));
                    for(double E:{L,R}){
                        const double A0=E==L?1.:Y,A1=E==L?Y:1.;
                        Quad(Mat,P(E,A0,H-Thick),P(E,A1,H-Thick),P(E,A1,H),P(E,A0,H));
                    }
                };
                ReturnBand(1,2.,Len-2.,Eaves-4.,34.+Style%17,15.);
                if(Height>990.)for(int Q=0;Q<Bays;++Q){
                    const double C0=Pitch*(Q+.5);
                    Strip(1,27,C0-12,C0+12,Eaves-68,Eaves-19);
                    Quad(1,P(C0-12,4,Eaves-84),P(C0+12,4,Eaves-84),P(C0+12,27,Eaves-68),P(C0-12,27,Eaves-68));
                }
                const int First=Bays>4?1:0;
                for(int Q=First;Q<Bays && Total+130<Budget;Q+=FMath::Max(3,Bays-3)){
                    const double X0=Pitch*(Q+.5),W=FMath::Min(115.,Pitch*.438);
                    if((Style+Q)%3==0 && Height>840.){
                        const double Bottom=Base+Rise+18,TopZ=Base+Rise*FMath::Min(Levels,4)-47;
                        if(Bottom<Grade(P(X0,121,Base))+288.)continue;
                        auto Bay=[&](double H,int I){return P(X0+W*(I==0?-1.:I==1?-.58:I==2?.58:1.),I==0||I==3?16.:92.,H);};
                        for(int K0=0;K0<3;++K0){
                            auto Plane=[&](int Mat,double Z0,double Z1){Quad(Mat,Bay(Z0,K0),Bay(Z0,K0+1),Bay(Z1,K0+1),Bay(Z1,K0));};
                            for(double H=Bottom;H<TopZ-40.;H+=Rise){
                                Plane(1,H,H+Rise*.19);Plane(0,H+Rise*.19,H+Rise*.70);Plane(1,H+Rise*.70,FMath::Min(H+Rise,TopZ));
                            }
                            Quad(1,Bay(TopZ,K0),Bay(TopZ,K0+1),P(X0+W*.22,6,TopZ+85),P(X0-W*.22,6,TopZ+85));
                            Quad(1,Bay(Bottom,K0+1),Bay(Bottom,K0),P(X0-W*.32,8,Bottom-45),P(X0+W*.32,8,Bottom-45));
                        }
                        for(int K0=0;K0<4;++K0)Quad(1,Bay(Bottom,K0)-T*6.,Bay(Bottom,K0)+T*6.,Bay(TopZ,K0)+T*6.,Bay(TopZ,K0)-T*6.);
                    }else if((Style+Q)%3==1){
                        for(int F0=1;F0<FMath::Min(4,Levels);++F0){
                            const double H=Base+F0*Rise+34;
                            if(H<Grade(P(X0,121,Base))+292.)continue;
                            ReturnBand(1,X0-W,X0+W,H,106.,18.);
                            Strip(2,102.,X0-W,X0+W,H+93,H+100);
                            Strip(2,102.,X0-W,X0+W,H+11,H+15);
                            for(int I0=0;I0<=14;++I0){
                                const double U=X0-W+2.*W*I0/14.;
                                Strip(2,101.,U-1.6,U+1.6,H,H+96);
                            }
                            for(double E:{X0-W,X0+W}){
                                const double D0=E<X0?10.:104.,D1=E<X0?104.:10.;
                                Quad(2,P(E,D0,H+93),P(E,D1,H+93),P(E,D1,H+100),P(E,D0,H+100));
                                for(double D2:{20.,41.,62.,83.})Quad(2,P(E,D2,H),P(E,D2+3.,H),P(E,D2+3.,H+96.),P(E,D2,H+96.));
                            }
                        }
                    }
                }
            }
            for(int I=0;I<Bays && Total+16<=Budget;++I){
                const double C=Pitch*(I+.5),GroundZ=Grade(P(C,121,Base));
                for(int F=0;F<Levels && Total+16<=Budget;++F){
                    const bool Door=!F && Len>620. && I==Style%Bays && FMath::Abs(GroundZ-Base)<54.;
                    const bool Shop=!F && Rich && Len>780. && !Door && Levels>1;
                    const double Z=Base+F*Rise;
                    const double H=Shop?Pitch*.38:FMath::Min(66.,Pitch*.212);
                    const double L=C-H,R=C+H,Lo=Door?GroundZ-8:Z+(Shop?31.:Rise*.22);
                    const double Hi=Z+Rise*(Shop||Door?.84:.755);
                    if(Hi<GroundZ+130.)continue;
                    if(StreetTrim && !F && Total+47<Budget && Rise>234. && Pitch>190. && FMath::Abs(GroundZ-Base)<114.){
                        // Stepped shop piers and returned stone heads. Stay shallow at the tram pinch.
                        const double Edge=I*Pitch,FaceEnd=Edge+Pitch;
                        const double Crown=Z+Rise-11.,StartZ=Grade(P(Edge+13.,65.,Base));
                        const double W=FMath::Min(18.,.5*Pitch-H-14.);
                        if(W>5. && StartZ<Crown-142.){
                            Strip(11,18,Edge,Edge+W,StartZ-18,StartZ+34);
                            Strip(1,15,Edge,Edge+W,StartZ+34,Crown-13.);
                            Quad(3,P(Edge+W,15,StartZ+34),P(Edge+W+3.,2,StartZ+34),P(Edge+W+3.,2,Crown-13.),P(Edge+W,15,Crown-13.));
                            for(int Band=1;Band<7;++Band){
                                const double JointZ=StartZ+34.+Band*36.;
                                if(JointZ>Crown-21.)break;
                                Strip(3,16,Edge,Edge+W,JointZ,JointZ+1.2);
                                Strip(1,17,Edge,Edge+W,JointZ+1.2,JointZ+2.1);
                            }
                            Strip(1,21,Edge,Edge+W+5.,Crown-13.,Crown-5.);
                        }
                        Strip(3,18,Edge,FaceEnd,Crown-5.,Crown);
                        Strip(1,23,Edge,FaceEnd,Crown,Crown+9.);
                        Quad(11,P(Edge,3,Crown-5.),P(FaceEnd,3,Crown-5.),P(FaceEnd,23,Crown),P(Edge,23,Crown));
                    }
                    if(AlleeSide && F>0 && F<4 && Style%3!=2 && Total+23<Budget){
                        const double BlindFoot=Hi-21.-9.*((Style+I*5+F)%7);
                        Strip(3,12,L,R,BlindFoot,Hi);
                        for(double FoldZ=BlindFoot;FoldZ<Hi-2;FoldZ+=14.)Strip(1,13.,L,R,FoldZ,FoldZ+1.8);
                    }
                    const bool HasLeaves=Leaves && !Door && !Shop && Pitch>242.;
                    auto Leaf=[&](int M,double S,double X0,double X1,double D,double Z0,double Z1){
                        // Positive side swings about its left edge. Reverse x on the opposite
                        // leaf so normals and the projected grain always face the street.
                        const int Choice=(Style+I*7+F*17+(S<0.?2:0))%11;
                        const double Swing=Rich && F>0?(Choice==0?.74:Choice==5?.36:.025):0.;
                        const double Along=FMath::Sqrt(1.-Swing*Swing);
                        auto Board=[&](double X,double Z0Local){
                            return P(C+S*(H+15.+Along*X-D*Swing),9.+X*Swing+D*Along,Z0Local);
                        };
                        if(S<0.)Swap(X0,X1);
                        Quad(M,Board(X0,Z0),Board(X1,Z0),Board(X1,Z1),Board(X0,Z1));
                    };
                    if(Rich){
                        Quad(1,P(L-11,16,Lo-10),P(L,4,Lo),P(L,4,Hi),P(L-11,16,Hi+12));
                        Quad(1,P(R,4,Lo),P(R+11,16,Lo-10),P(R+11,16,Hi+12),P(R,4,Hi));
                        Quad(1,P(L,4,Hi),P(R,4,Hi),P(R+11,16,Hi+12),P(L-11,16,Hi+12));
                        Quad(1,P(L-11,16,Lo-10),P(R+11,16,Lo-10),P(R,4,Lo),P(L,4,Lo));
                        Strip(Lintel,16,L-15,R+15,Hi+12,Hi+20);
                        Strip(Lintel,21,L-14,R+14,Lo-18,Lo-10);
                    }else Strip(1,2,L-8,R+8,Lo-9,Hi+10);
                    // Keep adjacent panes of each flat related without a diagonal
                    // repeat. The street-level shop glass always reflects the street.
                    uint32 Room=(uint32(Style+1)*0x9e3779b9u) ^ (uint32(I/2+1)*0x85ebca6bu) ^ (uint32(F+1)*0xc2b2ae35u);
                    Room^=Room>>16; Room*=0x7feb352du; Room^=Room>>15;
                    const int Glazing=(!Shop && (Room%11u+uint32(I&1))%11u<4u)?4:0;
                    const int32 BeforePane=Panels[Glazing].ProcVertexBuffer.Num();
                    Strip(Door?(Rich && Style%4==0?7:2):Glazing,4,L,R,Lo,Hi);
                    if(!Door && Panels[Glazing].ProcVertexBuffer.Num()==BeforePane+4){
                        auto& Corners0=Panels[Glazing].ProcVertexBuffer;
                        // Neighbouring pairs share furniture and light. Include the surveyed wall
                        // position so a matching bay count never synchronises an entire street.
                        const uint32 Mix=Room ^ (uint32(FMath::RoundToInt32(Site.X))*73856093u)
                                              ^ (uint32(FMath::RoundToInt32(Site.Y))*19349663u);
                        const FColor Profile(uint8(Mix>>9),Shop?255:0,Glazing==4?255:0,255);
                        for(int J0=0;J0<4;++J0)Corners0[BeforePane+J0].Color=Profile;
                    }
                    Strip(1,7,C-2.5,C+2.5,Lo,Hi);
                    Strip(1,8,L,R,Hi-51,Hi-45);
                    if(Door)Strip(0,9,L+5,R-5,Hi-44,Hi-5);
                    else if(Shop && Hi-GroundZ>245.){
                        const int Cloth=Style%2?2:1;
                        const int Bands=StreetTrim && Total+52<Budget?9:1;
                        for(int Band=0;Band<Bands;++Band){
                            const double X0=L-9.+(R-L+18.)*Band/Bands;
                            const double X1=L-9.+(R-L+18.)*(Band+1)/Bands;
                            const int Dye=Bands==1?Cloth:Band%2==0?1:Style%2?2:3;
                            Quad(Dye,P(X0,101,Hi-18),P(X1,101,Hi-18),P(X1,17,Hi+16),P(X0,17,Hi+16));
                            Strip(Bands==1?2:Dye,101,X0,X1,Hi-31,Hi-18);
                        }
                        Quad(Cloth,P(L-9,17,Hi+14),P(R+9,17,Hi+14),P(R+9,101,Hi-20),P(L-9,101,Hi-20));
                    }else if(HasLeaves){
                        for(double S:{-1.,1.}){
                            Leaf(Shutter,S,0,42,0,Lo,Hi);
                            if(Rich)Leaf(Shutter,S,1,41,1,Lo+23,Lo+26);
                        }
                    }
                    const int BeginTrim=Total;
                    if(Detail && Ornament+32<OrnamentLimit && Hi-Lo>124.){
                        if(Door){
                            for(double S:{-1.,1.}){
                                const double A1=C+H*S*.48,Half=H*.33;
                                for(double Z1:{Lo+17.,Lo+79.}){
                                    const double H1=FMath::Min(Hi-59.,Z1+53.);
                                    if(H1>Z1+9.){
                                        Strip(5,9,A1-Half,A1+Half,Z1,H1);
                                        Strip(Style%4?2:7,10,A1-Half+3,A1+Half-3,Z1+3,H1-3);
                                    }
                                }
                            }
                            Strip(6,12,C+6,C+10,Lo+80,Lo+109);Strip(5,13,C+7,C+22,Lo+100,Lo+104);
                        }else if(Shop && Hi-GroundZ>245.){
                            for(int K0=0;K0<5;++K0){
                                const double X0=L-9.+(R-L+18.)*K0/5.;
                                const double X1=X0+(R-L+18.)*.093;
                                Quad(Style%2?1:2,P(X0,101,Hi-17),P(X1,101,Hi-17),P(X1,17,Hi+17),P(X0,17,Hi+17));
                                Strip(1,102,X0,X1,Hi-30,Hi-18);
                        }
                        // Two actual folded end pieces, rather than an infinitely thin awning.
                        for(double Sign:{-1.,1.}){
                            const double End=C+Sign*(H+9.);
                            Quad(5,P(End,18,Hi-4),P(End,94,Hi-25),
                                 P(End,94,Hi-20),P(End,18,Hi+1));
                            Quad(6,P(End,18,Hi-54),P(End,94,Hi-22),
                                 P(End,94,Hi-18),P(End,18,Hi-50));
                        }
                        // Framed display plinth and clerestory, fitted to each measured bay.
                        const int FrameId=(Style+I)%3==0?8:5;
                        Strip(FrameId,10,L+1,R-1,Lo,Lo+13);
                        Strip(3,12,L+2,R-2,Lo+13,Lo+15);
                        for(double Edge:{L+3.,R-3.})Strip(FrameId,9,Edge-2,Edge+2,Lo+13,Hi-2);
                        for(double Stile:{C-H*.52,C+H*.52})Strip(FrameId,11,Stile-1.4,Stile+1.4,Hi-46,Hi-2);
                        if((Style+I)%4!=0 && Hi-Lo>182.){
                            const double Shelf=Lo+35.+(I*11+Style)%16;
                            Strip(9,6,L+4,R-4,Shelf-5,Shelf);
                            for(int Item=0;Item<6;++Item){
                                const double DisplayStart=L+8.+(R-L-16.)*(Item+.13)/6.;
                                const double DisplayWidth=(R-L-16.)*(.42+.09*((Item+Style)%3))/6.;
                                const double DisplayHeight=11.+((Style+Item*17+I*9)%24);
                                Strip((Style+Item)%3==0?2:((Style+Item)%3==1?1:10),5.5,DisplayStart,DisplayStart+DisplayWidth,Shelf,Shelf+DisplayHeight);
                            }
                            }
                        }else if(!Shop){
                            for(double S:{-1.,1.}){
                                const double Edge=C+S*(H-2.);
                                const double H0=Lo-FMath::Min(Lo-GroundZ-3.,32.+(I*19+F*11+Style)%31);
                                if(H0<Lo-20.)Quad(3,P(Edge-1,.98,H0),P(Edge+1,.98,H0+4),P(Edge+4,.98,Lo-9),P(Edge-6,.98,Lo-9));
                                if(HasLeaves){
                                    for(double Z1:{Lo+11.,Hi-14.})Leaf(5,S,0,42,3,Z1,Z1+3.5);
                                    if(F<3 && (Style+I)%2==0)for(int J0=1;J0<=6;++J0){
                                        const double L0=Lo+26.+(Hi-Lo-48.)*J0/7.; Leaf(Shutter,S,5,37,2,L0,L0+2.1);
                                    }
                                }
                            }
                        }
                        Ornament+=Total-BeginTrim; Total=BeginTrim;
                    }
                    if(Rich && !Door && !Shop && (Style+I*3+F*7)%6==0)Strip(1,5,L,R,Hi-34,Hi);
                }
            }
        }
    }
    void Facades(UProceduralMeshComponent* Mesh,const FVector& Origin,bool Slice){
        auto* Ground=Mesh->GetProcMeshSection(0);
        auto* Wall=Mesh->GetProcMeshSection(2);
        auto* Roof=Mesh->GetProcMeshSection(1);
        if(!Ground || !Wall || !FApp::CanEverRender())return;
        if(Slice){
            Decor=MakeShared<FDecor,ESPMode::ThreadSafe>();
            DecorBase=Mesh;
            DecorTask=UE::Tasks::Launch(TEXT("Bern.Facades"),
                [Out=Decor,Origin,Data=FPanelSnapshot(*Ground,*Wall,Roof)](){
                    ShapePanels(Out->Panels,Origin,nullptr,nullptr,nullptr,&Data);
                },UE::Tasks::ETaskPriority::BackgroundNormal);
            return;
        }
        FDecor Sync;
        ShapePanels(Sync.Panels,Origin,Ground,Wall,Roof);
        bool Any=false;
        for(auto& Section:Sync.Panels)if(!Section.ProcIndexBuffer.IsEmpty()){Any=true;break;}
        if(!Any)return;
        // Keep decorative sections off the terrain component. Unreal rebuilds its physics
        // after each CreateMeshSection, even for sections that do not contribute collision.
        auto* Trim=NewObject<UProceduralMeshComponent>(Mesh->GetOwner());
        Mesh->GetOwner()->AddInstanceComponent(Trim);
        Trim->SetupAttachment(Mesh);
        Trim->SetMobility(EComponentMobility::Static);
        Trim->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Trim->SetGenerateOverlapEvents(false);
        Trim->SetCanEverAffectNavigation(false);
        Trim->SetCullDistance(30200.f);
        ApplyPanels(Trim,Sync.Panels);
        Trim->RegisterComponent();
    }
    void ApplyPanels(UProceduralMeshComponent* Trim,FPanelSlots& Panels,int Only=-1){
        check(!Trim->IsRegistered() && !Trim->GetNumSections() &&
              Trim->GetCollisionEnabled()==ECollisionEnabled::NoCollision);
        const TCHAR* Names[]={TEXT("Shop"),TEXT("Lime"),TEXT("Pine"),TEXT("Grey"),TEXT("DeepGlass"),TEXT("Bronze"),TEXT("Grey"),TEXT("Oak"),
            TEXT("Bronze"),TEXT("Pine"),TEXT("Oak"),TEXT("Grey"),TEXT("Lime")};
        static_assert(UE_ARRAY_COUNT(Names)==UE_ARRAY_COUNT(Panels));
        for(int I=0;I<int(UE_ARRAY_COUNT(Names));++I)
        {
            if(Only>=0 && Only!=I)continue;
            auto& R=Panels[I]; if(R.ProcIndexBuffer.IsEmpty())continue;
            UMaterialInterface* Mat=(I==0 || I==4) && SurveyFinish(PaneFinish.Get()) ? PaneFinish.Get() : FacadeFinish[I].Get();
            if(!Mat){
                const TCHAR* Library=I==6?TEXT("/Game/MetalMat/Materials/MI_MetallMat_Inst8.MI_MetallMat_Inst8"):
                    I==7?TEXT("/Game/MeshRift_CW_MaterialPackSample/Materials/Instances/MI_Chiselled_Smooth_Damaged.MI_Chiselled_Smooth_Damaged"):
                    I==8?TEXT("/Game/CitySampleBuildings/Material/MI/Metal/MI_Bldg_Metal_CopperOx.MI_Bldg_Metal_CopperOx"):
                    I==11?TEXT("/Game/CitySampleBuildings/Material/MI/Concrete/MI_Bldg_Concrete_Dirty.MI_Bldg_Concrete_Dirty"):
                    I==12?TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedStone_Yellow.MI_Bldg_PaintedStone_Yellow"):nullptr;
                if(Library)Mat=LoadObject<UMaterialInterface>(nullptr,Library,nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(I==9 || I==10)Mat=CedarPanel(I==10);
                if(!Usable(Mat))Mat=LoadObject<UMaterialInterface>(nullptr,
                    *FString::Printf(TEXT("/Game/Seekerland/Materials/M_Bern%s_V3.M_Bern%s_V3"),Names[I],Names[I]));
                FacadeFinish[I]=Mat;
            }
            if(!Mat){R.Reset();continue;}
            R.bEnableCollision=false;
            Trim->SetMaterial(I,Mat);
        }
        if(Only>=0 && Only+1<int(UE_ARRAY_COUNT(Panels)))return;
        // SetProcMeshSection copies both buffers, rebuilds the body and
        // recomputes the bounds on every call, even for non-colliding trim.
        // Reserve the sparse slots once with the exact union of their bounds.
        // Until registration there is no scene proxy, so the complete sections
        // can then take their original slots without copying the geometry.
        FProcMeshSection Bounds;
        int32 Last=INDEX_NONE;
        for(int32 I=0;I<int32(UE_ARRAY_COUNT(Panels));++I){
            if(Panels[I].ProcIndexBuffer.IsEmpty())continue;
            Bounds.SectionLocalBox+=Panels[I].SectionLocalBox;
            Last=I;
        }
        if(Last==INDEX_NONE)return;
        Trim->SetProcMeshSection(Last,Bounds);
        for(int32 I=0;I<=Last;++I)if(!Panels[I].ProcIndexBuffer.IsEmpty())
            *Trim->GetProcMeshSection(I)=MoveTemp(Panels[I]);
    }
    bool Index(bool StaticPreview)
    {
        FMemoryReader R(Bytes);
        R.Seek(4);
        int32 Count=0; R << Count;
        if(Count!=16 && Count!=128 && Count!=576) return false;
        TSet<FIntPoint> Locations;
        Locations.Reserve(Count);
        Cells.Reserve(Count);
        for(int32 I=0;I<Count;++I)
        {
            auto& C=Cells.AddDefaulted_GetRef();
            C.Offset=R.Tell();
            int32 X=0,Y=0; R<<X<<Y;
            if(R.IsError() || Locations.Contains(FIntPoint(X,Y)))return false;
            Locations.Add(FIntPoint(X,Y));
            C.Centre=FVector(X+6300.,Y+6300.,0.);
            // preview.bin has no Stream timer, even in the 16 x 8 export.
            C.bStaticPreview=StaticPreview;
            C.bCore=FMath::Abs(C.Centre.X)<25200. && FMath::Abs(C.Centre.Y)<25200.;
            // Retain the supporting survey shells of the clock tower, parliament and fountain.
            // Keep their normal facade pass active, unlike the manually modelled centre.
            C.bLandmark=(X==-37800 && Y==-25200) || (X==-63000 && (Y==-12600 || Y==0));
            for(int32 S=0;S<3;++S)
            {
                int32 N=0,M=0; R<<N<<M;
                if(R.IsError() || N<0 || M<0 || M%3 || N>500000 || (S==0 && !M) ||
                   ((N==0)!=(M==0)) || R.TotalSize()-R.Tell()<32LL*N+4LL*M) return false;
                R.Seek(R.Tell()+32LL*N+4LL*M);
            }
        }
        return !R.IsError() && R.Tell()==R.TotalSize();
    }
    // Clip markings to the actual triangles, including across cell edges. No extra walkable plane.
    // Clip the path to each DEM triangle instead of interpolating across its slope.
    // Both legs share continuous world UVs. Only the existing ground has a physics body.
    void Riverside(UProceduralMeshComponent* Mesh,const TArray<FVector>& P,const TArray<int32>& Tris,int32 X,int32 Y)
    {
        const FVector Bypass[]={ {-39500,19240,222},{-39000,19450,222},{-38400,19480,226},
            {-37800,19265,225},{-37300,18700,224},{-36900,17900,220},{-36500,16829,213} };
        struct FSkin {
            TArray<FVector> Points,Normals;
            TArray<FVector2D> UV;
            TArray<int32> Indices;
            TArray<FProcMeshTangent> Tangents;
        } Layer[2];
        const FVector Base(X,Y,0.);
        for(int32 J=0;J<Tris.Num();J+=3){
            const FVector A=P[Tris[J]]+Base,B=P[Tris[J+1]]+Base,C=P[Tris[J+2]]+Base;
            const double L=FMath::Min3(A.X,B.X,C.X),R=FMath::Max3(A.X,B.X,C.X);
            const double Lo=FMath::Min3(A.Y,B.Y,C.Y),Hi=FMath::Max3(A.Y,B.Y,C.Y);
            if(Hi<11150 || Lo>25050 || L>-17700 || R< -42200) continue;
            auto Trace=[&](const FVector* Path,int Count,bool Detour){
                for(int I=1;I<Count;++I){
                    const FVector S=Path[I-1],E=Path[I];
                    if(R<=S.X || L>=E.X || Hi<FMath::Min(S.Y,E.Y)-150. || Lo>FMath::Max(S.Y,E.Y)+150.) continue;
                    const double Slope=(E.Y-S.Y)/(E.X-S.X);
                    auto Strip=[&](int Finish,double Left,double Right){
                        TArray<FVector,TInlineAllocator<10>> Poly={A,B,C},Next;
                        auto Clip=[&](bool Across,double Limit,double Sign){
                            if(Poly.Num()<3) return;
                            Next.Reset();
                            auto Side=[&](FVector Q){return Sign*((Across?Q.Y-S.Y-Slope*(Q.X-S.X):Q.X)-Limit);};
                            FVector Prev=Poly.Last(); double From=Side(Prev);
                            for(FVector Q:Poly){
                                const double To=Side(Q);
                                if((From<0.)!=(To<0.)) Next.Add(FMath::Lerp(Prev,Q,From/(From-To)));
                                if(To>=0.) Next.Add(Q);
                                Prev=Q; From=To;
                            }
                            Poly=Next;
                        };
                        Clip(false,S.X,1.); Clip(false,E.X,-1.); Clip(true,Left,1.); Clip(true,Right,-1.);
                        if(Poly.Num()<3) return;
                        auto& Batch=Layer[Finish]; const int32 Start=Batch.Points.Num();
                        FVector Normal=FVector::CrossProduct(C-A,B-A).GetSafeNormal();
                        if(Normal.Z<0.) Normal=-Normal;
                        const FVector Tangent=FVector::CrossProduct(FVector::RightVector,Normal).GetSafeNormal();
                        for(const FVector& Q:Poly){
                            Batch.Points.Add(Q-Base+FVector(0,0,Detour?1.1:1.85));
                            Batch.Normals.Add(Normal); Batch.Tangents.Emplace(Tangent,false);
                            Batch.UV.Emplace(Q.X*.008,Q.Y*.008);
                        }
                        for(int K=2;K<Poly.Num();++K){
                            if(FVector::CrossProduct(Poly[K-1]-Poly[0],Poly[K]-Poly[0]).SizeSquared()>.001)
                                Batch.Indices.Append({Start,Start+K-1,Start+K});
                        }
                    };
                    if(Detour) Strip(0,-112.,112.);
                    else { Strip(0,-134.,134.); Strip(1,-150.,-134.); Strip(1,134.,150.); }
                }
            };
            Trace(AarePath,UE_ARRAY_COUNT(AarePath),false);
            if(L< -36500 && Hi>16670) Trace(Bypass,UE_ARRAY_COUNT(Bypass),true);
        }
        for(int Id=0;Id<2;++Id){
            auto& Part=Layer[Id]; if(Part.Indices.IsEmpty()) continue;
            auto* Finish=LoadObject<UMaterialInterface>(nullptr,Id==0?TEXT("/Game/Seekerland/Materials/M_BernLime_V3.M_BernLime_V3"):TEXT("/Game/Seekerland/Materials/M_BernSetts_V3.M_BernSetts_V3"));
            if(!Finish) continue;
            Mesh->CreateMeshSection(11+Id,Part.Points,Part.Indices,Part.Normals,Part.UV,{},{},{},{},Part.Tangents,false);
            Mesh->SetMaterial(11+Id,Finish);
        }
    }
    // Centre line interpolated between the measured station exit and the two tram stops.
    // Old-town axes follow surveyed street-wall pairs. Leave the two gate forecourts open.
    // Station frame. Turnout Y values are measured off the sloping track baseline.
    inline static const FVector PlatzD[]={
        {-1500,10858,0},{-1100,10831,0},{-700,10764,0},{-300,10660,0},{100,10535,0},{500,10389,0},{900,10250,0},
        {1300,10130,0},{1700,10057,0},{2100,10032,0},{4560,10032,0},{5060,10050,0},{5560,10107,0},{6060,10189,0},
        {6560,10289,0},{7060,10400,0},{7560,10511,0},{8060,10631,0},{8560,10740,0},{9060,10820,0},{9560,10858,0}};
    inline static const FVector PlatzA[]={
        {-2290,11258,0},{-1890,11293,0},{-1490,11374,0},{-1090,11488,0},{-690,11622,0},{-290,11761,0},{110,11892,0},
        {510,11994,0},{910,12057,0},{1310,12078,0},{3820,12078,0},{4220,12049,0},{4620,11972,0},{5020,11862,0},
        {5420,11730,0},{5820,11580,0},{6220,11442,0},{6620,11344,0},{7020,11279,0},{7420,11258,0}};
    template<typename FDraw>
    static void PlatzTracks(double Rail,double MinU,double MaxU,FDraw Draw){
        auto Run=[&](TConstArrayView<FVector> Arc,double Side){
            const double T=Side*200.+Rail;
            const FVector West(-3199.508+.08556883*T,11332.736+.99633226*T,770.);
            const FVector East(9700.427+.05489578*T,10223.960+.99849209*T,710.);
            Draw(West,East,0.);
            if(MaxU<Arc[0].X-35. || MinU>Arc.Last().X+35.)return;
            auto Node=[&](int I){
                FVector Q=Arc[I];
                const FVector Straight=FMath::Lerp(West,East,(Q.X-West.X)/(East.X-West.X));
                if(I==0 || I==Arc.Num()-1)return Straight;
                FVector D=Arc[I+1]-Arc[I-1];D.Y-=D.X*.0859652;
                Q.Y-=Q.X*.0859652;Q.Z=Straight.Z;
                return Q+FVector(-D.Y,D.X,0).GetSafeNormal2D()*Rail;
            };
            for(int I=1;I<Arc.Num();++I)if(Arc[I].X+35.>=MinU && Arc[I-1].X-35.<=MaxU)Draw(Node(I-1),Node(I),Side);
        };
        Run(PlatzD,-1.); Run(PlatzA,1.);
    }
    inline static const FVector KaeTor[]={{-63954.2833,-17797.2951,0},{-62600,-18020,0},{-61540,-18058,0},{-60618,-17935,0},{-58834,-17698,0},{-57400,-17517,0},{-56900,-17410,0},{-56043.31373,-17132.74652,0}};
    inline static const FVector KaeNord[]={{-64045.7167,-18186.70486,0},{-62360,-18540,0},{-61350,-18731,0},{-60535,-18745,0},{-58627,-18491,0},{-57750,-18166,0},{-57000,-17889,0},{-55956.68627,-17523.25348,0}};
    inline static const FVector KaeFuss[]={{-63600,-17310,0},{-62160,-17264,0},{-60818,-17193,0},{-60322,-17127,0},{-59283,-16989,0},{-58585,-16896,0},{-58330,-16876,0},{-58030,-16955,0},{-57460,-17037,0},{-56000,-16945,0}};
    inline static const FVector ZytTor[]={{-36000,-15026,0},{-34750,-15055,0},{-32950,-15218,0},{-31567,-15317,0},{-29487,-15331,0},{-27700,-15520,0},{-26000,-15635,0}};
    inline static const FVector ZytNord[]={{-32950,-16312,0},{-32253,-16321,0},{-31053,-16328,0},{-29670,-16337,0},{-29303,-16340,0},{-28600,-16212,0},{-27650,-15855,0},{-26000,-15635,0}};
    inline static const FVector KaeHof[]={{-61350,-14280,0},{-60290,-14195,0},{-58890,-14130,0},{-58225,-14092,0}};
    inline static const FVector KaeGasse[]={{-58144,-16920,0},{-58250,-14400,0},{-58269,-12720,0},{-58220,-12300,0},{-58210,-11200,0},{-58105,-9050,0},{-58050,-7810,0}};
    inline static const FVector SpitalLine[]={{-80247,-13737,0},{-74000,-15644,0},{-64000,-17992,0}};
    inline static const FVector MarktLine[]={{-56000,-17328,0},{-50000,-15997,0},{-46000,-15310,0},{-40000,-14944,0},{-36000,-15026,0}};
    inline static const FVector KramLine[]={{-26000,-15635,0},{-20000,-15391,0},{-4000,-15440,0},{0,-15634,0},{8000,-16675,0},{12000,-17346,0},{20000,-19743,0},{26000,-22100,0},{28000,-22735,0}};
    inline static const FVector Alley1[]={{-85160,-29020,0},{-82900,-28861,0},{-80000,-28340,0},{-70000,-26582,0},{-65000,-24954,0}};
    inline static const FVector Alley2[]={{-55000,-27980,0},{-47500,-25996,0},{-42500,-25129,0},{-40000,-24662,0}};
    inline static const FVector Alley3[]={
        {-85430,-10020,0},{-85100,-9100,0},{-84700,-8630,0},{-84100,-8400,0},{-83340,-8410,0},
        {-80000,-8652,0},{-77100,-8848,0},{-75000,-8991,0},{-73300,-9020,0},{-71300,-8980,0},
        {-68600,-8980,0},{-65000,-8938,0},{-62830,-8890,0},{-61980,-8830,0},{-61300,-8520,0},
        {-60900,-8149,0},{-60800,-7336,0}};
    inline static const FVector Alley4[]={{-51000,-8150,0},{-42500,-8077,0},{-37500,-8328,0}};
    inline static const FVector Alley5[]={{-24000,-21173,0},{-18000,-21164,0},{-12000,-21384,0},{-4000,-21202,0},{0,-21814,0},{6000,-22384,0},{8000,-22446,0},{12000,-23084,0},{18000,-25004,0},{20000,-25411,0},{24000,-26607,0}};
    inline static const FVector Alley6[]={{-26000,-9710,0},{-18000,-9812,0}};
    inline static const FVector Alley7[]={{5000,-10600,0},{8000,-10949,0},{12000,-11676,0},{18000,-13196,0},{20000,-13929,0},{22000,-14969,0},{26000,-16692,0},{28000,-17900,0}};
    inline static const FVector TramRoute[]={
        {-92508,-9577,4246},{-95400,-8596,4248},{-98000,-7910,4234},{-100500,-7340,4219},{-103500,-6560,4210},
        {-104700,-6220,4204},{-105208,-6028,4194},{-105676,-5752,4186},{-106090,-5400,4176},{-106438,-4984,4164},
        {-106711,-4514,4147},{-106899,-4004,4133},{-107132,-3157,4110},{-108000,0,4008},{-108447,1624,3959},
        {-109100,4000,3888},{-109650,6000,3828},{-110200,8000,3766}};
    inline static const FVector RoadRoute[]={
        {-111723,-16864,4665},{-110900,-14000,4492},{-110350,-12000,4360},{-109800,-10000,4255},
        {-109250,-8000,4194},{-108900,-7060,4169},{-108100,-6620,4181},{-107300,-5940,4189},{-106980,-5300,4179}};
    // Local XY in centimetres. Only the host triangle supplies the height.
    // Each end is surveyed independently of the road paint and the foliage mask.
    inline static const FVector NydeggGasse[]={
        {28000,-22735,0},{29000,-23053,0},{30400,-23260,0},{32000,-23060,0},{35100,-22725,0},
        {37900,-22419,0},{40840,-22113,0}};
    inline static const FVector NydeggStalden[]={
        {31100,-23980,0},{31600,-24400,0},{33000,-24400,0},{34000,-24500,0},{35500,-24840,0},
        {36750,-25375,0},{37325,-25930,0},{37950,-27150,0},{39075,-28920,0},{40260,-30310,0},
        {41590,-31005,0},{42580,-31095,0},{43850,-30905,0},{44820,-30650,0},{45675,-30377,0},
        {46490,-30344,0}};
    inline static const FVector Matte[]={
        {45110,-29950,0},{46100,-28400,0},{46630,-27430,0},{46855,-26470,0},{46815,-24550,0},
        {46490,-22700,0},{46300,-21400,0},{45830,-20400,0},{45438,-19129,0},{44210,-17150,0},
        {42500,-14675,0},{40102,-11940,0},{38650,-10960,0},{37400,-10350,0},{35900,-9400,0},
        {35100,-8100,0},{32200,-6200,0},{29651,-4488,0}};
    inline static const FVector ThunAchse[]={
        {-21528,25200,0},{-21279,26562,0},{-21137,27147,0},{-20931,27714,0},{-20663,28254,0},
        {-20337,28760,0},{-19956,29227,0},{-19525,29649,0},{-19050,30020,0},{-18537,30335,0},
        {-13000,33325,0},{-9000,35485,0},{-4000,38185,0},{0,40345,0},{4000,42505,0},
        {7400,44341,0},{11500,46555,0},{16000,48985,0},
        {23000,52765,0},{31000,57085,0},{39000,61405,0},{49400,67021,0},
        {50400,67501,0},{51400,67840,0},{52450,68070,0},{55500,68650,0}};
    inline static const FVector HelvetiaAchse[]={
        {-12406,33646,0},{-11605,38100,0},{-10634,43500,0},{-9620,49200,0},{-8560,55000,0}};
    // Monbijoustrasse. Local survey centreline, downhill to uphill.
    inline static const FVector MonbijouTram[]={
        {-122823,58000,0},{-121993,64800,0},{-121261,70800,0},{-118370,94500,0},
        {-117842,98000,0},{-117232,103000,0},{-117028,104500,0},{-116761,106000,0},{-115693,112000,0}
    };
    inline static const FVector WabTram[]={
        {-29250,180740,0},{-28150,182370,0},{-26700,183720,0},{-24700,184990,0},{-21100,187090,0},
        {-17400,189060,0},{-14500,190600,0},{-11500,191950,0},{-9570,193100,0},{-5750,196540,0}};
    inline static const FVector WabKirch[]={
        {-32250,187960,0},{-27800,190830,0},{-20900,195310,0},{-14350,200050,0}};
    inline static const FVector WabDorf[]={
        {-28150,182370,0},{-32250,187960,0},{-34100,192500,0},{-36300,197800,0},
        {-36940,199121,0},{-37443,200440,0},{-37516,200609,0}};
    // The missing section between the two approaches is the sloped bridge deck.
    inline static const FVector ManiMatter[]={
        {-39776,203982,0},{-39940,204075,0},{-40319,204457,0},{-41095,205233,0},
        {-41811,206026,0},{-42341,206753,0}};
    inline static const FVector WeissenWest[]={
        {-180936,88545,0},{-182662,87325,0},{-183879,86442,0},{-185094,85555,0},
        {-186746,84425,0},{-190121,82278,0},{-191816,81216,0}};
    inline static const FVector WeissenOst[]={
        {-180936,88545,0},{-180633,89064,0},{-180403,89530,0},{-179831,90320,0},
        {-178601,91929,0},{-177040,93882,0}};
    inline static const FVector WabPath[]={
        {-20400,205200,0},{-19100,205200,0},{-18180,205290,0},{-17365,204900,0},{-16800,204150,0}};
    inline static const FVector WabWald[]={
        {-16800,204150,0},{-14350,200050,0},{-13382,198047,0},{-10200,193970,0},{-9570,193100,0}};
    inline static const FVector Suedbahnhof[]={
        {-162785,117819,0},{-160691,116229,0},{-154080,111210,0},{-151133,108973,0},{-148744,107159,0}};
    inline static const FVector Weissenplatz[]={
        {-162785,117819,0},{-163263,117190,0},{-163639,116898,0},{-164111,116834,0},{-164552,117014,0},
        {-164844,117390,0},{-164908,117862,0},{-164728,118303,0},{-163887,119412,0},{-163510,119703,0},
        {-163039,119768,0},{-162598,119588,0},{-162306,119212,0},{-162241,118740,0},{-162421,118299,0},{-162785,117819,0}};
    inline static const FVector MarziliUfer[]={
        {-50885,38892,0},{-50980,39600,0},{-51195,41600,0},{-51265,42800,0},{-51525,43900,0},
        {-51740,45100,0},{-51810,46110,0},{-51930,46896,0},{-52136,47335,0},{-52400,47795,0},{-52520,49000,0},{-52605,50080,0},{-52815,51000,0},
        {-53150,52500,0},{-53400,54500,0},{-53550,55700,0},{-53730,57000,0},{-53900,58650,0},
        {-53755,59800,0},{-53770,60400,0},{-53890,60870,0},{-54530,61510,0},{-55050,62550,0},
        {-55200,63800,0},{-55680,65100,0},{-55610,66600,0},{-55665,67620,0},{-55940,67880,0},{-56360,67860,0},
        {-56750,68200,0},{-56630,68880,0},{-56520,70020,0},{-56790,72300,0},{-56960,73900,0},{-56980,75420,0},{-57200,77300,0}};
    inline static const FVector SchanzenLine[]={
        {-114856,-28137,0},{-116610,-34450,0},{-117570,-37900,0},{-118820,-42400,0},{-119360,-43460,0},
        {-121035,-45090,0},{-122700,-47050,0},{-124730,-49150,0}};
    inline static const FVector HochschulLine[]={
        {-115600,-37400,0},{-112000,-37750,0},{-107000,-38500,0},{-104000,-39150,0},{-102450,-39700,0},
        {-100500,-41300,0},{-98600,-43000,0}};
    inline static const FVector Effinger[]={
        {-110200,8000,0},{-110232,8116,0},{-110304,8312,0},{-110408,8493,0},{-110542,8654,0},
        {-110701,8791,0},{-110880,8898,0},{-111075,8974,0},{-111280,9016,0},{-111489,9023,0},
        {-113000,8966,0},{-119600,8666,0},{-127800,8230,0},{-133000,7904,0},{-138900,7598,0},
        {-145800,7239,0},{-150000,7020,0}};
    inline static const FVector EffingerWest[]={
        {-150000,7020,0},{-152100,6910,0},{-154000,6900,0},{-156000,7075,0},{-160000,7510,0},
        {-166700,8070,0},{-170330,8433,0},{-171200,8520,0},{-174000,8855,0},{-181000,9650,0},{-187000,10235,0},{-188200,10365,0}};
    inline static const FVector Laupen[]={
        {-108900,-7060,0},{-111600,-7120,0},{-119500,-7580,0},{-128900,-8140,0},{-134000,-8500,0},
        {-143900,-9075,0},{-148000,-9200,0},{-154000,-9510,0},{-157000,-9800,0},{-159000,-10180,0},
        {-161000,-10650,0},{-163000,-11300,0},{-165300,-12180,0},{-167600,-13220,0},{-169000,-13900,0},
        {-170800,-14750,0},{-172800,-15440,0},{-174000,-15790,0},{-175635,-16040,0}};
    inline static const FVector InselZufahrt[]={
        {-171200,8520,0},{-171610,4450,0},{-172275,410,0},{-172815,-2680,0},{-173490,-6000,0},
        {-174360,-10600,0},{-174920,-13440,0},{-175120,-15120,0},{-175300,-15600,0},{-175635,-16040,0},
        {-176060,-16305,0},{-176515,-16470,0},{-179150,-17200,0},{-180580,-17800,0},{-181020,-17940,0},
        {-181460,-17920,0},{-181880,-17740,0},{-182190,-17430,0},{-182370,-17000,0},{-182520,-16530,0},
        {-182840,-15880,0},{-183270,-15360,0},{-183900,-14960,0},{-187480,-13340,0},{-192300,-11200,0},{-196000,-9600,0}};
    inline static const FVector Bundesgasse[]={
        {-110880,8898,0},{-109300,8720,0},{-108000,8340,0},{-105000,7445,0},{-102000,6580,0},
        {-99500,5830,0},{-97500,5325,0},{-95000,4840,0},{-91800,4090,0},{-88200,3210,0},
        {-85500,2420,0},{-84300,1960,0},{-82800,1595,0},{-81000,1340,0},{-78000,665,0},
        {-73700,-381,0},{-69100,-1518,0},{-65500,-2390,0},{-62700,-3070,0},{-61240,-3430,0}};
    inline static const FVector EichUfer[]={
        {-46916,138013,0},{-44860,140255,0},{-42100,142950,0},{-39500,144925,0},{-37600,146110,0},
        {-34000,148175,0},{-32100,148905,0},{-31400,149355,0},{-27750,150930,0},{-25400,151340,0},
        {-21800,152220,0},{-19600,152870,0},{-14700,153648,0},{-12900,154350,0},{-9400,154640,0},
        {-6200,154820,0},{-3020,154950,0},{-1050,154870,0},{480,154715,0},{1740,154635,0},{2300,154945,0},
        {3000,155400,0},{4100,155030,0},{6200,154500,0},{9000,153700,0},{11700,152650,0},
        {15300,151200,0},{18300,148670,0},{21100,146610,0},{23600,145480,0},{25200,144540,0},
        {26900,143760,0},{30000,142850,0},{33400,140450,0},{36000,138900,0},{39500,136800,0},
        {42100,135650,0},{45000,134840,0},{47800,134510,0}};
    inline static const FVector EichKies[]={
        {43150,135245,0},{43000,134705,0},{43000,133210,0}};
    inline static const FVector EichZugang[]={
        {26900,143760,0},{27200,145370,0},{28200,147550,0},{28100,149970,0},{28000,150400,0}};
    inline static const FVector TierparkUfer[]={
        {-43500,130970,0},{-42200,132150,0},{-40700,134450,0},{-38600,136940,0},{-36700,138650,0},{-34500,139870,0},{-32000,141350,0},{-30650,142410,0},{-28200,143200,0},{-26400,143970,0},{-24400,144500,0},{-22500,145060,0},{-20400,145630,0},{-18200,146240,0}
    };
    inline static const FVector EigerTram[]={
        {-158565,57120,0},{-157273,61847,0}
    };
    inline static const FVector EigerWest[]={
        {-160068,56494,0},{-158486,62282,0}
    };
    inline static const FVector Rosenweg[]={
        {65091,-49068,0},{65375,-48574,0},{65657,-48193,0},{66330,-47138,0},{66733,-46469,0},{67086,-46025,0},{67340,-45620,0},{67640,-45020,0},{67820,-44300,0},{67980,-43500,0},{68132,-42500,0},{68262,-41500,0},{68340,-40550,0}
    };
    inline static const FVector Brueckenstrasse[]={
        {-52995,20090,0},{-54200,20250,0},{-57300,20680,0},{-59300,20950,0},{-61700,21240,0},{-63900,21530,0}
    };
    inline static const FVector Aarstrasse[]={
        {-49200,14800,0},{-50350,16400,0},{-51250,17750,0},{-51630,18500,0},{-51916,19252,0}
    };
    inline static const FVector DalmaziWest[]={
        {-51454,20288,0},{-50800,20540,0},{-49000,21400,0}
    };
    inline static const FVector MarziliSued[]={
        {-52570,20710,0},{-53620,22600,0},{-54390,24200,0},{-55205,26000,0},{-56230,28200,0},{-57310,30300,0},{-58990,33800,0}
    };
    inline static const FVector MarziliKreis[]={
        {-51567,20000,0},{-51579,20123,0},{-51615,20242,0},{-51674,20352,0},{-51752,20448,0},{-51848,20526,0},{-51958,20585,0},{-52077,20621,0},{-52200,20633,0},{-52323,20621,0},{-52442,20585,0},{-52552,20526,0},{-52648,20448,0},{-52726,20352,0},{-52785,20242,0},{-52821,20123,0},{-52833,20000,0},{-52821,19877,0},{-52785,19758,0},{-52726,19648,0},{-52648,19552,0},{-52552,19474,0},{-52442,19415,0},{-52323,19379,0},{-52200,19367,0},{-52077,19379,0},{-51958,19415,0},{-51848,19474,0},{-51752,19552,0},{-51674,19648,0},{-51615,19758,0},{-51579,19877,0},{-51567,20000,0}
    };
    inline static const FVector KornTram[]={
        {-29631,-31080,0},{-29760,-30500,0},{-31095,-24500,0},{-31865,-21000,0},{-32530,-18100,0},
        {-32830,-16800,0},{-32924,-16100,0},{-32950,-15600,0},{-32950,-15100,0}};
    inline static const FVector CasinoTram[]={
        {-32950,-15100,0},{-32950,-12400,0},{-32950,-11500,0},{-32891,-10712,0},{-32766,-10035,0},
        {-32576,-9449,0},{-32324,-8937,0},{-32011,-8478,0},{-31640,-8054,0},{-31166,-7464,0},
        {-30771,-6813,0},{-30436,-6122,0},{-30142,-5412,0},{-29870,-4704,0},{-29600,-4020,0},
        {-29365,-3478,0},{-29094,-3030,0},{-28790,-2656,0},{-28465,-2307,0},{-28155,-1985,0},
        {-27880,-1675,0},{-27620,-1396,0},{-27385,-1115,0},{-27156,-854,0},{-26952,-594,0},
        {-26699,-369,0},{-26440,-150,0},{-26229,21,0},{-26121,171,0},{-26082,323,0}};
    inline static const FVector Schwarztor[]={
        {-187260,21465,0},{-181860,21480,0},{-175000,21605,0},{-171800,21570,0},{-167655,21250,0},{-166320,21425,0},
        {-164900,21700,0},{-161700,22310,0},{-156800,23240,0},{-151300,24280,0},{-148560,24796,0},{-146587,25138,0}};
    inline static const FVector Brunnhof[]={{-187260,21465,0},{-186782,26985,0}};
    inline static const FVector Brunnmatt[]={{-188200,10365,0},{-187955,13435,0},{-187620,17305,0},{-187260,21465,0}};
    inline static const FVector Philosophenweg[]={
        {-161760,48710,0},{-160930,48790,0},{-158920,49120,0},{-157580,49242,0},{-156463,49277,0},
        {-154900,49346,0},{-153137,49557,0},{-151420,49612,0},{-150025,49663,0}};
    inline static const FVector Ziegler[]={
        {-170330,8433,0},{-169546,12430,0},{-168272,18400,0},{-166865,24900,0},{-165688,30400,0},
        {-164150,37850,0},{-162724,44200,0},{-161527,49800,0},{-160708,53700,0},{-160401,55275,0},{-160068,56494,0}};
    inline static const FVector Belp[]={
        {-137462,7673,0},{-137780,7679,0},{-138095,7732,0},{-138398,7829,0},{-138684,7969,0},
        {-138947,8149,0},{-139181,8365,0},{-139381,8612,0},{-139544,8886,0},{-140651,11101,0},
        {-142480,15324,0},{-146160,24084,0},{-148413,29645,0},{-149170,31497,0},{-151432,37054,0},
        {-155242,46301,0},{-158088,53240,0},{-158596,54653,0},{-158725,55247,0},{-158770,55767,0},
        {-158739,56210,0},{-158680,56664,0},{-158565,57120,0}};
    inline static const FVector KleineWeg[]={
        {-88370,3810,0},{-88171,5353,0},{-87272,5818,0},{-86618,6569,0},
        {-86526,7526,0},{-86550,8465,0},{-85714,8631,0},{-84697,8717,0},
        {-83480,8790,0},{-82970,9200,0},{-83020,9700,0},{-83278,10465,0},{-83824,11175,0},
        {-84293,11621,0},{-84978,12329,0},{-85174,13111,0},{-85186,13638,0},{-84970,14205,0}};
    inline static const FVector Schwarzenburg[]={
        {-158486,62282,0},{-158343,62805,0},{-158080,63430,0},{-157800,64050,0},{-157540,64780,0},
        {-157420,65400,0},{-157395,65900,0},{-157397,66420,0},{-157525,66990,0},{-157770,67474,0},
        {-158212,67906,0},{-159209,68700,0},{-160715,70150,0},{-162567,71621,0},{-164621,73137,0},
        {-167086,74827,0},{-170019,76606,0},{-172974,78045,0},{-174407,78916,0},{-175562,80054,0},
        {-176661,81355,0},{-177700,83042,0},{-178885,85436,0},{-180245,87774,0},{-181591,89275,0},{-182936,90775,0}};
    inline static constexpr double SchwarzenZ[]={2495,2515,2540,2571,2604,2638,2669,2698,2730,2759,2797,2879,3019,3171,3335,3524,3723,3903,3990,4077,4163,4280,4423,4536,4559,4535};
    static_assert(UE_ARRAY_COUNT(Schwarzenburg)==UE_ARRAY_COUNT(SchwarzenZ));
    inline static const FVector Waisenplatz[]={
        {-64000,-17992,0},{-62550,-18332,0},{-62290,-18424,0},{-62070,-18564,0},{-61894,-18751,0},
        {-61770,-18971,0},{-61704,-19207,0},{-61520,-20400,0},{-61330,-22150,0},{-60750,-24500,0},
        {-59880,-27000,0},{-58900,-29800,0},{-57370,-33400,0},{-55810,-37210,0}};
    inline static const FVector Hodler[]={
        {-55810,-37210,0},{-56920,-38300,0},{-57220,-38730,0},{-57380,-39200,0},{-57480,-40050,0},
        {-57660,-40800,0},{-58030,-41410,0},{-59070,-42258,0},{-60800,-43631,0},{-63000,-45556,0},
        {-65500,-47760,0},{-66750,-48600,0}};
    inline static const FVector MfKHof[]={
        {-10400,48529,0},{-11429,48712,0},{-12188,49010,0},{-12556,49228,0},
        {-12987,49630,0},{-13367,50063,0},{-13550,50508,0},{-13637,50870,0},
        {-13639,51087,0},{-13604,51284,0}};
    inline static const FVector Bernastrasse[]={
        {-20931,27714,0},{-22150,29220,0},{-23400,31200,0},{-24260,32900,0},
        {-24700,33800,0},{-25320,34520,0},{-26380,35400,0},{-26730,35780,0},
        {-26930,36170,0},{-26970,36660,0},{-26758,38029,0},{-26200,41231,0},
        {-25658,44293,0},{-25300,46566,0},{-25032,48255,0},{-24796,49117,0},
        {-24506,50731,0},{-23973,53866,0}};
    inline static const FVector Bollwerk[]={
        {-85833,-20615,0},{-85678,-20653,0},{-85511,-20706,0},{-85352,-20781,0},
        {-85204,-20875,0},{-85070,-20988,0},{-84952,-21117,0},{-84852,-21261,0},
        {-84771,-21416,0},{-84711,-21581,0},{-84674,-21752,0},{-84659,-21927,0},
        {-84666,-22102,0},{-84697,-22275,0},{-85210,-25000,0},{-85600,-27000,0},
        {-85800,-29000,0},{-85800,-30100,0},{-85680,-32200,0},
        {-85430,-36000,0},{-85180,-39000,0},{-84930,-42000,0},{-84750,-45000,0},{-84500,-48300,0},{-84380,-49300,0},{-84248,-50400,0}};
    inline static const FVector Aarbergergasse[]={
        {-85180,-39000,0},{-80100,-37240,0},{-77600,-35900,0},{-74400,-34780,0},{-72000,-34180,0},
        {-68800,-33540,0},{-67800,-33315,0},{-64000,-32100,0},{-61600,-31230,0},{-58900,-29800,0}};
    struct FDistrictRoad {
        TConstArrayView<FVector> Route;
        int Mode;
        double Outer;
        FBox2D Extent{ForceInit};
        FDistrictRoad(TConstArrayView<FVector> Points,int Kind,double Width):Route(Points),Mode(Kind),Outer(Width){
            for(const auto& Point:Points)Extent+=FVector2D(Point.X,Point.Y);
        }
        bool Near(double X,double Y,double Extra=0.) const {
            const double D=(Mode==34?1040.:Outer)+Extra;
            return X>=Extent.Min.X-D && Y>=Extent.Min.Y-D && X<=Extent.Max.X+D && Y<=Extent.Max.Y+D;
        }
        double Carriage(double Easting) const {
            switch(Mode){
            case 33:return 420.;
            case 12:return 450.; // Nydeggasse
            case 13:return Easting<34000.?180.:300.;
            case 14:return 211.; // Gerberngasse
            case 15:return Easting< -18537.?420.:Easting< -13000.?325.:470.;
            case 16:return 410.;
            case 42:return 480.;
            case 43:return 345.;
            case 17:return 470.;
            case 18:case 19:return 300.;
            case 21:return 275.;
            case 25:return 440.;
            case 26:return 370.;
            case 28:return 365.;
            case 40:return 310.;
            case 37:return 341.;
            case 35:return 465.;
            case 34:return Easting<=-178885.?580.:345.;
            case 44:return 250.;
            case 45:return Easting>=-182662.?625.:575.;
            case 46:return 450.;
            case 29:return 455.;
            case 30:return 260.;
            default:return Outer;
            }
        }
    };
    static TConstArrayView<FDistrictRoad> DistrictRoads(){
        static const FDistrictRoad Roads[]={
            {Schwarztor,26,530},{Brunnmatt,26,535},{Brunnhof,43,750},
            {Philosophenweg,20,235},
            {Ziegler,26,565},
            {Belp,28,530},
            {KornTram,33,1320},
            {CasinoTram,33,490},
            {NydeggGasse,12,650},
            {NydeggStalden,13,300},
            {Matte,14,275},
            {ThunAchse,15,810},
            {MfKHof,20,210},
            {Bollwerk,38,865},
            {Bernastrasse,26,530},
            {HelvetiaAchse,16,680},
            {MonbijouTram,42,840},
            {WabTram,17,740},
            {WabKirch,18,450},
            {WabDorf,19,450},{ManiMatter,44,500},
            {WabPath,20,120},
            {WabWald,21,395},
            {Suedbahnhof,40,545},{Weissenplatz,41,215},
            {MarziliUfer,22,108},
            {SchanzenLine,23,544},
            {HochschulLine,24,275},
            {Effinger,25,800},
            {EffingerWest,25,610},
            {Aarbergergasse,39,340},
            {Waisenplatz,36,715},
            {Hodler,37,525},
            {Laupen,35,725},
            {InselZufahrt,26,565},
            {KleineWeg,22,119},
            {Bundesgasse,26,770},
            {EichUfer,22,108},
            {EichKies,24,125},
            {EichZugang,24,95},
            {TierparkUfer,27,150},
            {EigerTram,28,660},
            {EigerWest,29,620},
            {Schwarzenburg,34,490},{WeissenWest,45,820},{WeissenOst,46,720},
            {Rosenweg,22,110},
            {Brueckenstrasse,30,390},
            {Aarstrasse,30,390},
            {DalmaziWest,30,390},
            {MarziliSued,30,350},
            {MarziliKreis,31,278}
        };
        return MakeArrayView(Roads);
    }
    static bool InRoad(const FVector& Q,double Buffer){
        for(const auto& Road:DistrictRoads()){
            if(!Road.Near(Q.X,Q.Y,Buffer))continue;
            for(int K=1;K<Road.Route.Num();++K){
                const FVector& A=Road.Route[K-1]; const FVector D=Road.Route[K]-A;
                const double U=FMath::Clamp(((Q-A)|D)/D.SizeSquared2D(),0.,1.);
                if(FVector::DistSquared2D(Q,A+D*U)<FMath::Square(Road.Carriage(A.X)+Buffer))return true;
            }
        }
        return false;
    }
    struct FPavementSite { double E,S,H,Yaw; const TCHAR* Key; int W,L; };
    static TConstArrayView<FPavementSite> PavementSites(){
        // Author these once in survey coordinates. Each shoe-sized receiver
        // follows its own triangle, never a passing car, pedestrian or kerb.
        static constexpr FPavementSite Sites[]={
            // Kornhaus apron, Gerberngasse patch and the covered arcade approach.
            {-32772,-22468,3848.32,12,TEXT("PaverCracked_02"),65,56},
            {-32144,-26739,3877.38,-62,TEXT("CoffeeStain_03"),58,43},
            {40950,-9111,-33.945,44,TEXT("SeamRepair_01"),76,44},
            {-71168,-34141,4045.36,13,TEXT("GumStains_03"),57,42},
            // Eigerstrasse and western bridge approach
            {-136629,68140,2134,25,TEXT("SeamRepair_01"),104,72},
            {-132985,70262,2114.7,25,TEXT("GrimeCurbLine_01"),145,26},
            {-127669,70705,2088.32,25,TEXT("PatchOverlap_02"),104,72},
            {-124937,73591,2069.5,25,TEXT("TyreTreadPair_02"),104,72},
            {-105386,77458,2238.44,-3,TEXT("GrimeCurbLine_01"),138,37},
            {-99630,75864,2145.14,-3,TEXT("TyreTreadPair_02"),155,78},
            {-93710,76844,2051.37,-3,TEXT("SeamRepair_01"),132,85},
            {-89112,75076,1963.44,-3,TEXT("PatchOverlap_02"),108,64},
            // Arcades, school forecourt, restaurant approaches and garden walls
            {-75110,-15896,4160.8,-13,TEXT("GumStains_02"),59,45},
            {30793,-3680,-18.42,-31,TEXT("ChalkHopscotch_02"),161,84},
            {-88443,118080,1904,65,TEXT("PaverCracked_02"),78,61},
            {-163008,117027,4899.36,5,TEXT("LeafPile_02"),73,58},
            {-154929,-42786,5944.03,46,TEXT("LeafPile_03"),64,52},
            {-149344,-31173,4456.47,-32,TEXT("LeafScatter_03"),83,74},
            {-11552,33411,3060.85,16,TEXT("CoffeeStain_03"),38,38},
            {-93300,-10577,4223.27,-13,TEXT("DrainChannel_03"),80,23},
            {-92062,13903,3687.28,31,TEXT("PaverCracked_01"),75,65},
            {-38956,-3254,4190.22,0,TEXT("RustRing_01"),31,31},
            {-116728,110513,3064.47,-7,TEXT("CoffeeStain_01"),39,38},
            {-67011,-49605,3525.03,-36,TEXT("GumStains_03"),52,47},
            // Tychweg
            {16690,3840,40,-16,TEXT("PaverCracked_03"),86,67},
            {20985,2200,29.18,-35,TEXT("RustRing_01"),37,37},
            {25000,-1055,16.8,-36,TEXT("ManholeRound_02"),65,65},
            // Badgasse
            {8100,4230,101.5,2,TEXT("DrainChannel_02"),78,22},
            // Schwarztor
            {-149807,24103,2542.55,16,TEXT("LeafScatter_02"),104,80},
            {-162556,21689,2624.97,12,TEXT("LeafScatter_03"),104,80},
            {-179396,21975,2779.57,8,TEXT("LeafScatter_01"),104,80},
            // Brunnmatt
            {-187917,19118,2877.46,78,TEXT("GumStains_03"),61,55},
            {-188606,10969,2979.98,80,TEXT("ConcreteCrack_01"),81,70},
            // Brunnhof
            {-186571,24061,2798.9,90,TEXT("MudSplash_02"),73,59},
            // Ziegler
            {-167693,23283,2660.08,78,TEXT("LeafScatter_01"),104,80},
            {-164254,39521,2503.84,74,TEXT("LeafScatter_01"),104,80},
            {-165891,31730,2604.55,75,TEXT("LeafPile_01"),87,65},
            // Belp
            {-156292,50039,2453.62,108,TEXT("LeafScatter_01"),104,80},
            {-152224,40151,2449.21,105,TEXT("LeafScatter_01"),104,80},
            {-144989,20142,2574.48,106,TEXT("LeafPile_01"),87,65},
            {-149818,34277,2453.62,115,TEXT("LeafPile_01"),87,65},
            // NydeggGasse
            {34346,-23360,2206.16,0,TEXT("LeafPile_01"),87,65},
            {40073,-22746,2044.38,2,TEXT("LeafScatter_01"),104,80},
            // Bernastrasse
            {-25416,43077,2833.64,86,TEXT("PaperLitter_02"),42,41},
            {-23020,29754,3087.5,114,TEXT("CoffeeStain_02"),29,29},
            // HelvetiaAchse
            {-10720,46027,3051.61,87,TEXT("LeafScatter_02"),104,80},
            {-8439,52729,3041.53,74,TEXT("ConcreteCrack_02"),81,70},
            // WabTram
            {-15246,189539,5112.71,26,TEXT("LeafScatter_03"),104,80},
            {-26242,184707,5118.99,32,TEXT("LeafScatter_03"),104,80},
            // WabKirch
            {-23926,192898,5258.73,37,TEXT("LeafScatter_02"),104,80},
            {-29648,190084,5332.52,28,TEXT("LeafScatter_02"),104,80},
            // WabDorf
            {-35262,194321,5760.94,121,TEXT("MudSplash_02"),73,59},
            {-31347,186095,5263.45,133,TEXT("PaverCracked_03"),81,70},
            // Suedbahnhof
            {-152816,110787,4424.14,-30,TEXT("LeafPile_01"),87,65},
            {-158049,114760,4687.69,-35,TEXT("LeafScatter_01"),104,80},
            // Effinger
            {-118383,8163,3534.14,-177,TEXT("RootHeave_02"),97,80},
            {-114408,8344,3632.36,-173,TEXT("LeafPile_01"),87,65},
            {-123249,7914,3403.69,-171,TEXT("LeafPile_01"),87,65},
            // EffingerWest
            {-167836,7656,2847.93,172,TEXT("LeafScatter_02"),104,80},
            {-160957,7063,2805.58,169,TEXT("LeafScatter_02"),104,80},
            {-150887,6448,2821.3,-169,TEXT("LeafScatter_03"),104,80},
            // Hodler
            {-64363,-46180,3617.47,-140,TEXT("RustRing_01"),35,35},
            {-59518,-43167,3735.48,-136,TEXT("RustRing_01"),35,35},
            // Laupen
            {-137712,-8132,3891.63,-180,TEXT("LeafScatter_02"),104,80},
            {-156173,-9135,3904.48,-175,TEXT("LeafScatter_03"),104,80},
            {-162216,-10433,3949.81,-170,TEXT("LeafScatter_03"),104,80},
            {-172019,-14555,4059.26,-158,TEXT("PaverCracked_03"),81,70},
            {-118698,-8117,4036.87,-184,TEXT("MudSplash_02"),73,59},
            // InselZufahrt
            {-172417,2427,3196.68,-94,TEXT("RootHeave_02"),97,80},
            {-173137,-6647,3711.7,-93,TEXT("LeafScatter_03"),104,80},
            {-171878,6451,2930.7,-90,TEXT("RootHeave_02"),97,80},
            // Bundesgasse
            {-79324,1463,4117.15,-6,TEXT("RootHeave_02"),97,80},
            {-100651,6684,3916.23,-24,TEXT("RootHeave_02"),97,80},
            {-64557,-3121,4239.34,-18,TEXT("RootHeave_02"),97,80},
            {-89786,4100,4028.5,-18,TEXT("RootHeave_02"),97,80},
            // EigerTram
            {-158835,57964,2412.98,68,TEXT("PaverCracked_03"),81,70},
            // EigerWest
            {-159159,61858,2470.75,82,TEXT("PaverCracked_03"),81,70},
            // WeissenWest
            {-190988,82588,4836.72,-145,TEXT("PaverCracked_03"),81,70},
            {-181550,87227,4561.21,-153,TEXT("MudSplash_02"),73,59},
            // WeissenOst
            {-178509,91115,4566,50,TEXT("PaperLitter_02"),42,41},
            // Brueckenstrasse
            {-55152,20054,228.59,180,TEXT("PaperLitter_02"),42,41},
            {-59827,21341,252.05,181,TEXT("GumStains_03"),61,55},
            // Aarstrasse
            {-50099,15495,224.71,124,TEXT("RustRing_01"),35,35},
            // DalmaziWest
            {-50146,20492,316.56,32,TEXT("PaverCracked_03"),63,55},
        };
        return MakeArrayView(Sites);
    }
    static bool HasPatina(int32 X,int32 Y){
        for(const auto& Mark:PavementSites())
            if(Mark.E>=X && Mark.E<X+12600 && Mark.S>=Y && Mark.S<Y+12600)return true;
        return false;
    }
    static bool PaintCell(int32 X,int32 Y){
        if(X==12600 && Y==12600)return true;
        if((Y==63000 || Y==75600) && X>=-151200 && X<=-88200)return true;
        if(X==-63000 && Y==50400)return true;
        if(Y==-12600 && (X==-201600 || X==-189000))return true;
        if((X==-50400 || X==-37800 || X==-25200 || X==-12600) && Y==63000)return true;
        if(Y==-50400 && (X==-75600 || X==-63000 || X==-126000))return true;
        if(X==37800 && Y==-37800)return true;
        if(X==-151200 && (Y==-12600 || Y==0))return true;
        if((X==-100800 && (Y==100800 || Y==113400)) || (X==-88200 && Y==113400))return true;
        if(Y==-50400 && (X==-113400 || X==-100800))return true;
        if((X==-50400 || X==-37800) && (Y==113400 || Y==126000))return true;
        if(X>=-113400 && X<=25200 && Y>=-37800 && Y<=0)return true;
        for(const auto& Road:DistrictRoads())if(Road.Near(X+6300.,Y+6300.,6790.))return true;
        return false;
    }
    // Anchor sparse wear to the owning cell. No collision, ticking or work on a dedicated server.
    void RoadWear(UProceduralMeshComponent* Mesh,int32 X,int32 Y){
        auto* Host=Mesh->GetOwner();
        auto Owns=[&](double E,double S){return E>=X && E<X+12600 && S>=Y && S<Y+12600;};
        struct FScrap { double E,S,H,Yaw,Nx,Ny,K; };
        static constexpr FScrap Scraps[]={
            {-9500,52475,3039.24,79.643,-.0267,-.0150,.37},
            {-18815,187705,5100.52,28.032,.0067,0,.42},
            {-116607,8301,3577.35,-177.397,-.0283,.0417,.34},
            {-79055,1344,4122.57,-12.680,-.0042,.0248,.40},
            {-157443,59608,2431.5,74.713,-.0485,-.0206,.38}};
        for(const auto& M:Scraps){
            if(!Owns(M.E,M.S))continue;
            auto* Paper=DistrictAsset<UStaticMesh>(WearPaths[0]);
            if(!Paper || !Usable(Paper->GetMaterial(0)))continue;
            const FQuat R=FRotationMatrix::MakeFromZY(FVector(M.Nx,M.Ny,1.),FRotator(0,M.Yaw,0).Vector()).ToQuat();
            auto* I=NewObject<UStaticMeshComponent>(Host);
            Host->AddInstanceComponent(I);I->SetupAttachment(Mesh);
            I->SetMobility(EComponentMobility::Static);I->SetStaticMesh(Paper);
            I->SetCollisionEnabled(ECollisionEnabled::NoCollision);I->SetCanEverAffectNavigation(false);
            I->SetGenerateOverlapEvents(false);I->SetCastShadow(false);
            I->SetCullDistance(2900.f);
            I->SetRelativeTransform(FTransform(R,FVector(M.E-X,M.S-Y,M.H)-R.RotateVector(Paper->GetBounds().Origin*M.K),FVector(M.K)));
            I->RegisterComponent();
        }
        auto* Base=Mesh->GetProcMeshSection(0); if(!Base)return;
        FCollisionQueryParams Ray; Ray.bTraceComplex=true; Ray.bReturnFaceIndex=true;
        for(const auto& Site:PavementSites()){
            if(!Owns(Site.E,Site.S))continue;
            FHitResult Hit;
            const FVector Q(Site.E,Site.S,Site.H);
            if(!Mesh->LineTraceComponent(Hit,Q+FVector(0,0,22),Q-FVector(0,0,22),Ray) ||
               Hit.FaceIndex<0 || Hit.FaceIndex>=Base->ProcIndexBuffer.Num()/3 ||
               Hit.ImpactNormal.Z<.992 || FMath::Abs(Hit.ImpactPoint.Z-Site.H)>2.)continue;
            const auto Basis=FRotationMatrix::MakeFromXZ(-Hit.ImpactNormal,FRotator(0,Site.Yaw,0).Vector());
            ApplyPatina(Host,Site.Key,Hit.ImpactPoint+Hit.ImpactNormal*1.2,Basis.Rotator(),
                        Site.W,Site.L,3.2,2,.78f);
        }
        // Selected local patches. Positions are dressing, not a municipal utility inventory.
        // Short traces are restricted to the original terrain section in the owning tile.
        struct FSurfaceMark { double E,S,H,Yaw; int Kind; };
        static const FSurfaceMark Marks[]={
            // Kornhausplatz, service covers on the footway and between the rails.
            {-32036,-24823,3862.565,12,1},{-31180,-24289,3821.945,12,0},
            // Schwarztor
            {-184051,21281,2817.5,0,1},{-176711,21703,2743.66,1,3},{-168644,21517,2664.68,-4,0},{-162435,22334,2630.99,10,0},{-152295,23906,2564.84,10,2},
            // Ziegler
            {-169981,11098,2814,78,2},{-168791,16511,2710.34,77,2},{-166887,23941,2641.1,77,2},{-165795,29286,2596.31,77,1},{-163301,42186,2487.49,77,2},{-162000,48405,2460.62,77,2},{-160349,54626,2421.51,78,0},
            // Brunnmatt
            {-188060,12468,2949.81,85,2},{-187450,19589,2862.08,85,0},
            // Brunnhof
            {-186980,24378,2795.95,85,0},
            // Bernastrasse
            {-23179,30546,3073.24,122,1},{-26734,37396,2908.42,81,0},{-26070,42676,2845.41,79,1},{-24744,50171,2774.73,79,0},
            // NydeggGasse
            {31191,-23319,2293.98,7,2},{36968,-22648,2127.24,6,0},
            // Matte
            {46959,-25656,96.11,91,0},{45499,-19737,-112.06,107,0},{41988,-13908,-56.26,131,1},{36952,-9923,-61.09,147,1},{31619,-5664,-56.1,146,1},
            // WabDorf
            {-29890,184995,5191.24,126,2},{-33415,190416,5471.95,112,3},{-35422,195374,5848.21,112,0},
            // Suedbahnhof
            {-155802,112700,4573.76,-37,1},{-150204,108490,4267.97,-37,0},
            // Aarstrasse
            {-50680,17154,233.49,123,0},
            // Brueckenstrasse
            {-55016,20473,234.27,172,0},{-60973,21304,249.47,173,3},
            // MarziliSued
            {-53885,23498,216.97,115,1},{-56691,29409,235.63,117,3},
            // Schwarzenburg
            {-160157,69845,2976.04,136,2},{-165792,73734,3415.9,145,3},{-170708,76762,3759.15,154,0},{-176130,80922,4127.16,130,0},{-179784,87260,4514,120,2},
            // Laupen
            {-110892,-7247,4146.2,-178,1},{-118101,-7632,4049.53,-176,0},{-124589,-8019,3981.3,-176,1},{-133163,-8264,3921.76,-175,0},{-141659,-9132,3887.63,-176,2},{-147127,-9357,3880.17,-178,0},{-153022,-9643,3893.68,-177,2},{-160331,-10322,3940.89,-166,2},{-166868,-13017,4002.43,-155,1},{-174698,-15761,4148.71,-171,0},
            // InselZufahrt
            {-171551,6267,2946.53,-95,2},{-172280,-736,3399.27,-99,1},{-173927,-9044,3808.07,-100,0},{-174864,-14550,4115.64,-96,0},{-179721,-17282,4375.77,-157,2},{-186077,-13826,4322.91,155,0},{-191566,-11658,4365.98,156,1},
            // Bundesgasse
            {-108608,8694,3787.4,-16,1},{-102634,6948,3905.58,-16,2},{-96747,5068,3966.23,-10,0},{-88835,3250,4041.98,-13,1},{-83760,1646,4082.09,-13,1},{-74625,-344,4184.22,-13,0},{-64771,-2387,4250.41,-13,0},
            // Hodler
            {-58520,-42016,3768.24,-140,0},{-64435,-46606,3613.83,-138,1},
            // EigerWest
            {-159640,58500,2422.27,74,0},
        };
        static const TCHAR* const Paints[]={TEXT("ManholeRound_01"),TEXT("ManholeRound_02"),
                                            TEXT("ManholeRound_03"),TEXT("Pothole_02")};
        for(const auto& Dot:Marks){
            if(!Owns(Dot.E,Dot.S))continue;
            const FVector Q(Dot.E,Dot.S,Dot.H);
            FHitResult H;
            if(!Mesh->LineTraceComponent(H,Q+FVector(0,0,22),Q-FVector(0,0,22),Ray) ||
               H.FaceIndex<0 || H.FaceIndex>=Base->ProcIndexBuffer.Num()/3 || H.ImpactNormal.Z<.98 ||
               FMath::Abs(H.ImpactPoint.Z-Dot.H)>4.)continue;
            const auto R=FRotationMatrix::MakeFromXZ(-H.ImpactNormal,FRotator(0,Dot.Yaw,0).Vector());
            const bool Split=Dot.Kind==3;
            const double W=Split?94.:74.+Dot.Kind*6.;
            ApplyPatina(Host,Paints[Dot.Kind],H.ImpactPoint+H.ImpactNormal*1.2,R.Rotator(),
                        W,Split?W*.81:W,3.2,2,Split?.56f:.91f);
        }
        for(const auto& R:DistrictRoads()){
            const int M=R.Mode;
            if(!R.Near(X+6300.,Y+6300.,6790.) || !(M==12||M==14||(M>=16&&M<=19)||M==21||M==25||M==26||M==28||M==30))continue;
            for(int J=1;J<R.Route.Num();++J){
                const FVector A=R.Route[J-1],D=R.Route[J]-A;
                const double L=D.Size2D();const int K=int(FMath::Abs(A.X*31+A.Y*17+M*43))%47;
                if(A.X<=-150000. && (M==25 || M==26))continue;
                if(L<2600.||(M==28&&A.Y<8612.)||(K>18&&K!=26))continue;
                const double S=K%2?1.:-1.;const FVector T=D.GetSafeNormal2D();
                const double U=485.+FMath::Fmod(FMath::Abs(A.X+A.Y+473.*S),615.)+(L>4050.?1980.:0.);
                const FVector Q=A+T*U+FVector(-T.Y,T.X,0.)*(S*(R.Carriage(A.X)-39.));
                if(!Owns(Q.X,Q.Y))continue;
                FHitResult H;
                if(!Mesh->LineTraceComponent(H,Q+FVector(0,0,13000),Q-FVector(0,0,5200),Ray)
                    || H.FaceIndex<0 || H.FaceIndex>=Base->ProcIndexBuffer.Num()/3 || H.ImpactNormal.Z<.98)continue;
                const bool Band=K%3!=0;
                auto* Mat=DistrictAsset<UMaterialInterface>(WearPaths[Band?1:2]);
                if(!Usable(Mat))continue;
                auto* Film=NewObject<UDecalComponent>(Host);
                Host->AddInstanceComponent(Film);Film->SetupAttachment(Mesh);
                Film->SetRelativeLocationAndRotation(H.ImpactPoint-FVector(X,Y,-1.1),FRotationMatrix::MakeFromXZ(-H.ImpactNormal,T*S).Rotator());
                Film->DecalSize=Band?FVector(4,9,60+K%15):FVector(4,18,22);
                Film->SetFadeScreenSize(.013f); Film->SetDecalMaterial(Mat);
                if(auto* Tint=Film->CreateDynamicMaterialInstance())Tint->SetScalarParameterValue(TEXT("OpacityMult"),Band?.18f:.24f);
                Film->RegisterComponent();
            }
        }
    }
    static void ShapeLines(FInkSlots& Marks,const TArray<FVector>& P,const TArray<int32>& Tris,int32 X,int32 Y)
    {
        // Consecutive faces tend to be adjacent on both survey grids. Build
        // bounds from the actual triangles, including shoreline cuts, once
        // per painted tile. Never reorder faces or assume a diagonal pattern.
        constexpr int32 BlockIndices=14*3;
        struct FInkBlock { FVector2D Centre,Half; };
        TArray<FInkBlock> InkBlocks;
        auto Segment=[&](FVector Start,FVector End,int Mode,double Entry=0.,double Exit=0.,const FDistrictRoad* Road=nullptr){
            // Bounds include the whole sports ground and the north return of the arcade.
            const bool BroadCourt=Mode>=709 && Mode<=740;
            const double Border=Mode==0?14000.:Mode==618?4420.:BroadCourt?4100.:(Mode==690 || Mode==691)?1670.:1450.;
            if(FMath::Min(Start.X,End.X)>X+12600.+Border || FMath::Max(Start.X,End.X)<X-Border ||
               FMath::Min(Start.Y,End.Y)>Y+12600.+Border || FMath::Max(Start.Y,End.Y)<Y-Border) return;
            const double Len=FVector::Dist2D(Start,End);
            const FVector BasePoint(Start.X-X,Start.Y-Y,0),Dir=(End-Start).GetSafeNormal2D(),Across(-Dir.Y,Dir.X,0);
            auto Site=[&](FVector Q){Q-=BasePoint;return FVector(FVector::DotProduct(Q,Dir),FVector::DotProduct(Q,Across),Q.Z);};
            const bool Sulgenau=Mode==42 && Start.Y==64800.;
            constexpr double ShopEdge=1150.; // east wall 1150.56–1150.81 cm from the track axis
            if(InkBlocks.IsEmpty() && !Tris.IsEmpty()){
                InkBlocks.Reserve(1+(Tris.Num()-1)/BlockIndices);
                for(int32 K=0;K<Tris.Num();){
                    const int32 Stop=K+FMath::Min(BlockIndices,Tris.Num()-K);
                    FBox2D Area(ForceInit);
                    for(;K<Stop;++K){
                        const FVector& Point=P[Tris[K]];
                        Area+=FVector2D(Point.X,Point.Y);
                    }
                    InkBlocks.Add(FInkBlock{Area.GetCenter(),Area.GetExtent()});
                }
            }
            const double Margin=!Road?0.:Road->Route.GetData()==MarziliUfer?48.:
                Sulgenau?ShopEdge-Road->Outer+8.:
                Mode==42 && Start.Y==106000.?212.:Mode==34 && Start.X<=-177700.?558.:8.;
            auto OutsideStamp=[&](double L,double R,double Lo,double Hi){
                if(!Mode && (Hi<300 || Lo>12900 || L>9800 || R< -3300))return true;
                if(Mode==605 && (Hi< -66. || Lo>66. || R< -18. || L>Len+18.))return true;
                if(Mode==682){
                    if(R< -2900 || L>1810 || Hi<100 || Lo>3130)return true;
                }else if(BroadCourt){
                    if(R< -1300 || L>Len+1300 || Hi< -3700 || Lo>3700)return true;
                }else if(Mode && (R< -520 || L>Len+520 || Hi<(Mode==618?-4420.:-1380.) || Lo>((Mode==690 || Mode==691)?1670.:1380.)))return true;
                return Road && (R< -120. || L>Len+120. || Hi< -Road->Outer-Margin || Lo>Road->Outer+Margin);
            };
            const double AbsX=FMath::Abs(Dir.X),AbsY=FMath::Abs(Dir.Y);
            for(int32 InkGroup=0;InkGroup<InkBlocks.Num();++InkGroup){
                const auto& InkBox=InkBlocks[InkGroup];
                const FVector InkMid=Site(FVector(InkBox.Centre,0.));
                // Project both half-axes onto the local road frame. The
                // outward tolerance is only for the coarse test at seams.
                const double UBound=AbsX*InkBox.Half.X+AbsY*InkBox.Half.Y+.001;
                const double VBound=AbsY*InkBox.Half.X+AbsX*InkBox.Half.Y+.001;
                if(OutsideStamp(InkMid.X-UBound,InkMid.X+UBound,InkMid.Y-VBound,InkMid.Y+VBound))continue;
                const int32 InkBegin=InkGroup*BlockIndices;
                const int32 InkEnd=InkBegin+FMath::Min(BlockIndices,Tris.Num()-InkBegin);
                for(int32 FaceOffset=InkBegin;FaceOffset<InkEnd;FaceOffset+=3){
                const FVector Corner0=Site(P[Tris[FaceOffset]]),Corner1=Site(P[Tris[FaceOffset+1]]),Corner2=Site(P[Tris[FaceOffset+2]]);
                const double L=FMath::Min3(Corner0.X,Corner1.X,Corner2.X),R=FMath::Max3(Corner0.X,Corner1.X,Corner2.X),Lo=FMath::Min3(Corner0.Y,Corner1.Y,Corner2.Y),Hi=FMath::Max3(Corner0.Y,Corner1.Y,Corner2.Y);
                if(OutsideStamp(L,R,Lo,Hi))continue;
            auto Paint=[&](int Ink,double MinX,double MaxX,double MinY,double MaxY,double Slope=0.,double Tilt=0.,int Turf=0,bool Blue=false){
                const bool Joined=Mode==1 || Mode==2 || Mode>=4;
                const double Pad=Road?120.:Joined?490.:0.;
                if(R<MinX-Pad || L>MaxX+Pad || Hi+Slope*(Slope<0.?L:R)<MinY || Lo+(Slope+Tilt)*(Slope+Tilt<0.?R:L)>MaxY) return;
                TArray<FVector,TInlineAllocator<10>> Polygon={Corner0,Corner1,Corner2},Clipped;
                auto Cut=[&](int Axis,double Limit,double Sign){
                    if(Polygon.Num()<3) return;
                    Clipped.Reset();
                    // Interpolate the two cuts. Applying the full road mitre to grating bars
                    // stretches their far ends by up to a metre in tight bends.
                    const double Skew=Joined && Axis==0?FMath::Lerp(-Entry,Exit,FMath::Clamp(Limit/Len,0.,1.)):0.;
                    auto D=[&](FVector Q){return Sign*((Axis==0?Q.X+Q.Y*Skew:Q.Y+(Slope+(Sign<0.?Tilt:0.))*Q.X)-Limit);};
                    FVector Prev=Polygon.Last(); double From=D(Prev);
                    for(FVector Q:Polygon){
                        const double To=D(Q);
                        if((From<0.)!=(To<0.)) Clipped.Add(FMath::Lerp(Prev,Q,From/(From-To)));
                        if(To>=0.) Clipped.Add(Q);
                        From=To; Prev=Q;
                    }
                    Polygon=Clipped;
                };
                Cut(0,MinX,1.); Cut(0,MaxX,-1.); Cut(1,MinY,1.); Cut(1,MaxY,-1.);
                if(Polygon.Num()<3) return;
                auto& Batch=Marks[Ink]; const int32 Base=Batch.Points.Num();
                if(Blue && Ink==5)Batch.BlueStarts.Append({Base,Base+Polygon.Num()});
                const double Levels[]={2.9,1.7,2.65,.78,1.63,1.55,1.10,1.70,.98,1.21,1.17,1.04,.78};
                static_assert(UE_ARRAY_COUNT(Levels)==UE_ARRAY_COUNT(Marks));
                // Side streets pass underneath the continuous tram surface at a junction.
                // Keep asphalt patches over the existing paving at the west entrance.
                // The narrow stone quoin and drainage strips need a positive reveal.
                const double Bias=Mode==742?(Ink==12?.53:.14):Mode==741?.09:Mode==720?.11:Mode==719?.21:Mode==718?.27:Mode==717?.16:
                    Mode==716?.17:Mode==715?.12:Mode==714?.25:Mode==713?.05:
                    Mode==712?.08:Mode==711?.22:Mode==710?.36:Mode==709?.12:Mode==707?(Ink==3?.42:.02):Mode==708?.16:
                    (Mode==690 || Mode==691 || Mode==692) && Ink==8?.49:
                    Mode==690?.16:Mode==691?.05:Mode==692?.26:Mode==689?-.05:Mode==688?.21:Mode==687?-.12:Mode==684?.10:Mode==685?-.21:Mode==686?.33:
                    Mode==680?.10:Mode==681?.17:Mode==45 && Ink==3?-.16:Mode==46 && Ink==3?-.28:Mode==44?.13:Mode==3 && Ink==3?-.19:Mode==607?-.36:Mode==43?.41:Mode==40?-.29:Mode==41?.22:Mode==39?-.46:Mode==606?-.38:Mode==605?.39:(Mode>=91 && Mode<=97)?-.07-.027*(Mode-91):Mode==37?.58:Mode==36?-.17:Mode==35?.38:(Mode==32 || Mode==604)?-.31:(Mode==28 && Start.Y<9000.)?.32:Mode==31?.45:Mode==15 || Mode==17 || Mode==25 || Mode==28 || Mode==33?.64:Mode==18?.27:Mode==20 || Mode==22?-.26:Mode==13?.34:0.;
                for(const auto& Q:Polygon){
                    Batch.Points.Add(BasePoint+Dir*Q.X+Across*Q.Y+FVector(0,0,Q.Z+Levels[Ink]+Bias));
                    if(Ink==11){
                        // Give the turf a dry shoulder at the stone edge. Two
                        // short transition bands keep the centre of wide beds green.
                        if(Turf){
                            const double Edge=Turf==1?Q.Y+Slope*Q.X-MinY:Turf==2?MaxY-Q.Y-(Slope+Tilt)*Q.X:14.;
                            Batch.Crossfall.Emplace(FMath::Lerp(.35,.94,FMath::Clamp(Edge/14.,0.,1.)),.21);
                        }else Batch.Crossfall.Add(FVector2D(0.,-1.));
                    }
                    if(Ink==3 || Ink==8 || Ink==6 || Ink==0 || Ink==5 || Ink==12){
                        // Same left and right lines as Cut(). Store a signed offset,
                        // never abs(offset) at vertices: a triangle can span both lanes.
                        const double Left=MinY-Slope*Q.X,Right=MaxY-(Slope+Tilt)*Q.X;
                        const double HalfWidth=FMath::Max(.001,(Right-Left)*.005);
                        // Width stays signed for the fan courses. Distances to the
                        // gutters are still computed per fragment by the material.
                        Batch.Crossfall.Emplace((Q.Y-.5*(Left+Right))*.01,
                            Ink==6 && Mode==721?-HalfWidth:HalfWidth);
                        if(Ink==0 || Ink==5){
                            const double M0=Joined?FMath::Lerp(-Entry,Exit,FMath::Clamp(MinX/Len,0.,1.)):0.;
                            const double M1=Joined?FMath::Lerp(-Entry,Exit,FMath::Clamp(MaxX/Len,0.,1.)):0.;
                            Batch.StrokeEnds.Emplace(.01*(Q.X+Q.Y*M0-MinX),.01*(MaxX-Q.X-Q.Y*M1));
                        }
                    }
                }
                for(int32 K=2;K<Polygon.Num();++K) Batch.Triangles.Append({Base,Base+K-1,Base+K});
            };
            if(Road){
                const double W=Road->Carriage(Start.X);
                if(Mode==44 || (Mode==19 && Start.Y>=197800.)){
                    // The two approach streets stop at the bridge joints. Never
                    // draw a continuation of the road on the track ballast.
                    const double Edge=Mode==19?230.:W;
                    Paint(3,0,Len,-Edge,Edge);
                    for(double S:{-1.,1.}){
                        const double C=S*Edge;
                        if(S>0.)Paint(8,0,Len,C,Road->Outer);
                        else Paint(8,0,Len,-Road->Outer,C);
                        Paint(6,0,Len,C+S*8-8,C+S*8+8);
                        for(double U=43.;U<Len-3.;U+=93.)
                            Paint(1,U,U+1.8,C+S*8-8,C+S*8+8);
                        Paint(7,0,Len,C-S*6-5,C-S*6+5);
                    }
                    if(Start.X==-41095.)for(int J=-3;J<=3;++J)
                        Paint(0,468.,766.,66.*J-17,66.*J+17.);
                    if(Start.X==-41811.)Paint(6,Len-154.,Len,-W,W);
                    continue;
                }
                if(Mode==45 || Mode==46 || (Mode==34 && Start.X<=-177700.)){
                    // Four non-orthogonal approaches. Leave the centre unmarked.
                    // Paint in the individual approach frames, never using a square
                    // decal over the change of grade in front of Restaurant Sueder.
                    const bool NW=Mode==45,SE=Mode==46;
                    const bool NE=Mode==34 && Start.X==-178885.;
                    const bool SW=Mode==34 && Start.X==-181591.;
                    const bool Taper=Mode==34 && Start.X==-177700.;
                    const bool Middle=Mode==34 && Start.X==-180245.;
                    const bool First=Start.X==-180936.;
                    const double Left=NE?555.:SW?585.:Taper?345.:W;
                    const double Right=NE?755.:SW?605.:Taper?345.:W;
                    const double A=Taper?210./Len:NE?35./Len:0.;
                    const double B=Taper?410./Len:NE?70./Len:0.;
                    Paint(3,0,Len,-Left,Right,A,-A-B);
                    if(Middle || (SE && First))continue;
                    const double From=NW && First?916.:SW?312.:SE && Start.X==-180633.?372.:0.;
                    const double Until=NE?Len-32.:Len;
                    for(int Side:{-1,1}){
                        const bool Plus=Side>0;
                        const double Outer=NW?(Start.X<=-186746.?650.:First?820.:780.):
                            SE?720.:Taper?490.:NE?(Plus?1040.:801.):814.;
                        const double S=Plus?-B:A,C=Plus?Right:-Left;
                        const double Pavement=Taper?(Plus?-550.:311.)/Len:0.;
                        if(Plus)Paint(8,From,Until,C,Outer,S,Pavement-S);
                        else Paint(8,From,Until,-Outer,C,Pavement,S-Pavement);
                        Paint(6,From,Until,C+Side*9-9,C+Side*9+9,S);
                        Paint(7,From,Until,C-Side*6-5,C-Side*6+5,S);
                        for(double AlongU=From+82.;AlongU<Until-5.;AlongU+=93.)
                            Paint(1,AlongU,AlongU+1.3,C+Side*9-9,C+Side*9+9,S);
                    }
                    const bool Zebra=NE || SW || (NW && First) || (SE && Start.X==-180403.);
                    if(Zebra){
                        const double StartU=NE?2240.:SW?700.:NW?1565.:215.;
                        const double StopU=NE?2580.:SW?1070.:NW?1935.:585.;
                        auto Crossing=[&](double LoY,double HiY,int N){
                            const double Gap=(HiY-LoY)/N;
                            for(int J0=0;J0<N;++J0){
                                const double Y0=LoY+Gap*(J0+.5);
                                Paint(0,StartU,StopU,Y0-Gap*.28,Y0+Gap*.28);
                            }
                        };
                        const double Mid=NW?130.:SW?-25.:0.;
                        Crossing(SE?-425.:NW?-548.:NE?-550.:-575.,Mid-(SE?97.:105.),SE?5:NW?8:6);
                        Crossing(Mid+(SE?97.:105.),SE?425.:NW?570.:NE?550.:585.,SE?5:NW?5:6);
                        // Stop bar on the inbound lane before the refuge.
                        if(NE)Paint(5,1930,1962,-500,-98);
                        else if(NW)Paint(5,232.,262.,245,576);
                        else if(SW)Paint(5,1328,1358,86,555);
                        else Paint(5,820,850,104,430);
                    }
                    if(NW && First){
                        const double K=86./483.;
                        for(double Sign:{-1.,1.})
                            Paint(5,830,1313,125.-Sign*830.*K,135.-Sign*830.*K,-Sign*K);
                        for(int J0=1;J0<=4;++J0){
                            const double X0=838.+J0*91.,Half=K*(X0-830.)-6.;
                            Paint(5,X0,X0+21.,130.-Half,130.+Half);
                        }
                    }else if(!Zebra && !First && (NW || (SE && Start.X>-180403.))){
                        for(double U=112.;U<Len-110.;U+=482.)
                            Paint(5,U,FMath::Min(U+246.,Len-2.),-6,6);
                    }
                    continue;
                }
                if(Mode==43){
                    // Brunnmattstrasse. Track centres 3.50 m apart, metre gauge.
                    Paint(3,0,Len,-W,W);
                    for(double D:{-225.,-125.,125.,225.}){
                        Paint(7,0,Len,D-8,D+8);
                        Paint(2,0,Len,D-3,D+3);
                    }
                    // Open the east sidewalk onto Schwarztorstrasse at the junction.
                    Paint(8,531.,Len,-750.,-W);
                    Paint(8,0.,Len,W,548.);
                    Paint(6,531.,Len,-W-17.,-W);
                    Paint(6,0.,Len,W,W+17.);
                    Paint(1,531.,Len,-W-3.,-W+1.);
                    Paint(1,0.,Len,W-1.,W+3.);
                    for(int Stripe=-4;Stripe<=4;++Stripe){
                        const double D=72.*Stripe;
                        Paint(0,725.,1065.,D-19.,D+19.);
                    }
                    for(int Rib=0;Rib<6;++Rib){
                        Paint(5,4010.,4380.,-424.+7.*Rib,-420.+7.*Rib);
                        Paint(5,4380.+7.*Rib,4384.+7.*Rib,-609.,-377.);
                    }
                    // Black strip at the edge and short joints between individual kerbs.
                    Paint(7,1090.,Len,-343.,-332.);
                    for(double S=1160.;S<Len-5.;S+=94.)Paint(1,S,S+2.,-370.,-345.);
                    continue;
                }
                if(Mode==42){
                    const bool SouthStop=Start.Y==106000.;
                    const bool Platform=SouthStop || Sulgenau;
                    const double Edge=Platform?334.:W;
                    Paint(3,0,Len,-Edge,Edge);
                    for(double Side:{-1.,1.}){
                        auto Strip=[&](int InkId,double A,double B,double D,double E){
                            if(Side>0.)Paint(InkId,A,B,D,E);else Paint(InkId,A,B,-E,-D);
                        };
                        for(double D:{145.,245.}){
                            Strip(7,0,Len,D-8,D+8);Strip(2,0,Len,D-3,D+3);
                        }
                        const double Far=Platform?840.:Start.Y>=94500.?600.:768.;
                        const bool Shed=SouthStop && Side<0.;
                        Strip(8,0,Len,Edge,Shed?688.:Far);
                        // Follow the terrain from the existing footway to the two shop sills.
                        // Stop at the surveyed returns, before the neighbouring facades.
                        if(Sulgenau && Side<0.)Strip(8,759.,2730.4,Far,ShopEdge);
                        if(Shed){
                            Strip(8,1400.,Len,688.,Far);
                            // The annex ends at 13.91 m. The recessed facade is 10.46 m off axis.
                            Strip(8,1400.,4914.,Far,1045.);
                        }
                        Strip(6,0,Len,Edge,Edge+21.);
                        if(Platform){
                            Strip(5,626.,Len-626.,Edge+3.,Edge+19.);
                            Strip(1,0.,Len,677.,682.);
                            // The eastern bypass clears the surveyed ground floor at Wander.
                            if(SouthStop){
                                for(double U=Shed?1450.:700.;U<Len-810.;U+=256.)Strip(5,U,U+127.,693.,700.);
                                Strip(5,Shed?1450.:700.,Len-700.,809.,814.);
                            }else if(Side>0.){
                                Strip(10,640.,Len,356.,470.);
                                Strip(0,640.,Len,466.,470.);
                            }
                            for(double U:{326.,Len-326.})for(double D:{23.,106.,193.,281.,369.})
                                Strip(0,U-148.,U+148.,D-20.,D+20.);
                        }else{
                            Strip(1,0.,Len,Edge-7.,Edge);
                            if(Start.Y==70800. && Side>0.)Strip(10,0.,3110.,344.,467.);
                        }
                    }
                    continue;
                }
                if(Mode==41){
                    Paint(3,0,Len,-W,W);
                    if(Start.X==-164728.){
                        // Broken yellow waiting bay along the straight edge of the bus loop.
                        for(double U=84.;U<Len-80.;U+=151.)Paint(0,U,U+70,174,186);
                    }
                    continue;
                }
                if(Mode==40){
                    const double Open=Start.X==-162785.?238.:0.;
                    Paint(3,0,Len,-W,W);
                    for(double S:{-1.,1.}){
                        Paint(6,Open,Len,S<0.?-545.:310.,S<0.?-310.:545.);
                        Paint(8,Open,Len,S*310.-7,S*310.+7);
                    }
                    if(Start.X==-160691.)for(int Stripe=-4;Stripe<=4;++Stripe)
                        Paint(0,300.,650.,Stripe*70.-22,Stripe*70.+22);
                    continue;
                }
                if(Mode==39){
                    Paint(6,0,Len,-W,W);
                    for(double H:{-307.,307.}){
                        const double U=Start.X==-85180.?1040.:0.,J1=End.X==-58900.?Len-850.:Len;
                        Paint(5,U,J1,H-10,H+10);Paint(1,U,J1,H-1.5,H+1.5);
                    }
                    continue;
                }
                if(Mode==38){
                    const double A0=640.+160.*FMath::SmoothStep(-21900.,-20615.,Start.Y);
                    const double A1=640.+160.*FMath::SmoothStep(-21900.,-20615.,End.Y);
                    const double K0=(A0-A1)/Len;
                    const double U0=Start.Y==-29000.?402.:Start.X==-85180.?118.:0.;
                    const double U1=Start.Y==-27000.?1545.:End.X==-85180.?Len-502.:Len;
                    Paint(3,0,Len,-A0,A0,-K0,2*K0);
                    Paint(8,0,Len,-865,-A0,0,-K0);
                    Paint(8,U0,U1,A0,865,K0,-K0);
                    Paint(5,0,Len,-A0+3,-A0+13,-K0);
                    Paint(5,U0,U1,A0-13,A0-3,K0);
                    if(Start.Y<=-22275.){
                        if(Start.Y<=-25000. && Start.Y>=-30100.)Paint(10,0,Len,485,626);
                        Paint(0,0,Len,473,483);
                        if(Start.Y!=-32200. && Start.Y!=-36000.)for(double T=124.;T+208.<Len;T+=460.)Paint(5,T,T+208,-6,6);
                        if(Start.Y==-32200. || Start.Y==-36000.){
                            Paint(5,0,Len,75,83);
                            for(double D:{-96.,293.}){
                                const double Z=Start.Y==-32200.?Len-1230.:Len-2230.;
                                Paint(5,Z,Z+246,D-9,D+9);
                                Paint(5,Z+246,Z+383,D-67-.486*(Z+246),D+67+.486*(Z+246),-.486,.972);
                            }
                        }
                    }
                    continue;
                }
                if(Mode==36){
                    Paint(6,0,Len,-W,W);
                    for(double D:{-688.,688.}){Paint(5,0,Len,D-10,D+10);Paint(1,0,Len,D-2,D+2);}
                    continue;
                }
                const bool Stop=Mode==15 && Start.X==-18537.;
                const bool AtBrunn=Mode==26 && Road->Route.GetData()==Brunnmatt;
                const bool Rails=AtBrunn || Mode==15 || Mode==17 || Mode==25 || Mode==28 || Mode==33;
                const bool Foot=Mode==20 || Mode==22 || Mode==24 || Mode==27;
                if(Foot){
                    if(Mode==24 && Start.X>42000.){
                        // Leave the gravel beach open at the waterline without a paved kerb.
                        Paint(11,0,Len,-W,W);continue;
                    }
                    if(Mode==22 && Road->Route.GetData()==MarziliUfer && Start.Y>=66600. && Start.Y<=70020.){
                        DZGartenBelag(Paint,Len,L,R,Lo,Hi,false,Entry,Exit);
                        continue;
                    }
                    Paint(Mode==27?3:9,0,Len,-W,W);
                    for(double Sign:{-1.,1.})Paint(6,0,Len,Sign*W-7.,Sign*W+7.);
                    continue;
                }
                Paint(Mode<=13?6:3,0,Len,-W,W);
                if(Rails){
                    const double Offset=AtBrunn?175.:(Mode==25 || (Mode==28 && Start.Y<9000.))?200.:(Mode==15 || Mode==28 || Mode==33)?170.:195.;
                    for(double D:{-Offset,Offset})for(double S:{-50.,50.}){
                        const double T=D+S;
                        const double Taper=Mode==28 && Start.X==-139544.?(D>0.?30.:-30.)/Len:0.;
                        Paint(7,0,Len,T-8,T+8,Taper);
                        Paint(2,0,Len,T-3,T+3,Taper);
                    }
                }
#define SL_GLEIS_BELAG
#include "SLGleisKnoten.inl"
#undef SL_GLEIS_BELAG
                if(Mode==15 && Start.X==0.)for(double T:{-410.,-310.,-50.,50.,310.,410.})Paint(0,95.,495.,T-24.,T+24.);
                if(Mode==25 && (Start.X==-127800. || Start.X==-133000.)){
                    const double U=Start.X==-127800.?1600.:3541.;
                    for(double T:{-378.,-285.,-67.,67.,285.,378.})Paint(0,U-173.,U+173.,T-22.,T+22.);
                }
                if(Mode==33 && Start.Y< -15100.){
                    Paint(6,0,Len,W,1320.); Paint(8,0,Len,-605.,-W);
                    for(double Edge:{-406.,406.})Paint(5,0,Len,Edge-9,Edge+9);
                    continue;
                }
                if(Mode==26 && Road->Route.GetData()==Schwarztor){
                    const double A0=Start.X==-187260.?550.:Start.X==-167655.?512.:0.;
                    const double B0=Len-(End.X==-167655. || End.X==-146587.?600.:0.);
                    if(B0>A0)Paint(0,A0,B0,-235.,-223.);
                }
                if(Mode==26 && Road->Route.GetData()==Ziegler){
                    for(double S:{-1.,1.}){
                        for(double U=75.;U+160.<Len;U+=310.){
                            const double Y0=Start.Y+Dir.Y*(U+80.);
                            if(Y0<9020. || Y0>53600. || (Y0>19900. && Y0<22300.) ||
                               (Y0>32900. && Y0<35300.) || (Y0>46300. && Y0<49400.))continue;
                            Paint(0,U,U+160.,S*257.-6.,S*257.+6.);
                        }
                        if(Start.X==-162724.)for(double D:{108.,202.,296.})Paint(0,2840.,3160.,S*D-24.,S*D+24.);
                    }
                }
                if(Mode==26 && (Start.X==-174920. || Start.X==-179150. || Start.X==-182520.))
                    for(int J0=-4;J0<=4;++J0)Paint(0,124.,477.,J0*78.-20.,J0*78.+20.);
                if(Mode==35 && Start.X<=-148000. && Start.X> -174000.)
                    for(double U=20.;U<Len;U+=385.)Paint(0,U,FMath::Min(U+228.,Len),-312.,-301.);
                if(Mode==31){Paint(5,0,Len,W-15.,W-4.);continue;}
                if(Mode==30 && Start.X==-50800.)for(int Stripe=-3;Stripe<=3;++Stripe)Paint(0,690.,990.,Stripe*69.-16.,Stripe*69.+16.);
                if(Mode==34 && Start.Y>=67906.)
                    for(double U=60.;U<Len-120.;U+=325.)Paint(0,U,FMath::Min(Len-5.,U+172.),164.,176.);
                if(Mode==29){
                    for(double U:{152.,5400.})for(int Stripe=-5;Stripe<=5;++Stripe)Paint(0,U,U+355.,Stripe*78.-21,Stripe*78.+21);
                    for(double U=730.;U<5090.;U+=300.){
                        Paint(5,U,U+213.,-24.,24.);
                        for(double D:{-294.,294.})Paint(0,U,U+157.,D-6.,D+6.);
                    }
                }
                if(Mode==28 && (Start.X==-148413. || Start.X==-158565.))for(double D:{-421.,421.})for(double T:{-7.,0.,7.})Paint(5,290.,Len-310.,D+T-2.,D+T+2.);
                if(Mode==23 || Stop){
                    for(double D:{-21.,21.})Paint(5,0,Len,D-5,D+5);
                }
                if(Mode==26 && Start.X==-24796.)for(int K=-4;K<=4;++K)
                    Paint(0,924,1274,K*79.-21.,K*79.+21.);
                for(double Sign:{-1.,1.}){
                    const double Outward=Mode==15?(Stop?(Sign>0.?810.:590.):Start.X< -18537.?660.:790.):Mode==13?W:Road->Outer;
                    // Leave the pavement open at the three side streets.
                    double Begin=0.,EndU=Len;
                    if(Mode==15 && Sign>0.){
                        if(Start.X==-21137.)EndU=440.;
                        if(Start.X==-20931.)continue;
                        if(Start.X==-20663.)Begin=64.;
                    }
                    if(Mode==26 && Start.X==-20931.)Begin=Sign>0.?319.:706.;
                    if(Mode==25 && End.X==-188200. && Sign<0.)EndU=846.;
                    if(Mode==26){
                        if(Start.X==-188200.)Begin=Sign<0.?435.:458.;
                        if(End.X==-187260. && Sign<0.)EndU=3830.;
                        if(Start.X==-187260.)Begin=Sign<0.?344.:380.;
                        if(End.X==-167655.)EndU=Sign<0.?3658.:3860.;
                        if(Start.X==-167655.)Begin=Sign<0.?300.:560.;
                        if(End.X==-146587.)EndU=Sign<0.?1698.:1510.;
                    }
                    const bool CutZ=Mode==26 && Start.X==-168272.;
                    if(CutZ || (Mode==28 && Start.X==-146160. && Sign>0.)){
                        const double StopU=CutZ?(Sign<0.?2642.:2462.):830.;
                        Paint(8,0.,StopU,Sign<0.?-Outward:W,Sign<0.?-W:Outward);
                        const double G0=Sign*(W-12.);
                        Paint(5,0.,StopU,G0-10,G0+10);
                        Paint(1,0.,StopU,G0-1.5-Sign*12.,G0+1.5-Sign*12.);
                        Begin=CutZ?(Sign<0.?3515.:3248.):1637.;
                    }
                    if(Mode==25 && Sign<0. && End.X==-170330.)EndU-=434.;
                    if(Mode==25 && Sign<0. && Start.X==-170330.)Begin=335.;
                    if(Mode==26 && Start.X==-170330.)Begin=Sign>0.?569.:657.;
                    if(Mode==25 && Sign>0. && End.X==-171200.)EndU-=369.;
                    if(Mode==25 && Sign>0. && Start.X==-171200.)Begin=371.;
                    if(Mode==26 && Start.X==-171200.)Begin=610.;
#define SL_GLEIS_KANTE
#include "SLGleisKnoten.inl"
#undef SL_GLEIS_KANTE
                    if(Mode==28 && Start.X==-155242.)
                        for(double U=95.;U<Len-225.;U+=410.)Paint(0,U,U+208.,Sign*304.-6.,Sign*304.+6.);
                    if(Mode==25 && Sign<0. && Start.X<=-110232. && Start.X> -110880.)continue;
                    if(Mode==26 && Start.X==-110880.)Begin=Sign<0.?1470.:275.;
                    if((Mode==17 && Start.X==-28150. && Sign>0.) || (Mode==19 && Start.X==-32250. && Sign<0.))Begin=435.;
                    if((Mode==17 && End.X==-28150. && Sign>0.) || (Mode==19 && End.X==-32250. && Sign<0.))EndU-=435.;
                    if(Mode==17 && Sign>0. && Start.X==-9570.)Begin=385.;
                    if(Mode==17 && Sign>0. && End.X==-9570.)EndU-=385.;
                    if(Mode==15 && Sign>0. && Start.X==-13000.){
                        Begin=1840.;Paint(8,0,520,470,790);Paint(5,0,520,448,468);
                    }
                    if(Mode==16 && Start.X==-12406.)Begin=Sign<0.?1150.:317.;
                    if(Mode==19 && Start.X==-28150.)Begin=Sign<0.?565.:535.;
                    if(Mode==21 && End.X==-9570.)EndU-=548.;
                    if(Mode==18 && Start.X==-32250.)Begin=400.;
                    if(Mode==18 && End.X==-14350.)EndU-=345.;
                    if(Mode==21 && Sign<0. && End.X==-14350.)EndU-=345.;
                    if(Mode==21 && Sign<0. && Start.X==-14350.)Begin=350.;
                    if(Mode==37 && Start.X==-55810. && Sign<0.)Begin=670.;
                    if(Mode==35 && Start.X==-108900.)Begin=Sign>0.?785.:295.;
                    if(Mode==35 && End.X==-175635. && Sign<0.)EndU=594.;
                    if(Mode==26 && Sign>0. && (Start.X==-175120.||Start.X==-175300.))continue;
                    if(Mode==26 && Sign>0. && Start.X==-175635.)Begin=164.;
                    if(Mode==15 && Start.X==-13000. && Sign<0.){
                        // Grand Palais: keep the tram kerb and a continuous walk
                        // behind the tree bed. Turf and gravel share a wetness pass.
                        Paint(8,0.,25.,-790.,-470.);
                        Paint(8,25.,1940.,-790.,-634.);
                        Paint(8,25.,1940.,-504.,-470.);
                        Paint(8,1940.,Len,-790.,-470.);
                        Paint(11,25.,1940.,-634.,-620.,0.,0.,1);
                        Paint(11,25.,1940.,-620.,-518.,0.,0.,3);
                        Paint(11,25.,1940.,-518.,-504.,0.,0.,2);
                        for(double D:{-634.,-504.})Paint(6,25.,1940.,D-3.,D+3.);
                    }else if(Outward>W)Paint(8,Begin,EndU,Sign<0.?-Outward:W,Sign<0.?-W:Outward);
                    const double G=Sign*(W-12.);
                    Paint(Mode==14?6:5,Begin,EndU,G-10,G+10);
                    Paint(1,Begin,EndU,G-1.5-Sign*12.,G+1.5-Sign*12.);
                    if(Stop){
                        const double Guide=Sign*(W+66.);
                        for(double D:{-7.,0.,7.})Paint(5,700.,5670.,Guide+D-2,Guide+D+2);
                    }
                    // Individual recessed drain slots, broken kerb joints and repairs.
                    if(Hi<G-46. || Lo>G+46.)continue;
                    const double Phase=FMath::Fmod(FMath::Abs(Start.X+Start.Y+Sign*473.),615.);
                    const double Pitch=Mode==14?46.:145.;
                    for(double U=FMath::Max(0.,FMath::FloorToDouble((L-490.)/Pitch))*Pitch+31.;U<EndU-5. && U<R+490.;U+=Pitch){
                        if(U>Begin)Paint(1,U,U+1.8,G-9,G+9);
                    }
                    for(double U=320.+Phase;U<EndU-85. && U<R+490.;U+=1980.){
                        if(U<Begin || U+64.<L-490.)continue;
                        const double V=G-Sign*29.;
                        Paint(1,U,U+61,V-13,V+13);
                        for(int Bar=0;Bar<9;++Bar)Paint(2,U+5.+Bar*6.,U+7.+Bar*6.,V-12,V+12);
                    }
                }
                continue;
            }
            if(Mode>=91 && Mode<=97){
                // Separate metre-gauge tracks pass on opposite sides of the clock gate.
                const double W=Mode==91?165.:Mode==92?197.:Mode==93?122.:Mode==94?120.:Mode==95?249.:Mode==96?175.:155.;
                Paint(6,0,Len,-W,W);
                for(double S:{-1.,1.}){
                    const double D=(W-19.)*S;
                    Paint(5,0,Len,D-4,D+4);
                    Paint(1,0,Len,D-1.5,D+1.5);
                    if(Mode<=92){
                        const double T=50.*S;
                        Paint(7,0,Len,T-8,T+8);Paint(2,0,Len,T-3,T+3);
                    }
                }
                continue;
            }
            if(Mode==682){
                // PROGR: break the gravel with a mineral apron and a diagonal gutter.
                Paint(8,-2900,1810,100,624);
                Paint(6,-2900,1810,624,672);
                Paint(11,-2900,1810,672,3130);
                Paint(7,-2820,1770,641,651);
                for(int K=0;K<15;++K){
                    const double Slot=-2760+309*K;
                    Paint(1,Slot,Slot+28,639,653);
                }
                continue;
            }
            if(Mode==687){
                // Promenade on the east front of the Bundesarchiv.
                Paint(11,0,Len,-214.,214.);
                for(double D:{-217.,217.})Paint(8,0.,Len,D-3.,D+3.);
                continue;
            }
            if(Mode==688){
                Paint(6,0,Len,-140.,140.);
                for(double D:{-144.,144.})Paint(8,0.,Len,D-4.,D+4.);
                continue;
            }
            if(Mode==685){
                // Badgasse between the oriel and the raised dining room.
                Paint(6,0,Len,-279,279);
                Paint(7,0,Len,203,217);
                for(double T0=90;T0<Len-75;T0+=394.)Paint(1,T0,T0+43,206,214);
                continue;
            }
            if(Mode==686){
                // Stationing follows the quay, not a road centreline.
                // Keep the drainage joint on the river side of the carriageway.
                const double Depth=Start.X<12000.?1375.:Start.X<14000.?1110.:Start.X<17500.?947.:1220.;
                Paint(6,0,Len,-Depth,-196.);
                Paint(7,0,Len,-208,-200);
                Paint(8,0,Len,-196,-177);
                Paint(6,0,Len,-177,0);
                for(double T0=93.;T0<Len-2.;T0+=112.)
                    if(T0> L-5. && T0<R+5.)Paint(1,T0-1,T0+1,-196,-177);
                auto BlueZone=[&](double D,int Bays,double First){
                    for(int J0=0;J0<Bays;++J0){
                        const double A0=First+J0*523.,B0=A0+523.;
                        if(B0<L-50. || A0>R+50.)continue;
                        Paint(5,A0+3.,B0-3.,D-3.,D+3.,0.,0.,0,true);
                        Paint(5,A0-3.,A0+3.,D-181.,D+3.,0.,0.,0,true);
                        if(J0==Bays-1)Paint(5,B0-3.,B0+3.,D-181.,D+3.,0.,0.,0,true);
                    }
                };
                if(Start.X==9940.)BlueZone(-772.,3,200.);
                if(Start.X==12100.)BlueZone(-599.,2,265.);
                if(Start.X==14000.)BlueZone(-535.,2,325.);
                if(Start.X==16000.)BlueZone(-545.,2,295.);
                if(Start.X==17500.)BlueZone(-575.,1,696.);
                if(Start.X==18950.)BlueZone(-696.,2,258.);
                continue;
            }
            if(Mode==690 || Mode==691){
                // Front courts, set-back entrances and the ends of both schools.
                // Positive transverse coordinates are behind the north facade.
                const bool Gross=Mode==690;
                const double L0=Gross?813.:641.,R0=L0+(Gross?2638.:1987.);
                const double Depth=Gross?1502.:1087.;
                const double D0=Gross?-693.:-641.;
                Paint(6,L0,R0,D0,32.);
                Paint(6,0,L0,D0,Depth+104.);
                Paint(6,R0,Len,D0,Depth+104.);
                Paint(7,L0+23.,R0-23.,-312.,-301.);
                for(double P0=L0+92;P0<R0-62;P0+=366.)Paint(1,P0,P0+32,-310,-304);
                // Quoin strips read as borders without raising the collision mesh.
                Paint(8,L0-49.,L0-13.,0.,Depth);
                Paint(8,R0+13.,R0+49.,0.,Depth);
                if(!Gross)Paint(6,L0+411.,R0-411.,Depth-28.,Depth+369.);
                continue;
            }
            if(Mode==692){
                // Generator forebay. Leave the diagonal corner of the footbridge open.
                Paint(6,0,Len,405.,1336.);
                Paint(7,711,Len-72.,444.,460.);
                for(double W0=750;W0<Len-96;W0+=203.)Paint(1,W0,W0+26,445,459);
                Paint(8,106.,601.,611.,659.);
                Paint(8,520.,585.,659.,1336.);
                continue;
            }
            if(Mode==689){
                Paint(6,0,Len,-424,424);
                Paint(7,0,Len,-334,-324);
                if(Start.X==21500.)for(int K=0;K<5;++K)Paint(0,288.,546.,-245.+110.*K,-195.+110.*K);
                continue;
            }
            if(Mode==684){
                // Zähringer court, with a break in the paving for the hedge.
                Paint(6,0,Len,431,1360);
                Paint(6,0,843,0,431);
                Paint(6,843,Len,0,250);
                Paint(6,1648,Len,250,431);
                Paint(11,843,1648,250,431);
                Paint(8,843,1648,419,431);
                Paint(7,64,838,578,588);
                for(int I=0;I<24;++I)Paint(1,68.+32*I,72.+32*I,578,588);
                continue;
            }
            if(Mode==683){
                Paint(6,0.,Len,-399.,671.);
                Paint(7,0.,Len,642.,654.);
                Paint(1,0.,Len,646.,649.);
                continue;
            }
            if(Mode==680 || Mode==681){
                Paint(11,0.,Len,-96.,96.);
                for(double D:{-100.,100.}){
                    if(Mode==680 && D<0. && End.X==-143058.)Paint(7,0.,Len-135.,D-4.,D+4.);
                    else if(Mode==680 && D<0. && Start.X==-143058.)Paint(7,117.,Len,D-4.,D+4.);
                    else Paint(7,Mode==681 && Start.X==-143058.?98.:0.,Len,D-4.,D+4.);
                }
                continue;
            }
            if(Mode==679){
                Paint(3,0,Len,-118,118);
                Paint(8,0,Len,118,130);
                Paint(8,0,Len,-130,-118);
                Paint(8,1160,2550,-566,-130);
                Paint(11,0,1020,130,150,0.,-.9);
                Paint(11,1020,2680,130,1068);
                Paint(11,2680,Len,130,1068.+2680.,0.,1.);
                continue;
            }
            if(Mode==605){
                if(Lo<=66. && Hi>=-66. && R>=-18. && L<=Len+18.)for(double T:{-50.,50.}){
                    Paint(7,0,Len,T-8,T+8);Paint(2,0,Len,T-3,T+3);
                }
                continue;
            }
            if(Mode==616){
                Paint(11,0,Len,-171,171);
                for(double D:{-178.,178.})Paint(8,0,Len,D-7,D+7);
                continue;
            }
            if(Mode==618){
#define SL_LANDOLT_PAVING
#include "SLLandoltBlock.inl"
#undef SL_LANDOLT_PAVING
                // Landoltstrasse, both approaches to no. 24. Two asphalt finishes, a repaired inner edge
                // and staggered joint cuts, all clipped to the actual slope.
                if(Hi< -492. || Lo>481. || R<0. || L>Len)continue;
                for(double Q=FMath::Max(0.,FMath::FloorToDouble(L/2140.))*2140.;Q<Len && Q<=R;Q+=2140.){
                    const double D=FMath::Min(Q+2140.,Len),A0=FMath::Min(Q+338.,D),B0=FMath::Min(Q+841.,D);
                    if(A0>Q)Paint(3,Q,A0,-274,274);
                    if(B0>A0){
                        Paint(3,A0,B0,-274,-212);
                        Paint(12,A0,B0,-212,34);
                        Paint(3,A0,B0,34,274);
                    }
                    if(D>B0)Paint(3,B0,D,-274,274);
                }
                Paint(12,0,Len,-488,-296);
                Paint(12,0,Len,296,480);
                for(double S:{-1.,1.}){
                    const double Kerb=285.*S;
                    Paint(8,0,Len,Kerb-11,Kerb+11);
                    Paint(1,0,Len,Kerb-12*S-1.5,Kerb-12*S+1.5);
                    for(double D=54.;D<Len;D+=97.)
                        if(D> L-1. && D<R+1.)Paint(1,D-.58,D+.58,Kerb-11,Kerb+11);
                }
                for(int I=FMath::Max(0,FMath::FloorToInt32(L/84.));84.*I<Len && 84.*I<=R;++I){
                    const double U=84.*I;
                    if(U>R || U+84.<L)continue;
                    Paint(8,U,FMath::Min(U+84.,Len),-488,-482.+3.*FMath::Cos(I*.73));
                }
                for(double U=472.;U<Len-30.;U+=1916.){
                    Paint(1,U-23,U+23,-272,-240);
                    for(int K=0;K<7;++K)Paint(2,U-20+6*K,U-18+6*K,-270,-242);
                }
                continue;
            }
            if(Mode==617){
                // Jubiläumsstrasse. Clip each band to both triangles of every surveyed cell.
                Paint(3,0,Len,-338,338);
                Paint(8,0,Len,-1210,-356);
                Paint(8,0,Len,356,614);
                Paint(11,0,Len,614,783);
                for(double S:{-1.,1.}){
                    const double D=347.*S;
                    Paint(5,0,Len,D-9,D+9);
                    Paint(7,0,Len,S*329.-4,S*329.+4);
                }
                // Mark bicycle stalls on the uphill apron. Leave the stair apron clear.
                for(int I=0;I<7;++I){
                    const double D=3330.+84.*I;
                    if(D>=L-5. && D<=R+5.)Paint(5,D-3,D+3,-1070,-865);
                }
                for(double D=202.;D<Len-150.;D+=417.)
                    if(D>=L-74. && D<=R+74.)Paint(1,D-45,D+45,-338,-326);
                continue;
            }
            if(Mode==607){DZGartenBelag(Paint,Len,L,R,Lo,Hi,true);continue;}
            if(Mode==608){DZAareBelag(Paint,Len,L,R,Lo,Hi);continue;}
            if(Mode==609){DZWestBelag(Paint,Len,L,R,Lo,Hi);continue;}
                if(Mode==606){Paint(8,0,Len,0,1060);continue;}
#define SL_ZMK_PAVING
#include "SLSitemWest.inl"
#undef SL_ZMK_PAVING
#define SL_FALKEN_PAVING
#include "SLFalkenplatz.inl"
#undef SL_FALKEN_PAVING
#define SL_MATTE_PLAYGROUND
#include "SLMatteTurnhalle.inl"
#undef SL_MATTE_PLAYGROUND
#define SL_GYM_PLAYGROUND
#include "SLGymKirchenfeld.inl"
#undef SL_GYM_PLAYGROUND
#define SL_REX_PAVING
#include "SLKinoRex.inl"
#undef SL_REX_PAVING
#define SL_DZ_NORD_BELAG
#include "SLDampfNord.inl"
#undef SL_DZ_NORD_BELAG
#define SL_SCHANZEN_PAVING
#include "SLSchanzentreppe.inl"
#undef SL_SCHANZEN_PAVING
#define SL_SULGENBACH_BELAG
#include "SLSulgenbach.inl"
#undef SL_SULGENBACH_BELAG
#define SL_EIGER_INK
#include "SLEigerPassage.inl"
#undef SL_EIGER_INK
#define SL_BRUNNEN_BELAG
#include "SLWaldbrunnen.inl"
#undef SL_BRUNNEN_BELAG
#define SL_WERDT_PAVING
#include "SLWerdt.inl"
#undef SL_WERDT_PAVING
#define SL_MATTE_GASSE_BELAG
#include "SLMatteGasse.inl"
#undef SL_MATTE_GASSE_BELAG
#define SL_KORNHAUS_PAVE
#include "SLKornhausFoyer.inl"
#undef SL_KORNHAUS_PAVE
            if(Mode==604){
                // Freiburgstrasse forecourt, cycle lane and tactile guidance under the arcade.
                Paint(8,0,2320,-350,1360);
                Paint(8,2320,Len,-350,570);Paint(8,2320,Len,851,1360);
                Paint(3,2320,Len,570,851);
                for(double D:{580.,840.})Paint(5,2320,Len,D-5,D+5);
                for(double U=2420;U<Len-180;U+=419)Paint(0,U,U+164,702,713);
                for(double D:{1280.,1287.,1294.})Paint(5,3700,6680,D-2,D+2);
                continue;
            }
            if(Mode==32){
                Paint(6,0,1880,-1340,1370);
                Paint(6,1880,2825,-1045,1090);
                Paint(6,2825,Len,472,1072);
                for(double T:{499.,1045.}){
                    Paint(5,2825,5700,T-10,T+10);
                    Paint(1,2825,5700,T-2,T+2);
                }
                for(double T:{-848.,925.})Paint(5,1050,2810,T-9,T+9);
                continue;
            }
            if(Mode==11){
                for(int K=0;K<7;++K){
                    const double D=20.+K*100.;
                    Paint(0,D,D+55.,-700.,700.);
                    Paint(0,Len-D-55.,Len-D,-700.,700.);
                }
                continue;
            }
            if(Mode>=4){
                const double Width=Mode==4?800.:Mode==5?550.:Mode==6?660.:Mode==7?375.:(Mode==8 || Mode==98)?355.:Mode==9?300.:275.;
                if(Mode==98){
                    const bool Street=Start.X>=-83340. && End.X<=-62830.;
                    Paint(Street?3:6,0,Len,-Width,Width);
                    for(double Side:{-1.,1.}){
                        Paint(8,0,Len,Side<0.?-535.:Width,Side<0.?-Width:535.);
                        if(Street)Paint(6,0,Len,Side<0.?-355.:309.,Side<0.?-309.:355.);
                    }
                }else Paint(6,0,Len,-Width,Width);
                const double Gutter=Mode<6?391.:Mode==6?495.:Width-31.;
                for(double Sign:{-1.,1.}){
                    const double G=Gutter*Sign;
                    Paint(5,0,Len,G-5,G+5);
                    Paint(1,0,Len,G+8,G+11);
                    // Recessed slot drains at intervals, count only the ones near this triangle.
                    const int First=FMath::Max(0,FMath::FloorToInt32((L-900.)/1840.));
                    for(double U=825.+1840.*First;U<Len-64. && U<R+95.;U+=1840.){
                        if(U+64.<L-95. || G<Lo-22. || G>Hi+22.)continue;
                        Paint(1,U,U+53,G-16,G+16);
                        for(int J1=0;J1<8;++J1)Paint(2,U+3+6*J1,U+5+6*J1,G-15,G+15);
                    }
                }
                if(Mode<=5){
                    for(double D:{-200.,200.})for(double S:{-50.,50.}){
                        const double T=D+S;
                        Paint(7,0,Len,T-8,T+8);
                        Paint(2,0,Len,T-3,T+3);
                    }
                }else if(Mode==6){
                    // Stadtbach. Twin grate panels on a continuous spine and jointed
                    // stone curbs. Restrict the loop to this triangle, including bend skew.
                    if(Lo<43. && Hi> -43.){
                        Paint(1,0,Len,-23.,23.);
                        Paint(2,0,Len,-1.3,1.3);
                        for(double D:{-32.,32.})Paint(5,0,Len,D-9.,D+9.);
                        const double Step=Start.X>=-20000. && Start.X<8000.?9.:15.;
                        const int FirstBar=FMath::Max(0,FMath::FloorToInt32((L-49.)/Step));
                        for(int Bar=FirstBar;Bar*Step<R+49. && Bar*Step<Len;++Bar){
                            const double K=Bar*Step,Stop=FMath::Min(Len,K+(Bar%20==0?6.2:2.8));
                            Paint(2,K,Stop,-23.,-1.3);
                            Paint(2,K,Stop,1.3,23.);
                            if(Bar%10==0)for(double D:{-32.,32.})
                                Paint(1,K,FMath::Min(Len,K+1.1),D-8.9,D+8.9);
                        }
                    }
                    // Broken edge paint at the cafe. Split at the existing lateral drain.
                    // Short staggered bands of dressed setts break the paving at the apron.
                    if(Start.X==-20000. && R>14700. && Hi> -555. && Lo< -298.){
                        for(int Dash=0;Dash<6;++Dash){
                            const double ApronX=15270.+Dash*124.;
                            Paint(0,ApronX,ApronX+68.,-475.,-465.);
                        }
                        for(double U:{15210.,15978.})for(int Row=0;Row<3;++Row){
                            const double ApronX=U+Row*15.;
                            Paint(5,ApronX,ApronX+14.,-454.,-307.);
                            for(int K=0;K<6;++K){
                                const double G=-453.+12.*(Row%2)+24.*K;
                                Paint(1,ApronX,ApronX+14.,G,G+1.1);
                            }
                        }
                    }
                }
                continue;
            }
            if(Mode==1){
#define SL_GLEIS_GEHRAND
#include "SLGleisKnoten.inl"
#undef SL_GLEIS_GEHRAND
                Paint(3,0,Len,-470,470);
                for(double D:{-200.,200.})for(double S:{-50.,50.}){
                    const double T=D+S;
                    Paint(7,0,Len,T-8,T+8);
                    Paint(2,0,Len,T-3,T+3);
                }
                const bool Stop=Start.X==TramRoute[11].X || Start.X==TramRoute[12].X ||
                    Start.X==TramRoute[13].X || Start.X==TramRoute[14].X;
                if(!Stop){
                    for(double D:{-395.,395.})Paint(5,0,Len,D-5,D+5);
                }else{
                    // Extend the footway behind the boarding edge up to the shopfronts.
                    Paint(8,0,Len,470.,954.);
                    Paint(6,0,Len,470.,509.);
                    Paint(8,0,Len,-505.,-470.);
                    Paint(5,0,Len,-400.,-390.);
                    if(Start.Y==-4004.)Paint(5,0,Len,390.,400.);
                    if(Start.Y==-3157.)Paint(5,0.,2790.,390.,400.);
                    if(Start.Y==1624.)Paint(5,2250.,Len,390.,400.);
                    if(Hi>=470. && Lo<=940.){
                        for(double E:{548.,756.})Paint(1,0.,Len,E,E+1.1);
                        for(double Joint=126.;Joint<Len-2.;Joint+=156.)
                            if(R>=Joint && L<=Joint+1.1)Paint(1,Joint,Joint+1.1,510.,935.);
                        if(Start.Y==-3157. || Start.Y==1624.){
                            const double EntryX=Start.Y<0.?2540.:2310.;
                            for(double T:{-8.,0.,8.})Paint(5,EntryX+T,EntryX+T+3.3,514.,830.);
                        }
                    }
                }
                continue;
            }
            if(Mode==2){
                Paint(3,0,Len,-544,544);
                if(Start.Y< -8000.){Paint(8,0,Len,-815,-544);Paint(8,0,Len,544,720);}
                Paint(5,0,Len,-519,-507);
                if(Start.X!=-109250.)Paint(5,Start.X==-108900.?150.:0.,Len,507,519);
                for(double U=0;U<Len;U+=485.)if(Start.X!=-110900. || U<836. || U>1206.)Paint(5,U,FMath::Min(U+182.,Len),-5,5);
                if(Start.X==-110900.)for(int Stripe=-5;Stripe<5;++Stripe)Paint(0,836.,1206.,100.*Stripe+25.,100.*Stripe+75.);
                continue;
            }
            if(Mode==3){
                    // Gravel promenade, stone margins and two staggered drainage runs.
                    constexpr double North=-500.;
                    const double South=Len+272.;
                    Paint(11,North,South,-735.,643.);
                    for(double S:{-1.,1.}){
                        const double Edge=S<0.?-735.:643.;
                        const auto Band=[&](int Id,double A0,double A1,double D0,double D1){
                            const double D=Edge+S*D0,E=Edge+S*D1;
                            Paint(Id,A0,A1,FMath::Min(D,E),FMath::Max(D,E));
                        };
                        Band(8,North,South,0.,21.);
                        Band(6,North,South,21.,61.);
                        Band(3,North,South,61.,S<0.?505.:214.);
                        if(Lo>Edge+65.||Hi<Edge-65.)continue;
                        for(double U=North+(S<0.?46.:103.);U<South-2.;U+=138.)
                            if(U<=R && U+1.15>=L)Band(1,U,U+1.15,0.,21.);
                        for(double U:{747.,2880.,5186.,7582.,9982.}){
                            U+=S*178.;
                            if(R<U||L>U+54.)continue;
                            Band(1,U,U+54.,23.,58.);
                            for(int N=0;N<8;++N)Band(2,U+3.+N*6.3,U+5.9+N*6.3,25.,56.);
                        }
                    }
                    // The same stem seeds on either side of Y=0 align the cut leaves.
                    if(Lo<635. && Hi>-728.)for(const FVector& Stem:Allee){
                        const FVector Root=Site(FVector(-105550.-X+(4.*Stem.X-Stem.Y)/FMath::Sqrt(17.),
                            -4400.-Y+(Stem.X+4.*Stem.Y)/FMath::Sqrt(17.),0.));
                        if(L>Root.X+243.||R<Root.X-128.||Lo>Root.Y+151.||Hi<Root.Y-151.)continue;
                        FRandomStream Fall(FMath::RoundToInt32(Stem.Y*19.+Stem.X*37.));
                        const int Fragments=Fall.RandRange(5,15);
                        for(int N=0;N<Fragments;++N){
                            const double U=Root.X+Fall.FRandRange(-112.f,225.f);
                            const double D=Root.Y+Fall.FRandRange(-136.f,136.f);
                            const double H0=Fall.FRandRange(3.8f,7.1f),W0=H0*.53;
                            const double Skew=Fall.FRandRange(-.82f,.82f);
                            if(U<North+9.||U>South-9.||D< -720.||D>628.)continue;
                            const double T=D+Skew*U;
                            Paint(4,U-H0,U,T-W0+.53*U,T+W0-.53*U,Skew+.53,-1.06);
                            Paint(4,U,U+H0,T-W0-.53*U,T+W0+.53*U,Skew-.53,1.06);
                        }
                    }
                    continue;
                }
            // Bahnhofplatz. Keep all paint and ironwork on the original terrain triangles.
            Paint(12,-120.,5920.,1410.,3010.);
                if(Hi>3040. && Lo<8975. && R>2589. && L<2612.)
                    for(double U:{2590.,2599.,2608.})Paint(5,U,U+3.5,3040.,8975.);
                if(Hi>3022. && Lo<5150. && R>1120. && L<4820.){
                    Paint(8,1120.,4820.,3022.,5150.);
                    for(double Y0:{3334.,3939.,4544.,5149.}){
                        Paint(1,1120.,2588.,Y0-1.,Y0);
                        Paint(1,2614.,4820.,Y0-1.,Y0);
                    }
                    for(int Bay=0;Bay<=10;++Bay){
                        const double Seam=1120.+370.*Bay;
                        if(R>=Seam && L<=Seam+1.)Paint(1,Seam,Seam+1.,3022.,5150.);
                    }
                    if(Hi>3545. && Lo<3597.)for(double U:{2450.,3450.})if(R>=U && L<=U+76.){
                        Paint(1,U,U+76.,3545.,3597.);
                        for(int B0=0;B0<9;++B0)Paint(2,U+4.+B0*8.,U+7.+B0*8.,3548.,3594.);
                    }
                }
            if(Lo<3120. && Hi>1300. && R>-120. && L<5920.){
                for(double S:{-1.,1.}){
                    const double Kerb=2210.+S*800.;
                    Paint(8,-120.,5920.,Kerb-12.,Kerb+12.);
                    Paint(1,-120.,5920.,Kerb-1.,Kerb+1.);
                    if(Hi>=Kerb-52. && Lo<=Kerb+52.){
                        for(double X0:{872.,1980.,3934.,5176.}){
                            const double D=Kerb-32.*S;
                            Paint(1,X0,X0+56.,D-13.,D+13.);
                            for(int J1=0;J1<8;++J1)Paint(2,X0+5.+J1*6.5,X0+7.+J1*6.5,D-12.,D+12.);
                        }
                    }
                    // Keep the complete 15 m crossing, including its centre, flush and clear.
                    const double U=S<0.?-120.:3710.,FarEdge=S<0.?2190.:5920.;
                    Paint(8,U,FarEdge,2130.,2290.);
                    for(double G:{2137.,2283.})Paint(2,U,FarEdge,G-2.,G+2.);
                    for(double A0=U+55.;A0<FarEdge;A0+=137.)Paint(1,A0,A0+1.7,2141.,2279.);
                    const double Stop=S<0.?1985.:3905.;
                    Paint(5,Stop-15.,Stop+15.,S<0.?2291.:1422.,S<0.?2998.:2129.);
                    for(double A0=U+42.;A0<FarEdge-95.;A0+=247.){
                        const double D=2210.-S*559.;
                        Paint(0,A0,A0+92.,D-5.,D+5.);
                    }
                }
                if(L<3700. && R>2200.)for(int K=0;K<15;++K){
                    const double Y0=1460.+100.*K;
                    if(Hi<Y0 || Lo>Y0+50.)continue;
                    // Short abrasions at different offsets, continuous across streamed tile boundaries.
                    double A0=2200.;
                    for(int Chip=0;Chip<5;++Chip){
                        const int Seed=(K*101+Chip*47+K*Chip*31)%197;
                        const double U=2260.+283.*Chip+Seed,W=4.+Seed%14;
                        Paint(0,A0,U,Y0,Y0+50.);
                        const double Wear=1.+Seed%6;
                        Paint(0,U,U+W,Y0+((Seed&1)?Wear:0.),Y0+50.-((Seed&1)?0.:Wear));
                        A0=U+W;
                    }
                    Paint(0,A0,3700.,Y0,Y0+50.);
                }
            }
            if(Hi>8750. && Lo<12750.){
                for(double Rail:{-50.,50.,0.})PlatzTracks(Rail,L,R,[&](FVector P0,FVector P1,double Side){
                    const double S=(P0.Y-P1.Y)/(P1.X-P0.X), W=P0.Y+S*P0.X;
                    if(Rail!=0.){
                        Paint(7,P0.X,P1.X,W-8,W+8,S);
                        Paint(2,P0.X,P1.X,W-3,W+3,S);
                        return;
                    }
                    if(Side==0. || P0.X<(Side>0.?-290.:500.) || P1.X>(Side>0.?5420.:5560.))return;
                    const double Inner=11058.+Side*350.,Outer=W-Side*188.;
                    constexpr double G=.0859652;
                    if(Side>0.)Paint(8,P0.X,P1.X,Inner,Outer,G,S-G);
                    else Paint(8,P0.X,P1.X,Outer,Inner,S,G-S);
                    Paint(5,P0.X,P1.X,Outer-7,Outer+7,S);
                    Paint(5,P0.X,P1.X,Inner-7,Inner+7,G);
                });
                for(double W:{9878.,12232.})Paint(5,1620.,4270.,W-7,W+7,.0859652);
                for(double Gap:{-8.,0.,8.}){
                    for(double W:{9795.,10623.,11493.,12315.})Paint(5,1620.,4260.,W+Gap-1.6,W+Gap+1.6,.0859652);
                    Paint(5,4710.+Gap,4713.+Gap,8985.,10218.);
                    Paint(5,4260.,4720.,10621.+Gap,10624.+Gap,.0859652);
                }
            }
            }
        }
        };
        Segment(FVector(-92110,-21346,0),FVector(-86451,-22739,0),0);
        {
            auto Corridor=[&](TConstArrayView<FVector> Line,int Kind,const FDistrictRoad* Road=nullptr){
                const int Last=Line.Num()-1;
                auto Mitre=[&](int K){
                    if(K<1 || K>=Last){
                        if(Last<3 || !Line[0].Equals(Line[Last],.1))return 0.;
                        K=0;
                    }
                    const FVector A=(Line[K]-Line[K?K-1:Last-1]).GetSafeNormal2D(),B=(Line[K+1]-Line[K]).GetSafeNormal2D();
                    return (A.X*B.Y-A.Y*B.X)/(1.+FVector::DotProduct(A,B));
                };
                for(int K=1;K<=Last;++K)Segment(Line[K-1],Line[K],Kind,Mitre(K-1),Mitre(K),Road);
            };
            // Eigerplatz. Approximate alignment of the fan in front of shutter bays 2 to 10.
            if((X==-176400 || X==-163800) && Y==50400){
                auto G=[](double U,double D){
                    return FVector(-165650.+.33492385534*U+.94224519692*D,54807.-.94224519692*U+.33492385534*D,0);
                };
                Segment(G(64,0),G(3620,0),606);
                Segment(G(544,1060),G(3320,1060),606,.325);
                Segment(G(1145,2120),G(2850,2120),606);
                Segment(G(1170,3180),G(2270,3180),606);
                auto Fan=[&](double A,double B,bool Main){
                    TArray<FVector,TInlineAllocator<9>> Path;
                    Path.Add(G(A,Main?2390.:12.));
                    const int Last=Main?5:6;
                    for(int J=0;J<=Last;++J){
                        const double T=double(J)/Last;
                        Path.Add(G(FMath::Lerp(A,B,T*T*(3.-2.*T)),Main?2510.+J*320.:100.+J*360.));
                    }
                    Path.Add(G(B,Main?4240.:2390.));Corridor(Path,605);
                };
                for(int I=0;I<9;++I)Fan(557.5+361.*I,1350.+510.*(I/3),false);
                for(int I=0;I<3;++I)Fan(1350.+510.*I,1860.,true);
                const FVector ExitLine[]={G(1860,4240),G(1860,4380),G(1821,4728),G(1712,5192),G(1540,5630),G(1317,6038),
                                         G(1052,6413),G(753,6752),G(432,7052),G(240,7211),G(96.39,7311)};
                Corridor(ExitLine,605);
            }
            if(X==-63000 && Y==63000){
                const FVector U=FVector(1709.,275.,0.).GetSafeNormal();
                const FVector Footing(-58290.,67334.,0.);
                Segment(Footing-U*1230.,Footing+U*1350.,607);
                Segment(FVector(-56581,67609,0),FVector(-56064,64408,0),608);
                Segment(FVector(-59909.345774,66431.348409,0),FVector(-61647.228234,66153.203562,0),609);
            }
            if(Y==-50400 && (X==-113400 || X==-100800)){
                Segment(FVector(-107338,-39696,0),FVector(-104081,-40598,0),616);
                Segment(FVector(-101719,-42104,0),FVector(-99522,-44672,0),616);
            }
            Segment(FVector(-30680,119151,0),FVector(-38388,125908,0),617);
            if(Y==-50400 && (X==-75600 || X==-63000))
                Segment(FVector(-62034,-42246,0),FVector(-60645,-41075,0),682);
            if((X==-50400 || X==-37800) && Y==63000){
                const FVector Centre(-38567,68777,0),U=FVector(456,-1618,0).GetSafeNormal2D(),D(-U.Y,U.X,0);
                Segment(Centre+615.*D-1700.*U,Centre+615.*D+1700.*U,687);
                Segment(Centre+410.*D,Centre+3050.*D,688);
            }
            if(X==0 && Y==0){
                Segment(FVector(6680,3550,0),FVector(8550,3550,0),684);
                const FVector Badgasse[]={{8650,1510,0},{8826,2580,0},{9054,3375,0},{9183,4098,0},{9250,4750,0}};
                Corridor(Badgasse,685);
            }
            if((X==0 || X==12600) && Y==0)Corridor(Aare::TychQuay,686);
            if((X==12600 || X==25200) && (Y==-12600 || Y==0)){
                const FVector Gross(27086,-960,0),Klein(23504,1053,0);
                const FVector U1=FVector(2202,-1453,0).GetSafeNormal2D(),U2=FVector(1656,-1098,0).GetSafeNormal2D();
                Segment(Gross-U1*813.,Gross+U1*3952.,690);
                Segment(Klein-U2*641.,Klein+U2*2784.,691);
            }
            if(X==25200 && (Y==-12600 || Y==0)){
                const FVector Kante(36193,1251,0),U=FVector(-1624,1199,0).GetSafeNormal2D();
                Segment(Kante-U*212.,Kante+U*2426.,692);
            }
            if((X==12600 || X==25200) && (Y==0 || Y==-12600)){
                const FVector Schulweg[]={{20710,2487,0},{21500,1820,0},{22120,981,0},{22850,301,0},
                    {24250,-704,0},{26520,-2214,0},{28251,-3374,0},{29688,-4338,0}};
                Corridor(Schulweg,689);
            }
            if(X==37800 && Y==-37800)
                Segment(FVector(44575,-33735,0),FVector(45475,-32662,0),683);
            if(X==-151200 && Y==0)Segment(FVector(-142843,5353,0),FVector(-146479,5181,0),679);
            if(X==-151200 && (Y==-12600 || Y==0)){
                const FVector KocherGabel[]={{-145143,-542,0},{-144614,-268,0},{-144114,316,0},
                    {-143747,911,0},{-143341,1741,0},{-143058,2666,0},{-143260,3383,0},
                    {-143452,4279,0},{-143907,4905,0}};
                const FVector KocherAst[]={{-143058,2666,0},{-142218,2760,0},{-141416,3109,0},{-140416,3760,0}};
                Corridor(KocherGabel,680);
                Corridor(KocherAst,681);
            }
            if((X==-100800 && (Y==100800 || Y==113400)) || (X==-88200 && Y==113400)){
                const FVector U=FVector(-692,-1519,0).GetSafeNormal2D();
                const FVector RoadOrigin=FVector(-91077,114416,0)+(FVector::UpVector^U)*1018.;
                Segment(RoadOrigin-9100.*U,RoadOrigin-600.*U,618);
                Segment(RoadOrigin-600.*U,RoadOrigin+2760.*U,618);
                Segment(RoadOrigin+2760.*U,RoadOrigin+9200.*U,618);
            }
            Corridor(SpitalLine,4);Corridor(MarktLine,5);Corridor(KramLine,6);
            Corridor(KaeTor,91);Corridor(KaeNord,92);Corridor(KaeFuss,93);
            Corridor(ZytTor,94);Corridor(ZytNord,95);Corridor(KaeHof,96);Corridor(KaeGasse,97);
            Corridor(Alley1,7);Corridor(Alley2,7);Corridor(Alley3,98);Corridor(Alley4,7);
            Segment(FVector(4205,-22671,0),FVector(4955,-16758,0),32);
#define SL_FALKEN_COURTS
#include "SLFalkenplatz.inl"
#undef SL_FALKEN_COURTS
#define SL_MATTE_COURTS
#include "SLMatteTurnhalle.inl"
#undef SL_MATTE_COURTS
#define SL_GYM_COURTS
#include "SLGymKirchenfeld.inl"
#undef SL_GYM_COURTS
#define SL_REX_COURTS
#include "SLKinoRex.inl"
#undef SL_REX_COURTS
#define SL_DZ_NORD_WEGE
#include "SLDampfNord.inl"
#undef SL_DZ_NORD_WEGE
#define SL_SCHANZEN_COURTS
#include "SLSchanzentreppe.inl"
#undef SL_SCHANZEN_COURTS
#define SL_SULGENBACH_WEGE
#include "SLSulgenbach.inl"
#undef SL_SULGENBACH_WEGE
#define SL_EIGER_WEGE
#include "SLEigerPassage.inl"
#undef SL_EIGER_WEGE
#define SL_BRUNNEN_WEGE
#include "SLWaldbrunnen.inl"
#undef SL_BRUNNEN_WEGE
#define SL_WERDT_COURTS
#include "SLWerdt.inl"
#undef SL_WERDT_COURTS
#define SL_MATTE_GASSE_WEGE
#include "SLMatteGasse.inl"
#undef SL_MATTE_GASSE_WEGE
#define SL_KORNHAUS_PATH
#include "SLKornhausFoyer.inl"
#undef SL_KORNHAUS_PATH
            Segment(FVector(-180087,-14732,0),FVector(-187629,-11328,0),604);
            if(Y==-12600 && (X==-201600 || X==-189000)){
                Segment(FVector(-188385,-10980,0),FVector(-193304,-8752,0),707);
                Segment(FVector(-192269,-9221,0),FVector(-189856,-3892,0),708);
            }
            Corridor(Alley5,8);Corridor(Alley6,9);Corridor(Alley7,10);
            Corridor(TramRoute,1); Corridor(RoadRoute,2);
            for(const auto& Road:DistrictRoads())if(Road.Near(X+6300.,Y+6300.,6790.))Corridor(Road.Route,Road.Mode,&Road);
            Segment(FVector(-107215,-7715,0),FVector(-107035,-5925,0),11);
            Segment(FVector(-105700,-3800,0),FVector(-108500,6700,0),3);
        }
    }
    static FColor RainRetention(const FVector& Up){
        const double Grade=FMath::Sqrt(FMath::Max(0.,1.-Up.Z*Up.Z));
        const int Depth=FMath::RoundToInt32(255.*(1.-FMath::SmoothStep(.018,.096,Grade)));
        return FColor(uint8(Depth),255,255,255);
    }
    // Shared weather materials handle most road sections. Do not create a
    // throwaway dynamic material (and its render updates) for each of them.
    static void SetRoadColour(UProceduralMeshComponent* Mesh,int32 Section,int32 Id){
        auto* TemplateMat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
        if(!TemplateMat)return;
        auto* Colour=UMaterialInstanceDynamic::Create(TemplateMat,Mesh);
        if(!Colour)return;
        const FLinearColor Tone=Id==10?FLinearColor(.345f,.047f,.039f):Id==12?FLinearColor(.111f,.117f,.129f):Id==3?FLinearColor(.099f,.094f,.089f):Id==4?FLinearColor(.229f,.092f,.027f):Id==5?FLinearColor(.64f,.603f,.506f):Id==0?FLinearColor(.77,.463,.081):Id==1?FLinearColor(.027,.03,.035):FLinearColor(.39,.41,.43);
        Colour->SetVectorParameterValue(TEXT("DiffuseColor"),Tone); Colour->SetVectorParameterValue(TEXT("Color"),Tone);
        Colour->SetScalarParameterValue(TEXT("Roughness"),Id==2?.26f:.7f); Colour->SetScalarParameterValue(TEXT("Metallic"),Id==2?.78f:0.f);
        Mesh->SetMaterial(Section,Colour);
    }
#include "SLGrass.inl"
    void ApplyLines(UProceduralMeshComponent* Mesh,FInkSlots& Marks,int32 X,int32 Y,int Only=-1){
        for(int32 Id=0;Id<int(UE_ARRAY_COUNT(Marks));++Id){
            if(Only>=0 && Id!=Only)continue;
            auto& Layer=Marks[Id]; if(Layer.Points.IsEmpty())continue;
            if(!Cover.IsEmpty() && (Id==3 || Id==6 || Id==8 || Id>=11))
                ReservePaving(FIntPoint(X,Y),Layer);
            TArray<FVector> N;N.Init(FVector::UpVector,Layer.Points.Num());
            // Only the shared terrain component needs reserved collision and deck slots.
            const int Section=Only>=0?Mesh->GetNumSections():Id==7?28:Id==12?34:Id==8?29:Id==10?32:Id==11?33:Id==9?30:Id==6?21:Id<3?8+Id:14+Id;
            TArray<FVector2D> Mapping; Mapping.Reserve(Layer.Points.Num());
            const bool Stripe=(Id==0 || Id==5) && Usable(MarkingFinish.Get()) &&
                              Layer.StrokeEnds.Num()==Layer.Points.Num() && Layer.Crossfall.Num()==Layer.Points.Num();
            if(Stripe || Id==3 || (Id>=6 && Id<10) || Id==11 || Id==12){
                TArray<FProcMeshTangent> Frames;Frames.SetNum(N.Num());
                for(int32 J=0;J<Layer.Triangles.Num();J+=3){
                    const int32* Tri=Layer.Triangles.GetData()+J;
                    const FVector A=Layer.Points[Tri[0]],B=Layer.Points[Tri[1]],D=Layer.Points[Tri[2]];
                    FVector Normal=FVector::CrossProduct(D-A,B-A).GetSafeNormal();
                    if(Normal.Z<0.)Normal=-Normal;
                    if(Normal.IsNearlyZero())Normal=FVector::UpVector;
                    const FVector Dir=FVector::CrossProduct(FVector::RightVector,Normal).GetSafeNormal();
                    for(int K=0;K<3;++K){N[Tri[K]]=Normal;Frames[Tri[K]]=FProcMeshTangent(Dir,false);}
                }
                if(Stripe){
                    for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)*.01,(Q.Y+Y)*.01);
                    TArray<FColor> Dye;
                    Dye.Init(Id==0?FColor::Red:FColor::Black,Layer.Points.Num());
                    for(int32 K=0;K+1<Layer.BlueStarts.Num();K+=2)
                        for(int32 J=Layer.BlueStarts[K];J<Layer.BlueStarts[K+1];++J)Dye[J]=FColor::Blue;
                    Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,Layer.Crossfall,Layer.StrokeEnds,{},Dye,Frames,false);
                    Mesh->SetMaterial(Section,MarkingFinish.Get());
                    continue;
                }
                auto* PavedSurface=Id==6?SettsFinish.Get():Id==8?FootwayFinish.Get():CarriageFinish.Get();
                if((Id==3 || Id==8 || Id==6 || Id==12) && Layer.Crossfall.Num()==Layer.Points.Num() && SurveyFinish(PavedSurface)){
                    for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)*.01,(Q.Y+Y)*.01);
                    TArray<FColor> Drain;Drain.Reserve(N.Num());
                    for(const FVector& Up:N)Drain.Add(RainRetention(Up));
                    Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,Layer.Crossfall,{},{},Drain,Frames,false);
                    Mesh->SetMaterial(Section,PavedSurface);
                    continue;
                }
                // Use the weather-bound ground instance on the surveyed paths as well.
                // Reuse world metres across tile boundaries. Legacy projects without
                // this optional material retain the independent Fab gravel section.
                if(Id==11 && Materials[0].IsValid()){
                    auto* Surface=Materials[0].Get();
                    const auto* Parent=Surface->GetMaterial();
                    if(Parent && Parent->GetFName()==FName(TEXT("M_BernUfer_V3"))){
                        const auto& Track=Layer.Crossfall;
                        check(Track.Num()==Layer.Points.Num());
                        for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)*.01,(Q.Y+Y)*.01);
                        Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,Track,{},{},{},Frames,false);
                        Mesh->SetMaterial(Section,Surface);
                        continue;
                    }
                }
                const double Unit=Id==12?1./380.:Id==3?1./625.:Id==8?1./260.:Id==11?1./200.:.01;
                for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)*Unit,(Q.Y+Y)*Unit);
                Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,{},{},{},{},Frames,false);
                const TCHAR* Finish=Id==12?StationAsphalt:Id==3?StreetAsphalt():
                    Id==8?TEXT("/Game/CitySampleBuildings/Material/MI/Concrete/MI_Bldg_Concrete_Dirty.MI_Bldg_Concrete_Dirty"):
                    Id==11?TEXT("/Game/A_Surface_Footstep/Environment_Assets/Materials/M_Ground_Gravel_Inst.M_Ground_Gravel_Inst"):
                    Id==9?TEXT("/Game/Seekerland/Materials/M_BernLime_V3.M_BernLime_V3"):
                    Id==7?TEXT("/Game/Seekerland/Materials/M_BernBronze_V3.M_BernBronze_V3"):
                    TEXT("/Game/Seekerland/Materials/M_BernSetts_V3.M_BernSetts_V3");
                auto* Paving=LoadObject<UMaterialInterface>(nullptr,Finish,nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(!Usable(Paving) && Id==12)Paving=LoadObject<UMaterialInterface>(nullptr,StreetAsphalt(),nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(!Usable(Paving) && Id==11)Paving=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernLime_V3.M_BernLime_V3"),nullptr,LOAD_NoWarn);
                if(!Usable(Paving) && Id==8)Paving=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernGrey_V3.M_BernGrey_V3"),nullptr,LOAD_NoWarn);
                if(Usable(Paving))Mesh->SetMaterial(Section,Paving);
                else SetRoadColour(Mesh,Section,Id);
                continue;
            }
            for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)/325.,(Q.Y+Y)/325.);
            Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,{},{},{},{},{},false);
            SetRoadColour(Mesh,Section,Id);
        }
    }
    // Timer runs once per frame at most. Commit material sections on the game thread.
    void PumpDecor(){
        if(LastWorkFrame==GFrameCounter)return;
        const double Start=FPlatformTime::Seconds();
        PaceVisuals(WeakWorld.Get(),Start);
        if(!Decor && !DelayedGroves.IsEmpty() && !RoadReady()){
            if(Start<NextOptionalAt)return;
            LastWorkFrame=GFrameCounter;
            for(int N=0;N<2 && !DelayedGroves.IsEmpty();++N){
                auto* Item=DelayedGroves.Pop(EAllowShrinking::No).Get();
                if(Item && IsValid(Item->GetOwner()) && !Item->IsRegistered())Item->RegisterComponent();
                if(FPlatformTime::Seconds()-Start>=.0018)break;
            }
            const double End=FPlatformTime::Seconds();
            EndTileWork(Start,End);
#if !UE_BUILD_SHIPPING
            const double GroveMs=(End-Start)*1000.;
            if(GroveMs>4.)UE_LOG(LogTemp,Display,TEXT("SL_DECOR grove=1 ms=%.2f"),GroveMs);
#endif
            return;
        }
        // Decode markings off-thread even if the previous cell still had work
        // outstanding when we teleported. Do not retain the world in the task.
        while(!Decor && !RoadQueue.IsEmpty()){
            if(!RoadReady())break;
            FRoadWork Pending=MoveTemp(RoadQueue[0]);
            RoadQueue.RemoveAt(0,1,EAllowShrinking::No);
            auto* Base=Pending.Base.Get();
            if(!Base || !Base->IsRegistered() || !IsValid(Base->GetOwner()))continue;
            LastWorkFrame=GFrameCounter;
            Decor=MakeShared<FDecor,ESPMode::ThreadSafe>();
            DecorBase=Base;
            Decor->Street=true; Decor->X=Pending.X; Decor->Y=Pending.Y;
            DecorTask=UE::Tasks::Launch(TEXT("Bern.Road"),
                [Out=Decor,Vtx=MoveTemp(Pending.Points),Ix=MoveTemp(Pending.Indices)](){
                    ShapeLines(Out->Marks,Vtx,Ix,Out->X,Out->Y);
                },UE::Tasks::ETaskPriority::BackgroundNormal);
            return;
        }
        if(Start<NextOptionalAt)return;
        // Never perform decal traces, material lookups or component creation
        // in the collision pass on travel. Each tile owns its wear exactly once.
        if(!Decor && NextWear!=INDEX_NONE && DistrictReady()){
            auto& Cell=Cells[NextWear];
            NextWear=INDEX_NONE;
            auto* Owner=Cell.Owner.Get();
            auto* Base=Owner ? Cast<USLBernMesh>(Owner->GetRootComponent()) : nullptr;
            if(Cell.WearPending && Base && Base->IsRegistered() && !Owner->IsActorBeingDestroyed()){
                Cell.WearPending=false;
                const FVector O=Cell.Centre-FVector(6300.,6300.,0.);
                RoadWear(Base,FMath::RoundToInt32(O.X),FMath::RoundToInt32(O.Y));
                const double End=FPlatformTime::Seconds();
                EndTileWork(Start,End);
#if !UE_BUILD_SHIPPING
                if(End-Start>.004)UE_LOG(LogTemp,Display,TEXT("SL_WEAR x=%.0f y=%.0f ms=%.2f"),O.X+6300.,O.Y+6300.,1000.*(End-Start));
#endif
                return;
            }
        }
        if(!Decor || !DecorTask.IsCompleted())return;
        LastWorkFrame=GFrameCounter;
        auto* Root=DecorBase.Get();
        if(!Root || !Root->IsRegistered() || !IsValid(Root->GetOwner())){
            if(auto* Stale=DecorLayer.Get())Stale->DestroyComponent();
            DecorLayer.Reset(); Decor.Reset(); return;
        }
        auto* Layer=DecorLayer.Get();
        if(!Layer){
            // A road bounding box can overlap the tile without a single
            // clipped face. Skip allocating and destroying an empty component.
            while(Decor->Cursor<13 && (Decor->Street ? Decor->Marks[Decor->Cursor].Points.IsEmpty() :
                   Decor->Panels[Decor->Cursor].ProcIndexBuffer.IsEmpty()))++Decor->Cursor;
            if(Decor->Cursor==13){DecorBase.Reset();Decor.Reset();return;}
            Layer=NewObject<UProceduralMeshComponent>(Root->GetOwner());
            Root->GetOwner()->AddInstanceComponent(Layer);
            Layer->SetupAttachment(Root);
            Layer->SetMobility(EComponentMobility::Static);
            Layer->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Layer->SetGenerateOverlapEvents(false);
            Layer->SetCanEverAffectNavigation(false);
            // The paint sits directly on the ground, which already casts the shadow.
            if(Decor->Street)Layer->SetCastShadow(false);
            else Layer->SetCullDistance(30200.f);
            DecorLayer=Layer;
        }
        do {
            const int Slot=Decor->Cursor++;
            if(Decor->Street)ApplyLines(Layer,Decor->Marks,Decor->X,Decor->Y,Slot);
            else ApplyPanels(Layer,Decor->Panels,Slot);
        }while(Decor->Cursor<13 && FPlatformTime::Seconds()-Start<.0018);
        if(Decor->Cursor==13){
            if(Layer->GetNumSections()>0)Layer->RegisterComponent();
            else Layer->DestroyComponent();
        }
        const double End=FPlatformTime::Seconds();
        EndTileWork(Start,End);
#if !UE_BUILD_SHIPPING
        const double TimeMs=(End-Start)*1000.;
        if(TimeMs>4.)UE_LOG(LogTemp,Display,TEXT("SL_DECOR road=%d slot=%d ms=%.2f"),int(Decor->Street),Decor->Cursor,TimeMs);
#endif
        if(Decor->Cursor==13){DecorLayer.Reset();Decor.Reset();}
    }
    bool Load(FCell& C,bool Slice=true)
    {
        if(C.Owner.IsValid()) return true;
        UWorld* World=WeakWorld.Get();
        if(!World) return false;
#if !UE_BUILD_SHIPPING
        const double LoadStart=FPlatformTime::Seconds();
#endif
        FMemoryReader R(Bytes); R.Seek(C.Offset);
        auto Abort=[&C](){ if(C.Owner.IsValid()) C.Owner->Destroy(); C.Owner.Reset(); return false; };
        int32 X = 0, Y = 0;
        R << X << Y;
        if (R.IsError()) return Abort();
        AActor* Actor = World->SpawnActor<AActor>();
        if (!Actor) return Abort();
        C.Owner=Actor;
        C.Detailed=C.Planted=false;
        auto* Mesh = NewObject<USLBernMesh>(Actor);
        Actor->SetRootComponent(Mesh);
        Actor->AddInstanceComponent(Mesh);
        Mesh->SetRelativeLocation(FVector(X,Y,0));
        // A streamed tile stays fixed. Replicate positions in world coordinates:
        // each process builds its own terrain with independent component IDs.
        Mesh->SetMobility(EComponentMobility::Static);
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));
        Mesh->bUseComplexAsSimpleCollision = true;
        Mesh->bUseAsyncCooking = false;
        const bool bPaint=FApp::CanEverRender() && World->GetNetMode()!=NM_DedicatedServer && PaintCell(X,Y);
        for (int32 S = 0; S < 3; ++S)
        {
            int32 N = 0, M = 0;
            R << N << M;
            if (R.IsError() || N < 0 || M < 0 || M % 3 || N > 500000 ||
                R.TotalSize()-R.Tell() < 32LL*N + 4LL*M) return Abort();
            if (!N && !M && S) continue;
            if (!N || !M) return Abort();
            TArray<FVector> P, Normals;
            TArray<FVector2D> UV,Canopy;
            TArray<FVector2D> Exposure;
            TArray<int32> Indices;
            TArray<FProcMeshTangent> Tangents;
            P.Reserve(N);
            Normals.Reserve(N);
            UV.Reserve(N);
            if(S==0)Canopy.Reserve(N);
            Tangents.Reserve(N);
            // The section bounds above cover the complete vertex block.
            // Advance the archive once, then read each 32-byte record
            // directly. Memcpy also works on an unaligned archive offset.
            const uint8* VertexBytes=Bytes.GetData()+R.Tell();
            R.Seek(R.Tell()+32LL*N);
            for (int32 I = 0; I < N; ++I)
            {
                float V[8];
                FMemory::Memcpy(V,VertexBytes+I*sizeof(V),sizeof(V));
                for (float A : V) if (!FMath::IsFinite(A)) return Abort();
                P.Emplace(V[0],V[1],V[2]);
                // The Lösch fountain terrace is lower than the lintel on the adjacent facade.
                if(S>0 && X==0 && Y==-12600 && V[2]==3834.f && V[0]>=3995.f && V[0]<=4258.f && V[1]>=5912.f && V[1]<=6441.f){
                    P.Last().Z=3678.;
                    if(S==1 && V[0]==4037.f && V[1]==6441.f)P.Last().X=4093.;
                }
                // The Freiburgstrasse glazing steps back beneath the first floor.
                if(S==2 && X==-189000 && Y==-12600 && V[2]==3616.f && V[4]<-.91f &&
                    ((V[0]==1371.f && V[1]==1272.f) || (V[0]==8913.f && V[1]==-2132.f)))P.Last().Z=4840.;
                if(S==2 && X>=-100800 && X<=-88200 && Y>=-37800 && Y<=-25200){
                    const double U=.971014*(X+V[0]+92110.)-.239022*(Y+V[1]+21346.);
                    const double D=.239022*(X+V[0]+92110.)+.971014*(Y+V[1]+21346.);
                    if((U>330. && U<5510. && D> -6740. && D< -6700. && V[2]>=3704. && V[2]<=3721.) ||
                       (U>2200. && U<3760. && D> -9610. && D< -8100. && FMath::Abs(V[2]-3705.)<1.))P.Last().Z+=250.;
                }
                Normals.Emplace(V[3],V[4],V[5]);
                if(S==0){
                    const double East=X+V[0], South=Y+V[1];
#define SL_EIGER_GRADES
#include "SLEigerPassage.inl"
#undef SL_EIGER_GRADES
                    if(East>=-146400. && East<=-145800. && South>=1800. && South<=2400.){
                        // Four grid points underneath the level rim of the Kocherpark pool.
                        P.Last().Z=FMath::Clamp(P.Last().Z,2790.,2804.);
                        Normals.Last()=FVector(0,.023333,1).GetSafeNormal();
                    }
                    // Remove the three survey spikes on the north-west approach.
                    // The tile edge has duplicated vertices. Use world coordinates
                    // and area-weighted normals from both incident triangle fans.
                    if(East==-183000. && South==88200. && V[2]==4699.f){
                        P.Last().Z=4611.;Normals.Last()=FVector(.14438,-.07583,1).GetSafeNormal();
                    }else if(East==-183200. && South==88200. && V[2]==4727.f){
                        P.Last().Z=4655.;Normals.Last()=FVector(.30,-.17167,1).GetSafeNormal();
                    }else if(East==-181800. && South==86400. && V[2]==4715.f){
                        P.Last().Z=4617.;Normals.Last()=FVector(-.02083,.10667,1).GetSafeNormal();
                    }
                    // Lower only the inner nodes of the 30 m skatepark patch.
                    // The outer 20 nodes stay exact on all four edges.
                    if(East>=-72600. && East<=-70800. && South>=94800. && South<=96600. && P.Last().Z>342.){
                        P.Last().Z=342.;Normals.Last()=FVector::UpVector;
                    }
                    // Match the two stop aprons to a continuous grade. Include the
                    // triangles supporting the footway up to the east wall at Wander.
                    if(South>=64800. && South<=70800. && FMath::Abs(East+121620.9-.122*(South-67850.))<=1200.){
                        P.Last().Z=2056.-.005*(South-67850.);Normals.Last()=FVector(0,.005,1).GetSafeNormal();
                    }
                    if(South>=106200. && South<=111600. && (FMath::Abs(East+116227.-.178*(South-109000.))<=1080. ||
                       (East==-115200. && South<=108600.) ||
                       (East==-114600. && South>=108600. && South<=111000.))){
                        P.Last().Z=2996.+.046*(South-109000.);Normals.Last()=FVector(0,-.046,1).GetSafeNormal();
                    }
                    if(East> -30600. && East< -28600. && South> -31600. && South< -30600.){
                        const double KU=.217188837*(East+29631.)-.976129607*(South+31080.);
                        const double KD=.976129607*(East+29631.)+.217188837*(South+31080.);
                        if(FMath::Abs(KU)<=255. && FMath::Abs(KD)<=790.){
                            P.Last().Z=3971.+.047*KU;
                            Normals.Last()=FVector(-.010208,.045878,1).GetSafeNormal();
                        }
                    }
                    // Only flatten high riverbed samples on the short reach north of Dalmazi.
                    if(East>=-46000. && East<=-42000. && South>=17600. && South<=22400. &&
                       P.Last().Z>58. && P.Last().Z<=63.){P.Last().Z=58.; Normals.Last()=FVector::UpVector;}
                    // Morillon. Interpolate only the two isolated pits between the tower blocks.
                    if(East==-57600. && South==172800. && P.Last().Z==4111.){P.Last().Z=4795.;Normals.Last()=FVector::UpVector;}
                    if(East==-57600. && South==173400. && P.Last().Z==4055.){P.Last().Z=4812.;Normals.Last()=FVector::UpVector;}
                    // Use a level landing for the well rim only. Cut the opening before generating any street dressing.
                    if(East>=-84200. && East<=-83600. && South>=-29000. && South<=-28400. && P.Last().Z<4010.){
                        P.Last().Z=4023.+.008*(South+28700.);
                        Normals.Last()=FVector(0,-.008,1).GetSafeNormal();
                    }
                    // Outlying sample on the west side of the Stadttheater approach.
                    if(East==-31600. && South==-29600. && P.Last().Z>3988.){
                        P.Last().Z=3988.; Normals.Last()=FVector(.16,.05,1).GetSafeNormal();
                    }
                    // Blend out the DEM spike at the Zieglerstrasse junction.
                    if(East> -175400. && East< -169300. && South> -7000. && South<7800.){
                        const double D=FMath::Abs(East+172354.-.177*South);
                        const double A=FMath::Clamp(FMath::Min3((1630.-D)/355.,(South+7000.)/1100.,(7800.-South)/1800.),0.,1.);
                        const double G=3361.-.056*South-.014*FMath::Max(0.,South-750.)+.042*FMath::Max(0.,South-5750.)-.01*D;
                        P.Last().Z=FMath::Lerp(P.Last().Z,G,A);
                        Normals.Last()=FMath::Lerp(Normals.Last(),FVector(0,.06,1),A).GetSafeNormal();
                    }
                    if(East> -179700. && East< -155500. && South>63000. && South<84200.){
                        const FVector Here(East,South,0);
                        double Best=1200.*1200.,H=P.Last().Z;
                        FVector Slope=FVector::UpVector;
                        for(int J=1;J<=22;++J){
                            const FVector A=Schwarzenburg[J-1],D=Schwarzenburg[J]-A;
                            const double T=FMath::Clamp(((Here-A)|D)/D.SizeSquared(),0.,1.);
                            const FVector Off=Here-A-D*T;
                            if(Off.SizeSquared()>=Best)continue;
                            Best=Off.SizeSquared();
                            H=FMath::Lerp(SchwarzenZ[J-1],SchwarzenZ[J],T)-.009*FMath::Sqrt(Best);
                            Slope=(FVector::UpVector-D*((SchwarzenZ[J]-SchwarzenZ[J-1])/D.SizeSquared())+Off.GetSafeNormal()*.009).GetSafeNormal();
                        }
                        const double Alpha=(1.-FMath::SmoothStep(1060.,1200.,FMath::Sqrt(Best)))*FMath::Clamp(FMath::Min(South-63000.,84200.-South)/900.,0.,1.);
                        P.Last().Z=FMath::Lerp(P.Last().Z,H,Alpha);
                        Normals.Last()=FMath::Lerp(Normals.Last(),Slope,Alpha).GetSafeNormal();
                    }
                    if(South> -27100. && South< -15400. && East> -34000. && East< -29000.){
                        const double CrossK=East+31865.+.224*(South+21000.);
                        const double BlendK=(1.-FMath::SmoothStep(355.,CrossK<0.?995.:814.,FMath::Abs(CrossK)))*
                            FMath::SmoothStep(-27100.,-26000.,South)*(1.-FMath::SmoothStep(-16500.,-15400.,South));
                        const double DeckK=3813.+221.*FMath::SmoothStep(-22400.,-14900.,South)+.0000025*FMath::Square(FMath::Max(0.,-22400.-South))+
                            .065*FMath::Max(0.,-CrossK-255.)-.018*FMath::Max(0.,CrossK-255.);
                        P.Last().Z=FMath::Lerp(P.Last().Z,DeckK,BlendK);
                        Normals.Last()=FMath::Lerp(Normals.Last(),FVector::UpVector,BlendK).GetSafeNormal();
                    }
                    // Kornhaus terrace. Both halves of the cell seam share the high sample.
                    if(East==-32600. && South==-25200. && P.Last().Z==3913.){
                        P.Last().Z=3870.;Normals.Last()=FVector::UpVector;
                    }
                    if(East==-32800. && South==-25400. && P.Last().Z==3894.){
                        P.Last().Z=3878.;Normals.Last()=FVector::UpVector;
                    }
                    // Four isolated lows on the landward Marzili bend, above the river mesh.
                    if(East==-53400. || East==-54600.){
                        double& Z=P.Last().Z;
                        if(East==-53400. && South==59400. && Z==151.)Z=193.;
                        if(East==-53400. && South==60000. && Z==162.)Z=198.;
                        if(East==-53400. && South==60600. && Z==98.)Z=188.;
                        if(East==-54600. && South==61800. && Z==169.)Z=260.;
                        if(Z!=V[2] && South>=59400. && South<=61800.)Normals.Last()=FVector::UpVector;
                    }
                    if(Aare::Bath(FVector(East,South,0),720.)){P.Last().Z=248.; Normals.Last()=FVector::UpVector;}
                    // Remove the asymmetric dip below the outbound tracks without flattening the bank.
                    if(East>=-16600. && East<=-9900.){
                        const double D=190600.+.49*(East+14500.)-South;
                        if(D>0. && D<1650.){
                            const double H=5112.+.005*(East+14500.)-.12*FMath::Max(0.,D-1150.);
                            if(P.Last().Z<H){
                                const double Fade=FMath::SmoothStep(0.,900.,FMath::Min(East+16600.,-9900.-East));
                                P.Last().Z=FMath::Lerp(P.Last().Z,H,Fade);
                                Normals.Last()=FMath::Lerp(Normals.Last(),FVector::UpVector,Fade).GetSafeNormal();
                            }
                        }
                    }
                    if(South==-12400. && (East==-163800. || East==-163600. || East==-167200.)){
                        P.Last().Z=East==-163800.?4008.:East==-163600.?4012.:4003.;
                        Normals.Last()=FVector::UpVector;
                    }
                    if(East==-164200. && South==-12600.){P.Last().Z=4019.;Normals.Last()=FVector::UpVector;}
                    if(East==-112200. && South==-13800.){P.Last().Z=4504.;Normals.Last()=FVector::UpVector;}
                    if(East==-111600. && (South==-12000. || South==-11400.)){
                        P.Last().Z=South==-12000.?4361.:4337.;Normals.Last()=FVector::UpVector;
                    }
                    // Three high returns on the eastern track fan at the Käfigturm.
                    if(East==-57000. && South==-17600. && P.Last().Z==4234.){P.Last().Z=4166.;Normals.Last()=FVector::UpVector;}
                    if(East==-56800. && South==-17600. && P.Last().Z==4182.){P.Last().Z=4161.;Normals.Last()=FVector::UpVector;}
                    if(East==-57000. && South==-17400. && P.Last().Z==4183.){P.Last().Z=4165.;Normals.Last()=FVector::UpVector;}
                    if(East==-5000. && South==37400. && P.Last().Z==3293.){P.Last().Z=3273.;Normals.Last()=FVector::UpVector;}
                    if(East==-11400. && South==41000. && P.Last().Z==3090.){P.Last().Z=3070.;Normals.Last()=FVector::UpVector;}
                    if(X==-63000 && Y==-12600 && V[2]>4150.f && V[2]<4320.f){
                        const FVector Axis=FVector(2683,-330,0).GetSafeNormal2D(),Across(-Axis.Y,Axis.X,0);
                        const FVector Local(East+61461.,South+7255.,0);
                        const double U=FVector::DotProduct(Local,Axis),D=FVector::DotProduct(Local,Across);
                        const double Outside=FMath::Max(FMath::Abs(U-3030.)-3030.,FMath::Abs(D-1830.)-1830.);
                        if(Outside<510.){
                            const double Weight=FMath::Clamp((510.-Outside)/224.,0.,1.);
                            const FVector PlazaNormal=(FVector::UpVector-Axis*.00626694-Across*.01013824).GetSafeNormal();
                            P.Last().Z=FMath::Lerp(P.Last().Z,FederalDatum(U,D),Weight);
                            Normals.Last()=FMath::Lerp(Normals.Last(),PlazaNormal,Weight).GetSafeNormal();
                        }
                    }
                    // Remove raised survey ridges only where the new platform and ballast meshes replace them.
                    if(East<-107000. && East>-124000. && P.Last().Z>3870. && P.Last().Z<4120.){
                        const double U=.963460613*(East+115764.)-.267850046*(South+21138.);
                        const double D=.267850046*(East+115764.)+.963460613*(South+21138.);
                        if(U>=-5660. && U<=6670. && D>=-5850. && D<=4670.){
                            P.Last().Z=3999.; Normals.Last()=FVector::UpVector;
                        }
                    }
                    if(East> -112000. && East< -94000. && South> -39700. && South< -19500. && P.Last().Z>3999. && P.Last().Z<4088.){
                        const double U=.963460613*(East+115764.)-.267850046*(South+21138.);
                        const double D=.267850046*(East+115764.)+.963460613*(South+21138.);
                        for(int32 J=1;J<int32(UE_ARRAY_COUNT(ThroughRows));++J){
                            const auto& L=ThroughRows[J-1];
                            const auto& R1=ThroughRows[J];
                            if(U<L[0] || U>R1[0])continue;
                            const double T=(U-L[0])/(R1[0]-L[0]);
                            if(D>=FMath::Lerp(L[1],R1[1],T)-825. && D<=FMath::Lerp(L[5],R1[5],T)+825.){
                                P.Last().Z=3999.;Normals.Last()=FVector::UpVector;
                            }
                            break;
                        }
                    }
                    // The open excavation point cloud protruded into the public pavement east of Schanzenstrasse.
                    if(East>=-108600. && East<=-103200. && South>=-12600. && South<=-9000. && P.Last().Z<4080.){
                        P.Last().Z=4207.-.018*(South+9000.)-.008*(East+103200.);
                        Normals.Last()=FVector::UpVector;
                    }
                    // Grade the Kunsthalle apron to the foot of the curved staircase.
                    // Use global coordinates on both sides of the Y=25200 cell seam.
                    if(East>=-20200. && East<=-19000. && South>=24600. && South<=27000.){
                        const double DX=East+18883.,DY=South-25751.,Inv=1./FMath::Sqrt(104.*104.+581.*581.);
                        const double Rho=FMath::Sqrt(DX*DX+DY*DY),U=(DX*104.+DY*581.)*Inv,D=(-DX*581.+DY*104.)*Inv;
                        const double W=FMath::SmoothStep(320.,482.,D)*(1.-FMath::SmoothStep(980.,1290.,Rho))*
                            (1.-FMath::SmoothStep(160.,375.,FMath::Abs(U)-D));
                        const double ApronZ=3131.+.084*FMath::Max(0.,830.-Rho)+.057*FMath::Max(0.,Rho-830.);
                        if(W>0. && P.Last().Z>ApronZ){
                            P.Last().Z=FMath::Lerp(P.Last().Z,ApronZ,W);
                            const double DZ=(Rho<830.?.084:-.057)/Rho;
                            Normals.Last()=FMath::Lerp(Normals.Last(),FVector(DX*DZ,DY*DZ,1),W).GetSafeNormal();
                        }
                    }
                    // Rebuild the local two-metre DEM cliff directly under the twin stair flights.
                    if(East>=36400. && East<=40200. && South> -24400. && South< -23000.){
                        const double U=(38300.-East-.1*(South+23500.))*.99503719021;
                        const double D=(.1*(East-38300.)-South-23500.)*.99503719021;
                        if(FMath::Abs(U)<=1830. && D> -245. && D<690.){
                            P.Last().Z=D>0.?1582.:2094.+.025*U;
                            Normals.Last()=FVector::UpVector;
                        }
                    }
                    // Remove isolated survey spikes under the two monument plinths before building collision and road strips.
                    // Remove the single raised sample cutting the downhill cycle lane.
                    if(East< -119000. && South> -25300. && South< -14500. && P.Last().Z>3999. && P.Last().Z<4090.){
                        const double Run=-.963460613*(East+115764.)+.267850046*(South+21138.);
                        const double Side=.267850046*(East+115764.)+.963460613*(South+21138.);
                        constexpr int End49=int(UE_ARRAY_COUNT(West49))-1;
                        if(Run>5200. && Run<33700.)for(int J=1;J<=End49;++J){
                            const auto& L=West49[J-1];const auto& NextRow=West49[J];
                            if(Run>NextRow[0] && J!=End49)continue;
                            const double T=(Run-L[0])/(NextRow[0]-L[0]);
                            if(FMath::Abs(Side-FMath::Lerp(L[1],NextRow[1],T))<FMath::Lerp(L[2],NextRow[2],T)+550.){
                                P.Last().Z=3999.;Normals.Last()=FVector::UpVector;
                            }
                            break;
                        }
                    }
                    if(East==-116400. && South==-30000. && P.Last().Z>5500.) {P.Last().Z=5418.;Normals.Last()=FVector::UpVector;}
                    // Restore the local grade below two monument bases. A newer survey
                    // without these high returns should not be flattened.
                    if(East==-105600. && South==-4200. && FMath::Abs(P.Last().Z-4178.)<.5){
                        P.Last().Z=4154.; Normals.Last()=FVector(10.,24.,1200.).GetSafeNormal();
                    }else if(East==-105600. && South==-3600. && FMath::Abs(P.Last().Z-4246.)<.5){
                        P.Last().Z=4141.; Normals.Last()=FVector(20.,36.,1200.).GetSafeNormal();
                    }else if(East==-108600. && South==6600. && FMath::Abs(P.Last().Z-3908.)<.5){
                        P.Last().Z=3854.; Normals.Last()=FVector(-8.,38.,1200.).GetSafeNormal();
                    }
                    // Residual low ridge beneath Kirchenfeldbrücke, inside the measured channel only.
                    if(East>=-21001. && East<=-19599. && South>=6799. && South<=10601. && P.Last().Z>21.01 && P.Last().Z<52.){
                        P.Last().Z=21.; Normals.Last()=FVector::UpVector;
                    }
                    if(East>-92200. && East<-82500. && South>-17500. && South<-9000.){
                        const double U=.971014*(East+92110.)-.239022*(South+21346.);
                        const double L=.239022*(East+92110.)+.971014*(South+21346.);
                        // DEM contains sunken station access pits, without their stairs.
                        if(U>2440 && U<4540 && L>11920 && L<13300 && P.Last().Z<4215.){
                            P.Last().Z=4226.-(U-3200.)*.006;
                            Normals.Last()=FVector::UpVector;
                        }
                        if(U>2680 && U<4300 && L>6800 && L<8580 && P.Last().Z<4203.){
                            P.Last().Z=4203.+(L-6800.)*.008;
                            Normals.Last()=FVector::UpVector;
                        }
                    }
                    // Local pavement grades in the surveyed station frame, before road skins and collision.
                    if(East>-94800. && East<-81000. && South>-30200. && South<-11900.){
                        const double U=.971014*(East+92110.)-.239022*(South+21346.);
                        const double L=.239022*(East+92110.)+.971014*(South+21346.);
                        auto Apron=[&](double Across,double Depth,double H,double Du,double Dl){
                            const double W=FMath::Min3(1.,Across,Depth);
                            if(W<=0.)return;
                            P.Last().Z=FMath::Lerp(P.Last().Z,H,W);
                            const FVector GradeNormal(-.971014*Du-.239022*Dl,.239022*Du-.971014*Dl,1.);
                            Normals.Last()=FMath::Lerp(Normals.Last(),GradeNormal,W).GetSafeNormal();
                        };
                        Apron(FMath::Min((U+340.)/700.,(6350.-U)/750.),FMath::Min((L+1620.)/340.,(1610.-L)/580.),
                            4095.+FMath::Max(0.,L)*.010+1.5*FMath::Clamp((-L-200.)/550.,0.,1.),0.,L>0.?.010:0.);
                        const double T=FMath::Clamp((L-4300.)/4400.,0.,1.),Crossfall=.004-.012*T;
                        Apron(FMath::Min((U-4210.)/790.,(8670.-U)/710.),FMath::Min((L-3530.)/700.,(9680.-L)/580.),
                            4148.+67.*T+(U-5200.)*Crossfall,Crossfall,T>0. && T<1.?(67.-.012*(U-5200.))/4400.:0.);
                        // This recess is entirely under the building, covered by the two station slabs.
                        if(U>=1080. && U<=5260. && L>=-6360. && L<=-735.){
                            P.Last().Z=3505.; Normals.Last()=FVector::UpVector;
                        }
                    }
                    UV.Emplace(East*.01,South*.01);
                    const int GX=FMath::Clamp(FMath::RoundToInt32(East/200.)+1000,0,1499);
                    const int GY=FMath::Clamp(FMath::RoundToInt32(South/200.)+250,0,1499);
                    const double Shade=Cover.Num()>2250008?Cover[8+GX+GY*1500]/255.:0.;
                    const double Bank=South>48000.?FMath::Clamp((2430.-V[2])/1090.,0.,1.):0.;
                    Canopy.Emplace(FMath::Max(Shade,Bank),Shade);
                } else UV.Emplace(V[6],V[7]);

                // Invert the exporter's dominant-plane UV projection on the tangent plane.
                const FVector Normal = Normals.Last();
                const FVector Abs = Normal.GetAbs();
                const bool ProjectX = S && Abs.X >= Abs.Y && Abs.X >= Abs.Z;
                const bool ProjectY = S && !ProjectX && Abs.Y >= Abs.Z;
                const FVector UAxis = ProjectX ? FVector::RightVector : FVector::ForwardVector;
                const FVector VAxis = (ProjectX || ProjectY) ? -FVector::UpVector : FVector::RightVector;
                FVector Tangent = FVector::CrossProduct(VAxis, Normal).GetSafeNormal();
                if (Tangent.IsNearlyZero()) return Abort();
                if (FVector::DotProduct(Tangent, UAxis) < 0) Tangent = -Tangent;
                const bool Flip = FVector::DotProduct(FVector::CrossProduct(Normal, Tangent), VAxis) < 0;
                Tangents.Emplace(Tangent, Flip);
            }
            Indices.SetNumUninitialized(M);
            R.Serialize(Indices.GetData(),4LL*M);
            if(R.IsError())return Abort();
            for (int32 Index : Indices) if (!P.IsValidIndex(Index)) return Abort();
            if(S==1 && X==-189000 && Y==-25200){
                // Decommissioned Laupenstrasse waiting shelter, now a line of street trees.
                auto FormerStop=[](FVector Q){return Q.Z==4564. && Q.X>=9666. && Q.X<=10944. && Q.Y>=10045. && Q.Y<=10581.;};
                TArray<int32> Old;
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* I=Indices.GetData()+J;
                    if(FormerStop(P[I[0]]) && FormerStop(P[I[1]]) && FormerStop(P[I[2]]))Old.Add(J);
                }
                if(Old.Num()==4)for(int J=3;J>=0;--J)Indices.RemoveAt(Old[J],3,EAllowShrinking::No);
            }
            if(S==1 && X==-25200 && Y==37800){
                // Flat survey cap intersecting the north porch of the Historical Museum.
                auto CapAtDoor=[](FVector Q){return Q.Z==3987. && Q.X>=5561. && Q.X<=6548. && Q.Y>=232. && Q.Y<=1358.;};
                TArray<int32> Lids;
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    if(CapAtDoor(P[T[0]]) && CapAtDoor(P[T[1]]) && CapAtDoor(P[T[2]]))Lids.Add(J);
                }
                if(Lids.Num()==2)for(int J=1;J>=0;--J)Indices.RemoveAt(Lids[J],3,EAllowShrinking::No);
            }
            if(S==2 && X==-88200 && Y==12600){
                // This measured roof has open sides. Excise only the pavilion's solid curtain.
                TArray<int32> Left; Left.Reserve(Indices.Num());
                auto Shell=[](FVector Q){return Q.Z>=4047. && Q.Z<=5187. && FVector::DistSquared2D(Q,FVector(3227,1614,0))<700.*700.;};
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    if(!(Shell(P[T[0]]) && Shell(P[T[1]]) && Shell(P[T[2]])))Left.Append(T,3);
                }
                const int32 Removed=(Indices.Num()-Left.Num())/3;
                UE_LOG(LogTemp,Display,TEXT("SL_KLEINE open=%d"),Removed);
                if(Removed==96)Indices=MoveTemp(Left);
            }
            // The coarser bank tiles have triangles up to six metres across. Split the
            // low water contour first, then both path margins. The two cuts on a shared
            // edge always interpolate from the same end, even across cell boundaries.
            if(S==0 && X>=-50400 && X<=-12600 && Y>=138600 && Y<=151200){
                TArray<double> Distances; Distances.Reserve(P.Num()+256);
                for(const FVector& Q:P){
                    const double E=Q.X+X;
                    int K=1;
                    while(K+1<int(UE_ARRAY_COUNT(EichUfer)) && E>EichUfer[K].X)++K;
                    const FVector A=EichUfer[K-1],B=EichUfer[K];
                    Distances.Add(Q.Y+Y-A.Y-(E-A.X)*(B.Y-A.Y)/(B.X-A.X));
                }
                const int Original=P.Num();
                for(double H:{248.,-178.,178.}){
                    const bool Bed=H==248.;
                    TMap<uint64,int32> Cuts;
                    TArray<int32> Out; Out.Reserve(Indices.Num()+500);
                    auto Cut=[&](int A,int B)->int{
                        double L=Bed?P[A].Z:Distances[A],U=Bed?P[B].Z:Distances[B];
                        if(L>U){Swap(A,B);Swap(L,U);}
                        if(!(L<H && H<U))return INDEX_NONE;
                        const uint64 Key=(uint64(A)<<32)|uint32(B);
                        if(const int32* Hit=Cuts.Find(Key))return *Hit;
                        const double T=(H-L)/(U-L),Side=Bed?FMath::Lerp(Distances[A],Distances[B],T):H;
                        FVector Q=FMath::Lerp(P[A],P[B],T);
                        const double E=X+Q.X;
                        if(Bed){
                            if(E<=-37800. || E>=-800. || FMath::Abs(Side)>=1840.)return INDEX_NONE;
                            Q.Z=248.;
                        }else if(E<=-36900. || E>=-1650. || (E>=-28600. && E<=-26700.))return INDEX_NONE;
                        const int Id=P.Add(Q); Distances.Add(Side); Cuts.Add(Key,Id);
                        Normals.Add(FMath::Lerp(Normals[A],Normals[B],T).GetSafeNormal());
                        Canopy.Add(FMath::Lerp(Canopy[A],Canopy[B],T));
                        UV.Add(FMath::Lerp(UV[A],UV[B],T));
                        Tangents.Emplace(FVector::ForwardVector,false);
                        return Id;
                    };
                    for(int J=0;J<Indices.Num();J+=3){
                        const int32* F=Indices.GetData()+J;
                        int I=0,Crossings[3];
                        for(int K=0;K<3;++K)Crossings[K]=Cut(F[K],F[(K+1)%3]);
                        while(I<3 && Crossings[I]<0)++I;
                        if(I==3){Out.Append(F,3);continue;}
                        const int A=F[I],B=F[(I+1)%3],G=F[(I+2)%3];
                        const int L=Crossings[I],U=Crossings[(I+1)%3],W=Crossings[(I+2)%3];
                        if(U>=0)Out.Append({A,L,G,L,B,U,L,U,G});
                        else if(W>=0)Out.Append({A,L,W,L,B,G,L,G,W});
                        else Out.Append({A,L,G,L,B,G});
                    }
                    Indices=MoveTemp(Out);
                }
                for(int J=0;J<P.Num();++J){
                    const double E=X+P[J].X;
                    auto Sm=[](double A,double B,double Q){return FMath::SmoothStep(A,B,Q);};
                    const double W=Sm(255.,378.,P[J].Z)*(1.-Sm(178.,685.,FMath::Abs(Distances[J])))*
                        FMath::Min3(Sm(-36900.,-35400.,E),1.-Sm(-4250.,-1650.,E),1.-Sm(-29700.,-28600.,E)+Sm(-26700.,-25600.,E));
                    if(W<=0. && J<Original)continue;
                    P[J].Z=FMath::Lerp(P[J].Z,502.+.0007*(E+44700.)+.015*Distances[J],W);
                    Normals[J]=FMath::Lerp(Normals[J],FVector(-.0007,-.015,1),W).GetSafeNormal();
                    Tangents[J]=FProcMeshTangent(FVector::CrossProduct(FVector::RightVector,Normals[J]).GetSafeNormal(),false);
                }
            }
            // Clip a skew opening before collision or street markings are generated.
            // Shared by the station and Matte. Preserve winding, canopy and vertex normals
            // across the edges of the slot, including at consecutive cuts in one triangle.
            auto WellFragments=[&](const int32* Tri, TArray<int32>& Kept, auto Distance,int EdgeCount=4){
                struct FCorner { FVector Pos,N; FVector2D Shade,Tex; };
                const FProcMeshTangent Basis=Tangents[Tri[0]];
                using FPoly=TArray<FCorner,TInlineAllocator<10>>;
                FPoly Poly;
                for(int32 J=0;J<3;++J){
                    const int32 Id=Tri[J];Poly.Add(FCorner{P[Id],Normals[Id],S?FVector2D::ZeroVector:Canopy[Id],UV[Id]});
                }
                for(int Edge=0;Edge<EdgeCount && Poly.Num()>=3;++Edge){
                    FPoly In,Outside;FCorner Last=Poly.Last();double From=Distance(Last.Pos,Edge);
                    for(const auto& Q:Poly){
                        const double To=Distance(Q.Pos,Edge);
                        if((From>0. && To<0.) || (From<0. && To>0.)){
                            const double T=From/(From-To);
                            const FCorner Split={FMath::Lerp(Last.Pos,Q.Pos,T),FMath::Lerp(Last.N,Q.N,T),
                                FMath::Lerp(Last.Shade,Q.Shade,T),FMath::Lerp(Last.Tex,Q.Tex,T)};
                            In.Add(Split);Outside.Add(Split);
                        }
                        if(To>=0.)In.Add(Q);
                        if(To<=0.)Outside.Add(Q);
                        Last=Q;From=To;
                    }
                    Poly=MoveTemp(In);
                    if(Outside.Num()<3)continue;
                    const int32 First=P.Num();
                    for(const FCorner& Q:Outside){
                        const FVector N=Q.N.GetSafeNormal(UE_SMALL_NUMBER,FVector::UpVector);
                        P.Add(Q.Pos);Normals.Add(N);
                        UV.Add(Q.Tex);
                        if(S==0){
                            const FVector Tang=FVector::CrossProduct(FVector::RightVector,N).GetSafeNormal(UE_SMALL_NUMBER,FVector::ForwardVector);
                            Tangents.Emplace(Tang,false);Canopy.Add(Q.Shade);
                        }else Tangents.Add(Basis);
                    }
                    for(int32 K=2;K<Outside.Num();++K)
                        if(FVector::CrossProduct(P[First+K-1]-P[First],P[First+K]-P[First]).SizeSquared()>.0001)
                            Kept.Append({First,First+K-1,First+K});
                }
            };
#define SL_QUARTIER_PORTAL
#include "SLQuartiere.inl"
#include "SLGurtenbahn.inl"
#include "SLWerdt.inl"
#include "SLWaldbrunnen.inl"
#include "SLEigerPassage.inl"
#include "SLPeleMele.inl"
#include "SLBuchhandlung.inl"
#include "SLInselExit.inl"
#include "SLTramMuseum.inl"
#include "SLMatteGasse.inl"
#include "SLPassageLokal.inl"
#include "SLSuedOrtskern.inl"
#include "SLKornhausFoyer.inl"
#include "SLKinoRex.inl"
#include "SLGymKirchenfeld.inl"
#include "SLBrunngasse.inl"
#include "SLFalkenplatz.inl"
#include "SLSpital34.inl"
#include "SLSitemWest.inl"
#include "SLKraftwerkMatte.inl"
#include "SLSchifflaube.inl"
#include "SLKloesterli.inl"
#include "SLBundesarchiv.inl"
#include "SLCafeWander.inl"
#include "SLLaeuferbrunnen.inl"
#include "SLBahnhoefli.inl"
#include "SLGrandPalais.inl"
#include "SLWabernBLS.inl"
#undef SL_QUARTIER_PORTAL
            // Kochergasse: six triangles, including the strip behind the glass.
            // The upper storeys of this frontage are rebuilt by Bellevue().
            if(S==2 && X==-50400 && Y==0){
                auto HotelFront=[&](int32 Index){
                    const FVector Q=P[Index]+FVector(X,Y,0.);
                    return Q.X>=-40649. && Q.X<=-37718. && Q.Y>=-2016. && Q.Y<=-2010. &&
                           (Q.Z==3792. || Q.Z==5958.);
                };
                TArray<int32> HotelKept;
                HotelKept.Reserve(Indices.Num());
                for(int32 J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    if(!HotelFront(T[0]) || !HotelFront(T[1]) || !HotelFront(T[2]))HotelKept.Append(T,3);
                }
                if(Indices.Num()-HotelKept.Num()==18)Indices=MoveTemp(HotelKept);
            }
            // Bubenbergplatz. Author the reveals inside the two survey walls.
            // Only commit the pair of cuts together on the expected revision.
            if(S==2 && X==-100800 && Y==-25200){
                auto PortalSide=[&](int32 Index){
                    const FVector Q=P[Index]+FVector(X+94510,Y+11635,0);
                    const double U=.9714568*Q.X-.2372165*Q.Y,D=.2372165*Q.X+.9714568*Q.Y;
                    if(U> -1. && U<975. && FMath::Abs(D)<2. && Q.Z<=5642.)return 1;
                    if(U>303.5 && U<663. && D> -1436.5 && D< -1433. && Q.Z<=5728.)return 2;
                    return 0;
                };
                TArray<int32> Kept;
                Kept.Reserve(Indices.Num());
                int Hits[3]={};
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const int Side=PortalSide(T[0]);
                    if(Side && PortalSide(T[1])==Side && PortalSide(T[2])==Side)++Hits[Side];
                    else Kept.Append(T,3);
                }
                if(Hits[1]==7 && Hits[2]==4)Indices=MoveTemp(Kept);
            }

            // Weissenbuehl. The coarse ground samples cross both rail heads.
            // Replace just the four-sided footprint with the station's profiled base.
            if(S==0 && X==-176400 && Y==113400){
                const FVector Along=FVector(1419,1869,0).GetSafeNormal(),Across(-Along.Y,Along.X,0);
                auto Local=[&](FVector Q){
                    Q+=FVector(X+166328,Y-119057,0);
                    return FVector(Q|Along,Q|Across,Q.Z);
                };
                TArray<int32> Kept;Kept.Reserve(Indices.Num()+500);
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const FVector A=Local(P[T[0]]),B=Local(P[T[1]]),D=Local(P[T[2]]);
                    if(FMath::Max3(A.X,B.X,D.X)<=-4700. || FMath::Min3(A.X,B.X,D.X)>=3500. ||
                       FMath::Max3(A.Y,B.Y,D.Y)<=0. || FMath::Min3(A.Y,B.Y,D.Y)>=1935.){
                        Kept.Append(T,3);continue;
                    }
                    WellFragments(T,Kept,[&](FVector Q,int Edge){
                        const FVector C0=Local(Q);
                        return Edge==0?C0.X+4700.:Edge==1?3500.-C0.X:Edge==2?C0.Y:1935.-C0.Y;
                    });
                }
                Indices=MoveTemp(Kept);
            }
            // Retain the surveyed outer shell and both upper storeys at Bollwerk.
            if(S==2 && X==-100800 && Y==-37800){
                auto PortalSpace=[&](FVector Q){
                    Q+=FVector(X+92110,Y+21346,0);
                    return FVector(.971014*Q.X-.239022*Q.Y,.239022*Q.X+.971014*Q.Y,Q.Z);
                };
                TArray<int32> Kept;Kept.Reserve(Indices.Num()+60);
                for(int32 J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const FVector A=PortalSpace(P[T[0]]),B=PortalSpace(P[T[1]]),Third=PortalSpace(P[T[2]]);
                    const double L=FMath::Min3(A.X,B.X,Third.X),FarU=FMath::Max3(A.X,B.X,Third.X);
                    // Two surveyed wall runs cross the lower passage before
                    // tracks 1/2. Cut only the interior bounded by its slabs
                    // and side walls. Keep the gallery directly overhead.
                    if(L<3531. && FarU>2669. &&
                       FMath::Min3(A.Y,B.Y,Third.Y)<-6050. && FMath::Max3(A.Y,B.Y,Third.Y)>-9600. &&
                       FMath::Min3(A.Z,B.Z,Third.Z)<3940. && FMath::Max3(A.Z,B.Z,Third.Z)>3650.){
                        WellFragments(T,Kept,[&](FVector Q,int Edge){
                            const FVector H=PortalSpace(Q);
                            return Edge==0?H.X-2669.:Edge==1?3531.-H.X:
                                   Edge==2?H.Y+9600.:Edge==3?-6050.-H.Y:
                                   Edge==4?H.Z-3650.:3940.-H.Z;
                        },6);
                        continue;
                    }
                    if(!((L>=4914. && FarU<=4931.) || (L>=5809. && FarU<=5829.)) ||
                       FMath::Min3(A.Z,B.Z,Third.Z)>=3940. || FMath::Max3(A.Z,B.Z,Third.Z)<=3650. ||
                       FMath::Min3(A.Y,B.Y,Third.Y)>=-4890. || FMath::Max3(A.Y,B.Y,Third.Y)<=-5510.){
                        Kept.Append(T,3);continue;
                    }
                    WellFragments(T,Kept,[&](FVector Q,int Edge){
                        const double D=PortalSpace(Q).Y;
                        return Edge==0?D+5510.:Edge==1?-4890.-D:Edge==2?Q.Z-3650.:3940.-Q.Z;
                    });
                }
                Indices=MoveTemp(Kept);
            }
            // Keep both sides of the subgrade seam. Lower only the section buried by the smoothed DEM.
            if(S==0 && X==-75600 && Y==12600){
                const FVector Run=FVector(5888.5,7129.,0).GetSafeNormal2D(),Side(-Run.Y,Run.X,0);
                auto Dmb=[&](FVector Q){Q+=FVector(X+72519.,Y-7618.5,0);return FVector(Q|Run,Q|Side,0);};
                TArray<int32> Both;
                Both.Reserve(Indices.Num()+180);
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const FVector A=Dmb(P[T[0]]),B=Dmb(P[T[1]]),D=Dmb(P[T[2]]);
                    if(FMath::Min3(A.X,B.X,D.X)>9490. || FMath::Max3(A.X,B.X,D.X)<7480. ||
                       FMath::Min3(A.Y,B.Y,D.Y)>=-169. || FMath::Max3(A.Y,B.Y,D.Y)<=-169.)Both.Append(T,3);
                    else for(double Sign:{-1.,1.})WellFragments(T,Both,[&](FVector Q,int E){return E?1.:Sign*(Dmb(Q).Y+169.);});
                }
                Indices=MoveTemp(Both);
                for(int J=0;J<P.Num();++J){
                    const FVector L=Dmb(P[J]);
                    if(L.X<=7550. || L.X>=9340. || L.Y< -176. || L.Y>171.)continue;
                    const double Bed=3804.-(L.X+360.)*3220./9970.;
                    if(P[J].Z>Bed){P[J].Z=Bed;Normals[J]=(FVector::UpVector+Run*(3220./9970.)).GetSafeNormal();
                        Tangents[J]=FProcMeshTangent(FVector::CrossProduct(FVector::RightVector,Normals[J]).GetSafeNormal(),false);
                    }
                }
            }
            if(S==0 && X==0 && Y==-12600){
                // Clip terrain under the Mattentreppe. Preserve the sloping roofs.
                const FVector SouthM=FMatteStairs::Along,EastM(SouthM.Y,-SouthM.X,0);
                const FVector StairOrigin=FMatteStairs::Origin-FVector(X,Y,0);
                auto Slot=[&](double Start,double End,double Low,double High,double Skew){
                    TArray<int32> Kept;Kept.Reserve(Indices.Num()+600);
                    auto Gap=[&](FVector Q,int32 Edge){
                        Q-=StairOrigin;
                        const double U=Q|SouthM,D=(Q|EastM)-(U-Start)*Skew;
                        return Edge==0?U-Start:Edge==1?End-U:Edge==2?D-Low:High-D;
                    };
                    for(int32 J=0;J<Indices.Num();J+=3){
                        const int32* T=Indices.GetData()+J;
                        bool Clear=false;
                        for(int32 E=0;E<4;++E)if(Gap(P[T[0]],E)<=0. && Gap(P[T[1]],E)<=0. && Gap(P[T[2]],E)<=0.){Clear=true;break;}
                        if(Clear)Kept.Append(T,3);
                        else WellFragments(T,Kept,Gap);
                    }
                    Indices=MoveTemp(Kept);
                };
                Slot(-302,-118,-476,210,0); Slot(-118,1670,26,210,82./1788.); Slot(1670,1860,108,800,0);
                // The hillside breaches the final landing by 56 cm at the wall.
                Slot(4918,4992,776,882,0);
            }
            // Subtract the same skew quadrilaterals as the stair builder. Only the inside
            // of each well disappears. Keep exterior fragments and their original winding.
            if(S==0 && X>=-100800 && X<=-88200 && Y>=-50400 && Y<=-25200){
                TArray<int32> Kept;Kept.Reserve(Indices.Num());
                auto Station=[&](FVector Q){
                    Q+=FVector(X+92110,Y+21346,0);
                    return FVector(.971014*Q.X-.239022*Q.Y,.239022*Q.X+.971014*Q.Y,Q.Z);
                };
                for(int32 J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const FVector A=Station(P[T[0]]),B=Station(P[T[1]]),D=Station(P[T[2]]),Mid=(A+B+D)/3.;
                    // Clear the buried ramp below the kitchen wing as well as the public stairwell.
                    if(Y==-37800 && FMath::Min3(A.Y,B.Y,D.Y)<-4890. && FMath::Max3(A.Y,B.Y,D.Y)>-5510.){
                        const bool ExitSlot=Mid.X>7600.;
                        const double L=ExitSlot?9290.:5040.,FarU=ExitSlot?10095.:5510.;
                        if(FMath::Min3(A.X,B.X,D.X)<FarU && FMath::Max3(A.X,B.X,D.X)>L){
                            WellFragments(T,Kept,[&](FVector Q,int Edge){
                                const FVector Local=Station(Q);
                                return Edge==0?Local.X-L:Edge==1?FarU-Local.X:Edge==2?Local.Y+5510.:-4890.-Local.Y;
                            });
                            continue;
                        }
                    }
                    // Allow only the two surveyed openings, leaving the public square intact between them.
                    if(Y==-25200 && Mid.Y> -2200. && Mid.Y<9400.){
                        const bool Stair=Mid.Y>3400.;
                        const double CutLeft=Stair?2930.:3878.,CutRight=Stair?3540.:4402.;
                        const double NearEdge=Stair?7040.:-1020.,CutFar=Stair?8240.:-240.;
                        if(FMath::Min3(A.X,B.X,D.X)<CutRight && FMath::Max3(A.X,B.X,D.X)>CutLeft &&
                           FMath::Min3(A.Y,B.Y,D.Y)<CutFar && FMath::Max3(A.Y,B.Y,D.Y)>NearEdge){
                            WellFragments(T,Kept,[&](FVector Q,int Edge){
                                const FVector SlotPoint=Station(Q);
                                return Edge==0?SlotPoint.X-CutLeft:Edge==1?CutRight-SlotPoint.X:Edge==2?SlotPoint.Y-NearEdge:CutFar-SlotPoint.Y;
                            });
                            continue;
                        }
                    }
                    if(FMath::Min3(A.Z,B.Z,D.Z)<=3505.1 && FMath::Max3(A.Z,B.Z,D.Z)>3700. &&
                       Mid.X>2450. && Mid.X<3750. && Mid.Y> -6680. && Mid.Y< -6080.)continue;
                    const FPerronCut* Well=nullptr;
                    if(FMath::Min3(A.X,B.X,D.X)<2550. && FMath::Max3(A.X,B.X,D.X)>1820.){
                        for(const auto& Cut:PerronCuts){
                            if(FMath::Min3(A.Y,B.Y,D.Y)<Cut.Upper+150. && FMath::Max3(A.Y,B.Y,D.Y)>Cut.Lower-150.){
                                Well=&Cut;break;
                            }
                        }
                    }
                    if(!Well){Kept.Append(T,3);continue;}
                    WellFragments(T,Kept,[&](FVector Q,int Edge){
                        const FVector L=Station(Q);
                        const double Cross=L.Y-Well->Lower-(2550.-L.X)*(Well->Upper-Well->Lower)/730.;
                        return Edge==0?L.X-1820.:Edge==1?2550.-L.X:Edge==2?Cross+150.:150.-Cross;
                    });
                }
                Indices=MoveTemp(Kept);
            }
            if(S==0 && X>=-50400 && X<=-25200 && Y>=0 && Y<=12600 && FApp::CanEverRender()) Riverside(Mesh,P,Indices,X,Y);
            TArray<int32> PlazaRemainder;
            bool SplitGround=false;
            if(S==0 && X>=-113400 && X<=-37800 && Y>=-50400 && Y<=0 && FApp::CanEverRender()){
                // Reuse every surveyed vertex. The road skin never offsets or doubles the collision mesh.

                TArray<int32> Square;
                for(int32 J=0;J<Indices.Num();J+=3){
                    const FVector Q=(P[Indices[J]]+P[Indices[J+1]]+P[Indices[J+2]])/3.+FVector(X,Y,0);
                    const double A=Q.X+92110.,B=Q.Y+21346.,U=.971014*A-.239022*B,V=.239022*A+.971014*B;
                    const bool Rail=(U>-310 && U<6140 && V>-1090 && V<7550) ||
                        (U>40 && U<5590 && V>=7550 && V<13550) ||
                        (U>-3200 && U<8000 && FMath::Abs(V+.0859652*U-11058.)<475);
                    const bool Federal=Q.X>-60720 && Q.X<-54480 && Q.Y<-2130 && Q.Y>-9080;
                    if(Rail || Federal){
                        if(Square.IsEmpty()){
                            PlazaRemainder.Reserve(Indices.Num());
                            if(J)PlazaRemainder.Append(Indices.GetData(),J);
                        }
                        Square.Append(Indices.GetData()+J,3);
                    }else if(!Square.IsEmpty())PlazaRemainder.Append(Indices.GetData()+J,3);
                }
                if(!Square.IsEmpty() && Usable(SettsFinish.Get())){
                    // These broad plazas have no longitudinal kerb. Keep the
                    // same profile on both sides of a streaming boundary.
                    TArray<FVector2D> Open;
                    Open.Init(FVector2D(0.,6.),P.Num());
                    TArray<FColor> Drain;
                    Drain.Reserve(P.Num());
                    for(const auto& Up:Normals)Drain.Add(RainRetention(Up));
                    Mesh->CreateMeshSection(7,P,Square,Normals,UV,Open,{},{},Drain,Tangents,false);
                    Mesh->SetMaterial(7,SettsFinish.Get());
                    SplitGround=true;
                }else if(!Square.IsEmpty()) if(auto* Finish=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernSetts_V3.M_BernSetts_V3"))){
                    Mesh->CreateMeshSection(7,P,Square,Normals,UV,Canopy,{},{},{},Tangents,false);
                    Mesh->SetMaterial(7,Finish);
                    SplitGround=true;
                }
            }
            if(S==2 && X==50400 && (Y==63000 || Y==-12600)){
                // Keep the roof and adjacent kiosk. Never apply a partial cut to updated survey data.
                auto Enclosure=[Y](const FVector& Q){
                    if(Y==-12600)return Q.X>=9344. && Q.X<=10995. && Q.Z>=1846. && Q.Z<=3013. &&
                        FMath::Abs((Q.X-10479.)*307.-(Q.Y-156.)*1135.)<1176.;
                    return (Q.Z==4958. || Q.Z==5461.) &&
                        ((Q.X==417. && Q.Y==3674.) || (Q.X==381. && Q.Y==3862.) ||
                         (Q.X==1081. && Q.Y==3801.) || (Q.X==1047. && Q.Y==3989.));
                };
                TArray<int32> Keep;Keep.Reserve(Indices.Num());
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    if(!(Enclosure(P[T[0]]) && Enclosure(P[T[1]]) && Enclosure(P[T[2]])))Keep.Append(T,3);
                }
                if(Indices.Num()-Keep.Num()==24)Indices=MoveTemp(Keep);
            }
            if(S==2 && X==-189000 && Y==88200){
                // Sueder. The two window walls terminate at different heights.
                // Never discard the skew corner or the short return on either end.
                auto DiningPlane=[](FVector Q){
                    Q+=FVector(-189000.,88200.,0.);
                    if((Q.X==-179628. && Q.Y==88938. && (Q.Z==4271. || Q.Z==5767.)) ||
                       (Q.X==-179055. && Q.Y==89688. && (Q.Z==4271. || Q.Z==5769.)))return 1;
                    if((Q.X==-179565. && Q.Y==88839. && (Q.Z==4271. || Q.Z==5883.)) ||
                       (Q.X==-179212. && Q.Y==88287. && (Q.Z==4271. || Q.Z==5880.)))return 2;
                    return 0;
                };
                TArray<int32> Keep;Keep.Reserve(Indices.Num());
                int Replaced[3]={};
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* F=Indices.GetData()+J;
                    const int Side=DiningPlane(P[F[0]]);
                    if(Side && DiningPlane(P[F[1]])==Side && DiningPlane(P[F[2]])==Side)++Replaced[Side];
                    else Keep.Append(F,3);
                }
                if(Replaced[1]==2 && Replaced[2]==2 && Indices.Num()-Keep.Num()==12)Indices=MoveTemp(Keep);
            }
            if(S==2 && X==-75600 && Y==37800){
                // Marzilistrasse. Two connected but non-collinear planes.
                // The left return contains the real entry; retain every side wall.
                auto MarziliFront=[](FVector Q){
                    Q+=FVector(-75600.,37800.,0.);
                    return Q.X>=-64910. && Q.X<=-64364. && Q.Y>=42120. && Q.Y<=43071. &&
                           FMath::Abs(949.*(Q.X+64909.)+544.*(Q.Y-43070.))<1500.;
                };
                auto MarziliReturn=[](FVector Q){
                    Q+=FVector(-75600.,37800.,0.);
                    return (Q.Z==-85. || Q.Z==1261.) &&
                           ((Q.X==-65174. && Q.Y==43472.) || (Q.X==-64909. && Q.Y==43070.));
                };
                TArray<int32> Keep;Keep.Reserve(Indices.Num());
                int MainCount=0,ReturnCount=0;
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* F=Indices.GetData()+J;
                    if(MarziliFront(P[F[0]]) && MarziliFront(P[F[1]]) && MarziliFront(P[F[2]]))++MainCount;
                    else if(MarziliReturn(P[F[0]]) && MarziliReturn(P[F[1]]) && MarziliReturn(P[F[2]]))++ReturnCount;
                    else Keep.Append(F,3);
                }
                if(MainCount==6 && ReturnCount==2 && Indices.Num()-Keep.Num()==24)Indices=MoveTemp(Keep);
            }
            if(S>0 && X==75600 && Y==75600){
                // The five-sided survey prism at Petruskirche fills the whole
                // bus shelter with collision. Preserve the houses and pavement.
                auto WaitingRoom=[](const FVector& Q){
                    return (Q.Z==5680. || Q.Z==5160.) &&
                           Q.X>=9630. && Q.X<=9915. && Q.Y>=8390. && Q.Y<=9085.;
                };
                TArray<int32> Rest;Rest.Reserve(Indices.Num());
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* F=Indices.GetData()+J;
                    if(!(WaitingRoom(P[F[0]]) && WaitingRoom(P[F[1]]) && WaitingRoom(P[F[2]])))
                        Rest.Append(F,3);
                }
                if(Indices.Num()-Rest.Num()==(S==1?6:30))Indices=MoveTemp(Rest);
            }
            if(S==2 && X==-75600 && Y==88200){
                // Only the measured, full height pair in the terrace front.
                // Gaswerk() returns both jambs and a recessed ticket window.
                auto EntranceEdge=[](const FVector& Q){
                    return (Q.Z==23. || Q.Z==605.) &&
                        ((Q.X==4987. && Q.Y==4680.) || (Q.X==3772. && Q.Y==4719.));
                };
                TArray<int32> Rear;Rear.Reserve(Indices.Num());
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* F=Indices.GetData()+J;
                    if(!(EntranceEdge(P[F[0]]) && EntranceEdge(P[F[1]]) && EntranceEdge(P[F[2]])))Rear.Append(F,3);
                }
                if(Indices.Num()-Rear.Num()==6)Indices=MoveTemp(Rear);
            }
            if(S==2 && X==-126000 && Y==-25200){
                auto Cover49=[](const FVector& Q){
                    return Q.Z>=4804. && Q.Z<=5084. &&
                        ((Q.X==9344. && Q.Y==2417.) || (Q.X==9474. && Q.Y==2872.));
                };
                TArray<int32> Rest;Rest.Reserve(Indices.Num());
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    if(!(Cover49(P[T[0]])&&Cover49(P[T[1]])&&Cover49(P[T[2]])))Rest.Append(T,3);
                }
                Indices=MoveTemp(Rest);
            }
            if(S>0 && X>=-113400 && X<=-63000 && Y>=-50400 && Y<=0){
                auto InRail=[&](int32 J){
                    const FVector Q=P[J]+FVector(X+92110,Y+21346,0);
                    const double U=.971014*Q.X-.239022*Q.Y, V=.239022*Q.X+.971014*Q.Y;
                    return S==1 ? U>800 && U<5150 && V>4950 && V<13600 && Q.Z>4450 && Q.Z<5320 :
                        U>=-1 && U<=5829 && FMath::Abs(V)<2. && Q.Z>=3719 && Q.Z<=6186;
                };
                // Filter entire wall triangles only. A vertex shared with a side wall must never open it.
                auto PassengerDoor=[&](int32 FaceIndex){
                    if(S!=2)return false;
                    int Mask=31;
                    double Low=1.e6;
                    for(int I=0;I<3 && Mask;++I){
                        const FVector Q=P[Indices[FaceIndex+I]]+FVector(X,Y,0);
                        const double U=.971014*(Q.X+92110.)-.239022*(Q.Y+21346.);
                        const double D=.239022*(Q.X+92110.)+.971014*(Q.Y+21346.);
                        const double A=.963460613*(Q.X+115764.)-.267850046*(Q.Y+21138.);
                        const double B=.267850046*(Q.X+115764.)+.963460613*(Q.Y+21138.);
                        const bool Concourse=U>=1390 && U<=4936 && Q.Z>=3718 && Q.Z<=5165;
                        Low=FMath::Min(Low,Q.Z);
                        int Open=0;
                        if(Concourse && D>=-1093. && D<=-1078.) Open|=1;
                        if(Concourse && D>=-6041. && D<=-6023.) Open|=2;
                        if(FMath::Abs(A-18040.)<=4. && B>=158. && B<=1089.) Open|=4;
                        if(FMath::Abs(A-19198.)<=4. && B>=-1700. && B<=1090.) Open|=8;
                        if(U>=25. && U<=35. && D>=-7490. && D<=-6728.) Open|=16;
                        Mask&=Open;
                    }
                    return Mask!=0 && Low<4350.;
                };
                // Only the surveyed cap above the public hall, never the surrounding roofs.
                auto OldCeiling=[&](int32 J){
                    if(S!=1)return false;
                    for(int I=0;I<3;++I){
                        const FVector Q=P[Indices[J+I]]+FVector(X+92110,Y+21346,0);
                        const double U=.971014*Q.X-.239022*Q.Y,D=.239022*Q.X+.971014*Q.Y;
                        if(FMath::Abs(Q.Z-5163.)>1. || U<1390. || U>4937. || D< -6042. || D> -1077.)return false;
                    }
                    return true;
                };
                TArray<int32> Keep,Special;
                int32 Caps=0;
                for(int32 J=0;J<Indices.Num();J+=3){
                    if(OldCeiling(J)){++Caps;continue;}
                    const bool Take=PassengerDoor(J) || (InRail(Indices[J]) && InRail(Indices[J+1]) && InRail(Indices[J+2]));
                    (Take?Special:Keep).Append(Indices.GetData()+J,3);
                }
                if(!Special.IsEmpty()){
                    UE_LOG(LogTemp,Display,TEXT("SL_STATION section=%d triangles=%d"),S,Special.Num()/3);
                    if(S==1){
                        // Only retain the surveyed canopy. The two-sided fallback has no extra collision.
                        TArray<FVector> GP,GN;
                        TArray<FVector2D> GU;
                        TArray<FProcMeshTangent> GT;
                        TArray<int32> GI,Remap;
                        Remap.Init(INDEX_NONE,P.Num());
                        for(int32 Index:Special){
                            if(Remap[Index]==INDEX_NONE){
                                Remap[Index]=GP.Add(P[Index]);GN.Add(Normals[Index]);
                                GU.Add(UV[Index]);GT.Add(Tangents[Index]);
                            }
                            GI.Add(Remap[Index]);
                        }
                        Mesh->CreateMeshSection(6,GP,GI,GN,GU,{},GT,false);
                        if(FApp::CanEverRender()){
                            UMaterialInstanceDynamic* Sheet=nullptr;
                            if(auto* RoofGlass=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/AdvancedGlassPack/Materials/01_Clean/M_Glass_CleanMaster.M_Glass_CleanMaster"),nullptr,LOAD_NoWarn);Usable(RoofGlass)){
                                Sheet=UMaterialInstanceDynamic::Create(RoofGlass,Mesh);
                                Sheet->SetScalarParameterValue(TEXT("ReflectionBoost (0-1)"),.36f);
                                UE_LOG(LogTemp,Display,TEXT("SL_CANOPY_GLASS translucent=1 pack=AdvancedGlass"));
                            }else if(auto* Film=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent"));Usable(Film)){
                                Sheet=UMaterialInstanceDynamic::Create(Film,Mesh);
                                Sheet->SetScalarParameterValue(TEXT("OpacityFromTexture"),0.f);
                                Sheet->SetVectorParameterValue(TEXT("TintColorAndOpacity"),FLinearColor(.21f,.37f,.42f,.19f));
                            }
                            if(Sheet){
                                Mesh->SetMaterial(6,Sheet);
                                if(!Sheet->IsTwoSided()){
                                    for(int32 F=0;F<GI.Num();F+=3)Swap(GI[F+1],GI[F+2]);
                                    for(int32 I=0;I<GP.Num();++I){
                                        GN[I]=-GN[I];GT[I].bFlipTangentY=!GT[I].bFlipTangentY;
                                    }
                                    Mesh->CreateMeshSection(20,GP,GI,GN,GU,{},GT,false);
                                    Mesh->SetMaterial(20,Sheet);
                                }
                            }else Mesh->SetMeshSectionVisible(6,false);
                        }
                    }
                }
                if(Caps)UE_LOG(LogTemp,Display,TEXT("SL_ATRIUM roof_triangles=%d"),Caps);
                if(Caps || !Special.IsEmpty())Indices=MoveTemp(Keep);
            }
            if(S==2 && X>=-113400 && X<=-100800 && Y==-37800){
                auto Local=[&](FVector Q){
                    Q+=FVector(X+115764,Y+21138,0);
                    return FVector(.963460613*Q.X-.267850046*Q.Y,.267850046*Q.X+.963460613*Q.Y,Q.Z);
                };
                // Identify the specific facade planes crossing the corridors. Keep all
                // faces above rail level + 5.33 m and close each opening at rail level.
                auto Gate=[&](FVector Q){
                    const FVector L=Local(Q);
                    const double U=L.X,D=L.Y;
                    if(U<6740. || U>19210. || D< -9580. || D>166. || L.Z<3716. || L.Z>6401.)return 0;
                    int Bits=0;
                    if(FMath::Abs(U-.29458*D-11667.7)<2.)Bits|=1;
                    if(U>15710. && FMath::Abs(U-.4032*D-19243.)<2.)Bits|=2;
                    if(FMath::Abs(U-.4032*D-21526.)<2.)Bits|=4;
                    if(U>7275. && U<10615. && D> -3592. && D< -2860.)Bits|=8;
                    if(FMath::Abs(D+.40324*U-779.)<3.)Bits|=16;
                    if(FMath::Abs(U-6746.)<2. && D> -5757. && D< -4544.)Bits|=32;
                    if(FMath::Abs(U-7278.)<2. && D> -4547. && D< -2860.)Bits|=64;
                    if(FMath::Abs(U-18040.)<2.)Bits|=128;
                    if(FMath::Abs(U-19201.)<3.)Bits|=256;
                    if(FMath::Abs(D+4387.)<2. && U>18030.)Bits|=512;
                    if(FMath::Abs(D+4546.)<2. && U<7285.)Bits|=1024;
                    return Bits;
                };
                TArray<int32> Kept;Kept.Reserve(Indices.Num()+300);
                for(int32 J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const int Bits=Gate(P[T[0]])&Gate(P[T[1]])&Gate(P[T[2]]);
                    if(!Bits || FMath::Min3(P[T[0]].Z,P[T[1]].Z,P[T[2]].Z)>=4532. ||
                       FMath::Max3(P[T[0]].Z,P[T[1]].Z,P[T[2]].Z)<=3997.){Kept.Append(T,3);continue;}
                    auto Portal=[&](const int32* Piece,TArray<int32>& Result,double Mid,double Half){
                        WellFragments(Piece,Result,[&](FVector Q,int Edge){
                            const double D=Local(Q).Y-Mid;
                            return Edge==0?Q.Z-3997.:Edge==1?4532.-Q.Z:Edge==2?D+Half:Half-D;
                        });
                    };
                    if(Bits&(8|16|512|1024)){Portal(T,Kept,-5000.,2300.);continue;}
                    if(Bits==32){Portal(T,Kept,-5017.,625.);continue;}
                    TArray<int32> First,Second;
                    if(Bits==128){
                        Portal(T,First,-4578.,630.);
                        for(int32 K=0;K<First.Num();K+=3)Portal(First.GetData()+K,Second,-2653.,630.);
                        for(int32 K=0;K<Second.Num();K+=3)Portal(Second.GetData()+K,Kept,-892.,630.);
                    }else{
                        const double A=Bits==1?-5614.:Bits==2?-7799.:Bits==4?-8587.:Bits==64?-5017.:-3172.;
                        const double B=Bits==1?-3650.:Bits==2?-5870.:Bits==4?-6690.:Bits==64?-2953.:-1370.;
                        const double H=Bits==64?625.:Bits==256?630.:620.;
                        Portal(T,First,A,H);
                        for(int32 K=0;K<First.Num();K+=3)Portal(First.GetData()+K,Kept,B,H);
                    }
                }
                Indices=MoveTemp(Kept);
            }
            // The surveyed station pass also includes the metal skin of the six curved roofs.
            // Preserve the deck triangles and their collision, change only the sloping cladding.
            if(S==1 && X==-126000 && (Y==-37800 || Y==-25200)){
                TArray<int32> Skin,Remaining;
                for(int J=0;J<Indices.Num();J+=3){
                    const int32* T=Indices.GetData()+J;
                    const FVector Q=(P[T[0]]+P[T[1]]+P[T[2]])/3.+FVector(X+115764,Y+21138,0);
                    const double U=.963460613*Q.X-.267850046*Q.Y,L=.267850046*Q.X+.963460613*Q.Y;
                    const double High=FMath::Max3(P[T[0]].Z,P[T[1]].Z,P[T[2]].Z);
                    const bool Metal=U> -2700 && U<1870 && L> -4920 && L<4320 && Q.Z>4450 && Q.Z<5770 &&
                        (High>4780. || (U< -850 && High<4747.));
                    (Metal?Skin:Remaining).Append(T,3);
                }
                if(!Skin.IsEmpty())if(auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"))){
                    auto* Finish=UMaterialInstanceDynamic::Create(Mat,Mesh);
                    Finish->SetVectorParameterValue(TEXT("DiffuseColor"),FLinearColor(.46f,.51f,.55f));
                    Finish->SetVectorParameterValue(TEXT("Color"),FLinearColor(.46f,.51f,.55f));
                    Finish->SetScalarParameterValue(TEXT("Metallic"),.52f);
                    Finish->SetScalarParameterValue(TEXT("Roughness"),.46f);
                    Mesh->CreateMeshSection(24,P,Skin,Normals,UV,Canopy,{},{},{},Tangents,false);
                    Mesh->SetMaterial(24,Finish);Indices=MoveTemp(Remaining);
                }
            }
            // Gaskessel. Peel the measured pair of domes out of the tiled roofs.
            // The terrace, shoulders and flat central link remain separate.
            // Reuse the exact vertices for collision. Keep all source triangles
            // in their original section when the optional sheet finish is absent.
            if(S==1 && X==-75600 && Y==88200 && FApp::CanEverRender()){
                auto* Enamel=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernGaskessel_V3.M_BernGaskessel_V3"),nullptr,LOAD_NoWarn|LOAD_Quiet);
                if(Usable(Enamel)){
                    TArray<FVector> DomePoints,DomeNormals;
                    TArray<FVector2D> DomeUV;
                    TArray<FProcMeshTangent> DomeFrames;
                    TArray<int32> Panels,Rest;
                    Rest.Reserve(Indices.Num());
                    for(int J=0;J<Indices.Num();J+=3){
                        const int32* F=Indices.GetData()+J;
                        const bool EastBell=P[F[0]].X+X> -71572.;
                        const FVector Centre=EastBell?FVector(-70146,91553,0):FVector(-72999,91650,0);
                        const FVector Offset=FVector(X,Y,0)-Centre;
                        bool OnBell=true;
                        for(int K=0;K<3;++K){
                            const FVector Q=P[F[K]]+Offset;
                            const double H=Q.Z-(EastBell?6.:0.);
                            if(Q.SizeSquared2D()>1305.*1305. ||
                               !(H==760. || H==934. || H==1081. || H==1169. ||
                                 (EastBell?H==402.:(H==403. || H==504.)))){OnBell=false;break;}
                        }
                        if(!OnBell){Rest.Append(F,3);continue;}
                        for(int K=0;K<3;++K){
                            const int Id=F[K];
                            const FVector Q=P[Id]+Offset,FaceN=Normals[Id];
                            const FVector U=FVector::CrossProduct(FVector::RightVector,FaceN).GetSafeNormal();
                            Panels.Add(DomePoints.Add(P[Id]));DomeNormals.Add(FaceN);
                            DomeUV.Emplace(Q.X*.01+(EastBell?32.:0.),Q.Y*.01);
                            DomeFrames.Emplace(U,false);
                        }
                    }
                    if(Panels.Num()==412*3){
                        Mesh->CreateMeshSection(25,DomePoints,Panels,DomeNormals,DomeUV,{},{},{},{},DomeFrames,false);
                        Mesh->SetMaterial(25,Enamel);Indices=MoveTemp(Rest);
                    }
                }
            }
            if((S==1 || S==2) && FApp::CanEverRender() && !Indices.IsEmpty()){
                // Fit a common frame to coplanar roof or wall triangles. Custom
                // glass, copper and metal surfaces have already been separated.
                // The survey stores independent corners. Weight the plane by triangle area.
                const int Num=Indices.Num()/3;
                TArray<int32> Parent;Parent.SetNumUninitialized(Num);
                TArray<FVector> Sum;Sum.Init(FVector::ZeroVector,Num);
                // UV1 on survey masonry carries signed metres above the adjacent
                // grade and below the eaves. UV2 stays constant across the wall.
                const auto* FloorGrid=S==2?Mesh->GetProcMeshSection(0):nullptr;
                const int32 Pitch=FloorGrid && FloorGrid->ProcVertexBuffer.Num()>=4096?200:600;
                const int32 Side=12600/Pitch+1;
                const bool FinishWalls=FloorGrid && FloorGrid->ProcVertexBuffer.Num()>=Side*Side;
                TArray<FVector2D> WallBounds;
                if(FinishWalls){
                    Canopy.Init(FVector2D(9.,9.),P.Num());
                    Exposure.Init(FVector2D(.5,.4),P.Num());
                    WallBounds.Init(FVector2D(1.e8,-1.e8),Num);
                }
                auto StreetLevel=[&](const FVector& Corner){
                    const double U=FMath::Clamp(Corner.X/Pitch,0.,double(Side-1));
                    const double V=FMath::Clamp(Corner.Y/Pitch,0.,double(Side-1));
                    const int32 A=FMath::Min(Side-2,FMath::FloorToInt32(U));
                    const int32 B=FMath::Min(Side-2,FMath::FloorToInt32(V));
                    const int32 K=A+B*Side;
                    const auto& G=FloorGrid->ProcVertexBuffer;
                    // Interpolate the weather band only. The collision surface retains
                    // all of its original diagonals, cuts and transition triangles.
                    return FMath::Lerp(FMath::Lerp(G[K].Position.Z,G[K+1].Position.Z,U-A),
                                       FMath::Lerp(G[K+Side].Position.Z,G[K+Side+1].Position.Z,U-A),V-B);
                };
                TMap<FIntVector,int32> Shared;Shared.Reserve(Num*2);
                auto Root=[&](int I){while(Parent[I]!=I){Parent[I]=Parent[Parent[I]];I=Parent[I];}return I;};
                for(int I=0;I<Num;++I){
                    Parent[I]=I;
                    const int32* F=Indices.GetData()+3*I;
                    const FVector N0=Normals[F[0]];
                    if(S==2 ? FMath::Abs(N0.Z)>.08 : N0.Z<.12)continue;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[F[J]]+P[F[(J+1)%3]];
                        const FIntVector Key(FMath::RoundToInt32(Q.X),FMath::RoundToInt32(Q.Y),FMath::RoundToInt32(Q.Z));
                        const int Other=Shared.FindOrAdd(Key,I);
                        if(Other!=I && (N0|Normals[Indices[3*Other]])>.996)Parent[Root(I)]=Root(Other);
                    }
                }
                for(int I=0;I<Num;++I){
                    const int32* F=Indices.GetData()+3*I;
                    const int Cluster=Root(I);
                    Sum[Cluster]+=(P[F[2]]-P[F[0]])^(P[F[1]]-P[F[0]]);
                    if(FinishWalls){
                        auto& Span=WallBounds[Cluster];
                        for(int J=0;J<3;++J){
                            Span.X=FMath::Min(Span.X,P[F[J]].Z);
                            Span.Y=FMath::Max(Span.Y,P[F[J]].Z);
                        }
                    }
                }
                if(S==1 && !FlatFinish.Get())FlatFinish.Reset(LoadObject<UMaterialInterface>(nullptr,
                    TEXT("/Game/Seekerland/Materials/M_BernGrey_V3.M_BernGrey_V3"),nullptr,LOAD_NoWarn));
                auto* Flat=S==1 ? FlatFinish.Get() : nullptr;
                TArray<int32> Tile,Deck;if(S==1)Tile.Reserve(Indices.Num());
                TArray<FVector> FlatPoints,FlatNormals;
                TArray<FVector2D> FlatUV;
                TArray<FProcMeshTangent> FlatFrames;
                for(int I=0;I<Num;++I){
                    const int32* F=Indices.GetData()+3*I;
                    const FVector Axis=Sum[Root(I)].GetSafeNormal();
                    if(S==2){
                        // Maintain one metre per UV unit even on diagonal streets,
                        // and keep the same bed joint height around all corners.
                        if(FMath::Abs(Axis.Z)>.08 || (Axis|Normals[F[0]])<.995)continue;
                        const FVector AlongWall=FVector(Axis.Y,-Axis.X,0.).GetSafeNormal();
                        const int32 Cluster=Root(I);
                        double Hue=.5,Wind=.4;
                        if(FinishWalls){
                            const auto& Span=WallBounds[Cluster];
                            // Plane offset rather than triangle index keeps all bays
                            // between two corners in the same plaster colour.
                            const double Offset=Axis.X*(P[F[0]].X+X)+Axis.Y*(P[F[0]].Y+Y);
                            const uint32 Plane=uint32(FMath::RoundToInt32(Offset*.02));
                            const uint32 Seed=Plane*0x9e3779b9u ^ uint32(FMath::RoundToInt32(Span.Y*.01))*0x85ebca6bu;
                            Hue=double((Seed^(Seed>>13))&1023u)/1023.;
                            Wind=FMath::Clamp(.48-.37*Axis.X+.16*Axis.Y,.09,.95);
                        }
                        for(int J=0;J<3;++J){
                            const int Vertex=F[J];
                            const FVector Q=P[Vertex]+FVector(X,Y,0.);
                            UV[Vertex]=FVector2D((Q|AlongWall)*.01,-Q.Z*.01);
                            if(FinishWalls){
                                const auto& Span=WallBounds[Cluster];
                                const double Street=StreetLevel(P[Vertex]);
                                const bool FullHeight=Span.Y-Span.X>290.;
                                Canopy[Vertex]=FVector2D((Q.Z-Street)*.01,FullHeight?(Span.Y-Q.Z)*.01:8.);
                                Exposure[Vertex]=FVector2D(Hue,Wind);
                            }
                            const FVector U=FVector::CrossProduct(-FVector::UpVector,Normals[Vertex]).GetSafeNormal();
                            Tangents[Vertex]=FProcMeshTangent(U,false);
                        }
                        continue;
                    }
                    if(Flat && Axis.Z>.992){
                        for(int J=0;J<3;++J){
                            const int Vertex=F[J];
                            Deck.Add(Vertex);FlatPoints.Add(P[Vertex]);FlatNormals.Add(Normals[Vertex]);
                            FlatUV.Add(UV[Vertex]);FlatFrames.Add(Tangents[Vertex]);
                        }
                        continue;
                    }
                    Tile.Append(F,3);
                    if(Axis.Z<.12 || Axis.Z>.992)continue;
                    const FVector U=FVector(Axis.Y,-Axis.X,0).GetSafeNormal(),Down=Axis^U;
                    const FVector T=(Down^Normals[F[0]]).GetSafeNormal();
                    for(int J=0;J<3;++J){
                        const int Vertex=F[J];
                        const FVector WorldPoint=P[Vertex]+FVector(X,Y,0);
                        UV[Vertex]=FVector2D((WorldPoint|U)*.01,(WorldPoint|Down)*.01);
                        Tangents[Vertex]=FProcMeshTangent(T,false);
                    }
                }
                if(!Deck.IsEmpty()){
                    // Flat faces have their own section. Drop only corners
                    // exclusive to it from the sloped mesh before UE copies
                    // every vertex to render and collision buffers. Reuse the
                    // completed union-find scratch space for the stable remap.
                    auto& RoofIndex=Parent;
                    RoofIndex.Init(0,P.Num());
                    for(int32 I=0;I<Deck.Num();++I){
                        RoofIndex[Deck[I]]=INDEX_NONE;
                        Deck[I]=I;
                    }
                    Mesh->CreateMeshSection(31,FlatPoints,Deck,FlatNormals,FlatUV,{},{},{},{},FlatFrames,false);
                    Mesh->SetMaterial(31,Flat);Indices=MoveTemp(Tile);
                    if(Indices.IsEmpty())continue;
                    for(int32 I:Indices)RoofIndex[I]=0;
                    int32 Retained=0;
                    for(int32 I=0;I<P.Num();++I){
                        if(RoofIndex[I]==INDEX_NONE)continue;
                        RoofIndex[I]=Retained;
                        if(Retained!=I){
                            P[Retained]=P[I];Normals[Retained]=Normals[I];
                            UV[Retained]=UV[I];Tangents[Retained]=Tangents[I];
                        }
                        ++Retained;
                    }
                    for(int32& I:Indices)I=RoofIndex[I];
                    P.SetNum(Retained,EAllowShrinking::No);
                    Normals.SetNum(Retained,EAllowShrinking::No);
                    UV.SetNum(Retained,EAllowShrinking::No);
                    Tangents.SetNum(Retained,EAllowShrinking::No);
                }
            }
            Mesh->CreateMeshSection(S,P,SplitGround?PlazaRemainder:Indices,Normals,UV,Canopy,Exposure,{},{},Tangents,false);
            if (Materials[S].IsValid()) Mesh->SetMaterial(S,Materials[S].Get());
            // CreateMeshSection has copied its own collision vertices and
            // indices. The painter can take both full source arrays intact.
            if(S==0 && bPaint){
                if(Slice){
                    QueueRoad(Mesh,P,Indices,X,Y);
                }else{
                    FInkSlots Marks;
                    ShapeLines(Marks,P,Indices,X,Y);
                    ApplyLines(Mesh,Marks,X,Y);
                }
            }
        }
        // Finish one synchronous collision surface before terrain sampling,
        // player movement or a station teleport can query this cell.
#if !UE_BUILD_SHIPPING
        const double CollisionStart=FPlatformTime::Seconds();
#endif
        Mesh->FinishBernCollision({0,1,2,6,7,24,25,31});
#if !UE_BUILD_SHIPPING
        const double RegisterStart=FPlatformTime::Seconds();
#endif
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->RegisterComponent();
        if(FApp::CanEverRender() && World->GetNetMode()!=NM_DedicatedServer && (bPaint || HasPatina(X,Y))){
            if(Slice)C.WearPending=true;
            else RoadWear(Mesh,X,Y);
        }
        if(C.bCore || C.bLandmark || C.bStaticPreview) DetailCell(C);
#if !UE_BUILD_SHIPPING
        const double Done=FPlatformTime::Seconds();
        if(Done-LoadStart>.012)UE_LOG(LogTemp,Display,TEXT("SL_CELL_COST x=%.0f y=%.0f geometry_ms=%.2f collision_ms=%.2f register_detail_ms=%.2f total_ms=%.2f"),
            C.Centre.X,C.Centre.Y,1000.*(CollisionStart-LoadStart),1000.*(RegisterStart-CollisionStart),
            1000.*(Done-RegisterStart),1000.*(Done-LoadStart));
#endif
        return true;
    }
    void DetailCell(FCell& C,bool Slice=false)
    {
        if(C.Detailed)return;
        AActor* Actor=C.Owner.Get();
        if(!Actor)return;
        C.Detailed=true;
        if(Actor->GetNetMode()==NM_DedicatedServer || !FApp::CanEverRender())return;
        if(auto* Mesh=Cast<UProceduralMeshComponent>(Actor->GetRootComponent()))
            Facades(Mesh,Mesh->GetComponentLocation(),Slice);
    }
    static inline const FVector StartPoint{2500,-10000,0};
    static bool Required(const FCell& C,const FVector& P,bool Boot){
        if(C.bCore || C.bLandmark || C.bStaticPreview)return true;
        if(Boot)return FVector::DistSquared2D(P,C.Centre)<=FMath::Square(47000.);
        // 63 m half extent plus a 28 m apron, including diagonal seams.
        return !(FMath::Abs(P.X-C.Centre.X)>9100. || FMath::Abs(P.Y-C.Centre.Y)>9100.);
    }
    bool Focus(const FVector& P, bool Boot=false)
    {
        const double FocusStart=FPlatformTime::Seconds();
        int32 Loaded=0;
        for(auto& C:Cells)
        {
            // The core persists. On travel, build collision only for the near ring first.
            if(!Required(C,P,Boot))continue;
            // Load terrain immediately on travel, let Stream schedule the facade.
            if(!Load(C,!Boot)) return false;
            if(Boot && FVector::DistSquared2D(P,C.Centre)<FMath::Square(42000.))DetailCell(C);
            if(Boot && !C.Planted && FVector::DistSquared2D(P,C.Centre)<FMath::Square(15800.)) PlantCell(C);
            ++Loaded;
        }
        if(!Boot){
            NextWear=INDEX_NONE;
            if(!RoadQueue.IsEmpty())PrioritiseRoads(MakeArrayView(&P,1));
        }
        const double FocusEnd=FPlatformTime::Seconds();
        if(!Boot)EndTileWork(FocusStart,FocusEnd);
        UE_LOG(LogTemp,Display,TEXT("SL_REGION cells=%d near=%d x=%.0f y=%.0f focus_ms=%.2f"),Cells.Num(),Loaded,P.X,P.Y,1000.*(FocusEnd-FocusStart));
        return true;
    }
    void Stream()
    {
        UWorld* W=WeakWorld.Get(); if(!W) return;
        TArray<FVector,TInlineAllocator<4>> Players;
        for(auto It=W->GetPlayerControllerIterator();It;++It)
            if(auto* PC=It->Get(); PC && PC->GetPawn()) Players.Add(PC->GetPawn()->GetActorLocation());
        if(Players.IsEmpty()) return;
        FCell* Next=nullptr; FCell* Grove=nullptr; FCell* TrimCell=nullptr;
        // 302 m trim cull + 89 m cell diagonal radius + 29 m prefetch.
        double TrimDist=FMath::Square(42000.);
        double Best=FMath::Square(59600.), Near=FMath::Square(31400.);
        double WearDist=FMath::Square(22600.);
        NextWear=INDEX_NONE;
        const bool TreesReady=DistrictReady();
        bool Dropped=false;
        const double SweepStart=FPlatformTime::Seconds();
        PaceVisuals(W,SweepStart);
        for(int32 I=0;I<Cells.Num();++I)
        {
            auto& C=Cells[I];
            double D=1.e18;
            for(const auto& P:Players) D=FMath::Min(D,FVector::DistSquared2D(P,C.Centre));
            if(C.WearPending && C.Owner.IsValid() && D<WearDist){NextWear=I;WearDist=D;}
            if(TreesReady && C.Owner.IsValid() && !C.Planted && D<Near){Grove=&C;Near=D;}
            if(C.Owner.IsValid() && !C.Detailed && D<TrimDist){TrimCell=&C;TrimDist=D;}
            if(C.bCore || C.bLandmark) continue;
            if(!C.Owner.IsValid()){ if(D<Best){Next=&C; Best=D;} }
            else if(D>FMath::Square(75000.) && !Dropped && LastWorkFrame!=GFrameCounter && SweepStart>=NextOptionalAt)
            { C.Owner->Destroy(); C.Owner.Reset(); C.WearPending=false; C.Planted=C.Detailed=false; Dropped=true; }
        }
        if(!RoadQueue.IsEmpty())PrioritiseRoads(Players);
        // Give preceding frames time to release stale physics bodies after teleport.
        const double SweepMs=1000.*(FPlatformTime::Seconds()-SweepStart);
        if(Dropped && SweepMs>=1.8)EndTileWork(SweepStart,FPlatformTime::Seconds());
#if !UE_BUILD_SHIPPING
        if(SweepMs>4.)UE_LOG(LogTemp,Display,TEXT("SL_SWEEP dropped=%d ms=%.2f"),int(Dropped),SweepMs);
#endif
        // One near-field grass batch per sweep, only after painted routes
        // and the urgent collision apron have priority. No extra timer.
        if(!Dropped && TreesReady && LastWorkFrame!=GFrameCounter && SweepStart>=NextOptionalAt &&
           (!Next || Best>=FMath::Square(15000.)) && SweepMs<1.8)
            StreamGrass(W);
        if(!Next && !Grove && !TrimCell)return;
        const bool AllowTrim=!Next || Best>=FMath::Square(22600.);
        // A slow cell must not make the next timer callback immediately run
        // another remote build. Keep near collision and detail responsive.
        const double Before=FPlatformTime::Seconds();
        if(Decor || !DelayedGroves.IsEmpty() || RoadReady()){
            if(Next && Best<FMath::Square(15000.))Load(*Next);
            else return;
            EndTileWork(Before,FPlatformTime::Seconds());
#if !UE_BUILD_SHIPPING
            const double ImmediateMs=1000.*(FPlatformTime::Seconds()-Before);
            if(ImmediateMs>4.)UE_LOG(LogTemp,Display,TEXT("SL_URGENT ms=%.2f"),ImmediateMs);
#endif
            return;
        }
        if((!Next || Best>=FMath::Square(15000.)) &&
            (LastWorkFrame==GFrameCounter || Before<NextOptionalAt || (Dropped && SweepMs>=1.8)))return;
        if(AllowTrim && Near>=FMath::Square(22600.) && TrimDist>=FMath::Square(22600.) &&
            Before<NextDistantWorkAt)return;
        // Once the collision ring is covered, fill a closer gap in the
        // skyline before adding detail to a more distant existing shell.
        const bool PreferTrim=AllowTrim && (!Next || (TrimCell && TrimDist<Best) || (Grove && Near<Best));
        const bool Buildings=PreferTrim && TrimCell && (!Grove || TrimDist<=Near);
        const bool Trees=PreferTrim && !Buildings && Grove;
        FCell& Work=Buildings?*TrimCell:Trees?*Grove:*Next;
        if(Buildings)DetailCell(Work,true); else if(Trees)PlantCell(Work,true); else Load(Work,true);
        const double After=FPlatformTime::Seconds();
        EndTileWork(Before,After);
        NextDistantWorkAt=After+FMath::Clamp((After-Before)*2.,.045,.18);
#if !UE_BUILD_SHIPPING
        const double Ms=(After-Before)*1000.;
        if(Ms>4.) UE_LOG(LogTemp,Display,TEXT("SL_CELL kind=%s x=%.0f y=%.0f ms=%.2f"),Buildings?TEXT("facade"):Trees?TEXT("canopy"):TEXT("district"),Work.Centre.X,Work.Centre.Y,Ms);
#endif
    }
};
#if WITH_EDITOR
// In multi-PIE, host and guest share the module but never a grid or cell owners.
inline TMap<TWeakObjectPtr<UWorld>,TWeakPtr<FGrid>> EditorGrids;
#endif
inline TWeakPtr<FGrid> Active;
// A preview has no streaming timer to retain its grid. Keep only its index
// and weak owner references, never its terrain bytes or material instances.
inline TMap<TWeakObjectPtr<UWorld>,TArray<FCell>> PreviewCells;
inline TSharedPtr<FGrid> GridFor(UWorld* W)
{
    auto G=Active.Pin();
#if WITH_EDITOR
    if(auto* Entry=EditorGrids.Find(TWeakObjectPtr<UWorld>(W))) G=Entry->Pin();
#endif
    return G && G->WeakWorld.Get()==W ? G : nullptr;
}
inline bool Focus(UWorld* W,const FVector& P)
{
    if(!W || P.ContainsNaN())return false;
    if(auto G=GridFor(W))return G->Focus(P);
    // Static previews can visit a loaded tile, but never promise a landing
    // outside their smaller survey. The caller still traces the actual floor.
    const auto* Preview=PreviewCells.Find(TWeakObjectPtr<UWorld>(W));
    if(!Preview)return false;
    for(const auto& C:*Preview){
        if(FMath::Abs(P.X-C.Centre.X)>6300. || FMath::Abs(P.Y-C.Centre.Y)>6300.)continue;
        AActor* Owner=C.Owner.Get();
        if(!Owner || Owner->GetWorld()!=W || Owner->IsActorBeingDestroyed())continue;
        auto* Mesh=Cast<USLBernMesh>(Owner->GetRootComponent());
        if(Mesh && Mesh->IsRegistered() && Mesh->IsPhysicsStateCreated() && Mesh->IsQueryCollisionEnabled() &&
           Mesh->GetCollisionResponseToChannel(ECC_Pawn)==ECR_Block)return true;
    }
    return false;
}
}

inline bool BuildBern(UWorld* World, UMaterialInterface* Terrain = nullptr,
                      UMaterialInterface* Roof = nullptr, UMaterialInterface* Wall = nullptr,
                      UMaterialInterface* StreetFinish = nullptr, UMaterialInterface* StripeFinish = nullptr,
                      UMaterialInterface* Footway = nullptr, UMaterialInterface* Setts = nullptr,
                      UMaterialInterface* Panes = nullptr)
{
    if(!World) return false;
    auto Grid=MakeShared<SLRegion::FGrid>();
    Grid->WeakWorld=World;
    Grid->Materials[0]=Terrain; Grid->Materials[1]=Roof; Grid->Materials[2]=Wall;
    Grid->CarriageFinish.Reset(StreetFinish);
    Grid->MarkingFinish.Reset(StripeFinish);
    Grid->FootwayFinish.Reset(Footway);
    Grid->SettsFinish.Reset(Setts);
    Grid->PaneFinish.Reset(Panes);
    const FString Folder=FPaths::ProjectContentDir()/TEXT("Geo/Bern");
    const bool Regional=FPaths::FileExists(Folder/TEXT("region.bin"));
    if(Regional) Grid->ReadCanopy(Folder);
#if PLATFORM_MAC && WITH_EDITOR
    // Queue these before the first district needs them. Their handle lives
    // only as long as the grid. No synchronous wait on the first visible frame.
    if(Regional && World->WorldType==EWorldType::Game && FApp::CanEverRender() &&
       World->GetNetMode()!=NM_DedicatedServer && UAssetManager::IsInitialized()){
        TArray<FSoftObjectPath> Warm;
        for(const TCHAR* Resource : SLRegion::FGrid::WearPaths) Warm.Emplace(Resource);
        for(const TCHAR* Optional : {SLRegion::StationAsphalt,
            TEXT("/Game/RestaurantScene/Materials/MI_WoodTrim.MI_WoodTrim"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Grey.MI_Bldg_Block_Granite_Grey"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Beige.MI_Bldg_Block_Limestone_Beige"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Green.MI_Bldg_PaintedMetal_Green"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Black.MI_Bldg_PaintedMetal_Black"),
            TEXT("/Game/SDG/Core/_SDG_Materials/Surfaces/Full/Metal/Steel_PowderCoated/MI_Surface_Full_Metal_Steel_PowderCoated_Black.MI_Surface_Full_Metal_Steel_PowderCoated_Black"),
            TEXT("/Game/SDG/Core/_SDG_Materials/Surfaces/Full/Wood/Walnut/MI_Surface_Full_Wood_AmericanWalnut.MI_Surface_Full_Wood_AmericanWalnut"),
            TEXT("/Game/Pack_Bonus/Materials/M_Pack_Bonus_Stone_2.M_Pack_Bonus_Stone_2"),
            TEXT("/Game/RestaurantScene/Materials/MI_WallPaint_2.MI_WallPaint_2"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_Red.MI_Bldg_BrickOffset_Red"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_YellowWorn.MI_Bldg_BrickOffset_YellowWorn"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Black.MI_Bldg_Block_Granite_Black"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_01.ground_05_01"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Beige.MI_Bldg_Block_Granite_Beige"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Grey.MI_Bldg_Block_Limestone_Grey"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_02.ground_05_02"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_06.ground_05_06"),
            TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_8.SM_TableNumber_8"),
            TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_9.SM_TableNumber_9"),
            TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_10.SM_TableNumber_10"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_05.ground_05_05"),
            TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),
            TEXT("/Game/AdvancedGlassPack/Materials/02_Dirty/_Examples/M_Glass_Dirty_01.M_Glass_Dirty_01"),
            TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedStone_Yellow.MI_Bldg_PaintedStone_Yellow"),TEXT("/Game/A_Surface_Footstep/Environment_Assets/Materials/M_Ground_Gravel_Inst.M_Ground_Gravel_Inst")}){
            const FSoftObjectPath Surface(Optional);
            if(FPackageName::DoesPackageExist(Surface.GetLongPackageName())) Warm.Add(Surface);
        }
        const FSoftObjectPath BernGlassPath(TEXT("/Game/AdvancedGlassPack/Materials/01_Clean/M_Glass_CleanMaster.M_Glass_CleanMaster"));
        if(FPackageName::DoesPackageExist(BernGlassPath.GetLongPackageName())) Warm.Add(BernGlassPath);
        Grid->StreetWarmup=UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Warm));
    }
#endif
    const FString Path=Folder/(Regional?TEXT("region.bin"):TEXT("preview.bin"));
    auto& Bytes=Grid->Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*Path) || Bytes.Num()<8 || FMemory::Memcmp(Bytes.GetData(),"SL01",4) || !Grid->Index(!Regional)) return false;
    if(!Grid->Focus(SLRegion::FGrid::StartPoint,true))
    {
        for(auto& C:Grid->Cells) if(C.Owner.IsValid()) C.Owner->Destroy();
        return false;
    }
    for(auto It=SLRegion::PreviewCells.CreateIterator();It;++It)
        if(!It.Key().IsValid() || It.Key().Get()==World)It.RemoveCurrent();
    if(!Regional)SLRegion::PreviewCells.Add(TWeakObjectPtr<UWorld>(World),MoveTemp(Grid->Cells));
    if(Regional)
    {
        if(World->GetNetMode()!=NM_DedicatedServer)Grid->WarmDistrict();
        SLRegion::Active=Grid;
#if WITH_EDITOR
        for(auto It=SLRegion::EditorGrids.CreateIterator();It;++It) if(!It.Key().IsValid() || !It.Value().IsValid()) It.RemoveCurrent();
        SLRegion::EditorGrids.Add(TWeakObjectPtr<UWorld>(World),TWeakPtr<SLRegion::FGrid>(Grid));
#endif
        // The game instance's timer manager can outlive this world during
        // travel. Let both delegates release the grid when its world expires.
        FTimerHandle Timer;
        World->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(World,[Grid](){ Grid->Stream(); }),.055f,FTimerManagerTimerParameters{true,true,1.5f});
        FTimerHandle Pump;
        World->GetTimerManager().SetTimer(Pump,FTimerDelegate::CreateWeakLambda(World,[Grid](){Grid->PumpDecor();}),.005f,FTimerManagerTimerParameters{true,true,1.5f});
    }
    return true;
}
