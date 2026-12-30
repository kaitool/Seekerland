// Restaurant Bahnhof Weissenbuehl, Chutzenstrasse 30. The corner faces the
// station. Furnishings interpreted from the restaurant's dining and garden photos.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==4445. && ((Site-FVector(-163132.5,115629.5,0)).SizeSquared2D()<4. ||
                (Site-FVector(-162448.5,115819.,0)).SizeSquared2D()<4. ||
                (Site-FVector(-163755.,115582.,0)).SizeSquared2D()<4. ||
                (Site-FVector(-162020.,115545.,0)).SizeSquared2D()<4.))continue;
#elif defined(SL_QUARTIER_PORTAL)
            // The survey classified the little balcony as a solid roof wedge.
            // Replace exactly those two faces and the four wall triangles above
            // the buried plinth. Keep both returns and the complete turret.
            if((S==1 || S==2) && X==-163800 && Y==113400){
                auto CornerPoint=[&](int32 Id){
                    const FVector Q=P[Id]+FVector(X,Y,0.);
                    if(S==1)return Q==FVector(-162680,116088,6027) || Q==FVector(-162788,116074,6243) ||
                                   Q==FVector(-162801,116183,6027) || Q==FVector(-162897,116060,6027);
                    return (((Q.X==-162936. && Q.Y==116055.) || (Q.X==-162642. && Q.Y==116093.)) &&
                            (Q.Z==4647. || Q.Z==6441.)) ||
                           Q==FVector(-162680,116088,4647) || Q==FVector(-162897,116060,4647);
                };
                TArray<int32,TInlineAllocator<4>> RemoveFaces;
                for(int32 J=0;J+2<Indices.Num();J+=3)
                    if(CornerPoint(Indices[J]) && CornerPoint(Indices[J+1]) && CornerPoint(Indices[J+2]))
                        RemoveFaces.Add(J);
                if(RemoveFaces.Num()==(S==1?2:4))
                    for(int J=RemoveFaces.Num()-1;J>=0;--J)Indices.RemoveAt(RemoveFaces[J],3,EAllowShrinking::No);
            }
