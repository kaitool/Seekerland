    // Monbijoustrasse 22 / Kapellenstrasse. Survey tangent points and three
    // successively inset radii. Restoration reference: Denkmalpflege Bern,
    // Vierjahresbericht 2013-16, Medienbilder p.3, no.9 (post-restoration).
    void MonbijouDetail()
    {
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

        auto MbPanel=[&](int Finish,double L,double R,double Y,double Z,double H){
            Face(Finish,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        // Twin casements. A dark opening behind the glazing, a recessed sash,
        // raised stone reveals and a finer small-pane transom beneath the arch.
        auto MbSash=[&](double X,double Z,double Half,double Rise,bool Round,int Pane){
            const double L=X-Half,R=X+Half,T=Z+Rise;
            MbPanel(Recess,L-4.,R+4.,1.,Z-4.,T+1.);
            MbPanel(Pane,L+2.,R-2.,2.,Z+3.,T-1.);
            Box(HonedLimestone,L-10.,R+10.,-16.,14.,Z-10.,Z);
            for(double Edge:{L,R}){
                Box(HonedLimestone,Edge-5.,Edge+5.,-15.,8.,Z,T);
                MbPanel(Chalk,Edge-2.,Edge+2.,9.,Z+1.,T);
            }
            MbPanel(Chalk,X-2.6,X+2.6,5.,Z,T);
            MbPanel(Chalk,L,R,5.5,T-41.,T-36.);
            MbPanel(Chalk,L,R,6.,T-4.,T);
            for(double DX:{-.5*Half,.5*Half})MbPanel(Chalk,X+DX-1.,X+DX+1.,5.,T-36.,T);
            if(!Round){
                Box(HonedLimestone,L-9.,R+9.,-12.,11.,T,T+9.);
                return;
            }
            for(int K=0;K<10;++K){
                auto MbArc=[&](int Step,double D,double Y){
                    const double A=PI*Step/10.;
                    return V(X+(Half+D)*FMath::Cos(A),Y,T+(.86*Half+D)*FMath::Sin(A));
                };
                const V A=MbArc(K,0.,3.),B=MbArc(K+1,0.,3.);
                Face(Pane,A,B,V(B.X,3.,T-1.),V(A.X,3.,T-1.),V::RightVector);
                Face(HonedLimestone,MbArc(K,-1.,9.),MbArc(K+1,-1.,9.),MbArc(K+1,9.,9.),MbArc(K,9.,9.),V::RightVector);
                if(K==2 || K==5 || K==8)Rod(Chalk,V(X,6.,T),MbArc(K,0.,6.),1.4,5);
            }
            Box(HonedLimestone,X-6.,X+6.,-4.,13.,T+.86*Half-3.,T+.86*Half+16.);
        };
        auto MbRail=[&](double X,double Y,double Z,double W,int Finish){
            for(double Dz:{9.,77.,89.})Box(Finish,X-W,X+W,Y-2.,Y+2.,Z+Dz,Z+Dz+3.);
            for(int K=0;K<=12;++K){
                const double U=X+W*(K/6.-1.);
                Box(Finish,U-1.25,U+1.25,Y-1.5,Y+1.5,Z,Z+90.);
            }
        };
        // Straight wings. The short tangent beyond each long wall returns
        // to the round bay only as far as its terrace (3980).
        for(int Wing=0;Wing<2;++Wing){
            const bool North=Wing!=0;
            if(North)Frame(V(-120069,24996,0),V(-121327,24282,0));
            else Frame(V(-120439,26807,0),V(-119866,25542,0));
            const double L=North?-137.:0.,R=North?Span:Span+102.;
            const double FloorZ=North?2910.:2880.;
            Box(GraniteBase,L,R,-7.,6.,2840.,FloorZ+39.);
            Box(WarmAshlar,L,R,-7.,5.,FloorZ+39.,3298.);
            Box(North?OchreBrick:WarmAshlar,L,R,-9.,5.,3298.,3630.);
            Box(OchreBrick,L,R,-9.,5.,3630.,3979.);
            Box(OchreBrick,1.,Span-1.,-9.,5.,3979.,4425.);
            const double EndZ=North?4482.:4542.;
            Box(WarmAshlar,1.,Span-1.,-8.,6.,4442.,EndZ);
            for(int K=1;K<20;++K){
                const double U=Span*K/20.;
                Box(HonedLimestone,U-7.,U+7.,4.,22.,4397.,4418.);
            }
            for(double Z:{3289.,3612.,3959.})Box(HonedLimestone,L,R,-9.,18.,Z,Z+17.);
            Box(HonedLimestone,0.,Span,-12.,26.,4418.,4440.);
            Box(Zinc,0.,Span,-11.,32.,4440.,4448.);
            // The bay nearest the oriel is open ironwork over stone
            // corbels. Leave both pavements at the surveyed grade.
            for(int Bay=0;Bay<5;++Bay){
                const double Pitch=Span/5.,X=(North?Bay+.5:4.5-Bay)*Pitch;
                const bool Balcony=Bay==0 || (!North && Bay==3);
                if(Bay==1 || Bay==2){
                    PlasterSkin(AgedLime,X-.45*Pitch,X+.45*Pitch,6.5,3306.,4418.,3570.);
                }
                for(int Level=0;Level<3;++Level){
                    const double Z=3306.+345.*Level;
                    const bool Open=Balcony && Level<2;
                    Origin+=Out*8.;
                    MbSash(X,Z+(Open?23.:76.),Open?67.:55.,Open?220.:160.,Level==2 && Bay==2,
                         (Bay*2+Wing+Level)%6==1?LitShade:DeepGlass);
                    Origin-=Out*8.;
                    if((Bay*3+Wing+Level)%5==0 && !Open && (Level!=2 || Bay!=2)){
                        const double BaseZ=Z+235.-((Bay+Level)%3)*32.;
                        Box(Linen,X-51.,X+51.,18.,20.,BaseZ-25.,Z+237.);
                        Box(Zinc,X-51.,X+51.,17.,21.,BaseZ-26.,BaseZ-23.);
                    }
                    if(!Open)continue;
                    Box(HonedLimestone,X-104.,X+104.,-12.,97.,Z-9.,Z+13.);
                    MbRail(X,91.,Z+13.,97.,Forged);
                    for(double DX:{-97.,97.}){
                        Box(Forged,X+DX-2.,X+DX+2.,3.,92.,Z+101.,Z+105.);
                        Rod(Forged,V(X+DX,7.,Z-58.),V(X+DX,82.,Z-7.),4.,6);
                        for(int K=1;K<5;++K)Box(Forged,X+DX-1.,X+DX+1.,6.+K*17.,8.+K*17.,Z+13.,Z+102.);
                    }
                }
                const double Start=FloorZ+48.;
                Box(GraniteBase,X-110.,X+110.,-7.,13.,Start-8.,Start+237.);
                MbPanel(DeepGlass,X-99.,X+99.,14.,Start,Start+226.);
                MbPanel(Glass,X-94.,X+94.,15.,Start+178.,Start+220.);
                MbPanel(Zinc,X-98.,X+98.,17.,Start+173.,Start+178.);
                Box(Zinc,X-3.,X+3.,13.,19.,Start,Start+227.);
                if(Bay==3 && !North){
                    Box(RailBlue,X+111.,X+138.,4.,16.,Start+146.,Start+168.);
                    Letter(TEXT("22"),V(X+124.,17.,Start+157.),15.,FColor::White);
                }
            }
            const double DrainX=North?Span-14.:14.;
            Rod(Zinc,V(DrainX,26.,FloorZ-44.),V(DrainX,26.,4442.),5.5,7);
            for(double Z:{3035.,3350.,3728.,4124.})
                Box(Forged,DrainX-7.,DrainX+7.,4.,33.,Z,Z+5.);
        }
        // Curved shop plinth, projecting stone oriel and setback loggia.
        // Lower wall, balcony and turret are not concentric in the survey.
        const V BaseC(-120093,25327,0),UpperC(-120105,25333,0),TurretC(-120080,25474,0);
        auto MbRay=[](double Angle){ return V(FMath::Cos(Angle),FMath::Sin(Angle),0); };
        auto MbTangent=[&](V Centre,double R,double Angle){
            const V N=MbRay(Angle),P=Centre+R*N;
            Frame(P,P+V(N.Y,-N.X,0)*100.);
        };
        auto MbRing=[&](V Centre,double Start,double End,int Finish,double R,double R2,double Z,double H){
            Frame(Centre,Centre+V(100.,0.,0.));
            const int Steps=FMath::Max(10,FMath::CeilToInt32((End-Start)*11.));
            for(int I=0;I<Steps;++I){
                const V A=MbRay(Start+(End-Start)*I/Steps),B=MbRay(Start+(End-Start)*(I+1)/Steps);
                const V Low(0.,0.,Z),High(0.,0.,H);
                Face(Finish,A*R+Low,B*R+Low,B*R2+High,A*R2+High,A+B);
            }
        };
        auto MbLip=[&](V Centre,double Start,double End,double R,double Z){
            MbRing(Centre,Start,End,HonedLimestone,R-27.,R,Z-11.,Z);
            MbRing(Centre,Start,End,HonedLimestone,R,R,Z,Z+12.);
            MbRing(Centre,Start,End,Zinc,R,R-27.,Z+12.,Z+15.);
        };
        MbRing(BaseC,-1.10,.45,GraniteBase,305.,305.,2850.,2950.);
        MbRing(BaseC,-1.10,.45,WarmAshlar,305.,305.,2950.,3284.);
        MbRing(BaseC,-1.10,.45,WarmAshlar,317.,317.,3284.,3626.);
        MbRing(BaseC,-1.10,.45,AgedLime,306.,306.,3626.,3978.);
        MbLip(BaseC,-1.11,.46,331.,3284.);
        MbLip(BaseC,-1.11,.46,340.,3612.);
        MbLip(BaseC,-1.11,.46,323.,3966.);
        MbRing(UpperC,-1.64,.83,AgedLime,241.,241.,3979.,4273.);
        MbLip(UpperC,-1.65,.84,259.,4261.);
        for(int I=-1;I<=1;++I){
            const double A=-.325+.485*I;
            MbTangent(BaseC,310.,A);
            const double Bottom=I==0?2896.:2953.;
            Box(GraniteBase,-66.,66.,-19.,5.,Bottom-6.,3190.);
            MbPanel(DeepGlass,-60.,60.,7.,Bottom,3182.);
            MbPanel(Glass,-58.,58.,8.,3144.,3180.);
            Box(Zinc,-2.,2.,6.,12.,Bottom,3183.);
            Box(Zinc,-60.,60.,6.,12.,3138.,3143.);
            if(I==0){
                for(double X:{-9.,9.})Rod(Brass,V(X,14.,2980.),V(X,14.,3032.),2.,6);
                Box(HonedLimestone,-85.,85.,-21.,12.,3200.,3261.);
                Letter(TEXT("MONBIJOU"),V(0.,14.,3230.),26.,FColor(28,47,85));
            }
            MbTangent(BaseC,320.,A);
            MbSash(0.,3367.,53.,174.,false,I?DeepGlass:Glass);
            MbTangent(BaseC,309.,A);
            MbSash(0.,3655.,51.,156.,true,DeepGlass);
            MbRail(0.,21.,3625.,65.,Chalk);
            MbTangent(UpperC,244.,-.405+.61*I);
            MbSash(0.,4000.,48.,141.,true,I?Glass:DeepGlass);
            MbRail(0.,19.,3979.,67.,Chalk);
            // Lime festoons under the parapet of the stepped-back storey.
            for(int K=0;K<8;++K){
                auto MbKnot=[](int J){
                    const double U=J*.25-1.;
                    return V(62.*U,10.-7.*U*U,4217.+23.*U*U);
                };
                Rod(HonedLimestone,MbKnot(K),MbKnot(K+1),3.4,5);
            }
        }
        for(int K=0;K<=10;++K){
            MbTangent(UpperC,239.,-.405+(K-5)*.216);
            Box(HonedLimestone,-5.,5.,-6.,7.,4274.,4334.);
            Box(HonedLimestone,-8.,8.,-7.,10.,4331.,4339.);
        }
        MbRing(UpperC,-1.50,.69,HonedLimestone,241.,241.,4333.,4343.);
        // The original roof terminates at Z=5156. Fit a tiled cone over
        // that mesh and keep its silhouette rather than stacking a new tower.
        MbRing(TurretC,-PI,PI,AgedLime,146.,146.,4275.,4767.);
        MbLip(TurretC,-PI,PI,164.,4756.);
        MbLip(TurretC,-PI,PI,151.,4530.);
        for(int K=-2;K<=2;++K){
            MbTangent(TurretC,148.,-.4+.605*K);
            MbSash(0.,4578.,24.,110.,true,DeepGlass);
        }
        MbRing(TurretC,-PI,PI,Terracotta,164.,4.,4768.,5157.);
        Frame(TurretC,TurretC+V(100.,0.,0.));
        for(int K=0;K<10;++K){
            const V N=MbRay(K*.2*PI);
            Rod(CopperShade,163.*N+V(0.,0.,4773.),V(0.,0.,5158.),2.,5);
        }
        Rod(Brass,V(0.,0.,5153.),V(0.,0.,5218.),2.6,6);
        Rod(Brass,V(0.,0.,5165.),V(0.,0.,5179.),8.,14);
    }
