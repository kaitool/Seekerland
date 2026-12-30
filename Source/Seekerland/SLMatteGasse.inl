// Gerberngasse 21. Centreline from the measured gable, return and stepped side facade.
// Shutters, curved soffit and painted storefront adapted from public views of the Matte.
// The compact walk-in grocery is an interpretation. All heights in Bern survey cm.
#if defined(SL_MATTE_GASSE_BELAG)
            if(Mode==741){
                // Origin of the building's long side at station 1120. The south-east
                // spur has no through traffic model. Do not alter the main route.
                Paint(3,0,780,-883,676);
                Paint(3,780,1120,-201,676);
                Paint(3,1120,3540,0,676);
                Paint(6,312,1006,676,938);
                Paint(6,1006,1982,676,950);
                Paint(6,1982,3540,676,946);
                Paint(8,1120,2610,1,27);
                Paint(7,1070,3480,671,677);
                Paint(7,370,728,-537,-522,-.07);
                // Faded blue corners of four parking spaces; keep the mouth open.
                for(int I=0;I<4;++I){
                    const double U0=1129.+I*574.;
                    Paint(5,U0,U0+570.,690.,697.,0.,0.,0,true);
                    for(double E:{U0,U0+563.})Paint(5,E,E+7.,697.,748.,0.,0.,0,true);
                }
                for(double U0:{1189.,2811.}){
                    Paint(1,U0,U0+41,30,65);
                    for(int J=0;J<6;++J)Paint(2,U0+3+J*6,U0+6+J*6,32,63);
                }
                continue;
            }
#elif defined(SL_MATTE_GASSE_WEGE)
        if(X==37800 && Y==-12600){
            const FVector ShopStart(40175,-10446,0),ShopRun=FVector(1094,1043,0).GetSafeNormal2D();
            Segment(ShopStart-ShopRun*1120.,ShopStart+ShopRun*2420.,741);
        }
#elif defined(SL_QUARTIER_TRIM)
            // Also match the new, shorter wall edges above and beside the openings.
            if(Site.X>40040 && Site.X<41300 && Site.Y> -11344 && Site.Y< -9388){
                const double East=Site.X-40510.,South=Site.Y+11332.;
                const double GU=-.6*East+.8*South,GD=-.8*East-.6*South;
                if((GU>=-1 && GU<=686 && FMath::Abs(GD)<2.) ||
                   (GD>=-246 && GD<=1 && FMath::Abs(GU-685.+.09625*GD)<2.) ||
                   (GU>=715 && GU<=911 && FMath::Abs(GD+286.2-.117*(GU-716.6))<2.) ||
                   (GD>=-1766 && GD<=-263 && FMath::Abs(GU-909.8+.11859*(GD+263.6))<2.))continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==37800 && Y==-12600){
                TArray<int32> ShopKept;
                ShopKept.Reserve(Indices.Num()+220);
                for(int J=0;J+2<Indices.Num();J+=3){
                    const int32* Tri=Indices.GetData()+J;
                    const FVector Start21=P[Tri[0]]+FVector(X,Y,0.);
                    if(Start21.X<40090 || Start21.X>41270 || Start21.Y< -11333 || Start21.Y> -9402){
                        ShopKept.Append(Tri,3); continue;
                    }
                    auto Local21=[&](FVector Q){
                        Q+=FVector(X-40510,Y+11332,0);
                        return FVector(-.6*Q.X+.8*Q.Y,-.8*Q.X-.6*Q.Y,Q.Z);
                    };
                    int Mask=15;
                    for(int K=0;K<3;++K){
                        const FVector Q=Local21(P[Tri[K]]);
                        if(Q.X< -1 || Q.X>686 || FMath::Abs(Q.Y)>1.4)Mask&=~1;
                        if(Q.Y< -246 || Q.Y>1 || FMath::Abs(Q.X-685.+.09625*Q.Y)>1.4)Mask&=~2;
                        if(Q.X<715 || Q.X>911 || FMath::Abs(Q.Y+286.2-.117*(Q.X-716.6))>1.4)Mask&=~4;
                        if(Q.Y< -1766 || Q.Y> -263 || FMath::Abs(Q.X-909.8+.11859*(Q.Y+263.6))>1.4)Mask&=~8;
                    }
                    if(!Mask || (P[Tri[0]].Z>220. && P[Tri[1]].Z>220. && P[Tri[2]].Z>220.)){ShopKept.Append(Tri,3);continue;}
                    WellFragments(Tri,ShopKept,[&](FVector Q0,int Side0){
                        const FVector Q=Local21(Q0);
                        double U0=Q.X,L0=43.,R0=631.,H0=220.,Floor0=-40.;
                        if(Mask==2){U0=-Q.Y;L0=43.;R0=222.;}
                        if(Mask==4){L0=751.;R0=878.;H0=192.;}
                        if(Mask==8){U0=.11776*(Q.X-909.8)-.99304*(Q.Y+263.6);L0=139.;R0=398.;H0=159.;Floor0=29.;}
                        return Side0==0?U0-L0:Side0==1?R0-U0:Side0==2?Q.Z-Floor0:H0-Q.Z;
                    });
                }
                Indices=MoveTemp(ShopKept);
            }
