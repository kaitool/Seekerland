    // Eugen Stettler, 1891. West court as seen in Hochbau Stadt Bern's
    // Volksschule Kirchenfeld photo. The surveyed roof already has hips and
    // returns, with its outer drip edge at z=3752. Keep that silhouette.
    void SchulhausKirchenfeld()
    {
        const bool DrawSchool=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        // Each of the 18 walking surfaces beds into the existing 2.78 m grass bank.
        Frame(V(-37800.,78143.,0.),V(-37800.,78243.,0.));
        for(int J=0;J<18;++J){
            const double Y=36.*J-12.,H=2258.-16.5*J;
            Box(Stone,-164.,164.,Y,Y+36.,H-40.,H);
            if(!DrawSchool)continue;
            Box(CutStone,-163.8,163.8,Y+.2,Y+35.8,H-.3,H+.65);
            Box(PolishedSill,-164.,164.,Y+32.,Y+37.,H-2.3,H+1.1);
        }
        if(!DrawSchool)return;
        for(double Side:{-1.,1.}){
            const V A(Side*165.,-12.,2266.),B(Side*165.,636.,1969.);
            Rod(GraniteBase,A,B,6.,6);
            for(int J=0;J<6;++J){
                const V Root=FMath::Lerp(A,B,(J+.5)/6.);
                Rod(Forged,Root-V(0,0,17),Root+V(0,0,82),2.1,6);
            }
            for(double Z:{42.,82.})Rod(Forged,A+V(0,0,Z),B+V(0,0,Z),Z>50.?3.:1.5,6);
        }
        auto SchoolPanel=[&](int Mat,double L,double R,double Y,double Z,double H){
            Face(Mat,V(L,Y,Z),V(R,Y,Z),V(R,Y,H),V(L,Y,H),V::RightVector);
        };
        // Rusticated ground floor, continuous pale render above a sandstone
        // ashlar cellar, slightly proud strings and alternating corner blocks.
        auto SchoolWall=[&](double L,double R){
            Box(GraniteBase,L,R,-3.,5.,2110.,2456.);
            for(double Z:{2183.,2242.,2301.,2360.,2419.})SchoolPanel(Graphite,L,R,5.5,Z,Z+1.55);
            Box(PolishedSill,L,R,-5.,23.,2450.,2467.);
            PlasterSkin(AgedLime,L,R,5.,2467.,3746.,2467.);
            for(int J=1;J<10;++J){
                const double Z=2465.+39.*J;
                SchoolPanel(Lime,L,R,5.7,Z,Z+1.8);
            }
            Box(CutStone,L,R,-4.,12.,2856.,2877.);
            Box(PolishedSill,L,R,-5.,24.,2875.,2885.);
            Box(HonedLimestone,L,R,-3.,14.,3690.,3711.);
        };
        auto SchoolQuoins=[&](double X,double Side){
            const double D=Side>0.?0.:1.;
            Box(WarmAshlar,X-91.*D,X+91.*(1.-D),-2.,29.,2467.,3690.);
            for(int J=0;J<30;++J){
                const double Z=2470.+40.*J,W=J%2?58.:85.;
                SchoolPanel(J%5?CutStone:WarmAshlar,X-W*D,X+W*(1.-D),32.,Z,Z+38.);
            }
            Box(CutStone,X-67.*D,X+67.*(1.-D),-4.,31.,2468.,3672.);
        };
        auto SchoolPane=[&](double X,double BaseZ,double HW,double H,int Columns,int Style){
            const double L=X-HW,R=X+HW,T=BaseZ+H;
            SchoolPanel(Recess,L-8.,R+8.,8.,BaseZ-4.,T+6.);
            SchoolPanel(Style%8==0?LitShade:Style%3==1?Glass:DeepGlass,L,R,9.,BaseZ,T);
            for(double J:{L,R}){
                Box(CutStone,J-11.,J+11.,-2.,23.,BaseZ,T+9.);
                SchoolPanel(Canvas,J-6.,J+6.,24.,BaseZ,T);
            }
            Box(HonedLimestone,L-19.,R+19.,-3.,28.,BaseZ-12.,BaseZ);
            Box(CutStone,L-14.,R+14.,-3.,24.,T,T+19.);
            Box(HonedLimestone,X-15.,X+15.,1.,26.,T+3.,T+33.);
            if(Style%6==3){
                const double Drop=Style%4?52.:85.;
                SchoolPanel(Linen,L+3.,R-3.,11.,T-Drop,T-1.);
                SchoolPanel(Oak,L+3.,R-3.,12.,T-Drop-3.,T-Drop);
            }
            SchoolPanel(Canvas,L,R,16.,T-55.,T-47.);
            for(int J=1;J<Columns;++J){
                const double D=L+2.*HW*J/Columns;
                SchoolPanel(Canvas,D-3.,D+3.,17.,BaseZ,T);
            }
        };
        // Below each window, a shallow relieving arch and barred basement light.
        auto SchoolCellar=[&](double X){
            SchoolPanel(Recess,X-52.,X+52.,7.,2317.,2404.);
            for(int J=-4;J<=4;++J){
                const double Z=2418.-J*J;
                SchoolPanel(Recess,X+J*11.5-5.8,X+J*11.5+5.8,8.,2399.,Z);
                SchoolPanel(Forged,X+J*11.5-1.,X+J*11.5+1.,12.,2318.,Z);
            }
            Box(Zinc,X-54.,X+54.,6.,14.,2351.,2354.);
            Box(CutStone,X-57.,X+57.,-4.,17.,2309.,2318.);
        };
        // Painted soffit of the deep overhang. Alternate terracotta ribs
        // and blue-green fields with four pale leaves around a brass boss.
        auto SchoolEaves=[&](double L,double R,double Depth){
            Box(Oxblood,L,R,-2.,Depth,3733.,3754.);
            Box(Terracotta,L,R,Depth-9.,Depth+4.,3745.,3763.);
            Box(CopperShade,L,R,Depth+3.,Depth+9.,3756.,3762.);
            const int N=FMath::Max(1,FMath::RoundToInt32((R-L)/117.));
            for(int K=0;K<N;++K){
                const double A=L+(R-L)*K/N,B=L+(R-L)*(K+1.)/N;
                Face(Pine,V(A+6,7,3732),V(B-6,7,3732),V(B-6,Depth-9.,3732),V(A+6,Depth-9.,3732),-V::UpVector);
                Box(WalnutSeat,A,A+5.,5.,Depth-6.,3718.,3735.);
                const V Mid((A+B)*.5,Depth*.5,3730.);
                for(double S:{-1.,1.})for(double T:{-1.,1.}){
                    const V D(S*19.,T*32.,0.),W(T*6.,-S*5.,0.);
                    Face(Chalk,Mid+.17*D,Mid+.58*D+W,Mid+D,Mid+.58*D-W,-V::UpVector);
                }
                Face(Brass,Mid+V(0,-7,-1),Mid+V(7,0,-1),Mid+V(0,7,-1),Mid+V(-7,0,-1),-V::UpVector);
            }
        };
        // Windows on these seven planes follow the actual setbacks of
        // the school. The south side of the centre includes a later return.
        struct FSchoolFace { V A,B; double L,R; int Bays; };
        const FSchoolFace Court[]={
            {{-36551,74813,0},{-36568,75557,0},-113.,113.,3},
            {{-36107,75668,0},{-36130,76836,0},1.,-1.,3},
            {{-36599,76929,0},{-36616,77691,0},-111.,0.,3},
            {{-36936,77679,0},{-36955,78584,0},-14.,34.,0},
            {{-36645,78886,0},{-36655,79359,0},0.,117.,2},
            {{-36191,79481,0},{-36218,80647,0},1.,-1.,3},
            {{-36687,80739,0},{-36704,81486,0},-118.,118.,3}
        };
        for(int J=0;J<7;++J){
            const auto& WallLine=Court[J];
            Frame(WallLine.A,WallLine.B);
            const double L=WallLine.L,R=Span+WallLine.R;
            const bool Recessed=J==1 || J==5;
            SchoolWall(L,R);
            if(!Recessed){
                SchoolQuoins(L,1.);
                SchoolQuoins(R,-1.);
            }
            if(J==3)SchoolEaves(-165.,Span+165.,174.);
            else if(J==2)SchoolEaves(-276.,Span-175.,185.);
            else if(J==4)SchoolEaves(0.,Span+260.,188.);
            else if(Recessed)SchoolEaves(164.,Span-174.,185.);
            else SchoolEaves(L-158.,R+158.,181.);
            if(Recessed || J==2 || J==4){
                const double PipeX=Recessed?L+24.:J==2?R-18.:L+17.;
                Rod(Zinc,V(PipeX,38.,2140.),V(PipeX,38.,3734.),5.5,7);
                for(double Z:{2408.,2798.,3211.,3629.})Box(Forged,PipeX-8.,PipeX+8.,2.,44.,Z,Z+5.);
                Patina(TEXT("WaterStain_01"),V(PipeX+43.,6.,2586.),78.,224.,3,.36);
            }
            if(!WallLine.Bays)continue;
            const double Pitch=Span/WallLine.Bays;
            for(int K=0;K<WallLine.Bays;++K){
                const double X=(K+.5)*Pitch;
                SchoolCellar(X);
                for(int Storey=0;Storey<3;++Storey){
                    const double Z=2542.+Storey*408.;
                    if(J==4 && !K && !Storey){
                        Box(CutStone,X-91.,X+91.,-4.,14.,Z-6.,Z+239.);
                        PlasterSkin(WornPlaster,X-75.,X+75.,15.,Z+6.,Z+219.,Z+12.);
                        Patina(TEXT("PlasterPeelBrickM_01"),V(X-18.,16.,Z+70.),92.,81.,4,.26);
                    }else SchoolPane(X,Z,Recessed?81.:74.,234.,3,J*11+K*5+Storey);
                }
            }
        }
        // Returns between recessed bays. None is an access across the court.
        const V WallsInPlan[]={
            {-36085,74718,0},{-36445,74710,0}, {-36466,75661,0},{-36107,75668,0},
            {-36130,76836,0},{-36492,76828,0}, {-36616,77691,0},{-36812,77686,0},
            {-36838,78884,0},{-36645,78886,0}, {-36547,79472,0},{-36191,79481,0},
            {-36218,80647,0},{-36579,80639,0}};
        for(int K=0;K<14;K+=2){
            Frame(WallsInPlan[K],WallsInPlan[K+1]);
            SchoolWall(1.,Span-1.);
            if(!K || K==2 || K==10)SchoolQuoins(K?5.:Span-5.,K?1.:-1.);
            if(K==2 || K==12){
                SchoolCellar(.5*Span);
                for(int F=0;F<3;++F)SchoolPane(.5*Span,2542.+408.*F,61.,234.,2,F+2);
            }
        }
        // Narrow stepped service bay between the portal and south wing.
        Frame(V(-36835,78750,0),V(-36838,78884,0));SchoolWall(0.,Span);
        Frame(V(-36870,78623,0),V(-36875,78750,0));SchoolWall(0.,Span);
        Frame(Court[3].A,Court[3].B);
        // The inset door lies 30 cm behind the piers in the source mesh.
        const double C=464.;
        Box(CutStone,C-205.,C+205.,-14.,24.,2265.,2719.);
        Box(Oak,C-152.,C+152.,22.,31.,2269.,2686.);
        for(double Side:{-1.,1.}){
            const double X=C+Side*75.;
            SchoolPanel(DeepGlass,X-57.,X+57.,32.,2360.,2660.);
            for(double D:{-19.,19.})SchoolPanel(Oak,X+D-3.,X+D+3.,35.,2360.,2660.);
            SchoolPanel(Oak,X-57.,X+57.,36.,2563.,2574.);
            Box(Brass,C+Side*13.-3.,C+Side*13.+3.,35.,42.,2376.,2445.);
            Box(WalnutSeat,X-57.,X+57.,30.,34.,2295.,2345.);
            const double F=C+Side*303.;
            Rod(PolishedSill,V(F,4.,2596.),V(F,26.,2596.),58.,16);
            Rod(HonedLimestone,V(F,23.,2596.),V(F,31.,2596.),50.,16);
            for(int J=0;J<8;++J){
                const double Angle=J*.25*PI;
                const V Centre(F,32.,2596.),D(35.*FMath::Cos(Angle),0.,35.*FMath::Sin(Angle));
                const V W(-.22*D.Z,0.,.22*D.X);
                Face(WarmAshlar,Centre+.18*D,Centre+.6*D+W,Centre+D,Centre+.6*D-W,V::RightVector);
            }
            for(int Row=0;Row<2;++Row)SchoolPane(F,2840.+Row*431.,48.,237.,2,Row+3);
        }
        Box(GraniteBase,C-158.,C+158.,10.,47.,2255.,2281.);
        Box(HonedLimestone,C-216.,C+216.,4.,47.,2708.,2730.);
        for(int K=0;K<2;++K){
            const double H=2840.+K*431.;
            SchoolPane(C,H,144.,244.,4,K+1);
            for(double DX:{-123.,-53.,53.,123.}){
                Box(Graphite,C+DX-1.4,C+DX+1.4,20.,36.,H-10.,H+63.);
            }
            for(double Z:{H+8.,H+61.})Box(Forged,C-144.,C+144.,33.,37.,Z,Z+4.);
        }
        // Light metal porch with thin raked struts and a folded drip rail.
        Box(BridgeSteel,C-225.,C+225.,18.,182.,2727.,2738.);
        Box(Zinc,C-227.,C+227.,181.,188.,2725.,2743.);
        for(double DX:{-196.,196.}){
            Rod(Forged,V(C+DX,21.,2636.),V(C+DX,152.,2729.),3.4,7);
            Box(Forged,C+DX-5.,C+DX+5.,14.,28.,2620.,2682.);
        }
    }
