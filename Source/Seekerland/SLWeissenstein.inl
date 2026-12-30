    // Weissensteinstrasse at Schwarzenburgstrasse. Local U follows each approach.
    // Elevations sampled on the game triangles, not the tops of trees in the surface raster.
    void Weissenstein(){
        if(!FApp::CanEverRender() || !Host || Host->GetNetMode()==NM_DedicatedServer)return;
        const V SavedOrigin=Origin,SavedAlong=Along,SavedOut=Out;
        const double SavedSpan=Span;
        const V Up=V::UpVector;
        // A pair of rounded raised noses leave the centre of each crossing flush.
        auto Nose=[&](double U,double Across,double Z,double Rise,double Camber,double S){
            const V C(U,Across,Z),D(S,0,0);
            auto Rim=[&](int K,double Scale,double Height){
                const double T=(K%12)*PI/6.,X=80.*Scale*FMath::Cos(T),Y=78.*Scale*FMath::Sin(T);
                return C+V(X,Y,Height+X*Rise+Y*Camber);
            };
            for(int K=0;K<12;++K){
                const V A=Rim(K,1.,14.),B=Rim(K+1,1.,14.);
                const V E=Rim(K,.83,16.),F=Rim(K+1,.83,16.);
                Face(K%5?GraniteBase:CutStone,A-Up*21.,B-Up*21.,B,A,(A+B)*.5-C);
                Face(K%3?Cap:Chalk,A,B,F,E,Up);
                Face(Concrete,E,F,Rim(K+1,.001,16.),Rim(K,.001,16.),Up);
            }
            const V Base=C+Up*13.;
            Rod(Forged,Base,Base+Up*11.,17.,14);
            for(int J=0;J<4;++J)
                Rod(J%2?Canvas:Graphite,Base+Up*(11.+J*17.),Base+Up*(28.+J*17.),12.,14);
            Rod(Forged,Base+Up*79.,Base+Up*84.,13.,14);
            Rod(Zinc,Base+Up*83.,Base+Up*122.,3.,8);
            // Round keep-right sign, normal towards the approaching driver.
            const V P=Base+Up*116.;
            Rod(PowderSteel,P,P-D*2.,27.,18);
            Rod(Canvas,P-D*2.,P+D*1.5,27.,18);
            Rod(SbbBlue,P+D*1.5,P+D*2.2,25.,18);
            auto Ink=[&](double X,double H){return P+V(2.6*S,-S*X,H);};
            const V Gap=D*.08;
            Face(Canvas,Ink(-15,10)+Gap,Ink(-10,15)+Gap,Ink(12,-7)+Gap,Ink(7,-12)+Gap,D);
            Face(Canvas,Ink(-6,-8),Ink(8,-8),Ink(14,-14),Ink(-6,-14),D);
            Face(Canvas,Ink(8,6),Ink(14,6),Ink(14,-14),Ink(8,-8),D);
        };
        // The two sides of the crossing face each other. The inset lanterns are scenery.
        auto Mast=[&](double U,double Y,double Z,double S,const TCHAR* Street){
            const V F(U,Y,Z),N(0,S,0);
            Rod(Zinc,F-Up*8.,F+Up*(Street?359.:318.),5.6,10);
            Rod(Forged,F-Up*4.,F+Up*23.,8.2,14);
            Rod(Alloy,F+Up*20.,F+Up*23.,8.7,14);
            Box(TrafficYellow,U-8,U+8,Y-9,Y+9,Z+92,Z+118);
            Rod(Forged,F+Up*105.-N*9.,F+Up*105.-N*11.,5.,14);
            Rod(Brass,F+Up*105.-N*11.,F+Up*105.-N*12.,3.4,14);
            Box(Canvas,U-18,U+18,Y-11,Y+11,Z+236,Z+307);
            Box(Graphite,U-16,U+16,Y-12,Y+12,Z+238,Z+305);
            for(int J=0;J<2;++J){
                const V Lens=F+Up*(287.-J*32.);
                Rod(Forged,Lens+N*12.,Lens+N*14.,12.,14);
                Rod(J?Myrtle:Oxblood,Lens+N*14.,Lens+N*15.,10.,14);
                const V Hood=Lens+N*22.;
                Box(Graphite,U-13,U+13,Hood.Y-11,Hood.Y+11,Hood.Z+12,Hood.Z+14);
            }
            if(Street){
                Box(Alloy,U-93,U+93,Y-9,Y+9,Z+326,Z+355);
                Box(SbbBlue,U-91,U+91,Y-10,Y+10,Z+328,Z+353);
                Letter(Street,V(U,Y+11,Z+340),14.5,FColor(245,244,233));
            }
        };
        auto Inlet=[&](double U,double Y,double Z,double Rise,double Camber){
            auto Surface=[&](double X,double W,double H){return V(U+X,Y+W,Z+H+Rise*X+Camber*W);};
            auto Strip=[&](int32 Finish,double A,double B,double Half,double H){
                Face(Finish,Surface(A,-Half,H),Surface(B,-Half,H),Surface(B,Half,H),Surface(A,Half,H),Up);
            };
            Strip(Graphite,-31,31,18,2.15);
            Strip(Recess,-28,28,15,2.35);
            for(int J=-4;J<=4;++J)Strip(J==-2?Bronze:Lead,J*6.-1.,J*6.+1.,15,2.6);
        };
        // North-west. Street paint runs between U 1565 and 1935.
        Frame(V(-180936,88545,0),V(-182662,87325,0));
        Nose(1450,130,4583.7,.033,-.009,-1.);
        Nose(2050,130,4605.,.035,-.005,1.);
        Mast(1390,-715,4582.7,1.,nullptr);
        Mast(1390,780,4565.,-1.,nullptr);
        Inlet(2460,-480,4628.46,.062,-.005);
        // North-east, towards the stop of line 10.
        Frame(V(-178885,85436,0),V(-180245,87774,0));
        Nose(2140,0,4520.4,.034,.018,-1.);
        Nose(2680,0,4535.5,.023,.013,1.);
        Mast(2110,-700,4522.9,1.,TEXT("Schwarzenburgstrasse"));
        Mast(2110,913,4528.4,-1.,nullptr);
        Inlet(1780,-494,4506.,.028,-.034);
        // South-west, towards Koeniz.
        Frame(V(-181591,89275,0),V(-182936,90775,0));
        Nose(590,-25,4557.2,-.009,-.005,-1.);
        Nose(1180,-25,4550.4,-.015,0.,1.);
        Mast(1180,-745,4551.3,1.,nullptr);
        Mast(1180,720,4549.5,-1.,nullptr);
        Inlet(1600,495,4536.8,-.025,-.025);
        // South-east. In the Sueder facade frame the refuge follows Y=985.
        Frame(V(-179628,88938,0),V(-179055,89688,0));
        Nose(100,985,4558.8,-.003,.002,-1.);
        Nose(700,985,4576.4,-.014,-.010,1.);
        Mast(750,465,4582.9,1.,TEXT("Weissensteinstrasse"));
        Mast(750,1540,4576.,-1.,nullptr);
        Inlet(1020,600,4579.36,-.011,-.016);
        const V Centre(400,985,4567.81),Normal=V(-.046,.005,1.).GetSafeNormal();
        Rod(Graphite,Centre-Normal*3.,Centre+Normal*2.1,34.,24);
        Rod(Lead,Centre+Normal*2.1,Centre+Normal*2.6,30.5,24);
        for(int J=-2;J<=2;++J){
            const double Y=J*8.,X=FMath::Sqrt(625.-Y*Y);
            const V P=Centre+V(0,Y,2.8-.005*Y),D(X,0,.046*X);
            Face(Forged,P-D,P+D,P+D+V(0,2,0),P-D+V(0,2,0),Up);
        }
        Origin=SavedOrigin;Along=SavedAlong;Out=SavedOut;Span=SavedSpan;
    }