#else
    void MatteGasse(){
        Frame(V(40510,-11332,0),V(40099,-10784,0));
        const V Front=V::RightVector,Up=V::UpVector;
        // Two front arches and a transverse third opening. The shop has both
        // a door from the arcade and the outside street entrance on the return.
        Box(Slate,40,693,-244,11,-77,-24);
        Box(Slate,693,891,-319,-220,-77,-24);
        Box(Slate,99,896,-784,-319,-77,-24);
        Box(Slate,99,693,-319,-244,-77,-24);
        Box(Stone,310,365,-42,8,-47,224);
        Box(Stone,48,103,-787,-225,-44,222);
        Box(Stone,3,46,-225,-30,-44,222);
        Box(Stone,101,915,-802,-780,-44,222);
        Box(Stone,103,427,-266,-224,-44,222);
        Box(Stone,572,737,-266,-224,-44,222);
        Box(Stone,427,572,-266,-224,191,222);
        Box(Stone,50,905,-796,-265,219,236);
        Box(Stone,50,684,-265,-34,219,236);
        Block(813,-263,201,65,25,10);
        Block(703,-129,204,28,92,16);
        Block(336,-16,213,296,21,11);
        Block(701,62,13,31,30,54);
        Block(176,-168,22,42,37,46);
        Block(162,-512,15,54,238,39);
        Block(544,-735,22,292,44,46);
        // The window is glazed and has a deep display shelf on its inside.
        Block(899,-540,75,148,46,106,V(.11776,-.99304,0));
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer){
            Frame(V::ZeroVector,V::ForwardVector);return;
        }
        // Thin paint and glazing bars sit in front of a shaded return.
        // Closed, half-turned and parked shutters share the same pivots.
        auto Sash21=[&](double U,double H,double R,double Height,int Style){
            const double T=H+Height;
            Box(CutStone,U-R-8,U+R+8,2.,11.,H-7,T+7);
            Box(Recess,U-R-2,U+R+2,10.,12.,H-2,T+2);
            Box(Style==1?Glass:DeepGlass,U-R,U+R,12.,13.,H,T);
            for(double X:{U-R+2,U,U+R-2})Box(Chalk,X-2,X+2,13.,17.,H,T);
            for(double Z:{H+2,H+Height*.34,H+Height*.68,T-2})
                Box(Chalk,U-R,U+R,13.,15.,Z-1.35,Z+1.35);
            Box(PolishedSill,U-R-11,U+R+11,8.,24.,H-9,H-3);
            if(Style==0)return;
            for(double S:{-1.,1.}){
                const double Edge=U+S*(R+9.);
                const double Flat=Style==2 && S<0.?.29:1.;
                auto Leaf=[&](double W,double Z,double Offset){
                    return V(Edge+S*Flat*W,17.+W*(Flat<.5?.957:.043)+Offset,Z);
                };
                const V Side(-S*(Flat<.5?.957:.043),Flat,0);
                const int Hue=Style==3?Oxblood:Linen;
                Face(Hue,Leaf(0,H,0),Leaf(R,H,0),Leaf(R,T,0),Leaf(0,T,0),Side);
                Face(Hue,Leaf(R,H,-1),Leaf(0,H,-1),Leaf(0,T,-1),Leaf(R,T,-1),-Side);
                for(double X:{2.,R-2.})Rod(Hue,Leaf(X,H,0),Leaf(X,T,0),2.6,5);
                for(double Z:{H+3,H+Height*.58,T-3})
                    Rod(Hue,Leaf(0,Z,0),Leaf(R,Z,0),3.1,5);
                for(int K=0;K<14;++K){
                    const double Z=H+(K+.5)*Height/14.;
                    Face(Hue,Leaf(4,Z,2),Leaf(R-4,Z,2),Leaf(R-4,Z+6,.4),Leaf(4,Z+6,.4),Side);
                }
            }
        };
        auto Arc21=[&](double U,double R,double Y,double Depth,double Spring){
            constexpr int Steps=18;
            auto Rim=[&](int J){
                const double T0=(double(J)/Steps-.5)*PI;
                return V(U+R*FMath::Sin(T0),Y,Spring+(206.-Spring)*FMath::Cos(T0));
            };
            const V In=-Front*Depth;
            for(int J=0;J<Steps;++J){
                const V A=Rim(J),B=Rim(J+1),C(B.X,Y,226),D(A.X,Y,226);
                Face(PaintedPlaster,A,B,C,D,Front);
                Face(CutStone,B,A,A+In,B+In,-Up);
                Face(WornPlaster,D+In,C+In,B+In,A+In,-Front);
                Rod(CutStone,A,B,1.7,5);
            }
        };
        Box(WornPlaster,-2,46,-38,8,-56,226);
        Box(PaintedPlaster,308,367,-43,9,-38,226);
        Box(PaintedPlaster,629,689,-45,8,-53,226);
        for(double U:{22.,337.,659.}){
            const double W=U<30.?24.:30.;
            Box(GraniteBase,U-W,U+W,-44,10,-64,6);
            Patina(TEXT("RisingDamp_01"),V(U,9,8),42,57,2,.45);
        }
        Arc21(177.,134.,9.,46.,128.);
        Arc21(498.,133.,9.,46.,128.);
        Box(HonedLimestone,36,687,-241,12,-25,-22.5);
        Box(PolishedSill,688,889,-309,-218,-25,-22.5);
        Box(WalnutSeat,102,687,-783,-243,-24,-22.8);
        Box(WalnutSeat,687,897,-783,-310,-24,-22.8);
        Box(Chalk,100,430,-225,-219,-25,219);
        Box(Chalk,570,711,-225,-219,-25,219);
        Box(WalnutSeat,105,418,-220,-214,34,166);
        for(int K=0;K<3;++K){
            const double U=116.+K*100.;
            Box(ShopPane,U,U+91,-214,-211,40,161);
            Box(Oak,U,U+91,-211,-207,127,131);
        }
        for(double U:{423.,574.})Box(SbbBlue,U-5,U+5,-266,-217,-24,192);
        Box(SbbBlue,418,578,-267,-216,190,201);
        // Sections in the closed half of the shop stay clear of both door lines.
        Box(WalnutSeat,247,842,-775,-694,-24,62);
        Box(Oak,242,847,-781,-685,62,68);
        Box(CopperShade,789,828,-746,-699,68,77);
        Box(Graphite,798,826,-743,-734,75,97);
        Box(LitShade,801,823,-734,-733,79,94);
        Box(WornWood,106,208,-756,-276,-24,55);
        for(int J=0;J<4;++J){
            const double Z=55.+J*37.;
            Box(Oak,105,201,-758,-275,Z,Z+4);
            for(int K=0;K<12;++K){
                const double Y=-734.+38.*K;
                Box((J+K)%3==0?Terracotta:(J+K)%3==1?Linen:Myrtle,139,193,Y-15,Y+15,Z+4,Z+22+(K*5+J*3)%11);
                Box(Canvas,193,194,Y-11,Y+11,Z+9,Z+17);
            }
        }
        Box(PaintedPlaster,203,909,-780,-777,70,220);
        for(int J=0;J<3;++J){
            const double Z=88.+40.*J;
            Box(WalnutSeat,279,804,-777,-749,Z,Z+4);
            for(int K=0;K<14;++K){
                const double U=293.+K*37.;
                Box(K%3==0?RedCedar:K%3==1?Thyme:Amber,U-13,U+13,-776,-753,Z+4,Z+19+K%4*3);
                Box(Chalk,U-7,U+7,-753,-752,Z+10,Z+16);
            }
        }
        for(double U:{304.,694.}){
            Rod(Lead,V(U,-474,221),V(U,-474,205),1.15,5);
            Box(LitRoom,U-46,U+46,-482,-466,197,203);
            Box(PowderSteel,U-47,U+47,-483,-465,203,207);
        }
        Glow(V(515,-514,161),340.f,565.f,3350.f,1670.f);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_UtilityCart.SM_UtilityCart"),V(176,-168,-22.5),84,0,84);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper.SM_NewsPaper"),V(548,-727,68),5,15,45);
        // The high circular table, folded board leaning against the narrow corner.
        Rod(Forged,V(701,62,-43),V(701,62,-35),26,18);
        Rod(Forged,V(701,62,-36),V(701,62,67),4.5,8);
        Rod(WalnutSeat,V(701,62,63),V(701,62,68),35,20);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(707,61,68),21,31,24);
        Face(WornWood,V(639,36,-39),V(680,36,-39),V(680,11,107),V(639,11,107),Front);
        for(double U:{642.,677.})Rod(Forged,V(U,36,-39),V(U,11,107),2.4,6);
        Letter(TEXT("Matte-Lade"),V(501,11,236),24,FColor(43,118,166));
        // Three levels of white muntins beneath the measured half-hip.
        PlasterSkin(PaintedPlaster,0,685,4,222,953,221);
        for(int I=0;I<3;++I)for(int K=0;K<3;++K){
            const double U=122.+K*219.;
            Sash21(U,277.+229.*I,45.,142.,I==2?0:(I==0 && K==2?2:1));
        }
        Patina(TEXT("WaterStain_01"),V(654,4,710),44,224,4,.34);
        Patina(TEXT("SillDrip_02"),V(122,4,696),100,53,3,.46);
        Sash21(338,974,36,83,0);
        auto Bow=[&](int J,double D){
            const double T=(J-18.)/18.;
            return V(345+351*T,D,1108.-208.*T*T);
        };
        for(int J=0;J<36;++J){
            const V A=Bow(J,12),B=Bow(J+1,12),C=Bow(J+1,95),D=Bow(J,95);
            Face(J%4?WornWood:WalnutSeat,A,B,C,D,-Up);
            Rod(WalnutSeat,D,C,7.,6);
            if(J%3==0)Rod(Oak,A,D,3.,5);
        }
        for(double U:{37.,650.}){
            Rod(WornWood,V(U,10,781),V(U,92,937),7.,6);
            Rod(Oak,V(U,6,935),V(U,104,935),7.,6);
        }
        Rod(Zinc,V(673,18,-38),V(673,18,902),5.,9);
        for(double H:{31.,206.,517.,759.})Rod(Forged,V(673,19,H),V(673,19,H+7),5.8,8);
        // Cross-arch towards the standing table. Rotation follows each measured wall.
        Frame(V(40099,-10784,0),V(40281,-10618,0));
        Arc21(132.5,90.,8.,41.,142.);
        PlasterSkin(PaintedPlaster,0,Span,3.,221.,1018.,217.);
        Sash21(129,280,44,145,2);
        Sash21(129,511,44,145,1);
        Sash21(129,740,44,145,0);
        for(double U:{18.,233.})Box(PaintedPlaster,U-19,U+18,-24,8,-45,227);
        Frame(V(40309,-10587,0),V(40175,-10446,0));
        PlasterSkin(PaintedPlaster,0,Span,4.,191.,891.,190.);
        for(double U:{16.,178.})Box(PaintedPlaster,U-18,U+18,-19,6,-48,195);
        for(double U:{34.,162.})Box(SbbBlue,U-5,U+5,-21,13,-24,193);
        Box(SbbBlue,30,166,-19,13,191,200);
        Box(RailShade,26,169,5,10,200,234);
        Letter(TEXT("Matte-Lade"),V(98,12,218),19,FColor(31,83,138));
        Sash21(98,278,50,145,0);
        Sash21(98,511,50,145,0);
        Sash21(98,743,48,131,0);
        Frame(V(40175,-10446,0),V(41269,-9403,0));
        // Blue, three-part showcase with a half-round shop sign on the plaster.
        PlasterSkin(PaintedPlaster,0,500,4.,158.,894.,-38.);
        PlasterSkin(AgedLime,500,Span,4.,-77.,894.,-40.);
        for(double U:{0.,397.}){
            const double E=U==0.?139.:500.;
            Box(PaintedPlaster,U,E,-4,5,-56,159);
            Box(GraniteBase,U,E,4,10,-64,19);
        }
        Box(GraniteBase,139,397,3,10,-62,27);
        Box(GraniteBase,500,Span,3,11,-69,16);
        Box(PolishedSill,119,418,-101,23,22,32);
        Box(RailShade,132,405,-7,16,157,168);
        for(double U:{139.,225.,311.,397.})Box(RailShade,U-4,U+4,-9,16,31,160);
        Face(ShopPane,V(141,2,31),V(396,2,31),V(396,2,157),V(141,2,157),Front);
        Box(WalnutSeat,137,398,-83,1,88,92);
        for(double U:{141.,394.})Box(Oak,U-3,U+3,-82,-5,32,157);
        for(int J=0;J<15;++J){
            auto Curve=[&](int K){
                const double T=(double(K)/15.-.5)*PI;
                return V(268.+97.*FMath::Sin(T),10.,173.+53.*FMath::Cos(T));
            };
            const V A=Curve(J),B=Curve(J+1);
            Face(RailShade,A,B,V(B.X,10,168),V(A.X,10,168),Front);
            Rod(SbbBlue,A,B,1.3,5);
        }
        Letter(TEXT("Matte-Lade"),V(268,13,193),24,FColor(30,85,146));
        Box(SbbBlue,453,477,5,10,181,200);
        Letter(TEXT("21"),V(465,11,190),14,FColor::White);
        for(int J=0;J<3;++J){
            const double X=182.+J*86.;
            Box(Oak,X-35,X+35,-59,-8,32,35);
            for(double S:{-1.,1.}){
                Box(Oak,X+S*34-2,X+S*34+2,-57,-8,32,55);
            }
            for(double Z:{34.,43.})Box(WornWood,X-33,X+33,-10,-6,Z,Z+7);
            for(int K=0;K<9;++K){
                const double U=X+(K%3-1)*20.,D=-20.-14.*(K/3),Z=49.+(K%2)*3.;
                const int Colour=J==0?Vermilion:J==1?Amber:Thyme;
                for(int I=0;I<7;++I){
                    auto Peel=[&](int P,double Radius,double H){
                        const double T=P*2.*PI/7.;
                        return V(U+Radius*FMath::Cos(T),D+Radius*FMath::Sin(T),H);
                    };
                    Face(Colour,Peel(I,2.,Z-7.),Peel(I+1,2.,Z-7.),Peel(I+1,7.,Z),Peel(I,7.,Z),-Up);
                    Face(Colour,Peel(I,7.,Z),Peel(I+1,7.,Z),Peel(I+1,2.,Z+7.),Peel(I,2.,Z+7.),Up);
                }
            }
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_1.SM_Winebottle_1"),V(166,-27,92),32,7,12);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2.SM_Winebottle_2"),V(185,-29,92),29,11,12);
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_3.SM_Winebottle_3"),V(198,-24,92),31,-26,12);
        for(int J=0;J<4;++J){
            const double U=324.+J%2*29.,Z=44.+J/2*34.;
            Box(J%3==0?Canvas:Honey,U,U+25,3,4,Z,Z+31);
            for(int K=0;K<4;++K)Box(K?Forged:Vermilion,U+4,U+19,4,4.6,Z+8.+K*5,Z+9.+K*5);
        }
        for(int J=0;J<3;++J){
            Sash21(266.,277.+224.*J,54,143,0);
            Sash21(691.,277.+224.*J,44,139,J==1?2:1);
        }
        // Eaves, wooden side gallery and rainwater shoe. Leave the lane unobstructed.
        Box(WornWood,0,Span,-4,31,890,904);
        Rod(Zinc,V(0,38,899),V(Span,38,899),7,10);
        Rod(Zinc,V(485,17,-47),V(485,17,872),5,8);
        Rod(Zinc,V(485,17,872),V(485,38,899),5,8);
        for(double Z:{16.,320.,607.})Rod(Graphite,V(485,17,Z),V(485,17,Z+6),6.6,7);
        Patina(TEXT("WaterStain_02"),V(466,5,134),50,170,2,.41);
        Patina(TEXT("PlasterPeelBrickM_01"),V(703,4,56),94,76,2,.28);
        Patina(TEXT("RisingDamp_01"),V(1151,4,46),228,58,2,.48);
        for(double Z:{244.,480.,716.}){
            Box(WornWood,923,1500,2,94,Z-13,Z);
            Box(WalnutSeat,923,1500,86,94,Z+89,Z+96);
            for(int J=0;J<32;++J){
                const double U=934.+J*17.9;
                Box(J%5?WornWood:WalnutSeat,U-6,U+6,86,91,Z,Z+83);
            }
            for(double U:{941.,1208.,1482.}){
                Box(WalnutSeat,U-6,U+6,78,90,Z-4,Z+(Z<700?227.:175.));
                Rod(Oak,V(U,6,Z-78),V(U,77,Z-11),5.6,6);
            }
            Box(Recess,972,1447,5,7,Z+2,Z+168);
            for(double U:{1057.,1331.})Sash21(U,Z+31,42,118,0);
        }
        Cycle(1228,49,Myrtle,-33.7,-2.2);
        auto Tar=[&](const TCHAR* Key,V P,double W,double H,double Yaw){
            const V Heading=Along.RotateAngleAxis(Yaw,Up);
            SLRegion::ApplyPatina(Host,Key,At(P),FRotationMatrix::MakeFromXZ(-Up,Heading).Rotator(),W,H,10.,3,.55f);
        };
        Tar(TEXT("PatchOverlap_02"),V(156,438,-61),136,103,9);
        Tar(TEXT("SeamRepair_01"),V(452,317,-52),181,88,59);
        Tar(TEXT("ManholeRound_02"),V(1216,228,-32),68,68,22);
        Tar(TEXT("PaverCracked_03"),V(1642,771,-31),119,92,2);
        Tar(TEXT("PatchOverlap_02"),V(2128,285,-32),231,164,82);
        Frame(V::ZeroVector,V::ForwardVector);
    }
#endif
