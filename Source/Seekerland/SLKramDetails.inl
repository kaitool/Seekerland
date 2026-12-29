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
        if(Anchor==4498. || Anchor==2597. || Anchor==8501. || Anchor==12082.){
            Box(Forged,28,40,220,232,599,644);
            Rod(Forged,V(34,229,605),V(34,287,631),1.6,5);
            Banner(34,228,622.);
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

    // At Kreuzgasse the two survey edges are collinear to within 6 mm.
    // Continue the coursing through their join instead of restarting at the lot seam.
    void KreuzgasseWest(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(4267,-19124,0),V(4463,-17044,0));
        auto Panel=[&](int M,double L,double R,double D,double Z,double H){
            Face(M,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        PlasterSkin(WornPlaster,3,Span-3,3,3310,4670,3370);
        for(double U:{38.,Span-38.}){
            Box(WarmAshlar,U-33,U+33,2,15,3310,4630);
            for(int K=0;K<24;++K)Panel(K%3?Cap:PaleStone,U-32,U+32,16,3383.+K*51.,3432.+K*51.);
        }
        for(double Z:{3736.,4133.,4495.,4636.}){
            Box(WarmAshlar,2,Span-2,2,22,Z-12,Z);
            Box(PaleStone,1,Span-1,3,30,Z,Z+6);
        }
        Box(GraniteBase,1,Span-1,3,39,4660,4674);
        const double Step=(Span-148.)/6.;
        for(int I=0;I<6;++I){
            const double C=74.+Step*(I+.5);
            Panel(Graphite,C-42,C+42,7,4534,4600);
            for(int K=0;K<6;++K)Panel(Lamella,C-40,C+40,10,4537.+K*10.,4542.+K*10.);
            for(int F=0;F<2;++F){
                const double Z=F?4220.:3825.,H=F?4418.:4049.;
                Panel(Recess,C-102,C+102,6,Z-4,H+3);
                for(double S:{-1.,1.}){
                    const double M=C+49.*S,U=C+103.*S;
                    Panel((I*2+F+(S>0.?1:0))%7?DeepGlass:LitShade,M-44,M+44,8,Z,H);
                    Panel(Chalk,M-2,M+2,11,Z,H);
                    for(double D:{.36,.71})Panel(Chalk,M-44,M+44,12,Z+(H-Z)*D,Z+(H-Z)*D+4);
                    Box(WarmAshlar,U-8,U+8,3,19,Z-6,H+11);
                    Box(PaleStone,U-14,U+14,3,22,H-11,H+9);
                    // Several fabric blinds are only partly lowered.
                    if((I+F*3)%4==0){
                        const double B=H-(I?78.:39.);
                        Panel(GreenCedar,M-43,M+43,14,B,H);
                        Panel(Linen,M-43,M+43,15,B,B+4);
                    }
                }
                Box(WarmAshlar,C-7,C+7,3,19,Z,H);
                Box(Cap,C-118,C+118,3,32,Z-16,Z-3);
                Box(PaleStone,C-114,C+114,3,21,H+2,H+12);
                Box(Lead,C-120,C+120,4,29,H+12,H+15);
                if((I+2*F)%3!=0){
                    for(double S:{-1.,1.})Rod(Forged,V(C+S*93,12,Z+33),V(C+S*93,40,Z+33),1.7,5);
                    Rod(Forged,V(C-94,40,Z+33),V(C+94,40,Z+33),1.6,6);
                    Rod(Forged,V(C-94,40,Z+1),V(C+94,40,Z+1),1.4,5);
                    for(int J=-6;J<=6;++J)Rod(Forged,V(C+J*15,40,Z+1),V(C+J*15,40,Z+33),1.,4);
                }
            }
        }
        const double Levels[]={3334.,3340.,3351.,3365.,3374.,3386.,3391.};
        for(int K=0;K<6;++K){
            const double A=K*Span/6.,B=(K+1)*Span/6.;
            const V L(A,19,Levels[K]+43.),R(B,19,Levels[K+1]+43.);
            Face(GraniteBase,L-V(0,0,70),R-V(0,0,70),R,L,V::RightVector);
            Face(Cap,L,R,R+V(0,0,5),L+V(0,0,5),V::RightVector);
        }
        for(int I=0;I<3;++I){
            const double X=74.+Step*(1.+2.*I),Z=Levels[I*2+1]+73.;
            const int Paint=I==1?GreenCedar:Lamella;
            Panel(Recess,X-222,X+222,6,Z,3660);
            Box(WarmAshlar,X-248,X+248,3,35,Z-14,Z);
            for(int J=-2;J<=2;++J){
                const double C=X+J*84.;
                Panel(J%2?DeepGlass:Glass,C-40,C+40,9,Z+4,3651);
                Panel(Paint,C-42,C-37,14,Z,3651);
                for(int K=0;K<2;++K){
                    const double H=Z+18+K*53.;
                    Panel(WalnutSeat,C-37,C+39,12,H,H+4);
                    for(int M=0;M<3;++M){
                        const double U=C-30.+M*22.;
                        Panel((I+J+M+3)%3?Linen:Oxblood,U,U+14,13,H+4,H+20+((I+K+M)%3)*6.);
                    }
                }
                Panel(Brass,C-40,C+40,15,3591,3594);
                Panel(ShopPane,C-36,C+39,17,Z+6,3586);
            }
            for(double S:{-1.,1.}){
                const double U=X+S*221.;
                Box(PaleStone,U-11,U+11,5,24,Z,3660);
                const V A(U,26,3657),B(X+S*166.,26,3699.);
                Face(WarmAshlar,A,B,B+V(0,0,17),A+V(0,0,17),V::RightVector);
                Face(DeepGlass,A,B,V(B.X,26,3651),V(A.X,26,3651),V::RightVector);
            }
            Panel(DeepGlass,X-166,X+166,21,3651,3699);
            Box(WarmAshlar,X-167,X+167,4,25,3699,3716);
            Box(Cap,X-15,X+15,22,32,3688,3721);
        }
        Rod(Lead,V(86,38,3359),V(86,38,4660),5.1,8);
        for(double Z:{3421.,3690.,4010.,4360.,4590.})Rod(Graphite,V(86,3,Z),V(86,44,Z),7.3,8);
    }

    // Attach to the masonry at both ends, rather than a fixed height in space.
    void KreuzgasseSeile(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        constexpr int Pairs[][2]={{973,972},{4498,5472},{8501,8427},{12082,12041},{15778,15659}};
        for(const auto& Pair:Pairs){
            V Eye[2];
            bool Found[2]={false,false};
            for(const auto& Parcel:KramRows){
                for(int Side=0;Side<2;++Side){
                    if(Parcel.X!=Pair[Side])continue;
                    Frame(V(Parcel.X,Parcel.Y,Parcel.Z),V(Parcel.U,Parcel.W,Parcel.Z));
                    const double X=Side?Span-38.:38.;
                    const double H=Parcel.Style%3*9.+768.;
                    Box(PowderSteel,X-6,X+6,220,230,H-11,H+11);
                    Rod(Forged,V(X,230,H),V(X,263,H),2.,5);
                    Eye[Side]=At(V(X,262,H));
                    Found[Side]=true;
                }
            }
            if(!Found[0] || !Found[1])continue;
            Frame(Eye[0],Eye[1]);
            auto Cable=[&](double T){return V(Span*T,0,(Eye[1].Z-Eye[0].Z)*T-252.*T*(1.-T));};
            for(int K=0;K<12;++K)Rod(Forged,Cable(K/12.),Cable((K+1)/12.),.95,4);
            const V Top=Cable(.5);
            Rod(Alloy,Top-V(15,0,1),Top+V(15,0,-1),2.2,5);
            Rod(Graphite,Top,Top-V(0,0,20),3.3,7);
            for(int K=0;K<12;++K){
                auto Radial=[](int Index){
                    const double A=Index*UE_DOUBLE_PI/6.;
                    return V(FMath::Cos(A),FMath::Sin(A),0);
                };
                const V A=Radial(K),B=Radial(K+1);
                Face(Zinc,Top+A*7.-V(0,0,16),Top+B*7.-V(0,0,16),
                     Top+B*28.-V(0,0,31),Top+A*28.-V(0,0,31),A+V::UpVector);
            }
            Rod(Forged,Top-V(0,0,31),Top-V(0,0,35),28,14);
            Rod(LitShade,Top-V(0,0,35),Top-V(0,0,38),22,14);
        }
    }
