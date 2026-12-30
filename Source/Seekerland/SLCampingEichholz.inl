#include "SLEichholzUfer.inl"

    // Strandweg 45. Surveyed offsets separate the two fronts: the check-in
    // counter faces the approach, the bistro terrace faces the river.
    void CampingEichholz()
    {
        Frame(V(28319,151523,0),V(29044,151261,0));
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        auto Sheet=[&](int Id,double A,double B,double Y,double Z,double T){
            Face(Id,V(A,Y,Z),V(B,Y,Z),V(B,Y,T),V(A,Y,T),V::RightVector);
        };
        // Match the stepped facade and keep the short metal approach continuous.
        Block(136.5,529,793,129.5,126,69);
        Block(523,593,793,257,62,69);
        Block(328,676,803,199,21,44);
        const V Ramp[]={V(18,655,862),V(126,655,862),V(126,884,855),V(18,884,855)};
        Face(Stone,Ramp[0],Ramp[1],Ramp[2],Ramp[3],V::UpVector);
        Block(-147,493,881,87,13,52);
        Block(981,837,888,44,19,111);
        if(Draw){
            Box(GraniteBase,7,266,403,655,724,862);
            Box(GraniteBase,266,780,530,655,721,862);
            Box(GraniteBase,129,527,655,697,748,847);
            Box(Chalk,129,527,692,698,843,847.5);
            Box(Chalk,128,780,650,656,858,862.5);
            const V Offset(0,0,.8);
            Face(BridgeSteel,Ramp[0]+Offset,Ramp[1]+Offset,Ramp[2]+Offset,Ramp[3]+Offset,V::UpVector);
            for(int K=1;K<18;++K){
                const V A=FMath::Lerp(Ramp[0],Ramp[3],K/18.);
                const V B=FMath::Lerp(Ramp[1],Ramp[2],K/18.);
                Rod(Zinc,A+Offset,B+Offset,.87,4);
            }
            // Historic horizontal boards, newer pale counter and local skyline motif.
            for(int K=0;K<17;++K){
                const double Z=862+14.5*K;
                Box(K%5?WornWood:WalnutSeat,6,266,400,412,Z,Z+14);
                Box(WalnutSeat,260,271,412,534,Z,Z+14);
            }
            Box(AgedLime,264,781,529,542,862,1108);
            for(int J=0;J<3;++J)Box(CutStone,275+168*J,276+168*J,542,543,863,1107);
            Sheet(Graphite,267,780,544,862,870);
            for(int K=0;K<35;++K){
                const double U=269+14.5*K,H=878+((K*13)%9)+((K==8 || K==28)?22:0);
                Sheet(Graphite,U,U+14.6,544,870,H);
                Face(Graphite,V(U,544,H),V(U+14.6,544,H),V(U+8,544,H+8),V(U+7,544,H+8),V::RightVector);
            }
            Patina(TEXT("WaterStain_01"),V(748,542.7,910),47,82,1,.37);
            // Glazed door with the diagonally striped clearance board.
            Box(PaleStone,155,253,412,421,862,1063);
            Sheet(DeepGlass,165,242,422,890,1055);
            Sheet(ShopPane,165,242,423,890,1055);
            Box(Brass,163,169,423,429,952,986);
            Box(Chalk,135,271,409,441,1060,1082);
            for(int K=0;K<6;++K){
                const double U=135+21*K;
                Face(Vermilion,V(U,442,1082),V(U+10,442,1082),V(U+21,442,1060),V(U+11,442,1060),V::RightVector);
            }
            // Brochure rack and a second smaller drop-box at the counter.
            Box(Graphite,32,132,413,422,916,1020);
            const int Leaf[]={Myrtle,Chalk,Honey,Canvas,RailBlue,Oxblood};
            for(int J=0;J<4;++J){
                for(int K=0;K<5;++K){
                    const double L=35+19*K,Z=920+25*J;
                    Sheet(Leaf[(K*7+3*J)%6],L,L+16,423,Z,Z+22);
                    Sheet(Linen,L+2,L+13,424,Z+13,Z+15);
                }
                Box(Alloy,32,132,422,425,920+J*25,922+J*25);
            }
            Box(Lead,288,409,542,547,972,1056);
            Sheet(Chalk,292,405,548,976,1052);
            for(int K=0;K<8;++K)Sheet(Grey,302,382-7*(K%3),549,988+7*K,989+7*K);
            Box(RedMetal,350,397,544,568,905,964);
            Sheet(Chalk,359,388,569,941,954);
            Sheet(Graphite,356,391,569,934,938);
            // Three separately framed panes and a shelf under the serving hatch.
            Box(Oak,422,704,542,552,946,1063);
            for(int K=0;K<3;++K){
                const double L=430+92*K;
                Sheet(K?Glass:Recess,L,L+83,553,953,1055);
                if(K==1)Sheet(LitShade,L+4,L+77,554,960,1006);
                Sheet(ShopPane,L,L+83,555,953,1055);
            }
            Box(WalnutSeat,409,713,542,580,943,951);
            for(double U:{443.,674.})Rod(Bronze,V(U,543,919),V(U,571,944),2.,7);
            QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),V(467,568,951),11.,32.,16.);
            Box(TrafficYellow,718,765,542,572,948,1008);
            Sheet(Recess,722,761,573,995,998);
            Sheet(Linen,730,755,573,963,985);
            Box(Chalk,412,702,542,555,1064,1098);
            Letter(TEXT("CAMPING EICHHOLZ"),V(557,556,1081),27,FColor(34,42,39));
            // Existing roof falls 73 cm over 6.33 m. Ribs follow its actual pitch.
            Box(WornWood,0,793,616,634,1095,1108);
            for(double U:{26.,254.,746.}){
                Box(Oak,U-4,U+4,406,624,1099,1108);
                Box(LitShade,U-3,U+3,572,604,1098,1099);
            }
            for(int K=0;K<58;++K){
                const double X=6+13.7*K;
                Rod(Zinc,V(X,4,1182.6),V(X,636,1109.7),3.2,6);
            }
            Rod(Lead,V(3,636,1101),V(790,636,1101),5.7,9);
            Rod(Zinc,V(776,548,1100),V(776,637,1100),4.6,8);
            Rod(Zinc,V(776,548,865),V(776,548,1100),4.6,8);
            Cycle(-201,499,Pine,852.8,-5.3);
            QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(880,649,771),167.,61.,179.);
            // Graphical water board. Deliberately no fabricated live river reading.
            Box(WornWood,937,1025,818,856,775,999);
            for(int J=0;J<8;++J)Sheet(WalnutSeat,939+J*11,941+J*11,857,779,997);
            Box(Graphite,941,1021,855,861,857,993);
            Sheet(RailBlue,945,1017,862,861,989);
            Letter(TEXT("AARE"),V(981,863,969),16,FColor(221,233,231));
            for(int K=0;K<7;++K)Sheet(Canvas,953,958+(K%2)*6,863,881+K*10,883+K*10);
            for(int J=0;J<3;++J)for(int K=0;K<7;++K){
                auto Wave=[&](int I){return V(970+I*5,864,898+J*12+3*FMath::Cos(I*1.7));};
                Rod(Chalk,Wave(K),Wave(K+1),.95,4);
            }
        }
        // Five parasols along Serini, three on the park side. The break in the
        // first row is where EichZugang joins the terrace from the river walk.
        const V Tables[]={{-845,-990,679.2},{-534,-990,681},{-226,-990,675.9},{420,-990,671.5},
                          {728,-990,666.6},{-1100,-1470,664.2},{-727,-1470,662.5},{-350,-1470,660.8}};
        // The three unoccupied picnic tables behind the path fork use the
        // measured café set. Keep the old timber seats if it isn't installed.
        const TCHAR* Woven=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_03_Woven_Cafe_Bistro_Chair.SM_A_03_Woven_Cafe_Bistro_Chair");
        const TCHAR* Parasol=TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_04_Striped_Canvas_Market_Umbrella.SM_A_04_Striped_Canvas_Market_Umbrella");
        const TCHAR* Mug=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_MugStoneware.SM_TerrazzoCafeCounterStarter_MugStoneware");
        const TCHAR* Saucer=TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CupSaucerPair.SM_TerrazzoCafeCounterStarter_CupSaucerPair");
        const TCHAR* Napkin=TEXT("/Game/ParisianStreet/Meshes/SM_SeatingKit_Napkin_C.SM_SeatingKit_Napkin_C");
        const bool Wicker=Draw && SLFab::Exists(Woven),Striped=Draw && SLFab::Exists(Parasol);
        int Index=0;
        for(const V& Q:Tables){
            const double U=Q.X,D=Q.Y,H=Q.Z;
            Block(U,D,H+34,78,35,42);
            Block(U,D-91,H+112,6,6,122);
            if(!Draw)continue;
            Box(WalnutSeat,U-43,U+43,D-38,D+38,H+69,H+75);
            for(double K:{-1.,1.}){
                for(double S:{-1.,1.})
                    Box(PowderSteel,U+K*34-2,U+K*34+2,D+S*29-2,D+S*29+2,H-8,H+69);
                if(Index>=5 && Wicker){
                    QuartierProp(Woven,Q+V(68*K,0,-1.3),90.,90.*K,49.);
                    continue;
                }
                const double A=U+65*K;
                Box(WornWood,A-16,A+16,D-18,D+18,H+41,H+44);
                Box(WornWood,A+K*16-2,A+K*16+2,D-18,D+18,H+59,H+79);
                for(double S:{-1.,1.}){
                    Rod(Forged,V(A+15*K,D+S*15,H-7),V(A+16*K,D+S*15,H+77),1.7,5);
                    Rod(Forged,V(A-14*K,D+S*15,H-7),V(A-14*K,D+S*15,H+43),1.7,5);
                }
            }
            if(Index<5){
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),Q+V(-20,8,75),3.,11.*Index,27.);
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug.SM_CoffeMug"),Q+V(21,-15,75),11.,39.*Index,15.);
            }else if(Index==5){
                if(SLFab::Exists(FCafeKit::Jug))QuartierProp(FCafeKit::Jug,Q+V(-20,-16,75),17.2,24.,15.6);
                if(SLFab::Exists(FCafeKit::Tarts))QuartierProp(FCafeKit::Tarts,Q+V(8,14,75),5.6,0.,47.);
                if(SLFab::Exists(Mug))QuartierProp(Mug,Q+V(24,-16,75),9.5,7.,12.);
            }else if(Index==6){
                if(SLFab::Exists(FCafeKit::Kettle))QuartierProp(FCafeKit::Kettle,Q+V(0,-16,75),19.,-6.,24.);
                if(SLFab::Exists(Saucer))for(double S:{-1.,1.})
                    QuartierProp(Saucer,Q+V(S*23,5,75),7.4,90.*S,15.);
                if(SLFab::Exists(Napkin))QuartierProp(Napkin,Q+V(0,22,75),.54,4.,16.5);
            }else{
                if(SLFab::Exists(FCafeKit::Paperback))QuartierProp(FCafeKit::Paperback,Q+V(17,14,75),2.5,-17.,20.);
                if(SLFab::Exists(Mug))QuartierProp(Mug,Q+V(25,-13,75),9.5,-36.,12.);
                if(SLFab::Exists(FCafeKit::Glass))QuartierProp(FCafeKit::Glass,Q+V(-21,-3,75),7.5,0.,7.5);
            }
            const V P=Q-V(0,91,0);
            if(Index>=5 && Striped){
                QuartierProp(Parasol,P-V(0,0,3.6),264.2,0.,276.);
                ++Index;
                continue;
            }
            Rod(Graphite,P-V(0,0,11),P+V(0,0,6),23,14);
            Rod(Bronze,P,P+V(0,0,265),2.8,7);
            auto Rim=[&](int I,double R,double Z){
                const double A=.17*Index+I*PI*.25;
                return P+V(R*FMath::Cos(A),R*FMath::Sin(A),Z);
            };
            for(int I=0;I<8;++I){
                const V A=Rim(I,146,221),B=Rim(I+1,146,221),C=Rim(I+1,3,261),E=Rim(I,3,261);
                for(int S:{-1,1})Face(Index%3?Linen:Canvas,A,B,C,E,V::UpVector*S);
                Rod(WornWood,A,P+V(0,0,257),1.6,5);
            }
            ++Index;
        }
        Frame(V(28868,150799,0),V(27240,151411,0));
        for(int K=0;K<4;++K)Block(44+(Span-88)*K/3.,215.5,797,7,6.5,148);
        if(!Draw)return;
        // Rear elevation under the existing 2.5 m roof cantilever.
        Box(GraniteBase,0,Span,-4,9,652,769);
        Box(WornWood,0,Span,-4,10,769,968);
        for(int K=0;K<9;++K){
            const double U=Span*(K+.5)/9.,B=K==4?727.:784.;
            Sheet(Graphite,U-86,U+86,11,B,948);
            Sheet(K%4?DeepGlass:LitRoom,U-79,U+79,12,B+6,939);
            Box(Alloy,U-2,U+2,12,17,B+5,940);
            Sheet(ShopPane,U-80,U+80,18,B+7,942);
            Box(WalnutSeat,U-88,U+88,10,23,941,949);
            if(K!=4)Box(PolishedSill,U-87,U+87,9,31,B-5,B+4);
        }
        Patina(TEXT("WaterStain_01"),V(38,9.8,726),45,83,1,.35);
        Patina(TEXT("WaterStain_01"),V(Span-31,9.8,728),54,77,1,.42);
        Box(Oak,8,Span-8,207,234,943,964);
        for(int K=0;K<4;++K){
            const double U=44+(Span-88)*K/3.;
            Box(WornWood,U-7,U+7,209,222,650,945);
            Rod(Zinc,V(U,220,877),V(U,137,968),4.5,6);
        }
        Rod(Zinc,V(4,242,954),V(Span-8,242,954),5.,8);
        Box(WalnutSeat,Span*.5-133,Span*.5+133,228,242,903,946);
        Letter(TEXT("SERINI"),V(Span*.5,243,925),34,FColor(255,244,211));
    }
