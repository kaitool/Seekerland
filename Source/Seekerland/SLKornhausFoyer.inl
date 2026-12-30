// Kornhausplatz 18. East arcade, two public foyers and street terrace.
// The nine offsets follow the survey mesh. The gallery and dining arrangement
// behind the glazing are an interpretation, not an interior survey.
#if defined(SL_KORNHAUS_PATH)
            if(X==-37800 && (Y==-25200 || Y==-37800))
                Segment(FVector(-33792,-21827,0),FVector(-32533,-27624,0),742);
#elif defined(SL_KORNHAUS_PAVE)
            if(Mode==742){
                // Light pedestrian apron, dense dark terrace, inset sett course.
                // Overlap the mode-33 footway from below, well short of the tracks.
                Paint(8,0,Len,23,806);
                Paint(12,1986,5521,75,578);
                Paint(6,1986,5521,578,634);
                Paint(6,1930,1986,75,634);
                Paint(6,5521,5577,75,634);
                Paint(1,1930,5577,631,634);
                for(double U:{1120.,2815.,4419.,5690.}){
                    if(L>U+64 || R<U-64)continue;
                    Paint(1,U-34,U+34,642,670);
                    for(int J=0;J<10;++J)Paint(2,U-32+J*6.5,U-29+J*6.5,644,668);
                }
                continue;
            }
#elif defined(SL_QUARTIER_PORTAL)
            if(S==2 && X==-37800 && Y==-25200){
                // Each recessed plane has its own pair of triangles. Do not cut
                // the flanking reveals, short returns, high gable or roof.
                const FVector DirKH=FVector(1259,-5797,0).GetSafeNormal2D();
                const FVector RelKH(X+33792,Y+21827,0);
                int MatchedKH[9]={};
                TArray<int32> KeptKH;
                KeptKH.Reserve(Indices.Num()+360);
                for(int32 IKh=0;IKh<Indices.Num();IKh+=3){
                    const int32* Facet=Indices.GetData()+IKh;
                    double Lo=1.e8,Hi=-1.e8,FootKH=1.e8;
                    bool OnPlane=true;
                    for(int JKh=0;JKh<3;++JKh){
                        const FVector QKh=P[Facet[JKh]]+RelKH;
                        const double UKh=FVector::DotProduct(QKh,DirKH),DKh=DirKH.X*QKh.Y-DirKH.Y*QKh.X;
                        if(DKh< -55 || DKh> -16){OnPlane=false;break;}
                        Lo=FMath::Min(Lo,UKh); Hi=FMath::Max(Hi,UKh);
                        FootKH=FMath::Min(FootKH,QKh.Z);
                    }
                    const int BayKH=FMath::RoundToInt(((Hi+Lo)*.5-444.)/631.);
                    const double CentreKH=444.+631.*BayKH;
                    if(!OnPlane || BayKH<0 || BayKH>=9 || FMath::Abs(FootKH-3608.)>1. ||
                       Hi-Lo<405 || Lo<CentreKH-235 || Hi>CentreKH+235){
                        KeptKH.Append(Facet,3); continue;
                    }
                    ++MatchedKH[BayKH];
                    WellFragments(Facet,KeptKH,[&](FVector SampleKH,int EdgeKH){
                        const double UKh=FVector::DotProduct(SampleKH+RelKH,DirKH)-CentreKH;
                        return EdgeKH==0?UKh+220.:EdgeKH==1?220.-UKh:EdgeKH==2?SampleKH.Z-3880.:4400.-SampleKH.Z;
                    });
                }
                bool CompleteKH=true;
                for(int NKh:MatchedKH)if(NKh!=2)CompleteKH=false;
                if(CompleteKH)Indices=MoveTemp(KeptKH);
            }
