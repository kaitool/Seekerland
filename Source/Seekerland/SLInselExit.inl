// Freiburgstrasse campus edge. The entrance is a gameplay interpretation for
// this map boundary, not the Anna-Seiler-Haus reception or a clinical plan.
#if defined(SL_QUARTIER_TRIM)
    if(FMath::Abs(Site.X+191879.)<1. && FMath::Abs(Site.Y+12455.5)<1. && Foot==4121.)continue;
#elif defined(SL_QUARTIER_PORTAL)
    // Mesh ownership follows the building, even where the frontage crosses y=-12600.
    if(S==2 && X==-201600 && (Y==-25200 || Y==-12600)){
        const FVector Axis=FVector(818,-369,0).GetSafeNormal();
        const FVector Normal(-Axis.Y,Axis.X,0);
        auto DoorSpace=[&](FVector Vertex){
            const FVector D=Vertex+FVector(X+192288,Y+12271,0);
            return FVector(D|Axis,D|Normal,D.Z);
        };
        TArray<int32> Clean;Clean.Reserve(Indices.Num()+24);
        int Removed=0;
        for(int32 I=0;I+2<Indices.Num();I+=3){
            const int32* Tri=Indices.GetData()+I;
            bool Match=true;
            for(int K=0;K<3;++K){
                const FVector Test=DoorSpace(P[Tri[K]]);
                if(FMath::Abs(Test.Y)>.5 || Test.X<-.5 || Test.X>898. || Test.Z<4120. || Test.Z>5440.)Match=false;
            }
            if(!Match){Clean.Append(Tri,3);continue;}
            ++Removed;
            WellFragments(Tri,Clean,[&](const FVector& Point,int Edge){
                const FVector Local=DoorSpace(Point);
                return Edge==0?Local.X-74.:Edge==1?824.-Local.X:Edge==2?Local.Z-4394.:4678.-Local.Z;
            });
        }
        if(Removed==2)Indices=MoveTemp(Clean);
    }
