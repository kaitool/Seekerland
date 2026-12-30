// Laeuferplatz. Original relief and profiles based on the municipal inventory,
// public views of the runner and bear, and the measured slope at the fountain.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==-578. && ((Site-FVector(44093.5,-34880.,0)).SizeSquared2D()<4. ||
                               (Site-FVector(44542.,-34609.,0)).SizeSquared2D()<4.))continue;
#elif defined(SL_QUARTIER_PORTAL)
            // Smooth out the scan of the basin and the roots on the cobbles.
            // The terrace stops before the drop to the river. No bank vertices move.
            if(S==0 && X==37800 && Y==-37800){
                const FVector Walk=FVector(643,766,0).GetSafeNormal();
                const FVector Front(-Walk.Y,Walk.X,0);
                for(int J=0;J<P.Num();++J){
                    const FVector D=P[J]+FVector(X-44993,Y+33237,0.);
                    const double U=D|Walk,H=D|Front;
                    if(FMath::Abs(U)>=628. || H<=-430. || H>=440. || P[J].Z<=320. || P[J].Z>=429.)continue;
                    P[J].Z=362.+.011*U+.012*H;
                    Normals[J]=(FVector::UpVector-.011*Walk-.012*Front).GetSafeNormal();
                    Tangents[J]=FProcMeshTangent(FVector::CrossProduct(FVector::RightVector,Normals[J]).GetSafeNormal(),false);
                }
            }
