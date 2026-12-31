// LV95 coordinates relative to (2601001,1199499), metres converted to cm.
// Only the wall lines, passage and eaves are surveyed. Shop displays and joinery are
// interpretive. The upper inserts share the old town's existing render groups.
#if defined(SL_QUARTIER_TRIM)
            // Replace automatic trim only on these six bottom edges, including
            // the lintel over the existing west passage. Preserve the returns.
            if(Site.X>=-78136. && Site.X<=-25325. && Site.Y>=-17580. && Site.Y<=-14710.){
                static const FVector FacadeMidpoints[]={
                    {-78134.5,-15576,3882},{-77676.5,-15684.5,4410},{-77326,-15767,3882},
                    {-52941,-17578.5,3862},{-53146.5,-15818.5,3887},{-25327,-14712,3678}
                };
                bool HasLocalWindows=false;
                for(const auto& Edge:FacadeMidpoints)
                    if(FVector::DistSquared(Site,Edge)<1.){HasLocalWindows=true;break;}
                if(HasLocalWindows)continue;
            }
#else
    enum class EGasse : uint8 { SpitalWest, MarktNord, MarktSued, KramWest };

    // At most four transforms and one stream request per course. The permanent
    // glazing and mullions cover both the far view and absent packages.
    void AltstadtCourse(const TCHAR* Asset,TArray<FTransform> Spots,double ExpectedWidth,float Cull)
    {
        if(Spots.IsEmpty() || !SLFab::Exists(Asset))return;
        const FSoftObjectPath Path(Asset);
        const TWeakObjectPtr<AActor> Owner(Host);
        auto Attach=[Owner,Path,Spots=MoveTemp(Spots),ExpectedWidth,Cull](){
            auto* A=Owner.Get();
            auto* Model=Cast<UStaticMesh>(Path.ResolveObject());
            if(!A || !A->GetRootComponent() || !Model || !Model->GetRenderData())return;
            const FBox Bounds=Model->GetBoundingBox();
            const V Extent=Bounds.GetSize();
            if(!Bounds.IsValid || FMath::Abs(Extent.X-ExpectedWidth)>.5)return;
            const bool Planter=ExpectedWidth<100.;
            if(Planter?(Extent.Z>28. || Extent.Y>32.):(Extent.Z>319. || Extent.Y>41.))return;
            // Local +Y is street-facing. Keep the modelling plane at Y=0,
            // not the centre of the projecting sill or the planter hooks.
            const V Pivot(Bounds.GetCenter().X,0.,Bounds.Min.Z);
            bool Instanced=Spots.Num()>1 && !Model->GetStaticMaterials().IsEmpty();
            for(const auto& Slot:Model->GetStaticMaterials()){
                if(!Slot.MaterialInterface || !Slot.MaterialInterface->GetUsageByFlag(MATUSAGE_InstancedStaticMeshes)){
                    Instanced=false;break;
                }
            }
            auto Setup=[A,Model,Cull,Planter](UStaticMeshComponent* Part){
                A->AddInstanceComponent(Part);
                Part->SetupAttachment(A->GetRootComponent());
                Part->SetMobility(EComponentMobility::Static);
                Part->SetStaticMesh(Model);
                // The small brackets on this box ship with the engine grid.
                // Reuse its own cast-iron finish on this component only.
                if(Planter && Model->GetStaticMaterials().Num()>=3 && Model->GetMaterial(0) &&
                   Model->GetMaterial(0)->GetFName()==FName(TEXT("WorldGridMaterial")) && Model->GetMaterial(2))
                    Part->SetMaterial(0,Model->GetMaterial(2));
                Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                Part->SetCanEverAffectNavigation(false);
                Part->SetGenerateOverlapEvents(false);
                Part->SetCullDistance(Cull);
                Part->SetCastShadow(false);
            };
            auto* Group=Instanced?NewObject<UInstancedStaticMeshComponent>(A):nullptr;
            if(Group){Setup(Group);Group->SetCullDistances(int32(.86f*Cull),int32(Cull));}
            for(auto Point:Spots){
                Point.AddToTranslation(-A->GetActorLocation()-Point.TransformVector(Pivot));
                if(Group)Group->AddInstance(Point);
                else{
                    auto* Part=NewObject<UStaticMeshComponent>(A);
                    Setup(Part);
                    Part->SetRelativeTransform(Point);
                    Part->RegisterComponent();
                }
            }
            if(Group)Group->RegisterComponent();
#if !UE_BUILD_SHIPPING
            if(FParse::Param(FCommandLine::Get(),TEXT("SLFabPhotos")))
                UE_LOG(LogTemp,Verbose,TEXT("SL_FAB_PROP %s count=%d instanced=%d"),*Model->GetName(),Spots.Num(),int(Instanced));
#endif
        };
        if(Path.ResolveObject())Attach();
        else if(UAssetManager::IsInitialized())
            UAssetManager::GetStreamableManager().RequestAsyncLoad(Path, FStreamableDelegate::CreateWeakLambda(Host,MoveTemp(Attach)));
    }

    // Shallow arched display windows, on solid walls only. No part extends
    // more than 12 cm from the facade below the lintel.
    void AltstadtShop(EGasse Place,double L,double R,double Z,int Index)
    {
        const double X=(L+R)*.5,W=(R-L)*.5-12.,Spring=Z+201.,Rise=FMath::Min(49.,W*.45);
        const int Trim=Place==EGasse::MarktNord?Myrtle:Place==EGasse::KramWest?Oxblood:WalnutSeat;
        Box(GraniteBase,L,R,-2,8,Z-80.,Z+41.);
        Box(DeepGlass,X-W,X+W,1,3,Z+41.,Spring);
        // Deep reveal between the recessed display and outer glazing.
        // Use three open returns in the existing bronze batch, no extra collision.
        const V Bed(0,0,Z+41.25),Head(0,0,Spring);
        for(double Sign:{-1.,1.}){
            const V Rear(X+Sign*W,3,0),Lip(X+Sign*(W-.75),9.8,0);
            Face(Bronze,Rear+Bed,Lip+Bed,Lip+Head,Rear+Head,-Sign*V::ForwardVector);
        }
        Face(Bronze,V(X-W,3,0)+Bed,V(X+W,3,0)+Bed,V(X+W,9.8,0)+Bed,V(X-W,9.8,0)+Bed,V::UpVector);
        for(double U:{L+6.,R-6.})Box(Trim,U-6,U+6,1,10,Z+40.,Spring);
        auto ShopArc=[&](int I,double Rim){
            const double T=UE_DOUBLE_PI*I/12.;
            return V(X+(W+Rim)*FMath::Cos(T),8,Spring+(Rise+Rim)*FMath::Sin(T));
        };
        for(int J=0;J<12;++J){
            const V A=ShopArc(J,0),B=ShopArc(J+1,0);
            Face(DeepGlass,A,B,V(B.X,8,Spring-.5),V(A.X,8,Spring-.5),V::RightVector);
            Face(J==5||J==6?PaleStone:Trim,A,B,ShopArc(J+1,12),ShopArc(J,12),V::RightVector);
        }
        Box(PolishedSill,L,R,1,12,Z+37.,Z+42.);
        Box(Trim,X-W,X+W,4,11,Spring-4.,Spring+2.);
        Box(Brass,X-W,X+W,11.,11.8,Spring-3.,Spring-1.);
        if(Place==EGasse::KramWest){
            // Clock faces, hands and a brass pendulum behind the glass.
            const V Dial(X,5,Z+140.);
            Rod(Brass,Dial,Dial+V(0,1,0),42.,24);
            Rod(Linen,Dial+V(0,1,0),Dial+V(0,2,0),37.,24);
            for(int N=0;N<12;++N){
                const double T=UE_DOUBLE_TWO_PI*N/12.;
                const V Radius(FMath::Cos(T),0,FMath::Sin(T));
                const V Across(-Radius.Z,0,Radius.X);
                const V Outer=Dial+V(0,2.25,0)+Radius*35.;
                const V Inner=Outer-Radius*(N%3?3.:7.);
                Face(Forged,Inner-Across,Outer-Across,Outer+Across,Inner+Across,V::RightVector);
            }
            Rod(Forged,Dial+V(0,2.8,0),Dial+V(15,2.8,25),1.3,5);
            Rod(Forged,Dial+V(0,2.8,0),Dial+V(-19,2.8,Index?3.:13.),1.5,5);
            Box(Brass,X-1,X+1,5,7,Z+67.,Z+99.);
            Rod(Brass,V(X,5,Z+66.),V(X,8,Z+66.),12.,10);
        }else if(Place==EGasse::MarktNord){
            // Two staggered rows of cloth-bound books.
            for(int J=0;J<2;++J){
                const double Shelf=Z+64.+59.*J;
                Box(WornWood,X-W+4,X+W-4,4,9,Shelf-5.,Shelf);
                for(int K=0;K<9;++K){
                    const int Code=(K+Index+J*3)%5;
                    const double U=X+(K-4)*18.;
                    const int Cover=Code==0?Linen:Code==1?Honey:Code==2?Oxblood:Code==3?Myrtle:Bronze;
                    Face(Cover,V(U-7,6,Shelf),V(U+7,6,Shelf),V(U+7,6,Shelf+30+Code*4),
                         V(U-7,6,Shelf+30+Code*4),V::RightVector);
                }
            }
        }else if(Place==EGasse::SpitalWest){
            // Textile bolts on a brass rail. Paired folds catch the light,
            // while the scalloped valance remains above the arch spring.
            const int Fabric[]={Myrtle,Linen,Oxblood,SageMetal,Honey};
            Rod(Brass,V(X-W,6,Z+178),V(X+W,6,Z+178),1.7,6);
            for(int N=0;N<5;++N){
                const double U=X+(N-2)*33.,Low=Z+57.+((N+Index*2)%3)*11.;
                const int Shade=Fabric[(N+Index)%5];
                for(double S:{-1.,1.}){
                    Face(Shade,V(U,9,Low),V(U+14*S,4,Low+5),V(U+12*S,4,Z+178),V(U,9,Z+178),V::RightVector);
                    Face(Linen,V(U,9.4,Low+8),V(U+14*S,4.4,Low+13),V(U+14*S,4.4,Low+16),V(U,9.4,Low+11),V::RightVector);
                }
            }
            const int Stripes=Index==2?13:7;
            for(int N=0;N<Stripes;++N){
                const double A=FMath::Lerp(L,R,double(N)/Stripes),B=FMath::Lerp(L,R,double(N+1)/Stripes);
                const int Cloth=N%2?Linen:Myrtle;
                const V Rear(A,2,Z+274),Toe(A,69,Z+263),Width(B-A,0,0);
                Face(Cloth,Rear,Rear+Width,Toe+Width,Toe,V::UpVector);
                Face(Cloth,Rear-V::UpVector,Rear+Width-V::UpVector,Toe+Width-V::UpVector,Toe-V::UpVector,-V::UpVector);
                auto Hem=[&](int I){
                    return Toe+Width*(I/4.)-V(0,0,8.+6.*FMath::Sin(I*UE_DOUBLE_PI/4.));
                };
                for(int K=0;K<4;++K)
                    Face(Cloth,Toe+Width*(K/4.),Toe+Width*((K+1)/4.),Hem(K+1),Hem(K),V::RightVector);
            }
        }else{
            for(double D:{-1.,1.}){
                const double U=X+D*W*.46;
                Box(Brass,U-43,U+43,3.2,5,Z+61,Z+175);
                Box(Linen,U-40,U+40,5,6,Z+64,Z+172);
                WerdtPrint(U,6.,Z+66.,74.,103.,Index*2+int(D>0.));
            }
        }
        for(double D:{-1.,1.})Box(Trim,X+W*.72*D-2,X+W*.72*D+2,8,12,Z+42,Spring);
        Face(ClearPane,V(X-W,10,Z+42),V(X+W,10,Z+42),V(X+W,10,Spring-4),V(X-W,10,Spring-4),V::RightVector);
    }

    void AltstadtFrontage(EGasse Place)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        // Endpoints follow the wall winding, so +Y faces the street on both
        // sides of Marktgasse. The last number selects one window box.
        struct FStreetWall {
            V A,B;
            double GradeZ,First,Step,Coping;
            int Bays;
            double Scale;
            int Flowers;
        };
        const FStreetWall Sites[]={
            {V(-78304,-15536,0),V(-77101,-15820,0),4184.,4519.,390.,5708.,4,.88,2},
            {V(-53462,-17711,0),V(-52420,-17446,0),4184.,4538.,379.,5738.,3,1.,1},
            {V(-52849,-15756,0),V(-53444,-15881,0),4180.,4525.,381.,5728.,2,.85,0},
            {V(-24966,-14709,0),V(-25688,-14715,0),3996.,4344.,351.,5448.,2,.94,1}
        };
        const auto& Wall=Sites[int(Place)];
        // Restore the current Kramlauben parcel before placing its own blinds.
        const V OldOrigin=Origin,OldAlong=Along,OldOut=Out;
        const double OldSpan=Span;
        Frame(Wall.A,Wall.B);
        const double L=5.,R=Span-5.,Pitch=(R-L)/Wall.Bays;
        const double Z=Wall.GradeZ;
        const bool West=Place==EGasse::SpitalWest,Market=Place==EGasse::MarktNord;
        const int Plaster=Market?WarmAshlar:Place==EGasse::MarktSued?WornPlaster:PaintedPlaster;
        const int FramePaint=West?Myrtle:Market?Bronze:Place==EGasse::KramWest?Oxblood:SageMetal;
        if(West){
            // The second passage is independent of the Werdt portal. The
            // surveyed opening spans U=515.91..773.75 up to Z=4410.
            AltstadtShop(Place,15.,249.,Z,0);
            AltstadtShop(Place,256.,495.,Z,1);
            AltstadtShop(Place,795.,R-8.,Z,2);
            Box(PaleStone,501,514,-1,12,Z-30.,4410.);
            Box(PaleStone,776,789,-1,12,Z-30.,4410.);
            Box(PaleStone,501,789,-1,14,4411.,4424.);
        }else for(int J=0;J<Wall.Bays;++J){
            AltstadtShop(Place,L+J*Pitch+7.,L+(J+1)*Pitch-7.,Z,J);
        }

        // Sills, projecting caps and recessed backing stay visible after the
        // four imported LODs. Only the two lower courses use streamed panels.
        Box(Plaster,L,R,-2,2.5,Wall.First-59.,Wall.Coping);
        const FRotator Facing(0,Along.Rotation().Yaw,0);
        const double K=Wall.Scale;
        for(int Level=0;Level<2;++Level){
            const double Low=Wall.First+Wall.Step*Level;
            const bool Iron=(Place==EGasse::MarktSued || Market)?Level==1:Level==0;
            const bool Ashlar=Market || (Place==EGasse::KramWest && Level==1);
            const double High=Low+(Iron?307.89:318.04)*K;
            const TCHAR* Path=Ashlar?
                (Iron?TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_A.SM_WindowKit_Window_3m_A"):
                      TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_B.SM_WindowKit_Window_3m_B")):
                (Iron?TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_D.SM_WindowKit_Window_3m_D"):
                      TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_E.SM_WindowKit_Window_3m_E"));
            Box(PaleStone,L,R,2,42,Low-(Level?26.:59.),Low-.5);
            Box(HonedLimestone,L,R,2,38,High-.2,Low+Wall.Step-26.);
            Box(PolishedSill,L,R,41,49,Low-7.,Low);
            Rod(Zinc,V(L,48,Low-6.),V(R,48,Low-6.),1.9,6);
            const double Reveal=(Pitch-300.*K)*.5;
            for(int J=0;J<=Wall.Bays;++J){
                const double U=L+Pitch*J;
                Box(Plaster,FMath::Max(L,U-Reveal-.5),FMath::Min(R,U+Reveal+.5),2,42,Low,High);
                Box(PaleStone,FMath::Max(L,U-8.),FMath::Min(R,U+8.),39,45,Low+4.,High-4.);
            }
            TArray<FTransform> Panels;
            Panels.Reserve(Wall.Bays);
            for(int J=0;J<Wall.Bays;++J){
                const double X=L+Pitch*(J+.5);
                Panels.Emplace(Facing,At(V(X,31.,Low)),V(K));
                // A six-quad casement sits behind even kit A's deepest pane.
                auto Pane=[&](int Id,double A,double B,double Y,double C,double D){
                    Face(Id,V(X+A*K,Y,Low+C*K),V(X+B*K,Y,Low+C*K),
                         V(X+B*K,Y,Low+D*K),V(X+A*K,Y,Low+D*K),V::RightVector);
                };
                Pane(PaleStone,-60,60,3.,22,244);
                Pane((J+Level)%4?DeepGlass:Glass,-52,52,4.,31,235);
                Pane(FramePaint,-2,2,5.,31,235);
                Pane(FramePaint,-52,52,5.2,183,187);
                Pane(FramePaint,-57,57,5.5,28,32);
                Pane(PaleStone,-65,65,6.,19,26);
                if(Level==0 && J==Wall.Flowers){
                    // The tray and flower heads also read at distance and
                    // support the display when the optional terracotta is absent.
                    const double H=Low+8.,Mount=31.+10.*K;
                    Box(SageMetal,X-24.,X+24.,Mount-7.,Mount+16.,H+6.,H+20.);
                    TArray<FTransform> Pot;
                    Pot.Emplace(Facing,At(V(X,Mount,H)),V(1.));
                    AltstadtCourse(TEXT("/Game/ParisianStreet/Meshes/SM_PlanterKit_Box_A.SM_PlanterKit_Box_A"),
                                   MoveTemp(Pot),60.52,4200.f);
                    for(int Q=-2;Q<=2;++Q){
                        const V Stem(X+10.*Q,Mount+12.,H+18.);
                        const V Tip=Stem+V(1.5*Q,3.*(Q%2),20.+(Q*Q+J*5)%9);
                        Rod(Myrtle,Stem,Tip,2.3,5);
                        Rod(Myrtle,Tip-V(0,4,5),Tip+V(0,3,-3),8.,14);
                        Rod(Q%2?Linen:Vermilion,Tip,Tip+V(0,5,1),5.,14);
                    }
                }
            }
            AltstadtCourse(Path,MoveTemp(Panels),300.,8700.f);
        }
        // The attic steps back. Vary the closed leaves without adding a
        // second set of shutters or any wall-mounted lights to the kit bays.
        const double Attic=Wall.First+2.*Wall.Step;
        Box(CutStone,L,R,1,44,Attic-26.,Attic);
        for(int J=0;J<Wall.Bays;++J){
            const double X=L+Pitch*(J+.5);
            QuartierWindow(X,4.,Attic+43.,124.,182.,2,J+int(Place)*3,true);
            for(double S:{-1.,1.}){
                const double U=X+S*99.;
                Box(FramePaint,U-22.,U+22.,4.,11.,Attic+43.,Attic+225.);
                for(double Y:{Attic+69.,Attic+202.})
                    Box(Forged,U-22.,U+22.,11.,13.,Y,Y+3.);
            }
        }
        Box(PaleStone,L,R,1,24,Wall.Coping-50.,Wall.Coping-22.);
        Box(HonedLimestone,L,R,1,45,Wall.Coping-22.,Wall.Coping);
        Rod(CopperShade,V(L,44,Wall.Coping),V(R,44,Wall.Coping),5.,8);
        Origin=OldOrigin;Along=OldAlong;Out=OldOut;Span=OldSpan;
    }
#endif
