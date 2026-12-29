// Included in FBuilder. Machine-room panes and the smaller climbing-vine facade
// use the same steel section, with different hinges and lengths of stay.
    void MillPane(double X,double W,double Sill,double Spring,int Columns,int Rows,int Bay){
        const double L=X-W,R=X+W,Pitch=2.*W/Columns,Step=(Spring-Sill)/Rows;
        const bool South=Bay>=10;
        auto Panel=[&](int Id,double A,double B,double Y,double Z,double Top){
            Face(Id,V(A,Y,Z),V(B,Y,Z),V(B,Y,Top),V(A,Y,Top),V::RightVector);
        };
        const double Roof=Spring-1.22*Step;
        Panel(DeepGlass,L+2,R-2,20.65,Sill+2,Sill+1.9*Step);
        Panel(Forged,L+1,R-1,21.4,Roof-4.,Roof+2.);
        for(int N=0;N<Columns;++N){
            const double P=L+Pitch*N;
            Rod(BridgeSteel,V(P,22,Roof+(N%2?49:1)),V(P+Pitch,22,Roof+(N%2?1:49)),1.5,4);
        }
        if(Bay!=4 && Bay!=7 && Bay%3!=1){
            const double C=X+(Bay%2?-24.:24.);
            const double H=Roof-(South?81.:Bay%3==0?96.:134.);
            Panel(Forged,C-.85,C+.85,21.6,H+10,Roof);
            Panel(Lead,C-15,C+15,22.,H+4,H+12);
            Panel(LitShade,C-11,C+11,22.5,H-3,H+4);
        }
        // Leave the fixed glass out of an opening. Keep the projected leaf the
        // same height as the gap, even at different vent angles.
        const bool Open=Bay==2 || Bay==5 || Bay==7 || Bay==10 || Bay==11 || Bay==14;
        if(Open){
            const double A=L+Pitch*((South || Bay==5)?1.:2.)+2.,B=A+Pitch-4.;
            const double Low=Sill+(South?3.:6.)*Step+2.,High=Low+Step-4.;
            Panel(ShopPane,L+1,R-1,24.8,Sill+1,Low);
            Panel(ShopPane,L+1,R-1,24.8,High,Spring-1);
            Panel(ShopPane,L+1,A,24.8,Low,High);
            Panel(ShopPane,B,R-1,24.8,Low,High);
            Panel(Recess,A,B,22.7,Low,High);
            const double Reach=South?34.:Bay==5?32.:23.;
            const double Toe=High-FMath::Sqrt(FMath::Square(High-Low)-Reach*Reach);
            const V P(A,29.,High),Q(B,29.,High),Drop(0.,Reach,Toe-High);
            Face(ShopPane,P,Q,Q+Drop,P+Drop,V::RightVector);
            for(const V& E:{P,Q}){
                Rod(Forged,E,E+Drop,1.7,5);
                Rod(Zinc,E+Drop*.84,V(E.X,27.,Toe+4.),.85,5);
            }
            Rod(BridgeSteel,P+Drop,Q+Drop,2.,6);
            Rod(Forged,P,Q,2.,6);
        }else Panel(ShopPane,L+1,R-1,24.8,Sill+1,Spring-1);
        for(double Side:{-1.,1.}){
            const double Edge=X+W*Side,Trim=Edge+Side*10.;
            Face(Forged,V(Edge,21,Sill),V(Edge,21,Spring),V(Edge,35,Spring),V(Edge,35,Sill),V(-Side,0,0));
            Panel(KilnRed,Trim-10.,Trim+10.,35.4,Sill,Spring);
            for(double H=Sill+14.;H<Spring-12.;H+=45.)Panel(OchreBrick,Trim-10.,Trim+10.,35.9,H,H+8.);
        }
        // Chamfered sill with a drip course.
        const V A(L-15,42,Sill),B(R+15,42,Sill);
        Face(GraniteBase,A,B,B+V(0,7,-4),A+V(0,7,-4),V(0,1,1));
        Panel(GraniteBase,L-15,R+15,49,Sill-11,Sill-4);
        Panel(PolishedSill,L-14,R+14,49.4,Sill-10,Sill-8.5);
    }
    // Southern dining courtyard. Trunks run between the windows. The roots
    // and planting pockets are shared with the instanced layer in StationAssets.
    inline static const V RootsDZ[]={{184,62,335.9},{380,62,334.3},{615,62,329.6},
                                      {860,62,323.8},{1108,62,315.1},{1344,62,304.7}};
    static V VineDZ(int I,double T){
        const V R=RootsDZ[I];
        return R+V(14.*FMath::Sin(7.5*T+I)*T+5*T,6.*FMath::Sin(10.*T),T*(674.-R.Z));
    }
    // The west pergola is lower than the service awning. Follow each timber
    // across its fall so stems and instanced sprays have a shared anchor.
    static V DZPergola(int I,double T){
        const double U=-1040.+96.*I;
        return V(U+5.*FMath::Sin(11.*T+I),16.+498.*T,632.-14.*T-9.*FMath::Sin(PI*T));
    }
    void GardenWalk(){
        for(int I=0;I<=10;++I){
            const double X=-1040.+96.*I;
            for(int J=0;J<8;++J){
                const V P=DZPergola(I,J/8.),Q=DZPergola(I,(J+1)/8.);
                Rod(J%3?Oak:WornWood,P,Q,2.8-J*.17,5);
                if(J==3 || J==6){
                    const V Hook(X,P.Y,632.-14.*J/8.);
                    Rod(Forged,Hook,P,1.1,4);
                }
                if((J+I*3)%5!=2)continue;
                const V Elbow=P+V(I%2?15.:-13.,19.,-5.);
                Rod(Lamella,P,Elbow,1.65,5);
                Rod(Lamella,Elbow,Elbow+V(-7,9,-16-(J*7+I*11)%31),1.2,4);
            }
        }
        for(double Y:{55.,198.,368.,470.}){
            const double H=632.-14.*(Y-16.)/498.;
            Rod(Forged,V(-1040,Y,H-4),V(-80,Y,H-4),1.25,5);
        }
        // Exit sign facing the tables. Both chains attach to the second beam.
        for(double Y:{156.,380.}){
            const double H=632.-14.*(Y-16.)/498.;
            Rod(Zinc,V(-944,Y,614),V(-944,Y,H),1.3,6);
            Rod(Forged,V(-944,Y-3,H),V(-944,Y+3,H),5.,7);
        }
        Box(PowderSteel,-948,-940,123,413,554,616);
        for(double Z:{555.,615.})Box(Zinc,-949,-939,122,414,Z-1,Z+1);
        const V SavedOut=Out;
        Out=Along;
        Along=-SavedOut;
        Letter(TEXT("VIELEN DANK UND"),V(-268,-938,596),17.,FColor(244,231,196));
        Letter(TEXT("AUF WIEDERSEHEN"),V(-268,-938,573),17.,FColor(244,231,196));
        Along=Out;Out=SavedOut;
        for(double Y:{132.,404.})for(double Z:{563.,607.})
            Rod(Alloy,V(-940,Y,Z),V(-938,Y,Z),1.8,14);
        // Broad striped masonry around the two flanking fanlights. The
        // counter on the right remains clear of both iron window stays.
        for(double X:{-756.,-262.}){
            for(double Sign:{-1.,1.}){
                const double Edge=X+Sign*92.;
                for(int J=0;J<17;++J){
                    const double H=407.+10.*J;
                    const double W=J%2?13.:26.;
                    Box(J%5?OchreBrick:KilnRed,Edge-W*.5,Edge+W*.5,28.,39.,H,H+9.);
                }
            }
            Box(GraniteBase,X-104,X+104,29,57,390,401);
            Box(HonedLimestone,X-102,X+102,31,58,401,405);
            Box(Forged,X-94,X+94,49,56,388,390);
        }
        for(int I=0;I<5;++I){
            const double X=-1040.+I*198.;
            Rod(Forged,V(X,55,385),V(X,55,402),1.2,6);
            for(int J=0;J<6;++J){
                auto Cable=[&](double T){ return V(X+198.*T,55.,389.-47.*T*(1.-T)); };
                Rod(Forged,Cable(J/6.),Cable((J+1)/6.),.83,4);
            }
        }
    }
    void MillCourt(){
        GardenWalk();
        // The first bay is a trellis. Only the serving counter needs the
        // opaque weather cover. Keep both back edges clear of open vents.
        for(double X:{-80.,545.,1170.}){
            Rod(Forged,V(X,520,283),V(X,520,666),4,8);
            Rod(Brass,V(X,520,663),V(X,520,671),5,14);
            Rod(Lead,V(X,69,684),V(X,520,660),2.1,5);
        }
        Rod(Forged,V(-80,69,684),V(1170,69,684),3.3,6);
        for(double X:{184.,380.,615.,860.,1108.}){
            Rod(Forged,V(X,11,684),V(X,69,684),2.5,6);
            Rod(Forged,V(X,13,646),V(X,69,684),1.6,5);
        }
        for(int I=0;I<6;++I){
            Box(CutStone,RootsDZ[I].X-23,RootsDZ[I].X+23,35,91,RootsDZ[I].Z-5,RootsDZ[I].Z+5);
            for(int J=0;J<9;++J){
                const V A=VineDZ(I,J/9.),B=VineDZ(I,(J+1)/9.);
                Rod(Lamella,A,B,5.7-.38*J,6);
                auto Wrap=[](int K){return V(4.*FMath::Cos(K*1.8),4.*FMath::Sin(K*1.8),0);};
                Rod(Oak,A+Wrap(J),B+Wrap(J+1),2.2,5);
            }
            const V Fork=VineDZ(I,1.);
            for(double S:{-1.,1.})Rod(Oak,Fork,Fork+V(63.*S,16,32.-I*3.),2.2,5);
        }
        for(int K=1;K<6;++K){
            const double X=-80.+625.*K/6.;
            Rod(Forged,V(X,69,684),V(X,520,660),1.6,5);
        }
        for(int J=0;J<5;++J){
            const double Y=69.+112.75*J,Z=684.-6.*J;
            Rod(Forged,V(-80,Y,Z),V(545,Y,Z),1.8,5);
        }
        auto Edge=[](double T,bool Front){
            const double Bow=T*(1.-T);
            return V(545+625*T,Front?520-80*Bow:69,Front?660-226*Bow:684.);
        };
        auto String=[](int J){return V(-80.+62.5*J,519,658.-2.4*J*(10-J));};
        for(int J=0;J<10;++J){
            const V A=Edge(J*.1,false),B=Edge(J*.1,true),C=Edge((J+1)*.1,true),D=Edge((J+1)*.1,false);
            Face(Canvas,A,B,C,D,V::UpVector);
            Face(Canvas,D,C,B,A,-V::UpVector);
            Rod(Bronze,B,C,1.6,5);
            const V Bulb=String(J);
            Rod(Forged,Bulb,String(J+1),1.2,5);
            if(J%2){
                Rod(Forged,Bulb,Bulb-V(0,0,12),1.2,5);
                Rod(Honey,Bulb-V(0,0,23),Bulb-V(0,0,12),5,14);
            }
        }
        for(double T:{.2,.8})Rod(Lead,Edge(T,true),V(545+625*T,510,586),1.8,5);
        // A lower return on the downhill side of the counter. Level service
        // surface, continuous plinth buried below all four ground samples.
        Box(WalnutSeat,1210,1516,205,301,287,402);
        Box(PolishedSill,1210,1520,198,305,402,408);
        for(int I=0;I<19;++I){
            const double U=1211+16*I;
            Box(I%4?Lamella:Oak,U,U+13,301,303,308,399);
        }
        Box(PowderSteel,1211,1518,201,213,408,486);
        Box(Alloy,1211,1519,204,239,484,487);
        Box(BridgeSteel,1232,1352,238,281,408,412);
        for(int I=0;I<12;++I)Box(Graphite,1236+I*10,1239+I*10,240,278,412,413);
        for(double X:{1253.,1320.}){
            Rod(Alloy,V(X,244,413),V(X,244,458),4.,10);
            Rod(Brass,V(X,244,455),V(X,265,455),3.,8);
            Rod(Graphite,V(X,265,447),V(X,265,466),2.,6);
        }
        Rod(Forged,V(1470,400,291),V(1470,400,642),4.,8);
        Rod(Lead,V(1470,11,669),V(1470,400,641),3.2,6);
        Rod(Lead,V(1170,520,660),V(1470,400,641),3.2,6);
        const V U=Edge(1.,false),V0=Edge(1.,true),W(1470,400,641),K(1470,69,665);
        Face(Canvas,U,V0,W,K,V::UpVector);
        Face(Canvas,K,W,V0,U,-V::UpVector);
    }
    // West service wing, projected from the same datum as the public doors.
    // Its survey edge is 159 cm forward of the main elevation.
    void MillServiceWing(){
        auto Panel=[&](int Id,double L,double R,double Y,double Z,double Top){
            Face(Id,V(L,Y,Z),V(R,Y,Z),V(R,Y,Top),V(L,Y,Top),V::RightVector);
        };
        Panel(OchreBrick,-1013.,49.,160.5,282.,643.);
        Panel(GraniteBase,-1013.,49.,161.5,282.,362.);
        Box(Zinc,-1013.,49.,160.,191.,628.,643.);
        for(double X:{-999.,-764.,-526.,-288.,34.}){
            Box(KilnRed,X-12.,X+12.,160.,171.,356.,627.);
            for(double Z=379.;Z<620.;Z+=29.)Panel(Cap,X-12.,X+12.,172.,Z,Z+2.);
        }
        for(double X:{-882.,-645.,-407.}){
            Box(GraniteBase,X-91.,X+91.,161.,181.,371.,383.);
            Panel(Forged,X-80.,X+80.,164.,383.,590.);
            Panel(FactoryGlass,X-75.,X+75.,165.,388.,585.);
            Panel(ShopPane,X-75.,X+75.,167.,388.,585.);
            for(int I=-1;I<=1;++I)Box(Forged,X+37.5*I-1.5,X+37.5*I+1.5,166.,171.,386.,586.);
            for(int J=1;J<5;++J)Panel(Lead,X-76.,X+76.,172.,386.+40.*J,389.+40.*J);
            Box(KilnRed,X-91.,X+91.,161.,176.,590.,606.);
        }
        Panel(Graphite,-264.,12.,164.,290.,603.);
        for(double X:{-191.,-61.}){
            Panel(GreenCedar,X-63.,X+63.,166.,295.,558.);
            for(int I=-3;I<=3;++I)Panel(Forged,X+16.*I,X+16.*I+1.5,167.,309.,555.);
            Panel(FactoryGlass,X-59.,X+59.,168.,561.,596.);
            for(double Z:{339.,512.})Panel(Forged,X-62.,X+62.,169.,Z,Z+7.);
            const double Handle=X+(X< -126?51.:-51.);
            Rod(Brass,V(Handle,176,400),V(Handle,176,435),1.7,7);
            for(double Z:{400.,435.})Rod(Brass,V(Handle,166,Z),V(Handle,176,Z),1.7,7);
        }
        Box(Zinc,-269.,17.,166.,185.,603.,613.);
    }
    // The restaurant entrance is separate from the industrial west doors.
    // Adapt the proportions in the public elevation to the garden wing.
    inline static const V DZPots[]={{96,99,302.2},{180,93,306.6},{260,180,306.7},{283,302,300.7},
                                    {555,312,307.2},{585,183,318.3},{661,100,325.6},{742,86,326.6}};
    void MillEntrance(){
        constexpr double Center=420.,Spring=580.;
        Box(GreenCedar,Center-105,Center+105,12,23,300,Spring);
        for(double Sign:{-1.,1.}){
            const double X=Center+Sign*51.;
            Box(Pine,X-49,X+49,22,28,311,Spring-4);
            for(double Z:{337.,452.,558.})Box(GreenCedar,X-48,X+48,28,32,Z,Z+6);
            for(double D:{-42.,42.})Box(GreenCedar,X+D-4,X+D+4,28,32,331,561);
            for(int J=0;J<5;++J){
                const double U=X-33+J*16.;
                Box(PowderSteel,U,U+1,28,29.5,344,451);
                Box(PowderSteel,U,U+1,28,29.5,460,557);
            }
            Box(KilnRed,X+Sign*66-12,X+Sign*66+12,12,32,384,Spring);
            for(double Z:{471.,506.,541.,576.}){
                const V A(Center+Sign*109.,36,Z);
                Rod(Forged,A-V(0,9,0),A,6.,8);
                Rod(Honey,A,A+V(0,5,0),4.8,16);
            }
            const double U=Center+Sign*112.;
            Rod(Brass,V(U,32,445),V(U,159,399),2.5,8);
            Rod(Forged,V(U,157,398),V(U,157,305),2.,6);
        }
        Box(Graphite,418,422,25,33,314,579);
        Rod(Brass,V(407,30,429),V(407,41,429),3.,14);
        Rod(Brass,V(407,41,429),V(386,41,429),2.2,6);
        auto Arch=[](double K,double Y,double R){
            const double A=UE_DOUBLE_PI*K/20.;
            return V(Center+R*FMath::Cos(A),Y,Spring+R*.82*FMath::Sin(A));
        };
        for(int K=0;K<20;++K){
            const V A=Arch(K,22,103),B=Arch(K+1,22,103);
            Face(DeepGlass,A,B,V(B.X,22,Spring-.1),V(A.X,22,Spring-.1),V::RightVector);
            Face(ShopPane,A+V(0,3,0),B+V(0,3,0),V(B.X,25,Spring-.1),V(A.X,25,Spring-.1),V::RightVector);
            Face(K==9 || K==10?GraniteBase:KilnRed,Arch(K+.04,34,104),Arch(K+.96,34,104),
                 Arch(K+.96,34,132),Arch(K+.04,34,132),V::RightVector);
            Rod(Brass,Arch(K,36,104),Arch(K+1,36,104),2.5,6);
            if(K%2){
                const V Lamp=Arch(K,34,100);
                Rod(Forged,Lamp,Lamp+V(0,5,0),6.,8);
                Rod(Honey,Lamp+V(0,5,0),Lamp+V(0,10,0),4.5,14);
            }
        }
        for(int I=-2;I<=2;++I){
            const double Off=I*36.;
            Rod(Forged,V(Center+Off,29,Spring),V(Center+Off,29,Spring+.82*FMath::Sqrt(103.*103.-Off*Off)),2.,5);
        }
        Rod(Forged,V(Center-103,29,Spring),V(Center+103,29,Spring),3.,6);
        Rod(Forged,V(Center-91,29,Spring+38),V(Center+91,29,Spring+38),2.,6);
        Letter(TEXT("R E S T A U R A N T"),V(157,33,705),23,FColor(28,30,27));
        Box(Graphite,234,306,12,38,488,539);
        Box(Brass,237,303,38,39,492,495);
        Letter(TEXT("DAMPFZENTRALE"),V(270,40,514),7,FColor(250,236,182));
        for(const V& P:DZPots){
            Rod(Terracotta,P-V(0,0,4),P+V(0,0,31),23.,14);
            Rod(Oxblood,P+V(0,0,27),P+V(0,0,33),25.,14);
            Rod(Recess,P+V(0,0,33),P+V(0,0,34),21.,14);
        }
    }
