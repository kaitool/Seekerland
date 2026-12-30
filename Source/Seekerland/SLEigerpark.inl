// Eigerpaerkli, Bern. Stadt Bern, Neugestaltung und Sanierung Eigerplatz,
// Eigerplatz-Brunnen 01/03/04/06 on Commons, local 2023 swissSURFACE3D.
// The fountain survey is 4.7 m south of the nominal map pin.
void Eigerpark(UMaterialInterface* Ballast,UMaterialInterface* Master)
{
    if(!Host)return;
    const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    const V Centre(-158675,50550,0),AxisEnd=Centre+V::ForwardVector;
    Frame(Centre,AxisEnd);
    struct FSeat{int X,Y,Z,Yaw;};
    constexpr FSeat Seats[]={{290,295,2496,112},{166,582,2493,112},{45,865,2492,112},
        {-850,875,2493,-103},{-802,1090,2491,-103},{-1010,228,2506,-103},
        {-1086,-56,2513,-103},{-1156,-338,2509,-103},{-532,-996,2519,8}};
    for(const auto& Seat:Seats){
        const V P=Centre+V(Seat.X,Seat.Y,Seat.Z);
        Frame(P,P+FRotator(0,Seat.Yaw,0).Vector()*100.);
        Block(0,0,-22,90,23,22);
        Block(0,-23,17,90,3,18);
        if(!Draw)continue;
        for(double X:{-74.,74.}){
            Rod(PowderSteel,V(X,16,-59),V(X,16,-4),2.4,6);
            Rod(PowderSteel,V(X,-15,-59),V(X,-15,-4),2.4,6);
            Box(Graphite,X-3,X+3,-20,20,-8,-4);
            Rod(PowderSteel,V(X,-16,-6),V(X,-27,37),2.6,6);
        }
        for(int J=0;J<7;++J){
            const double U=J*6.-20.,Y=-19.-J*1.1;
            Box(PowderSteel,-92,92,U,U+5,-4,0);
            Box(Graphite,-92,92,Y-2,Y+1,5.+J*5.,9.+J*5.);
        }
    }
    Frame(Centre,AxisEnd);
    Rod(Slate,V(0,0,2417),V(0,0,2485),166.,32);
    for(const V& P:{V(-1235,-920,2484),V(-487,1470,2444)})
        Block(P.X,P.Y,P.Z+165,9,9,173);
    if(!Draw)return;

    // Clipped triangles preserve the original 2/6 metre terrain diagonals.
    // Only the visual surface is lifted. No independent walk plane or cook.
    if(SLRegion::Usable(Ballast)){
        constexpr double Nodes[][3]={
            {-1367,-908,2491.7},{-1112,-1163,2490},{-1440,-1210,2485.9},{-1330,-750,2483.3},{-925,-750,2463.8},
            {-925,-1136,2479.8},{-587,-1088,2477.3},{-325,-750,2465.8},{-325,-1050,2476.8},{-62,-1013,2469.3},
            {275,-750,2460.8},{275,-964,2465.4},{462,-937,2463.2},{735,-750,2461.5},{792,-890,2463.2},
            {-1286,-569,2469.2},{-1186,-150,2461.5},{-1125,-150,2458.8},{-1242,-384,2465.2},{-925,-150,2459.8},
            {-1268,-493,2468.3},{-725,-550,2462.8},{-725,-150,2458.8},{-525,-150,2455.8},{-325,-150,2455.8},
            {-125,-550,2459.8},{-125,-150,2464.8},{75,-150,2470.8},{275,-150,2454.8},{475,-550,2456.8},
            {699,-662,2459.6},{475,-150,2455.8},{491,-150,2455.5},{574,-353,2454.8},{602,-423,2456.8},
            {-1042,450,2455.5},{-925,450,2453.8},{-1079,296,2463.7},{-1158,-34,2471.4},{-1174,-101,2463.9},
            {-725,50,2454.8},{-325,450,2452.8},{-125,50,2482.8},{247,450,2448.9},{255,430,2450.4},
            {275,382,2449.4},{429,4,2457.1},{475,-110,2456.1},{-1019,544,2452.3},{-925,937,2447.3},
            {-903,1028,2446},{-898,1050,2445.8},{-325,1050,2445.8},{228,497,2448.5},{3,1050,2445.8},
            {-787,1512,2443.4},{-754,1650,2444.5},{-325,1650,2448.8},{-183,1508,2448},{-241,1650,2447.1},
            {-742,1700,2444.2},{-341,1666,2448.5},{-325,1665,2448.3},{-244,1658,2446.9}};
        constexpr uint8 Tri[]={
            0,1,2,1,0,3,1,3,4,1,4,5,5,4,6,6,4,7,6,7,8,8,7,9,9,7,10,9,10,11,
            11,10,12,12,10,13,12,13,14,4,3,15,16,17,18,17,19,20,17,20,18,19,4,15,19,15,20,4,19,21,
            7,4,21,19,22,21,22,23,21,23,24,21,24,7,21,7,24,25,10,7,25,24,26,25,26,27,25,27,28,25,
            28,10,25,10,28,29,13,10,29,13,29,30,28,31,29,31,32,33,31,33,29,34,29,33,30,29,34,35,36,37,
            36,19,38,36,38,37,19,17,39,19,39,38,17,16,39,19,36,40,22,19,40,36,41,40,41,24,40,24,23,40,
            23,22,40,24,41,42,26,24,42,41,43,44,41,44,42,45,28,42,45,42,44,28,27,42,27,26,42,28,45,46,
            31,28,46,31,46,47,32,31,47,48,36,35,36,48,49,36,49,50,36,50,41,41,50,51,41,51,52,41,52,53,
            41,53,43,53,52,54,55,52,51,52,55,56,52,56,57,52,57,58,52,58,54,58,57,59,60,61,57,60,57,56,
            57,61,62,57,62,63,57,63,59};
        FBuilder Gravel;Gravel.Host=Host;Gravel.Frame(Centre,AxisEnd);
        auto Vertex=[&](int J){const auto& Q=Nodes[Tri[J]];return V(Q[0],Q[1],Q[2]);};
        for(int K=0;K<int(UE_ARRAY_COUNT(Tri));K+=3){
            const V A=Vertex(K),B=Vertex(K+1),C=Vertex(K+2);
            Gravel.Face(Chalk,A,B,C,FMath::Lerp(C,A,.01),V::UpVector);
        }
        Gravel.Commit(Ballast,nullptr,13600.f);
    }

    // Green-tinted precast bowl with a small reveal above the water.
    FBuilder Bowl;Bowl.Host=Host;Bowl.Frame(Centre,AxisEnd);
    auto Rim=[](double Angle,double R,double Z){return V(FMath::Cos(Angle)*R,FMath::Sin(Angle)*R,Z);};
    LocalFloor=Ridge;
    for(int J=0;J<48;++J){
        const double A=PI*J/24.,B=PI*(J+1)/24.;
        const V N=Rim((A+B)*.5,1.,0);
        Bowl.Face(Chalk,Rim(A,169,2436),Rim(B,169,2436),Rim(B,180,2493),Rim(A,180,2493),N);
        Bowl.Face(Chalk,Rim(A,180,2493),Rim(B,180,2493),Rim(B,155,2493),Rim(A,155,2493),V::UpVector);
        Face(GraniteBase,Rim(A,155,2493),Rim(B,155,2493),Rim(B,155,2484),Rim(A,155,2484),-N);
        Face(Ridge,Rim(A,156,2487),Rim(B,156,2487),Rim(B,2,2487),Rim(A,2,2487),V::UpVector);
    }
    UMaterialInstanceDynamic* Tint=Master?UMaterialInstanceDynamic::Create(Master,Host):nullptr;
    if(Tint){
        const FLinearColor Limewash(.49f,.55f,.221f);
        Tint->SetVectorParameterValue(TEXT("DiffuseColor"),Limewash);
        Tint->SetVectorParameterValue(TEXT("Color"),Limewash);
        Tint->SetScalarParameterValue(TEXT("Roughness"),.68f);
    }
    Bowl.Commit(Tint?static_cast<UMaterialInterface*>(Tint):Ballast,nullptr,13900.f);
    Rod(Brass,V(0,0,2484),V(0,0,2496),5.,16);
    Rod(Bronze,V(0,0,2496),V(0,0,2499),7.,16);
    for(int J=0;J<5;++J){
        const double A=(J*.4+.17)*PI;
        Rod(Brass,Rim(A,168,2492),Rim(A,168,2496),4.6,14);
        Rod(Brass,Rim(A,168,2495),Rim(A,165,2501),2.8,14);
        auto Jet=[&](double T){return Rim(A,165.-65.*T,2501.-14.*T+46.*T*(1.-T));};
        for(int K=0;K<9;++K)Rod(Glass,Jet(K/9.),Jet((K+1)/9.),.53,4);
        for(int K=0;K<12;++K){
            const V P=Jet(1.)+V(0,0,.72);
            Face(ClearPane,P+Rim(K*PI/6.,8,0),P+Rim((K+1)*PI/6.,8,0),
                 P+Rim((K+1)*PI/6.,9,0),P+Rim(K*PI/6.,9,0),V::UpVector);
        }
    }
    // Two mature western trees come from crowns.bin. The young eastern line
    // is below the canopy extraction threshold. Keep both diagonal entries.
    const V North[]={{-1280,-1253,2485},{-900,-1198,2481},{-540,-1150,2478},
                     {-150,-1091,2472},{255,-1034,2465},{451,-1010,2463}};
    const V East[]={{904,-770,2460},{648,-140,2452},{411,438,2446},{168,1030,2444},{14,1408,2444}};
    const V West[]={{-1270,-255,2464},{-1160,240,2466},{-1051,720,2448},{-950,1210,2443},{-861,1619,2441}};
    FRandomStream Rng(731707);
    const V Up=V::UpVector;
    auto Bed=[&](const V* Line,int CountBeds){
        for(int I=1;I<CountBeds;++I){
            const V A=Line[I-1],B=Line[I],D=(B-A).GetSafeNormal2D(),W(-D.Y,D.X,0);
            Rod(Oak,A+Up*49.,B+Up*49.,2.3,6);
            for(int K=0;K<3;++K){
                const V P=FMath::Lerp(A,B,K/3.);
                Rod(Oak,P-Up*19.,P+Up*52.,2.5,5);
            }
            for(int K=0;K<16;++K){
                const V Base=FMath::Lerp(A,B,(K+.45)/16.)+W*Rng.FRandRange(-29.f,29.f)-Up*13.;
                const double Height=Rng.FRandRange(59.f,101.f);
                for(int J=0;J<4;++J){
                    const double T=J*PI*.5+K*2.4;
                    const V Radial=D*FMath::Cos(T)+W*FMath::Sin(T);
                    const V Side=V::CrossProduct(Up,Radial)*Rng.FRandRange(10.f,18.f);
                    const V Tip=Base+Up*(Height-J*7.)+Radial*Rng.FRandRange(21.f,38.f);
                    const V Bend=FMath::Lerp(Base,Tip,.69)-Radial*9.;
                    const V Rib=FMath::Lerp(Bend,Tip,.17)+Radial*4.;
                    Face((K+J)%3?Myrtle:Thyme,Base,Bend+Side,Tip,Rib,Radial);
                    Face((K+J)%5?Myrtle:Thyme,Base,Rib,Tip,Bend-Side,Radial);
                }
            }
            QuartierProp(I%2?TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_02.ground_05_02"):
                         TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"),
                         A-Up*4.,64.+I*4.,I*93.,110.);
        }
        Rod(Oak,Line[CountBeds-1]-Up*9.,Line[CountBeds-1]+Up*52.,2.5,6);
    };
    Bed(North,6);Bed(East,5);Bed(West,5);
    auto Sapling=[&](V P,double Yaw){
        QuartierProp(TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Sapling_02.SM_NorwayMaple_Sapling_02"),
                     P-Up*5.,436.,Yaw,302.);
        for(int I=0;I<3;++I){
            const V Pin=P+Rim(I*PI*2./3.,48,0);
            Rod(Oak,Pin-Up*10.,Pin+Up*136.,2.4,6);
            Rod(WornWood,Pin+Up*132.,P+Up*122.,1.8,5);
        }
    };
    for(int I=0;I<4;++I)Sapling(East[I],67.*I);
    Sapling(North[5],188.);
    for(const V& P:{V(-1235,-920,2484),V(-487,1470,2444)}){
        Rod(PowderSteel,P-Up*12.,P+Up*480.,7.,10);
        Rod(Lead,P+Up*475.,P+Up*489.,28.,16);
        Rod(Linen,P+Up*475.,P+Up*471.,25.,16);
    }
    Glow(V(-487,1470,2890),812.f,692.f,3100.f,3850.f);

    // Belpstrasse 48. South return of the post building faces Philosophenweg.
    Frame(V(-160531,47945,0),V(-157368,48623,0));
    Box(GraniteBase,2,3233,.5,12,2443,2532);
    Box(Concrete,2,3233,.2,6,2532,4388);
    Box(Lead,-2,3237,0,28,4366,4393);
    for(int I=0;I<8;++I){
        const double X=210.+402.*I;
        Box(DeepGlass,X-177,X+177,6,9,2532,2789);
        Box(ShopPane,X-177,X+177,10,12,2532,2789);
        Box(GraniteBase,X-184,X+184,8,24,2519,2535);
        Box(Lead,X-4,X+4,8,19,2535,2789);
        Box(PowderSteel,X-178,X+178,8,19,2728,2735);
        Box(Concrete,X-196,X-178,4,23,2475,2820);
        if(I==1 || I==5)Patina(TEXT("WaterStain_01"),V(X,12,2489),67,61,1,.28);
    }
    Box(Graphite,8,3224,6,31,2790,2837);
    Box(RailBlue,2480,2984,31,34,2794,2834);
    Letter(TEXT("Bern 14   Mattenhof"),V(2732,35,2814),24,FColor::White);
    for(int I=0;I<16;++I){
        const double X=110.+201.*I;
        Box(Chalk,X-94,X-83,6,21,2842,4366);
        for(int J=0;J<4;++J){
            const double Z=2924.+J*373.;
            Box((I+2*J)%5?Glass:DeepGlass,X-82,X+82,6,10,Z,Z+224);
            Box(Lead,X-3,X+3,8,17,Z,Z+224);
            Box(Lead,X-82,X+82,9,17,Z+169,Z+175);
            Box(Zinc,X-85,X+85,6,25,Z-7,Z);
            if((I+5*J)%7==2)Box(Lamella,X-81,X+81,11,16,Z+105,Z+222);
        }
    }
}
