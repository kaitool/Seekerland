    // Only this builder's broad, uninterrupted pool gets the optional lake
    // surface. The smaller basins share PoolFinish with streams and spouts.
    bool bKocherPool=false;
    static void StreamKocherWater(USLBernMesh* Mesh,int32 Slot)
    {
        const FSoftObjectPath Lake(TEXT("/Game/WaterPlane/Lake/Materials/M_LakeWater_01.M_LakeWater_01"));
        if(!UAssetManager::IsInitialized() || !FPackageName::DoesPackageExist(Lake.GetLongPackageName()))return;
        // Keep the existing surface until this legacy material has a complete
        // shader on the active RHI. A late result must not retain this district.
        UAssetManager::GetStreamableManager().RequestAsyncLoad(Lake,
            FStreamableDelegate::CreateWeakLambda(Mesh,[Mesh,Slot,Lake](){
                if(!Mesh->IsRegistered() || !Mesh->GetProcMeshSection(Slot))return;
                auto* Surface=Cast<UMaterialInterface>(Lake.ResolveObject());
                if(!CoatingReady(Surface) || Surface->GetBlendMode()!=BLEND_Opaque)return;
                const auto* Shader=Surface->GetMaterialResource(GMaxRHIShaderPlatform);
                if(!Shader || !Shader->IsGameThreadShaderMapComplete())return;
                auto* Pool=UMaterialInstanceDynamic::Create(Surface,Mesh);
                if(!Pool)return;
                // World-space ripples in centimetres. The shaded pool is only
                // 8.7 m across, with a gentle disturbance from the central jet.
                Pool->SetVectorParameterValue(TEXT("WaterColor A"),FLinearColor(.013f,.032f,.028f));
                Pool->SetVectorParameterValue(TEXT("WaterColor B"),FLinearColor(.055f,.079f,.047f));
                Pool->SetScalarParameterValue(TEXT("Water Scale"),142.f);
                Pool->SetScalarParameterValue(TEXT("Wave Speed"),.18f);
                Pool->SetScalarParameterValue(TEXT("Wavelet Scale"),54.f);
                Pool->SetScalarParameterValue(TEXT("Wavelet Speed"),.28f);
                Pool->SetScalarParameterValue(TEXT("Wavelet Normal Strength"),.36f);
                Pool->SetScalarParameterValue(TEXT("Main Roughness"),.115f);
                Mesh->SetMaterial(Slot,Pool);
                UE_LOG(LogTemp,Display,TEXT("SL_FAB_WATER pond=Kocherpark material=%s"),*Surface->GetName());
            }));
    }

    // Kocherpark, BRU 134. North is local -Y. Basin survey and its four
    // terrain samples share the grading applied in BernPreview.
    void KocherWeiher()
    {
        Frame(V(-146039,2241,0),V(-145039,2241,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        bKocherPool=Draw;
        // Offset the coping in plan, retaining both pairs of stepped shoulders.
        struct FEdgePoint { int X,Y,U,D; };
        constexpr FEdgePoint Rim[]={
            {-368,-132,-329,-117},{-274,-198,-255,-169},{-132,-283,-119,-250},
            {9,-311,10,-276},{274,-274,230,-245},{264,-236,219,-201},
            {340,-236,332,-201},{415,-198,392,-170},{472,-123,437,-111},
            {472,-19,437,-30},{415,66,391,39},{340,104,301,85},{349,151,310,132},
            {132,264,118,232},{9,311,4,275},{-264,283,-221,252},{-255,245,-211,210},
            {-330,245,-320,210},{-425,189,-399,164},{-472,104,-436,97},
            {-462,9,-428,22},{-415,-57,-392,-29},{-358,-85,-318,-66}
        };
        constexpr int Edges=UE_ARRAY_COUNT(Rim);
        const V Up=V::UpVector,Level(0,0,2807.8);
        for(int J=0;J<Edges;++J){
            const FEdgePoint& P=Rim[J];
            const FEdgePoint& Q=Rim[(J+1)%Edges];
            const V A(P.X,P.Y,2814.8),B(Q.X,Q.Y,2814.8);
            const V C(Q.U,Q.D,2814.8),D(P.U,P.D,2814.8);
            const V N=(B-A)^Up;
            Face(Slate,A,B,C,D,Up);
            Face(Slate,A,B,B-34.*Up,A-34.*Up,N);
            Face(Slate,D,C,C-11.*Up,D-11.*Up,-N);
            const V U(P.U,P.D,0),W(Q.U,Q.D,0);
            auto Fan=[&](int Id,double Z){
                const V H=Z*Up;
                Face(Id,H+U,H+W,H+W*.0001,H+U*.0001,Up);
            };
            Fan(Slate,2803.8);
            if(!Draw)continue;
            // Grey cut blocks, a bevel and recessed mortar beds at the joins.
            const int Stones=FMath::Max(1,FMath::RoundToInt32(V::Dist(A,B)/74.));
            const V Lip=.035*N.GetSafeNormal();
            for(int K=0;K<Stones;++K){
                const double T=(K+.012)/Stones,R=(K+.988)/Stones;
                const V E=FMath::Lerp(A,B,T),F=FMath::Lerp(A,B,R);
                const V G=FMath::Lerp(D,C,R),H=FMath::Lerp(D,C,T);
                const V Rise=Up*(K%2?1.64:1.57);
                const V L=.042*(H-E),M=.042*(G-F);
                Face(GraniteBase,E+Lip,F+Lip,F+Lip+.64*Up,E+Lip+.64*Up,N);
                Face(CutStone,E+Lip+.64*Up,F+Lip+.64*Up,F+Rise+M,E+Rise+L,N+Up*N.Size());
                const int Rock=(3*J+K)%7;
                Face(Rock==0?CutStone:Rock<4?ConcourseGranite:GraniteBase,E+Rise+L,F+Rise+M,G+Rise-M,H+Rise-L,Up);
                Face(CutStone,H,G,G+Rise-M,H+Rise-L,Up*N.Size()-N);
                // Dark tide marks climb unevenly from the pool. Small pale
                // inclusions follow the stone across the rounded top edge.
                const V Damp=-N.GetSafeNormal()*.11;
                Face(GraniteBase,H+Damp-7.2*Up,G+Damp-7.2*Up,
                     G+Damp-(2.6+.43*Rock)*Up,H+Damp-(3.1+.24*Rock)*Up,-N);
                for(int I=0;I<4;++I){
                    const double S=.10+.78*((J*19+K*37+I*23)%67)/67.;
                    const V Mark=FMath::Lerp(FMath::Lerp(E,F,S),FMath::Lerp(H,G,S),.18+.15*I)+Rise+.14*Up;
                    const V Grain=(F-E).GetSafeNormal()*(.6+.22*((K+I+J)%5)),Cross=(Up^Grain)*.55;
                    Face(I==1?HonedLimestone:Slate,Mark-Grain,Mark-Cross,Mark+Grain,Mark+Cross,Up);
                }
            }
            Fan(BasinWater,2807.8);
            const V Wet=Level-Up*.25;
            Face(Pine,Wet+U,Wet+W,Wet+W*.985,Wet+U*.985,Up);
        }
        const V Jet=Level+V(19,-9,0);
        Block(19,-9,2857,17,17,57);
        // Loose aluminium chairs. Their azimuths are independent of the basin.
        auto Chair=[&](double X,double Y,double Z,double Degrees){
            const double T=Degrees*PI/180.;
            const V U(FMath::Cos(T),FMath::Sin(T),0),D=Up^U;
            const V Base(X,Y,Z);
            Block(X,Y,Z+21,22,21,23,U);
            Block(X-23.*D.X,Y-23.*D.Y,Z+63,21,4,19,U);
            if(!Draw)return;
            auto P=[&](double A,double B,double H){return Base+A*U+B*D+H*Up;};
            for(double S:{-1.,1.}){
                const V L=P(22*S,-19,42),R=P(22*S,19,43);
                Rod(Alloy,P(23*S,-25,-3.9),L,1.3,6);
                Rod(Alloy,L,R,1.3,6);
                Rod(Alloy,R,P(23*S,24,-3.9),1.3,6);
                Rod(Alloy,L,P(20*S,-26,81),1.3,6);
            }
            // One pressed shell curling from the seat into the perforated back.
            auto Band=[&](double L,double R,double B,double E,double H,double K){
                const V A=P(L,B,H),F=P(R,B,H),G=P(R,E,K),I=P(L,E,K);
                const V Normal=(G-A)^U;
                Face(Alloy,A,F,G,I,Normal);
                Face(Zinc,I,G,F,A,-Normal);
            };
            Band(-22,22,21,17,39,45);
            Band(-22,22,17,-15,45,43);
            Band(-22,22,-15,-20,43,49);
            for(int J=0;J<4;++J){
                const double B=-20.-1.5*J,H=49.+8.*J;
                Band(-20,20,B,B-.9,H,H+4.8);
                for(int I=-2;I<=2;++I){
                    const double A=8.*I;
                    Band(A-2.3,A+2.3,B-.9,B-1.5,H+4.8,H+8.);
                }
            }
            Band(-20,20,-26,-26.5,81,83);
            if(Y<0. && SLFab::Exists(FCafeKit::Atlas)){
                // A folded scarf levels the sloping aluminium seat under the
                // book. Its lower face follows the 2 cm rise from back to front.
                auto Hem=[&](double A,double B){return P(A,B,44.+B/16.);};
                const V L=P(-15,-12,46),R=P(15,-12,46),F=P(15,13,46),E=P(-15,13,46);
                Face(Oxblood,L,R,F,E,Up);
                Face(Oxblood,L,Hem(-15,-12),Hem(15,-12),R,-D);
                Face(Oxblood,E,F,Hem(15,13),Hem(-15,13),D);
                Face(Oxblood,L,E,Hem(-15,13),Hem(-15,-12),-U);
                Face(Oxblood,R,Hem(15,-12),Hem(15,13),F,U);
                for(double A:{-13.,-11.,11.,13.})
                    Face(Canvas,P(A,-12,46.1),P(A+.63,-12,46.1),P(A+.63,13,46.1),P(A,13,46.1),Up);
                QuartierProp(FCafeKit::Atlas,P(1,0,46.1),4.,Degrees+96.,23.);
            }
        };
        Chair(193,-456,2805.6,-80);
        Chair(487,420,2796.7,-67);
        Chair(569,365,2798,-8);
        Chair(673,410,2798.1,49);
        Chair(686,523,2795.7,124);
        Chair(540,575,2795.7,202);
        if(!Draw)return;
        // Turned cast-iron shaft. Lobes of the bowl alternate with low spill points.
        struct FSection {double Radius,Height;};
        constexpr FSection Profile[]={
            {20,-3},{20,4},{14,6},{15,10},{9,13},{7,27},{12,31},{12,34},
            {7,38},{5,56},{11,62},{18,66},{29,70},{31,75},{28,76},{26,72},
            {8,71},{5,85},{8,91},{6,96},{3,99},{2,109}
        };
        auto Radial=[](double T){return V(FMath::Cos(T),FMath::Sin(T),0);};
        for(int K=0;K<24;++K){
            auto Turn=[&](int I,int J){
                const auto& F=Profile[I];
                const bool Flute=I>=12 && I<=15 && J%2==0;
                return Jet+Radial(J*PI/12.)*(F.Radius+(Flute?2.:0.))+Up*(F.Height-(Flute?2.9:0.));
            };
            for(int I=1;I<int(UE_ARRAY_COUNT(Profile));++I){
                const V A=Turn(I-1,K),B=Turn(I-1,K+1),C=Turn(I,K+1),D=Turn(I,K);
                Face(I==6 || I==14 || I==20?Bronze:Forged,A,B,C,D,(B-A)^(D-A));
            }
        }
        // The central jet breaks at its apex and falls back into the bowl.
        // A fine reflective edge on the clear stream catches the light in
        // the shade. No additional light, emitter or scene capture is needed.
        Rod(ClearPane,Jet+108.*Up,Jet+149.*Up,2.12,7);
        Rod(Canvas,Jet+108.*Up,Jet+147.*Up,.94,6);
        for(int I=0;I<6;++I){
            const V U=Radial(I*PI/3.);
            const V Side=Up^U;
            auto Crown=[&](double T){
                return Jet+U*(T*(22.+I))+Up*(109.+(161.+4.*I)*T-(199.+4.*I)*T*T);
            };
            for(int J=0;J<6;++J)
                Rod(J%3?ClearPane:Canvas,Crown(J/6.),Crown((J+1)/6.),1.10-.081*J,5);
            // Broken outer fan. Each bead follows the local ballistic tangent.
            for(int J=0;J<13;++J){
                const double T=.18+.82*(J+.12*(I%4))/13.;
                const V Drop=Crown(T)+U*(T*(20.+3.*I))+Side*(6.*FMath::Sin(51.*T+I));
                Rod((I+J)%3?Canvas:Glass,Drop,Drop+U*.92+Up*(2.9-7.*T),.59+.23*(J%3),4);
            }
            auto Stream=[&](double T){return Jet+U*(32.5+16.5*T)+Up*(72.1-72.4*T*T);};
            for(int J=0;J<7;++J){
                const V A=Stream(J/7.),B=Stream((J+1)/7.);
                Rod(ClearPane,A,B,1.45-.095*J,6);
                Rod((I+J)%4?Canvas:Alloy,A+Side*.61,B+Side*.61,.76-.038*J,5);
            }
            const V Splash=Jet+U*49.+Up*.38;
            for(double R:{4.5,11.,19.})for(int J=0;J<14;++J){
                if((J+I)%6==0)continue;
                const V A=Radial(.449*J+I+R),B=Radial(.449*(J+1)+I+R);
                const double W=R<5.?2.1:1.14;
                Face(J%4?Glass:Canvas,Splash+R*A,Splash+R*B,Splash+(R+W)*B,Splash+(R+W)*A,Up);
            }
        }
        // Short glancing crests around the shared splash zone. Leave breaks
        // between glints so the lake's moving normals stay visible underneath.
        for(int Band=0;Band<5;++Band)for(int J=0;J<48;++J){
            if((J+Band*5)%9<3)continue;
            const double R=77.+Band*21.+Band*Band*1.3;
            const double T=J*PI/24.+Band*1.27;
            const V A=Radial(T),B=Radial(T+PI/24.);
            const V Rise=Jet+Up*(.75-.08*Band);
            Face((J+Band)%5?Glass:Alloy,Rise+A*R,Rise+B*R,Jet+B*(R+1.9),Jet+A*(R+1.9),Up+(A+B)*.15);
        }
        // A few isolated leaves collect just inside the coping. Interpolate on
        // the surveyed inner edge rather than approximating the pond as a disc.
        for(int I:{0,2,6,7,12,15,16,20}){
            const FEdgePoint& A=Rim[I];
            const FEdgePoint& B=Rim[I+1];
            const V Leaf=Level+V(A.U+B.U,A.D+B.D,0)*(.45+.008*(I%4))+Up*.27;
            const V U=Radial(I*2.37)*(4.+I%3),W=(Up^U)*.51;
            const V Rib=Leaf+Up*.48;
            Face(I%3?Oak:Terracotta,Leaf-U,Leaf-W,Leaf+U,Rib,Up);
            Face(I%3?WarmAshlar:Oak,Leaf-U,Rib,Leaf+U,Leaf+W,Up);
        }
        // The solitary young tree and two informal shrub groups sit clear of the
        // gravel fork. Reuse one SimpleWind mesh at varied scales and rotations.
        const TCHAR* Hazel=TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02");
        QuartierProp(Hazel,V(107,588,2791),320.,27.,257.);
        // Surveyed rooting points outside the gravel fork and the chess court.
        const TCHAR* Maple=TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02");
        QuartierProp(Maple,V(-1740,870,2807),1460.,23.,1190.);
        QuartierProp(Maple,V(-1090,2410,2793),1240.,169.,975.);
        QuartierProp(Maple,V(1490,1800,2788),1310.,-51.,1050.);
        QuartierProp(Maple,V(2050,170,2803),1100.,93.,860.);
        if(SLFab::Exists(FCafeKit::Fern)){
            QuartierProp(FCafeKit::Fern,V(67,519,2792.6),38.,-14.,76.);
            QuartierProp(FCafeKit::Fern,V(154,525,2792.1),46.,31.,92.);
            QuartierProp(FCafeKit::Fern,V(177,583,2792.3),33.,-50.,68.);
        }
        const V Hedges[]={{3200,-240,2825},{3260,-155,2823},{3340,-251,2824},{3328,-396,2826},
            {3260,1150,2834},{3308,1238,2831},{3354,1336,2826},{3420,1387,2823},{3507,1474,2819}};
        int Index=0;
        for(const V& Foot:Hedges){
            QuartierProp(Hazel,Foot,130.+(Index*157)%57,137.*Index,Index<4?225.:182.);
            ++Index;
        }
        const V Understory[]={{131,599,2792},{54,623,2793},{62,569,2792},{3125,-128,2827},{3214,-40,2824},{3370,-131,2824},{3441,-325,2826},
            {3178,1229,2832},{3224,1315,2829},{3319,1440,2824},{3422,1525,2820},{3547,1575,2817},{3590,1424,2821}};
        for(const V& Foot:Understory){
            QuartierProp(Index%3?TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"):
                TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                Foot,27.+(Index*19)%28,137.*Index,76.);
            ++Index;
        }
    }
