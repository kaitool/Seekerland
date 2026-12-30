    // Brunnhof, east platform, Brunnmattstrasse. The road painter owns the
    // rails and tactile band. U runs south from Schwarztorstrasse, V west
    // from the rear columns. The frame origin is at 528 m ASL.
    void Brunnhof()
    {
        const V SouthDir=V(478.,5520.,0.).GetSafeNormal();
        const V Rear=V(-187260.,21465.,2800.)+V(SouthDir.Y,-SouthDir.X,0.)*690.;
        Frame(Rear,Rear+SouthDir*100.);
        // Three separate feet leave the back open. No invisible wall from
        // the pole to the seat and no low collision over the boarding lane.
        for(double X:{3190.,3570.,4030.})Block(X,0.,123.,6.,7.,155.);
        Block(3615.,90.,265.,455.,116.,9.);
        Block(3050.,89.,131.,39.,10.,151.);
        Block(3294.,53.,74.,54.,34.,101.);
        Block(3438.,66.,46.,20.,20.,52.);
        Block(3645.,60.,21.,115.,27.,28.);
        Block(3875.,60.,27.,115.,27.,28.);
        Block(3760.,33.,74.,230.,4.,26.);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

        // Timber soffit under a folded black perimeter, held by two
        // steel tie rods above the roof instead of front columns.
        Box(Graphite,3162.,4068.,-24.,204.,263.,273.);
        for(int K=0;K<13;++K){
            const double Y=-22.+17.*K;
            Box(K==2 || K==9?Oak:Lamella,3165.,4065.,Y,Y+16.1,258.,264.);
        }
        for(double X:{3160.,4065.})Box(PowderSteel,X,X+5.,-26.,206.,254.,276.);
        for(double Y:{-26.,201.}){
            Box(Graphite,3165.,4065.,Y,Y+5.,254.,276.);
            Box(Zinc,3159.,4071.,Y-1.,Y+6.,275.,277.);
        }
        for(double X:{3190.,3570.,4030.}){
            const bool Braced=X!=3570.;
            const double FootZ=X==3190.?-22.5:X==3570.?7.:16.5;
            Box(Graphite,X-6.,X+6.,-7.,7.,FootZ-8.,Braced?343.:257.);
            Box(Zinc,X-12.,X+12.,-11.,11.,FootZ-5.,FootZ+4.);
            for(double DX:{-9.,9.})Rod(Forged,V(X+DX,6.,FootZ+3.),V(X+DX,6.,FootZ+6.),1.6,6);
            Box(Graphite,X-4.,X+4.,-25.,201.,250.,259.);
            if(!Braced)continue;
            const V A(X,2.,335.),B(X,192.,275.);
            Rod(PowderSteel,A,B,2.1,7);
            Rod(Zinc,A+(B-A)*.59,A+(B-A)*.73,3.5,8);
            for(const V& P:{A,B})Rod(Alloy,P-V(8.,0.,0.),P+V(8.,0.,0.),3.4,14);
            Box(Forged,X-7.,X+7.,-8.,8.,343.,346.);
            Box(Forged,X-7.,X+7.,181.,198.,270.,279.);
        }
        for(double X:{3380.,3800.}){
            Box(PowderSteel,X-81.,X+81.,109.,124.,253.,259.);
            Box(LitShade,X-76.,X+76.,112.,121.,251.,254.);
        }
        Rod(Zinc,V(4042.,-15.,11.),V(4042.,-15.,263.),4.2,7);
        for(double Z:{38.,216.})Box(Graphite,4035.,4047.,-16.,-5.,Z,Z+4.);

        // Kante A: route tiles above separate timetable and network map.
        Box(Graphite,3011.,3089.,79.,99.,-24.,282.);
        Box(Zinc,3009.,3091.,77.,101.,-19.,-6.);
        Box(PowderSteel,3009.,3091.,77.,101.,281.,284.);
        Box(Vermilion,3011.,3089.,99.,100.,275.,281.);
        Letter(TEXT("Brunnhof"),V(3050.,101.,261.),17.,FColor::White);
        Box(Vermilion,3017.,3044.,99.,100.,213.,242.);
        Letter(TEXT("6"),V(3030.,101.,228.),24.,FColor::White);
        Box(RailBlue,3049.,3084.,99.,100.,213.,242.);
        Letter(TEXT("M80"),V(3066.,101.,228.),15.,FColor::White);
        Letter(TEXT("Kante A"),V(3050.,101.,197.),14.,FColor::White);
        for(double Z:{41.,114.}){
            Box(Alloy,3016.,3084.,99.,102.,Z,Z+67.);
            Box(Canvas,3018.,3082.,102.,103.,Z+2.,Z+65.);
            Box(Oxblood,3018.,3082.,103.,104.,Z+54.,Z+65.);
            Letter(Z>100.?TEXT("Fahrplan"):TEXT("Netzplan"),V(3050.,105.,Z+59.),8.,FColor::White);
        }
        for(int K=0;K<10;++K){
            const double Z=119.+K*4.9;
            Box(K%3?Grey:Lead,3022.,3029.,103.,104.,Z,Z+2.);
            for(int J=0;J<3;++J){
                const double U=3033.+J*15.;
                Box(Lead,U,U+9.+(K+2*J)%4,103.,104.,Z,Z+1.);
            }
        }
        const V Hub(3051.,104.,69.);
        for(const V& P:{V(3021.,104.,49.),V(3037.,104.,89.),V(3076.,104.,56.),V(3074.,104.,88.)}){
            const V Bend(P.X,104.,P.Z<69.?63.:78.);
            const int Ink=P.X<3051.?RailBlue:Vermilion;
            Rod(Ink,P,Bend,.8,5); Rod(Ink,Bend,Hub,.8,5);
            Rod(Graphite,Bend,Bend+V(0.,1.,0.),1.8,14);
        }
        Rod(Graphite,Hub,Hub+V(0.,2.,0.),3.,14);

        // Side-by-side Bernmobil machine and brushed steel litter bin.
        // At this break in the terrain their foundations differ by 14 cm.
        Box(Concrete,3246.,3342.,23.,83.,-25.,39.);
        Box(PowderSteel,3244.,3344.,21.,85.,34.,42.);
        Box(Vermilion,3240.,3348.,19.,87.,40.,170.);
        Box(Alloy,3247.,3341.,87.,90.,47.,153.);
        Box(Vermilion,3239.,3349.,86.,101.,153.,171.);
        Letter(TEXT("Billette"),V(3294.,102.,162.),14.,FColor::White);
        Box(Graphite,3252.,3309.,90.,92.,96.,146.);
        Box(DeepGlass,3256.,3305.,92.,93.,100.,142.);
        Box(Chalk,3259.,3302.,93.,94.,133.,139.);
        for(int K=0;K<3;++K){
            const double Z=104.+10.*K;
            Box(Chalk,3259.,3277.,93.,94.,Z,Z+6.);
            Box(RailBlue,3282.,3302.,93.,94.,Z,Z+6.);
        }
        Box(Graphite,3315.,3336.,90.,93.,124.,144.);
        Box(Glass,3317.,3334.,93.,94.,127.,140.);
        Box(Recess,3316.,3336.,90.,94.,115.,118.);
        for(int K=0;K<12;++K){
            const double X=3316.+(K%3)*7.,Z=85.+(K/3)*6.;
            Box(K==2?Myrtle:Forged,X,X+5.,90.,94.,Z,Z+4.);
        }
        Box(Recess,3251.,3311.,90.,96.,56.,79.);
        Box(Zinc,3250.,3312.,94.,102.,54.,57.);
        Box(Zinc,3250.,3312.,94.,99.,78.,81.);
        const V Bin(3438.,66.,0.);
        Rod(Forged,Bin-V(0.,0.,5.),Bin+V(0.,0.,15.),17.,16);
        Rod(Alloy,Bin+V(0.,0.,11.),Bin+V(0.,0.,95.),21.,20);
        for(double Z:{11.,82.,94.})Rod(Zinc,Bin+V(0.,0.,Z),Bin+V(0.,0.,Z+3.),22.,20);
        Rod(Recess,Bin+V(0.,0.,96.),Bin+V(0.,0.,98.),17.,20);

        // One 4.6 m green bench. Incline all slats together by 11 cm
        // instead of burying the southern end or levitating the north.
        auto SeatZ=[](double X){return 47.+(X-3530.)*(11./460.);};
        auto Slat=[&](double Y,double Z,double DY,double DZ){
            const V A(3530.,Y,SeatZ(3530.)+Z),B(3990.,Y,SeatZ(3990.)+Z);
            const V W(0.,DY,DZ),Normal=V(0.,-DZ,DY).GetSafeNormal(),D=Normal*3.5;
            Face(GreenCedar,A,B,B+W,A+W,Normal);
            Face(GreenCedar,A-D,B-D,B+W-D,A+W-D,-Normal);
            Face(GreenCedar,A,B,B-D,A-D,-W);
            Face(GreenCedar,A+W,B+W,B+W-D,A+W-D,W);
            Face(GreenCedar,A,A+W,A+W-D,A-D,-V::ForwardVector);
            Face(GreenCedar,B,B+W,B+W-D,B-D,V::ForwardVector);
        };
        for(int J=0;J<7;++J)Slat(36.+J*7.,0.,6.,0.);
        for(int J=0;J<5;++J)Slat(35.-J*1.5,12.+J*8.,-1.28,6.8);
        for(double X:{3554.,3690.,3832.,3968.}){
            const double H=SeatZ(X),Toe=X==3968.?16.:X==3554.?4.:2.;
            Box(Graphite,X-4.,X+4.,39.,80.,H-10.,H-3.);
            Rod(PowderSteel,V(X,44.,Toe-9.),V(X,55.,H-7.),3.5,7);
            Rod(PowderSteel,V(X,76.,Toe-9.),V(X,62.,H-7.),3.5,7);
            Rod(Graphite,V(X,39.,H-6.),V(X,25.,H+51.),3.2,7);
            Box(Graphite,X-6.,X+6.,35.,84.,Toe-8.,Toe+3.);
            if(X==3690.)continue;
            Rod(PowderSteel,V(X,33.,H+22.),V(X,77.,H+22.),2.5,7);
            Rod(PowderSteel,V(X,77.,H+22.),V(X,77.,H),2.5,7);
            for(double Y:{39.,81.})Rod(Zinc,V(X,Y,H-.2),V(X,Y,H+.55),.95,14);
        }
    }
