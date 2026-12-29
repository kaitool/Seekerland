// Included inside FBuilder. All decoration stays in the existing street batches.
// Each bay has two intersecting barrels with four diagonal groins. Match both
// boundary curves between houses, even when neighbouring parcels differ in width.
    void KramVaults(int32 N,int32 Style)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const double Bay=Span/N;
        const int32 Finish=Style%4?PaintedPlaster:WornPlaster;
        constexpr double T[]={.0,.38,.71,.92,1.}, Z[]={358.,353.,338.,317.,302.};
        for(int32 J=0;J<N;++J){
            const double Mid=(J+.5)*Bay;
            auto Q=[&](double U,double D,double H){return V(Mid+.5*Bay*U,84.5*(1.+D),H);};
            // Split at the groin, not across it. The last strip on each flank
            // tapers to a point, bury the last millimetre in the stone pier.
            for(int32 K=1;K<5;++K){
                const double B=T[K-1],C=T[K],H=Z[K-1],I=Z[K];
                const double Edge=K==4?1.001:1.;
                for(double S:{-1.,1.})for(double D:{-1.,1.}){
                    Face(Finish,Q(S*B,D,H),Q(S*B,D*B,H),Q(S*C,D*C,I),Q(S*C,D*Edge,I),-V::UpVector);
                    Face(Finish,Q(S*B,D*B,H),Q(S,D*B,H),Q(S*Edge,D*C,I),Q(S*C,D*C,I),-V::UpVector);
                }
            }
            Face(WarmAshlar,Q(-1,-1,290),Q(1,-1,290),Q(1,-1,384),Q(-1,-1,384),V::RightVector);
        }
        for(int32 J=0;J<=N;++J){
            const double Mid=J*Bay+(J==0?4.:J==N?-4.:0.);
            const double L=FMath::Max(0.,Mid-23.),R=FMath::Min(Span,Mid+23.);
            const double Top=33.7+PlinthRise(J,N);
            Face(GraniteBase,V(L-5,228.9,-51),V(R+5,228.9,-51),V(R+5,228.9,Top),V(L-5,228.9,Top),V::RightVector);
            for(int32 K=1;K<5;++K){
                const double H=42.+33.*K+((Style+K)%3-1)*1.6;
                Face(Grey,V(L,223,H),V(R,223,H),V(R,223,H+1.05),V(L,223,H+1.05),V::RightVector);
                Face(PaleStone,V(L,223,H+1.05),V(R,223,H+1.05),V(R,222,H+1.95),V(L,222,H+1.95),V(0,1,1));
                for(double S:{-1.,1.}){
                    if((J==0 && S<0.) || (J==N && S>0.))continue;
                    const double U=(S<0.?L:R)+S*.65;
                    Face(Grey,V(U,169,H),V(U,222,H),V(U,222,H+1.05),V(U,169,H+1.05),V(S,0,0));
                }
            }
        }
    }

    struct FDressWindow { int32 Columns; double Step,Mid,SillHeight; };
    FDressWindow DressWindow(int32 Style,double E) const
    {
        const int32 Cols=FMath::Max(2,FMath::RoundToInt32(Span/(Style%2?248.:221.)));
        const double Pitch=Span/Cols,BaseZ=379.+Style%3*9.;
        const double Sill=BaseZ+.25*(E-41.-BaseZ)/(E>1240.?3.:2.);
        // House already puts planter boxes on even windows on some parcels.
        const int32 Index=Style%3==1?Cols/2:((Cols/2-1)/2)*2+1;
        const double M=(Index+.5)*Pitch;
        return {Cols,Pitch,M,Sill};
    }

    static bool HasWindowBox(int32 Anchor)
    {
        switch(Anchor){
        case -21441:case -15420:case -12145:case -7832:case -1866:case 245:
        case 5057:case 10771:case 13753:case 15659:case 19120:
            return true;
        default:return false;
        }
    }

    void KramStreetDress(double Anchor,int32 Style,double E)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const auto [Cols,Pitch,M,Sill]=DressWindow(Style,E);
        if(HasWindowBox(int32(Anchor))){
            Herbs(M,253,Sill-2.,FMath::Min(46.,.2*Pitch),int32(FMath::Abs(Anchor)));
            return;
        }
        switch(int32(Anchor)){
        case -17418:case -10742:case -7204:case -3182:case 973:case 8501:case 13038:case 16398:
            Blinds(Cols,true,E,Style);
            break;
        case -16104:case -13712:case -7030:case -3738:case 2688:case 7281:case 12041:case 17497:{
            const double W=FMath::Min(55.5,.205*Pitch)+6.;
            for(double Z:{Sill+5.,Sill+43.})Rod(Forged,V(M-W,249,Z),V(M+W,249,Z),1.5,6);
            for(double X:{M-W,M+W})Rod(Forged,V(X,239,Sill+43.),V(X,249,Sill+43.),1.6,6);
            for(int K=-3;K<=3;++K){
                const double X=M+K*W/3.;
                Rod(Forged,V(X,249,Sill-3.),V(X,249,Sill+43.),1.,5);
                if(K%2==0)for(double S:{-1.,1.})for(double D:{-1.,1.})
                    Rod(Brass,V(X,250,Sill+24.+D*11.),V(X+S*6.,250,Sill+24.),1.15,5);
            }
            break;}
        default:break;
        }
    }
