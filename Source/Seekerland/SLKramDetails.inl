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
            // Run the end grain around the pier. Original core and cap stay intact.
            if(J>0 && J<N){
                const double Y0=162.25,Y1=227.9;
                for(double S:{-1.,1.}){
                    const double X=Mid+28.65*S;
                    Face(GraniteBase,V(X,Y0,-54),V(X,Y1,-54),V(X,Y1,Top),V(X,Y0,Top),V(S,0,0));
                    const double X1=Mid+23.48*S;
                    Face(HonedLimestone,V(X1,169,Top+8.),V(X1,222,Top+8.),V(X1,222,208),V(X1,169,208),V(S,0,0));
                }
                const double PierStart=Top+8.;
                Face(WarmAshlar,V(L,222.74,PierStart),V(R,222.74,PierStart),V(R,222.74,208),V(L,222.74,208),V::RightVector);
                const double Chip=FMath::Sin(Origin.X+J*2.12);
                const double U=Mid+12.*Chip;
                Face(CutStone,V(U-5.,229.6,Top-2.),V(U+3.,229.6,Top-4.),
                     V(U+8.,227.6,Top+4.),V(U-10.,227.6,Top+6.),V::RightVector);
            }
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

    // Street-facing cases. The back of each case overlaps its pier, leaving
    // the vault side clear. Keep the prints visible when shop glass is absent.
    void LaubenPosters(double Mid,int32 Seed)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        const int32 FrameMetal=Seed%2?SageMetal:Graphite;
        Box(GraniteBase,Mid-80.6,Mid+80.6,206,236,-41,36);
        Box(FrameMetal,Mid-80.5,Mid+80.5,206,236,36,199.5);
        Box(Forged,Mid-81,Mid+81,205,240,198,201);
        Box(Brass,Mid-78,Mid+78,236,238,41,43);
        Box(Lamella,Mid-74,Mid+74,236,237,48,193);
        auto Print=[&](int32 Id,double L,double R,double Y,double B,double H){
            Face(Id,V(L,Y,B),V(R,Y,B),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        // Pair of two-colour alpine prints with different ridge profiles.
        for(int32 I=0;I<2;++I){
            const double X=Mid+(I?36.:-36.);
            const int32 Key=Seed+I,Ink=Key%2?Pine:Oxblood;
            Print(Linen,X-32,X+32,237.2,69,171);
            Print(Key%2?Honey:RailBlue,X-28,X+28,237.5,85,167);
            const double Sun=X+Key%25-12.;
            Rod(Canvas,V(Sun,237.6,152),V(Sun,237.9,152),8.,18);
            double H=109.;
            for(int32 J=0;J<7;++J){
                const double U=X-28.+8.*J,Next=105.+(J%2?0.:21.)+(Key+J*7)%19;
                Face(Ink,V(U,238,85),V(U+8,238,85),V(U+8,238,Next),V(U,238,H),V::RightVector);
                H=Next;
            }
            Print(Ink,X-21,X+21,237.5,75,79);
            for(double Z:{65.,175.})Box(Brass,X-33,X+33,237,239,Z-1,Z+1);
        }
        Print(ShopPane,Mid-74,Mid+74,239.5,48,193);
        Box(FrameMetal,Mid-1.5,Mid+1.5,237,240,48,193);
        for(double U:{Mid-75,Mid+75})Box(FrameMetal,U-2,U+2,236,240,46,195);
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

    // Follow each individual sash opening, including the short top storey.
    // The worn return under a sill gets two runnels at the ends of its drip lip.
    void LaubenRender(int32 Style,double Eave,int32 Columns,double Step){
        const int Levels=Eave>1240.?3:2;
        const double Belt=379.+Style%3*9.,Lift=(Eave-41.-Belt)/Levels;
        const double Half=FMath::Min(55.5,Step*.205),Wall=224.52;
        const int Finish=Style%4==1?AgedLime:Style%3?PaintedPlaster:WornPlaster;
        auto Skin=[&](double L,double R,double Base,double Top,double Left,double Right,double Soil){
            if(R<=L || Top<=Base)return;
            auto& Batch=Parts[Finish];
            const int32 First=Batch.P.Num();
            Face(Finish,V(L,Wall,Base),V(R,Wall,Base),V(R,Wall,Top),V(L,Wall,Top),V::RightVector);
            for(int32 I=First;I<Batch.P.Num();++I){
                const V& World=Batch.P[I];
                const double X=V::DotProduct(World-Origin,Along);
                const double Patina=FMath::Lerp(Left,Right,FMath::Clamp((X-L)/(R-L),0.,1.));
                const double T=FMath::Clamp((World.Z-Origin.Z-Base)/(Top-Base),0.,1.);
                Batch.Paint[I].R=uint8(FMath::Lerp(Soil,Patina,T));
            }
        };
        for(int F=0;F<Levels;++F){
            const double Z=Belt+Lift*F,Sill=Z+Lift*.25;
            const double Head=Sill+Lift*(F==Levels-1?.46:.57);
            for(int I=0;I<Columns;++I){
                const double Mid=(I+.5)*Step,L=Mid-Step*.5,R=Mid+Step*.5;
                const double Low=F?Z:Z+22.,High=Z+Lift;
                const double Damp=83.+49.*FMath::Sin(.073*Origin.X+2.7*I+F);
                // Bands run under the protruding masonry. Leave the reveal and glass clear.
                Skin(L,Mid-Half-17.,Low,Sill-8.,17.,Damp,25.);
                Skin(Mid-Half-17.,Mid-Half-6.,Low,Sill-8.,Damp,19.,11.);
                Skin(Mid-Half-6.,Mid+Half+5.,Low,Sill-8.,19.,23.,12.);
                Skin(Mid+Half+5.,Mid+Half+15.,Low,Sill-8.,23.,156.-Damp,14.);
                Skin(Mid+Half+15.,R,Low,Sill-8.,156.-Damp,17.,26.);
                Skin(L,Mid-Half-4.,Sill-8.,Head+12.,22.,36.,18.);
                Skin(Mid+Half+4.,R,Sill-8.,Head+12.,35.,I==Columns-1?86.:17.,22.);
                Skin(L,R,Head+12.,High,F==Levels-1?79.:17.,F==Levels-1?44.:19.,18.);
                const double A=Mid-Half-17.,B=Mid+Half+17.;
                Face((I+Style)%4?WarmAshlar:HonedLimestone,V(A,252.7,Sill-11.),V(B,252.7,Sill-11.),
                     V(B,252.7,Sill-3.),V(A,252.7,Sill-3.),V::RightVector);
                Face(CutStone,V(A,252.7,Sill-11.),V(B,252.7,Sill-11.),
                     V(B,250.,Sill-12.8),V(A,250.,Sill-12.8),V(0,1,-1));
            }
        }
    }

    // Small gullies fitted against region.bin. Anchor, centre height and signed
    // changes over the two half-extents (28 x 25 cm), all heights in millimetres.
    // Omit broken crossfalls, cellar hatches and cafe bays. No runtime traces.
    void KramOutlet(int32 Anchor){
        struct FDrain { int32 Parcel,Height,AlongMM,OutMM; };
        static constexpr FDrain Survey[]={
                {5057,-87,-6,-18},{5653,-88,-5,-16},{6804,-90,-3,-18},{7908,-80,-3,-8},
                {8501,-153,-1,-12},{9656,-90,-4,-13},{11465,-70,-8,-13},{12082,-138,2,-6},
                {13753,-115,-5,-7},{14964,-152,-10,-5},{13510,-22,-5,-9},{12396,-31,5,-22},
                {12041,29,5,1},{11220,-11,1,-14},{10141,53,1,-13},{9299,34,4,-12},
                {6700,65,8,-9},{-906,-128,-1,-3},{973,-161,-6,-5},{2114,59,1,-4},
                {972,65,0,-14},{15778,-148,-18,-8},{16398,-190,-8,3},{17836,-127,-14,-4},
                {19431,-198,-16,-6},{18068,59,16,-6},{-22596,-97,-12,-14},{-21940,-95,5,-4},
                {-21441,-148,-10,-5},{-20484,-95,-7,-13},{-19778,-98,-1,-4},{-18882,-149,-7,-4},
                {-20351,-78,13,-10},{-19251,-54,-2,-18},{-18878,-45,2,-11},{-18025,7,6,-5},
                {-16822,-189,-4,-8},{-15033,-139,-4,-14},{-14496,-62,-7,-8},{-13712,-106,-1,-19},
                {-13139,-102,-9,-19},{-12506,-118,4,-16},{-12145,-105,7,-14},{-9784,32,5,-10},
                {-10742,-45,1,-13},{-11470,-40,6,-13},{-11921,-4,11,-6},{-13104,21,4,-9},
                {-13654,11,10,-10},{-15848,-26,15,-10},{-17159,71,6,-5},{-8658,-114,1,-7},
                {-7204,-71,-10,-7},{-6665,-151,-7,-13},{-3738,-60,-2,-3},{-3182,-43,-6,-4},
                {-2681,-75,-5,0},{-2004,-139,-7,-12},{-19,27,-3,-11},{-895,13,-7,-4}
        };
        for(const auto& Drain:Survey){
            if(Drain.Parcel!=Anchor)continue;
            auto Point=[&](double X,double Y,double Offset){
                const double Surface=.1*(Drain.Height+X*Drain.AlongMM/28.+Y*Drain.OutMM/25.);
                return V(Span-34.+X,256.+Y,Surface+Offset);
            };
            auto Panel=[&](int Material,double A,double B,double C,double D,double Lift){
                Face(Material,Point(A,C,Lift),Point(B,C,Lift),Point(B,D,Lift),Point(A,D,Lift),V::UpVector);
            };
            Panel(GraniteBase,-28,28,-25,25,.87);
            Panel(Graphite,-20,20,-17,17,1.12);
            Panel(Recess,-17,17,-14,14,1.29);
            for(int J=-3;J<=3;++J){
                const double U=4.7*J;
                Panel(Forged,U-1.3,U+1.3,-14,14,1.48);
            }
            Panel(Forged,-17,17,-1.3,1.3,1.64);
            for(double S:{-1.,1.}){
                const double X=18.*S;
                Panel(Zinc,X-.7,X+.7,-.7,.7,1.51);
                Panel(HonedLimestone,-27.5,27.5,21.*S-2.1,21.*S+2.1,1.14);
            }
            // Impact sleeve and retaining straps on the existing zinc pipe.
            const V Socket(Span-16.,231.,0.);
            Rod(Graphite,Socket-V(0,0,35),Socket+V(0,0,83),6.9,9);
            for(double Z:{21.,79.}){
                Rod(Forged,Socket+V(0,0,Z),Socket+V(0,0,Z+3.5),7.9,9);
                Rod(Zinc,Socket+V(0,6,Z+1.7),Socket+V(0,9,Z+1.7),1.45,6);
            }
            break;
        }
    }

    void KramStreetDress(double Anchor,int32 Style,double E)
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        // Add the western neighbour once, in the same culling group.
        if(Anchor==-22596.)AltstadtFrontage(EGasse::KramWest);
        const auto [Cols,Pitch,M,Sill]=DressWindow(Style,E);
        LaubenRender(Style,E,Cols,Pitch);
        KramOutlet(int32(Anchor));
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
        // The old downpipe ended 24 cm above the pavement. Wrap its last metre
        // in an iron shoe, strapped into the return, and feed it from the eaves.
        Rod(Graphite,V(86,38,3308),V(86,38,3445),6.8,10);
        Rod(Lead,V(86,38,3444),V(86,38,4622),5.1,10);
        Rod(Zinc,V(86,38,4621),V(86,51,4643),5.3,10);
        Rod(Zinc,V(86,51,4642),V(86,51,4665),7.7,10);
        Rod(Zinc,V(1,43,4667),V(Span-1,43,4667),7.4,12);
        for(double Z:{3421.,3690.,4010.,4360.,4590.}){
            Rod(Graphite,V(86,3,Z),V(86,39,Z),3.1,7);
            Rod(Forged,V(86,38,Z-2),V(86,38,Z+2),7.8,10);
        }
        for(int I=0;I<3;++I){
            const double X=74.+Step*(1.+2.*I),Base=Levels[2*I+1]+73.;
            // Limestone aprons close the daylight gap between the sill and skirting.
            for(int J=0;J<5;++J){
                const double U=X-238.+95.2*J;
                Panel(J%2?HonedLimestone:WarmAshlar,U,U+94.5,20.1,Base-44.,Base-14.);
                Panel(Graphite,U,U+94.5,20.6,Base-18.,Base-14.);
            }
            for(int J=-2;J<=2;++J)Panel(I==1?GreenCedar:Lamella,X+J*61.-2,X+J*61.+2,23.,3652,3699);
            Box(Brass,X-165,X+165,21,24,3668,3671);
            Box(Graphite,X-241,X+241,18,33,3717,3722);
            Box(Zinc,X-244,X+244,17,38,3722,3725);
        }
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
