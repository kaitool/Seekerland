#pragma once
// Bern lane study. Positions in cm relative to LV95 (2601001,1199499), LN02 500m.
// Frontage anchors from the local swisstopo survey. Architectural details are interpretive.
#include "CoreMinimal.h"
#include "Algo/BinarySearch.h"
#include "ProceduralMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/BoxComponent.h"
#include "Components/TimelineComponent.h"
#include "Curves/CurveFloat.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "EngineUtils.h"
#include "Components/PointLightComponent.h"
#include "Engine/Scene.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/GameStateBase.h"
#include "TimerManager.h"
#include "SeekerAtmosphere.h"
#include "SLFab.h"
#include "BernPreview.h"
namespace SLLanes{
bool KerbVehicle(AActor* Host,FVector Point,FRotator Face,int Coat,UStaticMesh* Model);
void ObserveTraffic(AActor* Unit,double X,double Y,double Z);
double ParkedAhead(UWorld*,const FVector&,const FVector&,double,double,double);
}

namespace SLBernStreet
{
using V = FVector;
enum EFinish : int32
{
    Stone, Cap, Slate, Bronze, Pine, Oxblood, Chalk, Glass, DeepGlass, Oak, Brass,
    Vermilion, Canvas, Recess, Honey, Lead, Myrtle, Thyme, Lime, Grey, Ridge, Hill, Haze, Linen, Amber, Copper, CopperShade, RailBlue, RailShade, Alloy, Masonry, ClearPane, SbbBlue, Terracotta, TrafficYellow, WornWood, Forged, Zinc, Asphalt, Concrete, GreenCedar, RedCedar, ShopPane, LitShade, LitRoom, PaintedPlaster, WornPlaster, PaleStone, Louvres, BridgeSteel, RedMetal, FactoryGlass, Lamella, GraniteBase, WarmAshlar, Graphite, PowderSteel, WalnutSeat, CutStone, AgedLime, KilnRed, OchreBrick, PolishedSill, ConcourseGranite, HonedLimestone, SageMetal, TrackGravel, BasinWater, Count
};
struct FBatch
{
    TArray<V> P, N;
    TArray<FVector2D> UV;
    TArray<FProcMeshTangent> T;
    // Only wall materials allocate vertex colour storage.
    TArray<FColor> Paint;
    TArray<int32> I;
};

// One local frame per actual wall. +X follows the frontage and +Y faces pedestrians.
struct FBuilder
{
    FBatch Parts[Count];
    AActor* Host = nullptr;
    // Scoped to one world build. Components own the MIDs after the builder goes away.
    struct FPalette {
        TWeakObjectPtr<UMaterialInterface> Swatches[Count];
        TWeakObjectPtr<UMaterialInstanceDynamic> Bedroom,LivingRoom,SchuetzenmatteWet,PoolFinish;
    };
    FPalette* Palette=nullptr;
    bool bStationFinishes=false;
    int32 LocalFloor=INDEX_NONE;
#include "SLReitschule.inl"
#include "SLQuartiere.inl"
#include "SLReitProps.inl"
#include "SLFranzoesische.inl"
#include "SLLanggasse.inl"
#include "SLOstblick.inl"
#include "SLKaWeDe.inl"
#include "SLWerdt.inl"
#include "SLEigerNord.inl"
#include "SLWaldbrunnen.inl"
#include "SLQuartierPark.inl"
#include "SLNationalbibliothek.inl"
#include "SLFlora.inl"
#include "SLWeihergasse.inl"
#include "SLEigerPassage.inl"
#include "SLSulgenbach.inl"
#include "SLPeleMele.inl"
#include "SLDampfNord.inl"
#include "SLGleisKnoten.inl"
#include "SLBuchhandlung.inl"
#include "SLInselExit.inl"
#include "SLHaslerMarkt.inl"
#include "SLTramMuseum.inl"
#include "SLMatteGasse.inl"
#include "SLPassageLokal.inl"
#include "SLSuedOrtskern.inl"
#include "SLKornhausFoyer.inl"
#include "SLKinoRex.inl"
#include "SLGymKirchenfeld.inl"
#include "SLBrunngasse.inl"
#include "SLMatteTurnhalle.inl"
#include "SLFalkenplatz.inl"
#include "SLSchanzentreppe.inl"
#include "SLSpital34.inl"
#include "SLMatteSchule.inl"
#include "SLSitemWest.inl"
#include "SLKraftwerkMatte.inl"
#include "SLSchifflaube.inl"
#include "SLTychGelaender.inl"
#include "SLLandoltBlock.inl"
#include "SLKloesterli.inl"
#include "SLBundesarchiv.inl"
#include "SLZaehringer.inl"
#include "SLKaffeehalle.inl"
#include "SLBellevue.inl"
#include "SLCafeWander.inl"
#include "SLDreifaltigkeit.inl"
#include "SLLaeuferbrunnen.inl"
#include "SLMarktgasse.inl"
#include "SLEigerpark.inl"
#include "SLGenerationentor.inl"
#include "SLKunstmuseum.inl"
#include "SLBahnhoefli.inl"
#include "SLWildhainLink.inl"
#include "SLGrandPalais.inl"
#include "SLKocherWeiher.inl"
#include "SLRasterhof.inl"
#include "SLHeitereFahne.inl"
#include "SLKocherLaube.inl"
#include "SLWabernBLS.inl"
#include "SLWabernHaus.inl"
#include "SLWeissenstein.inl"
#include "SLCampingEichholz.inl"
#include "SLAltenbergsteg.inl"
#include "SLRestaurantKirchenfeld.inl"
#include "SLGurtenbahn.inl"
#include "SLSueder.inl"
#include "SLRyfflihof.inl"
#include "SLWildhain.inl"
#include "SLGelateria.inl"
#include "SLTierparkhaus.inl"
#include "SLPetrus.inl"
#include "SLGasSkate.inl"
#include "SLGaswerk.inl"
#include "SLVillaStucki.inl"
#include "SLSchulhausKirchenfeld.inl"
#include "SLAltbau.inl"
#include "SLBrunnhof.inl"
#include "SLMonbijouDetail.inl"
#include "SLNydeggKirche.inl"
#include "SLProgr.inl"
#include "SLSandrain.inl"
#include "SLWallAge.inl"
    void Share(const FBuilder& Base){Host=Base.Host;Palette=Base.Palette;}
    V Origin = V::ZeroVector, Along = V::ForwardVector, Out = V::RightVector;
    double Span = 0.;
    int32 Arches = 0, Windows = 0;
    void Frame(V A,V B)
    {
        Origin=A;
        Span=V::Dist2D(A,B);
        Along=(B-A).GetSafeNormal2D();
        Out=V(-Along.Y,Along.X,0);
    }
    V Axis(V Q) const { return Along*Q.X + Out*Q.Y + V::UpVector*Q.Z; }
    V At(V Q) const { return Origin+Axis(Q); }

    void Face(int32 Id,V A,V B,V C,V D,V Side)
    {
        V Normal=V::CrossProduct(C-A,B-A).GetSafeNormal();
        if (Normal.IsNearlyZero()) return;
        if (V::DotProduct(Normal,Side)<0.) { Swap(B,D); Normal=-Normal; }
        const V Abs=Normal.GetAbs();
        const bool Flat=Abs.Z>.72;
        const V U=Flat || Abs.Y>=Abs.X ? V::ForwardVector : V::RightVector;
        const V W=Flat ? V::RightVector : -V::UpVector;
        V Tangent=V::CrossProduct(W,Normal).GetSafeNormal();
        if (V::DotProduct(Tangent,U)<0.) Tangent=-Tangent;
        const bool Flip=V::DotProduct(V::CrossProduct(Normal,Tangent),W)<0.;
        FBatch& K=Parts[Id];
        const int32 Base=K.P.Num();
        for (const V& Q : {A,B,C,D})
        {
            K.P.Add(At(Q)); K.N.Add(Axis(Normal));
            if(Id==PaintedPlaster || Id==WornPlaster || Id==AgedLime)K.Paint.Emplace(0,255,255,255);
            K.T.Emplace(Axis(Tangent),Flip);
            const double Unit=Id==LocalFloor?.01:Id==Asphalt?1./625.:Id==Concrete?1./260.:Id==GraniteBase || Id==WarmAshlar?1./210.:Id==KilnRed || Id==OchreBrick?1./200.:Id==ConcourseGranite || Id==HonedLimestone?1./184.:Id==PolishedSill?1./135.:Id==WalnutSeat?1./155.:Id==CutStone || Id==AgedLime?1./215.:Id==SageMetal?1./315.:Id==PowderSteel?1./110.:Id==Lamella?1./240.:Id==PaintedPlaster || Id==WornPlaster?1./200.:.01;
            K.UV.Emplace(Unit*V::DotProduct(Q,U),Unit*V::DotProduct(Q,W));
        }
        K.I.Append({Base,Base+1,Base+2,Base,Base+2,Base+3});
    }
    void PlasterSkin(int32 Id,double L,double R,double Y,double Base,double Top,double Toe){
        // MF_VertexPaint_Dirt samples R. A continuous wash line avoids seams at panel boundaries.
        if(!FApp::CanEverRender() || Top<=Base || R<=L)return;
        auto& K=Parts[Id];
        const int Steps=FMath::Max(1,FMath::CeilToInt32((R-L)/134.));
        auto Strip=[&](double Z,double H){
            if(H<=Z)return;
            for(int I=0;I<Steps;++I){
                const double A=FMath::Lerp(L,R,double(I)/Steps),B=FMath::Lerp(L,R,(I+1.)/Steps);
                const int Start=K.P.Num();
                Face(Id,V(A,Y,Z),V(B,Y,Z),V(B,Y,H),V(A,Y,H),V::RightVector);
                for(int J=Start;J<K.P.Num();++J){
                    const V& Q=K.P[J];
                    const double Weight=.79+.15*FMath::Sin(.023*Q.X+.031*Q.Y)+.06*FMath::Cos(.0075*Q.Y-.006*Q.X);
                    const double Dirt=1.-FMath::SmoothStep(Toe+8.,Toe+128.,Q.Z-Origin.Z);
                    K.Paint[J].R=uint8(FMath::RoundToInt32(Weight*Dirt*(Id==WornPlaster?154.:117.)));
                }
            }
        };
        const double A=FMath::Clamp(Toe+8.,Base,Top),B=FMath::Clamp(Toe+74.,A,Top),C=FMath::Clamp(Toe+128.,B,Top);
        Strip(Base,A);Strip(A,B);Strip(B,C);Strip(C,Top);
    }
    void Box(int32 Id,double L,double R,double Back,double Front,double Base,double Top)
    {
        const V A(L,Back,Base), B(R,Back,Base), C(R,Front,Base), D(L,Front,Base), H(0,0,Top-Base);
        if(Id==PaintedPlaster || Id==WornPlaster)PlasterSkin(Id,L,R,Front,Base,Top,Base+32.);
        else Face(Id,D,C,C+H,D+H,V::RightVector);
        Face(Id,A,B,B+H,A+H,-V::RightVector);
        Face(Id,A,D,D+H,A+H,-V::ForwardVector); Face(Id,B,C,C+H,B+H,V::ForwardVector);
        Face(Id,A+H,B+H,C+H,D+H,V::UpVector); Face(Id,A,B,C,D,-V::UpVector);
    }
    void Rod(int32 Id,V A,V B,double Radius,int32 Sides=8)
    {
        V Dir=(B-A).GetSafeNormal(), U,W;
        if(Dir.IsNearlyZero() || Radius<=0. || Sides<3)return;
        Dir.FindBestAxisVectors(U,W);
        // A rolled tube shares the same radial normal at each seam. Keep the
        // four-vertex layout used by CommitBands, and hard end caps and angles.
        if(Sides>=5 && Id!=PaintedPlaster && Id!=WornPlaster && Id!=AgedLime){
            W=Dir^U;
            auto& Batch=Parts[Id];
            const V Tangent=Axis(Dir);
            const double Unit=Id==PowderSteel?1./110.:Id==WalnutSeat?1./155.:Id==Lamella?1./240.:.01;
            const double Length=V::Dist(A,B)*Unit,Step=2.*UE_DOUBLE_PI/Sides;
            V Prev=U;
            for(int32 J=1;J<=Sides;++J){
                const V Next=J==Sides?U:FMath::Cos(Step*J)*U+FMath::Sin(Step*J)*W;
                const int32 Start=Batch.P.Num();
                auto Edge=[&](V Q,V Radial,double L,int32 I){
                    Batch.P.Add(At(Q+Radius*Radial));Batch.N.Add(Axis(Radial));
                    Batch.UV.Emplace(L,Unit*Radius*Step*I);
                    Batch.T.Emplace(Tangent,true);
                };
                Edge(A,Prev,0.,J-1);Edge(B,Prev,Length,J-1);
                Edge(B,Next,Length,J);Edge(A,Next,0.,J);
                Batch.I.Append({Start,Start+1,Start+2,Start,Start+2,Start+3});
                if(Sides>=14)Face(Id,B+Radius*Prev,B+Radius*Next,
                    B+Radius*.0001*Next,B+Radius*.0001*Prev,Dir);
                Prev=Next;
            }
            return;
        }
        auto Ring=[&](int32 J){double T=2.*PI*J/Sides;return Radius*(FMath::Cos(T)*U+FMath::Sin(T)*W);};
        for (int32 J=0;J<Sides;++J)
        {
            const V D=Ring(J),E=Ring(J+1);
            Face(Id,A+D,A+E,B+E,B+D,D+E);
            if(Sides>=14) Face(Id,B+D,B+E,B+E*.0001,B+D*.0001,Dir);
        }
    }
    // Front and soffit of a segmented stone arch. Only the actual opening is empty.
    void Arch(double X,double Y,double Spring,double Radius,double Rise,double Depth,double Top,bool Gothic=false)
    {
        ++Arches;
        const int32 Steps=Gothic?24:18;
        auto Curve=[&](double T,double Rim)
        {
            const double A=(T-.5)*PI;
            const double Z=Gothic ? (1.-FMath::Abs(2.*T-1.)) : FMath::Cos(A);
            const double DX=Gothic ? (2.*T-1.)*(1.+Z*.44) : FMath::Sin(A);
            return V(X+(Radius+Rim)*DX,Y,Spring+(Rise+Rim)*Z);
        };
        const V In(0,-Depth,0), Ahead(0,7,0);
        for (int32 J=0;J<Steps;++J)
        {
            const double U=double(J)/Steps, W=double(J+1)/Steps;
            V A=Curve(U,0), B=Curve(W,0), C(B.X,Y,Top), D(A.X,Y,Top);
            Face(Stone,A,B,C,D,V::RightVector);
            Face(Stone,A+In,B+In,C+In,D+In,-V::RightVector);
            Face(Stone,A,B,B+In,A+In,-V::UpVector);
            const double T=Gothic ? 13. : ((J==8 || J==9)?28.:21.);
            V P=Curve(U+.0015,0)+Ahead, Q=Curve(W-.0015,0)+Ahead;
            V R=Curve(W-.0015,T)+Ahead, S=Curve(U+.0015,T)+Ahead;
            Face(Cap,P,Q,R,S,V::RightVector);
            Face(Cap,P,Q,Q-Ahead,P-Ahead,-V::UpVector);
            Face(Cap,S,R,R-Ahead,S-Ahead,V::UpVector);
        }
    }
    double Grade(double X,double Y) const
    {
        FHitResult Hit;
        const V Q=At(V(X,Y,0));
        if(Host->GetWorld()->LineTraceSingleByChannel(Hit,Q+V(0,0,96),Q-V(0,0,108),ECC_Visibility))
            return Hit.ImpactPoint.Z-Origin.Z;
        return 0.;
    }
    // Seasonal sill boxes: individual folded leaves on trailing stems and irregular blooms.
    void Herbs(double X,double Y,double Z,double W,int32 Seed)
    {
        Box(Oak,X-W,X+W,Y-12,Y+11,Z,Z+17);
        Box(Bronze,X-W-1,X+W+1,Y-13,Y+12,Z+14,Z+18);
        FRandomStream R(8847+Seed);
        for(int32 I=0;I<62;++I)
        {
            const double T=R.FRandRange(-1,1);
            const V Base(X+W*T,Y+R.FRandRange(-5,9),Z+18.);
            const V D(R.FRandRange(-14,14),R.FRandRange(-9,18),R.FRandRange(5,27));
            const V End=Base+D;
            const V Side(4.,1.,0.);
            const V Mid=Base+D*.55+V(0,0,4);
            const int32 Leaf=I%3 ? Myrtle:Thyme;
            for(double S : {-1.,1.}) Face(Leaf,Base,Mid+Side,End,Mid-Side,V(0,S,S));
            if (I%4==1)
            {
                const int32 Flower=Seed%3 ? Vermilion:Canvas;
                for(int32 J=0;J<4;++J)
                {
                    double A=J*PI*.5;
                    V E(4.*FMath::Cos(A),1.,4.*FMath::Sin(A)),F(-E.Z*.55,1.,E.X*.55);
                    Face(Flower,End,End+E*.5+F,End+E,End+E*.5-F,V::RightVector);
                }
            }
        }
    }
    void Canopy(double X,double W,int32 Cloth)
    {
        const double L=X-W*.5;
        for (int32 I=0;I<17;++I)
        {
            const double A=L+W*I/17.,B=L+W*(I+1)/17.;
            const int32 Paint=I%2?Canvas:Cloth;
            V H(A,237,374),K(B,237,374),P(A,383,286),Q(B,383,286);
            Face(Paint,H,K,Q,P,V::UpVector);
            Face(Paint,H,K,Q,P,-V::UpVector);
            Face(Paint,P,Q,Q-V(0,0,20),P-V(0,0,20),V::RightVector);
            Face(Paint,P,Q,Q-V(0,0,20),P-V(0,0,20),-V::RightVector);
        }
        Rod(Bronze,V(L,381,284),V(L+W,381,284),2.5);
        for(double S : {L+4,L+W-4}) Rod(Bronze,V(S,218,249),V(S,382,284),2.3);
    }
    void Terrace(double X,double Y)
    {
        const double G=Grade(X,Y);
        // A low octagonal stone plinth and a pedestal, with a round rim on a wooden tabletop.
        Rod(Lead,V(X,Y,G-5),V(X,Y,G+4),24,12);
        Rod(Bronze,V(X,Y,G+4),V(X,Y,G+72),4.7);
        for(int32 I=0;I<20;++I)
        {
            auto Edge=[&](int32 J){double A=J*PI*.1;return V(X+35*FMath::Cos(A),Y+35*FMath::Sin(A),G+75);};
            V A=Edge(I),B=Edge(I+1),C(X,Y,G+75);
            Face(Oak,A,B,C+(B-C)*.004,C+(A-C)*.004,V::UpVector);
            Face(Brass,A,B,B-V(0,0,4),A-V(0,0,4),A-C);
        }
        // Chairs are angled across the optical axis so the silhouette reads from the lane.
        for(double S : {-1.,1.})
        {
            const double K=X+S*57;
            double H=Grade(K,Y);
            for(double U : {-17.,17.}) for(double V0 : {-17.,17.})
                Rod(Bronze,V(K+U*1.14,Y+V0*1.14,Grade(K+U*1.14,Y+V0*1.14)-1.),V(K+U,Y+V0,H+45),1.65,6);
            for(int32 I=-2;I<=2;++I) Box(Oak,K-20,K+20,Y+I*8-3.5,Y+I*8+3.5,H+43,H+46);
            for(double U : {-18.,18.}) Rod(Bronze,V(K+S*17,Y+U,H+44),V(K+S*24,Y+U,H+87),1.8);
            for(double Z : {68.,80.}) Box(Oak,K+S*22-2,K+S*22+2,Y-20,Y+20,H+Z-4,H+Z+4);
        }
        Box(Canvas,X+5,X+14,Y-8,Y+1,G+75,G+84);
        Box(Chalk,X+4,X+15,Y-9,Y+2,G+83,G+84);
    }
    void Cycle(double X,double Y,int32 Enamel,double FixedZ=-1.e8,double AxleRise=0.)
    {
        const double G=FixedZ>-1.e7?FixedZ:Grade(X,Y);
        const double Delta=FixedZ>-1.e7?AxleRise:Grade(X+108,Y)-G;
        // Anchor the playable wheelbase on the same two contact patches.
        const FRotator Face(FMath::RadiansToDegrees(FMath::Atan2(Delta,108.)),Along.Rotation().Yaw,0);
        if(SLLanes::KerbVehicle(Host,At(V(X+46.,Y,G+Delta*46./108.)),Face,Enamel,nullptr))return;
        auto P=[&](double U,double H,double D=0.) {return V(X+U,Y+D-H*.095,G+H+U*Delta/108.);};
        auto Tube=[&](double A,double B,double C,double D,double Radius,int32 Finish)
        { Rod(Finish,P(A,B),P(C,D),Radius,7); };
        for(double Axle:{0.,108.})
        {
            for(int32 I=0;I<32;++I)
            {
                auto Rim=[&](int32 J,double R){double A=PI*J/16.;return P(Axle+R*FMath::Cos(A),34+R*FMath::Sin(A));};
                Rod(Recess,Rim(I,32.2),Rim(I+1,32.2),2.2,6);
                Rod(Lead,Rim(I,29.8),Rim(I+1,29.8),.87,5);
                if(I%2==0) Rod(Lead,P(Axle,34,(I%4)-1.),Rim(I,30.),.24,4);
            }
            Rod(Bronze,P(Axle,34,-5),P(Axle,34,5),2.2);
        }
        Tube(0,34,43,30,1.55,Enamel); Tube(0,34,31,79,1.23,Enamel);
        Tube(43,30,31,79,1.92,Enamel); Tube(43,30,90,70,2.15,Enamel);
        Tube(31,79,86,84,1.85,Enamel); Tube(108,34,86,84,1.75,Enamel);
        Tube(31,79,28,91,1.3,Lead); Tube(86,84,84,99,1.6,Lead);
        Tube(84,99,94,100,1.7,Lead); Tube(16,93,40,91,3.2,Recess);
        Rod(Lead,P(94,100,-29),P(94,100,29),1.55);
        for(double S:{-1.,1.})
        {
            Rod(Recess,P(94,100,S*18),P(94,100,S*31),2.1);
            Rod(Lead,P(43,30,6*S),P(43+12*S,30+10*S,6*S),1.21);
            Rod(Bronze,P(43+12*S,30+10*S,6*S),P(43+12*S,30+10*S,15*S),2.);
        }
        Rod(Bronze,P(43,30,0),P(31,.5,17),1.1);
        for(double U:{11.,66.}) Rod(Lead,P(U,-8,-12),P(U,82,-12),2.85);
        Rod(Lead,P(11,82,-12),P(66,82,-12),2.85);
    }
    void Block(double X,double Y,double Z,double DX,double DY,double DZ,V Direction=V::ZeroVector)
    {
        auto* S=NewObject<UBoxComponent>(Host);
        Host->AddInstanceComponent(S);
        S->SetupAttachment(Host->GetRootComponent());
        S->SetRelativeLocation(At(V(X,Y,Z))-Host->GetActorLocation());
        S->SetRelativeRotation(Direction.IsNearlyZero()?Along.Rotation():Axis(Direction).Rotation());
        S->SetBoxExtent(V(DX,DY,DZ));
        S->SetGenerateOverlapEvents(false);
        S->SetCollisionProfileName(TEXT("BlockAll"));
        S->SetHiddenInGame(true);
        S->RegisterComponent();
    }
    void Sign(double X,double Y,int32 Style)
    {
        Rod(Bronze,V(X,Y,366),V(X,Y+127,366),2.8);
        Rod(Bronze,V(X,Y,334),V(X,Y+48,366),2.2);
        for(double U:{42.,107.}) Rod(Brass,V(X,Y+U,366),V(X,Y+U,351),1.6);
        Box(Brass,X-4,X+4,Y+26,Y+124,293,352);
        Box(Pine,X-5,X+5,Y+29,Y+121,296,349);
        const V OldOut=Out,OldAlong=Along,OldOrigin=Origin;
        const V C=At(V(X+5.7,Y+75,322));
        Origin=C; Along=-OldOut; Out=OldAlong;
        Letter(Style==10?TEXT("CAFÉ"):TEXT("UHREN"),V::ZeroVector,20.,FColor(247,221,164));
        Origin=OldOrigin; Along=OldAlong; Out=OldOut;
    }
    void Drainage(double Start,double End,double Y)
    {
        // Fit narrow granite bands and iron drain slots to the actual triangles.
        const double W=14.;
        for(double X=Start;X<End;X+=55.)
        {
            const double L=X+.5,R=X+54.5;
            auto Surface=[&](double A,double B){return V(A,B,Grade(A,B)+1.3);};
            const bool Grate=(FMath::RoundToInt32((X-Start)/55.)%15)==2;
            Face(Grate?Recess:Slate,Surface(L,Y-W),Surface(R,Y-W),Surface(R,Y+W),Surface(L,Y+W),V::UpVector);
            if(Grate) for(double U=L;U<R-3;U+=6.)
            {
                const V H(0,0,1);
                Face(Lead,Surface(U,Y-W)+H,Surface(U+3,Y-W)+H,Surface(U+3,Y+W)+H,Surface(U,Y+W)+H,V::UpVector);
            }
        }
    }
    // Fronts visible from the Mosesbrunnen. Keep the measured eave heights and
    // offsets. The north arcade has a continuous inner walk behind the piers.
    void BrunnenLauben(int32 Plot)
    {
        const double Eaves[]={5042,5042,5042,4968,4972,4859,4973,4937,5027,5000};
        const double Overhang[]={116,120,115,181,120,137,133,130,123,137};
        const int32 Counts[]={5,3,3,2,2,2,3,2,3,2};
        const bool Arcade=Plot>=3;
        const int32 N=Counts[Plot];
        const double Bay=Span/N,H=Eaves[Plot]-Origin.Z,F=Arcade?220.:12.;
        const double Soffit=Overhang[Plot]+(Arcade?119.:0.);
        const int32 Wall=Plot==5||Plot==3?Chalk:Plot==1||Plot==6?Lime:Grey;
        const int32 Timber=(Plot==0 || Plot==1 || Plot==7)?Oxblood:Oak;
        // Timber soffit and zinc drip edge. Narrow stone belts between the houses.
        Box(Wall,-1,Span+1,-5,F,Arcade?335.:-55.,H-46.);
        Box(Cap,-2,Span+2,0,F+23,H-65,H-42);
        Box(Oak,-4,Span+4,0,Soffit,H-42,H-22);
        Rod(Lead,V(0,Soffit+5,H-17),V(Span,Soffit+5,H-17),8.,12);
        for(double U=23;U<Span;U+=53.) Box(Cap,U-8,U+8,F-12,Soffit-7,H-68,H-40);
        const double Pipe=Plot%2?21.:Span-20.;
        Rod(Lead,V(Pipe,Soffit,H-20),V(Pipe,F+21,H-98),5.,9);
        Rod(Lead,V(Pipe,F+21,H-98),V(Pipe,F+21,-31),5.,9);
        for(double Z=28;Z<H-110;Z+=179.) Rod(Bronze,V(Pipe,F+21,Z),V(Pipe,F+21,Z+5),6.5,8);
        Box(Grey,0,Span,7,F+26,337,352);
        Box(Cap,0,Span,12,F+15,352,361);
        if(!Arcade)
        {
            Box(Slate,0,Span,11,23,-67,44);
            Box(Grey,0,Span,11,29,44,56);
        }
        for(int I=0;I<N;++I)
        {
            const double X=Bay*(I+.5),W=.5*Bay;
            const double R=W-24.,Y=Arcade?F+3.:F+12.;
            const double G=Grade(X,52);
            if(Arcade)
            {
                Box(Cap,X-W,X+W,-12,11,-88,336);
                Box(Pine,X-W,X+W,10,19,-82,53);
                Arch(X,F,214,R,101,69,338);
                for(double S:{-1.,1.})
                {
                    const double U=X+S*(W-12);
                    Box(Stone,U-12,U+12,F-65,F,-85,338);
                    Box(Grey,U-15,U+15,F-70,F+5,-85,53);
                    Box(Cap,U-17,U+17,F-71,F+8,52,61);
                    Box(Cap,U-14,U+14,F-71,F+5,206,217);
                }
                Box(Chalk,X-W,X+W,3,F,323,336);
            }
            const bool Entrance=Arcade?(I==(Plot%N)):(I==N/2);
            if(Entrance)
            {
                const double Base=G+24.;
                Box(Recess,X-83,X+83,17,22,Base-6,Base+267);
                Box(Timber,X-73,X+73,22,25,Base,Base+208);
                for(double S:{-1.,1.})
                {
                    const double U=X+S*35;
                    for(int J=0;J<3;++J)
                    {
                        const double Z=Base+12+J*65;
                        Box(Oak,U-27,U+27,25,28,Z,Z+54);
                        Box(Bronze,U-24,U+24,28,29,Z+3,Z+51);
                        Box(Timber,U-21,U+21,29,32,Z+6,Z+48);
                    }
                    Rod(Brass,V(X+S*10,37,Base+91),V(X+S*10,37,Base+116),2.1);
                    Box(Cap,X+S*82-8,X+S*82+8,14,36,Base-16,Base+269);
                }
                Box(Glass,X-70,X+70,22,24,Base+214,Base+260);
                for(int K=-2;K<=2;++K) Box(Bronze,X+K*23-2,X+K*23+2,24,28,Base+214,Base+260);
                Box(Cap,X-101,X+101,9,46,Base+265,Base+282);
                Box(Grey,X-110,X+110,8,50,Base+281,Base+287);
                Box(Stone,X-94,X+94,17,80,G-65,G+12);
                Box(Stone,X-89,X+89,17,54,G+11,G+24);
                Box(Brass,X-22,X+22,32,34,Base+149,Base+166);
                if(!Arcade) Glow(V(X,72,295),1350.f,239.f,2630.f);
            }
            else if(Arcade)
            {
                const double T=R-14.;
                Box(Recess,X-T,X+T,15,23,49,264);
                Box(Glass,X-T+7,X+T-7,23,25,57,251);
                for(int K=-2;K<=2;++K) Box(Oak,X+K*T*.46-3,X+K*T*.46+3,25,29,48,254);
                Box(Oak,X-T,X+T,25,31,205,211);
                Box(Cap,X-T-9,X+T+9,17,43,44,55);
            }
            else
            {
                Sash(X,18,85,108,180,3*I,false);
                for(int K=-3;K<=3;++K) Rod(Bronze,V(X+15*K,41,86),V(X+15*K,41,267),1.9,6);
                for(double Z:{126.,215.}) Rod(Bronze,V(X-55,42,Z),V(X+55,42,Z),2.2,6);
            }
            for(int J=0;J<3;++J)
            {
                const double Tier=(H-402.)/3.,Z=413.+J*Tier,T=Tier*(J==2?.57:.72);
                const double Rad=FMath::Min(67.,W*.56);
                const double A=X-Rad,B=X+Rad;
                ++Windows;
                Box(Recess,A-5,B+5,Y-5,Y+4,Z-4,Z+T+8);
                const int32 Variation=(I*11+J*7+Plot*3)%13;
                Box(Variation==0?LitShade:Variation%3==1?DeepGlass:Glass,A,B,Y+4,Y+6,Z,Z+T);
                for(double S:{-1.,1.})
                {
                    const double U=X+S*Rad;
                    Box(Cap,U-6,U+6,Y+2,Y+21,Z-4,Z+T+8);
                    Box(Timber,U-4,U+4,Y+6,Y+15,Z,Z+T);
                }
                Box(Timber,X-3,X+3,Y+6,Y+17,Z,Z+T);
                for(int K=0;K<=4;++K) Box(Timber,A,B,Y+6,Y+13,Z+K*T*.25-1.65,Z+K*T*.25+1.65);
                for(double U:{Z-8.,Z+T+11.})
                {
                    Box(Cap,A-17,B+17,Y-5,Y+29,U-5,U+5);
                    Box(Grey,A-21,B+21,Y-5,Y+36,U+4,U+9);
                    Box(Cap,A-13,B+13,Y+1,Y+24,U-10,U-4);
                }
                if((J==0 && Plot<2 && I!=1) || (Plot==6 && J==1)) Herbs(X,Y+36,Z-6,Rad*.88,601+I*13+Plot);
                if(J==0 && (Plot==1 || Plot==7))
                {
                    for(double Tz:{Z+5,Z+41}) Rod(Bronze,V(A-9,Y+49,Tz),V(B+9,Y+49,Tz),2.2);
                    for(int K=-4;K<=4;++K) Rod(Bronze,V(X+K*16,Y+49,Z+5),V(X+K*16,Y+49,Z+41),1.4,6);
                }
            }
        }
        if(Plot==6 || Plot==5)
        {
            const double C=Bay*(Plot==6?1.5:.5);
            Cycle(C-54.,270.,Plot==6?Pine:Oxblood);
            Block(C,260.,Grade(C,270.)+46.,90.,34.,56.);
        }
        if(Plot==6 || Plot==7) Glow(V(Span*.44,63,279),2650.f,382.f,2790.f);
    }
    void Beyond()
    {
        // Further measured facades get a simpler joinery pass and no arcade projection.
        const V Ends[][2]={
            {{-9732,-7634,3671},{-9810,-8775,3671}},{{-9810,-8775,3670},{-9846,-9482,3670}},
            {{-9846,-9482,3667},{-10435,-9459,3667}},
            {{-5930,-10350,3543},{-5011,-10423,3543}},{{-6767,-10321,3553},{-6167,-10350,3553}},
            {{-7950,-10376,3580},{-7352,-10312,3580}},{{-8910,-10405,3610},{-7993,-10380,3610}},
            {{-9556,-10424,3630},{-8910,-10405,3630}},{{-10433,-10426,3674},{-9556,-10424,3674}},
            {{-10336,-7554,3698},{-10400,-8775,3698}},{{-11365,-7287,3720},{-11483,-8571,3720}},
            {{-12595,-8033,3730},{-12684,-9408,3730}},{{-12870,-10434,3720},{-12947,-11161,3720}},
            {{-11562,-9415,3713},{-12242,-9408,3713}},{{-11064,-9433,3708},{-11562,-9415,3708}},
            {{-13947,-10472,3731},{-13339,-10442,3731}},{{-14521,-10487,3748},{-13947,-10472,3748}},
            {{-15679,-10497,3784},{-14735,-10488,3784}},{{-16684,-10449,3814},{-15835,-10489,3814}},
            {{-17798,-10404,3851},{-17106,-10422,3851}},{{-12684,-9408,3709},{-13124,-9405,3709}},
            {{-13124,-9405,3724},{-13693,-9386,3724}},{{-15667,-9334,3806},{-16272,-9318,3806}},{{-17479,-9222,3867},{-17968,-9195,3867}}};
        for(int32 Plot=0;Plot<int32(UE_ARRAY_COUNT(Ends));++Plot)
        {
            const auto& EndsOfWall=Ends[Plot];
            Frame(EndsOfWall[0],EndsOfWall[1]);
            if(Plot<=8 && Plot!=2){BrunnenLauben(Plot);continue;}
            const int32 N=FMath::Max(2,FMath::RoundToInt32(Span/240.));
            for(int32 I=0;I<N;++I)
            {
                double X=(I+.5)*Span/N;
                for(int32 J=0;J<4;++J)
                {
                    double Z=92.+J*294.;
                    const double H=J==3?127.:169.;
                    Box(Cap,X-60,X+60,0,13,Z-9,Z+H+10);
                    Box((J*7+I*3+N)%9==1 ? LitShade:DeepGlass,X-49,X+49,13,14,Z,Z+H);
                    Box(Chalk,X-3,X+3,14,18,Z,Z+H);
                    Box(Chalk,X-49,X+49,14,18,Z+H*.6,Z+H*.6+5);
                    Box(Cap,X-69,X+69,0,28,Z-12,Z-3);
                }
            }
            Box(Cap,1,Span-1,0,25,310,333);
        }
    }
    void Sash(double X,double Y,double Z,double Width,double Height,int32 Style,bool Shutters)
    {
        ++Windows;
        const double L=X-Width*.5,R=X+Width*.5,H=Z+Height;
        const int32 Paint=Style%3==0?RedCedar:GreenCedar;
        // Dark reveal, dressed jambs, two real steps of joinery and chamfered sill shadow.
        Box(Recess,L-4,R+4,Y-3,Y+2,Z-5,H+5);
        const int32 Occupant=(Style*7+int32(X/71.)+int32(Z/107.))%13;
        const int32 Room=Occupant<2 ? LitShade : Occupant==5 ? LitRoom : (Style%5==1 ? Glass:DeepGlass);
        Box(Room,L,R,Y+2,Y+3,Z,H);
        if(Room==LitShade || Room==LitRoom)
        {
            // Lowered blind and fabric folds, behind the sash bars.
            const double Blind=H-Height*(Room==LitShade?.27:.11);
            Box(Canvas,L,R,Y+3.1,Y+3.6,Blind,H);
            Box(Oak,L,R,Y+3.6,Y+4.5,Blind-2,Blind);
            for(int K=1;K<=6;++K)
            {
                const double U=L+Width*K/7.;
                Box(Chalk,U-.75,U+.75,Y+3,Y+3.5,Z,Blind);
            }
        }
        for (double Side : {-1.,1.})
        {
            const double Edge=X+Side*Width*.5;
            Box(Cap,Edge+Side*6-7,Edge+Side*6+7,Y-3,Y+19,Z-4,H+10);
            Box(Chalk,Edge-3,Edge+3,Y+3,Y+10,Z,H);
            if (!Shutters) continue;
            const double S=Edge+Side*(Width*.23+15);
            const double D=Width*.23;
            Box(Paint,S-D,S+D,Y+1,Y+6,Z,H);
            for (double K : {-1.,1.}) Box(Paint,S+K*(D-2)-2,S+K*(D-2)+2,Y+6,Y+10,Z,H);
            for (double B=Z+8;B<H-4;B+=8)
                Face(Paint,V(S-D+4,Y+11,B-4),V(S+D-4,Y+11,B-4),V(S+D-4,Y+6,B+2),V(S-D+4,Y+6,B+2),V::RightVector);
            for (double B : {Z+7,Z+Height*.5,H-7}) Box(Paint,S-D,S+D,Y+6,Y+12,B-3,B+3);
        }
        Box(Cap,L-18,R+18,Y-7,Y+30,Z-12,Z-2);
        Box(Stone,L-12,R+12,Y-2,Y+18,H,H+14);
        Box(Cap,L-18,R+18,Y-3,Y+24,H+12,H+17);
        Box(Chalk,X-3,X+3,Y+3,Y+12,Z,H);
        for (double B : {Z+2,Z+Height*.36,Z+Height*.7,H-2})
            Box(Chalk,L,R,Y+3,Y+9,B-1.9,B+1.9);
    }
    void EnamelNumber(const TCHAR* Number,V Point,double Bearing){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V SavedOrigin=Origin,SavedAlong=Along,SavedOut=Out;
        const double SavedSpan=Span;
        Frame(Point,Point+FRotator(0,Bearing,0).Vector()*100.);
        Box(Zinc,-12.5,12.5,-2.,.3,-10.3,10.3);
        Box(SbbBlue,-12.1,12.1,.3,.6,-9.9,9.9);
        for(double S:{-1.,1.}){
            const double X=11.1*S,Z=8.9*S;
            Box(Canvas,-11.3,11.3,.6,.82,Z-.2,Z+.2);
            Box(Canvas,X-.2,X+.2,.6,.82,-9.1,9.1);
            Rod(Alloy,V(S*9.7,.6,0),V(S*9.7,1.1,0),.54,6);
        }
        Letter(Number,V(0.,1.,-.1),14.1,FColor(241,243,233));
        Origin=SavedOrigin;Along=SavedAlong;Out=SavedOut;Span=SavedSpan;
    }
    UTextRenderComponent* Letter(const TCHAR* Name,V Q,double Size,FColor Colour)
    {
        if (!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer) return nullptr;
        auto* Label=NewObject<UTextRenderComponent>(Host);
        Host->AddInstanceComponent(Label);
        Label->SetupAttachment(Host->GetRootComponent());
        Label->SetRelativeLocation(At(Q)-Host->GetActorLocation());
        Label->SetRelativeRotation(Out.Rotation());
        Label->SetHorizontalAlignment(EHTA_Center);
        Label->SetVerticalAlignment(EVRTA_TextCenter);
        Label->SetWorldSize(Size);
        Label->SetCullDistance(Size<=18.?float(Size*190.):Size<29.?5700.f:Size<60.?10600.f:23400.f);
        Label->SetTextRenderColor(Colour);
        Label->SetText(FText::FromString(Name));
        Label->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Label->RegisterComponent();
        return Label;
    }
    void Glow(V P,float Power,float Reach,float Kelvin,float Range=2850.f)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer) return;
        // Redirect broad warm practicals towards the floor throughout Bern.
        // Conserve axial candela when concentrating the original sphere
        // into a 61 degree half-cone. Retain small globes and floodlights.
        if(Power>=500.f && Power<=5300.f && Reach>=380.f && Kelvin>=2900.f && Kelvin<=4300.f){
            const V Source=At(P);
            SLFab::Spot(Host,Source,Source-V::UpVector,Power*.25f,Reach,Kelvin,FMath::Min(2650.f,Range));
            return;
        }
        auto* Light=NewObject<UPointLightComponent>(Host);
        Host->AddInstanceComponent(Light);
        Light->SetupAttachment(Host->GetRootComponent());
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetRelativeLocation(At(P)-Host->GetActorLocation());
        Light->SetCastShadows(false);
        Light->SetUseInverseSquaredFalloff(true);
        Light->SetIntensityUnits(ELightUnits::Lumens);
        Light->SetIntensity(Power);
        Light->SetUseTemperature(true);
        Light->SetTemperature(Kelvin);
        Light->SetAttenuationRadius(Reach);
        Light->SetSourceRadius(9.f);
        Light->SetMaxDrawDistance(Range);
        Light->SetMaxDistanceFadeRange(530.f);
        Light->RegisterComponent();
    }
    void Laurel(double X,double Y,int32 Seed)
    {
        const double G=Grade(X,Y);
        Block(X,Y,G+30,28,28,31);
        if(!FApp::CanEverRender()) return;
        const V Base(X,Y,G);
        const int32 Finish=Seed%2?Oak:Pine;
        for(int I=0;I<20;++I)
        {
            const double A=I*UE_PI*.1, B=A+UE_PI*.1;
            const V D(FMath::Cos(A),FMath::Sin(A),0),E(FMath::Cos(B),FMath::Sin(B),0);
            Face(Finish,Base+D*23.,Base+E*23.,Base+E*32.+V(0,0,57),Base+D*32.+V(0,0,57),D);
            for(double H:{8.,50.,57.})
            {
                const double R=24.+H*.16;
                Rod(H==57.?Finish:Bronze,Base+D*R+V(0,0,H),Base+E*R+V(0,0,H),H==57.?2.4:1.3,5);
            }
        }
        Rod(Recess,Base+V(0,0,43),Base+V(0,0,54),31.,20);
        FRandomStream Random(Seed*749+4107);
        const double H=86.+(Seed%4)*20.;
        for(int I=0;I<13;++I)
        {
            const double A=I*2.39996, R=Random.FRandRange(12,38);
            const V D(FMath::Cos(A),FMath::Sin(A),0);
            const V Root=Base+D*Random.FRandRange(2,13)+V(0,0,50);
            const V Tip=Base+D*R+V(0,0,55+H*(1.18-R*.012)+Random.FRandRange(-14,16));
            Rod(Oak,Root,Tip,1.22,5);
            for(int J=0;J<22;++J)
            {
                const double Yaw=A+J*2.39996;
                const V U(FMath::Cos(Yaw),FMath::Sin(Yaw),0), T(-U.Y,U.X,0);
                const V Q=Root+(Tip-Root)*(.25+.75*J/21.);
                const V End=Q+U*Random.FRandRange(9,21)+V(0,0,Random.FRandRange(-3,15));
                const V Mid=(Q+End)*.5+V(0,0,3.5), Half=T*Random.FRandRange(2.1,5.4);
                const int32 Leaf=Random.FRand()>.64f?Thyme:Myrtle;
                Face(Leaf,Q,Mid+Half,End,Mid-Half,V::UpVector);
                Face(Leaf,Q,Mid+Half,End,Mid-Half,-V::UpVector);
            }
        }
    }
    void Display(double X,double W,int32 J,int32 Style)
    {
        const int32 Kind=Style%7;
        const double Spacing=(W-52.)/3.;
        for(int Bay=-1;Bay<=1;++Bay)
        {
            if(!J && !Bay) continue;
            const double U=X+Bay*Spacing;
            const double D=Spacing*.5-8.;
            if(D<25.) continue;
            if(Origin.X>=-9784. && Origin.X<0. && Origin.Y< -14460. && Origin.Y> -16540. && J>0)
                Face(ShopPane,V(U-D,45,65),V(U+D,45,65),V(U+D,45,208),V(U-D,45,208),V::RightVector);
            Box(Oak,U-D,U+D,16,43,44,66);
            Box(Brass,U-D,U+D,40,44,63,66);
            for(double S:{-1.,1.}) Rod(Brass,V(U+D*S,41,66),V(U+D*S,41,210),1.,6);
            Box(Honey,U-D+6,U+D-6,27,32,205,208);
            Box(Bronze,U-D,U+D,18,41,208,213);
            if(Kind==2 || Kind==5)
            {
                Box(Brass,U-D*.77,U+D*.77,17,24,84,184);
                Box(Canvas,U-D*.7,U+D*.7,24,25,88,180);
                Rod(Kind==5?Vermilion:Pine,V(U,25,137),V(U,26,137),D*.47,24);
                Box(Oak,U-D*.54,U+D*.28,26,27,109,118);
                continue;
            }
            for(int Tier=0;Tier<2;++Tier)
            {
                const double H=66.+Tier*61.;
                if(Tier) Box(Oak,U-D,U+D,17,43,H-4,H);
                if(Kind==1)
                {
                    const int Ink[]={Pine,Oxblood,Canvas,Lead,Oak,Chalk}; int N=0;
                    for(double A=U-D+3.;A<U+D-8.;A+=6.7,++N)
                    {
                        const double B=H+24+(N*11+Tier*3)%16;
                        Box(Ink[(N+Tier)%6],A,A+6.3,18,37,H,B);
                        Box(Brass,A+.6,A+5.8,37,37.4,B-8,B-6);
                    }
                }
                else if(Kind==4) Herbs(U,25,H+12,D-3,Style+Bay+Tier);
                else if(Kind==6)
                {
                    Rod(Brass,V(U,18,H+28),V(U,24,H+28),21.,28);
                    Rod(Canvas,V(U,24,H+28),V(U,25,H+28),19.,28);
                    Rod(Bronze,V(U-9,26,H+36),V(U,26,H+28),1.1);
                    Rod(Bronze,V(U,26,H+28),V(U+11,26,H+38),.8);
                }
                else for(int N=-1;N<=1;++N)
                {
                    const double A=U+N*D*.64;
                    const int Id=Kind==3?Chalk:Brass;
                    Rod(Canvas,V(A,30,H),V(A,30,H+2),10.,14);
                    Rod(Id,V(A,30,H+2),V(A,30,H+12),6.8,14);
                    Rod(Kind==3?Recess:Oak,V(A,30,H+12),V(A,30,H+12.5),5.7,14);
                    if(Kind==3) for(int K=-3;K<3;++K)
                    {
                        auto Arm=[&](int I){return V(A+6.+4.5*FMath::Cos(I*.52),30,H+7.+4.*FMath::Sin(I*.52));};
                        Rod(Chalk,Arm(K),Arm(K+1),.82,5);
                    }
                }
                Box(Canvas,U-9,U+9,42,44,H+1,H+8);
                Box(Bronze,U-6,U+4,44,44.4,H+4,H+5);
            }
        }
        if(!J) Glow(V(X+W*.28,83,176),2750.f,234.f,3020.f);
    }
    void Shop(double X,double W,int32 J,int32 Style,bool bEast=false)
    {
        const int32 Paint=Style%3==1?Oak:(Style%3==2?Pine:Oxblood);
        const double L=X-W*.5+18,R=X+W*.5-18;
        const V SavedOrigin=Origin;
        Origin.Z+=Grade(X,19.);
        Box(Stone,L+1,R-1,-4,14,-48,290);
        Box(Paint,L,R,-3,15,-48,291);
        Box(DeepGlass,L+10,R-10,15,17,39,267);
        for (int32 K=0;K<4;++K)
        {
            const double U=FMath::Lerp(L+8,R-8,K/3.);
            Box(Paint,U-4,U+4,15,24,19,275);
        }
        Box(Paint,L,R,15,25,213,221);
        Box(Brass,L+4,R-4,18,26,219,221);
        Box(Paint,L,R,15,29,32,43);
        if (J==0)
        {
            Box(Stone,X-48,X+48,14,25,-24,213);
            Box(Oak,X-49,X+49,18,26,-25,214);
            Box(Glass,X-40,X+40,26,27,81,201);
            for (double S : {-22.,22.}) Box(Oak,X+S-15,X+S+15,26,30,14,71);
            Rod(Brass,V(X+34,32,91),V(X+34,32,131),2.3);
            for (double T : {91.,131.}) Rod(Brass,V(X+34,26,T),V(X+34,32,T),2.3);
        }
        Box(Paint,L-6,R+6,13,32,260,298);
        Box(Brass,L-6,R+6,26,33,262,264);
        Box(Cap,L-11,R+11,0,43,297,305);
        if(bEast){
            const double D=(W-52.)/6.-5.;
            const int32 Seed=FMath::RoundToInt32(FMath::Abs(Origin.X))+17*J;
            if(J>0 && Style!=16 && D>=25. && Seed%4 && FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                // Dress only the centre light. The neighbouring mullions and door stay clear.
                auto Panel=[&](int32 Id,double A,double B,double Y,double Z,double H){
                    Face(Id,V(A,Y,Z),V(B,Y,Z),V(B,Y,H),V(A,Y,H),V::RightVector);
                };
                Panel(Linen,X-D,X+D,18,53,207);
                // Return the existing jambs to the shop glass. Never project into
                // the arcade past the 43 cm stone lintel.
                for(double U:{X-D,X+D})Box(Paint,U-2.,U+2.,22.,42.,54.,210.);
                Box(Paint,X-D+2.,X+D-2.,17.,42.,54.,61.);
                Box(Paint,X-D+2.,X+D-2.,17.,42.,205.,210.);
                const int32 Covers[]={Pine,Honey,Oxblood,DeepGlass,Lime,Oak};
                for(int32 Row=0;Row<2;++Row){
                    const double Z=66.+63.*Row,Pitch=2.*D/5.;
                    Panel(Oak,X-D,X+D,36.,Z-4.,Z);
                    Face(Lamella,V(X-D,18,Z),V(X+D,18,Z),V(X+D,36,Z),V(X-D,36,Z),V::UpVector);
                    for(int32 I=0;I<5;++I){
                        const int32 Key=Seed+7*I+3*Row;
                        const double U=X-D+I*Pitch+1.,Stop=U+Pitch-2.;
                        const double H=Z+27.+Key%18,Depth=33.+(Key%4);
                        Panel(Covers[Key%6],U,Stop,Depth,Z,H);
                        Panel(Brass,U+1,Stop-1,Depth+.35,Z+7,Z+8);
                        Face(Linen,V(U,19,H),V(Stop,19,H),V(Stop,Depth,H),V(U,Depth,H),V::UpVector);
                        const double Edge=I<2?Stop:U;
                        Face(Covers[Key%6],V(Edge,19,Z),V(Edge,Depth,Z),V(Edge,Depth,H),V(Edge,19,H),V(I<2?1.:-1.,0,0));
                    }
                }
                Panel(ShopPane,X-D,X+D,41.5,61,205);
            }
            Origin=SavedOrigin;return;
        }
        const TCHAR* Names[]={TEXT("BÄCKEREI"),TEXT("BÜCHER"),TEXT("ATELIER"),TEXT("CAFÉ"),TEXT("BLUMEN"),TEXT("GALERIE"),TEXT("UHREN")};
        if (!J) Letter(Names[Style%7],V(X,32.8,280),FMath::Min(23.,W*.101),FColor(248,224,178));
        if(FApp::CanEverRender()) Display(X,W,J,Style);
        Origin=SavedOrigin;
    }
    void Lamp(double X,double Y)
    {
        Box(Bronze,X-5,X+5,Y-6,Y+5,265,311);
        Rod(Bronze,V(X,Y,300),V(X,Y+62,300),2.6);
        Rod(Bronze,V(X,Y,270),V(X,Y+45,300),1.8);
        Rod(Bronze,V(X,Y+55,300),V(X,Y+55,273),2.);
        Box(Bronze,X-17,X+17,Y+38,Y+72,271,276);
        Glow(V(X,Y+55,245),1850.f,355.f,2770.f);
        Box(Honey,X-12,X+12,Y+43,Y+67,234,271);
        Box(Bronze,X-14,X+14,Y+41,Y+69,230,235);
        for (double S : {-12.,12.}) for(double R : {-12.,12.})
            Rod(Bronze,V(X+S,Y+55+R,232),V(X+S,Y+55+R,272),1.5,5);
        Rod(Bronze,V(X,Y+55,230),V(X,Y+55,223),3.);
    }
    void Banner(double X,double Y,double Z)
    {
        Rod(Bronze,V(X,Y-3,Z),V(X,Y+154,Z+23),2.6);
        Rod(Brass,V(X,Y+151,Z+23),V(X,Y+159,Z+24),4.1);
        auto Fold=[&](double S,double T)
        {
            const double Wave=FMath::Sin(S*10.+T*2.2)*6.+FMath::Sin(S*16.-T*3.)*3.;
            return V(X+T*(Wave+9.),Y+19+S*127+T*4,Z+2+S*19-T*131);
        };
        // Retain all four cross boundaries in both axes. The shallow vertical
        // folds need fewer strips than the horizontal fabric waves.
        constexpr int UCut[]={0,2,3,5,7,8,10,12,14,16,17,18,20};
        constexpr int VCut[]={0,3,6,8,10,12,15,17,20};
        for(int I=1;I<int(UE_ARRAY_COUNT(UCut));++I)for(int J=1;J<int(UE_ARRAY_COUNT(VCut));++J){
            const int Col=UCut[I-1],Row=VCut[J-1];
            const bool Cross=(Col>=8 && Col<12 && Row>=3 && Row<17) || (Row>=8 && Row<12 && Col>=3 && Col<17);
            const double U=Col*.05,W=Row*.05,A=UCut[I]*.05,B=VCut[J]*.05;
            const V P=Fold(U,W),Q=Fold(A,W),R=Fold(A,B),T=Fold(U,B);
            for(double S:{-1.,1.})Face(Cross?Canvas:Vermilion,P,Q,R,T,V(S,0,0));
        }
    }
    double PlinthRise(int32 J,int32 N) const
    {
        // The survey rises 64 cm across this eastern frontage. Step the visible
        // plinth with the four piers instead of lifting the continuous arcade.
        return Origin.X==20325. && Origin.Y== -18924. && N==3 ? -26.+19.*J : 0.;
    }
    void House(int32 Style,double Eave,int32 N,bool bEast=false)
    {
        const double Y=222., Bay=Span/N, Rail=379.+Style%3*9.;
        // The cantilever is closed at both ends, with a continuous stone ceiling below it.
        Box(Stone,0,Span,-6,Y,Rail,Eave);
        if(Style%3) Box(Style%3==2?Grey:Lime,1,Span-1,Y-.2,Y+1.8,Rail+21,Eave-41);
        Box(Stone,0,Span,0,Y+18,Rail-14,Rail+12);
        Box(Cap,0,Span,Y-8,Y+24,Rail+12,Rail+22);
        Box(Lead,0,Span,-6,Y+46,Eave-5,Eave+4);
        Box(Cap,0,Span,Y-7,Y+33,Eave-29,Eave-6);
        Box(Stone,0,Span,Y-5,Y+16,Eave-42,Eave-28);
        Rod(Lead,V(0,Y+43,Eave),V(Span,Y+43,Eave),7.);
        const double Foot=23.;
        for (int32 J=0;J<=N;++J)
        {
            double X=Bay*J;
            if (!J) X+=4.;
            if (J==N) X-=4.;
            const double L=FMath::Max(0.,X-Foot),R=FMath::Min(Span,X+Foot);
            Box(Stone,L,R,Y-53,Y,-72,226);
            const double Toe=PlinthRise(J,N);
            Box(Slate,L-5,R+5,Y-59,Y+6,-63.,34.+Toe);
            Box(Cap,L-4,R+4,Y-58,Y+5,34.+Toe,42.+Toe);
            Box(Cap,L-7,R+7,Y-60,Y+7,208,224);
            Box(Stone,L,R,Y-53,Y,224,Rail-13);
            if (J==0 && Style%3!=0 && Style!=10 && Style!=9 && Style!=16) Lamp(X+10,Y+3);
            if (J==0 && (Style==10 || Style==6)) Sign(X+11,Y,Style);
            if (J==N) break;
            const double Width=Bay*.5-Foot;
            Arch(Bay*(J+.5),Y,223,Width,FMath::Min(113.,Width*.85),53,Rail-13);
            Shop(Bay*(J+.5),Bay,J,Style,bEast || Style==16);
        }
        const int32 Columns=FMath::Max(2,FMath::RoundToInt32(Span/(Style%2?248.:221.)));
        const double Step=Span/Columns;
        const int32 Levels=Eave>1240 ? 3:2;
        const double Lift=(Eave-41-Rail)/Levels;
        for (int32 F=0;F<Levels;++F)
        {
            const double Base=Rail+Lift*F;
            const double H=F==Levels-1?Lift*.46:Lift*.57;
            if (F>0 && Style%2) Box(Cap,0,Span,Y-3,Y+8,Base-5,Base+3);
            for (int32 I=0;I<Columns;++I)
                Sash((I+.5)*Step,Y,Base+Lift*.25,FMath::Min(111.,Step*.41),H,Style+I*3+F*6,Step>214. && Style%4!=0);
        }
        if(Style%3!=1)
        {
            for(int32 J=0;J<Columns;J+=2)
                Herbs((J+.5)*Step,Y+31,Rail+Lift*.25-3.,48.,Style*7+J);
        }
        if(Style==9 || Style==3 || Style==0) Canopy(Span*.5,Span-39,Style==9?Oxblood:Pine);
        if(Style==9 || Style==3)
        {
            for(int32 J=0;J<N;++J)
            {
                const double A=(J+.47)*Bay;
                Terrace(A,351);
                Block(A,351,Grade(A,351)+39,73,24,36);
            }
        }
        if(Style==10 || Style==8 || Style==4 || Style==2 || Style==6) Laurel(41.,Y+48.,Style);
        const double Pipe=Span-16;
        Rod(Lead,V(Pipe,Y+9,-25),V(Pipe,Y+9,Eave-52),5.8,12);
        Rod(Lead,V(Pipe,Y+9,Eave-52),V(Pipe,Y+43,Eave),5.8,12);
        for(double B=60;B<Eave-50;B+=225.) Rod(Bronze,V(Pipe,Y+9,B),V(Pipe,Y+9,B+5),7.);
        if (Style==2 || Style==6 || Style==11) Banner(27,Y+1,579.);
    }
    void Chapel(double Peak)
    {
        const double X=Span*.5, R=FMath::Min(141.,Span*.3), Bottom=178., Spring=Peak-334., Rise=213.;
        Box(Stone,0,Span,-5,28,-58,85);
        Box(Cap,0,Span,0,38,84,99);
        Box(Cap,0,Span,1,35,Peak-59,Peak-31);
        for(double S:{-1.,1.})
        {
            const double K=X+S*(Span*.5-37);
            Box(Stone,K-35,K+35,-6,74,-76,Peak-45);
            for(double H:{85.,257.,Spring,Peak-86.}) Box(Cap,K-40,K+40,1,83,H-13,H+5);
            const double A=X+S*R;
            Box(Cap,A-12,A+12,-4,35,Bottom,Spring);
        }
        Box(Cap,X-R-25,X+R+25,1,44,Bottom-23,Bottom);
        Box(DeepGlass,X-R,X+R,1,6,Bottom,Spring);
        Arch(X,33.,Spring,R,Rise,30,Peak-60,true);
        // A pointed glazed tympanum behind the stone tracery.
        for(int32 I=-12;I<12;++I)
        {
            auto Apex=[&](double U){double F=1.-FMath::Abs(U);return V(X+R*U*(1.+F*.44),6,Spring+Rise*F);};
            const V A=Apex(I/12.),B=Apex((I+1)/12.);
            Face(Glass,V(A.X,6,Spring-1),V(B.X,6,Spring-1),B,A,V::RightVector);
        }
        for(int32 K=-2;K<=2;++K)
        {
            double A=X+K*R/3.;
            Box(K%2?Cap:Lead,A-3.8,A+3.8,6,26,Bottom,Spring+8);
            Rod(Cap,V(A,18,Spring),V(X+K*R*.18,18,Spring+94.-FMath::Abs(K)*7.),5.);
        }
        for(double H=Bottom+46;H<Spring;H+=52.) Box(Lead,X-R,X+R,6,12,H-1.6,H+1.6);
        for(int32 I=0;I<20;++I)
        {
            auto Rosette=[&](int32 J){double U=PI*J/10.;return V(X+42*FMath::Cos(U),20,Spring+131+42*FMath::Sin(U));};
            Rod(Cap,Rosette(I),Rosette(I+1),5.,6);
            if (I%5==0) Rod(Cap,V(X,20,Spring+131),Rosette(I),3.,6);
        }
    }
    // The piers extend below local grade. Level courses step between neighbouring plots.
    // Interpretive trim on the measured diagonal masonry returns between the tall bays.
    void Returns()
    {
        const V Pier[][2]={
            {{1511,-9188,3410},{1410,-9277,3410}},{{754,-9114,3422},{737,-9314,3422}},
            {{138,-9329,3438},{-5,-9451,3438}},{{-676,-9303,3452},{-777,-9389,3452}},
            {{-1442,-9241,3468},{-1544,-9327,3468}},{{-2212,-9180,3480},{-2312,-9268,3480}},
            {{-2980,-9119,3492},{-3082,-9205,3492}},{{-3976,-9041,3509},{-4077,-9128,3509}}};
        int Index=0;
        for(const auto& Pair : Pier)
        {
            Frame(Pair[0],Pair[1]);
            const double X=Span*.5;
            const double H=Index<2?1118.:834.;
            Box(Slate,2,Span-2,-3,18,-46,51);
            Box(Cap,0,Span,0,22,51,60);
            for(double A : {19.,Span-19.})
            {
                Box(Cap,A-13,A+13,-2,14,60,H);
                Rod(Cap,V(A,14,61),V(A,14,H),7.4,10);
                for(double Z:{65.,243.,H-28.})
                {
                    Box(Cap,A-16,A+16,-3,24,Z,Z+14);
                    Box(Lead,A-16,A+16,-3,25,Z+14,Z+16);
                }
            }
            for(double Z : {269.,H-5.})
            {
                Box(Cap,0,Span,-4,23,Z-11,Z+2);
                Box(Cap,-2,Span+2,-2,28,Z+2,Z+9);
                Box(Lead,-2,Span+2,0,29,Z+9,Z+11);
            }
            // A lancet recess under a pair of sloping sandstone mouldings.
            const double T=H-172.;
            Box(Recess,X-22,X+22,1,4,345,T);
            for(double S : {-1.,1.})
            {
                Rod(Cap,V(X+S*26,9,333),V(X+S*26,9,T),5.4);
                Rod(Cap,V(X+S*26,9,T),V(X,9,T+51),5.4);
                Box(DeepGlass,X+S*11-8,X+S*11+8,4,6,348,T-3);
            }
            for(double Z=364.;Z<T-1.;Z+=51.) Box(Lead,X-22,X+22,5,9,Z,Z+2.3);
            Rod(Cap,V(X,7,345),V(X,7,T+38),2.7);
            Box(Cap,X-34,X+34,-2,23,328,344);
            if(Index==1 || Index==2 || Index==6)
            {
                const bool Concert=Index==2;
                const int32 Ink=Concert?Pine:Oxblood;
                Box(Bronze,X-39,X+39,4,18,99,214);
                Box(Brass,X-37,X+37,18,19,101,212);
                Box(Canvas,X-35,X+35,19,20,103,210);
                Box(Ink,X-31,X+31,20,21,119,182);
                for(int I=-5;I<=5;++I)
                {
                    const double A=X+I*5.;
                    const double Z=169.-FMath::Abs(I)*6.+(I%2?4.:0.);
                    Box(Canvas,A-1.7,A+1.7,21,22,126,Z);
                    Box(Brass,A-1.8,A+1.8,22,23,Z-3,Z);
                }
                Letter(Concert?TEXT("ORGEL"):TEXT("MUSIK"),V(X,21,196),17.,FColor(25,28,28));
                Letter(TEXT("BERN"),V(X,21,111),8.,FColor(40,36,33));
                Rod(Bronze,V(X,1,223),V(X,38,223),2.2);
                Box(Bronze,X-21,X+21,32,44,220,226);
                Box(Honey,X-18,X+18,34,42,218,220);
                Glow(V(X,48,201),620.f,162.f,2810.f);
            }
            if(Index==0 || Index==4 || Index==7) Lamp(X,25);
            ++Index;
        }
    }
    void Loeschbrunnen()
    {
        // Münstergasse 3, western terrace. Datum inferred from the front elevation.
        Frame(V(4033,-6675,3424),V(4130,-6166,3424));
        Box(Slate,0,518,-16,142,-184,0);
        Box(Stone,0,518,-8,37,-3,227);
        Box(Cap,-1,519,-8,49,225,237);
        Box(Masonry,-3,521,-9,54,237,245);
        Box(Cap,-5,523,-12,58,245,253);
        Box(Grey,-2,520,-148,53,253,256);
        Box(Masonry,0,518,36,45,0,12);
        for(double X:{24.,494.}){
            for(int I=0;I<8;++I)Box(Cap,X-24,X+24,35,51,12+I*26.8,38+I*26.8);
            Box(Masonry,X-15,X+15,4,39,256,337);
            Box(Grey,X-19,X+19,0,43,337,344);
        }
        for(double X:{116.,402.}){
            Box(Cap,X-36,X+36,36,43,22,127);
            Box(Lime,X-34,X+34,42,45,25,123);
            for(double S:{-29.,29.})Box(Cap,X+S-5,X+S+5,42,56,106,128);
            Box(Cap,X-43,X+43,35,61,128,137);
            Box(Masonry,X-45,X+45,36,63,137,141);
            Box(Cap,X-35,X+35,36,42,157,203);
            Box(Recess,X-29,X+29,42,43,161,197);
            for(int I=-2;I<=2;++I)Rod(Forged,V(X+10*I,45,161),V(X+10*I,45,197),1.2,5);
        }
        // Shell niche and carved archivolt.
        Rod(Recess,V(259,37,136),V(259,40,136),64,32);
        Arch(259,49,136,64,62,11,226);
        for(double X:{184.,334.})Box(Cap,X-10,X+10,36,55,6,136);
        Box(Masonry,249,269,47,61,199,224);
        Box(Concrete,223,295,36,63,61,134);
        Letter(TEXT("HEINR PHILIPP"),V(259,64,116),6.,FColor(191,182,154));
        Letter(TEXT("LÖSCH"),V(259,64,104),8.,FColor(191,182,154));
        auto Shell=[](int I){
            const double T=PI*I/24.;
            return V(259.+35.*FMath::Cos(T),76.+(I%2?3.:0.),133.+45.*FMath::Sin(T));
        };
        for(int I=0;I<24;++I){
            const V A=Shell(I),B=Shell(I+1),C(259,48,134);
            Face(I%2?Grey:Cap,A,B,C+(B-C)*.001,C+(A-C)*.001,V::RightVector);
            Rod(Chalk,A,B,1.6,5);
        }
        auto Rim=[](int I,double R,double H){
            const double T=PI*I/32.; return V(259.+R*FMath::Cos(T),44.+R*FMath::Sin(T),H);
        };
        for(int I=0;I<32;++I){
            const V N=Rim(I,1,0)-V(259,44,0);
            auto Course=[&](int Id,double A,double H,double B,double K,V Side){
                Face(Id,Rim(I,A,H),Rim(I+1,A,H),Rim(I+1,B,K),Rim(I,B,K),Side);
            };
            Course(Concrete,34,0,34,13,N); Course(Grey,34,13,25,24,N);
            Course(I%2?Concrete:Grey,25,24,81,66,N);
            Course(Grey,81,66,91,72,N); Course(Grey,91,72,91,79,N);
            Course(Masonry,91,79,81,80,V::UpVector); Course(Concrete,81,80,79,71,-N);
            Course(Glass,79.5,73,.01,73,V::UpVector);
        }
        Block(259,78,39,80,46,39);
        Rod(Bronze,V(259,52,143),V(259,78,140),6,14);
        Rod(Brass,V(259,78,140),V(259,84,136),2.4,14);
        Rod(Glass,V(259,84,136),V(259,91,127),.9,5);
        Rod(Glass,V(259,91,127),V(259,96,73),.9,5);
        for(double H:{264.,332.})Rod(Forged,V(35,28,H),V(483,28,H),2.2,6);
        for(int J=0;J<14;++J){
            const double X=51+32*J;
            Rod(Forged,V(X-16,28,256),V(X-16,28,332),1.2,5);
            auto Loop=[X](int I){return V(X+11.*FMath::Cos(I*PI/6.),28,298.+33.*FMath::Sin(I*PI/6.));};
            for(int I=0;I<12;++I)Rod(Forged,Loop(I),Loop(I+1),1.,4);
        }
        Block(259,28,294,225,2,38);
        for(int J=0;J<2;++J){
            const double X=J?495.:23.;
            Rod(Forged,V(X,19,331),V(X,-137,331),2.,6);
            for(int K=0;K<7;++K)Rod(Forged,V(X,-K*20,256),V(X,-K*20,331),1.5,5);
            Block(X,-54,294,2,74,38);
        }
        // Fixed end of the iron screen, clear path on the west.
        for(double D:{16.,310.}){
            Box(Masonry,-59,-9,D-22,D+22,-31,264);
            Box(Cap,-62,-6,D-26,D+26,251,265);
            Box(Grey,-65,-3,D-29,D+29,265,275);
            Block(-34,D,130,25,22,136);
        }
        Box(Slate,-42,-26,32,292,-28,9);
        Block(-34,163,122,10,130,115);
        for(double Z:{15.,84.,224.,237.})Box(Forged,-38,-30,34,290,Z,Z+4);
        for(int I=0;I<18;++I){
            const double D=45.+14.*I;
            Rod(Forged,V(-34,D,8),V(-34,D,243),1.8,6);
            Rod(Brass,V(-34,D,241),V(-34,D,251),3.5,6);
            for(int J=0;J<4;++J){
                const V A(5.*FMath::Cos(J*PI*.5),5.*FMath::Sin(J*PI*.5),0);
                const V B(-A.Y,A.X,0),Q(-34,D,251);
                Face(Brass,Q+A,Q+B,Q+B*.05+V(0,0,15),Q+A*.05+V(0,0,15),A+B);
            }
        }
        auto Tall=[&](double X,double Z,bool Top){
            const double H=Z+224;
            Box(Cap,X-61,X+61,5,24,Z-9,H+9);
            Box(Recess,X-52,X+52,23,25,Z,H);
            Box(Top?DeepGlass:Glass,X-46,X+46,25,26,Z+4,H-4);
            for(int J=-2;J<=2;++J){
                const double U=X+23*J,R=J%2?1.:2.6;
                Box(Canvas,U-R,U+R,26,29,Z,H);
            }
            for(int J=0;J<=8;++J){
                const double B=Z+J*28,D=J==6?4.:1.4;
                Box(Canvas,X-47,X+47,26,29,B-D,B+D);
            }
            Box(Cap,X-67,X+67,6,35,Z-12,Z-4);
            for(double S:{-1.,1.}){
                const double U=X+S*86;
                Box(Grey,U-22,U+22,7,14,Z,H);
                for(double B=Z+9;B<H;B+=Top?8.:102.)
                    Face(Top?Lead:Zinc,V(U-18,16,B),V(U+18,16,B),V(U+18,14,B+3),V(U-18,14,B+3),V::RightVector);
            }
            if(Top){
                Box(Forged,X-52,X+52,29,32,Z+38,Z+42);
                for(int I=-4;I<=4;++I)Box(Forged,X+11*I-1,X+11*I+1,29,31,Z-4,Z+38);
            }
        };
        Frame(V(4122,-7297,3424),V(4182,-6772,3424));
        Box(Chalk,0,528,-3,6,-55,1070);
        Box(Chalk,611,1132,-10,6,248,1070);
        for(int J=0;J<28;++J)Box(Cap,530,609,0,108,-50+40*J,-11+40*J);
        for(int J=0;J<20;++J)Box(Grey,1094,1132,-10,8,256+40*J,295+40*J);
        for(double X:{132.,396.,731.,979.}){
            Tall(X,278,false); Tall(X,679,true);
            if(X<500.){
                Box(Cap,X-72,X+72,6,12,-52,214);
                Box(Recess,X-60,X+60,12,14,-43,160);
                Box(X<200.?DeepGlass:Oak,X-53,X+53,14,16,0,157);
                Rod(Recess,V(X,13,154),V(X,17,154),53,24);
                Arch(X,19,154,53,53,6,225);
                for(int J=-3;J<=3;++J)Rod(Forged,V(X+J*13,22,1),V(X+J*13,22,184),1.5,5);
            }
        }
        EnamelNumber(TEXT("3"),At(V(563,109,198)),Along.Rotation().Yaw);
        Rod(Zinc,V(584,113,-17),V(584,113,1098),5.5);
        Box(Cap,0,1134,-6,29,1045,1069);
        Box(Masonry,0,1134,-4,48,1069,1082);
        const V A(0,74,1096),B(1239,141,1096),C(1239,-30,1078),D(0,-30,1078);
        Face(Canvas,A,B,C,D,-V::UpVector);
        Rod(Zinc,A,B,5.3,8);
        for(double X:{-273.,-56.,161.,378.,595.}){
            Box(Chalk,X-54,X+54,-206,-25,1146,1360);
            Box(Cap,X-39,X+39,-25,-19,1224,1342);
            Box(DeepGlass,X-32,X+32,-19,-16,1230,1335);
            Box(Canvas,X-2,X+2,-16,-12,1230,1335);
            for(double H:{1265.,1300.})Box(Canvas,X-32,X+32,-16,-12,H,H+3);
            const V P(X,-25,1414),R(0,-181,0);
            Face(Chalk,V(X-54,-25,1360),V(X+54,-25,1360),P+V(.01,0,0),P-V(.01,0,0),V::RightVector);
            for(double S:{-1.,1.}){
                const V L(X+65*S,-25,1349),O(0,16,0);
                Face(Terracotta,L+O,P+O,P+R,L+R,V::UpVector);
                Rod(Cap,L+O,P+O,5,5);
                Rod(Zinc,L+O,L+R,3.,5);
            }
        }
    }
    void FloristRow()
    {
        const V Bays[][2]={{{4113,-10044,3387},{4112,-7871,3387}},{{4112,-7871,3410},{4122,-7297,3410}}};
        int32 Index=0;
        for(const auto& Bay:Bays)
        {
            Frame(Bay[0],Bay[1]);
            const int32 N=Index?2:9;
            const double W=Span/N;
            for(int32 I=0; I<N; ++I)
            {
                const double X=W*(I+.5);
                for(int32 J=0;J<3;++J) Sash(X,8,385+J*289,106,149,Index*3+I+J*6,true);
                if((I%3)==1) Herbs(X,31,377,107,7+I);
                if(I%3==0) Lamp(X-98,25);
            }
            for(double Z:{310.,332.,1126.}) Box(Cap,0,Span,-2,33,Z,Z+16);
            for(int32 J=0;J<(Index?1:5);++J) Shop((J+.5)*Span/(Index?1:5),Span/(Index?1:5),0,Index?Index+3:3+J);
            Rod(Bronze,V(12,19,-12),V(12,19,1130),6.5);
            if(!Index){ Banner(490,36,765); Banner(1690,36,765); }
            ++Index;
        }
    }
    void Bench(V P,double D,V AxisDir=V(100,-9,0))
    {
        Frame(P,P+AxisDir*D);
        for(double X:{-71.,71.})
        {
            for(double Y:{-18.,18.}) Rod(Bronze,V(X,Y,-10),V(X,Y*.78,43),3.5);
            Box(Bronze,X-4,X+4,-25,25,38,43);
            Rod(Bronze,V(X,-20,40),V(X,-31,90),3.1);
            Rod(Bronze,V(X,18,42),V(X,18,64),2.5);
            Rod(Bronze,V(X,18,64),V(X,-24,64),2.5);
        }
        for(int I=-2;I<=2;++I) Box(Oak,-94,94,I*10-4.4,I*10+4.4,43,47);
        for(int I=0;I<4;++I) Box(Oak,-94,94,-23-I*2,-19-I*2,54+I*9,61+I*9);
        Block(0,0,24,93,24,22);
    }
    void Pavilion()
    {
        // Interpretive pavilion on open surveyed ground, with two completely open bays.
        Frame(V(1320,-4960,3433),V(1420,-4969,3433));
        Box(Slate,-405,405,-32,473,-63,6);
        for(int X=-396;X<400;X+=24) Box(Oak,X,X+23,-31,472,6,8);
        for(double X:{-390.,390.})
        {
            for(double Y:{0.,222.,446.})
            {
                Box(Pine,X-10,X+10,Y-10,Y+10,5,302);
                Box(Brass,X-12,X+12,Y-12,Y+12,9,26);
                Box(Brass,X-12,X+12,Y-12,Y+12,251,262);
                Block(X,Y,155,10,10,148);
            }
            Box(Pine,X-9,X+9,-10,453,11,84);
            Block(X,220,46,8,228,38);
            Box(Oak,X-12,X+12,-11,457,84,89);
            for(int I=0;I<9;++I) Box(Brass,X-2,X+2,22+I*51,25+I*51,89,266);
        }
        Box(Stone,-395,395,-18,-6,5,298);
        Box(Pine,-390,390,-6,0,6,289);
        Box(Pine,-428,428,-36,492,271,292);
        for(int J=0;J<16;++J)
        {
            double X=-424+53*J;
            Box(J%2?Canvas:Oxblood,X,X+53,-39,504,292,301);
            Box(J%2?Canvas:Oxblood,X,X+53,490,504,J%2?246:241,293);
        }
        Box(Brass,-210,210,504,510,238,303);
        Box(Pine,-206,206,510,512,241,300);
        Letter(TEXT("KAFFEE   AM   MÜNSTER"),V(0,513,270),25.,FColor(250,228,174));
        for(double X:{-295.,-136.,136.,295.})
        {
            Rod(Brass,V(X,100,215),V(X,100,272),2);
            Rod(Bronze,V(X,100,215),V(X,100,225),21,18);
            Rod(Honey,V(X,100,203),V(X,100,215),12,16);
        }
        for(int I=0;I<3;++I)
        {
            const double Z=104.+46.*I;
            for(double D:{-1.,1.})
            {
                Box(Oak,D*238-126,D*238+126,0,36,Z-5,Z);
                for(int J=0; J<12; ++J)
                {
                    double X=D*238-109+J*19;
                    const int T=(I+J)%3==0?Oxblood:(J%2?Canvas:Pine);
                    Rod(T,V(X,20,Z),V(X,20,Z+22),7,12);
                    Rod(Brass,V(X,20,Z+22),V(X,20,Z+25),7,12);
                    Box(Canvas,X-4,X+4,26,27,Z+5,Z+16);
                }
            }
        }
        Box(Oak,-104,104,0,6,104,232); Box(Recess,-98,98,6,8,110,226);
        Letter(TEXT("ESPRESSO    3.50"),V(0,10,198),15.,FColor::White);
        Letter(TEXT("SCHAALE    4.50"),V(0,10,165),15.,FColor::White);
        Letter(TEXT("GIPFELI    2.00"),V(0,10,132),15.,FColor::White);
        Box(Pine,-348,346,88,153,8,108); Block(0,120,58,347,33,52);
        Box(Oak,-354,352,83,160,108,115);
        for(int I=-11;I<=11;++I) Box(Brass,I*29-1,I*29+1,153,155,10,102);
        for(double X:{-198.,0.,198.})
        {
            Rod(Canvas,V(X,135,115),V(X,135,119),15,16);
            Rod(Canvas,V(X,135,119),V(X,135,134),9,16);
            Rod(Oak,V(X,135,133),V(X,135,134),8.3,16);
        }
        Glow(V(0,177,221),2100.f,519.f,3000.f);
        for(double D:{-1.,1.})
        {
            const double X=D*684.;
            Terrace(X,376); Terrace(X,645);
            const V Tip(X,507,326);
            Rod(Bronze,V(X,507,-42),Tip,4.2);
            for(int I=0;I<16;++I)
            {
                auto Edge=[&](int J){return V(X+202*FMath::Cos(J*UE_PI/8.),507+202*FMath::Sin(J*UE_PI/8.),245);};
                const V A=Edge(I),B=Edge(I+1);
                const int T=I%2?Canvas:Oxblood;
                for(double F:{-1.,1.}) Face(T,A,B,Tip+(B-Tip)*.01,Tip+(A-Tip)*.01,V(0,0,F));
                Face(T,A,B,B-V(0,0,26),A-V(0,0,26),A-V(X,507,245));
                Rod(Brass,A,Tip,1.4);
            }
        }
        for(int I=0;I<8;++I) Bench(SLRegion::Seats[I],I<4?1.:-1.);
    }
    // Terrain-fitted river access points. Positions are gameplay approximations.
    inline static const V BearBank[]={
        {53780,-16600,-8},{53780,-16450,-8},{53950,-15400,-8},{54200,-14000,-8},{54385,-12900,-8},
        {54480,-11800,-8},{54485,-10900,-8},{54380,-9850,-8},{54120,-8800,-8},{53780,-7600,-8},
        {53400,-6380,-8},{53400,-5650,-14}};
    inline static const V BearArch[]={
        {55750,-19626,910},{55750,-19800,910},{55710,-20160,910},{55600,-21150,910},
        {55450,-21880,910},{55200,-22930,910}};
    inline static const V BearRim[]={
        {58890,-15664,2023},{58714,-15741,2023},{58638,-15796,2020},{58525,-15887,2018},{58429,-15998,2018},{58364,-16082,2014},{58268,-16249,2013},{58211,-16414,2012},{58189,-16575,2012},{58185,-16746,2013},
        {58194,-16947,2017},{58236,-17119,2018},{58337,-17321,2021},{58464,-17491,2024},{58630,-17622,2026},{58812,-17756,2026},{59089,-17854,2029},{59344,-17884,2029},{59729,-17891,2028},{60069,-17855,2031},
        {60362,-17753,2035},{60746,-17545,2033},{60973,-17388,2032},{61236,-17124,2037},{61429,-16851,2052},{61497,-16678,2052},{61527,-16454,2049},{61515,-16252,2051},{61488,-16061,2061},{61436,-15908,2061},
        {61381,-15784,2051},{61301,-15675,2050},{61164,-15544,2048},{61017,-15427,2043},{60864,-15338,2042},{60691,-15279,2041},{60504,-15251,2043},{60254,-15243,2044},{60097,-15258,2044}};
    void BearPit(){
        Frame(V::ZeroVector,V::ForwardVector);
        constexpr int Last=UE_ARRAY_COUNT(BearRim)-1;
        auto Q=[](int I){
            if(!I)return V(-.31,1,0);
            if(I==Last)return V(-.34,1,0);
            const V A=(BearRim[I]-BearRim[I-1]).GetSafeNormal2D(),B=(BearRim[I+1]-BearRim[I]).GetSafeNormal2D();
            return V(A.Y+B.Y,-A.X-B.X,0)/(1.+(A|B));
        };
        auto Edge=[&](int I){return BearRim[I]+Q(I)*(I<20?295.:I<24?270.:I==24?245.:I<32?205.:220.)-V(0,0,I?0:45);};
        const V Lift(0,0,.55),Skirt(0,0,32);
        for(int I=0;I<Last;++I){
            const V A=BearRim[I]-4.*Q(I),B=BearRim[I+1]-4.*Q(I+1),L=Edge(I),R=Edge(I+1);
            Face(Stone,A,B,R,L,V::UpVector);
            Face(Stone,L,R,R-Skirt,L-Skirt,Q(I));
            if(!FApp::CanEverRender())continue;
            Face(Concrete,A+Lift,B+Lift,R+Lift,L+Lift,V::UpVector);
            Rod(Grey,L+Lift,A+Lift,.7,5);
            Rod(Grey,L+Lift,R+Lift,1.2,5);
        }
        const V Trunk(59000,-16800,0);
        Rod(Stone,Trunk+V(0,0,1680),Trunk+V(0,0,3144),18,14);
        if(FApp::CanEverRender()){
            for(int J=0;J<4;++J)Rod(WornWood,Trunk+V(0,0,1680+366*J),Trunk+V(0,0,2049+366*J),30.-3.6*J,16);
            for(int J=0;J<13;++J){
                const double A=J*2.39;
                const V P=Trunk+V(0,0,1920+90*J);
                Rod(WornWood,P,P+V(FMath::Cos(A),FMath::Sin(A),.34)*(J%3?64.:119.),9.-J*.32,14);
            }
        }
        Frame(V(60113,-15292,0),V(59069,-15647,0));
        Box(Stone,46,1220,-3,29,2108,2136);
        Box(Stone,46,1220,-9,24,2468,2491);
        for(int K=0;K<10;++K){
            const double U=138.+K*110.;
            Box(Stone,U-28,U+28,-8,23,2491,2540);
            Box(Cap,U-33,U+33,-13,28,2540,2549);
            Box(Grey,U-9,U+9,2,17,2416,2468);
        }
        for(double U:{69.,1196.}){
            Rod(Stone,V(U,13,1650),V(U,13,2636),48,8);
            Rod(Stone,V(U,13,2622),V(U,13,2645),57,16);
            for(int J=0;J<6;++J){
                const double X=U+40.*FMath::Cos(J*PI/3.),Y=13.+40.*FMath::Sin(J*PI/3.);
                Box(Stone,X-12,X+12,Y-12,Y+12,2645,2682);
            }
        }
        for(int J=0;J<4;++J)for(int K=0;K<5;++K){
            const double U=243.+212.*K+(J%2)*48.,Y=902.+165.*J;
            const double Z=1798.+47.*FMath::Min(J,3-J)+41.*FMath::Min(K,4-K)+8.*((K+J)%3);
            Box(Stone,U,U+210,Y,Y+163,1650,Z);
        }
        if(!FApp::CanEverRender())return;
        for(double U:{337.,633.,929.}){
            const double W=U==633.?38.:77.;
            Box(Recess,U-W,U+W,1,7,2242,2380);
            for(double S:{-1.,1.})Box(Cap,U+S*W-6,U+S*W+6,1,17,2241,2382);
            if(W>50.)for(double X:{U-25.,U+25.})Box(Cap,X-5,X+5,1,16,2241,2382);
            for(double Z:{2231.,2380.})Box(Grey,U-W-14,U+W+14,1,21,Z,Z+11);
            Box(Recess,U-43,U+43,1,6,1675,1858);
            Box(Zinc,U-38,U+38,6,10,1680,1850);
            for(int K=0;K<7;++K)Box(Forged,U-37,U+37,10,13,1710+17*K,1713+17*K);
        }
    }
    void AltesDepot(){
        Frame(V(60879,-12444,2150),V(59744,-12751,2150));
        Box(Stone,-535,370,-10,4,-304,302);
        Box(Stone,880,1176,-10,4,-304,302);
        Box(Stone,-535,1176,-10,4,302,858);
        Box(Stone,350,900,-230,-220,-40,306);
        for(double X:{360.,890.})Box(Stone,X-10,X+10,-220,-10,-40,306);
        Box(Stone,370,880,-221,47,-26,24);
        Box(Stone,370,880,47,93,-26,10);
        Box(Stone,370,880,-220,-10,302,315);
        // Eight treads on a skew edge from the upper restaurant apron to the cobbled forecourt.
        auto ApronPoint=[](double D,double Y,double Z){return V(965.-.30*Y+D,Y,Z);};
        for(int I=-1;I<8;++I){
            const double L=I<0?-165.:38.*I,R=38.*(I+1),Z=-4.-16.*(I+1);
            const V A=ApronPoint(L,528,Z),B=ApronPoint(R,528,Z),C=ApronPoint(R,1708,Z),D=ApronPoint(L,1708,Z);
            const V H(0,0,I==7?55.:16.);
            Face(Stone,A,B,C,D,V::UpVector);
            Face(Stone,B,C,C-H,B-H,V::ForwardVector);
            const V Down(0,0,128);
            Face(Stone,A,B,B-Down,A-Down,-V::RightVector);
            Face(Stone,D,C,C-Down,D-Down,V::RightVector);
            if(I<0)Face(Stone,A,D,D-Down,A-Down,-V::ForwardVector);
            if(!FApp::CanEverRender())continue;
            const V Lip(-6,0,.45),Edge(0,0,.45);
            Face(Grey,B+Lip,B+Edge,C+Edge,C+Lip,V::UpVector);
            for(double Y=610.+(I%2)*54.;Y<1708.;Y+=108.){
                const V Q=ApronPoint(L,Y,Z+.35),U=ApronPoint(R-6,Y,Z+.35),Gap(-.32,1.1,0);
                Face(Recess,Q,U,U+Gap,Q+Gap,V::UpVector);
            }
        }
        // Keep a level route from the right-hand annex to the riverside tables.
        Box(Stone,1135,2015,0,282,-228,-5);
        Block(1575,280,46,445,4,53);
        if(FApp::CanEverRender()){
            for(int J=0;J<=33;++J){
                const double U=1135.+(880./33)*J;
                Rod(Forged,V(U,280,-6),V(U,280,97),J%3?1.3:3.,6);
            }
            for(double H:{10.,97.})Rod(Forged,V(1135,280,H),V(2015,280,H),3.);
        }
        // Restaurant terrace follows the riverbank. Taper to the upstream corner, leaving both trees clear.
        {
            const V E[]={{2150,0,-10},{2170,-1100,38},{1900,-1620,38},{1670,-2100,38},
                         {1520,-2500,38},{1460,-3300,38},{1370,-4230,38},{912,-4230,38}};
            const V Drop(0,0,204),Up(0,0,109);
            const V Mouth(1818,0,-10);
            Face(Stone,Mouth,E[0],E[0]-Drop,Mouth-Drop,V::RightVector);
            Face(Stone,V(912,-1100,38),V(1818,-1100,38),V(1818,-1100,38)-Drop,V(912,-1100,38)-Drop,V::RightVector);
            for(int I=0;I<7;++I){
                const V A=E[I],B=E[I+1],D=B-A,C=(A+B)*.5;
                const double X=I?912.:1818.;
                if(I<6)Face(Stone,V(X,A.Y,A.Z),A,B,V(X,B.Y,B.Z),V::UpVector);
                Face(Stone,A,B,B-Drop,A-Drop,I==6?-V::RightVector:V::ForwardVector);
                Block(C.X,C.Y,C.Z+54.,D.Size()*.5+4.,4.,55.,D);
                if(!FApp::CanEverRender())continue;
                Rod(Forged,A+Up,B+Up,3.);
                for(double H:{34.,70.})Rod(Zinc,A+V(0,0,H),B+V(0,0,H),1.35,6);
                const int N=FMath::CeilToInt32(D.Size2D()/142.);
                for(int J=0;J<N;++J){
                    const V Q=A+D*(double(J)/N);
                    Rod(Forged,Q,Q+Up,2.8);
                }
                if(I>=1 && I<=5){
                    Rod(Forged,B+Up,B+V(0,0,280),4.);
                    Rod(Forged,V(910,B.Y,318),B+V(0,0,280),4.);
                }
            }
            if(FApp::CanEverRender()){
                Box(Lead,1010,1250,-4230,-1620,321,329);
                Box(Zinc,1244,1253,-4230,-1620,308,323);
            }
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Light=[&](double X,double Y,double Z,double W,double H){
            Box(Lead,X-W,X+W,Y,Y+8,Z,Z+H);
            Box(DeepGlass,X-W+6,X+W-6,Y+8,Y+9,Z+6,Z+H-6);
            Box(Chalk,X-2,X+2,Y+9,Y+13,Z+5,Z+H-5);
            Box(Chalk,X-W,X+W,Y+9,Y+13,Z+.71*H,Z+.71*H+5);
        };
        for(double U:{-535.,880.})Box(Lime,U,U<0.?370.:1176,4,7,-58,302);
        Box(Lime,-535,1176,4,7,302,810);
        for(double Z:{306.,422.,688.,774.})Box(WornWood,-535,1176,7,24,Z,Z+15);
        for(int J=0;J<13;++J){
            const double X=-467.+131.*J;
            if(J!=4 && J!=5)Light(X,7,437,55,250);
            Box(WornWood,X-67,X-57,7,18,306,793);
            Rod(WornWood,V(X-62,16,679),V(X-62,105,778),5.);
            if(J<4 || J>10)Light(X,7,J==0?213.:66.,55,J==0?87.:234.);
        }
        Box(Lead,-589,1278,-3,104,775,788);
        Box(Amber,277,1125,18,30,332,408);
        Letter(TEXT("RESTAURANT   ALTES TRAMDEPOT"),V(701,31,370),45,FColor(44,30,18));
        for(double X:{338.,912.})for(int J=0;J<9;++J)
            Box(Concrete,X-31,X+31,7,31,-20+36*J,14+36*J);
        Box(Lead,316,934,-1,198,286,300);
        for(double X:{338.,912.})Rod(Forged,V(X,36,360),V(X,183,299),3.);
        Box(Oak,371,879,-220,-217,24,301);
        Light(625,-217,24,106,241);
        Box(Concrete,1180,1819,12,20,-60,292);
        Box(Oak,1335,1495,20,26,-30,215);
        Light(1415,26,15,66,190);
        Light(1650,20,55,62,155);
        for(double X:{1565.,1735.})Box(RedCedar,X-22,X+22,20,28,55,210);
        Box(Lead,1177,1822,13,122,249,266);
        for(double X=1182.;X<1822.;X+=40.)Box(Zinc,X,X+6,114,120,265,345);
        Box(Zinc,1177,1822,113,121,345,352);
        for(double X:{1317.,1662.})Light(X,11,364,60,123);
    }
    void Baerenpark(){
        BearPit();
        Frame(V::ZeroVector,V::ForwardVector);
        auto Guard=[&](V A,V B,bool Pane){
            const V D=B-A;
            const double Length=D.Size2D();
            Frame(A,B);
            Block(Length*.5,0,52+D.Z*.5,Length*.5,4.,54.+FMath::Abs(D.Z)*.5);
            Frame(V::ZeroVector,V::ForwardVector);
            if(!FApp::CanEverRender())return;
            const V N(-D.Y/Length,D.X/Length,0);
            auto Rise=[](double Z){return V(0,0,Z);};
            Rod(Zinc,A+Rise(103),B+Rise(103),3.4);
            const int Bays=FMath::Max(1,FMath::CeilToInt32(Length/154.));
            for(int J=0;J<Bays;++J){
                const V L=A+D*(double(J)/Bays),R=A+D*(double(J+1)/Bays);
                Rod(Forged,L-Rise(4),L+Rise(103),2.8);
                Rod(Alloy,L,L+Rise(8),4.5,8);
                if(Pane){
                    Face(ClearPane,L+Rise(13),R+Rise(13),R+Rise(99),L+Rise(99),N);
                    Rod(Alloy,L+Rise(12),R+Rise(12),2.5,6);
                    for(double F:{.25,.75}){
                        const V C=FMath::Lerp(L,R,F)+Rise(70);
                        Rod(Chalk,C-N,C+N,2.4,14);
                    }
                }else for(int M=1;M<=3;++M)Rod(Alloy,L+Rise(22*M),R+Rise(22*M),1.,5);
            }
            Rod(Forged,B-Rise(4),B+Rise(103),2.8);
        };
        auto Trail=[&](TConstArrayView<V> Path,bool Bank){
            const double Width=Bank?150.:145.;
            auto Edge=[&](int J){
                const V U=(Path[J]-Path[FMath::Max(0,J-1)]).GetSafeNormal2D();
                const V D=(Path[FMath::Min(J+1,Path.Num()-1)]-Path[J]).GetSafeNormal2D();
                const V Q=(U+D)/(1.+(U|D));
                return V(-Q.Y,Q.X,0);
            };
            for(int J=1;J<Path.Num();++J){
                const V A=Path[J-1],B=Path[J],D=Edge(J-1),E=Edge(J);
                auto Surface=[&](int Mat,double Lo,double Hi,double Up){
                    const V H(0,0,Up);
                    Face(Mat,A+D*Lo+H,B+E*Lo+H,B+E*Hi+H,A+D*Hi+H,V::UpVector);
                };
                Surface(Stone,-Width,Width,0);
                Surface(Concrete,-Width+8,Width-8,.31);
                for(double S:{-1.,1.}){
                    Surface(Grey,S*Width,S*(Width-8),.37);
                    const V P=A+D*Width*S,Q=B+E*Width*S;
                    const V Down(0,0,Bank?395:115);
                    Face(Stone,P,Q,Q-Down,P-Down,D*S);
                    V GA=A+D*(Width-7)*S,GB=B+E*(Width-7)*S;
                    // Only break the land-side guard, on either side of the bend.
                    if(Bank && S<0.){
                        if(J==Path.Num()-2)GB=FMath::Lerp(GA,GB,(-6510.-GA.Y)/(GB.Y-GA.Y));
                        if(J==Path.Num()-1)GA=FMath::Lerp(GA,GB,(-5940.-GA.Y)/(GB.Y-GA.Y));
                    }
                    Guard(GA,GB,Bank && S<0.);
                    if(Bank && S>0.){
                        for(double Z:{54.,159.,278.})Rod(Z==278.?Myrtle:Grey,P-V(0,0,Z),Q-V(0,0,Z),3.,5);
                    }
                }
                const int Cuts=FMath::FloorToInt32(V::Dist2D(A,B)/192.);
                for(int K=1;K<=Cuts;++K){
                    const double U=double(K)/(Cuts+1);
                    const V Centre=FMath::Lerp(A,B,U)+V(0,0,.5),Across=FMath::Lerp(D,E,U)*(Width-8.);
                    Rod(Lead,Centre-Across,Centre+Across,.53,4);
                }
            }
        };
        Trail(BearBank,true); Trail(BearArch,false);
        // Separate swimming channel on the enclosure side of the promenade.
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            LocalFloor=Ridge;
            const V South=FMath::Lerp(BearBank[9],BearBank[10],1050./1220.);
            V A=BearBank[0];
            for(int J=1;J<=10;++J){
                const V B=J==10?South:BearBank[J];
                const V L(130,0,-92),R(1320,0,-92);
                Face(Ridge,A+L,A+R,B+R,B+L,V::UpVector);
                // World eastings exceed the shader's reserved overflow UV strip.
                auto& UV=Parts[Ridge].UV;
                for(int I=UV.Num()-4;I<UV.Num();++I)UV[I].X-=546.;
                A=B;
            }
            for(double S:{1.,-1.}){
                const V Base=S>0?BearBank[0]:South;
                const double X=Base.X,Y=Base.Y+S*12.,G=Y+S*14.;
                Box(Concrete,X+160,X+1310,Y-12,Y+12,-155,-44);
                Box(GraniteBase,X+158,X+1310,Y-13,Y+13,-49,-40);
                Box(Graphite,X+415,X+640,G-2,G+2,-121,-61);
                for(double D=419.;D<640.;D+=11.)
                    Rod(Zinc,V(X+D,G+S*3,-112),V(X+D,G+S*3,-59),1.6,6);
            }
            // Enrichment ropes and hanging floats clear of the visitor rail.
            for(int J:{3,6,8}){
                const V P=BearBank[J],Pole=P+V(951,0,218),K=P+V(535,0,104);
                Rod(WornWood,P+V(951,0,-154),Pole+V(0,0,17),10.,14);
                Rod(Forged,P+V(145,0,103),K,1.1,5);
                Rod(Forged,K,Pole,1.1,5);
                const V Float=P+V(535,0,-80+J*2.);
                Rod(WornWood,K,Float,2.2,6);
                Rod(Graphite,Float-V(0,0,10),Float+V(0,0,10),13.,16);
                Rod(Forged,Float+V(0,0,9),Float+V(0,0,15),8.,14);
            }
        }
        auto Landing=[&](double L,double R,double Y,double EndY,double H){
            Box(Stone,L,R,Y,EndY,-396,H);Box(Concrete,L,R,Y,EndY,H+.04,H+.35);
        };
        Landing(53630,54715,-16900,-16600,-8);
        Landing(54445,55900,-19626,-19326,910);
        Guard(V(53637,-16600,-8),V(53637,-16893,-8),false);
        Guard(V(53637,-16893,-8),V(54452,-16893,-8),false);
        Guard(V(53923,-16607,-8),V(54708,-16607,-8),true);
        Guard(V(54708,-16607,-8),V(54708,-16900,-8),false);
        Guard(V(54453,-19326,910),V(54453,-19618,910),false);
        Guard(V(54453,-19618,910),V(55605,-19618,910),false);
        Guard(V(54708,-19333,910),V(55893,-19333,910),true);
        Guard(V(55893,-19333,910),V(55893,-19626,910),false);
        double Y=-16900.;
        for(int I=1;I<=54;++I){
            const bool Rest=I%9==0 && I<54;
            const double Z=-8.+I*17.,Run=Rest?152.:34.;
            Box(Stone,54445,54715,Y-Run,Y,-396,Z);
            Box(Concrete,54445,54715,Y-Run,Y,Z+.04,Z+.32);
            Box(Cap,54445,54715,Y-5,Y,Z+.38,Z+.7);
            for(double X:{54453.,54707.}){
                const V A(X,Y,Z+85.),B(X,Y-34.,Z+102.);
                Rod(Zinc,A,B,2.8);
                if(Rest)Rod(Zinc,B,V(X,Y-Run,Z+102.),2.8);
                if(I%3==1 || Rest || I==54)Rod(Forged,V(X,Y-17,Z),V(X,Y-17,Z+94),2.3);
                if(I%9==0){
                    // One inclined box follows the nine treads. Local X points uphill.
                    const V Flight(0,-9.*34.,9.*17.);
                    const double HalfRise=9.*17.*.5;
                    Block(X,Y+119.,Z+102.-HalfRise-51.,Flight.Size()*.5+24.,5.,45.6,Flight);
                    if(Rest)Block(X,Y-93.,Z+51.,5.,59.,51.);
                }
            }
            Y-=Run;
        }
    }
    // Southern access. The line length follows the lift supplier's 46 m
    // specification. Landings are fit to the local terrain, not an as-built survey.
    inline static const V BearLow{53677,-6100,0},BearHigh{57797,-6100,2045};
    void BearSteps(bool Running){
        Frame(V::ZeroVector,V::ForwardVector);
        constexpr double West=53565.,East=57909.,North=-6500.,South=-5950.,Divide=-6230.;
        Box(Stone,53498,West,North,South,-98,0);
        Box(Stone,West,53618,North,Divide,-96,0);
        Box(Stone,East,58100,North,South,1740,2045);
        Box(Concrete,53498,West,North,South,.05,.35);
        Box(Concrete,East,58100,North,South,2045.05,2045.35);
        for(int Mat:{int(Stone),int(Concrete)}){
            const double DZ=Mat==Stone?0.:.36;
            Face(Mat,V(58100,North,2045+DZ),V(58300,North,2085+DZ),
                 V(58300,South,2085+DZ),V(58100,South,2045+DZ),V::UpVector);
        }
        // Twelve short flights with flat rests. Contact follows inclined planes
        // under the tread noses so the capsule doesn't bob 120 times per ascent.
        constexpr double Tread=(East-West-11.*80.)/120., Rise=2045./120.;
        for(int I=0;I<12;++I){
            const double A=West+I*(10.*Tread+80.),B=A+10.*Tread,H=I*10.*Rise,K=H+10.*Rise;
            Face(Slate,V(A,North,H),V(B,North,K),V(B,Divide,K),V(A,Divide,H),V::UpVector);
            for(int J=0;J<10;++J){
                const double X=A+J*Tread,Z=H+(J+1)*Rise;
                Box(Concrete,X,X+Tread,North,Divide,Z-42.,Z+.24);
                Box(J==0 || J==9?Chalk:Grey,X,X+4.,North+7,Divide-7,Z+.26,Z+.51);
            }
            if(I<11){
                Box(Stone,B,B+80.,North,Divide,K-37.,K);
                Box(Concrete,B,B+80.,North,Divide,K+.04,K+.25);
            }
            for(double Y:{North+6.,Divide-6.}){
                const V L(A,Y,H),R(B,Y,K),Up(0,0,104);
                Rod(Zinc,L+Up,R+Up,3.);
                Rod(Forged,L-V(0,0,19),R-V(0,0,19),17.,4);
                for(int N=0;N<=10;++N){
                    const V Q=FMath::Lerp(L,R,N*.1);
                    Rod(PowderSteel,Q,Q+Up,N%5?1.1:2.6,5);
                }
                // The walkable strip remains 2.4 m wide between the rails.
                Block((A+B)*.5,Y,(H+K)*.5+53,(R-L).Size()*.5+28.,5.,46.,R-L);
                if(I<11){
                    Rod(Zinc,R+Up,R+Up+V(80,0,0),3.);
                    Rod(Forged,R-V(0,0,19),R+V(80,0,-19),17.,4);
                    for(double X:{25.,53.})Rod(PowderSteel,R+V(X,0,0),R+V(X,0,104),1.2,5);
                }
            }
        }
        // Braced steel stringers, sleepers, guide rails and cable.
        for(double Y:{-69.,69.}){
            const V Offset(0,Y,-78);
            Rod(Forged,BearLow+Offset,BearHigh+Offset,10.,4);
            Rod(Zinc,BearLow+Offset+V(0,0,11),BearHigh+Offset+V(0,0,11),3.,6);
        }
        Rod(Lead,BearLow-V(0,0,67),BearHigh-V(0,0,67),1.7);
        for(int I=0;I<=40;++I){
            const V C=FMath::Lerp(BearLow,BearHigh,I/40.)-V(0,0,88);
            Rod(PowderSteel,C-V(0,93,0),C+V(0,93,0),6.,4);
            if(I%4==0 && I>0){
                for(double Y:{-64.,64.}){
                    const V Q=C+V(0,Y,0);
                    Rod(BridgeSteel,Q,Q-V(0,0,930),10.,6);
                    Rod(BridgeSteel,Q-V(0,0,160),Q-V(0,Y*2.,0),6.,5);
                }
                Rod(Concrete,V(C.X,-6365,C.Z-936),V(C.X,-6365,C.Z+38),36.,6);
            }
        }
        for(bool Upper:{false,true}){
            const double X=Upper?East:West,H=Upper?2045.:0.,D=Upper?1.:-1.;
            for(double Y:{-6215.,-5985.}){
                Box(Graphite,X-7,X+7,Y-9,Y+9,H,H+259);
                Block(X,Y,H+118,7,9,118);
                for(int I=0;I<3;++I)Box(Zinc,X-7.5,X+7.5,Y-10,Y+10,H+89+6*I,H+91+6*I);
                for(int I=0;I<2;++I)Rod(I?Amber:Alloy,V(X,Y,H+120),V(X+D*(12-I),Y,H+120),5.-2.*I,12);
            }
            Box(Graphite,X-10,X+10,-6230,-5970,H+225,H+259);
            Box(Honey,X-4,X+4,-6180,-6020,H+223,H+225);
            for(int I=0;I<6;++I){
                const double C=X+D*(18.+6.*I);
                Box(Chalk,C-1.1,C+1.1,-6430,-6020,H+.4,H+1.3);
            }
            if(!Running){
                Block(X,-6100,H+54,4,108,54);
                for(int I=1;I<=4;++I)Rod(Forged,V(X,-6215,H+26*I),V(X,-5985,H+26*I),3.);
            }
            Frame(V(X,-6100,H),V(X,-6100-D,H));
            Letter(!Running?TEXT("TREPPE"):Upper?TEXT("AARE"):TEXT("BÄRENPARK"),V(0,10.6,242),19,FColor::White);
            Frame(V::ZeroVector,V::ForwardVector);
        }
    }
    void Kocherpark(){
        Frame(V(-127800,8230,0),V(-138900,7598,0));
        const V North[]={{1600,740,3242},{3300,740,3197},{7340,740,3084},{8750,740,3060}};
        const V South[]={{1600,-740,3214},{3300,-740,3184},{7340,-740,3061},{8750,-740,3020}};
        for(int J=0;J<4;++J){
            const bool Crossing=J==0 || J==3;
            const double X=North[J].X,WireZ=J==1?3895.:3770.;
            for(const V& Foot:{North[J],South[J]}){
                const double H=Crossing?Foot.Z+315.:WireZ+26.;
                Rod(Zinc,Foot-V(0,0,16),V(X,Foot.Y,H),Crossing?5.1:8.5,12);
                Rod(Forged,Foot-V(0,0,8),Foot+V(0,0,36),Crossing?8.:13.,12);
                Block(X,Foot.Y,Foot.Z+138.,8.,8.,147.);
                if(Crossing){
                    const double S=Foot.Y>0.?-1.:1.;
                    Box(Lead,X-14,X+14,Foot.Y-10,Foot.Y+10,H-69,H+1);
                    for(int K=0;K<2;++K){
                        const V P=V(X,Foot.Y,H-19.-K*30.);
                        Rod(K?Myrtle:Oxblood,P+V(0,S*10.,0),P+V(0,S*12.,0),9.,16);
                        const double C=Foot.Y+S*18.;
                        Box(Forged,X-12,X+12,C-8,C+8,P.Z+11,P.Z+13);
                    }
                    Box(Amber,X-6,X+6,Foot.Y-7,Foot.Y+7,Foot.Z+97,Foot.Z+122);
                    Rod(Alloy,Foot+V(0,S*7.,109),Foot+V(0,S*9.,109),3.,14);
                    continue;
                }
                const V Anchor(X,Foot.Y,WireZ),Drop(X,0,WireZ-34.);
                Rod(Lead,Anchor,Drop,1.35,5);
                const double Track=Foot.Y>0.?200.:-200.;
                Rod(Lead,V(X,Track,WireZ-25.),V(X,Track,WireZ-114.),1.05,5);
                Rod(Zinc,V(X,Track-17,WireZ-114.),V(X,Track+17,WireZ-114.),2.6);
            }
            if(Crossing)continue;
            Rod(Lead,V(X,0,WireZ-34.),V(X,0,WireZ-73.),2.2);
            Rod(Grey,V(X,0,WireZ-88.),V(X,0,WireZ-73.),31,16);
            Rod(Lead,V(X,0,WireZ-86.),V(X,0,WireZ-91.),29,16);
            Rod(Linen,V(X,0,WireZ-91.),V(X,0,WireZ-93.),23,16);
            Glow(V(X,0,WireZ-101.),1140.f,855.f,3320.f,3850.f);
            if(J==1){
                Box(Canvas,X-23,X+23,332,335,WireZ-65,WireZ-18);
                Letter(TEXT("25"),V(X,336,WireZ-41),28,FColor(33,40,44));
            }
        }
        for(double T:{-200.,200.})Rod(Lead,V(3300,T,3781),V(7340,T,3656),1.25,6);
        for(int J:{0,2}){
            const V A=North[J],B=North[J+1];
            for(double H:{56.,96.})Rod(Zinc,A+V(0,0,H),B+V(0,0,H),2.6);
            for(int I=1;I<9;++I){
                const V P=FMath::Lerp(A,B,I/9.);
                Rod(Zinc,P-V(0,0,15),P+V(0,0,96),2.4);
            }
            Block((A.X+B.X)*.5,740,(A.Z+B.Z)*.5+44.,(B.X-A.X)*.5,4.,60.);
        }
    }
    void SchoenauBrunnen(){
        auto W=[](double X){return V(-44994+X,140795-X*X/1800.,0);};
        for(int I=-8;I<8;++I){
            Frame(W(I*36),W(I*36+36));
            const double H=I>=-3&&I<3?720:690;
            Box(Stone,-.4,Span+.4,0,39,496,H);
            Box(Grey,-.2,Span+.2,-3,41,H,H+4);
            if(!FApp::CanEverRender())continue;
            Rod(Forged,V(0,22,850),V(Span,22,850),2,5);
            for(double A:{6.,18.,30.})Rod(Forged,V(A,22,H),V(A,22,850),1,4);
            for(int Z=570;Z<H;Z+=15){
                Rod(Lead,V(0,0,Z),V(Span,0,Z),.55,4);
                const double K=(Z/15)%2?9.:27.;
                Rod(Lead,V(K,0,Z),V(K,0,Z+15),.5,4);
            }
        }
        Frame(W(0),W(0)+V(100,0,0));
        Box(Stone,-66,66,-122,3,490,574);
        Box(Grey,-66,66,-122,-113,574,582);
        Box(ClearPane,-66,66,-113,-1,574,575);
        Box(Lead,-65,65,-19,1,617,625);
        for(int K=-20;K<=20;++K)Rod(ClearPane,V(3*K,-19,620),V(3*K,-33,574),1.2,4);
        for(double S:{-1.,1.}){
            V P(66*S,-60,0);
            Rod(Stone,P+V(0,0,494),P+V(0,0,573.7),62,24);
            if(!FApp::CanEverRender())continue;
            Rod(ClearPane,P+V(0,0,574),P+V(0,0,575.4),54,24);
            auto Rim=[&](int I){return P+V(58.*S*FMath::Cos(PI*I/14.),58.*FMath::Sin(PI*I/14.),578);};
            for(int I=-7;I<7;++I)Rod(Grey,Rim(I),Rim(I+1),4.,6);
            P=V(128*S,-24,656);
            Box(Masonry,P.X-17,P.X+17,-29,-5,608,618);
            auto R=[&](V A,V B,double T){Rod(S<0?Bronze:CopperShade,P+A,P+B,T,14);};
            R(V(0,0,-22),V(0,0,0),7);
            R(V(0,0,0),V(-8*S,-3,0),5);
            for(double D:{-1.,1.}){
                R(V(0,0,-16),V(9*D,0,-29),3);
                R(V(9*D,0,-29),V(S<0?4*D:14*D,0,-39),S<0?2:4);
                if(S<0)R(V(0,0,-6),V(D*13,-2,-14),2);
                else R(V(0,0,-18),V(D*4,0,-30),3);
            }
            auto Jet=[&](double T){return P+V(-S*(8+72*T),-3-64*T,9*T-90*T*T);};
            for(int J=0;J<10;++J)Rod(ClearPane,Jet(J*.1),Jet((J+1)*.1),.9,4);
        }
    }
    void Schoenausteg(){
        Frame(V(-46493,137840,0),V(-42406,134159,0));
        auto Ramp=[&](double A,double B,double Z0,double Z1){
            V P(A,-135,Z0),Q(B,-135,Z1),W(0,270,0),G(A,-135,230),H(B,-135,230);
            Face(Stone,P,Q,Q+W,P+W,V::UpVector);
            Face(Stone,G,H,Q,P,-V::RightVector);
            Face(Stone,G+W,H+W,Q+W,P+W,V::RightVector);
            if(A<0)Face(Stone,G,G+W,P+W,P,-V::ForwardVector);
            Face(Stone,H,H+W,Q+W,Q,V::ForwardVector);
        };
        Ramp(-345,0,512,500);
        Box(Stone,5500,5950,-135,135,230,500);
        Ramp(5950,6700,500,471);
        Box(Slate,0,5500,-135,135,477,500);
        for(double D:{-130.,130.}){
            Block(2750,D,553,2750,4,54);
            for(double Z:{546.,607.})Rod(Lead,V(0,D,Z),V(5500,D,Z),Z<600?2.:5.,6);
        }
        for(double E:{-1.,1.}){
            const double X=E<0?0.:5500.;
            auto ArchPt=[&](double T){return V(X,140*T,854-39*T*T);};
            for(int I=-6;I<6;++I)Rod(Slate,ArchPt(I/6.),ArchPt((I+1)/6.),11.,8);
            for(double D:{-140.,140.}){
                Box(Slate,X-13,X+13,D-14,D+14,466,898);
                Box(Stone,X+(E<0?-330.:0.),X+(E<0?0.:427.),D-15,D+15,346,594);
                if(!FApp::CanEverRender())continue;
                Box(Masonry,X+(E<0?-334.:0.),X+(E<0?0.:431.),D-17,D+17,594,602);
                Rod(Lead,V(X,D,749),ArchPt(D/210.),8.,6);
                Box(Lead,X-18,X+18,D-18,D+18,887,902);
                Rod(Zinc,V(X,D,902),V(X,D,916),7.,14);
                for(double K:{-6.,6.})Rod(Lead,V(X,D+K,888),V(X+E*301,D+K,593),5.,4);
            }
            if(FApp::CanEverRender()){
                V S(X+E*13,-E*147,685),N(E,0,0);
                Rod(Vermilion,S,S+N*3.,21.,20);
                Rod(Chalk,S+N*3.,S+N*3.8,15.5,20);
            }
        }
        if(!FApp::CanEverRender())return;
        for(int I=0;I<320;++I){
            const double A=I*(5500./320.)+.45,B=(I+1)*(5500./320.)-.45;
            Face(WornWood,V(A,-128,500.45),V(B,-128,500.45),V(B,128,500.45),V(A,128,500.45),V::UpVector);
        }
        for(double S:{-1.,1.}){
            const double D=130.*S;
            auto Link=[&](double U){double T=(U-2750.)/2750.;return V(U,140*S,613+275*T*T);};
            Box(Lead,0,5500,D-5,D+5,480,508);
            for(int I=0;I<25;++I){
                const double A=220.*I,B=A+220.;
                V L=Link(A),R=Link(B),M(A+110,D,605);
                for(double K:{-5.,5.})Rod(Lead,L+V(0,K,0),R+V(0,K,0),4.,4);
                Rod(Zinc,L-V(0,10*S,0),L+V(0,10*S,0),6.,14);
                Rod(Lead,V(A,D,502),M,3.,4);
                Rod(Lead,M,V(B,D,502),3.,4);
                if(I){
                    Rod(Lead,V(A,D,503),V(A,D,608),3.,4);
                    Rod(Forged,V(A,140*S,487),L,1.75,6);
                    if(S>0)Box(Lead,A-5,A+5,-144,144,466,484);
                }
            }
        }
    }
    void Eichholz(){
        for(int Seat:{23,24}){
            const V AxisDir=FRotator(0,SLRegion::SeatFacing(Seat)-90.,0).Vector();
            Bench(SLRegion::Seats[Seat],1.,AxisDir);
        }
        // Rough stone ring, cold ash and the separate wood rounds visible at the riverbank.
        Frame(V(34650,142000,549.7),V(34750,142000,549.7));
        Block(0,0,14,68,68,22);
        FRandomStream Wear(7106);
        for(int J=0;J<19;++J){
            auto Ring=[](double A,double R,double H){return V(R*FMath::Cos(A),R*FMath::Sin(A),H);};
            const double A=J*2.*PI/19.,B=A+2.*PI/19.-.012;
            const double R=Wear.FRandRange(72.f,79.f),Z=Wear.FRandRange(27.f,35.f);
            const V L=Ring(A,R,Z),U=Ring(B,R,Z-1.3),I=Ring(A,52.,Z-1.),O=Ring(B,52.,Z-2.);
            Face(J%4?Grey:Cap,L,U,O,I,V::UpVector);
            Face(J%5?Concrete:Grey,L,U,Ring(B,R+4.,-12),Ring(A,R+4.,-12),L);
            Face(Lead,I,O,Ring(B,51.,1.),Ring(A,51.,1.),-I);
            Face(Grey,L,I,Ring(A,51.,1.),Ring(A,R+4.,-12),V(-L.Y,L.X,0));
        }
        Rod(Lead,V(0,0,-2),V(0,0,8),54,24);
        for(int J=0;J<11;++J){
            const double A=J*2.4;
            const V D(FMath::Cos(A),FMath::Sin(A),0),N(-D.Y,D.X,0);
            const V P=D*Wear.FRandRange(9.f,30.f)+V(0,0,11+J%4*2);
            Rod(J%3?Recess:Bronze,P-N*16.,P+N*15.,4.1,7);
        }
        for(int J=0;J<7;++J){
            const double A=J*.764+.2,R=Wear.FRandRange(154.f,184.f),H=Wear.FRandRange(34.f,41.f);
            const V Base(R*FMath::Cos(A),R*FMath::Sin(A),0),Top=Base+V(0,0,H);
            Rod(Oak,Base-V(0,0,21),Top,21.,15);Rod(Cap,Top,Top+V(0,0,1),19.,15);
            Block(Base.X,Base.Y,H*.5,16.,16.,H*.5);
        }
        Frame(V(42650,135200,488.8),V(42552,135183,488.8));
        Rod(Zinc,V(0,0,-13),V(0,0,218),3.6,10);Block(0,0,107,5,5,108);
        Box(SbbBlue,-55,55,-3,5,155,212);
        Box(Chalk,-52,52,5,6,158,161);
        Letter(TEXT("Eichholz"),V(0,6,189),18,FColor::White);
        for(int J=0;J<10;++J)Rod(Chalk,V(J*7-35,7,170+J%2*3),V(J*7-28,7,173-J%2*3),.9,5);
    }
    void Stadttheater(){
        Frame(V(-31855,-30447,0),V(-31738,-30985,0));
        for(int J=0;J<=8;++J){
            const double D=329.+40.*J;
            Box(Stone,-728,728,J?D-40.:-7.,D,3878,4054.-15.5*J);
        }
        for(double X:{-550.,0.,550.}){
            Box(Recess,X-175,X+175,3,9,4042,5287);
            Box(DeepGlass,X-115,X+115,9,13,4331,4458);
            Arch(X,77,4333,114,110,60,4488);
            for(double S:{-1.,1.}){
                const double U=X+S*57.;
                Box(Oak,U-55,U+55,9,22,4052,4333);
                for(double H:{4080.,4199.})Box(WornWood,U-43,U+43,20,26,H,H+106);
                Box(Brass,X+12*S-2,X+12*S+2,20,31,4149,4181);
                const double P=X+S*144.;
                Box(Cap,P-30,P+30,6,78,4054,4488);
                Box(Masonry,P-30,P+30,7,65,4490,5288);
                Rod(Cap,V(X+S*155,86,4945),V(X,86,5052),14);
            }
            Box(Oak,X-6,X+6,12,24,4332,4443);
            Box(X==0.?LitRoom:Glass,X-113,X+113,9,15,4500,4935);
            for(double U:{X-110,X,X+110})Box(Oak,U-6,U+6,14,26,4500,4935);
            Box(Oak,X-113,X+113,15,28,4845,4857);
            Box(Cap,X-165,X+165,7,165,4486,4512);
            Box(Cap,X-164,X+164,134,166,4592,4605);
            for(int J=-6;J<=6;++J)Rod(Grey,V(X+24*J,150,4512),V(X+24*J,150,4592),6,6);
            Box(Grey,X-161,X+161,8,94,4935,4961);
            Rod(Grey,V(X,-205,5890),V(X,11,5890),111,20);
            Rod(Cap,V(X,10,5890),V(X,24,5890),94,20);
            Rod(Glass,V(X,23,5890),V(X,27,5890),70,20);
            Box(Cap,X-67,X+67,26,31,5886,5894);
            Box(Cap,X-4,X+4,26,32,5822,5958);
        }
        for(double X:{-1070.,-825.,-275.,275.,825.,1070.}){
            Box(Masonry,X-84,X+84,126,202,3850,4351);
            Box(Grey,X-89,X+89,133,229,4350,4378);
            Rod(Cap,V(X,179,4378),V(X,179,5244),56,14);
            for(double Z:{4378.,5227.})Rod(Grey,V(X,179,Z),V(X,179,Z+33),72,14);
            Box(Cap,X-83,X+83,110,240,5260,5296);
        }
        Box(Cap,-1210,1210,13,233,5292,5330);
        Box(Masonry,-1180,1180,9,187,5330,5461);
        Box(Cap,-1222,1222,-22,247,5460,5495);
        Box(Grey,-1241,1241,-18,258,5494,5515);
        for(int J=-23;J<=23;++J)Box(Cap,51.*J-13,51.*J+13,183,231,5438,5462);
        Letter(TEXT("STADTTHEATER"),V(0,191,5386),54,FColor(41,37,30));
        for(double X:{-275.,275.}){
            Block(X,284,4233,14,14,181);
            Rod(Bronze,V(X,284,4052),V(X,284,4112),16,14);
            Rod(Bronze,V(X,284,4110),V(X,284,4420),6);
            for(int J=-1;J<2;++J){
                const V C(X+J*47.,284,J?4372.:4428.);
                Rod(Bronze,V(X,284,4290),C,4);
                auto GlobeAt=[&](int A,int D){
                    const double H=(A-1.5)*1.02,T=D*PI/4.;
                    return C+V(FMath::Cos(T)*FMath::Cos(H),FMath::Sin(T)*FMath::Cos(H),FMath::Sin(H))*21.;
                };
                for(int A=0;A<3;++A)for(int K=0;K<8;++K){
                    const V P=GlobeAt(A,K);
                    Face(Linen,P,GlobeAt(A,K+1),GlobeAt(A+1,K+1),GlobeAt(A+1,K),P-C);
                }
            }
        }
    }
    void Kornhaus(){
        // Long east face with central risalit and the short south return.
        for(int32 SideK=0;SideK<2;++SideK){
            if(SideK)Frame(V(-35656,-22233,0),V(-33792,-21827,0));
            else Frame(V(-33792,-21827,0),V(-32533,-27624,0));
            const int32 BaysK=SideK?3:9;
            double LastK=0.;
            for(int32 K=0;K<BaysK;++K){
                const double X=SideK?224.+627.*K:444.+631.*K;
                const bool MainK=!SideK && K>=3 && K<=5;
                const double Y=MainK?66.:42.;
                Box(Stone,LastK,X-220,-54,Y,3830,4450);
                LastK=X+220;
                Arch(X,Y,4184,220,214,Y+55,4450);
                if(SideK){
                    Box(Recess,X-220,X+220,-53,6,3830,4447);
                    for(int32 J=-2;J<=2;++J){
                        const double A=X+80.*J;
                        Box((K+J+4)%3?DeepGlass:Glass,A-37,A+37,7,10,3916,4168);
                        Box(WornWood,A-40,A-36,7,15,3890,4178);
                        Box(Bronze,A-36,A+37,11,14,4114,4119);
                    }
                    Box(Forged,X-208,X+208,7,15,4172,4179);
                    Box(Brass,X-8,X+8,14,18,3985,3990);
                }
                Box(Cap,X-25,X+25,Y+3,Y+13,4387,4441);
                for(int32 J=0;J<3;++J){
                    const double Z=4530.+J*344.;
                    Sash(X,MainK?12.:4.,Z,128,212,K+J,false);
                    Box(Cap,X-115,X+115,8,MainK?57:39,Z+231,Z+242);
                }
            }
            Box(Stone,LastK,Span,-54,43,3830,4450);
            Box(Masonry,0,Span,-56,2,4450,5532);
            if(!SideK)Box(Masonry,1936,4004,-46,11,4451,5531);
            for(double H:{4446.,4787.,5131.,5475.,5532.}){
                Box(Cap,0,Span,-54,40,H,H+20);
                Box(Grey,0,Span,-52,48,H+20,H+26);
            }
            for(double X:{104.,2024.,3915.,5824.}){
                if(SideK && X<5800.)continue;
                const double U=SideK?1805.:X;
                for(int32 J=0;J<24;++J)Box(J%5?Cap:Grey,U-86,U+86,-44,54,4480.+43*J,4520.+43*J);
            }
        }
        Frame(V(-33792,-21827,0),V(-32533,-27624,0));
        constexpr double C=2973.;
        Face(Masonry,V(C-1004,19,5580),V(C+1004,19,5580),V(C+1,19,6022),V(C-1,19,6022),V::RightVector);
        Box(Cap,1867,4082,-20,81,5546,5579);
        for(double S:{-1.,1.}){
            Rod(Grey,V(C+1104*S,69,5574),V(C,69,6056),16,8);
            Rod(Cap,V(C+948*S,39,5585),V(C,39,6001),10,8);
            Rod(Grey,V(C,37,5627),V(C+156*S,37,5740),24,8);
            Rod(Grey,V(C+156*S,37,5740),V(C+142*S,37,5868),24,8);
            for(int32 J=0;J<9;++J){
                const double X=C+S*(195.+58*J),Z=5661.+(8-J)*10.;
                Rod(Cap,V(X,35,Z-28),V(X+S*59,35,Z+26),17,7);
                Rod(Grey,V(X,41,Z-23),V(X+S*46,41,Z-49),12,6);
            }
        }
        Box(Cap,C-167,C+167,23,61,5865,5893);
        Rod(Cap,V(C-86,42,5820),V(C+89,42,5711),22,8);
        KornhausTerrasse();
    }
    void CasinoBern(){
        // Surveyed west portico. Leave the three passages and both side exits walkable.
        Frame(V(-27474,-4192,0),V(-27479,-2659,0));
        Arch(276,4,4291,156,156,161,4450);
        Arch(749.5,4,4282,166.5,165,161,4450);
        Arch(1230,4,4277,171,170,161,4450);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Fan=[&](double X,double Y,double H,double R){
            const V O(X,Y,H);
            auto Ray=[&](int I){return V(FMath::Cos(PI*I/18.),0,FMath::Sin(PI*I/18.));};
            for(int I=0;I<18;++I){
                const V A=Ray(I),B=Ray(I+1),D(0,14,0);
                Face(Glass,O+A*.02,O+A*R,O+B*R,O+B*.02,V::RightVector);
                Face(Cap,O+D+A*R,O+D+A*(R+17),O+D+B*(R+17),O+D+B*R,V::RightVector);
                Face(Lime,O+A*R,O+B*R,O+D+B*R,O+D+A*R,-A);
                if(I%3==0 && I)Rod(Brass,O+D*.3,O+D*.3+A*R,2.3,6);
            }
        };
        for(double X:{276.,749.5,1230.}){
            if(X!=749.5){
                Box(Oak,X-117,X+117,-626,-610,3959,4230);
                Fan(X,-608,4230,117);
                for(double S:{-1.,1.}){
                    const double T=X+S*56;
                    Box(DeepGlass,T-49,T+49,-610,-605,4043,4217);
                    Rod(Brass,V(X+S*14,-600,4059),V(X+S*14,-600,4120),3);
                }
            }else Sash(X,-620,4100,105,132,3,false);
            Rod(Bronze,V(X,-254,4452),V(X,-254,4344),2);
            Box(Amber,X-17,X+17,-271,-237,4292,4344);
            for(double Z:{4288.,4343.})Box(Forged,X-21,X+21,-275,-233,Z,Z+6);
            Box(Lime,X-24,X+24,2,21,4444,4504);
        }
        Glow(V(749,-250,4300),1450.f,604.f,3050.f,5600.f);
        for(double X:{-429.,1956.}){
            Sash(X,-681,4550,149,322,0,false);
            Sash(X,-681,4030,138,205,1,false);
            Fan(X,-669,4252,69);
            Box(Cap,X-152,X+152,-692,-650,4989,5012);
            Rod(Lime,V(X,-679,5102),V(X,-651,5102),75,20);
        }
        Box(Cap,-36,1569,-104,44,4509,4544);
        Box(Lime,-17,1550,-57,22,4613,4630);
        for(int I=0;I<=42;++I)Rod(Cap,V(I*36.,-12,4544),V(I*36.,-12,4613),9,6);
        for(double X:{60.,507.,987.,1467.}){
            Box(Cap,X-39,X+39,-54,31,4541,4641);
            for(int J=0;J<5;++J){
                const double R=J==0?28.:J==1?16.:J==2?31.:J==3?23.:10.;
                Rod(Lime,V(X,-11,4641+25*J),V(X,-11,4666+25*J),R,14);
            }
        }
        for(double X:{302.,763.,1224.}){
            Sash(X,-430,4592,246,537,3,false);
            Fan(X,-414,5146,123);
            for(double S:{-1.,1.}){
                Box(Chalk,X+61*S-3,X+61*S+3,-421,-414,4592,5130);
                Rod(Cap,V(X,-429,5362),V(X+126*S,-413,5308),12);
            }
            Rod(Cap,V(X,-433,5372),V(X,-403,5372),71,20);
            Rod(Lime,V(X,-404,5372),V(X,-393,5372),53,20);
        }
        for(double X:{72.,532.,993.,1454.}){
            Box(Cap,X-58,X+58,-445,-335,4540,4614);
            Rod(Lime,V(X,-396,4608),V(X,-396,5435),39,18);
            for(double H:{4615.,4636.,5406.,5422.})Rod(Cap,V(X,-396,H),V(X,-396,H+15),49,16);
            for(double S:{-1.,1.})Rod(Lime,V(X+S*44,-392,5434),V(X+S*44,-331,5434),21,16);
        }
        Box(Lime,-32,1566,-448,-327,5440,5632);
        for(double H:{5441.,5474.,5596.,5630.})Box(Cap,-49,1582,-454,-305,H,H+19);
        Letter(TEXT("C  A  S  I  N  O"),V(763,-323,5541),69,FColor(177,126,53));
        auto Oculus=[](int J,double R){return V(759+R*FMath::Cos(J*PI/16.),-421,5784+.55*R*FMath::Sin(J*PI/16.));};
        for(int I=0;I<32;++I){
            Rod(Lime,Oculus(I,91),Oculus(I+1,91),12,6);
            Face(DeepGlass,Oculus(I,87),Oculus(I+1,87),Oculus(I+1,.1),Oculus(I,.1),V::RightVector);
        }
        for(double S:{-1.,1.}){
            Rod(Cap,V(759,-432,6048),V(759+808*S,-432,5644),23,10);
            for(int J=1;J<15;++J){
                const double X=759+J*53*S,H=6007-J*26.5;
                Box(Lime,X-11,X+11,-444,-408,H-22,H+6);
            }
        }
    }
    // Rathaus south elevation, aligned with the existing envelope.
    void Woeschhuesi(){
        Frame(V(36575,-8983,0),V(36957,-8475,0));
        for(double Y:{-624.,32.})Block(-231,Y,95,9,9,185);
        Box(Slate,-177,-13,154,667,-135,-82);
        Box(Stone,-185,-141,154,667,-130,-68);
        Box(Stone,-49,-5,154,667,-130,-68);
        Box(Stone,-185,-5,86,154,-125,-68);
        Box(Stone,-185,-5,667,728,-125,-68);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Face(Ridge,V(-142,154,-76),V(-48,154,-76),V(-48,667,-76),V(-142,667,-76),V::UpVector);
        for(double Y:{-624.,32.}){
            Box(WornWood,-239,-223,Y-8,Y+8,-87,281);
            Rod(Oak,V(-231,Y,184),V(-141,Y,254),6,5);
            Box(Oak,-234,3,Y-7,Y+7,248,263);
        }
        Box(WornWood,-239,-223,-661,58,247,265);
        const V A(-256,83,260),B(669,74,260),C(661,-699,260),D(-264,-690,260),E(-5,-328,493),F(665,-335,493);
        Face(WornWood,B,F,E,A,-V::UpVector);Face(WornWood,E,F,C,D,-V::UpVector);
        Face(Oak,A,E,D,A+(D-A)*.001,-V::UpVector);
        Rod(Zinc,A,B,5,8);Rod(Zinc,A,D,5,8);Rod(Zinc,D,C,5,8);
        Box(Chalk,0,635,-6,3,-80,300);Box(Lime,0,635,-2,7,-81,-4);
        for(double X:{178.,439.}){
            Box(Lime,X-62,X+62,3,10,41,194);Box(DeepGlass,X-51,X+51,10,12,50,185);
            Box(Canvas,X-2,X+2,12,17,49,186);
            for(double Z:{95.,140.})Box(Canvas,X-52,X+52,12,17,Z,Z+4);
            Box(Cap,X-67,X+67,4,22,35,43);
        }
        auto Diamond=[&](double X,double Z,double W,double H){
            Box(RedCedar,X-W,X+W,7,14,Z-H,Z+H);
            for(int K=0;K<4;++K){
                const double S=1.-K*.25,Y=15.+.5*K;
                Face(K%2?Vermilion:Recess,V(X-S*W,Y,Z),V(X,Y,Z-S*H),V(X+S*W,Y,Z),V(X,Y,Z+S*H),V::RightVector);
            }
        };
        for(double X:{73.,309.,544.})Diamond(X,117,42,73);
        Frame(V(37067,-9357,0),V(36575,-8983,0));
        Box(Chalk,0,Span,-6,4,-74,300);Box(Lime,243,389,4,9,-69,175);
        Diamond(316,47,57,110);
        Rod(Brass,V(355,17,33),V(355,26,33),3.5,8);
        Letter(TEXT("29"),V(316,11,206),22,FColor(46,41,36));
    }
    void Muehle(){
        Frame(V(31655,-4510,-33),V(34204,-6222,-33));
        Block(0,0,37,211,64,45);Block(0,0,143,23,23,65);
        Box(Stone,-81,81,-111,87,-23,11);
        Box(Concrete,-39,39,-41,41,11,90);
        auto Turn=[&](double X,bool Square,std::initializer_list<V> Rings){
            auto P=[&](V R,int I){
                auto Shape=[&](double T){return Square?FMath::Sign(T)*FMath::Sqrt(FMath::Abs(T)):T;};
                const double A=(I+.5)*PI/10.;
                return V(X+R.X*Shape(FMath::Cos(A)),R.Y*Shape(FMath::Sin(A)),R.Z);
            };
            V L=*Rings.begin();
            for(auto It=Rings.begin()+1;It!=Rings.end();++It){
                for(int I=0;I<20;++I){
                    const double A=(I+1)*PI/10.,D=It->Z-L.Z;
                    Face(It->Z<20?Grey:It->Z>240?Cap:Concrete,P(L,I),P(L,I+1),P(*It,I+1),P(*It,I),V(D*FMath::Cos(A),D*FMath::Sin(A),L.X-It->X));
                }
                L=*It;
            }
        };
        Turn(0,false,{{37,37,86},{37,37,93},{29,29,97},{24,24,129},{19,19,197},{22,22,200},{20,20,203},{26,26,215},{34,34,218},{34,34,221},{16,16,221},{13,13,229},{6,6,233},{11,11,238},{12,12,244},{10,10,251},{6,6,255},{.2,.2,257}});
        for(double S:{-1.,1.}){
            const double X=120*S;
            Turn(X,true,{{85,63,-25},{85,63,12},{79,59,18},{83,62,21},{85,63,51},{91,67,60},{104,74,69},{103,74,74},{97,69,78},{83,54,78},{79,50,66}});
            Box(Ridge,X-78,X+78,-49,49,65,69);
            Rod(Forged,V(18*S,0,126),V(80*S,0,126),2.7,14);
            for(double T:{-8.,8.})Rod(Zinc,V(X+T,-60,79),V(X+T,60,79),1.2,6);
            Rod(Forged,V(49*S,0,101),V(49*S,0,117),1.35,6);
            for(double T:{-1.,1.}){
                auto Curl=[&](int K){const double A=K*.53,R=8.-.46*K;return V((41+R*FMath::Cos(A))*S,0,109+T*(8+R*FMath::Sin(A)));};
                for(int K=0;K<13;++K)Rod(Forged,Curl(K),Curl(K+1),1.,5);
            }
            auto Jet=[&](double T){return V((80+24*T)*S,0,126-58*T*T);};
            for(int K=0;K<9;++K)Rod(RailShade,Jet(K/9.),Jet((K+1)/9.),1.,5);
        }
        auto Bach=[](double X,double D,double H){return V(X,-524.-.085*X+D,-26.-.006*X+H);};
        for(int I=0;I<19;++I){
            const double L=-1500+150*I,R=L+150;
            auto Skin=[&](int Mat,double Y,double Z,double D,double H,V N){
                Face(Mat,Bach(L,Y,Z),Bach(R,Y,Z),Bach(R,D,H),Bach(L,D,H),N);
            };
            Skin(Ridge,-59,0,59,0,V::UpVector);
            for(double S:{-1.,1.}){
                Skin(Concrete,58*S,-65,58*S,12,V(0,-S,0));
                Skin(Cap,58*S,12,105*S,12,V::UpVector);
                Skin(Grey,105*S,12,105*S,-65,V(0,S,0));
                Rod(Grey,Bach(L,58*S,12),Bach(L,105*S,12),1.,5);
            }
        }
        Box(Slate,-516,-324,-687,-279,-15,-5);
        Box(Concrete,-517,-323,-688,-278,-5,-3.8);
        for(double X:{-1500.,1350.}){
            for(double S:{-1.,1.}){
                Rod(Forged,Bach(X,84*S,12),Bach(X,84*S,97),2.7);
                for(int I=0;I<4;++I)Rod(Canvas,Bach(X,84*S,19+I*20),Bach(X,84*S,28+I*20),3.);
            }
            for(int I=-5;I<=5;++I)Rod(Forged,Bach(X-29,11*I,0),Bach(X,11*I,11),1.8,6);
            Rod(Zinc,Bach(X,-84,93),Bach(X,84,93),2.5);
        }
    }
    void Rathaus(){
        Frame(V(4205,-22671,0),V(6366,-22945,0));
        Box(Stone,-325,325,-3,345,3120,3790);
        Box(Stone,-325,325,345,386,3738,3790);
        auto Lace=[&](V A,V B,int N){
            const V D=(B-A)/double(N),H(0,0,85);
            Rod(Cap,A+H,B+H,8,8);
            Rod(Grey,A+H*1.10,B+H*1.10,4.5,8);
            for(int I=0;I<N;++I){
                const V M=A+D*(I+.5)+H*.50;
                for(double S:{-1.,1.}){
                    Rod(Cap,M+D*.51*S,M+H*.43,5,6);
                    Rod(Cap,M+D*.51*S,M-H*.43,5,6);
                    Rod(Lime,M+D*.22*S,M+D*.24*S+H*.22,5.5,6);
                }
                Rod(Cap,M-D*.21,M+D*.21,5,6);
                Rod(Cap,M-H*.50,M+H*.50,4.,6);
            }
        };
        for(double S:{-1.,1.}){
            const double X=143*S,Foot=S<0?3239.:3196.;
            for(int I=1;I<=32;++I){
                const double U=1325.-I*31.25,T=Foot+(3790.-Foot)*I/32.;
                const double L=S<0?-U-31.25:U;
                Box(Stone,L,L+31.25,-2,333,3120,T);
                Box(Concrete,L,L+31.25,3,311,T,T+1.1);
            }
            const V Start(S*1325,325,Foot+16),End(S*325,325,3798),M=(Start+End)*.5;
            Lace(Start,End,14);
            Rod(Cap,Start,End,14,8);
            Block(M.X,M.Y,M.Z+42,V::Dist(Start,End)*.5,13,50,End-Start);
            for(int I=0;I<=2;++I){
                const V A=FMath::Lerp(Start,End,I*.5);
                Box(Cap,A.X-12,A.X+12,307,345,A.Z-44,A.Z+103);
            }
            Arch(X,386,3571,119,148,42,3738,true);
            Arch(X,386,4088,123,132,61,4393,true);
            for(double K:{-1.,1.}){
                const double U=X+K*131;
                Box(Cap,U-12,U+12,343,386,3110,3571);
                Rod(Lime,V(U,387,3110),V(U,387,3571),7,10);
                const double P=X+K*58;
                Box(Oak,P-57,P+57,345,351,3120,3484);
                for(double H:{3278.,3434.})Box(Bronze,P-51,P+51,351,356,H-5,H+5);
                Rod(Brass,V(X+16*K,357,3336),V(X+16*K,357,3372),2,8);
            }
            Box(Recess,X-119,X+119,345,348,3484,3725);
            for(int J=-5;J<=5;++J){
                const double Q=X+J*21,Z=3708.-FMath::Abs(J)*26.;
                Rod(Forged,V(Q,358,3130),V(Q,358,Z),2,6);
                Rod(Brass,V(Q,358,Z-1),V(Q,358,Z+9),3,8);
            }
            for(int J=0;J<7;++J)Box(Forged,X-118,X+118,357,361,3240+J*49,3243+J*49);
            Box(Oak,X-112,X+112,-5,16,3790,4120);
            for(int I=-3;I<=3;++I){
                const double U=X+I*29;
                Box(DeepGlass,U-12,U+12,16,18,3975,4105);
            }
            Box(Cap,X-119,X+119,-4,24,4120,4136);
            const double U=S*300;
            Box(Stone,U-25,U+25,315,386,3120,4393);
            Box(Cap,U-38,U+38,345,385,3568,4393);
            Rod(Lime,V(U,390,3745),V(U,390,4350),17,12);
            Rod(Cap,V(U,390,4320),V(U,390,4360),24,10);
            Lace(V(S*14,373,3792),V(S*277,373,3792),4);
            Block(S*142,373,3838,132,16,48);
            for(int J=0;J<4;++J){
                const double A=S*(534+J*229);
                for(double Z:{3902.,4389.})for(double K:{-1.,1.})
                    Sash(A+K*46,7,Z,55,211,5,false);
            }
            for(double Z:{3880.,4368.,4636.})Box(Cap,S<0?-1350.:335.,S<0?-335.:1350.,-3,32,Z,Z+14);
        }
        // Carved rosettes on the two spandrels facing the square.
        for(double S:{-1.,1.}){
            const V Boss(585*S,335,3443);
            for(int I=0;I<6;++I){
                const double A=I*PI/3.;
                const V Tip=Boss+V(FMath::Cos(A)*42,0,FMath::Sin(A)*42);
                Rod(Cap,Tip-V(0,8,0),Tip+V(0,7,0),24,9);
                Rod(Lime,Tip+V(0,7,0),Tip+V(0,10,0),16,9);
            }
            Rod(Lime,Boss-V(0,6,0),Boss+V(0,16,0),24,12);
        }
        Box(Cap,-13,13,345,385,3110,3740);
        Box(Stone,-20,20,324,386,3790,4393);
        Rod(Lime,V(0,390,3750),V(0,390,4100),14,12);
        Box(Cap,-330,330,0,408,4378,4393);
        Box(Lead,-337,337,-2,421,4393,4399);
        const V Dial(0,405,4303);
        Rod(RailShade,Dial-V(0,22,0),Dial,72,40);
        Rod(Canvas,Dial,Dial+V(0,2,0),61,40);
        for(int I=0;I<12;++I){
            const V D(FMath::Cos(I*PI/6),0,FMath::Sin(I*PI/6));
            Rod(Brass,Dial+D*49.+V(0,3,0),Dial+D*69.+V(0,3,0),3,6);
        }
        for(V D:{V(-27,0,19),V(37,0,32)})Rod(Lead,Dial+V(0,5,0),Dial+D+V(0,5,0),3,8);
        for(int I=-15;I<=15;++I){
            const V Q(86*I,9,4698);
            Rod(Brass,Q-V(0,15,0),Q,34,10);
            Rod(I%3?Oxblood:RailShade,Q,Q+V(0,4,0),30,10);
            Rod(Lime,Q+V(-19,5,12),Q+V(19,5,-12),4,5);
        }
    }
    void BelpWire(){
        Frame(V(-127800,8230,0),V(-138900,7598,0));
        V Last[]={At(V(7340,-200,3656)),At(V(7340,200,3656))};
        Frame(V::ZeroVector,V::ForwardVector);
        const auto& R=SLRegion::FGrid::Belp;
        struct FNode {int I; double T,Z,L=0.,H=0.;};
        const FNode Nodes[]={
            {0,0,3010},{1,0,3002},{2,0,2993},{3,0,2983},{4,0,2975},{5,0,2967},{6,0,2957},{7,0,2940},
            {8,0,2921,2922,2920},{9,0,2813,2805,2813},{10,0,2648,2652,2658},{10,1./3.,2605,2607,2602},
            {10,2./3.,2562,2564,2555},{11,0,2526,2525,2531},{11,.5,2489,2495,2495},
            {12,0,2476,2473,2480},{13,0,2458,2463,2480},{13,.5,2456,2451,2463},
            {14,0,2448,2451,2450},{14,1./3.,2448,2449,2452},{14,2./3.,2451,2457,2457},
            {15,0,2454,2457,2466},{15,.5,2455,2452,2452},{16,0,2430,2430,2428},
            {17,0,2419},{18,0,2413},{19,0,2408,2412,2414},{20,0,2404},{21,0,2405},{22,0,2406}};
        for(const FNode& P:Nodes){
            const V A=R[P.I],B=P.I==22?SLRegion::FGrid::EigerTram[1]:R[P.I+1];
            const V F=(B-A).GetSafeNormal2D(),N(-F.Y,F.X,0);
            const V Mid=FMath::Lerp(A,B,P.T)+V(0,0,P.Z+578.);
            for(int J=0;J<2;++J){
                const double S=J?1.:-1.;
                const V Wire=Mid+N*(S*(P.I<=8?200.:170.));
                Rod(Lead,Last[J],Wire,1.45,6); Last[J]=Wire;
                if(P.L==0.)continue;
                const V Base=Mid+N*(524.*S)+V(0,0,(J?P.H:P.L)-Mid.Z);
                const V CapEnd=Mid+N*(524.*S)+V(0,0,129);
                Rod(Forged,Base-V(0,0,15),CapEnd+V(0,0,24),7.3,9);
                Rod(Zinc,Base-V(0,0,13),Base+V(0,0,39),10,9);
                Block(Base.X,Base.Y,Base.Z+300,7,7,312);
                Rod(Lead,CapEnd,Mid+V(0,0,75),1.5,5);
                Rod(Forged,Wire,Wire+V(0,0,75.+54.*V::Dist2D(Wire,Mid)/524.),1.6,5);
                Rod(Zinc,Wire-N*14.,Wire+N*14.,2.4,6);
            }
            if(P.L>0.){
                Rod(Lead,Mid+V(0,0,52),Mid+V(0,0,75),2.7,6);
                Rod(Lead,Mid+V(0,0,44),Mid+V(0,0,52),25,12);
                Rod(Linen,Mid+V(0,0,42),Mid+V(0,0,44),21,12);
            }
        }
    }
    void Hasler(){
        Frame(V(-148069,30502,0),V(-148445,31387,0));
        Box(Lead,0,962,3,113,2702,2718);
        Box(Zinc,0,962,111,115,2702,2719);
        for(double U:{165.,478.,795.})Box(Vermilion,U-116,U+116,112,115,2669,2702);
        for(double U:{305.,631.})Box(Alloy,U-3,U+3,5,10,2472,2701);
        for(double U:{483.,793.})for(int I=0;I<5;++I)
            Box(WornWood,U-133,U+133,10,15,2519+8*I,2526+8*I);
        Box(Linen,29,934,74,80,2699,2702);
        Letter(TEXT("Hasler"),V(481,116,2686),23,FColor::White);
        for(double U:{12.,317.,641.,950.}){
            Box(Zinc,U-4,U+4,8,16,2453,2703);
            Rod(Forged,V(U,12,2647),V(U,98,2703),3,7);
        }
        for(double U:{483.,793.}){
            Box(DeepGlass,U-140,U+140,6,9,2480,2698);
            Box(Forged,U-129,U+129,14,57,2500,2505);
            for(int I=0;I<6;++I)Box(WornWood,U-133,U+133,12+8*I,19+8*I,2505,2510);
            for(double X:{U-102,U+102})Box(Forged,X-4,X+4,23,46,2453,2501);
            Block(U,36,2484,133,24,26);
            Rod(Alloy,V(U-130,12,2555),V(U+130,12,2555),4,9);
        }
        Box(Lead,56,275,6,14,2575,2698);
        Box(Chalk,60,271,14,16,2579,2673);
        Letter(TEXT("3   Bahnhof"),V(165,16,2685),15,FColor::White);
        for(int I=0;I<12;++I)for(double U:{66.,136.,206.})
            Box(I%4?Grey:Oxblood,U,U+49+I%3*4,16,17,2666-I*7,2667-I*7);
        Glow(V(481,74,2686),780.f,580.f,2250.f,3890.f);
        Frame(V(-148543,31450,2460),V(-148581,31542,2460));
        TicketMachine(TEXT("Hasler"),TEXT("3"));
        BelpWire();
    }
    // Clad the measured stepped tower and the two lower retail faces independently.
    void EigerTurm(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Skin=[&](int Mat,double X,double R,double D,double B,double H){
            Face(Mat,V(X,D,B),V(R,D,B),V(R,D,H),V(X,D,H),V::RightVector);
        };
        auto Shop=[&](double L,int N,double Base,double Band){
            const double W=(Span-L)/N;
            Skin(Recess,L,Span,3,Base,Band);
            for(int J=0;J<N;++J){
                const double X=L+J*W;
                Skin(J%4?DeepGlass:Glass,X+6,X+W-6,6,Base+14,Band-8);
                Skin(J%3?Lead:Honey,X+6,X+W-6,8,Band-63,Band-56);
                Box(Zinc,X-4,X+4,3,16,Base,Band);
            }
            Box(Chalk,L,Span,1,134,Band,Band+23);
            Box(Lead,L,Span,8,136,Band+23,Band+29);
        };
        auto Tower=[&](V A,V B,int N,double Margin,double Floor,double L){
            Frame(A,B);
            const double W=(Span-2*Margin)/N;
            Skin(Chalk,0,Span,2,3330,7010);
            if(L>=0.){
                Shop(L,7,Floor,2905);
                Skin(Glass,L,Span,5,2935,3176);
                Skin(Chalk,L,Span,6,3176,3340);
            }else{
                Skin(Glass,0,Span,5,2982,3176);
                Skin(Chalk,0,Span,6,3176,3332);
            }
            for(int J=0;J<=N;++J){
                const double X=Margin+J*W;
                Box(Alloy,X-4,X+4,3,24,3359,7008);
                if(J==N)continue;
                for(int F=0;F<12;++F){
                    const double Z=3470.+295.*F;
                    const int T=(J*13+F*7)%17;
                    Skin(T==4?LitShade:T<8?Glass:DeepGlass,X+4,X+W-4,6,Z+36,Z+191);
                    Skin(T%3?Alloy:Zinc,X+4,X+W-4,5,Z+192,Z+301);
                    if(T<4)Skin(Canvas,X+5,X+W-5,9,Z+120+16*T,Z+191);
                }
            }
            Box(Zinc,0,Span,2,27,7008,7016);
            for(int F=0;F<12;++F){
                const double Z=3470.+295.*F;
                Skin(Grey,0,Span,7,Z+16,Z+20);
            }
        };
        Tower(V(-153147,61099,0),V(-154486,63809,0),14,308,2540,1515);
        Tower(V(-154486,63809,0),V(-153142,64473,0),7,153,2540,0);
        Tower(V(-153142,64473,0),V(-152357,62884,0),9,103,2530,0);
        Tower(V(-152327,62898,0),V(-151775,61770,0),6,102,0,-1);
        Tower(V(-151775,61770,0),V(-153147,61099,0),7,161,0,-1);
        for(int K=0;K<2;++K){
            Frame(K?V(-156275,61242,0):V(-155447,59550,0),K?V(-154046,62341,0):V(-156275,61242,0));
            Shop(0,K?11:8,K?2470.:2375.,2795);
            Skin(Chalk,0,Span,4,2824,3358);
            const double L=K?555.:230.,R=Span-230.;
            Skin(Lead,L,R,7,2898,3094);
            for(int J=0;J<=9;++J){
                const double U=FMath::Lerp(L,R,J/9.);
                Box(Alloy,U-4,U+4,5,15,2898,3095);
            }
            Box(Zinc,0,Span,2,20,3346,3360);
            if(K)Letter(TEXT("Coop"),V(305,21,3128),120,FColor(247,147,33));
        }
    }
    void HotelEiger(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-157367,56921,0),V(-156964,57108,0));
        // The gable and mansard already exist in the roof survey. Clad only the square side.
        for(int J=0;J<3;++J){
            const double L=J==0?-589.:J==1?710.:1432.,R=J==0?710.:J==1?1432.:2854.,Y=J==1?73.:8.;
            Box(Masonry,L,R,Y-10,Y,2375,2780);Box(Terracotta,L,R,Y-10,Y,2780,3480);
            Box(PaintedPlaster,L,R,Y-11,Y,3480,3837);
            for(double H:{2779.,3479.,3825.}){
                Box(Cap,L-3,R+3,Y-6,Y+26,H-10,H+11);
                Box(Lime,L-4,R+4,Y-6,Y+32,H+11,H+16);
                Box(Lead,L-3,R+3,Y-6,Y+29,H+16,H+19);
            }
            for(double X:{L+24,R-24}){
                for(int K=0;K<19;++K)Box(K%2?Cap:Lime,X-24,X+24,Y,Y+17,2797+K*35,2829+K*35);
                Box(Cap,X-25,X+25,Y,Y+19,3496,3815);
            }
            for(int K=0;K<9;++K)Box(Cap,L,R,Y,Y+3,2420+K*38,2422+K*38);
        }
        auto Round=[&](double X,double Y,double Z,double Radius,double Height,double Edge,int Mat){
            auto Arc=[&](int I,double D){const double A=I*PI/16.;return V(X+(Radius+D)*FMath::Cos(A),Y,Z+(Height+D)*FMath::Sin(A));};
            for(int J=0;J<16;++J){
                const V A=Arc(J,0),B=Arc(J+1,0),C=Arc(J+1,Edge),D=Arc(J,Edge);
                Face(Mat,A,B,C,D,V::RightVector);
                Face(Mat,C,D,D-V(0,16,0),C-V(0,16,0),A-V(X,Y,Z));
                const V Mid(X,Y-4,Z-.1);
                Face(DeepGlass,A-V(0,4,0),B-V(0,4,0),Mid+(B-Mid)*.001,Mid+(A-Mid)*.001,V::RightVector);
            }
        };
        const double Axes[]={-360,-65,230,525,930,1135,1540,1835,2130,2425,2720};
        const double Datum[]={2416,2423,2430,2417,2407,2406,2400,2399,2396,2395,2391};
        for(int J=0;J<11;++J){
            const bool Centre=J==4 || J==5,Door=J==2 || J==8;
            const double X=Axes[J],Y=Centre?73.:8.,Z=Datum[J];
            Box(Door?Oak:Pine,X-73,X+73,Y+4,Y+8,Z-2,2640);
            Round(X,Y+25,2640,73,71,15,Lime);
            for(double S:{-1.,1.}){
                Box(Cap,X+S*82-9,X+S*82+9,Y+4,Y+25,Z-2,2643);
                if(Door){
                    Box(DeepGlass,X+S*35-27,X+S*35+27,Y+8,Y+12,Z+60,2624);
                    Rod(Brass,V(X+S*11,Y+17,Z+87),V(X+S*11,Y+17,Z+142),2,6);
                }
            }
            if(!Door)for(int I=0;I<17;++I)Box(Forged,X-72,X+72,Y+8,Y+9,2454+I*10,2456+I*10);
            for(int I=0;I<3;++I){
                const double H=I==0?2888.:I==1?3230.:3545.;
                Sash(X,Y+5,H,115,I==2?185:212,J+I+2,false);
                if(I==0)Round(X,Y+35,H+230,75,21,8,Lime);
            }
            if(!Centre && J!=6){
                const double U=X+(J>5?-51.:0.);
                Box(Lead,U-92,U+92,-154,4,3842,4030);
                Sash(U,8,3868,97,124,J+1,false);
                Round(U,29,4012,65,52,16,Lime);
                Rod(Cap,V(U,-73,4144),V(U,-47,4144),24,18);
                Rod(Recess,V(U,-48,4144),V(U,-44,4144),16,18);
            }
            if(J!=3 && J!=5 && J!=10){
                const double U=(Axes[J+1]+X)*.5;
                Box(Lime,U-19,U+19,Y,Y+6,2797,3459);
                Rod(Cap,V(U,Y+1,3634),V(U,Y+8,3634),36,18);
                for(double T:{-1.,1.})Rod(Lime,V(U-22,Y+10,3634+T*22),V(U+22,Y+10,3634-T*22),4,5);
            }
        }
        for(double X:{1001.,1119.}){Sash(X,77,3877,86,115,5,false);Round(X,105,4007,48,50,12,Cap);}
        for(double S:{-1.,1.}){
            V Start(1060+S*350,94,3829);
            for(int J=1;J<=24;++J){
                const double T=J/24.;const V End(1060+S*350*(1.-T),94,3829+520*T*T*(3.-2.*T));
                Rod(Cap,Start,End,14,8);Rod(Zinc,Start+V(0,0,12),End+V(0,0,12),4,6);Start=End;
            }
        }
        Rod(Cap,V(1060,68,4230),V(1060,96,4230),55,24);Rod(DeepGlass,V(1060,96,4230),V(1060,99,4230),39,24);
        Box(Cap,906,1214,74,158,3850,3867);
        for(int J=0;J<=21;++J)Rod(Forged,V(913+14*J,154,3866),V(913+14*J,154,3953),1.7,4);
        Rod(Forged,V(906,154,3953),V(1214,154,3953),4,7);
    }
    // Existing roof survey provides the top faces. These soffits use the same diagonals.
    void WKS(){
        const V P[]={{-162718,23760,0},{-164947,23312,0},{-165379,25594,0},{-163145,26018,0}};
        if(FApp::CanEverRender())for(int J=0;J<6;++J){
            if(J==4)Frame(V(-158152,23901,0),V(-161166,23300,0));
            else if(J==5)Frame(V(-161166,23300,0),V(-161480,24875,0));
            else Frame(P[J],P[(J+1)%4]);
            auto Pane=[&](int M,double X0,double X1,double Y,double B,double T){
                Face(M,V(X0,Y,B),V(X1,Y,B),V(X1,Y,T),V(X0,Y,T),V::RightVector);
            };
            if(J>=4){
                const int Axes=J==4?20:10;
                const double Pitch=Span/Axes;
                Pane(DeepGlass,0,Span,4,2525,4442);
                for(int M=0;M<5;++M){
                    const double Z=2913.+M*306.;
                    Pane(RailBlue,0,Span,6,Z+31,Z+286);
                    Pane(Glass,0,Span,8,Z+76,Z+248);
                    Box(Alloy,-3,Span+3,2,19,Z,Z+34);
                    for(double D:{73.,248.})Pane(Alloy,0,Span,12,Z+D,Z+D+7);
                    if(J==4)for(int K=0;K<13;++K){
                        const double B=Z+45+18*K;
                        Pane(Zinc,6,Pitch*(11+M%4),14,B,B+9);
                        Pane(Zinc,Pitch*17,Span-7,14,B,B+9);
                    }
                }
                for(int U=0;U<=Axes;++U)Box(Alloy,U*Pitch-5,U*Pitch+5,3,22,2550,4441);
                if(J==4){
                    const double C=Pitch*15.5;
                    Box(Forged,C-1.6*Pitch,C+1.6*Pitch,19,51,2579,2961);
                    for(int I=-1;I<=1;++I){
                        const double U=C+I*Pitch;
                        Pane(I?Glass:DeepGlass,U-Pitch*.49,U+Pitch*.49,54,2605,2858);
                        Box(Alloy,U-Pitch*.5-3,U-Pitch*.5+3,50,64,2605,2860);
                        for(double Z:{2722.,2730.})Pane(Linen,U-71,U+71,58,Z,Z+3);
                    }
                    Box(Alloy,C+Pitch*1.5-3,C+Pitch*1.5+3,50,64,2605,2860);
                    Box(Alloy,C-3,C+3,54,64,2605,2859);
                    Pane(DeepGlass,C-Pitch*1.6,C+Pitch*1.6,55,2860,2959);
                    Letter(TEXT("59"),V(C,59,2910),48,FColor::White);
                }
                Box(Chalk,0,Span,2,23,4410,4445);
                continue;
            }
            const double W=Span/15.;
            Pane(DeepGlass,0,Span,5,2520,6305);
            Box(Forged,-4,Span+4,0,41,2945,2968);
            for(int K=0;K<10;++K){
                const double Z=2968.+332.*K;
                Pane(Glass,0,Span,23,Z+31,Z+280);
                for(double D:{82.,212.})Pane(Forged,0,Span,26,Z+D,Z+D+7);
                for(int U=0;U<15;++U)if((U*7+K*13+J)%11<2)Pane(Zinc,W*U,W*(U+1),25,Z+169,Z+280);
            }
            for(int K=0;K<=15;++K){
                const double X=K*W;
                Box(Forged,X-6,X+6,1,38,2966,6305);
                Pane(Zinc,X-4,X+4,8,2530,2946);
            }
        }
        Frame(P[0],P[1]);
        const double C=Span*.5;
        Block(C,57,2749,98,57,127);
        Rod(DeepGlass,V(C,12,2619),V(C,12,2845),108.,22);
        for(double Z:{2630.,2750.,2843.})Rod(Z==2750.?Alloy:Forged,V(C,12,Z),V(C,12,Z+8),110.,22);
        Box(Forged,C-430,C+430,1,131,2860,2948);
        Letter(TEXT("61"),V(C,133,2903),56,FColor(228,222,202));
        for(double S:{-1.,1.}){
            const double X=C+378*S,Y=S<0.?480.:780.,G=S<0.?2654.:2646.;
            Box(Forged,X-20,X+20,95,135,2590,2863);
            Block(X,115,2725,20,20,138);
            Box(Stone,X-105,X+105,300,950,2620,2708);
            const double U=C+229*S;
            Block(U,Y,G+45,24,24,48);
            Rod(Forged,V(U,Y,G-4),V(U,Y,G+83),26,16);
            Rod(Vermilion,V(U,Y-8,G+87),V(U,Y-6,G+94),27,16);
            FRandomStream R(S<0.?351:612);
            for(int I=0;I<240;++I){
                const V A(X+R.FRandRange(-93,93),R.FRandRange(313,938),2706);
                const V D=A+V(R.FRandRange(-29,29),R.FRandRange(-24,24),R.FRandRange(31,102));
                Face(I%3?Myrtle:Thyme,A,D+V(-17,0,-19),D,D+V(18,7,-24),V::RightVector);
            }
        }
    }
    void IbisCity(){
        Frame(V(-162724,44200,0),V(-161527,49800,0));
        Box(Stone,2730,3270,-57,57,2455,2477);
        for(double U:{2730.,3270.})Rod(Stone,V(U,0,2455),V(U,0,2477.6),57.,18);
        Box(Concrete,2750,3250,-49,49,2476.,2478.3);
        // Survey records a podium at 525.03 m. Keep that plinth inside the seven-sided hotel.
        const V H[]={{-163129,46983,0},{-163698,44302,0},{-164290,44287,0},{-164596,45796,0},
                     {-167444,45220,0},{-167702,46495,0},{-163389,47376,0}};
        V Q[7]; const V Up=V::UpVector;
        auto N=[&](int J){return V::CrossProduct(Up,H[(J+1)%7]-H[J]).GetSafeNormal();};
        Frame(V::ZeroVector,V::ForwardVector);
        for(int I=0;I<7;++I){
            const V A=N((I+6)%7),D=N(I);
            Q[I]=H[I]+Up*4230.-(A+D)*(42./(1.+V::DotProduct(A,D)));
        }
        Face(Slate,Q[3],Q[4],Q[5],Q[6],Up);
        Face(Slate,Q[3],Q[6],Q[0],Q[1],Up);
        Face(Slate,Q[3],Q[1],(Q[1]+Q[2])*.5,Q[2],Up);
        for(int I=0;I<7;++I){
            const int J=(I+1)%7;
            V A=H[I]+Up*4030.,D=H[J]+Up*4030.;
            Face(Stone,H[I]+Up*2350.,H[J]+Up*2350.,D,A,N(I));
            Face(Slate,A,D,Q[J],Q[I],N(I));
            if(FApp::CanEverRender())Face(Alloy,A+N(I)*2.,D+N(I)*2.,Q[J]+N(I)*2.,Q[I]+N(I)*2.,N(I));
        }
        Frame(H[0]+Up*2485.,H[1]+Up*2485.);
        for(int J=0;J<5;++J)Laurel(710.+J*330.,226.,420+J);
        if(!FApp::CanEverRender())return;
        for(int I=0;I<7;++I){
            Frame(H[I],H[(I+1)%7]);
            auto Panel=[&](int M,double L,double R,double Y,double B,double T){
                Face(M,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),V::RightVector);
            };
            Panel(Concrete,0,Span,2,2350,4030);
            if(I==4)continue;
            const int Bays[]={3,1,2,4,0,5,1};
            const bool Corner=I==6;
            const double W=Span/Bays[I];
            Panel(Terracotta,0,Span,5,2850,4024);
            for(int J=0;J<=4;++J)Box(Chalk,-4,Span+4,-2,29,2826+295*J,2851+295*J);
            for(int J=0;J<=Bays[I];++J)Box(Concrete,W*J-13,W*J+13,1,22,2469,4026);
            for(int J=0;J<Bays[I];++J){
                const double C=(J+.5)*W,R=FMath::Min(Corner?76.:150.,W*.5-29.);
                Box(Alloy,C-R-15,C+R+15,-133,9,4031,4290);
                Panel(Glass,C-R,C+R,11,4041,4274);
                Panel(Zinc,C-5,C+5,13,4041,4274);
                for(int K=0;K<4;++K){
                    const double Z=2851.+295*K;
                    Panel((K+J+I)%3?Glass:DeepGlass,C-R,C+R,8,Z,Z+270);
                    for(double U:{C-R,C,C+R})Box(Chalk,U-6,U+6,7,23,Z,Z+270);
                    for(double U=C-R+37.;U<C+R;U+=74.)Panel(Zinc,U-2,U+2,10,Z,Z+270);
                    Panel(Forged,C-R,C+R,26,Z+91,Z+97);
                    for(double U=C-R+10.;U<C+R;U+=17.)Panel(Zinc,U-1.1,U+1.1,25,Z,Z+93);
                    if(I==0 || Corner || (I==5 && K<2))for(int Row=0;Row<11;++Row){
                        const double B=Z+11.+23.*Row;
                        for(double U=J*W+30.+19.*(Row%2);U+20.<(J+1)*W-18.;U+=38.)
                            if(FMath::Abs(U+10.-C)>R+17.)Panel(Oxblood,U,U+20,6,B,B+10);
                    }
                }
                const double L=J*W+31.,D=(J+1)*W-31.;
                Panel(DeepGlass,L,D,6,2490,2785);
                Panel(ClearPane,L,D,11,2502,2785);
                for(int B=0;B<=4;++B){
                    const double U=FMath::Lerp(L,D,.25*B);
                    Box(Forged,U-4,U+4,3,17,2491,2790);
                }
                if(I==0){
                    Face(Thyme,V(L,18,2791),V(D,18,2791),V(D,181,2735),V(L,181,2735),Up);
                    Panel(Myrtle,L,D,181,2722,2735);
                    for(double U:{L+7.,C,D-7.})Rod(Alloy,V(U,19,2688),V(U,178,2731),2.4,6);
                }
                if(Corner){
                    Box(Chalk,15,Span-15,3,33,2786,2830);
                    Letter(TEXT("ibis STYLES"),V(C,34,2807),35,FColor(94,178,49));
                    for(double U:{C-11.,C+11.})Rod(Alloy,V(U,23,2574),V(U,23,2650),2.,6);
                }
            }
        }
    }
    void DepotEiger(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-165650,54807,0),V(-164418,51341,0));
        auto Plane=[&](int M,double X,double D,double W,double A,double B){
            Face(M,V(X-W,D,A),V(X+W,D,A),V(X+W,D,B),V(X-W,D,B),V::RightVector);
        };
        Box(Chalk,1,3639,0,71,2976,3067);
        Box(Lead,1,3640,67,103,3054,3074);
        for(int I=0;I<=10;++I){
            const double U=16.+361.*I;
            Box(Concrete,U-15,U+15,0,29,2402,2479);
            Box(Chalk,U-15,U+15,0,28,2479,2976);
            if(I==10)continue;
            const double C=U+180.5;
            Plane(Alloy,C,5,166.,2402,2977);
            for(int K=0;K<27;++K)Plane(Lead,C,7,165,2436+20*K,2438+20*K);
            Plane(DeepGlass,C,8,165,2558,2587);
            for(int K=-5;K<=5;++K)Plane(Grey,C+K*30.,10,3.,2558,2587);
            Box(Lead,U-10,U+10,28,38,2712,2731);
            auto Lintel=[&](int J){const double D=(J-4)*.25;return V(C+165.5*D,28,2970-23*D*D);};
            for(int J=0;J<8;++J){
                const V A=Lintel(J),B=Lintel(J+1);
                Face(Chalk,A,B,V(B.X,28,2977),V(A.X,28,2977),V::RightVector);
                Face(Grey,A,B,B-V(0,23,0),A-V(0,23,0),-V::UpVector);
            }
            Letter(*FString::FromInt(I+1),V(C-32,73,3003),24,FColor(26,31,35));
            if(I>0)Letter(*FString::Chr(TEXT("BERNMOBIL")[I-1]),V(C,12,2658),122,FColor(167,9,31));
            Box(Bronze,C-15,C+15,62,84,2979,3006);
            Rod(Lead,V(C,76,2990),V(C,5,2940),2.5,5);
        }
        Rod(Grey,V(2182,42,2410),V(2182,42,2992),7.,8);
        Rod(Grey,V(2182,42,2992),V(2182,94,3061),7.,8);
        for(double X:{492.,1808.,3160.}){
            const V A(X-122,-140,3066),B(X+122,-140,3066),C(X,-140,3139),D(0,-1740,0);
            Face(Glass,A,B,C+V(1,0,0),C-V(1,0,0),V::RightVector);
            for(const V& P:{A,B}){
                Face(Glass,P,P+D,C+D,C,V::UpVector);
                for(int J=0;J<=6;++J)Rod(Alloy,P+D*(J/6.),C+D*(J/6.),3.,4);
            }
            Rod(Alloy,C,C+D,4.,4);
        }
        Frame(V(-164429,51374,0),V(-163057,51876,0));
        Box(WornPlaster,1,Span,-1,9,2406,3106);
        Box(Lead,1,Span,0,26,3106,3120);
        for(int J=0;J<10;++J){
            const double U=120.+136.*J;
            Box(Grey,U-46,U+46,9,18,2528,2997);
            Plane(DeepGlass,U,19,38,2540,2978);
            for(int K=1;K<4;++K)Plane(Alloy,U,20,39,2540+K*110,2545+K*110);
            Box(Cap,U-54,U+54,8,29,2520,2534);
        }
        Frame(V(-163057,51876,0),V(-162278,49709,0));
        Box(PaintedPlaster,0,Span,-2,8,2420,3114);
        Box(Zinc,-2,Span+2,-2,28,3101,3120);
        Box(Concrete,0,Span,8,13,2420,2485);
        for(double U:{528.,1368.}){
            Box(Grey,U-385,U+385,8,22,2450,2949);
            Box(Forged,U-362,U+362,22,26,2445,2920);
            for(int X=-3;X<=3;++X)for(int J=0;J<5;++J){
                const double Z=2484.+85.*J;
                Plane(J==0?Lead:DeepGlass,U+X*101.,27,46.,Z,Z+77.);
            }
            Box(Lead,U-394,U+394,15,34,2941,2957);
            for(double S:{-1.,1.})Box(Alloy,U+S*338.-26,U+S*338.+26,27,29,2646,2652);
            Rod(Vermilion,V(U,27,2535),V(U,30,2535),23.,16);
            Rod(SbbBlue,V(U,30,2535),V(U,31,2535),18.,16);
            Rod(Vermilion,V(U-15,32,2550),V(U+15,32,2520),2.8,6);
        }
        Box(Forged,2040,2202,9,22,2460,2691);
        for(int J=0;J<12;++J)Plane(Grey,2121,24,78,2460+19*J,2477+19*J);
        Box(Alloy,2180,2184,24,34,2550,2619);
        // The green meeting point marker has two angled faces at the central pier.
        for(double S:{-1.,1.}){
            Frame(V(-163057,51876,0),V(-162278,49709,0));
            const V Start=At(V(948,62,3031));
            Frame(Start,At(V(948+56,62-40*S,3031)));
            const double Mid=34*S;
            Box(Alloy,Mid-34,Mid+34,-5,0,-40,40);
            Box(Myrtle,Mid-32,Mid+32,0,1,-38,38);
            for(double X:{-1.,1.})for(double Z:{-1.,1.}){
                const V C(Mid,2,4),D(X,0,Z),W(-Z,0,X);
                Face(Chalk,C+D*15-W*1.4,C+D*25-W*1.4,C+D*25+W*1.4,C+D*15+W*1.4,V::RightVector);
                Face(Chalk,C+D*11-W*.1,C+D*18-W*5,C+D*18+W*5,C+D*11+W*.1,V::RightVector);
            }
            for(int J=-1;J<=1;++J){
                const double U=Mid+6.*J;
                Rod(Chalk,V(U,1,8),V(U,3,8),2.3,14);
                Plane(Chalk,U,3,2.,-3,5);
            }
            Letter(TEXT("Vorhof Garage 1"),V(Mid,2,-29),6.2,FColor::White);
        }
    }
    // Monbijou. Wire heights sampled from the same terrain as the road layers.
    inline static const V MonbiWire[]={
        {-122811,58100,2111},{-122396,61500,2080},{-121993,64800,2071},
        {-121615,67900,2056},{-121261,70800,2041},{-120932,73500,2045},
        {-120529,76800,2053},{-120078,80500,2055},{-119700,83600,2057},
        {-119212,87600,2070},{-118797,91000,2101},{-118370,94500,2225},
        {-117842,98000,2418},{-117574,100200,2550},{-117232,103000,2715},
        {-117028,104500,2794},{-116761,106000,2860},{-116227,109000,2996},{-115711,111900,3124}
    };
    void MonbijouLine(int First,int Last){
        Frame(V::ZeroVector,V::ForwardVector);
        for(int I=First;I<=Last;++I){
            const V P=MonbiWire[I];
            if(I>First){
                const V A=MonbiWire[I-1];
                for(double D:{-197.,197.}){
                    const V L=A+V(D,0,565),R=P+V(D,0,565),M=(L+R)*.5-V(0,0,8);
                    Rod(Forged,L,M,1.45,5);Rod(Forged,M,R,1.45,5);
                }
            }
            if(I==First && I)continue;
            const double S=(I==0 || I==2 || I==3 || I==5 || I==10 || (I>=15 && I<=17))?-1.:1.;
            const V B=P+V(S*596,0,0),H=B+V(0,0,676),Tip=P+V(-S*239,0,601);
            Block(B.X,B.Y,B.Z+313,9,9,347);
            if(!FApp::CanEverRender())continue;
            Rod(PowderSteel,B-V(0,0,36),H,9,9);Rod(Zinc,B-V(0,0,32),B+V(0,0,52),12,9);
            Rod(Forged,B+V(0,0,601),Tip,4.5,6);Rod(Lead,H,Tip,2,6);
            for(double D:{-197.,197.}){
                Rod(Zinc,P+V(D,0,565),P+V(D,0,601),2.3,5);
                for(double Z:{580.,587.,594.})Rod(Forged,P+V(D,0,Z),P+V(D,0,Z+3),5.5,6);
            }
            if(I%2){
                Rod(PowderSteel,P+V(0,0,601),P+V(0,0,586),3.,6);
                Rod(Graphite,P+V(0,0,586),P+V(0,0,580),27.,18);
                Rod(LitShade,P+V(0,0,580),P+V(0,0,577),22.,18);
            }
        }
    }
    void MonbijouStop(bool South){
        const TCHAR* Name=South?TEXT("Wander"):TEXT("Sulgenau");
        const V C=South?V(-116227,109000,2996):V(-121620.9,67850,2056);
        const V T=V(South?.178:.122,1.,0.).GetSafeNormal(),West(-T.Y,T.X,0);
        const double G=South?.046:-.005;
        auto Ground=[&](double U,double D){
            const V Q=C+T*U+West*D;
            return V(Q.X,Q.Y,C.Z+G*(Q.Y-C.Y));
        };
        const double U=South?1000.:0.;
        const V A=Ground(U,-610.);
        Frame(A,A+T*100.);
        const double Grade=G*T.Y;
        // The canopy stays level while the bench plinths follow the street.
        Block(0,0,116,428,6,140);
        Block(-424,66,119.-424.*Grade,5,66,121);
        Block(0,80,265,452,104,10);
        const double BinHeight=G*(-488.*T.Y+46.*West.Y);
        Block(-488,46,BinHeight+49.,19,19,50);
        if(!South)Block(-860,20,-860.*Grade+48,31,23,49);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        if(Draw){
            // Brushed bin with a dark aperture, rolled rim and a separate rain hood.
            auto Bin=[&](double Z){return V(-488,46,BinHeight+Z);};
            Rod(Graphite,Bin(-3),Bin(28),8,10);
            Rod(Zinc,Bin(22),Bin(80),18,16);
            Rod(BridgeSteel,Bin(77),Bin(81),19,16);
            Rod(Recess,Bin(81),Bin(81.5),16,16);
            for(double S:{-1.,1.}){
                const V Stem(S*16,-6,0);
                Rod(Alloy,Bin(74)+Stem,Bin(96)+Stem,2.,6);
            }
            Rod(Alloy,Bin(95),Bin(99),20,16);
            if(!South){
                // Two faces of a hinged cafe board north of the timetable.
                for(double S:{-1.,1.}){
                    auto Board=[&](double X,double Z){return V(-860+X,20+S*(24.-.225*Z),Z-860.*Grade);};
                    const V N=V(0,S,.225).GetSafeNormal();
                    Face(Myrtle,Board(-28,17),Board(28,17),Board(28,94),Board(-28,94),N);
                    for(double X:{-28.,28.})Rod(Oak,Board(X,-1),Board(X,96),2.6,6);
                    for(double Z:{17.,94.})Rod(Oak,Board(-28,Z),Board(28,Z),2.5,6);
                    for(int J=0;J<5;++J){
                        const double Z=72.-10.*J;
                        Rod(Chalk,Board(-19,Z)+N,Board(2+(J*7)%12,Z)+N,1.,4);
                        Rod(Chalk,Board(14,Z)+N,Board(20,Z)+N,.95,4);
                    }
                }
                Letter(TEXT("CAFÉ"),V(-860,28,85-860.*Grade),10,FColor(244,225,198));
            }
            Box(PowderSteel,-452,452,-24,-12,248,265);
            Box(Vermilion,-452,452,184,187,265,273);
            Box(Lead,-452,452,184,188,248,265);
            Box(Honey,-335,335,177,184,247,250);
            Letter(Name,V(-318,189,256),15,FColor::White);
            Letter(TEXT("9   Wankdorf Bahnhof"),V(285,189,256),13,FColor::White);
            // The local shuttle shares the east-side shelter with the tram.
            if(Host->GetNetMode()==NM_Standalone){
                Box(RailBlue,-131,131,188,190,246,266);
                Letter(South?TEXT("19   Sulgenau"):TEXT("19   Wander"),V(0,191,256),16,FColor::White);
                Box(PowderSteel,19,122,4,11,130,205);
                Box(Chalk,22,119,11,12,133,202);
                Box(RailBlue,22,119,12,13,182,202);
                Letter(TEXT("BUS   19"),V(70,14,192),14,FColor::White);
                Box(RailBlue,104,107,12,13,145,170);
                for(double Z:{145.,170.})Rod(RailBlue,V(105.5,13,Z),V(105.5,14,Z),4.,14);
                Letter(Name,V(65,14,170),12,FColor(23,43,70));
                Letter(South?TEXT("Sulgenau"):TEXT("Wander"),V(65,14,145),12,FColor(23,43,70));
            }
            for(int J=-3;J<=3;++J){
                const double X=141.*J;
                Box(PowderSteel,X-5,X+5,-6,6,X*Grade-13,255);
                Box(PowderSteel,X-4,X+4,-24,186,243,255);
                Rod(Zinc,V(X,3,202),V(X,86,244),2.6,6);
                if(J==3)continue;
                const double L=X+5.,R=X+136.;
                const V P(X,-20,255),Q(X+141,-20,255),D(0,204,9),Drop(0,0,1);
                Face(ShopPane,P,Q,Q+D,P+D,V::UpVector);
                Face(ShopPane,P-Drop,Q-Drop,Q+D-Drop,P+D-Drop,-V::UpVector);
                Rod(Alloy,P,P+D,3.5,6);
                if(J==2) Rod(Alloy,Q,Q+D,3.5,6);
                Box(ClearPane,L,R,-1,1,24.+(X+70.)*Grade,244);
                for(double Z:{99.,106.})Box(Chalk,L,R,-1.6,1.6,Z,Z+2.2);
                for(int K=0;K<8;++K){
                    const double P0=L+6.+K*15.7;
                    Box(K%2?Chalk:Graphite,P0,P0+8,-1.8,1.8,124,132);
                }
                for(double Z:{55.,222.})for(double X0:{L+3.,R-3.})
                    Rod(Alloy,V(X0,-2.6,Z),V(X0,2.6,Z),2.3,6);
            }
            Box(ClearPane,-425,-422,6,128,22.-424.*Grade,244);
            for(int K=0;K<8;++K)
                Box(K%2?Graphite:Chalk,-425.8,-421.2,11+K*15,19+K*15,124,132);
            Box(PowderSteel,-428,-420,128,137,-424.*Grade-12,250);
            Box(Zinc,-412,-299,2,9,68,198);Box(Chalk,-407,-304,9,10,73,193);
            Box(Vermilion,-407,-304,10,11,176,193);
            Letter(TEXT("9   Bernmobil"),V(-356,12,184),10,FColor::White);
            for(int K=0;K<14;++K){
                const double Z=81.+6.5*K;
                Box(K%4?Grey:Lead,-397,-329+4*(K%5),10,11,Z,Z+1.7);
            }
        }
        for(double X:{-130.,130.}){
            const double H=X*Grade;
            Block(X,40,H+22,123,26,29);
            if(!Draw)continue;
            for(double D:{X-86.,X+86.})Box(Concrete,D-16,D+16,15,65,D*Grade-11,H+39);
            for(int K=0;K<6;++K)Box(WalnutSeat,X-123,X+123,14+9*K,22+9*K,H+39,H+45);
            for(int K=0;K<3;++K)Box(WalnutSeat,X-123,X+123,10,16,H+59+9*K,H+67+9*K);
            for(double D:{X-87.,X+87.}){
                Rod(PowderSteel,V(D,12,H+39),V(D,8,H+87),3.5,6);
                Rod(Zinc,V(D,16,H+68),V(D,62,H+68),2.6,6);
                Rod(Zinc,V(D,62,H+68),V(D,62,H+45),2.6,6);
            }
        }
        const V Sales=Ground(U+645.,-590.);
        Frame(Sales,Sales+T*100.);TicketMachine(Name,Host->GetNetMode()==NM_Standalone?TEXT("19"):TEXT("9"));
        const V Post=Ground(South?-480.:1830.,575.);
        Frame(Post,Post-T*100.);
        Block(0,0,144,29,12,154);Block(95,8,44,22,22,51);
        if(!Draw)return;
        Box(Graphite,-29,29,-12,12,-13,297);
        Box(Vermilion,-30,30,-13,13,264,297);
        Letter(Name,V(0,14,280),11,FColor::White);
        Letter(TEXT("9"),V(0,13,231),34,FColor::White);
        Letter(TEXT("Wabern"),V(0,13,203),10,FColor::White);
        Box(Chalk,-25,25,12,13,109,187);
        for(int J=0;J<12;++J)Box(J%4?Grey:Oxblood,-21,13+2*(J%4),13,14,115+6*J,117+6*J);
        Rod(Zinc,V(95,8,-12),V(95,8,91),21,16);
        Rod(Recess,V(95,8,91),V(95,8,92),16,16);
        for(double H:{7.,78.,89.})Rod(Forged,V(95,8,H),V(95,8,H+2.),21.6,16);
    }
    void Eigerplatz(){
        Frame(V::ZeroVector,V::ForwardVector);
        const V West[]={{-158775,59148,2799},{-158127,61519,2863},{-157774,61422,2863},{-158423,59051,2799}};
        const V East[]={{-158048,57529,2799},{-157322,60103,2799},{-156355,60259,2831},{-155721,58901,2831},
                        {-156157,58687,2831},{-156709,59791,2831},{-157052,59734,2831},{-157721,57440,2799}};
        const V Drop(0,0,21);
        auto Rim=[&](const V* P,int N){
            for(int J=0;J<N;++J){
                const V A=P[J],B=P[(J+1)%N],D=B-A;
                Face(Canvas,A,B,B-Drop,A-Drop,V(-D.Y,D.X,0));
                Rod(Zinc,A-Drop,B-Drop,2.,5);
            }
        };
        Rim(West,4); Rim(East,8);
        auto Ceiling=[&](const V* P,int I,int J,int K,int L){
            Face(Chalk,P[I]-Drop,P[J]-Drop,P[K]-Drop,P[L]-Drop,-V::UpVector);
        };
        Ceiling(West,1,2,3,0);Ceiling(East,1,6,7,0);Ceiling(East,6,1,2,5);Ceiling(East,2,3,4,5);
        const V Beams[]={{-158599,59099,2799},{-157951,61471,2863},{-157885,57485,2799},
                         {-157187,59918,2799},{-156532,60025,2831},{-155939,58794,2831}};
        const double Paving[3][5]={{2428,2439,2442,2444,2456},{2422,2421,2412,2424,2440},{2436,2426,2415,2410,2404}};
        for(int Side=0;Side<3;++Side){
            const V A=Beams[Side*2],B=Beams[Side*2+1];
            Frame(V(A.X,A.Y,0),V(B.X,B.Y,0));
            for(int J=0;J<5;++J){
                if(Side==2 && J%2)continue;
                const double F=.1+.2*J,X=Span*F,Z=Paving[Side][J],Top=FMath::Lerp(A.Z,B.Z,F)-1.;
                Rod(Forged,V(X,0,Z-8),V(X,0,Top),10,12);
                Rod(Zinc,V(X,0,Z-4),V(X,0,Z+17),13,12);
                Block(X,0,(Z+Top)*.5,9,9,(Top-Z)*.5);
                for(double S:{-1.,1.}){
                    const double H=Top-(Side==1 && J>2?16.:26.);
                    Rod(Linen,V(X-81,92*S,H),V(X+81,92*S,H+(Side==0?4.:0.)),2.9,6);
                }
            }
            const double Y=Side==0?-1.:1.;
            for(int J=0;J<(Side==2?1:2);++J){
                const double X=Span*(Side==2?.3:.2+.4*J),Z=Paving[Side][J*2+1];
                Box(ClearPane,X-196,X+196,-3,3,Z+31,Z+240);
                Block(X,0,Z+130,196,3,111);
                for(double T:{-193.,193.})Box(Zinc,X+T-2,X+T+2,-4,4,Z+23,Z+243);
                for(double H:{116.,122.,241.})Box(H>150.?Zinc:Chalk,X-195,X+195,-4,4,Z+H,Z+H+2.);
                const double Back=Y*32.;
                Box(Forged,X-154,X+154,Back-25,Back+25,Z-16,Z+40);
                for(int J2=-3;J2<=3;++J2){const double V0=Back+J2*7.;Box(WornWood,X-156,X+156,V0-3,V0+3,Z+40,Z+45);}
                Block(X,Back,Z+20,154,25,24);
                Box(Alloy,X-34,X+34,-6,6,Z+139,Z+222);Box(Chalk,X-31,X+31,-7,7,Z+141,Z+220);
                for(int L=0;L<14;++L)Box(L%4?Grey:Lead,X-26,X+21+3*(L%3),-7.6,7.6,Z+148+L*5,Z+149+L*5);
                Rod(Zinc,V(X+185,Back,Z-9),V(X+185,Back,Z+90),19,18);
                Rod(Recess,V(X+185,Back,Z+90),V(X+185,Back,Z+91),14,16);
            }
            if(Side<2){
                const V Base=At(V(Span*.80,0,Side==0?2447.:2431.)),Dir=Along*Y;
                Frame(Base,Base+Dir*100.);TicketMachine(TEXT("Eigerplatz"),TEXT("3"));
            }
        }
        Frame(V(-158565,57120,0),V(-157273,61847,0));
        for(double U:{-170.,170.})Rod(Forged,V(0,U,2984),V(Span,U,3012),1.6,6);
        for(double D:{285.,Span-181.}){
            const double Z=D<500?2408.:2482.;
            for(double S:{-1.,1.}){
                const double Y=S*588.;
                Rod(Forged,V(D,Y,Z-20),V(D,Y,Z+792),8.,10);Block(D,Y,Z+361,8,8,392);
                Rod(Lead,V(D,Y,Z+741),V(D,0,Z+644),2.,6);
                Rod(Forged,V(D,S*170,2984+28.*D/Span),V(D,S*170,Z+672),1.5,5);
                Rod(Forged,V(D,S*286,Z+659),V(D,S*286,Z+692),2.,6);
                Rod(Linen,V(D,S*286,Z+651),V(D,S*286,Z+659),22,14);
            }
        }
    }
    void SitemInsel(){
        const V A(-180087,-14732,0),B(-187629,-11328,0),C(-185806,-7283,0),D(-177040,-11940,0);
        Frame(V(-184314,-14108,4323),V(-185068,-13768,4323));TicketMachine(TEXT("Inselplatz"),TEXT("12"));
        Box(Forged,-313,-167,-9,10,247,302);
        Box(Recess,-308,-172,10,12,250,299);
        Letter(TEXT("12  Zentrum Paul Klee"),V(-240,13,285),12,FColor(255,183,63));
        Letter(TEXT("via Bahnhof"),V(-240,13,263),10,FColor(255,183,63));
        Bench(SLRegion::Seats[26],1.,V(-7542,3404,0));
        Frame(A,B);
        Box(Slate,-146,Span,-354,-340,4120,4842);
        Face(Slate,V(-151,-352,4840),V(Span,-352,4840),V(Span,0,4840),V(0,0,4840),-V::UpVector);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Sheet=[&](int M,double L,double R,double Y,double Z,double T){
            Face(M,V(L,Y,Z),V(R,Y,Z),V(R,Y,T),V(L,Y,T),V::RightVector);
        };
        auto Skin=[&](V P,V Q,int N,bool Street){
            Frame(P,Q);
            const double W=Span/N,H=Street?-331.:6.;
            if(!Street)Box(Concrete,0,Span,-4,5,3820,4352);
            for(int I=0;I<N;++I){
                const double L=I*W,R=L+W;
                Sheet(I%4?Glass:DeepGlass,L,R,H,Street?4250:4348,4843);
                Box(Forged,L-4,L+4,H-5,H+17,Street?4250:4340,4840);
                Sheet(ClearPane,L,R,H+12,Street?4260:4350,4840);
                for(int J=0;J<4;++J){
                    const double Z=4840.+455.*J;
                    Sheet((I+3*J)%7==0?DeepGlass:Glass,L,R,7,Z,Z+455);
                    if((I+J*3)%5==1)Sheet(RailShade,L+8,R-9,10,Z+207+(I%3)*57,Z+417);
                    for(int K=1;K<3;++K)Sheet(Lead,L+K*W/3.-2,L+K*W/3.+2,13,Z,Z+423);
                }
                Box(Alloy,L-3,L+3,1,30,4838,6670);
            }
            Sheet(ClearPane,0,Span,22,4840,6660);
            for(int J=0;J<=4;++J){
                const double Z=4840.+455.*J;
                Box(Lead,-5,Span+5,0,24,Z-42,Z-3); Box(Alloy,-8,Span+8,0,31,Z-6,Z+4);
            }
            Box(Zinc,-8,Span+8,0,31,6664,6708);
        };
        Skin(B,C,12,false);Skin(C,D,28,false);Skin(D,A,11,false);Skin(A,B,23,true);
        Sheet(Glass,-145,0,-331,4250,4840);
        for(int I=0;I<21;++I){
            const double X=270.+373.*I;
            Box(Lead,X,X+3,-335,-8,4834,4839);
            if(I%2)Box(Honey,X+30,X+144,-154,-141,4834,4839);
        }
        Box(Forged,2530,3120,-317,-278,4665,4758);
        Letter(TEXT("sitem-insel"),V(2825,-275,4711),61,FColor::White);
        for(double X:{2540.,2682.,2824.,2966.,3108.}){
            Box(Alloy,X-4,X+4,-328,-291,4310,4665);
            if(X<3108.)Box(Chalk,X,X+137,-294,-290,4477,4483);
        }
        Box(CopperShade,7470,7770,-310,-270,4280,4680);
        Letter(TEXT("sitem"),V(7620,-267,4580),52,FColor::White);
    }
    void Rosengarten(){
        // South-west frontage and the restaurant's existing eaves in the survey.
        Frame(V(66123,-48593,0),V(67167,-46738,0));
        // Extend over the shallow dip in the north. Ten treads drop to the lower garden.
        Box(Stone,-335,0,15,165,6720,6810);
        for(int I=0;I<10;++I){
            const double X=2128.+32.*I,H=6794.-16.*I;
            Box(Stone,X,X+32,15,223,6550,H);
            Box(Grey,X+27,X+32,18,220,H+.05,H+.38);
        }
        for(double Y:{21.,218.}){
            const V A(2128,Y,6898),B(2448,Y,6738),Mid=(A+B)*.5;
            Rod(Zinc,A,B,3.6);Rod(Forged,A-V(0,0,38),B-V(0,0,38),2.3);
            Block(Mid.X,Mid.Y,Mid.Z-51,V::Dist(A,B)*.5,4,46,B-A);
            for(int I=0;I<=5;++I){
                const V Top=FMath::Lerp(A,B,I*.2);
                Rod(Forged,Top-V(0,0,114),Top,3.2,7);
            }
        }
        // Clearance between the first row of chair legs and the wall stays above 120 cm.
        for(int I=0;I<6;++I)Block(177.+354.66*I,176,6847,89,37,37);
        for(int I=0;I<=6;++I)Block(I*354.66,289,6969,5,7,112);
        Block(1064,150,6620,1064,150,190);Block(1064,292,6834,1064,9,24);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(Masonry,0,2128,-3,300,6430,6810);
        Box(Concrete,0,2128,282,301,6809,6853);Box(Cap,-2,2130,278,305,6853,6858);
        Box(Canvas,-365,2487,313,339,7064,7087.5);
        Box(Concrete,-365,2487,1,335,7081,7086.5);
        Box(DeepGlass,0,2128,2,7,6810,7067);
        for(int I=0;I<=12;++I){
            const double X=I*177.33;
            Box(Forged,X-3,X+3,7,13,6810,7086);
            if(I%2==0)Box(Forged,X-5,X+5,282,296,6858,7086);
            if(I<12){
                Box(Oak,X+3,X+174,7,12,7005,7011);
                Box(ClearPane,X+4,X+173,13,14,6826,7004);
                Box(Cap,X,X+176,298,305,6771,6780);
                Box(Grey,X,X+1.8,300,302,6490,6771);
                if(I%3==1){
                    Box(Lead,X+76,X+82,301,302,6620,6754);
                    Box(Lead,X+80,X+87,301,302,6681,6754);
                }
            }
        }
        for(int I=0;I<6;++I){
            const double X=177.+354.66*I;
            Box(WornWood,X-43,X+43,139,212,6881,6885);
            Rod(Forged,V(X,176,6810),V(X,176,6881),5);
            Rod(Forged,V(X,176,6810),V(X,176,6813),21,14);
            for(double S:{-1.,1.}){
                const double U=X+68*S;
                Box(Terracotta,U-19,U+19,153,198,6852,6856);
                for(double Y:{156.,195.}){
                    Rod(Forged,V(U+18*S,Y,6810),V(U+22*S,Y,6898),1.6,5);
                    Rod(Forged,V(U-16*S,Y,6810),V(U-16*S,Y,6852),1.6,5);
                }
                for(double Z:{6868.,6879.,6890.})Box(Terracotta,U+21*S-2,U+21*S+2,152,199,Z,Z+7);
            }
            if(I%2==0)Herbs(X,291,6858,54,I+1);
            Rod(Zinc,V(X,203,7084),V(X,203,7043),1.4,5);
            Rod(Linen,V(X,203,7030),V(X,203,7043),10,14);
        }
    }
    void Marzilibahn(){
        Frame(V(-72519,7618.5,0),V(-66630.5,14747.5,0));
        auto Rail=[](double U,double D,double H){return V(U,D,3835.-(U+360.)*3220./9970.+H);};
        auto Fork=[](double J){
            const double Q=FMath::Clamp((12.-FMath::Abs(J-25.))/9.,0.,1.);
            return 122.*Q*Q*(3.-2.*Q);
        };
        auto Band=[&](int Id,V A,V B,double W,double Z){
            const V R(0,W,0),H(0,0,Z);
            Face(Id,A-R,A+R,B+R,B-R,V::UpVector);
            Face(Id,A-R-H,B-R-H,B+R-H,A+R-H,-V::UpVector);
            for(double S:{-1.,1.})Face(Id,A+R*S,B+R*S,B+R*S-H,A+R*S-H,R*S);
        };
        for(int I=0;I<50;++I){
            const double A=185.*I,B=A+185.,F=Fork(I),G=Fork(I+1);
            if(I<42){
                for(double S:{-1.,1.}){
                    Band(Slate,Rail(A,S*(F+85),-17),Rail(B,S*(G+85),-17),8,46);
                    Band(Zinc,Rail(A,S*(F+123),-10),Rail(B,S*(G+123),-10),31,8);
                    Rod(Zinc,Rail(A,S*(F+151),-17),Rail(A,S*(F+151),99),2.6,6);
                    for(double H:{46.,98.})Rod(Zinc,Rail(A,S*(F+151),H),Rail(B,S*(G+151),H),2.2,6);
                }
                for(int K=0;K<4;++K){
                    const double U=A+K*46.25,D=104.+FMath::Lerp(F,G,K*.25);
                    Box(Lead,U-5,U+5,-D,D,Rail(U,0,-32).Z,Rail(U,0,-11).Z);
                }
            }
            for(double S:{-1.,1.}){
                Rod(Bronze,Rail(A,S*(F+10),-4),Rail(B,S*(G+10),-4),.9,5);
                if(S<0. && F==0. && G==0.)continue;
                const double R=FMath::Sqrt(1.+FMath::Square((G-F)/185.));
                for(double T:{-42.5,42.5})
                    Band(Forged,Rail(A,S*F+T*R,0),Rail(B,S*G+T*R,0),2.5*R,12);
            }
        }
        const V Fall(1,0,-3220./9970.);
        for(int I=0;I<14;++I){
            const double U=(I+.5)*555.;
            Block(U,0,Rail(U,0,-21).Z,293,150+Fork(U/185.),21,Fall);
        }
        for(double U:{680.,1920.,3150.,4230.,5460.,6810.,7480.}){
            const double H=Rail(U,0,-54).Z,D=85.+Fork(U/185.);
            Box(Slate,U-23,U+23,-D-11,D+11,H-30,H+11);
            for(double S:{-1.,1.}){
                const double Y=S*D*.72;
                Box(Slate,U-12,U+12,Y-12,Y+12,H-715,H-25);
                Rod(Zinc,V(U,Y,H-102),V(U,S*D,H-20),6.,6);
            }
        }
        Box(Slate,7756,7760,-150,150,1009,Rail(7758,0,-7).Z);
        Band(Slate,Rail(7758,0,-7),Rail(9252,0,-7),150.,171.);
        for(double S:{-1.,1.})for(int I=0;I<40;++I){
            const double U=7770.+I*37.,Y=S*115,H=Rail(U,Y,7).Z;
            Box(Slate,U,U+37,Y-34,Y+34,H-30,H);
        }
        // Static passing scene. Both car floors stay level on a pitched undercarriage.
        for(double S:{-1.,1.}){
            const double D=122.*S,H=Rail(4625,0,95).Z;
            Block(4625,D,H+92,209,92,117);
            for(double Y:{D-81,D+81}){
                const V A(4417,Y,H),B(4833,Y,H);
                Face(Chalk,A,B,Rail(4833,Y,7),Rail(4417,Y,7),V(0,Y-D,0));
            }
            Box(Chalk,4823,4833,D-81,D+81,H-148,H);
            Box(Chalk,4417,4427,D-81,D+81,H-17,H);
            Box(Vermilion,4417,4833,D-92,D+92,H,H+208);
            Box(Chalk,4412,4838,D-94,D+94,H+208,H+215);
            for(double T:{-1.,1.}){
                const double X=4625.+211.*T,Y=D+94.*T;
                for(double V0:{D-42.,D+42.})Box(Glass,X-4,X+4,V0-38,V0+38,H+90,H+198);
                for(double U:{4476.,4577.,4673.,4774.})Box(Glass,U-46,U+46,Y-3,Y+3,H+81,H+193);
                for(double U:{4526.,4625.,4724.})Box(Lead,U-1,U+1,Y-3,Y+3,H+3,H+202);
            }
            Rod(Zinc,Rail(7770,151*S,-8),Rail(7770,151*S,100),3.,7);
            Frame(At(V(4834,D,H+60)),At(V(4834,D-100,H+60)));
            Letter(TEXT("Marzili-Bern"),V::ZeroVector,14.,FColor(255,204,66));
            Letter(TEXT("D M B"),V(0,0,-31),13.,FColor(255,204,66));
            Frame(V(-72519,7618.5,0),V(-66630.5,14747.5,0));
        }
        Box(Slate,-843,10,-261,261,3610,3647);
        Box(RailBlue,-890,26,-279,279,4205,4248);
        Box(DeepGlass,-5,7,-255,255,3648,4204);
        Box(Recess,5,11,-112,112,3665,4055);
        for(double S:{-1.,1.}){
            const double Y=264.*S,L=S>0.?-1115.:-880.;
            Box(Slate,-471,-439,S*203-16,S*203+16,2900,3614);
            Box(Glass,L,9,Y-6,Y+6,3647,4205);
            for(double H:{3650.,3775.,3900.,4025.,4150.})Box(Zinc,L,12,Y-9,Y+9,H,H+6);
            for(double U=0;U>L;U-=170.)Box(Zinc,U-3,U+3,Y-10,Y+10,3645,4205);
            Box(Zinc,6,16,S*113-5,S*113+5,3644,4210);
        }
        Box(Recess,9235,9250,-120,120,686,1091);
        Box(Stone,9248,10054,248,530,604,1060);
        Box(Stone,9248,9260,247,530,1058,1265);
        Face(Chalk,V(9248,530,1060),V(10054,530,1060),V(10054,530,1067),V(9248,530,1274),V::RightVector);
        Frame(At(V(10050,525,710)),At(V(10050,-247,710)));
        Box(Chalk,-5,778,7,14,-50,345);
        Box(Oak,-29,807,21,68,337,354);
        Box(Recess,32,366,14,17,-11,222);
        for(double X:{34.,131.,265.,363.})Box(Chalk,X-4,X+4,16,24,-12,224);
        for(double U:{37.,268.}){
            Box(DeepGlass,U,U+92,17,19,-10,208);
            Face(ShopPane,V(U,21,3),V(U+92,21,3),V(U+92,21,208),V(U,21,208),V::RightVector);
            for(double Z:{4.,101.,201.})Box(Chalk,U,U+92,17,23,Z,Z+5);
        }
        Box(Chalk,31,367,17,26,211,223);
        Letter(TEXT("DRAHTSEILBAHN"),V(200,19,267),36,FColor(159,111,75));
        for(double X:{457.,570.,683.}){
            Box(Forged,X-46,X+46,14,25,64,194);
            Box(X==457.?Vermilion:Honey,X-43,X+43,24,27,69,191);
            if(X==457.)Face(Canvas,V(X-35,28,130),V(X,28,86),V(X+35,28,130),V(X,28,174),V::RightVector);
            else{
                const double S=X==570.?1.:-1.;
                for(double Q:{-1.,1.})Rod(Q>0?RailBlue:Vermilion,V(X-37*S,31,82+Q*8),V(X+37*S,31,175+Q*8),5,5);
            }
        }
        Rod(Forged,V(461,14,265),V(461,29,265),34,24);
        Rod(Chalk,V(461,28,265),V(461,31,265),31,24);
        for(int J=0;J<12;++J){
            const V R(FMath::Cos(J*PI/6.),0,FMath::Sin(J*PI/6.)),C(461,32,265);
            Rod(Forged,C+R*25,C+R*29,1.,5);
        }
        for(double T:{(8.+13./60.)*PI/6.,13.*PI/30.}){
            const V C(461,34,265);
            Rod(Forged,C,C+V(-FMath::Sin(T),0,FMath::Cos(T))*(T>PI?16.:23.),1.6,5);
        }
    }
    void MarziliRing(){
        Frame(V(-52200,20000,0),V(-52100,20000,0));
        const double RingZ[]={263,261,262,261,262,264,265,259,257,258,260,260,261,261,260,264};
        auto Rim=[&](int I,double R,double Delta){
            return V(R*FMath::Cos(I*PI/8.),R*FMath::Sin(I*PI/8.),RingZ[I%16]+Delta);
        };
        for(int I=0;I<16;++I){
            const V P=Rim(I,366,9),Q=Rim(I+1,366,9),K(0,0,16);
            Face(Concrete,P,Q,Q-K,P-K,V(P.X,P.Y,0));
            Face(I%3?Grey:Cap,P,Q,Rim(I+1,344,9),Rim(I,344,9),V::UpVector);
            const V A=Rim(I,344,9),B=Rim(I+1,344,9);
            Face(Lead,A,B,B-K,A-K,V(-P.X,-P.Y,0));
            Face(Lime,A,B,(B-V(0,0,285))*.002+V(0,0,287),(A-V(0,0,285))*.002+V(0,0,287),V::UpVector);
            Rod(Lead,P,A,1.1,4);
        }
        // Fixed line marker on the Aarstrasse side of the junction.
        Frame(V(-50860,16408,0),V(-50804.5,16324.8,0));
        Block(0,0,381,6,6,145);
        Rod(Concrete,V(0,0,231),V(0,0,243),14,14);
        Rod(Zinc,V(0,0,242),V(0,0,528),5.5,9);
        Box(Forged,-31,31,3,9,350,456);Box(Canvas,-29,29,9,10,352,454);
        for(int I=0;I<16;++I){
            const double Z=359.+I*5.5;
            Box(I%4?Grey:Oxblood,-25,I%3?24.:16.,10,10.5,Z,Z+1.6);
        }
        Box(Canvas,-65,65,2,11,470,527);Box(Vermilion,-65,-21,11,12,470,527);
        Letter(TEXT("30"),V(-43,13,498),23,FColor::White);
        Letter(TEXT("Dalmazibrücke"),V(22,12,513),10.4,FColor(35,35,34));
        Letter(TEXT("Bahnhof"),V(22,12,488),14,FColor(35,35,34));
    }
    void Tierpark(){
        // The bank path runs below the garden. Keep the open ends of the terrace accessible.
        Frame(V(-22250,144750,402),V(-21350,144990,402));
        Box(Stone,0,Span,-14,14,-12,83); Box(Concrete,-1,Span+1,-15,15,-10,84);
        Box(WornWood,-3,Span+3,-19,19,84,91);
        for(int I=1;I<10;++I){
            const double X=I*Span/10.;
            Box(Grey,X-.6,X+.6,14.9,15.5,0,83);
            if(I%2==1){
                Herbs(X,28,58,54,400+I);
                for(double T:{X-37,X+37}){
                    Rod(Forged,V(T,14,57),V(T,43,57),1.6,5);
                    Rod(Forged,V(T,14,33),V(T,38,57),1.6,5);
                }
            }
        }
        for(double X:{19.,Span*.5-67.,Span-19.}){
            Rod(Forged,V(X,0,89),V(X,0,157),3.2,10);
            Rod(Zinc,V(X,0,148),V(X,0,157),8,14);
            for(int I=0;I<10;++I){
                auto Globe=[&](int J,int K){
                    const double A=PI*(J+.005)/10.01,H=PI*K/7.;
                    return V(X,0,171)+17.*V(FMath::Sin(A)*FMath::Cos(H),FMath::Sin(A)*FMath::Sin(H),FMath::Cos(A));
                };
                for(int J=0;J<14;++J){const V P=Globe(I,J); Face(Linen,P,Globe(I+1,J),Globe(I+1,J+1),Globe(I,J+1),P-V(X,0,171));}
            }
        }
        Box(WornWood,530,668,49,59,47,194); Box(Myrtle,535,663,59,60,53,188);
        for(double X:{539.,659.}){Box(WornWood,X-4,X+4,50,58,-10,54);}
        Block(599,55,94,65,6,98);
        Letter(TEXT("Dählhölzli"),V(599,61,161),20,FColor(255,244,208));
        Letter(TEXT("Tagesmenu"),V(599,61,121),13,FColor::White);
        Letter(TEXT("Kaffee   Glace"),V(599,61,81),12,FColor::White);
        for(double Z:{142.,101.})Box(Chalk,552,646,60,60.5,Z,Z+1.2);
        for(const V Seat:{V(-22150,144330,404.4),V(-21750,144500,403.4),V(-21400,144660,404.1)}){
            Bistro(Seat,14,true);
            Bistro(Seat+V(-76,-24,0),16,false); Bistro(Seat+V(74,20,0),192,false);
            Bistro(Seat+V(22,-76,0),107,false);
        }
    }
    // Sections in bridge coordinates (chainage, half width, absolute grade), in centimetres.
    inline static const V MonbijouDeck[]={
        {-2650,1175,1908},{-1800,1175,1898},{0,1175,1877},{8275,1175,1842},
        {16875,1175,1882},{25475,1175,1925},{33750,1175,1967},{35500,960.38,1982.19},{36400,850,1990}
    };
    inline static const V DalmaziDeck[]={
        {0,400,374},{270,400,386.76},{550,400,400},{2500,400,430},{3700,400,438},
        {5900,400,440},{7100,400,440},{7155,400,438.47},{7280,400,435},{7425,400,428}
    };
    void ValleyBridge(bool High){
        if(High)Frame(V(-81930,75476,0),V(-48226,73707,0));
        else Frame(V(-49000,21400,0),V(-42300,24600,0));
        const V* Profile=High?MonbijouDeck:DalmaziDeck;
        const int N=High?UE_ARRAY_COUNT(MonbijouDeck):UE_ARRAY_COUNT(DalmaziDeck);
        const double First=Profile[0].X,Last=Profile[N-1].X,Kerb=High?700.:240.;
        const double Rise=High?14.:8.,Depth=High?47.:34.;
        auto Section=[&](double X){
            int I=1;while(I<N-1 && X>Profile[I].X)++I;
            const V A=Profile[I-1],B=Profile[I];return FMath::Lerp(A,B,(X-A.X)/(B.X-A.X));
        };
        auto AtGrade=[&](double X,double Y,double Z){return V(X,Y,Section(X).Z+Z);};
        auto Edge=[&](double X){return Rise*FMath::Clamp(FMath::Min(X-First,Last-X)/(High?850.:270.),.001,1.);};
        auto Paint=[&](double X,double E,double Lo,double Hi,double Z,int Mat){
            Face(Mat,AtGrade(X,Lo,Z),AtGrade(E,Lo,Z),AtGrade(E,Hi,Z),AtGrade(X,Hi,Z),V::UpVector);
        };
        // Match the road skin to the same segmented collision deck as the footways.
        for(int I=1;I<N;++I){
            const V A=Profile[I-1],B=Profile[I]; const double X=A.X,E=B.X;
            Paint(X,E,-Kerb,Kerb,0,Slate); Paint(X,E,-Kerb,Kerb,.36,Asphalt);
            Face(Concrete,AtGrade(X,-A.Y,-Depth),AtGrade(E,-B.Y,-Depth),AtGrade(E,B.Y,-Depth),AtGrade(X,A.Y,-Depth),-V::UpVector);
            for(double S:{-1.,1.}){
                const V Outer=AtGrade(X,S*A.Y,Edge(X)),End=AtGrade(E,S*B.Y,Edge(E));
                const V L=AtGrade(X,S*Kerb,Edge(X)),R=AtGrade(E,S*Kerb,Edge(E));
                const V Lift(0,0,.4),Trim(0,S*16,0);
                Face(Stone,L,R,End,Outer,V::UpVector);
                Face(Concrete,L+Lift,R+Lift,End+Lift,Outer+Lift,V::UpVector);
                Face(Grey,L+Lift*2.,R+Lift*2.,R+Trim+Lift*2.,L+Trim+Lift*2.,V::UpVector);
                Face(Cap,L,R,AtGrade(E,S*Kerb,0),AtGrade(X,S*Kerb,0),V(0,-S,0));
                Face(Concrete,Outer,End,AtGrade(E,S*B.Y,-Depth),AtGrade(X,S*A.Y,-Depth),V(0,S,0));
                const double Stripe=High?S*12.:0.;
                if(High || S>0)Paint(X,E,Stripe-6,Stripe+6,.85,Chalk);
                for(double U=FMath::CeilToDouble((X-205.)/500.)*500.;U<E;U+=500.){
                    const double P=FMath::Max(X,U),Q=FMath::Min(E,U+205.);
                    if(Q<=P || !High)continue;
                    Paint(P,Q,S*350.-6,S*350.+6,.85,Chalk);
                    if(P>=-1800 && Q<=33750.)Paint(P,Q,S*920.-6,S*920.+6,Rise+1.,TrafficYellow);
                }
                // A continuous sloped guard collider per run, with a galvanised top rail and flat bars.
                const double Start=FMath::Max(X,High?First+80.:200.),Stop=FMath::Min(E,High?Last-80.:7180.);
                if(Stop<=Start)continue;
                const V P=AtGrade(Start,S*(Section(Start).Y-9.),Edge(Start));
                const V Q=AtGrade(Stop,S*(Section(Stop).Y-9.),Edge(Stop)),Dir=Q-P,Mid=(P+Q)*.5;
                Block(Mid.X,Mid.Y,Mid.Z+54,Dir.Size()*.5+1,6,54,Dir);
                for(double H:{11.,107.})Rod(Zinc,P+V(0,0,H),Q+V(0,0,H),H>50?5.6:3.3,6);
                const int Bars=FMath::Max(1,FMath::RoundToInt((Stop-Start)/15.));
                for(int J=0;J<Bars;++J){
                    const V Pos=P+Dir*(double(J)/Bars);
                    if(J%12==0){Rod(Zinc,Pos,Pos+V(0,0,106),4,4);continue;}
                    const V Base=Pos+V(0,0,10),Top=Pos+V(High?-10.:0.,0,107);
                    for(double Sign:{-1.,1.}){
                        const V W(1.3,0,0),D(0,Sign*.8,0);
                        Face(Zinc,Base-W+D,Base+W+D,Top+W+D,Top-W+D,V(0,Sign,0));
                    }
                }
            }
        }
        for(double X:{First,Last}){
            const V Q=Section(X);const V L(X,-Q.Y,Q.Z),R(X,Q.Y,Q.Z);
            Face(Concrete,L,R,R-V(0,0,Depth),L-V(0,0,Depth),V(X==First?-1.:1.,0,0));
        }
        if(High){
            for(double S:{-1.,1.})for(int I:{1,2,N-2,N-1}){
                const V L=Profile[I-1],R=Profile[I];
                auto Point=[&](V Q,double Z){return V(Q.X,S*(Q.Y-2),Z);};
                const double Base=I<=2?1570.:1735.;
                Face(Concrete,Point(L,L.Z-Depth),Point(R,R.Z-Depth),Point(R,Base),Point(L,Base),V(0,S,0));
            }
        }
        const double West=High?75.:550.,East=High?33675.:6845.;
        const double Half=High?410.:154.,Web=High?268.:111.,BaseDepth=High?323.:90.;
        auto Haunch=[&](double X){
            double Gap=FMath::Min(FMath::Abs(X-(High?8275.:2520.)),FMath::Abs(X-(High?25475.:4875.)));
            if(High)Gap=FMath::Min(Gap,FMath::Abs(X-16875.));
            return BaseDepth+(High?85.:50.)*FMath::Square(FMath::Max(0.,1.-Gap/(High?2700.:880.)));
        };
        // Closed twin box girders; the soffit deepens over each pier.
        const int Divisions=High?100:48;
        for(int I=0;I<Divisions;++I){
            const double L=FMath::Lerp(West,East,double(I)/Divisions),R=FMath::Lerp(West,East,double(I+1)/Divisions);
            for(double S:{-1.,1.}){
                const double Y=S*Half;
                auto Foot=[&](double X,double T){return AtGrade(X,Y+T*(Web-19.),-Haunch(X));};
                Face(Concrete,Foot(L,-1),Foot(R,-1),Foot(R,1),Foot(L,1),-V::UpVector);
                for(double T:{-1.,1.})Face(Concrete,AtGrade(L,Y+T*Web,-Depth),AtGrade(R,Y+T*Web,-Depth),Foot(R,T),Foot(L,T),V(0,T,0));
                if(I%4==0){
                    Rod(Lead,AtGrade(L,Y+S*(Web+3),-Depth+1),Foot(L,S)+V(0,3*S,12),2.1,5);
                }
            }
        }
        for(double X:{West,East}){
            const double Z=Section(X).Z;
            if(High){
                Box(Concrete,X-65,X+65,-774,774,Z-326,Z-30);
                for(double Y:{-Half,Half})Box(Forged,X-43,X+43,Y-123,Y+123,Z-347,Z-319);
            }else Box(Stone,X-64,X+64,-390,390,-70,Z-17);
        }
        if(High){
            for(double X:{8275.,16875.,25475.}){
                const double Z=Section(X).Z,Bottom=X<9000.?290.:X>24000.?200.:250.;
                for(double S:{-1.,1.}){
                    const double Y=S*Half;
                    Box(Stone,X-67,X+67,Y-184,Y+184,Bottom,Z-401);
                    Box(Concrete,X-68,X+68,Y-185,Y+185,Bottom-4,Z-399);
                    Box(Concrete,X-94,X+94,Y-240,Y+240,Z-480,Z-403);
                    for(double J:{-1.,1.})Box(Grey,X+J*69-1,X+J*69+1,Y-103,Y-99,Bottom,Z-480);
                }
            }
            for(double X=1210.;X<33200.;X+=3400.){
                for(double S:{-1.,1.}){
                    const V Post=AtGrade(X,S*729,Rise);
                    Rod(Zinc,Post,Post+V(0,0,864),7.6,9); Rod(Lead,Post,Post+V(0,0,55),13,9);
                    Block(X,Post.Y,Post.Z+320,9,9,320);
                    const V Tip=AtGrade(X,S*283,773);
                    Rod(Forged,Post+V(0,0,811),Tip,1.35,5);
                    Rod(Forged,Tip,AtGrade(X,0,773),1.35,5);
                    Rod(Zinc,Tip,Tip+V(0,0,-9),26,14); Rod(Linen,Tip-V(0,0,8),Tip-V(0,0,14),18,14);
                }
            }
        }else{
            for(double X:{2520.,4875.}){
                const double Z=Section(X).Z;
                Box(Slate,X-48,X+48,-291,291,-98,Z-134);
                Box(Concrete,X-49,X+49,-292,292,-102,Z-133);
                for(double S:{-1.,1.})Rod(Concrete,V(X,S*291,-99),V(X,S*291,Z-132),49,16);
            }
            for(double X:{575.,6780.})for(double S:{-1.,1.}){
                const V Post=AtGrade(X,S*378,Rise);
                Rod(Forged,Post,Post+V(0,0,352),5.5,10);
                Rod(Linen,Post+V(0,0,350),Post+V(0,0,390),15,16);
                Rod(Zinc,Post+V(0,0,389),Post+V(0,0,398),21,16);
            }
            for(int I=-3;I<=3;++I)Paint(6500,6800,I*63.-18,I*63.+18,1.22,TrafficYellow);
            const double H=Section(1210.).Z;
            Box(SbbBlue,1140,1280,-390,-384,H+35,H+98);
            Letter(TEXT("Aare"),V(1210,-382,H+67),28,FColor::White);
        }
    }
    // Local centimetres in the east (river) frame, with the four terrain samples from region.bin.
    inline static const V DampfPoles[]={{180,267,284.48},{711,267,284.77},{1435,267,280.71},{2175,267,277.85}};
    // Terrace coordinates in the local south-wall frame. Z values sampled at
    // table centre, rear and forward chair so all three follow the ground.
    struct FDZSeat {double X,Y,Z,A,B;};
    inline static constexpr FDZSeat DZGast[]={
        {-745,342,305.52,309.74,301.30},
        {-340,360,307.97,311.92,304.17},
        {185,272,335.87,335.89,335.85},
        {-960,712,278.01,280.65,275.37},
        {-585,686,287.26,289.90,284.62}
    };
#include "SLMillDetail.inl"
    void Dampfzentrale(){
        if(!FApp::CanEverRender())return;
        auto Panel=[&](int Id,double L,double R,double Y,double Z,double H){
            Face(Id,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        // The uncooked editor can expose the temporary checkerboard on a cold texture cache.
        // Use warm cast stone there. A cooked build may also use the installed aged plaster.
        const bool AgedBase=FPlatformProperties::RequiresCookedData() &&
            SLRegion::Usable(FindObject<UMaterialInterface>(nullptr,TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall")));
        auto Wall=[&](double Base,double Top,int Seed){
            Box(Chalk,-2,Span+2,-5,10,Base,Top);
            if(AgedBase)PlasterSkin(WornPlaster,0,Span,11,Base,398,309);
            else {
                Panel(Cap,0,Span,11,Base,398);
                Panel(Lime,0,Span,12,378,391);
                for(double U=29;U<Span-10.;U+=147.){
                    Panel(Bronze,U,U+.85,12.6,Base,390);
                    Panel(Lime,U+1,U+2.4,12.6,Base,390);
                }
            }
            Box(Cap,0,Span,10,21,391,405);
            // Keep the first courses darker. The cook and editor both have a
            // non-textured fallback if the matching brick package is absent.
            Panel(KilnRed,0,Span,11,405,Top-4.);
            Panel(OchreBrick,0,Span,11.6,405,434);
            FRandomStream Kiln(7259+Seed);
            for(double Z=449.;Z<Top-14.;Z+=30.){
                for(int J=0;J<int(Span/290.);++J){
                    const double A=FMath::FloorToDouble(Kiln.FRandRange(0.f,float(Span-54))/26.)*26.;
                    Panel(OchreBrick,A,A+(J%3?25.:51.),12,Z,Z+8.);
                }
            }
            for(double X:{15.,Span-15.}){
                Box(Cap,X-16,X+16,11,26,389,Top-4);
                for(double Z=420;Z<Top-24;Z+=43.)Box(Terracotta,X-17,X+17,25,28,Z,Z+10);
            }
        };
        auto Light=[&](double X,double W,double Sill,double Spring,int Columns,int Rows,bool Round,int Bay=-1){
            const double L=X-W,R=X+W;
            Panel(Recess,L-6,R+6,17,Sill-4,Spring+3);
            Panel(FactoryGlass,L,R,20,Sill,Spring);
            if(Bay>=2)MillPane(X,W,Sill,Spring,Columns,Rows,Bay);
            if(Round){
                auto Arc=[&](double K,double Radius,double Y){
                    const double A=PI*K/14.;
                    return V(X+Radius*FMath::Cos(A),Y,Spring+Radius*FMath::Sin(A));
                };
                for(int K=0;K<14;++K){
                    const V A=Arc(K,W,20),B=Arc(K+1,W,20);
                    Face(FactoryGlass,A,B,V(B.X,20,Spring-.1),V(A.X,20,Spring-.1),V::RightVector);
                    Face(K%4?Terracotta:Linen,Arc(K+.06,W,33),Arc(K+.94,W,33),Arc(K+.94,W+16,33),Arc(K+.06,W+16,33),V::RightVector);
                    Face(Cap,Arc(K,W,19),Arc(K+1,W,19),Arc(K+1,W,33),Arc(K,W,33),V(X,19,Spring)-A);
                    Rod(Forged,Arc(K,W-2,23),Arc(K+1,W-2,23),2.,5);
                    if(K==3 || K==6 || K==8 || K==11)Rod(Forged,V(X,25,Spring),Arc(K,W-3,25),1.6,5);
                }
            }else Box(Terracotta,L-13,R+13,12,32,Spring,Spring+12);
            for(double A:{L-5,R+5})Box(Cap,A-5,A+5,12,31,Sill-4,Spring);
            for(int I=0;I<=Columns;++I){
                const double A=L+2*W*I/Columns;
                Box(Forged,A-1.5,A+1.5,20,28,Sill,Spring);
            }
            for(int J=1;J<=Rows;++J){
                const double H=FMath::Lerp(Sill,Spring,double(J)/Rows);
                Panel(J%3?Lead:Forged,L,R,28.5,H-1.9,H+1.9);
            }
            Box(Bay<0?Cap:GraniteBase,L-17,R+17,11,44,Sill-12,Sill);
            Panel(Lime,L-16,R+16,44.5,Sill-5,Sill-.7);
            Panel(Bronze,L-8,R+8,14,Sill-18,Sill-12);
        };
        Frame(V(-58290,67334,0),V(-56581,67609,0));
        Wall(270,1301,17);
        const double SouthGlass[]={290.,475.,760.,960.,1235.,1450.};
        for(int I=0;I<6;++I)Light(SouthGlass[I],68,418,692,3,5,true,10+I);
        for(int K=0;K<5;++K){
            const double X=375.+240*K;
            Light(X,64,925,1148,3,4,false);
            const double Lower=K==1?1125.:K==2?1108.:K==3?965.:1036.+9.*K;
            Panel(Oxblood,X-63,X+63,31,Lower,1147);
            for(double Z=Lower;Z<1145.;Z+=12.)Panel(Terracotta,X-63,X+63,32,Z,Z+2.);
            if(K==3){
                const V A(X-65,33,Lower),B(X+65,33,Lower),D(0,85,-58);
                Face(Linen,A,B,B+D,A+D,V::UpVector);
                Face(Chalk,A+D,B+D,B,A,-V::UpVector);
                Rod(Oxblood,A+D,B+D,3.,5);
                for(const V& Q:{A,B})Rod(Bronze,Q-V(0,6,42),Q+D,1.8,5);
            }
        }
        Face(Chalk,V(0,10,1301),V(Span,10,1301),V(1090,10,1774),V(721,10,1774),V::RightVector);
        for(int I=0;I<30;++I){
            const double H=1305.+15.*I,T=(H-1301.)/473.;
            Panel(I%8?Cap:Terracotta,721.*T,Span-(Span-1090.)*T,11,H,H+(I%8?.9:3.));
        }
        for(double X:{438.,1352.})Light(X,49,1316,1430,2,3,true);
        for(double X:{769.,899.,1029.})Light(X,46,1356,1587,2,4,false);
        Box(Cap,679,1123,10,46,1329,1348);
        // Brick segmental head over the three central lights.
        auto Header=[](double T,double D){
            const double U=(T-9.)/9.;
            return V(899+219*U,30,1601+67*(1.-U*U)+D);
        };
        for(int J=0;J<18;++J)
            Face(J==8||J==9?Cap:Terracotta,Header(J+.04,0),Header(J+.96,0),Header(J+.96,20),Header(J+.04,20),V::RightVector);
        // Follow the surveyed half-hipped roof, including the 93 cm projecting soffit.
        const V Lip[]={{0,93,1301},{642,93,1724},{1168,93,1724},{1811,92,1301}};
        for(int J=0;J<3;++J){
            const V A=Lip[J],B=Lip[J+1],H(0,0,19),D(0,85,19);
            Face(Oak,A-H,B-H,B,A,V::RightVector);
            Face(Oak,A-H,B-H,B-D,A-D,-V::UpVector);
            Rod(Bronze,A,B,5.,7);
            for(int I=0;I<4;++I){
                const V Q=FMath::Lerp(A,B,(I+.5)/4.)-H;
                Rod(Oak,Q-V(0,89,0),Q,7.,6);
                Rod(Oak,Q-V(0,86,81),Q-V(0,21,0),6.,6);
            }
        }
        for(double X:{58.,1670.}){
            const V A(X,35,1202);
            Rod(Zinc,V(X,35,288),A,6,8);
            Rod(Zinc,A,V(X,86,X<100.?1327.:1376.),6,8);
            for(int J=0;J<5;++J)Rod(Forged,V(X,10,406+J*166),V(X,38,406+J*166),8,6);
        }
        // Extend the canopy with the western terrace trellis and a suspended lamp cable.
        Rod(Forged,V(-1040,520,284),V(-1040,520,635),5.,8);
        Box(Oak,-1050,-80,476,527,610,624);
        Box(Oak,-1050,-80,9,29,626,639);
        for(int I=0;I<=10;++I){
            const double U=-1040.+96.*I;
            Rod(Oak,V(U,16,632),V(U,514,618),4.4,6);
        }
        for(int I=0;I<12;++I){
            const double U=-1040.+80.*I;
            const double T=I/12.,S=(I+1)/12.;
            const V Cable(U,521,606-138*T*(1.-T));
            const V End(U+80,521,606-138*S*(1.-S));
            Rod(Forged,Cable,End,1.1,5);
            if(I%2){
                Rod(Lead,Cable,Cable-V(0,0,9),2.4,6);
                Rod(Honey,Cable-V(0,0,19),Cable-V(0,0,9),5.2,14);
            }
        }
        for(const auto& Seat:DZGast){
            const V Footing(Seat.X,Seat.Y,Seat.Z);
            Rod(Forged,Footing-V(0,0,4),Footing+V(0,0,5),21.,16);
            Rod(Lead,Footing,Footing+V(0,0,72),4.,7);
            Rod(Bronze,Footing+V(0,0,69),Footing+V(0,0,73),44.,18);
            Rod(Chalk,Footing+V(0,0,73),Footing+V(0,0,75),43.,18);
        }
        MillCourt();
        Box(Forged,651,1064,503,516,529,586);
        Box(Brass,651,1064,516,518,529,533);
        Letter(TEXT("SELF SERVICE"),V(857,518,564),32,FColor(248,238,210));
        Letter(TEXT("BAR & TAKE AWAY"),V(857,518,542),12,FColor(219,213,188));
        Box(Oak,398,1202,205,296,287,418);
        for(int J=0;J<50;++J){
            const double U=400.+16.*J;
            Panel(J%6?Bronze:Lead,U,U+1.5,297,288,417);
        }
        Box(Lead,390,1210,198,305,418,422);
        Box(Cap,390,1210,198,305,422,428);
        Rod(Brass,V(403,311,363),V(1194,311,363),3,7);
        for(double U:{408.,795.,1189.})Rod(Brass,V(U,292,363),V(U,312,363),3,7);
        // River elevation. The high windows run down into the former machine room.
        Frame(V(-56581,67609,0),V(-56064,64408,0));
        Wall(215,1345,5);
        for(int J=0;J<9;++J){
            const double A=Span*(J+.5)/9.;
            if(J==0 || J==1 || J==8){
                Light(A,79,441,704,3,5,true);
                Light(A,79,852,1104,3,4,true);
            }else{
                Light(A,103,504,1084,4,9,true,J);
                Box(Terracotta,A-173,A-155,13,42,386,1314);
            }
        }
        for(double X:{57.,706.,Span-103.}){
            Rod(Zinc,V(X,44,277),V(X,44,1260),6.,8);
            Rod(Zinc,V(X,44,1260),V(X,79,1295),6.,8);
            for(double H=424;H<1250;H+=206)Rod(Forged,V(X,44,H),V(X,44,H+6.),7.,8);
        }
        Rod(Oak,V(-90,79,1294),V(Span+4,77,1291),10,8);
        for(double X=98;X<Span;X+=115.)Rod(Oak,V(X,8,1239),V(X,79,1295),6,6);
        // Dormer cheeks return into the surveyed tile plane (z ~= 1353 - .658*y).
        Box(Chalk,195,705,-369,10,1284,1538);
        for(double X:{305.,450.,595.})Light(X,55,1328,1518,2,4,false);
        for(double S:{-1.,1.}){
            const V A(450+S*286,68,1538),B(450+S*106,68,1638),D(0,531,0);
            Face(Oak,A,B,B-D,A-D,V::UpVector);
            Face(Oak,A-D,B-D,B,A,-V::UpVector);
            Face(Lime,A-V(0,58,0),B-V(0,58,0),V(B.X,10,1536),V(A.X,10,1536),V::RightVector);
            Rod(Bronze,A,B,8,7);
            Rod(Bronze,A,A-D,7,7);
        }
        Box(Oak,344,556,-463,68,1626,1638);
        Panel(Lime,344,556,10.5,1536,1627);
        // The square louvred roof lantern above the turbine hall.
        Box(Lime,1955,2195,-389,-146,1434,1735);
        Box(Bronze,1932,2218,-412,-123,1718,1743);
        Box(Forged,2002,2148,-339,-194,1743,1831);
        for(int I=0;I<4;++I)Box(Zinc,1994,2156,-347,-186,1751+I*19,1756+I*19);
        auto Rim=[](int J,double W,double H){return V(2075+(J==0||J==3?-W:W),-266+(J<2?-W:W),H);};
        for(int I=0;I<4;++I){
            const int K=(I+1)%4;
            Face(Bronze,Rim(I,107,1828),Rim(K,107,1828),Rim(K,5,1911),Rim(I,5,1911),V::UpVector);
        }
        Rod(Brass,V(2075,-266,1905),V(2075,-266,1949),6,14);
        // Suspended fabric above the cafe. Anchor the outer edge inside the terrace.
        for(const V& P:DampfPoles){
            Rod(Forged,P-V(0,0,4),P+V(0,0,326),3.4,7);
            Rod(Brass,P+V(0,0,322),P+V(0,0,330),5,14);
        }
        for(int K=0;K<3;++K){
            const V A=DampfPoles[K]+V(0,0,312),B=DampfPoles[K+1]+V(0,0,312);
            const V RailA(A.X,66.,A.Z+27.),RailB(B.X,66.,B.Z+27.);
            Rod(Forged,RailA,RailB,3.2,7);
            for(double X:{360.,662.,1080.,1441.,1801.,2162.}){
                if(X<A.X || X>=B.X)continue;
                const V Pivot=FMath::Lerp(RailA,RailB,(X-A.X)/(B.X-A.X));
                Box(BridgeSteel,X-9,X+9,10,46,Pivot.Z-35,Pivot.Z+8);
                Rod(Zinc,V(X,45,Pivot.Z),Pivot,2.6,6);
                Rod(Forged,V(X,45,Pivot.Z-31),Pivot,2.1,6);
                for(double H:{-28.,3.})Rod(Alloy,V(X,46,Pivot.Z+H),V(X,47.4,Pivot.Z+H),1.9,6);
            }
            auto Rib=[&](double T,bool Outer){
                V Q=FMath::Lerp(A,B,T);
                if(!Outer)return FMath::Lerp(RailA,RailB,T);
                Q.Z-=39.*4.*T*(1.-T);
                return Q;
            };
            for(int J=0;J<10;++J){
                const double T=J*.1,U=(J+1)*.1;
                const V P=Rib(T,false),Q=Rib(T,true),R=Rib(U,true),S=Rib(U,false);
                Face(Canvas,P,Q,R,S,V::UpVector);
                Face(Canvas,S,R,Q,P,-V::UpVector);
                Rod(Bronze,Q,R,1.7,5);
                if(J==2 || J==7){
                    Rod(Lead,Q,Q-V(0,0,8),1.35,5);
                    Rod(Forged,Q-V(0,0,8),Q-V(0,0,11),5.5,8);
                    Rod(LitShade,Q-V(0,0,11),Q-V(0,0,18),3.65,8);
                }
            }
        }
        Frame(V(-60009,67054,0),V(-58290,67329,0));
        Wall(268,797,3);
        MillEntrance();
        for(double X:{165.,675.})Light(X,58,408,568,3,4,true);
        for(double X:{988.,1484.})Light(X,82,405,585,3,4,true);
        // The garden hatch sits below the old steel fanlight.
        Light(1236,81,323,584,3,5,true);
        for(double X:{1195.,1277.})Box(GreenCedar,X-39,X+39,29,33,307,391);
        Box(Forged,1233,1239,20,37,318,584);
        Rod(Brass,V(1249,41,427),V(1249,41,461),1.7,7);
        for(double Z:{427.,461.})Rod(Brass,V(1249,25,Z),V(1249,41,Z),1.5,6);
        Box(Cap,-6,Span+6,12,46,751,784);
        Rod(Zinc,V(30,44,285),V(30,44,784),5.,7);
        Frame(V(-59876,66223,0),V(-60009,67054,0));
        Wall(267,797,6);
        MillServiceWing();
        Light(574,85,398,674,3,4,false);
        Panel(Forged,73,350,24,308,650);
        for(int I=0;I<6;++I)for(int K=0;K<4;++K){
            const double U=82+43*I,Z=367+K*68;
            Panel(FactoryGlass,U,U+38,28,Z,Z+62);
        }
        Box(Cap,56,371,14,37,650,671);
        Box(Lead,78,347,25,33,312,366);
        Box(Lead,206,216,28,37,321,648);
        for(double X:{192.,230.}){
            Rod(Brass,V(X,45,408),V(X,45,457),2.1,7);
            for(double H:{408.,457.})Rod(Brass,V(X,22,H),V(X,45,H),2.1,7);
        }
        Box(Bronze,376,444,10,31,462,534);
        Letter(TEXT("DZ"),V(410,32,498),39,FColor(242,229,199));
        for(double U:{59.,762.}){
            Rod(Forged,V(U,8,723),V(U,97,723),3.,7);
            Rod(Forged,V(U,8,685),V(U,85,723),2.,7);
            Rod(Honey,V(U,91,694),V(U,91,716),8.,14);
            Rod(Lead,V(U,91,714),V(U,91,724),16.,14);
        }
        Box(Cap,-12,Span+12,-2,58,749,781);
        Box(Lead,47,789,22,33,805,897);
        Letter(TEXT("DAMPFZENTRALE"),V(418,34,851),79,FColor(248,239,210));
        for(double U:{51.,309.,548.,783.}){
            Rod(Forged,V(U,38,781),V(U,38,898),2.,5);
            Rod(Forged,V(U,38,898),V(U,-76,781),2.,5);
        }
    }
    void Marzilibad(){
        using namespace SLRegion::Aare;
        Frame(Badi,Badi+BadiAxis*5000.);
        auto BathSlab=[&](double X,double Y,double A,double B){
            Box(Slate,X,Y,A,B,231,274);
            Face(Concrete,V(X,A,274.5),V(Y,A,274.5),V(Y,B,274.5),V(X,B,274.5),V::UpVector);
        };
        for(const auto& P:Pools){
            const double L=P.L,R=P.R,A=P.A,B=P.B;
            BathSlab(P.X,L,P.C,P.D);BathSlab(R,P.Y,P.C,P.D);
            BathSlab(L,R,P.C,A);BathSlab(L,R,B,P.D);
            Face(Ridge,V(L,A,268),V(R,A,268),V(R,B,268),V(L,B,268),V::UpVector);
            for(double S:{-1.,1.}){
                const double U=S<0.?L-14:R+14,D=S<0.?A-14:B+14;
                Box(Chalk,U-14,U+14,A-28,B+28,274.6,275);
                Box(Chalk,L,R,D-14,D+14,274.6,275);
                Box(Zinc,U-4,U+4,A-28,B+28,275,275.5);
                Box(Zinc,L,R,D-4,D+4,275,275.5);
            }
        }
        for(int I=0;I<8;++I){
            const double D=-116+208*I;
            Block(-139,D,303,32,31,30);
            Box(Chalk,-170,-153,D-29,D+29,274,323);
            Box(Canvas,-171,-107,D-30,D+30,320,333);
            Box(RailBlue,-170,-108,D-29,D+29,333,334);
            if(I)for(int J=0;J<25;++J){
                const double X=-100+J*200;
                Rod(J<3||J>=22?Vermilion:J%2?Chalk:SbbBlue,V(X,D-104,268),V(X+200,D-104,268),5,6);
            }
        }
        Box(Slate,-849,-743,1710,1830,274,546);
        Box(Slate,-1200,-686,1680,1860,545,568);
        Box(Chalk,-1199,-687,1681,1859,568,568.5);
        Box(Slate,-737,-650,1220,1280,274,360);
        Box(Slate,-1190,-607,1218,1282,360,368);
        Box(RailShade,-1189,-608,1219,1281,368,369);
        for(int I=0;I<15;++I){
            const double X=-686.+I*30.,H=568.-I*19.6;
            Box(Slate,X,X+30,1680,1860,273,H);
            Box(Alloy,X+26,X+30,1682,1858,H,H+.4);
        }
        for(double D:{1686.,1854.}){
            for(int J=0;J<=8;++J){
                const double X=-1006+J*92.,Z=568.-FMath::Max(0.,X+686.)*19.6/30.;
                Rod(Zinc,V(X,D,Z-7),V(X,D,Z+94),2.5);
            }
            Rod(Zinc,V(-1006,D,662),V(-686,D,662),3);
            Rod(Zinc,V(-686,D,662),V(-236,D,368),3);
            Block(-846,D,615,160,3,47);
        }
        Frame(V(-54024,60312,0),V(-59609,59393,0));
        Box(Lead,0,5650,1,114,475,487);
        for(int I=0;I<47;++I){
            const double X=64.+120*I;
            Box(WornWood,X-58,X+58,2,8,237,475);
            Box(Chalk,X-50,X+50,8,13,269,467);
            for(int J=0;J<8;++J)Box(Grey,X-43,X+43,13,16,403+J*7,406+J*7);
            Box(Forged,X+29,X+44,13,19,345,350);
            if(I%2==0)Rod(WornWood,V(X,8,428),V(X,100,476),5,4);
        }
    }
    void Marzili(){
        auto Access=[&](V P,int N){
            Frame(P,P+V(100,0,0));
            const double Rise=(P.Z-68.)/N, Run=N*32.;
            for(int I=0;I<=N;++I){
                const double L=I?32.*(I-1):(N==11?-336.:-248.), R=32.*I;
                const double H=-Rise*I, Base=40.-P.Z;
                Box(Stone,L,R,-124,124,Base,H);
                Box(Concrete,L+.25,R-.25,-124,124,H+.1,H+.45);
                Box(Cap,R-5,R-1,-122,122,H+.45,H+.7);
            }
            for(double Y:{-115.,115.}){
                for(int K=0;K<4;++K){
                    const double X=Run*(K+.5)/4.;
                    Block(X,Y,39.-X*Rise/32.,Run/8.,3.,40.);
                }
                if(!FApp::CanEverRender())continue;
                auto Rail=[&](double X,double H){return V(X,Y,H-FMath::Max(0.,X)*Rise/32.);};
                for(double X:{-35.,Run*.33,Run*.66,Run-10.}){
                    Rod(Vermilion,Rail(X,-18),Rail(X,92),2.5);
                    Rod(Zinc,Rail(X,-14),Rail(X,4),3.8,14);
                }
                for(double H:{45.,92.}){
                    Rod(Vermilion,Rail(-35,H),Rail(0,H),2.6);
                    Rod(Vermilion,Rail(0,H),Rail(Run-10.,H),2.6);
                }
            }
        };
        Access(V(-50470,39000,227),11);
        Access(V(-51465,46000,253),12);
    }
    void Schwelle(){
        Frame(V(-16525,11858,0),V(-13501,11456,0));
        auto Ramp=[&](V A,V B,V C,V D){
            Face(Stone,A,B,C,D,V::UpVector);
            const V P[]={A,B,C,D,A};
            for(int I=0;I<4;++I){
                const V L=P[I],R=P[I+1];
                Face(Concrete,L,R,V(R.X,R.Y,28),V(L.X,L.Y,28),V((R-L).Y,(L-R).X,0));
            }
        };
        Ramp(V(-1140,-696,117),V(-325,-696,140),V(-325,-422,140),V(-1140,-422,117));
        Ramp(V(-325,-696,140),V(-45,-696,140),V(-45,-422,140),V(-325,-422,140));
        Ramp(V(-325,-422,140),V(-45,-422,140),V(-45,0,167),V(-325,0,167));
        const V A(-425,0,167),B(3045,0,167),C(3045,225,167),D(3690,1400,167),E(-425,1400,167);
        Face(Slate,A,B,C,V(-425,225,167),V::UpVector);
        Face(Slate,V(-425,225,167),C,D,E,V::UpVector);
        auto Rail=[&](V L,V R,int N){
            const V T=R-L,M=(L+R)*.5,Side(T.Y,-T.X,0.),H(0,0,108);
            Block(M.X,M.Y,M.Z+54,T.Size()*.5,5,55,T);
            Face(Forged,L,R,R-H*.36,L-H*.36,Side);
            Rod(Zinc,L+H,R+H,3.4);Rod(Lead,L,R,5.);
            Face(ClearPane,L,R,R+H,L+H,Side);
            for(int J=0;J<N;++J){
                const V Q=L+T*(double(J)/N);
                Rod(Lead,Q,Q+H,2.3,6);
            }
        };
        Rail(V(-45,-696,140),V(-45,-422,140),2);
        Rail(V(-45,-422,140),V(-45,0,167),3);
        Rail(V(-45,0,167),B,18); Rail(B,C,2); Rail(C,D,8); Rail(D,E,24);
        Rail(A,V(-325,0,167),1); Rail(V(-325,0,167),V(-325,-422,140),3);
        Rod(Lead,V(-325,-422,140),V(-325,-422,248),2.3,6);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V K(0,0,38.),F(-425,225,167);
        Face(Forged,A-K,B-K,C-K,F-K,-V::UpVector);
        Face(Forged,F-K,C-K,D-K,E-K,-V::UpVector);
        auto Tip=[](double Y){return 3045.+FMath::Max(0.,Y-225.)*(645./1175.);};
        for(int J=0;J<80;++J){
            const double Y=17.5*J,Q=Y+16.8;
            Face(WornWood,V(-425,Y,167.8),V(Tip(Y),Y,167.8),V(Tip(Q),Q,167.8),V(-425,Q,167.8),V::UpVector);
        }
        for(int J=0;J<=7;++J){
            const double X=85.+J*412.;
            Box(Zinc,X-5,X+5,0,1400,494,518);
            for(double Y:{0.,1400.}){
                Rod(Zinc,V(X,Y,167),V(X,Y,501),6.,8);
                if(J>0 && J<7)Box(Linen,X+72,X+309,Y==0?80:1290,Y==0?85:1295,508,519);
            }
        }
        for(double Y:{0.,1399.})Box(Lead,-405,3045,Y-6,Y+6,495,520);
        Rod(Lead,C+V(0,0,342),D+V(0,0,342),12.,6);
        for(double X:{250.,2550.})for(double Y:{236.,1120.})Rod(Forged,V(X,Y,-300),V(X,Y,135),22.,12);
        Box(Forged,1125,1972,530,548,166,514);
        Box(WornWood,1131,1966,548,553,169,273);
        Box(Lead,1118,1978,548,577,273,280);
        Box(DeepGlass,1145,1953,548,550,282,448);
        for(int J=0;J<8;++J){
            const double X=1151.+J*113.;
            Box(Alloy,X,X+4,550,553,282,448);
        }
        Letter(TEXT("TERRASSE"),V(1549,550,479),29.,FColor::White);
        Box(DeepGlass,-2590,-438,-12,32,147,457);
        Box(Lead,-2600,-420,-17,31,457,483);
        for(int J=0;J<=12;++J){
            const double X=-2589.+J*179.;
            Box(Zinc,X-3,X+3,-17,-11,146,457);
        }
        Along=-Along; Out=-Out;
        Letter(TEXT("Schwellenmätteli"),V(1519,18,470),21.,FColor::White);
    }
    void AareWalk()
    {
        Marzili();
        for(int I=8;I<15;++I) Bench(SLRegion::Seats[I],-1.);
        // Light the dry side, with the overhanging lantern turned towards the footway.
        const V Posts[]={ {-36760,17220,213},{-33300,15225,206},{-30000,13175,191},
            {-27400,12015,181},{-24100,11625,154},{-20500,11525,122},{-17700,11675,110} };
        for(int I=0;I<int(UE_ARRAY_COUNT(Posts));++I){
            const V P=Posts[I];
            Frame(P,P-V(100,0,0));
            Origin.Z+=Grade(0,0);
            Block(0,0,146,7,7,146);
            if(!FApp::CanEverRender()) continue;
            Rod(Bronze,V(0,0,-38),V(0,0,19),11.,10);
            Rod(Bronze,V(0,0,19),V(0,0,307),4.6,10);
            for(double Z:{20.,69.,256.,308.}) Rod(Brass,V(0,0,Z),V(0,0,Z+4),6.5,10);
            Lamp(0,0);
            if(I==1 || I==4){
                for(double S:{-1.,1.}){
                    Frame(P,P+V(100*S,0,0));
                    Box(Pine,-66,66,5,11,158,192);
                    Box(Brass,-66,66,11,12,158,160);
                    Letter(I==1?TEXT("Aareweg"):TEXT("Kirchenfeld"),V(0,12.5,176),17,FColor(247,236,193));
                }
            }
        }
        if(!FApp::CanEverRender()) return;
        Frame(V(0,0,0),V(100,0,0));
        // Small silt shelves and irregular revetment stones are visual only, below the path.
        const V Edge[]={ {-28000,11210,26},{-27500,11010,26},{-27000,11010,26},{-26500,10810,26},
            {-26000,10810,26},{-25500,10740,26},{-25000,10620,26},{-22000,10610,26},{-19600,10615,26},
            {-19400,10810,26},{-18000,10810,26},{-17500,10630,26},{-17000,10620,26},{-16500,10820,26},
            {-16000,11020,26},{-15500,11220,26} };
        FRandomStream Seed(1199499);
        auto StoneGroup=[&](V Q,double Side){
            const int CountHere=Seed.RandRange(2,6);
            for(int J=0;J<CountHere;++J){
                const double R=Seed.FRandRange(18.f,55.f),H=R*Seed.FRandRange(.31f,.69f);
                const double DX=Seed.FRandRange(-46.f,46.f),DY=Seed.FRandRange(-24.f,78.f);
                const V O=Q+V(DX,Side*DY,0);
                const int32 Mat=Seed.RandRange(0,2)?Grey:Haze;
                V Ring[6],Top[6];
                for(int K=0;K<6;++K){
                    const double A=K*1.04719755+Seed.FRandRange(-.18f,.18f);
                    const V D=V(FMath::Cos(A),.79*FMath::Sin(A),0)*R*Seed.FRandRange(.81f,1.17f);
                    Ring[K]=O+D-V(0,0,26);
                    Top[K]=O+D*.61+V(R*.09,0,H*(.86+.13*FMath::Sin(A)));
                }
                for(int K=0;K<6;++K){
                    const int L=(K+1)%6;
                    Face(Mat,Ring[K],Ring[L],Top[L],Top[K],(Ring[K]-O).GetSafeNormal2D());
                }
                Face(Mat,Top[0],Top[1],Top[2],Top[3],V::UpVector);
                Face(Mat,Top[3],Top[4],Top[5],Top[0],V::UpVector);
            }
        };
        for(int I=1;I<int(UE_ARRAY_COUNT(Edge));++I){
            const V A=Edge[I-1],B=Edge[I];
            for(double X=A.X;X<B.X;X+=Seed.FRandRange(73.f,188.f))
                StoneGroup(FMath::Lerp(A,B,(X-A.X)/(B.X-A.X)),-1.);
        }
        for(double X=-25400;X<-15100;X+=Seed.FRandRange(88.f,216.f)) StoneGroup(V(X,6795,26),1.);
    }
    // Four groups of gates, with separate open channels. The deck is solid on clients and server.
    void MatteGates(){
        Frame(V::ZeroVector,V::ForwardVector);
        const V Back(0,-20,52),Front(0,110,52),Heel(0,215,-4),Tip(0,1015,-40);
        auto Bank=[&](double L,double R,int N,bool Cast){
            auto Point=[&](int J){
                const double X=FMath::Lerp(L,R,double(J)/N);
                return V(X,SLRegion::Aare::WeirLip(X),0);
            };
            for(int J=0;J<N;++J){
                const V A=Point(J),B=Point(J+1),M=(A+B)*.5;
                auto Band=[&](V P,V Q,V Side){Face(Slate,A+P,B+P,B+Q,A+Q,Side);};
                Band(V(0,-20,-115),Back,-V::RightVector);
                Band(Back,Front,V::UpVector); Band(Front,Heel,V::UpVector);
                Band(Heel,Tip,V::UpVector); Band(Tip,V(0,1015,-218),V::RightVector);
                if(J%3==0){
                    const V E=Point(FMath::Min(J+3,N)),C=(A+E)*.5;
                    Block(C.X,C.Y+44,99,(E-A).Size()*.5,58,49,E-A);
                }
                if(!FApp::CanEverRender())continue;
                for(const V H:{Back,Front}){
                    Rod(Zinc,A+H,B+H,4.,5);
                    Rod(Zinc,A+H,A+H+V(0,0,96),3.,5);
                    Rod(Zinc,A+H+V(0,0,96),B+H+V(0,0,96),3.,5);
                    if(J==N-1)Rod(Zinc,B+H,B+H+V(0,0,96),3.,5);
                }
                Box(Forged,M.X-19,M.X+19,M.Y-35,M.Y-4,53,96);
                Rod(Lead,M+V(0,-20,96),M+V(0,-20,146),4.,5);
                const int Strips=Cast?1:15;
                for(int K=0;K<Strips;++K){
                    const V P=FMath::Lerp(A,B,(K+.035)/Strips)+V(0,0,2);
                    const V Q=FMath::Lerp(A,B,(K+.965)/Strips)+V(0,0,2);
                    Face(Cast?Concrete:WornWood,P+Heel,Q+Heel,Q+Tip,P+Tip,V::UpVector);
                }
            }
        };
        Bank(-12900.,-11015.,5,false); Bank(-9890.,-8010.,6,true);
        Bank(-4640.,4230.,24,false); Bank(5600.,16950.,30,false);
    }
    void Tychsteg(){
        Frame(V(22500,2540,0),V(23020,4920,0));
        const double L=136.,R=Span-102.,Step=(R-L)/7.;
        Box(Slate,L,R,-118,118,94,123);
        for(int J=0;J<4;++J)Box(Slate,J*34,J*34+34,-118,118,14,63.+15*J);
        for(int J=0;J<3;++J)Box(Slate,Span-34*(J+1),Span-34*J,-118,118,14,78.+15*J);
        for(double S:{-114.,114.}){
            Block((L+R)*.5,S,176,(R-L)*.5,6,54);
            Block(L*.5,S,145,75,6,55,V(L,0,60));
            Block((R+Span)*.5,S,153,57,6,55,V(102,0,-45));
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        for(int J=0;J<12;++J){
            const double Y=J*19.-114.;
            Face(WornWood,V(L,Y,124.4),V(R,Y,124.4),V(R,Y+18.1,124.4),V(L,Y+18.1,124.4),V::UpVector);
        }
        auto* Fence=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_Fence_ChainLink_A01_N1.SM_Fence_ChainLink_A01_N1"),nullptr,LOAD_NoWarn);
        TArray<FTransform> Nets;
        for(double S:{-114.,114.}){
            Box(Forged,L,R,S-3,S+3,87,122);
            Rod(Zinc,V(0,S,166),V(L,S,232),3.2); Rod(Zinc,V(L,S,232),V(R,S,232),3.2);
            Rod(Zinc,V(R,S,232),V(Span,S,179),3.2);
            for(double X:{0.,L,R,Span})Rod(Zinc,V(X,S,X==0.?62.:X==Span?77.:123.),V(X,S,X==0.?166.:X==Span?179.:232.),3.);
            if(Fence && Fence->GetBoundingBox().GetSize().X>100.){
                const auto Bounds=Fence->GetBoundingBox();V Pivot=Bounds.GetCenter();Pivot.Z=Bounds.Min.Z;
                const double Scale=Step/Bounds.GetSize().X;
                for(int I=0;I<7;++I){
                    const V Q=At(V(L+(I+.5)*Step,S,124.)-Pivot*Scale)-Host->GetActorLocation();
                    Nets.Emplace(Along.Rotation().Quaternion(),Q,V(Scale));
                }
            }else{
                Rod(Zinc,V(L,S,174),V(R,S,174),2.4);
                for(int I=1;I<14;++I){const double U=L+.5*I*Step;Rod(Zinc,V(U,S,123),V(U,S,232),2.5);}
            }
        }
        // The chain-link material has no instanced permutation on Metal.
        for(const FTransform& Net : Nets){
            auto* Panel=NewObject<UStaticMeshComponent>(Host);
            Host->AddInstanceComponent(Panel);Panel->SetupAttachment(Host->GetRootComponent());
            Panel->SetRelativeTransform(Net);Panel->SetStaticMesh(Fence);
            Panel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Panel->SetCanEverAffectNavigation(false);Panel->SetCastShadow(false);
            Panel->SetCullDistance(7200.f);Panel->RegisterComponent();
        }
    }
    void River()
    {
        if(!FApp::CanEverRender()) return;
        Frame(V(0,0,0),V(100,0,0));
        // Approximate waterline from measured cross-sections. Slopes differ above and below the weir.
        using namespace SLRegion::Aare;
        TArray<V> Crest,Toe;
        TArray<double> Courses={-16500.,20200.};
        auto Reach=[&](const V* Path,int32 N,double Width)
        {
            const int32 Steps=16;
            V Prev[17];
            double Run=0.;
            for(int J=0;J<N-1;++J)
            {
                const V A=Path[J],B=Path[J+1];
                auto Cross=[&](int K){const V T=Path[FMath::Min(K+1,N-1)]-Path[FMath::Max(K-1,0)];return V(-T.Y,T.X,0).GetSafeNormal()*(Path==Upper?SectionWidth(Path[K].Y,Width):Width);};
                const int32 L=FMath::Max(2,FMath::RoundToInt32(V::Dist2D(A,B)/300.));
                for(int K=J?1:0;K<=L;++K)
                {
                    const double U=double(K)/L;
                    V Row[17];
                    const V Edge=FMath::Lerp(A,B,U)-FMath::Lerp(Cross(J),Cross(J+1),U);
                    const double Shift=Path==Upper && J<3 && Edge.X>=-16500. && Edge.X<=20200.?WeirLip(Edge.X)-Edge.Y:0.;
                    const V North=FMath::Lerp(A,B,U)+FMath::Lerp(Cross(J),Cross(J+1),U);
                    const double Retreat=Path==Upper && J<2 && North.X>7100.?TychCut(North.X,North.Y)-North.Y:0.;
                    for(int I=0;I<=Steps;++I)
                    {
                        V P=FMath::Lerp(A,B,U)+FMath::Lerp(Cross(J),Cross(J+1),U)*(double(I)/8.-1.);
                        if(I>8)P.Y+=Retreat*(double(I)/8.-1.);
                        if(I<8)P.Y+=Shift*(1.-double(I)/8.);
                        const double Ripple=1.7*FMath::Sin(P.Y*.035+P.X*.009)+2.*FMath::Cos(P.X*.031+P.Y*.043);
                        P.Z+=SLRegion::Aare::Lift(P.Y)+Ripple*((P.X<0. && P.Y>4500. && P.Y<18500.)?.34:1.);
                        if(Path==Main && J==N-2 && K==L)P.Z=B.Z+Lift(P.Y);
                        if((Path==Upper && !I && J<3) || (Path==Main && I==16 && J>=N-4)){
                            (Path==Upper?Crest:Toe).Add(P);
                            if(P.X> -16500. && P.X<20200.)Courses.Add(P.X);
                        }
                        Row[I]=P;
                        if(I && (J||K)){
                            auto& Channel=Parts[Ridge];
                            const int32 Before=Channel.P.Num();
                            Face(Ridge,Prev[I-1],Prev[I],P,Row[I-1],V::UpVector);
                            const double Seg=V::Dist2D(A,B)/L;
                            const double V1=-.01*(Run+Seg*K),V0=V1+.01*Seg;
                            const double U1=(I-8)*4.,U0=U1-4.;
                            // Face may swap B/D to orient the polygon. Match actual positions.
                            for(int32 M=Before;M<Channel.P.Num();++M){
                                const V Here=Channel.P[M];
                                const bool Right=Here==Prev[I] || Here==P;
                                const bool NewRow=Here==P || Here==Row[I-1];
                                Channel.UV[M]=FVector2D(Right?U1:U0,NewRow?V1:V0);
                                Channel.T[M]=FProcMeshTangent((NewRow?Row[I]-Row[I-1]:Prev[I]-Prev[I-1]).GetSafeNormal2D(),false);
                            }
                        }
                    }
                    for(int I=0;I<=Steps;++I) Prev[I]=Row[I];
                }
                Run+=V::Dist2D(A,B);
            }
        };
        Reach(Main,UE_ARRAY_COUNT(Main),MainWidth); Reach(Upper,UE_ARRAY_COUNT(Upper),UpperWidth);
        // Reuse both *actual* sheet edges, including the ripple phase, to close the weir.
        const int32 WeirStart=Parts[Ridge].P.Num();
        Courses.Sort();
        auto Collate=[](const TArray<V>& Path,double X){
            int I=1;while(I+1<Path.Num() && X<Path[I].X)++I;
            const V A=Path[I-1],B=Path[I];
            return FMath::Lerp(A,B,(X-A.X)/(B.X-A.X));
        };
        const V End=Toe.Last();
        V PrevWeir[9];
        for(int I=0;I<Courses.Num();++I){
            const double X=Courses[I];
            V W[9];
            W[0]=Collate(Crest,X);
            W[7]=X<End.X?V(X,End.Y+.28*(End.X-X),WeirLow(X)):Collate(Toe,X);
            const double Y=WeirLip(X)+WeirLip(X,true);
            for(int J=1;J<6;++J){
                const double B=FMath::Lerp(W[0].Y,Y,WeirRow[J]);
                W[J]=V(X,B,WeirLevel(X,B));
            }
            W[6]=V(X,Y,WeirLow(X));
            W[8]=V(FMath::Lerp(-16500.,-8209.534883,(X+16500.)/(End.X+16500.)),18143.023247,WeirLow(X));
            if(I && X>Courses[I-1])for(int J=0;J<(X<=End.X?8:7);++J){
                const V A=PrevWeir[J],B=W[J],C=W[J+1],D=PrevWeir[J+1];
                ensureMsgf(V::CrossProduct(B-A,C-A).Z>0. && V::CrossProduct(C-A,D-A).Z>0.,TEXT("Weir fold X=%.2f row=%d"),X,J);
                Face(Ridge,A,B,C,D,V::UpVector);
            }
            for(int J=0;J<9;++J)PrevWeir[J]=W[J];
        }
        // Continuous coordinates keep ripples coherent across the survey sections.
        auto& Sheet=Parts[Ridge];
        for(int32 J=0;J<Sheet.P.Num();++J)
        {
            const V P=Sheet.P[J];
            if(J>=WeirStart)Sheet.UV[J]=FVector2D(256.+P.X*.0031,-P.Z*.01);
            const V Wave(.022*FMath::Sin(P.X*.006+P.Y*.003),.017*FMath::Cos(P.Y*.005-P.X*.004),0.);
            const V N=((J>=WeirStart?Sheet.N[J]:V::UpVector)+Wave).GetSafeNormal();
            Sheet.N[J]=N;
            const V U=J>=WeirStart?V::ForwardVector:Sheet.T[J].TangentX;
            Sheet.T[J]=FProcMeshTangent((U-N*V::DotProduct(U,N)).GetSafeNormal(),false);
        }
    }
    // West tower, site frame and profile stations from the LV95 survey (cm).
    // The underlying mass remains the collision proxy. The smaller tracery is interpretive.
    // West porch of the Minster. Surveyed inner and outer jambs, interpreted carvings.
    // Heights are absolute here: the three thresholds do not share a floor level.
    void WestPortals()
    {
        if(!FApp::CanEverRender()) return;
        struct FBay { V BackA,BackB,FrontA,FrontB; double Floor,Peak,Cornice; };
        const FBay Bays[]={
            {{-5260,-8720,0},{-5211,-8049,0},{-5706,-8687,0},{-5655,-8016,0},3542.,4408.,4637.},
            {{-5201,-7691,0},{-5134,-6773,0},{-5690,-7655,0},{-5617,-6738,0},3509.,4645.,4892.},
            {{-5093,-6429,0},{-5043,-5749,0},{-5523,-6398,0},{-5462,-5718,0},3532.,4390.,4637.}
        };
        auto Rib=[&](int Mat,double X,double Y,double Z,double R,double Rise,double Size){
            for(double S:{-1.,1.}){
                V Prev(X+S*R,Y,Z);
                for(int K=1;K<=12;++K){
                    const double T=K/12.;
                    const V Q(X+S*R*(1.-T)*(1.+.79*T),Y,Z+Rise*T);
                    Rod(Mat,Prev,Q,Size,6); Prev=Q;
                }
            }
        };
        auto Rose=[&](V O,double Radius,int N){
            auto Pt=[&](double K,double R){return O+V(FMath::Cos(2.*PI*K/N)*R,0,FMath::Sin(2.*PI*K/N)*R);};
            for(int J=0;J<N;++J){
                const V A=Pt(J,Radius),B=Pt(J+1,Radius),C=Pt(J+.5,Radius*.54);
                Rod(Cap,A,B,Radius*.081,5);
                Face(J%2?Oxblood:RailBlue,O,A,B,C,V::RightVector);
                Rod(Brass,O,A,Radius*.034,5);
                Rod(Lime,A,C,Radius*.048,5); Rod(Lime,C,B,Radius*.048,5);
            }
            Rod(Brass,O,O+V(0,9,0),Radius*.19,14);
        };
        for(int I=0;I<3;++I){
            const auto& B=Bays[I]; const bool Main=I==1;
            Frame(B.BackA,B.BackB);
            const double X=Span*.5,Z=B.Floor,H=Z+(Main?402.:340.);
            const double R=Main?286.:162.,Rise=Main?462.:318.;
            // A recessed pair of timber leaves with a centre pier, metal straps and nail heads.
            Box(Lime,-12,Span+12,2,9,Z-58,B.Cornice);
            Box(Recess,X-R,X+R,10,14,Z-12,H);
            for(double S:{-1.,1.}){
                V Prev(X+S*R,14,H);
                for(int J=1;J<=12;++J){
                    const double T=J/12.; const V P(X+S*R*(1.-T)*(1.+.79*T),14,H+T*Rise);
                    Face(Recess,V(X,14,Prev.Z),Prev,P,V(X,14,P.Z),V::RightVector); Prev=P;
                }
                for(int J=0;J<4;++J){
                    const double U=X+S*(R+J*24.),D=23.+J*13.;
                    Rod(J%2?Lime:Cap,V(U,D,Z-22),V(U,D,H),10.,8);
                    for(double T:{Z+45.,Z+63.,H-15.,H}) Box(Grey,U-15,U+15,D-14,D+14,T-6,T+5);
                }
            }
            for(int J=0;J<4;++J) Rib(J%2?Lime:Cap,X,23.+J*13.,H,R+24.*J,Rise+24.*J,10.);
            const double W=Main?112.:128.;
            for(int Door=0;Door<(Main?2:1);++Door){
                const double U=X+(Main?(Door?137.:-137.):0.);
                for(int J=0;J<12;++J){
                    const double L=U-W+J*W/6.;
                    Box(J%3?Pine:Oak,L,L+W/6.-1.5,15,21,Z-22,H-6);
                }
                for(double S:{-1.,1.}){
                    const double End=U+S*W;
                    Box(Cap,End-8,End+8,18,42,Z-21,H);
                    for(double Height:{Z+43.,Z+201.,H-45.}){
                        const double L=U+S*W*.22;
                        Rod(Bronze,V(End,25,Height),V(L,25,Height),6.,6);
                        for(int J=1;J<5;++J){
                            const double K=FMath::Lerp(End,L,J*.21);
                            Rod(Brass,V(K,28,Height),V(K,34,Height),3.,14);
                        }
                    }
                    Rod(Brass,V(U+S*17.,34,Z+106),V(U+S*17.,34,Z+151),3.,7);
                }
                Rib(Lime,U,33,H,W,148.,11.); Rib(Brass,U,33,H,W-14.,133.,3.);
                Rose(V(U,29,H+53),45.,8);
            }
            if(Main){
                Box(Cap,X-19,X+19,16,58,Z-17,H+26);
                Rose(V(X,28,H+230),118.,16);
                for(double S:{-1.,1.}) for(int J=0;J<3;++J) Rose(V(X+S*(158.+J*39.),26,H+202.-J*48.),22.,6);
            }else Rose(V(X,26,H+201),44.,8);
            Glow(V(X,218,H-41),Main?5200.f:3100.f,Main?580.f:425.f,3030.f);
            Frame(B.FrontA,B.FrontB);
            const double C=Span*.5,Spring=Main?4040.:3945.,Peak=B.Peak-13.;
            // The front arch and the rear tympanum are almost five metres apart.
            // Span the whole depth, including the skewed reveals on the side bays.
            const double BackDepth=V::Dist2D((B.FrontA+B.FrontB)*.5,(B.BackA+B.BackB)*.5)+24.;
            const double Vault=B.Peak+4.;
            Box(Cap,-34,Span+34,-BackDepth,0,Vault,Vault+18.);
            for(double S:{-1.,1.})
            {
                const double Pier=C+S*(C+7.);
                Box(Lime,Pier-18,Pier+18,-BackDepth,-18,Z-53,Vault);
                for(double T:{.1,.5,.91})
                {
                    const double D=-T*BackDepth;
                    Rod(Cap,V(Pier-S*24,D,Z-30),V(Pier-S*24,D,Spring),17.,9);
                    Box(Grey,Pier-46,Pier+46,D-26,D+26,Spring-12,Spring+9);
                    if(S>0.) Rib(Grey,C,D,Spring,C-16.,Peak-Spring,13.);
                }
                auto Crown=[&](double U,double D){return V(C+S*(C-10.)*(1.-U)*(1.+.79*U),D,Spring+U*(Vault-Spring));};
                for(int J=0;J<16;++J)
                {
                    const double A=J/16.,D=(J+1)/16.;
                    Face(Cap,Crown(A,-18),Crown(A,-BackDepth),Crown(D,-BackDepth),Crown(D,-18),V(-S,0,-1));
                    for(double End:{0.,1.}) Rod(Grey,Crown(A,-BackDepth*FMath::Lerp(End,.5,A))-V(0,0,6),
                        Crown(D,-BackDepth*FMath::Lerp(End,.5,D))-V(0,0,6),9.,7);
                }
                // Engaged shafts, stepped feet and carved capitals on each buttress.
                const double Wing=C+S*(C+101.);
                for(int J=0;J<3;++J)
                {
                    const double HalfWidth=51.-7*J;
                    Box(Cap,Wing-HalfWidth,Wing+HalfWidth,-28,54-J*6,Z-32+J*41,Z+9+J*41);
                }
                Box(Grey,Wing-35,Wing+35,-42,22,Z+91,B.Cornice-118);
                for(double U:{Wing-20,Wing+20}) Rod(Lime,V(U,28,Z+95),V(U,28,B.Cornice-151),9.,7);
                for(double U:{Z+103.,Spring-94.,Spring+108.,B.Cornice-148.}) Box(Cap,Wing-45,Wing+45,-37,51,U,U+19);
            }
            Arch(C,12,Spring,C-8,Peak-Spring,30,B.Peak+29,true);
            for(int K=0;K<3;++K) Rib(K==1?Grey:Lime,C,25+12*K,Spring,C+15*K-8,Peak-Spring+15*K,8.);
            for(double S:{-1.,1.}){
                const double U=C+S*(C+44.);
                Box(Cap,U-48,U+48,-44,38,Z-74,Spring);
                for(int K=-1;K<=1;++K) Rod(Lime,V(U+K*27.,44,Z-34),V(U+K*27.,44,Spring),13.,8);
                for(double T:{Z+76.,Spring-9.,Spring+18.,B.Peak+74.}) Box(Grey,U-66,U+66,-9,72,T-10,T+7);
                const double Roof=B.Cornice;
                Rod(Cap,V(U,32,Spring+19),V(U,32,Roof+64),27.,8);
                for(double T:{Roof-48.,Roof+48.,Roof+72.}) Box(Lime,U-38,U+38,0,72,T-8,T+8);
                for(int K=0;K<8;++K){
                    const double T=K*PI*.25;
                    Rod(Grey,V(U+33.*FMath::Cos(T),32+33.*FMath::Sin(T),Roof+80),V(U,32,Roof+264),7.,5);
                }
                Rod(Brass,V(U,32,Roof+260),V(U,32,Roof+304),6.);
            }
            const double Rail=B.Peak+78.;
            Box(Cap,-34,Span+34,-26,63,Rail-14,Rail+8);
            Box(Grey,-34,Span+34,-22,64,Rail+86,Rail+103);
            const int N=Main?14:10;
            for(int J=0;J<N;++J){
                const double U=Span*J/N,Wd=Span/N;
                Box(Lime,U-5,U+5,17,57,Rail,Rail+88);
                Rib(Cap,U+.5*Wd,40,Rail+42,.5*Wd,40,6.);
                Rod(Grey,V(U,45,Rail+26),V(U+Wd,45,Rail+26),4.);
            }
        }
    }
    // Wide jointed granite thresholds and drainage courses stay legible at a grazing angle.
    // Every shared edge is sampled on the existing collision surface.
    void ChurchApron()
    {
        if(!FApp::CanEverRender()) return;
        Frame(V(-6110,-8990,3540),V(-5853,-5410,3540));
        auto P=[&](double U,double D,double Lift){return V(U,D,Grade(U,D)+Lift);};
        auto Strip=[&](double X,double Y,double L,double W,int32 Mat,double Lift)
        {
            Face(Mat,P(X,Y,Lift),P(X+L,Y,Lift),P(X+L,Y+W,Lift),P(X,Y+W,Lift),V::UpVector);
        };
        for(int J=0;J<72;++J)
        {
            const double U=J*48.;
            Strip(U,0,48.,18.,Slate,1.7);
            Strip(U+.7,1,46.6,16,J%3==0?Grey:Cap,2.05);
            Strip(U,-21,48.,17.,J%4==0?Cap:Grey,1.9);
            if(J%16==7) for(int K=0;K<9;++K) Strip(U+3+5*K,-20,2.8,36,Bronze,2.7);
        }
        for(double U:{603.,1774.,2928.})
        {
            for(int I=-3;I<3;++I) for(int J=0;J<6;++J)
            {
                const int32 Id=(I+3+7*J)%5;
                const double D=-26.-(J+1)*51.;
                Strip(U+I*56,D,56.,51.,Slate,2.1);
                Strip(U+I*56+1.2,D+1.2,53.6,48.6,Id==0?Grey:Id==2?Lime:Cap,2.8);
            }
        }
    }
    void BellTower()
    {
        if(!FApp::CanEverRender()) return;
        const V Centre(-4524.,-7290.,0.);
        auto Ring=[&](double Radius,double Degrees,double Z=0.){
            const double A=Degrees*PI/180.;
            return Centre+V(Radius*FMath::Cos(A),Radius*FMath::Sin(A),Z);
        };
        auto Light=[&](double C,double Y,double Base,double Spring,double R,double Rise,bool Slats){
            const V N(0,1,0);
            Face(Recess,V(C-R,Y,Base),V(C+R,Y,Base),V(C+R,Y,Spring),V(C-R,Y,Spring),N);
            Box(Grey,C-R-23,C+R+23,Y-14,Y+27,Base-23,Base);
            for(double S:{-1.,1.}){
                const double U=C+S*R;
                Box(Lime,U-12,U+12,Y-12,Y+14,Base,Spring);
                V Last(U,Y,Spring);
                for(int K=1;K<=6;++K){
                    const double T=K/6.;
                    const V P(C+S*R*(1.-T)*(.998+.68*T),Y,Spring+Rise*T);
                    Face(Recess,V(C,Y,Last.Z),Last,P,V(C,Y,P.Z),N);
                    Rod(Cap,Last,P,13,5); Last=P;
                }
            }
            if(Slats) for(double H=Base+27.;H<Spring-8.;H+=43.)
                Box(Bronze,C-R+9,C+R-9,Y,Y+6,H,H+12.);
            Box(Cap,C-9,C+9,Y-2,Y+17,Base,Spring+Rise*.36);
            for(double S:{-1.,1.}) Rod(Grey,V(C,Y+7,Spring+Rise*.36),V(C+S*R*.95,Y+7,Spring-18),9.,5);
        };
        auto Gallery=[&](double Z,double D,int N){
            Box(Grey,-23,Span+23,-45,D,Z-45,Z-15);
            Box(Lime,-36,Span+36,-45,D+18,Z-15,Z+5);
            Box(Cap,-23,Span+23,D-14,D+9,Z+81,Z+98);
            for(int I=0;I<=N;++I){
                const double X=Span*I/N;
                Box(Cap,X-8,X+8,D-14,D+4,Z,Z+81);
            }
        };
        // Three lancets and a carved stone string course below the first belfry.
        Frame(V(-5299,-7912,0),V(-5182,-6549,0));
        for(double Z:{5318.,5347.,6130.,6188.}) Box(Cap,-25,Span+25,-12,81,Z,Z+24);
        for(double U:{50.,Span-50.})
        {
            Box(Grey,U-49,U+49,-18,106,5279,6205);
            for(double S:{-1.,1.}) Rod(Lime,V(U+25*S,109,5318),V(U+25*S,109,6210),13,9);
            for(double Z:{5354.,5604.,5964.,6154.}) Box(Cap,U-64,U+64,-8,132,Z,Z+28);
        }
        for(double T:{.264,.5,.736})
        {
            const double U=Span*T;
            Light(U,43,5441,5822,123,241,false);
            for(double S:{-1.,1.})
            {
                Rod(Grey,V(U+S*63,54,5441),V(U+S*63,54,5830),7.5,7);
                Rod(Brass,V(U+S*40,55,5465),V(U+S*40,55,5830),2.3,5);
            }
            for(double Z:{5505.,5625.,5745.}) Rod(Cap,V(U-123,60,Z),V(U+123,60,Z),5.,6);
            for(int K=0;K<20;++K)
            {
                auto A=[&](double J){return V(U+55*FMath::Cos(J*PI*.1),64,5903+55*FMath::Sin(J*PI*.1));};
                Rod(Lime,A(K),A(K+1),7.,7);
                if(K%2==0) Rod(Brass,A(K),V(U,64,5903),3.5,5);
            }
        }
        for(int I=0;I<4;++I){
            const double A=40.96-90.*I;
            Frame(Ring(887,A),Ring(887,A-90));
            Gallery(8112,91,20);
            for(double U:{0.,Span}){
                Box(Grey,U-77,U+77,-35,68,6190,8135);
                Box(Cap,U-44,U+44,68,99,6230,8100);
                for(double Z:{6450.,7540.,7860.})Box(Lime,U-87,U+87,-12,104,Z,Z+23);
            }
            Box(Cap,0,Span,0,56,6345,6391);
            for(double T:{.28,.5,.72}) Light(Span*T,24,6530,7370,103,272,true);
        }
        for(int I=0;I<8;++I){
            const double A=18.46-45.*I;
            Frame(Ring(677,A),Ring(677,A-45));
            Box(Grey,-48,48,-46,57,8120,10128);
            Box(Cap,-18,18,55,75,8120,10128);
            Box(Lime,0,Span,0,62,8430,8474);
            for(double T:{.33,.67})Light(Span*T,21,8540,9325,68.,244.,true);
            const V CentreRose(Span*.5,27.,9740.);
            for(int K=0;K<12;++K){
                auto Rim=[&](int J){return CentreRose+V(95.*FMath::Cos(J*PI/6.),0.,95.*FMath::Sin(J*PI/6.));};
                Rod(Cap,Rim(K),Rim(K+1),14,5);
                if(K%2==0)Rod(Grey,CentreRose,Rim(K),9,5);
                Face(Recess,CentreRose,Rim(K),Rim(K+1),CentreRose,V::RightVector);
            }
            Gallery(10046,70,10);
        }
        Frame(V::ZeroVector,V(100,0,0));
        // Sandstone openwork outlines over the plain survey roof.
        struct FTier { double Z, R; };
        const FTier Spire[]={{10060,559},{10260,492},{10666,413},{11105,351},{11630,266},{11900,229},{12300,181},{12700,131},{13100,81},{13536,10}};
        for(int I=0;I<8;++I){
            const double A=18.46-45.*I;
            const V N=(Ring(1,A-22.5)-Centre);
            const V Pin=Ring(694,A,10040);
            Rod(Grey,Pin,Pin+V(0,0,250),46.,6);
            Rod(Cap,Pin+V(0,0,236),Pin+V(0,0,423),26.,6);
            Rod(Lime,Pin+V(0,0,423),Pin+V(0,0,528),11.,5);
            for(int J=1;J<int(UE_ARRAY_COUNT(Spire));++J){
                const auto B=Spire[J-1],T=Spire[J];
                const V P=Ring(B.R,A,B.Z),Q=Ring(B.R,A-45.,B.Z);
                const V R=Ring(T.R,A-45.,T.Z),S=Ring(T.R,A,T.Z);
                const double Radius=FMath::Min(23.,B.R*.135);
                Face(Grey,P,Q,R,S,N); Rod(Cap,P,S,Radius,6);
                Rod(Lime,P,Q,Radius*.92,6);
                if(J>=9) continue;
                auto Trace=[&](double U,double H){return FMath::Lerp(FMath::Lerp(P,Q,U),FMath::Lerp(S,R,U),H)+N*5.;};
                for(double Mid:{.33,.67}){
                    const V L=Trace(Mid-.124,.12),D=Trace(Mid+.124,.12);
                    const V H=Trace(Mid-.124,.64),E=Trace(Mid+.124,.64),Top=Trace(Mid,.90);
                    Face(Recess,L,D,E,H,N);Face(Recess,H,E,Top,Top,N);
                    Rod(Cap,H,Top,Radius*.36,5);Rod(Cap,Top,E,Radius*.36,5);
                }
            }
        }
        Rod(Brass,Centre+V(0,0,13500),Centre+V(0,0,13606),11.,8);
    }
    // Three faces of the polygonal east end. All sills and tracery share
    // a horizontal datum across both layers of the surveyed facade.
    void EastChoir()
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V Bays[][2]={{{2485,-7245,0},{2743,-7542,0}},{{2786,-7672,0},{2753,-8061,0}},{{2690,-8183,0},{2391,-8441,0}}};
        const V N=V::RightVector;
        auto Skin=[&](int32 Id,double A,double B,double D,double Z,double H){
            Face(Id,V(A,D,Z),V(B,D,Z),V(B,D,H),V(A,D,H),N);
        };
        int32 Pattern=0;
        for(const auto& Bay:Bays){
            Frame(Bay[0],Bay[1]); ++Pattern; ++Windows;
            const double X=Span*.5;
            Skin(WarmAshlar,3,Span-3,1.5,3360,5539);
            Box(GraniteBase,4,Span-4,-2,9,3350,3495);
            Box(CutStone,3,Span-3,-1,14,3495,3512);
            Box(WarmAshlar,7,Span-7,-1,22,3725,3747);
            Box(Cap,5,Span-5,3,33,3747,3760);
            Box(CutStone,3,Span-3,-1,28,5515,5539);
            Skin(DeepGlass,X-136,X+136,5,3760,5068);
            for(double S:{-1.,1.}){
                const double U=X+S*86.;
                Box(CutStone,U-20,U+20,0,9,5407,5492);
                Skin(Recess,U-13,U+13,11,5416,5485);
                Box(Cap,U-22,U+22,3,18,5402,5411);
                auto Rim=[&](int32 I,double R,double D){
                    const double T=I/14.;
                    return V(X+S*(136.+R)*(1.-T)*(1.+.93*T),D,5068.+(276.+R)*T);
                };
                auto Fold=[&](double A,double D,double B,double E,int32 Mat){
                    const V L=Rim(0,A,D),R=Rim(0,B,E),Down(0,0,1308);
                    Face(Mat,L-Down,R-Down,R,L,N);
                    for(int32 I=0;I<14;++I)
                        Face(Mat,Rim(I,A,D),Rim(I,B,E),Rim(I+1,B,E),Rim(I+1,A,D),N);
                };
                Fold(0,5,12,19,CutStone); Fold(12,19,20,20,Cap);
                Fold(20,20,33,31,WarmAshlar); Fold(33,31,41,32,Cap);
                Fold(41,32,51,1.5,WarmAshlar);
                for(int32 I=0;I<14;++I){
                    const V A=Rim(I,0,5),B=Rim(I+1,0,5);
                    Face(DeepGlass,V(X,5,A.Z),A,B,V(X,5,B.Z),N);
                }
            }
            for(int32 J=-1;J<=1;++J){
                const double U=X+68.*J;
                Box(WarmAshlar,U-6,U+6,4,17,3760,5052);
                Box(Cap,U-2.8,U+2.8,15,21,3760,5052);
            }
            Box(CutStone,X-146,X+146,4,23,4399,4414);
            Face(Cap,V(X-146,23,4414),V(X+146,23,4414),V(X+146,5,4421),V(X-146,5,4421),V::UpVector);
            for(int32 J=0;J<4;++J)for(double Z:{3760.,4414.}){
                const double U=X+(J-1.5)*68.;
                for(int32 K=0;K<5;++K){
                    const double H=Z+118.*K;
                    Skin(Lead,U-30,U+30,9,H+115,H+119);
                    const V C(U,7,H+59),A(17,0,0),B(0,0,41);
                    Face((J+K+Pattern)%5?Glass:RailBlue,C-A,C-B,C+A,C+B,N);
                }
                for(double S:{-1.,1.}){
                    auto Lancet=[&](int32 K,double R){const double T=K*.25;
                        return V(U+S*(30.+R)*(1.-T*T),16,Z+590.+(41.+R)*T);};
                    for(int32 K=0;K<4;++K) Face(Cap,Lancet(K,0),Lancet(K,6),Lancet(K+1,6),Lancet(K+1,0),N);
                }
            }
            auto Wheel=[&](double U,double Z,double R,int32 Lobes,double Hand){
                auto Point=[&](double A,double D){return V(U+D*FMath::Cos(A),14,Z+D*FMath::Sin(A));};
                const int32 Steps=Lobes*5;
                const double W=2.*PI/Steps;
                for(int32 I=0;I<Steps;++I){
                    const double A=I*W;
                    Face(Cap,Point(A,R-7),Point(A,R),Point(A+W,R),Point(A+W,R-7),N);
                }
                for(int32 J=0;J<Lobes;++J){
                    auto Curl=[&](int32 I,double S){
                        const double T=I/6.,D=6.+(R-13.)*T;
                        return Point(2.*PI*J/Lobes+Hand*(1.-T*T)+S*2.55/D,D);
                    };
                    for(int32 I=0;I<6;++I)Face(Cap,Curl(I,-1),Curl(I,1),Curl(I+1,1),Curl(I+1,-1),N);
                }
                Rod(Cap,V(U,6,Z),V(U,17,Z),7.,14);
            };
            for(double S:{-1.,1.}) Wheel(X+S*64,5103,47,3,S);
            Wheel(X,5205,66,Pattern==2?4:5,Pattern==1?-1.:1.);
        }
        const V Spurs[][2]={{{2928,-7482,0},{2971,-7615,0}},{{2928,-8152,0},{2866,-8273,0}}};
        for(const auto& Spur:Spurs){
            Frame(Spur[0],Spur[1]);
            const double X=Span*.5;
            Skin(WarmAshlar,3,Span-3,2,3370,4664);
            Box(GraniteBase,3,Span-3,-1,8,3350,3495);
            Box(CutStone,3,Span-3,0,12,3495,3512);
            Box(Cap,3,Span-3,0,18,4399,4414);
            Skin(CutStone,5,Span-5,5,4415,4478);
            for(int32 J=-1;J<=1;++J){
                const double U=X+J*39.;
                const V P(U,7,4446),A(18,0,0),B(0,0,24);
                Face(WarmAshlar,P-A,P-B,P+A,P+B,N);
                Rod(Cap,V(U,6,4446),V(U,11,4446),6.,14);
            }
            Box(Cap,4,Span-4,2,15,4478,4490);
            for(double S:{-1.,1.})
                Face(WarmAshlar,V(X+S*45,3,4490),V(X,26,4490),V(X,26,4663),V(X+S*45,3,4663),N);
            Box(CutStone,4,Span-4,0,28,4663,4674);
        }
    }
    void Choir()
    {
        EastChoir();
        const V South[][2]={
            {{-4888,-5548,3480},{-3900,-5626,3480}},{{-3679,-5654,3465},{-3377,-5686,3465}},
            {{-3263,-5689,3465},{-2907,-5724,3465}},{{-2711,-5734,3455},{-2128,-5780,3455}},
            {{-1944,-5795,3455},{-1355,-5843,3455}},{{-1170,-5856,3455},{-588,-5905,3455}},
            {{-403,-5919,3455},{182,-5968,3455}},{{394,-6291,3440},{834,-6327,3440}},
            {{964,-6336,3440},{1491,-6379,3440}}};
        int32 Pattern=0;
        auto Tracery=[&](double Peak)
        {
            Chapel(Peak); ++Windows; ++Pattern;
            const double X=Span*.5,R=FMath::Min(141.,Span*.3),H=Peak-334.;
            Box(Lead,0,Span,0,38,Peak-31,Peak-24);
            Box(Cap,0,Span,-2,46,Peak-24,Peak-13);
            Box(Grey,X-R-31,X+R+31,-2,35,141,155);
            for(double S:{-1.,1.})
            {
                const double U=X+S*(R+18.);
                Rod(Cap,V(U,38,178),V(U,38,H),8.,8);
                Rod(Grey,V(U+S*13.,30,178),V(U+S*13.,30,H),5.,6);
                const double K=X+S*(Span*.5-37.);
                Rod(Cap,V(K,76,97),V(K,76,Peak-58),13.,8);
                for(double Z:{107.,H,Peak-74.}) Box(Grey,K-24,K+24,63,98,Z-8,Z+8);
                auto Rim=[&](int32 I){const double F=I/12.;return V(X+S*(R+18.)*(1.-F)*(1.+.44*F),38,H+231.*F);};
                for(int32 I=0;I<12;++I) Rod(Cap,Rim(I),Rim(I+1),8.,6);
            }
            const int32 Jewel[]={Glass,Oxblood,Pine,Glass,Brass,DeepGlass};
            for(int32 J=0;J<6;++J) for(int32 I=0;222.+52.*I<H-4.;++I)
            {
                const V Q(X+(J-2.5)*R/3.,9,198.+52.*I),U(R*.125,0,0),Z(0,0,21);
                Face(Jewel[(Pattern+I+(J<3?J:5-J))%6],Q-U,Q-Z,Q+U,Q+Z,V::RightVector);
            }
            for(int32 J=-1;J<=1;++J) for(double S:{-1.,1.})
            {
                const double A=X+J*2.*R/3.;
                const V Start(A+S*R/3.,23,H-76),Bend(A+S*R*.26,23,H-26),Tip(A,23,H+10);
                Rod(Cap,Start,Bend,4.5,6); Rod(Cap,Bend,Tip,4.5,6);
            }
            for(int32 J=0;J<8;++J)
            {
                const double T=PI*J*.25;
                const V Q(X,14,H+131),U(37.*FMath::Cos(T),0,37.*FMath::Sin(T)),D(-U.Z*.26,0,U.X*.26);
                Face(J%2?Brass:Glass,Q,Q+U*.55-D,Q+U,Q+U*.55+D,V::RightVector);
            }
        };
        for(const auto& Bay:South)
        {
            Frame(Bay[0],Bay[1]);
            Tracery((Origin.X>0.?4572.:(Origin.X<-4200.?4637.:4405.))-Origin.Z);
        }
        for(double U:{-3350.,-2490.,-1730.,-960.,-190.,550.,1190.})
        {
            auto Line=[](double X){return V(X,-6665.-(X+3756.)*435./5338.,4809);};
            Frame(Line(U-253.),Line(U+253.)); Tracery(790.);
        }
    }
    // Surveyed main portal with the back of the hall at approximately -10.8m.
    struct FPlatzKante { double X,W,H,View;const TCHAR *Name,*One,*Two,*Three; };
    inline static const FPlatzKante Kanten[]={
        {1410,9650,142,1,TEXT("Kante D"),TEXT("7   Bümpliz"),TEXT("12   Holligen"),nullptr},
        {1440,10475,149,1,TEXT("Kante C"),TEXT("6   Fischermätteli"),TEXT("8   Brünnen Westside"),TEXT("9   Wabern")},
        {3990,11650,142,-1,TEXT("Kante B"),TEXT("6   Worb Dorf"),TEXT("8   Saali"),TEXT("9   Wankdorf")},
        {4780,12430,130,-1,TEXT("Kante A"),TEXT("7   Ostring"),TEXT("12   Zentrum Paul Klee"),nullptr}};
    void PlatzStop(){
        SLRegion::FGrid::PlatzTracks(0.,-3500.,9850.,[&](V P,V Q,double){
            Rod(Bronze,P,Q,1.6,5);
            for(double X:{2110.,3780.})if(P.X<=X && Q.X>X){
                const V C=FMath::Lerp(P,Q,(X-P.X)/(Q.X-P.X));
                Rod(Lead,C,V(X,C.Y,779),1.8,4);
            }
        });
        for(double X:{2110.,3780.}){
            const double Y=12400.-.0859652*X;
            Rod(Lead,V(X,9342,779),V(X,Y,779),1.6,5);
            Rod(Lead,V(X,9342,779),V(X,9342,1018),2,5);
            Rod(Lead,V(X,Y,779),V(X,Y,1135.-.2215*(Y+.0947*X-11630.)),2,5);
        }
        for(const auto& K:Kanten){
            const V Base=At(V(K.X,K.W-.0859652*K.X,K.H));
            const V F=Axis(V(1,-.0859652,0)).GetSafeNormal()*K.View;
            const V O=Origin,A=Along,B=Out; const double Len=Span;
            Frame(Base,Base+V(F.Y,-F.X,0));
            Rod(Alloy,V(0,0,-10),V(0,0,312),10.,12);
            Block(0,0,123,10,10,127);
            Box(Alloy,-105,105,-12,12,251,372);
            Box(Recess,-100,100,12,15,256,366);
            Box(Lead,-94,94,-9,9,386,423);
            for(double X:{-97.,97.})Rod(Alloy,V(X,0,251),V(X,0,421),7.,10);
            Letter(K.Name,V(0,11,403),26,FColor::White);
            Letter(TEXT("Bern Bahnhof"),V(0,17,352),20,FColor::White);
            const FColor Led(255,183,63);
            Letter(K.One,V(0,17,324),15,Led); Letter(K.Two,V(0,17,298),15,Led);
            if(K.Three){
                const TCHAR* ActiveLine=K.Three;
                if(Host->GetNetMode()==NM_Standalone)
                    ActiveLine=K.View>0.?TEXT("3   Eigerplatz"):TEXT("9   Hirschengraben");
                Letter(ActiveLine,V(0,17,272),15,Led);
            }
            Origin=O;Along=A;Out=B;Span=Len;
        }
    }
    void Station()
    {
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        const double C=Span*.5;
        // Datum at street level. The two-metre DEM is excavated under this structural floor.
        Box(Slate,2099,3733,-1096,32,-58,7);
        for(int I=-8;I<=8;++I)Box(Lead,C+I*90,C+I*90+.65,-1055,30,7.04,7.28);
        for(double X:{C-315.,C+315.})for(int J=-1;J<=1;++J)Box(Chalk,X+J*9,X+J*9+3,-1062,32,7.3,7.66);
        // Concourse margins enclose the surveyed opening. Keep the three doors clear.
        for(double S:{-1.,1.}){
            const double Edge=C+S*805;
            Box(Lead,Edge-18,Edge+18,-1050,26,-42,801);
            Block(Edge,-510,381,20,535,425);
            const double FrontY=S>0.?69.:78.;
            Block(C+S*1858,(FrontY-41.)*.5,1026,1056,(FrontY+41.)*.5,1074);
            for(int N=0;N<5;++N){
                const double X=C+S*(1020+N*420);
                Box(DeepGlass,X-211,X+211,-15,21,-40,798);
                Box(Lead,X-20,X+20,21,45,0,800);
                for(double H:{20.,345.,720.}) Box(Grey,X-210,X+210,22,38,H,H+17);
                if(S>0. && (N==0 || N==4)){
                    Face(Vermilion,V(X-154,57,716),V(X+154,57,716),V(X+154,307,608),V(X-154,307,608),V::UpVector);
                    Face(Oxblood,V(X-154,57,714),V(X+154,57,714),V(X+154,307,606),V(X-154,307,606),-V::UpVector);
                    Box(Vermilion,X-154,X+154,305,309,589,609);
                    for(double D:{-148.,148.})Rod(Alloy,V(X+D,62,549),V(X+D,301,601),2.5,6);
                }
            }
            for(int J=0;J<4;++J){
                const double Y=-205-238*J, X=Edge-S*26;
                Box(J%2?Pine:Oxblood,X-5,X+5,Y-75,Y+75,72,305);
                Box(Canvas,X-8,X+8,Y-65,Y+65,191,204);
                Box(Brass,X-8,X+8,Y-55,Y+55,109,118);
            }
            if(S>0.)for(int J=0;J<3;++J){
                const double X=C+1240.+J*530.,Y=443.+J*65.,G=5.+.01*Y;
                Block(X,Y,G+52.,110,43,54);
                if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
                Rod(PowderSteel,V(X,Y,G-1),V(X,Y,G+6),29,16);
                Rod(Oak,V(X,Y,G+5),V(X,Y,G+302),3.6,8);
                Rod(WalnutSeat,V(X,Y,G+99),V(X,Y,G+105),44,20);
                Rod(Brass,V(X,Y,G+95),V(X,Y,G+99),9,7);
                const EFinish Cloth=J==1?Canvas:Copper;
                auto Sun=[&](int K,double R,double H){
                    const double Angle=K*UE_DOUBLE_PI/4.+.15*J;
                    return V(X+R*FMath::Cos(Angle),Y+R*FMath::Sin(Angle),G+H);
                };
                for(int K=0;K<8;++K){
                    const V A=Sun(K,3,298),B=Sun(K+1,3,298),D=Sun(K,155,251),E=Sun(K+1,155,251),H(0,0,.9);
                    Face(Cloth,A,B,E,D,V::UpVector);
                    Face(J==1?Chalk:CopperShade,A-H,B-H,E-H,D-H,-V::UpVector);
                    Face(Cloth,D,E,E-5.*H,D-5.*H,D-V(X,Y,D.Z));
                    Rod(Oak,A-H,D-H,1.4,5);Rod(Oak,Sun(K,2,237),Sun(K,82,272),1.15,4);
                }
                for(double Side:{-1.,1.}){
                    const double U=X+Side*86.;
                    for(double A:{-1.,1.})for(double B:{-1.,1.})
                        Rod(Alloy,V(U+A*21,Y+B*20,G-.5+.2*B),V(U+A*16,Y+B*15,G+71),1.5,5);
                    Rod(Alloy,V(U-19*Side,Y-19,G+26),V(U-19*Side,Y+19,G+26),1.6,5);
                    Box(WalnutSeat,U-20,U+20,Y-19,Y+19,G+70,G+75);
                    for(double A:{-16.,16.})Rod(Alloy,V(U+16*Side,Y+A,G+71),V(U+22*Side,Y+A,G+105),1.6,5);
                    for(int K=0;K<3;++K){
                        const double M=U+Side*(19.+K*1.5);
                        Box(WalnutSeat,M-1,M+1,Y-18,Y+18,G+87+K*7,G+93+K*7);
                    }
                }
            }
        }
        Box(Slate,C-808,C+808,-1062,24,356,391);
        Block(C,0,1217,806,38,864);
        Box(Lead,C-808,C+808,-1071,-1045,584,798);
        Box(DeepGlass,C-808,C+808,-220,-199,376,814);
        for(int I=-3;I<=3;++I){
            const double X=C+I*233;
            Box(Grey,X-7,X+7,-209,-193,382,814);
            for(int J=0;J<4;++J) Box(Honey,X-61,X+61,-908+233*J,-894+233*J,351,356);
        }
        // Dark portal, single central column and the two recessed door heads.
        Box(Lead,C-26,C+26,-64,55,-12,798);
        Block(C,-4.5,178,26,59.5,186);
        for(double D:{-1.,1.}){
            const double X=C+D*754.;
            Box(Lead,X-16,X+16,-54,54,2,806);
            Block(X,0,176,16,54,183);
            for(double Q:{128.,605.}){
                const double B=C+D*Q;
                Box(Alloy,B-5,B+5,-115,-102,7,310);
                const double R=B+D*(Q<300.?-88.:114.);
                Face(ShopPane,V(B,-112,8),V(R,-112,8),V(R,-112,306),V(B,-112,306),V::RightVector);
                const double L=FMath::Min(B,R),H=FMath::Max(B,R);
                const double JambL=FMath::Min(L,B-5.),JambR=FMath::Max(H,B+5.);
                Block((JambL+JambR)*.5,-109.,158.5,(JambR-JambL)*.5,7.,151.5);
                Box(PowderSteel,R<B?R:R-4,R<B?R+4:R,-115,-104,22,294);
                Box(Alloy,L,H,-115,-104,289,294);
                Box(Chalk,L,H,-110,-108,135,140);
                Box(Lead,L,H,-116,-105,8,22);
                Box(Alloy,L,H,-111,-105,22,25);
                for(double Mark=L+6;Mark<H-4.;Mark+=14.)Box(Chalk,Mark,Mark+4,-110,-108,147,151);
            }
        }
        // Station threshold: rails, drive covers, sensor windows and ribbed soffits.
        // All trim stays outside the pedestrian collision sections.
        for(double Side:{-1.,1.}){
            const double Mid=C+Side*380.;
            Box(Recess,Mid-347,Mid+347,-155,-45,294,331);
            Box(Alloy,Mid-347,Mid+347,-66,-43,298,319);
            Box(Lead,Mid-42,Mid+42,-58,-40,282,305);
            Box(DeepGlass,Mid-29,Mid+29,-42,-38,285,295);
            Box(Honey,Mid-275,Mid+275,-81,-73,292,294);
            for(double D:{-143.,-131.,-119.})Box(Alloy,Mid-338,Mid+338,D,D+2.4,7.36,7.62);
            for(int J=0;J<13;++J){
                const double D=-183.-J*12.;
                Box(Grey,Mid-341,Mid+341,D,D+5,341,350);
            }
            for(double Shift:{-235.,235.}){
                const double LightX=Mid+Shift;
                Box(Lead,LightX-9,LightX+9,-334,-174,337,344);
                Box(Honey,LightX-5,LightX+5,-330,-178,335,337);
            }
        }
        // Recessed main opening and steel cantilevers above the pavement.
        Box(Lead,C-798,C+798,-44,51,306,357);
        Box(SbbBlue,C-452,C+452,51,55,309,353);
        Letter(TEXT("Bern    |    Gleise  1 - 13"),V(C,60,331),32,FColor::White);
        Box(Recess,C-797,C+797,-189,-178,420,788);
        Box(Lead,C-790,C+790,-18,86,356,412);
        Box(Alloy,C-790,C+790,80,91,407,413);
        Box(Alloy,C-22,C+22,-65,63,410,803);
        for(int I=-5;I<=5;++I){
            const double U=C+I*143.;
            Face(ShopPane,V(U-70,36,414),V(U+70,36,414),V(U+70,36,500),V(U-70,36,500),V::RightVector);
            Box(Alloy,U-71,U-68,37,47,410,508);
            Box(Honey,U-50,U+50,-172,-163,679,683);
        }
        Rod(Alloy,V(C-792,48,508),V(C+792,48,508),4.);
        for(double S:{-1.,1.}){
            const double U=C+S*1855.;
            Box(Lead,U-1046,U+1046,47,276,337,369);
            Box(Chalk,U-1046,U+1046,276,284,353,371);
            for(int I=-6;I<=6;++I){
                const double X=U+I*157.;
                Box(Alloy,X-4,X+4,42,56,-6,793);
                Box(Honey,X-50,X+50,169,176,334,338);
                if(S<0. && I%3==0)Rod(Alloy,V(X,269,368),V(X,57,544),3.,6);
                if(S>0.){
                    Face(ShopPane,V(X-76,77,401),V(X+76,77,401),V(X+76,77,512),V(X-76,77,512),V::RightVector);
                    Box(Lead,X-78,X-73,78,89,401,534);
                }
            }
            if(S>0.)Rod(Alloy,V(U-1024,92,534),V(U+1024,92,534),4.);
        }
        Box(Lead,220,1460,47,295,288,334);
        for(double U:{236.,1444.})Box(Lead,U-15,U+15,46,296,-12,288);
        for(int I=0;I<4;++I)Cycle(545+I*205.,821+I*19.,I%2?Lead:Vermilion,5.+.01*(821+I*19.));
        // Keep the vestibule sightline to the central timetable open.
        for(double D:{-1.,1.}){
            const double X=C+D*666;
            Box(Lead,X-62,X+62,-1040,-952,-18,224);
            Box(Vermilion,X-58,X+58,-952,-936,24,220);
            Box(Recess,X-49,X+49,-936,-929,87,173);
            Box(RailShade,X-41,X+41,-929,-924,105,155);
            Box(Canvas,X-38,X+38,-924,-921,147,152);
            Box(Honey,X-35,X+11,-924,-921,115,126);
            Box(DeepGlass,X+17,X+36,-924,-921,115,126);
            Letter(TEXT("Bern"),V(X-23,-919,136),7,FColor::White);
            Letter(TEXT("Billet"),V(X-12,-919,120),6,FColor::Black);
            for(int J=0;J<4;++J)Box(Canvas,X-37+19*J,X-21+19*J,-924,-921,108,111);
            Box(Alloy,X+7,X+44,-939,-922,70,100);
            Box(Recess,X+12,X+39,-923,-919,90,95);
            Box(Myrtle,X+14,X+37,-920,-918,92,93);
            for(int I=0;I<3;++I)for(int J=0;J<4;++J)Box(I==2 && J==3?Myrtle:Lead,X+14+8*I,X+20+8*I,-923,-919,84-4*J,87-4*J);
            Rod(Lead,V(X-29,-935,79),V(X-29,-921,79),10.,14);
            Box(Recess,X-30,X-28,-922,-919,72,86);
            Box(Alloy,X-52,X+52,-938,-934,26,32);
            for(int J=0;J<4;++J)Box(Lead,X-54,X-41,-936,-934,40+3*J,41+3*J);
            Box(Lead,X-31,X+31,-936,-921,53,65);
            Box(Recess,X-27,X+27,-922,-919,55,62);
            Letter(TEXT("Billette"),V(X,-931,196),23,FColor::White);
            Block(X,-984,112,62,59,111);
            for(int I=0;I<5;++I)Box(Lead,X-89,X+89,-879+I*43,-878+I*43,7.5,8.);
        }
        Glow(V(C,-562,276),5890.f,840.f,4200.f);
        for(double S:{-1.,1.}){
            Glow(V(C+S*571,-528,278),4300.f,730.f,4430.f);
            Glow(V(C+S*1347,402,275),52500.f,1030.f,4150.f,7500.f);
            if(S<0.)Letter(TEXT("BRAUHAUS"),V(852,302,310),30,FColor::White);
        }
        for(double H:{353.,786.,2037.}) Box(Grey,-5,Span+5,-12,104,H-3,H+47);
#include "SLBahnhofFassade.inl"
        // Return the double skin onto both flanks. Twelve facets carry each rounded glass corner.
        for(double S:{-1.,1.}){
            const double X=S<0.?34.:Span-34.;
            auto Round=[&](double T,double Radius,double H){return V(X+S*Radius*FMath::Sin(T),-12.+Radius*FMath::Cos(T),H);};
            for(int K=0;K<12;++K){
                const double A=K*PI/24.,B=(K+1)*PI/24.;
                const V Normal(S*FMath::Sin(A),FMath::Cos(A),0.);
                for(double H:{820.,1222.,1624.}){
                    Face(RailShade,Round(A,69,H),Round(B,69,H),Round(B,69,H+404),Round(A,69,H+404),Normal);
                    Face(ShopPane,Round(A,117,H),Round(B,117,H),Round(B,117,H+404),Round(A,117,H+404),Normal);
                    Rod(Alloy,Round(A,118,H),Round(B,118,H),5.5);
                }
                if(K%3==0)Rod(Alloy,Round(A,118,811),Round(A,118,2162),2.8);
                Rod(Alloy,Round(A,118,2065),Round(B,118,2065),9.);
                Rod(Alloy,Round(A,118,2162),Round(B,118,2162),4.);
            }
            for(int K=0;K<6;++K){
                const double Y=-12.-180.*K,U=X+S*116.;
                for(double Z:{822.,1224.,1626.}){
                    Face(K%3?RailBlue:RailShade,V(U-42*S,Y,Z),V(U-42*S,Y-180,Z),V(U-42*S,Y-180,Z+402),V(U-42*S,Y,Z+402),V(S,0,0));
                    Face(ShopPane,V(U,Y,Z),V(U,Y-180,Z),V(U,Y-180,Z+402),V(U,Y,Z+402),V(S,0,0));
                    Rod(Alloy,V(U,Y,Z),V(U,Y-180,Z),5.);
                }
                Rod(Alloy,V(U,Y,802),V(U,Y,2158),3.8);
            }
        }
        // Offset dining deck above the restaurant and planted balustrade.
        Box(Alloy,3745,5856,70,345,365,398);
        Box(Lead,3745,5856,336,347,354,371);
        for(int N=0;N<12;++N){
            const double X=3752.+N*174.;
            Box(Alloy,X-4,X+4,327,340,394,497);
            Face(ShopPane,V(X,333,400),V(X+173,333,400),V(X+173,333,494),V(X,333,494),V::RightVector);
            Box(RailShade,X+2,X+170,319,326,400,467);
            if(N%3==0)Herbs(X+72,312,457,70,N+47);
        }
        Rod(Alloy,V(3746,339,497),V(5849,339,497),4.);
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            for(double X:{4260.,4600.,4940.,5280.}){
                const V Peak(X,221,686);
                Rod(Lead,V(X,221,398),Peak,3.,7);
                Rod(Brass,Peak,Peak+V(0,0,7),6.,8);
                auto Rim=[&](int J,double R,double H){const double A=(J+.5)*UE_DOUBLE_PI/4.;return V(X+R*FMath::Cos(A),221.+R*FMath::Sin(A),H);};
                for(int J=0;J<8;++J){
                    const V A=Rim(J,5,685),B=Rim(J+1,5,685),D=Rim(J,152,602),E=Rim(J+1,152,602),H(0,0,1.5);
                    Face(J%3?Vermilion:Terracotta,A,B,E,D,V::UpVector);
                    Face(Oxblood,A-H,B-H,E-H,D-H,-V::UpVector);
                    Face(Vermilion,D,E,E-H*5.,D-H*5.,(D+E)*.5-V(X,221,602));
                    Rod(Alloy,A-H,D-H,1.3,5);
                }
            }
        }
        Box(Lead,3764,5825,347,352,354,403);
        Letter(TEXT("tibits"),V(4830,355,379),48,FColor::White);
        // SBB double arrow and letter sign are mounted ahead of the outer glass.
        Box(Vermilion,4910,5081,118,127,865,959);
        Box(Canvas,4930,5061,128,130,906,918);Box(Canvas,4989,5001,128,130,881,943);
        for(double S:{-1.,1.})for(double D:{-1.,1.})Rod(Canvas,V(4995+S*63,130,912),V(4995+S*33,130,912+26*D),6.,7);
        Box(Lead,5082,5790,117,125,863,961);
        Letter(TEXT("SBB CFF FFS"),V(5436,129,912),86,FColor::White);
        const V Hub(417,151,1826);
        Rod(Lead,Hub-V(0,24,0),Hub,147,48); Rod(Canvas,Hub,Hub+V(0,4,0),136,48);
        auto Tick=[&](double A,double R){return Hub+V(FMath::Sin(A)*R,8,FMath::Cos(A)*R);};
        for(int I=0;I<60;++I){const double A=2*PI*I/60.;Rod(Recess,Tick(A,128),Tick(A,I%5?117:96),I%5?1.6:4.,5);}
        Rod(Recess,Tick(5.34,-15),Tick(5.34,81),8); Rod(Recess,Tick(1.12,-15),Tick(1.12,113),6);
        Rod(Vermilion,Tick(3.7,-15),Tick(3.7,98),3.); Rod(Vermilion,Tick(3.7,98),Tick(3.7,98)+V(0,5,0),12,16);
        // Keep the surveyed 203 glass triangles. Fit the joint pattern to 66 strips.
        struct FBand {double Y,L,R,H;};
        const FBand Rows[]={{5094,2428,3398,650},{5357,2083,3745,611},{5520,2037,3791,586},{6096,1967,3867,551},{7159,1844,3984,512},{7800,1769,4056,608},{8193,1713,4109,715},{9152,1513,4384,961},{9342,1460,4463,1012},{10035,1245,4756,1115},{10841,980,4980,1115},{11317,940,5040,1115},{11950,1080,5044,983},{12428,1405,4948,883},{13003,2165,4630,701},{13338,2760,4220,581},{13529,3460,3466,490}};
        auto Roof=[&](double Y,double T,double Lift){
            int K=1;
            while(K+1<int(UE_ARRAY_COUNT(Rows)) && Rows[K].Y<Y)++K;
            const auto& A=Rows[K-1];const auto& B=Rows[K];
            const double F=(Y-A.Y)/(B.Y-A.Y);
            const double X=FMath::Lerp(FMath::Lerp(A.L,A.R,T),FMath::Lerp(B.L,B.R,T),F);
            const double W=Y+.0947*X;
            const double Z=Y<10035.?FMath::Lerp(A.H,B.H,F):1115.-.2215*FMath::Max(0.,W-11630.)-.142*FMath::Max(0.,W-12934.);
            return V(X,Y,Z+Lift);
        };
        constexpr int Tiles[]={4,5,5,5,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,8,8,8,8,8,9,9,9,9,10,10,10,10,11,11,11,11,11,11,11,12,12,12,12,11,11,11,11,10,10,9,9,8,7,7,6,4,3};
        auto Joist=[&](V A,V B,V S,double Height,bool Caps=false){
            const V H(0,0,Height);
            Face(Alloy,A+S,B+S,B+S+H,A+S+H,S);
            Face(Alloy,A-S,B-S,B-S+H,A-S+H,-S);
            Face(Lead,A-S,A+S,B+S,B-S,-H);
            Face(Alloy,A-S+H,A+S+H,B+S+H,B-S+H,H);
            if(Caps){
                Face(Alloy,A-S,A+S,A+S+H,A-S+H,A-B);
                Face(Alloy,B-S,B+S,B+S+H,B-S+H,B-A);
            }
        };
        int Panes=0;
        for(int K=0;K<int(UE_ARRAY_COUNT(Tiles));++K){
            const double Y=5094.+8435.*K/66.,End=5094.+8435.*(K+1)/66.;
            const int Num=Tiles[K]; Panes+=Num;
            for(int J=0;J<=Num;++J){
                const double T=double(J)/Num;
                const bool Rim=J==0 || J==Num;
                const V A=Roof(Y,T,19),B=Roof(End,T,19);
                if(J<Num)Joist(A,Roof(Y,double(J+1)/Num,19),V(0,1.5,0),12.);
                const V F=A-V(0,0,22),DX(5,0,0),DY(0,5,0);
                Face(Lead,F-DX-DY,F+DX-DY,F+DX+DY,F-DX+DY,-V::UpVector);
                if(Rim)Joist(A,B,V(6,0,0),22.);
                Rod(Lead,A-V(0,0,16),B-V(0,0,16),1.3,4);
                Rod(Alloy,A-V(0,0,22),A,2.35,5);
                if(Rim) Rod(Lead,A-V(0,0,11),B-V(0,0,11),5.5,6);
            }
        }
        constexpr double Supports[][5]={{2390,5520,3435,5520,587},{2300,6600,3530,6600,532},{2170,7800,3680,7800,608},{2000,9342,3910,9342,1012},{1600,11568,4440,11295,1095},{2160,12735,4320,12522,823}};
        const V Ends[]={{2250,12930,0},{2850,13300,0},{3450,13492,0},{4070,13340,0},{4390,13100,0}};
        for(int J=0;J<5;++J){
            const double T=J*.25;
            V Prev(2455.+920.*T,5095,0);
            auto BeamLevel=[&](V M){
                const double L=Roof(M.Y,0,0).X;
                return Roof(M.Y,(M.X-L)/(Roof(M.Y,1,0).X-L),19.);
            };
            auto Reach=[&](V End){
                const int N=FMath::CeilToInt((End.Y-Prev.Y)/120.);
                V A=BeamLevel(Prev);
                for(int I=1;I<=N;++I){
                    const V B=BeamLevel(FMath::Lerp(Prev,End,double(I)/N));
                    Joist(A,B,V(8,0,0),43.); A=B;
                }
                Prev=End;
            };
            for(const auto& R:Supports)Reach(V(FMath::Lerp(R[0],R[2],T),FMath::Lerp(R[1],R[3],T),0));
            Reach(Ends[J]);
        }
        for(const auto& Pair:Supports){
            const V A(Pair[0],Pair[1],Pair[4]),B(Pair[2],Pair[3],Pair[4]),D=(B-A).GetSafeNormal();
            const V P=A-D*FMath::Min(A.Y>12500.?260.:375.,(B-A).Size()*.23),Q=B+D*FMath::Min(375.,(B-A).Size()*.23);
            Joist(P+V(0,0,16),Q+V(0,0,16),V(-D.Y,D.X,0)*15.,73.,true);
            Rod(Lead,P,Q,7.,6); Rod(Honey,P-V(0,0,4),Q-V(0,0,4),4.,6);
            for(V Tip:{A,B}){
                Rod(Alloy,V(Tip.X,Tip.Y,-12),Tip+V(0,0,18),28.5,16);
                Rod(Lead,Tip-V(0,0,19),Tip-V(0,0,15),30.,16);
                Rod(Chalk,Tip-V(0,0,14),Tip,30.,16);
                Block(Tip.X,Tip.Y,Tip.Z*.5,24,24,Tip.Z*.5);
            }
        }
        // Red glazed taxi shelter, open at the kerb, aligned beside the central access.
        Box(Oxblood,1140,1970,3410,3590,297,329);
        Box(Honey,1153,1957,3430,3570,294,297);
        for(double X:{1146.,1964.}){
            Box(Oxblood,X-7,X+7,3410,3590,15,303);
            Block(X,3500,165,8,89,148);
        }
        for(int K=0;K<5;++K){
            const double X=1154.+160.*K;
            Face(ClearPane,V(X,3422,46),V(X+160,3422,46),V(X+160,3422,296),V(X,3422,296),V::RightVector);
            Box(Lead,X,X+4,3417,3427,31,296);
        }
        Box(Oxblood,1140,1970,3410,3430,20,47);
        Block(1555,3421,165,407,6,140);
        Letter(TEXT("TAXI"),V(1555,3429,174),64,FColor::White);
        Box(Oak,1240,1770,3436,3480,84,90);
        for(double X:{1260.,1750.})Box(Lead,X-7,X+7,3436,3479,24,85);
        Block(1505,3460,59,265,26,30);
        for(double X:{1210.,4620.}){
            Rod(Lead,V(X,3098,16),V(X,3098,995),10.);
            Box(Vermilion,X-60,X+60,3079,3114,25,420);
            Letter(TEXT("i"),V(X,3117,349),119,FColor::White);
            Block(X,3098,209,58,20,207);
        }
        // Station crossing in the facade frame. The four buttons face the waiting areas.
        for(double X:{2110.,3790.}){
            const double Island=34.;
            Rod(Zinc,V(X,2210,Island-12),V(X,2210,Island+812),10.,10);
            Rod(Forged,V(X,2210,Island-6),V(X,2210,Island+31),13.,10);
            Block(X,2210,Island+139,10,10,148);
            for(double Side:{-1.,1.}){
                const double Y=2210.+Side*910., Z=Side<0.?18.5:(X<2950.?51.7:49.7);
                const V Foot(X,Y,Z),FaceDir(0,-Side,0);
                Rod(Zinc,Foot-V(0,0,9),Foot+V(0,0,323),5.,9);
                Rod(Forged,Foot-V(0,0,6),Foot+V(0,0,24),8.,9);
                Block(X,Y,Z+152,7,7,158);
                Box(Canvas,X-16,X+16,Y-11,Y+11,Z+236,Z+310);
                Box(Lead,X-14,X+14,Y-12,Y+12,Z+238,Z+308);
                for(int Lamp=0;Lamp<2;++Lamp){
                    const V Centre=Foot+V(0,0,290.-Lamp*34.);
                    Rod(Lamp?Myrtle:Oxblood,Centre+FaceDir*12.,Centre+FaceDir*14.,10.,12);
                    const V Hood=Centre+FaceDir*21.;
                    Box(Forged,X-13,X+13,Hood.Y-10,Hood.Y+10,Centre.Z+12.,Centre.Z+14.);
                }
                Box(TrafficYellow,X-7,X+7,Y-8,Y+8,Z+94,Z+120);
                Rod(Alloy,Foot-FaceDir*8.+V(0,0,107),Foot-FaceDir*10.+V(0,0,107),4.,10);
                const V Mast(X,2210,Island+791.),Tip(X,2210.+Side*385.,Island+757.);
                Rod(Forged,Mast,Tip,3.6,6);
                Rod(Lead,Mast-V(0,0,122),Tip,1.7,5);
                Box(Lead,X-39,X+39,Tip.Y-13,Tip.Y+13,Tip.Z-12,Tip.Z);
                Box(Linen,X-34,X+34,Tip.Y-11,Tip.Y+11,Tip.Z-13,Tip.Z-12);
                const V Drop(X,2210.+Side*390.,Island+587.);
                Rod(Lead,Tip,Drop,1.2,5);
                Rod(Zinc,Drop-V(0,33,0),Drop+V(0,33,0),2.1,6);
            }
        }
        // Trolley contact pairs sag between supports. No collision above the street.
        for(double Side:{-1.,1.})for(double Gap:{-33.,33.}){
            const double Y=2210.+Side*390.+Gap;
            const V A(2110,Y,621),B(3790,Y,621),Mid(2950,Y,607);
            Rod(Lead,V(-120,Y,616),A,1.17,5);
            Rod(Lead,A,Mid,1.17,5);
            Rod(Lead,Mid,B,1.17,5);
            Rod(Lead,B,V(5920,Y,615),1.17,5);
        }
        PlatzStop();
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_STATION entrance=3 posts=12 panes=%d"),Panes);
        // North elevation of Heiliggeistkirche. Preserve the actual nave and roof.
        Frame(At(V(5287,4890,0)),At(V(5271,8890,0)));
        Box(Cap,0,4000,-96,4,11,1371);
        Block(2000,-46,690,2000,50,682);
        for(double Z:{351.,381.,1288.,1337.,1371.,1524.})Box(Lime,-10,4010,0,62,Z,Z+22);
        for(int I=0;I<8;++I){
            const double U=200.+I*510.;
            Box(Stone,U-45,U+45,5,63,383,1289);
            Box(Lime,U-60,U+60,5,78,1220,1274);
            Box(Lime,U-53,U+53,5,69,384,430);
            if(I==7)break;
            const double T=U+255.,B=I==3?727.:422.;
            Box(DeepGlass,T-119,T+119,6,13,B,1205);
            Arch(T,47,1060,119,143,32,1279);
            // Fanlights follow the elliptical arch instead of clipping the tracery.
            for(int J=-2;J<=2;++J)Box(Lead,T+39*J-2,T+39*J+2,13,19,B,1060);
            for(double Z=B;Z<=1040.;Z+=74.)Box(Lead,T-119,T+119,14,23,Z,Z+5);
            Box(Bronze,T-119,T+119,14,26,1054,1062);
            for(int Ray=1;Ray<8;++Ray){
                const double Angle=PI*Ray/8.;
                Rod(Lead,V(T,21,1060),V(T+118.*FMath::Cos(Angle),21,1060.+142.*FMath::Sin(Angle)),1.95,5);
            }
            Box(Cap,T-18,T+18,48,64,1197,1253);
            Box(Lime,T-24,T+24,48,69,1248,1260);
            for(double Side:{-1.,1.}){
                const double Edge=T+Side*133.;
                Box(Cap,Edge-21,Edge+21,52,65,1041,1059);
                Box(Lime,Edge-24,Edge+24,51,71,1059,1068);
                for(double Z=B+54;Z<1020;Z+=82.)Box(Grey,Edge-10,Edge+10,52.1,53,Z,Z+1.5);
            }
            for(double S:{-1.,1.})Box(Lime,T+S*132-12,T+S*132+12,6,52,B-9,1060);
            Box(Lime,T-161,T+161,6,68,B-28,B-5);
            if(I==3){
                Box(Oak,T-121,T+121,6,70,87,486);Arch(T,87,459,121,120,20,643);
                Box(Oak,T-120,T+120,7,66,459,580);Box(Brass,T-2,T+2,70,75,108,484);
                Box(Cap,T-205,T+205,7,148,640,667);
                for(double S:{-1.,1.}){
                    Rod(Lime,V(T+S*168,89,88),V(T+S*168,89,643),28.,16);
                    for(double Z:{190.,325.}){
                        const double Mid=T+S*58;
                        Box(Bronze,Mid-43,Mid+43,70,74,Z,Z+110);
                        Box(Oak,Mid-38,Mid+38,74,78,Z+5,Z+105);
                        Box(Recess,Mid-29,Mid+29,78,79,Z+15,Z+95);
                        Box(Oak,Mid-26,Mid+26,79,81,Z+18,Z+92);
                    }
                    Rod(Brass,V(T+S*14,88,202),V(T+S*14,88,249),2.7,8);
                    for(double Z:{202.,249.})Rod(Brass,V(T+S*14,71,Z),V(T+S*14,88,Z),2.5,6);
                }
                Block(T,80,319,180,28,262);
            }
        }
        // Public bench, kept clear of the church entrance.
        Block(2890,123,134,122,24,25);
        for(double X:{2800.,2980.}){
            Box(PowderSteel,X-3,X+3,101,144,103,153);
            Box(PowderSteel,X-3,X+3,96,102,126,197);
        }
        for(int K=0;K<5;++K)Box(WalnutSeat,2768,3012,100+K*9,108+K*9,151,157);
        for(int K=0;K<3;++K)Box(WalnutSeat,2768,3012,102,108,168+K*10,176+K*10);
        Rod(Graphite,V(2968,121,158),V(2968,121,180),4.2,10);
        Rod(Zinc,V(2968,121,180),V(2968,121,184),4.6,10);
        // A rolled mat and a creased duffel on the free end of the bench.
        Rod(Pine,V(2782,126,167),V(2795,126,167),9.,16);
        for(double X:{2786.,2792.})Rod(Oak,V(X,126,167),V(X+1,126,167),9.35,14);
        Box(WornWood,2891,2935,104,137,157,178);
        Rod(DeepGlass,V(2891,121,178),V(2936,121,178),14.,16);
        for(double X:{2899.,2928.}){
            Box(Bronze,X-1,X+1,136,139,158,178);
            Rod(Bronze,V(X,136,178),V(X,121,196),1.4,5);
        }
        Rod(Bronze,V(2899,121,196),V(2928,121,196),1.5,5);
        Rod(GreenCedar,V(2986,118,157),V(2986,118,169),3.4,16);
        Rod(Alloy,V(2986,118,169),V(2986,118,170),3.5,16);
        for(int I=0;I<80;++I)Rod(Cap,V(25+50*I,30,1393),V(25+50*I,30,1526),9.,6);
    }
#include "SLTramCab.inl"
    UMaterialInterface* BodyFinish=nullptr;
    int TramUnit=0; // Each shell uses its own bogie frame.
    bool Route3=false;
    void Tram()
    {
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        const V A=At(V(1100,10763.3,0)),B=At(V(4900,10436.7,0));
        Frame(A,B);
        const double XOffset=293.+TramUnit*538.;
        Frame(V(-XOffset,0,0),V(3800.-XOffset,0,0));
        auto Level=[](double){return 0.;};
        for(int I=TramUnit;!OpenSaloon && I<=TramUnit;++I){
            const double L=39+I*538.,R=L+508.,X=(L+R)*.5,Z=Level(X);
            Box(Recess,L,R,-101,101,Z+18,Z+285);
            Box(Vermilion,L,R,-114,114,Z+29,Z+108);
            Box(Vermilion,L,R,-113,113,Z+265,Z+304);
            Box(Lead,L+32,R-32,-94,94,Z+304,Z+328);
            for(int J=0;J<7;++J) Box(Alloy,X-111+J*32,X-106+J*32,-73,73,Z+328,Z+330);
            if(I>0){
                Box(Recess,L-59,L,-102,102,Z+32,Z+299);
                for(int J=0;J<6;++J) Box(Lead,L-51+J*9,L-48+J*9,-107,107,Z+35,Z+301);
            }
            for(double S:{-1.,1.}){
                auto Strip=[&](int Mat,double P,double Q,double Depth,double H,double Top){
                    Box(Mat,P,Q,S*Depth-1.3,S*Depth+1.3,Z+H,Z+Top);
                };
                Strip(Recess,L,R,111,108,266); Strip(Chalk,L,R,115,103,107);
                for(int J=0;J<4;++J){
                    const double W=L+J*127.;
                    const bool Door=J==((I%2)?2:1);
                    Strip(Door?Recess:Glass,W+5,W+122,114,Door?38:115,254);
                    Strip(RailBlue,W+6,W+121,116,211,232);
                    Strip(Lead,W+7,W+120,116,208,212);
                    if(Door){
                        for(int D=0;D<2;++D){
                            const double P=W+9+D*57.;
                            Strip(DeepGlass,P,P+51,117,61,238);
                            Strip(Lead,P+2,P+5,119,61,238);
                            Strip(Vermilion,P,P+51,118,46,58);
                            Rod(Recess,V(P+25,S*118.3,Z+136),V(P+25,S*119.2,Z+136),7.,14);
                            Rod(Amber,V(P+25,S*119.2,Z+136),V(P+25,S*119.8,Z+136),5.8,14);
                            Rod(Lead,V(P+25,S*119.8,Z+136),V(P+25,S*120.2,Z+136),3.2,14);
                        }
                        Strip(Alloy,W+3,W+124,116,38,43);
                        Strip(Recess,W+8,W+119,116,244,254); Strip(Honey,W+13,W+114,118,247,251);
                    }
                }
                if(I%2==0) for(double K:{X-81,X+81}){
                    Rod(Recess,V(K,43*S,Z+32),V(K,57*S,Z+32),29,16);
                    Rod(Lead,V(K,57*S,Z+32),V(K,62*S,Z+32),18,16);
                }
            }
            if(I==1 || I==5) Letter(TEXT("BERNMOBIL"),V(X,117,Z+283),27,FColor::White);
        }
        for(int J=0;J<2;++J){
            if(TramUnit!=(J?6:0))continue;
            const double X=J?3775.:39.,S=J?1.:-1.,Z=Level(X);
            auto Nose=[&](double H,double D,double W){return V(X+S*D,W,Z+H);};
            for(int I=0;I<5;++I){
                constexpr double H[]={29,61,106,254,288,304},D[]={16,39,38,9,3,0},W[]={91,98,99,94,88,80};
                auto Corn=[&](int K,double T){return Nose(H[K],D[K],T*W[K]);};
                Face(I==2?Glass:I==3?Recess:Vermilion,Corn(I,-1),Corn(I,1),Corn(I+1,1),Corn(I+1,-1),V(S,0,0));
                for(double T:{-1.,1.})Face(Vermilion,Corn(I,T),Corn(I+1,T),Nose(H[I+1],-1,113*T),Nose(H[I],-1,113*T),V(S,T,0));
            }
            Rod(Lead,Nose(106,42,-52),Nose(168,30,38),2.1,6);
            for(double T:{-1.,1.}){
                Rod(Recess,Nose(84,37,76*T),Nose(84,41,76*T),16,16);
                Rod(Honey,Nose(84,41,76*T),Nose(84,42,76*T),9,16);
                Rod(Lead,Nose(217,3,109*T),Nose(211,23,136*T),2.2,6);
                Rod(Recess,Nose(197,23,136*T),Nose(221,23,136*T),6,14);
            }
            const V Before=Along,Side=Out;
            Out=Before*S;Along=-Side*S;
            Letter(StationTrain?TEXT("5   Bern HB"):Route3?(J?TEXT("3   Bahnhof"):TEXT("3   Weissenbühl")):(J?TEXT("9   Wankdorf"):TEXT("9   Wabern")),V(0,S*X+14,Z+269),22,FColor(255,197,88));
            Along=Before; Out=Side;
        }
        if(TramUnit!=2)return;
        if(StationTrain){
            for(double S:{-1.,1.}){
                Rod(Lead,V(1530,S*39,330),V(1320,S*31,406),4,8);
                Rod(Lead,V(1320,S*31,406),V(1500,S*28,487),3,8);
            }
            Rod(Lead,V(1500,-84,487),V(1500,84,487),2,8);
            return;
        }
        for(double S:{-1.,1.}){
            Rod(Lead,V(1530,S*39,330),V(1320,S*31,463),4,8);
            Rod(Lead,V(1320,S*31,463),V(1500,S*28,601),3,8);
            Rod(Lead,V(1500,S*28,601),V(1500,S*84,608),3,8);
        }
        Rod(Lead,V(1500,-84,608),V(1500,84,608),2,8);
    }
    void NeuengassPassage(){
        Frame(V(-92110,-21346,3654),V(-86451,-22739,3654));
        // Floor-to-floor link. Geometry and blockers are also built on the authority.
        constexpr double Centre=-5200.,Bottom=9290.,Finish=10095.,Rise=376./24.,Run=(Finish-Bottom)/24.;
        Box(Slate,4904,Bottom,-5510,-4890,-45,0);
        Box(Slate,4858,Bottom,-5530,-4870,286,307);
        Box(Slate,5030,5520,-5545,-4855,306,366);
        // Seal both ends of the former takeaway alcove up to the original shell.
        Box(Slate,4840,4920,-6030,-5510,-8,290);
        Box(Slate,4840,4920,-4890,-4705,-8,290);
        for(double S:{-1.,1.}){
            const double Y=Centre+S*321.,Edge=Centre+S*310.;
            Box(Slate,4899,Finish,Y-11,Y+11,-21,286);
            Box(Slate,Bottom,Finish,Y-11,Y+11,285,371);
            Box(RedMetal,Bottom-4,Finish,Edge-4,Edge+4,1,381);
            Box(RedMetal,Bottom-16,Bottom,Edge-9,Edge+9,281,382);
            Block((Finish+Bottom)*.5,Edge,425,(Finish-Bottom)*.5+2.,6,54);
            for(int J=0;J<8;++J){
                const double U=Bottom+(Finish-Bottom)*J/8.;
                const V A(U,Edge,380),B(U+99.9,Edge,380),H(0,0,99);
                Face(ClearPane,A,B,B+H,A+H,V(0,S,0));
                Face(ClearPane,A,B,B+H,A+H,V(0,-S,0));
                Rod(Alloy,A,A+H,1.9,5);
            }
            Rod(Alloy,V(Bottom,Edge,480),V(Finish,Edge,480),3,7);
            const double Divider=Centre+S*152.;
            for(double D:{Divider,Edge-S*12.}){
                const V A(Bottom,D,0),B(Finish,D,376.),H(0,0,93);
                const V Mid=(A+B+H)*.5;
                if(D==Divider)Block(Mid.X,D,Mid.Z,(B-A).Size()*.5,5,45,B-A);
                for(double Side:{-1.,1.})Face(Alloy,A,B,B+H,A+H,V(0,Side,0));
                Rod(Forged,A+H,B+H,5,8);
                Rod(Alloy,A+H*.72,B+H*.72,3,6);
                for(double X:{Bottom,Finish}){
                    const double Z=X==Bottom?0.:376.;
                    V Prev(X,D,Z+93.);
                    for(int J=1;J<=8;++J){
                        const double Angle=J*PI/8.;
                        V Next(X+(X==Bottom?-1.:1.)*31.*FMath::Sin(Angle),D,Z+62.+31.*FMath::Cos(Angle));
                        Rod(Forged,Prev,Next,4.5,6);Prev=Next;
                    }
                }
            }
        }
        // Fixed stair and two visually distinct, currently stationary escalators.
        for(int K=0;K<24;++K){
            const double U=Bottom+K*Run,Z=(K+1)*Rise;
            Box(Stone,U,U+Run,-5510,-4890,-6,Z);
            Box(Cap,U,U+4,Centre-148,Centre+148,Z+.12,Z+.48);
            for(double S:{-1.,1.}){
                const double D=Centre+S*224.;
                Box(Zinc,U-.5,U+Run-.4,D-67,D+67,Z-Rise,Z+.34);
                Box(TrafficYellow,U-.65,U+2,D-67,D+67,Z+.35,Z+.62);
                for(int I=-5;I<=5;++I)
                    Face(Lead,V(U+2,D+I*12-1,Z+.59),V(U+Run,D+I*12-1,Z+.59),V(U+Run,D+I*12+1,Z+.59),V(U+2,D+I*12+1,Z+.59),V::UpVector);
            }
        }
        Box(RedMetal,Bottom-8,Bottom+1,-5511,-4889,283,384);
        Box(Slate,Bottom-14,Bottom+8,-5510,-4890,305,377);
        Block(Bottom, Centre,430,6,315,53);
        for(int J=-3;J<=3;++J){
            const double D=Centre+J*88.;
            for(double S:{-1.,1.})Face(ClearPane,V(Bottom,D-43,380),V(Bottom,D+43,380),
                V(Bottom,D+43,479),V(Bottom,D-43,479),V(S,0,0));
            Rod(Alloy,V(Bottom,D-44,380),V(Bottom,D-44,480),2,5);
        }
        Rod(Alloy,V(Bottom,-5510,480),V(Bottom,-4890,480),3,7);
        // A short counter takes the place of the eighth shop bay without blocking the hall.
        Box(WornWood,6120,7100,-5508,-5406,0,102);
        Box(Cap,6116,7104,-5509,-5400,101,110);
        Block(6610,-5456,54,494,54,55);
        Box(Oxblood,6113,7107,-5510,-5386,212,271);
        for(int J=0;J<6;++J){
            const double X=6156.+155*J;
            Box(LitRoom,X,X+128,-5508,-5492,119,204);
            for(int I=0;I<2;++I){
                Box(Brass,X,X+128,-5492,-5450,119+I*44,122+I*44);
                for(int K=0;K<5;++K){
                    const double A=X+12+K*24;
                    Rod((K+I+J)%2?Honey:Linen,V(A,-5471,122+I*44),V(A,-5471,146+I*44),7,6);
                }
            }
        }
        Letter(TEXT("TAKE AWAY"),V(6610,-5383,242),39,FColor::White);
        for(double Y:{-5499.,-4901.}){
            Box(Lime,4904,Bottom,Y-7,Y+7,1,284);
            Box(Alloy,4903,Bottom,Y-9,Y+9,3,25);
            for(int J=0;J<38;++J)Box(Cap,4920+114*J,4922+114*J,Y-8,Y+8,25,283);
        }
        for(int J=0;J<15;++J){
            const double X=5008.+J*291.;
            Box(Lead,X-7,X+7,-5509,-4891,276,286);
            for(double Y:{-5305.,-5095.})Box(Canvas,X-19,X+19,Y-71,Y+71,270,276);
            if(J%3==1)Glow(V(X,Centre,231),1650.f,540.f,4050.f,2570.f);
        }
        for(int K=-1;K<=1;++K)Box(Canvas,4910,9105,Centre+K*9-2,Centre+K*9+2,.12,.72);
        for(int K=0;K<66;++K)Box(Lead,4906+66*K,4906.5+66*K,-5508,-4892,.04,.1);
        for(double X:{4911.,8692.}){
            Box(SbbBlue,X-9,X+9,-5432,-4968,243,278);
            Block(X,Centre,260.5,12,232,17.5);
            const V O=Origin,A=Along,N=Out;
            Origin=At(V(X,Centre,0));Along=N;Out=-A;
            Letter(TEXT("Neuengasse   ·   Bollwerk"),V(0,11,260.5),26,FColor::White);
            Along=-N;Out=A;
            Letter(TEXT("Bahnhof   ·   Gleise"),V(0,11,260.5),26,FColor::White);
            Origin=O;Along=A;Out=N;
        }
    }
    void BollwerkSteg(){
        Frame(V(-86300,-38600,0),V(-84200,-37880,0));
        auto Deck=[&](double L,double R,double W,double Z){
            Box(Concrete,L,R,-W,W,Z-48,Z);
            Block(.5*(L+R),0,Z-24,(R-L)*.5,W,24);
        };
        auto Rail=[&](V P,V Q){
            const V D=Q-P,M=(P+Q)*.5,U(0,0,114),N=V(-D.Y,D.X,0).GetSafeNormal();
            const int Panels=FMath::Max(1,FMath::CeilToInt32(D.Size()/164.));
            for(int J=0;J<Panels;++J){
                const V Start=P+D*(double(J)/Panels),End=P+D*((J+1.)/Panels)-D.GetSafeNormal()*.8;
                for(double F:{-1.,1.}){
                    const V A=Start+N*F,B=End+N*F;
                    Face(ClearPane,A,B,B+U,A+U,N*F);
                }
                Rod(Alloy,Start,Start+U,1.1,4);
            }
            Rod(Zinc,P+U,Q+U,3,6);Rod(Alloy,P,Q,5,6);
            Block(M.X,M.Y,M.Z+57,D.Size()*.5,4,59,D);
        };
        Deck(-48,2220,160,4540);Deck(2220,2460,290,4540);
        Deck(2220,2460,290,3836);Deck(3090,3280,290,4188);
        for(double F:{-1.,1.}){
            const V Lip(3.437+.27092*160*F,160*F,4540);
            Rail(Lip,V(2220,160*F,4540));
            Rail(Lip,F<0.?V(-449.43,-1671.59,4538):V(2261.84,8336.03,4538));
            Rail(V(2220,160*F,4540),V(2220,290*F,4540));
            Rail(V(2220,290*F,4540),V(2460,290*F,4540));
            Rail(V(2460,290*F,4188-352*F),V(3090,290*F,4188));
            Rail(V(3090,290*F,4188),V(3280,290*F,4188));
            Box(Concrete,2460,2700,107*F-8,107*F+8,3800,4785);
            for(int K=0;K<10;++K)Box(Zinc,K*218+7,K*218+12,160*F-1,160*F+1,4492,4539);
            Rod(Forged,V(2460,272*F,4278-352*F),V(3090,272*F,4278),3,6);
        }
        Rail(V(3280,-290,4188),V(3280,290,4188));
        Rail(V(2460,115,4540),V(2460,290,4540));
        for(int I=0;I<21;++I){
            const double X=2460+30*I,H=352.*(I+1)/21.;
            Box(Slate,X,X+30,115,290,3800,3836+H);
            Box(Slate,X,X+30,-290,-115,3800,4540-H);
            Box(Zinc,X,X+3,116,289,3836.4+H,3837.+H);
            Box(Zinc,X+27,X+30,-289,-116,4540.4-H,4541.-H);
        }
        Box(Concrete,2700,3090,-115,115,3800,4530);Block(2895,0,4165,195,115,365);
        Block(2580,0,4292.5,120,115,492.5);
        Box(Lead,2693,2700,-99,99,3800,4785);Box(ClearPane,2460,2463,-99,99,3836,4770);
        Box(Concrete,2460,2700,-99,99,4770,4785);
        for(double Z:{3836.,4540.}){
            Box(Alloy,2458,2464,-99,99,Z+206,Z+224);
            Box(Zinc,2457,2461,-2,2,Z,Z+206);
            Box(Alloy,2457,2462,82,98,Z+102,Z+126);
            Box(Amber,2456,2457,86,94,Z+108,Z+116);
        }
        Box(Lead,1169,1211,113,161,4380,4492);
        for(int I=0;I<3;++I)Rod(I?Recess:Vermilion,V(1190,161,4465-32*I),V(1190,166,4465-32*I),11,14);
    }
    void Aarbergertor(){
        if(!FApp::CanEverRender())return;
        auto Sheet=[&](int Id,double L,double R,double Y,double Z,double H){Face(Id,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);};
        auto Post=[&](V P,V Q,int Bays){
            Frame(P,Q);const double D=Span/Bays;
            Box(Grey,0,Span,-3,14,3670,3959);
            Box(Cap,0,Span,-3,11,3959,5818);
            for(double Z:{3959.,4462.,4938.,5390.,5784.})Box(Chalk,0,Span,11,38,Z,Z+21);
            for(double Z=3990;Z<4445;Z+=37)Sheet(Bronze,0,Span,12,Z,Z+3.2);
            for(int I=0;I<Bays;++I){
                const double X=(I+.5)*D;
                Sheet(Glass,X-131,X+131,15,3960,4298);
                auto Arc=[&](double J,double R){const double T=J*PI/12.;return V(X+R*FMath::Cos(T),23,4298+R*FMath::Sin(T));};
                for(int K=0;K<12;++K){
                    Face(Cap,Arc(K,131),Arc(K+1,131),Arc(K+1,150),Arc(K,150),V::RightVector);
                    Face(Glass,Arc(K,131),Arc(K+1,131),V(Arc(K+1,131).X,15,4298),V(Arc(K,131).X,15,4298),V::RightVector);
                }
                for(int J=-4;J<=4;++J)Box(Bronze,X+J*30-1.5,X+J*30+1.5,16,25,3961,4295);
                Box(Bronze,X-132,X+132,16,26,4280,4301);
                if(I)Rod(Cap,V(X-D*.5,23,4481),V(X-D*.5,23,5400),36,10);
                for(int H=0;H<2;++H)for(double O:{-73.,73.}){
                    const double L=X+O-61,R=L+122,Z=4509+H*452;
                    Sheet((I+H)%3?Glass:DeepGlass,L,R,14,Z,Z+322);
                    Box(Cap,L-9,R+9,12,33,Z-13,Z);
                    if((I*3+H+(O>0.?1:0))%5<2)Face(Chalk,V(L,19,Z+322),V(R,19,Z+322),V(R,81,Z+81),V(L,81,Z+81),V::RightVector);
                    else Sheet(Lead,L+59,L+63,16,Z,Z+322);
                }
                Sheet(DeepGlass,X-86,X+86,15,5475,5708);Box(Chalk,X-93,X+93,11,27,5707,5728);
            }
        };
        Post(V(-83706,-45790,0),V(-84008,-40774,0),11);
        Post(V(-84064,-40762,0),V(-84111,-40006,0),1);
        Post(V(-84079,-39958,0),V(-83095,-39602,0),2);
        Box(Oxblood,45,190,14,18,4138,4170);
        Letter(TEXT("Aarbergergasse"),V(117,19,4154),15,FColor(255,247,222));
        auto Corner=[&](V P,V Q,int Bays,bool West){
            Frame(P,Q);const double Pitch=Span/Bays;
            Box(Cap,0,Span,-4,10,3810,5435);
            Box(Grey,0,Span,10,19,3810,3905);
            Box(Lead,0,Span,11,West?114.:33.,4206,4232);
            for(double Z:{4260.,4640.,5020.,5398.})Box(Chalk,0,Span,10,32,Z,Z+19);
            for(int I=0;I<Bays;++I){
                const double X=Pitch*(I+.5),R=Pitch*.5-15;
                if(West && I==1){
                    Box(Grey,X-R,X+R,10,19,3830,4202);
                    Sheet(Canvas,X-94,X+94,20,4011,4052);
                    Sheet(Glass,X-94,X+94,20,4002,4011);
                    Letter(TEXT("BOLLWERK 21"),V(X,21,4032),23,FColor(36,33,32));
                }else{
                    Sheet(I%3?Glass:DeepGlass,X-R,X+R,20,3905,4206);
                    Box(Vermilion,X-3,X+3,20,27,3905,4206);Box(Vermilion,X-R,X+R,20,26,4142,4149);
                    for(double K:{X-R,X+R})Box(Vermilion,K-4,K+4,15,28,3905,4206);
                    Sheet(I%2?LitRoom:LitShade,X-R+13,X-10,21,4123-I*7,4137);
                }
                for(double H:{4319.,4699.,5079.}){
                    Sheet(DeepGlass,X-87,X+87,13,H,H+251);
                    for(double J:{-40.,40.})Sheet(Glass,X+J-37,X+J+37,15,H+8,H+244);
                    if((I+int(H))%3!=1){
                        const double End=H+93.+19.*((I*5+int(H))%5);
                        Sheet(Myrtle,X-82,X+82,19,End,H+248);
                        for(double Z=End;Z<H+245;Z+=15.)Sheet(Thyme,X-81,X+81,20,Z,Z+3.);
                    }
                    Box(Cap,X-96,X+96,10,38,H-17,H);Box(Chalk,X-94,X+94,10,25,H+251,H+269);
                }
            }
            if(West)for(double Z:{4302.,4682.}){
                const double L=Pitch*.13,R=Pitch*2.87;
                Box(Cap,L,R,20,152,Z-23,Z);
                for(double M:{L+46.,(L+R)*.5,R-46.})Rod(Cap,V(M,15,Z-65),V(M,126,Z-21),9.,7);
                for(double H:{13.,85.,98.}){
                    Rod(Forged,V(L,148,Z+H),V(R,148,Z+H),2.2,5);
                    for(double M:{L,R})Rod(Forged,V(M,18,Z+H),V(M,148,Z+H),2.2,5);
                }
                for(int J=0;J<=32;++J){
                    const double A=FMath::Lerp(L,R,J/32.);
                    Rod(Forged,V(A,148,Z),V(A,148,Z+98),J%4?1.4:2.4,5);
                    if(J==32)continue;
                    auto Curl=[&](int K){return V(A+13.+10.*FMath::Cos(PI*.25*K),148,Z+49.+28.*FMath::Sin(PI*.25*K));};
                    for(int K=0;K<8;++K)Rod(Forged,Curl(K),Curl(K+1),1.,4);
                }
                for(double M:{L,R})for(int K=0;K<7;++K)Rod(Forged,V(M,27+K*17,Z),V(M,27+K*17,Z+98),1.45,5);
            }
        };
        Corner(V(-84266,-37275,0),V(-84407,-35117,0),7,true);
        Corner(V(-83286,-36944,0),V(-84249,-37287,0),3,false);
    }
    void Neuengasse(){
        for(int J=0;J<2;++J){
            if(J)Frame(V(-84612,-29835,0),V(-83261,-29588,0));
            else Frame(V(-84623,-31976,0),V(-84612,-29835,0));
            const int N=J?3:5;
            Box(Masonry,0,Span,-6,6,3900,5792);
            for(double Z:{4465.,4835.,5186.,5535.,5750.}){
                Box(Cap,-6,Span+6,5,31,Z,Z+16);
                Box(Grey,-8,Span+8,4,39,Z+16,Z+24);
            }
            Box(PaleStone,-28,Span+28,-12,84,5760,5781);
            for(int K=0;K<N;++K){
                const double C=J?291.+K*446.:Span*(K+.5)/N;
                const double L=K?C-(J?223.:Span/(N*2)):0.;
                const double R=K==N-1?Span:C+(J?223.:Span/(N*2));
                const double W=J?155.:142.;
                const bool Door=J?K==0:K==2;
                for(double D:{-1.,1.}){
                    const double X=C+W*D;
                    Box(Cap,D<0?L:X,D<0?X:R,4,52,3890,4465);
                    Box(Grey,D<0?L:X,D<0?X:R,51,58,3910,4075);
                    Box(Bronze,C+D*110-3,C+D*110+3,16,24,4020,4304);
                }
                Arch(C,52,4298,W,125,30,4465);
                Box(Door?Glass:DeepGlass,C-W,C+W,7,17,3900,4446);
                Box(Bronze,C-5,C+5,16,22,3950,4423);
                Box(Bronze,C-W,C+W,16,24,4296,4306);
                if(!J && !Door)Box(Grey,C-W,C+W,7,55,3890,4084);
                Box(Cap,C-26,C+26,51,68,4420,4469);
                for(int I=0;I<3;++I)for(double D:{-71.,71.}){
                    const double Z=4541.+348.*I,X=C+D;
                    Sash(X,10,Z,104,204,3*K+I+1,false);
                    Box(Forged,X-50,X+50,26,40,Z+36,Z+39);
                    for(int M=-2;M<=2;++M)Rod(Forged,V(X+M*22,37,Z),V(X+M*22,37,Z+37),1.25,4);
                }
                Box(Masonry,C-80,C+80,-188,-81,5800,6075);
                Box(DeepGlass,C-60,C+60,-84,-75,5868,6054);
                Box(Canvas,C-3,C+3,-75,-70,5867,6056);
                for(double D:{-1.,1.}){
                    Face(Terracotta,V(C,21,6161),V(C+D*101,21,6061),V(C+D*101,-284,6061),V(C,-331,6161),V::UpVector);
                    Rod(PaleStone,V(C,19,6153),V(C+D*100,19,6054),8.,6);
                }
                if(J){
                    constexpr int Stripes=22;
                    for(int I=0;I<Stripes;++I){
                        const double A=C-218.+436.*I/Stripes,B=C-218.+436.*(I+1)/Stripes;
                        Face(I%2?Grey:Canvas,V(A,49,4438),V(B,49,4438),V(B,232,4319),V(A,232,4319),V::UpVector);
                    }
                    Box(Forged,C-218,C+218,227,234,4292,4321);
                    Letter(TEXT("CIRO     PIZZA AL METRO"),V(C,236,4306),17,FColor(238,236,227));
                    Face(ShopPane,V(C-W,28,4030),V(C+W,28,4030),V(C+W,28,4295),V(C-W,28,4295),V::RightVector);
                    Box(Honey,C-117,C+117,16,22,4170,4183);
                    Box(Oak,C-W,C+W,17,31,4060,4106);
                }else if(K<2){
                    Box(Pine,C-156,C+156,49,74,4265,4313);
                    if(!K)Letter(TEXT("APOTHEKE"),V(C,76,4289),27,FColor::White);
                }
            }
            Box(Cap,3,Span-3,7,41,4479,4530);
            Letter(J?TEXT("LA GENEVOISE  ASSURANCES VIE"):TEXT("GENFER LEBENSVERSICHERUNGS GESELLSCHAFT"),
                V(Span*.5,44,4506),26,FColor(59,48,33));
            const double X=J?101.:Span-118.;
            Box(Forged,X-98,X+98,53,78,4422,4459);
            Letter(J?TEXT("Neuengasse"):TEXT("Bollwerk"),V(X,79,4440),18,FColor::White);
        }
    }
    void BahnhofFlanks()
    {
        Frame(V(-86451,-22739,4090),V(-88072,-29249,4090));
        for(double Z:{353.,786.,2037.}) Box(Grey,-45,Span+4,-4,104,Z,Z+47);
        for(int I=0;I<37;++I){
            const double L=I*Span/37.,R=(I+1)*Span/37.;
            for(int J=0;J<3;++J){
                const double Z=831.+402*J;
                const bool Blind=(I+3*J)%17<4;
                Box(Blind?Alloy:(I/3+J)%3?RailBlue:RailShade,L,R,1,54,Z,Z+400);
                if(Blind) for(int K=1;K<=19;++K) Box(Lead,L,R,55,58,Z+20*K,Z+20*K+3);
                Box(Lead,L,R,56,78,Z-3,Z+11);Box(Alloy,L,L+7,57,80,Z,Z+402);
            }
            Box(I%5==0?Glass:DeepGlass,L,R,2,34,-105,786);
            Box(Alloy,L-4,L+5,33,48,-105,786);
            if(I%3==0)Box(Chalk,L-15,L+15,28,73,-106,785);
            if(I<13){
                Box(Canvas,L,R,43,276,339,357);
                Box(Lead,L,R,270,277,337,364);
                Box(Honey,L+23,R-23,204,218,333,338);
                if(I%2==0) Rod(Alloy,V(L,251,364),V(L,48,552),3.,6);
                Face(Vermilion,V(L,51,715),V(R,51,715),V(R,211,622),V(L,211,622),V::UpVector);
                Box(Oxblood,L,R,205,212,593,623);
            }
            Rod(Lead,V(L,84,804),V(L,84,2178),3.5,5);
        }
        Rod(Lead,V(0,84,2178),V(Span,84,2178),6.);
        Box(RailBlue,125,883,106,114,393,494); Letter(TEXT("Bern    |    SBB CFF FFS"),V(504,118,445),48,FColor::White);
        // Burgerspital east elevation. The 76.8 m wall exceeds the generic facade limit.
        Frame(V(-90963,-12539,4090),V(-92784,-20000,4090));
        Box(Chalk,0,Span,2,24,587,1548); Box(Cap,0,Span,2,25,-15,589);
        for(double Z:{567.,603.,1050.,1495.,1534.})Box(Stone,-8,Span+8,12,69,Z,Z+19);
        for(int I=0;I<15;++I){
            const double X=Span*(I+.5)/15.,Z=116.-I*7.55;
            const bool Centre=I==7;
            const double Radius=Centre?145.:100.;
            Box(DeepGlass,X-Radius,X+Radius,26,33,Z+19,505);
            Arch(X,63,354,Radius,117,28,547);
            for(double S:{-1.,1.})Box(Stone,X+S*Radius-11,X+S*Radius+11,29,68,Z-12,356);
            if(!Centre){
                for(int J=-2;J<=2;++J) Box(Lead,X+J*35-2,X+J*35+2,34,36,Z+20,437);
                for(double K:{197.,275.,349.,416.})Box(Lead,X-96,X+96,35,38,K,K+4);
                Box(Stone,X-112,X+112,26,56,Z-14,Z+45);
            }else{
                for(double S:{-1.,1.}){
                    Box(Oak,X+S*69-67,X+S*69+67,33,45,Z,344);
                    for(double K:{139.,257.})Box(Bronze,X+S*69-51,X+S*69+51,45,49,K-44,K+44);
                    Rod(Stone,V(X+S*194,88,Z),V(X+S*194,88,508),33,18);
                    Box(Cap,X+S*194-48,X+S*194+48,48,131,482,531);
                }
                Box(Stone,X-246,X+246,22,164,533,568);
                Letter(TEXT("BURGERSPITAL"),V(X,167,549),25,FColor::White);
            }
            Sash(X,32,685,160,289,I+3,false); Sash(X,32,1122,154,251,I+14,false);
            for(double K:{671.,1108.}) Box(Cap,X-109,X+109,32,80,K-10,K+8);
            if(I==0||I==2||I==7||I==12||I==14){
                for(double S:{-1.,1.}){
                    const double D=X+S*207.;Box(Stone,D-28,D+28,26,59,603,1506);
                    Box(Cap,D-43,D+43,26,76,1457,1490);
                }
            }
            if((I>=2 && I<6)||(I>8 && I<13)){
                Box(Cap,X-92,X+92,-12,24,1550,1731); Sash(X,26,1578,101,123,I,false);
                for(double S:{-1.,1.})Rod(Lead,V(X+S*112,41,1725),V(X,41,1780),10,6);
            }
        }
        for(double X:{539.,Span-539.}){
            const V L(X-523,68,1550),A(X,68,1887),R(X+523,68,1550);
            Face(Cap,L,R,A+V(1,0,0),A,V::RightVector);
            Rod(Stone,L,A,25,8);Rod(Stone,A,R,25,8);Rod(Stone,L,R,27,8);
            Rod(Brass,A,A+V(0,0,79),4,8);
        }
        // Curved central pediment, flanking pilasters, dark dormer clock and open copper lantern.
        const double Mid=Span*.5;
        for(double S:{-1.,1.}){
            const double A=Mid+S*505.;
            Box(Stone,A-46,A+46,20,105,100,1555);
            Box(Cap,A-63,A+63,23,116,1459,1555);
            Box(Cap,A-64,A+64,23,116,106,249);
            for(int I=0;I<13;++I)Box(Cap,A-47,A+47,105,108,257+91*I,259+91*I);
        }
        for(int J=0;J<24;++J){
            auto Pediment=[&](int I){const double T=I/12.-1.;return V(Mid+544*T,108,1549.+219.*(1.-T*T));};
            const V P=Pediment(J),Q=Pediment(J+1);
            Face(Cap,V(P.X,108,1546),V(Q.X,108,1546),Q,P,V::RightVector);
            Rod(Stone,P,Q,27.,8);Rod(Cap,P+V(0,8,24),Q+V(0,8,24),12.,8);
        }
        Rod(Stone,V(Mid-554,108,1543),V(Mid+554,108,1543),26,8);
        Box(Slate,Mid-209,Mid+209,-486,-59,1530,1992);
        Box(Lead,Mid-219,Mid+219,-490,-47,1977,2011);
        Rod(Bronze,V(Mid,-60,1875),V(Mid,-35,1875),104,36);
        for(int J=0;J<12;++J){const double T=PI*J/6.;
            Rod(Brass,V(Mid+83*FMath::Cos(T),-30,1875+83*FMath::Sin(T)),V(Mid+96*FMath::Cos(T),-30,1875+96*FMath::Sin(T)),4.5,5);}
        Rod(Chalk,V(Mid,-28,1875),V(Mid-50,-28,1904),5,6);Rod(Chalk,V(Mid,-28,1875),V(Mid+11,-28,1952),4.,5);
        const V AxisPoint(Mid,-262,2010);
        auto Ring=[&](double J,double R,double Height){return AxisPoint+V(R*FMath::Cos(J*PI/12.),R*FMath::Sin(J*PI/12.),Height);};
        for(int I=0;I<8;++I)Rod(CopperShade,Ring(3*I,127,0),Ring(3*I,127,189),16,10);
        Rod(Bronze,AxisPoint+V(0,0,89),AxisPoint+V(0,0,172),54,16);
        const double Rims[]={167,164,112,90,92,31,5}, Heights[]={183,203,226,251,307,362,369};
        for(int I=0;I<24;++I)for(int J=0;J<6;++J){
            auto P=[&](int K,int M){return Ring(K,Rims[M],Heights[M]);};
            Face(J==0?CopperShade:Copper,P(I,J),P(I+1,J),P(I+1,J+1),P(I,J+1),Ring(I+.5,1,1)-AxisPoint);
            if(I%3==0)Rod(CopperShade,P(I,J),P(I,J+1),3,5);
        }
        Rod(Brass,AxisPoint+V(0,0,369),AxisPoint+V(0,0,479),4,8);
    }
    // Schanzenbrücke. Cross sections sampled on the six swissBUILDINGS3D roof bands.
    // X follows the tracks, Y points towards Bubenbergplatz. The deck is at 547.48 m.
    // West passage and track bed. U runs east along the railway and Y runs south.
    static double Island(int I){constexpr double Mid[]={-4260,-2360,-815,735,2180,3790};return Mid[I];}
    static double RailY(int I,double U){
        constexpr double West[]={-4150,-2260,-720,760,2190,3710};
        constexpr double East[]={-5025,-2875,-1088,535,1852,3480};
        return FMath::Lerp(Island(I),U<0.?West[I]:East[I],FMath::Abs(U)/(U<0.?5000.:6000.));
    }
    // Share the offset at each section break, including the handoff between the two site frames.
    // The running faces of the 72 mm heads are 1435 mm apart along the local normal.
    TArray<TArray<V>> RailPaths;
    void RailPair(int I,double S,V A,V B){
        if(!FApp::CanEverRender())return;
        if(RailPaths.IsEmpty())RailPaths.SetNum(14);
        auto& Path=RailPaths[2*I+(S>0.)];
        Path.Add(At(A));Path.Add(At(B));
    }
    void FinishRails(){
        Frame(V(0,0,0),V(1,0,0));
        for(auto& Path:RailPaths){
            Path.Sort([](const V& A,const V& B){return A.X<B.X;});
            TArray<V> P,M;
            for(const V& Q:Path)if(P.IsEmpty() || V::Dist2D(P.Last(),Q)>.1)P.Emplace(Q.X,Q.Y,4036.);
            if(P.Num()<2)continue;
            auto Normal=[&](int J){const V T=(P[J+1]-P[J]).GetSafeNormal2D();return V(-T.Y,T.X,0);};
            for(int J=0;J<P.Num();++J){
                const V A=Normal(FMath::Max(0,J-1)),B=Normal(FMath::Min(P.Num()-2,J));
                M.Add((A+B)*(1./(1.+(A|B))));
            }
            for(int J=1;J<P.Num();++J)for(double S:{-1.,1.}){
                auto Q=[&](int K,double D,double H){return P[K]+M[K]*(D*S)+V(0,0,H);};
                auto Strip=[&](int Id,double D,double H,double E,double Z,V Side){
                    Face(Id,Q(J-1,D,H),Q(J,D,H),Q(J,E,Z),Q(J-1,E,Z),Side);
                };
                Strip(Alloy,71.75,0,78.95,0,V::UpVector);
                Strip(Lead,67.85,-15.5,82.85,-15.5,V::UpVector);
                for(double T:{-1.,1.}){
                    const V N=Normal(J-1)*(S*T);
                    const double D=75.35+T*3.6,R=75.35+T*.825;
                    Strip(Alloy,D,0,D,-4.8,N);
                    Strip(Lead,D,-4.8,R,-6.,-V::UpVector);
                    Strip(Lead,R,-6.,R,-15.5,N);
                    Strip(Lead,75.35+T*7.5,-15.5,75.35+T*7.5,-17.,N);
                }
            }
        }
        RailPaths.Reset();
    }
    void WestPassage49(){
        Frame(V(-115764,-21138,0),V(-114800,-21406,0));
        using SLRegion::West49;
        const V Up=V::UpVector;
        for(int J=1;J<int(UE_ARRAY_COUNT(West49));++J){
            const auto& L=West49[J-1];const auto& R=West49[J];
            auto Row=[&](int Id,double A,double B,double C,double D,double H){
                Face(Id,V(-L[0],L[1]+A,H),V(-L[0],L[1]+B,H),
                    V(-R[0],R[1]+D,H),V(-R[0],R[1]+C,H),Up);
            };
            const double A=L[2],B=R[2];
            Row(Slate,-A,A,-B,B,4090);
            for(double S:{-1.,1.}){
                const V P(-L[0],L[1]+A*S,4090),Q(-R[0],R[1]+B*S,4090);
                Face(Cap,P,Q,Q-Up*98,P-Up*98,V(0,S,0));
                Row(Grey,S*A,S*(A-21),S*B,S*(B-21),4090.4);
                for(double T:{48.,56.,64.})Row(Chalk,S*(A-T),S*(A-T-4),S*(B-T),S*(B-T-4),4090.8);
                const double X=S*(A+(J==1?171:179)),Y=S*(B+179);
                const V Start(-L[0],L[1]+X,4019),End(-R[0],R[1]+Y,4019);
                RailPair(1,S,Start,End);
                Rod(Bronze,Start+Up*507.,End+Up*507.,1.35,5);
                Row(Recess,X-147,X+147,Y-147,Y+147,4006);
                const int Count49=FMath::RoundToInt(V::Dist2D(Start,End)/64.);
                const V Run=(End-Start).GetSafeNormal2D(),N(-Run.Y*121,Run.X*121,0),D=Run*11.;
                for(int K=0;K<Count49;++K){
                    const V M=FMath::Lerp(Start,End,(K+.5)/Count49);
                    Face(Grey,M-N-D,M+N-D,M+N+D,M-N+D,Up);
                }
            }
        }
        constexpr double Walk49[][4]={
            {660,-1825,-1351,4749},{1000,-1826,-1351,4748},{2360,-1832,-1353,4748},{2940,-1878,-1405,4748},
            {3500,-1970,-1490,4748},{3850,-2048,-1564,4748},{4340,-2162,-1674,4748},{4920,-2275,-1792,4748},
            {5230,-2313,-1840,4748},{5500,-2333,-1864,4748},{6070,-2368,-1885,4748},{6630,-2351,-1859,4748},
            {7750,-2340,-1792,4694},{8930,-2344,-1732,4638},{9900,-2353,-1695,4591},{11180,-2379,-1651,4530},
            {12300,-2420,-1655,4530},{13480,-2499,-1688,4530},{13730,-2522,-1709,4530},{14562,-2598,-1779,4530},
            {16030,-2778,-1947,4530},{16870,-2904,-2081,4530},{17980,-3114,-2281,4530},{19100,-3344,-2521,4530},
            {19700,-3495,-2665,4530},{20532,-3704,-2869,4530},{20672,-3738,-2903,4530}};
        constexpr int End49=int(UE_ARRAY_COUNT(Walk49))-1;
        auto Pt=[&](int J,double D,double Z=0.){
            const auto& R=Walk49[J];
            return V(-R[0]-(J==End49?227.*(.5+D/(R[2]-R[1])):0.),(R[1]+R[2])*.5+D,R[3]+Z);
        };
        for(int J=0;J<End49;++J){
            const int K=J+1;
            const bool Descent=Walk49[J][0]==13730 || Walk49[J][0]==19700;
            auto Half=[&](int I){return (Walk49[I][2]-Walk49[I][1])*.5;};
            const double A=Half(J),B=Half(K);
            auto Layer=[&](int Id,double L,double R,double L1,double R1,double H){
                Face(Id,Pt(J,L,H),Pt(J,R,H),Pt(K,R1,H),Pt(K,L1,H),H<0.?-Up:Up);
            };
            if(Descent){
                const V P=Pt(J,0),Q=Pt(K,0,-440),Delta=(Q-P)*(1./26.);
                const V W(0,140,0);
                Face(Lead,P-W-Up*26,P+W-Up*26,Q+W-Up*26,Q-W-Up*26,-Up);
                for(int N=0;N<26;++N){
                    const V L=P+Delta*N,R=L+Delta,F(L.X,L.Y,R.Z);
                    if(N!=25)Face(Slate,F-W,F+W,R+W,R-W,Up);
                    Face(Slate,L-W,L+W,F+W,F-W,-V::ForwardVector);
                    const V Tip=Up*.55,Ink(5,0,0);
                    Face(Chalk,R-W+Tip,R+W+Tip,R+W+Tip+Ink,R-W+Tip+Ink,Up);
                }
                for(double S:{-1.,1.}){
                    const V U=P+W*S,T=Q+W*S;
                    Face(Slate,U,T,T-Up*26,U-Up*26,V(0,S,0));
                    Rod(Alloy,U+Up*97,T+Up*97,4.,7);
                    for(int N=0;N<=6;++N){
                        const V C=FMath::Lerp(U,T,N/6.);
                        Rod(Lead,C-Up*15,C+Up*97,3.8,5);
                    }
                }
            }
            auto Guard=[&](V L,V R){
                const V M=(L+R)*.5;
                Block(M.X,M.Y,M.Z+52.,V::Dist2D(L,R)*.5,4.,55.,R-L);
                for(double T:{14.,62.,107.})Rod(Alloy,L+Up*T,R+Up*T,3.,6);
                for(int I=0;I<=6;++I){
                    const V P=FMath::Lerp(L,R,I/6.);
                    Rod(Lead,P,P+Up*107,3.,5);
                }
            };
            if(Descent)Guard(Pt(K,-140),Pt(K,140));
            for(double S:{-1.,1.}){
                const double Inner=Descent?S*140.:0.;
                if(Descent)Guard(Pt(J,Inner),Pt(K,Inner));
                Layer(Slate,Inner,S*(A+5),Inner,S*(B+5),0.);
                Layer(Grey,Inner,S*(A+5),Inner,S*(B+5),-31.);
                const V L=Pt(J,S*(A-13)),R=Pt(K,S*(B-13)),Normal(0,-S,0);
                Face(Slate,L-Up*30,R-Up*30,R+Up*69,L+Up*69,Normal);
                Rod(Alloy,L+Up*96+Normal*15,R+Up*96+Normal*15,3.7,7);
                if(S<0.)for(double D:{76.,84.,92.})Layer(Chalk,D-A,D+4-A,D-B,D+4-B,.76);
                if(!FApp::CanEverRender())continue;
                const int Bays=FMath::Max(1,FMath::RoundToInt(V::Dist2D(L,R)/306.));
                // West passage: real openings, folded reveals and alternating truss bays.
                for(int N=0;N<Bays;++N){
                    const V P=FMath::Lerp(L,R,double(N)/Bays),Q=FMath::Lerp(L,R,double(N+1)/Bays);
                    const V Run=(Q-P).GetSafeNormal2D(),In=V::CrossProduct(Up,Run)*S;
                    const bool Low=(N+J)%2!=0;
                    const V Centre=(P+Q)*.5+Up*(Low?124.:257.);
                    const V Edges[]={P+Up*67,Q+Up*67,Q+Up*328,P+Up*328,P+Up*67};
                    auto Ring=[&](int I){
                        const double Phi=(I-6)*(UE_DOUBLE_PI/8.);
                        return Run*FMath::Cos(Phi)+Up*FMath::Sin(Phi);
                    };
                    const V Depth=Normal*7.;
                    for(int I=0;I<16;++I){
                        const int Edge=I/4;
                        const V U=FMath::Lerp(Edges[Edge],Edges[Edge+1],.25*(I%4));
                        const V T=FMath::Lerp(Edges[Edge],Edges[Edge+1],.25*(I%4+1));
                        const V C=Centre+Ring(I)*46.,D=Centre+Ring(I+1)*46.;
                        const V G=Centre+Ring(I)*39.-Depth,H=Centre+Ring(I+1)*39.-Depth;
                        Face(PowderSteel,U,T,D,C,In);
                        Face(Grey,U-Depth,T-Depth,H,G,-In);
                        Face(Alloy,C,D,H,G,In);
                    }
                    const V X=Run*40.,Z=Up*40.,Pane=Centre-Depth*.95;
                    Face(ShopPane,Pane-X-Z,Pane+X-Z,Pane+X+Z,Pane-X+Z,In);
                    Rod(Lead,P+Up*(Low?55.:310.)+In*8,Q+Up*(Low?310.:55.)+In*8,8.,4);
                    Rod(Alloy,P+Up*95,P+Up*95+Normal*15,2.,5);
                    if(S>0.){
                        const double T=double(N)/Bays;
                        const V Bar=FMath::Lerp(Pt(J,0,309),Pt(K,0,309),T);
                        const V Width(0,FMath::Lerp(A,B,T)-13.,0);
                        Rod(Lead,Bar-Width+Up*8,Bar+Width+Up*8,8.,4);
                        Rod(Honey,Bar+Normal*80,Bar-Normal*80,4.,5);
                    }
                }
            }
            const V L=Pt(J,0),R=Pt(K,0);
            Face(Lead,Pt(J,-A,324),Pt(J,A,324),Pt(K,B,324),Pt(K,-B,324),-Up);
            if(J%3==1)Glow((L+R)*.5+Up*253,18000.f,1240.f,4550.f);
            if(Descent && FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                // Branch from the existing guide on the flat landing before the first riser.
                const V Cross=L+V(102.,(Pt(J-1,0).Y-L.Y)*102./(L.X-Pt(J-1,0).X),1.);
                for(double D:{-8.,0.,8.}){
                    const V M=Cross+V(D,0,0),N=M+V(0,86.-A,0),Ink(4,0,0);
                    Face(Chalk,N,M,M+Ink,N+Ink,Up);
                }
                for(int I=-9;I<=9;++I){
                    const V M=L+V(24,14.*I,.95),D(48,0,0),W(0,6,0);
                    Face(Chalk,M,M+D,M+D+W,M+W,Up);
                }
                const V C=L+V(48,0,269);
                for(double D:{-125.,125.})Rod(Alloy,C+V(0,D,28),C+V(0,D,55),2.5,6);
                Box(Graphite,C.X-6,C.X+6,C.Y-154,C.Y+154,C.Z-31,C.Z+31);
                Box(SbbBlue,C.X-7,C.X+7,C.Y-151,C.Y+151,C.Z-28,C.Z+28);
                const V Tip=C+V(8,-113,-15);
                Rod(Chalk,Tip,Tip+Up*31,2.8,6);
                for(double D:{-14.,14.})Rod(Chalk,Tip,Tip+V(0,D,14),2.8,6);
                const V East49=Along,South49=Out;
                Along=-South49;Out=East49;
                Letter(TEXT("Gleis  49  50"),V(-C.Y-18,C.X+9,C.Z),29,FColor::White);
                Along=South49;Out=-East49;
                Letter(TEXT("Welle / Ausgang"),V(C.Y,9-C.X,C.Z),24,FColor::White);
                Along=East49;Out=South49;
            }
            if(J==11 || J==15 || J==17 || J==21 || J==23){
                const V U=L+Up*(4090.-L.Z);
                Box(Grey,U.X-37,U.X+37,U.Y-104,U.Y+104,4090.,L.Z-30.);
                Block(U.X,U.Y,(4090.+L.Z-30.)*.5,37,104,(L.Z-30.-4090.)*.5);
                Box(SbbBlue,U.X-52,U.X+52,U.Y-106,U.Y+106,4300,4390);
                Letter(TEXT("49"),U+V(0,109,256),48,FColor::White);
                Along=-Along;Out=-Out;
                Letter(TEXT("50"),V(-U.X,109-U.Y,4346),48,FColor::White);
                Along=-Along;Out=-Out;
            }
        }
        const V A=Pt(End49,-417.5),B=Pt(End49,417.5);
        Face(Slate,A,B,B+Up*79,A+Up*79,V::ForwardVector);
        const V Forward=Along,Right=Out;
        Box(SbbBlue,-440,-395,-1813,-1360,5004,5061);
        Along=-Right;Out=Forward;
        Letter(TEXT("Gleis   49   50"),V(1587,-393,5031),30,FColor::White);
        Along=Forward;Out=Right;
    }
    // Existing route under the square. Built from the hall and stair anchors, intermediate
    // cross-sections are interpolated. Separate from the planned central underpass.
    // The curved corner is on the east side of the first fan-out. All
    // distances along and into the wall are in its own frame, including collision.
    void PassageConfiserie(V R,V Q){
        const V Base=Origin,E=Along,N=Out;
        Origin=At((R+Q)*.5);Along=Axis(Q-R).GetSafeNormal2D();Out=V(-Along.Y,Along.X,0);
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Depth=[](double X){return 113.-72.*FMath::Square(X/570.);};
        for(int J=0;J<12;++J){
            const double X=-570.+95.*J,Y=X+95.,L=Depth(X),D=Depth(Y);
            const V A(X,L,0),B(Y,D,0);
            const double Z=(X+47.5)*(Q.Z-R.Z)/V::Dist2D(Q,R);
            // Approximate the curved glass with short tangent boxes. The plinth
            // extends below the inclined floor but stops at the shop threshold.
            const V Mid=(A+B)*.5,Normal=V((L-D)/95.,1.,0).GetSafeNormal2D();
            const V Centre=Mid-Normal*16.;
            Block(Centre.X,Centre.Y,Z+133.,V::Dist2D(A,B)*.5+.5,17.,139.,B-A);
            if(!Show)continue;
            auto Band=[&](int Id,double Low,double High,double Offset){
                const V P=A+V(0,Offset,Low),S=B+V(0,Offset,Low),H(0,0,High-Low);
                Face(Id,P,S,S+H,P+H,V::RightVector);
            };
            Band(PolishedSill,-11,24,0);
            Band(WalnutSeat,24,82,-3);
            Band(ShopPane,82,251,0);
            Band(Graphite,251,284,2);
            Band(Brass,251,254,3);
            Band(DeepGlass,82,251,-35);
            if(J%2==0)Rod(PowderSteel,A+V(0,1,-8),A+V(0,1,281),3.1,6);
            for(int K=0;K<2;++K){
                for(int I=0;I<6;++I){
                    const V G=FMath::Lerp(A,B,(I+.5+K*.44)/6.)+V(0,1.1,152+5*K);
                    Face(Canvas,G,G+V(4,-.1,0),G+V(4,-.1,3.8),G+V(0,0,3.8),V::RightVector);
                }
            }
            const double M=X+47.5;
            for(int Level=0;Level<3;++Level){
                const double H=83.+37.*Level;
                const V Front(0,-4,H),Back(0,-34,H);
                Face(ConcourseGranite,A+Front,B+Front,B+Back,A+Back,V::UpVector);
                Band(Brass,H-4,H,-4);
                Band(LitShade,H-6,H-4,-7);
                for(int I=0;I<4;++I){
                    const V P=FMath::Lerp(A,B,(I+.5)/4.)+V(0,-19,H);
                    const double Height=7.+((I+Level+J)%4)*2.;
                    const V XAxis=(B-A)*(8.5/95.);
                    const V V0=P-XAxis+V(0,9,0),V1=P+XAxis+V(0,9,0),Up(0,0,Height);
                    const int Id=(J+Level)%3==0?Oxblood:((J+I)%4?Oak:Brass);
                    Face(Id,V0,V1,V1+Up,V0+Up,V::RightVector);
                    Face(Id,V0+Up,V1+Up,V1+Up-V(0,18,0),V0+Up-V(0,18,0),V::UpVector);
                    Rod(Linen,P+Up+V(0,10,-Height),P+Up+V(0,10,.3),.79,4);
                }
            }
            const V Spot(M,Mid.Y-16,241);
            Rod(Lead,Spot,Spot+V(0,0,14),1.3,5);
            Rod(LitShade,Spot,Spot-V(0,0,4),7.5,10);
        }
        if(Show){
            for(double S:{-1.,1.}){
                const V A(570*S,0,-10),B=A+V(0,41,0),H(0,0,294);
                Face(Graphite,A,B,B+H,A+H,V(S,0,0));
                Rod(PowderSteel,B,B+H,3.,6);
            }
            Box(Graphite,-138,138,107,118,249,284);
            Letter(TEXT("C O N F I S E R I E"),V(0,119,267),21,FColor(255,214,120));
        }
        Origin=Base;Along=E;Out=N;
    }
    void Christoffel(){
        Frame(V(-92110,-21346,3654),V(-86451,-22739,3654));
        const V Up=V::UpVector;
        Box(Slate,3870,4410,-1078,-218,402,443);
        constexpr double Passage[][4]={{-1063,3890,4388,0},{-330,3890,4388,10},
            {2010,3020,4240,42},{4550,2640,3830,83},{7040,2930,3540,126}};
        for(int J=1;J<int(UE_ARRAY_COUNT(Passage));++J){
            const auto& A=Passage[J-1];const auto& B=Passage[J];
            const V L(A[1],A[0],A[3]),R(A[2],A[0],A[3]),P(B[1],B[0],B[3]),Q(B[2],B[0],B[3]);
            const V H=Up*312;
            Face(Slate,L,R,Q,P,Up);
            Face(Slate,L,L+H,P+H,P,V::ForwardVector);
            Face(Slate,R,Q,Q+H,R+H,-V::ForwardVector);
            Face(Slate,L+H,R+H,Q+H,P+H,-Up);
            if(J==2)PassageConfiserie(R,Q);
            // Match the floor and soffit to the same four sloping corners.
            // The tactile strips remain the topmost surface.
            if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                const int Rows=FMath::RoundToInt((P.Y-L.Y)/111.);
                const int Cols=FMath::RoundToInt(((R-L)+(Q-P)).X/196.);
                auto Tile=[&](double I,double K,double Z){
                    return FMath::Lerp(FMath::Lerp(L,R,I/Cols),FMath::Lerp(P,Q,I/Cols),K/Rows)+Up*Z;
                };
                for(int K=0;K<Rows;++K)for(int I=0;I<Cols;++I){
                    const int Index=(I*13+K*17+J*7+K*I)%23;
                    const V A0=Tile(I+.004,K+.004,.31),B0=Tile(I+.996,K+.004,.31);
                    const V C0=Tile(I+.996,K+.996,.31),D0=Tile(I+.004,K+.996,.31);
                    Face(Index<4?HonedLimestone:ConcourseGranite,A0,B0,C0,D0,Up);
                    const V Gap=Up*310.4;
                    Face(Index<2?Lead:Index<7?Cap:Index<12?Linen:Grey,A0+Gap,B0+Gap,C0+Gap,D0+Gap,-Up);
                }
            }
            for(double Side:{-72.,72.})for(double D:{-9.,0.,9.}){
                const V T(Side+D-2,0,.65),U(4,0,0),E=(L+R)*.5+T,F=(P+Q)*.5+T;
                Face(Canvas,E,E+U,F+U,F,Up);
            }
            if(J==3){
                const double Y=L.Y,Z=L.Z,X=(L.X+R.X)*.5;
                Box(Graphite,L.X+7,R.X-8,Y-42,Y+42,Z+282,Z+314);
                for(int I=0;I<6;++I){
                    const V Spot(X+(I-2.5)*182.,Y,Z+282);
                    Rod(Alloy,Spot,Spot-Up*3,31,18);Rod(Honey,Spot-Up*3,Spot-Up*4,27,18);
                }
                const V D(-137,0,.45);
                Face(CutStone,R+D,R+Up*.45,Q+Up*.45,Q+D,Up);
                const V Base=Origin,E=Along,N=Out;
                Origin=At(FMath::Lerp(R,Q,1./6.));Along=Axis(Q-R).GetSafeNormal2D();Out=V(-Along.Y,Along.X,0);
                Block(0,34,51,98,29,55);
                Block(430,31,132,174,25,128);
                Box(PowderSteel,-97,97,7,61,-3,9);
                const EFinish Tags[]={RailBlue,TrafficYellow,Myrtle,Graphite};
                for(int K=0;K<4;++K){
                    const double U=(K-1.5)*49.;
                    Box(Alloy,U-24,U+24,7,60,8,92);
                    Box(Tags[K],U-24,U+24,6,62,91,103);
                    Box(Recess,U-16,U+16,13,55,103,104);
                    Box(Canvas,U-9,U+9,60,61,65,79);
                }
                Box(WalnutSeat,256,604,7,54,2,45);
                Box(DeepGlass,256,604,6,12,45,249);
                for(double U:{256.,430.,604.})Box(PowderSteel,U-2,U+2,9,55,44,257);
                for(double Height:{78.,132.,186.,242.}){
                    Box(Alloy,256,604,13,51,Height,Height+4);
                    Box(Honey,262,598,39,47,Height-2,Height);
                    if(Height<240.)for(int K=0;K<8;++K){
                        const double U=276.+K*43.;
                        Box(Tags[K%4],U-12,U+12,18,38,Height+4,Height+17+(K%3)*6);
                        Box(Canvas,U-9,U+9,38,39,Height+8,Height+11);
                    }
                }
                Face(ShopPane,V(256,53,44),V(604,53,44),V(604,53,248),V(256,53,248),V::RightVector);
                Box(Graphite,255,605,6,55,248,262);
                Origin=Base;Along=E;Out=N;
            }
            if(J==3){
                const V Base=Origin,E=Along,N=Out;
                Origin=At((L+P)*.5);Along=Axis(L-P).GetSafeNormal2D();Out=V(-Along.Y,Along.X,0);
                Box(Lead,-412,412,0,147,-9,28);
                Box(DeepGlass,-411,411,3,9,27,252);
                for(int K=0;K<8;++K){
                    const double X=-393.+K*96.;
                    const int Courses=3+(K*5+2)%4;
                    for(int T=0;T<Courses;++T){
                        const double Z=28.+T*29.;
                        Box(Masonry,X,X+94.,11,97.+(K+T*3)%5*5,Z,Z+27.);
                    }
                }
                for(int I=-2;I<=2;++I)Box(Alloy,I*204-2,I*204+2,134,138,26,252);
                Face(ClearPane,V(-410,135,28),V(410,135,28),V(410,135,251),V(-410,135,251),V::RightVector);
                Box(Lead,-412,412,3,148,251,288);
                Box(Honey,-395,395,117,131,247,251);
                Letter(TEXT("Christoffelbefestigung"),V(0,150,269),23,FColor::White);
                Block(0,75,140,412,74,150);
                Origin=Base;Along=E;Out=N;
            }
            const int Bays=FMath::Max(1,FMath::RoundToInt((P.Y-L.Y)/418.));
            for(int K=0;K<Bays;++K){
                const double T=(K+.5)/Bays;
                const V W=FMath::Lerp(L,P,T),E=FMath::Lerp(R,Q,T),M=(W+E)*.5;
                // Recessed downlights rather than oversized pendants.
                for(int I=1;I<=3;++I){
                    const V Lamp=FMath::Lerp(W,E,I*.25)+Up*311;
                    Rod(Lead,Lamp,Lamp-Up*3,12.,14);
                    Rod(Honey,Lamp-Up*3,Lamp-Up*4,9.5,14);
                }
                if(K%3==0)Glow(M+Up*250,24800.f,1020.f,4090.f);
                for(double S:{-1.,1.}){
                    const V U=S>0?W:E;
                    Rod(Alloy,U,U+H,4.,5);
                }
            }
        }
        for(int K=0;K<30;++K){
            const double Y=7040.+35.*K+(K<15?0.:150.),Z=126.+14.4*(K+1);
            Box(Slate,2930,3540,Y,Y+35,110,Z);
            if(K==2 || K==16 || K==29)Wear(V(K==16?3402:3096,Y+18,Z),false,28.);
            Box(Chalk,2932,3538,Y,Y+4,Z+.17,Z+.6);
        }
        Box(Slate,2930,3540,7565,7715,110,342);
        Box(Slate,2930,3540,7028,7040,438,553);
        for(double X:{2930.,3540.}){
            Box(Slate,X-4,X+4,7040,8240,112,559);
            for(double U:{X==2930.?X+16:X-16,3235.}){
                if(U==3235. && X>3000.)continue;
                const V P(U,7040,223),Q(U,7565,439),R(U,7715,439),T(U,8240,655);
                Rod(Alloy,P,Q,4.,7);Rod(Alloy,Q,R,4.,7);Rod(Alloy,R,T,4.,7);
                for(V A:{P,Q,R,T})Rod(Alloy,A-Up*100,A,3.,6);
                if(U==3235.)for(int J=0;J<8;++J){
                    const double D=J*150.;
                    Block(U,7115+D,178.+.36*D,4.,75.,132.);
                }
            }
        }
        auto Parapet=[&](V A,V B){
            const V M=(A+B)*.5;
            Block(M.X,M.Y,609,V::Dist2D(A,B)*.5,6.,58.,B-A);
            const V N(0,0,107);
            Rod(Alloy,A+N,B+N,4.,8);
            for(int J=0;J<=8;++J){
                const V P=FMath::Lerp(A,B,J*.125);
                Rod(Alloy,P-Up*5,P+N,3.,6);
            }
            const V Side=V::CrossProduct(B-A,Up).GetSafeNormal();
            Face(ClearPane,A,B,B+N,A+N,Side);
            Face(ClearPane,A,B,B+N,A+N,-Side);
        };
        Parapet(V(2930,7040,550),V(3540,7040,550));
        for(double X:{2930.,3540.})Parapet(V(X,7040,550),V(X,8240,558));
    }
    void ThroughPerrons(){
        Frame(V(-115764,-21138,4090),V(-114800,-21406,4090));
        using SLRegion::ThroughRows;
        constexpr int Last=int(UE_ARRAY_COUNT(ThroughRows))-1;
        constexpr double Width[]={286,286,290,290,300,300,310,310,320,320,329};
        constexpr double Edge[]={414,390,391,460,460};
        constexpr double Centre[]={-17030,-14890,-13180,-11240,-9280};
        constexpr double Stretch[]={1.293213,1.220656,1.220656,1.244026,1.209297};
        static_assert(UE_ARRAY_COUNT(Width)==Last);
        const V Up=V::UpVector;
        // Express the eastern platform sections in the Welle frame.
        auto EastJoin=[](double U,double D,double Z){
            return V(22845.41015+.99955593*U-.02979838*D,6135.32518+.02979838*U+.99955593*D,Z);
        };
        for(int32 I=0;I<5;++I){
            const double Target=SLRegion::PerronCuts[5-I].Elevation+3.5-4090.;
            auto AtBay=[&](int J,double Y,double H=0.){
                if(J==Last)return EastJoin(-500.,Centre[I]+Y,Target+H);
                return V(ThroughRows[J][0],ThroughRows[J][I+1]+Y,Target*FMath::Min(1.,.5*J)+H);
            };
            auto Half=[&](int J){return J==Last?Edge[I]:Width[J];};
            auto Scale=[&](int J){
                if(!J)return 1.;
                if(J==Last)return Stretch[I];
                const V D=AtBay(J+1,0)-AtBay(J-1,0);
                return D.Size2D()/D.X;
            };
            for(int J=0;J<Last;++J){
                const int K=J+1;
                auto Band=[&](int Id,double A,double B,double C,double D,double H){
                    Face(Id,AtBay(J,A,H),AtBay(K,C,H),AtBay(K,D,H),AtBay(J,B,H),Up);
                };
                const double A=Half(J),B=Half(K),L=Scale(J),R=Scale(K);
                Band(Slate,-A,A,-B,B,0.);
                for(double S:{-1.,1.}){
                    const V P=AtBay(J,S*A),Q=AtBay(K,S*B);
                    Face(Cap,P,Q,Q-Up*94.,P-Up*94.,V(0,S,0));
                    Band(Grey,S*A,S*(A-23),S*B,S*(B-23),.32);
                    for(double D:{50.,58.,66.})
                        Band(Chalk,S*(A-D*L),S*(A-(D+4)*L),S*(B-D*R),S*(B-(D+4)*R),.71);
                    auto Track=[&](int N,double W,double T,double G,double H){
                        V F=AtBay(N,S*(W+(N?173.:171.)*T)+G*T);
                        F.Z=H-4090.;return F;
                    };
                    const V X=Track(J,A,L,0,4019),Y=Track(K,B,R,0,4019);
                    Face(Recess,Track(J,A,L,-147,4006),Track(K,B,R,-147,4006),Track(K,B,R,147,4006),Track(J,A,L,147,4006),Up);
                    const V Run=(Y-X).GetSafeNormal2D(),Across(-Run.Y,Run.X,0);
                    const int Sleepers=FMath::Max(1,FMath::RoundToInt(V::Dist2D(X,Y)/63.));
                    for(int N=0;N<Sleepers;++N){
                        const V M=FMath::Lerp(X,Y,(N+.5)/Sleepers);
                        const V H=Run*11.,W=Across*121.;
                        Face(Grey,M-W-H,M+W-H,M+W+H,M-W+H,Up);
                    }
                    RailPair(I,S,X,Y);
                    Rod(Bronze,X+Up*507.,Y+Up*507.,1.35,5);
                }
            }
        }
        // Branch before the west end of the station building. Keep clear of the surveyed wall.
        const V Front[]={V(22000,-1120,6),V(22700,-1267,6.5),V(22920,-1430,0),EastJoin(1000,-7829,-32.5)};
        const V Back[]={V(22000,-1340,6),V(22700,-1795,6.5),V(22920,-1930,0),EastJoin(1000,-8881,-32.5)};
        for(int J=0;J<3;++J){
            const V A=Front[J],B=Front[J+1],C=Back[J+1],D=Back[J];
            Face(Slate,A,B,C,D,Up);
            Face(Cap,C,D,D-Up*115.,C-Up*115.,-V::RightVector);
            if(J)Face(Cap,A,B,B-Up*115.,A-Up*115.,V::RightVector);
            const V Mark(0,45,.62);
            Face(Chalk,C+Mark,D+Mark,D+Mark+V(0,9,0),C+Mark+V(0,9,0),Up);
        }
        PlatformWaiting();
    }
    void Platforms(){
        Frame(V(-115764,-21138,4090),V(-114800,-21406,4090));
        for(int I=0;I<6;++I){
            const double D=Island(I);
            // Lower landing is at grade. The two side paths bypass the stairwell.
            Box(Slate,-713,-641,D-139,D+139,640,658);
            for(int K=0;K<38;++K){
                const double X=-710.-36.*K,H=658.*(37-K)/38.;
                Box(Slate,X-36.1,X,D-138,D+138,H-23.,H);
                Box(Chalk,X-36.,X-31.,D-137,D+137,H+.1,H+.65);
                if(K%4==0)for(double S:{-1.,1.}){
                    const double Run=K==36?36.:72.;
                    Block(X-Run,D+135*S,H+23.,Run,3.,77.);
                }
                if(K%4==0)for(double S:{-1.,1.})Rod(Alloy,V(X,D+135*S,H-2.),V(X,D+135*S,H+110.),2.6,7);
            }
            for(double S:{-1.,1.}){
                const V A(-710,D+S*135,658),B(-2078,D+S*135,0);
                for(double H:{48.,101.}) Rod(Lead,A+V(0,0,H),B+V(0,0,H),3.5,8);
                if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                    // Return the rail to the deck, keeping glass inside the existing safety blocks.
                    const V EndRail(-658.,D+148.*S,658.);
                    Rod(Lead,A+V(0,0,101),EndRail+V(0,0,113),3.5,8);
                    for(int Bay=0;Bay<38;Bay+=4){
                        const double T0=(Bay+.12)/38.;
                        const double T1=(FMath::Min(38,Bay+4)-.12)/38.;
                        const V P=FMath::Lerp(A,B,T0),Q=FMath::Lerp(A,B,T1);
                        const V Low(0,0,14),High(0,0,91),N(0,S,0);
                        Face(ShopPane,P+Low,Q+Low,Q+High,P+High,-N);
                        Rod(Zinc,P+Low,Q+Low,1.9,5);
                    }
                }
                Face(Grey,A,B,B-V(0,0,39),A-V(0,0,39),V(0,S,0));
                for(double X:{-726.,-1100.,-1480.}){
                    const double Z=658.*(X+2078.)/1368.;Rod(Alloy,V(X,D+128*S,0),V(X,D+128*S,Z),6.5);
                }
            }
            // Twelve tracks at 1435 mm gauge with sleepers, rail feet, heads and catenary.
            for(int J=0;J<2;++J){
                const double L=J?0.:-5000.,R=J?6000.:0.,A=RailY(I,L),B=RailY(I,R);
                auto Strip=[&](int Mat,double From,double To,double H){
                    Face(Mat,V(L,A+From,H),V(R,B+From,H),V(R,B+To,H),V(L,A+To,H),V::UpVector);
                };
                Strip(Slate,-286,286,0);
                for(double S:{-1.,1.}){
                    Face(Cap,V(L,A+286*S,-92),V(R,B+286*S,-92),V(R,B+286*S,0),V(L,A+286*S,0),V(0,S,0));
                    Strip(Chalk,222*S,234*S,.62);Strip(Grey,251*S,285*S,.44);
                    for(int H=0;H<3;++H)Strip(Cap,(212.-H*4.)*S,(214.-H*4.)*S,.58);
                    const double C=S*457.;Strip(Recess,C-153.,C+153.,-82.);
                    RailPair(I,S,V(L,A+C,0),V(R,B+C,0));
                    Rod(Bronze,V(L,A+C,436),V(R,B+C,436),1.45,4);
                    for(double X=L+25.;X<R;X+=65.){
                        const double Y=RailY(I,X)+C;
                        Box(Grey,X-11,X+11,Y-126,Y+126,-83,-71);
                        for(double T:{-91.,91.})Box(Lead,X-5,X+5,Y+T-7,Y+T+7,-73,-68);
                    }
                    if(S>0.)for(double X=L+15.;X<R;X+=140.){
                        const double Y=RailY(I,X);Box(Lead,X-1,X+1,Y-284,Y+284,.05,.21);
                    }
                }
            }
            for(double X:{-3840.,1200.,4480.}){
                const double Y=RailY(I,X);
                for(double S:{-1.,1.}){
                    const double Pole=Y+160*S;
                    Box(Lead,X-9,X+9,Pole-9,Pole+9,0,360);
                    Box(RailBlue,X-12,X+12,Pole-54,Pole+54,224,336);
                    const V Before=Along,Side=Out;
                    const FString Digit=FString::FromInt((S>0?11:12)-2*I+(I==0?1:0));
                    for(double Direction:{-1.,1.}){
                        Along=-Side*Direction; Out=Before*Direction;
                        Letter(*Digit,V(-Pole*Direction,X*Direction+14,281),72,FColor::White);
                    }
                    Along=Before;Out=Side;
                    if(X>0){
                        Box(Lead,X+72,X+290,Pole-26,Pole+26,12,41);
                        Box(Oak,X+65,X+296,Pole-27,Pole+27,41,47);
                        for(double Z:{61.,75.,89.})Box(Oak,X+65,X+296,Pole+S*24.-3,Pole+S*24.+3,Z,Z+11);
                        Block(X+180,Pole,44,115,26,44);
                    }
                }
                Box(Lead,X-14,X+14,Y-169,Y+169,339,357);
                Box(Honey,X-8,X+8,Y-145,Y+145,335,339);
                Box(RailBlue,X-14,X+14,Y-101,Y+101,248,311);
                const V Forward=Along,Right=Out;Along=Right;Out=-Forward;
                Letter(TEXT("Bern"),V(Y,15-X,280),40,FColor::White);
                Along=Forward;Out=Right;
            }
            if(I==5 || I==3)Glow(V(-2440,D,308),12500.f,1230.f,4700.f);
        }
        // Southern concourse follows the surveyed bend. Bevels share cross sections.
        constexpr double Nodes[][2]={{6000,3480},{8000,3450},{10000,3060},{12000,2850},{14000,2287},{16000,1662},{17000,1300},{18040,647},{19198,397},{20000,75},{21000,-325},{22000,-863},{22700,-1010},{23900,-985},{25970,-895}};
        for(int J=1;J<int(UE_ARRAY_COUNT(Nodes));++J){
            auto P=[&](int K,double Side,double Z){return V(Nodes[K][0],Nodes[K][1]+Side,7.*(K/14.)+Z);};
            auto Panel=[&](int Mat,double A,double B,double Z){Face(Mat,P(J-1,A,Z),P(J,A,Z),P(J,B,Z),P(J-1,B,Z),V::UpVector);};
            Panel(Slate,-257.,257.,0.);Panel(Chalk,-207.,-195.,.6);Panel(Chalk,195.,207.,.6);
            // A continuous covered walk. Each bend shares its end section with the next bay.
            const V Begin=P(J-1,0,0),Finish=P(J,0,0);
            const V AxisX=Along,AxisY=Out,Datum=Origin;
            const double BayLength=V::Dist2D(Begin,Finish);
            const int Bays=FMath::Max(1,FMath::RoundToInt(BayLength/375.));
            const bool Portal=J==int(UE_ARRAY_COUNT(Nodes))-1;
            if(!Portal){
                Face(Lead,P(J-1,-274,365),P(J,-274,365),P(J,274,365),P(J-1,274,365),-V::UpVector);
                Panel(Grey,-274,274,384);
                for(int N=-8;N<=8;++N)Rod(N%3?Oak:Cap,P(J-1,N*29.,359),P(J,N*29.,359),4.5,4);
            }
            for(double S:{-1.,1.}){
                if((Portal && S>0.) || (J==12 && S<0.))continue;
                const double Edge=244.*S;
                auto Screen=[&](int Mat,double Y,double Low,double High){
                    const V A=P(J-1,Y,Low),B=P(J,Y,Low),C=P(J,Y,High),D=P(J-1,Y,High);
                    Face(Mat,A,B,C,D,V(0,-S,0)); Face(Mat,A,B,C,D,V(0,S,0));
                };
                Screen(Grey,Edge,-185,72);Screen(Cap,Edge,72,84);
                Rod(Alloy,P(J-1,231*S,102),P(J,231*S,102),4.,8);
                if(!Portal){
                    Screen(S>0.?Masonry:DeepGlass,Edge,84,317);Screen(Lead,Edge,317,367);
                    Rod(Honey,P(J-1,166*S,348),P(J,166*S,348),4.5,6);
                    Rod(Alloy,P(J-1,240*S,214),P(J,240*S,214),3.,5);
                }
                for(int N=0;N<Bays;++N){
                    const V Post=FMath::Lerp(P(J-1,Edge,0),P(J,Edge,0),double(N)/Bays);
                    Rod(Lead,Post,Post+V(0,0,Portal?104.:365.),7.,6);
                    Rod(Alloy,Post+V(-5,-S*13,82),Post+V(-5,-S*13,104),2.8,6);
                    if(S>0.){
                        Rod(Grey,Post+V(0,-475,.17),Post+V(0,-16,.17),.6,4);
                        if(!Portal)Rod(Lead,Post+V(0,-512,341),Post+V(0,23,341),8.,4);
                    }
                }
                const V EdgeA=At(P(J-1,Edge,0)),EdgeB=At(P(J,Edge,0));
                Origin=EdgeA; Along=(EdgeB-EdgeA).GetSafeNormal2D(); Out=V(-Along.Y,Along.X,0);
                Block(BayLength*.5,0,Portal?48.:178.,BayLength*.5+1.,6.,Portal?55.:188.);
                Along=AxisX; Out=AxisY; Origin=Datum;
            }
            if(J==2 || J==6 || J==10 || J==13){
                const V Midpoint=At(FMath::Lerp(Begin,Finish,.5));
                const V Route=Axis(Finish-Begin).GetSafeNormal2D();
                Origin=Midpoint; Along=Route; Out=V(-Route.Y,Route.X,0);
                Box(RailBlue,-8,8,-158,158,256,319);
                for(double Y:{-119.,119.})Rod(Alloy,V(0,Y,315),V(0,Y,363),2.4);
                for(double Dir:{-1.,1.}){
                    Along=V(Route.Y,-Route.X,0)*Dir;Out=Route*Dir;
                    Letter(Dir>0.?TEXT("1 - 13   |   Welle"):TEXT("Halle   |   Tram"),V(0,9,287),33,FColor::White);
                }
                Along=AxisX;Out=AxisY;Origin=Datum;
            }
            if(!Portal && J%2==0) Glow(P(J,0,284),24900.f,1670.f,4150.f);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_RAIL islands=6 tracks=12 stairs=228 east=1"));
    }
    // The central hall is a three-storey void. The survey envelope ends at the clerestory.
    // All heights in this method are relative to the Bahnebene slab, in centimetres.
    void CityStairs(){
        auto Flight=[&](double Left,double Right,double Start,double Dir,bool Belt){
            for(int K=0;K<27;++K){
                const double Y=Start+Dir*35.*K,Z=7.+443.*(K+1)/27.;
                const double Back=FMath::Min(Y,Y+Dir*35.1),Front=FMath::Max(Y,Y+Dir*35.1);
                Box(Slate,Left,Right,Back,Front,Z-32.,Z);
                Box(Belt?Recess:Grey,Left,Right,Y-1.4,Y+1.4,Z-16.35,Z-.1);
                if(Belt){
                    Box(Lead,Left+3.,Right-3.,Back,Front,Z+.04,Z+.28);
                    for(double X:{Left+8.,Right-8.})Box(Honey,X-1.5,X+1.5,Back,Front,Z+.31,Z+.60);
                }
                if(Belt)Box(Honey,Left,Right,Y-1.8,Y+1.8,Z+.33,Z+.72);
                else{
                    const bool End=K==0 || K==26;
                    const double U=Y+Dir*(End?8.:3.);
                    Box(End?Canvas:Alloy,Left+3.,Right-3.,FMath::Min(Y,U),FMath::Max(Y,U),Z+.12,Z+.5);
                    Box(End?Canvas:Lead,Left+3.,Right-3.,Y-1.9,Y+1.9,Z-(End?5.:1.7),Z+.15);
                }
                if(Belt)for(double X=Left+12.;X<Right-9.;X+=9.)Box(Alloy,X,X+1.3,Back+3.,Front-3.,Z+.30,Z+.47);
            }
            V A(Left,Start,7),B(Left,Start+Dir*945.,450),W(Right-Left,0,0),Drop(0,0,35);
            Face(Grey,A-Drop,B-Drop,B+W-Drop,A+W-Drop,-V::UpVector);
            for(double X:{Left,Right}){
                V P(X,A.Y,14),Q(X,B.Y,454),Up(0,0,96);
                Rod(Belt?Recess:Lead,P+Up,Q+Up,Belt?7.:4.,9);
                if(Belt){
                    Rod(Alloy,P+Up*.89,Q+Up*.89,3.3,8);
                    Rod(Honey,P+Up*.15,Q+Up*.15,1.35,6);
                }
                Rod(Alloy,P,Q,8.,8);
                Rod(Alloy,P+Up*.56,Q+Up*.56,2.4,6);
                for(double S:{-1.,1.}){
                    const V Offset(S*3.,0,0);
                    if(Belt)Face(ClearPane,P+Offset,Q+Offset,Q+Up+Offset,P+Up+Offset,Offset);
                    Face(Alloy,P+Offset,Q+Offset,Q-Drop+Offset,P-Drop+Offset,Offset);
                }
                for(int I=0;I<=9;++I){
                    const V R=P+(Q-P)*(I/9.);
                    Rod(Alloy,R,R+Up,2.8,6);
                    Block(X,R.Y,R.Z+41,5,53,78);
                    if(Belt && (I==0 || I==9)){
                        V Tip(0,I?Dir*47.:-Dir*47.,0);
                        Rod(Recess,R+Up,R+Up+Tip*.58,7.,9);
                        auto ReturnBend=[&](double T){return R+Up*(.69+.31*FMath::Cos(T))+Tip*(.58+.62*FMath::Sin(T));};
                        for(int N=0;N<9;++N)Rod(Recess,ReturnBend(PI*N/9.),ReturnBend(PI*(N+1)/9.),7.,8);
                        Rod(Recess,ReturnBend(PI),R+Tip+Up*.32,6.);
                        Box(Lead,X-9,X+9,R.Y+Tip.Y-11,R.Y+Tip.Y+11,R.Z-3,R.Z+37);
                        Box(I?Myrtle:Vermilion,X-6,X+6,R.Y+Tip.Y-12,R.Y+Tip.Y+12,R.Z+23,R.Z+30);
                    }
                }
            }
        };
        // Front, looking from the square: two stairs with an escalator pair on either side.
        for(double X:{2164.,2302.,3393.,3531.})Flight(X,X+132.,-2495.,1.,true);
        Flight(2450.,2698.,-2495.,1.,false);
        Flight(3060.,3370.,-2495.,1.,false);
        Flight(2704.,3344.,-3855.,-1.,false);
        // Side enclosure below the inclined runs, continuous lower counter in the central recess.
        for(double X:{2164.,3663.}){
            Box(Lead,X-5,X+5,-2190,-1550,5,119);
            Block(X,-2015,82,5,456,88);
        }
        for(auto Ends:{FVector2D(2164,2698),FVector2D(3060,3663)}){
            Box(Grey,Ends.X,Ends.Y,-1680,-1630,4,401);
            Block((Ends.X+Ends.Y)*.5,-1660,202,(Ends.Y-Ends.X)*.5,25,199);
        }
        // City signage is legible from the bridge. A second set faces the street.
        Box(SbbBlue,2390,3440,-1475,-1446,718,783);
        Letter(TEXT("Bahnhofhalle    |    Gleise   1 - 13"),V(2916,-1441,751),39,FColor::White);
        for(double X:{2420.,3410.})Rod(Alloy,V(X,-1461,783),V(X,-1461,842),3.);
        Box(SbbBlue,2705,3652,-5112,-5080,724,795);
        Letter(TEXT("<   Gleise 1 - 13     |     Welle"),V(3180,-5073,760),39,FColor::White);
        for(double X:{2745.,3600.})Rod(Alloy,V(X,-5096,795),V(X,-5096,842),3.);
        UE_LOG(LogTemp,Display,TEXT("SL_LEVELS square=4097 hall=3654 front=6 rear=3 gallery=4528"));
    }
#include "SLBahnhofhalle.inl"
    void ServiceHall(){
        // Adrianos coffee counter under the central landing. Flip the sign for the return view.
        auto BackText=[&](const TCHAR* Title,V P,double Size,FColor Colour){
            Along=-Along; Out=-Out; Letter(Title,V(-P.X,-P.Y,P.Z),Size,Colour);Along=-Along;Out=-Out;
        };
        Box(Slate,2699,3059,-2290,-1549,402,450);
        for(double X:{2700.,3058.}){
            Box(Alloy,X-6,X+6,-2291,-1550,397,456);
            Block(X,-1919,270,6,370,269);
            Rod(Lead,V(X,-2280,553),V(X,-1550,553),4.);
            for(int I=0;I<9;++I)Rod(Alloy,V(X,-2260+I*87,450),V(X,-2260+I*87,554),2.8);
        }
        Box(Lead,2697,3061,-2299,-2287,402,452);
        for(int I=0;I<5;++I){
            const double X=2699.+I*72.;
            Rod(Alloy,V(X,-2292,450),V(X,-2292,554),3.,8);
            Face(ClearPane,V(X,-2294,454),V(X,-2294,549),V(X+71,-2294,549),V(X+71,-2294,454),-V::RightVector);
        }
        Rod(Alloy,V(3059,-2292,450),V(3059,-2292,554),3.,8);
        Rod(Lead,V(2696,-2292,554),V(3062,-2292,554),4.,9);
        for(int I=0;I<30;++I)Box(Oak,2701.+I*12,2708.+I*12,-2302,-2298,403,451);
        BackText(TEXT("Bahnhofplatz     |     Tram   Bus"),V(2916,-1479,751),37,FColor::White);
        Block(2879,-2296,505,182,6,55);
        Box(Recess,2699,3059,-2301,-2287,247,402);
        BackText(TEXT("ADRIANOS"),V(2880,-2305,340),50,FColor(252,222,163));
        BackText(TEXT("KAFFEE   /   BAR"),V(2880,-2305,289),18,FColor(234,191,125));
        Box(Brass,2699,3058,-2303,-2298,390,394);
        for(double X:{2706.,3051.})Box(Brass,X-2,X+2,-2303,-2298,258,394);
        Box(Honey,2701,3057,-2296,-2234,244,248);
        Box(Brass,2700,3057,-2303,-2298,254,262);
        Box(Oak,2703,3056,-1828,-1810,7,320);
        Box(Recess,2700,3056,-2325,-2220,7,111);
        Box(Chalk,2690,3069,-2331,-2218,109,118);
        Block(2878,-2272,65,178,54,61);
        for(int K=0;K<22;++K)Box(Oak,2710.+K*16,2716.+K*16,-2329,-2324,14,105);
        for(double Z:{88.,147.,207.}){
            Box(Lead,2716,3043,-1880,-1829,Z,Z+4);
            Box(Honey,2719,3040,-1875,-1869,Z-4,Z);
            for(int K=0;K<12;++K)Rod(K%3?Canvas:Oxblood,V(2732+K*26,-1852,Z+5),V(2732+K*26,-1852,Z+23+4*(K%4)),9.,15);
        }
        for(double X:{2750.,2878.,3006.}){
            Rod(Lead,V(X,-2188,214),V(X,-2188,404),1.8);
            Rod(Brass,V(X,-2188,209),V(X,-2188,227),18.,16);
            Rod(Honey,V(X,-2188,211),V(X,-2188,205),16.,16);
        }
        // Pool the three pendants in one short, warm practical. A second,
        // cooler source catches the handrail without washing out the menu.
        Glow(V(2880,-2198,190),10400.f,334.f,2860.f,2350.f);
        Glow(V(2880,-2735,433),7200.f,536.f,4930.f,2830.f);
        for(int K=0;K<4;++K){
            const double X=2814.+38.*K;
            Rod(Brass,V(X,-2317,118),V(X,-2317,120),8.,18);
            Rod(Linen,V(X,-2317,120),V(X,-2317,131),5.1,16);
            Rod(WalnutSeat,V(X,-2317,131),V(X,-2317,131.3),4.1,15);
            Rod(Linen,V(X+4,-2317,128),V(X+8,-2317,126),.89,5);
            Rod(Linen,V(X+8,-2317,126),V(X+4,-2317,122),.89,5);
        }
        // White oval by the rear stairs, plan after the 2012 SBB customer centre refurbishment.
        auto Oval=[](double A,double Z){return V(2400.+226.*FMath::Cos(A),-5150.+543.*FMath::Sin(A),Z);};
        for(int I=0;I<48;++I){
            const double A=PI*I/24.,B=PI*(I+1)/24.;
            const V N(FMath::Cos(A),FMath::Sin(A),0.);
            auto Skin=[&](int Id,double Z,double H){Face(Id,Oval(A,Z),Oval(B,Z),Oval(B,H),Oval(A,H),N);};
            Skin(Alloy,7,26);Skin(Canvas,26,111);Skin(I>=8 && I<16?DeepGlass:Canvas,111,228);
            Skin(Canvas,228,402); Skin(Lead,402,407); Skin(Canvas,450,752); Skin(Alloy,752,759);
            Face(Canvas,Oval(A,759),Oval(B,759),V(2400,-5150,759),Oval(A,759),V::UpVector);
        }
        for(int J=-4;J<=4;++J){
            const double R=J/5.,W=226.*FMath::Sqrt(1.-R*R);
            Block(2400,-5150+R*543,382,W,55,374);
        }
        Box(Chalk,2200,2600,-4770,-4555,107,116);
        Block(2400,-4657,61,195,95,53);
        Letter(TEXT("Information"),V(2400,-4597,280),38,FColor(22,31,45));
        Letter(TEXT("SBB Reisezentrum"),V(2400,-4595,673),27,FColor(22,31,45));
        for(double X:{2311.,2473.}){Box(Lead,X-42,X+42,-4605,-4594,125,181);Box(RailBlue,X-39,X+39,-4592,-4591,129,177);}
        Glow(V(2402,-4288,280),17400.f,689.f,4130.f,4700.f);
        // Fan of ticket machines. The walkable central arcade stays clear up to the next stair.
        for(int J=0;J<6;++J){
            const double X=1740.+J*157.,Y=-5780.-(J<3?(-J+3)*(-J+3)*14.:0.);
            Box(Vermilion,X-80,X+80,Y-65,Y+5,8,383);
            Box(SbbBlue,X-53,X+53,Y+4,Y+83,10,215);
            Box(Recess,X-42,X+42,Y+84,Y+87,95,174);
            Box(RailBlue,X-35,X+35,Y+87,Y+89,112,165);
            Box(Amber,X+21,X+47,Y+88,Y+111,79,131);
            Box(Lead,X-30,X+16,Y+85,Y+101,58,70);
            Box(Canvas,X-51,X+51,Y+84,Y+86,187,207);
            Block(X,Y+10,116,76,77,113);
        }
        Letter(TEXT("Billette     /     Tickets"),V(2120,-5758,294),43,FColor::White);
        // The reverse of the main panel faces passengers arriving from the platforms.
        Box(DeepGlass,2125,3707,-3855,-3842,419,737);
        Box(SbbBlue,2152,3680,-3861,-3855,520,653);
        BackText(TEXT("Bahnhofplatz      |      Tram    Bus"),V(2916,-3865,586),65,FColor::White);
        BackText(TEXT("Ausgang      /      Sortie       /      Exit"),V(2916,-3864,480),36,FColor(240,219,113));
        // A red three-quarter ring around the blue meeting-point cube.
        const V Centre(3800,-3100,7);
        MeetingSeat(Centre);
        Block(3800,-3100,29,119,113,22);
        Rod(Lead,Centre,Centre+V(0,0,300),6.);
        Box(SbbBlue,3740,3860,-3160,-3040,257,377);
        for(int J=0;J<4;++J){
            const V N=J==0?V::RightVector:J==1?-V::RightVector:J==2?V::ForwardVector:-V::ForwardVector;
            const V T(N.Y,-N.X,0),P=Centre+N*62.+V(0,0,310);
            for(double A:{-1.,1.})for(double B:{-1.,1.}){
                const V D=T*A+V::UpVector*B;
                Rod(Canvas,P+D*46.,P+D*11.,5.,6);
                Rod(Canvas,P+D*11.,P+D*11.+T*A*19.,5.,6);
                Rod(Canvas,P+D*11.,P+D*11.+V::UpVector*B*19.,5.,6);
            }
        }
    }
    void Atrium(){
        const double C=2916.,Deck=450.,Top=881.;
        auto Rail=[&](V A,V B){
            const V Up(0,0,1),D=B-A;
            int Bays=FMath::Max(1,FMath::RoundToInt32(D.Size()/118.));
            Rod(Alloy,A+Up*102.,B+Up*102.,4.,8);
            Rod(Lead,A+Up*18.,B+Up*18.,2.,6);
            for(int K=0;K<=Bays;++K){
                V P=A+D*(double(K)/Bays);
                Rod(Lead,P,P+Up*102.,3.,6);
                if(K==Bays)break;
                for(int R=1;R<9;++R){V Q=P+D*(R/(9.*Bays));Rod(Alloy,Q+Up*18.,Q+Up*100.,1.15,4);}
            }
        };
        // Interior precast spandrels, clerestory and perimeter retail galleries.
        for(double Y:{-1080.,-6030.}){
            if(Y< -5000.){
                Box(Slate,1388,2670,Y-17,Y+17,-30,412);
                Box(Slate,3530,4940,Y-17,Y+17,-30,412);
                Box(Slate,2670,3530,Y-17,Y+17,287,412);
            }else{
                Box(Slate,1388,3890,Y-17,Y+17,-30,412);
                Box(Slate,4388,4940,Y-17,Y+17,-30,412);
                Box(Slate,3890,4388,Y-17,Y+17,307,412);
                Box(SbbBlue,3890,4388,Y-21,Y-17,242,301);
                Along=-Along;Out=-Out;
                Letter(TEXT("Christoffel   |   Tram   A - E"),V(-4139,22-Y,271),24,FColor::White);
                Along=-Along;Out=-Out;
            }
            Box(Lead,1388,4940,Y-17,Y+17,840,1345);
            for(double A:{1388.,3718.}){
                const double B=A<2000.?2112.:4940.;
                Box(DeepGlass,A,B,Y-18,Y+18,410,845);
                Block((A+B)*.5,Y,625,(B-A)*.5,18,215);
            }
        }
        for(double S:{-1.,1.}){
            const double X=S<0?1410.:4915.,E=S<0?2080.:3810.;
            Box(Lead,X-26,X+26,-6047,-1059,372,1350);
            for(double Z:{Deck,Top}){
                // East gallery connects the two upper levels. Leave the exit at -4145 open.
                if(S>0. && Z==Top){
                    Box(Slate,E,X,-6039,-4145,Z-38,Z);
                    Box(Slate,E,X,-3200,-1080,Z-38,Z);
                    Box(Slate,E,4270,-4145,-3200,Z-38,Z);
                    Box(Slate,4530,X,-4145,-3200,Z-38,Z);
                    for(int J=0;J<27;++J){
                        const double D=-3200.-35.*J,H=Deck+(Top-Deck)*(J+1)/27.;
                        Box(Slate,4270,4530,D-35.1,D,Deck-1,H);
                        Box(Brass,4271,4529,D-3,D,H+.1,H+.45);
                        Box(Alloy,4271,4529,D,D+1,H-14,H-2);
                        if(!(J%3))Box(Honey,4280,4520,D,D+2,H-5,H-3);
                    }
                    for(double U:{4270.,4530.}){
                        Rail(V(U,-4145,Top),V(U,-3200,Top));
                        Block(U,-3672.5,716.,6,472.5,267.);
                        Rod(Alloy,V(U,-3200,545),V(U,-4145,976),5.,8);
                        for(int J=0;J<9;++J){
                            const double D=-3200.-105.*J;
                            Rod(Alloy,V(U,D,Deck),V(U,D,545.+431.*J/9.),3.,6);
                        }
                    }
                    Box(Lead,4264,4536,-3205,-3195,Top-39,Top);
                    Rail(V(4270,-3200,Top),V(4530,-3200,Top));
                    Block(4400,-3200,931,130,6,52);
                    Glow(V(4400,-4120,1110),36000.f,775.f,4100.f);
                }else Box(Slate,FMath::Min(X,E),FMath::Max(X,E),-6039,-1080,Z-38,Z);
                Box(Alloy,E-11,E+11,-6021,-1090,Z-44,Z+2);
                Box(Oak,E-12,E+12,-6021,-1090,Z-39,Z-14);
                Box(Honey,E-12,E+12,-6021,-1090,Z-41,Z-39);
                Rail(V(E,-4788,Z),V(E,-1555,Z));
                for(int K=0;K<52;++K){
                    const double Y=-5980.+K*90.;
                    Box(Lead,FMath::Min(X,E),FMath::Max(X,E),Y,Y+.75,Z+.09,Z+.26);
                    if(K%3==0){
                        const double U=E+S*223.;
                        Rod(Lead,V(U,Y,Z+341),V(U,Y,Z+379),12.,14);
                        Rod(Honey,V(U,Y,Z+343),V(U,Y,Z+338),10.,14);
                    }
                }
                // Recessed 1.80 m bays. H and J sectors from the SBB floor plan.
                const V BasePoint=Origin,EW=Along,NS=Out;
                Origin=BasePoint+EW*(X-36.*S)+NS*(-3530.)+V(0,0,Z);
                Along=S*NS;Out=-S*EW;
                const bool Upper=Z==Top;
                const TCHAR* West[]={TEXT("Brauhaus"),TEXT("Coop to go"),TEXT("SBB Reisezentrum"),TEXT("Billette")};
                const TCHAR* East[]={TEXT("Information"),TEXT("Tourist Center"),TEXT("k kiosk"),TEXT("tibits")};
                const TCHAR* GalleryL[]={TEXT("Bücher"),TEXT("Espresso"),TEXT("Apotheke"),TEXT("Schliessfächer")};
                const TCHAR* GalleryR[]={TEXT("MIGROS"),TEXT("Getränke"),TEXT("Coiffeur"),TEXT("Restaurant")};
                for(int J=0;J<4;++J){
                    const double M=-1620.+1080.*J;
                    const TCHAR* Name=Upper?(S<0.?GalleryL[J]:GalleryR[J]):(S<0.?West[J]:East[J]);
                    const bool Lockers=Upper && S<0. && J==3;
                    const bool Tickets=!Upper && S<0. && J==2;
                    const int Colour=Tickets?Vermilion:Lockers?SbbBlue:(J==2&&Upper?Pine:J==0?Oxblood:Recess);
                    Box(DeepGlass,M-539,M+539,6,16,2,332);
                    Box(Colour,M-539,M+539,25,166,275,353);
                    Box(Honey,M-519,M+519,142,161,268,275);
                    Letter(Name,V(M,170,311),48,FColor::White);
                    for(int K=-3;K<3;++K){
                        const double A=M+180.*K;
                        if(Lockers){
                            for(int I=0;I<4;++I)for(int Row=0;Row<5;++Row){
                                const double U=A+45.*I,H=9.+Row*49.;
                                Box(Row%2?RailBlue:RailShade,U,U+44,19,91,H,H+48);
                                Box(Alloy,U+31,U+39,91,94,H+13,H+20);
                            }
                            continue;
                        }
                        const bool Door=K==-1 || K==0;
                        const double D=Door?55.:143.;
                        Box(Recess,A-3,A+3,D-10,D,0,273);
                        Box(Alloy,A,A+180,D-5,D+2,214,218);
                        if(Door){Box(Alloy,A+86,A+92,D,D+4,81,151);Box(Chalk,A,A+180,D+2,D+4,107,111);}
                        else{
                            Box(J%2?Oak:Grey,A+3,A+174,16,92,1,68);
                            for(int R=0;R<3;++R){
                                const double Z0=70.+R*48.;
                                Box(Alloy,A+4,A+176,22,91,Z0,Z0+4);
                                if(!Tickets)for(int N=0;N<6;++N){
                                    const int Tint[]={Chalk,Oxblood,Brass,Pine,Oak,Canvas};
                                    Box(Tint[(N*5+R+J)%6],A+7+N*28,A+30+N*28,37,78,Z0+4,Z0+20+(N+J*4+R)%5*5);
                                }
                            }
                        }
                        Face(ClearPane,V(A,D,9),V(A+178,D,9),V(A+178,D,269),V(A,D,269),V::RightVector);
                    }
                    Block(M,82,138,540,81,137);
                }
                Origin=BasePoint;Along=EW;Out=NS;
                Block(X,-3550,Z+192,63,2482,199);
                Block(E,-3172,Z+50,6,1610,52);
            }
            for(int K=0;K<6;++K){
                const double Y=-1350.-850.*K;
                Rod(HonedLimestone,V(E,Y,7),V(E,Y,1314),26.,20);
                Block(E,Y,656,24,24,656);
                for(double Z:{8.,Deck,Top}){
                    Rod(PowderSteel,V(E,Y,Z-1),V(E,Y,Z+55),29,20);
                    Rod(Alloy,V(E,Y,Z+55),V(E,Y,Z+61),29.5,20);
                }
            }
        }
        for(double Z:{Deck,Top}){
            for(double Y:{-4800.,-1550.}){
                const bool Rear=Y< -3000.;
                Box(Slate,2079,3811,Rear?-6066.:Y,Rear?Y:-1061.,Z-41,Z);
                Box(Lead,2078,3812,Y-10,Y+10,Z-53,Z+4);
                Box(Alloy,2076,3814,Y-11,Y+11,Z-13,Z-2);
                Box(Honey,2077,3813,Y-12,Y+12,Z-50,Z-46);
                if(Z==Deck){
                    const double Left=Rear?2696.:2158.,Right=Rear?3642.:3674.;
                    for(auto Limits:{FVector2D(2080,Left),FVector2D(Right,3810)}){
                        Rail(V(Limits.X,Y,Z),V(Limits.Y,Y,Z));
                        Block((Limits.X+Limits.Y)*.5,Y,Z+51,(Limits.Y-Limits.X)*.5,5,50);
                    }
                    continue;
                }
                Rail(V(2080,Y,Z),V(3810,Y,Z));Block(2945,Y,Z+51,865,6,51);
                const double Wall=Rear?-5980.:-1110.;
                for(int K=0;K<13;++K){
                    const double X=1500.+257.*K;
                    Box(K%4?Glass:DeepGlass,X,X+252,Wall-6,Wall+6,Z,Z+316);
                    Box(Grey,X,X+6,Wall-13,Wall+13,Z,Z+357);
                    Box(K<5?Pine:K<9?Oxblood:Lead,X,X+258,Wall-20,Wall+20,Z+264,Z+333);
                    Box(Honey,X+5,X+247,Wall-25,Wall+25,Z+254,Z+262);
                }
                if(Rear){
                    Letter(Z==Deck?TEXT("BÜCHER"):TEXT("REISEN"),V(2160,Wall+23,Z+295),42,FColor::White);
                    Letter(Z==Deck?TEXT("APOTHEKE"):TEXT("CAFFÈ"),V(3310,Wall+23,Z+295),42,FColor::White);
                }
                Block(3130,Wall,Z+184,1730,23,195);
            }
        }
        // Closed lantern rim over the survey opening, clear panes over the middle.
        Box(Slate,1370,4960,-6080,-4800,1304,1335);
        Box(Slate,1370,4960,-1550,-1030,1304,1335);
        Box(Slate,1370,2078,-4802,-1548,1304,1335);
        Box(Slate,3808,4960,-4802,-1548,1304,1335);
        Face(ClearPane,V(2074,-4802,1298),V(3814,-4802,1298),V(3814,-1548,1298),V(2074,-1548,1298),V::UpVector);
        Face(ClearPane,V(2074,-4802,1297),V(3814,-4802,1297),V(3814,-1548,1297),V(2074,-1548,1297),-V::UpVector);
        Block(2944,-3175,1306,870,1627,5);
        for(int K=0;K<18;++K){
            const double Y=-4800.+K*180.5;
            Box(Grey,2010,3885,Y-10,Y+10,1210,1270);
            Rod(Alloy,V(2076,Y,1271),V(3811,Y,1271),4.,6);
            for(double X:{2190.,2680.,3170.,3660.})Box(Honey,X-7,X+7,Y+11,Y+173,1253,1259);
            for(double X:{2080.,2940.,3810.})Rod(Alloy,V(X,Y,1129),V(X,Y+180.5,1230),3.,6);
        }
        for(double X:{2080.,2510.,2940.,3370.,3810.})Box(Lead,X-8,X+8,-4803,-1550,1118,1135);
        for(double Y:{-2230.,-3520.,-4940.}){
            SLFab::Strip(Host,At(V(2916,Y,1113)),Along,544.f,310.f,109000.f,1560.f,5100.f,4100.f);
            for(double X:{1870.,4100.})Glow(V(X,Y,704),25600.f,707.f,3950.f,3100.f);
            // The eastern gallery gets light from its visible pendants below.
            SLFab::Strip(Host,At(V(1955,Y,386)),Out,326.f,18.f,10800.f,589.f,3410.f,2390.f);
        }
        // North connection back to city and platform level.
        for(double X:{3496.}){
            for(double Side:{-1.,1.}){
                const double U=X+Side*70.;
                for(int K=0;K<27;++K){
                    double Y=-3855.-35.*K,Z=7.+443.*(K+1)/27.;
                    Box(Slate,U-60,U+60,Y-35.1,Y,3,Z);
                    Box(Recess,U-60,U+60,Y,Y+1.2,Z-16.36,Z);
                    Box(Honey,U-60,U+60,Y-2,Y+1.4,Z+.1,Z+.52);
                    for(double D:{-53.,53.})Box(Honey,U+D-2,U+D+2,Y-35,Y-2,Z+.11,Z+.39);
                    for(int J=-3;J<=3;++J)Box(Lead,U+14*J-1,U+14*J+1,Y-32,Y-3,Z+.1,Z+.35);
                }
                Box(Lead,U-60,U+60,-3854,-3792,7.3,8.);
            }
            for(double D:{-140.,0.,140.}){
                const double U=X+D;
                V A(U,-3855,14),B(U,-4800,453),Up(0,0,94);
                Rod(Alloy,A,B,10.,8);Rod(Recess,A+Up,B+Up,6.,10);
                for(double S:{-1.,1.}){
                    const V Edge(S*4.,0,0);
                    Face(ClearPane,A+Edge,B+Edge,B+Up+Edge,A+Up+Edge,Edge);
                    Rod(Alloy,A+Edge+Up*.21,B+Edge+Up*.21,2.,5);
                }
                AtriumBeltEnd(A,Up,1.);
                AtriumBeltEnd(B,Up,-1.);
                Block(U,-4328,251,6,472,249);
            }
        }
        // A separate clock lane and narrow status panel flank the timetable.
        const double Y=-3810.;
        Origin.Z+=77.;
        for(double X:{2220.,2700.,3330.,3650.})Rod(Lead,V(X,Y,647),V(X,Y,1208),3.7);
        Box(Lead,C-799,C+799,Y-33,Y+6,336,666);
        Box(SbbBlue,C-791,C+791,Y+6,Y+10,345,656);
        // Recessed warm light below the departures board and above the
        // escalator. The small radii keep the upper concourse in shadow.
        Box(Linen,C-673,C+659,Y-25,Y-12,333,335);
        SLFab::Strip(Host,At(V(C,Y-19,330)),Along,1080.f,12.f,26800.f,535.f,3750.f,2160.f);
        SLFab::Spot(Host,At(V(3358,-4132,702)),At(V(3260,-4504,145)),63700.f,890.f,4010.f,2430.f,true);
        Block(C,Y-10,501,799,23,165);
        const TCHAR* Departures[]={TEXT("Genève-Aéroport"),TEXT("Zürich HB"),TEXT("Thun"),TEXT("Fribourg/Freiburg"),TEXT("Biel/Bienne"),TEXT("Interlaken Ost"),TEXT("Brig"),TEXT("Burgdorf"),TEXT("Luzern"),TEXT("Langnau i.E."),TEXT("Lausanne"),TEXT("Basel SBB"),TEXT("Schwarzenburg"),TEXT("Thun"),TEXT("Spiez"),TEXT("Neuchâtel")};
        for(int J=0;J<2;++J){
            const double X=C-515.+J*544.;
            Letter(J?TEXT("Départ    Partenza    Departure"):TEXT("Abfahrt               Bern"),V(X,Y+14,626),28,FColor::White);
            for(int R=0;R<8;++R){
                const int I=8*J+R;
                const double H=586.-31.*R;
                const FString Time=FString::Printf(TEXT("10:%02d"),12+I*3);
                const int TrackNo=1+(I*5+2)%12;
                const FString Track=FString::FromInt(TrackNo+(TrackNo>10));
                Letter(*Time,V(X-219,Y+14,H),21,FColor::White);
                Box(I%3?Vermilion:Canvas,X-170,X-120,Y+11,Y+13,H-11,H+11);
                Letter(I%3?TEXT("IC"):TEXT("S"),V(X-145,Y+15,H),17,I%3?FColor::White:FColor::Black);
                Letter(Departures[I],V(X+42,Y+14,H),21,FColor::White);
                Letter(*Track,V(X+231,Y+14,H),21,FColor::White);
                Box(RailBlue,X-263,X+263,Y+11,Y+12,H-16,H-15);
            }
            Box(Alloy,X+266,X+270,Y+7,Y+13,345,656);
        }
        V Hub(C+386.,Y+19,536);
        Rod(Lead,Hub-V(0,6,0),Hub,74,48);Rod(Canvas,Hub,Hub+V(0,3,0),70,48);
        auto Tick=[&](double A,double R){return Hub+V(FMath::Sin(A)*R,8,FMath::Cos(A)*R);};
        for(int K=0;K<60;++K)Rod(Recess,Tick(K*PI/30,66),Tick(K*PI/30,K%5?61:48),K%5?1.2:3.1,5);
        Rod(Recess,Tick(5.34,-11),Tick(5.34,43),5.);Rod(Recess,Tick(1.12,-10),Tick(1.12,59),4.);
        Rod(Vermilion,Tick(3.7,-12),Tick(3.7,54),2.);Rod(Vermilion,Tick(3.7,54),Tick(3.7,54)+V(0,5,0),9.,16);
        Box(Vermilion,C+476,C+791,Y+11,Y+14,559,656);
        Letter(TEXT("Information"),V(C+633,Y+16,608),34,FColor::White);
        Letter(TEXT("Reisezentrum"),V(C+633,Y+15,489),31,FColor::White);
        Letter(TEXT("Billette    /    Tickets"),V(C+633,Y+15,421),24,FColor::White);
        Origin.Z-=77.;
        ServiceHall();
    }
    // Main underpass in the lower hall frame. The west connection above is retained separately.
    // Eastern concourse. Local station coordinates (cm), with the curved island centrelines
    // measured from the DEM. The six wells share their exact limits with PassengerTunnel.
    void EastPerrons(){
        Frame(V(-92110,-21346,0),V(-86451,-22739,0));
        constexpr double U[]={-500,0,1000,1820,2550,3100,4000,5000,5500};
        constexpr double Mid[][9]={
            {-7300,-7635,-8355,-9080,-9770,-10355,-11420,-12805,-13512},
            {-9280,-9620,-10440,-11200,-11930,-12605,-13845,-15225,-16000},
            {-11240,-11610,-12460,-13265,-14060,-14660,-15770,-17225,-17970},
            {-13180,-13530,-14360,-15100,-15835,-16460,-17480},
            {-14890,-15240,-16010,-16750,-17450,-18090,-19000},
            {-17030,-17440,-18170,-18905,-19600,-20140}};
        constexpr double Half[][9]={
            {510,490,526,554,553,611,610,640,575},{460,490,450,470,425,410,330,245,270},
            {460,500,425,440,425,380,417,370,245},{391,395,338,270,287,247,186},
            {390,340,335,260,337,345,345},{414,383,330,260,202,159}};
        constexpr int Ends[]={8,8,8,6,6,5};
        const V EastAxis=Along,SouthAxis=Out,StationOrigin=Origin;
        for(int I=0;I<6;++I){
            const double Z=SLRegion::PerronCuts[I].Elevation+3.5;
            for(int J=I?0:2;J<Ends[I];++J){
                const double X=U[J],R=U[J+1],A=Mid[I][J],B=Mid[I][J+1];
                const double W=Half[I][J],D=Half[I][J+1];
                const double Length=FMath::Sqrt((R-X)*(R-X)+(B-A)*(B-A));
                const double Stretch=Length/(R-X);
                auto Line=[&](int Id,double L0,double R0,double L1,double R1,double H){
                    Face(Id,V(X,A+L0,H),V(R,B+L1,H),V(R,B+R1,H),V(X,A+R0,H),V::UpVector);
                };
                if(J!=3)Line(Slate,-W,W,-D,D,Z);
                else {Line(Slate,-W,-150,-D,-150,Z);Line(Slate,150,W,150,D,Z);}
                for(double S:{-1.,1.}){
                    const double L0=S*W,L1=S*D;
                    Face(Grey,V(X,A+L0,Z),V(R,B+L1,Z),V(R,B+L1,3997),V(X,A+L0,3997),V(0,S,0));
                    Line(Grey,L0,L0-S*18,L1,L1-S*18,Z+.32);
                    for(double N:{0.,7.,14.}){
                        const double Margin0=FMath::Min(W-156.,48.*Stretch),Margin1=FMath::Min(D-156.,48.*Stretch);
                        const double M0=L0-S*(FMath::Max(2.,Margin0-N)),M1=L1-S*(FMath::Max(2.,Margin1-N));
                        Line(Chalk,M0,M0+S*4.,M1,M1+S*4.,Z+.87);
                    }
                    if(I==0 && S>0 && J<3)continue;
                    auto ScaleAt=[&](int K){
                        const int Prev=FMath::Max(0,K-1),Next=FMath::Min(Ends[I],K+1);
                        const double Slope=(Mid[I][Next]-Mid[I][Prev])/(U[Next]-U[Prev]);
                        return FMath::Sqrt(1.+Slope*Slope);
                    };
                    const double Track0=L0+S*173.*ScaleAt(J),Track1=L1+S*173.*ScaleAt(J+1);
                    const V PA(X,A+Track0,4014),PB(R,B+Track1,4014);
                    const V Cross=V(A-B,R-X,0).GetSafeNormal();
                    Line(Recess,Track0-148*Stretch,Track0+148*Stretch,Track1-148*Stretch,Track1+148*Stretch,4006.);
                    for(double K=23.;K<Length;K+=62.){
                        const V P=FMath::Lerp(PA,PB,K/Length)-V(0,0,5);
                        Rod(Grey,P-Cross*118.,P+Cross*118.,10.,4);
                    }
                    RailPair(I?5-I:6,S,PA,PB);
                    Rod(Bronze,PA+V(0,0,512),PB+V(0,0,512),1.35,5);
                }
                // Suspended, ribbed soffit with continuous rounded light bands.
                const double Roof=Z+414.;
                Line(Lead,-W-25,W+25,-D-25,D+25,Roof+25.);
                Face(Grey,V(X,A-W,Roof),V(R,B-D,Roof),V(R,B+D,Roof),V(X,A+W,Roof),-V::UpVector);
                const int Bays=FMath::CeilToInt(Length/130.);
                for(int K=0;K<Bays;++K){
                    const double T=double(K)/Bays,H=FMath::Lerp(W,D,T),Y=FMath::Lerp(A,B,T),P=FMath::Lerp(X,R,T);
                    Rod(Cap,V(P,Y-H,Roof-4),V(P,Y+H,Roof-4),7.,5);
                }
                for(double S:{-1.,1.}){
                    const V P(X,A+S*W,Roof),Q(R,B+S*D,Roof);
                    Face(Lead,P,Q,Q+V(0,0,26),P+V(0,0,26),V(0,S,0));
                    Rod(Alloy,P,Q,14.,8);
                    Rod(Honey,P-V(0,0,13),Q-V(0,0,13),7.5,9);
                }
                if(J==3 || J==4 || J==7)continue;
                Origin=At(V((X+R)*.5,(A+B)*.5,Z));
                Along=(EastAxis*(R-X)+SouthAxis*(B-A)).GetSafeNormal();Out=V(-Along.Y,Along.X,0);
                Rod(Chalk,V(0,0,-3),V(0,0,414),23.,16);
                Rod(Lead,V(0,0,0),V(0,0,116),24.,16);
                Rod(Alloy,V(0,0,112),V(0,0,118),25.,16);
                Block(0,0,175,20,20,176);
                for(double S:{-1.,1.}){
                    const double Centre=S*FMath::Min(136.,(W+D)*.26/Stretch);
                    Rod(Lead,V(0,Centre,327),V(0,Centre,416),3.,7);
                    Box(SbbBlue,-9,9,Centre-48,Centre+48,236,331);
                    const int Track=(I==5?12:1+I*2)+(S<0?1:0);
                    const V RailAxis=Along,RailOut=Out;
                    for(double Facing:{1.,-1.}){
                        Along=-RailOut*Facing;Out=RailAxis*Facing;
                        Letter(*FString::FromInt(Track),V(-Centre*Facing,11,282),66,FColor::White);
                    }
                    Along=RailAxis;Out=RailOut;
                }
                if(J==1 || J==5){
                    Box(Lead,-186,-85,-7,7,213,286);
                    for(double S:{-1.,1.}){Box(SbbBlue,-186,-85,S*8-1,S*8+1,213,286);}
                    Letter(TEXT("Bern"),V(-136,11,250),35,FColor::White);
                    for(int N=0;N<6;++N)Box(Oak,-210,-61,-20+N*7,-14+N*7,42,46);
                    for(double SX:{-190.,-80.})Box(Lead,SX-6,SX+6,-16,16,0,43);
                    Block(-135,0,22,74,21,22);
                }
                if(J==2 || J==5)Glow(V(75,53,343),39400.f,1070.f,4560.f,4500.f);
                Origin=StationOrigin;Along=EastAxis;Out=SouthAxis;
            }
        }
        UE_LOG(LogTemp,Display,TEXT("SL_EAST islands=6 wells=6 tracks=12"));
    }
    void PassengerTunnel(){
        Box(Slate,2656,3544,-20748,-6065,-48,7);
        Box(Slate,2540,3650,-20748,-6048,287,322);
        Box(Slate,3530,3560,-20748,-6045,0,290);
        Box(Slate,2655,3560,-20748,-20700,0,292);
        Box(Lead,2630,3540,-20695,-6040,281,287);
        for(double X:{2754.,3400.})for(int N=0;N<3;++N)Box(Chalk,X+9*N,X+9*N+3,-20500,-5975,7.3,7.8);
        for(int K=0;K<166;++K){
            const double Y=-6050.-88.*K;
            Box(Lead,2668,3530,Y-1,Y,7.05,7.35);
            Box(Alloy,2680,3527,Y-2,Y+2,279,281);
        }
        for(int K=0;K<34;++K){
            double Y=-6230.-428.*K;
            for(double X:{2890.,3310.}){
                Rod(Alloy,V(X,Y,283),V(X,Y,271),46.,24);
                Rod(Honey,V(X,Y,272),V(X,Y,269),42.,24);
            }
            if(!(K%2))Glow(V(3100,Y,248),21700.f,725.f,4420.f,3650.f);
        }
        const V Base=Origin,E=Along,F=Out;
        // Vertical enamel panels and illuminated cases, with glass set back behind an aluminium rim.
        for(int K=0;K<16;++K){
            Origin=Base+E*3530.-F*(6600.+K*900.); Along=F; Out=-E;
            Box(K%3?Chalk:Grey,-448,448,0,3,9,264);
            Box(Lead,-449,449,2,8,9,30);
            for(double X:{-447.,-224.,0.,224.,447.})Box(Alloy,X-2,X+2,3,7,31,265);
            Box(Honey,-445,445,4,24,264,268);
            Box(Lead,-283,283,3,10,55,226);
            Box(K%3==0?RailBlue:K%3==1?Pine:Oxblood,-277,277,10,13,61,221);
            const TCHAR* Posters[]={TEXT("BERN     /     AARE"),TEXT("GURTEN"),TEXT("THUN     /     INTERLAKEN"),TEXT("BERN     /     ALTSTADT")};
            Letter(Posters[K%4],V(0,16,178),32,FColor::White);
            for(int J=0;J<16;++J){
                double X=-275.+J*34.;
                Box(J%3==0?Brass:Canvas,X,X+30,13,15,66,81+(K*9+J*13)%51);
            }
            Face(ClearPane,V(-275,18,61),V(275,18,61),V(275,18,221),V(-275,18,221),V::RightVector);
        }
        Origin=Base;Along=E;Out=F;
        double End=-6045.;
        for(int I=0;I<6;++I){
            const auto& Exit=SLRegion::PerronCuts[I];
            const double Y=Exit.Lower,Top=Exit.Elevation-3647.;
            const int Steps=I?26:25;
            Box(Slate,2630,2670,Y+150,End,0,290);
            Box(Chalk,2670,2675,Y+151,End,28,263);
            Box(Honey,2671,2682,Y+151,End,253,261);
            End=Y-150.;
            Box(Slate,2548,2670,Y-150,Y+150,-21,7);
            Box(Slate,2540,2671,Y-162,Y-150,4,300);
            Box(Slate,2540,2671,Y+150,Y+162,4,300);
            // Skewed stair footprints and DEM holes use the very same four corners.
            auto Path=[&](double T,double D,double Z){return V(2550.-730.*T,Y+(Exit.Upper-Y)*T+D,Z);};
            const V Up(0,0,1);
            for(int J=0;J<Steps;++J){
                const double S=double(J)/Steps,T=double(J+1)/Steps,H=7.+T*(Top-7.),Low=7.+S*(Top-7.);
                const V A=Path(S,-151,H),B=Path(S,151,H),C=Path(T,151,H),D=Path(T,-151,H);
                Face(Slate,A,B,C,D,Up);
                Face(Slate,A,B,B-Up*(H-Low+.3),A-Up*(H-Low+.3),V::ForwardVector);
                Face(Chalk,A+Up*.53,B+Up*.53,B+Up*.53+(C-B)*.16,A+Up*.53+(D-A)*.16,Up);
            }
            for(double Side:{-1.,1.}){
                const double R=Side*150.;
                const V A=Path(0,R,7),B=Path(1,R,Top),C=Path(0,R,Top);
                const V N(0,-Side,0);
                Face(Slate,A,B,B+(C-B)*.001+Up*.01,C,N);
                Face(Grey,A+N*2.,B+N*2.,B+N*2.+Up*.1,C+N*2.,N);
                Rod(Alloy,A+Up*96.+N*11.,B+Up*96.+N*11.,4.5,9);
                Rod(Lead,C+Up*106.,B+Up*106.,4.5,9);
                for(int J=0;J<=8;++J){
                    const V P=FMath::Lerp(C,B,J/8.);
                    Rod(Alloy,P-Up*28.,P+Up*108.,3.,7);
                    if(J<8){
                        V Q=FMath::Lerp(C,B,(J+1)/8.);
                        Face(ClearPane,P,Q,Q+Up*100.,P+Up*100.,N);
                        Face(Slate,P-Up*83.,Q-Up*83.,Q+Up*2.,P+Up*2.,N);
                        Face(Slate,P,Q,Q+Up*2.,P+Up*2.,-N);
                    }
                    if(J%2==0){V H=FMath::Lerp(A,B,J/8.)+Up*92.;Rod(Alloy,H+N*13.,H-N*2.,2.,6);}
                }
                // Low sill closes the exposed soil beside the cut, even on the ballast edge.
                Face(Slate,C-Up*125.,B-Up*125.,B,C,-N);
            }
            Box(Slate,2550,2566,Y-151,Y+151,317,Top);
            Block(2558,Y,Top+52,7,151,52);
            for(double Side:{-1.,1.}){
                const V P=Path(0,Side*150.,Top),Q=Path(1,Side*150.,Top);
                Origin=Base+E*P.X+F*P.Y;
                Along=(E*(Q.X-P.X)+F*(Q.Y-P.Y)).GetSafeNormal2D();Out=V(-Along.Y,Along.X,0);
                const double Half=V::Dist2D(P,Q)*.5;
                Block(Half,0,Top+51,Half,4,51);
            }
            Origin=Base;Along=E;Out=F;
            for(double H:{Top+23.,Top+100.})Rod(Lead,V(2555,Y-151,H),V(2555,Y+151,H),4.);
            for(int J=-5;J<=5;++J)Rod(Alloy,V(2555,Y+J*29,Top),V(2555,Y+J*29,Top+102),2.6,6);
            // Overhead signs need a physical back on both approaches. Keep
            // their underside above the eye and the standing capsule.
            Box(SbbBlue,2690,3145,Y+238,Y+260,239,284);
            Block(2917.5,Y+249,261.5,227.5,15,22.5);
            const FString Caption=FString::Printf(TEXT("<     Gleis    %d    %d"),I==5?12:1+2*I,I==5?13:2+2*I);
            Letter(*Caption,V(2917,Y+264,261.5),32,FColor::White);
            Along=-E;Out=-F;
            Letter(TEXT("Bahnhofplatz   /   Tram"),V(-2917,-Y-235,261.5),29,FColor::White);
            Along=E;Out=F;
            for(int J=0;J<3;++J)Box(Chalk,2550,3420,Y+9*J,Y+9*J+3,7.8,8.15);
            Glow(V(2610,Y,236),12700.f,484.f,4050.f,2860.f);
        }
        Box(Slate,2630,2670,-20700,End,0,290);
        Box(SbbBlue,2670,3530,-6043,-6006,263,367);
        Letter(TEXT("Gleise    1 - 10    /    12   13"),V(3100,-6003,313),51,FColor::White);
        Box(SbbBlue,3902,4328,-3882,-3857,239,298);
        Letter(TEXT("Gleise   1 - 13"),V(4115,-3854,268),37,FColor::White);
        for(double X:{3915.,4314.})Rod(Alloy,V(X,-3870,298),V(X,-3870,409),2.8);
        UE_LOG(LogTemp,Display,TEXT("SL_UNDERPASS length=146.7 stairs=6 rises=155 hall=3654"));
    }
    // Illustrative game timetable. All clients read the same server clock. Update only
    // when the displayed minute changes, with no per-frame text or network traffic.
    void Departures(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(Lead,2560,3510,-7388,-7358,113,329);
        Box(SbbBlue,2567,3503,-7357,-7352,278,322);
        Letter(TEXT("Abfahrt   /   Départ"),V(2852,-7350,300),30,FColor::White);
        Letter(TEXT("Gleis"),V(3436,-7350,300),22,FColor::White);
        TArray<TWeakObjectPtr<UTextRenderComponent>> Labels;
        auto Add=[&](double X,double Z,double Size,FColor Ink){
            auto* Text=Letter(TEXT(" "),V(X,-7349,Z),Size,Ink);
            Labels.Emplace(Text);
            return Text;
        };
        Add(3256,300,26,FColor(255,212,94));
        for(int N=0;N<4;++N){
            const double Z=255.-N*38.;
            Box(N%2?RailBlue:SbbBlue,2568,3502,-7358,-7352,Z-18,Z+18);
            Box(Recess,2702,2822,-7352,-7351,Z-14,Z+14);
            Add(2634,Z,24,FColor::White);
            Add(2762,Z,21,FColor(255,225,165));
            if(auto* Destination=Add(2847,Z,25,FColor::White))Destination->SetHorizontalAlignment(EHTA_Left);
            Add(3436,Z,25,FColor::White);
        }
        for(double X:{2695.,2834.,3370.})Box(Alloy,X-1,X+1,-7352,-7350,123,272);
        UWorld* W=Host->GetWorld();
        auto Refresh=[W,Labels=MoveTemp(Labels),Last=-1]()mutable{
            const auto* Game=W->GetGameState();
            const double Time=Game?Game->GetServerWorldTimeSeconds():W->GetTimeSeconds();
            const int Now=(10*60+40+FMath::FloorToInt32(FMath::Max(0.,Time)/15.))%1440;
            if(Last==Now)return;
            Last=Now;
            struct FTrip { int Minute; const TCHAR* Train; const TCHAR* Stop; int Track; };
            static constexpr FTrip Trips[]={
                {4,TEXT("IC 8"),TEXT("Interlaken Ost"),5},{11,TEXT("RE 1"),TEXT("Biel/Bienne"),9},
                {19,TEXT("S 2"),TEXT("Langnau i.E."),7},{26,TEXT("IC 1"),TEXT("Genève-Aéroport"),4},
                {34,TEXT("IC 6"),TEXT("Brig"),6},{42,TEXT("IC 1"),TEXT("Zürich HB"),7},
                {46,TEXT("S 1"),TEXT("Thun"),4},{53,TEXT("IR 15"),TEXT("Luzern"),9}};
            auto Set=[&](int I,const FString& Value){
                if(auto* T=Labels[I].Get(); T && T->Text.ToString()!=Value)T->SetText(FText::FromString(Value));
            };
            auto Stamp=[](int M){return FString::Printf(TEXT("%02d:%02d"),M/60%24,M%60);};
            Set(0,Stamp(Now));
            int I=1;
            for(int Hour=0;Hour<2;++Hour)for(const auto& Trip:Trips){
                const int AtMinute=Now-Now%60+60*Hour+Trip.Minute;
                if(AtMinute<Now || I+3>=Labels.Num())continue;
                Set(I++,Stamp(AtMinute));Set(I++,Trip.Train);Set(I++,Trip.Stop);Set(I++,FString::FromInt(Trip.Track));
            }
        };
        Refresh();
        FTimerHandle Handle;
        W->GetTimerManager().SetTimer(Handle,FTimerDelegate::CreateWeakLambda(Host,MoveTemp(Refresh)),1.f,true);
    }
#include "SLBahnhofWeg.inl"
    void Concourse(){
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        // Bahnhofbeschrieb SBB. City and platforms share the 4097 datum. The hall is below.
        Origin.Z-=443.;
        Box(Slate,1415,4904,-6065,-1000,-103,7);
        Box(Slate,1406,1421,-6050,-1070,-3,110);
        Atrium();
        PassengerTunnel();
        CityStairs();
        HallDirections();
        GalleryCeiling();
        for(int K=0;K<110;++K){
            const double Y=-1070.-45.*K;
            Box(Lead,1430,4900,Y-.29,Y+.17,7.1,7.23);
            if(Y>-2490. || Y<-3850.)continue;
            for(double X:{2605.,3215.})for(int J=0;J<3;++J)Box(Chalk,X+J*9,X+J*9+3,Y-45,Y,7.1,7.7);
        }
        for(int K=0;K<77;++K)Box(Lead,1440+45*K,1440.44+45*K,-6000,-1090,7.1,7.28);
        for(double Y:{-3180.,-3190.,-3200.})Box(Chalk,1880,4400,Y,Y+4,7.6,7.9);
        // Recessed retail bays with lit shelves and open counter fronts.
        const TCHAR* Shops[]={TEXT("CONFISERIE"),TEXT("COOP"),TEXT("BLUMEN"),TEXT("KAFFEE"),TEXT("CHANGE"),TEXT("KIOSK"),TEXT("BÄCKEREI")};
        const V Start=Origin,ShopAxis=Along,ShopDepth=Out;
        for(int K=0;K<7;++K){
            const double S=K<4?1.:-1.,Y=-1750.-1180.*(K%4);
            Origin=Start+ShopAxis*(K<4?1450.:4860.)+ShopDepth*Y; Along=-S*ShopDepth;Out=S*ShopAxis;
            Box(K%2?Oak:Grey,-589,589,-5,20,0,405);
            Block(0,8,181,589,11,193);
            for(double X:{-545.,545.}){
                Box(Alloy,X-12,X+12,0,390,6,383);
                Block(X,196,168,10,186,168);
            }
            Box(K%3==1?Vermilion:K%3==2?Pine:Recess,-556,556,28,401,305,398);
            Letter(K==6?TEXT("Reinhard"):Shops[K],V(0,403,348),58,K==6?FColor(161,184,255):FColor(255,248,219));
            // Suspended fascia with a recessed light channel, vents and roller guides.
            Box(Lead,-555,555,398,410,300,309);
            Box(Alloy,-555,555,401,409,389,397);
            Box(Honey,-514,514,290,368,298,305);
            for(double Side:{-1.,1.}){
                const double Mid=Side*449.;
                for(int Slat=0;Slat<6;++Slat){
                    const double Z=325.+Slat*8.;
                    Box(Lead,Mid-63,Mid+63,401,405,Z,Z+3);
                }
                Box(Alloy,Side*181-3,Side*181+3,385,392,8,300);
                Box(Bronze,Side*181-1,Side*181+1,392,394,11,294);
                Box(Lead,Mid-60,Mid+60,388,402,279,293);
                Box(Honey,Mid-50,Mid+50,390,400,277,279);
            }
            for(int J=0;J<7;++J)Box(Grey,-170,170,315+J*10,319+J*10,292,298);
            for(double U:{-533.,-186.,186.,533.})Box(Lead,U-4,U+4,370,384,7,305);
            for(double U:{-357.,357.}){
                Face(ClearPane,V(U-170,378,109),V(U+170,378,109),V(U+170,378,300),V(U-170,378,300),V::RightVector);
                Box(Alloy,U-170,U+170,378,383,233,237);
            }
            if(K==6){
                // Reinhard in the lower concourse. Public aisle in Y=158..380, 354 cm at entrance.
                Block(0,88,82,532,70,78);
                for(double X:{-356.,356.})Block(X,354,150,175,27,147);
                if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
                Box(HonedLimestone,-533,533,154,379,7.92,8.32);
                for(double X:{-356.,356.}){
                    Box(WalnutSeat,X-175,X+175,328,379,7,110);
                    Box(Graphite,X-177,X+177,324,383,103,110);
                    Box(Brass,X-163,X+163,379,381,15,18);
                    for(int I=-4;I<=4;++I)Box(Bronze,X+I*35,X+I*35+1,379,380,18,103);
                }
                Box(WalnutSeat,-530,530,25,151,7,92);
                Box(Graphite,-532,532,32,157,90,96);
                for(int J=0;J<29;++J)Box(Oak,-517+36*J,-516+36*J,151,152,9,90);
                BakeryDisplay();
                for(int I=0;I<4;++I){
                    const double H=99.+48.*I;
                    Box(Oak,-519,519,21,61,H-5,H);
                    Box(Honey,-514,514,54,59,H-8,H-5);
                    for(int J=0;J<18;++J){
                        if((J+I*5)%13==2 || (I==1 && J>13))continue;
                        BakeryLoaf(-478.+56.*J+I%2*7.,43,H,I*7+J,false);
                    }
                }
                for(double X:{-390.,-130.,130.}){
                    Box(Chalk,X-124,X+124,81,148,96,98);
                    for(int J=0;J<6;++J)BakeryLoaf(X-101.+40.*J,116,98,J+2+int((X+390.)/130.),true);
                    for(double U:{X-127,X+127})Box(Lead,U-2,U+2,148,154,96,147);
                    Face(ClearPane,V(X-125,151,98),V(X+125,151,98),V(X+125,137,147),V(X-125,137,147),V::RightVector);
                    Box(Lead,X-130,X+130,128,143,146,151);
                    Box(Honey,X-125,X+125,131,138,143,146);
                }
                for(double X:{-390.,0.,390.}){
                    Rod(Lead,V(X,214,304),V(X,214,260),2.,5);
                    Rod(Graphite,V(X,214,260),V(X,214,244),19.,12);
                    Rod(Honey,V(X,214,244),V(X,214,241),17.,16);
                }
                SLFab::Spot(Host,At(V(0,214,236)),At(V(0,114,98)),2630.f,366.f,3070.f,1630.f,true);
                continue;
            }
            if(K==3 || K==4){
                for(double U:{-356.,356.}){
                    Box(Lead,U-176,U+176,375,383,6,114);
                    Box(Alloy,U-176,U+176,374,385,102,113);
                    Block(U,378,151,175,5,151);
                }
                continue;
            }
            if(K==5)KioskPress();
            else for(int J=0;J<4;++J){
                const double Z=59.+49.*J;
                Box(Oak,-519,519,23,102,Z,Z+7);
                for(int N=0;N<23;++N){
                    const double X=-480.+N*43.;const int M=(N+K*3+J)%6;
                    const int Covers[]={Amber,RailShade,Chalk,Oxblood,Brass,Pine};
                    Box(Covers[M],X-14,X+14,38,74,Z+7,Z+26+3*M);
                    Box(Canvas,X-12,X+11,74,75,Z+11,Z+17);
                }
            }
            for(double X:{-349.,349.}){
                Box(Oak,X-161,X+161,265,364,7,106);Box(Chalk,X-166,X+166,260,369,105,113);
                Block(X,314,59,161,51,54);
                Box(Lead,X-25,X+25,287,303,114,145);Box(RailBlue,X-23,X+23,304,307,119,142);
                for(int J=0;J<5;++J)Box(Brass,X-150+J*66,X-149+J*66,364,366,8,103);
            }
        }
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        Box(Slate,2402,3444,-7378,-6041,-82,6.9);
        // The last track-space centreline point maps to hall (2914,-7120).
        // Keep the bend wide. The west opening joins the gallery at (842,-7149).
        Box(Slate,827,3736,-7410,-6855,-72,6.7);
        Box(Slate,2089,3736,-6890,-6054,-68,6.6);
        Box(Lead,815,3738,-7422,-6855,369,400);
        Box(Lead,2090,3738,-6860,-6022,369,400);
        Box(Lead,2090,3738,-6069,-6015,385,601);
        for(int K=0;K<27;++K){
            const double X=841.+K*110.;
            Box(Oak,X-6,X+6,-7380,X<2100.?-6870.:-6030.,358,370);
            Box(Cap,X-1,X+1,-7340,X<2100.?-6870.:-6030.,7.25,7.45);
        }
        for(double Y:{-6160.,-6470.,-6780.,-7090.}){
            Box(Alloy,2110,3700,Y-19,Y+19,348,358);
            Box(Honey,2210,3600,Y-13,Y+13,344,348);
        }
        Box(Masonry,806,3740,-7432,-7392,-61,400);
        Box(Masonry,3710,3740,-7420,-6015,-61,400);
        Box(Masonry,2085,2110,-6882,-6015,-61,400);
        Box(Masonry,811,2110,-6882,-6852,-61,400);
        Block(3720,-6715,174,17,699,199); Block(2096,-6455,173,13,417,199);
        Block(1460,-6864,174,652,14,199); Block(2273,-7402,174,1467,12,199);
        Box(Lead,819,3710,-7391,-7382,5,48);
        for(int N=0;N<16;++N){
            const double X=872.+N*180.;
            Box(Lead,X-3,X+3,-7395,-7384,46,362);
        }
        // Inset retail and timetable cases on the return walls, leaving the turning area clear.
        const V Corner=Origin,Axis=Along,Across=Out;
        for(double S:{-1.,1.}){
            Origin=Corner+Axis*(S<0.?2111.:3709.)-Across*6436.;
            Along=Across*S;Out=-S*Axis;
            Box(Lead,-352,352,0,39,7,327);
            Box(DeepGlass,-346,346,39,43,36,273);
            Box(S<0.?SbbBlue:Oxblood,-352,352,39,76,275,321);
            Letter(S<0.?TEXT("Bern     |     Fahrplan"):TEXT("Presse   /   Kiosk"),V(0,78,299),29,FColor::White);
            Box(Honey,-342,342,48,75,269,275);
            for(int I=-1;I<=1;++I){
                const double M=I*226.;
                if(S<0.){
                    Box(I?Canvas:Amber,M-95,M+95,43,47,54,249);
                    Box(Recess,M-86,M+86,47,48,215,241);
                    Letter(I==0?TEXT("Abfahrt"):I<0?TEXT("Ankunft"):TEXT("Umsteigen"),V(M,51,227),16,FColor::White);
                    for(int J=0;J<14;++J){
                        double H=201.-J*10.;
                        for(int K=0;K<3;++K){
                            const double A=M-85.+K*58.;
                            Box((J+K)%7?Lead:Vermilion,A,A+9,47,48,H,H+4);
                            Box(Lead,A+12,A+35+((J+3*K)%5)*4,47,48,H,H+2);
                        }
                    }
                }else{
                    for(int J=0;J<4;++J){
                        const double H=45.+J*51.;
                        Box(Oak,M-106,M+106,43,75,H,H+4);
                        const int Jackets[]={Linen,RailBlue,Myrtle,Canvas,Oxblood,Pine};
                        for(int K=0;K<7;++K){
                            const double A=M-100.+K*29.;
                            Box(Jackets[(K+J*2+I+1)%6],A,A+25,46,61,H+4,H+39+(K%3)*2);
                            Box(Chalk,A+2,A+22,61,62,H+30,H+34);
                            Box(Lead,A+2,A+17,61,62,H+10,H+13);
                        }
                        Box(Alloy,M-106,M+106,70,73,H+6,H+9);
                    }
                }
                Box(Alloy,M-114,M-109,40,79,22,275);
                Face(ClearPane,V(M-108,77,32),V(M+111,77,32),V(M+111,77,267),V(M-108,77,267),V::RightVector);
            }
            Block(0,39,160,352,40,159);
            Glow(V(0,116,245),12800.f,485.f,S<0.?4250.f:3000.f);
        }
        Origin=Corner;Along=Axis;Out=Across;
        for(double X:{2730.,3000.,3270.}){
            for(int J=0;J<6;++J)Box(Oak,X-132,X+132,-7369+J*9,-7362+J*9,48,53);
            for(int J=0;J<5;++J)Box(Oak,X-132,X+132,-7375,-7366,62+J*9,69+J*9);
            for(double A:{X-104.,X+104.}){
                Box(Lead,A-5,A+5,-7376,-7321,7,48);
                Rod(Alloy,V(A,-7362,53),V(A,-7362,78),3.);
                Rod(Alloy,V(A,-7362,78),V(A,-7323,78),3.);
                Rod(Alloy,V(A,-7323,53),V(A,-7323,78),3.);
            }
            Block(X,-7345,51,132,30,46);
        }
        for(double Y:{-6960.,-7300.})Rod(Alloy,V(1660,Y,302),V(1660,Y,368),3.);
        Box(SbbBlue,1644,1674,-7357,-6908,239,305);
        Along=-Across;Out=Axis;
        Letter(TEXT("Gleis 1 / 2     Welle"),V(7133,1678,272),32,FColor::White);
        Along=Axis;Out=Across;
        Departures();
        Box(SbbBlue,1515,2400,-7388,-7350,193,289);
        Letter(TEXT("<    1 - 13     Welle"),V(1958,-7348,240),58,FColor::White);
        for(double Y:{-7078.,-7066.,-7054.})Box(Chalk,840,2920,Y-2,Y+2,7.9,8.2);
        for(double X:{2904.,2916.,2928.})Box(Chalk,X-2,X+2,-7077,-6042,7.9,8.2);
        Glow(V(2800,-6540,303),26800.f,1270.f,4140.f);
        Glow(V(1500,-7080,310),15500.f,1050.f,4200.f);
        // Narrow transit posters and shop windows at the end of both colonnades.
        for(double X:{1840.,3976.}){
            for(double Z:{222.,280.,338.})Box(Alloy,X-178,X+178,-6023,-6010,Z-3,Z+3);
            Box(RailBlue,X-155,X+155,-6012,-5999,229,322);
            Letter(TEXT("Billette"),V(X,-5996,277),42,FColor::White);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_CONCOURSE bays=8 platformAccess=1 galleryCorner=1 atrium=3 flights=9 eastSteps=27"));
    }
#include "SLBrueckenband.inl"
#include "SLWelleDetail.inl"
    void Welle()
    {
        Frame(V(-115764,-21138,4748),V(-114800,-21406,4748));
        constexpr double U[]={-2200,-1600,-1000,-500,0,500,1000,1350};
        constexpr double H[][8]={{4592,4834,5280,5570,5651,5613,5434,5220},{4584,4818,5219,5483,5587,5551,5364,5168},{4595,4789,5170,5445,5536,5475,5291,5119},{4595,4787,5151,5395,5455,5405,5216,5015},{4587,4784,5125,5339,5390,5352,5132,4939},{4577,4755,5051,5234,5327,5289,5057,4816}};
        constexpr double North[][8]={{-4370,-4529,-4610,-4680,-4745,-4800,-4849,-4879},{-2660,-2718,-2786,-2838,-2882,-2897,-2909,-2920},{-1190,-1240,-1302,-1342,-1382,-1400,-1415,-1415},{373,319,266,242,230,228,237,253},{1854,1793,1760,1735,1723,1731,1757,1792},{3400,3377,3376,3383,3405,3440,3503,3538}};
        constexpr double South[][8]={{-3830,-3789,-3757,-3763,-3778,-3810,-3850,-3880},{-1980,-1922,-1888,-1876,-1875,-1892,-1930,-1972},{-395,-332,-292,-270,-262,-275,-305,-329},{1066,1134,1185,1220,1239,1239,1229,1198},{2590,2650,2711,2742,2753,2733,2687,2658},{4050,4120,4167,4189,4197,4192,4174,4156}};
        auto Skin=[&](int I,int K,double T,double Drop){
                const int J=FMath::Min(6,K/5);const double F=(K-5*J)*.2;
                const double Z0=H[I][J],Z1=H[I][J+1],Delta=U[J+1]-U[J];
                const double M0=J==0?Z1-Z0:Delta*(Z1-H[I][J-1])/(U[J+1]-U[J-1]);
                const double M1=J==6?Z1-Z0:Delta*(H[I][J+2]-Z0)/(U[J+2]-U[J]);
                const double Z=FMath::CubicInterp(Z0,M0,Z1,M1,F)-4748.-Drop;
                const double L=FMath::Lerp(North[I][J],North[I][J+1],F),R=FMath::Lerp(South[I][J],South[I][J+1],F);
                return V(FMath::Lerp(U[J],U[J+1],F),FMath::Lerp(L,R,T),Z+(I==0?11.:-33.)*(T-.5));
            };
        for(int I=0;I<6;++I){
            auto Point=[&](int K,double T,double Drop){return Skin(I,K,T,Drop);};
            for(int K=0;K<35;++K){
                const V A=Point(K,.012,64),B=Point(K+1,.012,64),C=Point(K+1,.988,64),D=Point(K,.988,64);
                Face(Lamella,A,B,C,D,-V::UpVector);
                Face(Alloy,Point(K,.012,0),Point(K+1,.012,0),Point(K+1,.988,0),Point(K,.988,0),V::UpVector);
                for(int Seam=1;Seam<12;++Seam)Rod(Lead,Point(K,Seam/12.,-1.),Point(K+1,Seam/12.,-1.),1.45,4);
                for(double T:{.013,.987}){
                    const V P=Point(K,T,64),Q=Point(K+1,T,64);
                    Face(Lamella,P,Q,Q+V(0,0,61),P+V(0,0,61),V(0,T-.5,0));
                    Face(Zinc,P+V(0,0,61),Q+V(0,0,61),Q+V(0,0,71),P+V(0,0,71),V(0,T-.5,0));
                    Rod(Lead,P,Q,4,6);
                }
                for(int J=0;J<5;++J){
                    const double T=.039+J*.2305;
                    const V P=Point(K,T,59),Q=Point(K+1,T,59),Down(0,0,-56),W(0,11,0);
                    Face(Lamella,P+W,Q+W,Q+W+Down,P+W+Down,V::RightVector);
                    Face(Lamella,P-W,Q-W,Q-W+Down,P-W+Down,-V::RightVector);
                    Face(Lamella,P+W+Down,Q+W+Down,Q-W+Down,P-W+Down,-V::UpVector);
                    if(K==34)Face(Lamella,Q-W,Q+W,Q+W+Down,Q-W+Down,V::ForwardVector);
                }
                if(K%2==0)Rod(Bronze,A-V(0,0,1),D-V(0,0,1),1.3,4);
                if(K>=12 && K<26)Rod(Honey,Point(K,.073,71),Point(K+1,.073,71),3.,6);
            }
            for(double X:{-582.,579.}){
                const int K=X<0?14:26;
                V Top=Point(K,.5,124);
                if(X<0.)Top.Y=Island(I)+193.;
                Box(Concrete,X-13,X+13,Top.Y-13,Top.Y+13,-6,Top.Z-29.);
                Box(BridgeSteel,X-20,X+20,Top.Y-22,Top.Y+22,Top.Z-55.,Top.Z-46.);
                Rod(Zinc,V(X,Top.Y,0),V(X,Top.Y,11),20.,12);
                for(double S:{-1.,1.}){
                    const V Pad(X+S*11.,Top.Y,Top.Z-46.);
                    Rod(BridgeSteel,Pad,Point(K,.5+S*.18,120),5.,6);
                }
                Block(X,Top.Y,Top.Z*.5,13,13,Top.Z*.5);
                Rod(Alloy,Point(K,.035,120),Point(K,.965,120),11,10);
                Rod(Lead,Top-V(0,0,46),Top-V(0,0,10),16,12);
            }
            const double Y=(North[I][4]+South[I][4])*.5;
            if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
                // Hang off the actual middle rib. The wave varies in both axes.
                for(int K:{16,18}){
                    const V Seat=Point(K,.5,115),Toe(Seat.X,Y,352);
                    Rod(PowderSteel,Toe,Seat,2.5,6);
                    Rod(Alloy,Toe,Toe+V(0,0,11),5.,7);
                    Rod(Zinc,Seat-V(0,0,6),Seat+V(0,0,1),9.,8);
                }
                Box(PowderSteel,-470,-102,Y-11,Y+11,272,352);
                if(I!=4)Box(Zinc,-472,-100,Y-13,Y+13,351,354);
                Rod(Honey,V(-462,Y,272),V(-110,Y,272),3.,6);
                const int N=I==0?12:11-2*I;
                const V SavedOrigin=Origin,SavedAlong=Along,SavedOut=Out;
                const V Panel=At(V(-286,Y,312));
                for(double S:{1.,-1.}){
                    Origin=Panel;Along=SavedAlong*S;Out=SavedOut*S;
                    if(I==4){
                        for(double B:{-91.,91.}){
                            Box(SbbBlue,B-85,B+85,11,15,-34,34);
                            for(double D:{-1.,1.}){
                                Rod(Zinc,V(B-76,16,36*D),V(B+76,16,36*D),3.25,7);
                                Rod(Zinc,V(B+86*D,16,-26),V(B+86*D,16,26),3.25,7);
                                for(double T:{-1.,1.}){
                                    auto Bend=[&](int J){const double A=J*UE_DOUBLE_PI/8.;return V(B+T*(76.+10.*FMath::Cos(A)),16,D*(26.+10.*FMath::Sin(A)));};
                                    for(int J=0;J<4;++J)Rod(Zinc,Bend(J),Bend(J+1),3.3,7);
                                }
                            }
                            Letter(B<0.?TEXT("3"):TEXT("4"),V(B-47,17,0),49,FColor::White);
                            Letter(TEXT("Gleis"),V(B+24,17,0),23,FColor::White);
                        }
                        continue;
                    }
                    Box(SbbBlue,-182,182,11,14,-37,38);
                    Box(Canvas,-179,179,14,14.5,-35,-33);
                    Letter(*FString::Printf(TEXT("Gleis   %d   |   %d"),N,N+1),V(-19,15,2),39,FColor::White);
                    const V Arrow(139,15,1);
                    Rod(Canvas,Arrow-V(0,0,19),Arrow+V(0,0,18),2.3,5);
                    for(double A:{-1.,1.})Rod(Canvas,Arrow-V(0,0,19),Arrow+V(A*13,0,-6),2.3,5);
                }
                Origin=SavedOrigin;Along=SavedAlong;Out=SavedOut;
                if(I!=1)WelleClock(Y,Point(15,.5,115));
            }
        }
        // Tie each glulam shell to its neighbour with a shallow barrel of glazing.
        for(int I=0;I<5;++I){
            auto Pane=[&](int K,int Row){
                const double T=Row/8.;
                const V A=Skin(I,K,.987,12),B=Skin(I+1,K,.013,12);
                return FMath::Lerp(A,B,T)+V(0,0,4.*T*(1.-T)*7.);
            };
            // Keep clear of the descending roof tails at platform level.
            for(int K=13;K<27;++K){
                for(int J=0;J<8;++J){
                    const V A=Pane(K,J),B=Pane(K,J+1),C=Pane(K+1,J+1),D=Pane(K+1,J);
                    Face(ShopPane,A,B,C,D,-V::UpVector);
                    if((K-13)%2==0)Rod(Alloy,A,B,4.4,6);
                    if(K==26)Rod(Lead,C,D,8.,8);
                    if(J%2==0){
                        const V Wing(0,5.5,0),Down(0,0,J?15.:22.);
                        Face(BridgeSteel,A,D,D-Down,A-Down,V::RightVector);
                        Face(BridgeSteel,A,D,D-Down,A-Down,-V::RightVector);
                        Face(Zinc,A-Wing-Down,A+Wing-Down,D+Wing-Down,D-Wing-Down,-V::UpVector);
                        Face(Alloy,A-Wing,A+Wing,D+Wing,D-Wing,V::UpVector);
                    }
                }
            }
        }
        // Steel tube girders on the east side of the pedestrian spine.
        for(int I=0;I<5;++I){
            const V A=Skin(I,24,.50,123),B=Skin(I+1,24,.50,123);
            Rod(Alloy,A,B,17.,16);
            for(double F:{.32,.5,.68}){
                V P=FMath::Lerp(A,B,F);
                Rod(Lead,P-V(0,6,0),P+V(0,6,0),19.,12);
                for(int K:{21,26})Rod(Alloy,P,Skin(I,K,.987,63)*(1.-F)+Skin(I+1,K,.013,63)*F,4.,7);
            }
        }
        // Side rails and the west lift. The south-east opening leads onto the road bridge.
        auto Rail=[&](double X,double A,double B){
            const int Num=FMath::CeilToInt((B-A)/151.);
            Face(ShopPane,V(X,A,16),V(X,B,16),V(X,B,109),V(X,A,109),V(X,0,0));
            for(double Z:{15.,68.,113.}) Rod(Lead,V(X,A,Z),V(X,B,Z),Z>110.?4.8:2.8,8);
            for(int I=0;I<=Num;++I){
                const double Y=FMath::Lerp(A,B,double(I)/Num);
                Rod(Alloy,V(X,Y,0),V(X,Y,114),4,6);
            }
            Block(X,(A+B)*.5,57,5,(B-A)*.5,57);
        };
        // The northern exit crosses a short depression above the tracks. Match both edges to the ground triangles.
        for(int K=0;K<2;++K){
            const V Left[]={{231,-5708,410},{231,-5880,447},{231,-6040,442}};
            const V Right[]={{688,-5708,410},{688,-5880,466},{688,-6040,465}};
            Face(Slate,Left[K],Right[K],Right[K+1],Left[K+1],V::UpVector);
        }
        for(double X:{248.,669.}){
            auto Landing=[&](int J){
                if(J==10)return V(X,-5880,X<400?447.:466.);
                if(J==11)return V(X,-6040,X<400?442.:465.);
                const double Run=1267.*J/9.;
                return V(X,-4441.-Run,FMath::Min(410.,Run*.481));
            };
            for(int J=0;J<11;++J){
                const V P=Landing(J),Q=Landing(J+1),T(0,0,113);
                for(double Bar:{15.,65.,112.})Rod(Lead,P+V(0,0,Bar),Q+V(0,0,Bar),3.5,6);
                Rod(Alloy,P,P+T,4.,6);
                if(J==10)Rod(Alloy,Q,Q+T,4.,6);
                Block(X,(P.Y+Q.Y)*.5,(P.Z+Q.Z)*.5+55.,6.,(P.Y-Q.Y)*.5+1.,57.+FMath::Abs(P.Z-Q.Z)*.5);
                if(X<400.)Face(Masonry,P-V(0,0,606),Q-V(0,0,606),Q,P,-V::ForwardVector);
            }
        }
        Block(-500,-4550,56,158,5,56);
        for(double Bar:{15.,65.,112.})Rod(Lead,V(-658,-4550,Bar),V(-342,-4550,Bar),4.,6);
        for(double X:{-658.,-500.,-342.})Rod(Alloy,V(X,-4550,0),V(X,-4550,113),4.,6);
        double Previous=-4560.;
        for(int J=0;J<6;++J){
            const double Centre=Island(J);
            if(J==2) {Rail(-658,Previous,-1840); Previous=-1330.;}
            Rail(-658,Previous,Centre-148.); Previous=Centre+148.;
        }
        Rail(-658,Previous,4380.); Rail(660,-4400,2780); Rail(660,3420,4450);
        for(double X:{-315.,401.}){
            auto Rib=[&](double L,double R,double A,double B,double Z){
                Face(Canvas,V(L,A,Z),V(R,A,Z),V(R,B,Z),V(L,B,Z),V::UpVector);
            };
            for(double Offset:{-16.,16.})for(int J=-1;J<=1;++J){
                const double T=X+Offset+J*6.;
                Rib(T-1.55,T+1.55,-4380,4360,1.13);
            }
            for(int I=0;I<6;++I){
                const double D=(North[I][4]+South[I][4])*.5;
                for(int J=-4;J<=4;++J)Rib(X-34,X+34,D+J*8-1.75,D+J*8+1.75,1.43);
            }
        }
        // Six lift enclosures, kept off both tactile strips and the bridge approach.
        for(int I=0;I<6;++I){
            const double C=86.,A=C-134.,B=C+134.,L=Island(I)-142.,R=L+274.;
            const double Roof=H[I][4]-4880.;
            Box(Masonry,A,B,L,L+43,0,Roof);
            Box(Lead,A+5,B-5,L+43,R-15,3,21);
            for(double X:{A,B}){
                for(double Y:{L+5,L+153,R})Box(Alloy,X-5,X+5,Y-6,Y+6,0,Roof);
                Face(ShopPane,V(X,L,11),V(X,R,11),V(X,R,Roof),V(X,L,Roof),V(X-C,0,0));
                Box(Grey,X-12,X+12,L,L+60,0,Roof);
                for(double Z:{24.,218.,308.})Box(Alloy,X-4,X+4,L,R,Z,Z+5);
                Box(Lead,X-1,X+1,L+128,L+134,0,Roof);
            }
            Box(Glass,A+6,B-6,R-13,R-5,8,Roof);
            Box(Lead,C-96,C+96,R-4,R+7,0,222);
            for(double X:{C-42,C+42}){
                Box(Alloy,X-40,X+40,R+7,R+11,2,211);
                Box(DeepGlass,X-33,X+33,R+11,R+12,39,193);
            }
            Block(C,(L+R)*.5,158,137,141,159);
            Box(Lead,B-34,B-14,R+4,R+10,93,142);
            Rod(Honey,V(B-24,R+10,114),V(B-24,R+12,114),5,14);
            Box(SbbBlue,A,B,R+5,R+15,227,283);
            const FString Name=FString::Printf(TEXT("Lift     %d   %d"),I?11-2*I:12,I?12-2*I:13);
            Letter(*Name,V(C,R+17,254),33,FColor::White);
        }
        WelleDetail();
        RoadBridge();
    }
    void WestRibbons(){
        const V Saved=Origin,E=Along,S=Out;
        const double Width=Span;
        const V NorthEnd=At(V(1384,4488,0)),Corner=At(V(1329,6506,0)),SouthEnd=At(V(-674,6452,0));
        auto Bay=[&](double End){
            Box(DeepGlass,0,End,-4,8,-315,350);
            for(double X=52;X<End;X+=148.)Box(Alloy,X-3,X+3,6,14,-310,344);
            for(int I=0;I<5;++I){
                const double Z=338.+388*I;
                Box(PaleStone,-26,End+26,-8,28,Z,Z+118);
                Box(Alloy,-27,End+27,12,31,Z+112,Z+124);
                Box(Glass,0,End,1,12,Z+118,Z+388);
                Box(Lead,0,End,11,16,Z+177,Z+181);
                for(int N=0;N*148.+14.<End;++N){
                    const double L=13.+N*148.,R=FMath::Min(End-2.,L+138.);
                    const int Slats=(N*7+I*13)%9;
                    if(R-L<9.)continue;
                    for(int J=0;J<Slats;++J){
                        const double H=Z+382.-17.*J;
                        Face(BridgeSteel,V(L,14,H),V(R,14,H),V(R,19,H-12),V(L,19,H-12),V::RightVector);
                    }
                    Face(ShopPane,V(L,21,Z+124),V(R,21,Z+124),V(R,21,Z+387),V(L,21,Z+387),V::RightVector);
                    if(!(N%2))Box(Zinc,L,L+1.1,28,29,Z+2,Z+111);
                }
                for(double X=8;X<End;X+=148.)Box(Alloy,X-3,X+3,10,18,Z+121,Z+388);
            }
            Box(PaleStone,-26,End+26,-8,28,2278,2341);
        };
        Frame(Corner,NorthEnd);Bay(Span);
        Frame(SouthEnd,Corner);Origin.Z+=.6;Bay(Span);
        Box(Lead,0,789,-5,49,-90,1850);
        for(int I=0;I<26;++I)Box(Forged,6+30*I,16+30*I,44,55,-80,1830);
        Letter(TEXT("PostParc"),V(395,59,1720),94,FColor::White);
        Letter(TEXT("WELLE 7"),V(395,59,1030),72,FColor(115,176,255));
        Letter(TEXT("MIGROS"),V(395,59,826),79,FColor(255,129,26));
        Origin=Saved; Along=E; Out=S; Span=Width;
    }
    void SouthDeck(){
        // Carry both pavements across the south abutment to the scanned street surface.
        auto Link=[&](double L,double R,double D,double Start,double A,double B){
            const V P(L,D,Start-4748),Q(R,D,Start-4748),J(R,5100,B-4748),K(L,5100,A-4748),T(0,0,22);
            Face(Slate,P,Q,J,K,V::UpVector);
            Face(Concrete,P-T,Q-T,J-T,K-T,-V::UpVector);
        };
        Link(1360,1900,4575,4754,4687,4682);
        constexpr double Rim[][2]={{3600,4672},{4120,4699},{4440,4714},{4760,4704},{4826,4722}};
        for(int I=1;I<5;++I)Link(Rim[I-1][0],Rim[I][0],4028,4733,Rim[I-1][1],Rim[I][1]);
        Box(DeepGlass,4819,4840,4026,4837,-53,497);
        Box(Lead,4798,4835,4021,4051,-51,497);
        Block(4829,4432,222,10,406,274);
        for(int I=0;I<7;++I){
            const double D=4038+131*I;
            Box(Alloy,4811,4826,D-4,D+4,-36,495);
        }
        WestRibbons();
        const V E=Along,S=Out;
        auto Stop=[&](bool West,double U,double D,double Z){
            Along=West?-S:S; Out=West?E:-E;
            const double X=West?-D:D,Y=West?U:-U;
            Rod(Alloy,V(X,Y,Z-8),V(X,Y,Z+279),5.,9);
            Block(X,Y,Z+102,5,5,107);
            Box(Lead,X-130,X+130,Y-7,Y+8,Z+214,Z+290);
            Box(Vermilion,X-128,X+128,Y+8,Y+11,Z+253,Z+288);
            Letter(West?TEXT("Schanzenstrasse  G"):TEXT("Schanzenstrasse  H"),V(X,Y+14,Z+271),18,FColor::White);
            Letter(West?TEXT("20   Wankdorf Bahnhof"):TEXT("20   Länggasse"),V(X,Y+12,Z+234),16,FColor(255,193,70));
        };
        // Two strips follow the existing landing, deck and three kerb anchors.
        // The two west stop columns sit below the actual roof cross-members.
        auto WalkG=[](double X,double Y,double H=0.){
            return V(X,Y,-61.-(X-1360.)/108.-(Y-5100.)*.059+H);
        };
        auto PadG=[&](int Id,double L,double R,double A,double B,double H){
            Face(Id,WalkG(L,A,H),WalkG(R,A,H),WalkG(R,B,H),WalkG(L,B,H),V::UpVector);
        };
        for(int Id:{int(Slate),int(Concrete)}){
            const double Z=Id==Slate?0.:.45;
            PadG(Id,1360,1900,5100,6100,Z);
            PadG(Id,1900,2210,5200,6100,Z);
        }
        Face(Concrete,WalkG(1360,5100),WalkG(1360,6100),WalkG(1360,6100,-84),WalkG(1360,5100,-84),-V::ForwardVector);
        Face(Concrete,WalkG(2210,5200),WalkG(2210,6100),WalkG(2210,6100,-13),WalkG(2210,5200,-13),V::ForwardVector);
        Face(Concrete,WalkG(1900,5200),WalkG(2210,5200),WalkG(2210,5200,-15),WalkG(1900,5200,-15),-V::RightVector);
        for(double D=5227.;D<6099.;D+=137.)PadG(Lead,1361,2210,D,D+1.2,.64);
        PadG(Zinc,2192,2210,5200,6100,.79);
        for(double X:{2195.,2201.,2207.})PadG(Recess,X-1.,X+1.,5200,6100,.94);
        for(double X:{1980.,1989.,1998.})PadG(Chalk,X,X+3,5200,6100,.91);
        for(double D:{5227.,5912.}){
            const V P=WalkG(1420,D),Q(1420,D,282.28);
            Rod(BridgeSteel,P,Q,6.,10);
            Block(P.X,P.Y,(P.Z+Q.Z)*.5,6.,6.,(Q.Z-P.Z)*.5);
            Rod(Zinc,P,P+V(0,0,13),9.,14);
            Rod(BridgeSteel,Q-V(0,0,64),V(1640,D,273.72),4.,7);
        }
        Stop(true,1670,5790,WalkG(1670,5790).Z+.45);Stop(false,3927,5908,-115);
        Along=E;Out=S;
        for(int I=0;I<7;++I){
            const double D=5090+137.*I;
            const V P(1350,D,285),Q(1890,D,264),T(0,137,0);
            Face(ClearPane,P,Q,Q+T,P+T,V::UpVector);
            Face(ClearPane,P+T-V::UpVector*2,Q+T-V::UpVector*2,Q-V::UpVector*2,P-V::UpVector*2,-V::UpVector);
            Rod(Alloy,P,Q,5.,7);
            if(I==6)Rod(Alloy,P+T,Q+T,5.,7);
        }
        Box(Alloy,1885,1896,5087,6052,254,271);
    }
    void NorthPlaza(){
        constexpr double WestLip[][3]={{-6320,5218,5283},{-6100,5218,5280},{-5820,5219,5268},{-5580,5165,5244},{-5340,5165,5244}};
        constexpr double EastLip[][3]={{-6500,5299,5310},{-6200,5291,5320},{-6080,5283,5317},{-5560,5248,5277}};
        auto Join=[&](double X,double Y,const auto& Rows,int N){
            const V Down(0,0,26);
            for(int I=1;I<N;++I){
                const auto& A=Rows[I-1];const auto& B=Rows[I];
                const V P(X,A[0],A[1]-4748),Q(Y,A[0],A[2]-4748),R(Y,B[0],B[2]-4748),T(X,B[0],B[1]-4748);
                Face(Slate,P,Q,R,T,V::UpVector);
                Face(Concrete,P-Down,Q-Down,R-Down,T-Down,-V::UpVector);
                if(I==N-1)Face(Concrete,T,R,R-Down,T-Down,V::RightVector);
            }
        };
        Join(688,1900,WestLip,5); Join(3600,4072,EastLip,4);
        auto RailLip=[&](V P,V Q,int N){
            const V Up(0,0,113),Lip(0,0,33),M=(P+Q)*.5;
            Face(Stone,P-V(0,0,12),Q-V(0,0,12),Q+Lip,P+Lip,-V::RightVector);
            Face(Concrete,P,Q,Q+Lip,P+Lip,V::RightVector);
            Rod(Lead,P+Up,Q+Up,5.,8);
            Rod(Lead,P+V(0,0,72),Q+V(0,0,72),3.,6);
            Block(M.X,M.Y,M.Z+55,V::Dist2D(P,Q)*.5,6,58+FMath::Abs(P.Z-Q.Z)*.5,V(Q.X-P.X,Q.Y-P.Y,0));
            for(int I=0;I<=N;++I){
                const V A=FMath::Lerp(P,Q,double(I)/N)-V(0,3,0);
                Rod(Alloy,A,A+Up,3.,6);
            }
        };
        RailLip(V(688,-5340,417),V(1900,-5340,496),11);
        RailLip(V(3600,-5560,500),V(4072,-5560,529),5);
        RailLip(V(-1970,-5890,320),V(-1200,-5890,366),7);
        RailLip(V(-1200,-5890,366),V(-225,-5890,425),9);
        RailLip(V(-225,-5890,425),V(244,-5890,441),4);
        const V E=Along,S=Out;
        Along=-S; Out=E;
        for(double X:{961.,1170.,1573.})
            Cycle(5394,X,X<1000?Pine:X<1300?Vermilion:Lead,417.+79.*(X-688.)/1212.);
        Along=E;Out=S;
        for(int I=0;I<8;++I){
            const double X=882.+112*I,Z=417.+79.*(X-688.)/1212.;
            const V P(X,-5362,Z),Q(X,-5490,Z),U(0,0,75);
            Rod(Alloy,P,P+U,3,6);Rod(Alloy,P+U,Q+U,3,6);Rod(Alloy,Q+U,Q,3,6);
        }
        Block(1275,-5449,489,403,91,84);
        Box(Concrete,-177,6,-5490,-5320,406,825);
        Block(-86,-5405,615,91,85,209);
        Box(DeepGlass,-331,-172,-5546,-4900,406,786);
        Block(-251,-5223,596,79,323,190);
        Box(SbbBlue,-100,716,-5418,-5397,677,755);
        Box(Recess,-303,106,-5517,-5477,730,802);
        Letter(TEXT("Universität    Länggasse"),V(308,-5393,716),43,FColor::White);
        Along=-E;Out=-S;
        Letter(TEXT("SBB   CFF   FFS"),V(98,5521,764),42,FColor::White);
        Along=E;Out=S;
        for(double X:{2136.,3364.}){
            const V P(X,-5860,511.6),H(0,0,327);
            Rod(Alloy,P,P+H,5.,9);Block(X,-5860,652,5,5,142);
            const double D=X<2750?1.:-1.;
            Box(Lead,X-17,X+17,-5877,-5843,758,850);
            for(int I=0;I<3;++I){
                const V Q(X,-5860+17*D,778.+26.*I);
                Rod(I==1?Honey:Recess,Q,Q+V(0,4*D,0),9.5,16);
                Box(Forged,X-13,X+13,-5885,-5835,Q.Z+10,Q.Z+12);
            }
        }
    }
    void RoadBridge()
    {
        auto Deck=[](double X,double Y,double Z){return V(X,Y,546.-(Y+6500.)*629./11700.+Z);};
        auto Lane=[&](int Mat,double L,double R,double A,double B,double Z){
            Face(Mat,Deck(L,A,Z),Deck(R,A,Z),Deck(R,B,Z),Deck(L,B,Z),V::UpVector);
        };
        Lane(Slate,1900,3600,-6500,5200,0);
        Lane(Concrete,1900,2210,-6500,5200,2);
        Lane(Concrete,3290,3600,-6500,5200,2);
        Lane(Asphalt,2210,3290,-6100,4590,.45);
        BridgeWear(Deck);
        // Blend the high north-west corner back into the surveyed pavement.
        {
            const V NW(1900,-6800,545),NE(2210,-6800,556);
            const V SE=Deck(2210,-6500,0),SW=Deck(1900,-6500,0);
            const V Top(0,0,2),Toe(0,0,16),Rise(0,0,.5);
            Face(Slate,NW,NE,SE,SW,V::UpVector);
            Face(Concrete,NW+Rise,NE+Rise,SE+Top,SW+Top,V::UpVector);
            Face(Concrete,NW-Toe,SW-Toe,SW+Top,NW+Rise,-V::ForwardVector);
            Face(Concrete,NE-Toe,SE-Toe,SE+Top,NE+Rise,V::ForwardVector);
            Face(Concrete,NW-Toe,NE-Toe,NE+Rise,NW+Rise,-V::RightVector);
        }
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            for(double X:{1900.,3290.}){
                for(double Y=-6440.;Y<5115.;Y+=156.)Lane(Lead,X+2,X+308,Y,Y+1.1,2.27);
                const double Rim=X<2750.?2172.:3328.;
                Lane(PaleStone,Rim-13,Rim+13,-6498,5198,2.52);
                for(double D=-6420.;D<5180.;D+=96.)Lane(Lead,Rim-13,Rim+13,D,D+1.1,2.76);
            }
        }
        Lane(Chalk,2200,2212,-6500,5200,3); Lane(Chalk,3288,3300,-6500,5200,3);
        for(int I=0;I<10;++I)Lane(TrafficYellow,2250+I*102,2302+I*102,-6380,-6010,4.7);
        for(int K=1;K<25;++K){
            const double D=-6480.+K*466.;Lane(Chalk,2745,2755,D,D+178,2);
            for(double X:{2390.,3110.})Lane(TrafficYellow,X,X+11,D,D+298,2.4);
        }
        for(double X:{1912.,3588.}){
            const V Side(X<2600.?-1.:1.,0,0);
            Face(Cap,Deck(X,-6500,1),Deck(X,5200,1),Deck(X,5200,-82),Deck(X,-6500,-82),Side);
            auto Fence=[&](double A,double B){
                const V L=Deck(X,A,0),R=Deck(X,B,0),H(0,0,118);
                for(double Z:{19.,70.,112.})Rod(Lead,L+V(0,0,Z),R+V(0,0,Z),Z>100?5.:3.,8);
                for(double Y=A;Y<=B;Y+=138.) Rod(Alloy,Deck(X,Y,0),Deck(X,Y,112),4.,6);
                for(double Y=A;Y+10<B;Y+=15.) Rod(Lead,Deck(X,Y,18),Deck(X,Y,111),1.,4);
                for(int K=0;K<6;++K){
                    const V P=FMath::Lerp(L,R,K/6.),Q=FMath::Lerp(L,R,(K+1)/6.);
                    Block(X,(P.Y+Q.Y)*.5,(P.Z+Q.Z+H.Z)*.5,5,(Q.Y-P.Y)*.5,60+FMath::Abs(Q.Z-P.Z)*.5);
                }
            };
            if(X<2600.){Fence(-5580,2780);Fence(3420,5200);}else Fence(-5560,3070);
            for(double Y:{-4910.,-1830.,1250.,4400.}){
                const V P=Deck(X,Y,0);Rod(Alloy,P,P+V(0,0,622),8,12);
                Rod(Lead,P+V(0,0,622),P+V(0,0,643)-Side*182,4.,8);
                Rod(Honey,P+V(0,0,638)-Side*128,P+V(0,0,638)-Side*184,6.,10);
            }
        }
        for(double Y:{-3600.,-1768.,1337.,4590.}){
            for(double X:{2170.,3330.})Rod(Grey,V(X,Y,-830),Deck(X,Y,-60),55.,14);
            Rod(Lead,Deck(1912,Y,-65),Deck(3588,Y,-65),41.,6);
        }
        // Cross-spans carry the paired trolley wires. Keep bridge exit and cycle lanes open.
        for(double X:{2485.,2580.,2920.,3015.})Rod(Lead,Deck(X,-6500,584),Deck(X,5200,584),1.6,6);
        for(double Y:{-4910.,-1830.,1250.,4400.}){
            for(double X:{1912.,3588.})Rod(Lead,Deck(X,Y,617),Deck(2750,Y,590),1.8,5);
            for(double X:{2485.,2580.,2920.,3015.})Rod(Recess,Deck(X,Y,582),Deck(X,Y,602),3.5,6);
            Rod(Alloy,Deck(2750,Y,590),Deck(2750,Y,559),3.,6);
            Rod(Lead,Deck(2750,Y,562),Deck(2750,Y,553),29.,16);
            Rod(Honey,Deck(2750,Y,554),Deck(2750,Y,550),24.,16);
        }
        for(double X:{2221.,3279.}){
            Lane(Lead,X-5,X+5,-6500,5200,1.1);
            for(int K=0;K<10;++K){
                const double Y=-6000.+K*1140.;
                Lane(Recess,X-12,X+12,Y,Y+44,2.1);
                for(int J=0;J<8;++J)Lane(Alloy,X-11,X+11,Y+5*J+1,Y+5*J+3,2.6);
            }
        }
        for(double Y:{-6100.,-3600.,-1768.,1337.,4590.}){
            Lane(Recess,1910,3590,Y-2,Y+2,3.2);
            for(double J:{-4.,4.})Lane(Alloy,1910,3590,Y+J-1,Y+J+1,3.4);
        }
        for(double S:{-1.,1.}){
            // Stencilled directional arrows and bicycle silhouettes.
            const double X=2750.+S*177.,Bike=2750.+S*445.;
            for(double Y:{-4170.,-933.,2150.,3870.}){
                Lane(Chalk,X-8,X+8,Y-95,Y+95,3.5);
                for(double J:{-1.,1.})Rod(Chalk,Deck(X,Y-S*95.,4),Deck(X+J*40,Y-S*36,4),7.,4);
                auto Mark=[&](double A,double B,double C,double D){Rod(TrafficYellow,Deck(Bike+A,Y-B*S,3),Deck(Bike+C,Y-D*S,3),3.3,5);};
                for(double Wheel:{-52.,52.})for(int N=0;N<16;++N){
                    double A=N*PI/8.,B=(N+1)*PI/8.;
                    Mark(19*FMath::Cos(A),Wheel+26*FMath::Sin(A),19*FMath::Cos(B),Wheel+26*FMath::Sin(B));
                }
                Mark(0,-52,25,-13);Mark(25,-13,-3,-5);Mark(-3,-5,0,-52);Mark(-3,-5,28,29);Mark(28,29,0,52);Mark(28,29,36,22);Mark(25,-13,28,29);Mark(26,-23,26,-6);
            }
        }
        // Pavement racks, alternating enamel frames and the blue parking signs.
        for(double Y:{-4010.,-850.,1710.}){
            const V P=Deck(3558,Y-62,1);
            Rod(Alloy,P,P+V(0,0,258),4.,7);
            Box(SbbBlue,3522,3594,Y-65,Y-59,P.Z+209,P.Z+283);
            Letter(TEXT("P"),P+V(0,5,247),60,FColor::White);
            for(int J=0;J<7;++J){
                double D=Y+J*74.;
                for(double X:{3424.,3532.})Rod(Alloy,Deck(X,D,0),Deck(X,D,71),2.8,7);
                Rod(Alloy,Deck(3424,D,71),Deck(3532,D,71),2.8,7);
                if(J!=2)Cycle(3421.+(J%2)*7,D+22.,J%3==0?Pine:J%3==1?Oxblood:Lead,Deck(3421,D+22.,2).Z);
            }
            Block(3475,Y+228,Deck(3475,Y+228,53).Z,92,251,56);
        }
        for(int J=0;J<8;++J){
            const double Y=-2700.+J*182.;
            Rod(Brass,Deck(2233,Y,3),Deck(2378,Y+91,3),5.,4);
            Rod(Brass,Deck(2378,Y+91,3),Deck(2233,Y+182,3),5.,4);
        }
        // A short, gently twisted transition between the level passage and road grade.
        const V A(1660,2780,3),B(1660,3420,3),C=Deck(1950,3420,3),D=Deck(1950,2780,3);
        Face(Slate,A,B,C,D,V::UpVector);
        for(double Y:{2780.,3420.}){
            const V P(672,Y,0),Q(1660,Y,0),R=Deck(1910,Y,2),T(0,0,112);
            Rod(Alloy,P+T,Q+T,5.,8); Rod(Alloy,Q+T,R+T,5.,8);
            for(double X=672;X<1660;X+=145.)Rod(Lead,V(X,Y,0),V(X,Y,112),4.,6);
            Block(1291,Y,54,619,5,62);
        }
        for(double X:{1970.,2020.,2070.,2120.})Lane(Chalk,X,X+8,2780,3420,4);
        // PostParc facade and recessed vestibule over the lower track bed.
        Lane(Slate,3580,4800,3060,4030,2);
        for(double Edge:{3064.,4026.}){
            const double H=Deck(3600,Edge,2).Z;
            const double End=Edge>4000.?4045.:3588.;
            Box(Stone,End,4800,Edge-6,Edge+6,H-24,H+93);
            Rod(Alloy,V(End,Edge,H+100),V(4800,Edge,H+100),5,8);
            Box(DeepGlass,4045,4800,Edge-5,Edge+5,H+93,493);
            Block(4423,Edge,213,378,5,282);
        }
        Box(DeepGlass,4775,4805,3060,4030,-60,497);
        Block(4790,3545,225,15,485,290);
        for(int Pane=0;Pane<=8;++Pane){
            double Y=3065.+Pane*120.;Box(Alloy,4767,4781,Y-4,Y+4,-55,497);
        }
        Box(Lead,4756,4790,3060,4030,281,367);
        Rod(Honey,V(4065,3090,480),V(4065,4000,480),4,8);
        Box(Lead,4000,4098,2930,3460,497,2131);
        for(int Row=0;Row<4;++Row){
            const double Z=497.+Row*408.;
            Box(Chalk,4020,4100,3460,5619,Z,Z+134);
            Box(DeepGlass,4016,4098,3460,5619,Z+134,Z+408);
            Box(Alloy,4008,4030,3460,5619,Z+129,Z+143);
            for(int Bar=0;Bar<=12;++Bar){
                const double Y=3464.+Bar*179.;Box(Alloy,4009,4024,Y-3,Y+3,Z+143,Z+408);
            }
        }
        const V EastAxis=Along,SouthAxis=Out;
        Along=SouthAxis;Out=-EastAxis;
        Letter(TEXT("PostParc"),V(3195,-3995,1860),99,FColor::White);
        Letter(TEXT("PostParc"),V(3545,-4752,326),62,FColor::White);
        Along=EastAxis;Out=SouthAxis;
        SouthDeck();
        NorthPlaza();
        for(int J=0;J<10;++J){
            const double X=2250.+J*102.;
            // Worn margins stop short of the bright centre of each stripe.
            for(int K=0;K<14;++K){
                const double CrossY=3090.+K*22.;
                Lane(TrafficYellow,X+.72*((J+K*3)%5),X+52.-.64*((3*J+K)%6),CrossY,CrossY+22.,4.7);
            }
        }
        Lane(Chalk,2414,2740,3441,3467,4.5);
        Lane(Chalk,2760,3086,3024,3050,4.5);
        Lane(TrafficYellow,2218,2401,3441,3467,4.5);
        Lane(TrafficYellow,3099,3282,3024,3050,4.5);
        // The signal pair straddles the crossing. Keep the tactile route, bike lanes
        // and central vehicle path free. Place every foot on the actual bridge grade.
        for(double X:{2176.,3324.}){
            const double CrossY=X<2750.?3032.:3458.,S=X<2750.?1.:-1.;
            const V P=Deck(X,CrossY,2.);
            Block(P.X,P.Y,P.Z+119.,7.,7.,120.);
            if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
            const double H=P.Z;
            Rod(Zinc,P-V(0,0,4),P+V(0,0,348),5.4,12);
            Rod(Alloy,P,P+V(0,0,17),10.,10);
            for(double Z:{25.,117.,225.,317.,346.})Rod(Lead,P+V(0,0,Z),P+V(0,0,Z+3.),6.4,10);
            Box(TrafficYellow,X-8,X+8,CrossY-9,CrossY+9,H+97,H+120);
            const V Push=P+V(0,S*9,108.);
            Rod(Graphite,Push,Push+V(0,S*2.,0),4.8,14);
            Rod(Canvas,Push+V(0,S*2.,0),Push+V(0,S*2.6,0),2.8,14);
            // A louvred vehicle head and a smaller pedestrian head at right angles.
            for(int Head=0;Head<2;++Head){
                const V F=Head?V(S,0,0):V(0,-S,0),U(-F.Y,F.X,0),Up=V::UpVector;
                const int Lights=Head?2:3;
                const V Base=P+F*17.+Up*(Head?207.:260.);
                const V Edge=Base-Up*14.,Crown=Base+Up*(Lights*26.-12.);
                Face(Graphite,Edge-U*15.,Edge+U*15.,Crown+U*15.,Crown-U*15.,F);
                Face(BridgeSteel,Edge-U*15.-F*10.,Edge+U*15.-F*10.,Crown+U*15.-F*10.,Crown-U*15.-F*10.,-F);
                for(double Side:{-15.,15.}){
                    const V A0=Edge+U*Side,B0=Crown+U*Side;
                    Face(Forged,A0,A0-F*10.,B0-F*10.,B0,U*Side);
                }
                Face(Lead,Crown-U*15.,Crown+U*15.,Crown+U*15.-F*10.,Crown-U*15.-F*10.,Up);
                for(int J=0;J<Lights;++J){
                    const V Lens=Base+Up*(J*26.);
                    Rod(Lead,Lens,Lens+F*2.,11.5,16);
                    Rod((Head?J==1:J==0)?(Head?Vermilion:Myrtle):Recess,Lens+F*2.,Lens+F*3.1,9.8,16);
                    auto Hood=[&](int K){return Lens+U*(11.75*FMath::Cos(K*UE_PI/8.))+Up*(11.75*FMath::Sin(K*UE_PI/8.));};
                    for(int K=0;K<8;++K){
                        const V A0=Hood(K),B0=Hood(K+1);
                        Face(Graphite,A0,B0,B0+F*21.,A0+F*21.,A0+B0-2.*Lens);
                        Face(Recess,A0,B0,B0+F*21.,A0+F*21.,2.*Lens-A0-B0);
                    }
                }
            }
        }
        for(double Y:{-3230.,-230.,2040.}){
            for(int K=0;K<6;++K){
                const double D0=Y+K*67.;
                Cycle(1968.+K%2*10.,D0,K%3==0?RailBlue:K%3==1?Vermilion:Lead,Deck(1968,D0,2).Z);
            }
            Block(2026,Y+166,Deck(2026,Y+166,55).Z,94,197,55);
        }
        // West pavement and guarded abutment over the rail cutting. Heights are absolute.
        constexpr double Kerb[][3]={{6100,4624,4620},{7300,4557,4546},{7700,4529,4522},
            {8000,4516,4513},{8550,4484,4477},{9010,4453,4440},{9390,4435,4414},{9600,4405,4398}};
        const V Drop(0,0,225),Lip(0,0,23);
        auto Protect=[&](V P,V Q){
            const V M=(P+Q)*.5;
            Block(M.X,M.Y,M.Z+55,V::Dist2D(P,Q)*.5,6,58+FMath::Abs(Q.Z-P.Z)*.5,V(Q.X-P.X,Q.Y-P.Y,0));
            for(double Z:{17.,64.,111.})Rod(Lead,P+V(0,0,Z),Q+V(0,0,Z),3.6,6);
            const int N=FMath::CeilToInt(V::Dist2D(P,Q)/144.);
            for(int J=0;J<=N;++J){const V W=FMath::Lerp(P,Q,double(J)/N);Rod(Alloy,W,W+V(0,0,112),4.,6);}
        };
        Protect(V(1335,6100,-124),V(1800,6100,-124));
        for(int I=1;I<int(UE_ARRAY_COUNT(Kerb));++I){
            const auto& L=Kerb[I-1];const auto& R=Kerb[I];
            const V P(1800,L[0],L[1]-4748),Q(2210,L[0],L[2]-4748);
            const V U(1800,R[0],R[1]-4748),W(2210,R[0],R[2]-4748);
            Face(Slate,P,Q,W,U,V::UpVector);
            Face(Masonry,P,U,U-Drop,P-Drop,-V::ForwardVector);
            Face(Concrete,Q,W,W-Lip,Q-Lip,V::ForwardVector);
            if(I==1)Face(Concrete,P,Q,Q-Lip,P-Lip,-V::RightVector);
            if(I==7)Face(Concrete,U,W,W-Lip,U-Lip,V::RightVector);
            else Protect(P,U);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_WELLE roofs=6 ribs=30 bridge=117"));
    }
    // Hirschengraben. Landmark positions are in the terrain frame, centimetres.
    void StationAssets()
    {
        // Build collision in both worlds. Headless servers do not need to load the art.
        const bool Visual=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto* LampMesh=Visual?LoadObject<UStaticMesh>(nullptr,TEXT("/Game/CitySampleBuildings/Building/SF/B/Kit_Prop_SFB/Mesh/SM_BLDG_Prop_Lamp_SFB_A01.SM_BLDG_Prop_Lamp_SFB_A01"),nullptr,LOAD_NoWarn):nullptr;
        auto* ClockMesh=Visual?LoadObject<UStaticMesh>(nullptr,TEXT("/Game/CitySampleBuildings/Building/CH/C/Kit_Prop_CHC/Mesh/SM_BLDG_Prop_Clock_Walll_A03_N1.SM_BLDG_Prop_Clock_Walll_A03_N1"),nullptr,LOAD_NoWarn):nullptr;
        // Share repeated furniture within a 64 m area. Only instance materials with
        // cooked instancing support. Keep the remaining models as individual components.
        using FFitoutKey=TPair<UStaticMesh*,FIntPoint>;
        TMap<FFitoutKey,TArray<FTransform>> Fitout;
        auto Install=[&](UStaticMesh* Model,V Position,double Yaw,double Scale){
            if(!Model)return;
            const FIntPoint Area(FMath::FloorToInt(Position.X/6400.),FMath::FloorToInt(Position.Y/6400.));
            Fitout.FindOrAdd(FFitoutKey(Model,Area)).Emplace(FRotator(0,Yaw,0),Position-Host->GetActorLocation(),V(Scale));
        };
        auto Individual=[&](UStaticMesh* Model,const FTransform& Relative){
            auto* Item=NewObject<UStaticMeshComponent>(Host);
            Host->AddInstanceComponent(Item);
            Item->SetupAttachment(Host->GetRootComponent());
            Item->SetStaticMesh(Model);
            Item->SetRelativeTransform(Relative);
            Item->SetCanEverAffectNavigation(false);
            Item->SetGenerateOverlapEvents(false); Item->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Item->SetCullDistance(16500.f);Item->RegisterComponent();
        };
        // The SFB mast pivot is at its foot, its curved bracket points down local +X.
        Frame(V(-105700,-3800,0),V(-108472,6845,0));
        const double Levels[2][4]={{4115,4042,3941,3892},{4134,4045,3943,3873}};
        for(int K=0;K<2;++K){
            const double S=K?1.:-1.;
            for(int J=0;J<4;++J){
                const double A=510.+J*3000.,Z=Levels[K][J]-9.;
            const double CrossLamp=(K==1 && J==0)?700.:S*767.;
                Install(LampMesh,At(V(A,CrossLamp,Z)),S>0?14.596:-165.404,.92);
                if(!Visual || LampMesh)Block(A,CrossLamp,Z+157,12,12,170);
            }
        }
        Frame(V(-115764,-21138,4748),V(-114800,-21406,4748));
        if(ClockMesh){
            Box(Lead,349,371,1544,1558,310,420);
            Install(ClockMesh,At(V(360,1560,318)),Out.Rotation().Yaw,.70);
            Install(ClockMesh,At(V(360,1542,318)),(-Out).Rotation().Yaw,.70);
        }
        auto Prop=[Visual](const TCHAR* Asset)->UStaticMesh*{return Visual?LoadObject<UStaticMesh>(nullptr,Asset,nullptr,LOAD_NoWarn):nullptr;};
        if(Visual){
            auto* Sconce=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_A01_N1.SM_BLDG_Prop_Lamp_Wall_A01_N1"));
            Install(Sconce,V(-82426.8,5827.3,4262.1),76.2,.55);
            Install(Sconce,V(-82326.7,6234.1,4256.8),76.2,.55);
            // Group the three surveyed beds by species, avoiding a component per stem.
            auto Bed=[&](UStaticMesh* Plant,double X,double Y,std::initializer_list<double> Levels){
                if(!Plant)return 0;
                auto* Batch=NewObject<UInstancedStaticMeshComponent>(Host);
                Host->AddInstanceComponent(Batch);
                Batch->SetupAttachment(Host->GetRootComponent());
                Batch->SetStaticMesh(Plant);
                Batch->SetCanEverAffectNavigation(false);Batch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                Batch->SetGenerateOverlapEvents(false);Batch->SetCastShadow(false);
                Batch->SetWorldPositionOffsetDisableDistance(1800); Batch->SetCullDistances(2450,3880);
                TArray<FTransform> Stems;
                int I=0;
                for(double Z:Levels){
                    const V Spot(X+43.*I,Y-10.*I,Z);
                    Stems.Emplace(FRotator(0,I*137.51+13.,0),Spot-Host->GetActorLocation(),V(.92+.045*((I*3)%5)));
                    ++I;
                }
                Batch->AddInstances(Stems,false,false,false);Batch->RegisterComponent();
                return I;
            };
            int Planted=Bed(Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_01.flower_01_01")),-92617,6149,{3985,3984.5,3983.9,3982.7,3981.4});
            Planted+=Bed(Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_01.flower_02_01")),-92067,5893,{3987.7,3989.9,3991,3990.4,3989.9});
            Planted+=Bed(Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_04.flower_04_04")),-90452,5555,{4002.3,4000.2,4001.1,4002.8,4004.5});
            UE_LOG(LogTemp,Display,TEXT("SL_KLEINE flowers=%d lamps=%d"),Planted,Sconce?2:0);
        }
        auto* TableMesh=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Table.SM_Table"));
        auto* ChairMesh=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"));
        auto* MugMesh=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"));
        auto* PlantMesh=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"));
        // A parked car is an interactive object in standalone simulation,
        // even when there is no viewport. Keep decorative loads render-only.
        auto RoadCar=[this,Visual](const TCHAR* Path)->UStaticMesh*{
            return Visual || (Host && Host->GetNetMode()==NM_Standalone)?
                SLFab::Load<UStaticMesh>(Path):nullptr;
        };
        auto* SmallCar=RoadCar(TEXT("/Game/VehicleVarietyPack/Meshes/SM_Hatchback.SM_Hatchback"));
        auto* EstateCar=RoadCar(TEXT("/Game/VehicleVarietyPack/Meshes/SM_SUV.SM_SUV"));
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        auto* Press=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"));
        // Centre models using their authored bounds. This also handles top pivots on pendant lamps.
        auto Place=[&](UStaticMesh* M,V P,double Yaw,double Scale){
            if(!M)return;
            const auto Bounds=M->GetBoundingBox();V Q=Bounds.GetCenter();Q.Z=Bounds.Min.Z;
            Install(M,At(P)-FRotator(0,Yaw,0).RotateVector(Q*Scale),Yaw,Scale);
        };
        if(Visual){
            UStaticMesh* ServiceKH[]={
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2.SM_Winebottle_2")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_3.SM_Winebottle_3")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate")),
                MugMesh,Prop(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser")),Press,PlantMesh};
            KornhausService([&](int Kind,V Foot,double Yaw,double Size){
                UStaticMesh* M=ServiceKH[Kind];
                if(!M)return;
                const V Ext=M->GetBoundingBox().GetSize();
                const double SpanKH=(Kind==3 || Kind==6)?FMath::Max(Ext.X,Ext.Y):Ext.Z;
                if(SpanKH>.01)Place(M,Foot,Yaw,Size/SpanKH);
            });
            Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        }
        for(const auto& K:Kanten){
            const V F=V(1.,-.0859652,0).GetSafeNormal()*K.View;
            Place(ClockMesh,V(K.X,K.W-.0859652*K.X,K.H+272.)-F*17.,(-Axis(F)).Rotation().Yaw,.64);
        }
        UStaticMesh* Decor[]={
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Booth.SM_Booth")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_CeilingLamp.SM_CeilingLamp")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Chalkboard.SM_Chalkboard")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_WallShelves.SM_WallShelves")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_WallPainting_1.SM_WallPainting_1")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_WallPainting_2.SM_WallPainting_2")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_UtilityCart.SM_UtilityCart")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser")),
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_B02_N1.SM_BLDG_Prop_Lamp_Wall_B02_N1")),
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_RA_Awning_C01_N1.SM_BLDG_Prop_RA_Awning_C01_N1")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Console_Exec_01.SM_Table_Console_Exec_01")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_OfficeChair_Guest_Exec_01.SM_OfficeChair_Guest_Exec_01")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Ottoman_Exec_01.SM_Ottoman_Exec_01")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Coffee_Exec_03.SM_Table_Coffee_Exec_03"))
        };
        int Loaded=0;
        for(auto* Model:Decor)if(Model)++Loaded;
        UE_LOG(LogTemp,Display,TEXT("SL_ARCADE loaded=%d expected=15"),Loaded);
        Origin.Z-=443.;
        // Fab meshes use centred pivots at the bottom of their own imported bounding boxes.
        UStaticMesh* More[]={
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_BA_ATM_B01_N1.SM_BLDG_Prop_BA_ATM_B01_N1")),
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_StandingSignAd_A01_N1.SM_StandingSignAd_A01_N1")),
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_C01_N1.SM_BLDG_Prop_Lamp_Wall_C01_N1")),
            Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Plaquette_A01_N1.SM_BLDG_Prop_Plaquette_A01_N1")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Shelf_Wall_Exec_01.SM_Shelf_Wall_Exec_01")),
            Prop(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Side_Exec_01.SM_Table_Side_Exec_01")),
            Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_03.flower_02_03")),
            Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_01.flower_04_01")),
            Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_02.flower_01_02")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_VenetianBlind02.SM_VenetianBlind02")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2.SM_Winebottle_2")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_3.SM_Winebottle_3")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Plate2.SM_Plate2")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Shaker_Salt.SM_Shaker_Salt")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Shaker_Pepper.SM_Shaker_Pepper")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Fork.SM_Fork")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Knife.SM_Knife")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_ReservedSign.SM_ReservedSign")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_1.SM_TableNumber_1")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_2.SM_TableNumber_2")),
            Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_3.SM_TableNumber_3")),
            Prop(TEXT("/Game/Table_and_Chair/Meshs/SM_Table.SM_Table")),
            Prop(TEXT("/Game/Table_and_Chair/Meshs/SM_Chair.SM_Chair"))
        };
        int Ready=0,Placed=0;
        for(auto* Model:More)if(Model)++Ready;
        auto Furnish=[&](int Index,V Point,double Turn=0.,double Scale=1.){
            if(More[Index]){Place(More[Index],Point,Along.Rotation().Yaw+Turn,Scale);++Placed;}
        };
        // Orient the concourse furniture from its minimum bounds. Keep both tactile strips clear.
        for(int Bank=0;Bank<3;++Bank){
            const double Y=Bank==0?-8000.:Bank==1?-12790.:-18300.;
            for(int J=0;J<2;++J){
                Furnish(0,V(2708,Y-139.*J,7),-90.,.94);
                if(!Visual || More[0])Block(2708,Y-139.*J,108,37,55,101);
            }
            Furnish(1,V(2708,Y-358,7),-90.,.67);
            if(!Visual || More[1]){
                Block(2706.6,Y-313.85,87.3,55,5.3,80.3);
                Block(2751.9,Y-359.91,87.3,5.3,55,80.3);
            }
            Box(SbbBlue,2672,2745,Y-425,Y+96,224,251);
            Box(Honey,2740,2744,Y-425,Y+96,219,224);
            for(double D:{-428.,95.})Box(Lead,2671,2744,Y+D-3,Y+D+3,7,252);
        }
        for(int I=0;I<6;++I){
            const auto& Well=SLRegion::PerronCuts[I];
            const double Z=Well.Elevation-3647.+3.5;
            const double X=1410.,Y=Well.Upper+(Well.Upper-Well.Lower)*410./730.;
            Rod(Lead,V(X-9,Y+9,Z+295),V(X-9,Y+9,Z+410),3.,7);
            Place(ClockMesh,V(X,Y,Z+253),Along.Rotation().Yaw-43.,.72);
            Place(ClockMesh,V(X-19,Y+19,Z+253),Along.Rotation().Yaw+137.,.72);
        }
        for(double X:{1620.,4550.}){
            Furnish(0,V(X,-1145,450),180.);
            if(!Visual || More[0])Block(X,-1145,540,45,30,92);
            Furnish(2,V(X,-1124,681),180.);
        }
        for(double X:{2441.,3386.}){
            // Keep the metal mounting. The supplier's printed face refers to another city.
            Furnish(3,V(X,-5973,1014));
            Box(SbbBlue,X-26,X+26,-5974.8,-5971.2,1013,1050);
            Letter(TEXT("Bern"),V(X,-5970.8,1031.5),12.,FColor::White);
            Furnish(4,V(X,-5961,881));
        }
        for(double X:{1580.,4640.}){
            Furnish(9,V(X,-5972,952),0.,.77);
            Furnish(5,V(X,-5820,881));
            if(!Visual || More[5])Block(X,-5820,911,30,30,31);
            Place(Decor[12],V(X+126,-5820,881),Along.Rotation().Yaw+37.,1.);
            Block(X+126,-5820,922,37,37,41);
        }
        for(int I=0;I<4;++I){
            const double X=4218.+I*394.;
            Furnish(22,V(X,191,841),0.,.90);
            for(double D:{-1.,1.})Furnish(23,V(X+D*109,194,841),D*90.,.92);
            for(int K=0;K<3;++K)Furnish(10+(K+I)%3,V(X+K*16-16,194,911.2),K*17.);
            Place(PlantMesh,V(X-175,241,841),Along.Rotation().Yaw,.71);
        }
        auto* CafeAd=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_StandingSignAd_B01_N1.SM_StandingSignAd_B01_N1"));
        for(double X:{1040.,1910.}){
            UStaticMesh* Ad=X==1910. && CafeAd?CafeAd:More[1];
            if(Visual)Place(Ad,V(X,422,452.2),Along.Rotation().Yaw,.69);
            if(!Visual || Ad){
                Block(X-45.47,420.54,535,5.5,56.65,82.8);
                Block(X+1.97,467.25,535,56.65,5.5,82.8);
            }
        }
        // The two legacy traffic props pulled a broken virtual texture master into
        // the Metal cook before the component material override could run. Reuse
        // the station batches so paint, reflective bands and caps need no new shader.
        if(Visual)for(int I=0;I<3;++I){
            const V Foot(239.+I*67.,759,455.6);
            const double Turn=I*17.*PI/180.;
            auto TrafficSection=[&](bool CapTop,int Finish,double Lo,double Hi,double R0,double R1,int Sides){
                for(int J=0;J<Sides;++J){
                    const double A=Turn+2.*PI*J/Sides,B=Turn+2.*PI*(J+1)/Sides;
                    const V U(FMath::Cos(A),FMath::Sin(A),0),W(FMath::Cos(B),FMath::Sin(B),0);
                    const V Low=Foot+V(0,0,Lo),High=Foot+V(0,0,Hi);
                    Face(Finish,Low+U*R0,Low+W*R0,High+W*R1,High+U*R1,U+W);
                    if(CapTop)Face(Finish,High+U*R1,High+W*R1,High+W*.002,High+U*.002,V::UpVector);
                }
            };
            TrafficSection(true,Graphite,0.,3.,21.,20.,4);
            TrafficSection(false,Vermilion,3.,18.,12.5,8.75,14);
            TrafficSection(false,Chalk,18.,25.,8.75,7.,14);
            TrafficSection(false,Vermilion,25.,35.,7.,4.5,14);
            TrafficSection(false,Chalk,35.,41.,4.5,3.,14);
            TrafficSection(true,Vermilion,41.,45.,3.,2.,14);
        }
        for(int I=0;I<4;++I){
            const double X=1636.+I*152.;
            Block(X,783,492,9,9,36);
            if(!Visual)continue;
            auto Collar=[&](int Finish,double Lo,double Hi,double R){
                Rod(Finish,V(X,783,455.8+Lo),V(X,783,455.8+Hi),R,16);
            };
            Collar(Graphite,0.,3.5,9.);
            Collar(PowderSteel,3.5,58.,6.2);
            Collar(Chalk,58.,61.5,6.25);
            Collar(Vermilion,61.5,65.,6.25);
            Collar(PowderSteel,65.,69.,6.2);
            Collar(Zinc,69.,71.8,6.6);
        }
        for(int I=0;I<3;++I)Place(MugMesh,V(2739+I*36,-2289,118),Along.Rotation().Yaw,.98);
        Furnish(13,V(2973,-2289,118));
        for(int J=0;J<2;++J){
            const double U=J?3000.:2746.;
            Place(Decor[2],V(U,-2372,7),Along.Rotation().Yaw+180.,.74);
            for(double X:{U-36.,U+36.}){
                Rod(Lead,V(X,-2388,7),V(X,-2372,82),2.5,7);
                Rod(Lead,V(X,-2355,7),V(X,-2372,82),2.5,7);
            }
            Block(U,-2372,77,42,18,70);
        }
        const V Datum=Origin,East=Along,South=Out;
        for(int K=0;K<7;++K){
            const double S=K<4?1.:-1.,Y=-1750.-1180.*(K%4);
            Origin=Datum+East*(K<4?1450.:4860.)+South*Y;Along=-S*South;Out=S*East;
            const double Yaw=Along.Rotation().Yaw;
            for(double X:{-316.,316.}){
                Place(Decor[1],V(X,170,219),Yaw,1.);
                if(K==2){
                    for(int N=0;N<6;++N){
                        const double U=(X<0.?-1.:1.)*(208.+N*48.);
                        if(N==3)continue;
                        Rod(Oxblood,V(U,337,113),V(U,337,132),14.,14);
                        Furnish(6+N%3,V(U,337,125),N*71.,1.14);
                    }
                }
                if(K==3){
                    Furnish(13,V(X+9,172,86.5));
                    Furnish(14,V(X-17,176,86.5));Furnish(15,V(X-26,176,86.5));
                    Furnish(16,V(X-5,142,86.5));Furnish(17,V(X+42,142,86.5));
                    Furnish(X<0?18:19+K%3,V(X+42,175,86.5),-16.);
                    Furnish(10+K%3,V(X-38,157,86.5));
                }
                if(K==4){
                    Place(Decor[11],V(X,306,7),Yaw,1.);
                    Place(Decor[12],V(X,239,7),Yaw,1.);
                    Place(Decor[5],V(X,22,134),Yaw,1.45);
                    Place(Decor[13],V(X,92,7),Yaw,.92);
                    if(Decor[11])Place(Press,V(X,298,7.+Decor[11]->GetBoundingBox().GetSize().Z),Yaw-12.,.82);
                    Block(X,288,56,94,96,48);
                }else if(K==3){
                    Place(Decor[0],V(X,61,7),Yaw,1.);
                    Place(TableMesh,V(X,151,7),Yaw,1.);
                    if(Visual && !TableMesh){
                        Box(Oak,X-61,X+61,113,189,83,86.4);
                        Rod(Forged,V(X,151,7),V(X,151,83),5.);
                    }
                    Place(MugMesh,V(X-38,136,86.5),Yaw,.94);
                    Place(Decor[7],V(X+21,136,86.4),Yaw,1.);
                    Place(Decor[8],V(X-5,171,86.5),Yaw,1.);
                    Place(ChairMesh,V(X+27,228,7),Yaw+180.,1.);
                    Place(Decor[X<0?4:5],V(X,24,169),Yaw,1.15);
                    Block(X,142,62,68,109,56);
                }
                Place(Decor[9],V(X,414,314),Yaw,.79);
            }
            if(K==4){Place(Decor[14],V(0,92,7),Yaw,.86);Block(0,90,33,62,45,26);}
            else if(K==3){
                Place(Decor[3],V(0,36,117),Yaw,1.);
                Place(Decor[6],V(462,228,7),Yaw,1.);
                Place(Decor[2],V(-474,390,8),Yaw,.85);
                Place(PlantMesh,V(458,332,7),Yaw,.54);
                Block(455,291,51,42,84,44);
            }
        }
        Origin=Datum;Along=East;Out=South;
        for(int J=0;J<3;++J)Furnish(19+J,V(2770.+J*57,-2250,118),180.);
        UE_LOG(LogTemp,Display,TEXT("SL_STATION_INTERIORS loaded=%d expected=%d instances=%d"),Ready,int(UE_ARRAY_COUNT(More)),Placed);
        Origin.Z+=443.;
        for(int J=0;J<3;++J)for(double Side:{-1.,1.}){
            const double Y=443.+65.*J;
            Place(MugMesh,V(Span*.5+1240.+530.*J+24.*Side,Y+9.*Side,110.+.01*Y),Along.Rotation().Yaw+Side*(43.+27.*J),.98);
        }
        for(double X:{4266.,4734.,5232.})Place(Decor[10],V(X,109,219),Along.Rotation().Yaw,1.08);
        for(double X:{3882.,4420.,4952.,5484.}){
            const double H=11.9;
            Place(PlantMesh,V(X,690,H),Along.Rotation().Yaw,.72);
            if(!Visual || PlantMesh)Block(X,690,H+42,26,26,43);
        }
        auto* Vendor=Prop(TEXT("/Game/MC_Sample/Demo/Objects/VendingMachine/SM_Vend.SM_Vend"));
        auto* Blind=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_VenetianBlind01.SM_VenetianBlind01"));
        if(ClockMesh)Install(ClockMesh,At(V(2471,-7342,242)),(-Out).Rotation().Yaw,.88);
        for(double X:{3880.,4110.}){
            Place(Vendor,V(X,-5940,-436),Along.Rotation().Yaw,1.);
            if(!Visual || Vendor)Block(X,-5940,-336,57,38,99);
        }
        for(double X:{988.,4750.})Install(Blind,At(V(X,32,298)),Along.Rotation().Yaw,.91);
        UE_LOG(LogTemp,Display,TEXT("SL_RETAIL vend=%d press=%d blinds=%d"),int(Vendor!=nullptr),int(Press!=nullptr),int(Blind!=nullptr));
        // The cafe is removable set dressing along the south end of the east frontage.
        Frame(V(-90963,-12539,4090),V(-92784,-20000,4090));
        if(auto* GlobeEntry=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_A01_N1.SM_BLDG_Prop_Lamp_Wall_A01_N1")))
            for(double Side:{-194.,194.})Install(GlobeEntry,At(V(Span*.5+Side,118,360)),Along.Rotation().Yaw,.62);
        const double LevelsCafe[]={109.,110.,108.,104.};
        for(int J=0;J<4;++J){
            const double A=425.+J*300.,Z=LevelsCafe[J];
            const V P(A,272,Z);
            if(!Visual || TableMesh){
                Install(TableMesh,At(P),Along.Rotation().Yaw,1.);
                if(J%2)Install(Press,At(P+V(-31,-2,79.6)),Along.Rotation().Yaw+13.,.93);
                Block(A,272,Z+40,58,36,40);
                for(double S:{-1.,1.}){
                    Place(ChairMesh,P+V(S*10,S*71,0),Along.Rotation().Yaw+(S>0.?180.:0.)+((J*5)%9-4),1.);
                    if((S<0 || J%2==0) && MugMesh)Install(MugMesh,At(P+V(-23*S,15*S,79.4)),J*39.+S*65.,1.);
                }
            }
        }
        Install(PlantMesh,At(V(260,264,109)),46.,.74);Install(PlantMesh,At(V(1480,264,102)),151.,.81);
        Frame(V(-71139,-9661,4238),V(-70218,-9648,4238));
        Box(DeepGlass,-363,-53,-31,-20,-16,293);
        for(double X:{-356.,-221.,-196.,-59.})Box(Lead,X-4,X+4,-21,-11,-15,293);
        Box(Lead,-390,-34,-36,162,295,342);
        Box(Canvas,-385,-39,161,165,300,337);
        Letter(TEXT("THE BRISTOL"),V(-212,168,318),26,FColor(33,36,39));
        for(double X:{-353.,-71.})Rod(Lead,V(X,-36,451),V(X,147,342),2.,6);
        Box(Cap,0,Span,-2,53,369,433);
        for(int K=0;K<23;++K)Box(Chalk,11+K*40,30+K*40,4,41,352,370);
        for(double X:{307.,614.}){
            Rod(Cap,V(X,29,-21),V(X,29,345),21,12);
            for(double H:{-20.,336.})Box(Stone,X-27,X+27,1,57,H,H+34);
        }
        for(double X:{-212.,155.,460.,765.,1112.,1410.}){
            const double Y=X<0.||X>Span?-29.:5.;
            for(int J=0;J<3;++J)Sash(X,Y,480.+J*390.,146,250,int32((X+300.)/73.)+J,false);
            if(Y<0.)continue;
            Box(DeepGlass,X-129,X+129,3,7,-21,338);
            for(double S:{-123.,0.,123.})Box(Lead,X+S-3,X+S+3,6,13,-21,340);
            Box(Lead,X-130,X+130,7,15,260,268);
            for(int K=-5;K<=5;++K)Rod(Lead,V(X+16*K,47,427),V(X+16*K,47,557),1.7,5);
            Rod(Lead,V(X-84,47,557),V(X+84,47,557),3.,7);
            // Shallow undulating wrought-iron balconies, repeated on the three central window axes.
            auto Bulge=[X](double J,double Z){
                const double F=J/16.;
                return V(X-101.+202.*F,41.-9.*FMath::Cos(4.*PI*F)+6.*FMath::Cos(2.*PI*F),Z);
            };
            for(int J=0;J<16;++J){
                const V A=Bulge(J,859),B=Bulge(J+1,859),H(0,0,106),Drop(0,0,14);
                Face(Cap,A,B,B-Drop,A-Drop,V::RightVector);
                Face(Chalk,A,B,V(B.X,1,859),V(A.X,1,859),V::UpVector);
                Face(Cap,A-Drop,B-Drop,V(B.X,1,845),V(A.X,1,845),-V::UpVector);
                Rod(Forged,A+H,B+H,2.8,6);
                Rod(Forged,A,A+H,1.45,5);
                if(J==15)Rod(Forged,B,B+H,1.45,5);
            }
            for(double S:{-1.,1.}){
                Rod(Cap,V(X+63*S,8,784),V(X+63*S,38,844),11.,9);
                Rod(Forged,V(X+101*S,37,965),V(X+101*S,8,965),2.8,6);
            }
            Box(Terracotta,X-83,X+83,20,54,501,539);
            for(int J=-3;J<=3;++J){
                const double U=X+21.*J;
                Place(More[J%2?6:7],V(U,38,533),U*17.,.79);
            }
            Box(Lead,X-78,X+78,-260,-93,1795,2007);
            Sash(X,-90,1848,102,126,1,false);
        }
        Box(Slate,260,1140,94,302,-29,0);
        for(double X:{414.,700.,986.}){
            const double Turn=Along.Rotation().Yaw+90.;
            if(!Visual || TableMesh)Block(X,201,40,99,58,41);
            if(!TableMesh)continue;
            Place(TableMesh,V(X,201,0),Turn,1.);
            for(double S:{-1.,1.})Place(ChairMesh,V(X+S*74,201,0),Turn+(S<0?180.:0.),1.);
            Place(MugMesh,V(X+13,216,79.5),Turn,.94);
            if(X==700.)Place(Press,V(X-23,187,79.6),Turn,.71);
        }
        for(double X:{557.,843.}){
            Rod(Lead,V(X,201,0),V(X,201,269),3.,6);Block(X,201,126,4,4,129);
            for(int K=0;K<10;++K){
                auto Rim=[&](int N,double R,double H){return V(X+R*FMath::Cos(N*PI/5.),201.+R*FMath::Sin(N*PI/5.),H);};
                const V A=Rim(K,129,225),B=Rim(K+1,129,225),Peak=Rim(K+1,4,269),D=Rim(K,4,269);
                Face(Canvas,A,B,Peak,D,V::UpVector);Face(Chalk,D,Peak,B,A,-V::UpVector);
                Face(Canvas,A,B,B-V(0,0,9),A-V(0,0,9),A-V(X,201,225));
                Rod(Lead,A,D,1.,5);
            }
        }
        // Terrasse on the east side. Leave the 2.6 m pedestrian strip against the shops clear.
        Frame(V(-60270,-12612,4217),V(-60137,-11083,4217));
        for(int K=0;K<4;++K){
            const double X=260.+330.*K,Turn=Along.Rotation().Yaw;
            Place(TableMesh,V(X,419,0),Turn,1.);
            if(Visual && !TableMesh){
                Box(Oak,X-61,X+61,381,457,76,79.4);
                Rod(Forged,V(X,419,0),V(X,419,76),5.);
            }
            Place(ChairMesh,V(X-12,345,0),Turn+4.,1.); Place(ChairMesh,V(X+12,493,0),Turn+176.,1.);
            Place(MugMesh,V(X+22,434,79.5),Turn+30*K,.94);
            if(K%2)Place(Press,V(X-22,409,79.6),Turn-7.,.71);
        }
        for(double X:{150.,1360.})Place(PlantMesh,V(X,536,0),0.,.72);
        for(double X:{425.,1085.}){
            Rod(Lead,V(X,419,0),V(X,419,290),3.,9);
            for(int K=0;K<10;++K){
                auto Rim=[&](int N,double R,double H){return V(X+R*FMath::Cos(N*PI/5.),419.+R*FMath::Sin(N*PI/5.),H);};
                const V A=Rim(K,245,224),B=Rim(K+1,245,224),Peak=Rim(K+1,5,290),D=Rim(K,5,290);
                Face(Canvas,A,B,Peak,D,V::UpVector); Face(Chalk,D,Peak,B,A,-V::UpVector);
                Face(Canvas,A,B,B-V(0,0,14),A-V(0,0,14),A-V(X,419,224));
                Rod(Lead,A,D,1.35,6);
            }
        }
        // Pair of entrance posts at the top of the university stairs. Keep 2.86 m open.
        Frame(V(-116810,-37400,5833),V(-115600,-37400,5833));
        auto* UniPost=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_Fence_Post_A01_N1.SM_Fence_Post_A01_N1"));
        for(double Side:{-151.,151.}) {
            if(UniPost)Place(UniPost,V(748.,Side,287.5),0.,.70);
            else Rod(Zinc,V(748.,Side,287.),V(748.,Side,387.),5.5,12);
        }
        // Historic wall lamps on selected Kramgasse piers without a cantilever sign.
        auto* Globe=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_A02_N1.SM_BLDG_Prop_Lamp_Wall_A02_N1"));
        auto* Hex=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_C02_N1.SM_BLDG_Prop_Lamp_Wall_C02_N1"));
        for(const auto& Row:KramRows){
            if(Row.X>=4184. && Row.X<15660. && Row.Bays<3)continue;
            if(Row.Bays<2 || (Row.Style!=12 && Row.Style!=13 && Row.Style!=5 && Row.Style!=10 && Row.Style!=7))continue;
            Frame(V(Row.X,Row.Y,Row.Z),V(Row.U,Row.W,Row.Z));
            const bool Round=Row.Style==12 || Row.Style==7;
            const double U=Span/Row.Bays;
            Place(Round?Globe:Hex,V(U,Round?248.:241.,245),Along.Rotation().Yaw,.75);
            if(Round?Globe:Hex)Glow(V(U,270,262),740.f,275.f,2790.f,1900.f);
        }
        Frame(V(-105700,-3800,0),V(-108472,6845,0));
        {
            const V TablePoint(9260,330,3890),RowAxis=Along,RowSide=Out,TableWorld=At(TablePoint);
            Rod(Vermilion,TablePoint+V(0,0,72),TablePoint+V(0,0,75),40,24);
            Rod(Vermilion,TablePoint,TablePoint+V(0,0,73),3.2);
            Place(MugMesh,TablePoint+V(-19,6,75.1),14.,1.);
            Place(Press,TablePoint+V(12,-4,75.1),32.,.65);
            Block(TablePoint.X,TablePoint.Y,TablePoint.Z+37,36,36,38);
            for(double T:{.23,2.19,4.36}){
                Along=RowAxis*FMath::Cos(T)+RowSide*FMath::Sin(T); Out=V(-Along.Y,Along.X,0); Origin=TableWorld;
                const double Slope=-.032*FMath::Cos(T);
                Rod(Vermilion,V(0,0,17),V(31,0,31*Slope-1),1.9);
                for(double S:{-18.,18.}){
                    Rod(Vermilion,V(46,S,46*Slope-1),V(53,S,44),1.2);
                    Rod(Vermilion,V(91,S,91*Slope-1),V(87,S,44),1.2);
                    Rod(Vermilion,V(87,S,44),V(95,S,81),1.2);
                }
                for(int K=0;K<5;++K)Box(Vermilion,49+K*8,56+K*8,-20,20,43,45);
                for(int K=0;K<3;++K)Box(Vermilion,90+K*1.5,92+K*1.5,-20,20,61+K*7,67+K*7);
                Block(69,0,32,21,19,34);
            }
        }
        auto* EntryLight=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_BLDG_Prop_Lamp_Wall_B01_N1.SM_BLDG_Prop_Lamp_Wall_B01_N1"));
        auto* FlowersLow=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_04.flower_01_04"));
        auto* FlowersHigh=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_04_03.flower_04_03"));
        // Fit existing Fab pieces to the same frames as the shelves and planters.
        // Bounding cylinders keep the rotated pieces inside the footprint of their support.
        if(Visual){
            auto Accent=[&](UStaticMesh* Model,V P,double Turn,double Diameter,double MaxH){
                if(!Model)return;
                const V Size=Model->GetBoundingBox().GetSize();
                if(Size.Size2D()<.01 || Size.Z<.01)return;
                const double Scale=FMath::Min(Diameter/Size.Size2D(),MaxH/Size.Z);
                Place(Model,P,Along.Rotation().Yaw+Turn,Scale);
            };
            for(const auto& Row:KramRows){
                if(!HasWindowBox(int32(Row.X)) && Row.X!=-4300.)continue;
                Frame(V(Row.X,Row.Y,Row.Z),V(Row.U,Row.W,Row.Z));
                if(Row.X==-4300.){
                    const double Z=Grade(281,354);
                    for(int K=0;K<6;++K){
                        const double X=264.+(K%3)*17.,Y=K<3?341.:365.;
                        Accent(K%3==1?FlowersHigh:FlowersLow,V(X,Y,Z+49),K*137.,23.,K%2?32.:43.);
                    }
                    for(double X:{141.,421.}){
                        const V Tabletop(X,354,Grade(X,354)+75.1);
                        Accent(MugMesh,Tabletop+V(-17,6,0),X+23.,17.,11.);
                        Accent(X<200.?Press:More[18],Tabletop+V(17,-5,0),-18.,26.,19.);
                    }
                }else{
                    const auto Window=DressWindow(Row.Style,Row.Eave-Row.Z);
                    const double Offset=FMath::Min(22.,Window.Step*.088);
                    for(double S:{-1.,1.}){
                        const bool Tall=(S<0.)!=(Row.Style%2==0);
                        Accent(Tall?FlowersHigh:FlowersLow,V(Window.Mid+S*Offset,253,Window.SillHeight+13.),
                               43.*S+Row.Style*71.,FMath::Min(29.,Offset*1.5),Tall?41.:31.);
                    }
                }
            }
            Frame(V(-115764,-21138,4748),V(-114800,-21406,4748));
            const V Landing=Origin,LongAxis=Along,AcrossAxis=Out;
            KioskWalls([&](V A,V B,const TCHAR*){
                Frame(Landing+A.X*LongAxis+A.Y*AcrossAxis,Landing+B.X*LongAxis+B.Y*AcrossAxis);
                Accent(Decor[8],V(Span*.5+48.,21.,101.15),4.,19.,23.);
                Accent(Span>450.?Press:MugMesh,V(Span*.5-48.,21.,101.15),-8.,Span>450.?24.:18.,12.);
            });
        }
        Frame(V(-157367,56921,0),V(-156964,57108,0));
        for(double X:{117.,342.,2017.,2242.})Install(EntryLight,At(V(X,12,2652)),Along.Rotation().Yaw,.77);
        Frame(V(-22250,144750,402),V(-21350,144990,402));
        for(int J=1;J<10;J+=2)Place(FlowersHigh,V(Span*J/10.+17,28,74),J*37.,.63);
        // Dress the two garden restaurants with the existing Fab crockery. Pivots vary by kit.
        Frame(V(66123,-48593,0),V(67167,-46738,0));
        for(int J=0;J<6;++J){
            const double X=177.+354.66*J;
            if(J%2==0)for(double D:{-32.,29.})Place(FlowersLow,V(X+D,290,6875),J*37.+D,1.15);
            Furnish(13,V(X-19,173,6885.25),J*17.,.88);
            Furnish(16,V(X-20,152,6885.3),88.,.85);
            if(J%2==0)Furnish(18,V(X,200,6885.2),-5.);
            else Furnish(19+J%3,V(X,200,6885.2),8.);
            Place(MugMesh,V(X+22,163,6885.3),J*29.,.94);
        }
        Frame(V::ZeroVector,V::ForwardVector);
        for(const V Seat:{V(-22150,144330,404.4),V(-21750,144500,403.4),V(-21400,144660,404.1)}){
            Place(MugMesh,Seat+V(-15,8,74.2),47.,.9);
            Place(Press,Seat+V(14,-4,74.2),19.,.64);
        }
        Frame(V(-16525,11858,0),V(-13501,11456,0));
        for(int J=0;J<12;++J){
            const double X=J<8?286.+J*410.:J<10?345.+(J-8)*449.:2310.+(J-10)*418.;
            const double Y=J<8?1135.:366.,Turn=Along.Rotation().Yaw;
            if(Visual && !TableMesh){
                Box(Oak,X-61,X+61,Y-37,Y+37,244,247.2);
                Rod(Forged,V(X,Y,167),V(X,Y,245),5.);
            }else Place(TableMesh,V(X,Y,167.8),Turn,1.);
            Block(X,Y,207,61,38,40);
            for(double S:{-1.,1.})Place(ChairMesh,V(X+S*8,Y+S*73,167.8),Turn+(S>0.?180.:0.)+J%5-2.,1.);
            if(J%2)Place(MugMesh,V(X+27,Y-12,247.2),Turn+J*37.,.95);
            if(J%3)Furnish(13,V(X-19,Y+11,247.2),0.,.92);
        }
        EnamelNumber(TEXT("7"),V(-82541.3,5362.1,4224),76.2);
        if(Visual){
            Frame(V::ZeroVector,V::ForwardVector);
            UStaticMesh* Bed[]={
                Prop(TEXT("/Game/RockEnv_Pack/Meshes/Rocks/SM_Rock_16.SM_Rock_16")),
                Prop(TEXT("/Game/RockEnv_Pack/Meshes/Rocks/SM_Rock_28.SM_Rock_28")),
                Prop(TEXT("/Game/RockEnv_Pack/Meshes/Small_Rocks/SM_Small_Rock_4.SM_Small_Rock_4")),
                Prop(TEXT("/Game/RockEnv_Pack/Meshes/Small_Rocks/SM_Small_Rock_6.SM_Small_Rock_6"))};
            const struct {int Id;V P;double Angle,Scale;} Gravel[]={
                {0,{-9810,11796,-98},62,.66},{1,{-9720,11764,-98},39,.72},{0,{-9644,11725,-98},97,.61},{1,{-9550,11745,-100},66,.58},
                {1,{-8430,11468,-103},112,.71},{0,{-8340,11425,-102},49,.75},{1,{-8266,11459,-103},151,.52},{1,{-8190,11380,-100},88,.68},
                {1,{12440,8466,-86},72,.68},{0,{12521,8445,-87},49,.63},{0,{12613,8429,-85},101,.72},
                {2,{15780,13110,-205},12,.95},{3,{15801,13116,-205},118,1.06},{3,{15829,13113,-205},39,.85},{2,{15814,13094,-205},199,1.12},
                {3,{16476,13449,-214},91,1.03},{2,{16495,13462,-213},223,.93},{2,{16520,13460,-214},55,1.16},{2,{16490,13502,-212},21,1.03},
                {2,{18187,13712,-209},152,1.08},{3,{18159,13716,-209},24,.91},{2,{18172,13695,-209},78,1.09},{3,{18149,13678,-209},262,.84}};
            for(const auto& G:Gravel)Place(Bed[G.Id],G.P,G.Angle,G.Scale);
        }
        {
            auto* Lilac=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"));
            auto* Groundcover=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_19_05.flower_19_05"));
            Frame(V(-59188,-29620,0),V(-58828,-30553,0));
            for(double A:{0.,425.}){
                const double Z=A>0.?4062.:4069.5;
                Box(Zinc,A-83,A+83,-31,31,Z-5,Z+46);
                Box(Myrtle,A-86,A+86,-34,34,Z+43,Z+49);
                Box(Recess,A-83,A+83,-31,31,Z+49,Z+49.7);
                Block(A,0,Z+23,85,33,27);
                if(Visual)for(int J=0;J<4;++J){
                    Place(Lilac,V(A-60.+40*J,-7,Z+47),J*81.+A,1.06);
                    Place(Groundcover,V(A-57.+39*J,16,Z+47),J*119.+A,1.35);
                }
            }
            for(double A:{171.,253.}){
                Box(Vermilion,A-26,A+26,166,218,4062,4110);
                Block(A,192,4086,26,26,24);
            }
            Box(Thyme,161,263,247,318,4136,4142);
            Rod(Forged,V(212,282,4062),V(212,282,4136),5.);
            Block(212,282,4102,51,36,40);
        }
        Frame(V(53900,69900,5300),V(53360,70900,5300));
        for(double U:{-245.,245.}){
            Place(More[6],V(U,585,41),U,.97);
            for(int J=0;J<10;++J){
                const double A=UE_DOUBLE_PI*J/5.;
                Place(FlowersLow,V(U+43*FMath::Cos(A),585+43*FMath::Sin(A),41),U+137*J,1.17);
            }
        }
        {
            Frame(V(60879,-12444,2150),V(59744,-12751,2150));
            const double Yaw=Along.Rotation().Yaw;
            // Match numbered place settings to the measured top surface, even with a replacement table.
            UStaticMesh* Cards[]={More[19],More[20],More[21],
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_4.SM_TableNumber_4")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_5.SM_TableNumber_5")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_6.SM_TableNumber_6")),
                Prop(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_7.SM_TableNumber_7"))};
            for(int J=0;J<7;++J){
                const V P(1105,-1450.-410.*J,38);
                Place(TableMesh,P,Yaw,1.);
                for(double S:{-1.,1.})Place(ChairMesh,P+V(10*S,71*S,0),Yaw+(S>0.?180.:0.)+J-3.,1.);
                if(TableMesh){
                    const double H=TableMesh->GetBoundingBox().GetSize().Z;
                    Place(Cards[J],P+V(39,0,H),Yaw+90.,1.);
                    if(J%2)Place(MugMesh,P+V(19,-12,H),J*71.,.96);
                }
                if(!Visual || TableMesh)Block(P.X,P.Y,79,60,96,43);
            }
            if(!Visual || PlantMesh)Block(810,-152,73,14,14,49);
            if(!Visual || Decor[6])Block(436,-115,66,25,43,42);
            Place(Decor[2],V(444,-215.7,105),Yaw,.70);
            Place(Decor[6],V(436,-115,24),Yaw,1.);
            Place(PlantMesh,V(810,-152,24),Yaw,.56);
            if(Decor[1]){
                const double Z=302.-Decor[1]->GetBoundingBox().GetSize().Z*.32;
                for(double X:{525.,725.})Place(Decor[1],V(X,-101,Z),Yaw,.32);
            }
        }
        {
            Frame(V(50781,66862,5230),V(51447,66989,5230));
            Place(CafeAd,V(-280,-130,-5.5),Along.Rotation().Yaw,.72);
            if(!Visual || CafeAd){
                Block(-327.45,-131.5,81,5.74,59.12,87);
                Block(-277.95,-82.8,81,59.12,5.74,87);
            }
        }
        // Temporary flower market north of the Bärenplatz fountain. Open aisle under both tent peaks.
        {
            Frame(V(-60792,-13444,4192),V(-60743,-12132,4192));
            auto* Petals=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_08_03.flower_08_03"));
            auto* Spikes=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_10_03.flower_10_03"));
            Block(0,127,35,242,38,46); Block(0,0,239,300,150,9);
            for(double X:{-292.,0.,292.})for(double Y:{-142.,142.}){
                Block(X,Y,117,4,4,129);
                if(Visual)Rod(Alloy,V(X,Y,-12),V(X,Y,240),2.45,6);
            }
            if(Visual){
                Box(SbbBlue,-300,300,-150,150,230,248);
                for(double U:{-150.,150.}){
                    const V Base(U,0,248),Peak(U,0,307);
                    const V Edge[]={V(-150,-150,0),V(150,-150,0),V(150,150,0),V(-150,150,0)};
                    for(int K=0;K<4;++K){
                        const V P=Edge[K],Q=Edge[(K+1)%4];
                        Face(SbbBlue,Base+P,Base+Q,Peak+Q*.02,Peak+P*.02,V::UpVector);
                    }
                    Box(SbbBlue,U-3,U+3,-3,3,304,307);
                    for(double S:{-1.,1.})Rod(Alloy,V(U+S*145,142,213),V(U-S*145,142,232),1.3,6);
                }
                Box(WornWood,-241,241,90,165,-12,47);Box(Oak,-242,242,89,166,47,52);
                for(int J=0;J<10;++J){
                    const double X=-207.+J*46.,Y=J%2?139.:118.;
                    Rod(Zinc,V(X,Y,52),V(X,Y,80),15,14);
                    Rod(Recess,V(X,Y,80),V(X,Y,81),13.6,14);
                    for(int K=0;K<3;++K){
                        const bool Tall=(J+K)%3==0;
                        Place(Tall?Spikes:Petals,V(X+7*(K-1),Y+(K==1?6.:-4.),74),137.*J+118.*K,Tall?.61+.03*(J%4):1.05+.1*(J%3));
                    }
                }
            }
            Frame(V(36575,-8983,0),V(36957,-8475,0));
            Block(410,81,-43,75,23,29);
            if(Visual){
                Box(WornWood,335,485,58,104,-72,-19);
                Box(Forged,334,486,57,105,-23,-18);
                Box(Recess,338,482,61,101,-18,-17);
                for(int J=0;J<8;++J)Place(J%3?Petals:Spikes,V(349+J*17,75+(J%2)*12,-23),J*137.,J%3?1.05:.57);
            }
        }
        Frame(V(-112723,-38962,0),V(-109307,-39902,0));
        for(double U:{-242.,242.})Place(Decor[9],V(U,71,6440),Along.Rotation().Yaw,.88);
        // Parkcafé Kleine Schanze. Four settings west of the measured café wall.
        int PatioIndex=0;
        for(const V Foot:{V(-83070,5762,4066.2),V(-82967,6332,4069.2),V(-82850,6671,4063.1),V(-82710,7249,4074.9)}){
            Frame(Foot,Foot+V(209,850,0));
            const double Heading=Along.Rotation().Yaw;
            if(TableMesh)Place(TableMesh,V::ZeroVector,Heading,1.);
            else {Box(Oak,-61,61,-37,37,76,79.4);Rod(Forged,V(0,0,-5),V(0,0,76),5.);}
            Block(0,0,39,58,36,40);
            for(double Side:{-1.,1.}){
                const V Seat(Side*9,Side*73,-1.);
                Place(ChairMesh,Seat,Along.Rotation().Yaw+(Side>0.?180.:0.)+PatioIndex-2.,1.);
                if(Side<0 || !(PatioIndex%2))Place(MugMesh,V(Side*32,Side*13,79.5),Heading+Side*45.,.92);
            }
            if(PatioIndex%2)Place(Press,V(28,-2,79.5),Heading-12.,.62);
            Rod(Forged,V(0,0,79),V(0,0,279),2.5);
            auto Parasol=[](int I,double R,double Z){return V(R*FMath::Cos(I*PI/8.),R*FMath::Sin(I*PI/8.),Z);};
            for(int I=0;I<16;++I){
                const V A=Parasol(I,156,220),D=Parasol(I+1,156,220),P=Parasol(I,2,277),Q=Parasol(I+1,2,277);
                const int Fabric=I%2?Canvas:Myrtle;
                Face(Fabric,A,D,Q,P,V::UpVector);Face(Fabric,P,Q,D,A,-V::UpVector);
                Face(Fabric,A,D,D-V(0,0,10),A-V(0,0,10),A-V(0,0,220));
                if(I%2==0)Rod(Forged,A,P,1.3,5);
            }
            ++PatioIndex;
        }
        auto Park=[&](UStaticMesh* Model,V P,double Pitch,double Yaw,double Lift,V Half){
            if(Visual && !Model)return;
            if(Model && SLLanes::KerbVehicle(Host,P,FRotator(Pitch,Yaw,0),0,Model))return;
            Frame(P,P+FRotator(0,Yaw,0).Vector()*100.);
            // Measured mesh extents, independent of the renderer or the current vehicle LOD.
            Block(0,0,Half.Z*.85,Half.X*.95,Half.Y*.94,Half.Z*.89);
            if(!Visual)return;
            auto* Car=NewObject<UStaticMeshComponent>(Host);Host->AddInstanceComponent(Car);
            Car->SetupAttachment(Host->GetRootComponent()); Car->SetStaticMesh(Model);
            Car->SetRelativeRotation(FRotator(Pitch,Yaw,0)); Car->SetRelativeLocation(P+V(0,0,Lift)-Host->GetActorLocation());
            Car->SetCollisionEnabled(ECollisionEnabled::NoCollision);Car->SetGenerateOverlapEvents(false);
            Car->SetCullDistance(18500.f);Car->RegisterComponent();
        };
        Park(EstateCar,V(-112052,-15550,4601),-3.53,74.624,-2.5,V(210.615,98.247,83.368));
        Park(SmallCar,V(-110225,-14186,4492),2.86,-105.376,0.,V(197.113,90.050,61.801));
        Park(SmallCar,V(-162474.2,51570.1,2453.04),-1.076,19.773,0.,V(197.113,90.050,61.801));
        Park(EstateCar,V(-162338.1,51271.5,2452.24),1.322,-160.227,-2.5,V(210.615,98.247,83.368));
        Frame(V(-29243,28967,0),V(-25249,28222,0));
        auto* DampfGround=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_05.ground_05_05"));
        if(auto* Plants=DampfGround){
            const V Pots[]={{830,303,2970.6},{1260,303,2981.1},{1745,303,2999.43},{2060,303,3004.59}};
            for(int K=0;K<4;++K){
                const V PotCentre=Pots[K];
                Place(Plants,PotCentre,41.*K,1.25+.12*(K%3));
                for(int N=0;N<3;++N){
                    const double A=K*.85+N*PI*2./3.;
                    Place(Plants,PotCentre+V(17*FMath::Cos(A),17*FMath::Sin(A),-1),A*57.2958,.77+.09*N);
                }
            }
        }
        Frame(V(-164909,120926,0),V(-166328,119057,0));
        auto* DampfGrass=Prop(TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_03_SM.lowGrass_04_03_SM"));
        if(auto* Grass=DampfGrass){
            FRandomStream Seed(80451);
            constexpr int N=UE_ARRAY_COUNT(InselRand);
            for(int I=0;I<N;++I){
                const V A=InselRand[I],B=InselRand[(I+1)%N];
                const int Patches=FMath::CeilToInt32(V::Dist2D(A,B)/67.);
                for(int K=0;K<Patches;++K){
                    const V Edge=FMath::Lerp(A,B,(K+Seed.FRandRange(.1f,.9f))/Patches);
                    const V Foot=FMath::Lerp(Edge,InselMitte,double(Seed.FRandRange(.16f,.78f)));
                    const double Yaw=Seed.FRandRange(-180.f,180.f);
                    Place(Grass,Foot-V(0,0,1.5),Yaw,Seed.FRandRange(.53f,.88f));
                }
            }
        }
        Frame(V(-166328,119057,0),V(-164909,120926,0));
        // Cable runs tucked against the back of the canopy, clear of the boarding strip.
        auto* Cables=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_Cables_3m.SM_Cables_3m"));
        for(double U:{-3610.,-3044.,-2478.,-1912.,-1346.})
            Place(Cables,V(U,46,5291),Along.Rotation().Yaw,.38);
        auto* Pipe=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_AC_Pipes_3m.SM_AC_Pipes_3m"));
        auto* Vent=Prop(TEXT("/Game/RestaurantScene/Meshes/SM_AC_Exaust.SM_AC_Exaust"));
        Place(Pipe,V(-1338,38,5318),Along.Rotation().Yaw,.65);
        Place(Vent,V(-1219,38,5241),Along.Rotation().Yaw,.65);
        // SFB lamps face across Schanzeneckstrasse from the edge of the cycle stands.
        auto UniLamp=[&](double X,double Y,double Z){
            const V Post=At(V(X,Y,Z-3));
            Install(LampMesh,Post,Out.Rotation().Yaw,.63);
            if(LampMesh || !Visual)Block(X,Y,Z+140,9,9,152);
        };
        Frame(V(-122309,-41409,0),V(-124569,-40975,0));
        UniLamp(1190,306,6175.93);
        Frame(V(-124569,-40975,0),V(-127078,-40294,0));
        UniLamp(290,305,6201.04);UniLamp(1860,294,6227.18);
        Frame(V(-115600,-36800,0),V(-112600,-36800,0));
        if(auto* Mesh=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_Fence_ChainLink_A03_N1.SM_Fence_ChainLink_A03_N1"))){
            for(int J=0;J<3;++J)Place(Mesh,V(250.+500*J,0,6196),0.,1.215);
        }else if(Visual){
            for(int J=0;J<60;++J)Rod(Forged,V(25.*J,0,6195),V(25.*J,0,6367),1.6,4);
            for(int J=0;J<4;++J)Rod(Zinc,V(0,0,6215.+41*J),V(1500,0,6215.+41*J),2.5,5);
        }
        Frame(V(-92110,-21346,0),V(-86451,-22739,0));
        if(auto* Ad=Prop(TEXT("/Game/Deko_MatrixDemo/City/Meshes/SM_StandingSignAd_A04_N1.SM_StandingSignAd_A04_N1"))){
            Place(Ad,V(9100,-4610,4026),Along.Rotation().Yaw,.81);
        }else if(Visual){
            Box(Forged,9089,9111,-4676,-4544,4024,4219);
            Box(RailBlue,9087,9113,-4670,-4550,4049,4212);
        }
        Block(9100,-4610,4123,66,71,97);
        for(const V P:{V(9940,-6052,4021),V(10347,-5870,4028)}){
            const double X=P.X,Y=P.Y,Z=P.Z;
            Block(X,Y,Z+53,30,30,54);
            if(!Visual)continue;
            Rod(Forged,P-V(0,0,4),P+V(0,0,4),28,14);
            Rod(Zinc,P,P+V(0,0,106),4,8);
            Rod(Oak,P+V(0,0,103),P+V(0,0,107),34,20);
            Place(MugMesh,P+V(8,-10,107),Along.Rotation().Yaw+16.,.86);
            Place(Press,P+V(-11,9,107),Along.Rotation().Yaw-15.,.58);
        }
        // Dampfzentrale. Reuse the existing RestaurantScene batches in the river frame.
        // The closest edge of the marked riverside trail stays outside this furniture strip.
        Frame(V(-56581,67609,0),V(-56064,64408,0));
        {
            struct FPatioRow {double X,Back,Table,Front;};
            const FPatioRow Seats[]={{350,290.05,288.42,286.85},{874,288.61,287.03,285.45},
                {1260,285.02,284.71,283.81},{1950,279.04,277.71,277.09}};
            const double Turn=Along.Rotation().Yaw;
            for(const auto& R:Seats){
                // Match the server's clearance even when a client has not yet loaded the mesh.
                Block(R.X,121,R.Table+32,47,122,34);
                const V P(R.X,155,R.Table-1.2);
                if(!TableMesh){
                    if(Visual){
                        Box(Oak,R.X-50,R.X+50,126,184,P.Z+63,P.Z+67);
                        Rod(Lead,P-V(0,0,4),P+V(0,0,65),5.,7);
                    }
                    continue;
                }
                Place(TableMesh,P,Turn,.84);
                Place(ChairMesh,V(R.X-6,95,R.Back-.9),Turn+4.,.84);
                Place(ChairMesh,V(R.X+7,215,R.Front-.9),Turn+177.,.84);
                Place(MugMesh,P+V(-19,6,79.5*.84),Turn+31.,.91);
                Place(Decor[7],P+V(18,-3,79.5*.84),Turn,.88);
            }
            const double PotGround[]={285.16,284.97,279.86,278.74};
            static_assert(UE_ARRAY_COUNT(PotGround)==UE_ARRAY_COUNT(DampfPoles));
            for(int I=0;I<4;++I){
                const V& P=DampfPoles[I];
                Block(P.X,P.Y,P.Z+158,5,5,162);
                Place(PlantMesh,V(P.X+48,252,PotGround[I]-1.),Turn+I*29.,.63);
            }
        }
        Frame(V(-58290,67334,0),V(-56581,67609,0));
        for(double X:{-80.,545.,1170.})Block(X,520,477,5,5,194);
        Block(800,251.5,357,410,53.5,71);
        Block(1365,251.5,347.5,155,53.5,60.5);
        Block(1470,400,466,5,5,177);
        for(const V& Root:RootsDZ)Block(Root.X,Root.Y,Root.Z+154,14,10,157);
        for(int I=0;I<6;++I)Place(More[10+I%3],V(1242.+45.*I,222,487),35.+I*83.,.86);
        for(double X:{1392.,1429.,1466.})Place(MugMesh,V(X,259,408),X,.94);
        for(double X:{558.,833.,1047.}){
            Place(Decor[7],V(X,252,428),14.,.94);
            Place(MugMesh,V(X+30,253,428),X,.95);
        }
        Place(Decor[8],V(729,231,428),Along.Rotation().Yaw,1.);
        Block(-1040,520,459.5,5,5,175.5);
        // Optional props loaded by the existing district warm-up. Fit the
        // objects to the tabletop footprint and compensate the imported pivot.
        auto ResidentProp=[Visual](const TCHAR* Path)->UStaticMesh*{
            if(!Visual)return nullptr;
            auto* Mesh=Cast<UStaticMesh>(FSoftObjectPath(Path).ResolveObject());
            return Mesh && Mesh->GetRenderData()?Mesh:nullptr;
        };
        UStaticMesh* const TableTags[]={ResidentProp(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_8.SM_TableNumber_8")),
                                      ResidentProp(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_9.SM_TableNumber_9")),
                                      ResidentProp(TEXT("/Game/RestaurantScene/Meshes/SM_TableNumber_10.SM_TableNumber_10"))};
        int TableIndex=0;
        for(const auto& Seat:DZGast){
            Block(Seat.X,Seat.Y,Seat.Z+34,45,86,41);
            if(!Visual)continue;
            const double Heading=Along.Rotation().Yaw;
            Place(ChairMesh,V(Seat.X,Seat.Y-60,Seat.A-.7),Heading+3.,.79);
            Place(ChairMesh,V(Seat.X,Seat.Y+60,Seat.B-.7),Heading+176.,.79);
            Place(MugMesh,V(Seat.X+17,Seat.Y-8,Seat.Z+75),Heading+27.,.89);
            Place(Decor[7],V(Seat.X-14,Seat.Y+6,Seat.Z+75),Heading,.81);
            const int Index=TableIndex++;
            auto Setting=[&](UStaticMesh* Mesh,double X,double Y,double MaxWidth,double Angle){
                if(!Mesh)return;
                const auto Size=Mesh->GetBoundingBox().GetSize();
                const double W=FMath::Max(Size.X,Size.Y);
                if(W>1.)Place(Mesh,V(Seat.X+X,Seat.Y+Y,Seat.Z+75.),Heading+Angle,MaxWidth/W);
            };
            if(Index<3)Setting(TableTags[Index],0.,-29.,14.,183.-7.*Index);
            else if(Index==3)Setting(More[18],-2.,-28.,17.,172.);
            else Setting(Decor[8],2.,-27.,15.,179.);
            if(Index%2==0){
                Setting(More[14],12.,19.,5.,31.);
                Setting(More[15],18.,17.,5.,-8.);
            }else Setting(More[16],3.,10.,18.,-7.);
        }
        // Optional plant variants arrive with the region. Do not trigger a
        // blocking load or create one component per leaf if instancing is missing.
        auto FoliageMesh=[Visual](const TCHAR* Path)->UStaticMesh*{
            if(!Visual)return nullptr;
            auto* Model=Cast<UStaticMesh>(FSoftObjectPath(Path).ResolveObject());
            if(!Model || !Model->GetRenderData())return nullptr;
            for(const FStaticMaterial& Slot:Model->GetStaticMaterials())
                if(!Slot.MaterialInterface || !Slot.MaterialInterface->GetUsageByFlag(MATUSAGE_InstancedStaticMeshes))return nullptr;
            return Model;
        };
        auto* VineLeaf=FoliageMesh(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_01.ground_05_01"));
        auto* BedLeaf=FoliageMesh(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"));
        auto* TrailA=FoliageMesh(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_02.ground_05_02"));
        auto* TrailB=FoliageMesh(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_06.ground_05_06"));
        for(int I=0;I<=10;++I)for(int J=1;J<=6;++J){
            if((I+J*7)%8==0)continue;
            const double T=(J+.22*FMath::Cos(I*1.2+J))*.14;
            const V Branch=DZPergola(I,T);
            auto* Model=(I+J)%3==1?TrailA:TrailB;
            if(!Model)Model=VineLeaf;
            if(!Model)continue;
            const V Extent=Model->GetBoundingBox().GetSize();
            const double W=FMath::Max(Extent.X,Extent.Y);
            if(W<2.)continue;
            const double Scale=FMath::Min((66.+(J*13+I*7)%39)/W,79./FMath::Max(Extent.Z,1.));
            // Hang the shoots below the lattice instead of stacking grass on top.
            const FRotator Turn(0.,I*137.51+J*73.,172.+8.*FMath::Sin(J+I*.6));
            V Pivot=Model->GetBoundingBox().GetCenter();Pivot.Z=Model->GetBoundingBox().Min.Z;
            const V Position=At(Branch)-Turn.RotateVector(Pivot*Scale);
            const FIntPoint Area(FMath::FloorToInt(Position.X/6400.),FMath::FloorToInt(Position.Y/6400.));
            Fitout.FindOrAdd(FFitoutKey(Model,Area)).Emplace(Turn,Position-Host->GetActorLocation(),V(Scale));
        }
        for(int I=0;I<6;++I){
            const V Foot=RootsDZ[I];
            for(double Offset:{-13.,13.})Place(BedLeaf,Foot+V(Offset,7,4),90.+I*68.+Offset,.69+.05*(I%3));
            for(int J=0;J<4;++J){
                const double T=.61+.12*J;
                Place(VineLeaf,VineDZ(I,T)+V(J%2?7.:-7.,1,-4),37.*I+131.*J,.97+.07*((I+2*J)%4));
            }
        }
        if(VineLeaf)for(int J=0;J<5;++J)for(int K=0;K<=10;++K){
            if((13*K+J*7)%9<2)continue;
            const double X=-80.+62.5*K+7.*FMath::Sin(J*3.1+K),Y=69.+112.75*J;
            Place(VineLeaf,V(X,Y,676.-6.*J),K*137.51+J*53.,1.23+.16*((K+J)%4));
        }
        if(Visual && DampfGround){
            for(int I=0;I<22;++I){
                const double U=-1018.+43.*I;
                Place(DampfGround,V(U,501+15*FMath::Sin(I*2.4),622),
                      I*137.5,1.17+.14*(I%4));
            }
        }
        if(Visual){
            // Sampled from the same SL01 ground triangles as the adjacent Marzili path.
            auto Border=[&](UStaticMesh* M,std::initializer_list<V> Points){
                if(!M)return;
                int I=0;
                for(const V& P:Points){
                    const double Size=M==DampfGrass?
                        .23+.047*((7*I+3)%6):.79+.11*((3*I)%5);
                    Place(M,P,137.51*I,Size);
                    ++I;
                }
            };
            Border(DampfGround,
                {{-745,75,325.5},{-690,93,323.8},{-640,71,325.6},{-591,82,325.2},{-550,88,325.5},{-490,96,325.6},
                 {-450,82,326.1},{-401,88,325.2},{-340,105,323.5},{-280,73,324.9},{-235,85,323.7}});
            Border(DampfGrass,
                {{1420,660,288.9},{1450,700,287.3},{1470,756,285.6},{1493,810,284.2},{1502,873,282.1},{1555,904,279.3},
                 {1575,1012,273.8},{1640,1288,259.3},{1680,1340,257.1},{1740,1506,254.2},{1860,2020,252.2},{1845,2072,252.2},
                 {1855,2117,252.1},{1910,2170,251.7},{1955,2233,251.4},{1973,2310,251.4},{1942,2420,252.},{1985,2500,252.6},
                 {1960,840,272.4},{2100,1220,258.2},{2125,1333,254.1},{2150,1440,253},{2180,1520,252.3},{2210,1590,251.7},
                 {2220,1668,251.2},{2340,1980,249.9},{2360,2070,250.5},{2400,2180,251.3},{2403,2280,251.9},{2408,2390,252.7}});
        }
        Frame(V(-60009,67054,0),V(-58290,67329,0));
        Block(420,21,450,109,12,146);
        for(double X:{308.,532.})Block(X,95,374,4,66,73);
        for(int I=0;I<int(UE_ARRAY_COUNT(DZPots));++I){
            const V P=DZPots[I];
            Block(P.X,P.Y,P.Z+15,23,23,20);
            Place(VineLeaf?VineLeaf:DampfGround,P+V(2,3,31),23.+I*71.,1.12);
            Place(I%2?FlowersLow:FlowersHigh,P+V(-7,3,32),137.51*I,1.05);
        }
        int32 Shared=0,Batches=0,Singles=0;
        for(auto& Bucket:Fitout){
            UStaticMesh* Model=Bucket.Key.Key;
            bool Multiple=Bucket.Value.Num()>1;
            if(Multiple)for(const FStaticMaterial& Slot:Model->GetStaticMaterials()){
                UMaterialInterface* Material=Slot.MaterialInterface;
                if(!Material || !Material->GetUsageByFlag(MATUSAGE_InstancedStaticMeshes)){
                    Multiple=false; break;
                }
            }
            if(!Multiple){
                for(const FTransform& Transform:Bucket.Value)Individual(Model,Transform);
                Singles+=Bucket.Value.Num();
                continue;
            }
            auto* Batch=NewObject<UInstancedStaticMeshComponent>(Host);
            Host->AddInstanceComponent(Batch);Batch->SetupAttachment(Host->GetRootComponent());
            Batch->SetMobility(EComponentMobility::Static);Batch->SetStaticMesh(Model);
            Batch->SetCanEverAffectNavigation(false);Batch->SetGenerateOverlapEvents(false);
            Batch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            if(Model==TrailA || Model==TrailB || Model==VineLeaf || Model==BedLeaf || Model==DampfGround || Model==DampfGrass || Model==FlowersLow || Model==FlowersHigh){
                Batch->SetCastShadow(false);
                Batch->SetWorldPositionOffsetDisableDistance(1850);
                Batch->SetCullDistances(2400,3800);
            }else Batch->SetCullDistances(15100,16500);
            Batch->AddInstances(Bucket.Value,false,false,false);Batch->RegisterComponent();
            Shared+=Bucket.Value.Num();++Batches;
        }
        UE_LOG(LogTemp,Display,TEXT("SL_FITOUT shared=%d groups=%d singles=%d"),Shared,Batches,Singles);
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_CAFE tables=%d chairs=%d mugs=%d pots=%d cars=%d"),TableMesh?4:0,ChairMesh&&TableMesh?8:0,MugMesh&&TableMesh?6:0,PlantMesh?2:0,2*(int(SmallCar!=nullptr)+int(EstateCar!=nullptr)));
        UE_LOG(LogTemp,Display,TEXT("SL_STATION_PACK lanterns=%d clocks=%d"),LampMesh?8:0,ClockMesh?2:0);
    }
    // Faceted bay at Laupenstrasse 1. Leave the survey building in charge of collision.
    void Waisenhaus(){
        Frame(V(-56429,-41472,0),V(-52859,-40346,0));
        auto Skin=[&](int Id,double X,double R,double D,double Z,double T){
            Face(Id,V(X-R,D,Z),V(X+R,D,Z),V(X+R,D,T),V(X-R,D,T),V::RightVector);
        };
        auto Light=[&](double U,double D,double Z,double H,bool Shut){
            Skin(Recess,U,66,D+3,Z-5,Z+H+7);
            Skin(DeepGlass,U,56,D+5,Z,Z+H);
            for(double X:{-55.,0.,55.})Skin(Chalk,U+X,2.3,D+8,Z,Z+H);
            for(double Y:{0.,.34,.68,.99})Skin(Chalk,U,57,D+9,Z+Y*H,Z+Y*H+3.5);
            Box(Cap,U-74,U+74,D-6,D+19,Z-10,Z-1);
            if(Shut)for(double X:{U-96.,U+96.}){
                Skin(GreenCedar,X,29,D+9,Z-3,Z+H+6);
                for(int K=1;K<8;++K)Skin(Myrtle,X,25,D+10.2,Z+K*H/8.,Z+K*H/8.+5);
            }
        };
        for(double Z:{3865.,4180.,4580.,4956.})Box(Cap,0,3735,-6,38,Z-8,Z+8);
        Box(Lime,1591,2149,22,33,3801,4996);
        for(double X:{156.,470.,784.,1098.,1412.,2328.,2642.,2956.,3270.,3584.})
            for(double Z:{3898.,4280.,4680.})Light(X,1,Z,211,true);
        for(double U:{1783.,1957.})for(double Z:{4280.,4680.})Light(U,34,Z,211,false);
        for(double U:{1616.,2124.})Box(Cap,U-24,U+24,25,52,3804,4996);
        Box(Oak,1776,1964,32,38,3886,4145);
        Skin(Lead,1870,2,40,3889,4141);
        for(double U:{1825.,1915.})for(double Z:{3910.,4010.})Skin(WornWood,U,33,41,Z,Z+78);
        for(double U:{1766.,1974.})Box(Cap,U-10,U+10,28,62,3880,4145);
        for(int I=0;I<12;++I){
            auto A=[](int K){return V(1870.+107.*FMath::Cos(K*PI/12.),54,4145.+81.*FMath::Sin(K*PI/12.));};
            Rod(Cap,A(I),A(I+1),11,6);
            Face(DeepGlass,V(1869.95,54,4145),A(I),A(I+1),V(1870.05,54,4145),V::RightVector);
        }
        for(int K=0;K<6;++K)Box(Stone,1680,2060,K==5?28.:303.-K*35.,338.-K*35.,3770,3810.+K*16.);
        for(double U:{529.,1110.,2625.,3180.}){
            Box(Lime,U-75,U+75,-425,-115,5160,5352);
            Light(U,-115,5219,118,false);
            Face(Cap,V(U-79,-111,5352),V(U+79,-111,5352),V(U+.1,-111,5395),V(U-.1,-111,5395),V::RightVector);
            for(double Side:{-87.,87.})Face(Zinc,V(U+Side,-97,5348),V(U,-97,5395),V(U,-425,5395),V(U+Side,-425,5348),V::UpVector);
        }
        // The triangular pediment projects forward of the hipped roof.
        Box(Cap,1544,2196,22,90,4960,4993);
        Face(Lime,V(1544,62,4993),V(2196,62,4993),V(1870.1,62,5126),V(1869.9,62,5126),V::RightVector);
        for(double X:{1538.,2202.}){
            Rod(Cap,V(X,75,4993),V(1870,75,5132),15,6);
            Face(Zinc,V(X,90,4996),V(1870,90,5139),V(1870,-225,5139),V(X,-225,4996),V::UpVector);
        }
        Rod(Lead,V(1870,-918,5768),V(1870,-918,6338),5,8);
        auto Cloth=[](int I,int J,double Bias){
            return V(1870.-I*18.,-918.+7*FMath::Sin(I*1.2)+Bias,6322.-I*3.-J*18.);
        };
        for(double S:{-1.,1.})for(int I=0;I<7;++I)for(int J=0;J<7;++J){
            const bool Cross=(I==3 && J>=1 && J<=5)||(J==3 && I>=1 && I<=5);
            Face(Cross?Chalk:Vermilion,Cloth(I,J,S*.3),Cloth(I+1,J,S*.3),Cloth(I+1,J+1,S*.3),Cloth(I,J+1,S*.3),V(0,S,0));
        }
        for(double X:{400.,1000.,1610.,2130.,2740.,3340.}){
            const bool Entry=X==1610.||X==2130.;
            const double T=Entry?4117.:4035.;
            Box(Stone,X-34,X+34,2126,2194,3740,T);
            Box(Chalk,X-40,X+40,2119,2201,T-13,T);
            Box(Cap,X-43,X+43,2116,2204,T,T+7);
            if(Entry){
                Box(Vermilion,X-34,X+34,2194,2198,4000,4023);
                Letter(TEXT("POLICE"),V(X,2200,4011),13,FColor::White);
                if(X>1900.)Letter(TEXT("32"),V(X,2196,3952),19,FColor(26,35,38));
                Box(Forged,X-22,X+22,2138,2182,T+7,T+21);
                Box(Honey,X-16,X+16,2144,2176,T+21,T+52);
                for(double S:{-16.,16.})for(double V0:{2144.,2176.})
                    Rod(Forged,V(X+S,V0,T+21),V(X+S,V0,T+53),2.,5);
                Box(Forged,X-22,X+22,2138,2182,T+52,T+57);
                Rod(Lead,V(X,2160,T+57),V(X,2160,T+68),9,8);
            }
        }
        for(double A:{400.,2130.}){
            Box(Stone,A,A+1210,2145,2175,3745,3838);
            Block(A+605,2160,3904,605,4,68);
            for(double Z:{3852.,3950.,3968.})Box(Forged,A,A+1210,2157,2163,Z,Z+4);
            for(double U=A+41.;U<A+1180.;U+=15.)Rod(Forged,V(U,2160,3838),V(U,2160,3982),1.4,4);
        }
        for(double Z:{4075.,4102.})for(int I=0;I<12;++I){
            auto P=[&](double T){return V(1610.+T*520.,2160,Z+64.*FMath::Sin(T*PI));};
            Rod(Forged,P(I/12.),P((I+1)/12.),3.,6);
            if(Z==4075.)Rod(Forged,P(I/12.),P(I/12.)+V(0,0,27),2.,5);
        }
    }
    void Hollaender(){
        Frame(V(-59686,-23636,0),V(-59939,-22906,0));
        auto Round=[&](int K,double D,double Z){
            const double T=K/16.;return V(T*Span,3.+D+480.*T*(1.-T),Z);
        };
        for(int K=0;K<16;++K){
            auto Strip=[&](int Id,double Y,double Bottom,double Top){
                Face(Id,Round(K,Y,Bottom),Round(K+1,Y,Bottom),Round(K+1,Y,Top),Round(K,Y,Top),V::RightVector);
            };
            Strip(Stone,-2.,4118,5364);Strip(Chalk,0.,4118,5364);
            Strip(Cap,2.,4118,4187);
        }
        auto Lattice=[&](double U,double D,double Z,double W,double H,int Trim){
            Box(Trim,U-W-10,U+W+10,D-27,D+4,Z-9,Z+H+9);
            Box(DeepGlass,U-W,U+W,D+4,D+6,Z,Z+H);
            for(int K=-2;K<=2;++K){const double X=U+K*W*.34;Box(Trim,X-1.7,X+1.7,D+6,D+9,Z,Z+H);}
            for(int K=1;K<5;++K){const double F=Z+K*H/5.;Box(Trim,U-W,U+W,D+6,D+9,F,F+2.5);}
            Box(Cap,U-W-16,U+W+16,D-14,D+18,Z-13,Z-6);
        };
        Lattice(385,124,4305,57,162,Lead);
        Lattice(377,124,4737,46,95,Cap);
        Lattice(505,123,5137,45,98,Cap);
        Box(Oak,-18,791,-15,153,5360,5387);
        Box(Chalk,-9,782,-6,137,5387,5715);
        for(double U:{14.,266.,386.,506.,759.}){
            Box(WornWood,U-9,U+9,135,157,5384,5715);
            if(U==14.||U==759.)Rod(Oak,V(U,7,5254),V(U,133,5360),9,6);
        }
        for(double U:{146.,626.}){
            Lattice(U,151,5489,62,158,Oak);
            for(double S:{-1.,1.})Rod(Oak,V(U+S*56.,147,5486),V(U+S*101.,147,5382),6.5,5);
        }
        for(double Z:{5381.,5471.,5691.})Box(Oak,-11,784,135,160,Z,Z+16);
        Box(Oak,-58,831,-8,191,5707,5723);
        Face(Terracotta,V(-7,-9,5795),V(780,-9,5809),V(839,199,5724),V(-66,199,5724),V::UpVector);
    }
    void LaupenHauser(){
        if(!FApp::CanEverRender())return;
        auto Skin=[&](int Id,double A,double B,double D,double Z,double H){
            Face(Id,V(A,D,Z),V(B,D,Z),V(B,D,H),V(A,D,H),V::RightVector);
        };
        auto Pane=[&](double U,double W,double Z,double T,int N,int Trim,double D=0.){
            const double A=U-W*.5,B=U+W*.5;
            Skin(Trim,A-4,B+4,D+4,Z-5,T+6);
            Skin((int(U+Z)%5)==0?Glass:DeepGlass,A,B,D+5.5,Z,T);
            for(int I=1;I<N;++I){const double X=A+I*W/N;Skin(Trim,X-2,X+2,D+7,Z,T);}
            Skin(Trim,A,B,D+8,Z+.66*(T-Z),Z+.66*(T-Z)+5);
            Face(Trim,V(A-6,D+1,Z),V(B+6,D+1,Z),V(B+6,D+12,Z-3),V(A-6,D+12,Z-3),V::UpVector);
        };
        auto Office=[&](TConstArrayView<V> Line,bool Attic){
            for(int J=1;J<Line.Num();++J){
                Frame(Line[J-1],Line[J]);
                const int N=FMath::Max(1,FMath::RoundToInt(Span/309.));
                Skin(Lime,0,Span,1.5,Attic?5832.:4466.,Attic?6239.:5829.);
                for(int I=0;I<N;++I)for(int R=0;R<(Attic?1:4);++R){
                    const double Z=Attic?5920.:4520.+R*342.;
                    Pane((I+.5)*Span/N,Span/N-32.,Z,Z+(Attic?160.:214.),3,Lead);
                }
                if(!Attic&&(J==5||J==6)){
                    Letter(J==5?TEXT("S"):TEXT("V"),V(Span*.25,9,4797),76,FColor(81,58,36));
                    Letter(J==5?TEXT("U"):TEXT("A"),V(Span*.75,9,4797),76,FColor(81,58,36));
                }
            }
        };
        Office(SLRegion::SuvaFront,false);Office(SLRegion::SuvaAttic,true);
        for(int J=1;J<int(UE_ARRAY_COUNT(SLRegion::SuvaBase));++J){
            Frame(SLRegion::SuvaBase[J-1],SLRegion::SuvaBase[J]);
            const int N=Span>800.?4:Span>490.?2:1;
            Skin(Lead,0,Span,2,3820,4464);
            for(int I=0;I<N;++I)Pane((I+.5)*Span/N,Span/N-21,J<10?4094.:4072.-(J-10)*18.,4405.,3,Zinc);
            Box(Forged,-4,Span+4,-4,78,4444,4463);
        }
        Frame(V(-117066,-6358,0),V(-117426,-6382,0));
        Skin(Lime,0,Span,2,4066,6519);
        Skin(DeepGlass,48,Span-48,5,4099,6422);
        for(double U=48.;U<Span-41.;U+=33.)Skin(Lead,U-1,U+1,7,4099,6422);
        for(double Z=4100.;Z<6420.;Z+=33.)Skin(Lead,48,Span-48,8,Z,Z+2);
        for(double Z=4465.;Z<6400.;Z+=342.)Box(Cap,45,Span-45,3,17,Z-5,Z+6);
        for(bool Lane:{false,true}){
            if(Lane)Frame(V(-119663,-11373,0),V(-119805,-9055,0));
            else Frame(V(-119805,-9055,0),V(-118218,-8954,0));
            const int Bays=Lane?7:5;
            Skin(Lead,0,Span,2,3990,4499);
            for(int I=0;I<Bays;++I)Pane((I+.5)*Span/Bays,Span/Bays-27,4057,4367,2,Zinc);
            Box(Forged,0,Span,0,Lane?69.:145.,4447,4498);
            if(Lane)Frame(V(-119632,-11351,0),V(-119775,-9071,0));
            else Frame(V(-119775,-9071,0),V(-118217,-8969,0));
            const int N=Lane?15:10;
            Skin(Grey,0,Span,1.5,4501,6042);
            for(int I=0;I<N;++I)for(int K=0;K<4;++K){
                const double Z=4562.+K*334.,U=(I+.5)*Span/N;
                Pane(U,92,Z,Z+198,1,Lead);
                if((I+K*3)%7==1)Skin(Alloy,U-46,U+46,10,Z+126,Z+198);
            }
            Skin(Lead,0,Span,3,5845,6041);
            for(double X=6.;X<Span;X+=41.)Skin(Zinc,X,X+2,5,5846,6040);
        }
        // Seven axes. Central carved doorway and balcony, six arched sidelights.
        Frame(V(-114232,-6080,0),V(-116692,-6233,0));
        for(double U:{177.,529.,881.,1250.,1612.,1953.,2294.}){
            const bool Portal=U==1250.;const double D=Portal?34.:0.,R=Portal?104.:99.;
            const double Z=Portal?4184.:4205.;
            if(Portal){
                Box(Masonry,U-150,U+150,-4,32,4080,4560);
                Box(Oak,U-91,U+91,31,44,4168,4417);
                for(double S:{-1.,1.}){
                    Box(Lead,U+S*43-32,U+S*43+32,44,46,4251,4362);
                    Box(Brass,U+S*10-1,U+S*10+1,46,52,4256,4294);
                }
                for(int I=0;I<6;++I)Box(Cap,U-106,U+106,29,237-I*30,4045,4096+I*14);
            }else{
                Pane(U,R*2,Z,4385.,4,Chalk,D);
                Skin(Lead,U-65,U+65,8,4091,4141);
                for(double X=U-60;X<U+64;X+=15.)Skin(Zinc,X,X+2,10,4093,4141);
                Skin(Cap,U-78,U+78,11,4140,4148);
            }
            for(int K=0;K<10;++K){
                auto Arc=[&](double A,double W){return V(U+W*FMath::Cos(A*PI/10.),D+13,4385.+W*FMath::Sin(A*PI/10.));};
                Face(Portal?Oak:DeepGlass,V(U-.02,D+13,4385.5),Arc(K,R),Arc(K+1,R),V(U+.02,D+13,4385.5),V::RightVector);
                Face(Cap,Arc(K,R),Arc(K,R+18.),Arc(K+1,R+18.),Arc(K+1,R),V::RightVector);
            }
            if(!Portal)for(double W:{-50.,0.,50.})Skin(Chalk,U+W-2,U+W+2,D+15,4385,4385+FMath::Sqrt(R*R-W*W));
            for(double X:{U-R-8,U+R+8})Box(Cap,X-8,X+8,D-1,D+18,4072,4385);
            for(int I=0;I<3;++I){
                const double F=4628.+I*349.,H=I==2?161.:208.;
                Pane(U,128,F,F+H,3,Chalk,D);
                Box(Cap,U-86,U+86,D-3,D+24,F-12,F);
                Box(Cap,U-79,U+79,D-3,D+16,F+H+6,F+H+21);
                if(I<2)for(int K=0;K<10;++K){
                    auto Lintel=[&](int N){return V(U-77.+15.4*N,D+14,F+H+21+(I?38.:14.)*FMath::Sin(N*PI*.1));};
                    Rod(Cap,Lintel(K),Lintel(K+1),6.,5);
                }
            }
            Box(Lime,U-75,U+75,-364,-108,5810,6016);
            Pane(U,97,5889,6003,2,Chalk,-108);
            Face(Cap,V(U-78,-103,6016),V(U+78,-103,6016),V(U+.1,-103,6088),V(U-.1,-103,6088),V::RightVector);
            for(double S:{-84.,84.})Face(Zinc,V(U+S,-97,6011),V(U,-97,6088),V(U,-364,6088),V(U+S,-364,6011),V::UpVector);
        }
        for(double F:{4558.,5215.,5642.})Box(Cap,0,Span,-2,43,F,F+17);
        for(double X:{52.,Span-61.})Rod(Lead,V(X,23,4060),V(X,23,5722),6.,6);
        Box(Cap,1085,1415,31,148,4560,4582);
        Rod(Forged,V(1100,139,4686),V(1400,139,4686),3.,7);
        for(double X=1100.;X<1401.;X+=15.)Rod(Forged,V(X,139,4582),V(X,139,4686),1.6,5);
        for(double X:{1100.,1400.}){
            Rod(Cap,V(X,91,4070),V(X,91,4560),17,14);
            for(double Z:{4130.,4525.})Box(Cap,X-23,X+23,35,117,Z,Z+22);
            Rod(Forged,V(X,139,4686),V(X,40,4686),3.,6);
        }
        Letter(TEXT("7"),V(1250,47,4540),25,FColor(30,31,29));
    }
    void LaupenEcke(){
        Frame(V(-107681,-4746,0),V(-108380,-5711,0));
        for(double U:{162.,1031.}){
            for(int J=0;J<4;++J)Sash(U,3,4250.+409.*J,124,J?215:233,J+2,false);
            for(double Z:{4220.,4591.,5004.,5418.,5810.}){
                Box(Cap,U-161,U+161,-4,22,Z,Z+18);
                Box(Lead,U-161,U+161,-1,24,Z+18,Z+21);
            }
        }
        Box(Cap,312,882,0,72,5722,5786);
        Letter(TEXT("STARBUCKS"),V(596,77,5754),54,FColor(12,103,78));
        Box(Lead,1,1191,-8,88,5824,5843);
        const V E[]={{-107836,-5049,0},{-107751,-5113,0},{-107730,-5155,0},{-107730,-5255,0},
            {-107770,-5406,0},{-107852,-5503,0},{-107945,-5534,0},{-108018,-5535,0},
            {-108089,-5517,0},{-108118,-5504,0},{-108165,-5470,0}};
        for(int J=1;J<int(UE_ARRAY_COUNT(E));++J){
            Frame(E[J-1],E[J]);
            const double M=Span*.5;
            for(double Z:{4593.,5004.,5400.}){
                Box(Cap,-4,Span+4,-8,23,Z-14,Z+14);
                Box(Zinc,-5,Span+5,-6,27,Z+14,Z+19);
            }
            for(double Z:{4194.,4628.,5040.}){
                const bool Lobby=Z<4500.;const int32 Trim=Lobby?Oak:Chalk;
                const double T=Lobby?4550.:Z+282.;
                Box(J==5?Glass:DeepGlass,1,Span-1,1,7,Z,T);
                for(double U:{2.,Span-2.})Box(Trim,U-3,U+3,0,12,Z,T);
                Box(Trim,1,Span-1,7,11,T-76,T-70);
                if(Span>90.)Box(Trim,M-2,M+2,7,11,Z,T);
                if(Lobby && J==4)for(double X:{M-9.,M+9.})Rod(Brass,V(X,12,4275),V(X,12,4333),2.,6);
            }
            Box(Cap,-1,Span+1,0,10,4152,4195);
            Rod(Forged,V(-2,1,5512),V(Span+2,1,5512),3.,6);
            for(double X=3.;X<Span;X+=16.)Rod(Forged,V(X,1,5417),V(X,1,5512),1.35,5);
        }
    }
#include "SLHirschStop.inl"
    void Hirschengraben()
    {
        auto Circle=[](double A,double R,double H){return V(R*FMath::Cos(A),R*FMath::Sin(A),H);};
        auto Disc=[&](int Mat,double R,double Low,double High){Rod(Mat,V(0,0,Low),V(0,0,High),R,48);};
        auto Band=[&](int Mat,double R0,double H0,double R1,double H1,int Seg=48){
            for(int J=0;J<Seg;++J){
                const double A=2.*PI*J/Seg,B=2.*PI*(J+1)/Seg;
                Face(Mat,Circle(A,R0,H0),Circle(B,R0,H0),Circle(B,R1,H1),Circle(A,R1,H1),Circle((A+B)*.5,H1-H0,R0-R1));
            }
        };
        // Widmannbrunnen, north-facing inscription, open colonnade.
        Frame(V(-108500,6700,3849),V(-108600,6674,3849));
        Disc(Stone,256,-85,9); Disc(Stone,234,9,21); Disc(Stone,213,21,33);
        for(int J=0;J<8;++J){
            const double A=(J+.5)*PI/4.; const V D=Circle(A,165,0);
            auto Shaft=[&](int Mat,double Radius,double Bottom,double Top){Rod(Mat,D+V(0,0,Bottom),D+V(0,0,Top),Radius,16);};
            Shaft(Stone,25,32,45); Shaft(Cap,21,45,50); Shaft(Stone,17,50,59); Shaft(Cap,15,59,64);
            Shaft(Stone,13,64,289); Shaft(Cap,15,284,289); Shaft(Stone,18,289,299); Shaft(Cap,24,299,307);
            for(int K=0;K<12;++K){const V E=D+Circle(PI*K/6.,12.8,0);Rod(Cap,E+V(0,0,66),E+V(0,0,282),.93,4);}
        }
        Disc(Cap,203,307,317); Disc(Bronze,198,317,348); Disc(Cap,205,348,355);
        Rod(Cap,V(0,0,308),V(0,0,306),202,48);
        Box(Bronze,-105,105,164,201,316,349);
        Letter(TEXT("1852   J. V. WIDMANN   1911"),V(0,202,332),15,FColor(232,202,118));
        Disc(CopperShade,220,355,361); Band(Copper,220,361,204,368);
        auto Dome=[&](double A,int K){ double T=K*PI/20.;return Circle(A,204*FMath::Cos(T),368+102*FMath::Sin(T));};
        for(int K=0;K<10;++K){
            const V D=Dome(0,K),E=Dome(0,K+1);
            Band(K==0?CopperShade:Copper,D.X,D.Z,E.X,E.Z);
            for(int J=0;J<16;++J)Rod(CopperShade,Dome(J*PI/8,K),Dome(J*PI/8,K+1),2.35,5);
        }
        Disc(CopperShade,19,467,475); Disc(Brass,4,475,492);
        Band(Brass,4,477,11,485); Band(Brass,11,485,8,494); Band(Brass,8,494,.1,498);
        Disc(Stone,61,33,44); Disc(Stone,37,44,89); Band(Stone,36,77,88,103);
        Disc(Cap,89,103,115); Disc(Ridge,79,115,117); Band(Grey,89,115,79,121); Band(Grey,79,121,78,116);
        Disc(Slate,18,116,156); Disc(Bronze,24,156,163); Disc(Brass,10,163,171);
        for(int I=0;I<4;++I){
            const double A=I*PI/2.;Rod(Bronze,Circle(A,10,145),Circle(A,41,145),3.1);
            auto Jet=[&](int K){return Circle(A,41.+K*3.,145.-.58*K*K);};
            for(int K=0;K<7;++K)Rod(Haze,Jet(K),Jet(K+1),.93,5);
            for(double R:{4.,9.})for(int K=0;K<16;++K){const V P=Circle(A,62,117.3);Rod(Haze,P+Circle(K*PI/8,R,0),P+Circle((K+1)*PI/8,R,0),.3,3);}
        }
        // Bubenberg monument, plinth and bronze folds in local cross-sections.
        Frame(V(-105700,-3800,4146),V(-105800,-3826,4146));
        auto Tier=[&](int Mat,double W,double D,double Lo,double Hi){Box(Mat,-W,W,-D,D,Lo,Hi);};
        Tier(Stone,176,156,-100,26); Tier(Stone,154,134,26,43); Tier(Stone,137,117,43,58);
        Tier(Slate,115,101,58,85); Tier(Cap,112,98,85,92); Tier(Slate,100,86,92,106);
        Tier(Stone,89,75,106,296); Tier(Cap,96,82,296,304); Tier(Slate,107,93,304,321); Tier(Bronze,94,79,321,334);
        Tier(Bronze,75,76,124,278);
        const FColor Gold(230,203,146);
        Letter(TEXT("ADRIAN"),V(0,78,215),21,Gold); Letter(TEXT("VON"),V(0,78,189),15,Gold);
        Letter(TEXT("BUBENBERG"),V(0,78,165),20,Gold); Letter(TEXT("1434   1479"),V(0,78,138),14,Gold);
        for(double S:{-1.,1.}){
            Rod(Brass,V(0,79,230),V(S*19,79,245),2);Rod(Brass,V(S*19,79,245),V(S*19,79,268),2);
            Rod(Brass,V(S*19,79,268),V(0,79,268),2);
            for(int J=0;J<7;++J){const double T=.18*J; V P(S*34*FMath::Cos(T),80,263-32*FMath::Sin(T));
                Rod(CopperShade,P,P+V(S*8,0,7),2.1,5);Rod(CopperShade,P,P+V(-S*4,0,7),1.7,5);}
        }
        struct FSlice {double H,X,Y,Width,Depth;};
        auto Sculpt=[&](int Mat,std::initializer_list<FSlice> Forms,int N=16,double Fold=0.){
            auto Point=[&](const FSlice& Q,int K){double T=2.*PI*K/N;double R=1.+Fold*FMath::Sin(7*T+.005*Q.H);
                return V(Q.X+Q.Width*R*FMath::Cos(T),Q.Y+Q.Depth*R*FMath::Sin(T),Q.H);};
            auto Prev=*Forms.begin();
            for(auto It=Forms.begin()+1;It!=Forms.end();++It){
                for(int J=0;J<N;++J)Face(Mat,Point(Prev,J),Point(Prev,J+1),Point(*It,J+1),Point(*It,J),Circle(2.*PI*(J+.5)/N,1,0));
                Prev=*It;
            }
        };
        Sculpt(Pine,{{335,-20,-49,5,1},{342,-18,-51,49,14},{395,-12,-45,56,19},{483,-7,-36,50,21},{558,0,-20,56,21},{588,1,-11,44,18},{596,0,-9,20,12}},32,.105);
        for(double S:{-1.,1.}){
            const double Y=S*16;
            Sculpt(Bronze,{{333,S*37,Y+12,19,34},{345,S*37,Y+12,18,36},{358,S*35,Y,13,17},{369,S*34,Y,10,12},{396,S*32,Y,16,18},{419,S*30,Y+4,13,16},{428,S*29,Y+7,17,20},{443,S*28,Y+9,16,17},{475,S*22,Y*.7,21,22},{492,S*20,0,22,24}});
            Sculpt(Pine,{{416,S*30,Y+7,14,17},{430,S*29,Y+10,19,19},{443,S*28,Y+9,16,17}});
        }
        Sculpt(Bronze,{{464,0,0,44,34},{478,1,0,48,35},{508,2,0,35,26},{530,3,0,34,26},{556,4,3,42,31},{573,3,3,47,31},{588,1,1,40,24},{597,0,0,18,15},{608,0,0,13,13}},24,.035);
        Sculpt(Pine,{{509,2,0,37,28},{520,2,0,36,27},{521,2,0,34,25}});
        Sculpt(Pine,{{596,-5,14,3,3},{603,-4,7,12,17},{616,-2,4,18,21},{631,-2,2,20,21},{643,-1,0,17,18},{650,0,0,6,7},{652,0,0,.1,.1}},20);
        Sculpt(Bronze,{{609,0,-7,19,19},{636,0,-4,23,23},{645,0,-5,20,22},{654,-4,-3,15,12},{658,-4,-3,.1,.1}},24,.09);
        Rod(Pine,V(-6,23,629),V(-10,28,617),4,14);
        for(double S:{-1.,1.}){
            const double X=S>0?55.:-33.,Y=S>0?44.:26.;
            Sculpt(Bronze,{{500,X,Y,6,4},{507,X,Y,10,9},{523,X,Y,11,12},{535,S*62,17,15,15},{548,S*60,6,15,17},{573,S*47,1,17,19},{585,S*44,0,14,15},{590,S*41,1,5,5}});
            Sculpt(Pine,{{557,S*54,1,19,20},{572,S*50,1,21,22},{585,S*43,1,17,18},{592,S*39,1,4,4}});
        }
        Rod(Bronze,V(70,54,334),V(55,44,536),5,14);Rod(Pine,V(35,44,493),V(75,44,493),3,14);
        Rod(Bronze,V(55,44,529),V(55,44,540),8,14);
        // A pair of staggered lines of benches, bins and cycle hoops, clear of the central sightline.
        const V Base(-105700,-3800,0),U=V(-2772,10645,0).GetSafeNormal2D();
        // Position, cross offset and actual ground at the rack centre, in cm.
        const V WestRacks[]={{670,500,4132.14},{820,500,4126.32},
            {2440,500,4083.57},{2590,500,4076.50},{2740,500,4069.38},{2890,500,4064.72},
            {6470,500,3944.18},{6620,500,3940.17},{6770,500,3938.21},{6920,500,3936.26}};
        const V EastRacks[]={{790,-570,4111.09},{940,-570,4106.21},{1090,-570,4101.33},
            {2450,-570,4068.95},{2600,-570,4065.62},{2750,-570,4060.15},{2900,-570,4053.50},
            {5190,-570,3996.21},{5340,-570,3989.81},{5490,-570,3981.17},{9010,-570,3902.40},{9160,-570,3902.78}};
        // Wheel-contact offset and gradient between the two tyre contacts.
        const FVector2D WestSlope[]={{-.86,-.01815},{-.86,-.01815},{-2.36,-.01255},{-1.44,-.02998},{-.88,-.04007},
            {-.53,-.02625},{-.98,-.01882},{-.21,-.01456},{-.21,-.01456},{-.21,-.01456}};
        const FVector2D EastSlope[]={{.93,-.00662},{.93,-.00662},{.93,-.00662},{.16,.01764},{.77,.021},
            {.77,.021},{1.19,.00741},{.79,.02783},{.75,.01941},{1.48,.00643},{-1.23,.01808},{-.39,.03311}};
        for(double S:{-1.,1.}){
            Frame(Base,Base+U*S*100.);
            int BenchIndex=S<0?15:19;
            for(int I:{2,4,6,8}){
                const double A=S*(1000*I+(S>0?120.:-80.)),B=-352.,Z=SLRegion::Seats[BenchIndex++].Z;
                for(double J:{-72.,72.}){
                    for(double K:{-18.,18.})Rod(Bronze,V(A+J,B+K,Z-26),V(A+J,B+K*.8,Z+43),3.5);
                    Rod(Bronze,V(A+J,B-17,Z+37),V(A+J,B-33,Z+91),3.2);
                    Rod(Bronze,V(A+J,B+18,Z+42),V(A+J,B+18,Z+64),2.3);
                    Rod(Bronze,V(A+J,B+18,Z+64),V(A+J,B-23,Z+64),2.3);
                }
                for(int K=-2;K<=2;++K)Box(GreenCedar,A-96,A+96,B+10*K-4.4,B+10*K+4.4,Z+43,Z+47);
                for(int K=0;K<4;++K)Box(GreenCedar,A-96,A+96,B-23-K*2,B-19-K*2,Z+54+9*K,Z+61+9*K);
                Block(A,B,Z+22,95,24,23);
                if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer)
                    for(double J:{-72.,72.})for(int K=0;K<4;++K){
                        const V Bolt(A+J,B-19.-K*2.,Z+57.+9.*K);
                        Rod(Alloy,Bolt,Bolt+V(0,.85,0),.96,6);
                    }
                if(I%4==0){
                    const double Ground=S<0.?(I==4?4046.21:3907.11):(I==4?4016.36:3908.97);
                    const V D(A+174,B,Ground);
                    Block(D.X,D.Y,Ground+46,23,23,49);
                    Rod(PowderSteel,D-V(0,0,6),D+V(0,0,10),19.,16);
                    Rod(Zinc,D+V(0,0,9),D+V(0,0,79),21.,16);
                    Rod(Recess,D+V(0,0,79),D+V(0,0,80),18.,16);
                    for(double X:{-19.,19.})Rod(Graphite,D+V(X,0,78),D+V(X,0,91),1.9,6);
                    Rod(Alloy,D+V(0,0,90),D+V(0,0,94),24.,16);
                    Rod(Graphite,D+V(0,0,90),D+V(0,0,89.5),23.,16);
                }
            }
            static_assert(UE_ARRAY_COUNT(WestRacks)==UE_ARRAY_COUNT(WestSlope));
            static_assert(UE_ARRAY_COUNT(EastRacks)==UE_ARRAY_COUNT(EastSlope));
            const int RackCount=S>0.?int(UE_ARRAY_COUNT(WestRacks)):int(UE_ARRAY_COUNT(EastRacks));
            for(int J=0;J<RackCount;++J){
                const V Row=S>0.?WestRacks[J]:EastRacks[J];
                const FVector2D Fit=S>0.?WestSlope[J]:EastSlope[J];
                const double A=S*Row.X,B=S*Row.Y,Z=Row.Z+1.04;
                const bool Parked=S>0.?J!=3 && J!=7:J!=1 && J!=6;
                auto Rack=[&](double D,double K){return V(A+D*.38,B+D*.925,Z+K+Fit.X+Fit.Y*D);};
                Block(A+(Parked?11.:0.),B-(Parked?4.:0.),Z+41.,Parked?87.:42.,Parked?18.:4.,43.,V(.38,.925,0));
                if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
                if((S>0 && (J==0 || J==6)) || (S<0 && (J==3 || J==7))){
                    const double D=B-25.;
                    Rod(Zinc,V(A,D,Z-3),V(A,D,Z+269),3.1,8);
                    Box(Alloy,A-21,A+21,D-3,D+3,Z+194,Z+264);
                    Box(SbbBlue,A-19,A+19,D-4,D-3,Z+226,Z+262);
                    if(auto* Parking=Letter(TEXT("P"),V(A,D-5,Z+243),25,FColor::White))
                        Parking->SetRelativeRotation((-Out).Rotation());
                    Box(Canvas,A-19,A+19,D-4,D-3,Z+196,Z+225);
                    for(double W:{-10.,10.})for(int M=0;M<12;++M){
                        auto Ring=[&](int K){return V(A+W+6.*FMath::Cos(K*PI/6.),D-5.,Z+207.+6.*FMath::Sin(K*PI/6.));};
                        Rod(Graphite,Ring(M),Ring(M+1),.75,4);
                    }
                    for(double W:{-10.,10.}){
                        Rod(Graphite,V(A+W,D-5.,Z+207),V(A+W-3.,D-5.,Z+219),.9,4);
                        Rod(Graphite,V(A+W-1.5,D-5.,Z+213),V(A,D-5.,Z+207),.8,4);
                    }
                }
                Rod(Alloy,Rack(-41,-35),Rack(-41,77),2.5); Rod(Alloy,Rack(41,-35),Rack(41,77),2.5);
                Rod(Alloy,Rack(-41,77),Rack(41,77),2.5);
                if(Parked){
                    for(double X:{-56.,56.}){
                        auto Rim=[&](int K){return Rack(X+33*FMath::Cos(K*PI/12),33+33*FMath::Sin(K*PI/12))+V(23,-9,0);};
                        for(int K=0;K<24;++K)Rod(Recess,Rim(K),Rim(K+1),2.1,5);
                        for(int K=0;K<12;++K)Rod(Alloy,Rim(K),Rim(K+12),.32,3);
                    }
                    const V Side(23,-9,0),Rear=Rack(-56,33)+Side,Pedal=Rack(-8,30)+Side,Saddle=Rack(-20,90)+Side,
                        Stem=Rack(39,89)+Side,Hub=Rack(56,33)+Side;
                    const int Finishes[]={RedMetal,Graphite,Alloy,RailBlue,GreenCedar,Graphite};
                    const int Colour=Finishes[(J+(S>0.?1:3))%6];
                    Rod(Colour,Rear,Pedal,1.9);Rod(Colour,Rear,Saddle,1.6);Rod(Colour,Pedal,Saddle,2.4);
                    Rod(Colour,Pedal,Stem,2.4);Rod(Colour,Saddle,Stem,2.1);Rod(Colour,Stem,Hub,1.9);
                    Rod(Lead,Stem,Stem+V(0,0,17),2.);Rod(Lead,Stem+V(-24,10,17),Stem+V(24,-10,17),1.45);
                    Rod(Graphite,Saddle-V(4,10,0),Saddle+V(4,10,0),4.7,7);
                    Rod(Zinc,Rear-V(5,-2,0),Pedal-V(5,-2,0),.8,4);
                    Rod(Alloy,Pedal-V(4,-2,0),Pedal+V(4,-2,0),9.,14);
                    Rod(Lead,Pedal,Pedal+V(0,0,13),1.,5);
                    Rod(Lead,Pedal+V(0,0,13),Pedal+V(10,-4,13),1.9,5);
                    if((J+(S>0.))%3==0){
                        const V Carrier=Rear+V(0,0,42);
                        for(double G:{-7.,7.}){
                            const V Rail(G,-G*.41,0.);
                            Rod(Graphite,Rear,Carrier+Rail,1.,4);
                            Rod(Graphite,Carrier+Rail-V(8,19,0),Carrier+Rail+V(8,19,0),1.,4);
                        }
                        Rod(RedMetal,Carrier-V(13,18,0),Carrier+V(-3,-22,0),2.2,6);
                    }
                }
            }
        }
        // Utility cabinet and cycle parking on the southern approach to the pavilion.
        const V PromenadeKit[]={{9870,482,3872.99},{9310,-548,3902.34}};
        Frame(Base,Base+U*100.);
        const V Cabinet=At(PromenadeKit[0]),Velo=At(PromenadeKit[1]);
        Frame(Cabinet,Cabinet-U*100.);
        Block(0,0,68,67,24,74);
        const bool DrawKit=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        if(DrawKit){
            Box(CutStone,-63,63,-21,21,-7,13);
            Box(CopperShade,-64,64,-22,21,13,136);
            Box(PowderSteel,-66,66,-23,23,135,138);
            Box(Zinc,-67,67,-24,24,138,142);
            for(double X:{-31.,31.}){
                Box(Copper,X-30,X+30,21,22,16,133);
                for(int I=0;I<5;++I){
                    const double Z=22.+I*3.;
                    Box(Graphite,X-23,X+23,22,22.6,Z,Z+1.6);
                    Box(CopperShade,X-24,X+24,22,23.4,Z+1.4,Z+2.1);
                }
                for(double Z:{41.,111.})Rod(Alloy,V(1.91*X,23,Z),V(1.91*X,23,Z+10),1.3,5);
            }
            Box(PowderSteel,2,6,22,24,56,73);
            Rod(Alloy,V(4,23,69),V(4,25,69),1.3,8);
            auto Paper=[&](int Id,double A,double D,double Z,double W,double Ht,double Tilt){
                const V P(A,D,Z),R(W,0,Tilt),T(-Tilt*Ht/W,0,Ht);
                Face(Id,P,P+R,P+R+T,P+T,V::RightVector);
            };
            Paper(Canvas,-55,22.35,47,41,61,-3);
            Paper(SbbBlue,-53,22.5,49,37,56,-2.7);
            Paper(TrafficYellow,-50,22.65,65,29,16,6);
            Paper(Canvas,-48,22.8,94,24,4,-1.6);
            Paper(Vermilion,11,22.35,63,37,53,4);
            Paper(Canvas,15,22.5,94,26,12,2.5);
            Paper(Amber,25,22.7,42,31,38,-2);
            for(int I=0;I<4;++I){
                Paper(Canvas,-48,22.8,52+I*2.7,24-I*2,.9,-1.6);
                Paper(Graphite,30,22.9,49+I*4.5,20-I*2,1.4,-1.3);
            }
            Paper(Canvas,-57,23.,112,19,12,1);
            Paper(Myrtle,-23,23.,110,16,9,-2);
        }
        Frame(Velo,Velo+U*100.);
        Block(0,0,107,5,5,113);
        Block(0,0,230,24,6,40);
        if(DrawKit){
            Rod(Zinc,V(0,0,-7),V(0,0,268),3.5,8);
            Box(PowderSteel,-24,24,-3,4,190,270);
            Box(Canvas,-23,23,4,5,191,269);
            Box(SbbBlue,-21,21,5,6,224,267);
            Letter(TEXT("P"),V(0,6.6,246),34,FColor::White);
            for(double X:{-11.,11.}){
                auto Rim=[&](int K){return V(X+7*FMath::Cos(K*PI/6.),5.8,202+7*FMath::Sin(K*PI/6.));};
                for(int K=0;K<12;++K)Rod(Graphite,Rim(K),Rim(K+1),.75,4);
                Rod(Graphite,V(X,6,202),V(X-3,6,217),.85,4);
                Rod(Graphite,V(X-2,6,212),V(0,6,202),.85,4);
            }
        }
        // The contact wire follows the two tracks through the bend. No per-frame actors.
        Frame(V(0,0,0),V(1,0,0));
        const auto& Line=SLRegion::FGrid::TramRoute;
        auto Wire=[&](int I,double Side,double High){
            const V Dir=(Line[FMath::Min(I+1,int(UE_ARRAY_COUNT(Line))-1)]-Line[FMath::Max(I-1,0)]).GetSafeNormal2D();
            return Line[I]+V(-Dir.Y,Dir.X,0)*Side+V(0,0,High);
        };
        for(int I=0;I<int(UE_ARRAY_COUNT(Line));++I){
            if(I>0)for(double T:{-200.,200.})Rod(Bronze,Wire(I-1,T,614),Wire(I,T,614),1.6,4);
            if((I>4&&I<8)||(I>8&&I<12)||I==14||I==16)continue;
            for(double T:{-569.,569.}){
                Rod(Lead,Wire(I,T,-75),Wire(I,T,702),7,8);Rod(Pine,Wire(I,T,-45),Wire(I,T,105),12,8);
                Rod(Bronze,Wire(I,T,665),Wire(I,T*.35,614),1.25,4);
            }
            Rod(Bronze,Wire(I,-569,626),Wire(I,569,626),1.5,4);
        }
        HirschStop();
        UE_LOG(LogTemp,Display,TEXT("SL_HIRSCHENGRABEN monuments=2 racks=22 bikes=18 benches=8 stops=2"));
    }
    // Passage and upper facade on Bärenplatz, between two non-parallel survey walls.
    void Baerenhof(){
        const V A(-60198,-14466,4540),B(-60361,-13923,4540),C(-58547,-14323,4540),D(-58503,-13870,4540);
        Frame(V::ZeroVector,V::ForwardVector);
        Face(Stone,A,B,D,C,-V::UpVector);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        for(int I=0;I<2;++I){
            Frame(I?D:A,I?C:B);
            Face(Lime,V(0,0,0),V(Span,0,0),V(Span,0,I?1100:1030),V(0,0,I?1027:1177),V::RightVector);
            Box(Cap,0,Span,-8,16,0,40);
            Box(Lead,0,Span,0,21,39,44);
            for(int J=0;J<3;++J){
                const double Z=82.+J*303., H=(!I&&!J)?232.:204.;
                const int K=(!I&&!J)?1:2;
                for(int M=0;M<K;++M){
                    const double X=Span*(M+.5)/K,W=K==1?Span*.402:Span*.148;
                    Box(Pine,X-W,X+W,0,9,Z,Z+H);
                    Box(J==1?Glass:DeepGlass,X-W+6,X+W-6,9,10,Z+6,Z+H-6);
                    Box(Pine,X-W,X+W,10,14,Z+H-55,Z+H-49);
                    for(int T=1;T<6/K;++T){
                        const double P=X-W+2*W*T/(6/K);Box(Pine,P-2,P+2,10,14,Z,Z+H);
                    }
                    Box(Cap,X-W-6,X+W+6,-1,23,Z-11,Z);
                }
            }
            Frame(I?D:A,I?B:C);
            for(int J=0;J<5;++J){
                const double X=(J+.5)*Span/5.,W=Span*.087;
                Box(Bronze,X-W,X+W,-3,15,-269,-44);
                Box(J==2?Glass:DeepGlass,X-W+8,X+W-8,15,16,-259,-52);
                Box(Brass,X-2,X+2,16,18,-259,-52);
                Box(Bronze,X-W,X+W,16,19,-106,-101);
                Box(Honey,X-66,X+66,19,30,-39,-35);
            }
        }
    }
#include "SLBaerenSeats.inl"
    void Baerenplatz(){
        BaerenTreeSeats();
        Frame(V(-60270,-12612,4217),V(-60137,-11083,4217));
        Box(Slate,100,1420,260,570,-40,0);
        for(int K=0;K<4;++K)Block(260.+330.*K,419,39,59,99,41);
        for(double X:{425.,1085.})Block(X,419,119,5,5,122);
        Frame(V(-61700,-12548,4198),V(-60704,-12635,4198));
        for(int K=0;K<4;++K){
            const V XAxis=Along,YAxis=Out;
            const double A=K*PI/4.;
            Along=XAxis*FMath::Cos(A)+YAxis*FMath::Sin(A);Out=V(-Along.Y,Along.X,0);
            Block(0,0,47,216,89,57);
            Along=XAxis;Out=YAxis;
        }
        Block(0,0,285,32,32,185);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V Up=V::UpVector;
        auto Ring=[&](int Mat,double R,double H,double S,double T){
            for(int J=0;J<8;++J){
                auto Ray=[](int K){const double A=(K+.5)*PI/4.;return V(FMath::Cos(A),FMath::Sin(A),0);};
                const V A=Ray(J),B=Ray(J+1);
                Face(Mat,A*R+Up*H,B*R+Up*H,B*S+Up*T,A*S+Up*T,(A+B)*(T-H)+Up*(R-S)*2.);
            }
        };
        Ring(Cap,244,-29,244,8); Ring(Grey,244,8,233,17); Ring(Lime,233,17,233,88);
        Ring(Cap,233,88,241,94); Ring(Grey,241,94,241,101); Ring(Chalk,241,101,215,104);
        Ring(Grey,215,104,215,80); Ring(Ridge,215,91,1,91);
        Ring(Grey,53,88,53,128); Ring(Cap,53,128,40,139); Ring(Grey,40,139,40,198);
        Ring(Lime,40,198,45,207); Ring(Chalk,45,207,33,212); Ring(Grey,33,212,32,405);
        Ring(Cap,32,405,42,435); Ring(Chalk,42,435,46,443); Ring(Grey,46,443,.1,448);
        for(int K=0;K<8;++K){
            const double A=PI*K/4.; const V R(FMath::Cos(A),FMath::Sin(A),0),S(-R.Y,R.X,0);
            for(double H:{25.,79.})Rod(Chalk,R*216.-S*81.+Up*H,R*216.+S*81.+Up*H,2.9,6);
            for(double Side:{-1.,1.}){
                Rod(Cap,R*216.+S*Side*81.+Up*25.,R*216.+S*Side*81.+Up*79.,2.,6);
                for(int J=0;J<16;++J){
                    auto Curl=[&](int N){const double B=N*PI/8.,D=15.+4.*FMath::Cos(4.*B);
                        return R*217.+S*Side*(63.+D*FMath::Cos(B))+Up*(52.+D*FMath::Sin(B));};
                    Rod(Grey,Curl(J),Curl(J+1),2.6,5);
                }
                Rod(Chalk,R*31.+S*Side*10.+Up*211.,R*30.+S*Side*10.+Up*402.,3.,7);
                Rod(Lime,R*30.+S*Side*10.+Up*401.,R*37.+Up*429.,4.,7);
            }
        }
        for(int I=0;I<4;++I){
            const double A=I*PI*.5;
            const V R(FMath::Cos(A),FMath::Sin(A),0),S(-R.Y,R.X,0);
            Rod(Bronze,R*32.+Up*179.,R*101.+Up*179.,3.9,12);
            for(double U:{39.,48.,93.,100.})Rod(Lead,R*(U-2)+Up*179.,R*(U+2)+Up*179.,U<40?10.:5.4,16);
            Rod(Bronze,R*37.+Up*142.,R*60.+Up*178.,4.,7);
            for(int K=0;K<12;++K){
                auto Arc=[&](double T){return R*(102.+37.*T)+Up*(179.-88.*T*T);};
                Rod(RailShade,Arc(K/12.),Arc((K+1)/12.),1.12-.027*K,5);
                for(double D:{5.,12.,18.}){
                    auto Wave=[&](int N){return R*(139.+D*FMath::Cos(PI*N/6.))+S*D*FMath::Sin(PI*N/6.)+Up*91.7;};
                    Rod(Haze,Wave(K),Wave(K+1),.42,4);
                }
            }
            for(double D:{-5.,5.})Rod(Lead,R*50.+S*D+Up*106.,R*219.+S*D+Up*106.,1.45,6);
        }
        for(double S:{-1.,1.})Herbs(0.,79.*S,107,31,S>0?334:336);
        Rod(Cap,Up*443.,Up*453.,31.,24);
        struct FSlice{double X,Y,Z,W,B;};
        auto Carve=[&](int Id,const TArray<FSlice>& Course){
            auto Pt=[](FSlice H,int K){const double A=K*PI/8.;return V(H.X+H.W*FMath::Cos(A),H.Y+H.B*FMath::Sin(A),H.Z);};
            for(int J=1;J<Course.Num();++J)for(int K=0;K<16;++K){
                const auto& L=Course[J-1];const auto& H=Course[J];const V Q=Pt(L,K);
                Face(Id,Q,Pt(L,K+1),Pt(H,K+1),Pt(H,K),Q-V(L.X,L.Y,L.Z));
            }
        };
        for(double S:{1.,-1.})Carve(Grey,{{17*S,5,451,8,13},{17*S,7,457,9,15},{16*S,0,462,6,7},{16*S,-3,484,8,9},{14*S,1,498,7,8},{11*S,2,517,12,13},{10*S,0,537,11,14}});
        Carve(Lime,{{0,0,521,20,14},{0,0,540,18,13},{4,0,546,15,13},{6,0,565,24,16},{5,0,575,22,15},{1,0,584,9,10},{-2,1,590,9,12},{-4,1,604,11,12},{-4,0,610,15,14},{-7,-1,617,12,11},{-9,-2,620,.4,.3}});
        Carve(Grey,{{-27,1,452,9,9},{-24,1,476,15,11},{-23,1,495,12,10},{-23,1,505,9,9},{-23,5,513,11,11},{-22,4,520,1,1}});
        Carve(Cap,{{19,0,538,5,6},{35,-1,556,8,8},{31,-2,570,10,10},{20,0,577,8,9},{17,0,580,2,2}});
        Carve(Grey,{{-17,5,518,5,7},{-23,6,552,7,8},{-18,0,574,9,9},{-12,0,578,2,2}});
        Rod(Bronze,V(18,7,552),V(39,3,468),1.9,8); Rod(Lead,V(11,7,539),V(31,7,544),2.4,8);
        Rod(Lime,V(-3,11,600),V(-4,16,595),2.4,7);
    }
    void BundesJets(const TArray<V>& Jets){
        auto* Film=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent"));
        if(!Film || Jets.IsEmpty())return;
        auto* Spray=NewObject<UProceduralMeshComponent>(Host);
        Host->AddInstanceComponent(Spray);
        Spray->SetupAttachment(Host->GetRootComponent());
        Spray->SetMobility(EComponentMobility::Movable);
        Spray->SetRelativeLocation(Jets[0]-Host->GetActorLocation());
        Spray->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Spray->SetGenerateOverlapEvents(false);
        Spray->SetCanEverAffectNavigation(false);
        Spray->SetCastShadow(false);
        Spray->SetCullDistance(10500.f);
        auto* Water=UMaterialInstanceDynamic::Create(Film,Spray);
        Water->SetVectorParameterValue(TEXT("TintColorAndOpacity"),FLinearColor(.68f,.89f,1.f,.53f));
        Water->SetScalarParameterValue(TEXT("OpacityFromTexture"),0.f);
        Spray->SetMaterial(0,Water);
        auto Pump=[Spray,Jets,Points=TArray<V>()]()mutable{
            const bool Initial=Points.IsEmpty();
            if(!Initial && !Spray->WasRecentlyRendered(.35f))return;
            Points.Reset(Jets.Num()*152);
            const double T=Spray->GetWorld()->GetTimeSeconds();
            const V Up=V::UpVector;
            auto Ribbon=[&](V A,V B,V W){Points.Append({A-W,A+W,B+W,B-W});};
            for(int I=0;I<Jets.Num();++I){
                const V Foot=Jets[I]-Jets[0];
                const double Phase=Foot.X*.003+Foot.Y*.005;
                const double Wave=.54+.32*FMath::Sin(T*.94-Phase)+.14*FMath::Sin(T*1.63+I*.93);
                const double H=8.+388.*Wave*Wave;
                const V Peak=Foot+V(3.*FMath::Sin(T*2.+I),1.7*FMath::Cos(T*3.+I),H*.91);
                Ribbon(Foot,Peak,V(1.44,0,0)); Ribbon(Foot,Peak,V(0,1.44,0));
                for(int J=0;J<36;++J){
                    const double Angle=J*2.39996+I,Tau=FMath::Frac(.66*T+J*.618034+I*.143);
                    const V Radial(FMath::Cos(Angle),FMath::Sin(Angle),0.);
                    const double Arc=H*(.85+.023*(J%7));
                    const double Radius=(9.+(J%9)*6.)*(.22+Wave);
                    auto Drop=[&](double S){return Foot+Up*(4.*Arc*S*(1.-S))+Radial*(Radius*S*S)+V(11.*S*S,0,0);};
                    Ribbon(Drop(Tau),Drop(FMath::Min(1.,Tau+.008)),V(-Radial.Y,Radial.X,0)*(.66+.12*(J%5)));
                }
            }
            if(Initial){
                TArray<int32> Tri;
                for(int K=0;K<Points.Num();K+=4)Tri.Append({K,K+1,K+2,K,K+2,K+3});
                Spray->CreateMeshSection(0,Points,Tri,{},{},{},{},false);
            }else Spray->UpdateMeshSection(0,Points,{},{},{},{});
        };
        Spray->RegisterComponent(); Pump();
        FTimerHandle Timer;
        Host->GetWorld()->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(Spray,MoveTemp(Pump)),.04f,true);
        UE_LOG(LogTemp,Display,TEXT("SL_BUNDESPLATZ slabs=3600 jets=%d"),Jets.Num());
    }
    // Both buildings are attached to the measured setbacks of the square.
    void Bundesbanken(){
        Frame(V(-52877,-5650,0),V(-52873,-4427,0));
        Box(Stone,-225,225,-8,318,4234,4398);
        for(int K=0;K<8;++K)Box(Stone,-225,225,318+36*K,354+36*K,4234,4384-14*K);
        for(double S:{-1.,1.}){
            Box(Stone,S*251-26,S*251+26,0,330,4230,4426);
            Box(Stone,S*251-26,S*251+26,330,610,4230,4338);
            Block(S*251,287,4641,8,8,226);
        }
        if(!FApp::CanEverRender())return;
        // Round heads with recessed glass, individual voussoirs and recessed rectangular upper sashes.
        auto Light=[&](double X,double D,double B,double H,double R,double Rise,bool Lattice,bool Bright){
            const int Id=Bright?LitRoom:Lattice?DeepGlass:Glass;
            const int Trim=Lattice?Forged:Canvas;
            auto Panel=[&](int M,double L,double W,double Y,double Low,double High){
                Face(M,V(L,Y,Low),V(W,Y,Low),V(W,Y,High),V(L,Y,High),V::RightVector);
            };
            Panel(Id,X-R,X+R,D+6,B,H+.5);
            Box(PaleStone,X-R-18,X+R+18,D,D+36,B-15,B);
            for(double S:{-1.,1.}){
                const double U=X+S*(R+7.);
                Box(Cap,U-7,U+7,D,D+24,B,H+2);
            }
            if(Rise>0.){
                auto Arc=[&](double I,double Margin,double Y){
                    const double A=PI*(I/12.-.5);
                    return V(X+(R+Margin)*FMath::Sin(A),D+Y,H+(Rise+Margin)*FMath::Cos(A));
                };
                for(int I=0;I<12;++I){
                    const V A=Arc(I,0,6),C=Arc(I+1,0,6);
                    Face(Id,A,C,V(C.X,C.Y,H-.1),V(A.X,A.Y,H-.1),V::RightVector);
                    Face(Cap,A,C,C+V(0,18,0),A+V(0,18,0),-V::UpVector);
                    Face(I%3?Cap:PaleStone,Arc(I,0,24),Arc(I+1,0,24),Arc(I+1,14,24),Arc(I,14,24),V::RightVector);
                }
                for(double U:{-.5,0.,.5})Box(Trim,X+U*R-3,X+U*R+3,D+7,D+17,H,H+Rise*FMath::Sqrt(1.-U*U));
                Box(Cap,X-11,X+11,D+2,D+32,H+Rise-4,H+Rise+26);
            }else Box(PaleStone,X-R-17,X+R+17,D,D+29,H,H+14);
            const int N=Lattice?6:2;
            for(int K=1-N;K<N;++K){
                const double U=X+K*R/N;
                Panel(Trim,U-2.2,U+2.2,D+12,B,H);
            }
            for(double Z:{B+(H-B)*.65,H-3})Box(Trim,X-R,X+R,D+7,D+15,Z-3,Z+3);
            ++Windows;
        };
        // SNB. Projecting triplet, two single bays and two recessed pairs.
        for(int I=-4;I<=4;++I){
            const int K=FMath::Abs(I);
            const double X=(I<0?-1.:1.)*(K<=1?420.*K:K==2?902.:K==3?1355.:1712.);
            const double D=K<=1?10.:K==2?19.:I<0?-129.:-135.;
            const double L=K<=1?210.:K==2?274.:178.;
            Box(Masonry,X-L,X+L,D-21,D,4225,6252);
            for(int J=0;J<14;++J){
                const double Z=4270.+J*47.;
                Box(Grey,X-L,X+L,D,D+1.4,Z,Z+2.1);
            }
            for(double Z:{4398.,4929.,5889.})Box(Cap,X-L-1,X+L+1,D+1,D+51,Z-21,Z);
            if(!I){
                Light(0,D,4399,4710,127,125,true,false);
                for(double S:{-1.,1.}){
                    Box(Bronze,S*63-62,S*63+62,D+12,D+27,4402,4488);
                    Rod(Brass,V(14*S,D+23,4530),V(14*S,D+23,4610),3.6);
                }
            }else if(K==1){
                Light(X,D,4461,4670,63,0,true,false);
                Rod(Cap,V(X,D,4776),V(X,D+35,4776),62,20);
                Rod(Louvres,V(X,D+34,4776),V(X,D+39,4776),47,20);
            }else{
                Light(X,D,4461,4695,101,111,true,false);
                Box(Louvres,X-68,X+68,D+3,D+9,4314,4368);
            }
            Light(X,D,5030,5258,90,69,false,I==-3);
            Light(X,D,5492,5710,86,0,false,I==2);
            Light(X,D,5964,6134,98,59,false,false);
            for(int J=-3;J<=3;++J)Box(Cap,X+23*J-4,X+23*J+4,D+8,D+26,4934,5018);
            if(K>1)Box(Cap,X-L-3,X+L+3,D-8,D+76,6246,6282);
        }
        for(double X:{-626.,-210.,210.,626.}){
            Rod(Cap,V(X,49,4952),V(X,49,5724),41,18);
            for(int J=-3;J<=3;++J){
                const double A=J*.408;
                const V Q(X+41*FMath::Sin(A),49+41*FMath::Cos(A),5002);
                Rod(Lime,Q,Q+V(0,0,678),2.3,5);
            }
            for(double Z:{4931.,4960.,5692.,5720.})Rod(PaleStone,V(X,49,Z),V(X,49,Z+22),54,16);
            for(double S:{-1.,1.})Rod(Cap,V(X+S*36,65,5709),V(X+S*36,112,5709),17,16);
        }
        Box(Cap,-685,685,3,108,5734,5866);
        Box(PaleStone,-699,699,6,135,5865,5898);
        Letter(TEXT("SCHWEIZERISCHE NATIONALBANK"),V(0,112,5801),59,FColor(47,42,36));
        auto Crown=[](int I,double R,double Y){
            const double A=PI*(I/32.-.5);
            return V((613.+R)*FMath::Sin(A),Y,6278.+(378.+R)*FMath::Cos(A));
        };
        for(int J=0;J<32;++J){
            const V A=Crown(J,0,82),B=Crown(J+1,0,82);
            Face(Cap,A,B,Crown(J+1,-32,82),Crown(J,-32,82),V::RightVector);
            Face(PaleStone,A,B,Crown(J+1,0,-11),Crown(J,0,-11),V::UpVector);
            Face(Grey,Crown(J,-32,82),Crown(J+1,-32,82),Crown(J+1,-32,7),Crown(J,-32,7),-V::UpVector);
            Rod(Cap,Crown(J,-92,22),Crown(J+1,-92,22),8,6);
            const V T=Crown(J,-53,35);
            Box(Cap,T.X-9,T.X+9,5,66,T.Z-11,T.Z+11);
        }
        for(double S:{-1.,1.}){
            Box(Cap,615*S-24,615*S+24,-3,80,5897,6281);
            Rod(Cap,V(237*S,35,6243),V(0,35,6310),14);
            const double X=251*S;
            Rod(Forged,V(X,287,4414),V(X,287,4842),8,8);
            Rod(Forged,V(X,287,4426),V(X,287,4484),22,14);
            for(double Z:{4800.,4936.})Rod(Forged,V(X,287,Z),V(X,287,Z+13),29,14);
            Rod(Linen,V(X,287,4812),V(X,287,4938),19,8);
            for(double U:{-21.,21.})Rod(Forged,V(X+U,298,4813),V(X+U,298,4938),2.8,5);
            Rod(Forged,V(X,287,4948),V(X,287,4975),6,7);
        }
        for(int J=0;J<24;++J){
            const V D(FMath::Cos(PI*J/12.),0,FMath::Sin(PI*J/12.)),C(0,35,6397);
            Rod(Cap,C+D*86.,C+D*(J%2?110.:126.),6.,5);
        }
        Rod(PaleStone,V(0,1,6397),V(0,51,6397),88.,24);
        Rod(Glass,V(0,50,6397),V(0,57,6397),70.,24);
        Box(Canvas,-3,3,55,62,6327,6467);
        Rod(Forged,V(0,-65,6627),V(0,-65,7240),4,7);
        // Cantonal bank. Two flanks set 4.35 m back from the projected banking hall.
        Frame(V(-62200.5,-6401,0),V(-62415.5,-8723,0));
        Box(Cap,-1165,1165,-21,6,4200,6051);
        for(double S:{-1.,1.}){
            Box(Masonry,1512*S-343,1512*S+343,-465,-412,4195,6075);
            for(double U:{1340.,1678.}){
                const double X=U*S;
                Light(X,-412,4327,4609,102,0,false,false);
                Light(X,-412,4779,4998,85,84,false,false);
                for(double Z:{5249.,5606.})Light(X,-412,Z,Z+208,67,0,false,U>1600 && Z>5500);
            }
            Box(PaleStone,1512*S-355,1512*S+355,-462,-333,6046,6099);
            Box(Cap,1133*S-31,1133*S+31,-441,77,4198,6023);
        }
        for(int I=-2;I<=2;++I){
            const double X=I*388.;
            Box(Recess,X-124,X+124,6,15,4202,4622);
            for(double S:{-1.,1.}){
                Box(DeepGlass,X+S*59-57,X+S*59+57,15,18,4240,4613);
                Box(Bronze,X+S*119-4,X+S*119+4,13,42,4230,4622);
                Box(PaleStone,X+S*150-26,X+S*150+26,5,56,4203,4661);
                if(!I)Box(Brass,X+S*13-3,X+S*13+3,17,26,4323,4430);
            }
            Box(Forged,X-122,X+122,16,28,4518,4527);
            if(I)Box(Louvres,X-105,X+105,18,24,4281,4371);
            Light(X,8,4786,5182,113,0,false,I==-1);
            Light(X,8,5291,5301,109,105,false,false);
            Light(X,8,5622,5813,59,0,false,false);
            for(double U:{-39.,39.})Box(PaleStone,X+U-6,X+U+6,14,36,4786,5186);
        }
        for(double Z:{4659.,4746.,5527.,5970.}){
            Box(Cap,-1169,1169,2,87,Z-23,Z+1);
            Box(PaleStone,-1183,1183,2,106,Z+1,Z+18);
        }
        for(int I=-5;I<=5;I+=2){
            const double X=194.*I;
            Box(Cap,X-55,X+55,7,67,4760,5477);
            for(double J:{-38.,38.})Box(PaleStone,X+J-6,X+J+6,67,74,4782,5443);
            Box(Lime,X-65,X+65,6,89,5439,5477);
        }
        // The eight statue positions are indicated by stone cartouches.
        for(double X:{-1102.,-970.,-582.,-194.,194.,582.,970.,1102.}){
            Box(PaleStone,X-54,X+54,6,103,5545,5582);
            Box(Cap,X-38,X+38,4,67,5582,5801);
            for(double S:{-1.,1.}){
                Rod(Lime,V(X,70,5597),V(X+S*38,70,5738),9,6);
                Rod(Cap,V(X+S*38,70,5738),V(X,70,5832),11,6);
            }
            Rod(PaleStone,V(X,61,5763),V(X,82,5763),32,16);
        }
        for(int J=-21;J<=21;++J)Box(PaleStone,J*54-10,J*54+10,6,86,5919,5949);
        Box(Grey,-1172,1172,-10,83,6033,6058);
        for(double X:{-1027.,0.,1027.}){
            Box(PaleStone,X-64,X+64,-42,70,5985,6100);
            Rod(Canvas,V(X,13,6094),V(X,13,6817),5,7);
        }
        Letter(TEXT("B   E   K   B       B   C   B   E"),V(0,15,4701),33,FColor(47,43,36));
        Box(Vermilion,-197,-164,7,20,4685,4719);
    }
    void Bundesplatz(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-61461,-7255,0),V(-58778,-7585,0));
        auto P=[](double X,double Y,double H){return V(X,Y,SLRegion::FederalDatum(X,Y)+H);};
        auto Slab=[&](int Id,double X,double Y,double R,double D,double H){
            Face(Id,P(X,Y,H),P(R,Y,H),P(R,D,H),P(X,D,H),V::UpVector);
        };
        Slab(Lead,0,0,6060,3660,.24);
        for(int I=0;I<60;++I){
            double X=30.+100.*I,Y=30.+60.*I;
            for(double Edge:{0.,3630.})Slab(Cap,X+.5,Edge,X+99.5,Edge+30.,.57);
            for(double Edge:{0.,6030.})Slab(Cap,Edge,Y+.5,Edge+30.,Y+59.5,.57);
            for(int J=0;J<60;++J){
                const double D=30.+60.*J;
                const int Id=((I/2*17+J/2*29+I/2*(J/2))%23==3)?Lime:Grey;
                Slab(Id,X+.47,D+.42,X+99.53,D+59.58,.56);
                for(int K=0;K<4;++K){
                    auto& Tex=Parts[Id].UV.Last(K);
                    if(I%2)Tex.X=.02*X-Tex.X;
                    if(J%2)Tex.Y=.02*D-Tex.Y;
                    auto& Tangent=Parts[Id].T.Last(K);
                    if(I%2)Tangent.TangentX*=-1.;
                    if((I+J)%2)Tangent.bFlipTangentY=!Tangent.bFlipTangentY;
                }
            }
        }
        for(double X:{0.,6030.})for(double Y:{0.,3630.})Slab(Cap,X,Y,X+30,Y+30,.57);
        for(int K=1;K<=5;++K){
            const double X=416.*K;
            Slab(Recess,X-2.4,30,X+2.4,3630,.74);
            for(double S:{-1.,1.})Slab(Alloy,X+S*2.-.4,30,X+S*2.+.4,3630,.88);
            for(int J=0;J<36;++J)Slab(Lead,X-2.4,30.+J*100.,X+2.4,34.+J*100.,.86);
        }
        for(int K=0;K<45;++K){
            auto Bend=[&](double T,double Offset,double H){return P(1856.+1052.*T-198.*T*T+Offset,189.+3020.*T,H);};
            auto Band=[&](int Id,double W,double Gap,double H){
                const double A=(K+Gap)/45.,B=(K+1.-Gap)/45.;
                Face(Id,Bend(A,-W,H),Bend(A,W,H),Bend(B,W,H),Bend(B,-W,H),V::UpVector);
            };
            Band(Lead,11.,0.,1.04); Band(Alloy,9.,.009,1.22); Band(Honey,5.8,.012,1.38);
        }
        TArray<V> Jets;
        for(int I=-2;I<=2;++I){
            const int Num=I?5:6;
            for(int J=0;J<Num;++J){
                const V A=P(1142.+I*338.,1875.+(J-(Num-1)*.5)*(1350./(Num-1)),.98);
                Rod(Lead,A-V(0,0,.4),A,16.,24); Rod(Alloy,A,A+V(0,0,.20),12.,24);
                Rod(Honey,A+V(0,0,.20),A+V(0,0,.36),8.,18); Rod(Recess,A+V(0,0,.36),A+V(0,0,.54),4.,16);
                Jets.Add(At(A+V(0,0,.6)));
            }
        }
        BundesJets(Jets);
    }
    void Parliament()
    {
        for(int Wing=0;Wing<2;++Wing)
        {
            if(!Wing) Frame(V(-54948,-2294,4285),V(-56386,-2118,4285));
            else Frame(V(-59126,-1781,4285),V(-60564,-1606,4285));
            Box(Grey,0,Span,-6,29,-45,92);
            for(double H:{510.,1190.,1960.}){
                Box(Cap,0,Span,-10,38,H,H+35);
                Box(Grey,-12,Span+12,-10,57,H+35,H+54);
            }
            for(int I=0;I<5;++I){
                const double X=(I+.5)*Span/5.;
                Sash(X,9,169,134,247,7,false); Sash(X,9,666,151,369,8,false); Sash(X,9,1370,151,357,7,false);
            }
        }
        Frame(V(-56488,-2710,4288),V(-59171,-2380,4288));
        const double C=Span*.5;
        for(int I=0;I<5;++I) Box(Stone,0,Span,-16,244-I*35,-65,12+I*14);
        for(int I=0;I<10;++I) Box(Cap,0,Span,-10,32,71+59*I,126+59*I);
        for(double X:{C-520,C,C+520}){
            Box(Recess,X-163,X+163,28,40,68,652); Box(Oak,X-143,X+143,39,44,69,436);
            for(int J=-2;J<=2;++J) Box(Brass,X+J*65-3,X+J*65+3,44,48,73,430);
            Box(Glass,X-160,X+160,40,44,435,630); Arch(X,83,430,163,164,36,654);
            for(double S:{-1.,1.}) Box(Grey,X+S*173-11,X+S*173+11,40,91,69,430);
            Sash(X,20,859,254,632,8,false); Sash(X,20,1642,254,269,7,false);
        }
        for(double S:{-1.,1.}){
            const double X=C+S*1110;
            for(double Z:{190.,860.,1470.}) Sash(X,36,Z,158,318,7,false);
            Box(Vermilion,X-105,X+105,62,72,1212,1422);
            Box(Canvas,X-19,X+19,72,74,1245,1389); Box(Canvas,X-72,X+72,72,74,1298,1336);
        }
        for(double Z:{664.,1990.,2232.}){
            Box(Grey,-24,Span+24,-12,229,Z,Z+42); Box(Cap,-39,Span+39,-12,252,Z+42,Z+69);
        }
        for(int I=-3;I<=3;I+=2){
            const double X=C+I*260;
            Box(Stone,X-107,X+107,0,180,68,664); Box(Grey,X-103,X+103,0,227,726,836);
            Rod(Lime,V(X,137,830),V(X,137,1875),72,18);
            for(double Z:{831.,865.,1827.,1863.}) Rod(Grey,V(X,137,Z),V(X,137,Z+27),86,18);
            Box(Cap,X-101,X+101,0,237,1885,1992);
        }
        Box(Lime,0,Span,-8,180,2056,2231);
        Letter(TEXT("C U R I A    C O N F O E D E R A T I O N I S    H E L V E T I C A E"),V(C,188,2145),71,FColor(247,207,112));
        for(double S:{-1.,1.}){
            Rod(Grey,V(C,69,2842),V(C+S*(C+27),69,2290),41,8);
            Rod(Cap,V(C,63,2749),V(C+S*1115,63,2290),14,8);
        }
        // Profiles in centimetres, from the Swiss buildings survey in this frontage frame.
        struct FCourse { double Z,RX,RY; };
        const FCourse Roof[]={{4190,1138,1005},{4230,1140,1010},{4426,1051,955},{4495,985,890},{4522,986,890},{4873,929,846},{4893,929,846},{5112,795,738},{5330,592,545},{5479,291,292},{5512,289,290}};
        const FCourse Tower[]={{5478,288,291},{5520,270,270},{5838,270,270},{5890,233,233},{5994,194,194},{6073,133,133},{6115,16,16}};
        const FCourse SideRoof[]={{3324,469,451},{3368,469,451},{3657,446,427},{3782,382,366},{3859,292,281},{3942,147,144},{3969,105,102},{4000,14,14}};
        auto Shell=[&](double X,double Y,const FCourse* Profile,int32 Num,bool Round,bool Main){
            constexpr int32 N=32;
            auto Pt=[&](const FCourse& P,int J){
                const double A=J*2.*UE_PI/N,U=FMath::Cos(A),W=FMath::Sin(A);
                const double S=Round?1.:1.027/FMath::Pow(FMath::Pow(U,8.)+FMath::Pow(W,8.),.125);
                return V(X+S*P.RX*U,Y+S*P.RY*W,P.Z);
            };
            for(int I=1;I<Num;++I) for(int J=0;J<N;++J){
                const V A=Pt(Profile[I-1],J),B=Pt(Profile[I-1],J+1),D=Pt(Profile[I],J),E=Pt(Profile[I],J+1);
                const int32 Id=Round&&I==2?DeepGlass:((J%4==0)?CopperShade:Copper);
                Face(Id,A,B,E,D,A-V(X,Y,A.Z));
                if(J%2==0) Rod(Round?Brass:CopperShade,A,D,Main?11.:6.,5);
                if(I==1 || (Main && (I==4||I==6||I==Num-1)) || (Round&&I==2))
                    Rod(I==1?CopperShade:Brass,D,E,Main?14.:7.,5);
            }
        };
        Shell(1356,-2794,Roof,UE_ARRAY_COUNT(Roof),false,true);
        Shell(1356,-2794,Tower,UE_ARRAY_COUNT(Tower),true,false);
        for(double ArcX:{3701.,-985.}) Shell(ArcX,-5759,SideRoof,UE_ARRAY_COUNT(SideRoof),false,false);
        Rod(Brass,V(1356,-2794,6090),V(1356,-2794,6180),19,16);
        Box(Brass,1343,1369,-2806,-2782,6160,6275);
        Box(Brass,1302,1410,-2806,-2782,6210,6235);
        Box(Lime,470,2242,-1845,-1797,3186,4209);
        for(double H:{3193.,3342.,4106.,4171.}) Box(Grey,442,2270,-1850,-1740,H,H+33);
        for(int J=-2;J<=2;++J){
            const double X=1356+J*336;
            Box(Recess,X-110,X+110,-1799,-1789,3412,4044);
            Box(DeepGlass,X-94,X+94,-1791,-1784,3430,4026);
            Arch(X,-1722,3918,109,129,62,4091);
            for(int K=-1;K<=1;++K) Box(Brass,X+K*49-5,X+K*49+5,-1785,-1779,3430,4015-FMath::Abs(K)*31);
            for(double H:{3606.,3800.,3914.}) Box(Brass,X-100,X+100,-1786,-1776,H,H+10);
            for(double S:{-1.,1.}){
                const double U=X+S*136;
                Rod(Grey,V(U,-1761,3373),V(U,-1761,4099),24,12);
                Box(Cap,U-32,U+32,-1802,-1720,4052,4106);
            }
        }
        for(int I=0;I<42;++I) Box(Grey,I*64+6,I*64+39,146,221,2197,2232);
    }
    // Measured deck centre lines from the 0.5 m DSM, local centimetres. Structural detail is illustrative.
    // Feather the abutments into the surveyed crossfall without altering the surrounding DEM.
    // Coordinates at the outer lip are absolute LN02 heights in the regional reference.
    void Apron(bool End,double Shift,double Slope,double Width,double Curb,double DeckZ,double Step,
               double Left,double Middle,double Right,int Finish){
        const double U=End?Span:0.,X=U+(End?180.:-180.);
        auto Point=[&](double D,double H,bool Ground){
            const double Station=Ground?X:U;
            return V(Station,D+Shift+Slope*Station,H-Origin.Z);
        };
        for(double Side:{-1.,1.}){
            const double Edge=Side<0?Left:Right;
            auto Ramp=[&](double L,double R,double Z,double A,double B,int Id){
                const V Q=Point(L*Side,Z,false),T=Point(R*Side,Z,false);
                const V J=Point(R*Side,B,true),K=Point(L*Side,A,true);
                Face(Id,Q,T,J,K,V::UpVector);
                if(Id==Slate && Finish==Asphalt){
                    const V Lift(0,0,.32);Face(Asphalt,Q+Lift,T+Lift,J+Lift,K+Lift,V::UpVector);
                }
            };
            const double AtKerb=FMath::Lerp(Middle,Edge,Curb/Width);
            Ramp(0,Curb,DeckZ,Middle,AtKerb,Finish==Asphalt?Slate:Stone);
            if(Width>Curb){
                Ramp(Curb,Width,DeckZ+Step,AtKerb,Edge,Finish==Asphalt?Stone:Slate);
                const V Foot=Point(Curb*Side,DeckZ,false),Tip=Point(Curb*Side,AtKerb,true);
                Face(Grey,Foot,Tip,Tip+V(0,0,.025),Foot+V(0,0,Step),V(0,-Side,0));
            }
        }
    }
    // The surveyed toll houses define the shifted axis. Clear span follows the channel.
    void Nydegghof(){
        // Local +X towards the Stalden, +Y towards the church.
        Frame(V(38300,-23500,1594),V(37300,-23600,1594));
        const V Up=V::UpVector,Fwd=V::RightVector;
        auto Level=[](double U){return 511.+.025*U;};
        auto Q=[&](double U,double Y,double D=0.){return V(U,Y,Level(U)+D);};
        Face(Stone,Q(-1830,-245),Q(1830,-245),Q(1830,220),Q(-1830,220),Up);
        Face(Stone,Q(-1830,-245),Q(1830,-245),Q(1830,-330,-19),Q(-1830,-330,-19),Up);
        Face(Stone,V(-1830,220,-65),V(1830,220,-65),Q(1830,220),Q(-1830,220),Fwd);
        for(double S:{-1.,1.}){
            const double U=1830*S;
            Face(Stone,V(U,-245,-65),V(U,220,-65),Q(U,220),Q(U,-245),V(S,0,0));
        }
        auto Guard=[&](V A,V B){
            const V L=A+Up*26.,R=B+Up*26.,W=Fwd*24.;
            const V Mid=(L+R)*.5+Up*30.;
            Block(Mid.X,Mid.Y,Mid.Z,(R-L).Size()*.5,3.,40.,R-L);
            Face(Stone,A,B,R,L,-Fwd);
            Face(Cap,L,R,R+W,L+W,Up);
            Rod(Forged,L+Up*69.,R+Up*69.,2.9);
            Rod(Forged,L+Up*37.,R+Up*37.,1.8);
            for(int32 K=0;K<=4;++K){
                const V P=FMath::Lerp(L,R,K/4.);
                Rod(Forged,P,P+Up*69.,2.5);
            }
        };
        for(double S:{-1.,1.}){
            const double H=Level(1364*S);
            auto Plinth=[&](int32 Material,double A,double B,double Lo,double Hi,double Z0,double Z1){
                Box(Material,S<0?-B:A,S<0?-A:B,Lo,Hi,Z0,Z1);
            };
            Guard(Q(0,196),Q(1364*S,196));
            Face(Stone,Q(0,220),Q(1364*S,220),Q(1364*S,220,26),Q(0,220,26),Fwd);
            for(int32 K=0;K<6;++K){
                const double X=S*(85.+210.*K);
                Box(Stone,X-13,X+13,189,224,Level(X)+24,Level(X)+99);
                Box(Cap,X-17,X+17,186,227,Level(X)+98,Level(X)+105);
            }
            Plinth(Stone,1644,1830,220,445,-65,H+85);
            Plinth(Cap,1639,1835,217,450,H+85,H+98);
            Plinth(Slate,1364,1644,220,420,-65,H);
            Plinth(Slate,724,884,220,420,-65,H*.5);
            Plinth(Stone,1364,1644,420,444,-65,H);
            Face(Stone,V(S*1364,444,H),V(S*1644,444,H),V(S*1644,444,H+26),V(S*1364,444,H+26),Fwd);
            Guard(V(S*1364,420,H),V(S*1644,420,H));
            Plinth(Stone,724,884,420,445,-65,H*.5+80);
            Plinth(Cap,717,891,416,450,H*.5+80,H*.5+92);
            auto Flight=[&](double Lower,double Z0){
                const int32 Steps=S<0?15:16;
                const V A(S*(Lower+480.),320,Z0+H*.5),B(S*Lower,320,Z0);
                const V Mid=(A+B)*.5+Up*3.,W=Fwd*100.;
                Block(Mid.X,Mid.Y,Mid.Z,(A-B).Size()*.5+1,101,4,B-A);
                for(int32 K=0;K<Steps;++K){
                    const V L=FMath::Lerp(A,B,double(K)/Steps),R=FMath::Lerp(A,B,double(K+1)/Steps);
                    const V Lip=R+Up*(L.Z-R.Z);
                    Face(K%5?Grey:Concrete,L-W,L+W,Lip+W,Lip-W,Up);
                    Face(Cap,Lip-W,Lip+W,R+W,R-W,B-A);
                }
                Face(Cap,V(B.X,220,-65),V(B.X,420,-65),B+W,B-W,B-A);
                Guard(A+W,B+W);
                const V C=A+Fwd*124.,D=B+Fwd*124.;
                Face(Stone,V(C.X,444,-65),V(D.X,444,-65),D+Up*26.,C+Up*26.,Fwd);
                Face(Stone,V(A.X,420,-65),V(B.X,420,-65),B+W,A+W,-Fwd);
            };
            Flight(244,0); Flight(884,H*.5);
            Plinth(Stone,225,263,415,449,-65,86);
            Plinth(Cap,221,267,413,453,86,97);
            Plinth(Stone,161,199,221,417,-65,485);
            Plinth(Cap,154,206,215,424,485,496);
            Rod(Forged,V(180*S,415,409),V(180*S,492,409),3.);
            Rod(Bronze,V(180*S,490,410),V(180*S,490,393),4.);
            Rod(Honey,V(180*S,490,393),V(180*S,490,375),9.,14);
        }
        Arch(0,417,208,161,159,193,484);
        Box(Masonry,-160,160,222,225,-34,207);
        Box(Stone,-156,156,238,413,-60,41);
        Box(Cap,-160,160,236,416,41,47);
        Box(DeepGlass,-147,147,247,403,47,49);
        Rod(Bronze,V(0,224,147),V(0,310,147),6.);
        Rod(Bronze,V(0,307,148),V(0,307,131),5.);
        Rod(ClearPane,V(0,307,132),V(0,307,48),1.6);
    }
    void Nydegg(FBuilder& Road){
        const V A(41000,-21900,2037),B(58000,-20200,1977);
        Frame(A,B); Road.Frame(A,B);
        const double Len=Span;
        auto P=[&](double X,double Y,double H){return V(X,Y-195.+.004*X,H-60.*X/Len);};
        const V Up(0,0,1);
        auto Course=[&](int M,double L,double R,double Y,double D,double Z,double H){
            const double Lo=FMath::Min(Y,D),Hi=FMath::Max(Y,D);
            const V Q=P(L,Lo,Z),T=P(R,Lo,Z),U=P(R,Hi,Z),W=P(L,Hi,Z),K=Up*(H-Z);
            Face(M,Q,T,U,W,-Up); Face(M,Q+K,T+K,U+K,W+K,Up);
            Face(M,W,U,U+K,W+K,V(0,1,0)); Face(M,Q,T,T+K,Q+K,V(0,-1,0));
            Face(M,Q,W,W+K,Q+K,V(-1,0,0)); Face(M,T,U,U+K,T+K,V(1,0,0));
        };
        Apron(false,-195.,.004,745,350,2037,8,2024,2031,2020,Stone);
        Apron(true,-195.,.004,745,350,1977,8,1956,1967,1955,Stone);
        Road.Face(Stone,P(0,-350,0),P(Len,-350,0),P(Len,350,0),P(0,350,0),Up);
        Face(Cap,P(0,-350,-47),P(Len,-350,-47),P(Len,350,-47),P(0,350,-47),-Up);
        for(const FVector2D& Q:{FVector2D(3530,4675),FVector2D(6325,7730),FVector2D(12320,13725),FVector2D(15375,16520)}){
            Course(Stone,Q.X,Q.Y,-647,647,-2700,-46);
            Course(Cap,Q.X-12,Q.Y+12,-657,657,-2560,-2079);
            Course(Grey,Q.X-16,Q.Y+16,-663,663,-2090,-2055);
        }
        for(double X:{7450.,12600.})for(double S:{-1.,1.}){
            for(int K=0;K<36;++K){
                const double Z=-2055.+K*55.;
                Course(K%4?Lime:Cap,X-97,X+97,645*S,683*S,Z,Z+53.);
            }
            Course(Grey,X-112,X+112,642*S,702*S,-77,-46);
        }
        auto Vault=[&](double Centre,double R,double Rise,double W,int N){
            const double Band=R>1000.?148.:88.;
            auto Ring=[&](double I,double Y,double Pad){
                const double T=PI*I/N;
                return P(Centre-(R+Pad)*FMath::Cos(T),Y,-282.-Rise+(Rise+Pad)*FMath::Sin(T));
            };
            for(int K=0;K<N;++K){
                const V Front=Ring(K,-W,0),Next=Ring(K+1,-W,0);
                const V In(FMath::Cos(PI*(K+.5)/N),0,-FMath::Sin(PI*(K+.5)/N));
                Face(Stone,Front,Next,Ring(K+1,W,0),Ring(K,W,0),In);
                for(double S:{-1.,1.}){
                    const double Y=W*S,J=(W+3)*S;
                    const V F=Ring(K,Y,0),G=Ring(K+1,Y,0),Normal(0,S,0);
                    Face(Stone,F,G,P(G.X,Y,-45),P(F.X,Y,-45),Normal);
                    const double L=K+.019,H=K+.981,T=Band+(K==N/2?15.:0.);
                    const V C=Ring(L,J,T),D=Ring(H,J,T);
                    Face(K%7?Grey:Lime,Ring(L,J,0),Ring(H,J,0),D,C,Normal);
                    Face(Cap,C,D,Ring(H,Y,T),Ring(L,Y,T),-In);
                    Face(Grey,Ring(L,J,0),Ring(H,J,0),Ring(H,Y,0),Ring(L,Y,0),In);
                }
            }
        };
        Vault(5500,825,825,647,39); Vault(10025,2295,1800,542,97); Vault(14550,825,825,647,39);
        for(double S:{-1.,1.}){
            for(double X=0.;X<Len;X+=156.)Course(Cap,X,FMath::Min(Len,X+155.),350*S,373*S,0,8.55);
            for(double X=1015.;X<Len-60.;X+=1410.){
                Course(Recess,X,X+53.,329*S,347*S,.1,.8);
                for(int K=0;K<9;++K)Course(Lead,X+K*6.,X+K*6.+2.,329*S,347*S,.8,1.1);
            }
            auto Walk=[&](double L,double R,double W,bool Wall){
                Course(Slate,L,R,S*350.,W*S,-46.5,8.);
                if(!Wall)return;
                Course(Stone,L,R,S*(W-50.),W*S,7.8,87.);
                const int CountX=FMath::RoundToInt((R-L)/144.);
                for(int K=0;K<CountX;++K){
                    const double U=L+(R-L)*K/CountX,T=L+(R-L)*(K+1)/CountX;
                    Course(K%5?Grey:Lime,U+.55,T-.55,S*(W-51.),S*(W+1.),9,34);
                    Course(K%7?Grey:Cap,U+.55,T-.55,S*(W-51.),S*(W+1.),35,67);
                    Course(K%4?Cap:Grey,U+.45,T-.45,S*(W-53.),S*(W+3.),68,88);
                }
                Course(Grey,L,R,S*(W-66.),S*(W+8.),-27.,-20.);
                Course(Cap,L,R,S*(W-66.),S*(W+12.),-19.,-6.);
                const int Qty=FMath::RoundToInt((R-L)/101.);
                for(int I=0;I<Qty;++I){
                    const double X=L+(R-L)*(I+.5)/Qty;
                    auto Profile=[&](double Offset,int K){
                        constexpr double D[]={-68,-50,-46,-28,-8,2},H[]={-108,-102,-80,-66,-58,-27};
                        return P(X+Offset,S*(W+D[K]),H[K]);
                    };
                    for(int K=0;K<5;++K){
                        Face(Cap,Profile(-14,K),Profile(14,K),Profile(14,K+1),Profile(-14,K+1),V(0,S,-.3));
                        for(double J:{-14.,14.}){
                            V F=Profile(J,K),G=Profile(J,K+1);
                            const double Y=P(F.X,S*(W-72.),0).Y;
                            Face(Grey,F,G,V(G.X,Y,G.Z),V(F.X,Y,F.Z),V(J,0,0));
                        }
                    }
                }
            };
            Walk(0,3817,745,false); Walk(3817,7730,705,true);
            Walk(7730,12320,600,true); Walk(12320,16227,705,true); Walk(16227,Len,745,false);
            for(double X:{7720.,12330.})Course(Stone,X-10,X+10,S*550.,S*656.,8,87);
            for(double X:{7450.,12600.}){
                Course(Cap,X-87,X+87,S*629.,S*721.,7,105); Course(Grey,X-91,X+91,S*625.,S*725.,105,120);
            }
        }
        for(double Y:{-209.,-144.,144.,209.})Rod(Lead,P(0,Y,565),P(Len,Y,565),1.24,5);
        Rod(Lead,P(0,0,606),P(Len,0,606),1.2,5);
        for(double X:{3980.,7450.,12600.,16040.})for(double S:{-1.,1.}){
            Rod(Alloy,P(X,S*678.,84),P(X,S*678.,682),8.,10);
            Rod(Zinc,P(X,S*678.,87),P(X,S*678.,135),11.,14);
            Rod(Lead,P(X,S*678.,637),P(X,0,606),1.4,5);
            for(double Y:{144.,209.})Rod(Lead,P(X,S*Y,565),P(X,S*Y,606.+Y*.046),1.5,5);
        }
        for(double X:{2210.,5600.,10025.,14450.}){
            Rod(Bronze,P(X,0,606),P(X,0,577),2.8,6); Rod(Lead,P(X,0,571),P(X,0,580),24.,16);
            Rod(Linen,P(X,0,564),P(X,0,571),18.,16);
        }
        const V Datum=Origin,E=Along,F=Out;
        auto Zoll=[&](double L,double Y,double R,double D,double Z,double H){
            Frame(Datum+E*L+F*Y+Up*(Z-Datum.Z),Datum+E*R+F*D+Up*(Z-Datum.Z));
            const double C=Span*.5;
            Box(Cap,0,Span,-2,18,-9,39);Box(Lime,0,Span,0,19,39,45);
            Box(Cap,-9,Span+9,0,29,H-33,H-22);
            for(double X=12;X<Span;X+=32.)Box(Lime,X-8,X+8,0,27,H-48,H-33);
            for(double X:{24.,Span-24.,C-138.,C+138.})for(int K=0;K<12;++K){
                const double Q=45.+K*(H-80.)/12.;
                Box(K%4?Lime:Cap,X-20,X+20,-1,14,Q,Q+(H-80.)/12.-1.3);
            }
            for(double X:{C-277.,C,C+277.}){
                const bool Door=X==C;
                const double Spring=Door?261.:243.,W=Door?78.:59.,Base=Door?0.:104.;
                Box(Door?Pine:DeepGlass,X-W,X+W,1,5,Base,Spring+W);
                Arch(X,20,Spring,W,W,12,Spring+W+34);
                for(double J:{-1.,1.}){
                    const double T=X+(W+10)*J;
                    Box(Cap,T-10,T+10,0,24,Base,Spring);
                    if(!Door){
                        const double Q=X+(W+45)*J;
                        Box(WornWood,Q-24,Q+24,0,18,Base,Spring);
                        for(int K=0;K<15;++K)Box(Grey,Q-20,Q+20,18,19,Base+6+K*9,Base+8+K*9);
                    }
                }
                Box(Canvas,X-2,X+2,5,9,Base,Spring+W);
                Box(Canvas,X-W,X+W,5,9,Spring-4,Spring);
                for(int K=1;K<=5;++K)Rod(Chalk,V(X,8,Spring),V(X+W*FMath::Cos(K*PI/6.),8,Spring+W*FMath::Sin(K*PI/6.)),1.4,5);
                if(!Door)Box(Cap,X-W-17,X+W+17,-1,31,Base-12,Base);
                else Box(Pine,X-W,X+W,5,21,-3,46);
            }
        };
        Zoll(3817,559,2904,558,2033,466); Zoll(2910,-920,3824,-919,2033,466);
        Zoll(17136,613,16227,600,1986,489); Zoll(16235,-862,17150,-866,1986,489);
        Origin=Datum; Along=E; Out=F; Span=Len;
    }
    void Felsenburg(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Skin=[&](double L){
            Box(Chalk,0,L,-1,4,320,2055);
            Box(Masonry,0,L,3,6,318,427);
            for(double X:{35.,L-35.}){
                Box(Lime,X-35,X+35,3,9,339,2010);
                Box(Cap,X-10,X+10,8,17,1834,1960);
                Box(Lime,X-17,X+17,8,24,1880,1965);
                for(int J=-2;J<=2;++J)Rod(Cap,V(X+J*8,21,1921),V(X+J*8,36,1970),4,6);
            }
            Box(Cap,0,L,3,38,1962,1982);
            Box(Lime,0,L,2,51,1982,2040);
            Box(Cap,0,L,2,67,2040,2052);
            Box(Chalk,0,L,1,81,2052,2080);
            Rod(Zinc,V(0,86,2080),V(L,86,2080),6,8);
        };
        Frame(V(54979,-31669,0),V(54558,-30942,0));Skin(840);
        Rod(Forged,V(432,-430,3056),V(432,-430,3172),3.2,8);
        Rod(Zinc,V(432,-430,3124),V(432,-430,3141),9,14);
        const double Sills[]={422,704,992,1271,1558,1831};
        for(int K=0;K<6;++K)for(double X:{197.,420.,643.}){
            const bool Door=K==0 && X==420.;
            const double Z=Door?359.:Sills[K],H=Sills[K]+(K==5?111.:166.);
            Box(Cap,X-58,X+58,4,18,Z-7,H+13);
            Box(Recess,X-46,X+46,17,19,Z,H);
            Box(K%2?Glass:DeepGlass,X-40,X+40,18,20,Z+4,H-5);
            Box(Canvas,X-2,X+2,19,23,Z,H);
            for(int J=1;J<3;++J){const double B=Z+(H-Z)*J/3.;Box(Canvas,X-40,X+40,20,22,B-1,B+1);}
            if(Door){Box(WornWood,X-45,X+45,18,25,Z,442);Box(Brass,X+23,X+38,19,29,460,464);}
            else Box(Grey,X-65,X+65,16,32,Z-13,Z-4);
        }
        Rod(Zinc,V(819,15,350),V(819,15,2042),5,8);
        Frame(V(55792,-31271,0),V(55024,-31747,0));Skin(904);
        for(int K=0;K<5;++K){
            const double Z=596.+K*287.;
            Box(Zinc,436,468,4,17,Z,Z+201);
            Box(DeepGlass,443,461,16,18,Z+3,Z+197);
            Box(Lead,450,454,17,20,Z,Z+201);
        }
        for(double X:{227.,677.})for(double Z:{925.,1341.,1757.}){
            const double R[]={56,47,42,33,29,21,16,.02},Y[]={5,24,17,17,11,11,6,6};
            const int32 C[]={Lime,Cap,Grey,Lead,Cap,Lead,Recess};
            auto P=[&](int I,int J){const double A=J*PI/10.;return V(X+R[I]*FMath::Cos(A),Y[I],Z+1.24*R[I]*FMath::Sin(A));};
            for(int I=0;I<7;++I)for(int J=0;J<20;++J)
                Face(C[I],P(I,J),P(I,J+1),P(I+1,J+1),P(I+1,J),V::RightVector);
        }
    }
    void Altenberg(){
        if(!FApp::CanEverRender())return;
        const V F=V::RightVector,U=V::UpVector;
        auto Panel=[&](int Id,double X,double D,double Z,double W,double H){
            Face(Id,V(X-W,D,Z),V(X+W,D,Z),V(X+W,D,Z+H),V(X-W,D,Z+H),F);
        };
        auto Pane=[&](double X,double Z,bool Pair){
            Box(Cap,X-56,X+56,2,10,Z-6,Z+150);
            Panel(DeepGlass,X,12,Z,46,140);
            Panel(Canvas,X,14,Z,3,140);Panel(Canvas,X,15,Z+94,46,5);
            Box(Masonry,X-62,X+62,4,22,Z-11,Z-5);
            if(Pair)for(double S:{-1.,1.}){
                const double A=X+S*81;
                Box(GreenCedar,A-23,A+23,3,12,Z,Z+141);
                for(int J=1;J<10;++J)Panel(Pine,A,14,Z+14*J,20,3);
            }
        };
        // Altenbergstrasse 9. Retain the surveyed hip and 1.2 m soffit.
        Frame(V(43486,-42137,0),V(45277,-41466,0));
        Box(Chalk,0,Span,-4,4,-162,862);
        Box(Masonry,1,Span-1,3,7,-165,-16);
        Box(Cap,0,Span,2,13,222,234);
        for(int K=-3;K<=3;++K){
            const double X=956+K*256;
            Pane(X,300,true);Pane(X,591,true);
            if(FMath::Abs(K)>=2){Pane(X,32,false);continue;}
            Panel(DeepGlass,X,10,-23,93,124);
            for(double S:{-1.,1.})Box(Masonry,X+S*101-8,X+S*101+8,3,17,-30,102);
            auto Rim=[&](int I,double D,double R){double A=PI*(I/12.-.5);return V(X+R*FMath::Sin(A),D,102+R*FMath::Cos(A));};
            for(int J=0;J<12;++J){
                V A=Rim(J,10,93),B=Rim(J+1,10,93);
                Face(DeepGlass,V(A.X,10,101),A,B,V(B.X,10,101),F);
                Face(Masonry,Rim(J,17,93),Rim(J+1,17,93),Rim(J+1,17,109),Rim(J,17,109),F);
            }
            Panel(Chalk,X,13,-20,3,211);Panel(Chalk,X,14,95,93,7);
        }
        Rod(Zinc,V(-110,121,794),V(2035,125,794),7);
        for(double X:{26.,1885.}){
            Rod(Zinc,V(X,17,-80),V(X,17,775),5);
            Rod(Zinc,V(X,17,775),V(X,122,794),5);
        }
        for(double X:{690.,956.,1222.}){
            Box(Oak,X-72,X+72,-312,-68,915,1080);
            Panel(Glass,X,-66,946,54,116);
            Panel(Chalk,X,-64,946,3,116);Panel(Chalk,X,-63,1020,54,5);
            Face(Oak,V(X-72,-67,1080),V(X+72,-67,1080),V(X+1,-67,1123),V(X-1,-67,1123),F);
            for(double S:{-1.,1.})Face(Terracotta,V(X,-48,1125),V(X+S*87,-48,1077),V(X+S*87,-315,1077),V(X,-351,1125),U);
        }
        Frame(V(48102,-39968,0),V(49171,-38936,0));
        Box(Chalk,0,Span,-4,4,-140,676);
        for(int K=0;K<6;++K){Pane(128+246*K,275,false);Box(Oak,9+244*K,20+244*K,3,14,4,532);}
        Box(Oak,0,Span,2,17,233,253);
        Rod(Zinc,V(-113,207,530),V(1481,186,530),7);
        Frame(V(49437,-38768,0),V(49993,-38192,0));
        Box(Masonry,0,Span,-3,4,-285,228);
        Box(Oak,0,Span,-3,5,226,611);
        for(int K=0;K<25;++K)Panel(Bronze,16+32*K,7,232,1.6,331);
        for(double X:{15.,400.,785.})Box(Oak,X-9,X+9,2,16,212,559);
        Box(Cap,0,Span,2,14,204,220);
    }
    void Untertor(FBuilder& R){
        const V A(46667,-30377,410),B(54167,-31777,410);
        Frame(A,B); R.Frame(A,B);
        auto Deck=[&](double L,double H,double Z){
            R.Face(Stone,V(L,-370,Z),V(H,-370,0),V(H,370,0),V(L,370,Z),V::UpVector);
        };
        Apron(false,0,0,370,370,382,0,369,361,366,Stone);
        Deck(0,1120,-28); Deck(1120,Span,0);
        Box(Stone,1119,Span,-370,370,-58,-1);
        for(double X:{2220.,4120.,6020.})Arch(X,365,-593,X==4120.?750.:700.,356,730,-57);
        for(double X:{3145.,5095.})Box(Stone,X-225,X+225,-388,388,-940,-56);
        Box(Stone,1119,1520,-370,370,-910,-56); Box(Stone,6720,Span,-370,370,-910,-56);
        for(double S:{-1.,1.}){
            const V Lip(0,S*370,-28),Toe(-180,S*370,S<0?-41.:-44.);
            const V Abut(1120,S*370,0),Drop(0,0,56),Side(0,S,0);
            Face(Masonry,Toe,Lip,Lip-Drop,Toe-Drop,Side);
            Face(Masonry,Lip,Abut,Abut-Drop,Lip-Drop,Side);
            const double Y=S*361;
            Box(Cap,1120,7390,Y-14,Y+14,-3,9);
            Box(Grey,1120,7390,S*239-7,S*239+7,.1,2);
            Block(4255,Y,51,3135,4,55);
            auto Vt=[&](double X,double Z){return V(X,Y,Z);};
            for(double Z:{13.,77.,106.})Rod(Forged,Vt(1120,Z),Vt(7390,Z),Z>90?3.6:2.1,6);
            for(int I=0;I<330;++I){
                double X=1120.+I*19.;
                Rod(Forged,Vt(X,9),Vt(X,77),I%8?1.1:2.4,4);
                for(double D:{-1.,1.})Rod(Forged,Vt(X,77),Vt(X+9.5*D,106),1.,4);
            }
            double X=S>0?3145.:5095.;
            V T=Vt(X,380); Rod(Alloy,Vt(X,8),T,5,8);
            for(int J=1;J<=14;++J){
                const double F=J*PI/14.; V Q(X,Y-S*71*(1.-FMath::Cos(F)),380.+93*FMath::Sin(F));
                Rod(Lead,T,Q,3.1,6); T=Q;
            }
            Rod(Lead,T,T-V(0,0,8),21,16); Rod(Linen,T-V(0,0,8),T-V(0,0,26),12,16);
        }
    }
    void Kornbruecke(){
        Frame(V(-29631,-31080,0),V(-28296,-37080,0));
        auto H=[](double X){return 3973.+.047*FMath::Min(350.,X)+.0286*FMath::Max(0.,X-350.);};
        auto P=[&](double X,double Y,double Z){return V(X,Y,H(X)+Z);};
        auto Track=[](double X){return 170.-30.*FMath::Min(1.,X/2019.);};
        auto Walk=[](double X){return FMath::Min(1.,X/350.)*9.+.1;};
        constexpr double Nodes[]={0.,350.,2019.,5950.,18748.5,19400.};
        for(int I=1;I<6;++I){
            const double A=Nodes[I-1],B=Nodes[I];
            auto Band=[&](int Id,double Y,double D,double W,double Z){
                Face(Id,P(A,Y-W,Z),P(B,D-W,Z),P(B,D+W,Z),P(A,Y+W,Z),V::UpVector);
            };
            Band(Slate,0,0,400,0); Band(Asphalt,0,0,400,.34);
            Face(Concrete,P(A,-642,-43),P(B,-642,-43),P(B,642,-43),P(A,642,-43),-V::UpVector);
            for(double S:{-1.,1.}){
                const double Y=S*642.,L=S*400.,G=S*633.;
                const V U=P(A,L,Walk(A)),W=P(B,L,Walk(B)),J=P(B,Y,Walk(B)),K=P(A,Y,Walk(A)),Up(0,0,.38);
                Face(Stone,U,W,J,K,V::UpVector);
                Face(Concrete,U+Up,W+Up,J+Up,K+Up,V::UpVector);
                Face(Grey,U,W,P(B,L,0),P(A,L,0),V(0,-S,0));
                Face(Concrete,K,J,P(B,Y,-43),P(A,Y,-43),V(0,S,0));
                for(double T:{-50.,50.}){
                    Band(Forged,S*Track(A)+T,S*Track(B)+T,8,.73);
                    Band(Alloy,S*Track(A)+T,S*Track(B)+T,3,1.29);
                }
                Rod(Lead,P(A,S*Track(A),566),P(B,S*Track(B),566),1.25,5);
                const V R=P(A,G,Walk(A)),Q=P(B,G,Walk(B)),M=(Q+R)*.5;
                Block(M.X,G,M.Z+53.,(Q-R).Size()*.5+1.,7,59,Q-R);
                for(double Z:{13.,112.})Rod(Zinc,R+V(0,0,Z),Q+V(0,0,Z),Z>50.?5.:3.,6);
                const int N=FMath::Max(1,FMath::RoundToInt((B-A)/18.));
                for(int J0=0;J0<N;++J0){
                    const V F=FMath::Lerp(R,Q,double(J0)/N);
                    if(J0%12==0){Rod(Zinc,F,F+V(0,0,112),4,4);continue;}
                    const V D(1.6,0,0),T(0,0,112),E(0,0,13);
                    for(double Side:{-1.,1.})Face(Zinc,F-D+E,F+D+E,F+D+T,F-D+T,V(0,Side,0));
                }
                if(I>1){
                    Rod(Zinc,P(A,S*410,82),P(B,S*410,82),5,6);
                    for(double X=A;X<B;X+=265.)Rod(Forged,P(X,S*410,8),P(X,S*410,85),3.8,5);
                }
            }
        }
        if(FApp::CanEverRender())for(double S:{-1.,1.}){
            const double D=S*382.;
            for(int I=2;I<6;++I){
                const double A=Nodes[I-1],B=Nodes[I];
                Rod(BridgeSteel,P(A,D,-132),P(B,D,-132),13,6);
                const int N=FMath::CeilToInt((B-A)/230.);
                for(int J=0;J<N;++J){
                    const double X=A+(B-A)*J/N,L=A+(B-A)*(J+1)/N;
                    Rod(Zinc,P(X,D,-42),P(X,D,-132),7,4);
                    Rod(Zinc,P(X,D,J%2?-132:-43),P(L,D,J%2?-43:-132),7,4);
                    if(S>0. && !(J%2))Rod(Forged,P(X,-D,-62),P(X,D,-62),13,5);
                }
            }
            auto Arc=[&](double A,double B,double Rise,double Web,int N){
                auto Rib=[&](int I,double Z){
                    const double T=double(I)/N;
                    return P(A+(B-A)*T,D,Z-145.-Rise*FMath::Square(2.*T-1.));
                };
                for(int I=0;I<N;++I){
                    for(double Z:{0.,-Web})Rod(BridgeSteel,Rib(I,Z),Rib(I+1,Z),17,6);
                    Rod(Forged,Rib(I,I%2?-Web:0.),Rib(I+1,I%2?0.:-Web),10,5);
                    if(!(I%2))Rod(Zinc,Rib(I,0),Rib(I,-Web),9,4);
                    const V Q=Rib(I,0);
                    if(S>0. && !(I%4)){
                        Rod(Forged,Q,Q-V(0,2.*D,0),14,6);
                        Rod(Forged,Q,Rib(I+4,0)-V(0,2.*D,0),7,5);
                    }
                    if(!I || I%8 || I==N/2)continue;
                    const V Top=P(Q.X,D,-115);
                    for(double L:{-43.,43.})Rod(Zinc,Q+V(L,0,-70),Top+V(L,0,0),13,6);
                    for(int J=0;J<5;++J){
                        const V T(J%2?43.:-43.,0,0);
                        Rod(Forged,FMath::Lerp(Q,Top,J*.2)+T,FMath::Lerp(Q,Top,(J+1)*.2)-T,7,4);
                    }
                }
            };
            Arc(2140.,5670.,806.,92.,24);
            Arc(6210.,18488.5,2960.,206.,64);
            for(double X:{842.,3290.,5320.,7690.,10060.,12430.,14800.,17170.,19030.}){
                const double Y=S*601.;
                Rod(Forged,P(X,Y,8),P(X,Y,627),6.7,8);
                Rod(Zinc,P(X,Y,8),P(X,Y,71),12.,8);
                Rod(Lead,P(X,Y,592),P(X,0,575),1.5,5);
                Rod(Lead,P(X,S*Track(X),565),P(X,S*Track(X),586),1.8,5);
                if(S>0.){
                    Rod(Forged,P(X,0,575),P(X,0,551),2.,5);
                    Rod(Zinc,P(X,0,544),P(X,0,554),23.,14);
                    Rod(Linen,P(X,0,543),P(X,0,538),17.,14);
                }
            }
        }
        // Mark the bridge threshold on each grade, while retaining the running surface of the rails.
        for(int J=-4;J<=4;++J){
            const double Y=84.*J;
            for(int I=0;I<2;++I){
                const double A=I?350.:102.,B=I?506.:350.;
                Face(TrafficYellow,P(A,Y-21,.56),P(B,Y-21,.56),P(B,Y+21,.56),P(A,Y+21,.56),V::UpVector);
            }
        }
        for(double S:{-1.,1.}){
            const double Y=715.*S,Z=H(395.);
            Block(395,Y,Z+118,123,96,146);
            Box(Masonry,267,524,Y-100,Y+100,Z-81,Z+233);
            for(double K:{48.,104.,161.,218.})Box(Grey,265,526,Y-103,Y+103,Z+K,Z+K+1.7);
            Box(PaleStone,248,542,Y-121,Y+121,Z+232,Z+256);
            for(int J=-4;J<=4;++J)Box(Cap,253,269,Y+J*22-6,Y+J*22+6,Z+206,Z+232);
            Box(Grey,241,549,Y-128,Y+128,Z+256,Z+266);
            Box(Forged,261,267,Y-68,Y+68,Z+157,Z+193);
            const double D=412*S,X=560.;
            for(int I=0;I<7;++I)Rod(I%2?Canvas:Forged,P(X,D,10.+13*I),P(X,D,23.+13*I),10.,8);
            Rod(Zinc,P(X,D,21),P(X,D,304),3.,7);
            Rod(Zinc,P(X,D,274),P(X,D,285),17.,14);
            Rod(Linen,P(X,D,285),P(X,D,307),14.,8);
            if(S>0.){
                Rod(Vermilion,P(X-4,D,227),P(X-8,D,227),36,24);
                Rod(Chalk,P(X-8,D,227),P(X-9,D,227),29,24);
            }
        }
        {
            const V O=Origin,A=Along,N=Out;
            Origin=At(P(550,412,227));Along=N;Out=-A;
            Letter(TEXT("40"),V(0,1,0),27,FColor(22,23,20));
            Origin=O;Along=A;Out=N;
        }
        auto Batter=[&](int Mat,double X,double Y,double A,double B,double L,double W,double R,double T){
            auto Corner=[&](int J,bool Upper){
                return V(X+((J==1 || J==2)?1.:-1.)*(Upper?R:L),Y+(J>=2?1.:-1.)*(Upper?T:W),Upper?B:A);
            };
            for(int J=0;J<4;++J){
                const V C=Corner(J,false),D=Corner((J+1)%4,false);
                Face(Mat,C,D,Corner((J+1)%4,true),Corner(J,true),(C+D)*.5-V(X,Y,A));
            }
        };
        Box(Stone,418,655,-642,642,3130,3941);
        for(int I=2;I<=4;++I){
            const double X=Nodes[I],Z=H(X),Base=I==2?2420.:I==3?-180.:310.;
            const double W=I==2?140.:280.;
            Batter(Stone,X,0,Base,Z-175,W+87,631,W,580);
            Box(Cap,X-W-42,X+W+42,-670,670,Z-202,Z-137);
            Box(Masonry,X-W-12,X+W+12,-643,643,Z-139,Z-42);
            for(double S:{-1.,1.}){
                const double Y=S*734.,D=I==2?85.:116.;
                Batter(Masonry,X,S*618,Z-488,Z-176,D,38,D+46,213);
                Box(Grey,X-D-43,X+D+43,Y-120,Y+120,Z-190,Z-137);
                Box(Masonry,X-D,X+D,Y-102,Y+102,Z-139,Z+132);
                for(double K:{-68.,0.,85.,132.})Box(Cap,X-D-10,X+D+10,Y-113,Y+113,Z+K,Z+K+19);
                if(I==2)continue;
                Batter(Grey,X,Y,Z+150,Z+241,93,93,66,66);
                for(int K=0;K<11;++K){
                    const double R=66.-2.6*K,A=Z+240.+58*K;
                    Batter(Masonry,X,Y,A,A+56,R,R,R-2.5,R-2.5);
                    Box(Grey,X-R+4,X+R-4,Y-R+4,Y+R-4,A+54,A+60);
                }
                Batter(Cap,X,Y,Z+876,Z+934,39,39,1,1);
            }
        }
        for(double X:{0.,19400.})
            Face(Concrete,P(X,-642,-43),P(X,642,-43),P(X,642,0),P(X,-642,0),V(X>0.?1.:-1.,0,0));
        // Keep the playable span inside the northern edge of the installed DEM.
        constexpr double EndX=19200.;
        const double Z=H(EndX);
        Block(EndX,0,Z+373,26,690,389);
        for(double S:{-1.,1.}){
            Block(18920,S*635,Z+361,492,10,405);
            for(double X=18450.;X<=19350.;X+=150.)Rod(Forged,P(X,S*633,8),P(X,S*633,282),5,5);
            for(double K:{145.,208.,276.})Rod(Zinc,P(18450,S*633,K),P(19350,S*633,K),4,5);
        }
        for(int J=-4;J<=4;++J){
            const double Y=156.*J;
            Box(Forged,19194,19206,Y-7,Y+7,Z-2,Z+289);
            Box(Concrete,19162,19238,Y-31,Y+31,Z,Z+33);
            if(J==4)continue;
            for(double D:{0.,1.})Rod(Zinc,V(19202,Y,Z+42+235*D),V(19202,Y+156,Z+277-235*D),3,4);
        }
        Box(Zinc,19195,19206,-634,634,Z+276,Z+287);
        for(double K:{57.,127.,242.})for(int J=0;J<21;++J)
            Box(J%2?Vermilion:Chalk,19179,19196,-630.+60*J,-570.+60*J,Z+K,Z+22+K);
        Box(Forged,19166,19188,-238,238,Z+147,Z+246);
        Frame(At(V(19162,-630,0)),At(V(19162,630,0)));
        Letter(TEXT("KARTENGRENZE"),V(630,0,Z+195),37,FColor(255,242,206));
    }
    void Kirchenfeld(){
        const V A(-26050,500,3793),B(-21528,25200,3216);
        Frame(A,B);
        auto Pt=[&](double X,double Y,double H){return V(X,Y,H+X*(B.Z-A.Z)/Span);};
        constexpr double W=660.;
        auto Strip=[&](int Mat,double Y0,double Y1,double H){Face(Mat,Pt(0,Y0,H),Pt(Span,Y0,H),Pt(Span,Y1,H),Pt(0,Y1,H),V::UpVector);};
        Apron(false,0,0,660,420,3793,8,3781,3782,3789,Asphalt);
        Apron(true,0,0,660,420,3216,8,3187,3204,3186,Asphalt);
        Strip(Slate,-420,420,0); Strip(Asphalt,-420,420,.32);
        Face(Concrete,Pt(0,-W,-56),Pt(Span,-W,-56),Pt(Span,W,-56),Pt(0,W,-56),-V::UpVector);
        for(double S:{-1.,1.}){
            const double Y=S*(W-10),C=S*420;
            Strip(Stone,C,S*W,8); Strip(Concrete,C,S*W,8.36);
            Face(Grey,Pt(0,C,0),Pt(Span,C,0),Pt(Span,C,8),Pt(0,C,8),V(0,-S,0));
            Face(Grey,Pt(0,S*W,-56),Pt(Span,S*W,-56),Pt(Span,S*W,8),Pt(0,S*W,8),V(0,S,0));
            for(double T:{S*170-50,S*170+50}){
                Strip(Bronze,T-8,T+8,.65); Strip(Alloy,T-3,T+3,1.);
                Rod(Alloy,Pt(Span,T,1.),Pt(Span,T,1.)+V(180,0,FMath::Abs(T)>180?-14.:-10.),2.5);
            }
            for(double H:{19.,64.,116.})Rod(Alloy,Pt(0,Y,H),Pt(Span,Y,H),H>100.?5.:3.,8);
            for(double X=0;X<Span;X+=21.){
                const bool Post=FMath::Fmod(X,210.)<1.;
                Rod(Alloy,Pt(X,Y-S*16.,8),Pt(X,Y,116),Post?4.:1.65,4);
            }
            for(int J=0;J<32;++J){double X=Span*(J+.5)/32.;Block(X,Y-S*8.,Pt(X,0,53).Z,Span/64.+1,6,68);}
            Rod(Lead,Pt(0,S*170.,565),Pt(Span,S*170.,565),1.1,5);
            for(double X=710.;X<Span-410.;X+=3080.){
                const double Off=Y-S*24.;
                Rod(Zinc,Pt(X,Off,7),Pt(X,Off,630),6.2,8);
                Rod(Bronze,Pt(X,Off,9),Pt(X,Off,69),12.,8);
                Rod(Lead,Pt(X,Off,590),Pt(X,0,575),1.45,5);
                Rod(Forged,Pt(X,Off,420),Pt(X,Off-S*72.,445),4.,6);
                Rod(Linen,Pt(X,Off-S*72.,411),Pt(X,Off-S*72.,440),16.,14);
                Rod(Forged,Pt(X,Off-S*72.,440),Pt(X,Off-S*72.,450),20.,14);
                Rod(Forged,Pt(X,S*170.,565),Pt(X,S*170.,580),1.8,5);
            }
            const double D=S*405;
            Rod(Alloy,Pt(0,D,-280),Pt(Span,D,-280),18,6);
            for(int I=0;I<96;++I){
                const double X=Span*I/96,E=Span*(I+1)/96;
                for(double H:{-56.,-280.})Rod(Alloy,Pt(X,D,H),Pt(E,D,-336-H),10,4);
            }
            for(double L:{4550.,12750.}){
                auto Bow=[&](int I,double H){double T=I/36.;return Pt(L+7800*T,D,H-2200*FMath::Square(2*T-1));};
                for(int I=0;I<36;++I){
                    for(double H:{-300.,-460.})Rod(Alloy,Bow(I,H),Bow(I+1,H),20,6);
                    Rod(Alloy,Bow(I,I%2?-460:-300),Bow(I+1,I%2?-300:-460),10,4);
                    if(S>0&&I%3==0)Rod(Lead,Bow(I,-340),Bow(I,-340)-V(0,2*D,0),13,6);
                    if(I&&I%6==0&&I!=18){
                        const V P=Bow(I,-300),Q=Pt(P.X,D,-52);
                        for(double X:{-65.,65.}){
                            Rod(Alloy,P+V(X,0,-80),Q+V(X,0,0),16,6);
                            for(int J=0;J<4;++J)Rod(Alloy,FMath::Lerp(P,Q,J*.25)+V(X,0,0),FMath::Lerp(P,Q,(J+1)*.25)-V(X,0,0),8,4);
                        }
                    }
                }
            }
        }
        for(double X:{4350.,12550.,20750.}){
            const double Z=Pt(X,0,-56).Z;
            Box(Stone,X-200,X+200,-478,478,-3900,Z);
            Box(Grey,X-225,X+225,-505,505,Z-110,Z+6);
        }
    }
    // East elevation, aligned to the surveyed gate. Keep the original opening clear.
    // Begin and end at the actual edges of the two facades, including the skew of the side gate.
    void Vault(V A,V B,V C,V D,double Rise,int Bays){
        Frame(V::ZeroVector,V::ForwardVector);
        auto Curve=[&](double T,double I,double Lip){
            const V L=FMath::Lerp(A,C,T),R=FMath::Lerp(B,D,T);
            const double Angle=UE_PI*I/12.;
            const V Offset=(R-L)*.5;
            return (L+R)*.5+(Offset-Offset.GetSafeNormal()*Lip)*FMath::Cos(Angle)+V(0,0,(Rise-Lip)*FMath::Sin(Angle));
        };
        for(int I=0;I<12;++I){
            const V Inside=(Curve(.5,0,0)+Curve(.5,12,0))*.5-Curve(.5,I+.5,0);
            Face(Stone,Curve(0,I,0),Curve(1,I,0),Curve(1,I+1,0),Curve(0,I+1,0),Inside);
            for(int J=0;J<=Bays;++J){
                const double U=FMath::Max(.0,(J-.026)/Bays),W=FMath::Min(1.,(J+.026)/Bays);
                Face(I%3?Cap:Lime,Curve(U,I,6),Curve(W,I,6),Curve(W,I+1,6),Curve(U,I+1,6),Inside);
                for(double T:{U,W})Face(Grey,Curve(T,I,0),Curve(T,I,6),Curve(T,I+1,6),Curve(T,I+1,0),T==U?A-C:C-A);
            }
        }
        for(int J=0;J<Bays;++J){
            const V O=Curve((J+.5)/Bays,6,2);
            Rod(Forged,O,O-V(0,0,18),12.,10);
            Rod(Honey,O-V(0,0,18),O-V(0,0,24),10.,16);
        }
        for(double K:{0.,12.}){
            const V L=Curve(0,K,2),R=Curve(1,K,2);
            Rod(Cap,L,R,7.,6);
            for(double H:{36.,96.,153.,209.,269.})Rod(Grey,L-V(0,0,H),R-V(0,0,H),1.15,4);
        }
    }
    void ClockGates(){
        Vault(V(-31047,-15448,4448),V(-31046,-15193,4448),V(-29664,-15457,4448),V(-29663,-15202,4448),120.,4);
        Vault(V(-60196.5,-18070.9,4598),V(-60246.5,-17694.1,4598),
              V(-59157,-17932.4,4598),V(-59207,-17555.6,4598),76.,3);
        Vault(V(-60232,-17270,4592),V(-60215,-16956,4592),V(-58486,-17037,4592),V(-58512,-16729,4592),85.,5);
    }
    void ClockNumerals(double H,double R,double Y,double W){
        const char* Hours[]={"XII","I","II","III","IIII","V","VI","VII","VIII","IX","X","XI"};
        auto Rad=[&](double A,double D){return V(D*FMath::Sin(A),Y,H+D*FMath::Cos(A));};
        auto Line=[&](V A,V B,double Size){
            const V D=(B-A).GetSafeNormal(),N(-D.Z*Size,0,D.X*Size);
            Face(Brass,A-N,B-N,B+N,A+N,V::RightVector);
        };
        for(int I=0;I<12;++I){
            const double A=I*PI/6.; const V T(FMath::Cos(A),0,-FMath::Sin(A));
            const char* P=Hours[I]; int N=0; while(P[N])++N;
            for(int J=0;J<N;++J){
                const V D=T*((J-(N-1)*.5)*W),B=Rad(A,R)+D,E=Rad(A,R+29.+W*.42)+D;
                if(P[J]=='I')Line(B,E,W*.13);
                else for(double S:{-1.,1.})Line(B-T*(P[J]=='V'?0.:S*W*.42),E+T*(S*W*.42),W*.12);
            }
        }
        constexpr double M=4.87,Hr=(2.*UE_PI+M)/12.;
        Y+=3.;Line(Rad(Hr,-W*2.),Rad(Hr,R*.92),W*.20);
        Y+=1.;Line(Rad(M,-W*1.5),Rad(M,R+W*1.64),W*.13);
    }
#include "SLZytWest.inl"
    void KaefigWest(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-60221.5,-17882.5,0),V(-60288,-17373,0));
        auto Panel=[&](int M,double X,double Y,double Z,double W,double H){
            Face(M,V(X-W,Y,Z),V(X+W,Y,Z),V(X+W,Y,Z+H),V(X-W,Y,Z+H),V::RightVector);
        };
        for(double S:{-1.,1.}){
            for(int J=0;J<10;++J){
                const double Z=4178+42*J;
                Box(J%3==1?Cap:Lime,S*238-45,S*238+45,-1,18,Z,Z+39);
                Panel(J%2?Lime:Cap,S*396,4,Z,110,39);
            }
            for(int J=0;J<26;++J){
                const double W=J%2?42:24;
                Panel(Cap,S*(510-W),5,4906+51*J,W,48);
            }
            const double X=S*207.;
            for(double Z:{4925.,5317.,5659.,5830.}){
                const double H=Z==5659.?109.:175.;
                Box(Cap,X-42,X+42,-1,12,Z-9,Z+H+11);
                Panel(Recess,X,13,Z,27,H);
                for(int J=1;J<7;++J)Panel(Bronze,X,14,Z+J*H/7,27,3);
                Panel(Bronze,X,15,Z,2,H);
                Box(Grey,X-48,X+48,1,24,Z+H,Z+H+12);
            }
            for(int I=0;I<3;++I){
                const double U=S*(134.+126.*I);
                Panel(Recess,U,6,6310,20,117);
                Box(Grey,U-29,U+29,0,27,6427,6437);
                Box(Cap,U+S*60-14,U+S*60+14,2,35,6160,6199);
            }
        }
        for(int I=0;I<15;++I){
            const auto P=[](double J,bool Outer){double A=J*UE_PI/15.;return V((Outer?290.:194.)*FMath::Cos(A),19,4598+(Outer?178.:80.)*FMath::Sin(A));};
            Face(I==7?Cap:Lime,P(I+.03,0),P(I+.97,0),P(I+.97,1),P(I+.03,1),V::RightVector);
        }
        for(double Z:{4780.,4877.,5642.,6196.,6283.,6530.}){
            Box(Cap,-536,521,-2,32,Z,Z+14);Box(Grey,-544,529,-1,44,Z+14,Z+21);
        }
        for(double X:{-359.,-244.,-117.,117.,244.,359.})Rod(Oxblood,V(X,4,5136),V(X,117,5201),5,5);
        for(double S:{-1.,1.})Face(CopperShade,V(-403,0,5280),V(403,0,5280),V(403,129,5198),V(-403,129,5198),V::UpVector*S);
        Box(Bronze,-404,404,125,132,5193,5203);
        Box(Cap,-112,112,-3,13,4930,5132);
        Rod(Brass,V(0,13,5034),V(0,19,5034),71,20);
        Rod(Oxblood,V(0,19,5034),V(0,22,5034),57,20);
        for(double S:{-1.,1.})Rod(Brass,V(S*46,23,5063),V(-S*46,23,5005),5,5);
        Rod(Brass,V(0,0,6097),V(0,47,6097),157,48);
        Rod(Recess,V(0,47,6097),V(0,48,6097),151,48);
        Rod(Brass,V(0,48,6097),V(0,49,6097),103,40);
        Rod(Vermilion,V(0,49,6097),V(0,50,6097),99,40);
        ClockNumerals(6097,110,51,14);
        Rod(Brass,V(0,54,6097),V(0,57,6097),9,14);
        Frame(V(-59838,-18002,0),V(-59879,-17686,0));
        for(double X:{99.,219.})Panel(Recess,X,4,7325,52,233);
        Box(Bronze,0,Span,0,14,7570,7669);
        Letter(TEXT("1643"),V(160,16,7620),66,FColor(221,173,74));
    }
    void Zytglogge()
    {
        Frame(V(-29663.5,-15328.5,0),V(-29668,-16035,0));
        Arch(0,11,4448,130,122,9,4614);
        Box(Cap,-193,562,1,10,4614,5056);
        Box(Chalk,-488,488,1,9,5080,6324);
        for(double Z:{4603.,5056.,5081.,6314.,6368.}){
            const double L=Z<5100.?-192.:-660.;
            Box(Cap,L,660,1,36,Z,Z+18); Box(Grey,L,660,3,50,Z+18,Z+25);
        }
        for(double S:{-1.,1.}){
            const double X=S*145.;
            Box(Cap,X-14,X+14,1,16,4015,4450);
            Box(Grey,X-16,X+16,1,21,4416,4431); Box(Grey,X-16,X+16,1,21,4051,4101);
            for(int I=0;I<15;++I){
                const double Z=5110.+I*80.;
                Box(I%2?Grey:Cap,S*520.-69,S*520.+69,2,I%2?16.:24.,Z,Z+76);
            }
            const double W=S*162.;
            Box(Cap,W-45,W+45,9,19,6124,6230); Box(Recess,W-34,W+34,19,22,6134,6218);
            Box(Grey,W-3,W+3,22,25,6134,6218);
            for(int I=0;I<13;++I){double U=S*(17.+I*46.); Box(Cap,U-9,U+9,2,41,6334,6371);}
        }
        auto Dial=[&](double X,double Z,double Y,double R,int Mat){
            Rod(Mat,V(X,Y-1,Z),V(X,Y,Z),R,R>90.?72:24);
        };
        auto Gold=[&](V A,V B,double R){
            const V D=(B-A).GetSafeNormal(),N(-D.Z*R,0,D.X*R);
            Face(Brass,A-N,B-N,B+N,A+N,V::RightVector);
        };
        constexpr double H=5710.;
        auto Rad=[&](double A,double R,double Y){return V(R*FMath::Sin(A),Y,H+R*FMath::Cos(A));};
        Dial(0,H,10,258,Brass); Dial(0,H,11,250,Recess);
        Dial(0,H,12,194,Brass); Dial(0,H,13,189,DeepGlass);
        for(int I=0;I<60;++I){
            double A=I*PI/30.; Gold(Rad(A,187,14),Rad(A,I%5?182.:165.,14),I%5?1.1:2.9);
        }
        ClockNumerals(H,201,15,24);
        for(int I=0;I<12;++I){
            const double A=I*PI/6.+PI/12.;
            Dial(238*FMath::Sin(A),H+238*FMath::Cos(A),15,4,Brass);
        }
        constexpr double Hour=(2.*UE_PI+4.87)/12.;
        V Sun=Rad(Hour,156,20);
        for(int I=0;I<12;++I){
            double A=I*PI/6.; V Ray(FMath::Sin(A),0,FMath::Cos(A));
            Gold(Sun,Sun+Ray*(I%2?24.:32.),2.6); Gold(V(0,21,H),Rad(A,I%2?22.:37.,21),3.8);
        }
        Dial(Sun.X,Sun.Z,21,17,Brass); Dial(0,H,22,14,Brass);
        // Static astrolabe, offset zodiac and projecting bell gallery.
        constexpr double Z0=4822.;
        Dial(0,Z0,11,131,Brass); Dial(0,Z0,12,125,Recess);
        Dial(0,Z0,13,108,Oxblood); Dial(0,Z0,14,89,RailBlue);
        Dial(-9,Z0+14,15,72,Brass); Dial(-9,Z0+14,16,67,DeepGlass); Dial(-9,Z0+14,17,51,CopperShade);
        for(int I=0;I<24;++I){
            double A=I*PI/12.; V D(FMath::Sin(A),0,FMath::Cos(A));
            Gold(V(0,18,Z0)+D*110.,V(0,18,Z0)+D*122.,2.4);
            if(I%2==0)Gold(V(-9,19,Z0+14),V(-9,19,Z0+14)+D*68.,1.35);
        }
        Gold(V(-74,20,Z0-86),V(73,20,Z0+85),2.2);
        Dial(57,Z0+66,21,10,Brass); Dial(-13,Z0-22,21,10,Recess);
        Box(Recess,166,282,10,21,4718,5014);
        for(double X:{169.,279.})Rod(Brass,V(X,54,4712),V(X,54,5011),4.5);
        for(double Z:{4712.,4810.,4956.,5010.}){
            Box(Bronze,155,293,10,68,Z-7,Z+5); Box(Brass,153,295,9,70,Z+5,Z+8);
        }
        for(double Z:{4756.,4885.,4984.}){
            Rod(Brass,V(224,42,Z+9),V(224,42,Z+19),12,14);
            Rod(Bronze,V(224,42,Z-12),V(224,42,Z+9),21,16);
            Rod(Brass,V(224,42,Z-16),V(224,42,Z-12),25,16);
        }
    }
    void Zaehringer(bool bVenner,bool bJustice=false,int Other=0)
    {
        Frame(V(-19500,-15300,3796),V(-19500,-15400,3796));
        struct FCut {double H,X,Y,R,D;};
        auto Carve=[&](int Mat,std::initializer_list<FCut> Cuts,int N=14){
            auto P=[&](FCut Q,int K){double A=(K+.5)*2.*PI/N;
                return V(Q.X+Q.R*FMath::Cos(A),Q.Y+Q.D*FMath::Sin(A),Q.H);};
            auto L=*Cuts.begin();
            for(auto It=Cuts.begin()+1;It!=Cuts.end();++It){
                for(int I=0;I<N;++I){
                    double A=(I+1)*2.*PI/N;
                    Face(Mat,P(L,I),P(L,I+1),P(*It,I+1),P(*It,I),V((It->H-L.H)*FMath::Cos(A),(It->H-L.H)*FMath::Sin(A),L.R-It->R));
                }
                L=*It;
            }
        };
        auto Band=[&](int Mat,double R,double Z,double S,double H,int N=8){Carve(Mat,{{Z,0,0,R,R},{H,0,0,S,S}},N);};
        if(Other==2){
            // Kreuzgassbrunnen, lobed bowl and a four-sided festooned obelisk.
            Frame(V(2100,-15800,3405),V(2200,-15813,3405));
            Carve(Stone,{{-29,0,0,231,184},{9,0,0,231,184},{9,0,0,149,103},{23,0,0,139,89},
                         {32,0,0,172,115},{55,0,0,196,139},{84,0,0,201,146}},48);
            Carve(Lime,{{81,0,0,201,146},{87,0,0,210,154},{96,0,0,211,155},{100,0,0,185,130},{74,0,0,179,123}},48);
            Carve(Ridge,{{87,0,0,184,129},{87,0,0,1,1}},48);
            for(int I=0;I<44;++I){
                const double A=I*2.*PI/44.,U=FMath::Cos(A),D=FMath::Sin(A);
                Carve(Cap,{{24,146*U,99*D,5,5},{49,180*U,127*D,15,14},
                           {72,194*U,141*D,13,13},{84,195*U,141*D,8,8}},8);
            }
            Block(0,0,48,191,72,54);Block(0,0,48,136,125,54);Block(0,0,48,78,144,54);
            Block(0,0,274,38,38,190);
            Band(Grey,78,67,78,118,4);Band(Zinc,81,118,60,136,4);Band(Cap,58,136,55,199,4);
            Band(Zinc,62,199,77,211,4);Band(Grey,78,211,78,225,4);Band(Cap,77,225,68,232,4);
            Band(Grey,56,232,22,454,4);Band(Lime,24,454,26,461,4);
            Band(Brass,18,461,12,474,16);Band(Copper,12,474,23,498,16);Band(Brass,24,498,20,509,16);
            Band(Cap,20,509,4,517,16);
            Carve(Brass,{{517,0,0,4,4},{519,0,0,6,6},{523,0,0,7,7},{527,0,0,5,5},{530,0,0,.4,.4}},12);
            for(int I=0;I<4;++I){
                const V D=FRotator(0,I*90.,0).Vector(),T(-D.Y,D.X,0);
                auto Garland=[&](int K,int J){
                    const double A=PI*J/10.,H=425-47*K-22*FMath::Sin(A);
                    return D*(41.1-.1083*(H-232))+T*(FMath::Cos(A)*(10.+K*2.2))+V(0,0,H);
                };
                for(int K=0;K<4;++K)for(int J=0;J<10;++J)Rod(Bronze,Garland(K,J),Garland(K,J+1),2.35,5);
                Rod(Cap,D*33.+V(0,0,258),D*41.+V(0,0,258),22.,16);
                Rod(Lime,D*41.+V(0,0,258),D*44.+V(0,0,258),17.,16);
                for(int J=0;J<16;++J){
                    const double A=J*UE_PI/8.;
                    const V U=T*FMath::Cos(A)+V::UpVector*FMath::Sin(A);
                    const V W=V::UpVector*FMath::Cos(A)-T*FMath::Sin(A);
                    const V P=D*44.8+V(0,0,258)+U*13.;
                    Face(Brass,P-W*2.4-U*1.4,P+U*1.8,P+W*2.4+U*1.4,P-U*1.8,D);
                }
                if(I%2){
                    Herbs(0,D.Y*94,93,44,I*12);
                    for(int J=-5;J<=5;++J)Rod(J%2?Vermilion:Canvas,T*(J*10)+D*98.+V(0,0,98),T*(J*10)+D*105.+V(0,0,117+J%3*3),5.,14);
                    continue;
                }
                Rod(Lead,D*29.+V(0,0,169),D*101.+V(0,0,169),5.,8);
                Rod(Brass,D*93.+V(0,0,169),D*105.+V(0,0,169),7.,12);
                Rod(Bronze,D*43.+V(0,0,122),D*82.+V(0,0,169),3.,7);
                auto Jet=[&](double Tm){return D*(105.+27.*Tm)+V(0,0,169.-82.*Tm*Tm);};
                for(int K=0;K<10;++K)Rod(RailShade,Jet(K*.1),Jet((K+1)*.1),1.3,5);
            }
            return;
        }
        if(bVenner){
            Frame(V(5100,-20700,3270),V(5113,-20601,3270));
            auto Base=[&](int M,double W,double D,double Z,double H){Box(M,-W,W,-D,D,Z,H);};
            Base(Stone,176,142,-27,8); Base(Cap,160,125,8,21);
            Carve(Grey,{{21,0,0,209,163},{32,0,0,211,166},{78,0,0,226,180},{86,0,0,236,191},{94,0,0,236,191},{94,0,0,199,157},{65,0,0,188,147}},4);
            Base(Ridge,140,110,67,79); Base(Lime,27,27,77,318);
            Base(Grey,29,29,318,325); Base(Copper,30,30,325,356);
            Base(Brass,37,37,356,364); Base(RailShade,39,39,364,378); Base(Oxblood,43,43,378,386);
            Block(0,0,44,158,126,50); Block(0,0,237,27,27,150); Block(0,0,467,24,20,80);
            for(double S:{-1.,1.}){
                for(int I=-2;I<=2;++I){
                    Rod(Brass,V(I*11,31*S,326),V(I*14,37*S,357),3,7);
                    Rod(Brass,V(31*S,I*11,326),V(37*S,I*14,357),3,7);
                }
                Rod(Forged,V(26*S,0,142),V(89*S,0,142),4.,14);
                Rod(Forged,V(27*S,0,117),V(74*S,0,142),2.4);
                auto Jet=[&](double T){return V((89+20*T)*S,0,142-63*T*T);};
                for(int K=0;K<8;++K)Rod(RailShade,Jet(K/8.),Jet((K+1)/8.),1.2,5);
                Herbs(0,82*S,79,32,84);
                for(int I=-5;I<=5;++I)Rod(Vermilion,V(I*9,84*S,90),V(I*9,84*S,102+(I*I)%7),5,14);
                double X=S*17;
                Carve(Oxblood,{{386,X,7,10,18},{394,X,9,11,18},{402,X,0,8,8},{434,X,0,12,11}});
                Carve(Alloy,{{419,X,0,12,12},{433,X,3,13,15},{459,X*.79,0,14,16}});
            }
            Carve(Alloy,{{441,0,0,24,21},{454,0,1,27,21},{469,0,1,20,18},{495,0,4,31,24},{505,0,2,28,19},{514,0,3,14,13}});
            Band(Oxblood,27,457,24,467,18); Band(Brass,25,465,24,469,18);
            Carve(Bronze,{{508,0,6,10,9},{523,0,6,14,16},{537,0,4,13,13}});
            Carve(Forged,{{506,0,15,3,5},{518,0,12,15,12},{525,0,12,14,8}});
            Carve(Lead,{{534,0,4,20,19},{539,0,4,18,19},{550,0,4,11,12},{554,0,4,1,1}});
            Rod(Brass,V(0,4,552),V(0,4,558),5,14);
            for(double S:{-1.,1.}){
                Rod(Alloy,V(23*S,3,496),V(41*S,10,478),11,14);
                Rod(Alloy,V(41*S,10,478),V(S<0?-42:24,24,460),9,14);
            }
            Rod(Forged,V(20,24,467),V(73,-12,389),3.5,14);
            Rod(Brass,V(15,25,450),V(40,25,464),2.4,14);
            Rod(Oxblood,V(-42,24,410),V(-42,24,640),2,14);
            Rod(Brass,V(-42,24,639),V(-42,24,647),3.5,14);
            Box(Vermilion,-42,30,23,25,564,634);
            for(double S:{-1.,1.}){
                double Y=24+1.4*S;
                Face(Brass,V(-42,Y,634),V(-23,Y,634),V(30,Y,583),V(30,Y,564),V(0,S,0));
                Face(Brass,V(-42,Y,634),V(30,Y,564),V(11,Y,564),V(-42,Y,615),V(0,S,0));
            }
            return;
        }
        if(Other==1)Frame(V(-10400,-15500,3634),V(-10400,-15400,3634));
        if(bJustice)Frame(V(17400,-18900,3049),V(17500,-18930,3049));
        Band(Stone,189,-32,189,10);Band(Stone,189,10,159,10);
        Band(Cap,159,10,159,24);Band(Grey,159,24,148,33);
        Band(Stone,148,33,148,79);Band(Cap,148,79,158,87);
        Band(Grey,158,87,158,96);Band(Lime,158,96,134,96);
        Band(Cap,134,96,134,69);Band(Ridge,134,81,1,81);
        Block(0,0,44,140,58,52);Block(0,0,44,58,140,52);Block(0,0,44,100,100,52);
        Block(0,0,239,24,24,147); Block(0,0,467,31,28,84);
        for(int I=0;I<8;++I){
            V D=FRotator(0,I*45.,0).Vector();
            for(double S:{-1.,1.})Rod(Grey,D*137.+V(-D.Y,D.X,0)*S*49.+V(0,0,33),D*137.+V(-D.Y,D.X,0)*S*49.+V(0,0,79),2.2,5);
        }
        Band(Grey,35,76,35,163,16);Band(Cap,35,163,24,179,16);
        Band(Copper,24,179,32,191,16);Band(Brass,32,191,23,206,16);
        Band(Other==1?Pine:Oxblood,23,206,21,324,20);
        for(int I=0;I<12;++I){
            V D=FRotator(0,I*30.,0).Vector();
            Rod(Brass,D*23.+V(0,0,205),D*22.+V(0,0,264),2.7,6);
            Rod(Vermilion,D*22.+V(0,0,264),D*21.+V(0,0,324),2.7,6);
            Rod(Brass,D*25.+V(0,0,331),D*39.+V(0,0,367),4,6);
        }
        Band(Copper,21,324,27,333,16);Band(Pine,27,333,39,368,16);
        Band(Brass,39,368,47,375);Band(Oxblood,47,375,47,386);Band(Brass,47,386,1,386);
        for(double S:{-1.,1.}){
            Rod(Lead,V(28*S,0,151),V(83*S,0,151),4.,10);
            Rod(Brass,V(76*S,0,151),V(87*S,0,151),6.,14);
            Rod(Bronze,V(34*S,0,122),V(69*S,0,151),2.7);
            auto Jet=[&](double T){return V((87.+21.*T)*S,0,151.-70.*T*T);};
            for(int K=0;K<9;++K)Rod(RailShade,Jet(K/9.),Jet((K+1)/9.),1.18,5);
            Herbs(0,97*S,83,33,S<0?78:96);
            for(int J=-3;J<=3;++J)Rod(Vermilion,V(J*8,103*S,95),V(J*8,104*S,102+(J*J)%5),4.2,14);
            if(bJustice || Other==1)continue;
            double X=S*20.;
            Carve(Bronze,{{386,X,7,12,20},{393,X,8,12,19},{409,X,0,8,9},{434,X*.87,2,13,12},{460,X*.7,0,15,16}});
        }
        if(Other==1){
            // The lion sits to Simson's left. Silhouette modelled for the street camera.
            Band(Vermilion,42,386,41,397);Band(Pine,42,397,1,397);
            Carve(Brass,{{397,18,3,20,22},{420,24,-2,16,23},{454,21,2,13,14},{477,19,5,17,19},
                         {491,16,10,21,19},{505,12,16,14,14},{511,8,15,4,4}});
            Carve(Oxblood,{{485,8,24,7,7},{497,7,25,9,7},{502,4,26,4,6}});
            for(double S:{-1.,1.}){
                Rod(Brass,V(22+S*10,11,465),V(22+S*12,19,403),6.3,8);
                Rod(Brass,V(22+S*12,19,403),V(22+S*12,30,402),6.,14);
                Carve(Brass,{{396,-15+S*17,4,8,14},{404,-15+S*17,2,8,12},{423,-15+S*15,-3,7,7}});
                Carve(Vermilion,{{420,-15+S*15,-3,6,6},{449,-13+S*15,-2,9,9},{473,-11+S*12,-7,10,11}});
                Rod(Brass,V(-15+S*15,-1,435),V(-15+S*15,-1,443),8.,10);
                Rod(Brass,V(-12+S*18,-5,519),V(-12+S*31,3,510),12.,10);
                Rod(Vermilion,V(-12+S*31,3,510),V(S<0.?-30.:32.,25,488.+S*6),8.,10);
                Rod(Cap,V(S<0.?-30.:32.,25,488.+S*6),V(8+S*9,28,492.+S*7),5.,10);
            }
            Carve(Oxblood,{{464,-13,-7,25,16},{485,-14,-9,16,14},{519,-12,-4,26,17},{532,-10,-3,14,12}});
            Carve(Brass,{{474,-13,-7,24,18},{482,-13,-7,20,17},{492,-12,-7,20,15}});
            Carve(Cap,{{527,-9,2,7,8},{541,-10,5,13,13},{555,-11,4,11,12},{560,-12,1,4,6}});
            Carve(Bronze,{{514,-9,14,3,4},{536,-9,14,12,8},{541,-10,14,10,6}});
            for(int I=0;I<13;++I){
                const double A=I*2.*PI/13.,C=FMath::Cos(A),D=FMath::Sin(A);
                Rod(Brass,V(15+14*C,9+14*D,494),V(14+20*C,7+19*D,472-5*C),4.6,7);
                Rod(Bronze,V(-10,1,554),V(-11+15*C,1+13*D,548+5*C),6.8,9);
            }
            return;
        }
        if(bJustice){
            Frame(V(17400,-18900,3049),V(17430,-18800,3049));
            for(int I=0;I<4;++I){
                const V Q=FRotator(0,45+90*I,0).Vector()*31.+V(0,0,386);
                Rod(I%2?Oxblood:RailShade,Q,Q+V(0,0,17),13,10);
                Rod(Lime,Q+V(0,0,17),Q+V(0,0,31),10,10);
                Rod(I?Brass:Canvas,Q+V(0,0,31),Q+V(0,0,39),12,14);
            }
            Carve(RailShade,{{386,0,0,20,17},{422,4,0,29,23},{472,3,0,22,16},{494,0,0,19,15}});
            Rod(Lime,V(-13,19,389),V(-13,19,448),9,12);
            Carve(Brass,{{484,0,0,23,19},{491,0,0,20,16},{520,0,3,28,22},{527,0,0,24,18},{535,0,0,9,8}});
            Carve(Lime,{{533,0,0,8,9},{548,0,5,15,16},{562,0,3,13,13}});
            Carve(Brass,{{559,0,1,16,16},{568,0,0,14,14},{575,0,0,1,1}});
            Carve(Canvas,{{550,0,5,15,17},{556,0,5,15,17}});
            for(double S:{-1.,1.}){
                Rod(RailShade,V(S*22,1,520),V(S*37,8,493),10,10);
                Rod(Ridge,V(S*37,8,493),V(S*41,27,477),8,14);
                Rod(Brass,V(S*41,27,477),V(S*41,31,470),7,14);
                const V P(58+36*S,36,455-6*S);
                for(double D:{-11.,11.})Rod(Brass,P,P+V(D,0,-35),.85,5);
                Rod(Brass,P-V(0,0,38),P-V(0,0,35),13,16);
            }
            Rod(Brass,V(-54,31,495),V(-28,31,495),2.5);
            Rod(Brass,V(-41,31,463),V(-41,31,496),3.);
            Rod(Alloy,V(-41,31,494),V(-38,34,612),2.7);
            Rod(Brass,V(41,31,472),V(58,36,455),2.);
            Rod(Brass,V(22,36,461),V(94,36,449),1.7);
            return;
        }
        Carve(Bronze,{{441,0,0,23,21},{455,0,1,28,21},{472,0,1,22,20},{495,0,3,31,23},{502,0,4,28,20},{514,0,5,15,13}});
        Band(Oxblood,26,462,25,470,18);
        Carve(Brass,{{498,0,4,31,25},{514,0,4,21,20},{519,0,5,16,17}});
        Carve(Bronze,{{510,0,4,15,15},{525,0,8,18,20},{539,0,5,18,18},{549,0,4,9,9}});
        Rod(Bronze,V(0,15,523),V(0,36,522),9,16); Rod(Recess,V(0,35,523),V(0,40,523),5,14);
        Carve(Oxblood,{{535,0,5,23,25},{541,0,5,23,25},{552,0,5,14,15},{557,0,5,1,1}});
        Rod(Brass,V(0,5,555),V(0,5,561),9,16);
        for(int K=-3;K<=3;++K){
            double X=K*6.; Rod(Brass,V(X,29-K*K,538),V(X,43-2.4*K*K,523),1.12,6);
            Rod(Brass,V(X,43-2.4*K*K,523),V(X,24-K*K,511),1.12,6);
        }
        Rod(Bronze,V(-23,5,493),V(-39,16,482),10,14);Rod(Bronze,V(-39,16,482),V(-44,25,511),9,14);
        Rod(Bronze,V(24,2,493),V(34,18,454),11,14);
        Carve(Brass,{{399,36,21,2,3},{435,36,22,17,5},{456,36,22,17,5}});
        Carve(Oxblood,{{405,36,25,1,2},{435,36,25,14,4},{453,36,25,14,4}});
        Rod(Brass,V(30,30,426),V(41,30,445),3,6);
        Carve(Bronze,{{386,0,23,11,10},{401,0,23,8,8},{409,0,25,10,10},{417,0,25,1,1}});
        Rod(Oxblood,V(-44,25,411),V(-44,25,666),2.3,8);
        Rod(Brass,V(-44,25,662),V(-44,25,671),4.,14);
        for(int I=0;I<7;++I){
            auto Flag=[](int K,int H){return V(-44.-8.*K,25.+7.*FMath::Sin(K*1.4),H-1.4*K);};
            for(double S:{-1.,1.})Face(Vermilion,Flag(I,603),Flag(I+1,603),Flag(I+1,656),Flag(I,656),V(0,S,0));
        }
    }
    struct FKramRow {double X,Y,U,W,Z,Eave,Roof; int Style,Bays;};
    inline static constexpr FKramRow KramRows[]={
        {4498,-17050,5057,-17135,3367,4586,4739,12,2},
        {5057,-17135,5653,-17197,3357,4588,4755,1,2},
        {5653,-17197,6175,-17268,3345,4595,4776,13,2},
        {6175,-17268,6804,-17348,3331,4623,4776,5,2},
        {6804,-17348,7281,-17409,3319,4523,4690,11,2},
        {7281,-17409,7908,-17511,3303,4509,4690,7,2},
        {7908,-17511,8501,-17612,3289,4539,4692,1,2},
        {8501,-17612,9656,-17798,3277,4486,4653,13,4},
        {9656,-17798,10237,-17903,3258,4482,4663,12,2},
        {10237,-17903,11465,-18126,3239,4495,4648,5,4},
        {11465,-18126,12082,-18292,3225,4482,4649,1,2},
        {12082,-18292,13038,-18582,3210,4471,4652,12,3},
        {13038,-18582,13753,-18791,3191,4493,4646,1,2},
        {13753,-18791,14460,-19011,3173,4536,4703,13,2},
        {14460,-19011,14964,-19166,3156,4384,4565,5,2},
        {14964,-19166,15778,-19384,3134,4356,4509,11,3},
        {15659,-17528,15107,-17343,3150,4374,4527,13,2},
        {15107,-17343,14706,-17212,3165,4375,4542,7,1},
        {14706,-17212,14039,-16992,3183,4386,4567,1,2},
        {14039,-16992,13510,-16825,3198,4416,4569,12,2},
        {13510,-16825,12921,-16623,3209,4408,4575,11,2},
        {12921,-16623,12396,-16502,3220,4454,4635,5,2},
        {12396,-16502,12041,-16432,3231,4482,4635,13,1},
        {12041,-16432,11220,-16272,3239,4466,4633,1,3},
        {11220,-16272,10771,-16213,3248,4459,4640,12,1},
        {10771,-16213,10141,-16132,3256,4561,4714,7,2},
        {10141,-16132,9299,-16006,3268,4559,4726,1,3},
        {9299,-16006,8427,-15872,3284,4524,4705,13,3},
        {8427,-15872,7901,-15809,3295,4554,4707,7,2},
        {7901,-15809,7452,-15741,3306,4541,4708,1,1},
        {7452,-15741,6700,-15625,3325,4527,4708,12,2},
        {6700,-15625,6036,-15531,3341,4570,4723,11,2},
        {6036,-15531,5472,-15451,3354,4766,4933,5,2},
        {5472,-15451,4184,-15281,3370,4739,4920,13,4},
        {-906,-16493,245,-16596,3445,4644,4797,12,4},
        {245,-16596,973,-16679,3432,4630,4797,1,2},
        {973,-16679,1951,-16786,3419,4618,4799,13,3},
        {1951,-16786,2304,-16821,3405,4696,4849,5,1},
        {2304,-16821,2597,-16849,3402,4680,4847,11,1},
        {2597,-16849,3771,-16976,3393,4666,4847,7,4},
        {3482,-15141,2688,-15038,3402,4712,4865,13,3},
        {2688,-15038,2114,-14952,3411,4661,4828,7,2},
        {2114,-14952,972,-14815,3424,4649,4830,1,4},
        {972,-14815,-19,-14692,3441,4679,4832,12,3},
        {15778,-19384,16398,-19550,3106,4500,4647,12,2},
        {16398,-19550,17225,-19817,3064,4510,4640,13,3},
        {17225,-19817,17836,-19995,3028,4502,4648,5,2},
        {17836,-19995,18373,-20155,3001,4460,4614,12,2},
        {18373,-20155,18905,-20328,2973,4491,4623,7,2},
        {18905,-20328,19431,-20498,2938,4501,4637,12,2},
        {19431,-20498,20194,-20729,2912,4501,4642,13,3},
        {20325,-18924,19231,-18559,2941,4422,4542,12,3},
        {19120,-18534,18161,-18303,3001,4404,4558,13,3},
        {18068,-18278,17590,-18152,3042,4416,4564,12,2},
        {17497,-18123,16911,-17946,3072,4409,4545,7,2},
        {16911,-17946,16285,-17731,3104,4467,4627,5,2},
        {16285,-17731,15659,-17528,3132,4471,4640,12,2},
        {-22596,-16276,-21941,-16231,3863,5250,5450, 2,2},
        {-21940,-16245,-21441,-16212,3849,5244,5432,12,2},
        {-21441,-16212,-20799,-16190,3838,5154,5308,13,2},
        {-20484,-16180,-20001,-16193,3818,5158,5320,11,2},
        {-19778,-16197,-18966,-16207,3795,5170,5350,10,3},
        {-18882,-16209,-18477,-16213,3790,5200,5380, 5,1},
        {-17942,-16223,-17418,-16223,3792,5153,5320, 2,2},
        {-20351,-14591,-20841,-14613,3834,5452,5640, 7,2},
        {-19251,-14601,-19941,-14590,3813,5222,5418, 6,2},
        {-18878,-14611,-19251,-14601,3800,5298,5452,12,1},
        {-18025,-14635,-18878,-14611,3786,5268,5440, 5,3},
        {-17418,-16223,-16822,-16223,3761,5000,5153,13,2},
        {-16822,-16223,-16104,-16223,3750,4986,5153,11,2},
        {-16104,-16223,-15420,-16243,3725,5027,5208,1,2},
        {-15420,-16243,-15033,-16267,3722,5120,5273,7,1},
        {-15033,-16267,-14496,-16280,3715,5061,5228,7,1},
        {-14496,-16280,-14043,-16294,3700,4999,5180,13,1},
        {-14043,-16294,-13712,-16325,3700,4949,5102,1,1},
        {-13712,-16325,-13139,-16377,3697,4945,5112,13,1},
        {-13139,-16377,-12506,-16408,3685,5033,5214,12,2},
        {-12506,-16408,-12145,-16424,3683,5042,5195,5,1},
        {-12145,-16424,-11685,-16427,3671,4928,5095,1,2},
        {-11685,-16427,-10102,-16454,3647,4914,5095,5,4},
        {-9374,-16467,-8658,-16452,3613,4810,4977,13,2},
        {-9784,-14557,-10742,-14590,3637,4839,4992,13,3},
        {-10742,-14590,-11470,-14598,3656,4844,5011,7,2},
        {-11470,-14598,-11921,-14599,3663,4911,5092,1,1},
        {-11921,-14599,-12531,-14572,3675,4939,5092,12,2},
        {-12531,-14572,-13104,-14545,3686,5088,5255,2,2},
        {-13104,-14545,-13654,-14523,3694,5090,5271,10,2},
        {-13654,-14523,-14139,-14512,3703,5077,5230,16,1},
        {-14139,-14512,-14781,-14525,3721,4925,5092,1,2},
        {-14781,-14525,-15848,-14538,3736,4912,5093,11,3},
        {-15848,-14538,-16673,-14599,3748,4942,5095,12,2},
        {-16673,-14599,-17159,-14647,3757,5095,5262,12,1},
        {-17159,-14647,-18025,-14635,3763,5081,5262,5,2},
        {-8658,-16452,-7832,-16449,3598,4828,4981,12,3},
        {-7832,-16449,-7204,-16448,3582,4888,5055,1,2},
        {-7204,-16448,-6665,-16418,3568,4870,5051,13,2},
        {-6665,-16418,-5246,-16325,3548,4893,5046,5,5},
        {-5246,-16325,-4300,-16326,3526,4758,4925,11,3},
        {-4300,-16326,-3738,-16331,3510,4748,4929,7,2},
        {-3738,-16331,-3182,-16338,3497,4789,4942,1,2},
        {-3182,-16338,-2681,-16364,3487,4846,5013,13,2},
        {-2681,-16364,-2004,-16396,3476,4838,5019,12,2},
        {-2004,-16396,-906,-16493,3467,4872,5025,5,4},
        {-19,-14692,-895,-14633,3457,4707,4860,13,3},
        {-895,-14633,-1866,-14573,3474,4684,4851,7,3},
        {-1866,-14573,-2389,-14542,3487,4670,4851,1,2},
        {-2389,-14542,-2966,-14546,3504,4697,4850,12,2},
        {-2966,-14546,-3557,-14546,3514,4767,4934,11,2},
        {-3557,-14546,-4123,-14552,3529,4781,4962,5,2},
        {-4123,-14552,-5292,-14562,3545,4896,5049,13,4},
        {-5292,-14562,-5868,-14551,3552,4825,4992,1,2},
        {-5868,-14551,-6391,-14552,3565,4817,4998,12,2},
        {-6391,-14552,-7030,-14557,3573,4849,5002,7,2},
        {-7030,-14557,-7585,-14554,3585,4858,5025,1,2},
        {-7585,-14554,-8460,-14551,3595,4879,5060,5,3},
        {-8460,-14551,-8948,-14545,3609,4835,4988,11,2},
        {-8948,-14545,-9784,-14557,3626,4829,4996,13,3}
    };
    static bool KramParcel(V P){
        if(P.X>=-18025. && P.X<20400. && P.Y> -20800. && P.Y< -14460.)for(const auto& T:KramRows)
            if(T.X>=-18025. && (P.X-T.X)*(P.X-T.U)<=0. &&
               FMath::Abs(P.Y-T.Y-(P.X-T.X)*(T.W-T.Y)/(T.U-T.X))<(P.X> -11590. && P.X< -11090.?60.:34.))return true;
        if(P.X< -22600. || P.X> -17400. || P.Y< -16300. || P.Y> -14500.)return false;
        for(const auto& T:KramRows)if(FMath::Abs(P.X-(T.X+T.U)*.5)<2. && FMath::Abs(P.Y-(T.Y+T.W)*.5)<2.)return true;
        return false;
    }
    // Project only onto the receiver. In the decal shader UVs run along local Z,Y.
    void Patina(const TCHAR* Key,V P,double Width,double Height,int Order,double Opacity){
        SLRegion::ApplyPatina(Host,Key,At(P),FRotationMatrix::MakeFromXY(-Out,-V::UpVector).Rotator(),
                              Width,Height,3.,Order,float(Opacity));
    }
    void Wear(V P,bool Vertical,double Size,bool Edge=false){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const TCHAR* Path=Edge?TEXT("/Game/RestaurantScene/Materials/MI_EdgeNormalDecal.MI_EdgeNormalDecal"):
            Vertical?TEXT("/Game/RestaurantScene/Materials/MI_Leaks_1.MI_Leaks_1"):
            TEXT("/Game/RestaurantScene/Materials/MI_Scratches.MI_Scratches");
        auto* Source=LoadObject<UMaterialInterface>(nullptr,Path,nullptr,LOAD_NoWarn | LOAD_Quiet);
        if(!Source)return;
        auto* Film=NewObject<UDecalComponent>(Host);
        Host->AddInstanceComponent(Film);Film->SetupAttachment(Host->GetRootComponent());
        const auto Rotation=Vertical?FRotationMatrix::MakeFromXY(-Out,-V::UpVector):
            FRotationMatrix::MakeFromXZ(-V::UpVector,Along);
        Film->SetRelativeLocationAndRotation(At(P)-Host->GetActorLocation(),Rotation.Rotator());
        Film->DecalSize=Edge?V(.75,Size,.75):V(Vertical?3.:1.9,Size*.5,Size);
        Film->SetFadeScreenSize(.017f);
        Film->SetDecalMaterial(Source);
        if(auto* Mat=Film->CreateDynamicMaterialInstance()){
            if(Edge)Mat->SetScalarParameterValue(TEXT("Normal Intensity"),.36f);
            else Mat->SetScalarParameterValue(TEXT("OpacityMult"),Vertical?.19f:.15f);
        }
        Film->RegisterComponent();
    }
    // The timber hatch slopes from the stone pier to the gutter. Sample all four
    // corners before adding the cover, so collision follows the same slope.
    void Cellar(int Paint){
        const double X=Span*.5;
        const V A(X-75,241,Grade(X-75,241)+21),B(X+75,241,Grade(X+75,241)+21),
                C(X+75,354,Grade(X+75,354)+5),D(X-75,354,Grade(X-75,354)+5);
        Face(Slate,A,B,C,D,V::UpVector);
        const V Edge[]={A,B,C,D,A};
        for(int K=0;K<4;++K){
            const V Left=Edge[K],Right=Edge[K+1],Sink(0,0,27);
            Face(Cap,Left,Right,Right-Sink,Left-Sink,V((Right-Left).Y,(Left-Right).X,0));
            Rod(Grey,Left,Right,2.4,6);
        }
        auto Point=[&](double U,double T,double H){
            return A+(B-A)*FMath::Max(0.,U-T)+(C-A)*FMath::Min(U,T)+(D-A)*FMath::Max(0.,T-U)+V(0,0,H);
        };
        for(int I=0;I<12;++I){
            const double L=I/12.+.004,R=(I+1)/12.-.004;
            // Split at the diagonal on the uneven pavement.
            Face(Paint,Point(L,0,.9),Point(R,0,.9),Point(R,R,.9),Point(L,L,.9),V::UpVector);
            Face(Paint,Point(L,L,.9),Point(R,R,.9),Point(R,1,.9),Point(L,1,.9),V::UpVector);
        }
        for(double S:{0.,1.}){
            for(double U:{.21,.79})Rod(Forged,Point(S,U,2.),Point(.26+.48*S,U,2.),1.8,6);
            const V Lock=Point(.46+.08*S,.52,1.);
            Rod(Brass,Lock,Lock+V(0,0,3),3.7,10);
        }
    }
    void KramCafe(){
        const double H[]={Grade(141,354),Grade(421,354)};
        for(int N=0;N<2;++N){
            const double X=141.+280.*N;
            Terrace(X,354);
            const V Peak(X,354,H[N]+262);
            Rod(Lead,V(X,354,H[N]+74),Peak,2.7,8);
            auto Rim=[&](int K){return Peak+V(101*FMath::Cos(K*PI*.125),101*FMath::Sin(K*PI*.125),-36.-2.*(K%2));};
            for(int I=0;I<16;++I){
                const V P=Rim(I),Q=Rim(I+1);
                const V L=FMath::Lerp(P,Peak,.99),R=FMath::Lerp(Q,Peak,.99);
                Face(Canvas,P,Q,R,L,V::UpVector);
                Face(Canvas,P,L,R,Q,-V::UpVector);
                Face(Chalk,P,Q,Q-V(0,0,5),P-V(0,0,5),P-Peak);
                if(I%2==0)Rod(Alloy,P-V(0,0,1.8),Peak-V(0,0,1.8),.9,5);
            }
        }
        for(int N=0;N<2;++N)Block(141.+280.*N,354,H[N]+38,83,32,40);
        const double Soil=Grade(281,354);
        Block(281,354,Soil+26,28,27,27);
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            Box(Graphite,253,309,327,381,Soil-7,Soil+44);
            Box(Zinc,252,310,326,382,Soil+43,Soil+46);
            for(int K:{-1,1})Herbs(281,354+K*12,Soil+34,25,518+K);
        }
        Rod(Bronze,V(Span*.5,232,349),V(Span*.5,239,349),22,20);
        Letter(TEXT("12"),V(Span*.5,240,349),22,FColor::White);
    }
    void Blinds(int Columns,bool Striped,double Eave,int Style){
        const double R=379.+Style%3*9.,Lift=(Eave-41.-R)/(Eave>1240.?3.:2.);
        for(int J=0;J<Columns;++J){
            const double X=Span*(J+.5)/Columns,Z=R+Lift*.82,W=FMath::Min(60.,Span/Columns*.23);
            const double D=Striped?74.:58.,H=Striped?114.:74.+14.*(J%2);
            const int N=Striped?13:1;
            for(int I=0;I<N;++I){
                const double L=X-W+2.*W*I/N,U=X-W+2.*W*(I+1)/N;
                const int Mat=I%2?(Style%2?Oxblood:Pine):Canvas;
                Face(Mat,V(L,233,Z),V(U,233,Z),V(U,233+D,Z-H),V(L,233+D,Z-H),V::RightVector);
                Face(Mat,V(L,233+D,Z-H),V(U,233+D,Z-H),V(U,233+D,Z-H-12.),V(L,233+D,Z-H-12.),V::RightVector);
            }
            for(double S:{-W,W})Rod(Alloy,V(X+S,227,Z-H-21.),V(X+S,233+D,Z-H),1.7,6);
        }
    }
    void EinsteinHaus(double E){
        const FColor Red(177,37,38);
        Letter(TEXT("EINSTEIN-"),V(91,236,360),20.,Red);
        Letter(TEXT("HAUS"),V(68,236,340),19.,Red);
        Box(Chalk,75,Span-75,32,34,264,297);
        Letter(TEXT("EINSTEIN"),V(Span*.5,35,283),25.,FColor(54,45,34));
        EnamelNumber(TEXT("49"),At(V(14,224,186)),Along.Rotation().Yaw);
        Rod(Bronze,V(Span*.5,112,368),V(Span*.5,112,324),2,6);
        Rod(Honey,V(Span*.5,112,308),V(Span*.5,112,324),12,16);
        for(double Q:{.25,.75})for(int K=0;K<2;++K){
            const double U=Span*Q,Z=388.+(E-429.)/3.*(.25+K);
            for(double H:{7.,64.})Rod(Forged,V(U-58,250,Z+H),V(U+58,250,Z+H),2.3,6);
            for(int I=-4;I<=4;++I){
                const double X=U+14.*I;
                Rod(Forged,V(X,250,Z-4),V(X,250,Z+65),1.4,5);
                if(!(I%2))Rod(Brass,V(X,250,Z+29),V(X,250,Z+36),3.,6);
            }
            for(double X:{U-57.,U+57.})Rod(Forged,V(X,250,Z+64),V(X,234,Z+64),2,6);
        }
        // Shallow street approach, clear of the continuous path behind the piers.
        for(int I=0;I<3;++I){
            const double L=226.+38.*I,Z=24.-9.*I;
            Box(Slate,58,277,L,L+38,-22,Z);
            Box(Cap,58,277,L+35,L+39,Z-3,Z+.2);
        }
        Rod(Alloy,V(268,233,117),V(268,331,98),2.2,8);
        for(double Y:{233.,331.})Rod(Alloy,V(268,Y,3),V(268,Y,Y>250.?98.:117.),2.,8);
        Block(268,282,55,3,50,55);
        const V A(284,231,61),B(430,231,61),C(430,359,4),D(284,359,4);
        Face(Slate,A,B,C,D,V::UpVector);
        Box(Slate,284,430,230,231,-15,61);
        Face(GraniteBase,D,C,V(C.X,C.Y,-16.),V(D.X,D.Y,-16.),V::RightVector);
        for(int I=0;I<12;++I){
            const V U=FMath::Lerp(A,B,(I+.024)/12.),W=FMath::Lerp(A,B,(I+.976)/12.),V0(0,0,.7);
            Face(Chalk,U+V0,W+V0,W+D-A+V0,U+D-A+V0,V::UpVector);
        }
        for(V Q:{A,B}){
            const V S=Q==A?-V::ForwardVector:V::ForwardVector;
            const V R=Q+D-A;
            Face(Cap,Q,R,V(R.X,R.Y,-20),V(Q.X,Q.Y,-20),S);
            Rod(Alloy,Q,R,2.5,6);
        }
        Box(Canvas,284,430,230,244,61,91);
        Letter(TEXT("EINSTEIN"),V(357,245,76),16,FColor(45,49,51));
        for(double X:{321.,393.})for(int I=0;I<6;++I){
            const double Y=273.+I*3.5,Z=63.-(Y-231.)*57./128.;
            Rod(Lead,V(X-14,Y,Z),V(X+14,Y,Z),1.18,5);
        }
        Wear(V(128,281,15),false,28.);
    }
    void Erlacherhof(){
        Frame(V(13139,-11310,0),V(14847,-11664,0));
        const V AxisE=Along,AxisS=Out,Hub=At(V(Span*.5,199,0));
        // Support the surveyed gallery roof on two rows of arcade piers.
        for(double Side:{-1.,1.}){
            Origin=Hub; Along=AxisE*Side; Out=AxisS*Side;
            auto Pier=[&](double X,double R,double T){
                Box(Stone,X-R,X+R,123,186,3036,T);
                Box(Cap,X-R-5,X+R+5,118,191,3032,3140);
                Box(Lime,X-R-6,X+R+6,117,193,3385,3398);
                for(double H:{3150.,3196.,3242.,3288.,3334.})Box(Grey,X-R,X+R,186,186.9,H,H+2);
            };
            Arch(0,186,3446,160,78,63,3586);
            for(double S:{-1.,1.}){
                Pier(224*S,64,3586); Pier(556*S,30,3506); Pier(847*S,25,3506);
                for(double X:{407*S,704*S}){
                    const double R=FMath::Abs(X)<500.?119.:118.;
                    Arch(X,186,3398,R,51,63,3506);
                    if(Side<0.)continue;
                    Box(Cap,X-R,X+R,150,167,3040,3130);
                    for(double H:{3132.,3182.,3355.,3398.})Box(Forged,X-R,X+R,154,160,H,H+4);
                    for(int I=-5;I<=5;++I)
                        Rod(Forged,V(X+I*21,157,3126),V(X+I*21,157,3448.-1.5*I*I),1.7,5);
                    Block(X,157,3226,R,7,179);
                }
                const double C=S*580.;
                Box(Cap,C-294,C+294,117,194,3506,3535);
                Box(Lime,C-295,C+295,125,191,3598,3611);
                for(int I=0;I<18;++I){
                    const double X=S*(319+32*I);
                    Rod(Cap,V(X,159,3534),V(X,159,3600),6.,6);
                    Rod(Lime,V(X,159,3543),V(X,159,3558),10.,6);
                }
            }
            Box(Cap,-306,306,119,194,3586,3610);
            for(double X:{-297.,297.})Box(Cap,X-9,X+9,124,182,3534,3586);
            Box(Lime,-318,318,115,199,3610,3636);
            if(Side<0.)EnamelNumber(TEXT("47"),At(V(224,187,3274)),Along.Rotation().Yaw);
        }
        // Open iron leaves keep the carriage passage 2.86 m clear.
        Box(Forged,-160,160,151,161,3380,3391);
        for(int I=-5;I<=5;++I)Rod(Forged,V(0,156,3388),V(30*I,156,3523.-2.*I*I),2.,5);
        for(double X:{-148.,148.}){
            for(double H:{3116.,3176.,3374.})Box(Forged,X-3,X+3,154,302,H,H+6);
            for(int I=0;I<=8;++I)Rod(Forged,V(X,155+18*I,3117),V(X,155+18*I,3380),2.,6);
            Block(X,228,3248,5,74,132);
        }
        const V Wall[][2]={
            {{13338,-10332,0},{13139,-11310,0}},{{13469,-9547,0},{13311,-10326,0}},{{13621,-8947,0},{13497,-9552,0}},
            {{14847,-11664,0},{15050,-10687,0}},{{15077,-10693,0},{15239,-9911,0}},{{15211,-9905,0},{15336,-9303,0}},
            {{14128,-9054,0},{13621,-8947,0}},{{15336,-9303,0},{14828,-9200,0}},{{14840,-9143,0},{14140,-8997,0}}};
        for(int K=0;K<8;++K){
            Frame(Wall[K][0],Wall[K][1]);
            const double L=K==3?415.:0.,R=K==0?Span-415.:Span;
            const int N=(K==1 || K==4)?3:2;
            Box(Cap,L,R,0,15,3024,3154);
            Box(Lime,L,R,0,27,3473,3495);
            Box(Cap,L,R,0,26,3922,3949);
            for(int I=0;I<N;++I){
                const double X=L+(I+.5)*(R-L)/N;
                Sash(X,5,3169,128,247,6+K,false);
                Sash(X,5,3555,128,294,6+K,false);
                if(K>=6)Sash(X,6,3990,128,155,11,false);
            }
        }
        Frame(Wall[8][0],Wall[8][1]);
        const double M=Span*.5;
        for(double X:{M-220.,M,M+220.}){
            Sash(X,6,3090,146,309,11,false);
            Sash(X,6,3522,144,273,11,false);
            Sash(X,6,3940,144,154,11,false);
            Arch(X,153,3738,82,78,28,3880);
            Arch(X,153,4035,82,70,28,4160);
        }
        Box(GreenCedar,M-71,M+71,19,26,3074,3322);
        for(double X:{M-35,M+35}){
            Box(DeepGlass,X-29,X+29,26,28,3166,3312);
            Rod(Brass,V(X,29,3170),V(X,29,3308),1.8,5);
        }
        Box(Stone,-8,Span+8,0,185,3455,3493);
        Box(Lime,-11,Span+11,0,190,3493,3508);
        for(int J=-15;J<=15;++J)Rod(Cap,V(M+J*23,165,3505),V(M+J*23,165,3577),5.,6);
        Box(Cap,-6,Span+6,149,183,3575,3589);
        for(double X:{M-330.,M-110.,M+110.,M+330.}){
            Box(Stone,X-26,X+26,122,174,3025,3130);
            Rod(Cap,V(X,148,3129),V(X,148,3437),20,12);
            Box(Cap,X-26,X+26,122,174,3434,3455);
            Block(X,148,3292,21,21,165);
            Box(Cap,X-22,X+22,12,155,3508,4159);
        }
        Box(Lime,-13,Span+13,0,179,4159,4190);
        for(double S:{-1.,1.}){
            const V A(M+S*369,169,4190),B(M,169,4364);
            Face(Cap,A,B,B-V(0,0,176),A-V(0,0,2),V::RightVector);
            Face(Grey,A,A-V(0,175,0),B-V(0,175,0),B,V::UpVector);
            Rod(Lime,A,B,14.,8);
        }
    }
#include "SLKramDetails.inl"
    void Kramlauben(int DistrictIndex=0){
        for(const auto& T:KramRows){
            const bool bEast=T.X>=4184.,Central=!bEast && T.X> -9784. && T.X!=-9374.;
            const int Group=T.X>15659.?1:bEast?3:Central?2:T.X>=-17418.?4:0;
            if(Group!=DistrictIndex)continue;
            Frame(V(T.X,T.Y,T.Z),V(T.U,T.W,T.Z));
            const double E=T.Eave-T.Z,H=T.Roof-T.Z;
            House(T.Style,E,T.Bays,bEast || (Central && T.Bays>=3));
            KramVaults(T.Bays,T.Style);
            // The five notice cases sit against interior piers. Keep both archways
            // and the full path behind the plinth open. The stone backing also
            // stops the server's sight trace when no decoration is rendered.
            if(T.X==-16104. || T.X==-14139. || T.X==-11685. || T.X==245. || T.X==14706.){
                const double Mid=Span*.5;
                Box(Stone,Mid-80,Mid+80,207,235,-40,199);
                LaubenPosters(Mid,FMath::Abs(int32(T.X)));
            }
            KramStreetDress(T.X,T.Style,E);
            if(T.Style==16)EinsteinHaus(E);
            if(Group==3 && (T.X==5653. || T.X==14706. || T.X==9656.))Blinds(3,T.X==9656.,E,T.Style);
            if(Group==3 && (T.X==15107. || T.X==7452.))Wear(V(Span-33,223,E-77),true,36.);
            if(Central){
                if(T.X==-4300.){KramCafe();Blinds(2,false,E,T.Style);}
                if(T.X==-5246.)Blinds(4,true,E,T.Style);
                if(T.X==-3557. || T.X==-2966. || T.X==-1866. || T.X==-8460.)
                    Cellar(T.X==-3557.?RedCedar:GreenCedar);
                if(T.X==-7832. || T.X==-6391. || T.X==-3738.)
                    Wear(V(Span-48,223,E-69),true,47.);
            }
            if(bEast)for(int I=0;I<T.Bays;++I){
                const double U=I*Span/T.Bays+12.;
                Face(Concrete,V(U-6,222.5,204),V(U+7,222.5,204),V(U+3,222.5,162),V(U-2,222.5,113+I*13),V::RightVector);
            }
            Face(Oxblood,V(0,0,H),V(Span,0,H),V(Span,266,E+5),V(0,266,E+5),V::UpVector);
            for(double X:{0.,Span}){
                Face(Cap,V(X,0,E-1),V(X,0,H),V(X,266,E+5),V(X,266,E-1),V(X==0.?-1.:1.,0,0));
            }
            for(double X=30.;X<Span-16.;X+=48.){
                Rod(Bronze,V(X,0,H+1),V(X,266,E+6),1.3,4);
                Box(Oak,X-4,X+4,219,258,E-19,E-4);
            }
        }
    }
    void District()
    {
        struct FPlot { double X,Y,Z,E; int32 Bays; };
        const FPlot Row[]={
            {-5011,-10423,3525,4886,2},{-4266,-10480,3504,4917,1},{-3892,-10509,3498,4930,2},
            {-3259,-10556,3480,4935,2},{-2518,-10612,3473,4940,2},{-1599,-10676,3456,4919,2},
            {-860,-10722,3440,4829,1},{-486,-10743,3433,4916,3},{684,-10812,3416,4828,2},
            {1347,-10852,3405,4760,2},{2139,-10895,3395,4760,2},{2980,-10959,3384,4751,2},
            {3824,-11028,3375,4750,0}};
        for(int32 I=0;I<UE_ARRAY_COUNT(Row)-1;++I)
        {
            const auto& A=Row[I]; const auto& B=Row[I+1];
            Frame(V(A.X,A.Y,A.Z),V(B.X,B.Y,A.Z));
            House(I,A.E-A.Z,A.Bays);
        }
        Beyond();
        Returns();
        FloristRow(); Loeschbrunnen();
        Pavilion();
        Choir();
        Frame(V(0,-10768,3433),V(3400,-10990,3433));
        Drainage(-4780,3450,468.);
        Frame(V(0,-9348,3433),V(3400,-9610,3433));
        Drainage(-4900,2720,-163.);
        for(double A:{-2030.,180.,1270.,1555.})
        {
            Cycle(A,-86,A==1270.?Oxblood:Pine);
            Block(A+51,-88,Grade(A+51,-88)+45.,83.,15.,43.);
        }
        const V Church[][2]={
            {{-4164,-9019,3510},{-5157,-8934,3510}},{{-3168,-9095,3486},{-3975,-9033,3486}},
            {{-2401,-9158,3482},{-2980,-9111,3482}},{{-1631,-9219,3472},{-2211,-9172,3472}},
            {{-863,-9279,3460},{-1442,-9233,3460}},{{-92,-9342,3450},{-675,-9294,3450}},
            {{566,-9088,3439},{168,-9059,3439}},{{1272,-9139,3424},{808,-9108,3424}}};
        for (const auto& Bay : Church)
        {
            Frame(Bay[0],Bay[1]); Chapel((Origin.X>0 ? 4573.:4405.)-Origin.Z);
            if(Origin.X>0. || Origin.X<-2800.) Laurel(67.,124.,FMath::Abs(int32(Origin.X))%19);
        }
    }
    // Only decorate survey walls whose outward normal and grade survive a visibility trace.
    // Münsterplatz. The wall frames follow the local LV95 survey, including the
    // small offsets either side of the west doorway. Joinery follows street photos.
    void PlatzWalls()
    {
        auto Oculus=[&](double X,double Y,double Z,double Rad,int32 Mat,bool Bars)
        {
            Rod(Bronze,V(X,Y-3,Z),V(X,Y,Z),Rad,32);
            for(int K=0;K<32;++K)
            {
                auto Arc=[&](double T,double R){return V(X+R*FMath::Cos(T),Y+10,Z+R*FMath::Sin(T));};
                const double A=K*PI/16.,D=(K+1)*PI/16.;
                const V P=Arc(A,Rad-1.),Q=Arc(D,Rad-1.);
                Face(Mat,P,Q,Arc(D,Rad+12),Arc(A,Rad+12),V::RightVector);
                Face(Cap,P,Q,Q-V(0,12,0),P-V(0,12,0),V(X,Y,Z)-(P+Q)*.5);
                if(K%4==0) Rod(Brass,V(X,Y+5,Z),Arc(A,Rad*.63),1.6,6);
            }
            Rod(Brass,V(X,Y+4,Z),V(X,Y+13,Z),Rad*.19,16);
            if(Bars) for(int K=-2;K<=2;++K)
            {
                const double U=Rad*K*.32,H=FMath::Sqrt(Rad*Rad-U*U);
                Rod(Bronze,V(X+U,Y+2,Z-H),V(X+U,Y+2,Z+H),1.1,6);
            }
        };
        auto Door=[&](double X,double Z)
        {
            Box(Recess,X-94,X+94,6,26,Z,Z+312);
            Box(Pine,X-79,X+79,26,29,Z,Z+253);
            for(double S:{-1.,1.})
            {
                const double A=X+S*91,B=X+S*39;
                Box(Cap,A-14,A+14,12,43,Z,Z+312);
                for(double H:{Z+14.,Z+127.})
                {
                    Box(Oak,B-31,B+31,29,31,H,H+95);
                    Box(Pine,B-28,B+28,31,34,H+4,H+91);
                }
                Rod(Brass,V(X+S*12,36,Z+98),V(X+S*12,36,Z+119),2.6);
            }
            Box(Cap,X-105,X+105,14,44,Z+251,Z+266);
            Box(Cap,X-111,X+111,12,48,Z+309,Z+321);
            Box(Grey,X-123,X+123,8,59,Z+321,Z+330);
            for(int J=0;J<3;++J) Box(Stone,X-130+J*8,X+130-J*8,5,111.-J*27,Z-47,Z-24.+12*J);
        };
        struct FParcel { V A,B; double Eave; int32 Bays; };
        const FParcel Rows[]={
            {{-9104,-5477,3636},{-9112,-6064,3636},5190.,2},
            {{-9079,-6064,3639},{-9095,-6959,3639},5190.,3},
            {{-9129,-6960,3641},{-9136,-7547,3641},5190.,2},
            {{-9136,-7547,3657},{-9725,-7536,3657},5190.,2},
            {{-5178,-4981,3573},{-5859,-4857,3573},4890.,3},
            {{-5855,-4835,3587},{-6641,-4692,3587},4890.,3},
            {{-6645,-4713,3603},{-7644,-4534,3603},4895.,5},
            {{-7674,-4506,3609},{-8423,-4373,3609},4890.,3},
            {{-8430,-4394,3628},{-9101,-4274,3628},4890.,3},
            {{-7330,-10313,3560},{-6767,-10321,3560},5000.,2}};
        for(int32 J=0;J<int32(UE_ARRAY_COUNT(Rows));++J)
        {
            const auto& W=Rows[J]; Frame(W.A,W.B);
            if(J==9){BrunnenLauben(9);continue;}
            const bool South=J>=4 && J<=8, North=J==9;
            const double H=W.Eave-Origin.Z, Pitch=Span/W.Bays;
            Box(South || J==3 ? Chalk:Stone,-1,Span+1,-7,12,-52,H-28);
            Box(Slate,-1,Span+1,9,19,-51,44);
            Box(Grey,-1,Span+1,11,25,44,53);
            Box(Cap,-2,Span+2,7,34,H-51,H-31);
            Box(Oak,-2,Span+2,8,66,H-30,H-17);
            Rod(Lead,V(0,70,H-12),V(Span,70,H-12),7.5,12);
            if(South || J==3 || North)
            {
                Box(Cap,0,Span,11,37,355,378);
                for(double X:{16.,Span-16.})
                {
                    Box(Grey,X-16,X+16,12,29,45,H-50);
                    Box(Cap,X-22,X+22,12,36,H-98,H-61);
                }
            }
            if(J==0 || J==2 || J==4 || J==7 || North)
            {
                Rod(Lead,V(38,34,6),V(38,34,H-70),5.,10);
                Rod(Lead,V(38,34,H-70),V(38,70,H-12),5.,10);
                for(double Z=37;Z<H-90;Z+=175) Rod(Bronze,V(38,34,Z),V(38,34,Z+5),6.7);
            }
            for(int I=0;I<W.Bays;++I)
            {
                const double X=(I+.5)*Pitch;
                if(J==1 && I!=1) Oculus(X,21,211,49,Cap,true);
                else if((J==1&&I==1)||(J==6&&I==2)) Door(X,31);
                else if(North)
                {
                    const double R=.5*Pitch-22;
                    Box(Recess,X-R,X+R,12,14,-23,334);
                    Box(Glass,X-R+12,X+R-12,15,19,33,240);
                    Box(Pine,X-5,X+5,19,25,25,250);
                    Arch(X,159,226,R,105,143,358);
                    Box(Stone,X-R-22,X-R,25,159,-36,358);
                    Box(Stone,X+R,X+R+22,25,159,-36,358);
                    Box(Cap,X-Pitch*.5,X+Pitch*.5,10,173,358,382);
                }
                else
                {
                    Sash(X,16,88,115,204,0,false);
                    if(!South) for(int R=-3;R<=3;++R) Rod(Bronze,V(X+R*16,41,88),V(X+R*16,41,291),1.65,6);
                }
                for(int K=0;K<3;++K)
                {
                    const double Tier=(H-430)/3.,Z=427.+K*Tier,T=Tier*(K==2?.53:.69);
                    const double R=South?53.:62.;
                    Sash(X,16,Z,2*R,T,3*(K+I+J),false);
                    const int32 Paint=South?Bronze:Oxblood;
                    for(double U:{-R,0.,R}) Box(Paint,X+U-3.6,X+U+3.6,25,32,Z,Z+T);
                    for(int L=1;L<=4;++L)
                    {
                        const double A=Z+T*L/5.;
                        Box(Paint,X-R,X+R,26,31,A-1.6,A+1.6);
                    }
                    if((J<=2 && (K+I+J)%3!=0) || (J==5 && K==0)) Herbs(X,49,Z-10,R*.85,891+J*21+I*3+K);
                }
            }
            if(J==6)
            {
                const V A(-136,49,H),B(Span+136,49,H),Peak(.5*Span,49,H+238);
                Face(Grey,A,B,Peak+V(1,0,0),Peak,V::RightVector);
                for(V End:{A,B})
                {
                    Rod(Cap,End,Peak,18,10); Rod(Lead,End+V(0,2,17),Peak+V(0,2,17),8,8);
                }
                Rod(Brass,Peak,Peak+V(0,0,102),3);
                Oculus(Span*.5,57,H+89,57,Brass,false);
                for(int I=0;I<=W.Bays;++I)
                {
                    const double U=I*Pitch;
                    Box(Cap,U-16,U+16,12,31,378,H-49);
                    Box(Grey,U-23,U+23,18,39,378,414);
                    Box(Grey,U-24,U+24,18,42,H-106,H-55);
                }
            }
        }
    }
    // Loose red public seating. Project all four feet independently onto the setts.
    void Bistro(V Seat,double Heading,bool Table)
    {
        const V Forward=FRotator(0,Heading,0).Vector();
        Frame(Seat,Seat+Forward*100.);
        Origin.Z+=Grade(0,0);
        if(Table)
        {
            Rod(Vermilion,V(0,0,71.5),V(0,0,74),40.,36);
            Rod(Vermilion,V(0,0,72),V(0,0,71.4),39.,36);
            for(int I=0;I<4;++I)
            {
                const V Dir=FRotator(0,I*90.+45.,0).Vector();
                V Prev=Dir*31.; Prev.Z=Grade(Prev.X,Prev.Y)-1;
                for(int J=1;J<=8;++J)
                {
                    const double T=J/8.; const V Next=Dir*(11.+20.*FMath::Square(2.*T-1.))+V(0,0,72*T);
                    Rod(Vermilion,Prev,Next,1.45); Prev=Next;
                }
                Rod(Vermilion,Dir*11.+V(0,0,36),V(0,0,36),1.65);
            }
            Block(0,0,36,29,29,37);
            return;
        }
        for(double S:{-1.,1.})
        {
            for(double U:{-1.,1.})
            {
                const double Ground=Grade(U*24,S*22);
                Rod(Bronze,V(24*U,22*S,Ground-.5),V(24*U,22*S,Ground+2),1.75);
                Rod(Vermilion,V(24*U,22*S,Ground+1),V(18*U,21*S,44),1.4);
            }
            const V Bend[]={{-18,21*S,43},{-19,21*S,60},{-26,21*S,83},{-27,21*S,86}};
            for(int I=1;I<4;++I) Rod(Vermilion,Bend[I-1],Bend[I],1.36);
            Rod(Vermilion,V(-21,21*S,43),V(21,21*S,43),1.4);
            Rod(Vermilion,V(17,21*S,43),V(19,22*S,61),1.24);
            Rod(Vermilion,V(19,22*S,61),V(16,22*S,64),1.24);
            Rod(Vermilion,V(16,22*S,64),V(-20,22*S,64),1.24);
        }
        for(int I=0;I<5;++I)
        {
            const double X=(I-2)*8.4, Z=44.+.004*X*X;
            Box(Vermilion,X-3.8,X+3.8,-21,21,Z,Z+1.45);
        }
        for(int I=0;I<2;++I) for(int J=0;J<8;++J)
        {
            auto Slat=[&](double U,double Z){return V(-25.+.006*U*U-.23*(Z-72.),U,Z);};
            const double U=-22.+J*5.5,Z=68.+I*9.;
            const V A=Slat(U,Z),B=Slat(U+5.5,Z),C=Slat(U+5.5,Z+8),D=Slat(U,Z+8),T(1.3,0,0);
            Face(Vermilion,A,B,C,D,-V::ForwardVector);Face(Vermilion,A+T,B+T,C+T,D+T,V::ForwardVector);
            Face(Vermilion,C,D,D+T,C+T,V::UpVector);
        }
        Block(0,0,22.,21,21,23); Block(-23,0,64.,4,21,21);
    }
    // University main building, south entrance. Steps on the west approach
    // bridge a separate embankment in the 2 m elevation model.
    void KleineSchanze(){
        Frame(V(-85000,14118,4580),V(-83833,13745,4580));
        const V Up=V::UpVector;
        // Lined soffit under the measured roof. Keep the original silhouette and collision.
        const V Rim[]={{-613,0,419},{-618,194,419},{-552,458,419},{-377,668,419},{-129,781,419},
                       {144,776,419},{387,652,419},{553,435,419},{608,168,419},{612,0,419}};
        for(int J=0;J<9;++J){
            const V A=Rim[J],B=Rim[J+1],C(-4,181,595);
            const V P=J==0?V(0,0,595):FMath::Lerp(C,A,.001);
            const V Q=J==8?V(0,0,595):FMath::Lerp(C,B,.001);
            Face(WornWood,A,B,Q,P,-Up);
            Rod(Forged,A,B,5.2,6); Rod(Forged,A,P,3.2,6);
            for(int K=1;K<11;++K){
                const double T=K/11.;
                Rod(Oak,FMath::Lerp(A,P,T)-Up,FMath::Lerp(B,Q,T)-Up,1.,4);
            }
        }
        Rod(Forged,Rim[9],V(0,0,595),3.2,6);
        Rod(Forged,V(0,0,595),V(-4,181,595),4.);
        Rod(Forged,V(-4,100,601),V(-4,100,663),3.6);
        Rod(Brass,V(-4,100,641),V(-4,100,653),7.,14);
        const V Edges[]={{-520,72,0},{-534,223,0},{-490,450,0},{-355,640,0},{-125,754,0},
                         {125,754,0},{355,640,0},{490,450,0},{534,223,0},{520,72,0}};
        for(int J=0;J<4;++J){
            const V A=Edges[J],B=Edges[J+1],C=Edges[8-J],D=Edges[9-J];
            Face(Slate,A,B,C,D,Up);
            Face(WornWood,A+Up,B+Up,C+Up,D+Up,Up);
            const int N=FMath::RoundToInt((B.Y-A.Y)/14.);
            for(int K=0;K<N;++K){
                const double T=K/double(N);
                Rod(Bronze,FMath::Lerp(A,B,T)+Up,FMath::Lerp(D,C,T)+Up,.46,4);
            }
        }
        Face(Stone,Edges[0],Edges[9],Edges[9]-Up*80.,Edges[0]-Up*80.,-V::RightVector);
        for(int J=0;J<10;++J){
            const V A=Edges[J];
            Rod(Forged,A,A+Up*405.,4.8); Rod(Forged,A+Up*405.,Rim[J],4.8);
            Rod(Forged,A,A+Up*44.,8.6);
            for(double Z:{45.,343.,401.})Rod(Brass,A+Up*Z,A+Up*(Z+4.),7.6);
            if(J==9)break;
            const V B=Edges[J+1],D=(B-A).GetSafeNormal(),M=(A+B)*.5;
            Face(Stone,A,B,B-Up*340.,A-Up*340.,V::CrossProduct(Up,D));
            for(double Z:{-18.,-6.})Rod(Cap,A+Up*Z,B+Up*Z,5.,6);
            for(double Z:{10.,88.,101.,405.})Rod(Forged,A+Up*Z,B+Up*Z,Z>100?3.:1.7,6);
            const int Bars=FMath::RoundToInt(V::Dist(A,B)/14.);
            for(int K=1;K<Bars;++K){
                const V P=FMath::Lerp(A,B,K/double(Bars));
                Rod(Forged,P+Up*10.,P+Up*101.,1.15,4);
            }
            Block(M.X,M.Y,50.,V::Dist(A,B)*.5,4.,52.,D);
            for(double S:{-1.,1.}){
                const V P=S>0.?A:B;
                V Prev=P+Up*344.;
                for(int I=1;I<=6;++I){
                    const double T=I*PI/12.;
                    const V Next=P+D*(61.*S*(1.-FMath::Cos(T)))+Up*(344.+61.*FMath::Sin(T));
                    Rod(Forged,Prev,Next,2.6,5);Prev=Next;
                }
            }
        }
        Rod(Forged,Edges[0]+Up*405.,Edges[9]+Up*405.,5.);
        for(double S:{-1.,1.}){
            const V Foot(520*S,72,0);
            Block(Foot.X,Foot.Y,243.,6.,6.,166.);
            Rod(Forged,Foot+Up*406.,V(0,72,585),4.5);
            for(int I=1;I<=5;++I){
                const V P(I*86.*S,72,405);
                Rod(Forged,P,P+Up*(180.-I*29.7),1.8,5);
            }
        }
        Bench(SLRegion::Seats[25],1.,V(1167,-373,0));
    }
    void StadtbachCourt(){
        Frame(V(-120703,-28709,0),V(-119270,-29144,0));
        const double C=Span*.5;
        for(int I=0;I<8;++I){
            const double W=176.+27.*I,B=64.+34.*I,Z=5898.-16.*I;
            Box(Stone,C-W,C+W,I?B:0,B+34,5690,Z);
            Box(Grey,C-W,C+W,B+27,B+34,Z,Z+.65);
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Front=[&](int Id,double L,double R,double Y,double Z,double H){
            Face(Id,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        auto Light=[&](double X,double Y,int Row,int Bay){
            const double Z=Row==0?6010.:Row==1?6440.:6905.,H=Z+(Row==2?212.:219.);
            const double B=Row==0?64.:Row==1?24.:1.;
            Front(Recess,X-72,X+72,Y+3,Z-6,H);
            Front((Bay+Row)%4?Glass:DeepGlass,X-64,X+64,Y+5,Z,H);
            if(Row<2)for(int I=0;I<10;++I){
                const double A=PI*I/10.,D=PI*(I+1)/10.;
                const V L(X+64*FMath::Cos(A),Y+5.6,H+B*FMath::Sin(A)),R(X+64*FMath::Cos(D),Y+5.6,H+B*FMath::Sin(D));
                Face(Glass,L,R,V(R.X,R.Y,H-.1),V(L.X,L.Y,H-.1),V::RightVector);
                Face(Cap,L,R,R+V(0,10,12),L+V(0,10,12),V::RightVector);
            }
            for(double S:{-1.,1.}){
                Box(Cap,X+S*73-8,X+S*73+8,Y,Y+17,Z-5,H+4);
                Front(Chalk,X+S*33-1.5,X+S*33+1.5,Y+8,Z,H);
            }
            Front(Chalk,X-3,X+3,Y+9,Z,H+B);
            for(int I=1;I<=4;++I)Front(Chalk,X-63,X+63,Y+8.4,Z+52*I,Z+52*I+3);
            Box(Cap,X-87,X+87,Y,Y+25,Z-15,Z);
            if(Row==2)Box(Cap,X-85,X+85,Y,Y+21,H,H+15);
            ++Windows;
        };
        for(int J=-1;J<=1;++J){
            const double M=C+J*1532.,Y=J?-274.:3.;
            Box(Cap,M-743,M+743,Y-26,Y,5690,7220);
            Box(Chalk,M-745,M+745,Y-2,Y+6,5695,5951);
            for(double Z:{5951.,6350.,7210.,7240.})Box(Cap,M-760,M+760,Y-3,Y+(Z>7000?69:37),Z,Z+24);
            for(int I=-2;I<=2;++I){
                const double X=M+295.*I;
                for(int R=0;R<3;++R)if(J || R || FMath::Abs(I)==2)Light(X,Y,R,I+J+4);
                if(I || J)Front(Forged,X-46,X+46,Y+8,5814,5900);
            }
        }
        for(double S:{-1.,1.}){
            const double X=C+S*295;
            auto Eye=[&](int J,double R){const double A=J*PI/12.;return V(X+R*FMath::Cos(A),21,6120.+1.31*R*FMath::Sin(A));};
            for(int K=0;K<24;++K){
                Face(Glass,Eye(K,56),Eye(K+1,56),Eye(K+1,.12),Eye(K,.12),V::RightVector);
                Face(Cap,Eye(K,56),Eye(K+1,56),Eye(K+1,70),Eye(K,70),V::RightVector);
                if(K%2==0)Rod(Grey,Eye(K,70),Eye(K,96),1.1,4);
            }
            Front(Chalk,X-2,X+2,24,6048,6192);Front(Chalk,X-55,X+55,24,6118,6122);
            Box(Oak,C+S*55-54,C+S*55+54,5,24,5898,6155);
            for(double Z:{5920.,6024.})Box(WornWood,C+S*54-39,C+S*54+39,24,28,Z,Z+76);
            Rod(Brass,V(C+S*12,30,5990),V(C+S*12,30,6045),3.,7);
            Rod(Zinc,V(C+S*752,5,5732),V(C+S*752,5,7245),6.,9);
        }
        for(int I=0;I<14;++I){
            auto Arc=[&](int J,double R){const double A=J*PI/14.;return V(C+R*FMath::Cos(A),20,6152.+R*.79*FMath::Sin(A));};
            const V P=Arc(I,111),Q=Arc(I+1,111);
            Face(Glass,P,Q,V(Q.X,20,6150),V(P.X,20,6150),V::RightVector);
            Face(Cap,P,Q,Arc(I+1,137),Arc(I,137),V::RightVector);
            if(I%2)Rod(Brass,V(C,21,6153),P,1.8,5);
        }
        Box(Cap,C-126,C+126,8,31,6267,6337);
        Letter(TEXT("Obergericht"),V(C,34,6301),29,FColor(65,54,45));
        for(int I=-3;I<=3;I+=2){
            const double X=C+I*146.;
            Rod(Cap,V(X,44,6372),V(X,44,7210),35,12);
            for(double Z:{6375.,6400.,7166.,7185.})Box(Cap,X-47,X+47,2,91,Z,Z+20);
        }
        for(int J=-1;J<=1;++J){
            const double X=C+J*295.;
            Box(Lead,X-94,X+94,18,70,6390,6432);
            for(int I=-4;I<=4;++I)Rod(I%2?Pine:Oxblood,V(X+21*I,61,6428),V(X+21*I,78,6447.+(I*I%5)*3.),14,6);
        }
        auto Brow=[&](int I){const double T=(I-10)*.1;return V(C+499*T,81,7264.+163*(1.-T*T));};
        for(int I=0;I<20;++I){
            const V P=Brow(I),Q=Brow(I+1);
            Face(Cap,P,Q,V(Q.X,81,7249),V(P.X,81,7249),V::RightVector);
            Rod(Chalk,P,Q,14,7);Rod(Cap,P-V(0,1,25),Q-V(0,1,25),9,7);
        }
        for(int K=-7;K<=7;++K){
            const double X=C+K*51.,H=7388-1.84*K*K;
            Rod(Lime,V(X,90,7268),V(X-7,89,H-23),10.,7);
            Rod(Cap,V(X-7,90,H-23),V(X+3,93,H-7),12.,8);
        }
        Rod(Grey,V(C,89,7318),V(C,108,7318),53.,22);
        Rod(Cap,V(C,108,7318),V(C,114,7318),41.,22);
    }
    inline static const V InselRand[]={
        {1870,3105,4966},{2118,3039,4969},{2299,2858,4978},{2365,2610,4986},{2299,2362,4997},{2118,2181,5016},
        {1870,2115,5037},{620,2115,5012},{373,2181,5006},{191,2362,4999},
        {125,2610,4984},{191,2858,4970},{372,3039,4968},{620,3105,4974}};
    inline static const V InselMitte=V(1392,2387,5028);
    void WeissenInsel(){
        Frame(V(-164909,120926,0),V(-166328,119057,0));
        const V Hub=InselMitte,Lift(0,0,.85),Drop(0,0,50);
        const bool Draw=FApp::CanEverRender();
        constexpr int N=UE_ARRAY_COUNT(InselRand);
        for(int J=0;J<N;++J){
            const V A=InselRand[J],B=InselRand[(J+1)%N],Mid=(B+Hub)*.5;
            const V Side=(A+B)*.5-Hub,Normal=V::CrossProduct(V::UpVector,B-A).GetSafeNormal();
            Face(Slate,A,B,Mid,Hub,V::UpVector);
            Face(Stone,A,B,B-Drop,A-Drop,Side);
            if(!Draw)continue;
            Face(Thyme,A+Lift,B+Lift,Mid+Lift,Hub+Lift,V::UpVector);
            Face(Masonry,A+Normal,B+Normal,B+Normal-Drop,A+Normal-Drop,Side);
            const int Blocks=FMath::Max(1,FMath::RoundToInt32(V::Dist2D(A,B)/45.));
            for(int I=0;I<Blocks;++I){
                const V P=FMath::Lerp(A,B,(I+.013)/Blocks)+Normal*2.+Lift*3.;
                const V Q=FMath::Lerp(A,B,(I+.987)/Blocks)+Normal*2.+Lift*3.;
                Face((I+J)%6?Cap:PaleStone,P,Q,Q-Normal*14.,P-Normal*14.,V::UpVector);
                Face((I+J)%5?Cap:Lime,P,Q,Q-Lift*12.,P-Lift*12.,Side);
            }
        }
        Block(Hub.X,Hub.Y,Hub.Z+90,41,33,94);
        if(!Draw)return;
        // Simplified carved silhouette on a stepped limestone base.
        Box(PaleStone,1345,1439,2351,2423,Hub.Z-15,Hub.Z+24);
        Box(PaleStone,1350,1410,2358,2416,Hub.Z+24,Hub.Z+54);
        Box(Cap,1410,1432,2361,2412,Hub.Z+24,Hub.Z+37);
        const V Profile[]={{15,0,34},{8,1,56},{-8,4,77},{-12,0,96},{-7,0,112},{-12,3,130},{-10,0,140},{-9,3,148},{-12,2,158},{-14,0,169},{-13,1,178},{-13,0,181}};
        const double Width[]={13,15,27,26,19,20,24,11,13,14,8,1};
        static_assert(UE_ARRAY_COUNT(Profile)==UE_ARRAY_COUNT(Width));
        auto Edge=[&](int K,int I){
            const double T=I*PI/7.+K*.035;
            return Hub+Profile[K]+V(Width[K]*FMath::Cos(T),Width[K]*.76*FMath::Sin(T),0);
        };
        for(int K=1;K<int(UE_ARRAY_COUNT(Profile));++K)for(int I=0;I<14;++I){
            const V P=Edge(K-1,I),Q=Edge(K-1,I+1);
            Face(PaleStone,P,Q,Edge(K,I+1),Edge(K,I),(P+Q)*.5-Hub-Profile[K-1]);
        }
    }
    void Weissenbuehl(){
        Frame(V(-166328,119057,0),V(-164909,120926,0));
        const bool Draw=FApp::CanEverRender();
        auto Field=[&](int Id,double L,double R,double D,double Z,double H){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        auto Bay=[&](double L,double R,double D,double Top){
            if(!Draw)return;
            const double X=(L+R)*.5;
            Box(Chalk,L,R,D-5,D+8,4990,5430);
            Box(Cap,L,R,D+7,D+22,5412,5432);
            Box(Grey,L,R,D+8,D+13,5010,5082);
            Field(DeepGlass,X-73,X+73,D+12,5100,5322);
            for(double A:{-76.,0.,76.})Box(Oak,X+A-4,X+A+4,D+12,D+19,5095,5326);
            Box(Cap,X-85,X+85,D+9,D+27,5085,5101);
            auto Arc=[&](double T){return V(X-83+20.75*T,D+16,5345-1.5*FMath::Square(T-4.));};
            for(int I=0;I<8;++I)Rod(Cap,Arc(I),Arc(I+1),9,5);
            if(Top<5500){
                for(int I=0;I<10;++I)for(double S:{-1.,1.}){
                    const double E=28+12*(I%2),B=S<0.?L:R-E;
                    Box(Terracotta,B,B+E,D+9,D+16,5085+32*I,5115+32*I);
                }
                return;
            }
            Box(Oak,L,R,D,D+10,5432,Top);
            for(double H=5450;H<Top;H+=21)Field(Bronze,L,R,D+11,H,H+1.5);
            const double Width=(R-L)*.26;
            Box(Cap,X-Width,X+Width,D+11,D+15,5516,5712);
            for(double S:{-1.,1.}){
                const double A=X+Width*.5*S;
                Field(Glass,A-Width*.5+6,A+Width*.5-6,D+16,5523,5705);
            }
            Box(Oak,X-Width-10,X+Width+10,D+12,D+28,5510,5520);
            for(double A=L+37.;A<R;A+=54.)Rod(Oak,V(A,D+8,Top-16),V(A,D+93,Top-3),5,5);
        };
        Bay(0,515,0,5432);Bay(515,905,81,5836);Bay(905,1462,262,5940);
        Bay(1462,1831,81,5838);Bay(1831,2346,1,5432);
        if(Draw){
            Face(Oak,V(905,273,5940),V(1462,273,5940),V(1169,273,6108),V(1161,273,6108),V::RightVector);
            for(double X:{905.,1462.})Rod(Bronze,V(X,275,5941),V(1165,275,6112),10,6);
            for(double X:{1088.,1242.})Field(DeepGlass,X-44,X+44,275,5830,5995);
            Box(SbbBlue,983,1380,270,287,5350,5417);
            Letter(TEXT("Bern Weissenbühl"),V(1182,288,5383),36,FColor::White);
        }
        for(int I=0;I<6;++I){
            const double U=-3920+566*I;
            Block(U,104,5198,8,8,145);
            if(!Draw)continue;
            Rod(Lead,V(U,104,4980),V(U,104,5342),8,8);
            Rod(Zinc,V(U,21,5346),V(U,448,5321),7,6);
            Rod(Lead,V(U,104,5268),V(U,265,5332),5,6);
            Box(LitShade,U-82,U+82,293,302,5311,5318);
        }
        for(int I=0;I<10;++I){
            const double U=-2180.+594*I,D=1398.+.00747*U;
            Block(U,D+344,5212,9,9,158);
            if(!Draw)continue;
            Rod(Lead,V(U,D+344,4950),V(U,D+344,5370),9,8);
            Rod(Zinc,V(U,D+5,5321),V(U,D+462,5385),7,6);
            if(I==3 || I==8){
                Box(SbbBlue,U-65,U+65,D+331,D+357,5251,5321);
                // Platform two faces back across the tracks.
                const V Here=At(V(U,D+330,5286)),F=Origin,Q=Along;
                Frame(Here,Here-Q*100.);Letter(TEXT("2"),V(0,0,0),53,FColor::White);
                Frame(F,F+Q*2346.);
            }
        }
        Box(SbbBlue,-3980,-3860,110,120,5253,5323);
        Letter(TEXT("1"),V(-3920,121,5288),52,FColor::White);
        Frame(V(-164909,120926,0),V(-166328,119057,0));
        Bay(0,515,994,5432);Bay(515,953,1073,5832);Bay(1392,1828,1072,5835);Bay(1828,2346,994,5432);
        Box(Slate,999,1346,1084,1210,4980,5049);
        Box(Slate,973,1372,1210,1246,4980,5034);
        Box(Slate,954,1391,1246,1282,4980,5019);
        Block(1479,1110,5071,65,16,51);
        Block(2030,1410,5155,6,6,155);
        Block(2030,1410,5148,33,7,45);
        Block(1173,1095,5180,105,10,133);
        if(!Draw)return;
        // Street side. Three coloured receivers hang from a common rail.
        Box(Zinc,1409,1549,1088,1100,5087,5095);
        for(int J=0;J<3;++J){
            const double X=1433.+46*J;
            const int Lacquer=J==0?SbbBlue:J==1?Thyme:TrafficYellow;
            Box(Lacquer,X-18,X+18,1098,1124,5031,5116);
            Box(Lacquer,X-19,X+19,1097,1127,5109,5119);
            Box(Recess,X-13,X+13,1124,1126,5093,5104);
            Box(Canvas,X-10,X+10,1124,1125,5075,5084);
            Rod(Zinc,V(X-16,1126,5088),V(X+16,1126,5088),1.1,5);
        }
        // Timetable case, route and destination. No invented departures.
        Rod(Alloy,V(2030,1410,4994),V(2030,1410,5310),5.,12);
        Rod(Forged,V(2030,1410,4994),V(2030,1410,5021),8.,12);
        Box(Forged,1998,2062,1403,1417,5103,5193);
        Box(Canvas,2001,2059,1417,1418,5106,5190);
        Box(RedMetal,2001,2059,1418,1420,5181,5190);
        for(int K=0;K<12;++K)for(int J=0;J<2;++J){
            const double X=2005.+27.*J,Z=5110.+5.6*K;
            Field(K%4?Alloy:RailBlue,X,X+20-(K+J)%4,1419,Z,Z+1.3);
        }
        Box(Forged,1950,2110,1399,1421,5229,5307);
        Box(RedMetal,1952,2108,1421,1423,5277,5305);
        Box(SbbBlue,1952,1991,1421,1423,5231,5275);
        Letter(TEXT("Weissenbühl Bhf."),V(2030,1424,5291),16,FColor::White);
        Letter(TEXT("28"),V(1971,1424,5253),26,FColor::White);
        Letter(TEXT("Wankdorf Bhf."),V(2051,1424,5253),14,FColor::White);
        Box(Chalk,953,1392,1083,1096,4990,5432);
        Box(Oak,953,1392,1083,1096,5432,5958);
        for(int K=0;K<27;++K)Field(Bronze,953,1392,1097,5435+19*K,5437+19*K);
        Field(Glass,1056,1289,1099,5516,5724);
        for(double X:{1126.,1220.}){
            Box(Cap,X-46,X+46,1096,1106,5049,5283);
            Field(DeepGlass,X-38,X+38,1108,5080,5273);
            Field(Glass,X-35,X+35,1099,5810,5953);
            Box(Canvas,X-2,X+2,1100,1103,5810,5953);
        }
        Box(SbbBlue,1023,1322,1099,1108,5744,5795);
        Letter(TEXT("Bern Weissenbühl"),V(1172,1109,5769),29,FColor::White);
        Rod(Lead,V(1173,1096,5467),V(1173,1110,5467),35,24);
        Rod(Canvas,V(1173,1110,5467),V(1173,1111,5467),31,24);
        Rod(Bronze,V(1173,1113,5467),V(1185,1113,5481),1.7,6);
        Rod(Bronze,V(1173,1113,5467),V(1153,1113,5483),1.2,6);
        for(double X:{981.,1365.})Rod(Bronze,V(X,1096,5245),V(X,1227,5340),6,6);
        Face(Terracotta,V(943,1088,5390),V(1403,1088,5390),V(1403,1270,5328),V(943,1270,5328),V::UpVector);
        Face(Oak,V(943,1088,5383),V(1403,1088,5383),V(1403,1270,5321),V(943,1270,5321),-V::UpVector);
        Box(Bronze,943,1403,1266,1274,5314,5329);
    }
    void WeissenGleis(){
        Frame(V(-166328,119057,0),V(-164909,120926,0));
        // Only the central reach is reconstructed. Blend both platform rims into
        // the measured ground profile, maintaining the 55 cm offset to rail level.
        constexpr double First=-4300.,Last=3100.,Top=5055.,Bed=4973.,Head=5000.;
        Box(Slate,First,Last,0,555,4900,Top);
        Box(Slate,First,Last,1355,1935,4900,Top);
        Box(Stone,First,Last,555,1355,4900,Bed);
        constexpr double NW[][2]={{0,5039.74},{37.588,5041.86},{555,5005.88},{748.765,4992.41},{790.924,4990.89},
            {804.293,4990.00},{1355,5027.74},{1544.259,5040.71},{1796.53,5033.89},{1935,5020.93}};
        constexpr double SE[][2]={{0,5014.29},{102.65,5016.33},{236.585,5032.14},{555,5017.30},{918.477,5000.35},
            {989.92,4994.29},{1215.204,5015.23},{1355,5028.54},{1743.256,5065.51},{1910.714,5047.66},{1935,5045.64}};
        auto Bottom=[](V Q){Q.Z=4900.;return Q;};
        auto Seam=[&](double K,double F,const auto& Section){
            for(int I=1;I<int(UE_ARRAY_COUNT(Section));++I){
                const double L=Section[I-1][0],R=Section[I][0];
                const bool Platform=R<=555. || L>=1355.;
                auto Surface=[&](int J,double A){
                    const double End=Section[J][1];
                    const double H=Platform?FMath::Lerp(Top,End,A/400.):A==0.?Bed:A<400.?5012.:End;
                    return V(K+F*A,Section[J][0],H);
                };
                for(double A:{0.,250.}){
                    const double B=A>0.?400.:250.;
                    const V P0=Surface(I-1,A),P1=Surface(I,A),Q0=Surface(I-1,B),Q1=Surface(I,B);
                    Face(Platform?Slate:Stone,P0,P1,Q1,Q0,V::UpVector);
                    if(Platform && (L==0. || L==1355.))Face(Slate,P0,Q0,Bottom(Q0),Bottom(P0),-V::RightVector);
                    if(Platform && (R==555. || R==1935.))Face(Slate,P1,Q1,Bottom(Q1),Bottom(P1),V::RightVector);
                    if(B==400.)Face(Slate,Q0,Q1,Bottom(Q1),Bottom(Q0),V(F,0,0));
                }
            }
        };
        Seam(First,-1.,NW);Seam(Last,1.,SE);
        // The Stone slot on this component is reserved for a continuous two-metre gravel repeat.
        for(auto& Q:Parts[Stone].UV)Q*=.5;
        for(double D:{735.,1175.}){
            for(double K:{First-198.,Last+198.}){
                Block(K,D,5050,10,130,46);
                for(double M:{-105.,105.})Box(Forged,K-3,K+3,D+M-3,D+M+3,4998,5097);
                for(int I=-3;I<=3;++I)for(double Z:{5031.,5076.})
                    Box(I%2?Canvas:RedMetal,K-6,K+6,D+I*37-18.5,D+I*37+18.5,Z,Z+19);
            }
            // Both collision rows end where the 27 cm high rail enters the sloped ballast.
            for(double S:{-1.,1.})Block(-600.,D+S*75.25,4986.5,3873.,3.5,13.5);
            if(!FApp::CanEverRender())continue;
            for(double S:{-1.,1.}){
                const double Y=D+S*75.25;
                Box(Forged,First-216,Last+216,Y-6.5,Y+6.5,4983,4985);
                Box(Bronze,First-216,Last+216,Y-1.2,Y+1.2,4985,4996);
                Box(Alloy,First-216,Last+216,Y-3.5,Y+3.5,4996,Head);
            }
            for(int J=0;J<=125;++J){
                const double A=First-60+60*J;
                Box(J%9?WornWood:Oak,A-12,A+12,D-124,D+124,4972,4983);
                for(double S:{-1.,1.}){
                    const double Y=D+S*75.25;
                    Box(Forged,A-8,A+8,Y-11,Y+11,4981,4984);
                    if(J%2==0)for(double T:{-9.,9.})Rod(Bronze,V(A,Y+T,4984),V(A,Y+T,4987),1.8,5);
                }
            }
        }
        for(double D:{555.,1355.}){
            const double S=D<700.?-1.:1.;
            const double C=D+S*44.;
            if(FApp::CanEverRender()){
                Box(PaleStone,First,Last,D-13,D+13,5049,5055.4);
                for(double Offset:{-6.,0.,6.})Box(Canvas,First,Last,C+Offset-1.7,C+Offset+1.7,5055.25,5055.9);
                for(double A=First+120.;A<Last;A+=150.)Box(Forged,A,A+1.2,D-13,D+13,5055.4,5055.72);
            }
        }
    }
    void UniS(){
        auto Plane=[&](int Id,double L,double R,double D,double Z,double H){
            Face(Id,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        Frame(V(-121210,-40734,0),V(-122117,-40494,0));
        Box(Stone,0,900,0,894,6135,6277);
        for(int I=1;I<=5;++I){
            const double Y=894+37*I,Z=6277-18*I;
            Box(Stone,0,881,Y-37,Y,6135,Z);Box(Grey,0,881,Y-4,Y,Z,Z+.5);
        }
        for(double X:{36.,846.}){
            for(double Y:{821.,894.,1079.}){
                const double Z=Y>1000.?6187.:6277.;
                Rod(Zinc,V(X,Y,Z),V(X,Y,Z+92),2.3);
            }
            Rod(Zinc,V(X,821,6369),V(X,894,6369),2.6);Rod(Zinc,V(X,894,6369),V(X,1079,6279),2.6);
            Block(X,856,6323,3,37,46);
            Block(X,986,6278,103,3,46,V(0,185,-90));
        }
        Block(460,10,6440,461,12,165);
        if(!FApp::CanEverRender())return;
        Box(Lead,8,916,1,280,6607,6650);
        Box(LitShade,24,902,247,252,6605,6607);
        for(int I=0;I<8;++I){
            const double X=10+I*114;
            Plane(I==3 || I==4?DeepGlass:Glass,X,X+114,7,6277,6607);
            Box(Alloy,X,X+5,7,17,6277,6607);
        }
        Box(Alloy,10,922,8,18,6519,6526);
        Box(Vermilion,354,580,10,15,6377,6383);
        for(double X:{433.,479.})Box(Zinc,X-2,X+2,17,21,6350,6411);
        Frame(V(-122134,-40490,0),V(-122309,-41409,0));
        PlasterSkin(PaintedPlaster,0,Span,9,6170,7555,6264);
        Letter(TEXT("UniS"),V(681,12,6810),221,FColor(29,31,34));
        for(int I=0;I<3;++I){
            Box(Forged,309+218*I,352+218*I,10,13,6308,6318);
            Box(LitShade,311+218*I,350+218*I,13,14,6310,6316);
        }
        auto North=[&](V P,V Q,int Bays){
            Frame(P,Q);
            PlasterSkin(PaintedPlaster,0,Span,10,6115,7556,6193);
            Box(Lead,0,Span,8,17,7548,7559);
            for(int I=0;I<Bays;++I)for(int K=0;K<4;++K){
                const double X=(I+.5)*Span/Bays,Z=6320+316*K;
                Plane(Recess,X-86,X+86,12,Z,Z+170);
                Plane((I+K)%4?Glass:DeepGlass,X-80,X+80,14,Z+6,Z+164);
                Box(Lead,X-2,X+2,14,20,Z,Z+170);
                Box(Alloy,X-87,X+87,11,26,Z-4,Z);
                if((3*I+K)%7==0)Plane(Chalk,X-80,X+80,21,Z+89,Z+163);
                else if((I+3*K)%6==3){
                    // Outward opening side panels catch a different slice of sky.
                    const V A(X-84,18,Z),B(X-29,66,Z),Up(0,0,167);
                    Face(Glass,A,B,B+Up,A+Up,V(-1,1,0));
                    for(double F:{0.,1.})Rod(Forged,A+Up*F,B+Up*F,2.,5);
                    Rod(Forged,B,B+Up,2.,5);
                }
            }
        };
        North(V(-122309,-41409,0),V(-124569,-40975,0),7);
        North(V(-124569,-40975,0),V(-127078,-40294,0),8);
    }
    void UniVelos(){
        Frame(V(-122309,-41409,0),V(-124569,-40975,0));
        Block(1140,154,6232,912,96,61);
        Block(154,245,6281,23,10,114);
        if(!FApp::CanEverRender())return;
        Box(RedMetal,132,176,237,252,6164,6360);
        Box(Canvas,132,176,237,252,6360,6395);
        Letter(TEXT("1"),V(154,253,6378),21,FColor(25,29,29));
        const double Row[][5]={
            {283,97,7,6177.91,6172.84},
            {383,108,-4,6177.46,6172.34},
            {510,92,12,6178.29,6173.3},
            {650,101,-5,6177.71,6174.26},
            {789,106,8,6177.11,6175.46},
            {920,94,-6,6177.26,6176.45},
            {1090,103,6,6177.51,6177.51},
            {1255,103,1,6177.72,6177.94},
            {1434,105,-11,6181.85,6181.16},
            {1580,97,10,6185.19,6185.12},
            {1780,96,6,6189.44,6189.21},
            {1980,93,-7,6194.05,6193.34}};
        constexpr int Coats[]={Lead,Canvas,Pine,Oxblood,BridgeSteel,Amber,Forged};
        const V Start=Origin,U=Along,D=Out;
        int J=0;
        for(const auto& Slot:Row){
            const double A=Slot[2]*PI/180.;
            const V P=Start+Slot[0]*U+Slot[1]*D;
            Frame(P,P+108.*(FMath::Sin(A)*U+FMath::Cos(A)*D));
            Cycle(0,0,Coats[J++%7],Slot[3],Slot[4]-Slot[3]);
        }
    }
    void Hochschule6(){
        Frame(V(-112723,-38962,0),V(-109307,-39902,0));
        Box(Stone,-146,146,12,160,6110,6234);
        for(int K=0;K<6;++K){
            const double W=151.+K*16., Y=160.+K*37.;
            Box(Stone,-W,W,Y,Y+37,6105,6219.-K*15.);
        }
        for(double S:{-1.,1.}){
            Block(161*S,81,6405,31,28,191);
            Block(330*S,375,6150,18,14,36);
        }
        Block(330,375,6240,19,8,118);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto Flat=[&](int Id,double X,double W,double Y,double Z,double H){
            Face(Id,V(X-W,Y,Z),V(X+W,Y,Z),V(X+W,Y,Z+H),V(X-W,Y,Z+H),V::RightVector);
        };
        auto Bow=[&](int Id,double X,double Y,double Z,double R,double H,double D){
            auto Pt=[&](int K,double T){const double A=PI*K/12.;return V(X+(R+T)*FMath::Cos(A),Y,Z+(H+T)*FMath::Sin(A));};
            for(int K=0;K<12;++K)Face(Id,Pt(K,0),Pt(K+1,0),Pt(K+1,D),Pt(K,D),V::RightVector);
        };
        auto Bay=[&](double X,double Y,bool Corner,bool Middle){
            for(int K=0;K<4;++K){
                if(Middle && K==0 && X==0.)continue;
                const double Z=K==0?6337.:K==1?6849.:K==2?7333.:7795.;
                const double H=K==0?254.:K==1?266.:K==2?220.:205.;
                const double W=Middle?80.:K==3?57.:67.;
                if(K==3)Box(Lime,X-W-15,X+W+15,Y-220,Y,Z-44,Z+H+8);
                Flat(RedCedar,X,W,Y+3,Z,H);
                Flat(K%2?Glass:DeepGlass,X,W-7,Y+4,Z+7,H-14);
                Flat(RedCedar,X,3,Y+5,Z,H);
                Flat(RedCedar,X,W,Y+6,Z+.71*H,6);
                Box(Cap,X-W-17,X+W+17,Y-4,Y+21,Z-12,Z);
                Box(Lime,X-W-13,X+W+13,Y-5,Y+14,Z+H,Z+H+12);
                if(K==1 && !Corner && !Middle)for(double S:{-1.,1.})
                    Rod(Cap,V(X+S*(W+17),Y+16,Z+H+13),V(X,Y+16,Z+H+55),7,5);
                else if(K!=2)Bow(Cap,X,Y+16,Z+H+8,W+7,K==3?24.:29.,11);
            }
        };
        for(double S:{-1.,1.}){
            for(int K=0;K<6;++K)Bay(S*(890.+300.*K),-54,false,false);
            for(double X:{2850.,3260.})Bay(S*X,3,true,false);
            for(double X:{770.,2510.,2610.,3490.}){
                const double Y=X<2550.?-54.:3.;
                Box(Lime,X*S-33,X*S+33,Y-23,Y+14,6110,7705);
                for(int K=0;K<26;++K)Flat(Cap,X*S,33,Y+15,6157+K*59,4);
            }
            for(double Z:{6270.,6730.,7202.,7665.}){
                Box(Lime,S*1630-910,S*1630+910,-86,-21,Z,Z+22);
                Box(Cap,S*3050-494,S*3050+494,-9,41,Z,Z+24);
            }
            Box(Chalk,330*S-18,330*S+18,361,389,6111,6185);
            Rod(Lime,V(161*S,81,6220),V(161*S,81,6562),27,12);
            for(double Z:{6230.,6543.})Rod(Cap,V(161*S,81,Z),V(161*S,81,Z+25),34,14);
            Rod(Forged,V(S*114,164,6315),V(S*114,361,6235),2.4,6);
            for(double Y:{164.,361.})Rod(Forged,V(S*114,Y,6138),V(S*114,Y,Y<200?6315:6235),2.1,6);
            Box(WornWood,52*S-51,52*S+51,14,22,6234,6515);
            for(double Z:{6250.,6381.})Flat(Oak,52*S,40,23,Z,112);
            Rod(Brass,V(13*S,29,6334),V(13*S,29,6378),2.5,6);
        }
        for(double X:{-395.,0.,395.})Bay(X,17,false,true);
        for(double Z:{6683.,7202.,7665.})Box(Cap,-692,692,10,89,Z,Z+26);
        Box(Lime,-154,154,-195,48,8007,8020);
        Bow(Cap,0,48.5,8007,17,1,112);
        Bow(Cap,0,72,6514,106,105,18);Bow(Lime,0,49,8007,129,112,25);
        for(int K=0;K<12;++K){
            auto Edge=[](int I){return V(106*FMath::Cos(PI*I/12.),26,6514+105*FMath::Sin(PI*I/12.));};
            const V Hub(0,26,6514),P=Edge(K),Q=Edge(K+1);
            Face(DeepGlass,Hub,P,Q,Hub+(Q-Hub)*.001,V::RightVector);
            if(K%2==0)Rod(Brass,Hub+V(0,3,0),P+V(0,3,0),2.3,6);
        }
        Box(Vermilion,311,349,367,383,6185,6314);Box(Canvas,311,349,367,383,6314,6358);
        Letter(TEXT("6"),V(330,384,6336),25,FColor(35,32,27));
    }
    // Temporary hoarding around the sunken worksite, with a glazed viewing slot on the south side.
    void Baugrube(){
        const V P[]={{-115600,-36800,0},{-112600,-36800,0},{-112600,-33800,0},{-115600,-33800,0}};
        constexpr double GradeZ[4][13]={
            {6118,6112,6108,6104,6097,6095,6097,6094,6064,6076,6079,6087,6083},
            {6083,6076,6065,6055,6025,5995,5974,5931,5879,5835,5802,5775,5740},
            {5740,5689,5598,5460,5406,5404,5375,5404,5408,5459,5553,5615,5614},
            {5614,5627,5567,5509,5525,5516,5531,5732,5839,5891,5972,6093,6118}};
        for(int I=0;I<4;++I){
            Frame(P[I],P[(I+1)%4]);
            for(int J=0;J<12;++J){
                const double A=J*250.,B=A+250.,Z=FMath::Max(GradeZ[I][J],GradeZ[I][J+1]);
                const bool Window=I==2 && J==4;
                const bool Fence=I==0 && J<6;
                const double Top=Window?Z+86.:Fence?6198.:Z+260.;
                Box(Slate,A,B,-10,10,3230,Top);
                Box(I==0?RailBlue:TrafficYellow,A+.4,B-.4,-13,-10,Z-248,Top);
                Box(Grey,A,B,-14,-10,Z-253,Z+6);
                if(Window){
                    Block(A+125,0,Z+164,125,9,90);
                    Box(Slate,A,B,-10,10,Z+220,Z+260);
                    for(double S:{-1.,1.}){
                        Face(ClearPane,V(A,0,Top),V(B,0,Top),V(B,0,Z+220),V(A,0,Z+220),V(0,S,0));
                    }
                    Box(Alloy,A,B,-19,14,Top-5,Top+5);
                    Box(Alloy,A,B,-19,14,Z+216,Z+224);
                    Box(SbbBlue,A,B,-14,-10,Z+224,Z+260);
                }
                if(Fence)Block(A+125,0,6282,125,7,91);
                const double H=Fence?6368.:Z+260.;
                Box(Zinc,A-3,A+3,-16,14,Z-138,H+5);
                Box(Alloy,A,B,-17,14,H-4,H+3);
                if(!Window && !Fence){
                    Box(Linen,A+.4,B-.4,-15,-13,Z+163,Z+197);
                    for(int K=0;K<3;++K){
                        const double D=A+K*80.;
                        Face(RedMetal,V(D,-16,Z+163),V(D+35,-16,Z+163),V(D+66,-16,Z+197),V(D+31,-16,Z+197),-V::RightVector);
                    }
                }
            }
        }
        Frame(P[1],P[0]);
        Box(SbbBlue,240,1210,16,26,6185,6330);
        Letter(TEXT("Zukunft Bahnhof Bern"),V(725,28,6279),52,FColor::White);
        Letter(TEXT("Zugang Länggasse"),V(725,28,6220),37,FColor(235,218,154));
        Frame(P[3],P[2]);
        Letter(TEXT("Einblick"),V(1875,17,5648),26,FColor::White);
    }
    void GrosseSchanze(){
        Frame(V(-116810,-37400,5833),V(-115600,-37400,5833));
        for(int I=0;I<18;++I){
            const double H=16.*(I+1);
            Box(Stone,I*33,(I+1)*33,-165,165,-48,H);
            Box(Cap,I*33,I*33+5,-165,165,H,H+.65);
        }
        Box(Stone,594,1210,-165,165,-48,288);
        for(double S:{-151.,151.}){
            for(int I=0;I<18;I+=4){
                const double X=16.+I*33.;
                Rod(Forged,V(X,S,I*16.),V(X,S,103.+I*16.),2.3);
            }
            Rod(Zinc,V(16,S,103),V(577,S,375),3.3);
            Rod(Zinc,V(577,S,375),V(675,S,375),3.3);
            Rod(Forged,V(664,S,280),V(664,S,375),2.3);
            Block(298,S,199,295,5,184);
            Block(748.,S,338.,6.,6.,50.);
        }
        Frame(V(-103579,-41141,0),V(-102430,-41873,0));
        Box(Stone,30,Span-30,0,113,6030,6210);
        for(int I=0;I<5;++I){
            const double B=113.+I*39.,Z=6193.-I*17.;
            Box(Stone,30,Span-30,B,B+39,6050,Z);
            Box(Grey,30,Span-30,B+34,B+39,Z,Z+.45);
        }
        if(!FApp::CanEverRender())return;
        const double C=Span*.5;
        // Three timber portals, radial transoms, paired upper windows and sandstone orders.
        for(double Z:{6679.,6738.,7182.,7778.,7853.,7930.}){
            const double E=Z>=7778.?85.:50.;
            Box(Cap,-41,Span+41,0,E,Z,Z+24);
            Box(Grey,-43,Span+43,E-12,E+6,Z+24,Z+32);
            Box(Bronze,-46,Span+46,E-4,E+9,Z+32,Z+36);
        }
        for(int J=0;J<3;++J){
            const double X=C+(J-1)*427.;
            Box(DeepGlass,X-139,X+139,1,8,6210,6661);
            Arch(X,55,6576,136,77,46,6679);
            for(double S:{-1.,1.}){
                const double U=X+S*66.;
                Box(Oak,U-65,U+65,9,20,6210,6489);
                for(double H:{6232.,6325.}){
                    Box(WornWood,U-55,U+55,20,23,H,H+75.);
                    Box(Oak,U-49,U+49,23,26,H+6,H+69);
                }
                Box(Glass,U-49,U+49,21,25,6423,6475);
                Rod(Brass,V(X+S*13.,31,6309),V(X+S*13.,31,6372),3.5);
                Box(Cap,X+S*141.-8,X+S*141.+8,2,59,6211,6581);
            }
            Box(Bronze,X-135,X+135,12,37,6489,6500);
            for(int T=-3;T<=3;++T){
                const double Angle=T*.41;
                Rod(Bronze,V(X,18,6576),V(X+FMath::Sin(Angle)*136.,18,6576.+FMath::Cos(Angle)*77.),2.3);
                Box(Bronze,X+T*41.-2,X+T*41.+2,11,19,6498,6576);
            }
            for(double Z:{6789.,7245.}){
                const bool High=Z>7000.;
                Box(J==1 && High?Glass:DeepGlass,X-137,X+137,2,11,Z,Z+(High?489.:315.));
                if(High)Arch(X,60,Z+392,132,91,42,7778);
                for(int M=-2;M<=2;++M){
                    const double U=X+M*66.;
                    Box(Bronze,U-4,U+4,11,19,Z,Z+(High?(M==0?481.:FMath::Abs(M)==2?392.:468.):316.));
                }
                for(int N=1;N<=3;++N){
                    const double H=Z+N*99.;
                    Box(Bronze,X-134,X+134,11,20,H,H+5);
                }
                Box(Cap,X-151,X+151,2,95,Z-21,Z-2);
                if(!High)continue;
                for(int N=-9;N<=9;++N)Rod(Forged,V(X+N*15.,86,Z),V(X+N*15.,86,Z+64),1.7,5);
                Rod(Forged,V(X-143,86,Z+64),V(X+143,86,Z+64),3.5);
            }
        }
        for(int I=0;I<=3;++I){
            const double X=C+(I-1.5)*427.;
            for(int N=0;N<15;++N)Box(N%4?Cap:Grey,X-71,X+71,0,57.+N%3,6211.+31.*N,6240.+31.*N);
            Box(Cap,X-70,X+70,0,78,6736,7760);
            for(double Offset:{-50.,50.})Rod(Cap,V(X+Offset,72,6760),V(X+Offset,72,7725),17,12);
            for(int N=0;N<4;++N)Box(Cap,X-64-N*6,X+64+N*6,10,92+6*N,7708+17*N,7724+17*N);
            for(double S:{-1.,1.})Rod(Brass,V(X+S*44.,89,7761),V(X+S*44.,99,7761),12,14);
        }
        for(int I=0;I<36;++I)Box(Cap,I*Span/36.,I*Span/36.+22,65,98,7904,7928);
        Box(Lead,-69,Span+69,12,110,7970,7998);
        Letter(TEXT("U N I V E R S I T Ä T    B E R N"),V(C,91,7831),39,FColor(65,56,44));
        // Pediment in front of the existing surveyed mansard, no second roof.
        Rod(Cap,V(C,-41,8193),V(C,31,8193),179,32);
        Rod(Bronze,V(C,31,8193),V(C,37,8193),132,32);
        Rod(Chalk,V(C,37,8193),V(C,42,8193),118,32);
        for(int J=0;J<12;++J){
            const double A=J*PI/6.;
            const V D(FMath::Sin(A),0,FMath::Cos(A)),O(C,44,8193);
            Rod(Lead,O+D*94.,O+D*111.,3.,6);
        }
        Rod(Lead,V(C,48,8193),V(C-47,48,8228),5.);
        Rod(Lead,V(C,50,8193),V(C+69,50,8256),4.);
        for(double S:{-1.,1.}){
            for(int I=0;I<10;++I){
                const double X=C+S*(185.+42.*I);
                Rod(Cap,V(X,24,7998),V(X,24,8076),9.,8);
            }
            Rod(Cap,V(C+S*138,24,8076),V(C+S*598,24,8076),13.,8);
            Rod(Cap,V(C+S*593,24,7981),V(C+S*593,24,8117),30.,14);
            Rod(Brass,V(C+S*593,24,8117),V(C+S*593,24,8150),17.,14);
        }
    }
    void Kunsthalle(){
        Frame(V(-18883,25751,0),V(-18779,26332,0));
        auto P=[](int I,double R,double Z){const double A=I*UE_DOUBLE_PI/32.;return V(R*FMath::Sin(A),R*FMath::Cos(A),Z);};
        for(int I=-16;I<16;++I){
            const V N=P(I,1,0)+P(I+1,1,0);
            const int Steps=I>=-8 && I<8?8:1;
            for(int J=0;J<Steps;++J){
                const double R=590.+34.*J,H=3251.-15.5*J,In=J?R-34.:60.,Low=J+1<Steps?H-15.5:3050.;
                Face(Stone,P(I,In,H),P(I+1,In,H),P(I+1,R,H),P(I,R,H),V::UpVector);
                Face(Stone,P(I,R,H),P(I+1,R,H),P(I+1,R,Low),P(I,R,Low),N);
                if(J && (I==-8 || I==7)){
                    const int K=I<0?-8:8;
                    Face(Stone,P(K,In,H),P(K,R,H),P(K,R,3050),P(K,In,3050),V(K,-8,0));
                }
            }
            Face(Chalk,P(I,55,3672),P(I+1,55,3672),P(I+1,596,3672),P(I,596,3672),-V::UpVector);
            Face(Chalk,P(I,596,3672),P(I+1,596,3672),P(I+1,596,3818),P(I,596,3818),N);
            for(double Z:{3680.,3774.,3808.})Rod(Z<3700?Cap:Lead,P(I,598,Z),P(I+1,598,Z),Z<3700?4.:9.,7);
        }
        for(double S:{-1.,1.}){
            for(int J=0;J<2;++J){
                const double X=S*(J?389.:134.),Y=J?395.:525.;
                Box(Stone,X-22,X+22,Y-24,Y+24,3250,3673);
                Box(Chalk,X-21,X+21,Y+24,Y+26,3259,3663);
                for(double H:{3251.,3663.})Box(Cap,X-24,X+24,Y-25,Y+27,H,H+9);
            }
            const double X=S*937.;
            Box(Lime,X-331,X+331,-3,4,2960,3918);
            Box(Cap,X-336,X+336,-2,22,3768,3798);
            Box(Lead,X-336,X+336,0,24,3916,3926);
            Box(Chalk,X-72,X+72,4,15,3330,3516);
            Rod(Cap,V(X,4,3847),V(X,14,3847),43.,28);
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V O=Origin,T=Along,U=Out;
        for(double S:{-1.,1.}){
            const double A=S*.51;
            Origin=O+(T*FMath::Sin(A)+U*FMath::Cos(A))*596.;
            Along=T*FMath::Cos(A)-U*FMath::Sin(A);
            Out=U*FMath::Cos(A)+T*FMath::Sin(A);
            Box(Chalk,-118,118,-19,1,3688,3763);
            Letter(TEXT("Kunsthalle"),V(0,2,3724),43.,FColor(35,29,25));
        }
        Frame(V(-19179,25653,0),V(-19121,25991,0));
        const double C=Span*.5;
        Box(Grey,C-105,C+105,-1,11,3250,3543);
        Box(Recess,C-92,C+92,11,12,3251,3529);
        Rod(Bronze,V(C,0,3598),V(C,11,3598),41.,28);
        Rod(DeepGlass,V(C,11,3598),V(C,13,3598),35.,28);
        for(double S:{-1.,1.}){
            const double X=C+S*45.;
            Box(WornWood,X-44,X+44,11,14,3251,3526);
            for(double Z:{3270.,3438.}){
                Box(Oak,X-24,X+24,14,16,Z,Z+68);
                Box(WornWood,X-19,X+19,16,18,Z+6,Z+62);
            }
            Rod(Oak,V(X,14,3388),V(X,17,3388),21.,24);
            Rod(Brass,V(C+S*10.,14,3382),V(C+S*10.,22,3382),4.,14);
        }
        for(int J=0;J<2;++J){
            if(J)Frame(V(-19121,25991,0),V(-19237,26129,0));
            else Frame(V(-19339,25563,0),V(-19179,25653,0));
            const double X=Span*.5;
            Box(Cap,X-49,X+49,-1,6,3328,3523);
            Box(DeepGlass,X-43,X+43,6,9,3334,3516);
            Box(J?Oxblood:Pine,X-39,X+39,9,10,3370,3493);
            Letter(TEXT("K B"),V(X,11,3448),27,FColor::White);
        }
        Frame(V(-18809,25066,0),V(-18576,26368,0));
        Box(Lime,-1,Span+1,-3,4,3924,4269);
        Box(Chalk,-12,Span+12,0,30,4247,4273);
        for(int I=0;I<6;++I){
            const double X=Span*.5+(I-2.5)*185.;
            Box(Recess,X-60,X+60,4,9,3938,4213);
            Box(Glass,X-56,X+56,9,12,3942,4208);
            for(int K=-2;K<=2;++K)Box(Canvas,X+K*28-2,X+K*28+2,12,17,3942,4208);
            for(int K=0;K<=6;++K)Box(Canvas,X-58,X+58,12,18,3940.+44*K,3944.+44*K);
            Box(Chalk,X-66,X+66,5,26,3930,3940);
        }
    }
    // Directional shelter on the museum side of Helvetiaplatz, in the local track frame.
    void Pavillon52(){
        Frame(V(48083.5,70257.5,5300),V(47849,70437,5300));
        Box(Stone,-151,151,-7,102,12,125);
        for(int I=1;I<=8;++I){
            const double D=102.+31.*(I-1);
            Box(Stone,-151,151,D,D+31,-17,125.-12.25*I);
        }
        Box(Lime,-295,295,-7,3,85,612);
        Box(Cap,-296,296,-6,6,-9,87);
        for(int J=0;J<14;++J)Box(Lime,-295,295,2,7,88+37*J,123+37*J);
        Box(Cap,-300,300,-8,57,607,620);
        Box(Lime,-322,322,-10,78,619,633);
        Box(Lead,-85,85,6,12,125,410);
        Arch(0,28,347,84,59,16,415);
        for(double S:{-1.,1.}){
            Box(Cap,S*94-10,S*94+10,6,28,125,347);
            for(double H:{142.,265.}){
                Box(Forged,S*42-36,S*42+36,11,16,H,H+71);
                Box(Lead,S*42-31,S*42+31,16,18,H+6,H+65);
            }
            Rod(Brass,V(S*17,16,228),V(S*17,26,228),5.,14);
            Rod(Forged,V(S*217,159,17),V(S*217,159,467),4.);
            Rod(Forged,V(S*217,159,326),V(S*217,11,409),3.);
            Block(S*217,159,243,5,5,226);
            const double U=S*526.;
            Box(Lime,U-220,U+220,-120,-97,-56,597);
            Box(Cap,U-223,U+223,-120,-88,-80,124);
            Sash(U,-94,149,188,243,2,false);
            Box(Cap,U-232,U+232,-121,-12,605,633);
            Rod(Cap,V(S*368,81,635),V(0,81,839),10,8);
            Box(Cap,U-81,U+81,-154,-16,670,829);
            Sash(U,-14,681,91,133,2,false);
            for(double R:{-1.,1.}){
                const V K(U+R*94,1,831),T(U,1,879);
                Face(Lime,K,V(U,1,831),T,K+V(0,0,1),V::RightVector);
                Face(Lead,K,T,T-V(0,208,0),K-V(0,208,0),V::UpVector);
                Rod(Cap,K,T,6.);
            }
        }
        Box(ClearPane,-229,229,7,160,415,419);
        Box(Forged,-234,234,156,165,408,422);
        for(int K=-5;K<=5;++K)Box(K%2?Zinc:Lead,K*42-19,K*42+19,156,162,370+(K%2?3:0),408);
        for(int K=0;K<20;++K){
            auto Rim=[](int I){const double A=I*UE_DOUBLE_PI*.1;return V(74.*FMath::Cos(A),13,691.+39.*FMath::Sin(A));};
            const V A=Rim(K),B=Rim(K+1),C(0,13,691);
            Face(DeepGlass,A,B,C+(B-C)*.0001,C+(A-C)*.0001,V::RightVector);
            Rod(Cap,A,B,6.);
        }
    }
    void Thunplatz(){
        // KGS 656. Terrain depression without a surveyed monument mesh.
        Frame(V(53900,69900,5300),V(53360,70900,5300));
        auto Rim=[](int I,double D,double Z){
            const double A=I*UE_DOUBLE_PI/32.;
            return V((810.+D)*FMath::Cos(A),-530.+(1030.+D)*FMath::Sin(A),Z);
        };
        for(int I=0;I<32;++I){
            const V A=Rim(I,0,47),B=Rim(I+1,0,47),U=Rim(I,-25,47),W=Rim(I+1,-25,47);
            Face(Stone,A,B,W,U,V::UpVector);
            Face(Stone,A,B,B-V(0,0,151),A-V(0,0,151),V(A.X,A.Y+530,0));
            Face(Cap,U,W,W-V(0,0,29),U-V(0,0,29),V(-U.X,-U.Y-530,0));
            for(int Id:{int(Slate),int(Ridge)}){
                const double Z=Id==Slate?20.:23.;
                Face(Id,Rim(I,-24,Z),Rim(I+1,-24,Z),V(W.X,-544,Z),V(U.X,-544,Z),V::UpVector);
            }
        }
        Box(Stone,-856,856,-625,-531,-110,101);
        Box(Stone,-375,375,-798,-592,-110,831);
        Box(Cap,-389,389,-807,-575,817,858);
        Box(Lead,-286,286,-812,-587,858,878);
        Box(Cap,-137,137,-778,-593,878,984);
        Box(Lime,-151,151,-797,-562,975,998);
        for(double S:{-1.,1.}){
            const double X=S*470;
            Box(Stone,X-95,X+95,-768,-558,88,167);
            for(double D:{-1.,1.})Box(Stone,X+71*D-24,X+71*D+24,-768,-558,167,289);
            Arch(X,-558,289,47,25,210,446);
            Box(Cap,S*460-106,S*460+106,-781,-549,446,471);
            Box(Lime,S*340-17,S*340+17,-592,-556,472,802);
            Box(Cap,S*142-41,S*142+41,-595,-547,101,407);
            Box(Stone,127*S-25,127*S+25,-481,-431,-20,108);
            Rod(Cap,V(127*S,-456,107),V(127*S,-456,403),19.,12);
            Block(S*127,-456,236,19,19,170);
            const V P(222*S,-514,860),Q(0,-514,952);
            Face(Lime,P,Q,Q-V(0,0,94),P-V(0,0,2),V::RightVector);
            Face(Grey,P,P-V(0,100,0),Q-V(0,100,0),Q,V::UpVector);
            Rod(Cap,P,Q,11.,8);
            Box(Stone,824*S-37,824*S+37,-577,-503,-107,167);
            const V C(824*S,-540,166),T(824*S,-540,555);
            for(double D:{-1.,1.}){
                Face(Cap,C+V(-31,D*31,0),C+V(31,D*31,0),T+V(11,D*11,0),T+V(-11,D*11,0),V(0,D,0));
                Face(Cap,C+V(D*31,-31,0),C+V(D*31,31,0),T+V(D*11,11,0),T+V(D*11,-11,0),V(D,0,0));
            }
            Block(824*S,-540,360,23,23,195);
            Rod(Brass,V(824*S,-540,551),V(824*S,-540,575),15.,14);
        }
        Arch(0,-548,282,101,90,46,406);
        Box(Cap,-193,193,-592,-392,401,457);
        Letter(TEXT("MVSIS ET PATRIAE"),V(0,-390,428),24,FColor(67,63,48));
        Box(Recess,-85,85,-592,-582,459,704);
        Arch(0,-550,698,85,63,34,799);
        for(int I=-7;I<=7;++I){
            Rod(Forged,V(11*I,-578,460),V(11*I,-578,703),1.6,6);
            Rod(Brass,V(0,-575,701),V(11*I,-575,759-I*I*.7),1.8,6);
            Rod(Forged,V(24*I,-410,454),V(24*I,-410,542),2.5,6);
        }
        Box(Brass,-173,173,-416,-404,542,548);
        Rod(Brass,V(0,-514,859),V(0,-489,859),38,18);
        for(int I=0;I<6;++I){
            const double D=-531.+42.*I,H=111.-15.*I;
            Box(Stone,-99,99,D,D+42.,16,H);
            Box(Ridge,-87,87,D,D+43.,H-15.6,H+2.);
        }
        for(double U:{-245.,245.}){
            const V C(U,585,0);
            auto Lip=[&](double R,double H,int J){const double A=UE_DOUBLE_PI*J/10.;return C+V(R*FMath::Cos(A),R*FMath::Sin(A),H);};
            for(int J=0;J<20;++J){
                const V P=Lip(67,36,J),Q=Lip(67,36,J+1);
                Face(Concrete,Lip(30,2,J),Lip(30,2,J+1),Q,P,P-C);
            }
            Rod(Concrete,C+V(0,0,36),C+V(0,0,42),67,20);
            Rod(Recess,C+V(0,0,42),C+V(0,0,43),61,20);
            Block(U,585,23,49,49,19);
        }
        // Keep the original flat canopy at 5461 cm. Replace the opaque survey envelope.
        Frame(V(50781,66862,5230),V(51447,66989,5230));
        Block(338,-163,111,326,5,119);
        Block(249,-119,25,195,22,24);
        if(FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer){
            Box(Zinc,1,686,-190,-1,225,230.8);
            Box(Lead,1,686,-5,1,221,229);
            for(double X:{17.,231.,445.,659.}){
                Rod(Alloy,V(X,-163,-10),V(X,-163,226),4.5);
                Rod(Alloy,V(X,-163,184),V(X,-31,225),3.5);
                Box(Zinc,X-4,X+4,-178,-9,220,225);
                if(X>600.)continue;
                const V A(X+4,-163,22),B(X+210,-163,22),H(0,0,195);
                for(double D:{-1.,1.})Face(ClearPane,A,B,B+H,A+H,V(0,D,0));
                for(double Z:{96.,103.})Box(Chalk,X+4,X+210,-165,-161,Z,Z+2.);
            }
            for(double X:{78.,249.,420.})Box(Concrete,X-9,X+9,-141,-100,-8,44);
            for(int J=0;J<6;++J){
                Box(Oak,54,444,-143+8*J,-137+8*J,44,49);
                Box(Oak,54,444,-152,-147,60+7*J,65+7*J);
            }
            for(double X:{78.,420.})Rod(Forged,V(X,-148,40),V(X,-153,101),3.);
            Box(Vermilion,462,643,-161,-157,178,212);
            Letter(TEXT("Thunplatz"),V(553,-156,195),22,FColor::White);
        }
        const V Kiosk=At(V(779,-123,21));
        Frame(Kiosk,Kiosk+Along*100.);
        TicketMachine(TEXT("Thunplatz"),TEXT(""),false);
    }
    void HelvetiaMuseen(){
        auto Panel=[&](int Id,double A,double B,double D,double L,double H){
            Face(Id,V(A,D,L),V(B,D,L),V(B,D,H),V(A,D,H),V::RightVector);
        };
        const bool Draw=FApp::CanEverRender();
        Frame(V(-29243,28967,0),V(-25249,28222,0));
        // The small museum apron meets sloping forecourt paving on three sides.
        Box(Stone,3354,3764,0,201,2900,3010);
        Box(Stone,3335,3783,201,241,2900,2999);
        Block(3559,14,3160,198,12,165);
        Block(3559,81,3361,212,83,10);
        const double Planters[][2]={{830,2914.6},{1260,2925.1},{1745,2943.43},{2060,2948.59}};
        for(const auto& Pot:Planters){
            const double U=Pot[0],Z=Pot[1];
            Block(U,303,Z+25,35,35,35);
            if(!Draw)continue;
            Rod(Forged,V(U,303,Z-14),V(U,303,Z+54),34,16);
            Rod(Lead,V(U,303,Z+49),V(U,303,Z+56),36,16);
            Rod(Oak,V(U,303,Z+56),V(U,303,Z+57),32,16);
        }
        if(Draw){
            auto Strip=[&](bool Rose){
                const int N=Rose?7:16,Trim=Rose?RedCedar:Forged;
                const double Pitch=Span/N;
                Box(Grey,0,Span,-5,11,2825,3080);
                if(Rose)Box(Linen,0,Span,-4,9,3080,4025);
                else PlasterSkin(PaintedPlaster,0,Span,9,3080,4025,3080);
                for(double Z:{3274.,3633.,3959.})Box(PaleStone,0,Span,9,23,Z,Z+10);
                Box(Lead,-4,Span+4,0,44,4017,4031);
                for(int K=0;K<N;++K){
                    const double X=Pitch*(K+.5);
                    for(int J=0;J<3;++J){
                        if(!Rose && (K==13 || K==14) && J<2)continue;
                        const double Z=J==0?3081.:J==1?3374.:3694.;
                        const double H=J==0?3223.:Z+168;
                        const int FrameId=J || Rose?Trim:Bronze;
                        Panel(Recess,X-106,X+106,15,Z-3,H+3);
                        for(int I=-1;I<=1;++I){
                            const double C=X+I*67;
                            Panel((K+J+I)%4?Glass:DeepGlass,C-31,C+31,17,Z,H);
                            if((I+K*2+J)%9==0)Panel(LitShade,C-30,C+30,18,H-42,H-22);
                        }
                        for(double A:{-101.,-33.5,33.5,101.})Box(FrameId,X+A-2.7,X+A+2.7,15,23,Z,H);
                        Box(PaleStone,X-109,X+109,11,29,Z-8,Z-3);
                        if((Rose && K>=3 && J==2) || (!Rose && K>=9 && K<=11 && !J))
                            Panel(Canvas,X-100,X+100,25,Z+19,H+7);
                    }
                }
            };
            Strip(false);
            Panel(DeepGlass,3367,3751,17,3010,3350);
            Panel(Glass,3380,3738,19,3427,3520);
            Box(PaleStone,3365,3753,19,34,3417,3427);
            for(double A:{3369.,3460.,3559.,3658.,3749.})Box(Alloy,A-3,A+3,17,31,3010,3351);
            for(double A:{3509.,3608.})Panel(RedMetal,A-43,A+43,25,3124,3160);
            Box(Forged,3346,3772,14,164,3351,3372);
            Box(LitShade,3391,3724,129,134,3349,3351);
            Letter(TEXT("A L P I N E S   M U S E U M"),V(3559,26,3591),44,FColor(31,29,30));
            // Exhibition content is original. Preserve the large red textile field and its rail.
            Box(Forged,2230,3030,16,41,3638,3645);
            Panel(Vermilion,2240,3020,37,3263,3638);
            Letter(TEXT("BERGE IN BEWEGUNG"),V(2630,39,3561),59,FColor(255,250,224));
            for(int I=0;I<14;++I){
                const V A(2243+55*I,38,3330+(I%5)*17),B(2298+55*I,38,3330+((I+1)%5)*17);
                for(int J=0;J<4;++J)Rod(Chalk,A-V(0,0,17*J),B-V(0,0,17*J),.8,4);
            }
            for(int K=0;K<8;++K){
                const double X=181+K*248;
                const V A(X,22,3272),B(X+246,22,3272),D(0,218,-81);
                Face(Canvas,A,B,B+D,A+D,V::UpVector);
                Face(Chalk,A+D,B+D,B,A,-V::UpVector);
                Panel(Chalk,X,X+246,240,3173,3191);
                Rod(Alloy,A-V(0,0,119),A+D,1.9,5);
            }
            Frame(V(-25249,28222,0),V(-23485,27894,0));
            Strip(true);
        }
        Frame(V(-23212,27169,0),V(-23434,25972,0));
        Box(Stone,357,861,0,181,3108,3241);
        for(int I=0;I<4;++I){
            const double D=181+42*I,Z=3225-16*I;
            Box(Stone,329-26*I,889+26*I,D,D+42,3108,Z);
            if(Draw)Box(PaleStone,331-26*I,887+26*I,D+38,D+42,Z,Z+.6);
        }
        Block(609,17,3390,155,14,157);
        if(!Draw)return;
        PlasterSkin(WornPlaster,0,Span,9,3100,4314,3228);
        Box(PaleStone,0,Span,-4,16,3108,3220);
        Box(Lead,-14,Span+14,-5,38,4308,4320);
        for(double X:{320.,512.,706.,898.}){
            for(double Z:{3678.,3928.}){
                Panel(Recess,X-69,X+69,12,Z-5,Z+214);
                Panel(Glass,X-60,X+60,16,Z+3,Z+205);
                for(double A:{-62.,0.,62.})Box(Bronze,X+A-2,X+A+2,16,21,Z,Z+210);
                for(double Y:{Z+143,Z+178})Box(Bronze,X-63,X+63,16,21,Y,Y+5);
                Box(PaleStone,X-75,X+75,11,29,Z-9,Z-4);
                if(Z>3900)for(int J=-5;J<=5;++J)Rod(Forged,V(X+10*J,28,Z),V(X+10*J,28,Z+49),1.1,4);
            }
        }
        for(double S:{-1.,1.}){
            const double X=609+S*197;
            Rod(Alloy,V(X,18,3642),V(X,121,4100),3,6);
            for(int J=0;J<8;++J){
                const V A(X+7.*FMath::Sin(1.5*J),115,4080-43*J);
                const V B(X+7.*FMath::Sin(1.5*(J+1)),115,4037-43*J),D(S*12,-69,0);
                for(double M:{-1.,1.})Face(J%2?Vermilion:Canvas,A,B,B+D,A+D,V(M,0,0));
            }
            const double U=609+S*312;
            Panel(DeepGlass,U-66,U+66,18,3357,3565);
            Box(Bronze,U-2,U+2,18,24,3357,3565);Box(Bronze,U-65,U+65,18,24,3480,3487);
            Box(PaleStone,U-73,U+73,14,33,3350,3357);
        }
        Panel(Recess,444,774,17,3241,3561);
        Panel(Glass,518,700,19,3241,3467);
        for(double U:{512.,609.,706.})Box(Zinc,U-4,U+4,19,25,3241,3467);
        for(double U:{462.,756.})Box(Oak,U-14,U+14,17,34,3241,3561);
        Box(Zinc,509,709,19,25,3434,3441);
        Letter(TEXT("S C H U L W A R T E"),V(609,16,4238),54,FColor(46,48,45));
        Rod(LitShade,V(609,64,3514),V(609,64,3522),26.,18);
        Rod(Lead,V(609,64,3522),V(609,28,3560),2.,6);
    }
    void HelvetiaStop(){
        Frame(V(-18537,30335,0),V(-13000,33325,0));
        for(double U:{1470.,1820.,2180.,2540.}){
            const double Z=U<1600?3028.:U<2000?3018.:U<2350?3009.:3007.;
            Rod(Alloy,V(U,660,Z-18),V(U,660,3304),5.5);
            Rod(Alloy,V(U,660,3260),V(U,457,3304),3.5);
            Rod(Zinc,V(U,660,Z-14),V(U,660,Z+12),9.,14);
            Block(U,660,(3303.+Z)*.5,6,6,(3303.-Z)*.5);
        }
        Block(2005,660,3147,538,5,129);Block(2002,616,3036,291,21,25);
        Block(3100,570,3136,7,7,166);Block(3700,560,3155,7,7,168);
        Block(2005,585,3309,625,134,5);
        if(!FApp::CanEverRender())return;
        Box(Lead,1380,2630,450,718,3304,3314);
        Box(Chalk,1380,2630,448,451,3306,3313);
        for(int I=0;I<12;++I)Box(Alloy,1395+I*108,1398+I*108,455,715,3300,3304);
        for(double U:{1645.,2000.,2360.}){
            Box(ClearPane,U-170,U+170,657,659,3041,3297);
            for(double Z:{3118.,3124.,3296.})Box(Z>3200.?Zinc:Chalk,U-171,U+171,655,662,Z,Z+2.);
        }
        for(int J=0;J<6;++J){
            const double Y=591.+J*8.;
            Box(Oak,1711,2293,Y,Y+6,3058,3064);
            Box(Oak,1711,2293,642,647,3079+J*8,3085+J*8);
        }
        for(double X:{1740.,2000.,2260.}){
            Box(Forged,X-5,X+5,603,632,2992,3059);
            Rod(Alloy,V(X,637,3054),V(X,650,3120),2.4);
            Rod(Alloy,V(X,600,3059),V(X,600,3088),2.);
            Rod(Alloy,V(X,600,3088),V(X,641,3088),2.);
        }
        Rod(Alloy,V(3100,570,2986),V(3100,570,3310),6.);
        Box(Lead,3000,3200,558,582,3220,3290);
        Box(Recess,3003,3197,555,558,3224,3286);
        Rod(Alloy,V(3700,560,2990),V(3700,560,3350),6.);
        Box(Lead,3627,3773,546,572,3250,3280);
        Box(SbbBlue,3679,3721,546,572,3198,3240);
        Box(Alloy,2385,2490,638,657,3107,3259);
        Box(Canvas,2390,2485,635,638,3112,3253);
        Box(Vermilion,2390,2485,633,635,3234,3253);
        for(int I=0;I<15;++I){
            const double Z=3121.+I*7.;
            for(double X:{2395.,2441.})Box(I%4?Lead:Vermilion,X,X+25+(I*7)%14,632,635,Z,Z+1.3);
        }
        Rod(Lead,V(3700,570,3340),V(3700,541,3340),46.,32);
        Rod(Canvas,V(3700,541,3340),V(3700,539,3340),42.,32);
        const V Centre(3700,538,3340);
        for(int J=0;J<60;++J){
            const double A=J*PI/30.;const V D(FMath::Sin(A),0,FMath::Cos(A));
            Rod(Lead,Centre+D*(J%5?36.:31.),Centre+D*40.,J%5?.43:1.27,5);
        }
        Rod(Lead,Centre,Centre+V(-17,-1,13),2.);
        Rod(Lead,Centre,Centre+V(23,-2,22),1.45);
        Rod(Vermilion,Centre,Centre+V(9,-3,-32),.76);
        Rod(Vermilion,Centre+V(7,-3,-25),Centre+V(7,-4,-25),3.8,14);
        // Reverse both axes so the lettering faces waiting passengers and the tracks.
        Along=-Along;Out=-Out;
        Letter(TEXT("Helvetiaplatz"),V(-3700,-545,3265),14,FColor::White);
        Letter(TEXT("B"),V(-3700,-545,3219),31,FColor::White);
        Letter(TEXT("Thunstrasse"),V(-3100,-554,3272),16,FColor(255,194,71));
        Letter(TEXT("6     7     8"),V(-3100,-554,3242),20,FColor(255,194,71));
        Along=-Along;Out=-Out;
    }
    // Red ticket dispenser and stop column on the south side of the Nydeggasse.
    void NydeggStop(){
        Frame(V(34000,-22336,2205),V(33600,-22379,2205));
        TicketMachine(TEXT("Nydegg"),TEXT("12"));
    }
    void TicketMachine(const TCHAR* Stop,const TCHAR* Route,bool bPost=true){
        Box(Stone,-53,53,-32,32,-19,63);
        Block(0,0,118,58,33,59);
        if(bPost)Block(-144,0,146,24,10,164);
        if(!FApp::CanEverRender())return;
        Box(Concrete,-54,54,-33,33,-8,64);
        Wear(V(52.8,33,34),true,24.,true);
        Box(Vermilion,-58,58,-34,34,64,183);
        Box(Zinc,-51,51,34,37,70,175);
        Box(Lead,-49,14,37,39,113,163);
        Box(Glass,-44,9,39,40,118,158);
        for(double Z:{126.,138.,150.}){
            Box(Chalk,-40,-18,40,41,Z,Z+6); Box(SbbBlue,-14,5,40,41,Z,Z+6);
        }
        Box(Recess,-42,20,38,44,78,99);
        Box(Alloy,-43,21,44,50,78,80);
        for(int J=0;J<12;++J){
            const double U=23.+(J%3)*7.,H=114.+(J/3)*8.;
            Box(J==2?Myrtle:Lead,U,U+5,38,40,H,H+5);
        }
        Box(Brass,21,43,38,40,150,155);
        Box(Vermilion,-59,59,34,49,175,184);
        Letter(TEXT("Tickets"),V(-5,50,179),10,FColor::White);
        if(!bPost)return;
        Box(Lead,-168,-120,-12,12,-11,316);
        Box(Vermilion,-168,-120,12,13,291,316);
        Box(Chalk,-166,-122,12,13,142,234);
        for(int I=0;I<10;++I)Box(I%3?Grey:Oxblood,-163,-126+I%4,13,14,152+8*I,154+8*I);
        Letter(Stop,V(-144,14,304),10,FColor::White);
        Letter(Route,V(-144,14,265),26,FColor::White);
    }
    void Wabern(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const V Corners[]={{-17066,200162,0},{-16625,200435,0},{-16343,199973,0},{-16782,199702,0}};
        for(int J=0;J<4;++J){
            Frame(Corners[J],Corners[(J+1)%4]);
            const double C=Span*.5;
            Box(Chalk,0,Span,-5,8,5910,8177);
            Box(Lead,-27,Span+27,-6,38,8160,8183);
            for(int I=0;I<6;++I){
                const double X=23.+I*(Span-46.)/6.;
                Box(Recess,X,X+(Span-46.)/6.-11,8,11,7430,8115);
                for(int L=0;L<26;++L)Box(Forged,X+1,X+(Span-46.)/6.-12,11,13,7440.+25.*L,7443.+25.*L);
            }
            for(double Z:{7648.,7878.})Box(Chalk,12,Span-12,10,15,Z,Z+13);
            if(J==0 || J==3)for(double Z:{5960.,6380.,6770.}){
                Box(DeepGlass,C+128,C+153,8,12,Z,Z+119);
                Box(Grey,C+122,C+159,8,24,Z-7,Z);
            }
            const V Centre(C,16,7200);
            auto Q=[&](double T,double R,double D){return Centre+V(R*FMath::Sin(T*PI/30.),D,R*FMath::Cos(T*PI/30.));};
            for(int K=0;K<60;++K){
                for(double R:{164.,214.})Rod(Bronze,Q(K,R,0),Q(K+1,R,0),3.8,6);
                Rod(Recess,Q(K,214,0),Q(K,220,0),K%5?1.3:3.,5);
                if(K%5)continue;
                const char* Hours[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
                const char* Digits=Hours[K/5]; int N=0; while(Digits[N])++N;
                const V Tangent=Q(K+15,1,0)-Centre;
                for(int I=0;I<N;++I){
                    const V Offset=Tangent*((I-(N-1)*.5)*21.);
                    const V L=Q(K,167,2)+Offset,H=Q(K,211,2)+Offset;
                    if(Digits[I]=='I')Rod(Recess,L,H,3.,5);
                    else for(double Side:{-1.,1.})Rod(Recess,L-Tangent*(Digits[I]=='V'?0.:Side*8.),H+Tangent*(Side*8.),2.7,5);
                }
            }
            Rod(Recess,Q(50.833,-38,9),Q(50.833,124,9),10.,8);
            Rod(Recess,Q(10,-39,15),Q(10,173,15),6.,8);
            Rod(Bronze,Centre,Centre+V(0,24,0),16,20);
        }
    }
    // Helvetiaplatz. Existing closed portal with an interpretation of the blue and gold mosaic.
    void MfK(){
        Frame(V(-13105,51276,0),V(-13464,51340,0));
        Block(-750,1120,3440,56,56,430);
        if(!FApp::CanEverRender())return;
        Box(RailBlue,-48,-28,-1083,198,2940,3508);
        Box(RailBlue,-28,826,1,198,3312,3508);
        for(int J=0;J<8;++J)Box(Lead,64+100*J,65+100*J,198,199,3312,3508);
        Letter(TEXT("Museum für"),V(126,202,3460),36,FColor::White);
        Letter(TEXT("Kommunikation"),V(161,202,3418),36,FColor::White);
        for(double U:{4.,23.,42.})Rod(Canvas,V(U,198,3370),V(U,201,3370),6,14);
        Box(LitShade,0,363,0,3,2950,3312);
        Box(Oak,22,332,4,28,2960,3044);
        for(int J=0;J<17;++J)Box(J%3?Linen:Vermilion,29+17*J,42+17*J,8,23,3044,3071+J%4*4);
        Face(ShopPane,V(0,33,2964),V(363,33,2964),V(363,33,3312),V(0,33,3312),V::RightVector);
        for(double U:{0.,180.,361.})Box(Forged,U-3,U+3,-1,36,2950,3312);
        Box(DeepGlass,364,628,52,59,2955,3312);
        Box(Vermilion,628,815,-3,6,2950,3312);
        for(double U:{365.,495.,625.})Box(Forged,U-4,U+4,53,70,2955,3312);
        Box(Forged,363,629,59,74,3210,3225);
        for(double U:{478.,512.}){
            Rod(Alloy,V(U,75,3040),V(U,75,3100),2);
            for(double Z:{3040.,3096.})Box(Alloy,U-2,U+2,58,76,Z,Z+4);
        }
        const V C(-750,1120,0),H(0,0,1);
        for(double D:{-51.,51.})for(double E:{-51.,51.}){
            V P=C+V(D,E,3000); Rod(Zinc,P,P+H*740,5);
            for(int J=0;J<6;++J)Rod(Zinc,P+H*(120*J),P+H*(120*J+120)+(D==E?V(-2*D,0,0):V(0,-2*E,0)),3);
        }
        Rod(Vermilion,C+H*3740,C+H*3850,106,18);
        for(int J=0;J<10;++J){
            V Q(FMath::Cos(J*PI*.2),FMath::Sin(J*PI*.2),0),P=C+H*3713;
            Rod(Alloy,P,P+Q*106,24,14);Rod(Recess,P+Q*106,P+Q*108,19,14);
        }
    }
    void NaturBern(){
        Frame(V(-23874,49500,0),V(-23218,53151,0));
        Box(Stone,240,970,0,148,2730,2871);
        for(int J=0;J<6;++J)Box(Stone,240,970,298-J*30,328-J*30,2730,2781+15*J);
        Block(605,229,2880,4,95,88);
        if(!FApp::CanEverRender())return;
        for(double U:{255.,605.,955.}){
            Rod(Zinc,V(U,125,2964),V(U,320,2874),3);
            for(double D:{125.,222.,320.})Rod(Zinc,V(U,D,2964-(D-125)*90/195.-98),V(U,D,2964-(D-125)*90/195.),2.3);
        }
        Box(Chalk,-529,0,-202,-193,2770,4524);
        Box(Chalk,0,3709,-3,9,2730,3216);
        Box(Concrete,0,3709,9,13,2720,2890);
        Box(DeepGlass,240,970,10,17,2871,3187);
        for(int J=0;J<=6;++J)Box(Forged,236+121*J,244+121*J,17,27,2871,3187);
        Box(Forged,240,970,17,29,3102,3114);
        Box(Chalk,0,3709,-2,168,3216,3961);
        Box(Lead,-5,3715,-5,179,3961,3970);
        Box(Glass,262,3442,168,171,3680,3872);
        Box(Lead,258,3446,171,181,3764,3772);
        for(int J=0;J<=40;++J)Box(Forged,259+79.5*J,265+79.5*J,171,180,3680,3872);
        Box(Forged,262,970,168,173,3226,3675);
        Letter(TEXT("NATURHISTORISCHES"),V(616,175,3495),45,FColor::White);
        Letter(TEXT("MUSEUM BERN"),V(616,175,3417),64,FColor(250,199,118));
        Frame(At(V(-3,-191,0)),At(V(-3,168,0)));
        Letter(TEXT("NATUR\nHISTORI\nSCHES\nMUSEUM\nBERN"),V(178,2,3620),32,FColor(28,24,22));
        Frame(V(-19182,48119,0),V(-23770,48943,0));
        Box(Chalk,0,Span,-2,4,2760,4525);
        Box(Concrete,0,Span,4,9,2540,2910);
        for(int K=0;K<4;++K)for(int J=0;J<10;++J){
            const double X=260.+460.*J,H=3000.+376.*K,R=J==9?95.:180.;
            Box((J+K)%5?Glass:DeepGlass,X-R,X+R,4,9,H,H+202);
            Box(Lead,X-R,X+R,9,16,H+94,H+101);
            for(int I=-1;I<=1;++I)Box(Lead,X+I*R*.5-3,X+I*R*.5+3,9,15,H,H+202);
        }
    }
    void HistorischesMuseum(){
        EnamelNumber(TEXT("5"),V(-20066.7,38489.5,3565),169.216);
        Frame(V(-18659,38576,0),V(-19553,38739,0));
        const double C=Span*.5;
        const double NorthSteps[]={3186.,3179.,3167.,3151.,3136.,3125.,3111.,3100.,3087.};
        for(int I=0;I<9;++I){
            const double Y=3070.+55.*I,H=NorthSteps[I];
            Box(Stone,C-135,C+135,Y,Y+55,3060,H);
            Box(Grey,C-135,C+135,Y+49,Y+55,H,H+.7);
        }
        Box(Stone,60,Span-60,0,80,3470,3613);
        for(int K=0;K<11;++K){
            const double Y=80.+37.*K,H=3596.-17.*K;
            Box(Stone,60,Span-60,Y,Y+37,3380,H);
            Box(Grey,60,Span-60,Y+33,Y+37,H,H+.7);
        }
        for(double X:{C-127,C+127}){
            for(int J=0;J<=10;J+=2)Rod(Forged,V(X,97+37*J,3594-17*J),V(X,97+37*J,3686-17*J),2.4);
            Rod(Forged,V(X,97,3686),V(X,467,3516),3.5);
        }
        Box(Recess,42,Span-42,2,8,3613,4068);
        Arch(C,72,3960,385,100,65,4100);
        for(int J=-1;J<=1;++J){
            const double X=C+J*245.;
            Box(Oak,X-108,X+108,8,18,3613,3958);
            for(double S:{-1.,1.}){
                Box(Glass,X+S*48-39,X+S*48+39,18,21,3680,3897);
                Rod(Brass,V(X+S*11,25,3700),V(X+S*11,25,3770),2.8);
                Box(Bronze,X+S*48-40,X+S*48+40,21,23,3820,3824);
            }
            Box(DeepGlass,X-106,X+106,12,18,3960,4021);
        }
        Box(Cap,22,Span-22,0,39,4100,5015);
        // North portal. Blue glass mosaic with silhouetted figures over seven mullioned lights.
        Box(RailShade,C-417,C+417,39,41,4440,4860);
        double Relief=41.;
        auto Tile=[&](int Finish,double L,double R,double Low,double A,double B,double High){
            Relief+=.25;
            Face(Finish,V(C+L,Relief,Low),V(C+R,Relief,Low),V(C+B,Relief,High),V(C+A,Relief,High),V::RightVector);
        };
        Tile(Haze,-412,414,4650,-412,414,4849);
        Tile(Brass,-412,411,4600,-412,411,4610);
        Tile(RailBlue,-412,411,4611,-412,411,4622);
        for(int I=0;I<5;++I){
            const double X=-350.+169.*I;
            Tile(I==2?CopperShade:RailShade,X-38,X+38,4680,X-23,X+29,4782);
            Tile(RailBlue,X-13,X+20,4781,X-8,X+15,4810);
            Tile(Brass,X-39,X+25,4731,X-40,X+18,4739);
        }
        Tile(RailBlue,-360,-182,4443,-224,-181,4700);
        Tile(CopperShade,-325,-194,4471,-246,-154,4655);
        Tile(Bronze,-212,-178,4664,-181,-128,4694);
        Tile(Terracotta,-190,-149,4550,-140,-89,4612);
        Tile(Canvas,-187,-163,4566,-174,-98,4610);
        Tile(RailBlue,214,392,4443,232,288,4757);
        Tile(Brass,271,341,4549,187,293,4766);
        Tile(RailBlue,187,250,4734,97,133,4767);
        Tile(Brass,96,122,4760,69,106,4784);
        Tile(Terracotta,246,370,4455,274,354,4565);
        Tile(Brass,220,288,4760,197,270,4817);
        for(int J=-3;J<=3;++J){
            const int N=FMath::Abs(J);
            const double X=C+J*96.+(N<2?0.:J<0?-25.:25.),H=N==0?4590.:N==1?4532.:4460.;
            Box(Cap,X-47.9,X+47.9,39,62,4124,H+19);
            Box(Recess,X-41,X+41,62,64,4147,H+5);
            Box(Glass,X-37,X+37,64,66,4150,H);
            Box(Bronze,X-38,X+38,66,69,4372,4377);
            Box(Grey,X-46,X+46,66,80,4365,4371);
            ++Windows;
        }
        Box(Grey,C-417,C+417,39,83,4100,4125);
        for(double S:{-1.,1.}){
            const double X=C+S*156.;
            Rod(Cap,V(X,68,4104),V(X,68,4515),16.,10);
            for(double Z:{4092.,4138.,4231.,4504.})Rod(Grey,V(X,68,Z),V(X,68,Z+12),22.,14);
            for(double D:{-7.,7.})Rod(Cap,V(X+D,83,4150),V(X+D,83,4505),3.,5);
            Rod(Cap,V(C+S*51,85,4116),V(C+S*41,85,4055),6.,6);
            Rod(Cap,V(C+S*41,85,4055),V(C,85,4034),6.,6);
        }
        Box(Cap,C-52,C+52,76,93,4113,4129);
        Box(Oak,6,Span-6,39,53,4860,4973);
        Box(Canvas,12,Span-12,53,55,4892,4923);
        const TCHAR* Motto[]={TEXT("SIC"),TEXT("TRAN"),TEXT("SIT"),TEXT("GLORIA"),TEXT("MVNDI")};
        for(int J=-2;J<=2;++J){
            const double X=C+J*170.;
            Letter(Motto[J+2],V(X,57,4908),22,FColor(62,45,30));
            for(double Z:{4877.,4939.}){
                Rod(Brass,V(X,53,Z),V(X,58,Z),13.,14);
                Rod(RailBlue,V(X,58,Z),V(X,60,Z),8.,14);
            }
        }
        Box(WornWood,0,Span,8,141,4972,4997);
        Box(Forged,0,Span,132,146,4993,5004);
        for(int J=-2;J<2;++J){
            const double X=C+170.*J+85.;
            Box(Oak,X-9,X+9,34,144,4946,4973);
            Box(Grey,X-17,X+17,39,84,4828,4868);
            Rod(Oak,V(X,63,4864),V(X,132,4952),8.,6);
            Rod(Brass,V(X,143,4959),V(X,146,4959),5.4,14);
        }
        // Measured roof caps. Slim sheet-metal ridges and finials, no duplicate spires.
        const V Spire(C-742,120,8464),Bell(C+673,-1,7427);
        for(const V P:{V(-546,210,6264),V(-668,322,6264),V(-832,316,6264),V(-944,194,6264),V(-938,30,6264)})
            Rod(Forged,P+V(C,0,0),Spire,4.,5);
        for(const V P:{V(615,-8,6517),V(616,76,6517),V(731,76,6517),V(730,-9,6517)})
            Rod(Forged,P+V(C,0,0),Bell,3.2,5);
        for(const V Peak:{Spire,Bell}){
            Rod(Forged,Peak-V(0,0,17),Peak+V(0,0,134),3.8);
            Rod(Brass,Peak+V(0,0,102),Peak+V(0,0,123),12.,14);
        }
        Frame(V(-19759,38432,0),V(-20158,38508,0));
        const double U=Span*.5;
        Box(Recess,U-68,U+68,0,6,3565,3955);
        Arch(U,34,3826,62,93,31,3958,true);
        Box(Grey,U-87,U+87,0,44,3549,3570);
        for(int J=-3;J<=3;++J){
            const double X=U+J*16.;
            Rod(Forged,V(X,17,3569),V(X,17,3918.-FMath::Abs(J)*19.),2.2,5);
        }
        for(int J=0;J<7;++J){
            const double H=3603.+J*36.;
            Rod(Forged,V(U-62,19,H),V(U+62,19,H),1.55,5);
        }
        for(double Z:{4210.,4930.}){
            Box(Cap,U-84,U+84,0,17,Z-16,Z+350);
            Box(Recess,U-66,U+66,17,21,Z,Z+330);
            Box(Glass,U-59,U+59,21,25,Z+8,Z+321);
            Box(Bronze,U-3,U+3,25,28,Z+10,Z+318);
            Box(Cap,U-65,U+65,24,43,Z+230,Z+244);
            Box(Grey,U-88,U+88,9,46,Z-15,Z-1);
        }
        Rod(Zinc,V(16,23,3698),V(16,23,5620),5.,8);
        for(int J=0;J<7;++J)Rod(Forged,V(16,23,3740+J*289),V(16,23,3745+J*289),7.5);
        Box(WornWood,-43,Span+38,0,76,5608,5661);
        Box(Forged,-48,Span+43,62,82,5661,5681);
        if(!FApp::CanEverRender())return;
        Frame(V(-18377,38409,0),V(-19271,38572,0));
        const V Hub=Origin,Tangent=Along,Front=Out;
        auto Curve=[](double A,double R,double Z){return V(R*FMath::Sin(A),R*FMath::Cos(A),Z);};
        for(int J=-12;J<12;++J){
            const double A=J*PI/24.,B=(J+1)*PI/24.;
            for(double Z:{3532.,4002.,4668.,5680.,5792.,6100.})
                Rod(Cap,Curve(A,311,Z),Curve(B,311,Z),Z==5680.?13.:6.,6);
        }
        for(double Z:{3568.,5190.,5840.}){
            const double H=Z<4000.?270.:Z<5400.?357.:212.;
            Box(Cap,-87,87,291,319,Z-14,Z+H+12);
            Box(Recess,-65,65,319,323,Z,Z+H);
            Box(DeepGlass,-54,54,323,327,Z+8,Z+H-10);
            Box(Grey,-92,92,297,349,Z-19,Z-3);
            for(double X:{-38.,0.,38.})Rod(Forged,V(X,328,Z+8),V(X,328,Z+H-9.),2.,5);
        }
        for(double S:{-1.,1.}){
            const V Unit=Front*.8+Tangent*(.6*S),Site=Hub+Unit*306.;
            Frame(Site,Site+Tangent*.8-Front*(.6*S));
            Rod(Grey,V(0,0,3996),V(0,0,4064),42.,12);
            Rod(Cap,V(0,0,4064),V(0,0,4590),75.,16);
            for(double Z:{4053.,4090.,4512.,4588.})Rod(Grey,V(0,0,Z),V(0,0,Z+15),83.,16);
            Box(Recess,-39,39,59,77,4132,4489);
            Box(Glass,-31,31,77,79,4140,4481);
            for(double X:{-41.,41.})Rod(Cap,V(X,69,4110),V(X,69,4508),6.,7);
            Rod(Bronze,V(-33,80,4332),V(33,80,4332),2.5,5);
            for(int J=-5;J<5;++J){
                const double A=J*PI/10.,B=(J+1)*PI/10.;
                Face(Forged,Curve(A,85,4603),Curve(B,85,4603),Curve(B,2,4740),Curve(A,2,4740),V::UpVector);
            }
        }
    }
    void Mattentreppe(){
        using Stairs=SLRegion::FMatteStairs;
        Frame(Stairs::Origin,Stairs::AxisPoint);
        const V Up=V::UpVector,South=V::ForwardVector,East=-V::RightVector;
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto SideWall=[&](V A,V B,V In,double H0,double H1,bool WindowsM=false){
            const V D=In*7.,L=A+Up*H0,R=B+Up*H1;
            const V P=A-Up*530.,Q=B-Up*530.;
            Face(Stone,P,Q,R,L,In);
            if(WindowsM){
                const V Mid=(A+B)*.5-D*.5+Up*145.;
                Block(Mid.X,Mid.Y,Mid.Z,V::Dist2D(A,B)*.5,4.,160.+FMath::Abs(A.Z-B.Z)*.5,(B-A).GetSafeNormal2D());
            }
            if(!Show)return;
            Face(Masonry,P-D,Q-D,R-D,L-D,-In);
            Face(Cap,L-D,R-D,R+In*2.,L+In*2.,Up);
            const V RA=A+In*10.+Up*87.,RB=B+In*10.+Up*87.;
            Rod(Forged,RA,RB,2.9,8);
            const int32 Bays=FMath::Max(1,FMath::RoundToInt32(V::Dist2D(A,B)/140.));
            for(int32 K=0;K<Bays;++K){
                const double T=(K+.45)/Bays;
                const V Grip=FMath::Lerp(RA,RB,T);
                Rod(Zinc,Grip,Grip-In*12.,2.,6);
                if(!WindowsM)continue;
                for(int32 J=0;J<6;++J){
                    const V Base=FMath::Lerp(A,B,(K+J/6.)/Bays)-D*.42;
                    Rod(J?WornWood:Cap,Base+Up*99.,Base+Up*298.,J?3.3:10.,J?5:8);
                }
            }
            if(WindowsM){
                Rod(WornWood,A+Up*111.,B+Up*111.,6.,6);
                Rod(Cap,A+Up*292.,B+Up*292.,14.,6);
            }
        };
        // Run the two thresholds into the survey. The Badgasse falls away by
        // 11 cm across the last riser. Keep the slate and its returns solid.
        auto Threshold=[&](V A,double Run,double Drop){
            const V B=A-East*Run-Up*Drop,W=South*92.,Skirt=Up*20.;
            Face(Slate,A-W,A+W,B+W,B-W,Up);
            for(double S:{-1.,1.}){
                const V P=A+W*S,Q=B+W*S;
                Face(Slate,P,Q,Q-Skirt,P-Skirt,South*S);
            }
        };
        // Smooth physical ramps under individually modelled treads prevent a 16 cm
        // vertical camera impulse on each step. Keep the collision on the server too.
        auto Flight=[&](V A,V B,int32 Steps,int32 Part){
            const bool CrossM=Part==0 || Part==4;
            const V Across=CrossM?South:East,W=Across*92.,M=(A+B)*.5+Up*3.;
            // At the skew landings the uphill edge retreats by up to 6.6 cm
            // across half a tread, plus the horizontal offset of the pitched box.
            const double Lap=CrossM?4.:11.;
            Block(M.X,M.Y,M.Z,(B-A).Size()*.5+Lap,94.,4.,B-A);
            if(Part==0)Threshold(A,42.,10.);
            if(Part==4)Threshold(B+Up*5.,-52.,18.);
            if(Show)for(int32 K=0;K<Steps;++K){
                const V L=FMath::Lerp(A,B,double(K)/Steps),R=FMath::Lerp(A,B,double(K+1)/Steps);
                const V Nose=R+Up*(L.Z-R.Z);
                Face(CrossM?Grey:WornWood,L-W,L+W,Nose+W,Nose-W,Up);
                Face(CrossM?Cap:Oak,Nose-W,Nose+W,R+W,R-W,(B-A).GetSafeNormal2D());
                const V Lip=FMath::Lerp(Nose,L,.1)+Up*.3;
                Face(K%6?Bronze:Zinc,Lip-W,Lip+W,Nose+W+Up*.3,Nose-W+Up*.3,Up);
            }
            if(Part==0){
                for(double S:{-1.,1.})SideWall(A+W*S,B+W*S,-Across*S,97,261);
            }else{
                if(Part==1){
                    SideWall(A-W,B-W,Across,255.,1209.);
                    SideWall(A+W,B+W,-Across,254.,312.);
                }else for(double S:{-1.,1.})SideWall(A+W*S,B+W*S,-Across*S,104,104,!CrossM);
                if(!CrossM){
                    const V Front=A+Up*(Part==1?251.:302.),Back=B+Up*302.;
                    Face(Stone,Front-W,Front+W,Back+W,Back-W,-Up);
                    if(Show)for(int32 K=0;K<Steps;K+=5){
                        const V J=FMath::Lerp(Front,Back,(K+.5)/Steps)-Up*6.;
                        Rod(WornWood,J-W,J+W,8.,6);
                    }
                }
            }
        };
        constexpr double A1=Stairs::A1,A2=Stairs::A2,A3=Stairs::A3,A4=Stairs::A4;
        Stairs::Flights(Flight);
        auto Land=[&](double U,double D,double Low,double High,double H,double Ceiling){
            Box(Slate,U,D,-High,-Low,H-64,H);
            // Masonry is visual only. Keep the camera and sight traces below this roof.
            Block((U+D)*.5,-(High+Low)*.5,H+Ceiling+5.5,(D-U)*.5,(High-Low)*.5,5.5);
            if(!Show)return;
            Box(Masonry,U,D,-High,-Low,H+Ceiling,H+Ceiling+11);
            Rod(Forged,V(U+7,-Low,H+Ceiling-4),V(U+7,-High,H+Ceiling-4),5.);
            const V Lamp((U+D)*.5,-.5*(Low+High),H+Ceiling);
            Rod(Bronze,Lamp,Lamp-Up*10.,12,14);
            Rod(Honey,Lamp-Up*10.,Lamp-Up*18.,9,14);
            Glow(Lamp-Up*31.,175,430,3230);
        };
        Land(-302,-118,26,210,A1,250);
        SideWall(V(-302,-26,A1),V(-302,-210,A1),South,261,259);
        SideWall(V(-302,-210,A1),V(-118,-210,A1),-East,259,254);
        Land(1670,1860,108,800,A2,302);
        SideWall(V(1670,-108,A2),V(1860,-108,A2),East,1209,752);
        SideWall(V(1860,-108,A2),V(1860,-292,A2),-South,752,302);
        SideWall(V(1860,-292,A2),V(1860,-616,A2),-South,302,302);
        SideWall(V(1670,-292,A2),V(1670,-800,A2),South,312,302);
        SideWall(V(1670,-800,A2),V(1860,-800,A2),-East,104,104,true);
        Land(3120,3276,666,850,A3,302);
        for(double S:{-1.,1.})SideWall(V(3120,-758+S*92,A3),V(3276,-758+S*92,A3),East*S,104,104,true);
        Land(4808,4992,776,960,A4,302);
        SideWall(V(4808,-776,A4),V(4992,-776,A4),East,302,302);
        SideWall(V(4992,-776,A4),V(4992,-960,A4),-South,302,302);
        // The lower timber portal sits below the landing ceiling.
        Block(4900,-960,A4+278.5,94,9,20.5);
        for(double U:{4816.,4984.})Block(U,-958.5,A4+90.,9,9.5,205);
        if(!Show)return;
        for(double U:{4816.,4984.})Box(Cap,U-9,U+9,-968,-949,A4-115,A4+295);
        Box(Grey,4806,4994,-969,-951,A4+258,A4+299);
        Box(DeepGlass,4819,4981,-971,-969,A4+263,A4+293);
        Frame(At(V(4992,-972,A4)),At(V(4808,-972,A4)));
        Letter(TEXT("Mattentreppe"),V(92,1,278),19,FColor(230,231,219));
    }
    void Plaefe(){
        // Clear view over the Matte. The weathered coping follows the existing terrace wall.
        Frame(V(-3345,1224,3435),V(4343,296,3435));
        Origin+=Along*220.; Span-=220.;
        Box(Stone,0,Span,-105,-29,-390,16);
        if(!FApp::CanEverRender())return;
        const double W=Span/58.;
        FRandomStream Growth(10001224);
        for(int K=0;K<58;++K){
            const double X=K*W;
            Box(Grey,X+.6,X+W-.6,-114,-18,8,17);
            Box(Cap,X+.4,X+W-.4,-111,-24,-5,8);
            Box(Cap,X,X+W,-110,-105,-93,-81);
            Box(Lime,X+3,X+14,-112,-104,-83,-5);
            for(double H:{-74.,-13.})Box(Grey,X+21,X+W-9,-109,-104,H,H+4);
            // Sparse rosettes of lichen. Seed grouped colonies rather than a regular noise grid.
            for(int I=0;I<3;++I){
                if(Growth.FRand()<.34f)continue;
                const double U=X+Growth.FRandRange(18.f,111.f),Y=Growth.FRandRange(-98.f,-35.f);
                const int Dots=Growth.RandRange(4,16);
                for(int J=0;J<Dots;++J){
                    const V P(U+Growth.FRandRange(-10.f,10.f),Y+Growth.FRandRange(-10.f,10.f),17.19+J*.007);
                    const double R=Growth.FRandRange(.36f,2.8f);
                    const V A(R,.32*R,0),B(-.21*R,.73*R,0);
                    Face(J%4?Lime:Haze,P-A-B,P+A*.64-B,P+A+B,P-A+B*.67,V::UpVector);
                }
            }
        }
    }
    void PublicSeats()
    {
        Bistro(V(-9230,-8530,3628),15,true); Bistro(V(-9275,-8170,3633),-2,true);
        Bistro(V(-9304,-8548,3628),15,false); Bistro(V(-9184,-8585,3628),133,false);
        Bistro(V(-9209,-8452,3628),-100,false); Bistro(V(-9351,-8165,3633),-9,false);
        Bistro(V(-9216,-8124,3633),-145,false); Bistro(V(-9250,-8244,3633),102,false);
        Bistro(V(-8590,-7590,3605),12,false); Bistro(V(-8630,-7400,3607),4,false);
        Bistro(V(-8580,-7120,3605),-6,false);
    }
    void Mosesbrunnen(bool IsKindli=false)
    {
        // KGS 631 (Kornhausplatz) and KGS 636 (Münsterplatz). Shared octagonal basin profile.
        if(IsKindli)Frame(V(-32600,-21000,3877),V(-32502,-20979,3877));
        else Frame(V(-9200,-9200,3651),V(-9100,-9200,3651));
        auto Ring=[&](int32 Id,double R,double Z,double S,double H,int32 N=8)
        {
            for(int J=0;J<N;++J)
            {
                auto Ray=[&](double K){double A=(K+.5)*2.*PI/N;return V(FMath::Cos(A),FMath::Sin(A),0);};
                const V A=Ray(J),B=Ray(J+1);
                const V Normal=(A+B)*(H-Z)+V(0,0,2.*(R-S));
                Face(Id,A*R+V(0,0,Z),B*R+V(0,0,Z),B*S+V(0,0,H),A*S+V(0,0,H),Normal);
            }
        };
        Ring(Stone,240,-64,240,13); Ring(Stone,240,13,197,13);
        Ring(Grey,199,13,199,25); Ring(Stone,199,25,170,25);
        Ring(Cap,171,25,171,37); Ring(Grey,171,37,163,43);
        Ring(Stone,163,43,166,90); Ring(Cap,166,90,172,97);
        Ring(Grey,172,97,172,106); Ring(Lime,172,106,145,106);
        Ring(Cap,145,106,145,79); Ring(Ridge,145,91,1,91);
        // Four overlapping boxes approximate the octagon while keeping the corners clear.
        Block(0,0,49,151,64,57); Block(0,0,49,64,151,57);
        Block(0,0,49,107,107,57); Block(0,0,-10,168,168,23);
        if(!IsKindli){
            for(double S:{-1.,1.})
            {
                Box(Grey,153,226,51*S-6,51*S+6,13,66);
                Rod(Bronze,V(152,31*S,110),V(221,31*S,72),2.1);
                Rod(Bronze,V(154,31*S,109),V(93,31*S,109),2.1);
            }
            Box(Stone,215,226,-56,56,13,66); Box(Ridge,152,215,-45,45,45,50);
        }
        for(double S:{-1.,1.})
        {
            Rod(Lead,V(15*S,0,193),V(98*S,0,193),5.3,14);
            Rod(Brass,V(90*S,0,193),V(101*S,0,193),7.2,14);
            Rod(Bronze,V(23*S,0,155),V(80*S,0,191),3.6);
            Rod(Brass,V(45*S,0,186),V(55*S,0,186),9,16);
            auto Stream=[&](double T){return V(S*(101.+T*35.),0,193.-103.*T*T);};
            for(int K=0;K<14;++K) Rod(RailShade,Stream(K/14.),Stream((K+1)/14.),1.12-.39*K/14.,6);
            for(double R:{3.,5.5,8.5}) for(int K=0;K<16;++K)
            {
                auto Ripple=[&](double I){return V(130*S+R*FMath::Cos(I*PI/8.),R*FMath::Sin(I*PI/8.),91.7);};
                Rod(Haze,Ripple(K),Ripple(K+1),.35,4);
            }
        }
        Ring(Grey,47,79,47,132,16); Ring(Cap,47,132,33,149,16);
        Ring(Brass,33,149,37,161,16); Ring(Cap,37,161,31,225,16);
        Ring(Grey,31,225,40,238,16); Ring(Brass,40,238,42,245,16);
        Ring(Lime,42,245,30,257,24); Ring(IsKindli?SbbBlue:Chalk,30,257,24,400,24);
        for(int I=0;I<16;++I)
        {
            const V D=FRotator(0,22.5*I,0).Vector();
            Rod(IsKindli?Brass:Grey,D*30.+V(0,0,259),D*24.+V(0,0,398),2.6,7);
            Rod(Brass,D*25.+V(0,0,397),D*36.+V(0,0,419),4.,8);
        }
        for(int I=0;I<96;++I)
        {
            auto Garland=[&](double K){const double T=K*PI/48.;return V(32*FMath::Cos(T),32*FMath::Sin(T),350+11*FMath::Cos(6*T));};
            Rod(Brass,Garland(I),Garland(I+1),3.4);
            if(I%16==8) Rod(Vermilion,Garland(I),Garland(I)-V(0,0,13),4.8);
        }
        Ring(Cap,24,400,42,422,24); Ring(Brass,42,422,43,429,24);
        Ring(Grey,43,429,37,444,24); Ring(Copper,37,444,.2,444,24);
        Herbs(0,123,94,38,71); Herbs(0,-123,94,38,91);
        // Painted sculpture. Offset cross sections give the robe a twisting hem,
        // a gathered waist and a shoulder under the double tablet.
        struct FCut { double X,Y,Z,W,D,Fold; };
        const FCut Robe[]={{0,0,444,26,32,4},{2,-2,452,29,34,5},{1,1,462,24,34,4},
            {3,3,492,22,32,3},{0,1,526,20,28,3},{-3,0,541,18,23,2},
            {-3,-1,546,20,24,2},{-2,-4,562,21,30,2},{-4,-4,577,19,31,1},{-4,-4,583,11,13,1},
            {-3,-3,587,10,10,1},{-1,-3,595,12,12,1},{-2,-3,607,12,12,1},{-3,-3,614,8,8,1},{-3,-3,617,.1,.1,0}};
        auto Contour=[&](const FCut& L,int K){const double A=K*PI/16.+(L.Z-444.)*.003;
            const double F=L.Fold*FMath::Sin(9*A+L.Z*.014);return V(L.X+(L.W+F)*FMath::Cos(A),L.Y+(L.D+F)*FMath::Sin(A),L.Z);};
        if(IsKindli){
            const FCut Tunic[]={{0,-9,444,23,20,3},{2,-8,489,23,21,2},{1,-9,501,37,27,2},
                {0,-10,512,32,24,3},{-2,-7,526,26,21,1},{-3,-6,531,25,21,1},{-3,-2,555,35,25,2},
                {-3,-1,565,28,22,1},{-3,1,571,12,13,1},{-3,10,581,16,17,1},{-3,10,598,16,15,0},
                {-3,10,599,23,22,0},{-3,10,605,22,21,0},{-5,10,618,13,12,0},{-3,11,625,3,3,0},{-3,11,627,.1,.1,0}};
            for(int J=1;J<int(UE_ARRAY_COUNT(Tunic));++J)for(int K=0;K<32;++K){
                const V A=Contour(Tunic[J-1],K),B=Contour(Tunic[J-1],K+1);
                const int32 Dye=J<=2?Oak:J==5||J==12?Brass:J==9||J==10?Lime:J==15?Pine:Vermilion;
                Face(Dye,A,B,Contour(Tunic[J],K+1),Contour(Tunic[J],K),V(A.X,A.Y,0));
            }
            for(double S:{-1.,1.}){
                const V Knee(16*S,29+4*S,500+4*S),Ankle(12*S,21,453+4*S);
                Rod(Myrtle,V(13*S,-3,509),Knee,14,16);Rod(Pine,Knee,Ankle,10,16);
                Rod(Forged,Ankle,Ankle+V(3*S,16,-3),7,16);
                Rod(Oak,V(-3+5*S,23,589),V(-3+5*S,26,588),1.5,14);
                Rod(Oak,V(-3+8*S,22,580),V(-3,24,564),4,14);
            }
            Rod(Lime,V(-3,24,586),V(-3,30,582),3,14);
            Rod(Oxblood,V(-27,1,554),V(-40,14,529),11,14);
            Rod(Lime,V(-40,14,529),V(-10,33,580),8,14);
            Rod(Oxblood,V(24,1,555),V(40,22,526),11,14);
            Rod(Lime,V(40,22,526),V(19,29,520),8,14);
            Rod(WornWood,V(38,4,480),V(31,20,522),18,16);
            for(double X:{26.,40.})Rod(Linen,V(X,19,520),V(X,23,536),6,16);
            return;
        }
        for(int J=1;J<int(UE_ARRAY_COUNT(Robe));++J) for(int K=0;K<32;++K)
        {
            const V A=Contour(Robe[J-1],K),B=Contour(Robe[J-1],K+1);
            const int32 Mat=J>=10?(J<13 && A.X>1.?Lime:Oak):J==6||J==1||K==5?Brass:K<6 || K>=29?Chalk:RailBlue;
            Face(Mat,A,B,Contour(Robe[J],K+1),Contour(Robe[J],K),V(A.X,A.Y,0));
        }
        for(double S:{-1.,1.})
        {
            Rod(Brass,V(0,4*S,611),V(8,10*S,627),1.8);
            Rod(Oak,V(8,-3+6*S,595),V(15,0,575),4.4,10);
            Rod(Bronze,V(10,-3+S*5,602),V(11,-2+S*3,601),1.1);
        }
        Rod(Lime,V(9,-3,601),V(13,-3,596),2.2);
        Rod(RailBlue,V(-5,-25,572),V(18,-32,543),10.5,12);
        Rod(Chalk,V(17,-32,543),V(38,-6,565),8.5,12);
        Rod(Lime,V(38,-6,565),V(41,5,569),4.,10);
        Rod(Lime,V(41,4,569),V(41,16,571),1.8);
        Rod(RailBlue,V(-3,24,571),V(13,40,538),10.,12);
        for(double Y:{15.,39.})
        {
            Box(Grey,22,32,Y-12,Y+12,518,574); Rod(Grey,V(22,Y,574),V(32,Y,574),12,20);
            for(int K=0;K<7;++K) Box(Bronze,32,32.8,Y-7,Y+6,527.+K*7,528.+K*7);
        }
    }
    void FabSquare()
    {
        if(!FApp::CanEverRender() || Host->GetWorld()->GetNetMode()==NM_DedicatedServer) return;
        auto Asset=[](const TCHAR* Path){return LoadObject<UStaticMesh>(nullptr,Path,nullptr,LOAD_NoWarn | LOAD_Quiet);};
        auto* Bird=Asset(TEXT("/Game/Seekerland/Platz/Pigeon/gascogne_pigeon_bird_lowpoly_free/StaticMeshes/gascogne_pigeon_bird_lowpoly_free.gascogne_pigeon_bird_lowpoly_free"));
        auto* Slab=Asset(TEXT("/Game/Seekerland/Platz/Slab/historic_medieval_churchruin_floor_stone_slab_12_xjvkbet_mid/StaticMeshes/historic_medieval_churchruin__oor_stone_slab_12_xjvkbet_mid.historic_medieval_churchruin__oor_stone_slab_12_xjvkbet_mid"));
        int32 Birds=0,Stones=0;
        auto Instance=[&](UStaticMesh* Model,V Foot,FRotator R,double Len,bool IsBird)
        {
            if(!Model) return;
            const FBox Bounds=Model->GetBoundingBox(); const V Size=Bounds.GetSize();
            const double Length=FMath::Max(Size.X,Size.Y);
            if(Length<.01 || !FMath::IsFinite(Length)) return;
            const double Scale=Len/Length;
            const V Centre=Bounds.GetCenter();
            // Match the surveyed 112 cm tread independently of the scan's full depth.
            const double WidthScale=IsBird?Scale:FMath::Min(Scale,112./FMath::Max(.1,FMath::Min(Size.X,Size.Y)));
            const V Factors=Size.Y>Size.X ? V(WidthScale,Scale,Scale) : V(Scale,WidthScale,Scale);
            const V Stretch(Factors.X,Factors.Y,IsBird?Scale:Scale*.6);
            const V Anchor=V(IsBird?0.:Centre.X,IsBird?0.:Centre.Y,IsBird?Bounds.Min.Z:Bounds.Max.Z)*Stretch;
            const V Base=Foot-Host->GetActorLocation();
            const bool AlongY=Size.Y>Size.X;
            const FQuat Correction=FRotator(0,AlongY?-90.:0.,0).Quaternion();
            auto* M=NewObject<UStaticMeshComponent>(Host);
            Host->AddInstanceComponent(M);
            M->SetupAttachment(Host->GetRootComponent());
            M->SetMobility(EComponentMobility::Movable);
            M->SetStaticMesh(Model);
            M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            M->SetGenerateOverlapEvents(false);
            M->SetCanEverAffectNavigation(false);
            M->SetRelativeScale3D(Stretch);
            const FQuat Rotation=R.Quaternion()*Correction;
            M->SetRelativeLocationAndRotation(Base-Rotation.RotateVector(Anchor),Rotation);
            M->SetCullDistance(IsBird ? 4900.f : 7850.f);
            M->RegisterComponent();
            if(!IsBird){++Stones;return;}
            ++Birds;
            const double Phase=Birds*1.74;
            FTimerHandle Timer;
            auto Peck=[M,Phase,Base,Anchor,Correction,R]()
            {
                if(!M->WasRecentlyRendered(.35f)) return;
                const double T=M->GetWorld()->GetTimeSeconds()*(1.+Phase*.014)+Phase;
                const double Dip=FMath::Clamp((FMath::Sin(T*2.31)-.73)/.27,0.,1.);
                FRotator Look(-12.*Dip*Dip,R.Yaw+14.*FMath::Sin(T*1.21)+4.*FMath::Sin(T*2.35),0.);
                const FQuat Q=Look.Quaternion()*Correction;
                M->SetRelativeLocationAndRotation(Base-Q.RotateVector(Anchor),Q);
            };
            Host->GetWorld()->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(M,Peck),.055f,true);
        };
        Frame(V(0,0,3590),V(100,0,3590));
        auto Land=[&](double X,double Y){return At(V(X,Y,Grade(X,Y)));};
        Instance(Bird,Land(-8412,-8338),FRotator(0,68,0),32.,true);
        Instance(Bird,Land(-8346,-8382),FRotator(0,124,0),34.,true);
        Instance(Bird,Land(-8524,-8247),FRotator(0,9,0),31.,true);
        Instance(Bird,V(-9056,-9240,3757),FRotator(0,-132,0),33.,true);
        Instance(Bird,Land(-7610,-7191),FRotator(0,-57,0),32.,true);
        Instance(Bird,Land(-7678,-7099),FRotator(0,19,0),30.,true);
        // Weathered thresholds. Use a local tangent plane rather than a flat world Z.
        auto Threshold=[&](double X,double Y,double Yaw,double Length)
        {
            const V D=FRotator(0,Yaw,0).Vector(),N(-D.Y,D.X,0);
            auto Slope=[&](V AxisDir){return FMath::RadiansToDegrees(FMath::Atan((Grade(X+AxisDir.X*56,Y+AxisDir.Y*56)-Grade(X-AxisDir.X*56,Y-AxisDir.Y*56))/112.));};
            Instance(Slab,Land(X,Y)+V(0,0,2.35),FRotator(Slope(D),Yaw,-Slope(N)),Length,false);
        };
        Threshold(-8908,-6511,89,186.); Threshold(-9020,-8999,-42,130.);
        Threshold(-5470,-8301,86,203.); Threshold(-5352,-7248,86,279.);
        Threshold(-5326,-6087,85,200.);
        // A playable river access on the measured bank (an original addition).
        Frame(V(-22200,10600,0),V(-22100,10600,0));
        for(int J=0;J<8;++J){
            const double U=J*25., Top=39.+18.*J;
            Box(Grey,-102,102,U,U+25,Top-36,Top-1.5);
            Box(Cap,-103,103,U-1.3,U+25,Top-5,Top);
            Box(Stone,-97,97,U+2,U+4,Top,Top+.36);
        }
        for(double Side:{-94.,94.}){
            const V P0(Side,-41,111),P1(Side,0,111),P2(Side,200,255),P3(Side,246,255);
            Rod(Alloy,P0,P1,2.8,14); Rod(Alloy,P1,P2,2.8,14); Rod(Alloy,P2,P3,2.8,14);
            Rod(Alloy,V(Side,-41,8),P0,2.8,14); Rod(Alloy,V(Side,246,137),P3,2.8,14);
            Rod(Alloy,V(Side,100,88),V(Side,100,183),2.8,14);
            Rod(Lead,V(Side,100,106),V(Side,100,114),6.,14);
            Rod(Lead,V(Side,246,144),V(Side,246,165),6.,14);
        }
        Box(Grey,-203,203,200,325,112,166);
        Box(Slate,-202,202,200,325,133,165.5);
        for(int J=-1;J<=1;++J){
            const V H(-22200.+J*135,10862,169.);
            Instance(Slab,H,FRotator::ZeroRotator,134.,false);
        }
        // The station is streamed later. These anchor heights are sampled from the DEM.
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        int Perch=0;
        for(V Q:{V(1265,1330,19),V(1367,1380,20),V(1510,1410,19),V(1660,1190,19),V(4060,1280,20),V(4136,1330,20),V(4370,1550,18),V(4430,1490,17)}){
            Instance(Bird,At(Q),FRotator(0.,47.*Perch,0.),30.+Perch%5,true);++Perch;
        }
        for(int J=0;J<5;++J)Instance(Slab,At(V(598+215*J,652,13.5)),FRotator(0.,-13.83,0.),213.,false);
        UE_LOG(LogTemp,Display,TEXT("SL_PLATZ fountain=1 chairs=9 tables=2 pigeons=%d slabs=%d"),Birds,Stones);
    }
    void TrimOpening(double U,double Z,double T,bool Door,int Style,double Spacing,int I,int F,int& Pots){
        auto Pane=[&](int32 Id,double D,double a,double b,double c,double d){Face(Id,V(U+a,D,c),V(U+b,D,c),V(U+b,D,d),V(U+a,D,d),V::RightVector);};
        if(Door){
            Pane(DeepGlass,10,-46,46,T-39,T-4);
            for(double D:{-1.,1.}){
                const double C0=U+24.*D;
                for(double Z0:{Z+16.,Z+85.}){
                    const double High=Z0+(Z0<Z+60.?53.:86.);
                    Box(Bronze,C0-18,C0+18,7,10,Z0,High);
                    Box(Style%5?Oak:WornWood,C0-15,C0+15,10,12,Z0+3,High-3);
                }
            }
            Box(Brass,U+4,U+9,10,15,Z+78,Z+112);
            Rod(Brass,V(U+7,16,Z+103),V(U+20,16,Z+103),2,6);
            Box(Grey,U-70,U+70,0,29,T+16,T+23);
            for(double D:{-1.,1.}){
                const double E=U+53.*D;
                Box(Grey,E-7,E+7,0,16,Z-8,Z+49);
                Box(Cap,E-9,E+9,0,19,Z+49,Z+56);
            }
        }else{
            for(double D:{-1.,1.}){
                const double E=U+49.*D;
                Face(Grey,V(E-2,.9,Z-41),V(E+1,.9,Z-36),V(E+5,.9,Z-8),V(E-5,.9,Z-8),V::RightVector);
                if(Style%3 && Spacing>222.){
                    const double Centre=80.*D;
                    if(Style%7==0)Pane(WornWood,7,Centre-18,Centre+18,Z,T);
                    for(double H:{Z+14,T-19})Pane(Forged,9,Centre-17,Centre+17,H,H+4);
                    for(int K0=0;K0<5;++K0)Pane(Bronze,8,Centre-13,Centre+13,Z+36+K0*19,Z+38+K0*19);
                }
            }
            Box(Cap,U-64,U+64,0,17,T+6,T+16);
            if((I+Style*3+F)%7==1 && Pots<32 && F>0){
                ++Pots; Herbs(U,29,Z,38.,Style+I*34+F*19);
            }
        }
    }
    void Fronts(UWorld* W,UMaterialInterface* Sandstone,UMaterialInterface* Master)
    {
        if (!FApp::CanEverRender() || W->GetNetMode()==NM_DedicatedServer) return;
        int32 Openings=0,BankCount=0,CloseDetails=0,Pots=0;
        TMap<FIntPoint,FBuilder> TrimCells;
        for(int32 Pass=0;Pass<3;++Pass) for(TActorIterator<AActor> It(W);It;++It)
        {
            auto* M=Cast<UProceduralMeshComponent>(It->GetRootComponent());
            auto* S=M?M->GetProcMeshSection(2):nullptr;
            if(!S)continue;
            if(Openings>=5400 && BankCount>=1600)break;
            const FBox Bounds=S->SectionLocalBox.ShiftBy(M->GetComponentLocation());
            if(Bounds.Min.X>25200. || Bounds.Min.Y>25200. || Bounds.Max.X< -25200. || Bounds.Max.Y< -25200.)continue;
            if(Pass<2 && Bounds.ComputeSquaredDistanceToPoint(V(1100,-9400,FMath::Clamp(0.,Bounds.Min.Z,Bounds.Max.Z)))>FMath::Square(Pass?16300.:8800.))continue;
            for(int32 K=0;K+2<S->ProcIndexBuffer.Num();K+=3) for(int32 J=0;J<3;++J)
            {
                auto Point=[&](int32 I){return M->GetComponentLocation()+S->ProcVertexBuffer[S->ProcIndexBuffer[K+(J+I)%3]].Position;};
                V A=Point(0),B=Point(1),C=Point(2);
                if(A.Z!=B.Z || C.Z<A.Z+12) continue;
                const V Mid=(A+B)*.5;
                if(FMath::Abs(Mid.X-4205.)<1490. && FMath::Abs(Mid.Y+22671.+.1268*(Mid.X-4205.))<12.)continue;
                if(KramParcel(Mid))continue;
                // The choir occupies both vertical layers. Don't add shop windows to it.
                if((A.Z==3119. || A.Z==4676.) && ((Mid-V(2614.,-7393.5,0)).SizeSquared2D()<2. ||
                    (Mid-V(2769.5,-7866.5,0)).SizeSquared2D()<2. || (Mid-V(2540.5,-8312.,0)).SizeSquared2D()<2.))continue;
                if(A.Z==3039. && ((Mid-V(4330,-18452.5,0)).SizeSquared2D()<2. ||
                    (Mid-V(4428,-17412.5,0)).SizeSquared2D()<2.))continue;
                if(Mid.X>13100. && Mid.X<15400. && Mid.Y>-11690. && Mid.Y<-8900.){
                    const double U=.97918976*(Mid.X-13139.)-.20294682*(Mid.Y+11310.);
                    const double D=.20294682*(Mid.X-13139.)+.97918976*(Mid.Y+11310.);
                    if(D>0. && D<2470. && U>-39. && U<1777. && (U<8. || U>1739. || D>2401.))continue;
                }
                if(Mid.X>4050. && Mid.X<5780. && Mid.Y> -5840. && Mid.Y< -650.)continue;
                const double Range=V::Dist2D(Mid,V(1100,-9400,0));
                if(Pass!=(Range<8800.?0:Range<16300.?1:2)) continue;
                const double X=Mid.X,Y=Mid.Y,L=V::Dist2D(A,B);
                if(L<320||L>3400||FMath::Abs(X)>25200||FMath::Abs(Y)>25200) continue;
                if((X>-9145 && X<-9070 && Y>-7555 && Y<-5460) ||
                   (X>-9740 && X<-9120 && Y>-7570 && Y<-7510) ||
                   (X>-9110 && X<-5170 && Y>-5000 && Y<-4250)) continue;
                if((X>4050&&X<4220&&Y>-10080&&Y<-6700)||(X>-18000&&X<-12660&&Y>-10600&&Y<-9150)||(X>-10600&&X<4030&&Y>-11500&&Y<-10160)||(X>-5490&&X<1500&&Y>-9680&&Y<-5350)||(X>-13150&&X<-9660&&Y>-11500&&Y<-7150)||(X>4400&&X<4990&&Y>-10100&&Y<-9000)) continue;
                Frame(A,B);
                // Reserve some facade detail for the view across the Aare, even after the
                // shopping streets have used all their slots. Start below overhanging eaves.
                const bool RiverSide=X>-21600. && X<14700. && Y>-5100. && Y<5800. &&
                    V::DotProduct(Out,(V(-25400,11300,0)-Mid).GetSafeNormal2D())>.16;
                int32& Used=RiverSide?BankCount:Openings;
                const int32 Limit=RiverSide?1600:5400;
                if(Used>=Limit) continue;
                FHitResult Hit;
                const V P=Mid+Out*132.;
                if(!W->LineTraceSingleByChannel(Hit,P+V(0,0,RiverSide?862.:7400.),P-V(0,0,50),ECC_Visibility)||Hit.ImpactNormal.Z<(RiverSide?.52:.80)||Hit.ImpactPoint.Z>A.Z+860.) continue;
                Origin.Z=Hit.ImpactPoint.Z;
                const int32 N=FMath::RoundToInt32(L/257.);
                const int32 Style=FMath::Abs(FMath::RoundToInt32(.01*X+.03*Y));
                for(int32 I=0;I<N && Used<Limit;++I) for(int32 F=0;F<5 && Used<Limit;++F)
                {
                    const double U=(I+.5)*L/N;
                    const bool Door=F==0&&I==Style%N;
                    const double Z=Door?Grade(U,45.)-9.:85.+306.*F;
                    const double T=Door?Z+238.:Z+157.;
                    const V Q=At(V(U,0,T+22));
                    if(!W->LineTraceSingleByChannel(Hit,Q+Out*180.,Q-Out*7.,ECC_Visibility)||V::Dist(Q,Hit.ImpactPoint)>6.||V::DotProduct(Out,Hit.ImpactNormal)<.98) break;
                    auto Pane=[&](int32 Id,double D,double a,double b,double c,double d){Face(Id,V(U+a,D,c),V(U+b,D,c),V(U+b,D,d),V(U+a,D,d),V::RightVector);};
                    Pane(Cap,5,-59,59,Z-6,T+9);
                    const int32 Room=(F*7+I*3+Style)%13;
                    const int32 Tint=RiverSide && Room<3?(Room==0?LitRoom:LitShade):((F+I+Style)%5?DeepGlass:Glass);
                    Pane(Door?(Style%2?Oak:Pine):Tint,7,-49,49,Z,T);
                    if(RiverSide && !Door){
                        if(Room==4 || Room==8) Pane(Chalk,8,-49,49,T-31,T);
                        Pane(Chalk,8,-49,-45,Z,T); Pane(Chalk,8,45,49,Z,T);
                    }
                    Pane(Door?Brass:Chalk,8,-2,2,Z,T);
                    Pane(Chalk,9,-49,49,T-46,T-41);
                    if(RiverSide) Pane(Cap,17,-65,65,Door?T+6:Z-10,Door?T+16:Z-1);
                    else Box(Cap,U-65,U+65,-2,21,Door?T+6:Z-10,Door?T+16:Z-1);
                    if(!Door&&Style%3&&L/N>222.) for(double D:{-1.,1.}) Pane(Style%2?GreenCedar:RedCedar,6,D*62,D*99,Z,T);
                    // Real relief close to the camera. The fine trim is visual only.
                    if(F<3 && CloseDetails<1050 && (Door || (Style+F*3+I)%3==0)){
                        ++CloseDetails;
                        // Use the surveyed wall midpoint, not the cursor or camera.
                        const FIntPoint Cell(FMath::FloorToInt32(X/12600.),FMath::FloorToInt32(Y/12600.));
                        FBuilder& Trim=TrimCells.FindOrAdd(Cell);
                        Trim.Share(*this);Trim.Origin=Origin;Trim.Along=Along;Trim.Out=Out;
                        Trim.TrimOpening(U,Z,T,Door,Style,L/N,I,F,Pots);
                    }
                    ++Used;
                }
            }
        }
        for(auto& Tile:TrimCells)Tile.Value.Commit(Sandstone,Master,18300.f);
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_BLOCK openings=%d riverside=%d details=%d cells=%d"),Openings,BankCount,CloseDetails,TrimCells.Num());
    }
    // Split the finished sheet on whole quads. Every vertex, wave normal, UV and
    // diagonal is preserved. Frustum/occlusion tests can now reject distant bends.
    // Bound the large decorative sections on each side of a route separately.
    // Solid sections stay together so collision cooking and seam topology are unchanged.
    void CommitBands(UMaterialInterface* Sandstone,UMaterialInterface* Master,float Range,double CutX){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Commit(Sandstone,Master,Range);return;
        }
        int32 N[Count][2]={};bool Split[Count]={};
        auto Zone=[&](const FBatch& Src,int J){return int(Src.P[J].X+Src.P[J+2].X>=2.*CutX);};
        int32 Quads=0,Extra=0;
        for(int Id=0;Id<Count;++Id){
            if(Id==Stone || Id==Slate)continue;
            const auto& Src=Parts[Id];
            check(Src.P.Num()%4==0 && Src.P.Num()/4*6==Src.I.Num());
            for(int J=0;J<Src.P.Num();J+=4)++N[Id][Zone(Src,J)];
            Quads+=Src.P.Num()/4;
        }
        // A small trim strip is cheaper to leave alone than to draw in two sections.
        for(int K=0;K<3;++K){
            int Best=-1,Score=95;
            for(int Id=0;Id<Count;++Id){
                const int Size=FMath::Min(N[Id][0],N[Id][1]);
                if(!Split[Id] && Size>Score){Best=Id;Score=Size;}
            }
            if(Best<0)break;
            Split[Best]=true;++Extra;
        }
        FBuilder Local[2];bool Keep=false;
        int32 Moved[2]={};
        for(auto& Part:Local){
            Part.Share(*this);
            Part.bStationFinishes=bStationFinishes;
        }
        for(int Id=0;Id<Count;++Id){
            auto& Src=Parts[Id];if(Src.P.IsEmpty())continue;
            if(Id==Stone || Id==Slate || (!Split[Id] && N[Id][0] && N[Id][1])){Keep=true;continue;}
            for(int K=0;K<2;++K)Moved[K]+=N[Id][K];
            if(!Split[Id]){
                Local[N[Id][0]?0:1].Parts[Id]=MoveTemp(Src);continue;
            }
            for(int K=0;K<2;++K){
                auto& D=Local[K].Parts[Id];const int Size=N[Id][K]*4;
                D.P.Reserve(Size);D.N.Reserve(Size);D.T.Reserve(Size);
                D.UV.Reserve(Size);D.I.Reserve(6*N[Id][K]);
            }
            for(int J=0;J<Src.P.Num();J+=4){
                auto& D=Local[Zone(Src,J)].Parts[Id];const int Base=D.P.Num();
                D.P.Append(Src.P.GetData()+J,4);D.N.Append(Src.N.GetData()+J,4);
                D.T.Append(Src.T.GetData()+J,4);D.UV.Append(Src.UV.GetData()+J,4);
                if(!Src.Paint.IsEmpty())D.Paint.Append(Src.Paint.GetData()+J,4);
                D.I.Append({Base,Base+1,Base+2,Base,Base+2,Base+3});
            }
            checkSlow(Local[0].Parts[Id].I.Num()+Local[1].Parts[Id].I.Num()==Src.I.Num());
            Src=FBatch{};
        }
        if(Keep)Commit(Sandstone,Master,Range);
        for(int K=0;K<2;++K)if(Moved[K])Local[K].Commit(Sandstone,Master,Range);
        UE_LOG(LogTemp,Display,TEXT("SL_BANDS split_x=%.0f west=%d east=%d together=%d extra_sections=%d"),
               CutX,Moved[0],Moved[1],Quads-Moved[0]-Moved[1],Extra);
    }
    void CommitRiver(UMaterialInterface* Sandstone,UMaterialInterface* Master)
    {
        const auto& Src=Parts[Ridge];
        check(Src.P.Num()%4==0 && Src.P.Num()/4*6==Src.I.Num());
        TMap<FIntPoint,FBatch> Tiles;
        for(int32 I=0;I<Src.P.Num();I+=4){
            const V Mid=(Src.P[I]+Src.P[I+2])*.5;
            const FIntPoint Key(FMath::FloorToInt32(Mid.X/30000.),FMath::FloorToInt32(Mid.Y/30000.));
            FBatch& Dest=Tiles.FindOrAdd(Key);
            const int32 Base=Dest.P.Num();
            for(int K=I;K<I+4;++K){
                Dest.P.Add(Src.P[K]);Dest.N.Add(Src.N[K]);
                Dest.T.Add(Src.T[K]);Dest.UV.Add(Src.UV[K]);
            }
            Dest.I.Append({Base,Base+1,Base+2,Base,Base+2,Base+3});
        }
        for(auto& Tile:Tiles){
            FBuilder Bend; Bend.Share(*this); Bend.Parts[Ridge]=MoveTemp(Tile.Value);
            Bend.Commit(Sandstone,Master,0.f,true);
        }
        UE_LOG(LogTemp,Display,TEXT("SL_AARE bends=%d quads=%d"),Tiles.Num(),Src.P.Num()/4);
    }
    // Choose the supplier finish only when its maps are ready. During a cold
    // editor launch use a procedural local stone finish for this palette.
    static bool CoatingReady(UMaterialInterface* Mat){
        if(!SLRegion::Usable(Mat))return false;
#if PLATFORM_MAC && WITH_EDITOR
        TArray<UTexture*> Maps;
        Mat->GetUsedTextures(Maps,GetCurrentMaterialQualityLevelChecked(),GMaxRHIShaderPlatform);
        for(UTexture* Tex:Maps) if(Tex && Tex->IsCompiling())return false;
#endif
        return true;
    }
    void Commit(UMaterialInterface* Sandstone,UMaterialInterface* Master,float Visibility=0.f,bool bRiver=false)
    {
        if(!FApp::CanEverRender() && Parts[Stone].P.IsEmpty() && Parts[Slate].P.IsEmpty())return;
        auto* Mesh=NewObject<USLBernMesh>(Host);
        Host->AddInstanceComponent(Mesh);
        Mesh->SetupAttachment(Host->GetRootComponent());
        Mesh->SetRelativeLocation(-Host->GetActorLocation());
        const bool Visual=Parts[Stone].P.IsEmpty() && Parts[Slate].P.IsEmpty();
        if(Visual){
            if(bRiver)Mesh->SetCastShadow(false);
            Mesh->SetGenerateOverlapEvents(false);
            Mesh->SetCanEverAffectNavigation(false);
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }else Mesh->SetCollisionProfileName(TEXT("BlockAll"));
        Mesh->bUseComplexAsSimpleCollision=true;
        Mesh->bUseAsyncCooking=false;
        struct FPaint { float R,G,B,Roughness,Metal; };
        const FPaint Finishes[]={
            {.19,.16,.108,.76,0},{.31,.286,.225,.71,0},{.115,.119,.102,.68,0},
            {.041,.034,.026,.47,.65},{.035,.088,.075,.42,.02},{.162,.037,.019,.46,0},
            {.63,.595,.483,.44,0},{.056,.096,.129,.115,.26},{.018,.031,.043,.16,.19},
            {.107,.05,.022,.46,.01},{.42,.241,.063,.31,.77},{.63,.017,.018,.78,0},
            {.75,.742,.682,.75,0},{.012,.011,.009,.79,0},{.81,.545,.256,.23,0},{.118,.14,.143,.36,.67},
            {.021,.073,.019,.67,0},{.092,.169,.037,.61,0},{.47,.38,.27,.8,0},{.36,.38,.32,.8,0},
            {.018,.235,.214,.145,.27},{.16,.228,.249,.97,0},{.31,.38,.42,.99,0},{.42,.32,.21,.55,0},{.55,.41,.25,.5,0},
            {.082,.278,.206,.54,.24},{.041,.177,.144,.47,.32},
            {.112,.239,.345,.125,.22},{.258,.411,.525,.145,.19},{.42,.513,.55,.315,.35},{.315,.289,.234,.9,0},
            {.087,.176,.245,.10,.12},{.014,.047,.285,.63,.025},{.44,.153,.092,.82,0},{.94,.58,.03,.68,0},{.09,.14,.15,.78,0},{.055,.056,.052,.51,.76},{.21,.22,.23,.61,.64},{.085,.081,.075,.78,0},{.24,.238,.21,.84,0},
            {.035,.088,.075,.49,.02},{.162,.037,.019,.51,0},{.096,.15,.18,.18,.06},
            {.42,.32,.21,.55,0},{.55,.41,.25,.5,0},
            {.61,.55,.46,.83,0},{.34,.31,.28,.9,0},
            {.48,.445,.37,.77,0},{.061,.058,.054,.61,.52},{.15,.155,.152,.55,.63},{.375,.033,.027,.48,.42},{.05,.105,.109,.25,.45},
            {.33,.139,.046,.56,0},{.129,.133,.127,.84,0},{.36,.315,.23,.79,0},{.043,.045,.047,.43,.55},
            {.055,.053,.051,.61,.38},{.237,.109,.052,.72,0},{.32,.31,.27,.89,0},{.46,.44,.37,.84,0},
            {.34,.113,.062,.83,0},{.48,.306,.146,.87,0},{.065,.069,.066,.44,0},
            {.34,.31,.27,.53,0},{.26,.25,.23,.64,0},{.22,.307,.28,.48,.22},{.114,.105,.094,.93,0},{.021,.054,.059,.13,.01}};
        static_assert(UE_ARRAY_COUNT(Finishes)==Count);
        int32 Triangles=0;
        // Keep the survey-facing slots 0..2 stable. A small street prop can use
        // the last palette colour without allocating every preceding section.
        static_assert(Stone==0 && Cap==1 && Slate==2);
        int32 NextSection=Slate+1;
        // CreateMeshSection updates physics even on decorative sections. Defer both collision sections.
        for(int32 Pass=0;Pass<2;++Pass)for(int32 Id=0;Id<Count;++Id)
        {
            const bool Solid=Id==Stone || Id==Slate;
            if(Solid!=(Pass==1))continue;
            FBatch B=MoveTemp(Parts[Id]); if(B.P.IsEmpty())continue;
            if(!Solid && !FApp::CanEverRender()) continue;
            checkSlow(B.Paint.IsEmpty() || B.Paint.Num()==B.P.Num());
            const int32 Slot=Id<=Slate?Id:NextSection++;
            // Ballast shares the rain-darkened survey gravel, without the
            // asphalt tyre marks or turf mask. Keep the shoulder UVs continuous.
            if(Id==TrackGravel){
                const auto Grid=SLRegion::GridFor(Host->GetWorld());
                auto* Soil=Grid?Grid->Materials[0].Get():nullptr;
                if(SLRegion::SurveyFinish(Soil) && Soil->GetMaterial() &&
                   Soil->GetMaterial()->GetFName()==FName(TEXT("M_BernUfer_V3"))){
                    TArray<FVector2D> Gravel;
                    Gravel.Init(FVector2D(0.,-1.),B.P.Num());
                    for(int32 J=0;J<B.P.Num();++J){
                        B.UV[J]=FVector2D(B.P[J].X*.006,B.P[J].Y*.006);
                        B.T[J]=FProcMeshTangent(V::CrossProduct(V::RightVector,B.N[J]).GetSafeNormal(),false);
                    }
                    Mesh->CreateMeshSection(Slot,B.P,B.I,B.N,B.UV,Gravel,{},{},{},B.T,false);
                    Mesh->SetMaterial(Slot,Soil);
                    Triangles+=B.I.Num()/3;
                    continue;
                }
            }
            // Bridge ribbons are authored as single quads, outside the terrain
            // tile pass. Match its metre UVs, signed verge distance and rain mask.
            // Keep the original pack UVs for projects without the survey material.
            if(Id==Asphalt && Id!=LocalFloor && B.P.Num()%4==0){
                const auto Grid=SLRegion::GridFor(Host->GetWorld());
                auto* Coat=Grid?Grid->CarriageFinish.Get():nullptr;
                UE_LOG(LogTemp,Verbose,TEXT("SL_ROAD_SURFACE quads=%d source=%s ready=%d bound=%d"),
                    B.P.Num()/4,*GetNameSafe(Coat?Coat->GetMaterial():nullptr),int(SLRegion::Usable(Coat)),int(SLRegion::SurveyFinish(Coat)));
                if(SLRegion::SurveyFinish(Coat)){
                    TArray<FVector2D> Profile;
                    Profile.Reserve(B.P.Num());B.Paint.Reserve(B.P.Num());
                    for(int32 J=0;J<B.P.Num();J+=4){
                        const double First=V::Dist2D(B.P[J],B.P[J+1]);
                        const double Last=V::Dist2D(B.P[J],B.P[J+3]);
                        const double Half=.005*FMath::Min(First,Last);
                        for(int32 K=0;K<4;++K){
                            const int32 Index=J+K;
                            const bool FarEdge=First<Last?(K==1 || K==2):K>=2;
                            const V& Q=B.P[Index];const V& N=B.N[Index];
                            B.UV[Index]=FVector2D(Q.X*.01,Q.Y*.01);
                            B.T[Index]=FProcMeshTangent(V::CrossProduct(V::RightVector,N).GetSafeNormal(),false);
                            Profile.Emplace(FarEdge?Half:-Half,Half);
                            B.Paint.Add(SLRegion::FGrid::RainRetention(N));
                        }
                    }
                    Mesh->CreateMeshSection(Slot,B.P,B.I,B.N,B.UV,Profile,{},{},B.Paint,B.T,false);
                    Mesh->SetMaterial(Slot,Coat);
                    Triangles+=B.I.Num()/3;
                    continue;
                }
            }
            Mesh->CreateMeshSection(Slot,B.P,B.I,B.N,B.UV,{},{},{},B.Paint,B.T,false);
            Triangles+=B.I.Num()/3;
            if(!FApp::CanEverRender())continue;
            if(Id==BasinWater && Palette){
                if(bKocherPool)StreamKocherWater(Mesh,Slot);
                if(!Palette->PoolFinish.IsValid()){
                    auto* Film=LoadObject<UMaterialInterface>(nullptr,
                        TEXT("/Game/Seekerland/Materials/M_BernBecken_V3.M_BernBecken_V3"),nullptr,LOAD_NoWarn|LOAD_Quiet);
                    if(SLRegion::Usable(Film))Palette->PoolFinish=UMaterialInstanceDynamic::Create(Film,Host);
                }
                if(Palette->PoolFinish.IsValid()){
                    Mesh->SetMaterial(Slot,Palette->PoolFinish.Get());
                    continue;
                }
            }
            // Area-specific finishes must not enter the global swatch cache.
            if(Id==LocalFloor || (Id==Ridge && bRiver)){
                const TCHAR* LocalName=Id==Ridge?TEXT("Aare"):Id==WalnutSeat?TEXT("Hallenboden"):TEXT("Vorplatz");
                const int Version=Id==Ridge?5:4;
                const FString LocalPath=FString::Printf(TEXT("/Game/Seekerland/Materials/M_Bern%s_V%d.M_Bern%s_V%d"),LocalName,Version,LocalName,Version);
                auto* LocalMat=LoadObject<UMaterialInterface>(nullptr,*LocalPath,nullptr,LOAD_NoWarn|LOAD_Quiet);
                if(Id==Ridge && !SLRegion::Usable(LocalMat))
                    LocalMat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernAare_V4.M_BernAare_V4"),nullptr,LOAD_NoWarn|LOAD_Quiet);
                if(SLRegion::Usable(LocalMat)){
                    if(Palette && Id!=WalnutSeat && Id!=Ridge){
                        if(!Palette->SchuetzenmatteWet.IsValid())
                            Palette->SchuetzenmatteWet=UMaterialInstanceDynamic::Create(LocalMat,Host);
                        if(Palette->SchuetzenmatteWet.IsValid())LocalMat=Palette->SchuetzenmatteWet.Get();
                    }
                    Mesh->SetMaterial(Slot,LocalMat);
                    continue;
                }
            }
            // The wet river piers use a different stone material. Never share those two finishes.
            const bool Cache=Palette && Id!=Stone && Id!=Masonry && Id<Lamella;
            if(Cache && Palette->Swatches[Id].IsValid()){
                Mesh->SetMaterial(Slot,Palette->Swatches[Id].Get());continue;
            }
            auto Apply=[&](UMaterialInterface* Paint){
                if(Cache)Palette->Swatches[Id]=Paint;
                Mesh->SetMaterial(Slot,Paint);
            };
            if(Id==Vermilion && BodyFinish){Apply(BodyFinish);continue;}
            if(Id>=Lamella && Id<=SageMetal && FApp::CanEverRender()){
                // Only use packages already resident after warm-up. Do not stall on a missing library.
                const TCHAR* const Pal[]={
                    TEXT("/Game/RestaurantScene/Materials/MI_WoodTrim.MI_WoodTrim"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Grey.MI_Bldg_Block_Granite_Grey"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Beige.MI_Bldg_Block_Limestone_Beige"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Black.MI_Bldg_PaintedMetal_Black"),
                    TEXT("/Game/SDG/Core/_SDG_Materials/Surfaces/Full/Metal/Steel_PowderCoated/MI_Surface_Full_Metal_Steel_PowderCoated_Black.MI_Surface_Full_Metal_Steel_PowderCoated_Black"),
                    TEXT("/Game/SDG/Core/_SDG_Materials/Surfaces/Full/Wood/Walnut/MI_Surface_Full_Wood_AmericanWalnut.MI_Surface_Full_Wood_AmericanWalnut"),
                    TEXT("/Game/Pack_Bonus/Materials/M_Pack_Bonus_Stone_2.M_Pack_Bonus_Stone_2"),
                    TEXT("/Game/RestaurantScene/Materials/MI_WallPaint_2.MI_WallPaint_2"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_Red.MI_Bldg_BrickOffset_Red"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Brick/MI_Bldg_BrickOffset_YellowWorn.MI_Bldg_BrickOffset_YellowWorn"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Black.MI_Bldg_Block_Granite_Black"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Granite_Beige.MI_Bldg_Block_Granite_Beige"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Block/MI_Bldg_Block_Limestone_Grey.MI_Bldg_Block_Limestone_Grey"),
                    TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Green.MI_Bldg_PaintedMetal_Green")};
                static_assert(UE_ARRAY_COUNT(Pal)==SageMetal-Lamella+1);
                // Retain Bern's stone walls, signage, platform markings and all
                // wet surfaces. Only the station uses the higher detail finishes.
                const TCHAR* Upgrade=nullptr;
                if(bStationFinishes){
                    if(Id==Lamella)Upgrade=TEXT("/Game/TwinmotionMaterials/Materials/Wood/MI_Paneling01.MI_Paneling01");
                    if(Id==GraniteBase)Upgrade=TEXT("/Game/TwinmotionMaterials/Materials/Concrete/MI_FineConcrete01.MI_FineConcrete01");
                    if(Id==PowderSteel)Upgrade=TEXT("/Game/TwinmotionMaterials/Materials/Metal/MI_BrushedAluminium01.MI_BrushedAluminium01");
                }
                const bool WithUpgrade=Upgrade && SLFab::Exists(Upgrade);
                const FSoftObjectPath LibraryPath(WithUpgrade?Upgrade:Pal[Id-Lamella]);
                auto* Finish=Cast<UMaterialInterface>(LibraryPath.ResolveObject());
                if(CoatingReady(Finish)){
                    Apply(Finish);
                    if(WithUpgrade)UE_LOG(LogTemp,Display,TEXT("SL_FAB_STATION surface=%s"),*Finish->GetName());
                    continue;
                }
                // The fallback below remains visible during streaming. Never wait
                // for a material, and never retain a district through a callback.
                if(UAssetManager::IsInitialized() && FPackageName::DoesPackageExist(LibraryPath.GetLongPackageName())){
                    UAssetManager::GetStreamableManager().RequestAsyncLoad(LibraryPath,
                        FStreamableDelegate::CreateWeakLambda(Mesh,[Mesh,Slot,LibraryPath,WithUpgrade](){
                            auto* Ready=Cast<UMaterialInterface>(LibraryPath.ResolveObject());
                            if(Mesh->IsRegistered() && Mesh->GetProcMeshSection(Slot) && CoatingReady(Ready)){
                                Mesh->SetMaterial(Slot,Ready);
                                if(WithUpgrade)UE_LOG(LogTemp,Display,TEXT("SL_FAB_STATION surface=%s"),*Ready->GetName());
                            }
                        }));
                }
            }
            if(Id==FactoryGlass){
                auto* Dark=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/CitySampleBuildings/Material/MI/Glass/MI_Bldg_glass_opaque.MI_Bldg_glass_opaque"),nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(SLRegion::Usable(Dark)){Apply(Dark);continue;}
            }
            if(Id==PaleStone || Id==Louvres || Id==BridgeSteel || Id==RedMetal){
                const TCHAR* Name=Id==PaleStone?TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedStone_White.MI_Bldg_PaintedStone_White"):
                    Id==Louvres?TEXT("/Game/MetalMat/Materials/MI_MetallMat_Inst1.MI_MetallMat_Inst1"):
                    Id==RedMetal?TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Red.MI_Bldg_PaintedMetal_Red"):
                    TEXT("/Game/CitySampleBuildings/Material/MI/Paint/MI_Bldg_PaintedMetal_Grey.MI_Bldg_PaintedMetal_Grey");
                auto* Source=LoadObject<UMaterialInterface>(nullptr,Name,nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(CoatingReady(Source)){Apply(Source);continue;}
            }
            if(Id==PaintedPlaster || Id==WornPlaster){
                const bool Aged=Id==WornPlaster;
                const TCHAR* Name=Aged?TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall"):
                    TEXT("/Game/RestaurantScene/Materials/MI_WallPaint.MI_WallPaint");
                auto* Source=LoadObject<UMaterialInterface>(nullptr,Name,nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(CoatingReady(Source)){
                    auto* Finish=UMaterialInstanceDynamic::Create(Source,Host);
                    Finish->SetScalarParameterValue(TEXT("DirtTransitionMaxOpacity"),Aged?.15f:.08f);
                    Apply(Finish);continue;
                }
            }
            if(Id==ShopPane){
                auto* Dirty=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/AdvancedGlassPack/Materials/02_Dirty/_Examples/M_Glass_Dirty_01.M_Glass_Dirty_01"),nullptr,LOAD_NoWarn | LOAD_Quiet);
                if(CoatingReady(Dirty)){
                    auto* Pane=UMaterialInstanceDynamic::Create(Dirty,Host);
                    Pane->SetScalarParameterValue(TEXT("VertexPaint_Influence (0-1)"),0.f);
                    Pane->SetScalarParameterValue(TEXT("Dirt_Intensity"),.105f);
                    Pane->SetScalarParameterValue(TEXT("Dirt_Tile"),1.f);
                    Pane->SetScalarParameterValue(TEXT("OpacityOverride (0-1)"),.13f);
                    Apply(Pane);continue;
                }
            }
            if(Id==ClearPane || Id==ShopPane){
                if(auto* Clear=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/AdvancedGlassPack/Materials/01_Clean/M_Glass_CleanMaster.M_Glass_CleanMaster"),nullptr,LOAD_NoWarn); (Id==ShopPane?CoatingReady(Clear):SLRegion::Usable(Clear))){
                    auto* Pane=UMaterialInstanceDynamic::Create(Clear,Host);
                    Pane->SetScalarParameterValue(TEXT("ReflectionBoost (0-1)"),.29f);
                    if(Id==ShopPane)Pane->SetScalarParameterValue(TEXT("OpacityOverride (0-1)"),.13f);
                    Apply(Pane);continue;
                }
            }
            if(Id==GreenCedar || Id==RedCedar){
                if(auto* Painted=SLRegion::CedarPanel(Id==RedCedar)){
                    Apply(Painted); continue;
                }
            }
            if(Id>=WornWood && Id<=Concrete && FApp::CanEverRender()){
                const TCHAR* Library=Id==Asphalt?SLRegion::StreetAsphalt():
                    Id==Concrete?TEXT("/Game/CitySampleBuildings/Material/MI/Concrete/MI_Bldg_Concrete_Dirty.MI_Bldg_Concrete_Dirty"):
                    Id==WornWood?TEXT("/Game/MeshRift_CW_MaterialPackSample/Materials/Instances/MI_Chiselled_Smooth_Damaged.MI_Chiselled_Smooth_Damaged"):
                    Id==Forged?TEXT("/Game/MetalMat/Materials/MI_MetallMat_Inst8.MI_MetallMat_Inst8"):TEXT("/Game/MetalMat/Materials/MI_MetallMat_Inst4.MI_MetallMat_Inst4");
                if(auto* Finish=LoadObject<UMaterialInterface>(nullptr,Library,nullptr,LOAD_NoWarn | LOAD_Quiet); SLRegion::Usable(Finish)){
                    Apply(Finish); continue;
                }
            }
            const TCHAR* Suffix=Id==Lamella || Id==WalnutSeat?TEXT("Oak"):Id==CutStone?TEXT("Grey"):Id==WarmAshlar || Id==AgedLime?TEXT("Lime"):
                Id==GraniteBase?TEXT("Grey"):Id==WornPlaster?TEXT("Grey"):(Id==PaleStone || Id==PaintedPlaster)?TEXT("Lime"):
                Id==Concrete?TEXT("Grey"):Id==WornWood?TEXT("Oak"):Id==Forged || Id==Zinc?TEXT("Bronze"):(Id==Honey || Id==Linen || Id==Amber || Id==LitShade || Id==LitRoom)?TEXT("Honey"):Id==Bronze?TEXT("Bronze"):Id==Oak?TEXT("Oak"):
                Id==Pine?TEXT("Pine"):Id==Ridge?TEXT("Flow"):Id==Glass?TEXT("Shop"):Id==DeepGlass?TEXT("DeepGlass"):
                Id==Lime?TEXT("Lime"):Id==Grey?TEXT("Grey"):nullptr;
            if(Suffix && FApp::CanEverRender())
            {
                const FString Path=FString::Printf(TEXT("/Game/Seekerland/Materials/M_Bern%s_V3.M_Bern%s_V3"),Suffix,Suffix);
                if(auto* Surface=LoadObject<UMaterialInterface>(nullptr,*Path))
                {
                    if(Id==Honey || Id==Linen || Id==Amber || Id==LitShade || Id==LitRoom)
                    {
                        auto* GlowMat=UMaterialInstanceDynamic::Create(Surface,Host);
                        GlowMat->SetScalarParameterValue(TEXT("Wetness"),Id==Honey?245.f:0.f);
                        if(Palette && Id==LitShade) Palette->Bedroom=GlowMat;
                        if(Palette && Id==LitRoom) Palette->LivingRoom=GlowMat;
                        Apply(GlowMat);
                    }
                    else Apply(Surface);
                    continue;
                }
            }
            if(Id==Masonry){
                auto* Finish=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/FreeStoneWall01A/Materials/MI_FreeStoneWall01A.MI_FreeStoneWall01A"),nullptr,LOAD_NoWarn);
                Apply(SLRegion::Usable(Finish)?Finish:Sandstone);
                UE_LOG(LogTemp,Display,TEXT("SL_RAMP stone=%d"),int(Finish!=nullptr));
                continue;
            }
            // A missing translucent fallback must not hide the display behind an opaque plate.
            if(Id==ShopPane){Mesh->ClearMeshSection(Slot);continue;}
            if (Id==Stone || !Master) Apply(Sandstone);
            else
            {
                auto* Mat=UMaterialInstanceDynamic::Create(Master,Host);
                const auto& P=Finishes[Id];
                Mat->SetVectorParameterValue(TEXT("DiffuseColor"),FLinearColor(P.R,P.G,P.B));
                Mat->SetVectorParameterValue(TEXT("Color"),FLinearColor(P.R,P.G,P.B));
                Mat->SetScalarParameterValue(TEXT("Roughness"),P.Roughness);
                Mat->SetScalarParameterValue(TEXT("Metallic"),P.Metal);
                Apply(Mat);
            }
        }
        if(!Visual) Mesh->FinishBernCollision({Stone,Slate});
        Mesh->RegisterComponent();
        // A component can span both ends of a long route. Keep it visible beside either end.
        if(Visibility>0.f)Mesh->SetCullDistance(FMath::Max(Visibility,float(Mesh->Bounds.SphereRadius)+4500.f));
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_LANE arches=%d sashes=%d triangles=%d master=%s"),Arches,Windows,Triangles,*GetNameSafe(Master));
    }
};

// Assign the existing wet-sett material to a subset of the original ground triangles.
// Positions, normals, collision coverage and metre-scale UVs remain on the survey grid.
inline int32 Pave(UProceduralMeshComponent* Mesh,UMaterialInterface* Paving)
{
    auto* Raw=Mesh->GetProcMeshSection(0);
    if(!Raw || !Paving) return 0;
    const V Origin=Mesh->GetComponentLocation();
    if (Origin.Y!=-12600. || Origin.X>12600. || Origin.X< -25200.) return 0;
    FProcMeshSection Soil=*Raw, Road=*Raw;
    Soil.ProcIndexBuffer.Reset(); Road.ProcIndexBuffer.Reset();
    for(int32 J=0;J+2<Raw->ProcIndexBuffer.Num();J+=3)
    {
        auto Pos=[&](int32 K){return Raw->ProcVertexBuffer[Raw->ProcIndexBuffer[J+K]].Position;};
        const V Q=Origin+(Pos(0)+Pos(1)+Pos(2))/3.;
        const double Y=Q.Y+.07*Q.X;
        bool Lane=Q.X>-8300 && Q.X<4500 && Y>-11200 && Y<-8840;
        bool Court=Q.X>-9880 && Q.X<-4990 && Q.Y>-10490 && Q.Y< -4610.-.17*(Q.X+6700.);
        bool Bend=Q.X>1660 && Q.X<4370 && Q.Y>-10850 && Q.Y<-5350;
        bool Walk=Q.X>-18000 && Q.X<-8200 && Q.Y>-10480 && Q.Y<-9300;
        bool Promenade=Q.X> -3800 && Q.X<4250 && Q.Y> -5600 && Q.Y< -1260;
        bool Access=Q.X>2900 && Q.X<3900 && Q.Y>-5700 && Q.Y<-1750;
        const double U=.97918976*(Q.X-13139.)-.20294682*(Q.Y+11310.),D=.20294682*(Q.X-13139.)+.97918976*(Q.Y+11310.);
        const bool Hof=U>0. && U<1744.3 && D>0. && D<2410.;
        auto& Dest=(Lane||Court||Bend||Walk||Promenade||Access||Hof)?Road:Soil;
        for(int32 K=0;K<3;++K) Dest.ProcIndexBuffer.Add(Raw->ProcIndexBuffer[J+K]);
    }
    if(Road.ProcIndexBuffer.IsEmpty()) return 0;
    // Never recook an already registered survey collision body. Render the split
    // indices separately and leave the original continuous surface in Chaos.
    AActor* Cell=Mesh->GetOwner();
    auto* Skin=NewObject<UProceduralMeshComponent>(Cell);
    Cell->AddInstanceComponent(Skin);
    Skin->SetupAttachment(Mesh);
    Skin->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Soil.bEnableCollision=false;
    Road.bEnableCollision=false;
    Skin->SetProcMeshSection(0,Soil);
    Skin->SetProcMeshSection(1,Road);
    Skin->SetMaterial(0,Mesh->GetMaterial(0));
    Skin->SetMaterial(1,Paving);
    Skin->RegisterComponent();
    Mesh->SetMeshSectionVisible(0,false);
    return Road.ProcIndexBuffer.Num()/3;
}

// Arc length on the north running rail, including the mitered bend.
struct FNorthLine
{
    TArray<V> Points;
    TArray<double> Dist;
    double Station=0.,Hirsch=0.;
    void Push(V P){
        const double S=Points.IsEmpty()?0.:Dist.Last()+V::Dist2D(Points.Last(),P);
        Points.Add(P);Dist.Add(S);
    }
    double Middle=0.;
    double City=0.,Park=0.;
    explicit FNorthLine(decltype(nullptr)) {}
    explicit FNorthLine(bool South=false){
        if(South){
            // Additional vertical samples keep the seven sections on the downhill rail through Hasler.
            const V Stops[]={
                {-129378,7930,3244},{-131992,7767,3176},{-132989,7704,3141},{-133672,7669,3113.5},{-135371,7581,3066},{-137459,7473,3021},
                {-137799,7479,3013},{-138142,7537,3004},{-138473,7643,2993},{-138785,7796,2978},{-139072,7992,2971},{-139327,8228,2957},
                {-139546,8497,2942},{-139720,8790,2923},{-140805,11029,2813},{-141864,13473,2702},{-142199,14248,2673.4},{-142636,15257,2649},
                {-145200,21360,2557.9},{-146058,23401,2539.6},{-146317,24019,2526},{-148018,28218,2476},{-148570,29581,2478},{-149327,31433,2463},
                {-149479,31805,2456},{-149958,32983,2468},{-150212,33605,2454},{-150456,34206,2462},{-151017,35584,2446},{-151589,36990,2450},
                {-155399,46236,2457},{-156997,50131,2458},{-158247,53179,2432},{-158760,54606,2422},{-158893,55222,2416},{-158941,55766,2412},
                {-158908,56227,2407},{-158847,56696,2406},{-158729,57163,2409},{-158435,58241,2399},{-158284,58795,2405},{-158179,59178,2424},
                {-157798,60573,2435},{-157664,61064,2459.6},{-157627,61199,2457.7},{-157437,61892,2486}};
            for(const V& Q:Stops)Push(Q);
            Station=Dist[2]; Middle=(Dist[22]+Dist[23])*.5; Hirsch=Dist.Last()-2450.;
            return;
        }
        const V X=V(5659,-1393,0).GetSafeNormal(),Y(-X.Y,X.X,0);
        auto Platform=[&](double U,double Z){return V(-92110,-21346,Z)+X*U+Y*(10858.-.0859652*U);};
        Push(Platform(5600,4212));Push(Platform(3000,4221));Station=Dist.Last();
        const auto& R=SLRegion::FGrid::TramRoute;
        constexpr double Height[]={4246,4248,4235,4227,4216,4210,4201,4191,4181,4166,4151,4138,4110,4011,3962,3887};
        for(int I=0;I<16;++I){
            const V B=(R[I+1]-R[I]).GetSafeNormal2D(),A=I?(R[I]-R[I-1]).GetSafeNormal2D():B;
            V P=R[I]+V(-A.Y-B.Y,A.X+B.X,0)*(200./(1.+V::DotProduct(A,B)));
            P.Z=Height[I]; Push(P);if(I==14)Hirsch=Dist.Last();
        }
    }
    V At(double D) const {
        if(D<=0.)return Points[0];
        if(D>=Dist.Last())return Points.Last();
        const int I=Algo::LowerBound(Dist,D);
        return FMath::Lerp(Points[I-1],Points[I],(D-Dist[I-1])/(Dist[I]-Dist[I-1]));
    }
};
// A collision base must have a replicated identity before we enable it online.
// All modes retain the stairs, and closed stations are guarded in network play.
inline bool BearLift(AGameStateBase* Clock,UMaterialInterface* StoneMat,UMaterialInterface* Master)
{
    UWorld* W=Clock->GetWorld();
    if(!W || W->GetNetMode()!=NM_Standalone || !FApp::CanEverRender())return false;
    auto* Cab=W->SpawnActor<AActor>(); if(!Cab)return false;
    auto BoxPart=[Cab](V Half,V Offset){
        auto* Part=NewObject<UBoxComponent>(Cab);
        Cab->AddInstanceComponent(Part);
        Part->SetMobility(EComponentMobility::Movable);
        Part->InitBoxExtent(Half);
        Part->SetCollisionProfileName(TEXT("BlockAllDynamic"));
        Part->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
        if(Cab->GetRootComponent())Part->SetupAttachment(Cab->GetRootComponent());
        else Cab->SetRootComponent(Part);
        Part->SetRelativeLocation(Offset);
        Part->RegisterComponent();
        return Part;
    };
    UBoxComponent* Deck=BoxPart(V(110,103,8),V::ZeroVector);
    Deck->CanCharacterStepUpOn=ECB_Yes;
    FBuilder Shell; Shell.Host=Cab;
    Shell.Box(PowderSteel,-110,110,-104,104,-8,8);
    Shell.Box(Grey,-108,108,-101,101,8.,8.24);
    Shell.Box(Graphite,-110,110,-106,106,222,230);
    Shell.Box(LitShade,-95,95,-85,85,219,222);
    for(double Side:{-1.,1.}){
        const double Y=Side*101.;
        BoxPart(V(108,3,106),V(0,Y,114))->CanCharacterStepUpOn=ECB_No;
        for(double X:{-104.,0.,104.})
            Shell.Box(Graphite,X-4,X+4,Y-4,Y+4,8,222);
        for(double Z:{18.,208.})
            Shell.Box(PowderSteel,-107,107,Y-4,Y+4,Z-8,Z+8);
        Shell.Face(ShopPane,V(-104,Y,22),V(104,Y,22),V(104,Y,214),V(-104,Y,214),V(0,Side,0));
        Shell.Rod(Alloy,V(-104,Y*.88,104),V(104,Y*.88,104),2.8);
        for(int J=-5;J<=5;++J)
            Shell.Rod(Chalk,V(J*17.,Y-1,136),V(J*17.,Y+1,136),2.8,10);
        Shell.Rod(Zinc,V(-82,Y*.67,-52),V(82,Y*.67,-52),8.,6);
        for(double X:{-78.,72.})
            Shell.Rod(BridgeSteel,V(X,Y*.67,-3),V(X,Y*.67,-53),5.,5);
    }
    Shell.Commit(StoneMat,Master,27500.f);
    const V Low=FBuilder::BearLow-V(0,0,8),High=FBuilder::BearHigh-V(0,0,8);
    // A pair of retracting barriers per end. The platform barrier and cabin
    // barrier open only on the side that meets a landing.
    TArray<TWeakObjectPtr<AActor>> Gates;
    for(int I=0;I<4;++I){
        auto* Gate=W->SpawnActor<AActor>();
        if(!Gate){
            for(const auto& G:Gates)if(G.IsValid())G->Destroy();
            Cab->Destroy();return false;
        }
        auto* Base=NewObject<USceneComponent>(Gate);
        Gate->AddInstanceComponent(Base);Gate->SetRootComponent(Base);
        Base->SetMobility(EComponentMobility::Movable);Base->RegisterComponent();
        FBuilder Bar;Bar.Host=Gate;
        Bar.Block(0,0,53,3.,98.,53.);
        Bar.Box(Graphite,-3.,3.,-98.,98.,1.,19.);
        Bar.Box(Zinc,-3.,3.,-98.,98.,99.,106.);
        for(double Y:{-93.,0.,93.})Bar.Box(PowderSteel,-2.,2.,Y-3,Y+3,18,100);
        Bar.Box(Chalk,-2.,2.,-98.,98.,77.,85.);
        for(int J=-4;J<=4;++J)Bar.Box(Vermilion,-2.2,2.2,J*21.-5,J*21.+5,77.,85.);
        Bar.Face(ShopPane,V(0,-98,14),V(0,98,14),V(0,98,103),V(0,-98,103),V::ForwardVector);
        Bar.Commit(StoneMat,Master,27500.f);
        if(auto* Stop=Gate->FindComponentByClass<UBoxComponent>()){
            Stop->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
            Stop->CanCharacterStepUpOn=ECB_No;
        }
        const bool Upper=(I%2)!=0;
        const double D=Upper?1.:-1.;
        if(I<2){
            Gate->AttachToComponent(Deck,FAttachmentTransformRules::KeepRelativeTransform);
            Base->SetRelativeLocation(V(D*105.,0,8));
        }else Gate->SetActorLocation((Upper?High:Low)+V(D*116.,0,8));
        Gates.Add(Gate);
    }
    auto* Line=NewObject<UTimelineComponent>(Cab);Cab->AddInstanceComponent(Line);
    Line->PrimaryComponentTick.TickGroup=Line->PrimaryComponentTick.EndTickGroup=TG_PrePhysics;
    auto* Curve=NewObject<UCurveFloat>(Line);
    for(float T:{0.f,98.f})Curve->FloatCurve.SetKeyInterpMode(Curve->FloatCurve.AddKey(T,T),RCIM_Linear);
    auto Travel=[Cab,Low,High,Gates,Last=0.,Seconds=0.,Recover=false,ClearTime=0.](float Raw)mutable{
        // Advance a local service clock. Reversing the closing motion must
        // never advance the deck or make it catch up after a blocked doorway.
        const double Delta=FMath::Clamp(Raw-Last+(Raw<Last?98.:0.),0.,.1);
        Last=Raw;
        const bool Upper=Seconds>=49.;
        const double OriginTime=Upper?49.:0.,OpenUntil=OriginTime+2.7;
        bool Occupied=false;
        if(Seconds+Delta>=OpenUntil && Seconds<=OriginTime+3.5){
            auto* PC=Cab->GetWorld()->GetFirstPlayerController();
            if(APawn* Rider=PC?PC->GetPawn():nullptr){
                const V Door=(Upper?High:Low)+V(Upper?110.5:-110.5,0,8);
                const V Gap=Rider->GetActorLocation()-Door;
                float Radius=35.f,HalfHeight=90.f;
                Rider->GetSimpleCollisionCylinder(Radius,HalfHeight);
                Occupied=FMath::Abs(Gap.X)<14.+Radius && FMath::Abs(Gap.Y)<103.+Radius &&
                    Gap.Z-HalfHeight<110. && Gap.Z+HalfHeight>-4.;
            }
        }
        if(Occupied){Recover=true;ClearTime=0.;}
        if(Recover){
            Seconds=FMath::Max(OpenUntil,Seconds-Delta);
            if(!Occupied && Seconds<=OpenUntil){
                ClearTime+=Delta;
                if(ClearTime>=.6){Recover=false;ClearTime=0.;}
            }
        }else{
            Seconds+=Delta;
            if(Seconds>=98.)Seconds-=98.;
        }
        // 7 s at each stop. Equal acceleration and braking at 1.2 m/s peak.
        constexpr double Trip=42.,Hold=7.;
        const double Phase=Seconds<49.f?Seconds:98.-Seconds;
        const double T=FMath::Clamp(Phase-Hold*.5,0.,Trip);
        const double Ramp=Trip-(High-Low).Size()/120.;
        const double End=Trip-T;
        const double Run=T<Ramp?.5*T*T/Ramp:End<Ramp?Trip-Ramp-.5*End*End/Ramp:T-.5*Ramp;
        Cab->SetActorLocation(FMath::Lerp(Low,High,Run/(Trip-Ramp)));
        for(int I=0;I<4;++I)if(auto* Gate=Gates[I].Get()){
            const double Docked=Hold*.5-(I%2?49.-Phase:Phase);
            const double Height=1.-.998*FMath::SmoothStep(0.,.8,Docked);
            if(FMath::Abs(Gate->GetActorScale3D().Z-Height)>1.e-5){
                Gate->SetActorScale3D(V(1,1,Height));
                Gate->SetActorEnableCollision(Height>.15);
            }
        }
    };
    Travel(0.f);
    Line->AddInterpFloat(Curve,FOnTimelineFloatStatic::CreateWeakLambda(Cab,Travel));
    Line->SetTimelineLength(98.f);Line->SetLooping(true);Line->RegisterComponent();Line->PlayFromStart();
    return true;
}

#include "SLGleisLink.inl"
#include "SLTramService.inl"

inline void CityTram(AGameStateBase* Clock,UMaterialInterface* StoneMat,UMaterialInterface* Master,bool South=false,UMaterialInterface* Paint=nullptr,bool Train=false)
{
    UWorld* W=Clock->GetWorld();
    static const FNorthLine North,SouthTrack(true);
    static const FNorthLine Through=ThroughLine(),Parallel=ParallelLine();
    static const FNorthLine Shuttle=StationShuttle();
    if(Train && Clock->GetNetMode()!=NM_Standalone)return;
    const FNorthLine& Track=Train?Shuttle:Clock->GetNetMode()==NM_Standalone?(South?Through:Parallel):(South?SouthTrack:North);
    TSharedPtr<FTramRun> Service;
    if(Clock->GetNetMode()==NM_Standalone){
        Service=MakeShared<FTramRun>();Service->Path=&Track;Service->South=South;Service->Train=Train;
        Service->PreparePlatforms();
    }
    TArray<TWeakObjectPtr<AActor>> Units;
    for(int K=0;K<7;++K){
        auto* Car=W->SpawnActor<AActor>(); if(!Car)return;
        auto* Base=NewObject<USceneComponent>(Car);Car->AddInstanceComponent(Base);Car->SetRootComponent(Base);
        Base->SetMobility(EComponentMobility::Movable);Base->RegisterComponent();
        FBuilder Shell; Shell.Host=Car;Shell.BodyFinish=Paint;Shell.Route3=South;Shell.TramUnit=K;
        if(Service){
            Service->Coaches[K]=Car;
            Shell.OpenSaloon=true;Shell.StationTrain=Train;
            Shell.TramSaloon();
            if(K!=3)for(double S:{-1.,1.})for(int I=0;I<2;++I)Shell.TramLeaf(I,S);
        }
        if(K==3 && Service){
            Service->Car=Car;
            for(int Sign=0;Sign<2;++Sign){
                auto* Board=Shell.Letter(TEXT("Bern"),V(Sign?244.:-243.,0,248),8.,FColor::White);
                if(Board)Board->SetRelativeRotation(FRotator(0,Sign?180.:0.,0));
                Service->Boards[Sign]=Board;
            }
            for(int I=0;I<2;++I){
                // The compact shuttle reverses on the same track, keeping the same platform side.
                Shell.TramLeaf(I,-Service->Side());
                auto* Leaf=W->SpawnActor<AActor>();if(!Leaf)continue;
                auto* Pivot=NewObject<USceneComponent>(Leaf);Leaf->AddInstanceComponent(Pivot);Leaf->SetRootComponent(Pivot);
                Pivot->SetMobility(EComponentMobility::Movable);Pivot->RegisterComponent();
                FBuilder Panel;Panel.Host=Leaf;Panel.BodyFinish=Paint;Panel.TramLeaf(I,Service->Side());Panel.Commit(StoneMat,Master,43000.f);
                if(!Leaf->AttachToActor(Car,FAttachmentTransformRules::KeepRelativeTransform)){Leaf->Destroy();continue;}
                Service->Leaf[I]=Leaf;
            }
        }else Shell.Tram();
        Shell.Commit(StoneMat,Master,43000.f);
        Units.Add(Car);
        SLLanes::ObserveTraffic(Car,269.,124.,155.);
    }
    auto Place=[Units,&Track](double Centre){
        // Adjacent sections share the point at the articulation. Carry it
        // over even when an individual car has already left the world.
        V B=Track.At(Centre+7.*269.);
        for(int K=0;K<Units.Num();++K){
            const double D=Centre+(3-K)*538.;
            const V A=Track.At(D-269.);
            if(auto* Car=Units[K].Get())
                Car->SetActorLocationAndRotation(Track.At(D),(A-B).Rotation());
            B=A;
        }
    };
    Place(Track.Station);
    if(Service){
        Service->Step(Track.Station,6.,1.,false,0.);
        TramLines(W).Run[Train?3:South?1:0]=Service;
    }
    FTimerHandle Timer;
    UE_LOG(LogTemp,Display,TEXT("SL_TRAM cars=7 route=%.1f line=%d"),Track.Hirsch-Track.Station,Train?5:South?3:9);
    W->GetTimerManager().SetTimer(Timer,FTimerDelegate::CreateWeakLambda(Clock,[Clock,W,Place,&Track,Service,Served=false,D=Track.Station,Speed=0.,Dir=1.,Wait=6.,Report=0.,Last=W->GetTimeSeconds()]()mutable{
        const double Now=W->GetTimeSeconds(),Dt=FMath::Clamp(Now-Last,0.,.1);Last=Now;
        if(Clock->GetNetMode()!=NM_Standalone){
            // All peers sample the same reversible, non-blocking service, including late joins.
            const double FirstStop=Track.Middle>0.?Track.Middle:Track.Hirsch;
            const double First=9.+FTramRun::TravelTime(FirstStop-Track.Station,63.);
            const double Leg=First+(Track.Middle>0.?9.+FTramRun::TravelTime(Track.Hirsch-FirstStop,63.):0.);
            const double Time=FMath::Fmod(FMath::Max(0.,double(Clock->GetServerWorldTimeSeconds())),2.*Leg);
            const double Phase=Time<Leg?Time:2.*Leg-Time;
            Place(Phase<=First?FMath::Lerp(Track.Station,FirstStop,FMath::SmoothStep(4.5,First-4.5,Phase)):
                  FMath::Lerp(FirstStop,Track.Hirsch,FMath::SmoothStep(First+4.5,Leg-4.5,Phase)));
            return;
        }
        if(!Service)return;
        if(Wait>0. || Service->Open>.001){
            Wait=Service->TickDwell(Wait,Dt);
            Service->Step(D,Wait,Dir,Served,Dt);
            return;
        }
        const int Target=Service->NextStop(D,Dir);
        const bool Approach=Target>0 && Target<Service->End();
        const double Stop=Service->Mark(Target);
        double Free=FMath::Abs(Stop-D);
        double Limit=Free;
        if(Clock->GetNetMode()==NM_Standalone){
            const V Nose=Track.At(D+Dir*1860.);
            Free=SLLanes::ParkedAhead(W,Nose,(Track.At(D+Dir*1980.)-Nose).GetSafeNormal2D(),35.,124.,Free);
            Limit=Free;
            auto* PC=W->GetFirstPlayerController();const APawn* Pawn=PC?PC->GetPawn():nullptr;
            if(Pawn && !Pawn->ActorHasTag(FName(TEXT("SL.TramPassenger")))){
                const V Player=Pawn->GetActorLocation();
                const double Buffer=Pawn->ActorHasTag(FName(TEXT("SLMounted")))?235.:0.;
                // Route distances are planar arc lengths. No point in the
                // sweep can be farther from the nose than the remaining arc.
                constexpr double Horizon=5400.;
                if(V::DistSquared2D(Nose,Player)<=FMath::Square(Horizon-1860.+182.+Buffer))
                for(double S=1860.;S<Horizon;S+=72.){
                    const V Q=Track.At(D+S*Dir);
                    if(V::DistSquared2D(Q,Player)<FMath::Square(182.+Buffer) && FMath::Abs(Player.Z-Q.Z)<314.){
                        Free=FMath::Min(Free,FMath::Max(0.,S-2000.-Buffer));break;
                    }
                }
            }
        }
        const double Join=D-Track.City,SouthD=D-Track.Park;
        const double CapSpeed=Track.City<=0. || Join<0.?
            (D-Track.Station>16500. && D-Track.Station<24200.?408.:685.):
            SouthD<0.?(Join>4100. && Join<10700.?330.:660.):
            (SouthD<9500. || SouthD>52000.?389.:745.);
        const double Goal=FTramRun::ApproachSpeed(CapSpeed,Free,147.,Dt);
        Speed=FMath::FInterpConstantTo(Speed,Goal,Dt,Goal<Speed?160.:111.);
        const double Before=D;
        // A sudden pedestrian changes the braking target, not the available
        // braking force. Let swept traffic contact resolve late crossings.
        D+=Dir*FMath::Min(Limit,Speed*Dt);
        if(FMath::Abs(D-Stop)<.5){D=Stop;Served=Approach;if(!Approach)Dir=-Dir;Speed=0.;Wait=9.;Report=0.;}
        if(D!=Before)Place(D);
        Service->Step(D,Wait,Dir,Served,Dt);
        if(Now>=Report){Report=Now+9.;UE_LOG(LogTemp,Display,TEXT("SL_TRAM metre=%.2f speed=%.1f wait=%.1f dir=%.0f"),(D-Track.Station)*.01,Speed,Wait,Dir);}
    }),1.f/90.f,FTimerManagerTimerParameters{true,true,.02f});
}
#include "SLBus.inl"
inline void Build(AGameStateBase* Clock, UMaterialInterface* Paving)
{
    UWorld* World=Clock->GetWorld();
    auto* Wet=Paving ? UMaterialInstanceDynamic::Create(Paving,Clock) : nullptr;
    UMaterialInterface* StoneMat=nullptr;
    FBuilder::FPalette Palette;
    FBuilder B; B.Palette=&Palette;
    int32 Paved=0;
    for(TActorIterator<AActor> It(World);It;++It)
    {
        auto* Mesh=Cast<UProceduralMeshComponent>(It->GetRootComponent());
        if(!Mesh || !Mesh->GetProcMeshSection(2)) continue;
        const V Cell=Mesh->GetComponentLocation();
        if(Cell.Equals(V(0,-12600,0),.01)) { B.Host=*It; StoneMat=Mesh->GetMaterial(2); }
        Paved+=Pave(Mesh,Wet);
    }
    if(!B.Host || (!StoneMat && FApp::CanEverRender())) { UE_LOG(LogTemp,Warning,TEXT("SL Bern lane requires the central survey cell")); return; }
    B.District();
    B.BellTower();
    B.WestPortals();
    B.ChurchApron();
    B.Zytglogge(); B.Zaehringer(false); B.Kramlauben();
    UMaterialInterface* Master=nullptr;
    if(FApp::CanEverRender())
    {
        Master=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
        if(!Master) Master=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    }
    B.Fronts(World,StoneMat,Master);
    B.Commit(StoneMat,Master,59000.f);
    FBuilder Square; Square.Share(B);
    Square.PlatzWalls(); Square.Plaefe(); Square.PublicSeats(); Square.Mosesbrunnen(); Square.FabSquare();
    Square.Mattentreppe();
    Square.Commit(StoneMat,Master,27600.f);
    FBuilder Towpath; Towpath.Share(B); Towpath.AareWalk(); Towpath.Schwelle(); Towpath.MatteGates(); Towpath.Tychsteg(); Towpath.CommitBands(StoneMat,Master,47800.f,-20000.);
    FBuilder RailHall; RailHall.Share(B); RailHall.bStationFinishes=true;
    RailHall.Station(); RailHall.Concourse(); RailHall.BahnhofFlanks(); RailHall.Neuengasse(); RailHall.NeuengassPassage(); RailHall.Christoffel(); RailHall.Commit(StoneMat,Master,36500.f);
    UMaterialInstanceDynamic* Enamel=nullptr;
    if(FApp::CanEverRender()){
        auto* Finish=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Seekerland/Materials/M_BernTramlack_V4.M_BernTramlack_V4"),nullptr,LOAD_NoWarn|LOAD_Quiet);
        if(SLRegion::Usable(Finish))Enamel=UMaterialInstanceDynamic::Create(Finish,Clock);
    }
    CityTram(Clock,StoneMat,Master,true,Enamel);
    CityTram(Clock,StoneMat,Master,false,Enamel);
    CityTram(Clock,StoneMat,Master,false,Enamel,true);
    CityBus(Clock,StoneMat,Master,Enamel);
    FBuilder Tracks; Tracks.Share(B); Tracks.bStationFinishes=true;
    Tracks.Platforms(); Tracks.ThroughPerrons(); Tracks.EastPerrons(); Tracks.WestPassage49(); Tracks.FinishRails(); Tracks.CommitBands(StoneMat,Master,36500.f,-120500.);
    FBuilder Gates; Gates.Share(B); Gates.ClockGates(); Gates.ZytWest(); Gates.KaefigWest(); Gates.Baerenhof(); Gates.Commit(StoneMat,Master,29000.f);
    {
        FBuilder Apron; Apron.Share(B); Apron.Schuetzenmatte(); Apron.Commit(Paving?Paving:StoneMat,Master);
        FBuilder Rail; Rail.Share(B); Rail.SchuetzenViadukt(); Rail.Commit(StoneMat,Master,44800.f);
        FBuilder Kultur; Kultur.Share(B); Kultur.ReitHall(); Kultur.ReitRanges(); Kultur.Commit(StoneMat,Master,38700.f);
        B.CommitReitInterior(StoneMat,Master);
        FBuilder Hof; Hof.Share(B); Hof.ReitCourt(); Hof.ReitDressing(); Hof.Commit(StoneMat,Master,14800.f);
        FBuilder Sommer; Sommer.Share(B); Sommer.ReitGrove(); Sommer.Commit(StoneMat,Master,28700.f);
    }
    FBuilder North; North.Share(B); North.Waisenhaus(); North.Hollaender(); North.Commit(StoneMat,Master,27200.f);
    FBuilder WestBlock; WestBlock.Share(B); WestBlock.LaupenHauser(); WestBlock.Commit(StoneMat,Master,21300.f);
    FBuilder Passage; Passage.Share(B); Passage.Brueckenband(); Passage.Welle(); Passage.Hirschengraben(); Passage.StationAssets(); Passage.LaupenEcke(); Passage.CommitBands(StoneMat,Master,36500.f,-98200.);
    {
        FBuilder Music; Music.Share(B); Music.KleineSchanze(); Music.Commit(StoneMat,Master,22700.f);
        FBuilder HouseWB; HouseWB.Share(B); HouseWB.Weissenbuehl(); HouseWB.WeissenInsel(); HouseWB.Commit(StoneMat,Master,31000.f);
        FBuilder WB; WB.Share(B); WB.WeissenGleis();
        auto* Ballast=FApp::CanEverRender()?LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/A_Surface_Footstep/Environment_Assets/Materials/M_Ground_Gravel_Inst.M_Ground_Gravel_Inst"),nullptr,LOAD_NoWarn | LOAD_Quiet):nullptr;
        WB.Commit(SLRegion::Usable(Ballast)?Ballast:StoneMat,Master,38500.f);
        { FBuilder Park; Park.Share(B); Park.Eigerpark(Ballast,Master); Park.Commit(StoneMat,Master,15000.f); }
        FBuilder Classrooms; Classrooms.Share(B); Classrooms.UniS(); Classrooms.Commit(StoneMat,Master,26600.f);
        FBuilder Racks; Racks.Share(B); Racks.UniVelos(); Racks.Commit(StoneMat,Master,10200.f);
        FBuilder Campus; Campus.Share(B); Campus.GrosseSchanze(); Campus.Baugrube(); Campus.Hochschule6(); Campus.StadtbachCourt(); Campus.Schanzentreppe(); Campus.Commit(StoneMat,Master,45500.f);
        FBuilder Alps; Alps.Share(B); Alps.HelvetiaMuseen(); Alps.Commit(StoneMat,Master,31200.f);
        // Local builders release their geometry before the next neighbourhood.
        { FBuilder West; West.Share(B); West.Langgasse(); West.Commit(StoneMat,Master,29800.f); }
        { FBuilder Eglise; Eglise.Share(B); Eglise.FranzoesischeKirche(); Eglise.Commit(StoneMat,Master,37500.f); }
        { FBuilder Ost; Ost.Share(B); Ost.Ostblick(); Ost.Commit(StoneMat,Master,18000.f); }
        { FBuilder Bad; Bad.Share(B); Bad.KaWeDe(); Bad.Commit(StoneMat,Master,22500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.WerdtPassage(); Zone.Commit(StoneMat,Master,23200.f); }
        { FBuilder Zone; Zone.Share(B); Zone.EigerNord(); Zone.Commit(StoneMat,Master,29700.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Waldbrunnen(); Zone.Commit(StoneMat,Master,19500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.QuartierPark(); Zone.Commit(StoneMat,Master,17800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Nationalbibliothek(); Zone.Commit(StoneMat,Master,21400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Flora(); Zone.Commit(StoneMat,Master,21400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Weihergasse(); Zone.Commit(StoneMat,Master,21400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.EigerPassage(); Zone.Commit(StoneMat,Master,41000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Sulgenbach(); Zone.Commit(StoneMat,Master,24400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.PeleMele(); Zone.Commit(StoneMat,Master,22100.f); }
        { FBuilder Zone; Zone.Share(B); Zone.DampfNord(); Zone.Commit(StoneMat,Master,23300.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Buchhandlung(); Zone.Commit(StoneMat,Master,17700.f); }
        { FBuilder Zone; Zone.Share(B); Zone.InselExit(); Zone.Commit(StoneMat,Master,19000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.TramMuseum(); Zone.Commit(StoneMat,Master,21200.f); }
        { FBuilder Zone; Zone.Share(B); Zone.MatteGasse(); Zone.Commit(StoneMat,Master,17800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Aarbergerhof(); Zone.Commit(StoneMat,Master,18500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.SuedOrtskern(); Zone.Commit(StoneMat,Master,18600.f); }
        { FBuilder Zone; Zone.Share(B); Zone.KornhausFoyer(); Zone.Commit(StoneMat,Master,21200.f); }
        { FBuilder Zone; Zone.Share(B); Zone.KinoRex(); Zone.Commit(StoneMat,Master,22700.f); }
        { FBuilder Zone; Zone.Share(B); Zone.GymKirchenfeld(); Zone.Commit(StoneMat,Master,29900.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Brunngasse(); Zone.Commit(StoneMat,Master,20300.f); }
        { FBuilder Zone; Zone.Share(B); Zone.MatteTurnhalle(); Zone.Commit(StoneMat,Master,21100.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Falkenplatz(); Zone.Commit(StoneMat,Master,25400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Spital34(); Zone.Commit(StoneMat,Master,19800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.MatteSchule(); Zone.Commit(StoneMat,Master,30000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.SitemWest(); Zone.Commit(StoneMat,Master,26400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.KraftwerkMatte(); Zone.Commit(StoneMat,Master,24400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Schifflaube(); Zone.Commit(StoneMat,Master,24600.f); }
        { FBuilder Zone; Zone.Share(B); Zone.TychGelaender(); Zone.Commit(StoneMat,Master,26600.f); }
        { FBuilder Zone; Zone.Share(B); Zone.LandoltBlock(); Zone.Commit(StoneMat,Master,24800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Kloesterli(); Zone.Commit(StoneMat,Master,21800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Bundesarchiv(); Zone.Commit(StoneMat,Master,27700.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Zaehringer(); Zone.Commit(StoneMat,Master,19500.f); }
        for(bool Seiler:{true,false})for(bool Detail:{false,true}){
            FBuilder Fountain; Fountain.Share(B); Fountain.Marktbrunnen(Seiler,Detail);
            Fountain.Commit(StoneMat,Master,Detail?3750.f:16500.f);
        }
        { FBuilder Wires; Wires.Share(B); Wires.MarktLeitung(); Wires.Commit(StoneMat,Master,22000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Kaffeehalle(); Zone.Commit(StoneMat,Master,20800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Bellevue(); Zone.Commit(StoneMat,Master,32500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.CafeWander(); Zone.Commit(StoneMat,Master,21600.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Dreifaltigkeit(); Zone.Commit(StoneMat,Master,32500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Laeuferbrunnen(); Zone.Commit(StoneMat,Master,20700.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Generationentor(); Zone.Commit(StoneMat,Master,32000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Kunstmuseum(); Zone.Commit(StoneMat,Master,33500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Bahnhoefli(); Zone.Commit(StoneMat,Master,28500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.WildhainLink(); Zone.Commit(StoneMat,Master,33000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.GrandPalais(); Zone.Commit(StoneMat,Master,21500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.KocherWeiher(); Zone.Commit(StoneMat,Master,19500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.WildhainNord(); Zone.Commit(StoneMat,Master,34000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.HeitereFahne(); Zone.Commit(StoneMat,Master,17500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.KocherLaube(); Zone.Commit(StoneMat,Master,19000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.WabernBLS(); Zone.Commit(StoneMat,Master,35500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.WabernHaus(); Zone.Commit(StoneMat,Master,19500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Weissenstein(); Zone.Commit(StoneMat,Master,18400.f); }
        { FBuilder Zone; Zone.Share(B); Zone.CampingEichholz(); Zone.Commit(StoneMat,Master,23000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Altenbergsteg(); Zone.Commit(StoneMat,Master,39000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.RestaurantKirchenfeld(); Zone.Commit(StoneMat,Master,21500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Gurtenbahn(); Zone.Commit(StoneMat,Master,29000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Sueder(); Zone.Commit(StoneMat,Master,22000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Ryfflihof(); Zone.Commit(StoneMat,Master,22900.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Wildhain(); Zone.Commit(StoneMat,Master,24000.f); }
        { FBuilder::FPalette IcePaint; FBuilder Ice; Ice.Share(B); Ice.Gelateria(IcePaint); Ice.Commit(StoneMat,Master,18600.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Tierparkhaus(); Zone.Commit(StoneMat,Master,21300.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Petrus(); Zone.Commit(StoneMat,Master,39000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.GasSkate(); Zone.Commit(StoneMat,Master,18000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Gaswerk(); Zone.Commit(StoneMat,Master,32800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.VillaStucki(); Zone.Commit(StoneMat,Master,24100.f); }
        { FBuilder Zone; Zone.Share(B); Zone.SchulhausKirchenfeld(); Zone.Commit(StoneMat,Master,31000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Altbau(); Zone.Commit(StoneMat,Master,21800.f); }
        { FBuilder Zone; Zone.Share(B); Zone.Brunnhof(); Zone.Commit(StoneMat,Master,14500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.MonbijouDetail(); Zone.Commit(StoneMat,Master,15500.f); }
        { FBuilder Zone; Zone.Share(B); Zone.NydeggKirche(); Zone.Commit(StoneMat,Master,41000.f); }
        { FBuilder Zone; Zone.Share(B); Zone.ProgrHof(); Zone.Commit(StoneMat,Master,20500.f); }
        FBuilder Art; Art.Share(B); Art.Kunsthalle(); Art.Commit(StoneMat,Master,28600.f);
        FBuilder Platform; Platform.Share(B); Platform.HelvetiaStop(); Platform.Commit(StoneMat,Master,28500.f);
        FBuilder Ticket; Ticket.Share(B); Ticket.NydeggStop(); Ticket.Commit(StoneMat,Master,19500.f);
        FBuilder Church; Church.Share(B); Church.Wabern(); Church.Commit(StoneMat,Master,44500.f);
        FBuilder Museum; Museum.Share(B); Museum.HistorischesMuseum(); Museum.MfK(); Museum.NaturBern(); Museum.Commit(StoneMat,Master,47000.f);
    }
    FBuilder Dmb; Dmb.Share(B); Dmb.Marzilibahn(); Dmb.Commit(StoneMat,Master,41000.f);
    FBuilder Palace; Palace.Share(B); Palace.Parliament(); Palace.Bundesplatz(); Palace.Bundesbanken(); Palace.Baerenplatz(); Palace.Commit(StoneMat,Master,41400.f);
    {
        FBuilder Works; Works.Share(B); Works.Dampfzentrale(); Works.Sandrain(); Works.Commit(StoneMat,Master,24100.f);
        { FBuilder Age; Age.Share(B); Age.WallAge(); }
        FBuilder Pool; Pool.Share(B); Pool.Marzilibad(); Pool.Commit(StoneMat,Master,29800.f);
        FBuilder Rotary; Rotary.Share(B); Rotary.MarziliRing(); Rotary.Commit(StoneMat,Master,17800.f);
        for(int J=0;J+6<int(UE_ARRAY_COUNT(FBuilder::MonbiWire));J+=6){
            FBuilder Wire; Wire.Share(B); Wire.MonbijouLine(J,J+6); Wire.Commit(StoneMat,Master,22000.f);
        }
        for(bool South:{false,true}){
            FBuilder Stop; Stop.Share(B); Stop.MonbijouStop(South); Stop.Commit(StoneMat,Master,16500.f);
            FBuilder Beds; Beds.Share(B); Beds.MonbijouTrees(South); Beds.Commit(StoneMat,Master,5400.f,true);
        }
        for(bool Fine:{false,true}){
            FBuilder East; East.Share(B); East.WanderOst(Fine);
            East.Commit(StoneMat,Master,Fine?5700.f:22500.f,Fine);
        }
        FBuilder Eiger; Eiger.Share(B); Eiger.Eigerplatz(); Eiger.HotelEiger(); Eiger.EigerTurm(); Eiger.DepotEiger(); Eiger.IbisCity(); Eiger.Commit(StoneMat,Master,30500.f);
        FBuilder Casino; Casino.Share(B); Casino.CasinoBern(); Casino.Commit(StoneMat,Master,34600.f);
        FBuilder MuseumRow; MuseumRow.Share(B); MuseumRow.Kramlauben(4); MuseumRow.Zaehringer(false,false,1); MuseumRow.Commit(StoneMat,Master,22600.f);
        FBuilder Kram; Kram.Share(B); Kram.Kramlauben(2); Kram.Zaehringer(false,false,2); Kram.Commit(StoneMat,Master,24700.f);
        FBuilder Kreuz; Kreuz.Share(B); Kreuz.Kramlauben(3); Kreuz.KreuzgasseWest(); Kreuz.KreuzgasseSeile(); Kreuz.Commit(StoneMat,Master,21600.f);
        FBuilder Justice; Justice.Share(B); Justice.Kramlauben(1); Justice.Zaehringer(false,true); Justice.Erlacherhof(); Justice.Commit(StoneMat,Master,22500.f);
        FBuilder Mill; Mill.Share(B); Mill.Muehle(); Mill.MuehlenplatzPatina(); Mill.Woeschhuesi(); Mill.Commit(StoneMat,Master,17200.f);
        FBuilder Korn; Korn.Share(B); Korn.Kornhaus(); Korn.Stadttheater(); Korn.Mosesbrunnen(true); Korn.Commit(StoneMat,Master,38000.f);
        FBuilder Civic; Civic.Share(B); Civic.Rathaus(); Civic.Commit(StoneMat,Master,39000.f);
        FBuilder Venner; Venner.Share(B); Venner.Zaehringer(true); Venner.Commit(StoneMat,Master,14500.f);
        FBuilder HaslerStop; HaslerStop.Share(B); HaslerStop.Hasler(); HaslerStop.HaslerMarkt(); HaslerStop.Commit(StoneMat,Master,37500.f);
        FBuilder Lab; Lab.Share(B); Lab.SitemInsel(); Lab.Commit(StoneMat,Master,33000.f);
        FBuilder Thun; Thun.Share(B); Thun.Thunplatz(); Thun.Pavillon52(); Thun.Commit(StoneMat,Master,31000.f);
        FBuilder Rose; Rose.Share(B); Rose.Rosengarten(); Rose.Commit(StoneMat,Master,27800.f);
        FBuilder Zoo; Zoo.Share(B); Zoo.Tierpark(); Zoo.Commit(StoneMat,Master,21200.f);
        FBuilder Low; Low.Share(B); Low.ValleyBridge(false); Low.Commit(StoneMat,Master,30700.f);
        FBuilder Viaduct; Viaduct.Share(B); Viaduct.ValleyBridge(true); Viaduct.Commit(StoneMat,Master,41000.f);
        FBuilder Tower; Tower.Share(B); Tower.WKS(); Tower.Commit(StoneMat,Master,36600.f);
        FBuilder West; West.Share(B); West.Kocherpark(); West.GleisKnoten(); West.Commit(StoneMat,Master,33000.f);
        FBuilder Schoenau; Schoenau.Share(B); Schoenau.Schoenausteg(); Schoenau.SchoenauBrunnen(); Schoenau.PumpwerkGarten(); Schoenau.Commit(StoneMat,Master,44000.f);
        FBuilder Grove; Grove.Share(B); Grove.Eichholz(); Grove.KiesuferRast(); Grove.Commit(StoneMat,Master,21000.f);
        FBuilder Park; Park.Share(B); Park.Baerenpark(); Park.BearSteps(BearLift(Clock,StoneMat,Master)); Park.AltesDepot(); Park.Commit(StoneMat,Master,42500.f);
        {FBuilder Q;Q.Share(B);Q.SchweizerhofLounge();Q.Commit(StoneMat,Master,33500.f);}
        {FBuilder Q;Q.Share(B);Q.Landolt24();Q.Commit(StoneMat,Master,18500.f);}
        {FBuilder Q;Q.Share(B);Q.SulgenauFront();Q.Commit(StoneMat,Master,21000.f);}
        {FBuilder Q;Q.Share(B);Q.BaerenDetails();Q.Commit(StoneMat,Master,42500.f);}
        FBuilder Post; Post.Share(B); Post.BollwerkSteg(); Post.Aarbergertor(); Post.Commit(StoneMat,Master,24800.f);
        FBuilder Korntal; Korntal.Share(B); Korntal.Kornbruecke(); Korntal.Commit(StoneMat,Master,42500.f);
        FBuilder Steel; Steel.Share(B); Steel.Kirchenfeld(); Steel.Commit(StoneMat,Master,41400.f);
    }
    {
        FBuilder N,R; N.Share(B); R.Share(B); N.Nydegghof(); N.Nydegg(R);
        N.Commit(StoneMat,Master,41400.f); R.Commit(Wet?static_cast<UMaterialInterface*>(Wet):StoneMat,Master,41400.f);
    }
    {
        FBuilder T,R; T.Share(B); R.Share(B); T.Untertor(R); T.Felsenburg(); T.Altenberg();
        T.Commit(StoneMat,Master,41400.f); R.Commit(Wet?static_cast<UMaterialInterface*>(Wet):StoneMat,Master,41400.f);
    }
    if(FApp::CanEverRender())
    {
        FBuilder Water; Water.Share(B); Water.River(); Water.CommitRiver(StoneMat,Master);
    }
    // Surveyed boarding pads need no active landscape tile during startup.
    if(FApp::CanEverRender() && World->GetNetMode()==NM_Standalone){
        int PaintedStops=0;
        for(const auto& Service:TramLines(World).Run){
            if(!Service || !Service->Path || !Service->Car.IsValid())continue;
            for(int Stop=0;Stop<Service->Platforms.Num();++Stop){
                const auto& Frame=Service->Platforms[Stop];
                const V Right=Frame.Along*Service->Side(),Away=Frame.Out;
                if(Service->Train){
                    // The two ends of the island have different deck levels.
                    // Register the mark to the boarding door, clear of the ribs.
                    V Centre=Frame.Pad;
                    Centre.Z=(Stop?SLRegion::PerronCuts[2].Elevation+3.5:4090.)+1.2;
                    FBuilder Guide;Guide.Share(B);
                    const V L=Right*111.,D=Away*20.;
                    Guide.Face(SbbBlue,Centre-L-D,Centre+L-D,Centre+L+D,Centre-L+D,V::UpVector);
                    if(auto* Label=Guide.Letter(TEXT("Zug 5"),Centre+V(0,0,.7),25.,FColor::White)){
                        Label->SetRelativeRotation(FRotationMatrix::MakeFromXZ(V::UpVector,-Away).Rotator());
                        Label->SetCastShadow(false);Label->SetCullDistance(2500.f);
                    }
                    Guide.Commit(StoneMat,Master,4700.f,true);++PaintedStops;
                    continue;
                }
                const V Door=Frame.Base+Frame.Along*63.5;
                const double Edge=Service->South && Stop==4?210.:250.;
                // Local rail-relative heights in cm, including the raised
                // Hirschengraben deck. Rows cover 3, 9 and 19 in service order.
                static constexpr double Rise[9][10]={
                    {14.3,14.7,14.6,15.1,15.0,15.4,15.3,15.7,15.6,15.7},
                    {31.2,30.7,30.0,29.5,28.8,28.3,27.5,27.0,26.3,25.7},
                    {4.2,4.4,2.7,2.8,1.1,1.2,-.5,-.4,-2.1,-2.0},
                    {4.5,7.8,2.8,6.1,1.1,4.4,.2,2.7,-.6,1.1},
                    {4.5,6.9,4.4,6.9,4.4,6.9,4.4,6.9,4.4,6.9},
                    {18.5,18.6,18.3,18.2,17.9,17.8,17.5,17.4,17.0,17.0},
                    {5.6,7.2,6.0,8.3,6.4,8.9,7.0,9.5,7.6,10.1},
                    {4.7,4.2,2.8,2.3,.8,.4,-1.1,-1.5,-3.0,-3.4},
                    {-.6,-.6,-.4,-.4,-.2,-.2,0.,.1,.2,.3}
                };
                const int Row=(Service->Bus?7:Service->South?0:5)+Stop;
                if(Row>=9)continue;
                V Grid[5][2];
                for(int I=0;I<5;++I)for(int J=0;J<2;++J)
                    Grid[I][J]=Door+Right*((I-2)*42.)+Away*(Edge+J*54.)+V(0,0,Rise[Row][2*I+J]+(Row==1?1.45:3.35));
                FBuilder Guide;Guide.Share(B);
                const int Ink=Service->Bus?RailBlue:Service->South?Myrtle:Oxblood;
                for(int I=1;I<=2;++I)
                    Guide.Face(Ink,Grid[I][0],Grid[I+1][0],Grid[I+1][1],Grid[I][1],V::UpVector);
                for(int I:{0,3}){
                    auto Mark=[&](double U,double T){
                        return FMath::Lerp(FMath::Lerp(Grid[I][0],Grid[I+1][0],U),FMath::Lerp(Grid[I][1],Grid[I+1][1],U),T);
                    };
                    for(double T:{.04,.53})for(double U:{.04,.96})
                        Guide.Face(TrafficYellow,Mark(U,T+.22),Mark(.5,T),Mark(.5,T+.18),Mark(U,T+.40),V::UpVector);
                }
                const V Centre=(Grid[2][0]+Grid[2][1])*.5;
                const V N=V::CrossProduct(Grid[3][0]-Grid[1][0],Grid[2][1]-Grid[2][0]).GetSafeNormal();
                if(auto* Label=Guide.Letter(*FString::FromInt(Service->Number()),Centre+V(0,0,1.25),38.,FColor::White)){
                    Label->SetRelativeRotation(FRotationMatrix::MakeFromXZ(N,-Away).Rotator());
                    Label->SetCastShadow(false);Label->SetCullDistance(2850.f);
                }
                Guide.Commit(StoneMat,Master,4700.f,true);++PaintedStops;
            }
        }
        UE_LOG(LogTemp,Display,TEXT("SL_BOARDING_GUIDES platforms=%d"),PaintedStops);
    }
    for(const V& Q : {V(2500,-10000,3389),V(3200,-8400,3365),V(3400,-8000,3379)})
    {
        FHitResult Floor;
        const bool Found=World->LineTraceSingleByChannel(Floor,Q+V(0,0,75),Q-V(0,0,75),ECC_Visibility);
        UE_LOG(LogTemp,Display,TEXT("SL_BERN_WALK x=%.0f hit=%d z=%.1f"),Q.X,int32(Found),Floor.ImpactPoint.Z);
    }
#if !UE_BUILD_SHIPPING
    TInlineComponentArray<UTextRenderComponent*> Signs(B.Host);
    TInlineComponentArray<UBoxComponent*> Boxes(B.Host);
    TInlineComponentArray<UPointLightComponent*> Lights(B.Host);
    TInlineComponentArray<UProceduralMeshComponent*> Layers(B.Host);
    TInlineComponentArray<UDecalComponent*> Decals(B.Host);
    UE_LOG(LogTemp,Display,TEXT("SL_BERN_HOST text=%d boxes=%d lights=%d layers=%d decals=%d"),Signs.Num(),Boxes.Num(),Lights.Num(),Layers.Num(),Decals.Num());
#endif
    UE_LOG(LogTemp,Display,TEXT("SL_BERN_PAVING triangles=%d"),Paved);
    for(TActorIterator<ADirectionalLight> It(World);It;++It)
    {
        auto* L=Cast<UDirectionalLightComponent>(It->GetLightComponent());
        if(L && L->IsUsedAsAtmosphereSunLight() && L->GetMobility()==EComponentMobility::Movable)
        {
            It->SetActorRotation(FRotator(-24.,-47.,0.));
            L->SetLightSourceAngle(.92f);
            L->SetIndirectLightingIntensity(.94f);
            L->SetDynamicShadowDistanceMovableLight(9800.f);
            L->SetDynamicShadowCascades(2);
            L->SetShadowBias(.39f);
            L->SetShadowSlopeBias(.59f);
            L->ContactShadowLengthInWS=true;
            L->ContactShadowLength=12.f;
            L->ContactShadowCastingIntensity=.70f;
            L->ContactShadowNonCastingIntensity=.21f;
            L->MarkRenderStateDirty();
            break;
        }
    }
    if(((Wet && Paved) || Enamel || Palette.PoolFinish.IsValid()) && World->GetNetMode()!=NM_DedicatedServer)
    {
        TWeakObjectPtr<UMaterialInstanceDynamic> Weak=Wet;
        auto Refresh=[Clock,Weak,Body=TWeakObjectPtr<UMaterialInstanceDynamic>(Enamel),Bedroom=Palette.Bedroom,Living=Palette.LivingRoom,Yard=Palette.SchuetzenmatteWet,Pool=Palette.PoolFinish]()
        {
            const double Time=FMath::Max(0.,double(Clock->GetServerWorldTimeSeconds()));
            const float Phase=static_cast<float>(FMath::Fmod(Time+232.,420.));
            const bool Dusk=Clock->ActorHasTag(TEXT("SL_Dusk"));
            if(auto* M=Bedroom.Get()) M->SetScalarParameterValue(TEXT("Wetness"),Dusk?18.f:0.f);
            if(auto* M=Living.Get()) M->SetScalarParameterValue(TEXT("Wetness"),Dusk?46.f:0.f);
            if(auto* M=Body.Get()) M->SetScalarParameterValue(TEXT("Wetness"),SLWeather::AtPhase(Phase).Roof);
            if(auto* M=Pool.Get()) M->SetScalarParameterValue(TEXT("Wetness"),SLWeather::AtPhase(Phase).Roof);
            if(auto* M=Yard.Get()) M->SetScalarParameterValue(TEXT("Wetness"),SLWeather::AtPhase(Phase).Soil);
            if(auto* M=Weak.Get()) M->SetScalarParameterValue(TEXT("Wetness"),SLWeather::AtPhase(Phase).Soil);
        };
        Refresh();
        FTimerHandle Handle;
        World->GetTimerManager().SetTimer(Handle,FTimerDelegate::CreateWeakLambda(Clock,Refresh),.5f,true);
    }
}
}
