#pragma once
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "MaterialShared.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Serialization/MemoryReader.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"

namespace SLRegion
{
inline bool Usable(UMaterialInterface* M){
    if(!M)return false;
    if(!FPlatformProperties::RequiresCookedData())return true;
    auto* Resource=M->GetMaterialResource(GMaxRHIShaderPlatform);
    return Resource && Resource->IsGameThreadShaderMapComplete();
}
// One surveyed centreline for the render strip, server and local movement.
namespace Aare
{
inline const FVector Main[]={ {-42000,-49900,-444},{-26000,-40500,-444},{-10000,-35900,-435},{2000,-36200,-425},{22000,-39700,-410},{38000,-40200,-402},{46500,-37000,-393},{50000,-32000,-374},{51000,-24000,-371},{51000,-16000,-366},{51000,-8000,-356},{46000,0,-335},{40000,3900,-327},{32000,8300,-325},{24000,12900,-326},{16000,13500,-305},{4000,15800,-277},{-8000,15000,-277} };
inline const FVector Upper[]={ {24000,3250,21},{16000,5400,21},{0,7900,21},{-24500,8700,21},{-31000,9600,35},{-36600,11000,58},{-40900,16000,58},{-45500,22800,58},{-46900,25500,58},{-48400,31500,58},{-47000,35500,58},{-49400,50000,58},{-50600,58000,58},{-51800,66000,58},{-53100,74000,67},{-54300,82000,70},{-55600,90000,75},{-56500,98000,80},{-56100,106000,85},{-55200,114000,94},{-52500,122000,101},{-49000,130000,121},{-46000,133900,128},{-42000,138600,137},{-38000,142000,145},{-30000,146500,166},{-22000,148900,178},{-14000,150700,198},{-6000,151700,204},{2000,151700,218},{10000,149100,232},{18000,144300,251},{26000,139500,279},{34000,134200,298},{42000,131200,315},{50000,130600,319},{58000,132600,325},{62000,135000,328},{66000,139000,331},{70000,146900,342},{74200,158000,342},{77600,166000,342},{82600,174000,355},{90300,182000,387},{97500,190000,401},{99800,192200,408} };
inline constexpr double MainWidth=3150., UpperWidth=2920.;
// Half widths of the two banks by Dalmazi and Marzili. Gameplay and mesh share them.
inline double SectionWidth(double Y,double Fallback){
    return Y==16000.?4400.:Y==22800.?3500.:Y==25500.?4000.:Y==31500.?6500.:Y==35500.?3920.:Fallback;
}
inline double Lift(double Y){ return Y>50000.?10.:5.; }
inline bool Surface(const FVector& Foot,bool Wet,double& Level)
{
    double Best=1.e12;
    auto Reach=[&](const FVector* Path,int32 Count,double Width)
    {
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
    {32850,141300,497.5},{42100,136000,500.5}
};
inline double SeatFacing(int Seat){
    if(Seat==23)return -135.;
    if(Seat==24)return -80.;
    return Seat>=15?(Seat<19?14.596:-165.404):(Seat<4?84.857:-95.143);
}
inline int NearestSeat(const FVector& P)
{
    int Index=INDEX_NONE;
    double Best=240.;
    for(int I=0;I<int(UE_ARRAY_COUNT(Seats));++I){
        const double D=FVector::Dist2D(P,Seats[I]);
        if(D<Best && FMath::Abs(P.Z-Seats[I].Z-92.)<60.) {Best=D; Index=I;}
    }
    return Index;
}

// Best fit plane from 555 terrain samples in the paving footprint, LN02 cm.
inline double FederalDatum(double U,double D){return 4200.696+.00626694*U+.01013824*D;}
// Local coordinates in centimetres, lower and upper landing centre and measured platform Z.
struct FPerronCut { double Lower,Upper,Elevation; };
inline constexpr FPerronCut PerronCuts[]={
    {-9770,-9080,4054},{-11930,-11200,4073},{-14060,-13265,4073},
    {-15835,-15100,4073},{-17450,-16750,4072},{-19600,-18905,4074}};
struct FCell
{
    int64 Offset=0;
    FVector Centre=FVector::ZeroVector;
    TWeakObjectPtr<AActor> Owner;
    bool bCore=false,bLandmark=false,Planted=false;
};
struct FGrid
{
    TArray<uint8> Bytes;
    TWeakObjectPtr<UWorld> WeakWorld;
    TWeakObjectPtr<UMaterialInterface> Materials[3];
    TArray<FCell> Cells;
    TArray<uint8> Cover;
    TMap<FIntPoint,TArray<FVector>> Crowns;
    // Survey coordinates across and along Hirschengraben, in centimetres.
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
            if(FMath::Abs(X+24100)<1350 && Y>-300 && Y<13500 && D[4]>110) continue;
            // Give three crown centres on the new trail clearance on the uphill side.
            if(InAllee(X,Y))continue;
            const bool InTrail=(X==-27400 && Y==11600)||(X==-32400 && Y==14400)||(X==-33400 && Y==15200);
            const int PlotY=Y+(InTrail?500:0);
            // Move stems clear of the track and its footways before bucketing.
            if(X>=-160000 && X<=-136000 && Y>=6900 && Y<=57120){
                const FVector Test(X,Y,0);
                FVector Stem=Test;
                double Best=570.*570.;
                for(int K=1;K<int(UE_ARRAY_COUNT(Belp));++K){
                    const FVector P=FMath::ClosestPointOnSegment(Test,Belp[K-1],Belp[K]);
                    const double R=FVector::DistSquared2D(P,Test);
                    if(R>=Best)continue;
                    Best=R;
                    const FVector T=(Belp[K]-Belp[K-1]).GetSafeNormal2D();
                    Stem=P+(R>.01?(Test-P).GetSafeNormal2D():FVector(-T.Y,T.X,0))*626.;
                }
                if(Best<570.*570.){
                    Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(Stem.X/12600.),FMath::FloorToInt(Stem.Y/12600.))).Emplace(Stem.X,Stem.Y,D[4]*20.);
                    continue;
                }
            }
            Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(X/12600.),FMath::FloorToInt(PlotY/12600.))).Emplace(X,PlotY,D[4]*20.);
        }
        // Crown local maxima from swissSURFACE3D less the terrain surface. Exclude the pavilion.
        const FVector Allee[]={
            {-500,160,686},{-510,1020,753},{-520,1930,839},{-510,2800,874},{-530,3720,832},{-555,4650,874},
            {-585,5510,864},{-510,6400,1214},{-595,7860,809},{-610,9170,890},{-625,10100,717},{-580,11130,846},
            {655,175,824},{590,1110,804},{495,2020,802},{550,2860,809},{535,3760,857},{490,4650,861},
            {450,5580,871},{455,6460,900},{540,7310,1315},{455,8340,856},{440,9200,871},{395,10110,854},{355,11080,870}};
        for(FVector Q:Allee){
            const double East=-105550.+(4.*Q.X-Q.Y)/FMath::Sqrt(17.);
            const double South=-4400.+(Q.X+4.*Q.Y)/FMath::Sqrt(17.);
            Crowns.FindOrAdd(FIntPoint(FMath::FloorToInt(East/12600.),FMath::FloorToInt(South/12600.))).Emplace(East,South,Q.Z);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_CANOPY measured=%d cells=%d"),Num,Crowns.Num());
    }
    void PlantCell(FCell& C)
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
        const TCHAR* Paths[]={TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_03.SM_CommonHazel_Sapling_03"),
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_01.SM_NorwayMaple_Field_01"),
            TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),
            TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Sapling_02.SM_NorwayMaple_Sapling_02"),
            TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01"),
            TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
            TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"),
            TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_01.flower_04_01")};
        static_assert(UE_ARRAY_COUNT(Paths)==Species);
        FCollisionQueryParams Ray(NAME_None,true); Ray.bReturnFaceIndex=true;
        for(const FVector& Q:*Points)
        {
            // The survey gives canopy centres on a 2 m grid. Keep both mature trunks;
            // offset the small hazel behind the shared bench and clear the sight line.
            if(InRoad(FVector(Q.X,Q.Y,0.),40.))continue;
            // The small crown here falls on the paved cafe forecourt, outside the beds.
            if(Q.X==2400. && Q.Y==-5600. && Q.Z<300.)continue;
            const bool BySeat=Q.X==-400. && Q.Y==-2800.;
            const bool OverSeat=(Q.X==200. && Q.Y==-2600.) || (Q.X==800. && Q.Y==-2800.);
            const FVector Top(Q.X,Q.Y-(BySeat?205.:0.),21200.);
            FHitResult H;
            if(!Mesh->LineTraceComponent(H,Top,Top-FVector(0,0,24600),Ray) || H.ImpactNormal.Z<.62 || H.FaceIndex>=Mesh->GetProcMeshSection(0)->ProcIndexBuffer.Num()/3) continue;
            const double Z=H.ImpactPoint.Z;
            // Ignore crowns intersecting the decks, retain the lower canopy in the Aare valley.
            if(Q.X>=-49800. && Q.X<=-49000. && FMath::Abs(Q.Y-21400.-.477612*(Q.X+49000.))<530.)continue;
            if(Q.X> -84580. && Q.X< -45520. && FMath::Abs(Q.Y-75476.+.0525*(Q.X+81930.))<1177.+.25*FMath::Min(Q.Z,2390.) && Z+FMath::Min(Q.Z,2390.)>1470.)continue;
            if(Q.Y>0 && Q.Y<25000 && FMath::Abs(Q.X+26140.-.183*Q.Y)<925. && FMath::Abs(Z+Q.Z-(3783.-.0225*Q.Y))<360.) continue;
            if((Z<70. && Q.Y<39000.) || (Z<149. && Q.Y>=39000. && Q.Y<117000.) || (Z<270. && Q.Y>=117000. && Q.X<14200.) || (Z<436. && Q.X>=14200. && Q.Y>117000.)) continue;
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
            if(!BySeat && !OverSeat && BaseType==0 && (Mix==2 || Mix==5 || (Promenade && Mix==1)))
                K=Promenade || Mix==5?7:6;
            if(!Trees[K]) Trees[K]=LoadObject<UStaticMesh>(nullptr,Paths[K],nullptr,LOAD_NoWarn | LOAD_Quiet);
            if(!Trees[K] && K>=3){K=BaseType; if(!Trees[K])Trees[K]=LoadObject<UStaticMesh>(nullptr,Paths[K]);}
            if(!Trees[K]) continue;
            const auto Box=Trees[K]->GetBoundingBox();
            const double Scale=FMath::Min(Q.Z,2390.)/FMath::Max(1.,Box.Max.Z-Box.Min.Z);
            FRandomStream RNG(FMath::RoundToInt32(Q.X*71.+Q.Y*223.));
            const double Width=Scale*(Promenade?FMath::Min(.89,780./Q.Z):RNG.FRandRange(.76f,1.05f)*(BySeat?.68:OverSeat?.62:1.));
            Beds[K].Emplace(FRotator(0.,RNG.FRand()*360.,0.),H.ImpactPoint-O-FVector(0,0,Box.Min.Z*Scale+11.),FVector(Width,Width,Scale));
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
                if(!Trees[Type] && !Missing[Type]){
                    Trees[Type]=LoadObject<UStaticMesh>(nullptr,Paths[Type],nullptr,LOAD_NoWarn | LOAD_Quiet);
                    Missing[Type]=!Trees[Type];
                }
                if(!Trees[Type])continue;
                const double Size=RNG.FRandRange(.68f,1.21f)*(Type==2?.45:1.);
                const double Sink=Trees[Type]->GetBoundingBox().Min.Z*Size+4.;
                const FQuat Spin(FVector::UpVector,Angle);
                const FQuat Tilt=Type==2?FQuat::Identity:FQuat::FindBetweenNormals(FVector::UpVector,Hit.ImpactNormal);
                Beds[Type].Emplace(Tilt*Spin,Hit.ImpactPoint-O-FVector(0,0,Sink),FVector(Size));
                ++LowCount;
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
            if(K>=6)UE_LOG(LogTemp,Display,TEXT("SL_GROVE mesh=%s count=%d"),*Trees[K]->GetName(),Beds[K].Num());
            Cluster->AddInstances(Beds[K],false,false,false); Cluster->RegisterComponent();
        }
        if(C.bCore || FMath::Abs(O.Y-151200)<10.) UE_LOG(LogTemp,Display,TEXT("SL_WOOD x=%.0f y=%.0f trees=%d low=%d new=%d"),O.X,O.Y,Beds[0].Num()+Beds[3].Num(),Beds[1].Num()+Beds[2].Num()+Beds[4].Num()+Beds[5].Num(),Beds[3].Num()+Beds[4].Num()+Beds[5].Num());
    }
    // Derive joinery from the measured wall in each cell. No additional collision shapes.
    void Facades(UProceduralMeshComponent* Mesh, const FVector& Origin)
    {
        auto* Wall=Mesh->GetProcMeshSection(2);
        auto* Ground=Mesh->GetProcMeshSection(0);
        if(!Ground || !Wall || !FApp::CanEverRender()) return;
        const int32 Step=Ground->ProcVertexBuffer.Num()>=4096?200:600;
        const int32 Side=12600/Step+1;
        if(Ground->ProcVertexBuffer.Num()<Side*Side) return;
        struct FPanel
        {
            TArray<FVector> P,N;
            TArray<FVector2D> UV;
            TArray<int32> I;
            TArray<FProcMeshTangent> T;
        } Panels[8];
        auto Key=[](const FVector& P){return FIntPoint(FMath::RoundToInt32(P.X),FMath::RoundToInt32(P.Y));};
        TMap<FIntPoint,double> Corners;
        for(const auto& V:Wall->ProcVertexBuffer){
            double& TopZ=Corners.FindOrAdd(Key(V.Position),V.Position.Z);
            TopZ=FMath::Max(TopZ,V.Position.Z);
        }
        auto Grade=[&](const FVector& P){
            const int32 X=FMath::Clamp(FMath::RoundToInt32(P.X/Step),0,Side-1);
            const int32 Y=FMath::Clamp(FMath::RoundToInt32(P.Y/Step),0,Side-1);
            return Ground->ProcVertexBuffer[X+Y*Side].Position.Z;
        };
        // Spend a fixed quad budget on street fronts before filling the back courts.
        constexpr int32 Budget=10400,OrnamentLimit=1750;
        int32 Ornament=0;
        int32 Total=0;
        TSet<FIntVector> Done;
        const FVector Plazas[]={{-89000,-13400,0},{-106500,-1050,0},{-57300,-6100,0},{39800,-22200,0},{-20700,205000,0},{-37000,-10300,0}};
        for(int Pass=0;Pass<3;++Pass)
        for(int K=0;K+2<Wall->ProcIndexBuffer.Num() && Total<Budget;K+=3)
        for(int J=0;J<3;++J){
            auto Point=[&](int L){return Wall->ProcVertexBuffer[Wall->ProcIndexBuffer[K+(J+L)%3]].Position;};
            const FVector A=Point(0),B=Point(1),D=Point(2);
            const double Foot=FMath::Max(A.Z,B.Z);
            if(FMath::Abs(A.Z-B.Z)>12. || D.Z<Foot+65.)continue;
            const double Len=FVector::Dist2D(A,B);
            if(Len<188. || Len>7350.)continue;
            const FVector T=(B-A).GetSafeNormal2D(),N(-T.Y,T.X,0.),Mid=(A+B)*.5,Site=Mid+Origin;
            if(Site.X>-27500. && Site.X< -26700. && Site.Y>-4950. && Site.Y< -1900. && N.X<-.7)continue;
            const double FacadeU=.9071*(Site.X+157367.)+.4209*(Site.Y-56921.);
            const double FacadeV=.9071*(Site.Y-56921.)-.4209*(Site.X+157367.);
            if(FacadeU>=-590. && FacadeU<=2856. && FacadeV>=-12. && FacadeV<78.)continue;
            if(FMath::Abs(Site.X-66645.)<4. && FMath::Abs(Site.Y+47665.5)<4.)continue;
            // Exclude only the measured faces with authored windows, including the clock gate.
            if(FMath::Abs(Site.X+103004.5)<4. && FMath::Abs(Site.Y+41507.)<4.)continue;
            if(Site.X> -29690. && Site.X< -29635. && Site.Y> -16040. && Site.Y< -14618. && N.X>.98)continue;
            const double NX=(Site.X-41000.+.1*(Site.Y+21900.))*.99503719, NY=(Site.Y+21900.-.1*(Site.X-41000.))*.99503719;
            if(((NX>2900.&&NX<3830.)||(NX>16210.&&NX<17160.))&&((NY>551.&&NY<617.)||(NY> -928.&&NY< -855.))&&Len>300.)continue;
            if(Site.X> -17070. && Site.X< -16335. && Site.Y>199700. && Site.Y<200440. && Len<=560.)continue;
            if((FMath::Abs(Site.X+19106.)<3. && FMath::Abs(Site.Y-38657.5)<3.) ||
               (FMath::Abs(Site.X+19958.5)<3. && FMath::Abs(Site.Y-38470.)<3.))continue;
            if(FMath::Abs(Site.X)<25200. && FMath::Abs(Site.Y)<25200.)continue;
            if(FVector::DistSquared2D(Site,FVector(-57493,229,0))<1740.*1740.)continue;
            if(Site.X>-60590 && Site.X<-54918 && Site.Y>-2800 && Site.Y<-1550 && N.Y<-.94)continue;
            const double U0=.971014*(Site.X+92110.)-.239022*(Site.Y+21346.);
            const double V0=.239022*(Site.X+92110.)+.971014*(Site.Y+21346.);
            if((U0> -45 && U0<5860 && V0> -6080 && V0<51) || (U0>5150 && U0<5400 && V0>4800 && V0<9000))continue;
            const bool RailFace=U0> -500. && U0<6300. && V0> -21200. && V0< -7790.;
            if(!RailFace && Len>5900.)continue;
            bool Front=RailFace;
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
            if(Pass!=(Front?0:Len>=680.?1:2))continue;
            const double Base=FMath::Max(Foot,Grade(Mid+N*121.));
            const double Eaves=FMath::Min(Corners.FindChecked(Key(A)),Corners.FindChecked(Key(B)));
            const double Height=Eaves-Base;
            if(Base>Foot+1260. || Height<268.)continue;
            const FIntVector Tag(FMath::RoundToInt32(Site.X/5.),FMath::RoundToInt32(Site.Y/5.),FMath::RoundToInt32(N.X*10.)*32+FMath::RoundToInt32(N.Y*10.));
            if(Done.Contains(Tag))continue;
            Done.Add(Tag);
            const int Style=FMath::Abs(FMath::RoundToInt32(.12*Site.X+.23*Site.Y));
            const int Levels=FMath::Clamp(FMath::RoundToInt32((Height-15.)/328.),1,11);
            const double BaySize=RailFace?275.:250.+13.*(Style%5);
            const int Bays=FMath::Clamp(FMath::RoundToInt32(Len/BaySize),1,20);
            const double Rise=(Height-15.)/Levels,Pitch=Len/Bays;
            const bool Rich=Front && Total<6350;
            auto P=[&](double X,double Y,double Z){return A+T*X+N*Y+FVector(0.,0.,Z-A.Z);};
            auto Quad=[&](int Id,FVector Q0,FVector Q1,FVector Q2,FVector Q3){
                auto& R=Panels[Id];const int H=R.P.Num();
                const FVector Axis=(Q1-Q0).GetSafeNormal(),Normal=((Q3-Q0)^Axis).GetSafeNormal();
                if(Normal.IsNearlyZero())return;
                const FVector Across=Normal^Axis;
                for(const FVector& Corner:{Q0,Q1,Q2,Q3}){
                    R.P.Add(Corner);R.N.Add(Normal);R.T.Emplace(Axis,false);
                    R.UV.Emplace(.01*(Corner|Axis),.01*(Corner|Across));
                }
                R.I.Append({H,H+1,H+2,H,H+2,H+3});++Total;
            };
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
                    Quad(3,P(1,1.4,A0-26),P(Len-1,1.4,B0-26),P(Len-1,1.4,B0+Band),P(1,1.4,A0+Band));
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
                        Strip(5,11,U-5,U+5,Floor-11,Eaves-39);
                        Quad(5,P(U-5,11,Eaves-39),P(U+5,11,Eaves-39),P(U+5,29,Eaves-5),P(U-5,29,Eaves-5));
                        for(double L0=Floor+71.;L0<Eaves-56.;L0+=276.)Strip(6,13,U-7,U+7,L0,L0+5.5);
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
                    Quad(Mat,P(L,1,H),P(R,1,H),P(R,Y,H),P(L,Y,H));
                    Quad(Mat,P(L,Y,H-Thick),P(R,Y,H-Thick),P(R,1,H-Thick),P(L,1,H-Thick));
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
                    if(Rich){
                        Quad(1,P(L-11,16,Lo-10),P(L,4,Lo),P(L,4,Hi),P(L-11,16,Hi+12));
                        Quad(1,P(R,4,Lo),P(R+11,16,Lo-10),P(R+11,16,Hi+12),P(R,4,Hi));
                        Quad(1,P(L,4,Hi),P(R,4,Hi),P(R+11,16,Hi+12),P(L-11,16,Hi+12));
                        Quad(1,P(L-11,16,Lo-10),P(R+11,16,Lo-10),P(R,4,Lo),P(L,4,Lo));
                        Strip(1,16,L-15,R+15,Hi+12,Hi+20);
                        Strip(1,21,L-14,R+14,Lo-18,Lo-10);
                    }else Strip(1,2,L-8,R+8,Lo-9,Hi+10);
                    const int Glazing=(I*71+Style*31+F*13)%9<3?4:0;
                    Strip(Door?(Rich && Style%4==0?7:2):Glazing,4,L,R,Lo,Hi);
                    Strip(1,7,C-2.5,C+2.5,Lo,Hi);
                    Strip(1,8,L,R,Hi-51,Hi-45);
                    if(Door)Strip(0,9,L+5,R-5,Hi-44,Hi-5);
                    else if(Shop && Hi-GroundZ>245.){
                        const int Cloth=Style%2?2:1;
                        Quad(Cloth,P(L-9,101,Hi-18),P(R+9,101,Hi-18),P(R+9,17,Hi+16),P(L-9,17,Hi+16));
                        Quad(Cloth,P(L-9,17,Hi+14),P(R+9,17,Hi+14),P(R+9,101,Hi-20),P(L-9,101,Hi-20));
                        Strip(2,101,L-9,R+9,Hi-31,Hi-18);
                    }else if(Style%3 && Pitch>242.){
                        for(double S:{-1.,1.}){
                            const double M=C+S*(H+36);
                            Strip(Rich && Style%7==0?7:Style%5==1?3:2,9,M-21,M+21,Lo,Hi);
                            if(Rich)Strip(1,10,M-20,M+20,Lo+23,Lo+26);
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
                        }else if(!Shop){
                            for(double S:{-1.,1.}){
                                const double Edge=C+S*(H-2.);
                                const double H0=Lo-FMath::Min(Lo-GroundZ-3.,32.+(I*19+F*11+Style)%31);
                                if(H0<Lo-20.)Quad(3,P(Edge-1,.98,H0),P(Edge+1,.98,H0+4),P(Edge+4,.98,Lo-9),P(Edge-6,.98,Lo-9));
                                if(Style%3 && Pitch>242.){
                                    const double M=C+S*(H+36);
                                    for(double Z1:{Lo+11.,Hi-14.})Strip(5,12,M-21,M+21,Z1,Z1+3.5);
                                    if(F<3 && (Style+I)%2==0)for(int J0=1;J0<=6;++J0){
                                        const double L0=Lo+26.+(Hi-Lo-48.)*J0/7.; Strip(6,11,M-16,M+16,L0,L0+2.1);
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
        if(!Total)return;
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
        const TCHAR* Names[]={TEXT("Shop"),TEXT("Lime"),TEXT("Pine"),TEXT("Grey"),TEXT("DeepGlass"),TEXT("Bronze"),TEXT("Grey"),TEXT("Oak")};
        static_assert(UE_ARRAY_COUNT(Names)==UE_ARRAY_COUNT(Panels));
        for(int I=0;I<int(UE_ARRAY_COUNT(Names));++I)
        {
            auto& R=Panels[I]; if(!R.P.Num()) continue;
            const FString Path=FString::Printf(TEXT("/Game/Seekerland/Materials/M_Bern%s_V3.M_Bern%s_V3"),Names[I],Names[I]);
            UMaterialInterface* Mat=nullptr;
            if(I==6 || I==7)Mat=LoadObject<UMaterialInterface>(nullptr,I==6?TEXT("/Game/MetalMat/Materials/MI_MetallMat_Inst8.MI_MetallMat_Inst8"):
                TEXT("/Game/MeshRift_CW_MaterialPackSample/Materials/Instances/MI_Chiselled_Smooth_Damaged.MI_Chiselled_Smooth_Damaged"),nullptr,LOAD_NoWarn | LOAD_Quiet);
            if(!Usable(Mat))Mat=LoadObject<UMaterialInterface>(nullptr,*Path);
            if(!Mat) continue;
            Trim->CreateMeshSection(I,R.P,R.I,R.N,R.UV,{},{},{},{},R.T,false);
            Trim->SetMaterial(I,Mat);
            R=FPanel{};
        }
        Trim->RegisterComponent();
    }
    bool Index()
    {
        FMemoryReader R(Bytes);
        R.Seek(4);
        int32 Count=0; R << Count;
        if(Count!=16 && Count!=128 && Count!=576) return false;
        for(int32 I=0;I<Count;++I)
        {
            auto& C=Cells.AddDefaulted_GetRef();
            C.Offset=R.Tell();
            int32 X=0,Y=0; R<<X<<Y;
            C.Centre=FVector(X+6300.,Y+6300.,0.);
            C.bCore=FMath::Abs(C.Centre.X)<25200. && FMath::Abs(C.Centre.Y)<25200.;
            // Retain the supporting survey shells of the clock tower, parliament and fountain.
            // Keep their normal facade pass active, unlike the manually modelled centre.
            C.bLandmark=(X==-37800 && Y==-25200) || (X==-63000 && (Y==-12600 || Y==0));
            for(int32 S=0;S<3;++S)
            {
                int32 N=0,M=0; R<<N<<M;
                if(R.IsError() || N<0 || M<0 || M%3 || N>500000 || (S==0 && !N) || R.TotalSize()-R.Tell()<32LL*N+4LL*M) return false;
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
    inline static const FVector SpitalLine[]={{-81200,-13720,0},{-74000,-15644,0},{-64000,-17992,0}};
    inline static const FVector MarktLine[]={{-56000,-17328,0},{-50000,-15997,0},{-46000,-15310,0},{-40000,-14944,0},{-36000,-15026,0}};
    inline static const FVector KramLine[]={{-26000,-15635,0},{-20000,-15391,0},{-4000,-15440,0},{0,-15634,0},{8000,-16675,0},{12000,-17346,0},{20000,-19743,0},{26000,-22100,0},{28000,-22735,0}};
    inline static const FVector Alley1[]={{-80000,-28340,0},{-70000,-26582,0},{-65000,-24954,0}};
    inline static const FVector Alley2[]={{-55000,-27980,0},{-47500,-25996,0},{-42500,-25129,0},{-40000,-24662,0}};
    inline static const FVector Alley3[]={{-80000,-8652,0},{-75000,-8991,0},{-65000,-8938,0}};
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
        {7400,44341,0},{11500,46555,0},{16000,48985,0}};
    inline static const FVector HelvetiaAchse[]={
        {-12406,33646,0},{-11605,38100,0},{-10634,43500,0},{-9620,49200,0},{-8560,55000,0}};
    inline static const FVector WabTram[]={
        {-29250,180740,0},{-28150,182370,0},{-26700,183720,0},{-24700,184990,0},{-21100,187090,0},
        {-17400,189060,0},{-14500,190600,0},{-11500,191950,0},{-9570,193100,0},{-5750,196540,0}};
    inline static const FVector WabKirch[]={
        {-32250,187960,0},{-27800,190830,0},{-20900,195310,0},{-14350,200050,0}};
    inline static const FVector WabDorf[]={
        {-28150,182370,0},{-32250,187960,0},{-34100,192500,0},{-36300,197800,0}};
    inline static const FVector WabPath[]={
        {-20400,205200,0},{-19100,205200,0},{-18180,205290,0},{-17365,204900,0},{-16800,204150,0}};
    inline static const FVector WabWald[]={
        {-16800,204150,0},{-14350,200050,0},{-13382,198047,0},{-10200,193970,0},{-9570,193100,0}};
    inline static const FVector MarziliUfer[]={
        {-50885,38892,0},{-50980,39600,0},{-51195,41600,0},{-51265,42800,0},{-51525,43900,0},
        {-51740,45100,0},{-51810,46110,0}};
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
    inline static const FVector Bundesgasse[]={
        {-110880,8898,0},{-109300,8720,0},{-108000,8340,0},{-105000,7445,0},{-102000,6580,0},
        {-99500,5830,0},{-97500,5325,0},{-95000,4840,0},{-91800,4090,0},{-88200,3210,0},
        {-85500,2420,0},{-84300,1960,0},{-82800,1595,0},{-81000,1340,0},{-78000,665,0},
        {-73700,-381,0},{-69100,-1518,0},{-65500,-2390,0},{-62700,-3070,0},{-61240,-3430,0}};
    inline static const FVector EichUfer[]={
        {3000,155400,0},{4100,155030,0},{6200,154500,0},{9000,153700,0},{11700,152650,0},
        {15300,151200,0},{18300,148670,0},{21100,146610,0},{23600,145480,0},{25200,144540,0},
        {26900,143760,0},{30000,142850,0},{33400,140450,0},{36000,138900,0},{39500,136800,0},
        {42100,135650,0},{45000,134840,0},{47800,134510,0}};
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
    inline static const FVector CasinoTram[]={
        {-32950,-15100,0},{-32950,-12400,0},{-32950,-11500,0},{-32891,-10712,0},{-32766,-10035,0},
        {-32576,-9449,0},{-32324,-8937,0},{-32011,-8478,0},{-31640,-8054,0},{-31166,-7464,0},
        {-30771,-6813,0},{-30436,-6122,0},{-30142,-5412,0},{-29870,-4704,0},{-29600,-4020,0},
        {-29365,-3478,0},{-29094,-3030,0},{-28790,-2656,0},{-28465,-2307,0},{-28155,-1985,0},
        {-27880,-1675,0},{-27620,-1396,0},{-27385,-1115,0},{-27156,-854,0},{-26952,-594,0},
        {-26699,-369,0},{-26440,-150,0},{-26229,21,0},{-26121,171,0},{-26082,323,0}};
    inline static const FVector Belp[]={
        {-137462,7673,0},{-137780,7679,0},{-138095,7732,0},{-138398,7829,0},{-138684,7969,0},
        {-138947,8149,0},{-139181,8365,0},{-139381,8612,0},{-139544,8886,0},{-140651,11101,0},
        {-142480,15324,0},{-146160,24084,0},{-148413,29645,0},{-149170,31497,0},{-151432,37054,0},
        {-155242,46301,0},{-158088,53240,0},{-158596,54653,0},{-158725,55247,0},{-158770,55767,0},
        {-158739,56210,0},{-158680,56664,0},{-158565,57120,0}};
    struct FDistrictRoad {
        TConstArrayView<FVector> Route;
        int Mode;
        double Outer;
        FBox2D Extent{ForceInit};
        FDistrictRoad(TConstArrayView<FVector> Points,int Kind,double Width):Route(Points),Mode(Kind),Outer(Width){
            for(const auto& Point:Points)Extent+=FVector2D(Point.X,Point.Y);
        }
        bool Near(double X,double Y,double Extra=0.) const {
            const double D=Outer+Extra;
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
            case 17:return 470.;
            case 18:case 19:return 300.;
            case 21:return 275.;
            case 25:return 440.;
            case 26:return 370.;
            case 28:return 365.;
            case 29:return 455.;
            case 30:return 260.;
            default:return Outer;
            }
        }
    };
    static TConstArrayView<FDistrictRoad> DistrictRoads(){
        static const FDistrictRoad Roads[]={
            {Belp,28,530},
            {CasinoTram,33,490},
            {NydeggGasse,12,650},
            {NydeggStalden,13,300},
            {Matte,14,275},
            {ThunAchse,15,810},
            {HelvetiaAchse,16,680},
            {WabTram,17,740},
            {WabKirch,18,450},
            {WabDorf,19,450},
            {WabPath,20,120},
            {WabWald,21,395},
            {MarziliUfer,22,108},
            {SchanzenLine,23,544},
            {HochschulLine,24,275},
            {Effinger,25,800},
            {Bundesgasse,26,770},
            {EichUfer,22,108},
            {EichZugang,24,95},
            {TierparkUfer,27,150},
            {EigerTram,28,660},
            {EigerWest,29,620},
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
    static bool PaintCell(int32 X,int32 Y){
        if(X>=-113400 && X<=25200 && Y>=-37800 && Y<=0)return true;
        for(const auto& Road:DistrictRoads())if(Road.Near(X+6300.,Y+6300.,6790.))return true;
        return false;
    }
    void PlatformLines(UProceduralMeshComponent* Mesh,const TArray<FVector>& P,const TArray<int32>& Tris,int32 X,int32 Y)
    {
        struct FInk { TArray<FVector> Points; TArray<int32> Triangles; } Marks[10];
        auto Segment=[&](FVector Start,FVector End,int Mode,double Entry=0.,double Exit=0.,const FDistrictRoad* Road=nullptr){
            const double Border=Mode==0?14000.:1450.;
            if(FMath::Min(Start.X,End.X)>X+12600.+Border || FMath::Max(Start.X,End.X)<X-Border ||
               FMath::Min(Start.Y,End.Y)>Y+12600.+Border || FMath::Max(Start.Y,End.Y)<Y-Border) return;
            const double Len=FVector::Dist2D(Start,End);
            const FVector BasePoint(Start.X-X,Start.Y-Y,0),Dir=(End-Start).GetSafeNormal2D(),Across(-Dir.Y,Dir.X,0);
            auto Site=[&](FVector Q){Q-=BasePoint;return FVector(FVector::DotProduct(Q,Dir),FVector::DotProduct(Q,Across),Q.Z);};
            for(int32 J=0;J<Tris.Num();J+=3){
                const FVector A=Site(P[Tris[J]]),B=Site(P[Tris[J+1]]),C=Site(P[Tris[J+2]]);
                const double L=FMath::Min3(A.X,B.X,C.X),R=FMath::Max3(A.X,B.X,C.X),Lo=FMath::Min3(A.Y,B.Y,C.Y),Hi=FMath::Max3(A.Y,B.Y,C.Y);
                if(!Mode && (Hi<300 || Lo>12900 || L>8100 || R< -3300)) continue;
                if(Mode && (R< -520 || L>Len+520 || Hi< -1380 || Lo>1380)) continue;
                if(Road && (R< -120. || L>Len+120. || Hi< -Road->Outer-8. || Lo>Road->Outer+8.))continue;
            auto Paint=[&](int Ink,double MinX,double MaxX,double MinY,double MaxY,double Slope=0.){
                const bool Joined=Mode==1 || Mode==2 || Mode>=4;
                const double Pad=Road?120.:Joined?490.:0.;
                if(R<MinX-Pad || L>MaxX+Pad || Hi+Slope*(Slope<0.?L:R)<MinY || Lo+Slope*(Slope<0.?R:L)>MaxY) return;
                TArray<FVector,TInlineAllocator<10>> Polygon={A,B,C},Clipped;
                auto Cut=[&](int Axis,double Limit,double Sign){
                    if(Polygon.Num()<3) return;
                    Clipped.Reset();
                    // Interpolate the two cuts. Applying the full road mitre to grating bars
                    // stretches their far ends by up to a metre in tight bends.
                    const double Skew=Joined && Axis==0?FMath::Lerp(-Entry,Exit,FMath::Clamp(Limit/Len,0.,1.)):0.;
                    auto D=[&](FVector Q){return Sign*((Axis==0?Q.X+Q.Y*Skew:Q.Y+Slope*Q.X)-Limit);};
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
                const double Levels[]={2.9,1.7,2.65,.78,1.05,1.55,1.10,1.70,.98,1.21};
                // Side streets pass underneath the continuous tram surface at a junction.
                const double Bias=Mode==32?-.31:(Mode==28 && Start.Y<9000.)?.32:Mode==31?.45:Mode==15 || Mode==17 || Mode==25 || Mode==28 || Mode==33?.64:Mode==18?.27:Mode==20 || Mode==22?-.26:Mode==13?.34:0.;
                for(const auto& Q:Polygon) Batch.Points.Add(BasePoint+Dir*Q.X+Across*Q.Y+FVector(0,0,Q.Z+Levels[Ink]+Bias));
                for(int32 K=2;K<Polygon.Num();++K) Batch.Triangles.Append({Base,Base+K-1,Base+K});
            };
            if(Road){
                const double W=Road->Carriage(Start.X);
                const bool Stop=Mode==15 && Start.X==-18537.;
                const bool Rails=Mode==15 || Mode==17 || Mode==25 || Mode==28 || Mode==33;
                const bool Foot=Mode==20 || Mode==22 || Mode==24 || Mode==27;
                if(Foot){
                    Paint(Mode==27?3:9,0,Len,-W,W);
                    for(double Sign:{-1.,1.})Paint(6,0,Len,Sign*W-7.,Sign*W+7.);
                    continue;
                }
                Paint(Mode<=13?6:3,0,Len,-W,W);
                if(Rails){
                    const double Offset=(Mode==25 || (Mode==28 && Start.Y<9000.))?200.:(Mode==15 || Mode==28 || Mode==33)?170.:195.;
                    for(double D:{-Offset,Offset})for(double S:{-50.,50.}){
                        const double T=D+S;
                        const double Taper=Mode==28 && Start.X==-139544.?(D>0.?30.:-30.)/Len:0.;
                        Paint(7,0,Len,T-8,T+8,Taper);
                        Paint(2,0,Len,T-3,T+3,Taper);
                    }
                }
                if(Mode==15 && Start.X==0.)for(double T:{-410.,-310.,-50.,50.,310.,410.})Paint(0,95.,495.,T-24.,T+24.);
                if(Mode==25 && (Start.X==-127800. || Start.X==-133000.)){
                    const double U=Start.X==-127800.?1600.:3541.;
                    for(double T:{-378.,-285.,-67.,67.,285.,378.})Paint(0,U-173.,U+173.,T-22.,T+22.);
                }
                if(Mode==31){Paint(5,0,Len,W-15.,W-4.);continue;}
                if(Mode==30 && Start.X==-50800.)for(int Stripe=-3;Stripe<=3;++Stripe)Paint(0,690.,990.,Stripe*69.-16.,Stripe*69.+16.);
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
                for(double Sign:{-1.,1.}){
                    const double Outward=Mode==15?(Stop?(Sign>0.?810.:590.):Start.X< -18537.?660.:790.):Mode==13?W:Road->Outer;
                    // Leave the pavement open at the three side streets.
                    double Begin=0.,EndU=Len;
                    if(Mode==25 && Sign<0. && End.X==-138900.)EndU-=535.;
                    if(Mode==25 && Sign<0. && Start.X==-138900.)Begin=880.;
                    if(Mode==28 && Start.Y<(Sign<0.?7969.:8612.))continue;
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
                    if(Outward>W)Paint(8,Begin,EndU,Sign<0.?-Outward:W,Sign<0.?-W:Outward);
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
                const double Width=Mode==4?800.:Mode==5?550.:Mode==6?660.:Mode==7?375.:Mode==8?355.:Mode==9?300.:275.;
                Paint(6,0,Len,-Width,Width);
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
                    // Narrow Stadtbach channel with two kerbs and transverse grate bars.
                    Paint(1,0,Len,-23.,23.);
                    for(double D:{-27.,27.})Paint(5,0,Len,D-4,D+4);
                    if(Lo<24. && Hi> -24.){
                        const double StartBar=FMath::Max(0.,FMath::FloorToDouble((L-20.)/24.)*24.);
                        for(double K=StartBar;K<R+20. && K<Len-3.;K+=24.)Paint(2,K,K+3.,-23.,23.);
                    }
                }
                continue;
            }
            if(Mode==1){
                Paint(3,0,Len,-470,470);
                for(double D:{-200.,200.})for(double S:{-50.,50.}){
                    const double T=D+S;
                    Paint(7,0,Len,T-8,T+8);
                    Paint(2,0,Len,T-3,T+3);
                }
                for(double D:{-395.,395.})Paint(5,0,Len,D-5,D+5);
                continue;
            }
            if(Mode==2){
                Paint(3,0,Len,-544,544);
                for(double D:{-513.,513.})Paint(5,0,Len,D-6,D+6);
                for(double U=0;U<Len;U+=485.)Paint(5,U,FMath::Min(U+182.,Len),-5,5);
                continue;
            }
            if(Mode==3){
                Paint(4,-494,Len+262,-737,737);
                for(double D:{-745.,745.}){
                    Paint(5,-494,Len+262,D-9,D+9);
                    Paint(3,-494,Len+262,D<0?-1240:757,D<0?-757:1240);
                }
                for(double U=720.;U<Len;U+=920.)Paint(5,U,U+12,-731,731);
                continue;
            }
            if(Lo<3200 && Hi>1400) for(int K=0;K<15;++K) Paint(0,2200.,3700.,1460.+100.*K,1510.+100.*K);
            if(Lo<12800 && Hi>8700){
                for(double Line:{10478.,11638.}){
                    Paint(0,800.,5260.,Line-5,Line+5,.0859652);
                    for(double D:{-20.,-26.,-32.}) Paint(2,800.,5260.,Line+D,Line+D+3,.0859652);
                }
            }
            if(Hi>9550 && Lo<12350) for(double Line:{10600.,11000.}) for(double D:{-50.,50.}){
                const double H=Line+258.+D;
                Paint(7,-3220.,8000.,H-8,H+8,.0859652);
                Paint(2,-3220.,8000.,H-3,H+3,.0859652);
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
            Corridor(SpitalLine,4);Corridor(MarktLine,5);Corridor(KramLine,6);
            Corridor(Alley1,7);Corridor(Alley2,7);Corridor(Alley3,7);Corridor(Alley4,7);
            Segment(FVector(4205,-22671,0),FVector(4955,-16758,0),32);
            Corridor(Alley5,8);Corridor(Alley6,9);Corridor(Alley7,10);
            Corridor(TramRoute,1); Corridor(RoadRoute,2);
            for(const auto& Road:DistrictRoads())if(Road.Near(X+6300.,Y+6300.,6790.))Corridor(Road.Route,Road.Mode,&Road);
            Segment(FVector(-107215,-7715,0),FVector(-107035,-5925,0),11);
            Segment(FVector(-105700,-3800,0),FVector(-108500,6700,0),3);
        }
        for(int32 Id=0;Id<int(UE_ARRAY_COUNT(Marks));++Id){
            auto& Layer=Marks[Id]; if(Layer.Points.IsEmpty())continue;
            auto* TemplateMat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
            if(!TemplateMat) continue;
            auto* Colour=UMaterialInstanceDynamic::Create(TemplateMat,Mesh);
            const FLinearColor Tone=Id==3?FLinearColor(.099f,.094f,.089f):Id==4?FLinearColor(.34f,.267f,.174f):Id==5?FLinearColor(.64f,.603f,.506f):Id==0?FLinearColor(.88,.47,.033):Id==1?FLinearColor(.027,.03,.035):FLinearColor(.39,.41,.43);
            Colour->SetVectorParameterValue(TEXT("DiffuseColor"),Tone); Colour->SetVectorParameterValue(TEXT("Color"),Tone);
            Colour->SetScalarParameterValue(TEXT("Roughness"),Id==2?.26f:.7f); Colour->SetScalarParameterValue(TEXT("Metallic"),Id==2?.78f:0.f);
            TArray<FVector> N;N.Init(FVector::UpVector,Layer.Points.Num());
            const int Section=Id==7?28:Id==8?29:Id==9?30:Id==6?21:Id<3?8+Id:14+Id;
            TArray<FVector2D> Mapping; Mapping.Reserve(Layer.Points.Num());
            if(Id==3 || Id>=6){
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
                const double Unit=Id==3?1./625.:Id==8?1./260.:.01;
                for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)*Unit,(Q.Y+Y)*Unit);
                Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,{},{},{},{},Frames,false);
                const TCHAR* Finish=Id==3?TEXT("/Game/UnrealDrive_CitySample/Materials/MI_Asphalt/MI_Asphalt_Raw.MI_Asphalt_Raw"):
                    Id==8?TEXT("/Game/CitySampleBuildings/Material/MI/Concrete/MI_Bldg_Concrete_Dirty.MI_Bldg_Concrete_Dirty"):
                    Id==9?TEXT("/Game/Seekerland/Materials/M_BernLime_V3.M_BernLime_V3"):
                    Id==7?TEXT("/Game/Seekerland/Materials/M_BernBronze_V3.M_BernBronze_V3"):
                    TEXT("/Game/Seekerland/Materials/M_BernSetts_V3.M_BernSetts_V3");
                auto* Paving=LoadObject<UMaterialInterface>(nullptr,Finish,nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(!Usable(Paving) && Id==8)Paving=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernGrey_V3.M_BernGrey_V3"),nullptr,LOAD_NoWarn);
                if(Usable(Paving))Mesh->SetMaterial(Section,Paving);
                else Mesh->SetMaterial(Section,Colour);
                continue;
            }
            for(const auto& Q:Layer.Points)Mapping.Emplace((Q.X+X)/325.,(Q.Y+Y)/325.);
            Mesh->CreateMeshSection(Section,Layer.Points,Layer.Triangles,N,Mapping,{},{},{},{},{},false);
            Mesh->SetMaterial(Section,Colour);
        }
    }
    bool Load(FCell& C)
    {
        if(C.Owner.IsValid()) return true;
        UWorld* World=WeakWorld.Get();
        if(!World) return false;
        FMemoryReader R(Bytes); R.Seek(C.Offset);
        auto Abort=[&C](){ if(C.Owner.IsValid()) C.Owner->Destroy(); C.Owner.Reset(); return false; };
        int32 X = 0, Y = 0;
        R << X << Y;
        if (R.IsError()) return Abort();
        AActor* Actor = World->SpawnActor<AActor>();
        if (!Actor) return Abort();
        C.Owner=Actor;
        auto* Mesh = NewObject<UProceduralMeshComponent>(Actor);
        Actor->SetRootComponent(Mesh);
        Actor->AddInstanceComponent(Mesh);
        Mesh->SetRelativeLocation(FVector(X,Y,0));
        // A streamed tile stays fixed. Replicate positions in world coordinates:
        // each process builds its own terrain with independent component IDs.
        Mesh->SetMobility(EComponentMobility::Static);
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));
        Mesh->bUseComplexAsSimpleCollision = true;
        Mesh->bUseAsyncCooking = false;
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
            TArray<int32> Indices;
            TArray<FProcMeshTangent> Tangents;
            P.Reserve(N);
            Normals.Reserve(N);
            UV.Reserve(N);
            Tangents.Reserve(N);
            for (int32 I = 0; I < N; ++I)
            {
                float V[8];
                R.Serialize(V,sizeof(V));
                for (float A : V) if (!FMath::IsFinite(A)) return Abort();
                P.Emplace(V[0],V[1],V[2]);
                if(S==2 && X>=-100800 && X<=-88200 && Y>=-37800 && Y<=-25200){
                    const double U=.971014*(X+V[0]+92110.)-.239022*(Y+V[1]+21346.);
                    const double D=.239022*(X+V[0]+92110.)+.971014*(Y+V[1]+21346.);
                    if((U>330. && U<5510. && D> -6740. && D< -6700. && V[2]>=3704. && V[2]<=3721.) ||
                       (U>2200. && U<3760. && D> -9610. && D< -8100. && FMath::Abs(V[2]-3705.)<1.))P.Last().Z+=250.;
                }
                Normals.Emplace(V[3],V[4],V[5]);
                if(S==0){
                    const double East=X+V[0], South=Y+V[1];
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
                    // The open excavation point cloud protruded into the public pavement east of Schanzenstrasse.
                    if(East>=-108600. && East<=-103200. && South>=-12600. && South<=-9000. && P.Last().Z<4080.){
                        P.Last().Z=4207.-.018*(South+9000.)-.008*(East+103200.);
                        Normals.Last()=FVector::UpVector;
                    }
                    // Remove isolated survey spikes under the two monument plinths before building collision and road strips.
                    // Remove the single raised sample cutting the downhill cycle lane.
                    if(East==-116400. && South==-30000. && P.Last().Z>5500.) {P.Last().Z=5418.;Normals.Last()=FVector::UpVector;}
                    if(East==-105600. && South==-3600.) {P.Last().Z=4140.;Normals.Last()=FVector::UpVector;}
                    if(East==-105600. && South==-4200.) {P.Last().Z=4156.;Normals.Last()=FVector::UpVector;}
                    if(East==-108600. && South==6600.) {P.Last().Z=3852.;Normals.Last()=FVector::UpVector;}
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
                    Canopy.Emplace(FMath::Max(Shade,Bank),0.);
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
            for (int32 Index : Indices) if (!P.IsValidIndex(Index)) return Abort();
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
                    using FPoly=TArray<FVector,TInlineAllocator<10>>;
                    FPoly Poly={P[T[0]],P[T[1]],P[T[2]]};
                    auto KeepPart=[&](const FPoly& Fragment){
                        if(Fragment.Num()<3)return;
                        const int32 First=P.Num();
                        const FVector2D Shade=Canopy[T[0]];
                        for(const FVector& Q:Fragment){
                            P.Add(Q);Normals.Add(FVector::UpVector);Tangents.Emplace(FVector::ForwardVector,false);
                            UV.Emplace((X+Q.X)*.01,(Y+Q.Y)*.01);Canopy.Add(Shade);
                        }
                        for(int32 K=2;K<Fragment.Num();++K){
                            if(FVector::CrossProduct(Fragment[K-1]-Fragment[0],Fragment[K]-Fragment[0]).SizeSquared()>.0001)
                                Kept.Append({First,First+K-1,First+K});
                        }
                    };
                    for(int Edge=0;Edge<4 && Poly.Num()>=3;++Edge){
                        auto Distance=[&](FVector Q){
                            const FVector L=Station(Q);
                            const double Cross=L.Y-Well->Lower-(2550.-L.X)*(Well->Upper-Well->Lower)/730.;
                            return Edge==0?L.X-1820.:Edge==1?2550.-L.X:Edge==2?Cross+150.:150.-Cross;
                        };
                        FPoly In,Outside;FVector Last=Poly.Last();double From=Distance(Last);
                        for(const auto& Q:Poly){
                            const double To=Distance(Q);
                            if((From>=0.)!=(To>=0.)){
                                const FVector Split=Last+(Q-Last)*(From/(From-To));
                                In.Add(Split);Outside.Add(Split);
                            }
                            (To>=0.?In:Outside).Add(Q);Last=Q;From=To;
                        }
                        KeepPart(Outside);Poly=MoveTemp(In);
                    }
                }
                Indices=MoveTemp(Kept);
            }
            if(S==0 && X>=-50400 && X<=-25200 && Y>=0 && Y<=12600 && FApp::CanEverRender()) Riverside(Mesh,P,Indices,X,Y);
            if(S==0 && FApp::CanEverRender() && PaintCell(X,Y))PlatformLines(Mesh,P,Indices,X,Y);
            if(S==0 && X>=-113400 && X<=-37800 && Y>=-50400 && Y<=0 && FApp::CanEverRender()){
                // Reuse every surveyed vertex. The road skin never offsets or doubles the collision mesh.

                TArray<int32> Square,Other;
                for(int32 J=0;J<Indices.Num();J+=3){
                    const FVector Q=(P[Indices[J]]+P[Indices[J+1]]+P[Indices[J+2]])/3.+FVector(X,Y,0);
                    const double A=Q.X+92110.,B=Q.Y+21346.,U=.971014*A-.239022*B,V=.239022*A+.971014*B;
                    const bool Rail=(U>-310 && U<6140 && V>-1090 && V<7550) ||
                        (U>40 && U<5590 && V>=7550 && V<13550) ||
                        (U>-3200 && U<8000 && FMath::Abs(V+.0859652*U-11058.)<475);
                    const bool Federal=Q.X>-60720 && Q.X<-54480 && Q.Y<-2130 && Q.Y>-9080;
                    ((Rail||Federal)?Square:Other).Append(Indices.GetData()+J,3);
                }
                if(!Square.IsEmpty()) if(auto* Finish=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernSetts_V3.M_BernSetts_V3"))){
                    Mesh->CreateMeshSection(7,P,Square,Normals,UV,Canopy,{},{},{},Tangents,true);
                    Mesh->SetMaterial(7,Finish);
                    Indices=MoveTemp(Other);
                }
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
                        Mesh->CreateMeshSection(6,P,Special,Normals,UV,Canopy,{},{},{},Tangents,true);
                        if(FApp::CanEverRender()){
                            if(auto* RoofGlass=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/AdvancedGlassPack/Materials/01_Clean/M_Glass_CleanMaster.M_Glass_CleanMaster"),nullptr,LOAD_NoWarn)){
                                auto* Clean=UMaterialInstanceDynamic::Create(RoofGlass,Mesh);
                                Clean->SetScalarParameterValue(TEXT("ReflectionBoost"),.55f);
                                Mesh->SetMaterial(6,Clean);
                                // Thin ceramic frit on the soffit, rendered from both sides without duplicating collision.
                                if(auto* Film=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent"))){
                                    auto* Blue=UMaterialInstanceDynamic::Create(Film,Mesh);
                                    Blue->SetVectorParameterValue(TEXT("TintColorAndOpacity"),FLinearColor(.22f,.46f,.57f,.26f));
                                    Blue->SetScalarParameterValue(TEXT("OpacityFromTexture"),0.f);
                                    TArray<int32> Under=Special;
                                    for(int32 F=0;F<Under.Num();F+=3)Swap(Under[F+1],Under[F+2]);
                                    TArray<FVector> Inner=P;
                                    for(auto& Point:Inner)Point.Z-=1.65;
                                    Mesh->CreateMeshSection(20,Inner,Under,Normals,UV,Canopy,{},{},{},Tangents,false);
                                    Mesh->SetMaterial(20,Blue);
                                }
                                UE_LOG(LogTemp,Display,TEXT("SL_CANOPY_GLASS translucent=1 pack=AdvancedGlass"));
                            }else if(auto* Pane=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent"))){
                                auto* Tint=UMaterialInstanceDynamic::Create(Pane,Mesh);
                                Tint->SetScalarParameterValue(TEXT("OpacityFromTexture"),0.f);
                                Tint->SetVectorParameterValue(TEXT("TintColorAndOpacity"),FLinearColor(.21f,.37f,.42f,.19f));
                                Mesh->SetMaterial(6,Tint);
                                UE_LOG(LogTemp,Display,TEXT("SL_CANOPY_GLASS translucent=1"));
                            }else Mesh->SetMeshSectionVisible(6,false);
                        }
                    }
                }
                if(Caps)UE_LOG(LogTemp,Display,TEXT("SL_ATRIUM roof_triangles=%d"),Caps);
                if(Caps || !Special.IsEmpty())Indices=MoveTemp(Keep);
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
                    Mesh->CreateMeshSection(24,P,Skin,Normals,UV,Canopy,{},{},{},Tangents,true);
                    Mesh->SetMaterial(24,Finish);Indices=MoveTemp(Remaining);
                }
            }
            if(S==1 && FApp::CanEverRender() && !Indices.IsEmpty()){
                // Fit one fall line to each connected roof, excluding custom glass and metal.
                // The survey stores independent corners. Weight the plane by triangle area.
                const int Num=Indices.Num()/3;
                TArray<int32> Parent;Parent.SetNumUninitialized(Num);
                TArray<FVector> Sum;Sum.Init(FVector::ZeroVector,Num);
                TMap<FIntVector,int32> Shared;Shared.Reserve(Num*2);
                auto Root=[&](int I){while(Parent[I]!=I){Parent[I]=Parent[Parent[I]];I=Parent[I];}return I;};
                for(int I=0;I<Num;++I){
                    Parent[I]=I;
                    const int32* F=Indices.GetData()+3*I;
                    const FVector N0=Normals[F[0]];
                    if(N0.Z<.12)continue;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[F[J]]+P[F[(J+1)%3]];
                        const FIntVector Key(FMath::RoundToInt32(Q.X),FMath::RoundToInt32(Q.Y),FMath::RoundToInt32(Q.Z));
                        const int Other=Shared.FindOrAdd(Key,I);
                        if(Other!=I && (N0|Normals[Indices[3*Other]])>.996)Parent[Root(I)]=Root(Other);
                    }
                }
                for(int I=0;I<Num;++I){
                    const int32* F=Indices.GetData()+3*I;
                    Sum[Root(I)]+=(P[F[2]]-P[F[0]])^(P[F[1]]-P[F[0]]);
                }
                auto* Flat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernGrey_V3.M_BernGrey_V3"),nullptr,LOAD_NoWarn);
                TArray<int32> Tile,Deck;Tile.Reserve(Indices.Num());
                TArray<FVector> FlatPoints,FlatNormals;
                TArray<FVector2D> FlatUV;
                TArray<FProcMeshTangent> FlatFrames;
                for(int I=0;I<Num;++I){
                    const int32* F=Indices.GetData()+3*I;
                    const FVector Axis=Sum[Root(I)].GetSafeNormal();
                    if(Flat && Axis.Z>.992){
                        for(int J=0;J<3;++J){
                            const int Vertex=F[J];
                            Deck.Add(FlatPoints.Add(P[Vertex]));FlatNormals.Add(Normals[Vertex]);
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
                    Mesh->CreateMeshSection(31,FlatPoints,Deck,FlatNormals,FlatUV,{},{},{},{},FlatFrames,true);
                    Mesh->SetMaterial(31,Flat);Indices=MoveTemp(Tile);
                    if(Indices.IsEmpty())continue;
                }
            }
            Mesh->CreateMeshSection(S,P,Indices,Normals,UV,Canopy,{},{},{},Tangents,true);
            if (Materials[S].IsValid()) Mesh->SetMaterial(S,Materials[S].Get());
        }
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->RegisterComponent();
        if(!C.bCore && World->GetNetMode()!=NM_DedicatedServer) Facades(Mesh,FVector(X,Y,0));
        return true;
    }
    bool Focus(const FVector& P, bool Boot=false)
    {
        int32 Loaded=0;
        for(auto& C:Cells)
        {
            // The core persists. On travel, build collision only for the near ring first.
            if(!C.bCore && !C.bLandmark && FVector::DistSquared2D(P,C.Centre)>FMath::Square(Boot?47000.:16800.)) continue;
            if(!Load(C)) return false;
            if(Boot && !C.Planted && FVector::DistSquared2D(P,C.Centre)<FMath::Square(15800.)) PlantCell(C);
            ++Loaded;
        }
        UE_LOG(LogTemp,Display,TEXT("SL_REGION cells=%d near=%d x=%.0f y=%.0f"),Cells.Num(),Loaded,P.X,P.Y);
        return true;
    }
    void Stream()
    {
        UWorld* W=WeakWorld.Get(); if(!W) return;
        TArray<FVector,TInlineAllocator<4>> Players;
        for(auto It=W->GetPlayerControllerIterator();It;++It)
            if(auto* PC=It->Get(); PC && PC->GetPawn()) Players.Add(PC->GetPawn()->GetActorLocation());
        if(Players.IsEmpty()) return;
        FCell* Next=nullptr; FCell* Grove=nullptr;
        double Best=FMath::Square(59600.), Near=FMath::Square(31400.);
        bool Dropped=false;
        for(auto& C:Cells)
        {
            double D=1.e18;
            for(const auto& P:Players) D=FMath::Min(D,FVector::DistSquared2D(P,C.Centre));
            if(C.Owner.IsValid() && !C.Planted && D<Near){Grove=&C;Near=D;}
            if(C.bCore || C.bLandmark) continue;
            if(!C.Owner.IsValid()){ if(D<Best){Next=&C; Best=D;} }
            else if(D>FMath::Square(75000.) && !Dropped)
            { C.Owner->Destroy(); C.Owner.Reset(); C.Planted=false; Dropped=true; }
        }
        // Give preceding frames time to release stale physics bodies after teleport.
        if(!Next && !Grove)return;
        const bool Trees=Grove && (!Next || Best>=FMath::Square(22600.));
        FCell& Work=Trees?*Grove:*Next;
#if !UE_BUILD_SHIPPING
        const double Before=FPlatformTime::Seconds();
#endif
        if(Trees)PlantCell(Work); else Load(Work);
#if !UE_BUILD_SHIPPING
        const double Ms=(FPlatformTime::Seconds()-Before)*1000.;
        if(Ms>4.) UE_LOG(LogTemp,Display,TEXT("SL_CELL kind=%s x=%.0f y=%.0f ms=%.2f"),Trees?TEXT("canopy"):TEXT("district"),Work.Centre.X,Work.Centre.Y,Ms);
#endif
    }
};
#if WITH_EDITOR
// In multi-PIE, host and guest share the module but never a grid or cell owners.
inline TMap<TWeakObjectPtr<UWorld>,TWeakPtr<FGrid>> EditorGrids;
#endif
inline TWeakPtr<FGrid> Active;
inline bool Focus(UWorld* W,const FVector& P)
{
    auto G=Active.Pin();
#if WITH_EDITOR
    if(auto* Entry=EditorGrids.Find(TWeakObjectPtr<UWorld>(W))) G=Entry->Pin();
#endif
    return G && G->WeakWorld.Get()==W && G->Focus(P);
}
}

inline bool BuildBern(UWorld* World, UMaterialInterface* Terrain = nullptr,
                      UMaterialInterface* Roof = nullptr, UMaterialInterface* Wall = nullptr)
{
    if(!World) return false;
    auto Grid=MakeShared<SLRegion::FGrid>();
    Grid->WeakWorld=World;
    Grid->Materials[0]=Terrain; Grid->Materials[1]=Roof; Grid->Materials[2]=Wall;
    const FString Folder=FPaths::ProjectContentDir()/TEXT("Geo/Bern");
    const bool Regional=FPaths::FileExists(Folder/TEXT("region.bin"));
    if(Regional) Grid->ReadCanopy(Folder);
    const FString Path=Folder/(Regional?TEXT("region.bin"):TEXT("preview.bin"));
    auto& Bytes=Grid->Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*Path) || Bytes.Num()<8 || FMemory::Memcmp(Bytes.GetData(),"SL01",4) || !Grid->Index()) return false;
    if(!Grid->Focus(FVector(2500,-10000,0),true))
    {
        for(auto& C:Grid->Cells) if(C.Owner.IsValid()) C.Owner->Destroy();
        return false;
    }
    if(Regional)
    {
        SLRegion::Active=Grid;
#if WITH_EDITOR
        for(auto It=SLRegion::EditorGrids.CreateIterator();It;++It) if(!It.Key().IsValid() || !It.Value().IsValid()) It.RemoveCurrent();
        SLRegion::EditorGrids.Add(TWeakObjectPtr<UWorld>(World),TWeakPtr<SLRegion::FGrid>(Grid));
#endif
        FTimerHandle Timer;
        World->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateLambda([Grid](){ Grid->Stream(); }),.055f,FTimerManagerTimerParameters{true,true,1.5f});
    }
    return true;
}
