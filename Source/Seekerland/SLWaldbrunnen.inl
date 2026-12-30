// Englische Anlagen: Brunnennische. Umland park plan and north approach.
// The centre line follows the 2021 panorama; dimensions and the return
// into the hillside are estimates on the 2 m survey raster.
#if defined(SL_BRUNNEN_BELAG)
            if(Mode==731){
                Paint(11,0,Len,-110,110);
                Paint(3,0,Len,-118,-110); Paint(3,0,Len,110,118);
                continue;
            }
#elif defined(SL_BRUNNEN_WEGE)
        if(X==12600 && Y==12600){
            const FVector A731(17994.48,23456.06,0),B731(16930.12,23916.47,0);
            const FVector C731(16223.54,24118.88,0),D731(15045.84,24238.11,0);
            Segment(A731,B731,731,0.,.064728);
            Segment(B731,C731,731,.064728,.089285);
            Segment(C731,D731,731,.089285,0.);
        }
#elif defined(SL_QUARTIER_PORTAL)
            // Grade before projecting the gravel and cooking walking collision.
            // Leave the shared tile boundary unchanged.
            if(S==0 && X==12600 && Y==12600){
                auto Ease731=[](double Lo,double Hi,double Val){
                    const double Q=FMath::Clamp((Val-Lo)/(Hi-Lo),0.,1.);
                    return Q*Q*(3.-2.*Q);
                };
                TArray<FVector> Sums731;
                Sums731.Init(FVector::ZeroVector,P.Num());
                TBitArray<> Edited731(false,P.Num());
                for(int32 K=0;K<P.Num();++K){
                    FVector& Pt=P[K];
                    const double E=Pt.X-4064.,F=Pt.Y-11840.;
                    if(F>=760. || F< -2600. || FMath::Abs(E)>3000.)continue;
                    const double U=-.96133477865*E+.27538235847*F,D=-.27538235847*E-.96133477865*F;
                    const double AU=FMath::Abs(U),W=430.+.18*FMath::Max(0.,U-335.)+.13*FMath::Max(0.,-U-400.);
                    const double Back=W-236.-354.*(1.-Ease731(287.,607.,AU));
                    const double Weight=(1.-Ease731(1550.,2130.,AU))*Ease731(Back-515.,Back,D)*(1.-Ease731(239.,680.,D-W));
                    if(Weight<=0.)continue;
                    const double H=1444.+.05*FMath::Min(U,300.)-.06*FMath::Max(U-300.,0.)+.135*FMath::Max(0.,U-1100.)-.016*(D-310.);
                    Pt.Z=FMath::Lerp(Pt.Z,H,Weight); Edited731[K]=true;
                }
                for(int32 J=0;J+2<Indices.Num();J+=3){
                    const int32 A731=Indices[J],B731=Indices[J+1],C731=Indices[J+2];
                    if(!Edited731[A731] && !Edited731[B731] && !Edited731[C731])continue;
                    FVector N731=FVector::CrossProduct(P[B731]-P[A731],P[C731]-P[A731]);
                    if(N731.Z<0.)N731=-N731;
                    Sums731[A731]+=N731; Sums731[B731]+=N731; Sums731[C731]+=N731;
                }
                for(int32 K=0;K<P.Num();++K)if(Edited731[K]){
                    Normals[K]=Sums731[K].GetSafeNormal(UE_SMALL_NUMBER,FVector::UpVector);
                    Tangents[K]=FProcMeshTangent(FVector::CrossProduct(FVector::RightVector,Normals[K]).GetSafeNormal(),false);
                }
            }
