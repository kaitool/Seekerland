    // Sandrainstrasse 25. The two west pockets open into a broad east run.
    // Plan from the overhead skatepark view and the Sportamt court photo.
    // X,Y below are centimetres in the 30 m survey patch, not in the facade.
    void GasSkate()
    {
        Frame(V(-71572,91601,0),V(-68719,91504,0));
        using FPlanPoint=FVector2D;
        auto SkateLocal=[&](double X,double Y,double Z){
            const V Q=V(X-73200.,Y+94200.,Z)-Origin;
            return V(Q|Along,Q|Out,Z);
        };
        const FPlanPoint RimPlan[]={
            {2465.,1485.},{2435.,1680.},{2325.,1780.},{2160.,1815.},{1820.,1900.},
            {1685.,1900.},{1590.,1855.},{1505.,1735.},{1465.,1720.},{1440.,1780.},
            {1430.,1865.},{1400.,1985.},{1330.,2060.},{1215.,2095.},{1100.,2085.},
            {1000.,2045.},{925.,1975.},{890.,1865.},{900.,1780.},{955.,1655.},
            {945.,1565.},{895.,1485.},{710.,1375.},{570.,1275.},{495.,1170.},
            {460.,1045.},{485.,895.},{540.,790.},{640.,710.},{765.,675.},
            {890.,690.},{1010.,740.},{1265.,995.},{1705.,865.},{2045.,785.},
            {2180.,810.},{2270.,875.},{2325.,985.},{2370.,1150.}};
        constexpr int RimCount=UE_ARRAY_COUNT(RimPlan);
        auto EdgeDistance=[&](FPlanPoint P){
            bool Inside=false;
            double D2=1.e8;
            for(int J=0;J<RimCount;++J){
                const FPlanPoint A=RimPlan[J],B=RimPlan[(J+1)%RimCount],D=B-A;
                const double T=FMath::Clamp(FPlanPoint::DotProduct(P-A,D)/D.SizeSquared(),0.,1.);
                D2=FMath::Min(D2,(P-A-T*D).SizeSquared());
                if((A.Y>P.Y)!=(B.Y>P.Y) && P.X<A.X+D.X*(P.Y-A.Y)/D.Y)Inside=!Inside;
            }
            return FMath::Sqrt(D2)*(Inside?-1.:1.);
        };
        // The twenty boundary posts remain untouched. Mirror the surveyed
        // SW-NE split diagonals, including the capped nodes inside the cut.
        const double TerrainZ[36]={
            293,287,285,287,329,361, 317,342,342,342,342,333,
            379,342,342,342,342,357, 452,342,342,342,342,399,
            364,342,342,342,332,325, 351,336,332,342,342,323};
        auto SampleZ=[](const double* H,int Pitch,double X,double Y){
            const int I=FMath::Clamp(int(X),0,Pitch-2),J=FMath::Clamp(int(Y),0,Pitch-2);
            const double U=X-I,W=Y-J;
            const double* A=H+I+Pitch*J;
            if(U+W<=1.)return A[0]*(1.-U-W)+U*A[1]+W*A[Pitch];
            return A[Pitch+1]*(U+W-1.)+A[1]*(1.-W)+A[Pitch]*(1.-U);
        };
        constexpr int Stride=61,Size=Stride*Stride;
        TArray<double> H,Fill;
        H.Reserve(Size);Fill.Reserve(Size);
        for(int J=0;J<Stride;++J)for(int I=0;I<Stride;++I){
            const double X=50.*I,Y=50.*J,D=EdgeDistance(FPlanPoint(X,Y));
            const double Edge=FMath::Min(FMath::Min(X,3000.-X),FMath::Min(Y,3000.-Y));
            const double Ground=SampleZ(TerrainZ,6,X/600.,Y/600.);
            // A longer transition on the SE run provides an exit on foot.
            const double ExitWeight=(1.-FMath::SmoothStep(90.,460.,FMath::Abs(X-1850.)))*FMath::SmoothStep(1280.,1700.,Y);
            const double T=FMath::Clamp(1.+D/(211.+144.*ExitWeight),0.,1.);
            const double Crest=491.+45.*FMath::SmoothStep(1810.,2410.,X)*FMath::SmoothStep(600.,1080.,Y);
            const double BowlZ=FMath::Lerp(355.+.003*Y,Crest,T*T);
            const double Blend=FMath::SmoothStep(0.,480.,Edge)*(1.-FMath::SmoothStep(195.,760.,D));
            const double Bank=FMath::Lerp(Ground,BowlZ,Blend);
            const double StepWeight=(1.-FMath::SmoothStep(176.,390.,FMath::Abs(X-1470.)))*(1.-FMath::SmoothStep(530.,790.,Y));
            const double Flight=FMath::Lerp(SampleZ(TerrainZ,6,X/600.,0.),491.,FMath::Min(Y/528.,1.));
            const double Z=FMath::Max(Ground,FMath::Lerp(Bank,Flight,StepWeight));
            H.Add(Z);Fill.Add(Z-Ground);
        }
        const bool DrawBowl=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // Share vertices across curved transitions; only Slate cooks collision.
        for(int Layer=0;Layer<(DrawBowl?2:1);++Layer){
            auto& K=Parts[Layer?Concrete:Slate];
            const int32 Start=K.P.Num();
            K.P.Reserve(Start+Size);K.N.Reserve(Start+Size);
            K.UV.Reserve(Start+Size);K.T.Reserve(Start+Size);
            K.I.Reserve(K.I.Num()+6*(Stride-1)*(Stride-1));
            for(int J=0;J<Stride;++J)for(int I=0;I<Stride;++I){
                const int N=J*Stride+I;
                const double GX=(H[N+(I<Stride-1)]-H[N-(I>0)])/(I && I<Stride-1?100.:50.);
                const double GY=(H[N+(J<Stride-1)*Stride]-H[N-(J>0)*Stride])/(J && J<Stride-1?100.:50.);
                K.P.Add(At(SkateLocal(I*50.,J*50.,H[N]+(Layer?.72:0.))));
                K.N.Add(V(-GX,-GY,1.).GetSafeNormal());
                K.T.Emplace(V(1.,0.,GX).GetSafeNormal(),false);
                K.UV.Emplace(I*(50./260.),J*(50./260.));
                if(I==Stride-1 || J==Stride-1)continue;
                if(Fill[N]+Fill[N+1]+Fill[N+Stride]+Fill[N+Stride+1]<.15)continue;
                const int32 A=Start+N;
                K.I.Append({A,A+Stride,A+1,A+1,A+Stride,A+Stride+1});
            }
        }
        // North flight faces the venue. Stay inside D >= 2460, down to
        // the last nosing. The shoulders remain open on either side.
        for(int J=0;J<12;++J){
            const double Y=44.*J,Z=307.+J*17.;
            const V A=SkateLocal(1340.,Y,Z),B=SkateLocal(1600.,Y,Z);
            const V C=SkateLocal(1600.,Y+44.,Z),D=SkateLocal(1340.,Y+44.,Z);
            const V Drop(0.,0.,29.);
            Face(Stone,A,B,C,D,V::UpVector);
            Face(Stone,A,B,B-Drop,A-Drop,A-D);
            Face(Stone,A,D,D-Drop,A-Drop,A-B);
            Face(Stone,B,C,C-Drop,B-Drop,B-A);
            if(J==11)Face(Stone,C,D,D-Drop,C-Drop,C-B);
            if(DrawBowl)Rod(Zinc,A,B,1.65,6);
        }
        if(!DrawBowl)return;
        auto Skin=[&](FPlanPoint P,double Lift){
            return SkateLocal(P.X,P.Y,SampleZ(H.GetData(),Stride,P.X/50.,P.Y/50.)+Lift);
        };
        // Narrow steel coping follows the built triangles, including the
        // pinched neck. Leave the walk-in route without projecting steel.
        for(int J=0;J<RimCount;++J){
            const FPlanPoint A=RimPlan[J],B=RimPlan[(J+1)%RimCount];
            if(A.Y>1760. && A.X>1660. && A.X<2200.)continue;
            const int Steps=FMath::CeilToInt32((B-A).Size()/19.);
            for(int K=0;K<Steps;++K)
                Rod(K?Zinc:Graphite,Skin(A+(B-A)*(double(K)/Steps),2.5),
                    Skin(A+(B-A)*((K+1.)/Steps),2.5),3.6,6);
        }
        // Paint ribbons hug the same triangulation as the wheels. No extra
        // actors, decals, brand textures or geometry crossing the run.
        auto InkLine=[&](FPlanPoint A,FPlanPoint B,double Width,double Lift,int Mat){
            const FPlanPoint D=B-A;
            const FPlanPoint Side=FPlanPoint(-D.Y,D.X)*(Width/D.Size());
            const int Pieces=FMath::Max(1,FMath::CeilToInt32(D.Size()/11.));
            for(int K=0;K<Pieces;++K){
                const FPlanPoint P=A+D*(double(K)/Pieces),Q=A+D*((K+1.)/Pieces);
                Face(Mat,Skin(P-Side,Lift),Skin(P+Side,Lift),Skin(Q+Side,Lift),Skin(Q-Side,Lift),V::UpVector);
            }
        };
        // Three tilted, hand-drawn letters on the straight east bank.
        const FPlanPoint Strokes[]={
            {75,96},{57,113},{18,104},{1,69},{6,25},{25,2},{72,8},{80,58},{43,55},
            {93,0},{140,113},{171,0},{158,44},{115,44},
            {189,15},{219,0},{262,17},{261,44},{205,63},{201,93},{225,114},{263,99}};
        for(int Pass=0;Pass<2;++Pass)for(int J=1;J<int(UE_ARRAY_COUNT(Strokes));++J){
            if(J==9 || J==14)continue;
            auto OnBank=[](FPlanPoint P){
                return FPlanPoint(2256.+.93*P.Y+.17*P.X,1160.+P.X*1.36-.16*P.Y);
            };
            InkLine(OnBank(Strokes[J-1]),OnBank(Strokes[J]),Pass?5.:10.,Pass?3.6:1.9,Pass?RailShade:Graphite);
        }
        // Flared bubble outlines on opposite walls, echoing the layered
        // pink, violet and turquoise throw-ups in the city photographs.
        for(int Group=0;Group<3;++Group){
            const FPlanPoint Centre=Group==0?FPlanPoint(756,786):Group==1?FPlanPoint(1188,1994):FPlanPoint(1802,927);
            const int Colour=Group==0?Copper:Group==1?Vermilion:RailBlue;
            for(int J=-1;J<=1;++J){
                auto Swirl=[&](int K){
                    const double A=K*PI/7.;
                    return Centre+FPlanPoint(J*78.+50.*FMath::Cos(A)+16.*FMath::Sin(A),
                        (J?45.:61.)*FMath::Sin(A)-(Group==2?18.:6.)*J);
                };
                for(int K=0;K<14;++K){
                    InkLine(Swirl(K),Swirl(K+1),7.5,2.,Graphite);
                    InkLine(Swirl(K),Swirl(K+1),4.2,3.6,Colour);
                }
                InkLine(Swirl(2),Swirl(4),1.6,4.6,Canvas);
            }
        }
        FRandomStream Rubber(91725);
        for(int J=0;J<58;++J){
            const FPlanPoint A(Rubber.FRandRange(1070.f,1990.f),Rubber.FRandRange(1075.f,1540.f));
            const FPlanPoint Drift(Rubber.FRandRange(18.f,85.f),Rubber.FRandRange(-23.f,28.f));
            InkLine(A,A+Drift,.57,1.01+.013*J,J%3?Grey:Lead);
        }
    }
