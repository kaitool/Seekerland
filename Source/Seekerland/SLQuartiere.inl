// Bern survey, cm relative to LV95 2601001 / 1199499, heights relative to LN02 500.
// Included at three sites so the base mesh, automatic trim and custom geometry agree.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X> -70300. && Site.X< -67600. && Site.Y>68450. && Site.Y<69000. &&
               (FVector::DistSquared2D(Site,FVector(-69952.5,68718,0))<4. ||
                FVector::DistSquared2D(Site,FVector(-70284,68971,0))<4. ||
                FVector::DistSquared2D(Site,FVector(-69657,68462,0))<4. ||
                FVector::DistSquared2D(Site,FVector(-69176.5,68720,0))<4. ||
                FVector::DistSquared2D(Site,FVector(-67616,68620,0))<4.))continue;
            if((FMath::Abs(Site.X+120152.5)<2. && FMath::Abs(Site.Y-26174.5)<2.) ||
               (FMath::Abs(Site.X+120832.)<2. && FMath::Abs(Site.Y-24563.)<2.) ||
               (FMath::Abs(Site.X+120143.)<2. && FMath::Abs(Site.Y-24954.)<2.))continue;
            if(Site.X>41000. && Site.X<43900. && Site.Y> -26550. && Site.Y< -23300.){
                static const FVector2D NydeggWalls[]={{41283.5,-23702.5},{41103,-24232.5},{41224.5,-24621.5},
                    {41783,-23445},{42851.5,-24104.5},{42827.5,-26163.5},{42127,-25360.5},{42994,-26478},
                    {43215,-25980.5},{43424.5,-26370},{43739.5,-24891},{43757,-25124},{43801,-25782}};
                bool Church=false;
                for(const auto& W:NydeggWalls)if((FVector2D(Site.X,Site.Y)-W).SizeSquared()<4.){Church=true;break;}
                if(Church)continue;
            }
            // Exclude only the inner faces of the three PROGR wings. Keep street-side reveals.
            if(Site.X> -67900. && Site.X< -59900. && Site.Y> -44700. && Site.Y< -37200.){
                const double DX=Site.X+62034.,DY=Site.Y+42246.;
                const double U=DX*.764554235+DY*.644559402,H=-DX*.644559402+DY*.764554235;
                if((U>=-2790. && U<=1818. && H>=-3. && H<=107. && N.Y>.55) ||
                   (H>=634. && H<=3025. && FMath::Abs(U-1958.-.24736*(H-639.))<18. && N.X<-.65) ||
                   (H>=23. && H<=3759. && FMath::Abs(U+3326.-.13478*(H-25.))<10. && N.X>.5))continue;
            }
            // Stop automatic windows only on measured segments with bespoke reveals.
            if(Site.X> -44500. && Site.X< -37000. && Site.Y> -28800. && Site.Y< -24900.){
                const double FX=Site.X+43644.,FY=Site.Y+27946.;
                const double FU=-.18788951*FX+.98219017*FY,FD=-.98219017*FX-.18788951*FY;
                if((N.X<-.96 && FU> -690. && FU<1810. && FD> -100. && FD<10.) ||
                   (N.Y>.95 && FD> -6650. && FD< -120. && ((FU>1110. && FU<1270.) || (FU>1790. && FU<1840.))))continue;
            }
            if(Site.X> -108000. && Site.X< -99000. && Site.Y< -40000.){
                static const FVector2D UniFront[]={{-106856,-40563.5},{-105265.5,-41107.5},{-103905.5,-40915},{-103697,-41053.5},
                    {-102301,-41942.5},{-102087.5,-42072.5},{-101685.5,-43384},{-100519.5,-44596}};
                bool Front=false;
                for(const auto& Q:UniFront)if((FVector2D(Site.X,Site.Y)-Q).SizeSquared()<4.){Front=true;break;}
                if(Front)continue;
            }
            if(Site.Y>120000. && Site.Y<126000. && Site.X> -37000. && Site.X< -31000.){
                if(FVector::DistSquared2D(Site,FVector(-33940.5,123645.5,0))<4. ||
                   FVector::DistSquared2D(Site,FVector(-32396.5,122298,0))<4. ||
                   FVector::DistSquared2D(Site,FVector(-36056,124959.5,0))<4. ||
                   FVector::DistSquared2D(Site,FVector(-35148,124434,0))<4.)continue;
            }
            // Only the street sides of the surveyed segments have bespoke trim.
            if(Site.X>-83850. && Site.X<-82650. && Site.Y>-26631. && Site.Y<-21860. &&
               FMath::Abs(.239799849*(Site.Y+26628.)-.970822348*(Site.X+83839.)+10.)<13.)continue;
            if(Site.Y>112897. && Site.Y<114416. &&
               FMath::Abs(.910017369*(Site.X+91077.)-.414570125*(Site.Y-114416.))<2.)continue;
            if(Site.Y>65414. && Site.Y<67371. &&
               FMath::Abs(Site.X+120647.-.1218*(Site.Y-66325.))<2.)continue;
            // Five split bottom edges under the two houses behind the shelter.
            // Leave the oblique returns and the next block to the generic trim.
            if(Site.Y>67715. && Site.Y<69695. && N.X<-.98 &&
               FMath::Abs(Site.X+120477.-(Site.Y-67715.)*241./1980.)<1.)continue;
#elif defined(SL_QUARTIER_PORTAL)
            // Cut only the two coplanar street fronts at Sulgenau. The return walls,
            // shared partition, cellar, upper storeys and terrain remain as surveyed.
            if(S==2 && X==-126000 && Y==63000){
                auto SulgenFace=[&](FVector Q){
                    const double E=Q.X+X+120759.,N=Q.Y+Y-65414.;
                    const double U=.121225032*E+.992625051*N,D=.121225032*N-.992625051*E;
                    return U>=-2. && U<=1975. && FMath::Abs(D)<2.1;
                };
                TArray<int32> Kept;
                Kept.Reserve(Indices.Num()+48);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* T=Indices.GetData()+K;
                    if(!SulgenFace(P[T[0]]) || !SulgenFace(P[T[1]]) || !SulgenFace(P[T[2]]) ||
                       FMath::Min3(P[T[0]].Z,P[T[1]].Z,P[T[2]].Z)>=2340.){
                        Kept.Append(T,3);continue;
                    }
                    WellFragments(T,Kept,[](FVector Q,int Edge){
                        return Edge==0?Q.Z-2016.:Edge==1?2340.-Q.Z:1.;
                    });
                }
                Indices=MoveTemp(Kept);
            }
            // Schweizerhof. Only open the 2.2 dm-deep street wall, not the interior or roofs.
            if(S==2 && X==-88200 && Y==-25200){
                auto OnFront=[&](FVector Q){
                    const double E=Q.X+X+83839.,D=Q.Y+Y+26628.;
                    const double U=.239799849*E+.970822348*D,H=.239799849*D-.970822348*E;
                    return U>=-1. && U<4906. && H>=-23. && H<=1.;
                };
                TArray<int32> Kept;
                Kept.Reserve(Indices.Num()+96);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* T=Indices.GetData()+K;
                    if(!OnFront(P[T[0]]) || !OnFront(P[T[1]]) || !OnFront(P[T[2]]) ||
                        FMath::Min3(P[T[0]].Z,P[T[1]].Z,P[T[2]].Z)>=4520.){
                        Kept.Append(T,3);continue;
                    }
                    WellFragments(T,Kept,[](FVector Q,int Edge){
                        return Edge==0?Q.Z-3900.:Edge==1?4520.-Q.Z:1.;
                    });
                }
                Indices=MoveTemp(Kept);
            }
