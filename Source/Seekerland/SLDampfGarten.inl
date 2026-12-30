// A tapered split in an existing slab. Each break follows both halves of
// the ground mesh, including on the sloping side of the service threshold.
// The two Y planes in ShapeLines use different coefficients for the taper.
template<class TPaint>
static void DZSlabSplit(TPaint& Draw,double Left,double Right,double Low,double High,
                        double X0,double Y0,double Direction,int Seed)
{
    if(Right<X0 || Left>X0+89. || High<Y0-85. || Low>Y0+85.)return;
    FRandomStream Mark(16337+Seed*619);
    double A=X0,B=Y0;
    for(int I=0;I<6;++I){
        const double W=Mark.FRandRange(7.f,14.f),Slope=Direction*Mark.FRandRange(-.26f,.92f);
        const double Thick=.85-I*.105;
        Draw(1,A,A+W,B-Slope*A,B+Thick-(Slope-.105/W)*A,-Slope,.105/W);
        if(I==1 || I==4){
            const double Split=-Direction*.61;
            Draw(1,A,A+13.,B-Split*A,B+.48-(Split-.025)*A,-Split,.025);
        }
        A+=W;B+=W*Slope;
    }
}

// Inside SLRegion::FGrid. Clip the courtyard and gravel margins to the same
// triangles as the survey. No independent plane to float above the footpath.
template<class TPaint>
static void DZGartenBelag(TPaint& Draw,double Length,double Left,double Right,
                          double Low,double High,bool Court,double Entry=0.,double Exit=0.)
{
    if(Court){
        if(High<0. || Low>998.)return;
        Draw(3,0.,Length,0.,985.);
        // West door aligns with -92.1 in this longer garden frame.
        // Continue the existing paving beneath the planters, then inset a grate.
        Draw(3,-509.,0.,0.,985.);
        Draw(8,-485.,0.,8.,414.);
        Draw(7,-199.,15.,30.,334.);
        for(double U=-194.;U<15.;U+=7.)Draw(2,U,U+1.4,30.,334.);
        for(double V0:{35.,184.,328.})Draw(2,-199.,15.,V0,V0+3.);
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
        // The terrace is paved in two campaigns. Irregular repair corners
        // stop short of the drain. Keep the upper surface flush across joints.
        for(int Row=0;Row<5;++Row){
            const double B=145.+Row*130.;
            if(Low>B+130. || High<B)continue;
            for(int Col=0;Col<7;++Col){
                const double A=Col*173.;
                if(Left>A+173. || Right<A)continue;
                const int Index=Row*7+Col;
                if(Index==5 || Index==15 || Index==23){
                    const double U=A+1.5,V1=B+1.4;
                    Draw(6,U,U+67.,V1,V1+43.+.28*U,0.,.28);
                    Draw(1,U,U+67.,V1+43.+.28*U,V1+44.+.28*U,.28);
                    Draw(1,U+66.,U+67.,V1,V1+25.);
                }else if(Index%6==2){
                    DZSlabSplit(Draw,Left,Right,Low,High,A+1.,B+59.,Col%2?-1.:1.,Index);
                }
                // Exposed aggregate clusters around chipped joints.
                FRandomStream Pits(7009+Index*281);
                const double Notch=Pits.FRandRange(14.f,117.f);
                for(int Pit=0;Pit<5;++Pit){
                    const double U=A+Pits.FRandRange(1.6f,14.f);
                    const double D=B+Notch+Pits.FRandRange(-8.f,8.f);
                    const double R=Pits.FRandRange(1.1f,3.4f);
                    Draw(Pit==0?1:9,U,U+R,D+.26*U,D+.26*U+.39*R,.26);
                }
            }
        }
        Draw(3,Length,Length+190.,145.,414.);
        Draw(6,Length,Length+190.,395.,414.);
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

// Break the paving on alternating courses. Clip the three iron grates and
// the aggregate margin to the same ground triangles as the riverside path.
template<class TPaint>
static void DZAareBelag(TPaint& Draw,double Length,double Left,double Right,double Low,double High)
{
    if(High<0. || Low>304. || Right<0. || Left>Length)return;
    Draw(11,0.,Length,0.,28.);
    Draw(8,0.,Length,28.,268.);
    Draw(6,0.,Length,268.,304.);
    Draw(7,0.,Length,267.,269.);
    for(int J=0;J<3;++J){
        const double D=28.+J*80.;
        if(Low>D+80. || High<D)continue;
        Draw(6,0.,Length,D,D+1.15);
        for(double U=J%2?64.:128.;U<Length-2.;U+=128.)
            if(U+1.2>=Left && U<=Right)Draw(6,U,U+1.2,D+1.15,D+80.);
    }
    for(double X:{57.,706.,Length-103.}){
        if(Right<X-16. || Left>X+16. || Low>69. || High<26.)continue;
        Draw(1,X-16.,X+16.,26.,69.);
        // Galvanised perimeter straps follow the receiver, just like the bars.
        for(double D:{26.,66.})Draw(2,X-17.,X+17.,D,D+2.4);
        for(double U:{X-16.,X+14.})Draw(2,U,U+2.,28.,66.);
        for(int J=0;J<7;++J)Draw(2,X-14.,X+14.,29.+5.7*J,31.+5.7*J);
    }
    for(double X:{710.,1635.,2635.})
        DZSlabSplit(Draw,Left,Right,Low,High,X,108.,X==1635.?-1.:1.,int(X));
    for(double X:{359.,1080.,1441.,1801.,2162.,2522.,2882.}){
        if(Right<X-24. || Left>X+24. || Low>27.)continue;
        Draw(6,X-24.,X+24.,0.,27.);
        Draw(7,X-18.,X+18.,25.,26.4);
    }
}

// The wing projects 159 cm in front of the entrance. Run the paving to its
// wall, then tie the concrete forecourt into the setts at the approach.
template<class TPaint>
static void DZWestBelag(TPaint& Draw,double Length,double Left,double Right,double Low,double High)
{
    if(High< -620. || Low>1224. || Left>Length || Right<0.)return;
    if(Left<=532.){
        Draw(8,0.,532.,-620.,161.);
        Draw(8,159.,532.,161.,1224.);
        Draw(6,527.,532.,-620.,1224.);
        for(double Y0=-576.;Y0<1220.;Y0+=128.){
            if(Y0+1.<Low || Y0>High)continue;
            Draw(1,Y0<161.?14.:164.,499.,Y0,Y0+1.);
            if(Y0>165. || Y0< -166.)Draw(1,499.,527.,Y0,Y0+1.);
        }
        for(double X0=174.;X0<526.;X0+=174.)Draw(1,X0,X0+1.,-620.,1224.);
        DZSlabSplit(Draw,Left,Right,Low,High,294.,-64.,1.,53);
        DZSlabSplit(Draw,Left,Right,Low,High,177.,704.,-1.,43);
        Draw(1,499.,516.,-166.,165.);
        if(Right>=499. && Left<=516.)
            for(double Y0=-162.;Y0<160.;Y0+=11.)Draw(2,501.,514.,Y0,Y0+2.);
    }
    Draw(6,532.,Length,-244.,191.);
    // Letterbox-sized setts at the two margins, in the same plane as the route.
    for(double Edge:{-244.,173.}){
        Draw(1,532.,Length,Edge+8.,Edge+9.2);
        for(double U=546.;U<Length-2.;U+=41.)
            if(U+1.2>=Left && U<=Right)Draw(7,U,U+1.2,Edge,Edge+8.);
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
    for(int Id:{8,9,10})if(!SpeciesMesh[Id])SpeciesMesh[Id]=FindObject<UStaticMesh>(nullptr,Paths[Id]);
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
            // Low, trampled margins, taller species in the sheltered tufts.
            const double Swale=FMath::Sin(.0081*U+.0037*V0)+.31*FMath::Cos(.014*V0);
            const double Density=Patch+.17*Swale;
            if(Density<.55 || InRoad(Point,62.))continue;
            int Type=R.FRand()<.19f?8:9;
            if(!SpeciesMesh[Type])Type=Type==8?9:8;
            if(!SpeciesMesh[Type])continue;
            const double Shelter=FMath::SmoothStep(.55,1.32,Density);
            if(SpeciesMesh[10] && Swale>.63 && Shelter>.33 && (J/3+K)%4==1)Type=10;
            const double Size=R.FRandRange(.36f,.57f)+.19*Shelter;
            const double Height=Size*(R.FRandRange(.33f,.53f)+.19*Shelter);
            const double Base=SpeciesMesh[Type]->GetBoundingBox().Min.Z*Height+1.1;
            const FQuat Spin(FVector::UpVector,R.FRand()*2.*PI);
            const FQuat Tilt=FQuat::FindBetweenNormals(FVector::UpVector,Normal);
            Groups[Type].Emplace(Tilt*Spin,Q-FVector(0,0,Base),FVector(Size,Size,Height));
            ++Added;
        }
    }
    UE_LOG(LogTemp,Display,TEXT("SL_DZ_MEADOW low=%d"),Added);
}