#else
    void Laeuferbrunnen(){
        Frame(V(44993,-33237,362),V(45636,-32471,362));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Up=V::UpVector;
        auto Oval=[](double J,double X,double Y,double Z){
            const double T=J*PI/20.;
            // Full shoulders and a flatter central reach than an ellipse.
            const double S=FMath::Sin(T),C=FMath::Cos(T);
            return V(X*C*(1.+.23*S*S),Y*S*(1.+.17*C*C),Z);
        };
        for(int J=0;J<40;++J){
            const V A=Oval(J,222,111,16),B=Oval(J+1,222,111,16);
            Face(Slate,A,B,V(0,0,16)+.0001*(B-16.*Up),V(0,0,16)+.0001*(A-16.*Up),Up);
            Face(Slate,A,B,B-26.*Up,A-26.*Up,A+B-32.*Up);
        }
        Block(0,0,56,121,78,40);
        Block(0,0,56,167,54,40);
        Block(0,0,56,186,31,40);
        Block(0,0,164,36,36,80);
        Block(0,0,325,32,26,87);
        Block(405,0,21,26,148,27);
        // Pairs of slack chains on three sides. Leave a passage at each end.
        auto Fence=[&](V A,V M,V B){
            for(const V& P:{A,M,B}){
                Block(P.X,P.Y,P.Z+27,10,10,38);
                if(!Draw)continue;
                Rod(GraniteBase,P-11.*Up,P+59.*Up,10.8,16);
                Rod(HonedLimestone,P+59.*Up,P+63.*Up,9.3,16);
                for(int I=0;I<8;++I){
                    auto Eye=[&](double J){return P+V(0,5*FMath::Cos(J*PI/4.),66+6*FMath::Sin(J*PI/4.));};
                    Rod(Forged,Eye(I),Eye(I+1),1.35,5);
                }
            }
            if(!Draw)return;
            for(const V& Q:{A,B})for(int J=0;J<17;++J){
                auto Link=[&](double T){return FMath::Lerp(M,Q,T)+Up*(66.-92.*T*(1.-T));};
                Rod(Forged,Link(J/17.),Link((J+1)/17.),J%2?1.3:1.8,5);
            }
        };
        Fence(V(390,330,8.4),V(519,330,9.67),V(655,330,12.02));
        Fence(V(411,-323,-7.89),V(532,-323,-1.06),V(655,-323,-8.65));
        Fence(V(-539,-177,-8.05),V(-539,13,-5.92),V(-539,214,-4.76));
        struct FBarrel {double X,D,G;};
        const FBarrel Tubs[]={{98,146,333},{341,78,324},{578,86,342},{926,139,353}};
        const V LeftEnd(43963,-34959,0),RightEnd(44860,-34417,0);
        Frame(LeftEnd,RightEnd);
        for(const auto& T:Tubs)Block(T.X,T.D,T.G+35,27,27,43);
        Block(460,36,331,71,21,12);
        if(!Draw)return;
        Frame(V(44993,-33237,362),V(45636,-32471,362));
        // Two concentric rows change the direction of the surrounding paving.
        auto Settle=[&](double J,double X,double Y,double Offset){
            V P=Oval(J,X,Y,0);
            P.Z=.011*P.X+.012*P.Y+Offset;
            return P;
        };
        for(int I=0;I<2;++I)for(int J=0;J<80;++J){
            const double X=222.+I*22.,Y=111.+I*22.;
            const double L=J*.5+I*.25,R=L+.482,Z=2.41+.09*(J%3);
            Face((J+4*I)%7?CutStone:GraniteBase,Settle(L,X,Y,Z),Settle(R,X,Y,Z),
                Settle(R,X+21.,Y+21.,Z),Settle(L,X+21.,Y+21.,Z),Up);
        }
        // Support blocks, the ribbed volutes and the central plinth.
        Box(GraniteBase,-29,29,-31,31,16,74);
        for(double S:{-1.,1.}){
            const double X=88*S;
            Box(HonedLimestone,X-16,X+16,-56,56,16,28);
            Box(CutStone,X-12,X+12,-51,51,28,48);
            Box(HonedLimestone,X-14,X+14,-53,53,35,40);
            for(double D:{-1.,1.})for(double U:{-8.,0.,8.}){
                auto Rib=[&](double T){return V(X+U+4*S*T,D*(49.+28.*T*T),39.+48.*T);};
                for(int I=0;I<4;++I)Rod(CutStone,Rib(I*.25),Rib((I+1)*.25),4.5,7);
            }
        }
        auto Lip=[&](int Id,double X,double Y,double Z,double U,double W,double H){
            for(int J=0;J<40;++J){
                const V A=Oval(J,X,Y,Z),B=Oval(J+1,X,Y,Z),C=Oval(J+1,U,W,H),D=Oval(J,U,W,H);
                Face(Id,A,B,C,D,(B-A)^(D-A));
            }
        };
        Lip(GraniteBase,.1,.1,42,114,39,42);
        Lip(GraniteBase,114,39,42,145,58,53);
        Lip(CutStone,145,58,53,169,74,70);
        Lip(HonedLimestone,169,74,70,184,85,90);
        Lip(CutStone,184,85,90,190,90,92);
        Lip(HonedLimestone,190,90,92,188,88,99);
        Lip(HonedLimestone,188,88,99,167,71,99);
        Lip(PolishedSill,167,71,99,165,69,86);
        Lip(DeepGlass,165.6,69.6,89.,.2,.1,89.);
        Lip(ShopPane,165.9,69.9,90.,.2,.1,90.);
        // Square shaft, drip moulding and two spouts with arcing jets.
        Box(HonedLimestone,-34,34,-34,34,73,214);
        Box(CutStone,-39,39,-39,39,211,217);
        Box(GraniteBase,-43,43,-43,43,217,221);
        Box(CutStone,-47,47,-47,47,221,226);
        Box(HonedLimestone,-39,39,-39,39,226,233);
        Patina(TEXT("WaterStain_03"),V(0,34,184),64.,69.,1,.52);
        Patina(TEXT("WaterStain_01"),V(-9,34,112),49.,52.,2,.38);
        Wear(V(8,34,178),true,38.);
        Wear(V(-15,52,16.1),false,38.);
        for(double S:{-1.,1.}){
            Rod(Bronze,V(33*S,0,144),V(38*S,0,144),6,16);
            Rod(Forged,V(36*S,0,144),V(81*S,0,144),2.7,8);
            Rod(Bronze,V(79*S,0,144),V(82*S,0,144),3.6,16);
            for(double D:{-10.,10.})Rod(Forged,V(S*160,D,98),V(S*34,D,98),1.5,7);
            auto Stream=[&](double T){return V(S*(82.+24.*T),0,144.-54.*T*T);};
            for(int I=0;I<9;++I)Rod(ClearPane,Stream(I/9.),Stream((I+1)/9.),.82-.046*I,5);
            for(int I=0;I<13;++I){
                const V C=Stream(1.)+.33*Up;
                Face(I%5?Glass:Alloy,C+Oval(I*2,8,8,0),C+Oval(I*2+2,8,8,0),C+Oval(I*2+2,8.8,8.8,0),C+Oval(I*2,8.8,8.8,0),Up);
            }
        }

        // Low slatted seat on the river side. The seat and collision are level.
        for(double D:{-115.,115.})Box(Concrete,383,427,D-10,D+10,-6,43);
        for(int J=0;J<6;++J){
            const double X=380+8.5*J;
            Box(J==1?WornWood:WalnutSeat,X,X+7.8,-150,150,43,48);
            for(double D:{-115.,115.})Rod(Forged,V(X+3.9,D,47.9),V(X+3.9,D,48.35),.74,6);
        }
        // The polychrome messenger group is a fixed architectural carving.
        // Each section gives a contour along the silhouette.
        const V Feet(0,0,245);
        struct FRelief {double X,Y,Z,U,W;};
        auto Carve=[&](int Left,int Right,std::initializer_list<FRelief> Rows,int N=10,double Flute=0.){
            const FRelief* P=Rows.begin();
            auto Sample=[&](const FRelief& Q,int J){
                const double T=2.*PI*J/N;
                const double R=1.+Flute*FMath::Cos(10.*T+Q.Z*.073);
                return Feet+V(Q.X+Q.U*R*FMath::Cos(T),Q.Y+Q.W*R*FMath::Sin(T),Q.Z);
            };
            for(const FRelief* Q=P+1;Q!=Rows.end();++P,++Q){
                for(int J=0;J<N;++J){
                    const V A=Sample(*P,J),B=Sample(*P,J+1),C=Sample(*Q,J+1),D=Sample(*Q,J);
                    const bool Dark=J>=N/4 && J<3*N/4;
                    Face(Dark?Left:Right,A,B,C,D,(B-A)^(D-A));
                }
            }
        };
        // One boot steps out beside the bear. The other twists behind the knee.
        Carve(Lead,Lead,{{0,0,-13,47,41},{2,1,-7,44,40},{3,0,1,39,37},{1,0,2,.1,.1}},16);
        Carve(Forged,Forged,{{5,28,1,6,12},{4,26,6,7,13},{3,20,11,5,6},{-7,15,35,8,8},
            {-10,15,46,6,7},{-10,16,52,7,8},{-11,12,63,10,11},{-11,4,84,12,13},{-8,2,97,11,13}},14);
        Carve(Oxblood,Oxblood,{{-5,-20,1,8,12},{-7,-21,6,7,12},{-12,-23,11,5,6},
            {-5,-17,33,9,9},{5,-10,48,7,8},{9,-6,64,10,11},{11,-4,83,12,12},{9,-4,98,11,12}},14);
        Carve(RedMetal,RedMetal,{{-10,15,45,7,8},{-10,15,49,7,8}});
        for(double S:{-1.,1.}){
            Rod(Chalk,Feet+V(-11,23.4,69),Feet+V(-11+6*S,21.5,65),.74,5);
            Rod(Chalk,Feet+V(-11,23.1,69),Feet+V(-11,22,69+8*S),.8,5);
        }
        // Split-colour pleated doublet, slung coat, belt and breast enamel.
        Carve(Graphite,Oxblood,{{0,0,87,23,16},{-1,0,93,23,16},{-1,0,109,17,12},
            {-2,0,116,17,13},{-2,0,133,24,16},{-3,0,143,25,14},{-4,0,150,11,10}},32,.083);
        Carve(Forged,Forged,{{-25,-6,63,4,10},{-28,-6,86,5,13},{-29,-4,108,7,11},
            {-21,-5,141,7,8}},20,.12);
        Carve(WalnutSeat,WalnutSeat,{{-1,0,106,19,14},{-1,0,109,19,14}},16);
        Rod(Brass,Feet+V(-2,14,107),Feet+V(-2,16,107),2,14);
        Face(RailBlue,Feet+V(-18,13,143),Feet+V(10,14,147),Feet+V(-2,17,118),Feet+V(-4,17,118),V::RightVector);
        Rod(Brass,Feet+V(14,12,134),Feet+V(14,16,134),4.4,16);
        Rod(RedMetal,Feet+V(14,16,134),Feet+V(14,16.6,134),3.2,14);
        // Gathered sleeves, gloved sword hand, stave resting on the right shoulder.
        Carve(Forged,Forged,{{20,14,92,5,6},{24,12,106,7,7},{33,4,120,8,9},{34,4,126,8,9}},12);
        Carve(Oxblood,Oxblood,{{34,3,124,8,10},{29,1,138,10,10},{21,0,146,9,8},{14,0,148,3,4}},16);
        Carve(Oxblood,Oxblood,{{-29,6,104,6,7},{-29,10,112,8,10},{-27,16,130,6,7},{-22,17,140,6,7}},16,.102);
        Carve(Forged,Forged,{{-29,4,108,7,8},{-25,0,133,8,9},{-20,0,144,9,9}});
        Rod(Brass,Feet+V(14,19,104),Feet+V(25,10,82),2.3,8);
        Rod(Brass,Feet+V(17,9,82),Feet+V(31,12,88),1.9,7);
        Rod(Oak,Feet+V(-15,-31,151),Feet+V(-29,64,138),1.8,8);
        Carve(Lime,Lime,{{21,16,90,3,4},{19,17,96,6,5},{19,14,101,5,4}});
        Carve(Lime,Lime,{{-22,19,137,4,5},{-22,18,144,6,6},{-21,16,149,3,5}});
        // Beard and soft beret frame the gilded face.
        Carve(Lime,Lime,{{-5,2,145,7,7},{-5,5,154,9,9},{-5,5,163,10,10},{-5,4,169,9,8}},14);
        Carve(Bronze,Bronze,{{-6,13,148,2,4},{-5,11,152,8,6},{-5,10,156,9,5},{-5,6,158,10,4}},16,.07);
        Carve(Lime,Lime,{{-6,14,157,2,3},{-6,14,159,2.3,4},{-6,13,163,1,2}});
        for(double X:{-10.,-2.})Rod(Bronze,Feet+V(X,12,161),Feet+V(X,15,161),.9,6);
        Carve(Forged,Forged,{{-5,3,166,11,11},{-6,5,169,14,14},{-7,4,174,10,9},{-6,3,175,.1,.1}},16);
        Rod(Oxblood,Feet+V(-15,1,169),Feet+V(-9,7,147),2.2,7);
        // The cub has its own split livery, sword and raised muzzle.
        Carve(Oak,Oak,{{19,12,1,7,8},{18,11,9,5,6},{13,9,21,6,7},{16,9,33,10,9}});
        Carve(Oak,Oak,{{28,6,1,5,6},{30,3,16,4,5},{29,5,32,8,8}});
        Carve(Forged,Oxblood,{{22,7,29,12,11},{23,7,41,10,9},{22,7,58,13,10},{22,8,62,8,8}},12);
        Carve(Oak,Oak,{{22,8,59,8,8},{20,8,66,10,10},{18,10,73,10,9},{16,13,76,8,6},{13,17,79,5,5},{12,19,82,3,3}},12);
        Carve(Oak,Oak,{{31,7,49,6,6},{37,9,55,5,5},{38,10,64,4,5},{33,11,73,4,4},{29,11,76,3,3}});
        Carve(Oak,Oak,{{16,19,38,4,4},{11,16,44,5,5},{9,10,52,5,5},{13,8,59,4,4}});
        Rod(Oak,Feet+V(25,8,74),Feet+V(26,9,78),3,14);
        Rod(Forged,Feet+V(13,17,80),Feet+V(12,19,83),3,14);
        Rod(Brass,Feet+V(7,18,23),Feet+V(19,21,46),1.8,7);

        // Casa Novo, uphill. The narrow window, door and broad arched dining
        // room window have different springs and spans. Keep the original roof.
        Frame(LeftEnd,RightEnd);
        Box(AgedLime,0,1047,-2,7,279,1473);
        Box(Oak,-3,1050,-4,24,1460,1475);
        Box(HonedLimestone,0,1047,7,25,703,715);
        Box(GraniteBase,0,398,7,21,260,373);
        Box(GraniteBase,522,1047,7,21,260,373);
        Box(CutStone,389,531,18,57,305,343);
        for(double X:{195.,460.,796.}){
            const bool Door=X==460.;
            const double R=X>600.?145.:62.,S=X>600.?532.:558.,L=X-R,H=X+R,B=Door?343.:388.;
            Arch(X,19,S,R,64.,10.,703.);
            Box(DeepGlass,L,H,7,11,B,S+64);
            Box(ShopPane,L,H,11,11.4,B,S+64);
            if(!Door){
                Box(PolishedSill,L-10,H+10,11,27,373,388);
                const int N=R>65.?7:3;
                for(int J=1;J<N;++J){
                    const double U=L+2.*R*J/N;
                    Box(Chalk,U-1.4,U+1.4,11,15,B,S);
                }
                for(double Z:{B+36.,B+83.,S})Box(Chalk,L,H,11,15,Z-2,Z+2);
            }else{
                Box(Chalk,L,H,11,17,S-4,S+4);
                for(double U:{L+6,H-6})Box(Chalk,U-6,U+6,11,16,B,S);
                Box(Chalk,L,H,11,16,B,B+19);
                Rod(Brass,V(H-17,20,420),V(H-17,20,478),1.8);
                for(double Z:{422.,476.})Rod(Brass,V(H-17,20,Z),V(H-17,13,Z),1.7);
            }
            for(double U:{L,H})Box(Chalk,U-2,U+2,11,19,B,S);
        }
        const double Piers[][2]={{0.,133.},{257.,398.},{522.,651.},{941.,1047.}};
        for(const auto& G:Piers){
            Box(Stone,G[0],G[1],7,19,373,703);
            for(double Z:{397.,460.,511.})Box(GraniteBase,G[0],G[1],19,19.55,Z,Z+1);
        }
        Letter(TEXT("CASA NOVO"),V(460,30,666),37.,FColor(250,208,108));
        Letter(TEXT("RESTAURANTE"),V(460,30,639),13.,FColor(65,46,38));
        Box(RailBlue,351,382,19,24,482,505);
        Letter(TEXT("6"),V(366,25,493),18.,FColor::White);
        Box(WalnutSeat,548,622,19,30,466,550);
        Box(Linen,553,617,30,31,472,544);
        for(int I=0;I<7;++I)Box(Bronze,561,603+(I%3)*3,31,31.5,480+8*I,480.85+8*I);
        for(int J=0;J<2;++J)for(int K=0;K<5;++K){
            const double Z=766.+330.*J,X=105.+209.*K;
            Box(CutStone,X-60,X+60,7,24,Z-12,Z);
            Box((J+K)%3?Glass:DeepGlass,X-52,X+52,7,10,Z,Z+184);
            for(double A:{-53.,0.,53.})Box(Chalk,X+A-2,X+A+2,10,15,Z,Z+184);
            for(double H:{0.,59.,122.,182.})Box(Chalk,X-55,X+55,10,15,Z+H,Z+H+3);
            for(double D:{-1.,1.}){
                const double U=X+D*80.;
                Box(Myrtle,U-23,U+23,7,12,Z,Z+184);
                Box(Louvres,U-19,U+19,12,13,Z+7,Z+178);
                for(double H:{27.,153.})Box(Forged,U-19,U+19,13,15,Z+H,Z+H+2);
            }
        }
        for(double X:{16.,1032.}){
            Rod(Zinc,V(X,29,288),V(X,29,1467),5,10);
            for(double Z:{468.,685.,972.,1266.})Rod(Graphite,V(X,29,Z),V(X,29,Z+6),6,10);
        }
        Patina(TEXT("WaterStain_03"),V(67,19,489),92.,247.,1,.56);
        Patina(TEXT("WaterStain_01"),V(961,7,851),136.,265.,1,.45);
        Patina(TEXT("WaterStain_01"),V(285,7,1108),172.,411.,2,.26);
        Wear(V(580,19,385),true,78.);
        Wear(V(765,24,386),true,35.,true);
        // Staves of the two pale casks by the door and darker roadside tubs.
        for(const auto& T:Tubs){
            const V Base(T.X,T.D,T.G);
            auto Stave=[&](double J,double Z,double R){
                return Base+V(R*FMath::Cos(J*PI/9.),R*FMath::Sin(J*PI/9.),Z);
            };
            auto Band=[&](int Id,double A,double Z,double R,double W,bool Split){
                for(int J=0;J<18;++J){
                    const double K=J+(Split?.964:1.);
                    Face(Split && J%4==1?WornWood:Id,Stave(J,A,R),Stave(K,A,R),Stave(K,Z,W),Stave(J,Z,W),Stave(J,0,R)-Base);
                }
            };
            const int Timber=T.D<100.?Canvas:WalnutSeat;
            Band(Timber,-7,38,28,34,true);
            Band(Timber,38,81,34,28,true);
            Band(Lead,7,10,31,31.5,false);
            Band(Lead,35,39,34.5,34.5,false);
            Band(Lead,71,75,30.1,29.8,false);
            Rod(Recess,Base+70.*Up,Base+80.*Up,28,18);
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                         Base+77.*Up,T.D<100.?95.:157.,T.X,109.);
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                         Base+V(11,7,78),31.,T.D,48.);
        }
    }
#endif
