    // Restaurant Sueder, Weissensteinstrasse 61. Two retained street
    // alignments, a single dining room and the original hipped roof.
    void Sueder(){
        const V Corner(-179628,88938,0),South(-179055,89688,0),West(-179132,88162,0);
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Panel=[&](int M,double L,double R,double D,double Z,double H){
            Face(M,V(L,D,Z),V(R,D,Z),V(R,D,H),V(L,D,H),V::RightVector);
        };
        auto Portals=[&](bool Main){
            if(Main)Frame(Corner,South);else Frame(West,Corner);
            const double C=Main?515.:460.,L=Main?0.:147.,R=Main?944.:803.;
            const double W=Main?1065.:922.;
            Box(Stone,L,R,-16,0,4271,4634);
            Box(Stone,L,R,-16,0,4890,Main?5769:5883);
            // Side lights are real panes. Only the oak doorway opens.
            for(double S:{-1.,1.}){
                const double X=C+S*(Main?313.:214.);
                Block(X,-7,4760,104,11,132);
                Box(Stone,X-103,X+103,-16,0,4634,4691);
                Box(Stone,FMath::Min(X-S*102,C+S*81),FMath::Max(X-S*102,C+S*81),-16,0,4634,4890);
                if(S<0 && X-102>L)Box(Stone,L,X-102,-16,0,4634,4890);
                if(S>0 && X+102<R)Box(Stone,X+102,R,-16,0,4634,4890);
            }
            const int Steps=Main?3:4,Pitch=Main?16:19;
            for(int J=0;J<Steps;++J){
                const double Z=4634-J*Pitch,T=98+34*J;
                auto Arc=[&](int N,double Radius){
                    return V(C+Radius*FMath::Cos(PI*N/20.),Radius*FMath::Sin(PI*N/20.),Z);
                };
                for(int K=0;K<20;++K){
                    const V A=Arc(K,T),B=Arc(K+1,T),Down(0,0,J+1==Steps?48:Pitch);
                    Face(Stone,A,B,Arc(K+1,J?T-34:.1),Arc(K,J?T-34:.1),V::UpVector);
                    Face(Stone,A,B,B-Down,A-Down,A-V(C,0,Z));
                    if(Draw)Rod(PolishedSill,A,B,1.4,5);
                }
            }
            for(int J=0;J<(Main?3:5);++J){
                const double FrontPot[]={35,370,1010},SidePot[]={39,174,286,673,839};
                Block(Main?FrontPot[J]:SidePot[J],139,Main?4602:4581,23,23,35);
            }
            if(!Draw)return;
            PlasterSkin(PaintedPlaster,0,W,5,4890,5688,4930);
            Panel(PaleStone,0,W,7,4522,4634);
            Box(CutStone,0,W,0,22,4938,4953);
            Box(WornWood,0,W,0,75,5681,5695);
            Rod(Zinc,V(0,74,5693),V(W,74,5693),6);
            for(double X:{0.,W-42})for(int J=0;J<29;++J)
                Box(CutStone,X,X+42+((J%2)?6:0),1,15,4640+J*36,4675+J*36);
            for(double S:{-1.,1.}){
                const double X=C+S*(Main?313.:214.);
                const double A=X-101,B=X+101;
                PlasterSkin(PaintedPlaster,S<0?B:C+81,S<0?C-81:A,5,4634,4890,4625);
                PlasterSkin(PaintedPlaster,S<0?0.:B,S<0?A:W,5,4634,4890,4625);
                for(double Sign:{-1.,1.})Face(ShopPane,V(A,-4,4691),V(B,-4,4691),
                    V(B,-4,4890),V(A,-4,4890),V(0,Sign,0));
                Panel(Grey,A,B,6,4638,4690);
                Box(PolishedSill,A-17,B+17,-7,27,4685,4693);
                for(double U:{A,B}){
                    Box(CutStone,U-10,U+10,-19,17,4693,4859);
                    Box(RedCedar,U-4,U+4,-20,18,4693,4861);
                }
                for(double U:{X-32,X+32})Box(RedCedar,U-3,U+3,-10,3,4693,4886);
                Box(RedCedar,A,B,-10,4,4818,4826);
                for(double U:{X-64,X,X+64})for(double T:{-1.,1.})
                    Rod(RedCedar,V(U-T*30,-3,4825),V(U+T*30,-3,4851),1.6,5);
                auto Brow=[&](int K){const double U=K/8.-1.;return V(X+U*102,11,4883-32*U*U);};
                for(int K=0;K<16;++K){
                    const V P=Brow(K),Q=Brow(K+1);
                    Face(CutStone,P,Q,V(Q.X,11,4892),V(P.X,11,4892),V::RightVector);
                    Rod(Cap,P,Q,9,6);
                }
                Box(Oak,C+S*79-6,C+S*79+6,-23,12,4634,4891);
                // Two exposed rafters either side of the little tiled door hood.
                const V A0(C,0,4932),B0(C+S*112,0,4878),Edge(0,128,0);
                for(double T:{1.,-1.})Face(T>0?Terracotta:WalnutSeat,A0,B0,B0+Edge,A0+Edge,V(0,0,T));
                Face(Chalk,A0+Edge,B0+Edge,B0+Edge-V(0,0,18),A0+Edge-V(0,0,72),V::RightVector);
                Rod(Oak,A0+Edge,B0+Edge,6);
                Rod(Oak,V(C,128,4860),B0+Edge-V(0,0,18),5);
                Rod(Oak,V(C+S*69,16,4774),V(C+S*69,108,4877),5);
            }
            Box(Oak,C-78,C+78,-23,11,4878,4895);
            // Inward folded oak leaves with a clear central crossing.
            for(double S:{-1.,1.}){
                const double Hinge=C+S*78;
                for(double U:{-1.,1.})
                    Face(ShopPane,V(Hinge,-10,4689),V(Hinge,-92,4689),V(Hinge,-92,4849),V(Hinge,-10,4849),V(U,0,0));
                Box(WalnutSeat,Hinge-3,Hinge+3,-92,-8,4635,4690);
                for(double Y:{-90.,-12.})Box(WalnutSeat,Hinge-4,Hinge+4,Y-3,Y+3,4636,4857);
                Box(Oak,Hinge-4,Hinge+4,-92,-10,4849,4859);
                Rod(Brass,V(Hinge-6*S,-86,4714),V(Hinge-6*S,-86,4758),1.6,5);
            }
            Rod(Brass,V(C,68,4908),V(C,68,4851),2);
            Rod(Honey,V(C,68,4837),V(C,68,4855),11,14);
            Letter(TEXT("der Süder  restaurant"),V(Main?208.:246.,14,4911),16,FColor(66,37,22));
            Rod(Brass,V(C+127,6,4885),V(C+127,161,4885),2.4,6);
            Rod(Graphite,V(C+122,135,4849),V(C+132,135,4849),33,20);
            const double Pots[][3]={{35,4564,1},{370,4579.7,1},{1010,4589.1,1},
                {39,4551.3,0},{174,4553.1,0},{286,4554.8,0},{673,4562.5,0},{839,4567.3,0}};
            for(const auto& Pot:Pots)if(Main==(Pot[2]>0)){
                const V Base(Pot[0],139,Pot[1]-3);
                Rod(Graphite,Base,Base+V(0,0,48),25,16);
                Rod(Zinc,Base+V(0,0,45),Base+V(0,0,49),26,16);
                QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                    Base+V(0,0,42),103.,Pot[0],86.);
            }
            Patina(TEXT("WaterStain_02"),V(C+125,7,4717),45,138,2,.18);
            for(int J=0;J<2;++J)for(int I=0;I<(Main?3:2);++I){
                const double X=Main?190+335*I:205+500*I,Z=5020+338*J;
                const bool Balcony=Main && I==0 && J==1;
                Panel(FactoryGlass,X-57,X+57,10,Z-(Balcony?56:0),Z+194);
                for(double U:{X-57,X,X+57})Panel(PaleStone,U-2,U+2,13,Z-(Balcony?56:0),Z+194);
                Panel(Chalk,X-55,X+55,14,Z+112,Z+116);
                if(!Balcony)for(double S:{-1.,1.}){
                    Box(Pine,X+S*91-27,X+S*91+27,4,17,Z,Z+194);
                    for(int K=0;K<17;++K)Panel(Myrtle,X+S*91-23,X+S*91+23,18,Z+8+K*11,Z+11+K*11);
                }
                Box(CutStone,X-72,X+72,3,21,Z+194,Z+210);
                if(!Balcony)Box(PolishedSill,X-68,X+68,2,23,Z-7,Z);
            }
        };
        Portals(false);Portals(true);
        // The skew end of the room follows the Schwarzenburgstrasse wall.
        const V A(0,0,4634),B(1059,0,4634),C(1059,-855,4634),D(-313,-855,4634),H(0,0,309);
        Face(Stone,A,B,C,D,V::UpVector);Face(Stone,A+H,B+H,C+H,D+H,-V::UpVector);
        Box(Stone,-317,1065,-882,-855,4271,4943);
        Box(Stone,1059,1065,-855,0,4271,4943);
        Box(Stone,1091,1906,-456,-92,4548,4640);
        Box(Stone,1358,1572,-92,-56,4530,4625);
        Box(Stone,1358,1572,-56,-20,4530,4610);
        for(double X:{1254.,1700.})Block(X,-301,4680,98,47,40);
        const V Tables[]={{168,-156,4634},{838,-164,4634},{465,-717,4634},{858,-674,4634}};
        for(const V& Q:Tables)Block(Q.X,Q.Y,4674,105,63,40);
        for(double X:{264.,752.})Block(X,-355,4788,10,10,156);
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        const V Skin(0,0,.65);
        Face(WalnutSeat,A+Skin,B+Skin,C+Skin,D+Skin,V::UpVector);
        Face(Chalk,A+H-Skin,B+H-Skin,C+H-Skin,D+H-Skin,-V::UpVector);
        Box(Chalk,-305,1059,-855,-849,4635,4943);
        Box(WornWood,-305,1059,-849,-839,4635,4794);
        Box(Chalk,1053,1059,-850,0,4635,4943);
        Box(WornWood,1045,1054,-850,0,4635,4794);
        for(int I=0;I<15;++I)Box(WalnutSeat,-290+88*I,-212+88*I,-842,-835,4659,4771);
        Box(WalnutSeat,-287,1057,-853,-822,4794,4804);
        for(double X:{264.,752.}){
            Rod(Oxblood,V(X,-355,4634),V(X,-355,4942),10,14);
            for(double Z:{4635.,4675.,4880.,4920.})Rod(Oak,V(X,-355,Z),V(X,-355,Z+13),16,14);
            Box(WornWood,X-13,X+13,-842,0,4927,4943);
            Glow(V(X,-388,4870),1300,563,3040,2960);
        }
        for(const V& Q:Tables){
            const double X=Q.X,Y=Q.Y;
            Rod(Forged,Q,Q+V(0,0,72),5,8);
            Rod(WalnutSeat,Q+V(0,0,72),Q+V(0,0,76),57,24);
            Box(Canvas,X-54,X+54,Y-19,Y+19,4710,4711);
            for(double S:{-1.,1.}){
                const double U=X+S*73;
                for(double T:{-18.,18.})for(double J:{-18.,18.})
                    Rod(Graphite,V(U+T,Y+J,4634),V(U+T,Y+J,T*S>0?4716:4677),2.3,5);
                Box(Graphite,U-22,U+22,Y-22,Y+22,4676,4681);
                for(double Z:{4696.,4709.})Box(Graphite,U+S*18-2,U+S*18+2,Y-19,Y+19,Z,Z+8);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X+S*35,Y,4711),3.,0.,26.);
            }
            Rod(Brass,V(X,Y,4711),V(X,Y,4715),5,10);
            Rod(Honey,V(X,Y,4715),V(X,Y,4729),4,14);
            Rod(Graphite,V(X,Y,4941),V(X,Y,4873),.8,4);
            Rod(Honey,V(X,Y,4860),V(X,Y,4875),9,16);
        }
        // Stepped stone gable, paired brackets and single projecting balcony.
        for(int J=0;J<5;++J){
            const double R=203-38*J,Z=5687+85*J;
            Box(PaintedPlaster,190-R,190+R,-42,91,Z,Z+85);
            for(double S:{-1.,1.}){
                Box(CutStone,190+S*R-16,190+S*R+16,0,96,Z,Z+85);
                Box(Cap,190+S*R-31,190+S*R+31,4,103,Z+78,Z+92);
            }
        }
        Box(CutStone,121,259,91,102,5741,5941);
        Panel(Glass,137,243,103,5752,5924);
        Panel(PaleStone,187,193,105,5752,5924);
        Box(CutStone,93,287,6,99,5289,5304);
        for(double X:{105.,275.}){
            Rod(CutStone,V(X,10,5221),V(X,83,5290),10,6);
            Rod(Forged,V(X,7,5395),V(X,95,5395),2,5);
        }
        for(int K=0;K<=14;++K)Rod(Forged,V(99+13*K,96,5304),V(99+13*K,96,5395),1.5,5);
        Rod(Forged,V(97,96,5395),V(283,96,5395),2.5);
        // Faceted dormer and conical metal cap.
        const V Peak(691,-111,6168);
        for(int K=0;K<8;++K){
            auto Point=[](int I){return V(691+88*FMath::Cos(PI*I*.25),-111+88*FMath::Sin(PI*I*.25),5992);};
            const V P=Point(K),Q=Point(K+1),N=P+Q-2.*V(691,-111,5992),Drop(0,0,190);
            Face(FactoryGlass,P,Q,Q-Drop,P-Drop,N);
            Face(Zinc,P,Q,Peak+(Q-P)*.001,Peak,N);
            Rod(Oak,P,P-Drop,5,6);
        }
        Rod(Brass,Peak,Peak+V(0,0,22),5,10);
        // Summer seating beyond the return facade, entered between two
        // lengths of hedge. Leave the existing surveyed tree untouched.
        Box(ConcourseGranite,1092,1904,-455,-93,4633,4640.6);
        for(double X:{1254.,1700.}){
            Box(WalnutSeat,X-59,X+59,-341,-261,4711,4717);
            Box(Canvas,X-59,X+59,-334,-268,4717,4718);
            for(double S:{-1.,1.}){
                for(double T:{-31.,31.})Rod(Forged,V(X+49*S,-301+T,4640),V(X+49*S,-301+T,4711),2,6);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Chair.SM_Chair"),V(X+86*S,-301,4640),85.,S<0?0.:180.,63.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X+38*S,-301,4718),3.,0.,24.);
            }
            Rod(Alloy,V(X,-301,4640),V(X,-301,4931),2.6);
            for(int J=0;J<8;++J){
                auto Rim=[&](int I){return V(X+162*FMath::Cos(I*PI*.25),-301+162*FMath::Sin(I*PI*.25),4882);};
                const V E=Rim(J),F=Rim(J+1),Tip(X,-301,4931);
                for(double S:{-1.,1.})Face(Canvas,E,F,Tip+(F-E)*.001,Tip,V(0,0,S));
                Rod(Zinc,E,Tip,1.4,5);
            }
        }
        const double Row[][2]={{1140,4590},{1240,4591},{1650,4598},{1750,4602},{1850,4604}};
        for(const auto& Shrub:Row)
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),
                V(Shrub[0],47,Shrub[1]-9),190.,Shrub[0]*.8,169.);
        Frame(V::ZeroVector,V::ForwardVector);
    }