#else
    // Fit local pack objects to their bounds, independently of the imported pivot.
    // The same meshes and materials are already used in the city or its foliage stream.
    void QuartierProp(const TCHAR* Path,V Ground,double Height,double Turn,double WidthLimit=0.,double DepthLimit=0.){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        // FBuilder lives only during construction. No callback may retain it.
        AActor* Owner=Host;
        const V Point=At(Ground);
        const FRotator Rot(0,Along.Rotation().Yaw+Turn,0);
        const FSoftObjectPath Ref(Path);
        auto Spawn=[Owner,Point,Height,WidthLimit,DepthLimit,Rot,Ref](){
            auto* M=Cast<UStaticMesh>(Ref.ResolveObject());
            if(!M || !M->GetRenderData())return;
            const auto B=M->GetBounds();
            const V R=B.BoxExtent;
            if(R.Z<.1)return;
            double Scale=Height/(2.*R.Z);
            if(WidthLimit>0.)Scale=FMath::Min(Scale,WidthLimit/(2.*FMath::Max(.1,FMath::Max(R.X,R.Y))));
            // A narrow fixture must fit both horizontal dimensions after FBX axis conversion.
            FRotator Facing=Rot;
            if(DepthLimit>0.){
                if(R.Y>R.X)Facing.Yaw+=90.;
                Scale=FMath::Min(Scale,DepthLimit/(2.*FMath::Max(.1,FMath::Min(R.X,R.Y))));
            }
            const V Base=V(B.Origin)-V(0,0,R.Z);
            auto* Item=NewObject<UStaticMeshComponent>(Owner);
            Owner->AddInstanceComponent(Item);
            Item->SetupAttachment(Owner->GetRootComponent());
            Item->SetMobility(EComponentMobility::Static);
            Item->SetStaticMesh(M);
            Item->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Item->SetCanEverAffectNavigation(false);
            Item->SetGenerateOverlapEvents(false);
            Item->SetRelativeTransform(FTransform(Facing,Point-Owner->GetActorLocation()-Facing.RotateVector(Base*Scale),V(Scale)));
            Item->SetCullDistance(Height<32.?3650.f:Height<120.?7900.f:18100.f);
            Item->RegisterComponent();
#if !UE_BUILD_SHIPPING
            if(FParse::Param(FCommandLine::Get(),TEXT("SLFabPhotos")) && Item->IsRegistered())
                UE_LOG(LogTemp,Verbose,TEXT("SL_FAB_PROP %s"),*M->GetName());
#endif
        };
        if(Ref.ResolveObject())Spawn();
        else if(UAssetManager::IsInitialized() && FPackageName::DoesPackageExist(Ref.GetLongPackageName()))
            UAssetManager::GetStreamableManager().RequestAsyncLoad(Ref,FStreamableDelegate::CreateWeakLambda(Host,MoveTemp(Spawn)));
    }

    // Recessed casements with reveal, transom, pigments and a projecting drip edge.
    void QuartierWindow(double X,double Y,double Z,double W,double H,int Panes,int K,bool Classic=false){
        ++Windows;
        const double L=X-W*.5,R=X+W*.5;
        const int FrameMat=Classic?Bronze:Canvas;
        const int Colour=K%13==2?LitRoom:K%11==3?LitShade:K%4?DeepGlass:Glass;
        auto Flat=[&](int Mat,double U,double D,double A,double B,double Depth){
            Face(Mat,V(U,Y+Depth,A),V(D,Y+Depth,A),V(D,Y+Depth,B),V(U,Y+Depth,B),V::RightVector);
        };
        Flat(Recess,L-6,R+6,Z-4,Z+H+5,1.);
        Flat(Colour,L+3,R-3,Z+3,Z+H-3,2.);
        for(double U:{L,R}){
            Box(FrameMat,U-3,U+3,Y+2,Y+8,Z,Z+H);
            if(Classic)Box(PaleStone,U-7,U+7,Y+9,Y+18,Z-3,Z+H+7);
        }
        for(int I=1;I<Panes;++I){
            const double U=L+I*W/Panes;
            Flat(FrameMat,U-2.7,U+2.7,Z+2,Z+H-2,5.);
        }
        for(double A:{Z+1.,Z+H-2.})Flat(FrameMat,L,R,A-3,A+3,6.);
        if(Classic || H>162.)Flat(FrameMat,L,R,Z+.72*H,Z+.72*H+5,7.);
        if(K%5==0)Flat(Classic?Linen:Chalk,L+4,R-4,Z+.78*H,Z+H-6,3.);
        Box(Classic?WarmAshlar:Concrete,L-10,R+10,Y+1,Y+23,Z-9,Z-1);
        Box(Classic?PaleStone:Zinc,L-12,R+12,Y+2,Y+26,Z-3,Z);
        if(Classic)Box(PaleStone,L-11,R+11,Y+2,Y+20,Z+H,Z+H+11);
    }

    // Playable west-side rooms behind the arcades. The fit-out is original.
    // North: fictional watch atelier. South: dining room based on Jack's Brasserie.
    void Laubenladen(bool Dining){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const double L=Dining?3280.:110.,R=Dining?4700.:1630.,Back=Dining?-1440.:-1104.;
        const double C=Dining?4050.:751.,Z=Dining?4147.:4103.;
        // A flush transition from the arcade to the level shop. The northern shop has
        // a change of grade at u=1200, matching the exact seam of the pavement.
        const double Split=Dining?3980.:1200.;
        auto Ground=[&](double X){return Dining?4103.+(X-3200.)*43./1704.:X<=1200.?4071.+X*.02:4095.+(X-1200.)*.016;};
        for(int I=0;I<2;++I){
            const double A=I?Split:L,B=I?R:Split;
            for(int Layer=0;Layer<(Draw?2:1);++Layer){
                const double E=Layer*.75;
                const int Mat=Layer?(Dining?WalnutSeat:ConcourseGranite):Stone;
                Face(Mat,V(A,-636,Z+E),V(B,-636,Z+E),V(B,-446,Ground(B)+E),V(A,-446,Ground(A)+E),V::UpVector);
                Face(Mat,V(A,Back,Z+E),V(B,Back,Z+E),V(B,-636,Z+E),V(A,-636,Z+E),V::UpVector);
            }
        }
        Box(Stone,L,R,Back-20,Back,3995,4520);
        Box(Stone,L,R,Back,-444,4516,4536);
        for(double X:{L,R})Box(Stone,X-15,X+15,Back,-432,3995,4516);
        // Block the display glass without putting an opaque survey wall behind it.
        for(int I=0;I<2;++I){
            const double A=I?C+129.:L,B=I?R:C-129.;
            Block((A+B)*.5,-438,4270,(B-A)*.5,8.,205.);
            if(!Draw)continue;
            Box(GraniteBase,A,B,-452,-426,4000,4210);
            Box(ShopPane,A,B,-442,-438,4210,4405);
            for(int J=0;J<=3;++J){
                const double X=FMath::Lerp(A,B,double(J)/3.);
                Box(Bronze,X-4,X+4,-449,-425,4205,4408);
            }
            Box(Brass,A,B,-449,-423,4209,4213);
        }
        Box(Stone,L,R,-451,-429,4405,4518);
        if(Dining){
            for(double X:{3571.,4467.})for(double Y:{-836.,-1210.})Block(X,Y,Z+50,131,66,51);
        }else{
            Box(Stone,1005,1440,-1020,-848,Z,Z+94);
            Box(Stone,245,470,-901,-734,Z,Z+92);
        }
        if(!Draw)return;
        Box(PaleStone,L+14,R-14,Back,-450,4508,4517);
        Box(Dining?Linen:Bronze,L,R,-429,-421,4405,4490);
        Letter(Dining?TEXT("JACK'S    BRASSERIE"):TEXT("ATELIER   HORLOGER"),V(C,-419,4449),32,
            Dining?FColor(36,28,22):FColor(239,219,170));
        for(double S:{-1.,1.})Box(Brass,C+S*129-4,C+S*129+4,-455,-420,Z-50,4406);
        Box(WalnutSeat,L+14,R-14,Back,Back+8,Z,4509);
        for(int J=0;J<8;++J){
            const double X=FMath::Lerp(L+105.,R-105.,J/7.);
            Box(Dining?Glass:PolishedSill,X-70,X+70,Back+8,Back+13,Z+119,4450);
            Box(Brass,X-71,X+71,Back+11,Back+17,4449,4456);
        }
        if(Dining){
            // Pendant lamps, brass screens and linen tablecloths along two sides of a clear aisle.
            for(double X:{3571.,4467.})for(double Y:{-836.,-1210.}){
                Box(Bronze,X-49,X+49,Y-49,Y+49,Z+2,Z+74);
                Box(Canvas,X-63,X+63,Y-61,Y+61,Z+74,Z+79);
                for(double D:{-59.,59.})Box(Canvas,X-63,X+63,Y+D-1,Y+D+1,Z+41,Z+78);
                for(double S:{-1.,1.}){
                    const double U=X+S*103.;
                    Box(Bronze,U-26,U+26,Y-64,Y+64,Z,Z+46);
                    Box(Oxblood,U-25,U+25,Y-64,Y+64,Z+46,Z+50);
                    Box(WalnutSeat,U+S*22-4,U+S*22+4,Y-64,Y+64,Z+47,Z+108);
                    Box(Brass,U+S*22-5,U+S*22+5,Y-65,Y+65,Z+108,Z+112);
                    QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X+37*S,Y,Z+79),4.,90.,28.);
                }
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(X,Y-34,Z+79),27.,41.);
                Rod(Brass,V(X,Y,4412),V(X,Y,4508),2.2,6);
                for(int K=0;K<5;++K){
                    const V P(X,Y,4423),Q=P+V(FMath::Sin(K*PI*.4)*48,FMath::Cos(K*PI*.4)*48,13);
                    Rod(Brass,P,Q,1.7,6);
                    Rod(Honey,Q,Q+V(0,0,16),8.,14);
                }
            }
        }else{
            // Wristwatch pads under glass and a large brass clock on the rear wall.
            for(int I=0;I<2;++I){
                const double U=I?1222.:358.,Y=I?-934.:-818.,W=I?218.:114.;
                Box(WalnutSeat,U-W,U+W,Y-86,Y+86,Z,Z+96);
                Box(PolishedSill,U-W,U+W,Y-86,Y+86,Z+96,Z+99);
                Box(ShopPane,U-W,U+W,Y-86,Y+86,Z+99,Z+140);
                for(double S:{-1.,1.})for(double D:{-1.,1.})Box(Brass,U+S*W-2,U+S*W+2,Y+D*85-2,Y+D*85+2,Z+96,Z+142);
                for(int K=-3;K<=3;++K){
                    const double X=U+K*W/4.;
                    Box(K%2?Canvas:Oxblood,X-10,X+10,Y-14,Y+14,Z+99,Z+104);
                    Box(Bronze,X-2,X+2,Y-10,Y+10,Z+104,Z+106);
                    Rod(K%2?Zinc:Brass,V(X,Y,Z+106),V(X,Y,Z+108),4.,14);
                }
            }
            Rod(Brass,V(C,Back+10,4310),V(C,Back+22,4310),72.,26);
            Rod(Canvas,V(C,Back+22,4310),V(C,Back+24,4310),66.,26);
            for(int K=0;K<12;++K){
                const V D(FMath::Sin(K*PI/6.),0,FMath::Cos(K*PI/6.)),P(C,Back+26,4310);
                Rod(Bronze,P+D*56,P+D*64,2.,5);
            }
            Rod(Graphite,V(C,Back+28,4310),V(C-28,Back+28,4327),2.,6);
            Rod(Graphite,V(C,Back+29,4310),V(C+45,Back+29,4335),1.9,6);
        }
        Glow(V(C,-847,4445),1140.f,695.f,Dining?3040.f:3580.f,3720.f);
    }

    // Hotel frontage from the survey, references Schweizerhof photographs (Bahnhofplatz 11).
    // Reception and seating are a playable interpretation; no guest rooms are modelled.
    void SchweizerhofLounge(){
        Frame(V(-83839,-26628,0),V(-82663,-21867,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // All openings share one continuous arcade floor; slope at the pavement is below 16 degrees.
        constexpr double U[]={0,1200,1700,3200,4904};
        constexpr double H[]={4071,4095,4103,4103,4146};
        auto Floor=[](double X){
            return X<1200.?4071.+X*.02:X<1700.?4095.+(X-1200.)*.016:X<3200.?4103.:4103.+(X-3200.)*43./1704.;
        };
        for(int J=0;J<4;++J){
            const V A(U[J],-446,H[J]),B(U[J+1],-446,H[J+1]),D(0,456,0),E(0,605,-40);
            for(int Layer=0;Layer<(Draw?2:1);++Layer){
                const int Finish=Layer?HonedLimestone:Stone;
                const V L=A+V(0,0,.52*Layer),R=B+V(0,0,.52*Layer);
                Face(Finish,L,R,R+D,L+D,V::UpVector);
                Face(Finish,L+D,R+D,R+E,L+E,V::UpVector);
            }
            Face(Stone,A+E,B+E,B+E-V(0,0,56),A+E-V(0,0,56),V::RightVector);
        }
        // Central reception clear width 3.12 m; solid walls close every other bay.
        Box(Stone,0,4904,-446,3,4518,4562);
        for(double X:{18.,4886.})Box(Stone,X-18,X+18,-446,8,3920,4520);
        Laubenladen(false);
        Laubenladen(true);
        Box(Stone,0,110,-455,-432,3930,4520);
        Box(Stone,1630,2296,-455,-432,3930,4520);
        Box(Stone,2608,3280,-455,-432,3930,4520);
        Box(Stone,4700,4904,-455,-432,3930,4520);
        Box(Stone,2296,2608,-455,-432,4414,4520);
        Box(Stone,1700,3200,-1506,-446,3990,4103);
        Box(Stone,1700,3200,-1510,-442,4516,4540);
        Box(Stone,1700,3200,-1520,-1490,4030,4520);
        for(double X:{1715.,3185.})Box(Stone,X-15,X+15,-1490,-448,4040,4520);
        Box(Stone,2140,2764,-1270,-1160,4103,4205);

        const double AxisU[]={49,517,985,1453,2119,2785,3451,3919,4387,4855};
        for(int J=0;J<10;++J){
            const double X=AxisU[J],Z=Floor(X);
            Box(Stone,X-49,X+49,-78,14,3930,4562);
            if(Draw){
                Box(GraniteBase,X-55,X+55,-82,22,Z-12,Z+45);
                for(int I=0;I<5;++I){
                    const double P=FMath::Lerp(Z+46.,4372.,.2*I);
                    Box(WarmAshlar,X-49,X+49,-79,16,P,FMath::Lerp(Z+45.,4371.,.2*(I+1)));
                }
                Box(PaleStone,X-58,X+58,-84,27,4372,4383);
                if(J==2 || J==7)Wear(V(X,16,4270),true,68.);
            }
            if(J==9)continue;
            const double R=AxisU[J+1],C=.5*(X+R);
            Arch(C,14.,4380.,(R-X)*.5-49.,112.,92.,4562.);
            if(!Draw)continue;
            if(J==3 || J==5){
                const double L0=J==3?1632.:2610.,R0=J==3?2292.:3278.;
                Box(Graphite,L0,R0,-432,-425,3940,4505);
                for(int I=0;I<3;++I){
                    const double A=FMath::Lerp(L0,R0,I/3.),End=FMath::Lerp(L0,R0,(I+1)/3.);
                    Box((I+J)%3?ShopPane:LitShade,A+2,End-2,-425,-423,Floor(A)+24,4415);
                    Box(Brass,A-1,A+1,-423,-419,Floor(A),4479);
                }
            }
            // Recessed shopfront, night light and hanging lantern.
            Box(Brass,X-49,R-49,-422,-417,4415,4421);
            Rod(Bronze,V(C,-225,4461),V(C,-225,4518),2.1);
            Rod(Bronze,V(C,-225,4454),V(C,-225,4462),17.,8);
            Rod(Honey,V(C,-225,4423),V(C,-225,4454),13.,8);
            Rod(Brass,V(C,-225,4421),V(C,-225,4425),15.,14);
            for(double S:{-1.,1.})Rod(Bronze,V(C+13*S,-225,4424),V(C+13*S,-225,4455),1.3,5);
        }
        for(double X:{1932.,2968.})Block(X,-894,4126,46,158,23);
        if(!Draw)return;
        Box(PaleStone,0,4904,-425,-80,4514,4517);
        for(double X=50.;X<4900.;X+=88.)Rod(GraniteBase,V(X,-422,Floor(X)+.67),V(X,8,Floor(X)+.67),.42,4);
        for(double D:{-360.,-128.})for(int J=0;J<4;++J)
            Rod(GraniteBase,V(U[J],D,H[J]+.72),V(U[J+1],D,H[J+1]+.72),1.8,5);
        // Dark brass framed doors slide clear of the opening.
        for(double S:{-1.,1.}){
            const double X=2452.+S*160;
            Box(Brass,X-5,X+5,-456,-410,4103,4426);
            Box(ShopPane,X+S*72-65,X+S*72+65,-420,-414,4111,4410);
            Rod(Brass,V(X,-407,4171),V(X,-407,4260),2.7);
        }
        Box(Bronze,2287,2617,-436,-407,4414,4488);
        Letter(TEXT("HOTEL   SCHWEIZERHOF"),V(2452,-405,4452),19,FColor(235,213,158));
        // Keep the continuous walkable slab. A narrow brass fillet frames a
        // two-colour stone field right up to the arcade, with no raised tiles.
        Box(HonedLimestone,1731,3169,-1489,-446,4103.25,4103.6);
        Box(Brass,2113,2791,-1146,-466,4103.62,4103.88);
        Box(Recess,2116,2788,-1142,-470,4103.9,4104.04);
        for(int Row=0;Row<12;++Row)for(int Col=0;Col<12;++Col){
            const V P(2116.+56.*Col,-1142.+56.*Row,4104.21);
            const V E(56.,0,0),N(0,56.,0);
            // One diagonal per tile. Mirror adjacent pairs to form 112 cm diamonds.
            const V A=P+(Col%2?E:V::ZeroVector)+(Row%2?N:V::ZeroVector);
            const V B=A+(Col%2?-E:E),C=A+(Row%2?-N:N);
            Face((Row+Col)%4==0?Canvas:Chalk,A,B,(B+C)*.5,C,V::UpVector);
        }
        Box(WarmAshlar,1731,3169,-1489,-1481,4104,4507);
        Box(PolishedSill,1731,3169,-1481,-1476,4104,4117);
        // Deep key recess with amber ribbons and vacant hooks behind the host.
        Box(Recess,2274,2630,-1481,-1471,4160,4507);
        for(double X:{2276.,2628.})Box(Brass,X-1.6,X+1.6,-1471,-1468,4163,4505);
        for(int J=0;J<31;++J){
            const double X=2294.+J*10.5,Z=4316.-(J*7%12)*3.3;
            Rod(Brass,V(X,-1471,4331),V(X,-1465,4331),1.1,6);
            if(J%7==1 || J==20)continue;
            Box(J%3?Honey:Terracotta,X-1.3,X+1.3,-1468,-1466,Z,4331);
            Box(J%4?Brass:Copper,X-2.8,X+2.8,-1469,-1464,Z-11,Z);
        }
        Box(Brass,2286,2618,-1472,-1463,4334,4336);
        Letter(TEXT("RÉCEPTION"),V(2452,-1468,4395),32,FColor(240,213,160));
        // Coved ceiling and twin bronze returns frame the panel.
        for(double X:{1985.,2919.}){
            Box(WalnutSeat,X-106,X+106,-1480,-1463,4120,4414);
            Box(Recess,X-99,X+99,-1463,-1461,4124,4407);
            for(int I=0;I<14;++I){
                const double U0=X-91.+14.*I;
                Box(Bronze,U0-2.,U0+2.,-1460,-1452,4125,4406);
            }
            Rod(Brass,V(X,-1453,4319),V(X,-1446,4319),38.,32);
            Rod(Linen,V(X,-1446,4319),V(X,-1445,4319),34.,32);
            for(int I=0;I<12;++I){
                const V D(FMath::Sin(I*PI/6.),0.,FMath::Cos(I*PI/6.));
                Rod(Graphite,V(X,-1444,4319)+28.*D,V(X,-1444,4319)+32.*D,.86,5);
            }
            // Radial wall sconces with a frosted central diffuser.
            Rod(Honey,V(X,-1444,4319),V(X,-1439,4319),22.,24);
        }
        for(double X:{1740.,3158.})Box(Linen,X-10,X+10,-1485,-447,4474,4515);
        for(double Y:{-1440.,-1085.,-730.}){
            Box(Linen,1751,3147,Y-9,Y+9,4493,4515);
            Box(Brass,1751,3147,Y-1,Y+1,4491,4493);
        }
        // Pale stone desk, mitred returns, recessed kick and a narrow brass reveal.
        Box(WarmAshlar,2129,2775,-1280,-1149,4205,4213);
        Box(Recess,2139,2765,-1271,-1159,4104,4118);
        for(double X:{2137.,2767.})Box(WarmAshlar,X-8,X+8,-1280,-1150,4118,4204.9);
        for(int I=0;I<4;++I){
            const double X=2145.+I*153.5;
            Box(WarmAshlar,X,X+153.3,-1161,-1150,4118,4204.9);
        }
        Box(Brass,2129,2775,-1150,-1148,4117,4119);
        Box(Brass,2129,2775,-1150,-1148,4203,4205);
        Rod(PolishedSill,V(2402,-1173,4213),V(2402,-1173,4214.5),7.,16);
        Rod(Brass,V(2402,-1173,4214.5),V(2402,-1173,4219),5.6,16);
        Rod(Brass,V(2402,-1173,4219),V(2402,-1173,4221),1.5,14);
        // Slender vase and an asymmetrical arrangement of flowering branches.
        Rod(CopperShade,V(2718,-1199,4213),V(2718,-1199,4251),10.,16);
        Rod(Brass,V(2718,-1199,4249),V(2718,-1199,4252),10.5,16);
        for(int J=0;J<9;++J){
            const double T=J*2.40;
            const V D(FMath::Cos(T),FMath::Sin(T),0.);
            const V A=V(2718,-1199,4251)+D*5.,B=A+D*(16.+J*1.6)+V(0,0,68.-(J*19)%41);
            Rod(Oak,A,B,.58,5);
            for(int K=0;K<3;++K){
                const V Fork=FMath::Lerp(A,B,.48+K*.21);
                const V Bud=Fork+D*(K==1?-8.:7.)+V(0,0,9.+K*2.);
                Rod(Oak,Fork,Bud,.36,4);
                Rod((J+K)%3?Oxblood:Vermilion,Bud,Bud+V(0,0,4.),2.4,6);
            }
        }
        for(double X:{2250.,2654.}){
            Box(Graphite,X-31,X+31,-1220,-1215,4213,4251);
            Rod(Brass,V(X,-1206,4213),V(X,-1206,4238),3.,8);
        }
        for(double X:{1932.,2968.}){
            QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Coffee_Exec_03.SM_Table_Coffee_Exec_03"),V(X,-894,4104),43.,9.,116.);
            for(double S:{-1.,1.})QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Ottoman_Exec_01.SM_Ottoman_Exec_01"),V(X,-894+124*S,4104),48.,S*11.,82.);
        }
        for(double X:{2179.,2725.})QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(X,-339,4103),128.,37.,91.);
        Glow(V(2452,-1010,4438),790.f,718.f,3060.f,4190.f);
        Glow(V(2452,-241,4410),310.f,437.f,3150.f,3940.f);
        Box(Masonry,0,4904,-23,6,4558,6168);
        for(double Z:{4565.,4994.,5770.,6136.}){
            Box(WarmAshlar,-14,4918,6,48,Z,Z+22);
            Box(PaleStone,-21,4925,7,53,Z+22,Z+31);
        }
        for(int Wing=0;Wing<3;++Wing){
            const double Left=Wing==0?0.:Wing==1?1453.:3451.,W=Wing==1?1998.:1453.;
            const int N=Wing==1?8:6;
            for(int J=0;J<N;++J){
                const double X=Left+(J+.5)*W/N;
                for(int Row=0;Row<4;++Row){
                    const double Z=Row==0?4663.:Row==1?5067.:Row==2?5447.:5854.;
                    QuartierWindow(X,7.,Z,Row==3?93.:111.,Row==3?202.:Row==0?263.:221.,2,21*Wing+5*J+3*Row,true);
                    if(Row==0){
                        // Shallow basket arch over the main floor casements.
                        for(int K=0;K<10;++K){
                            auto Curve=[&](int I){return V(X+64.*FMath::Cos(I*PI/10.),31,Z+255.+30.*FMath::Sin(I*PI/10.));};
                            const V A=Curve(K),D=Curve(K+1);
                            Face(DeepGlass,A,D,V(D.X,31,Z+238),V(A.X,31,Z+238),V::RightVector);
                            Rod(PaleStone,A,D,6.,5);
                        }
                        Box(Bronze,X-71,X+71,28,42,Z+70,Z+75);
                        for(int K=-4;K<=4;++K)Box(Forged,X+15*K-1,X+15*K+1,34,37,Z,Z+71);
                    }
                }
            }
        }
        for(double X:{27.,1440.,3464.,4877.})Box(WarmAshlar,X-22,X+22,6,36,4610,6135);
        Box(Bronze,1820,3084,44,58,5730,5804);
        Letter(TEXT("HOTEL   SCHWEIZERHOF"),V(2452,60,5767),67,FColor(240,221,171));
        // Braced porte-cochere & copper lantern above the central bay.
        Box(ShopPane,2098,2806,14,328,4519,4537);
        for(int K=0;K<=8;++K){
            const double X=2098+88.5*K;
            Box(Forged,X-2,X+2,12,333,4514,4543);
        }
        Box(Bronze,2094,2810,324,333,4514,4542);
        Box(Brass,2094,2810,327,335,4515,4524);
        for(double X:{2120.,2784.})Rod(Bronze,V(X,15,4678),V(X,321,4543),3.);
        Rod(CopperShade,V(2452,-322,6110),V(2452,-322,6660),73.,16);
        Rod(Copper,V(2452,-322,6657),V(2452,-322,6676),89.,16);
        for(int J=0;J<8;++J){
            const V D(FMath::Cos(J*PI*.25),FMath::Sin(J*PI*.25),0);
            Rod(Copper,D*51+V(2452,-322,6676),D*51+V(2452,-322,6792),7.,6);
            Rod(Copper,D*72+V(2452,-322,6790),V(2452,-322,6940),13.,8);
        }
        Rod(CopperShade,V(2452,-322,6786),V(2452,-322,6801),86.,16);
        Rod(Brass,V(2452,-322,6910),V(2452,-322,7156),3.);
        Box(Vermilion,2454,2596,-324,-320,7012,7154);
        Box(Canvas,2510,2540,-326,-318,7041,7125);
        Box(Canvas,2483,2567,-326,-318,7068,7098);
    }

    // Public street facade only. Survey wall length 16.692 m, eaves at 529.72 m.
    // The May 2024 street-facing view projects onto this plane at ~10.45 m along the wall.
    void Landolt24(){
        Frame(V(-91077,114416,1930),V(-91769,112897,1930));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        constexpr double Door=1045.;
        // Keep the garden path open from the pavement. The ground drops almost 30 cm.
        for(double S:{-1.,1.}){
            const double X=Door+116.*S;
            Box(Stone,X-11,X+11,128,529,-41,54);
            const double L=S<0?14.:X+11.,R=S<0?X-11.:1658.;
            Box(Stone,L,R,505,528,-42,7);
            Block((L+R)*.5,517,43.,(R-L)*.5,4.,39.);
            if(!Draw)continue;
            Box(Concrete,X-12,X+12,128,530,-41,55);
            Box(GraniteBase,X-14,X+14,125,532,55,61);
            Box(Concrete,L,R,504,529,-39,10);
            for(double Z:{24.,53.,82.})Rod(Forged,V(L,517,Z),V(R,517,Z),1.8,6);
            const int N=FMath::CeilToInt32((R-L)/140.);
            for(int J=0;J<=N;++J){
                const double U=FMath::Lerp(L,R,double(J)/N);
                Rod(PowderSteel,V(U,517,10),V(U,517,84),2.1,6);
            }
            // Broken moss seam and freehand paint strokes. No copied tags.
            FRandomStream Random(S<0?71:92);
            for(int K=0;K<24;++K){
                const double W=Random.FRandRange(2,9),D=Random.FRandRange(139,518);
                Box(K%4?Myrtle:Thyme,X-W,X+W,D-9,D+8,61.,61.+Random.FRandRange(.4,2.3));
            }
            const double SideX=X-12.6*S;
            const double Paint[]={22.,34.,16.,41.,31.,34.,19.,27.,23.,11.,36.,32.,24.};
            for(int K=0;K<12;++K){
                const double Y=281.+K*10.;
                Rod(S<0?SbbBlue:Vermilion,V(SideX,Y,Paint[K]),V(SideX,Y+10,Paint[K+1]),1.45,5);
            }
        }
        Box(Stone,Door-103,Door+103,0,130,-25,18);
        for(int J=0;J<10;++J){
            const V A(Door-104.,130.+43.*J,15.-2.6*J),B=A+V(208,0,0),D(0,43,-2.6);
            Face(Stone,A,B,B+D,A+D,V::UpVector);
            if(!Draw)continue;
            for(int I=0;I<4;++I){
                const V L=A+V(52.*I+.65,.45,.44),R=L+V(50.7,0,0),E=D*.977;
                Face((I+3*J)%7?Concrete:Grey,L,R,R+E,L+E,V::UpVector);
            }
        }
        if(Draw){
            const V A(Door-104,560,-11),B(Door+104,560,-11),Drop(0,0,12);
            Face(Concrete,A,B,B-Drop,A-Drop,V::RightVector);
            for(double S:{-1.,1.}){
                const V L(Door+104*S,529,15.-399.*2.6/43.),R(Door+104*S,560,-11);
                Face(Concrete,L,R,R-Drop,L-Drop,V(S,0,0));
            }
        }
        Block(Door,74,248,154,78,10);
        Block(1358,87,51,42,38,61);
        Block(419,345,88,13,13,104);
        if(!Draw)return;
        PlasterSkin(PaintedPlaster,0,Span,3,43,1040,42);
        Box(GraniteBase,0,Span,1,6,-42,46);
        Box(PolishedSill,0,Span,3,8,44,48);
        Box(WornWood,0,Span,3,41,1012,1020);
        Box(Zinc,0,Span,37,45,1019,1041);
        for(double X:{37.,1630.}){
            Rod(Zinc,V(X,14,-18),V(X,14,1002),5.2);
            Rod(Zinc,V(X,14,1002),V(X,39,1022),5.2);
            for(int K=0;K<4;++K)Rod(Forged,V(X,14,54+K*260),V(X,14,59+K*260),6.3,6);
            Wear(V(X+12,3,76),true,78.);
        }
        for(int J=0;J<4;++J){
            const double Z=87.+247.*J;
            for(double X:{208.,524.,1436.})QuartierWindow(X,4,Z,209,142,3,int(X)+J);
            for(double X:{788.,1201.})QuartierWindow(X,4,Z-17,75,166,1,J+int(X));
            if(J<3)QuartierWindow(Door,4,296+J*247,152,162,2,J+7);
        }
        for(double X:{Door-82.,Door+82.})Box(Concrete,X-10,X+10,3,24,16,231);
        Box(Concrete,Door-92,Door+92,3,24,225,239);
        Box(Bronze,Door-72,Door+72,4,11,18,225);
        for(int J=0;J<4;++J){
            const double Z=61.+39.*J;
            Box(Oak,Door-60,Door+60,11,14,Z-3,Z+26);
            Box(FactoryGlass,Door-55,Door+55,14,15,Z,Z+23);
        }
        Rod(Zinc,V(Door+63,20,89),V(Door+63,20,155),1.7);
        for(double H:{92.,152.})Rod(Zinc,V(Door+63,10,H),V(Door+63,20,H),1.55,6);
        Box(Concrete,Door-152,Door+152,-1,155,239,257);
        Box(Thyme,Door-152,Door+152,2,155,257,258);
        Box(PowderSteel,Door-19,Door+19,155,157,238,257);
        Letter(TEXT("24"),V(Door,158,247.5),16,FColor::White);
        Herbs(948,92,258,29,52);
        Herbs(1156,66,258,25,31);
        Wear(V(Door,154,247),true,28.);
        Box(Graphite,1271,1405,5,22,81,167);
        for(int J=0;J<4;++J)for(int K=0;K<3;++K){
            const double X=1273.+44*K,Z=83.+21*J;
            Box(Zinc,X,X+42,22,24,Z,Z+19);
            Box(Forged,X+4,X+38,24,25,Z+13,Z+16);
            Box(Chalk,X+5,X+21,24,25,Z+4,Z+9);
        }
        // Wheelie bin, moulded rim, wheels, handles.
        Box(Myrtle,1318,1398,53,121,14,109);
        Box(Thyme,1314,1402,50,124,107,113);
        Rod(Forged,V(1311,52,112),V(1405,52,112),2.);
        for(double X:{1320.,1396.}){
            Rod(Recess,V(X-4,69,12),V(X+4,69,12),10.,14);
            Box(Thyme,X-2,X+2,121,122,27,105);
        }
        Cycle(167,125,Forged,.8,4.);
        Cycle(442,163,RedMetal,9.,-.7);
        QuartierProp(TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),V(419,345,-9),483,36,485);
        // Irregular heights and setbacks at the front garden, each rooted on
        // its own terrain triangle. Keep the passage and the bins clear.
        QuartierProp(TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Sapling_02.SM_EuropeanHornbeam_Sapling_02"),V(1446,344,-6),170.,29.,155.);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Seedling_01.SM_CommonHazel_Seedling_01"),V(1295,252,0),74.,144.,74.);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Sapling_04.SM_CommonHazel_Sapling_04"),V(1593,243,-2),126.,249.,68.);
        const double VergeBase[]={-20.,-15.,-12.,-13.,-11.,-11.};
        const TCHAR* const Herbarium[]={
            TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_01_01_SM.lowGrass_01_01_SM"),
            TEXT("/Game/PN_FoliageCollection/Meshes/grassMesh/lowGrass_04_01_SM.lowGrass_04_01_SM"),
            TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04")};
        for(int K=0;K<6;++K)
            QuartierProp(Herbarium[K%3],V(82+138*K,461-13*(K%3),VergeBase[K]),K%3==0?21.:K%3==1?38.:32.,K*137.,60.);
    }

    // The two projecting stair bays and the 19.95 m wall behind the shelter
    // are measured. Casements, shades and the two finishes are interpretations.
    // Keep the same material batches as the shops, with no additional colliders.
    void SulgenStopHouses(){
        auto StairBay=[&](V A,V B){
            Frame(A,B);
            const double C=Span*.5;
            Box(WarmAshlar,1,Span-1,0,6,-48,1628);
            Box(GraniteBase,2,Span-2,6,12,-48,68);
            Box(Bronze,C-61,C+61,6,12,68,288);
            for(double S:{-1.,1.}){
                const double X=C+S*28.;
                Box(DeepGlass,X-24,X+24,12,14,85,278);
                Box(Brass,X-24,X+24,14,16,226,230);
            }
            for(int I=0;I<4;++I){
                const double Z=365.+318.*I;
                QuartierWindow(C,7,Z,95,197,2,6+I);
                Box(WarmAshlar,0,Span,6,16,Z-40,Z-31);
            }
            Box(Zinc,0,Span,3,28,1623,1632);
        };
        StairBay(V(-120884,65161,2040),V(-120862,65345,2040));
        StairBay(V(-120604,67464,2040),V(-120582,67645,2040));

        Frame(V(-120477,67715,2040),V(-120236,69695,2040));
        const double Joint=(V(-120365,68637,2040)-Origin)|Along;
        for(int House=0;House<2;++House){
            const double L=House?Joint:0.,R=House?Span:Joint;
            PlasterSkin(House?PaintedPlaster:AgedLime,L,R,3,42,1698,44);
            Box(GraniteBase,L+1,R-1,0,9,-85,47);
            Box(WarmAshlar,L+1,R-1,3,17,47,58);
            Box(WarmAshlar,L+1,R-1,3,22,330,352);
            Box(Zinc,L+1,R-1,6,27,350,355);
            Box(PaleStone,L+1,R-1,2,32,1669,1697);
            Box(Zinc,L+1,R-1,29,36,1688,1703);
            for(int Bay=0;Bay<4;++Bay){
                const double X=L+(Bay+.5)*(R-L)*.25;
                QuartierWindow(X,5,91,157,184,3,House*5+Bay,true);
                for(int Row=0;Row<4;++Row){
                    const int Seed=House*16+Bay*4+Row;
                    const bool Rail=(Bay==1 || Bay==2) && (Row==1 || Row==2);
                    const double Z=456.+Row*318.-(Rail?32.:0.);
                    QuartierWindow(X,5,Z,128,Rail?223.:191.,2,Seed);
                    // Folding shutters on one house, partly drawn fabric on the other.
                    if(!House){
                        for(double S:{-1.,1.}){
                            const double U=X+S*87.;
                            Box(Pine,U-17,U+17,4,11,Z,Z+(Rail?223.:191.));
                            for(double H:{Z+27,Z+161})Box(Bronze,U-16,U+16,11,13,H,H+4);
                        }
                    }else if(Seed%3==0){
                        const double H=Z+(Rail?223.:191.);
                        Box(Canvas,X-66,X+66,15,18,H-43-12*Bay,H+3);
                        Box(Oxblood,X-66,X+66,18,19,H-43-12*Bay,H-37-12*Bay);
                    }
                    if(Rail){
                        for(int K=-5;K<=5;++K){
                            const double U=X+K*12.;
                            Face(Forged,V(U-1,25,Z),V(U+1,25,Z),V(U+1,25,Z+86),V(U-1,25,Z+86),V::RightVector);
                        }
                        Box(Forged,X-68,X+68,22,28,Z+85,Z+90);
                        for(double S:{-1.,1.})Box(Forged,X+S*66-2,X+S*66+2,3,26,Z+85,Z+90);
                    }
                }
            }
        }
        Rod(Zinc,V(Joint,14,-58),V(Joint,14,1672),5.,8);
        for(int J=0;J<6;++J)Rod(Bronze,V(Joint,14,109+J*298),V(Joint,14,115+J*298),6.5,6);
    }

    // One counter top, with the serving area between the coffee machine
    // and the two-shelf pastry case. Keep the existing aisle and door clear.
    void SulgenCafeDetails(double Top){
        // Painted dado and two framed prints on the end wall facing the door.
        Box(Pine,18,20,-631,-13,12,116);
        Box(Oak,18,23,-631,-13,116,121);
        for(double Y:{-409.,-217.}){
            Box(Oak,18,22,Y-74,Y+74,145,251);
            Box(Canvas,22,22.5,Y-70,Y+70,149,247);
            const bool Snow=Y< -300.;
            // Overlapping ridges above the river, in the shop's two colours.
            auto Band=[&](int Id,double D,double L,double R,double A,double B,double Base){
                Face(Id,V(D,Y+L,Base),V(D,Y+R,Base),V(D,Y+R,B),V(D,Y+L,A),V::ForwardVector);
            };
            Band(Snow?Glass:Honey,23,-64,64,241,241,155);
            Band(Snow?Canvas:Oxblood,23.5,-64,-15,180,228,156);
            Band(Snow?Canvas:Oxblood,23.5,-15,64,228,181,156);
            Band(Pine,24,-64,24,167,207,156);
            Band(Pine,24,24,64,207,170,156);
            Band(Snow?Honey:Brass,24.5,-64,64,161,161,155);
        }

        // Rails, panel divisions and toe plate sit flush with the oak front.
        Box(Brass,73,591,-474,-472,Top-16,Top-12);
        Box(Bronze,73,591,-474,-471,Top-108,Top-96);
        for(int I=0;I<=6;++I){
            const double X=76.+I*85.;
            Box(WalnutSeat,X-3,X+3,-474,-471,Top-96,Top-16);
        }
        for(double H:{184.,276.})Box(Brass,94,568,-623,-621,H,H+4);
        Box(Alloy,123,252,-517,-481,Top,Top+4);
        for(double X:{150.,218.}){
            Rod(Bronze,V(X,-504,Top+37),V(X,-504,Top+27),10.,14);
            Rod(Recess,V(X,-504,Top+29),V(X+26,-485,Top+29),2.1,6);
            Box(Brass,X-14,X+14,-510,-509,Top+42,Top+48);
            for(double D:{-8.,0.,8.})Box(Canvas,X+D-2,X+D+2,-509,-508,Top+43,Top+47);
        }
        // A cup under one group head. The other is free.
        Rod(Canvas,V(150,-502,Top+4),V(150,-502,Top+13),6.,14);
        Rod(Bronze,V(150,-502,Top+13),V(150,-502,Top+13.4),5.,14);
        Box(Pine,291,332,-532,-494,Top,Top+7);
        Box(Recess,294,329,-529,-507,Top+7,Top+8);
        Box(Canvas,299,324,-529,-526,Top+8,Top+17);
        Rod(Brass,V(366,-515,Top),V(366,-515,Top+10),12.,16);
        Rod(Bronze,V(366,-515,Top+10),V(366,-515,Top+10.4),10.,16);
        for(int J=0;J<3;++J){
            const V P(361+J*5,-514-J%2*4,Top+10.4);
            Rod(J==1?Brass:Alloy,P,P+V(0,0,.5),2.,14);
        }

        constexpr double L=406.,R=574.,Back=-582.,Front=-486.;
        Box(WalnutSeat,L,R,Back,Front,Top,Top+6);
        Box(Brass,L,R,Back,Front,Top+56,Top+60);
        for(double U:{L,R}){
            for(double D:{Back,Front})Box(Bronze,U-2,U+2,D-2,D+2,Top+6,Top+56);
            Face(ClearPane,V(U,Back,Top+6),V(U,Front,Top+6),V(U,Front,Top+56),V(U,Back,Top+56),
                 U==L?-V::ForwardVector:V::ForwardVector);
        }
        Face(ClearPane,V(L,Front,Top+6),V(R,Front,Top+6),V(R,Front,Top+56),V(L,Front,Top+56),V::RightVector);
        for(int Row=0;Row<2;++Row){
            const double H=Top+8+Row*25.;
            Box(Alloy,L+2,R-2,Back+2,Front-2,H-2,H);
            for(int J=0;J<5;++J){
                if(J==(Row?3:1))continue;
                const double X=L+20.+J*32.,D=Front-26.-3.*((J+Row)%3);
                if(Row){
                    Rod(Honey,V(X,D,H),V(X,D,H+9),10.,14);
                    Rod(Oxblood,V(X,D,H+9),V(X,D,H+10),7.,14);
                }else{
                    Box(Oak,X-10,X+10,D-13,D+13,H,H+10);
                    Box(Canvas,X-10,X+10,D-13,D+13,H+10,H+13);
                }
            }
            Box(Brass,R-33,R-4,Front-10,Front-8,H,H+11);
            Box(Canvas,R-31,R-6,Front-8,Front-7,H+2,H+9);
        }
    }

    // Two playable interpretations behind the west-facing survey walls. Shop names
    // and interiors are fictional. The threshold follows the grade of each doorway.
    void SulgenRoom(double L,double R,bool Flowers){
        const double Z=Flowers?23.:12.,W=(R-L)/4.;
        const double Door=Flowers?L+W*.5:R-W*.5,Half=.424*W;
        const double Swing=Door+(Flowers?-1.:1.)*(Half-4.);
        // Keep both client and server collision identical. Return the solid plinth
        // below the glazed displays, with a full-height break at the open door.
        Box(Stone,L,R,-660,8,Z-42,Z);
        // The survey drops by up to 12 cm along these two thresholds. Run the
        // slab down into the pavement and bevel both sides within the door bay.
        auto ShopRamp=[&](int Id,double Lift){
            const V Run(0,156,-14);
            const V A(Door-Half,8,Z+Lift),B(Door+Half,8,Z+Lift);
            Face(Id,A,B,B+Run,A+Run,V::UpVector);
            for(double S:{-1.,1.}){
                const V Inner=S<0.?A:B,Outer(Door+S*W*.5,8,Z+Lift-14);
                Face(Id,Inner,Outer,Outer+Run,Inner+Run,V::UpVector);
            }
        };
        ShopRamp(Stone,0.);
        Box(Stone,L,R,-660,-637,Z-3,337);
        Box(Stone,L,R,-637,3,315,334);
        Box(Stone,L,R,-14,5,297,339);
        for(double X:{L+9.,R-9.})Box(Stone,X-9,X+9,-637,3,Z,318);
        for(int I=0;I<2;++I){
            const double A=I?Door+Half:L,B=I?R:Door-Half;
            Block((A+B)*.5,3,145,(B-A)*.5,10,153);
            Box(Stone,A,B,-11,7,-22,64);
        }
        Block(Swing,-69,129,4,70,124);
        if(Flowers){
            Block(1680,-562,Z+50,212,68,50);
            Block(1882,-275,Z+99,61,164,99);
            Block(1445,-82,Z+42,160,58,42);
        }else{
            Block(332,-550,Z+54,264,82,54);
            for(double X:{198.,502.})Block(X,-147,Z+43,105,95,43);
        }
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(Flowers?HonedLimestone:WalnutSeat,L+18,R-18,-637,7,Z+.09,Z+.7);
        ShopRamp(PolishedSill,.98); // same lift as the footway in ShapeLines
        Box(Brass,Door-Half,Door+Half,-8,8,Z+.7,Z+1.2);
        Box(Flowers?AgedLime:PaintedPlaster,L+18,R-18,-637,-632,Z,315);
        Box(Chalk,L+18,R-18,-637,0,309,316);
        for(int I=0;I<4;++I){
            const double X=L+(I+.5)*W;
            for(double S:{-1.,1.}){
                const double Edge=X+S*Half;
                const double Joint=FMath::Max(1.,W*.5-Half);
                Box(WarmAshlar,FMath::Min(Edge,Edge+S*Joint),FMath::Max(Edge,Edge+S*Joint),-11,4,Z,299);
                Box(Flowers?Pine:Bronze,Edge-4,Edge+4,4,18,Z,298);
            }
            Box(Flowers?Pine:Bronze,X-Half,X+Half,-10,16,279,298);
            if(FMath::Abs(X-Door)<1.)continue;
            Box(ClearPane,X-Half+3,X+Half-3,7,8,64,279);
            Box(Brass,X-2,X+2,8,12,64,279);
            Box(Brass,X-Half,X+Half,8,12,237,241);
        }
        // The door leaf is folded against the common wall. Leave its centre clear.
        Box(ShopPane,Swing-2,Swing+2,-135,-2,Z,260);
        for(double Y:{-137.,-2.})Box(Bronze,Swing-4,Swing+4,Y-3,Y+3,Z,265);
        for(double H:{Z+3.,259.})Box(Bronze,Swing-4,Swing+4,-137,0,H,H+6.);
        const double Grip=Swing+(Flowers?9.:-9.);
        Rod(Brass,V(Grip,-119,Z+86),V(Grip,-119,Z+142),2.1,8);
        for(double H:{Z+86.,Z+142.})Rod(Brass,V(Swing,-119,H),V(Grip,-119,H),1.7,5);
        for(double X:{L+173.,R-223.}){
            Rod(Bronze,V(X,-350,309),V(X,-350,241),1.5,5);
            Rod(Flowers?Pine:Oxblood,V(X,-350,241),V(X,-350,221),24.,14);
            Rod(Honey,V(X,-350,221),V(X,-350,218),21.,16);
        }
        Glow(V((L+R)*.5,-303,204),5600.f,514.f,Flowers?4030.f:3120.f,2690.f);
        if(Flowers){
            Box(WalnutSeat,1472,1888,-623,-501,Z,Z+91);
            Box(Chalk,1468,1892,-630,-494,Z+91,Z+97);
            Box(Pine,1490,1806,-632,-625,165,235);
            Letter(TEXT("Sträusse  &  Kränze"),V(1648,-622,200),21,FColor(241,232,207));
            for(double X:{1828.,1931.})for(double Y:{-426.,-124.})
                Rod(Forged,V(X,Y,Z),V(X,Y,Z+194),2.,6);
            // Different silhouettes per row. Tall flowers only on the open top.
            const TCHAR* const Florist[]={
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_10_01.ground_10_01"),
                TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_14_06.flower_14_06"),
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_03.ground_05_03"),
                TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_10_02.flower_10_02")};
            const double FloristHeight[]={34.,19.,39.,57.};
            for(int I=0;I<3;++I){
                const double H=Z+14.+70.*I;
                Box(Oak,1823,1936,-430,-120,H-6,H);
                for(int J=0;J<4;++J){
                    const double Y=-390.+75.*J;
                    Rod(Terracotta,V(1871,Y,H),V(1871,Y,H+21),15.,14);
                    const int Pick=(I==2 && J%2==0)?3:(I*2+J)%3;
                    QuartierProp(Florist[Pick],V(1871,Y,H+19),FloristHeight[Pick],I*69.+J*137.,29.);
                }
            }
            Box(Oak,1285,1605,-140,-24,Z,Z+58);
            for(int I=0;I<3;++I)Herbs(1339+104*I,-73,Z+58,40,23+I);
            Herbs(1682,-563,Z+97,72,551);
        }else{
            Box(Oak,72,592,-630,-474,Z,Z+102);
            Box(HonedLimestone,68,596,-632,-468,Z+102,Z+108);
            Box(Recess,94,568,-630,-623,184,280);
            Letter(TEXT("Espresso     /     Café crème     /     Gipfeli"),V(331,-620,232),18,FColor(244,230,201));
            Box(Alloy,116,259,-588,-516,Z+108,Z+166);
            Box(Oxblood,115,260,-516,-510,Z+144,Z+161);
            for(int I=0;I<5;++I)Rod(Canvas,V(132+27*I,-555,Z+166),V(132+27*I,-555,Z+181),8.,14);
            SulgenCafeDetails(Z+108);
            for(double X:{198.,502.}){
                for(double S:{-1.,1.}){
                    const double U=X+S*84.;
                    Box(WalnutSeat,U-22,U+22,-216,-80,Z,Z+44);
                    Box(Oxblood,U-22,U+22,-216,-80,Z+44,Z+50);
                    Box(Oxblood,U+S*18-4,U+S*18+4,-216,-80,Z+50,Z+91);
                }
                Rod(PowderSteel,V(X,-148,Z),V(X,-148,Z+72),8.,8);
                Box(WarmAshlar,X-49,X+49,-208,-88,Z+72,Z+78);
                for(double S:{-1.,1.})QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X+S*26,-148,Z+78),11.,65.*S,20.);
            }
        }
    }

    // Two actual west-facing Monbijoustrasse frontage segments east of the tram stop.
    // The shop display is fictional. Leave the ticket machine and boarding strip untouched.
    void SulgenauFront(){
        Frame(V(-120759,65414,2040),V(-120520,67371,2040));
        SulgenRoom(0.,918.,false);
        SulgenRoom(918.,Span,true);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        for(int Bay=0;Bay<2;++Bay){
            const double L=Bay?918.:0.,R=Bay?Span:918.,W=(R-L)*.25;
            PlasterSkin(Bay?PaintedPlaster:AgedLime,L,R,3,387,1701,388);
            Box(WarmAshlar,L,R,1,6,297,389);
            for(double Z:{379.,713.,1345.,1669.}){
                Box(WarmAshlar,L,R,4,20,Z,Z+15);
                Box(Zinc,L,R,5,25,Z+14,Z+18);
            }
            for(int J=0;J<4;++J){
                const double X=L+(J+.5)*W;
                for(int K=0;K<4;++K){
                    const double Z=458.+318*K;
                    if(K==0 && J==(Bay?0:3))continue; // shared projecting oriel over the two shops
                    QuartierWindow(X,4,Z,124,196,2,Bay*5+K+J,true);
                    if((J+3*K+Bay)%7==4)Herbs(X,32,Z-1,48,J*8+K);
                    if(J==2 && K==1){
                        Box(PaleStone,X-105,X+105,5,129,Z-26,Z-9);
                        for(int I=-6;I<=6;++I)Rod(Forged,V(X+16*I,124,Z-10),V(X+16*I,124,Z+91),1.6,5);
                        Rod(Forged,V(X-96,124,Z+91),V(X+96,124,Z+91),2.5);
                        for(double D:{-96.,96.}){
                            Rod(Forged,V(X+D,5,Z+91),V(X+D,124,Z+91),2.4);
                            Rod(PowderSteel,V(X+D,12,Z-98),V(X+D,110,Z-26),4.);
                        }
                    }
                }
                const bool Door=J==(Bay?0:3);
                const double Bottom=64.,Half=W*.424;
                if(!Door){
                    // Projected striped shop awning and scalloped edge.
                    for(int K=0;K<6;++K){
                        const double A=X-Half+K*Half/3.,B=A+Half/3.;
                        const int Cloth=K%2?Canvas:Bay?Pine:Oxblood;
                        const V P(A,12,312),Q(B,12,312),D(0,148,-49);
                        Face(Cloth,P,Q,Q+D,P+D,V::UpVector);
                        Face(Cloth,P+D,Q+D,Q+D-V(0,0,15),P+D-V(0,0,15),V::RightVector);
                    }
                    for(double S:{-1.,1.})Rod(Forged,V(X+Half*S,18,209),V(X+Half*S,159,264),2.1,6);
                    Box(GraniteBase,X-Half,X+Half,6,27,-21,Bottom);
                }
            }
            Box(Bay?Pine:Bronze,L+35,R-35,6,23,310,368);
            Letter(Bay?TEXT("BLUMEN   &   PFLANZEN"):TEXT("CAFÉ   SULGENAU"),V((L+R)*.5,24,339),35,FColor(238,224,198));
        }
        // Splayed shop-house bay, three glazed faces above both open portals.
        const V Edge[]={V(683,9,0),V(787,106,0),V(1064,106,0),V(1173,9,0)};
        for(int I=0;I<3;++I){
            const V L=Edge[I],R=Edge[I+1],N=V::CrossProduct(V::UpVector,R-L).GetSafeNormal();
            auto P=[&](double F,double D,double H){return FMath::Lerp(L,R,F)+N*D+V(0,0,H);};
            auto Band=[&](int Id,double D,double Low,double High){
                Face(Id,P(0,D,Low),P(1,D,Low),P(1,D,High),P(0,D,High),N);
            };
            Band(AgedLime,0,392,459);Band(SageMetal,0,655,714);
            Band(FactoryGlass,1,459,655);
            for(double H:{394.,454.,618.,654.,704.}){
                Band(Chalk,3,H,H+7.);
                Rod(Zinc,P(0,5,H),P(1,5,H),2.,6);
            }
            const int CountX=I==1?4:2;
            for(int J=0;J<=CountX;++J){
                const double F=double(J)/CountX;
                Rod(Chalk,P(F,2,456),P(F,2,659),J && J<CountX?3.:5.,6);
            }
        }
        for(double H:{392.,714.}){
            const V Lift(0,0,H);
            Face(H>500.?Zinc:PaintedPlaster,Edge[0]+Lift,Edge[1]+Lift,Edge[2]+Lift,Edge[3]+Lift,H>500.?V::UpVector:-V::UpVector);
        }
        // The rainwater stack follows the shared pier around the oriel.
        for(double H:{383.,725.})Rod(Zinc,V(914,15,H),V(914,119,H),5.,8);
        Rod(Zinc,V(914,119,383),V(914,119,725),5.,8);
        for(double X:{16.,914.,1957.}){
            if(X==914.){
                Rod(Zinc,V(X,15,-15),V(X,15,383),5.);
                Rod(Zinc,V(X,15,725),V(X,15,1699),5.);
            }else Rod(Zinc,V(X,15,-15),V(X,15,1699),5.);
            for(int K=0;K<6;++K){
                const double Y=X==914. && (K==1 || K==2)?119.:15.;
                Rod(Lead,V(X,Y,136+K*268),V(X,Y,141+K*268),6.);
            }
            Wear(V(X+15,5,47),true,59.);
        }
        for(int K=0;K<4;++K){
            const double X=1263.+151*K;
            Rod(Terracotta,V(X,68,15),V(X,68,64-K*4),31.-K,14);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),V(X,68,61-K*4),67+7*K,115*K,105.);
        }
        // Bakery trays against the glass, away from the booths and the door swing.
        for(int I=0;I<3;++I){
            const double X=114.75+229.5*I;
            Box(WalnutSeat,X-82,X+82,-37,3,62,83);
            Box(Canvas,X-76,X+76,-33,2,83,84);
            for(int J=-3;J<=3;++J){
                const V A(X+20.*J,-15,90);
                Rod(I==1?OchreBrick:Honey,A+V(-3,-7,0),A+V(3,7,0),6.5,10);
                for(double D:{-3.,3.})Rod(Canvas,A+V(-4,D,5),A+V(4,D,6),.85,5);
            }
            Box(Brass,X+54,X+75,-3,1,84,96);
            Box(Chalk,X+56,X+73,1,1.5,86,94);
            Patina(TEXT("SillDrip_02"),V(X+57,27,39),62,46,11,.28);
        }
        Cycle(232,68,GreenCedar,-4.17,2.40);
        SulgenStopHouses();
    }

    // Bärengraben. Reuse the original rim, climbing tree and stepped stone coordinates.
    void BaerenDetails(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(V::ZeroVector,V::ForwardVector);
        // A low trough on the flat eastern floor. Measured terrain under this strip < 517.01 m.
        Box(Stone,60418,60658,-17032,-15763,1641,1703);
        for(double X:{60418.,60658.})Box(Stone,X-12,X+12,-17042,-15753,1638,1718);
        for(double Y:{-17032.,-15763.})Box(Stone,60429,60647,Y-10,Y+10,1638,1718);
        if(Draw){
            Box(Ridge,60430,60646,-17021,-15774,1703,1706);
            for(double X:{60418.,60658.}){
                for(int K=0;K<10;++K){
                    const double Y=-17042.+128.9*K;
                    Box(K%3?Grey:Cap,X-13,X+13,Y+1,Y+128,1652,1719);
                }
            }
            // Slightly skewed reflections and separate broken ripple arcs.
            for(int K=0;K<12;++K){
                const double X=60539.+FMath::Sin(K*2.81)*49,Y=-16962.+97.*K;
                for(int J=0;J<6;++J){
                    auto Arc=[&](int I){return V(X+41.*FMath::Cos(.46*I),Y+11.*FMath::Sin(.46*I),1706.41);};
                    Rod(K%3?Copper:Glass,Arc(J),Arc(J+1),.39,4);
                }
            }
            constexpr int Last=UE_ARRAY_COUNT(BearRim)-1;
            for(int I=0;I<Last;++I){
                const V A=BearRim[I],B=BearRim[I+1],T=(B-A).GetSafeNormal2D();
                const V Inside(-T.Y,T.X,0),D=Inside*42.;
                const V L(A.X,A.Y,2136.8),R(B.X,B.Y,2136.8);
                Face(GraniteBase,L,R,R+D,L+D,V::UpVector);
                Face(WarmAshlar,L+D,R+D,R+D-V(0,0,433),L+D-V(0,0,433),Inside);
                for(double Z:{41.,129.,217.,305.}){
                    const V Offset=D+Inside*.72-V(0,0,Z);
                    Rod(I%5?Grey:Thyme,L+Offset,R+Offset,1.,5);
                }
                const V P=FMath::Lerp(L,R,I%2?.61:.41)+D+Inside;
                const double Depth=36.+(I*43)%93;
                Rod(I%4?GraniteBase:Myrtle,P-V(0,0,8),P-V(0,0,Depth),2.+I%3,5);
            }
            Frame(V(60113,-15292,0),V(59069,-15647,0));
            // One fractured bed across the twenty stepped collision solids. Each corner
            // covers the full neighbouring cell, so the old square tops stay buried.
            constexpr int NX=32,NY=22;
            V Bed[NY+1][NX+1];
            for(int J=0;J<=NY;++J)for(int K=0;K<=NX;++K){
                const double W=FMath::Sin(K*2.15+J*3.67),D=FMath::Cos(J*.92-K*1.73);
                const double Y=810.+J*36.+6.*W;
                const double X=187.+K*38.+6.*D+FMath::Max(0.,Y-1200.)*.17*(1.-double(K)/NX);
                double H=1620.;
                for(int R=0;R<4;++R)for(int S=0;S<5;++S){
                    const double U=348.+212.*S+(R%2)*48.,T=983.5+165.*R;
                    const double Z=1798.+47.*FMath::Min(R,3-R)+41.*FMath::Min(S,4-S)+8.*((R+S)%3);
                    const double DX=FMath::Max(0.,FMath::Abs(X-U)-157.);
                    const double DY=FMath::Max(0.,FMath::Abs(Y-T)-131.);
                    H=FMath::Max(H,Z-.64*FMath::Sqrt(DX*DX+DY*DY));
                }
                const bool Rim=K==0 || K==NX || J==0 || J==NY;
                Bed[J][K]=V(X,Y,Rim?1618.:H+11.+5.*W+3.*D);
                if(J && K)Face(GraniteBase,Bed[J-1][K-1],Bed[J-1][K],Bed[J][K],Bed[J][K-1],V::UpVector);
            }
            // Faceted ledges cross cell seams. Bases sit inside the bed. Bounds include
            // rotation via a conservative horizontal circumradius at the trough end.
            const TCHAR* Ledges[]={
                TEXT("/Game/RockEnv_Pack/Meshes/Rocks/SM_Rock_37.SM_Rock_37"),
                TEXT("/Game/RockEnv_Pack/Meshes/Rocks/SM_Rock_39.SM_Rock_39"),
                TEXT("/Game/RockEnv_Pack/Meshes/Rocks/SM_Rock_40.SM_Rock_40"),
                TEXT("/Game/RockEnv_Pack/Meshes/Small_Rocks/SM_Small_Rock_4.SM_Small_Rock_4"),
                TEXT("/Game/RockEnv_Pack/Meshes/Small_Rocks/SM_Small_Rock_6.SM_Small_Rock_6")};
            struct FLedge{int Id,X,Y,Z,H,Yaw,Width;};
            const FLedge Outcrops[]={
                {1,420,979,1817,119,-25,274},{0,684,981,1874,106,144,341},
                {2,959,1001,1863,142,52,295},{1,1200,993,1830,117,-85,246},
                {2,363,1170,1800,133,21,241},{0,601,1207,1891,113,19,310},
                {1,839,1193,1892,110,142,296},{0,1113,1228,1867,109,-30,318},
                {2,1267,1367,1785,140,85,225},{0,468,1442,1850,106,-31,236},
                {1,672,1432,1886,126,68,316},{2,875,1434,1876,157,173,289},
                {1,1089,1483,1832,130,18,290},{4,399,1531,1801,81,94,139},
                {3,566,1533,1808,102,77,126},{4,782,1547,1846,115,44,195},
                {3,985,1527,1850,94,5,133},{4,1251,1543,1761,99,-65,186}};
            for(const auto& L:Outcrops)
                QuartierProp(Ledges[L.Id],V(L.X,L.Y,L.Z),L.H,L.Yaw,L.Width);
            // Local surveyed terrain heights at the foot, independent of rock streaming.
            const TCHAR* Herb[]={
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_01.ground_05_01"),
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_06.ground_05_06")};
            const V Roots[]={
                V(351,815,1679),V(390,846,1680),V(468,795,1678),V(738,847,1681),
                V(807,802,1680),V(1088,847,1708),V(1289,834,1701),V(1331,853,1714),
                V(436,1651,1723),V(513,1640,1717),V(622,1603,1692),V(847,1650,1702),
                V(895,1617,1713),V(1172,1630,1758),V(1264,1625,1790),V(1328,1572,1795),
                V(1398,1454,1786),V(1408,1343,1790)};
            int N=0;
            for(V P:Roots){
                QuartierProp(Herb[N%3],P-V(0,0,9),37.+(N*23)%52,N*137.5,87.+(N*31)%62);
                ++N;
            }
        }
        // Altes Tramdepot. Set tables on the existing level terrace, not the slope below it.
        Frame(V(60879,-12444,2150),V(59744,-12751,2150));
        for(int I=0;I<5;++I){
            const double X=I<2?1485.:I<4?1308.:1153.,Y=-1290.-I*622.;
            Block(X,Y,74,85,34,38);
            if(!Draw)continue;
            Rod(Forged,V(X,Y,38),V(X,Y,44),33.,14);
            Rod(PowderSteel,V(X,Y,44),V(X,Y,109),5.1,8);
            Rod(WalnutSeat,V(X,Y,109),V(X,Y,114),42.,22);
            for(double S:{-1.,1.}){
                const double K=X+64*S;
                for(double E:{-16.,16.})for(double F:{-16.,16.})Rod(Forged,V(K+E*1.17,Y+F*1.17,38),V(K+E,Y+F,81),1.8,6);
                for(int J=0;J<4;++J)Box(WalnutSeat,K-21,K+21,Y-19+10*J,Y-10+10*J,81,85);
                for(double F:{-17.,17.})Rod(Forged,V(K+S*16,Y+F,81),V(K+S*23,Y+F,124),1.65,6);
                Box(WalnutSeat,K+21*S-2,K+21*S+2,Y-20,Y+20,107,122);
            }
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X+21,Y-8,114),11.,I*52.);
            if(I%2==0)QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X-16,Y,114),4.,I*7.,27.);
        }
    }
#endif
