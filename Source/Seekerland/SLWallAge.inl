    // Survey-local receivers in cm, full decal spans. Material families are
    // chosen per surface. Paper is posted at street level, clear of the signs.
    void WallAge(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        // BollwerkSteg, stair-side concrete returns. Follow the rising treads.
        Frame(V(-86300,-38600,0),V(-84200,-37880,0));
        Patina(TEXT("WaterStain_02"),V(2532,115,4682),128,160,1,.29f);
        Patina(TEXT("PosterTorn_03"),V(2630,115,4106),75,98,3,.62f);
        Patina(TEXT("PosterTorn_01"),V(2866,115,4227),75,98,3,.66f);
        Patina(TEXT("WaterStain_01"),V(2992,115,4453),112,140,1,.32f);

        // Main post office. The continuous belt starts at 5784, and the
        // attic lights are recessed about half a bay either side of these axes.
        Frame(V(-83706,-45790,0),V(-84008,-40774,0));
        Patina(TEXT("WaterStain_03"),V(914,11,5677),160,200,1,.24f);
        Patina(TEXT("WaterStain_01"),V(3655,11,5681),152,190,1,.30f);
        Frame(V(-84266,-37275,0),V(-84407,-35117,0));
        Patina(TEXT("FlyerTearTabs_01"),V(347,19,4026),30,38,3,.64f);
        Patina(TEXT("WaterStain_02"),V(1235,10,4958),88,110,1,.26f);

        // Burgerspital, east elevation. Lower wall and upper render project
        // by different amounts. The applied pilasters are outside these bays.
        Frame(V(-90963,-12539,4090),V(-92784,-20000,4090));
        Patina(TEXT("WaterStain_02"),V(2048,25,495),104,130,1,.25f);
        Patina(TEXT("WaterStain_01"),V(5120,24,953),144,180,1,.22f);
        Patina(TEXT("WaterStain_03"),V(5625,24,1401),136,170,1,.27f);

        // Bern HB. Use only the solid 52 cm mullion between the vestibules.
        Frame(V(-92110,-21346,4090),V(-86451,-22739,4090));
        Patina(TEXT("FlyerTearTabs_01"),V(Span*.5,55,146),30,38,3,.61f);

        // Welle. Reverse both axes so projection hits the north masonry on
        // the BACK of each lift. Their glazed fronts face the other way.
        Frame(V(-115764,-21138,4748),V(-116728,-20870,4748));
        Patina(TEXT("PosterTorn_01"),V(-9,-3648,152),66,86,3,.53f);
        Patina(TEXT("WaterStain_03"),V(-127,957,555),120,150,1,.35f);
        Patina(TEXT("FlyerTearTabs_01"),V(-71,-593,140),30,38,3,.69f);
        Patina(TEXT("WaterStain_02"),V(-33,-2038,421),104,130,1,.29f);
        Frame(V(-115764,-21138,4748),V(-114800,-21406,4748));
        Patina(TEXT("WaterStain_01"),V(-86,-5320,715),152,190,1,.32f);
        Patina(TEXT("PosterTorn_03"),V(-49,-5320,553),75,98,3,.57f);

        // Match the actual sloping Schanzenbrücke deck. The short projection
        // stops before the traffic below and keeps wheel lanes clear of the kerb.
        auto BridgeMark=[&](const TCHAR* Name,double X,double Y,double Width,double Height,bool Walk){
            const double Slope=629./11700.;
            const double Z=546.-(Y+6500.)*Slope+(Walk?2.:.45);
            const V Normal=Axis(V(0,Slope,1).GetSafeNormal());
            const V AlongRoad=Axis(V(0,1,-Slope).GetSafeNormal());
            SLRegion::ApplyPatina(Host,Name,At(V(X,Y,Z)),
                FRotationMatrix::MakeFromXZ(-Normal,AlongRoad).Rotator(),Width,Height,1.6,1,.39f);
        };
        BridgeMark(TEXT("ConcreteCrack_01"),2152,-3420,83,56,true);
        BridgeMark(TEXT("ConcreteCrack_02"),3349,1280,101,49,true);
        BridgeMark(TEXT("SeamRepair_01"),2376,-1340,212,51,false);
        BridgeMark(TEXT("TyreTreadPair_02"),3017,2150,349,161,false);

        // Dampfzentrale. Flanking strips between the pipes and outermost
        // windows. Brick bursts belong exclusively to the rendered plinth.
        Frame(V(-58290,67334,0),V(-56581,67609,0));
        Patina(TEXT("WaterStain_01"),V(137,11,1095),112,140,1,.38f);
        Patina(TEXT("WaterStain_03"),V(1601,11,1151),104,130,1,.27f);
        // Match the base material selection in Dampfzentrale(). The editor
        // has a cast-stone fallback and should not reveal bricks through it.
        const bool RenderedBase=FPlatformProperties::RequiresCookedData() &&
            SLRegion::Usable(FindObject<UMaterialInterface>(nullptr,TEXT("/Game/RestaurantScene/Materials/MI_PlasterWall.MI_PlasterWall")));
        if(RenderedBase)Patina(TEXT("PlasterPeelBrickM_02"),V(1440,11,345),105,60,2,.48f);
        Frame(V(-56581,67609,0),V(-56064,64408,0));
        if(RenderedBase)Patina(TEXT("PlasterPeelBrickM_01"),V(515,11,338),140,80,2,.39f);
        Patina(TEXT("WaterStain_02"),V(1334,11,444),56,70,1,.35f);

        // Schulwarte, side fields of the entrance render, clear of flag fixings.
        Frame(V(-23212,27169,0),V(-23434,25972,0));
        Patina(TEXT("PlasterPeelBrickM_01"),V(127,9,3315),140,80,2,.28f);
        Patina(TEXT("WaterStain_02"),V(1114,9,4230),112,140,1,.31f);

        // Nydegg. Below the exposed returns of the tower's sandstone bands.
        Frame(V(42902,-26044,0),V(43071,-25773,0));
        Patina(TEXT("WaterStain_03"),V(-233,3.8,2753),92,115,1,.25f);
        Frame(V(42994,-26478,0),V(42733,-26315,0));
        Patina(TEXT("WaterStain_01"),V(-201,3.8,3647),120,150,1,.27f);
    }
