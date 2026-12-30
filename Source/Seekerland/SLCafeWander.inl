// Monbijoustrasse 114, Wander. The six staggered bays follow the survey;
// the May 2024 street view and Blumenkaffee-Wanderer photographs inform
// the shop, striped shade and folding tables. The interior fit-out is original.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>=-117428. && Site.X<=-117109. && Site.Y>=108360. &&
               Site.Y<=110708. && FMath::Abs(N.X)>.96)continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-126000 && Y==100800){
                // Cut the two shop lights only. Keep the perpendicular return,
                // both piers, the lintels and every upper survey triangle.
                auto CafePoint=[&](FVector Q,bool Second){
                    const double E=Q.X+X+(Second?117189.:117139.);
                    const double D=Q.Y+Y-(Second?110149.:110705.);
                    const double Tx=Second?.0616111253:.0489430896;
                    const double Ty=Second?-.9981002301:-.9988015689;
                    return FVector(E*Tx+D*Ty,D*Tx-E*Ty,Q.Z);
                };
                int CafePlanes[2]={};
                TArray<int32> CafeKept;
                CafeKept.Reserve(Indices.Num()+96);
                for(int32 K=0;K<Indices.Num();K+=3){
                    const int32* Tri=Indices.GetData()+K;
                    auto OnPlane=[&](bool Second){
                        for(int J=0;J<3;++J){
                            const FVector Q=CafePoint(P[Tri[J]],Second);
                            if(FMath::Abs(Q.Y)>.5 || Q.X<-.5 || Q.X>(Second?325.:552.))return false;
                        }
                        return true;
                    };
                    const bool Second=OnPlane(true);
                    if(!Second && !OnPlane(false)){CafeKept.Append(Tri,3);continue;}
                    ++CafePlanes[Second?1:0];
                    WellFragments(Tri,CafeKept,[&](FVector P0,int Edge){
                        const FVector Q=CafePoint(P0,Second);
                        return Edge==0?Q.X-(Second?28.:38.):Edge==1?(Second?295.:514.)-Q.X:
                               Edge==2?Q.Z-(Second?3140.:3107.):3340.-Q.Z;
                    });
                }
                if(CafePlanes[0]==2 && CafePlanes[1]==2)Indices=MoveTemp(CafeKept);
            }
