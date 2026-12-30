// Spitalgasse 34. Surveyed frontage, ALDI Suisse's city store street view
// and the oak/marble shop drawings and photos by FGL Architekten, Bern.
// The sales floor beyond the photographed entrance is a playable excerpt.
#if defined(SL_QUARTIER_TRIM)
            if(Site.X>=-75948. && Site.X<=-74708. &&
                FMath::Abs(Site.Y+16144.+(Site.X+75724.)*239./1015.)<1.)continue;
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-88200 && Y==-25200){
                TArray<int32,TInlineAllocator<10>> Bays;
                for(int32 I=0;I+2<Indices.Num();I+=3){
                    bool Here=true;
                    for(int J=0;J<3;++J){
                        const FVector Q=P[Indices[I+J]]+FVector(X,Y,0);
                        if(Q.X< -75947. || Q.X> -74709. ||
                            FMath::Abs(Q.Y+16144.+(Q.X+75724.)*239./1015.)>=1.){Here=false;break;}
                    }
                    if(Here)Bays.Add(I);
                }
                if(Bays.Num()==10){
                    TArray<int32> Kept;
                    for(int32 I=0;I+2<Indices.Num();I+=3){
                        if(!Bays.Contains(I)){Kept.Append(&Indices[I],3);continue;}
                        WellFragments(&Indices[I],Kept,[](FVector Q,int Edge){
                            return Edge==0?Q.Z-4150.:Edge==1?4570.-Q.Z:1.;
                        });
                    }
                    Indices=MoveTemp(Kept);
                }
            }