#else
    void Bahnhoefli(){
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V A(-162936,116055,0),B(-162642,116093,0),Up=V::UpVector;
        Frame(A,B);
        // Three treads from pavement to dining level. The shell, soffit and
        // furniture bounds are present on the server as well as on clients.
        Box(Slate,56,240,79,111,4909,4946);
        Box(Slate,56,240,47,79,4910,4961);
        Box(Slate,56,240,13,47,4910,4976);
        Box(Stone,0,65,-32,13,4647,5308);
        Box(Stone,231,Span,-32,13,4647,5308);
        Arch(148,13,5221,83,42,45,5308);
        Box(Stone,0,Span,-25,6,5308,6441);
        Box(Slate,2,294,-520,13,4775,4976);
        Box(Slate,-210,522,-1080,-520,4670,4976);
        Box(Stone,2,19,-520,-32,4956,5250);
        Box(Stone,277,294,-520,-32,4956,5250);
        Box(Stone,-211,19,-540,-520,4956,5250);
        Box(Stone,277,523,-540,-520,4956,5250);
        Box(Stone,-211,-190,-1080,-540,4956,5250);
        Box(Stone,502,523,-1080,-540,4956,5250);
        Box(Stone,-190,502,-1080,-1060,4956,5250);
        Box(Slate,2,294,-520,-32,5250,5260);
        Box(Slate,-210,522,-1080,-520,5250,5260);
        Block(55,-115,5093,7,84,116);
        for(double X:{-62.,373.})for(double D:{-677.,-923.})Block(X,D,5017,103,68,42);
        for(double X:{-417.,-695.})Block(X,-45,5000,103,66,44);
        Block(-106,87,4995,31,31,58);
        Block(367,147,4971,44,28,68);
        Block(-646,223,4967,259,19,33);
        Box(Slate,-912,-305,-260,201,4935,4969);
        Box(Slate,-305,-68,-111,185,4924,4955);
        Block(-190,126,5058,4,4,115);
        if(!Draw)return;
        auto WallFace=[&](int Id,double L,double R,double D,double H,double T){
            Face(Id,V(L,D,H),V(R,D,H),V(R,D,T),V(L,D,T),V::RightVector);
        };
        // Wainscot, honey-coloured picture rail and a rear window behind muslin.
        Box(HonedLimestone,19,277,-520,12,4976,4976.6);
        Box(HonedLimestone,-190,502,-1060,-520,4976,4976.6);
        Box(Linen,19,277,-520,-32,5248,5249);
        Box(Linen,-190,502,-1060,-520,5248,5249);
        for(double X:{21.,275.,-188.,500.}){
            const bool Entry=X>0 && X<300;
            const double L=Entry?-520.:-1060.,R=Entry?-32.:-540.;
            Box(PaintedPlaster,X-2,X+2,L,R,5058,5249);
            Box(WalnutSeat,X-2,X+2,L,R,4976,5058);
            Box(Oak,X-3,X+3,L,R,5056,5063);
        }
        Box(PaintedPlaster,-190,502,-1060,-1057,4976,5249);
        Box(WalnutSeat,-190,502,-1057,-1055,4976,5061);
        Box(WarmAshlar,54,246,-1057,-1050,5060,5218);
        for(int I=0;I<24;++I){
            const double X=59+7.5*I;
            WallFace(I%2?Linen:Canvas,X,X+7.5,-1048,5068,5212);
            Box(Chalk,X,X+4,-1052,-1036,4989,5051);
        }
        for(double X:{-40.,336.}){
            WallFace(Oak,X-28,X+28,-1055,5079,5141);
            WallFace(Linen,X-25,X+25,-1054,5082,5138);
            WallFace(Lead,X-19,X+19,-1053,5091,5130);
            Rod(Brass,V(X,-1057,5158),V(X,-1038,5158),3,6);
            Rod(LitShade,V(X,-1038,5157),V(X,-1038,5177),10,14);
        }
        Glow(V(148,-781,5186),1420.f,499.f,3180.f,3940.f);
        Glow(V(148,-208,5188),520.f,294.f,3320.f,3050.f);
        // Open oak door along the inside of the left jamb.
        Box(Oak,48,62,-199,-31,4978,5209);
        Box(FactoryGlass,62,64,-179,-54,5041,5191);
        Box(Brass,64,72,-165,-160,5079,5110);
        for(double X:{42.,254.})Box(WarmAshlar,X-21,X+21,-38,-32,4980,5220);
        for(double X:{-62.,373.,-417.,-695.}){
            const bool Outside=X< -200.;
            const double G=Outside?4969.7:4977.;
            for(double D:{-677.,-923.}){
                if(Outside && D< -800.)continue;
                const double Y=Outside?-45.:D;
                Box(Outside?RailShade:WalnutSeat,X-42,X+42,Y-65,Y+65,G+72,G+77);
                Rod(Graphite,V(X,Y,G-14),V(X,Y,G+72),5,8);
                Rod(Forged,V(X,Y,G-14),V(X,Y,G+3),25,14);
                if(Outside)for(double S:{-1.,1.})Box(RailShade,X+41*S-1,X+41*S+1,Y-65,Y+65,G+57,G+76);
                for(double S:{-1.,1.})for(double T:{-1.,1.}){
                    const double U=X+67*S,H=Y+32*T;
                    Box(Outside?SbbBlue:Graphite,U-20,U+20,H-20,H+20,G+41,G+46);
                    for(double F:{-17.,17.}){
                        Rod(Alloy,V(U+19*S,H+F,G-15),V(U+21*S,H+F,G+85),1.4,5);
                        Rod(Alloy,V(U-17*S,H+F,G-15),V(U-17*S,H+F,G+42),1.4,5);
                    }
                    if(Outside){
                        for(double Z:{52.,61.,70.,79.})Box(X< -500?TrafficYellow:Vermilion,U+20*S-1,U+20*S+1,H-18,H+18,G+Z,G+Z+7);
                    }else{
                        Box(Graphite,U+20*S-2,U+20*S+2,H-19,H+19,G+48,G+85);
                        Box(Chalk,X+24*S-15,X+24*S+15,H-18,H+18,G+77,G+77.6);
                        const V P(X+25*S,H,G+78);
                        Face(Pine,P-V(9,9,0),P+V(9,-9,0),P+Up*14.,P+V(-9,-8,1),-V::RightVector);
                    }
                }
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NapkinDispenser.SM_NapkinDispenser"),V(X,Y,G+77),13.,19.,21.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(X-22,Y-13,G+77),9.,-27.,15.);
            }
        }
        // Recessed white casements, blinds, sill drips and cornice shadows.
        auto WindowWB=[&](double X,double W,double Z,double H,double D,double Blind){
            Box(CutStone,X-W-12,X+W+12,D-5,D+5,Z-12,Z+H+16);
            Box(HonedLimestone,X-W-20,X+W+20,D-5,D+16,Z-13,Z-3);
            Box(Chalk,X-W,X+W,D+5,D+7,Z,Z+H);
            for(double S:{-1.,1.}){
                const double U=X+S*W*.5;
                WallFace(Z<5300?LitRoom:DeepGlass,U-W*.5+4,U+W*.5-4,D+7.8,Z+6,Z+H-6);
                if(Z<5300){
                    for(int J=0;J<5;++J)WallFace(J%2?Linen:Lime,U-W*.5+6+J*9.,U-W*.5+13+J*9.,D+8.4,Z+7,Z+H-58);
                }
            }
            if(Z<5300)Box(Chalk,X-W,X+W,D+7,D+10,Z+H-56,Z+H-50);
            if(Blind>0.){
                WallFace(Thyme,X-W+3,X+W-3,D+10,Z+H-Blind,Z+H);
                for(double Q=8;Q<Blind;Q+=9.)WallFace(Pine,X-W+3,X+W-3,D+11,Z+H-Q,Z+H-Q+1.7);
            }
            Box(CutStone,X-W-20,X+W+20,D,D+11,Z+H+6,Z+H+15);
        };
        auto Balcony=[&](double X,double D,double Z,double R){
            Box(CutStone,X-R-4,X+R+4,D-3,D+92,Z-19,Z);
            for(double S:{-1.,1.}){
                const double U=X+S*R;
                Rod(Forged,V(U,D+7,Z+92),V(U,D+88,Z+92),2.9,6);
                for(double Y=11;Y<87;Y+=14)Rod(Forged,V(U,D+Y,Z),V(U,D+Y,Z+92),1.35,5);
                Rod(CutStone,V(U-17*S,D,Z-77),V(U-17*S,D+62,Z-16),11,4);
            }
            for(double H:{11.,78.,92.})Rod(Forged,V(X-R,D+88,Z+H),V(X+R,D+88,Z+H),2.4,6);
            for(int I=0;I<=16;++I){
                const double U=X+R*(I/8.-1.);
                Rod(Forged,V(U,D+88,Z),V(U,D+88,Z+92),1.4,5);
                if(I%2)for(double S:{-1.,1.})for(double F:{-1.,1.})
                    Rod(Forged,V(U,D+89,Z+44+F*30),V(U+S*R/8.,D+89,Z+44),1.05,5);
            }
        };
        for(double X:{0.,231.})for(int I=0;I<12;++I)
            Box(WarmAshlar,X,X+65,13,22,4931+31*I,4960+31*I);
        Box(CutStone,0,Span,8,28,5300,5316);
        Box(WarmAshlar,0,Span,6,14,5316,6004);
        Box(KilnRed,0,Span,6,14,6004,6402);
        for(double X:{0.,260.})for(int I=0;I<29;++I)
            Box(CutStone,X,X+36,12,24,5317+37*I,5352+37*I);
        for(double X:{96.,200.}){
            WindowWB(X,39,5404,186,18,182);
            WindowWB(X,39,5730,194,18,0);
        }
        WindowWB(148,65,6040,228,17,0);
        Balcony(148,10,6032,104);
        Box(CutStone,-4,Span+4,-2,26,6397,6423);
        Box(Graphite,-13,Span+13,-6,43,6423,6448);
        Rod(Forged,V(118,-109,7094),V(118,-109,7190),3.4,7);
        Rod(Brass,V(118,-109,7110),V(118,-109,7127),10,14);
        Box(Oxblood,58,238,16,30,5315,5356);
        Letter(TEXT("BAHNHÖFLI"),V(148,31,5335),17,FColor(255,240,212));
        Box(PaleStone,7,52,22,29,5092,5130);
        Letter(TEXT("30"),V(29,30,5111),19,FColor(80,49,39));
        Box(Concrete,-305,-68,-111,185,4955,4955.6);
        for(int I=0;I<10;++I)for(int J=0;J<8;++J){
            const double X=-912+I*60.7,Y=-260+J*57.6;
            Box(Concrete,X,X+60.,Y,Y+56.9,4969,4969.55);
        }
        for(double X:{-785.,-467.}){
            Rod(Forged,V(X,221,4995),V(X,221,5169),3.2,7);
            Rod(Forged,V(X-17,221,5169),V(X+17,221,5169),2.8,7);
            for(double U:{X-17.,X+17.}){
                Rod(Forged,V(U,221,5166),V(U,221,5175),6,7);
                Rod(LitShade,V(U,221,5175),V(U,221,5195),11.,14);
            }
        }
        // Masonry garden edges, small freestanding inn sign and cafe high table.
        for(int J=0;J<4;++J){
            for(int I=0;I<10;++I){
                const double U=-905+52*I;
                Box(GraniteBase,U,U+50,203,242,4926+18*J,4943+18*J);
            }
            Box(GraniteBase,323,411,117,177,4888+21*J,4908+21*J);
        }
        Box(CutStone,318,416,113,181,4972,4977);
        Box(Oxblood,314,420,129,170,4977,5043);
        Letter(TEXT("Restaurant"),V(367,171,5024),11,FColor::White);
        Letter(TEXT("Bahnhof"),V(367,171,5010),11,FColor::White);
        Letter(TEXT("Weissenbühl"),V(367,171,4996),11,FColor::White);
        Rod(Forged,V(-106,87,4934),V(-106,87,4958),26,14);
        Rod(RedMetal,V(-106,87,4955),V(-106,87,5052),4,8);
        Rod(Vermilion,V(-106,87,5050),V(-106,87,5056),33,18);
        // A linen parasol just outside the covered part of the terrace.
        const V Umbrella(-190,126,5218);
        Rod(Alloy,Umbrella-280.*Up,Umbrella,2.8,7);
        for(int J=0;J<10;++J){
            auto Ray=[&](int I){return V(96*FMath::Cos(PI*I/5.),96*FMath::Sin(PI*I/5.),-38);};
            const V L=Ray(J),R=Ray(J+1);
            Face(Canvas,Umbrella+.01*L,Umbrella+L,Umbrella+R,Umbrella+.01*R,Up);
            Face(Linen,Umbrella+.01*L,Umbrella+L,Umbrella+R,Umbrella+.01*R,-Up);
            Face(Linen,Umbrella+L,Umbrella+R,Umbrella+R-12.*Up,Umbrella+L-12.*Up,L+R);
        }
        const TCHAR* Maple=TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02");
        const TCHAR* Hedge=TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02");
        for(const V& Q:{V(-864,268,4954),V(-526,276,4953),V(764,11,4890),V(1012,-255,4879)})
            QuartierProp(Maple,Q,511.,Q.X*.8,424.);
        for(int I=0;I<6;++I)QuartierProp(Hedge,V(-859+81*I,219,4993),94.+6*(I%3),I*137.,115.);
        // Retain the surveyed mansards. Dress each wall in its own alignment.
        auto Wing=[&](V From,V To,int Bays,bool End,bool West){
            Frame(From,To);
            const double Eave=6027.;
            WallFace(AgedLime,0,Span,4,5308,Eave);
            WallFace(WarmAshlar,0,Span,3,4826,5308);
            for(int J=0;J<14;++J)WallFace(Lead,0,Span,4.2,4873+31*J,4875+31*J);
            Box(CutStone,0,Span,0,21,5288,5311);
            Box(HonedLimestone,0,Span,4,26,5988,6013);
            Box(Graphite,0,Span,9,48,6013,Eave);
            Rod(Zinc,V(0,51,6021),V(Span,51,6021),6.1,7);
            const double Pipe=West?23.:Span-23.;
            Rod(Zinc,V(Pipe,18,4828),V(Pipe,18,5978),5.6,9);
            Rod(Zinc,V(Pipe,18,5978),V(Pipe,51,6020),5.6,9);
            if(End)for(double Edge:{0.,Span-55.})for(int I=0;I<18;++I)
                Box(I%2?CutStone:KilnRed,Edge,Edge+55,4.5,14,5311+37*I,5348+37*I);
            if(!West || End)
                Patina(TEXT("WaterStain_01"),V(Pipe,5,5193),126.,179.,1,.31);
            for(int I=0;I<Bays;++I){
                const double X=(I+.5)*Span/Bays;
                WindowWB(X,64,5054,189,9,0);
                if(End && !West){
                    for(int J=0;J<2;++J){
                        const double Z=5340+327*J;
                        WindowWB(X,68,Z,229,12,0);
                        Balcony(X,15,Z-4,113);
                    }
                }else{
                    WindowWB(X,54,5374,176,9,I?41:126);
                    WindowWB(X,54,5710,178,9,I?98:28);
                }
                if(End && West)continue;
                const bool Round=End && !West;
                const double W=Round?123.:81.;
                Box(Graphite,X-W,X+W,-79,98,6029,6203);
                WallFace(Linen,X-W+7,X+W-7,99,6031,6203);
                WindowWB(X,Round?68.:48.,6065,115,103,0);
                for(int J=0;J<10;++J){
                    auto Top=[&](int K){
                        const double U=.2*K-1.;
                        return V(X+U*(W+9.),111.,6203.+(Round?115.*FMath::Sqrt(FMath::Max(0.,1.-U*U)):78.*(1.-FMath::Abs(U))));
                    };
                    const V L=Top(J),R=Top(J+1),Back(0,-225,0);
                    Face(Graphite,L,R,R+Back,L+Back,Up);
                    Face(Linen,L,R,V(R.X,111.,6198.),V(L.X,111.,6198.),V::RightVector);
                    Rod(CutStone,L,R,5,5);
                }
            }
        };
        Wing(V(-164058,115815,0),V(-163452,115349,0),2,true,true);
        Wing(V(-163386,115297,0),V(-162917,115912,0),2,false,true);
        Wing(V(-162624,115955,0),V(-162273,115683,0),1,false,false);
        Wing(V(-162245,115719,0),V(-161795,115371,0),1,true,false);
    }
#endif