#else
    // A small, freely designed relief of the peninsula, seen from the south.
    // The model lives in the foyer mesh. A single solid bounds the entire
    // display case so its fine roof and river details never affect movement.
    void KornhausRelief(){
        Block(1926.5,-700,4045,68.5,140,121);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Box(WalnutSeat,1862,1995,-837,-563,3924,4011);
        Box(Oak,1858,1995,-840,-560,4011,4018);
        Box(Linen,1861,1993,-837,-563,4018,4019);
        Box(WalnutSeat,1858,1995,-840,-560,4158,4166);
        Box(Pine,1991,1995,-840,-560,4018,4158);
        Box(LitShade,1870,1876,-825,-575,4156,4158);
        for(double D:{-837.,-563.}){
            Box(Brass,1859,1864,D-2,D+2,4018,4158);
            Box(Brass,1864,1991,D-2,D+2,4018,4020);
        }
        for(double H:{4015.,4159.})Box(Brass,1857,1859,-840,-560,H,H+2);
        // Cut-paper skyline over the model. The disk faces the visitor.
        Rod(Brass,V(1991,-614,4110),V(1990,-614,4110),25.,24);
        const double Profile[]={59,68,42,76,67,94,66,82,43,67,54,60,39};
        for(int I=0;I<12;++I){
            const double L=-838.+I*23.,R=L+23.,A=4019.+Profile[I],B=4019.+Profile[I+1];
            Face(Grey,V(1989,L,4019),V(1989,R,4019),V(1989,R,B),V(1989,L,A),-V::ForwardVector);
            Face(Chalk,V(1988,L,A),V(1988,R,B),V(1988,R,B-6),V(1988,L,A-3),-V::ForwardVector);
        }
        // Follow the playable Aare, continuing upstream from the weir
        // towards Marzili. Compress depth to fit the 1.37 m cabinet.
        auto RiverPoint=[](V P){return V(1907.-P.Y/650.,-700.+P.X/510.,4019.4);};
        const auto& Bend=SLRegion::Aare::Main;
        V Prev=RiverPoint(Bend[0]),Across(1.,0.,0.);
        auto Reach=[&](V P){
            const V Next=RiverPoint(P);
            const V Cross=V(Next.Y-Prev.Y,Prev.X-Next.X,0).GetSafeNormal2D();
            Face(Pine,Prev-Across*5,Prev+Across*5,Next+Cross*5,Next-Cross*5,V::UpVector);
            for(double Side:{-5.,5.}){
                const V A=Prev+Across*Side,B=Next+Cross*Side;
                Face(Brass,A,B,B+V::UpVector,A+V::UpVector,(Across+Cross)*Side);
            }
            Prev=Next;Across=Cross;
        };
        for(int I=1;I<int(UE_ARRAY_COUNT(Bend));++I)Reach(Bend[I]);
        for(const V& P:SLRegion::Aare::Upper)if(P.X<=-24500 && P.Y<=25500)Reach(P);
        for(double D:{-756.,-742.}){
            const double U=D< -750.?1967.:1893.;
            Box(Brass,U-15,U+15,D-2,D+2,4024,4025);
            for(double Side:{-13.,13.})Box(Bronze,U+Side-1,U+Side+1,D-1,D+1,4019,4024);
        }
        Box(Brass,1940,1944,-612,-579,4024,4025);
        for(double D:{-609.,-582.})Box(Bronze,1941,1943,D-1,D+1,4019,4024);
        // Terraced houses, the clock gate, parliament dome and cathedral.
        auto Gable=[&](double U,double D,double W,double H,int Roof){
            const double L=D-W,R=D+W,Z=4019.+H;
            Box(AgedLime,U-5,U+5,L,R,4019,Z);
            for(double S:{-1.,1.}){
                const V E(U+S*5.6,L,Z),F(U,L+1,Z+4),Run(0,2*W,0);
                Face(Roof,E,E+Run,F+Run-V(0,2,0),F,V(S,0,1));
                const double Y=D+S*W;
                Face(Roof,V(U-5.6,Y,Z),V(U+5.6,Y,Z),V(U+.2,Y-S,Z+4),V(U-.2,Y-S,Z+4),V(0,S,1));
            }
        };
        for(int I=0;I<15;++I){
            const double D=-802.+I*13.;
            Gable(1945,D,6.1,9.+I%4,I%2?Oak:Oxblood);
            if(I==5 || I>9)Gable(1923,D,6.1,7.+I%3,Vermilion);
        }
        Gable(1932,-751,6,22,Oxblood);
        Rod(Brass,V(1927,-751,4034),V(1926,-751,4034),4.,16);
        Box(Graphite,1925.6,1926,-751.3,-750.7,4033,4037);
        Box(Graphite,1925.6,1926,-751,-749,4033.7,4034.3);
        Box(Chalk,1905,1919,-831,-786,4019,4032);
        for(int K=0;K<5;++K)
            Rod(Pine,V(1912,-808,4032+K*2),V(1912,-808,4034+K*2),9.-K*K*.42,14);
        Rod(Brass,V(1912,-808,4042),V(1912,-808,4046),1.,6);
        Gable(1920,-698,12,15,Graphite);
        Box(Chalk,1914,1926,-722,-710,4019,4048);
        for(int K=0;K<8;++K){
            auto Peak=[&](int N,double T){
                const double Angle=PI*N*.25;
                return V(1920+T*6*FMath::Cos(Angle),-716+T*6*FMath::Sin(Angle),4079-T*31);
            };
            Face(Graphite,Peak(K,1),Peak(K+1,1),Peak(K+1,.02),Peak(K,.02),V::UpVector);
        }
        Rod(Brass,V(1920,-716,4078),V(1920,-716,4083),.65,6);
    }

    // Both open doors flank a closed window. Read the two enamel plaques
    // from the pavement, even when a passing tram masks the overhead signs.
    void KornhausPlaques(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        for(double Side:{-1.,1.}){
            const double U=2337.+Side*315.5;
            Box(Brass,U-31,U+31,66,69,3984,4078);
            Box(Side<0?Pine:Oxblood,U-29,U+29,69,70,3986,4076);
            auto Stroke=[&](double X,double Y,double A,double B){
                const double L=FMath::Max(1.,FMath::Sqrt((A-X)*(A-X)+(B-Y)*(B-Y)));
                const V Offset=V(Y-B,0,A-X)*(1.5/L);
                const V P(U+X,71,3984+Y),Q(U+A,71,3984+B);
                Face(Chalk,P+Offset,Q+Offset,Q-Offset,P-Offset,V::RightVector);
            };
            Stroke(-18,17,18,17);
            for(double Dir:{-1.,1.})Stroke(6*Side,17+10*Dir,18*Side,17);
            if(Side<0){
                Stroke(-21,53,0,74);Stroke(0,74,21,53);
                for(double X:{-14.,0.,14.})Stroke(X,39,X,57);
                Stroke(-19,38,19,38);
            }else{
                Stroke(-14,72,14,72);
                for(double S:{-1.,1.}){
                    Stroke(S*14,72,S*11,56);
                    Stroke(S*11,56,0,50);
                }
                Stroke(0,50,0,37);Stroke(-10,37,10,37);
            }
        }
    }

    void KornhausFoyer(){
        Frame(V(-33792,-21827,0),V(-32533,-27624,0));
        // Use the same solids offline and on the server. The survey peaks
        // below 3921. Leave two entrances on each side of the cross wall.
        auto SolidKH=[&](int Id,double L,double R,double Back,double Front,double Bottom,double Top){
            Box(Id,L,R,Back,Front,Bottom,Top);
            Block((L+R)*.5,(Back+Front)*.5,(Bottom+Top)*.5,(R-L)*.5,(Front-Back)*.5,(Top-Bottom)*.5);
        };
        SolidKH(HonedLimestone,112,5816,-1400,40,3860,3924);
        SolidKH(AgedLime,112,5816,-1432,-1388,3924,4430);
        SolidKH(AgedLime,92,135,-1400,-33,3924,4430);
        SolidKH(AgedLime,5798,5836,-1400,-33,3924,4430);
        SolidKH(AgedLime,112,5816,-1400,-45,4418,4440);
        SolidKH(WarmAshlar,1995,2042,-1390,-34,3924,4418);
        KornhausRelief();
        KornhausPlaques();
        Block(2968,-22,4321,2849,28,114);
        const TCHAR* Tenants[]={TEXT("Kornhausbibliothek"),TEXT("Kornhausforum"),TEXT("Kornhausbibliothek"),
            TEXT("Vinoteca"),TEXT("Kornhaus"),TEXT("Più Ristorante"),TEXT(""),TEXT(""),TEXT("")};
        for(int K=0;K<9;++K){
            const double U=444.+631.*K;
            const bool OpenKH=K==0 || K==2 || K==4 || K==6;
            const double FrontKH=(K>=3 && K<=5)?66.:42.;
            // Recessed doors. The two open leaves park against the reveals.
            if(OpenKH){
                const double Landing=K==4?3898.:3891.;
                SolidKH(GraniteBase,U-207,U+207,98,164,3855,Landing);
                SolidKH(CutStone,U-205,U+205,40,98,3860,3908.);
                for(double D:{40.,98.,164.}){
                    const double H=D==40?3924.:D==98?3908.:Landing;
                    Box(PolishedSill,U-203,U+203,D-5,D+.45,H-.9,H+.16);
                    if(K==2 || K==4)
                        Face(Brass,V(U-112,D-5,H+.4),V(U+112,D-5,H+.4),V(U+112,D-2,H+.4),V(U-112,D-2,H+.4),V::UpVector);
                }
                for(double Side:{-1.,1.}){
                    const double A=U+Side*169.,B=U+Side*119.;
                    Block(A,-51,4066,51,7,142);
                    Box(ShopPane,A-46,A+46,-58,-55,3949,4182);
                    Box(WornWood,A-50,A+50,-58,-43,3924,3949);
                    SolidKH(WornWood,B-4,B+4,-161,-51,3924,4184);
                    for(double H:{3941.,4096.,4163.})Box(Oak,B-4.6,B+4.6,-158,-53,H,H+8);
                    Rod(Brass,V(B-Side*8,-141,4004),V(B-Side*8,-141,4051),1.7);
                    for(double H:{4004.,4051.})Rod(Brass,V(B-Side*8,-141,H),V(B,-141,H),1.3);
                }
                Box(Graphite,U-105,U+105,-189,-71,3924,3924.45);
                for(int J=0;J<17;++J)Box(Lead,U-104,U+104,-186+J*7.,-185+J*7.,3924.45,3924.64);
            }else{
                Block(U,-51,4066,220,6,142);
                Box(ShopPane,U-218,U+218,-57,-55,3956,4183);
                Box(GraniteBase,U-219,U+219,-59,FrontKH+4,3894,3956);
                Box(PolishedSill,U-220,U+220,-69,FrontKH+9,3956,3962);
                for(double D:{-110.,0.,110.})Box(Forged,U+D-2,U+D+2,-63,-47,3958,4184);
            }
            for(double D:{-218.,218.})Box(Forged,U+D-4,U+D+4,-65,-43,3924,4186);
            Box(Bronze,U-220,U+220,-63,-40,4182,4191);
            // A segmented fanlight follows each voussoir, leaving the lower view clear.
            for(int J=0;J<18;++J){
                auto AtRim=[&](int N){const double T=PI*N/18.;return V(U-219.*FMath::Cos(T),-55.,4184.+213.*FMath::Sin(T));};
                const V A=AtRim(J),B=AtRim(J+1),H(U,-55.,4184.);
                Face(ClearPane,A,B,H+(B-H)*.001,H+(A-H)*.001,V::RightVector);
                Rod(Bronze,A,B,2.75,5);
                if(J%3==0 && J>0)Rod(Brass,H,A,1.25,5);
            }
            if(K<6)Letter(Tenants[K],V(U,9,4241),K==4?40:28,FColor(247,240,221));
        }
        // Longitudinal arcade with a sequence of plaster barrel vaults and
        // shallow transverse stone ribs, kept clear of the ground-floor path.
        for(int K=0;K<9;++K){
            const double U=444.+631.*K;
            auto Vault=[&](int J,double Y,double R){
                const double A=PI*J/12.;
                return V(U-315.5*FMath::Cos(A),Y,4223.+R*FMath::Sin(A));
            };
            for(int J=0;J<12;++J){
                Face(AgedLime,Vault(J,-1389,192),Vault(J+1,-1389,192),Vault(J+1,-57,192),Vault(J,-57,192),-V::UpVector);
                for(double D:{-1338.,-753.,-130.}){
                    Face(CutStone,Vault(J,D,173),Vault(J+1,D,173),Vault(J+1,D+29,173),Vault(J,D+29,173),-V::UpVector);
                    for(double L:{D,D+29.})
                        Face(WarmAshlar,Vault(J,L,173),Vault(J+1,L,173),Vault(J+1,L,192),Vault(J,L,192),V(0,L==D?-1:1,0));
                }
            }
            if(K!=2 && K<8){
                const double X=U+315.5;
                SolidKH(WarmAshlar,X-38,X+38,-778,-693,3924,4230);
                Box(GraniteBase,X-43,X+43,-783,-688,3924,3966);
                Box(CutStone,X-49,X+49,-789,-682,4196,4225);
                Box(PolishedSill,X-53,X+53,-793,-678,4213,4220);
                for(int J=0;J<6;++J)Box(Stone,X-38.5,X+38.5,-778.5,-692.5,3970.+J*39.,3971.+J*39.);
                Box(CutStone,X-72,X+72,-117,-53,3924,4231);
            }
            const double H=K<3?4259.:4214.,D=K<3?-665.:-559.;
            Rod(Forged,V(U,D,H+43),V(U,D,4416),1.3);
            Rod(Brass,V(U,D,H+27),V(U,D,H+47),9.,16);
            Rod(LitShade,V(U,D,H+29),V(U,D,H),21.,20);
            Rod(Brass,V(U,D,H),V(U,D,H-3),22.,20);
            if(K==1 || K==4 || K==7)Glow(V(U,D,H-15),3660.f,664.f,K<3?3480.f:2820.f,3680.f);
        }
        for(int J=0;J<16;++J){
            const double D=-1370.+J*85.;
            Box(Grey,136,5798,D,D+.55,3924,3924.08);
            for(double U=161.+56.*(J%2);U<5770.;U+=112.)
                Face(Grey,V(U,D,3924.08),V(U+.55,D,3924.08),V(U+.55,D+85,3924.08),V(U,D+85,3924.08),V::UpVector);
        }
        for(double D:{-1000.,-972.,-464.,-436.}){
            Box(GraniteBase,135,5798,D,D+9.,3924.1,3924.21);
            Box(Brass,135,5798,D+9.,D+10.,3924.1,3924.22);
        }
        // Exhibition foyer. The upper floors and basement are not accessible.
        SolidKH(Oak,783,1366,-1131,-1038,3924,4021);
        Box(PolishedSill,775,1374,-1138,-1031,4021,4027);
        for(double U=798;U<1360;U+=17.)Box(WalnutSeat,U,U+5,-1039,-1034,3931,4014);
        Box(Graphite,1047,1118,-1098,-1061,4027,4030);
        Box(Bronze,1076,1085,-1089,-1082,4030,4061);
        Box(Graphite,1044,1122,-1095,-1085,4049,4096);
        for(int J=0;J<4;++J)Box(J%2?Pine:Vermilion,850.+J*31,877.+J*31,-1085,-1044,4027,4029+J*1.6);
        Letter(TEXT("KORNHAUSFORUM"),V(1075,-1347,4188),34,FColor(41,37,34));
        Letter(TEXT("Bibliothek    2. / 3. OG"),V(461,-1343,4158),19,FColor(41,37,34));
        for(double U:{433.,1697.}){
            Box(WornWood,U-131,U+131,-1388,-1367,3924,4133);
            Box(Forged,U-113,U+113,-1367,-1361,3924,4121);
            for(double Side:{-1.,1.}){
                const double X=U+55.*Side;
                Box(Zinc,X-53,X+53,-1361,-1357,3924,4118);
                Box(PolishedSill,X-48,X+48,-1357,-1355,3930,3959);
            }
            Box(Brass,U+136,U+150,-1388,-1360,4021,4051);
            Rod(LitShade,V(U+143,-1360,4041),V(U+143,-1358,4041),3.,14);
        }
        // Small original architectural exhibition, composed at real display scale.
        for(int J=0;J<3;++J){
            const double X=770.+J*296.;
            Box(WornWood,X-107,X+107,-1388,-1368,4018,4151);
            Box(Linen,X-103,X+103,-1368,-1366,4022,4147);
            Box(Pine,X-96,X+96,-1366,-1364,4034,4138);
            for(int M=0;M<8;++M){
                const double A=X-89.+M*22.,H=4064.+((J*7+M*9)%13)*4.;
                Box(M==J+2?Vermilion:Chalk,A,A+20,-1364,-1362,4036,H);
                for(int L=0;L<3;++L)Box(Pine,A+3.+L*5,A+5.+L*5,-1362,-1361,4047,4054);
            }
        }
        // Two benches behind the window. Keep the sightline between the exits.
        for(double D:{-249.,-579.}){
            SolidKH(WalnutSeat,892,1262,D-29,D+29,3955,3970);
            for(double U:{921.,1234.})Box(Forged,U-6,U+6,D-24,D+24,3924,3955);
            for(int J=0;J<5;++J)Box(Oak,891,1263,D-28.+J*11,D-19.+J*11,3970,3971.3);
        }
        // Wine wall and bar with a service lane and an open return at either end.
        SolidKH(WalnutSeat,2265,3566,-1388,-1331,3924,4170);
        for(int J=0;J<6;++J)Box(Oak,2261,3569,-1332,-1293,3947.+J*42,3951.+J*42);
        for(int J=0;J<=10;++J)Box(Oak,2263.+J*130,2268.+J*130,-1332,-1295,3947,4164);
        Box(Brass,2260,3573,-1340,-1291,4163,4169);
        Letter(TEXT("VINOTECA"),V(2910,-1317,4204),31,FColor(222,169,94));
        SolidKH(WalnutSeat,2393,3384,-1092,-998,3924,4034);
        Box(PolishedSill,2381,3396,-1103,-984,4034,4041);
        Box(Brass,2381,3396,-984,-982,4034,4037);
        for(int J=0;J<10;++J){
            const double U=2401.+J*98;
            Box(Oak,U,U+85,-998,-993,3940,4020);
            Box(WalnutSeat,U+4,U+81,-993,-991,3944,4016);
            if(J%3==0)Rod(Brass,V(U+32,-998,3944),V(U+32,-966,3944),2.5);
        }
        Rod(Brass,V(2418,-966,3944),V(3336,-966,3944),2.75);
        // Ground-floor sightlines, aisle and party-wall clearance are independent
        // of optional Fab meshes. Keep server collision even with no renderer.
        for(int K=0;K<4;++K){
            const double U=3690.+K*571.;
            for(double D:{-354.,-1081.}){
                SolidKH(WornWood,U-52,U+52,D-42,D+42,3994,3999);
                Box(WalnutSeat,U-6,U+6,D-6,D+6,3928,3994);
                Box(Graphite,U-26,U+26,D-26,D+26,3924,3928);
                for(double Side:{-1.,1.}){
                    const double A=U+Side*82.;
                    SolidKH(Oxblood,A-23,A+23,D-23,D+23,3960,3970);
                    Box(WalnutSeat,A+Side*20-3,A+Side*20+3,D-21,D+21,3970,4009);
                    for(double E:{-18.,18.})for(double F:{-18.,18.})
                        Box(WornWood,A+E-2,A+E+2,D+F-2,D+F+2,3924,3960);
                }
            }
        }
    }
    // Use the existing restaurant instance batches and their distance culling.
    template<class TPlaceKH>
    void KornhausService(TPlaceKH&& Put){
        Frame(V(-33792,-21827,0),V(-32533,-27624,0));
        const double Heading=Along.Rotation().Yaw;
        for(int J=0;J<5;++J){
            for(int K=0;K<10;++K){
                if((K*7+J*3)%11==0)continue;
                for(int M=0;M<3;++M){
                    Put((J+K*2+M)%3,V(2298.+130.*K+M*25,-1315.-(M%2)*6,3951.+42.*J),Heading+M*84+J*19,31.+(K+M)%4);
                }
            }
        }
        for(int K=0;K<4;++K)for(double D:{-354.,-1081.}){
            const double U=3690.+K*571.;
            for(double Side:{-1.,1.})Put(3,V(U+Side*30,D,3999.2),Heading+90*Side,26.);
            Put(K%2?4:5,V(U,D+25,3999.2),Heading+K*31,12.);
        }
        Put(6,V(1229,-1081,4027.2),Heading+11,35.);
        Put(5,V(3300,-1048,4041.2),Heading+3,16.);
        Put(0,V(3182,-1059,4041.2),Heading-21,31.);
        Put(2,V(3201,-1042,4041.2),Heading+47,33.);
        for(double U:{1780.,2580.,3650.,5690.})Put(7,V(U,-1240,3924.1),Heading+U,104.);
    }

    void KornhausTerrasse(){
        const V StartKH(-33792,-21827,0),EndKH(-32533,-27624,0);
        // The first three bays are kept clear for the foyer queue. Red square
        // canopies and plants start at the vinoteca, away from the tramway.
        for(double U:{2303.,3228.,3815.,4630.,5180.}){
            Frame(StartKH,EndKH);
            const V SeatKH=At(V(U,393,3875));
            const V Drift=Along*78.;
            Bistro(SeatKH-Drift,-78,false);
            Bistro(SeatKH+Drift,102,false);
            Bistro(SeatKH,12,true);
            if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)continue;
            Rod(Zinc,V(0,0,74),V(0,0,279),2.4);
            for(int J=0;J<4;++J){
                const FRotator Turn(0,90.*J,0);
                auto Canopy=[&](double S,double T){return Turn.RotateVector(V(169.*T,169.*S*T,275.-T*(39.+12.*S*S)));};
                for(int M=0;M<6;++M){
                    const double A=(M-3.)/3.,B=(M-2.)/3.;
                    const V L=Canopy(A,1.),R=Canopy(B,1.),P=Canopy(A,.01),Q=Canopy(B,.01);
                    Face(Vermilion,L,R,Q,P,V::UpVector);
                    const V Off(0,0,-1);
                    Face(Oxblood,L+Off,R+Off,Q+Off,P+Off,-V::UpVector);
                    Face(Vermilion,L,R,R-V(0,0,10),L-V(0,0,10),Turn.Vector());
                    if(M%3==0)Rod(Lead,L+Off,P+Off,1.2,5);
                }
            }
            Rod(Brass,V(0,0,274),V(0,0,280),5.,14);
        }
        Frame(StartKH,EndKH);
        for(int K=0;K<8;++K){
            const double U=759.5+631.*K,D=(K>=2 && K<=5)?66.:42.;
            Box(PolishedSill,U-90,U+90,-12,D+5,3958,3968);
            Box(GraniteBase,U-90,U+90,-10,D+2,3852,3958);
            Patina(K%2?TEXT("WaterStain_02"):TEXT("RisingDamp_01"),V(U+9,D+2.2,3933),102,56,1,.37);
            if(K<2)continue;
            // Leave a continuous aisle between the foyer and wine bar steps.
            const double Y=K==2?354.:K%2?550.:213.;
            Origin.Z=3870.;
            const double Z=Origin.Z+Grade(U,Y);
            Origin.Z=0.;
            Block(U,Y,Z+31,30,30,32);
            Rod(K%2?Terracotta:Graphite,V(U,Y,Z-4),V(U,Y,Z+58),34.,18);
            Rod(K%2?KilnRed:Forged,V(U,Y,Z+52),V(U,Y,Z+61),38.,18);
            Rod(Recess,V(U,Y,Z+61),V(U,Y,Z+62),33.,18);
            FRandomStream CrownKH(2198+K*41);
            const double Height=K%2?110.:76.;
            for(int J=0;J<11;++J){
                const double A=J*2.399963,Length=Height*CrownKH.FRandRange(.64f,1.25f);
                const V Dir(FMath::Cos(A),FMath::Sin(A),0),Root(U,Y,Z+60);
                const V Tip=Root+Dir*CrownKH.FRandRange(20.f,51.f)+V(0,0,Length);
                Rod(WornWood,Root+Dir*6,Tip,1.18,5);
                for(int L=0;L<13;++L){
                    const V Base=FMath::Lerp(Root,Tip,.31+.056*L);
                    const V Leaf=FRotator(0,J*117.+L*137.,0).Vector();
                    const V Mid=Base+Leaf*12.+V(0,0,7.),End=Mid+Leaf*11.+V(0,0,3.);
                    const V Curl(-Leaf.Y*4.,Leaf.X*4.,2.);
                    Face((J+L)%3?Thyme:Myrtle,Base,Mid+Curl,End,Mid-Curl,V::UpVector);
                    Face(Pine,Base,Mid-Curl,End,Mid+Curl,-V::UpVector);
                }
            }
        }
        // Bike hoops and two parked cycles at the north end of the pavement.
        Origin.Z=3880.;
        for(int J=0;J<4;++J){
            const double U=4612.+J*290.,Y=802.;
            const double G=Grade(U,Y),H=Grade(U+118,Y);
            Rod(Zinc,V(U,Y,G-3),V(U,Y,G+77),2.6);
            Rod(Zinc,V(U,Y,G+77),V(U+118,Y,H+77),2.6);
            Rod(Zinc,V(U+118,Y,H+77),V(U+118,Y,H-3),2.6);
            if(J!=2)Cycle(U+4,Y+(J%2?17:-16),J?Pine:Oxblood);
            Block(U+58,Y,(G+H)*.5+39,60,J!=2?22:4,39);
        }
        Origin.Z=0.;
    }
#endif