#else
    void Spital34()
    {
        Frame(V(-75724,-16144,0),V(-74709,-16383,0));
        const V N=V::RightVector,Up=V::UpVector;
        // A shallow rise into the Laube, then a 7 cm shop threshold.
        Box(Slate,-229,1043,-322,-58,4110,4181);
        Box(Slate,-229,1043,-1548,-322,4110,4188);
        for(double X:{-229.,997.})Box(Stone,X,X+46,-320,6,4145,4599);
        for(double X:{53.,677.})Box(Stone,X,X+84,-78,6,4145,4599);
        for(double X:{-65.,407.,879.})Arch(X,6,4420,X==407?270:118,X==407?121:109,84,4599);
        Box(Stone,-212,1026,-320,-78,4544,4582);
        Box(Stone,-220,-180,-463,-290,4170,4550);
        Box(Stone,-220,30,-485,-460,4170,4550);
        Box(Stone,-220,30,-460,-320,4510,4550);
        Box(Stone,-8,10,-1548,-320,4160,4550);
        Box(Stone,1015,1043,-1548,-320,4160,4550);
        Box(Stone,0,1027,-1548,-1520,4160,4550);
        Box(Stone,0,1027,-1520,-320,4508,4550);
        Box(Stone,10,1015,-340,-320,4440,4550);
        for(double L:{10.,599.}){
            const double R=L<100?411.:1015.;
            Block((L+R)*.5,-330,4315,(R-L)*.5,10,130);
        }
        for(double X:{361.,649.})Block(X,-465,4345,33,38,160);
        for(double X:{254.,764.})Block(X,-955,4243,65,182,56);
        Block(502,-1475,4290,374,45,103);
        for(double X:{167.,647.})Block(X,-43,4294,29,47,113);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        for(int J=0;J<(Draw?2:1);++J){
            const double Z=4181.+J*.7;
            Face(J?ConcourseGranite:Slate,V(-229,-58,Z),V(1043,-58,Z),V(1043,56,Z-5),V(-229,56,Z-5),Up);
        }
        Face(Slate,V(-229,56,4130),V(1043,56,4130),V(1043,56,4176),V(-229,56,4176),N);
        Box(Stone,831,985,-603,-507,4187,4270);
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        auto Pane=[&](int M,double L,double R,double Y,double B,double T){
            Face(M,V(L,Y,B),V(R,Y,B),V(R,Y,T),V(L,Y,T),N);
        };
        // Paired three-light windows. Chased stone joints in the broad piers,
        // wrought first-floor guards and a gilded rosette in each scroll.
        Pane(WarmAshlar,-229,1043,2,4599,5797);
        Box(HonedLimestone,-229,1043,0,24,4599,4636);
        Box(PolishedSill,-229,1043,2,28,4636,4642);
        for(double X:{-65.,407.,879.}){
            const double B=X==407?4538:4526;
            Box(CutStone,X-26,X+26,8,24,B,4599);
            for(double S:{-1.,1.}){
                Rod(HonedLimestone,V(X+16*S,28,B+5),V(X+28*S,28,4591),8);
                Rod(HonedLimestone,V(X+28*S,24,4588),V(X+28*S,37,4588),12,16);
            }
        }
        for(double X:{93.,721.}){
            for(int J=0;J<34;++J)Pane(GraniteBase,X-31,X+31,3,4654+33*J,4656+33*J);
            Patina(TEXT("WaterStain_01"),V(X,4,4778),61,244,2,.22);
            Patina(TEXT("WaterStain_03"),V(X,7,4260),74,148,2,.29);
        }
        for(int J=0;J<3;++J)for(double X:{-85.,266.,548.,899.}){
            const double Z=4674.+375*J;
            const bool Blind=(J==1 && X==-85.) || (J==2 && X==548.);
            Box(HonedLimestone,X-101,X+101,2,16,Z-13,Z+254);
            Pane(DeepGlass,X-85,X+85,16.6,Z,Z+230);
            for(int K=0;K<4;++K)Box(Linen,X-87+56*K,X-82+56*K,16,21,Z,Z+230);
            for(double H:{71.,154.})Box(Linen,X-85,X+85,16,22,Z+H,Z+H+5);
            if(Blind)Box(Louvres,X-86,X+86,21,23,Z+49,Z+231);
            for(double S:{-1.,1.})Rod(CutStone,V(X,21,Z+259),V(X+S*94,21,Z+240),7);
            Box(CutStone,X-14,X+14,13,29,Z+228,Z+268);
            Box(PolishedSill,X-114,X+114,3,42,Z-19,Z-2);
            if(J)continue;
            for(double H:{0.,51.})Box(Forged,X-108,X+108,30,34,Z+H,Z+H+3);
            for(double A:{-1.,1.}){
                auto Curl=[&](double T){
                    const double R=28.-20.*T;
                    return V(X+A*(47.+R*FMath::Cos(9.*T)),32,Z+26.+R*FMath::Sin(9.*T));
                };
                for(int K=0;K<14;++K)Rod(Forged,Curl(K/14.),Curl((K+1)/14.),1.55,5);
                Rod(Brass,V(X+A*47,32,Z+26),V(X+A*47,37,Z+26),6,14);
            }
        }
        Letter(TEXT("ALDI SUISSE"),V(407,26,4618),32,FColor(255,251,233));
        Letter(TEXT("34"),V(721,9,4381),15,FColor(66,60,47));
        Cycle(685,36,Myrtle,4177,0.);
        // The public walk passes between the freestanding display cases and
        // the oak shopfront. Perforated mat set into the street-side apron.
        Face(ConcourseGranite,V(-183,-321,4181.7),V(997,-321,4181.7),V(997,-58,4181.7),V(-183,-58,4181.7),Up);
        Face(Graphite,V(271,-57,4182),V(543,-57,4182),V(543,48,4177.4),V(271,48,4177.4),Up);
        for(int J=0;J<23;++J){
            const double X=274.+12*J;
            Face(Alloy,V(X,-57,4182.5),V(X+2,-57,4182.5),V(X+2,48,4177.9),V(X,48,4177.9),Up);
        }
        for(double X:{167.,647.}){
            Box(GraniteBase,X-29,X+29,-90,4,4178,4243);
            Box(PolishedSill,X-30,X+30,-91,5,4243,4248);
            Box(Brass,X-29,X+29,-90,4,4405,4418);
            for(double D:{-89.,2.})for(double S:{-1.,1.})
                Box(Alloy,X+S*27-1,X+S*27+1,D-1,D+1,4248,4405);
            Pane(ShopPane,X-26,X+26,2,4248,4405);
            Pane(DeepGlass,X-26,X+26,-87,4248,4405);
            Box(LitShade,X-24,X+24,-86,0,4350,4352);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_3.SM_Winebottle_3"),V(X,-39,4352),34.,X,13.);
        }
        Pane(Oak,-180,0,-458,4188,4510);
        for(double X:{-131.,-49.}){
            Pane(DeepGlass,X-35,X+35,-457,4222,4408);
            Rod(Brass,V(X+22,-452,4273),V(X+22,-452,4310),1.8);
        }
        Pane(Glass,-167,-12,-457,4423,4488);
        // Dark polished marble, fine diagonal veins, glazed oak sash and
        // ventilated pilasters. The 188 cm centre opening stays unobstructed.
        for(double L:{10.,599.}){
            const double R=L<100?411.:1015.;
            Box(Recess,L,R,-343,-317,4181,4228);
            for(int J=0;J<7;++J){
                const double X=L+23.+J*53.;
                Rod(GraniteBase,V(X,-316,4187),V(X+25,-316,4211),.42,4);
                Rod(GraniteBase,V(X+25,-316,4211),V(X+20,-316,4227),.42,4);
            }
            Box(WalnutSeat,L,R,-342,-315,4228,4235);
            Pane(ShopPane,L,R,-329,4235,4440);
            Face(ShopPane,V(R,-330,4235),V(L,-330,4235),V(L,-330,4440),V(R,-330,4440),-N);
            for(int J=0;J<4;++J){
                const double X=L+(R-L)*J/3.;
                Box(Oak,X-4,X+4,-341,-316,4232,4443);
            }
        }
        Box(Oak,10,1015,-345,-312,4439,4502);
        Pane(AgedLime,10,1015,-319,4502,4544);
        for(int J=0;J<120;++J)Pane(WalnutSeat,15+J*8.3,18+J*8.3,-311,4461,4496);
        Box(Graphite,407,603,-341,-317,4187,4189);
        for(double X:{361.,649.}){
            Box(Oak,X-33,X+33,-503,-427,4188,4506);
            Pane(Recess,X-29,X+29,-426,4235,4436);
            for(int J=0;J<11;++J)Box(Oak,X-28+J*5,X-26+J*5,-427,-424,4235,4436);
        }
        Box(Oak,10,1015,-655,-342,4502,4507);
        for(int J=0;J<10;++J)Box(WalnutSeat,10,1015,-351-J*32,-349-J*32,4500,4503);
        for(double X:{162.,505.,840.})for(double D:{-390.,-592.})
            Rod(LitRoom,V(X,D,4502),V(X,D,4499),7,14);
        Rod(LitShade,V(407,-202,4544),V(407,-202,4530),17,16);
        Face(HonedLimestone,V(10,-1520,4188.6),V(1015,-1520,4188.6),V(1015,-322,4188.6),V(10,-322,4188.6),Up);
        for(int J=0;J<16;++J)Box(GraniteBase,45+60*J,46+60*J,-1518,-345,4188,4189);
        for(int J=0;J<19;++J)Box(GraniteBase,10,1015,-1497+60*J,-1496+60*J,4188,4189);
        // Self-checkout behind the eastern showcase, clear of both loops.
        Box(Graphite,830,986,-604,-506,4188,4272);
        for(double X:{869.,947.}){
            Box(Alloy,X-34,X+34,-602,-510,4272,4277);
            Box(Graphite,X-4,X+4,-541,-535,4277,4342);
            Box(PowderSteel,X-21,X+21,-551,-534,4310,4344);
            Box(LitShade,X-18,X+18,-552,-551,4313,4341);
            Box(Recess,X-17,X+17,-591,-561,4277,4279);
            Box(Glass,X-14,X+14,-588,-564,4279,4280);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(170,-39,4248),3.,16.,38.);
        // Two low islands. Clear loop down either side to the bakery.
        for(double X:{254.,764.}){
            Box(Graphite,X-65,X+65,-1137,-773,4188,4283);
            Box(Alloy,X-65,X+65,-1137,-773,4283,4293);
            for(int J=0;J<4;++J){
                const double D=-1130+89*J;
                Box(DeepGlass,X-62,X+62,D,D+86,4293,4295);
                Box(ShopPane,X-62,X+62,D,D+86,4296,4297);
                Box(Linen,X-21,X+21,D+4,D+8,4297,4299);
            }
            Pane(RailBlue,X-63,X+63,-772,4200,4268);
            for(double D:{-1081.,-831.})Box(LitRoom,X-125,X+125,D-4,D+4,4498,4508);
        }
        Box(Graphite,128,876,-1520,-1430,4188,4393);
        for(int J=0;J<3;++J){
            const double Z=4220+55*J;
            Box(WalnutSeat,130,874,-1431,-1425,Z,Z+45);
            for(int K=0;K<18;++K){
                const double X=146.+41*K;
                if((K+J*3)%11==0)continue;
                Rod((K+J)%3?Honey:Oak,V(X,-1420,Z+7),V(X+17,-1413,Z+32),7.,8);
            }
            Box(LitShade,130,874,-1428,-1416,Z+39,Z+43);
        }
        Letter(TEXT("Panetteria"),V(505,-1428,4381),27,FColor(252,229,185));
        Glow(V(505,-370,4415),1690.f,573.f,3330.f);
        Glow(V(510,-1080,4420),2360.f,733.f,3970.f);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
