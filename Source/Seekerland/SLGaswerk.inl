    // Sandrainstrasse 25. The measured roof and the upper terrace stay in
    // the streamed cell. The south approach runs from the skatepark to the portico.
    void Gaswerk()
    {
        Frame(V(-71572,91601,0),V(-68719,91504,0));
        // Replacement for the two triangles which sealed the sheltered ticket bay.
        Box(Slate,-309,-283,1025,1311,250,605);
        Box(Slate,-285,109,1022,1044,250,605);
        Box(Slate,108,143,1026,1314,250,605);
        Box(Stone,136,922,1260,1313,250,605);
        Box(Slate,-299,139,1038,1315,573,604);
        // The steel stair crosses the east end of the elevation, not the queue.
        // Nineteen rises to the existing deck. At the top the landing turns in.
        Box(Slate,110,273,1329,1500,582,605);
        for(int J=1;J<=18;++J){
            const double X=273.+32.*(J-1),Top=605.-17.*J;
            Box(Slate,X,X+32.,1350,1500,Top-18.,Top);
        }
        for(double D:{1354.,1496.}){
            Rod(Slate,V(273,D,703),V(849,D,397),3.2,6);
            for(int I=0;I<=6;++I)Rod(Slate,V(280+96*I,D,583-51*I),V(280+96*I,D,699-51*I),2.4,5);
        }
        Rod(Slate,V(107,1495,703),V(273,1495,703),3.,6);
        Rod(Slate,V(107,1495,703),V(107,1328,703),3.,6);
        // Shoulder-height guards on the elevated deck and the fascia supports.
        for(double D:{-1.,1.}){
            const double L=D<0?-910.:272.,R=D<0?108.:899.;
            Block((L+R)*.5,1325,654,(R-L)*.5,4,50);
        }
        Block(104,1412,654,5,86,50);
        Block(189,1494,654,82,5,50);
        Block(188,1410,427,32,31,152);
        Block(-657,1686,424,42,42,149);
        Block(-1654,1589,316,119,34,37);
        Block(1463,1573,321,79,30,35);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        auto SignFace=[&](int Id,double L,double R,double D,double B,double T){
            Face(Id,V(L,D,B),V(R,D,B),V(R,D,T),V(L,D,T),V::RightVector);
        };
        // Skinned vent caps over the measured peaks. The angular rose and
        // yellow fields live in M_BernGaskessel on the original roof triangles.
        for(int Side:{-1,1}){
            const double C=1427.*Side,Z=Side<0?1169.:1175.;
            Rod(Graphite,V(C,0,Z-23),V(C,0,Z+20),108,16);
            Box(BridgeSteel,C-76,C+76,-79,79,Z+6,Z+147);
            Box(Forged,C-82,C+82,-85,85,Z+146,Z+154);
            for(int J=0;J<9;++J)SignFace(J%3?Graphite:Zinc,C-67,C+67,80,Z+18+13*J,Z+24+13*J);
            for(int I=0;I<6;++I){
                // Short throw follows the slope so a tag cannot land on the plaza.
                const double Angle=(Side<0?61.:39.)+I*14.;
                const double X=FMath::Cos(FMath::DegreesToRadians(Angle));
                const double D=FMath::Sin(FMath::DegreesToRadians(Angle));
                const double Radius=I%2?989.:935.;
                const double H=(Side<0?403.:408.)+(1135.-Radius)*1.24;
                const V Centre(C+Radius*X,Radius*D,H);
                ReitPrint((Side<0?5:11)+I,Centre,224+16*(I%3),132.+16*(I%2),35.,V(X,D,.805));
            }
        }
        // Recessed steel gate, inspection window, bars, kickplates and warm strip lights.
        SignFace(Recess,-283,108,1045,276,573);
        for(int K=0;K<2;++K){
            const double X=-281.+118.*K;
            Box(Forged,X,X+118,1049,1059,290,361);
            for(int I=0;I<=7;++I)Rod(BridgeSteel,V(X+I*16.,1057,356),V(X+I*16.,1057,554),1.8,5);
            for(double Z:{357.,498.,553.})Box(PowderSteel,X,X+117,1056,1062,Z,Z+4);
            Rod(Brass,V(X+106,1066,388),V(X+106,1066,415),2.,6);
        }
        SignFace(KilnRed,-44,108,1049,286,568);
        Box(BridgeSteel,-33,99,1050,1068,388,515);
        SignFace(ShopPane,-24,90,1069,401,504);
        Box(Zinc,-40,104,1054,1090,390,396);
        Box(Honey,-29,94,1068,1070,516,539);
        Letter(TEXT("KASSE"),V(32,1071,528),17.,FColor(33,20,15));
        for(double D:{1110.,1250.})Box(Honey,-215,59,D-3,D+3,568,573);
        Glow(V(-76,1169,544),190.,375.,2950.);
        // Deep, overlapped stage posters on the battered wall below the stair.
        ReitPaint(522,1315,283,758,301,7);
        ReitPrint(18,V(280,1318,409),186,203);
        ReitPrint(13,V(602,1318,379),234,138);
        ReitPaint(-402,1139,281,199,302,11);
        ReitPrint(1,V(-405,1142,367),150,111);
        Patina(TEXT("PosterTorn_03"),V(-371,1141,469),108,142,7,.93);
        Patina(TEXT("WaterStain_03"),V(793,1318,493),172,185,7,.45);
        Box(Graphite,-910,915,1304,1342,557,605);
        for(int J=0;J<33;++J){
            const double X=J*55.-898;
            SignFace(J%7==1?PowderSteel:BridgeSteel,X,X+53,1343,564,603);
        }
        Box(Amber,-226,61,1344,1347,560,600);
        Letter(TEXT("GASKESSEL"),V(-83,1349,580),31.,FColor(14,15,13));
        for(double X:{-754.,-513.,392.,689.})ReitPrint(9+int(FMath::Abs(X))%12,V(X,1344,582),131,44);
        for(double D:{-1.,1.}){
            const double L=D<0?-910.:272.,R=D<0?108.:899.;
            for(double Z:{610.,652.,705.})Rod(BridgeSteel,V(L,1325,Z),V(R,1325,Z),2.4,6);
            for(double X=L;X<=R;X+=14.)Rod(PowderSteel,V(X,1325,606),V(X,1325,705),1.4,4);
            for(double X=L;X<=R;X+=112.)Box(Zinc,X-3,X+3,1320,1330,605,707);
        }
        for(double X:{-824.,-134.,475.}){
            Box(Forged,X-6,X+6,1123,1133,604,764);
            Box(PowderSteel,X-21,X+21,1120,1144,756,783);
            SignFace(Honey,X-16,X+16,1145,760,780);
        }
        for(int J=1;J<=18;++J){
            const double X=273.+32.*J,Top=605.-17.*J;
            Box(Zinc,X-4,X+1,1351,1499,Top-3,Top+.6);
            for(int K=0;K<3;++K)Box(Graphite,X-11.-8*K,X-9.-8*K,1354,1496,Top+.21,Top+.47);
        }
        Box(BridgeSteel,144,232,1350,1486,267,585);
        ReitPrint(20,V(189,1487,472),79,145);
        // Narrow mesh fixed to the rail. Use original art rather than reproducing
        // the changing event posters on the real building.
        for(int K=0;K<10;++K){
            double X=283.+K*51.;
            const double Z=671.-K*27.1;
            Face(K%3==0?RedMetal:Oxblood,V(X,1501,Z),V(X+50,1501,Z-27),
                 V(X+50,1501,Z-94),V(X,1501,Z-67),V::RightVector);
        }
        for(int J=0;J<3;++J)ReitPrint(4+4*J,V(364+163*J,1503,596-86*J),101,65);
        // Poster column: steel rings, torn paste-ups on individual facets and
        // the two yellow discs of the illuminated wayfinding panel.
        const V Post(-657,1686,0);
        Rod(Graphite,Post+V(0,0,267),Post+V(0,0,557),53.,16);
        for(double Z:{284.,366.,492.,557.})Rod(BridgeSteel,Post+V(0,0,Z),Post+V(0,0,Z+5),Z>550?67.:55.,16);
        for(int J=0;J<12;++J){
            auto OnCylinder=[&](int K,double Z){
                const double A=K*(PI/6.);
                return Post+V(56.7*FMath::Cos(A),56.7*FMath::Sin(A),Z);
            };
            for(int Row=0;Row<3;++Row){
                const int Swatch[]={Graphite,Chalk,Cap,DeepGlass,Amber,RailBlue,Oxblood,GreenCedar};
                const int Ink=(J*13+Row*3)%8;
                const double Base=321.+Row*52.+(J%3)*4;
                const V A=OnCylinder(J,Base),B=OnCylinder(J+1,Base+2);
                const V Outward=(A-Post).GetSafeNormal2D();
                Face(Swatch[Ink],A,B,B+V(0,0,49),A+V(0,0,48),Outward);
                const V Margin=(B-A)*.12;
                for(int K=0;K<4;++K){
                    const V H=V(0,0,9+K*10)+Outward*.32,W=V(0,0,K==3?7.:2.);
                    Face(Ink==1?Graphite:Linen,A+Margin+H,B-Margin+H,B-Margin+H+W,A+Margin+H+W,Outward);
                }
            }
        }
        ReitPrint(14,V(-657,1742,424),71,123,22.);
        Box(Graphite,-716,-598,1671,1699,559,666);
        for(double U:{-682.,-632.})Rod(TrafficYellow,V(U,1699,629),V(U,1701,629),23.,18);
        Letter(TEXT("GASKESSEL"),V(-657,1702,589),16.,FColor(255,185,43));
        // The low planter and slatted bench outside the queue.
        Box(Oak,-1773,-1535,1555,1623,285,325);
        for(double Y:{1560.,1573.,1586.,1599.,1612.})Box(WornWood,-1776,-1532,Y,Y+11,325,330);
        for(double X:{-1750.,-1558.})Box(Forged,X-3,X+3,1558,1622,275,327);
        Box(BridgeSteel,1384,1542,1543,1603,276,350);
        for(double Y:{1540.,1601.})Box(WornWood,1380,1546,Y,Y+5,330,355);
        for(int I=0;I<4;++I)
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                         V(1399+I*40,1572+(I%2)*10,345),49+I*4,34+I*137,64);
        // Two slightly slack festoon runs from the outer posts to the gallery.
        for(double S:{-1.,1.}){
            const double X=2090.*S;
            Rod(BridgeSteel,V(X,1515,262),V(X,1515,792),5.,8);
            auto Festoon=[&](int J){
                const double T=J/21.;
                return V(S*(784.+1306.*T),1273.+242.*T,740.+46.*T-235.*T*(1.-T));
            };
            for(int J=0;J<21;++J){
                V A=Festoon(J),B=Festoon(J+1);
                Rod(Forged,A,B,.9,4);
                if(J%3==1)Rod(Honey,A-V(0,0,17),A,4.,6);
                else {
                    const V C=(A+B)*.5-V(0,0,32.+3.*(J%4));
                    Face(J%4==0?CopperShade:J%2?Vermilion:TrafficYellow,
                         A+(B-A)*.13,B-(B-A)*.13,C+V(S,0,0),C-V(S,0,0),V::RightVector);
                }
            }
        }
        // Streak below the metal fascia, cracked paving near the stringer,
        // paint spatter by the flyposting return. Keep the throws below stair height.
        Patina(TEXT("Tap_LeakStain"),V(451,1315,478),136,143,8,.42);
        SLRegion::ApplyPatina(Host,TEXT("Tap_ConcreteCrack"),At(V(923,1445,288.44)),
            FRotationMatrix::MakeFromXZ(-V::UpVector,Along).Rotator(),138.,138.,6.,6,.78f);
        SLRegion::ApplyPatina(Host,TEXT("Tap_PaintSplatter"),At(V(-509,1520,284.39)),
            FRotationMatrix::MakeFromXZ(-V::UpVector,Out).Rotator(),85.,85.,5.,7,.66f);
        // Dirt along paths of use. Leave the central axis clear to the skate steps.
        for(V Q:{V(-973,1640,281),V(-1710,2000,277),V(282,2100,269),V(578,1653,279),V(-98,1310,290)})
            Wear(Q,false,62.);
        SLRegion::ApplyPatina(Host,TEXT("PosterTorn_01"),At(V(197,1487,369)),
            FRotationMatrix::MakeFromXY(-Out,-V::UpVector).Rotator(),60.,91.,3.,6,.77f);
    }
