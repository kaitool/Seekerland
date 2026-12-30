// School sports ground above the lower gym and the former gym on Schifflaube.
// The light playing rectangle is smaller than the entire paved 30 x 15 m apron.
#if defined(SL_MATTE_PLAYGROUND)
            if(Mode==710){
                // Two colours of weathered court markings. Clip the strips to
                // the terrain triangles, even where the line crosses a tile edge.
                Paint(8,-82.,2207.,-675.,675.);
                Paint(12,-315.,-82.,-675.,675.);
                Paint(12,2207.,2500.,-675.,675.);
                Paint(12,-315.,2500.,-850.,-675.);
                Paint(12,-315.,2500.,675.,820.);
                for(double D:{-692.,683.})Paint(7,-83.,2208.,D,D+8.);
                for(double D:{-641.,641.})Paint(5,2.,2123.,D-2.,D+2.);
                for(double U:{0.,2125.})Paint(5,U-2.,U+2.,-639.,639.);
                Paint(5,1060.,1065.,-639.,-136.);Paint(5,1060.,1065.,136.,639.);
                // Cross-sections of each arc expressed in Paint's y + slope*x basis.
                auto Arc=[&](double X0,double Radius,double HalfWidth,int Part,bool Dashed,bool Blue){
                    if(R<X0-Radius-8. || L>X0+Radius+8. || Lo>Radius+8. || Hi< -Radius-8.)return;
                    constexpr int N=30;
                    for(int J=0;J<N;++J){
                        if(Dashed && J%2==0)continue;
                        const double T0=J*PI/N,T1=(J+1)*PI/N;
                        const double U0=X0-Radius*FMath::Cos(T0),U1=X0-Radius*FMath::Cos(T1);
                        if((Part>0 && J<N/2) || (Part<0 && J>=N/2) || U1<L || U0>R)continue;
                        const double Val=Radius*FMath::Sin(T0),Slope0=(Val-Radius*FMath::Sin(T1))/(U1-U0);
                        const double Intercept=Val+Slope0*U0,W=HalfWidth*FMath::Sqrt(1.+Slope0*Slope0);
                        for(double Sign:{-1.,1.})
                            Paint(5,U0,U1,Sign*Intercept-W,Sign*Intercept+W,Sign*Slope0,0.,0,Blue);
                    }
                };
                Arc(1062.5,134.,2.,0,false,false);
                for(int I=0;I<2;++I){
                    const double U=I?2125.:0.;
                    Arc(U,408.,2.,I?-1:1,false,false);
                    Arc(U,575.,2.,I?-1:1,true,true);
                    const double Spot=U+(I?-475.:475.);
                    Paint(5,Spot-2.,Spot+2.,-13.,13.);
                }
                continue;
            }
            if(Mode==711){
                if(Start.X==25380.){
                    Paint(8,0.,Len,0.,403.);
                    Paint(6,0.,Len,403.,665.);
                    Paint(7,16.,411.,416.,425.);
                    Paint(7,656.,Len-10.,416.,425.);
                }else{
                    // Turf behind the perimeter with two scooped-out sand beds.
                    auto Bed=[&](double U,double D,double RX,double RY){
                        for(int K=0;K<12;++K){
                            const double A0=K*PI/12.,A1=(K+1)*PI/12.;
                            const double L0=U-RX*FMath::Cos(A0),R0=U-RX*FMath::Cos(A1);
                            if(R<L0 || L>R0)continue;
                            const double S=RY*(FMath::Sin(A0)-FMath::Sin(A1))/(R0-L0);
                            const double B0=S*L0+RY*FMath::Sin(A0);
                            Paint(11,L0,R0,-800.,D-B0,0.,-S,2);
                            Paint(11,L0,R0,D-B0,D+B0,-S,2.*S);
                            Paint(11,L0,R0,D+B0,805.,S,-S,1);
                        }
                    };
                    Paint(11,-315.,435.,-800.,805.,0.,0.,3);
                    Bed(755.,-585.,320.,142.);
                    Paint(11,1075.,1495.,-800.,805.,0.,0.,3);
                    Bed(1741.,-460.,246.,244.);
                    Paint(11,1987.,2500.,-800.,805.,0.,0.,3);
                }
                continue;
            }