#else
    void Waldbrunnen(){
        Frame(V(16664,24440,0),V(15704,24715,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Up=V::UpVector;
        auto Arc=[](double T,double R,double Z){
            return V(R*FMath::Sin(T),253.-R*FMath::Cos(T),Z);
        };
        auto Bank=[&](double T){return Arc(T,715,1655.-156.*FMath::Square(FMath::Sin(T)));};
        // Retain the bank behind the spring, closing the low ends too.
        for(int I=0;I<20;++I){
            const double A=PI*(I-10)/20.,B=PI*(I-9)/20.;
            const V L=Arc(A,260,1681),R=Arc(B,260,1681),N=V(0,253,1681)-L;
            const V P=Bank(A),Q=Bank(B);
            Face(Slate,L,R,R-Up*312,L-Up*312,N);
            Face(Stone,L,R,Q,P,Up);
            Face(Stone,P,Q,Q-Up*350,P-Up*350,-N);
            if(Draw)Face(I%5?Thyme:Myrtle,L+Up,R+Up,Q+Up,P+Up,Up);
        }
        for(double S:{-1.,1.}){
            const V L(S*260,253,1681),R(S*715,253,1499);
            Face(Stone,L,R,R-Up*350,L-Up*350,V::RightVector);
            for(int J=0;J<10;++J){
                const double A=260.+45.5*J,B=A+45.5;
                const double X=S*(A+B)*.5,H=1693.-18.2*J;
                Box(Stone,X-22.5,X+22.5,215,263+J%3,1384,H);
                if(Draw){
                    const double D=264.+J%3;
                    Face(J%4?CutStone:Masonry,V(X-22,D,1385),V(X+22,D,1385),V(X+22,D,H),V(X-22,D,H),V::RightVector);
                    Box(J%4?GraniteBase:CutStone,X-22.5,X+22.5,212,267,H,H+6);
                    if(J==1 || J==5)Patina(J==1?TEXT("WaterStain_02"):TEXT("WaterStain_03"),V(X,D,H-45.),42,89,2,.27);
                }
            }
            Block(S*157,158,1504,29,29,38);
        }
        // Inner threshold and a single tapered riser; the eastern approach
        // is 24 cm lower than the western one.
        Box(Slate,-260,260,-5,281,1380,1466);
        const V L(-260,320,1448),R(260,320,1460),Step(0,-40,0);
        Face(Stone,L,R,R+Step,L+Step,Up);
        Face(Stone,L,R,R-Up*74,L-Up*74,V::RightVector);
        for(V Pt:{L,R})Face(Stone,Pt,Pt+Step,Pt+Step-Up*74,Pt-Up*74,Pt.X<0.?-V::ForwardVector:V::ForwardVector);
        Box(Stone,-35,35,0,56,1466,1471);
        for(double S:{-1.,1.})Box(Stone,32*S-3,32*S+3,0,56,1471,1481);
        Box(Stone,-29,29,50,56,1471,1481);
        if(Draw){
            // Taper each course into the curve. Alternate the vertical
            // joints so the middle block of course three carries the mask.
            for(int J=0;J<6;++J){
                const int Count731=J%2?10:9;
                for(int I=0;I<Count731;++I){
                    const double A=PI*(double(I)/Count731-.5)+.003,B=PI*(double(I+1)/Count731-.5)-.003;
                    const double Z=1466.+43*J,H=Z+(J<5?41.7:8.);
                    const double Rho=J==5?242.:249.+(I*5+J*7)%4;
                    const V L0=Arc(A,Rho,Z),R0=Arc(B,Rho,Z),L1=Arc(A,Rho,H),R1=Arc(B,Rho,H);
                    const V LS=Arc(A,264,Z),RS=Arc(B,264,Z),LF=Arc(A,264,H),RF=Arc(B,264,H);
                    const V N=V(0,253,Z)-L0;
                    Face(J==5?GraniteBase:J==0?CutStone:(I+J)%5?WarmAshlar:CutStone,L0,R0,R1,L1,N);
                    Face(GraniteBase,L0,L1,LF,LS,L0-R0); Face(GraniteBase,R0,R1,RF,RS,R0-L0);
                    Face(CutStone,L1,R1,RF,LF,Up); Face(CutStone,L0,R0,RS,LS,-Up);
                }
            }
            // Fan of gneiss slabs and the rusty sediment against the foot.
            for(int J=0;J<6;++J){
                const int Pieces=2+2*J;
                for(int I=0;I<Pieces;++I){
                    const double A=PI*(double(I)/Pieces-.5)+.003,B=PI*(double(I+1)/Pieces-.5)-.003;
                    const double R0=1.+44.*J,R1=J<5?44.+44.*J:250.,Z=1466.7+.09*((I+J)%3);
                    Face(J==5?CopperShade:(I+J)%4?ConcourseGranite:HonedLimestone,
                         Arc(A,R0,Z),Arc(B,R0,Z),Arc(B,R1,Z),Arc(A,R1,Z),Up);
                }
            }
            for(int I=-4;I<4;++I)Box(GraniteBase,65*I+.5,65*I+64.5,253,281,1465,1467);
            // Relief cut into the centre block. Split the face into a
            // forehead, cheekbones and a recessed lip, then tuft the crown.
            auto Relief=[&](int Mat,V Centre,V Rad){
                auto Q=[&](int I,int J){
                    const double A=PI*I/6.,B=.389*(J-4);
                    return Centre+V(FMath::Sin(A)*FMath::Cos(B),FMath::Cos(A)*FMath::Cos(B),FMath::Sin(B))*Rad;
                };
                for(int J=0;J<8;++J)for(int I=0;I<12;++I)
                    Face(Mat,Q(I,J),Q(I+1,J),Q(I+1,J+1),Q(I,J+1),Q(I,J)-Centre);
            };
            Relief(CutStone,V(0,12,1578),V(22,13,23));
            for(double S:{-1.,1.}){
                Rod(GraniteBase,V(S*4,24,1582),V(S*13,22,1581),3,7);
                Rod(CutStone,V(S*1,25,1584),V(S*15,22,1587),3.8,8);
                Rod(CutStone,V(S*6,25,1574),V(S*16,21,1578),4,8);
            }
            Rod(WarmAshlar,V(0,24,1585),V(0,31,1576),4.,14);
            Rod(Forged,V(0,17,1567),V(0,33,1567),3.,14);
            Relief(Myrtle,V(0,14,1598),V(24,14,8));
            for(int I=-5;I<=5;++I){
                const double X=I*4.,Z=1601.-I*I*.25;
                Rod(I%2?Thyme:Myrtle,V(X,16,Z+1),V(X,26-.26*I*I,Z+(I+7)%5-6),4.,14);
            }
            Patina(TEXT("WaterStain_01"),V(0,8,1525),64,113,2,.28);
            Face(ClearPane,V(-29,4,1478),V(29,4,1478),V(29,50,1478),V(-29,50,1478),Up);
            Box(Recess,-59,-42,20,42,1466,1468);
            for(int I=0;I<6;++I)Box(Forged,-59,-42,21+I*4,22+I*4,1468,1468.6);
            auto Jet=[](double T){return V(0,33.+10*T,1567.-89*T*T);};
            for(int I=0;I<10;++I)Rod(Haze,Jet(.1*I),Jet(.1*(I+1)),.74-.031*I,5);
            for(double Rho:{2.2,5.3})for(int I=0;I<16;++I){
                auto Ring=[&](double A){return V(Rho*FMath::Sin(A),43.+Rho*FMath::Cos(A),1478.3);};
                Rod(Alloy,Ring(I*PI/8.),Ring((I+1)*PI/8.),.17,4);
            }
            for(double S:{-1.,1.}){
                QuartierProp(TEXT("/Game/HomeLife/Props/Meshes/SM_HL_FoldingChair.SM_HL_FoldingChair"),
                             V(S*157,158,1467),91.,90.+S*27.,60.);
                const V Tie(S*183,86,1494);
                Rod(Forged,V(S*173,69,1514),Tie,.9,6);
                Rod(Forged,Tie,V(S*171,150,1506),.9,6);
                for(int I=0;I<5;++I){
                    const double T=S*(.24+I*.29);
                    const V Point=FMath::Lerp(Arc(T,260,1681),Bank(T),.28);
                    QuartierProp(TEXT("/Game/A_Surface_Footstep/Geometry/SM_Bush.SM_Bush"),
                                 Point-Up*17,94.+9.*I,T*198.,149.);
                }
                for(int I=0;I<5;++I){
                    const double X=S*(307.+80.*I);
                    QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),
                                 V(X,282,S<0.?1425.-I*4.:1451.-I*3.),31.+I*3.,S*68.*I,73.);
                }
            }
        }
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
