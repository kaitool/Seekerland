// Inside SLRegion::FGrid. Clip the courtyard and gravel margins to the same
// triangles as the survey. No independent plane to float above the footpath.
template<class TPaint>
static void DZGartenBelag(TPaint& Draw,double Length,double Left,double Right,
                          double Low,double High,bool Court,double Entry=0.,double Exit=0.)
{
    if(Court){
        if(High<0. || Low>998.)return;
        Draw(3,0.,Length,0.,985.);
        Draw(8,0.,Length,8.,144.);
        Draw(8,0.,1330.,144.,899.);
        Draw(6,0.,Length,913.,981.);
        Draw(1,0.,Length,899.,913.);
        Draw(7,0.,Length,898.,900.);
        Draw(7,0.,Length,912.,914.);
        for(double U=0.;U<Length;U+=87.){
            if(U<Left-4. || U>Right+4.)continue;
            Draw(1,U,U+1.25,10.,144.);
            Draw(1,U,U+1.25,914.,981.);
        }
        if(High>898. && Low<914.){
            for(double U=0.;U<Length-2.;U+=12.)
                if(U>=Left-4. && U<=Right+4.)
                    Draw(2,U,U+2.,901.,911.);
        }
        for(double V=274.;V<899.;V+=130.)
            Draw(1,0.,1330.,V,V+1.);
        for(double U=173.;U<1330.;U+=173.)
            Draw(1,U,U+1.,145.,898.);
        Draw(3,Length,Length+350.,414.,660.);
        return;
    }
    // Compact river gravel, worn edges and isolated dark/lime chips.
    Draw(11,0.,Length,-126.,126.);
    Draw(6,0.,Length,126.,139.);
    Draw(1,0.,Length,124.,126.);
    const int End=FMath::FloorToInt(Length/9.);
    const int First=FMath::Max(0,FMath::FloorToInt((Left-125.)/9.));
    const int Last=FMath::Min(End,FMath::CeilToInt((Right+125.)/9.));
    for(int I=First;I<Last;++I){
        // Replace one chip out of four with a stretch of broken shoulder.
        // Account for the road mitre so adjacent runs share both endpoints.
        if((I&3)==0){
            const int Pieces=(End+3)/4, Part=I/4;
            auto Offset=[&](int K){
                return K==0 || K==Pieces?148.:
                    148.+5.*FMath::Sin(K*2.25+Length*.01)+2.*FMath::Sin(K*4.76);
            };
            if(Low<=-126. && High>=-155.){
                const double A=Length*Part/Pieces,B=Length*(Part+1)/Pieces;
                const double P0=Offset(Part),P1=Offset(Part+1);
                const double X0=A+P0*FMath::Lerp(-Entry,Exit,A/Length);
                const double X1=B+P1*FMath::Lerp(-Entry,Exit,B/Length);
                const double M=(P1-P0)/FMath::Max(1.,X1-X0);
                Draw(3,A,B,-P0+M*X0,-126.,M,-M);
            }
            continue;
        }
        FRandomStream R(73117+I*7919+FMath::RoundToInt(Length)*13);
        const double U=I*9.+R.FRandRange(.3f,4.8f);
        const double D=R.FRandRange(-121.f,121.f);
        const double Radius=R.FRandRange(.55f,1.8f);
        const double Lean=R.FRandRange(-.65f,.65f);
        const double Half=Radius*.59;
        if(U+Radius<Length && D>=Low-3. && D<=High+3.)
            Draw(I%5?5:1,U,U+Radius,D-Half+Lean*U,D+Half+Lean*U,Lean);
        if(I%10==2 && U+1.2<Length)
            Draw(1,U,U+1.2,126.,139.);
    }
}

static void DZGartenWiese(UProceduralMeshComponent* Mesh,const FVector& O,
                          UStaticMesh** SpeciesMesh,TArray<FTransform>* Groups,
                          const TCHAR* const* Paths)
{
    if(O.X!=-63000. || O.Y!=63000.)return;
    const auto* Ground=Mesh->GetProcMeshSection(0);
    if(!Ground)return;
    // Reuse resident foliage. Never force the asset streamer to flush on entry.
    for(int Id:{8,9})if(!SpeciesMesh[Id])SpeciesMesh[Id]=FindObject<UStaticMesh>(nullptr,Paths[Id]);
    if(!SpeciesMesh[8])SpeciesMesh[8]=FindObject<UStaticMesh>(nullptr,
        TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_05.ground_05_05"));
    if(!SpeciesMesh[8] && !SpeciesMesh[9])return;
    const auto& Vert=Ground->ProcVertexBuffer;
    const auto& Index=Ground->ProcIndexBuffer;
    const FVector Along=FVector(1709.,275.,0.).GetSafeNormal();
    const FVector Out(-Along.Y,Along.X,0.);
    const FVector Factory(-58290.,67334.,0.);
    int Added=0;
    for(int J=0;J+2<Index.Num() && Added<210;J+=3){
        const FVector A=Vert[Index[J]].Position;
        const FVector B=Vert[Index[J+1]].Position;
        const FVector C=Vert[Index[J+2]].Position;
        const FVector E=A+O;
        if(E.X< -61500. || E.X> -54500. || E.Y<67100. || E.Y>72800.)continue;
        const FVector AB=B-A,AC=C-A;
        FVector Normal=FVector::CrossProduct(AB,AC);
        const double Area2=FMath::Abs(Normal.Z);
        if(Area2<1.)continue;
        Normal.Normalize();
        if(Normal.Z<0.)Normal=-Normal;
        if(Normal.Z<.94)continue;
        FRandomStream R(16433+J*17);
        const int N=FMath::Min(75,FMath::FloorToInt(Area2/20000.+R.FRand()));
        for(int K=0;K<N && Added<210;++K){
            double S=R.FRand(),T=R.FRand();
            if(S+T>1.){S=1.-S;T=1.-T;}
            const FVector Q=A+AB*S+AC*T;
            const FVector Point=O+Q;
            const FVector Delta=Point-Factory;
            const double U=Delta|Along,V0=Delta|Out;
            if(U< -2080. || U>2550. || V0<1140. || V0>3890. || Point.X> -55700.)continue;
            const double Patch=FMath::Sin(U*.017)*FMath::Cos(V0*.021)+.52*FMath::Cos((U+V0)*.008);
            if(Patch<.55 || InRoad(Point,62.))continue;
            int Type=R.FRand()<.19f?8:9;
            if(!SpeciesMesh[Type])Type=Type==8?9:8;
            if(!SpeciesMesh[Type])continue;
            const double Size=R.FRandRange(.37f,.72f);
            const double Height=Size*R.FRandRange(.40f,.67f);
            const double Base=SpeciesMesh[Type]->GetBoundingBox().Min.Z*Height+1.1;
            const FQuat Spin(FVector::UpVector,R.FRand()*2.*PI);
            const FQuat Tilt=FQuat::FindBetweenNormals(FVector::UpVector,Normal);
            Groups[Type].Emplace(Tilt*Spin,Q-FVector(0,0,Base),FVector(Size,Size,Height));
            ++Added;
        }
    }
    UE_LOG(LogTemp,Display,TEXT("SL_DZ_MEADOW low=%d"),Added);
}