#elif defined(SL_MATTE_COURTS)
            if((X==12600 || X==25200) && (Y==-12600 || Y==0)){
                const FVector Anchor(24156,-4635,0),LongEdge=FVector(1194,1721,0).GetSafeNormal();
                const FVector Offset(-LongEdge.Y,LongEdge.X,0);
                Segment(Anchor+850.*Offset,Anchor+850.*Offset+2125.*LongEdge,710);
                Segment(Anchor+2470.*Offset,Anchor+2470.*Offset+2125.*LongEdge,711);
                Segment(FVector(25380,-2849,0),FVector(26259,-3453,0),711);
            }
#elif defined(SL_QUARTIER_TRIM)
    if(Site.X>=24130. && Site.X<=26290. && Site.Y>=-5250. && Site.Y<=-2835.){
        const FVector LocalHall=Site-FVector(25380,-2849,0);
        const FVector HallDir=FVector(879,-604,0).GetSafeNormal();
        const double U0=LocalHall|HallDir,D0=LocalHall.Y*HallDir.X-LocalHall.X*HallDir.Y;
        if((D0>=-9. && D0<=12. && U0>=-2. && U0<=1069.) ||
           (U0>=1. && U0<=14. && D0>=-2169. && D0<-64.))continue;
    }
#else
    void PipeClampMatte(double X,double D,double H){
        Rod(Graphite,V(X,D,-5),V(X,D,H-23),5,7);
        Rod(Zinc,V(X,D,H-23),V(X,D+17,H-4),5,7);
        for(double Z=114.;Z<H-35.;Z+=201.)Rod(Zinc,V(X,D,Z),V(X,D,Z+4),6,6);
    }
    void MatteTurnhalle(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        Frame(V(25380,-2849,0),V(26259,-3453,0));
        const V Front=V::RightVector,Up=V::UpVector;
        const double C=534.;
        auto Pane=[&](int32 Id,double L,double R,double D,double S,double T){
            Face(Id,V(L,D,S),V(R,D,S),V(R,D,T),V(L,D,T),Front);
        };
        auto Step=[&](double From,double To,double Top){
            Block(C,(From+To)*.5,(Top-15)*.5,101,(To-From)*.5,(Top+15)*.5);
            if(!Draw)return;
            Box(GraniteBase,C-101,C+101,From,To,-15,Top-5);
            Box(PolishedSill,C-102,C+102,From,To+1,Top-5,Top);
        };
        Step(13,78,91);
        Step(360,419,68);Step(419,462,57);Step(462,505,45);Step(505,548,33);
        for(int Side=0;Side<2;++Side){
            const double A=Side?655.:0.,B=Side?1065.:413.;
            Block((A+B)*.5,403,99,(B-A)*.5,14,90);
            if(!Draw)continue;
            Box(CutStone,A,B,390,415,-15,81);
            Box(PolishedSill,A-1,B+1,387,418,81,89);
            for(double H:{103.,174.})Rod(Zinc,V(A,403,H),V(B,403,H),2.3,6);
            for(int K=0;K<=24;++K){
                const double X=FMath::Lerp(A+3.,B-3.,K/24.);
                const bool Post=K%8==0;
                Rod(Zinc,V(X,403,89),V(X,403,Post?187.:181.),Post?3.5:1.2,5);
            }
            // Leaves fixed back into the yard. The 2.42 m gate stays open.
            const double U=Side?B-404.:A+404.;
            for(double H:{92.,176.})Rod(Zinc,V(U,404,H),V(U,289,H),2.2,5);
            Rod(Zinc,V(U,404,92),V(U,289,176),2,5);
            for(int J=0;J<=7;++J)Rod(Zinc,V(U,289+16*J,92),V(U,289+16*J,176),1.4,5);
        }
        if(Draw){
            // Converted 1882 gymnasium. Surveyed central reveal is about 15 cm
            // proud of the two adjoining glazed fields. Preserve the existing roof.
            Box(AgedLime,1,1066,-8,6,-12,638);
            Box(CutStone,227,838,-6,7,636,746);
            Box(PaleStone,1,1066,6,9,-12,142);
            for(double X:{0.,838.}){
                const double L=X+1,R=X+227,U=(L+R)*.5;
                Box(CutStone,L,R,6,12,142,262);
                for(int K=0;K<5;++K)Pane(Stone,L,R,12.4,145+K*25,147+K*25);
                Box(PolishedSill,L,R,6,21,256,272);
                Box(CutStone,L,R,6,19,487,499);
                Box(CutStone,U-50,U+50,6,13,269,451);
                Pane(FactoryGlass,U-35,U+35,14,274,436);
                for(double Y0:{276.,330.,384.,435.})Pane(Linen,U-36,U+36,16,Y0,Y0+3);
                Box(Linen,U-2,U+2,14,17,275,435);
                PipeClampMatte(U+(X>0?91.:-91.),17,638);
                Patina(TEXT("WaterStain_03"),V(L+112,9,114),164,56,2,.51);
            }
            auto ArchTop=[&](double X){return 675.-.00073*(X-C)*(X-C);};
            auto Arc=[&](double X,double D,double H){return V(X,D,ArchTop(X)+H);};
            for(int J=0;J<24;++J){
                const double L=233.+25*J,R=L+25.;
                Face(FactoryGlass,V(L,13,269),V(R,13,269),Arc(R,13,0),Arc(L,13,0),Front);
                Face(Stone,Arc(L,14,-5),Arc(R,14,-5),Arc(R,14,10),Arc(L,14,10),Front);
                Face(J%4==1?PaleStone:WarmAshlar,Arc(L+.6,15,10),Arc(R-.6,15,10),Arc(R-.6,15,67),Arc(L+.6,15,67),Front);
                Rod(CutStone,Arc(L,16,68),Arc(R,16,68),4,5);
                if(J%2==1)continue;
                const double U=L;
                Box(Linen,U-1.5,U+1.5,14,16,274,ArchTop(U)-5);
            }
            for(double S:{-1.,1.}){
                const double A=C+S*296.,B=C+S*102.;
                for(double H:{317.,364.,411.,462.,534.,581.})
                    Pane(Linen,FMath::Min(A,B),FMath::Max(A,B),16.5,H,H+3);
                Box(CutStone,A-9,A+9,8,23,138,625);
                Box(CutStone,B-10,B+10,9,24,135,671);
                Box(PolishedSill,FMath::Min(A,B),FMath::Max(A,B),12,22,466,490);
                Box(CutStone,FMath::Min(A,B),FMath::Max(A,B),7,22,129,269);
                Box(PolishedSill,FMath::Min(A,B),FMath::Max(A,B),7,28,253,272);
                for(double H:{157.,186.,215.,244.})Pane(Stone,FMath::Min(A,B),FMath::Max(A,B),22.5,H,H+2);
                const double X=C+S*161.;
                Rod(CutStone,V(X,0,744),V(X,18,744),31,20);
                Rod(Recess,V(X,18,744),V(X,19,744),18,20);
                const V A0(C+S*551.,56,642),B0(C+S*125.,56,878);
                Rod(Zinc,A0,B0,6,7);
                Rod(AgedLime,A0-12.*Up,B0-12.*Up,8,6);
            }
            Box(AgedLime,C-106,C+106,1,12,671,870);
            Box(CutStone,C-102,C+102,8,27,75,330);
            Box(PolishedSill,C-120,C+120,7,42,314,331);
            Pane(DeepGlass,C-84,C+84,26,331,649);
            for(int K=0;K<=4;++K)Box(Linen,C-86+42*K,C-82+42*K,26,29,331,649);
            for(int K=0;K<7;++K)Pane(Linen,C-84,C+84,29.5,336+K*48,339+K*48);
            Box(PolishedSill,C-93,C+93,26,34,533,548);
            Pane(Recess,C-81,C+81,28,91,298);
            for(double S:{-1.,1.}){
                const double A=C+S*39.;
                Box(Oak,A-38,A+38,28,32,92,289);
                Box(WalnutSeat,A-26,A+26,32,34,190,271);
                Pane(DeepGlass,A-22,A+22,34.5,194,266);
                Box(Brass,C+S*8.-2,C+S*8.+2,34,39,139,188);
            }
            Box(RailBlue,C+130,C+150,23,25,214,234);
            Letter(TEXT("6"),V(C+140,26,224),14,FColor::White);
            QuartierProp(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack.SM_Bike_Rack"),V(216,163,69),72,0,207);
            Cycle(185,304,Graphite,64.2,3.65);
            QuartierProp(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack.SM_Bike_Rack"),V(782,180,68),75,0,212);
        }
        Block(239,305,112,89,24,47);
        Frame(V(24156,-4635,0),V(25350,-2914,0));
        if(Draw){
            Box(AgedLime,0,Span,-5,6,4,639);
            Box(PaleStone,0,Span,4,11,4,146);
            Box(CutStone,0,Span,6,15,146,258);
            Box(PolishedSill,0,Span,8,24,249,265);
            Box(CutStone,0,Span,6,18,483,494);
            Box(Zinc,0,Span,6,31,622,635);
            for(int J=0;J<7;++J){
                const double X=151.+J*(Span-302.)/6.;
                Box(CutStone,X-109,X+109,6,19,258,572);
                Pane(FactoryGlass,X-97,X+97,20,273,558);
                for(double Z=280;Z<558;Z+=46.)Pane(Linen,X-97,X+97,22,Z,Z+3.);
                for(int K=-2;K<=2;++K)Box(Linen,X+K*48-2,X+K*48+2,20,23,272,560);
                Box(PolishedSill,X-111,X+111,18,28,268,276);
                if(!(J%2))Patina(TEXT("WaterStain_01"),V(X,15,193),104,113,2,.28);
            }
            for(double U:{27.,Span-26.})PipeClampMatte(U,28,633);
        }
        // Court and goal posts share the same measured axis as the painted lines.
        for(int I=0;I<2;++I){
            const double X=I?2125.:0.,S=I?1.:-1.,G=I?49.:87.;
            const double Rear=X+S*102.;
            Block(Rear,850,G+94,4,153,96);
            Block(X,850,G+204,5,154,4);
            for(double D:{700.,1000.})Block(X+S*50.,D,G+98,55,5,103);
            if(!Draw)continue;
            // Rear stanchions lean in. Crossbar is 2 m above the playing surface.
            Box(Linen,X-4,X+4,696,1004,G+200,G+208);
            for(double D:{700.,1000.}){
                Box(Linen,X-4,X+4,D-4,D+4,G-7,G+200);
                Rod(Zinc,V(X,D,G+199),V(X+S*72.,D,G+192),3,6);
                Rod(Zinc,V(X+S*72.,D,G+192),V(Rear,D,G-4),3,6);
                Rod(Zinc,V(X,D,G+4),V(Rear,D,G+4),3,6);
                for(int J=0;J<5;++J)
                    Rod(PowderSteel,V(X+S*18.*J,D,G+4),V(X+S*14.*J,D,G+190),.5,4);
            }
            Rod(Zinc,V(Rear,700,G+4),V(Rear,1000,G+4),3,6);
            for(int J=0;J<=24;++J){
                const double D=700.+12.5*J;
                const V B(X+S*72.,D,G+192);
                Rod(PowderSteel,V(Rear,D,G+4),B,.57,4);
                Rod(PowderSteel,B,V(X,D,G+200),.53,4);
            }
            for(int J=1;J<=15;++J){
                const double U=Rear-2.*J*S,H=G+4.+12.5*J;
                Rod(PowderSteel,V(U,700,H),V(U,1000,H),.55,4);
                for(double D:{700.,1000.})Rod(PowderSteel,V(U,D,H),V(X,D,H),.5,4);
            }
        }
        // Dark mesh along the street. Clear breaks at the corner and footpath.
        auto Fence=[&](double L,double R,int N){
            Block(2388,(L+R)*.5,148,4,(R-L)*.5,127);
            if(!Draw)return;
            auto BaseH=[&](double D){return 35.+.004*(D-200.);};
            for(int J=0;J<=N;++J){
                const double D=FMath::Lerp(L,R,double(J)/N);
                Rod(Forged,V(2388,D,BaseH(D)-19),V(2388,D,BaseH(D)+246),4.6,6);
            }
            for(int J=0;J<=N*12;++J){
                const double D=FMath::Lerp(L,R,double(J)/(N*12));
                Rod(Graphite,V(2388,D,BaseH(D)+8),V(2388,D,BaseH(D)+241),.72,4);
            }
            for(int J=0;J<=12;++J){
                const double H=9.+19.*J;
                Rod(Forged,V(2388,L,BaseH(L)+H),V(2388,R,BaseH(R)+H),J%6?.74:2.3,5);
            }
        };
        Fence(225,1200,5);Fence(1435,1670,1);
        // Two play islands. Keep the gap between the swings and the tower open.
        Block(1741,2010,121,68,68,62);
        for(double X:{1680.,1802.})for(double D:{1949.,2071.})Block(X,D,255,6,6,80);
        const V Ramp0(1741,2078,175),Ramp1(1741,2265,79),Run=Ramp1-Ramp0;
        Block(1741,2171.5,127,Run.Size()*.5,41,4,Run);
        Block(1741,2010,366,76,76,38);
        for(double X:{535.,975.})Block(X,1885,186,6,74,113);
        for(double X:{665.,843.})Block(X,1885,123,34,16,6);
        if(!Draw)return;
        for(double X:{1680.,1802.})for(double D:{1949.,2071.}){
            Rod(WornWood,V(X,D,54),V(X,D,343),7,8);
            Rod(Zinc,V(X,D,59),V(X,D,80),8,8);
            Rod(Brass,V(X-8,D,174),V(X+8,D,174),3,6);
        }
        for(int J=0;J<9;++J){
            const double D=1942.+J*15.;
            Box(J%4?WalnutSeat:Oak,1673,1809,D,D+14.6,170,179);
        }
        for(double X:{1680.,1802.}){
            for(double D=1966.;D<2065.;D+=17.)Box(GreenCedar,X-2,X+2,D-6,D+6,180,242);
            Box(Oak,X-5,X+5,1944,2076,242,250);
        }
        for(double X:{1695.,1787.})Rod(WornWood,V(X,1863,58),V(X,1942,178),5,6);
        for(int J=1;J<=4;++J)Rod(WornWood,V(1695,1863+16*J,58+24*J),V(1787,1863+16*J,58+24*J),4,6);
        for(int J=0;J<4;++J){
            auto Edge=[&](int K,double W,double H){
                const double A=(K+.5)*PI*.5;
                return V(1741+W*FMath::Cos(A),2010+W*FMath::Sin(A),H);
            };
            Face(J%2?KilnRed:Terracotta,Edge(J,115,326),Edge(J+1,115,326),Edge(J+1,4,405),Edge(J,4,405),Up);
            Rod(RedCedar,Edge(J,115,326),Edge(J,4,405),4,6);
        }
        Rod(Copper,V(1741,2010,397),V(1741,2010,421),6,8);
        const V Border(39,0,0),Lip(0,0,17),Lift(0,0,4);
        Face(Alloy,Ramp0-Border+Lift,Ramp1-Border+Lift,Ramp1+Border+Lift,Ramp0+Border+Lift,Up);
        Face(Graphite,Ramp0-Border,Ramp1-Border,Ramp1+Border,Ramp0+Border,-Up);
        for(double S0:{-1.,1.}){
            const V A0=Ramp0+Border*S0,A1=Ramp1+Border*S0;
            Face(Zinc,A0,A1,A1+Lip,A0+Lip,-Border*S0);
            Face(Zinc,A0,A1,A1+Lip,A0+Lip,Border*S0);
            Rod(Thyme,A0+Lip,A1+Lip,2.5,6);
        }
        Rod(Myrtle,V(521,1885,304),V(989,1885,304),7,8);
        for(double X:{535.,975.})for(double S0:{-1.,1.}){
            Rod(GreenCedar,V(X,1885+S0*74,66),V(X,1885,304),6,7);
            Rod(Forged,V(X,1885+S0*74,66),V(X,1885+S0*69,82),7,7);
        }
        for(double X:{665.,843.}){
            Box(Myrtle,X-33,X+33,1869,1901,118,128);
            for(double S0:{-1.,1.}){
                const V A(X+S0*29,1885,126),B(X+S0*39,1885,301);
                Rod(Zinc,A,B,1.3,5);
                Rod(Forged,B-6.*V::ForwardVector,B+6.*V::ForwardVector,8,6);
            }
        }
        const TCHAR* Hornbeam=TEXT("/Game/EuropeanHornbeam/Geometry/SimpleWind/SM_EuropeanHornbeam_Field_02.SM_EuropeanHornbeam_Field_02");
        const TCHAR* Beech=TEXT("/Game/EuropeanBeech/Geometry/SimpleWind/SM_EuropeanBeech_Field_01.SM_EuropeanBeech_Field_01");
        QuartierProp(Hornbeam,V(2280,1485,43),666,34,447);
        QuartierProp(Beech,V(2301,1050,42),745,124,509);
        QuartierProp(Hornbeam,V(2275,636,39),690,74,451);
        QuartierProp(Beech,V(112,1800,84),791,241,612);
        for(double U:{440.,1290.,2035.})
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                         V(U,1728,U<500.?81.:U<1800.?65.:54.),23,U*.139,62);
    }
#endif