#else
    void CafeWander()
    {
        if(!Host)return;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Left[]={{-117139,110705,0},{-117189,110149,0},{-117248,109820,0},
                        {-117303,109492,0},{-117363,109163,0},{-117425,108837,0}};
        const V Right[]={{-117112,110154,0},{-117169,109825,0},{-117227,109497,0},
                         {-117283,109169,0},{-117341,108843,0},{-117390,108362,0}};
        Frame(Left[0],Right[0]);
        // A continuous open floor sits above the hill. The two shop windows
        // face different directions, so each collision plane uses its own frame.
        Box(Stone,16,548,-566,0,3020,3107);
        Box(Stone,548,860,-566,-73,3010,3107);
        Box(Stone,273,475,0,58,3036,3107);
        Box(Stone,273,475,58,98,3036,3091);
        Box(Stone,273,475,98,138,3036,3075);
        Block(430,-315,3346,414,248,5);
        Block(286,-34,3346,268,36,5);
        Block(23,-282,3229,7,284,127);
        Block(850,-320,3229,10,248,127);
        Block(438,-560,3229,421,8,127);
        Block(159,1,3223,121,4,117);
        Block(491,1,3223,23,4,117);
        Block(571,-420,3156,200,39,49);
        Block(117,-240,3145,52,44,38);
        Block(148,37,3086,108,22,17);
        Block(729,-18,3062,110,22,19);
        Block(738,-143,3127,83,19,20);
        Block(103,145,3104,32,32,36);
        Block(196,211,3101,32,32,36);
        Frame(Left[1],Right[1]);
        Block(161,1,3240,134,4,100);
        Frame(Left[2],Right[2]);
        for(int I=0;I<3;++I)
            Box(Stone,30,210,42.*I,42.*I+42.,2990,3081.-I*16.);
        if(!Draw)return;

        // Keep the dirt masks from the installed plaster and tint this facade only.
        auto* Base=LoadObject<UMaterialInterface>(nullptr,
            TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall"),nullptr,LOAD_NoWarn|LOAD_Quiet);
        auto* Blush=CoatingReady(Base)?UMaterialInstanceDynamic::Create(Base,Host):nullptr;
        if(Blush)Blush->SetVectorParameterValue(TEXT("BaseColorMultiply"),FLinearColor(.96f,.52f,.36f));
        FBuilder Skin;Skin.Host=Host;
        for(int I=0;I<6;++I){
            Frame(Left[I],Right[I]);
            const double X=Span*.5;
            if(Blush){
                Skin.Frame(Left[I],Right[I]);
                Skin.PlasterSkin(WornPlaster,0,Span,5,3370,4245,3370);
            }else PlasterSkin(WornPlaster,0,Span,5,3370,4245,3370);
            Box(Terracotta,Span-23,Span,4,18,3371,4232);
            if(I>0){
                Frame(Right[I-1],Left[I]);
                Box(Terracotta,0,Span,0,4,3370,4243);
                Box(Chalk,0,Span,0,5,2940,3370);
                Frame(Left[I],Right[I]);
            }
            Box(Concrete,-4,Span+6,-16,98,4226,4245);
            Box(Lead,-5,Span+6,94,101,4231,4254);
            Box(Graphite,-3,Span+4,0,63,3350,3367);
            Box(Zinc,-3,Span+4,61,67,3362,3373);
            for(int J=0;J<3;++J){
                const bool Balcony=I==0 || I==2;
                const double Z=3408.+J*278.,W=I==0?187.:I==5?142.:112.;
                const double Bottom=Balcony?Z:Z+37.;
                Box(Recess,X-W-9,X+W+9,5,11,Bottom-7,Z+218);
                Box((I+J)%4?DeepGlass:Glass,X-W,X+W,11,13,Bottom,Z+211);
                for(int K=0;K<=3;++K){
                    const double Bar=X-W+K*W*2./3.;
                    Box(Oak,Bar-4,Bar+4,11,21,Bottom,Z+213);
                }
                Box(Oak,X-W,X+W,12,20,Z+157,Z+163);
                Box(Zinc,X-W-10,X+W+10,4,30,Bottom-8,Bottom);
                if(J==2 && (I==1 || I==3 || I==5)){
                    const int N=I==1?11:17;
                    for(int K=0;K<N;++K)Box(Alloy,X-W-3,X+W+3,22,25,Z+202-10*K,Z+211-10*K);
                }
                if(Balcony){
                    const double R=I==0?218.:125.,D=I==0?137.:91.;
                    Box(Concrete,X-R,X+R,4,D+7,Z-22,Z);
                    Box(Chalk,X-R,X+R,D-2,D+4,Z+5,Z+79);
                    for(double S:{-1.,1.}){
                        const double U=X+S*R;
                        Box(Chalk,U-3,U+3,6,D,Z,Z+79);
                        Rod(Lead,V(U,D,Z),V(U,D,Z+93),2.6);
                    }
                    for(int K=-7;K<=7;++K)Box(Alloy,X+K*R/8.-1.,X+K*R/8.+1.,D+4,D+6,Z+5,Z+79);
                    Rod(Alloy,V(X-R,D,Z+93),V(X+R,D,Z+93),2.6);
                    if(!I)Herbs(X-77,D+4,Z+77,55,644+J);
                }
            }
            if(!I || I==2)Patina(TEXT("WaterStain_03"),V(36,5,3604),49,287,2,.28);
            if(I>=2){
                Box(PaintedPlaster,1,Span-1,.3,6,2930,3350);
                if(I==2){
                    Box(DeepGlass,36,202,7,12,3081,3317);
                    for(double U:{40.,151.,198.})Box(Alloy,U-4,U+4,10,16,3081,3318);
                    Box(Chalk,206,Span-8,6,16,3070,3318);
                    Box(RedMetal,219,275,16,39,3110,3155);
                    Box(Bronze,225,270,39,40,3142,3147);
                    Box(RailBlue,214,306,16,18,3178,3298);
                    Patina(TEXT("PosterTorn_03"),V(260,18,3237),85,111,3,.53);
                    Letter(TEXT("114"),V(101,20,3303),18,FColor::White);
                }else{
                    Box(DeepGlass,15,Span-15,6,9,3047,3314);
                    for(int J=0;J<3;++J)Box(Alloy,X+(J-1)*(X-17)-4,X+(J-1)*(X-17)+4,9,17,3046,3314);
                    Box(Lead,15,Span-15,9,16,3245,3251);
                    Box(PolishedSill,9,Span-9,6,26,3038,3047);
                }
            }
        }
        if(Blush){
            Skin.Parts[Chalk]=MoveTemp(Skin.Parts[WornPlaster]);
            Skin.Commit(Blush,nullptr,17400.f);
        }

        // Full-height panes look into the actual room. No opaque display cards.
        for(int I=0;I<2;++I){
            Frame(Left[I],Right[I]);
            const double L=I?28.:38.,R=I?295.:514.,Z=I?3140.:3107.;
            Box(Chalk,0,L,.5,8,3015,3350);Box(Chalk,R,Span,.5,8,3015,3350);
            Box(Chalk,L,R,.5,8,3340,3350);
            if(I){
                Box(HonedLimestone,L,R,.5,9,3020,Z);
                Box(ShopPane,L,R,-1,1,Z,3340);
            }else{
                Box(ShopPane,L,280,-1,1,Z,3340);
                Box(ShopPane,468,R,-1,1,Z,3340);
                Box(ShopPane,280,468,-1,1,3319,3340);
                Box(Lead,280,468,1,8,3313,3319);
                for(double U:{280.,468.})Box(Alloy,U-5,U+5,-8,11,Z,3340);
            }
            for(double U:{L,R})Box(Chalk,U-5,U+5,-6,9,Z,3340);
            Box(Lead,L,I?R:280.,1,9,3314,3319);
            Box(Chalk,L,R,1,10,3336,3345);
        }
        Frame(Left[0],Right[0]);
        for(int I=0;I<20;++I){
            const double X=11.+I*26.5;
            const V A(X,16,3345),B(X,218,3304),U(26.5,0,0);
            Face(I%2?Linen:Canvas,A,A+U,B+U,B,V::UpVector);
            Face(I%2?Linen:Canvas,A,B,B+U,A+U,-V::UpVector);
            Box(I%2?Linen:Canvas,X,X+26.5,217,220,3289,3304);
        }
        for(double X:{18.,534.})Rod(Zinc,V(X,8,3239),V(X,218,3302),2.3);
        Box(Pine,18,264,11,14,3283,3310);
        Letter(TEXT("BLUMENKAFFEE  WANDERER"),V(141,15,3296),13,FColor::White);
        Box(Chalk,502,536,86,90,3053,3160);
        for(int I=0;I<4;++I)Letter(*FString::Chr(TEXT("OPEN")[I]),V(519,91,3143-I*23),20,FColor(33,63,47));
        for(double X:{506.,532.})Rod(Oak,V(X,88,3149),V(X,44,3048),2.);

        auto Crate=[&](V Q,int K){
            const double H=K%2?33.:46.;
            Box(Oak,Q.X-31,Q.X+31,Q.Y-23,Q.Y+23,Q.Z,Q.Z+H);
            for(int J=0;J<3;++J)
                Box(WalnutSeat,Q.X-32,Q.X+32,Q.Y+23,Q.Y+25,Q.Z+J*H/3.,Q.Z+(J+1)*H/3.-2.);
            QuartierProp(K%2?TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_02_04.flower_02_04"):
                     TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_04.flower_01_04"),
                     Q+V(0,0,H-3),69.+K*2.,67.*K,68.);
        };
        Crate(V(68,36,3066),1);Crate(V(144,40,3063),2);Crate(V(226,38,3061),3);
        Crate(V(647,-17,3045),4);Crate(V(733,-23,3039),5);Crate(V(810,-19,3035),6);
        Crate(V(686,-140,3108),7);Crate(V(790,-146,3108),8);

        // Green folding furniture, individually placed on the sloping forecourt.
        for(const V& P:{V(103,145,3068),V(196,211,3065)}){
            Rod(Pine,P+V(0,0,70),P+V(0,0,74),32.,20);
            for(double S:{-1.,1.})Rod(Graphite,P+V(-22*S,0,-5),P+V(22*S,0,71),1.5);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),P+V(9,5,74),11.,17.,15.);
        }
        for(const V& P:{V(45,130,3071),V(159,110,3066),V(97,211,3069),V(242,174,3063),V(214,267,3064)}){
            const bool First=P.X<166.;
            const V D=(V(First?103.:196.,First?145.:211.,P.Z)-P).GetSafeNormal2D(),Side(-D.Y,D.X,0),Up=V::UpVector;
            for(double S:{-1.,1.}){
                const V BasePt=P+Side*S*18.;
                Rod(Pine,BasePt-D*19.-Up*4.,BasePt+D*17.+Up*45.,1.7);
                Rod(Pine,BasePt+D*19.-Up*4.,BasePt-D*21.+Up*80.,1.7);
            }
            for(int I=-2;I<=2;++I){
                const V Q=P+D*I*7.+Up*45.;
                Face(Pine,Q-Side*20.-D*3.,Q+Side*20.-D*3.,Q+Side*20.+D*3.,Q-Side*20.+D*3.,Up);
            }
            for(double Z:{64.,73.})Rod(Pine,P-D*18.-Side*20.+Up*Z,P-D*18.+Side*20.+Up*Z,3.);
        }

        // Mint rear wall, timber floor, white open shelves and a counter.
        Box(WalnutSeat,28,548,-551,0,3107,3108);
        Box(WalnutSeat,548,840,-551,-78,3107,3108);
        Box(Pine,22,842,-556,-550,3107,3347);
        Box(AgedLime,22,30,-553,0,3107,3347);
        Box(AgedLime,838,846,-553,-73,3107,3347);
        Box(Chalk,22,840,-554,-72,3340,3351);
        Box(Chalk,22,552,-72,0,3340,3351);
        Box(AgedLime,372,770,-458,-382,3108,3199);
        Box(WalnutSeat,371,771,-459,-381,3199,3205);
        Box(Chalk,72,162,-280,-201,3108,3183);
        Box(Chalk,396,596,-546,-542,3227,3328);
        Box(Graphite,401,591,-542,-540,3233,3323);
        Letter(TEXT("Kaffee   &   Kuchen"),V(496,-539,3302),16,FColor::White);
        for(int I=0;I<4;++I)Box(Linen,428,517+I%3*17,-540,-539,3282-11*I,3284-11*I);
        Rod(Brass,V(444,-413,3205),V(444,-413,3229),11.,18);
        for(int I=0;I<8;++I){
            const V Tip=V(444,-413,3250+2*I)+V(19.*FMath::Cos(I*2.4),16.*FMath::Sin(I*2.4),0);
            Rod(Myrtle,V(444,-413,3228),Tip,.72,4);
            for(int J=0;J<5;++J){
                const V Petal(5.*FMath::Cos(J*1.257),5.*FMath::Sin(J*1.257),1.8),W(-Petal.Y*.38,Petal.X*.38,0);
                Face(I%2?Canvas:Vermilion,Tip,Tip+Petal*.7+W,Tip+Petal,Tip+Petal*.7-W,V::UpVector);
            }
        }
        for(double X:{100.,243.,741.}){
            for(double Z:{3148.,3190.,3232.,3274.})Box(Chalk,X-62,X+62,-550,-518,Z,Z+4);
            for(double S:{-1.,1.})Box(Chalk,X+S*60-2,X+S*60+2,-550,-518,3108,3278);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(X,-534,3236),34.,X,27.);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(117,-245,3183),4.,-12.,44.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(581,-418,3205),11.,32.,14.);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CeilingLamp.SM_CeilingLamp"),V(411,-218,3286),54.,0.,51.);
        Glow(V(411,-218,3290),810.f,421.f,3520.f,4100.f);
    }
#endif