#else
    void InselExit(){
        Frame(V(-192288,-12271,0),V(-191470,-12640,0));
        const V Up=V::UpVector;
        auto Wall=[&](int M,double A,double B,double C,double D,double H,double T){
            Block((A+B)*.5,(C+D)*.5,(H+T)*.5,(B-A)*.5,(D-C)*.5,(T-H)*.5);
            if(FApp::CanEverRender())Box(M,A,B,C,D,H,T);
        };
        auto Floor=[&](double A,double Z,double B,double Top,double Left,double Right){
            const V P(Left,A,Z),Q(Right,A,Z),R(Right,B,Top),T(Left,B,Top);
            Face(Slate,P,Q,R,T,Up);
            if(FApp::CanEverRender())Face(HonedLimestone,P+Up*.32,Q+Up*.32,R+Up*.32,T+Up*.32,Up);
        };
        // Continuous 2.84m clear corridor. The public arcade slopes down to the measured pavement.
        Floor(-604,4465,-300,4446,65,835);
        Floor(-300,4446,0,4420,65,835);
        Floor(0,4420,318,4392,306,594);
        Wall(PaintedPlaster,48,74,-620,10,4380,4690);
        Wall(PaintedPlaster,824,850,-620,10,4380,4690);
        Wall(PaintedPlaster,74,824,-620,-596,4450,4690);
        Wall(Chalk,56,840,-620,24,4678,4698);
        // Outer glass wings are fixed, the central double door is open.
        for(double X:{189.,709.}){
            Block(X,1,4540,115,6,132);
            Wall(WalnutSeat,X-92,X+92,-211,-146,4416,4479);
        }
        Block(771,-446,4474,48,119,58);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        for(double X:{189.,709.}){
            Box(ShopPane,X-115,X+115,-1,1,4418,4674);
            for(double U:{X-113,X-1,X+113})Box(PowderSteel,U-3,U+3,-6,7,4406,4677);
            for(double Z:{4512.,4543.})Box(Chalk,X-110,X+110,1.5,2,Z,Z+2.8);
            for(int I=0;I<9;++I)Box(RailBlue,X-100+24*I,X-90+24*I,2,2.8,4522,4532);
            Box(Lead,X-113,X+113,-4,6,4651,4658);
            Box(ShopPane,X-106,X+106,8,10,4422,4639);
            Box(Lead,X-102,X+102,10,13,4623,4628);
            Box(PowderSteel,X-98,X+98,-202,-146,4479,4484);
            for(int I=0;I<3;++I){
                const double U=X-64+I*64.;
                Box(I==2?Myrtle:RailShade,U-29,U+29,-201,-153,4484,4494);
                Box(I==2?Myrtle:RailShade,U-29,U+29,-154,-146,4490,4544);
            }
        }
        for(double X:{75.,307.,591.,823.})Box(Zinc,X-4,X+4,-4,10,4404,4678);
        Box(Lead,59,837,0,120,4677,4690);
        Box(RailBlue,59,837,119,124,4676,4728);
        Box(Chalk,85,123,125,126,4696,4707);Box(Chalk,99,110,125,126,4683,4721);
        Letter(TEXT("Inselspital     /     Ausgang"),V(454,127,4701),31,FColor::White);
        for(int I=0;I<4;++I){
            const double X=112.+I*210.;
            for(int K=0;K<4;++K){
                const double Z=4764.+K*157.;
                Box(PolishedSill,X-64,X+106,1,13,Z,Z+6);
                Box(FactoryGlass,X-58,X+100,1,4,Z+6,Z+126);
                Box(ClearPane,X-57,X+99,5,6,Z+9,Z+123);
                for(double U:{X-58.,X+21.,X+100.})Box(Alloy,U-2,U+2,4,11,Z+6,Z+126);
                if((I+K)%3==1)Box(Louvres,X-58,X+99,11,13,Z+82,Z+125);
            }
        }
        for(double D:{-516.,-304.,-92.,65.})for(double X:{237.,661.}){
            Box(PowderSteel,X-49,X+49,D-10,D+10,4671,4677);
            Box(LitShade,X-42,X+42,D-7,D+7,4669,4671);
        }
        for(int I=0;I<3;++I){
            Box(RailBlue,120,312,-595,-590,4513+34*I,4542+34*I);
            Letter(I==0?TEXT("Empfang"):I==1?TEXT("Information"):TEXT("Besuch"),V(215,-588,4528+I*34),14,FColor::White);
        }
        for(double X:{320.,580.}){
            const V Start(X,4,4512),End(X,296,4485);
            Rod(Alloy,Start,End,2.4,10);
            for(const V& P:{Start,End})Rod(Alloy,P,P-Up*96,2.5,10);
        }
        for(int K=0;K<6;++K){
            const double X=422.+K*10.;
            Rod(TrafficYellow,V(X,-254,4443.6),V(X,0,4421.5),1.2,6);
            Rod(TrafficYellow,V(X,0,4421.5),V(X,301,4395.),1.2,6);
        }
        Box(Lead,335,563,7,10,4644,4670);
        Box(LitShade,394,504,11,13,4649,4664);
        Box(GreenCedar,399,499,-37,-25,4620,4658);
        Frame(At(V(449,-39,4638)),At(V(448,-39,4638)));
        Letter(TEXT("AUSGANG"),V(0,0,0),17,FColor::White);
        Frame(V(-192288,-12271,0),V(-191470,-12640,0));
        QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Table_Console_Exec_01.SM_Table_Console_Exec_01"),V(760,-454,4456),80,90,130);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(739,-518,4540),48,75,48);
        QuartierProp(TEXT("/Game/dumpsters/Meshes/SM_papers.SM_papers"),V(765,-414,4540),8,72,52);
        Patina(TEXT("WaterStain_02"),V(735,1,5260),136,284,1,.32);
        Glow(V(448,-320,4626),650.f,495.f,3850.f,2350.f);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
