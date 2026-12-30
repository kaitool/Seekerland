// Wildhainweg 3, Stadtbach. North reception and west return, on the measured
// shell. The survey already has the gable, both roof planes and the west eave.
// Reference: Stadt Bern, Erwerb Liegenschaftsportfolio SNF (2023), p. 3.
void Wildhain()
{
    const V NW(-148460,-30250,0),NE(-147242,-30505,0),SW(-147992,-28035,0);
    Frame(NE,NW);
    Block(211,62,4486,107,39,59);
    Frame(NW,SW);
    Block(-420,108,4510,32,8,97);
    Block(-525,108,4500,16,12,86);
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    auto Skin=[&](int Id,double X,double R,double D,double Z,double H){
        Face(Id,V(X,D,Z),V(R,D,Z),V(R,D,H),V(X,D,H),V::RightVector);
    };
    // Recess, cream transom, returns, split lights and folded zinc sill.
    auto OfficeLight=[&](double C,double W,double Z,double H,int Lites,int Seed){
        const double L=C-W*.5,R=C+W*.5,Bar=Z+.72*H;
        Skin(Recess,L-6,R+6,8,Z-4,Z+H+6);
        Skin(Seed%3?DeepGlass:Glass,L,R,9,Z,Z+H);
        if(Seed%4==2){
            const double Drop=H*(.13+.045*(Seed%6));
            Skin(Grey,L,R,10,Z+H-Drop,Z+H);
            for(double K=4;K<Drop;K+=5.)Skin(Lime,L,R,10.4,Z+H-K,Z+H-K+1.);
        }
        for(double X:{L,R})Box(PaleStone,X-4,X+4,4,17,Z-3,Z+H+6);
        Box(PaleStone,L-5,R+5,5,17,Z+H,Z+H+6);
        Box(HonedLimestone,L-9,R+9,5,23,Z-8,Z);
        Skin(Zinc,L-10,R+10,23.5,Z-3,Z);
        for(int K=1;K<Lites;++K){
            const double X=L+W*K/Lites;
            Skin(Chalk,X-2,X+2,12,Z,Z+H);
        }
        Skin(Chalk,L,R,13,Bar-3,Bar+3);
        if(H>130.)Skin(Chalk,L,R,13,Z+H*.37,Z+H*.37+2.);
    };
    auto BaseWall=[&](double Run,double Toe){
        PlasterSkin(PaintedPlaster,0,Run,4,Toe-88,4770,Toe);
        // Low courses are painted over. Leave only the recessed bed lines visible.
        for(double Z=Toe+5.;Z<4764.;Z+=8.3)Skin(Lime,1,Run-1,4.6,Z,Z+.62);
        Box(Cap,0,Run,0,9,4761,4776);
        Box(Zinc,0,Run,4,11,4776,4778);
        Skin(PaleStone,0,Run,4,4777,5184);
    };
    Frame(NE,NW);
    // Reconstruct the six-metre survey cells and their shared diagonal under the
    // asphalt. No blocking slab and no dependence on the order cells stream in.
    auto Court=[&](double U,double D,double Lift){
        static constexpr int16 Grid[4][6]={
            {4477,4457,4474,4486,4502,4395},{4459,4428,4446,4462,4467,4461},
            {4467,4411,4420,4430,4429,4406},{4421,4395,4406,4413,4421,4341}};
        const V P=At(V(U,D,0));
        const double A=(P.X+149400.)/600.,B=(P.Y+31800.)/600.;
        const int I=FMath::Clamp(FMath::FloorToInt(A),0,4),J=FMath::Clamp(FMath::FloorToInt(B),0,2);
        const double X=A-I,Y=B-J;
        const double H=X+Y<=1.?Grid[J][I]*(1.-X-Y)+Grid[J][I+1]*X+Grid[J+1][I]*Y:
            Grid[J+1][I+1]*(X+Y-1.)+Grid[J+1][I]*(1.-X)+Grid[J][I+1]*(1.-Y);
        return V(U,D,H+Lift);
    };
    for(int I=0;I<27;++I)for(int J=0;J<12;++J){
        const double U=-272.+I*64.,D=J*64.;
        Face(Asphalt,Court(U,D,1.55),Court(U+64,D,1.55),Court(U+64,D+64,1.55),Court(U,D+64,1.55),V::UpVector);
    }
    for(double U:{-150.,98.,346.})for(int J=0;J<8;++J){
        const double D=214.+54.*J;
        if(J==2 && U==98.)continue;
        Face(Chalk,Court(U,D,2.8),Court(U+6,D,2.8),Court(U+6,D+53,2.8),Court(U,D+53,2.8),V::UpVector);
    }
    // Lower annex, timber-clad gable and paired barge boards.
    Skin(Grey,-316,0,-13,4394,5054);
    Box(Zinc,-316,0,-27,-7,5054,5067);
    OfficeLight(-166,123,4814,220,2,2);
    BaseWall(Span,4414);
    Face(PaleStone,V(0,4,5184),V(Span,4,5184),V(Span,4,5236),V(638,4,5598),V::RightVector);
    for(double X=18;X<Span;X+=15.8){
        const double Top=5594.-FMath::Abs(X-638.)*(X<638. ? .648 : .597);
        Skin(Lime,X,X+.85,5,4779,Top);
    }
    for(double X:{158.,397.,636.,875.,1114.}){
        const bool Centre=X==636.;
        OfficeLight(X,Centre?145.:100.,Centre?4806.:4847.,Centre?275.:223.,2,int(X));
        if(X>200. && X<1000.)OfficeLight(X,Centre?146.:76.,5158.,Centre?180.:147.,2,int(X)+1);
    }
    OfficeLight(637,65,5420,94,2,3);
    for(double X:{-13.,1354.}){
        const V A(X,X<0?88.:109.,X<0?5175.:5171.),B(637,108,5598);
        Face(PaleStone,A,B,B-V(0,0,23),A-V(0,0,23),V::RightVector);
        // The surveyed roof is one-sided. Return the lining from behind
        // the barge board to just inside the gable, below the roof skin.
        const V Drop(0,0,17),Return(A.X,-2,A.Z);
        Face(PaleStone,A-Drop,B-Drop,V(B.X,-2,B.Z)-Drop,Return-Drop,-V::UpVector);
        if(X>0.){
            // Continue behind the gable, without drawing two overlapping
            // soffits at the corner. Follow the measured west drip edge.
            const V End(1357.6,-2341.5,5170);
            const V Inset(-120,0,120.*(B.Z-A.Z)/(A.X-B.X));
            Face(PaleStone,Return-Drop,End-Drop,End+Inset-Drop,Return+Inset-Drop,-V::UpVector);
        }
        Rod(Zinc,A+V(0,2,1),B+V(0,2,1),3.2,5);
        for(double T:{.19,.77}){
            const V Q=A+(B-A)*T;
            Rod(PaleStone,V(Q.X,5,Q.Z-65),Q-V(0,9,17),5.,5);
        }
    }
    // Glazed vestibule in front of the retained collision wall. Separated
    // door tracks, sidelight frames, opaque reveal, steel canopy and intercom.
    Skin(Graphite,416,845,6,4415,4732);
    for(int I=0;I<4;++I){
        const double L=425.+102.*I;
        Skin(I==0||I==3?Glass:DeepGlass,L,L+99,10,4420,4692);
        Skin(Glass,L,L+99,10,4696,4725);
        Skin(ShopPane,L,L+99,16+I%2*2,4420,4725);
        Box(Alloy,L-4,L+1,8,21,4414,4730);
        Skin(Chalk,L,L+99,23,4568,4571);
    }
    Box(Alloy,830,837,8,21,4414,4730);
    Box(Alloy,416,845,10,22,4690,4696);
    Box(BridgeSteel,405,851,1,142,4727,4739);
    Box(Zinc,403,853,136,145,4736,4742);
    for(double X:{447.,814.})Rod(Forged,V(X,8,4806),V(X,130,4739),1.7,5);
    Box(SbbBlue,526,734,21,25,4696,4725);
    Letter(TEXT("SNF     FNS"),V(630,26,4710),17.,FColor::White);
    Box(Zinc,874,893,5,16,4544,4579);
    for(int K=0;K<6;++K)Skin(Graphite,878,889,16.4,4563.+2*K,4564.+2*K);
    Box(Brass,881,887,16,17,4550,4556);
    for(int K=0;K<27;++K){
        const double U=524.+8.*K;
        Face(Graphite,Court(U,29,3.1),Court(U+5.,29,3.1),Court(U+5.,45,3.1),Court(U,45,3.1),V::UpVector);
    }
    Cycle(147,49,Oxblood,4429.,-.6);
    Cycle(164,84,RailShade,4430.,-.5);
    Patina(TEXT("WaterStain_01"),V(53,4,4533),70,180,1,.27);
    Patina(TEXT("WaterStain_03"),V(1086,4,4655),108,178,1,.23);

    Frame(NW,SW);
    BaseWall(Span,4352);
    Skin(PaleStone,0,Span,4,5184,5236);
    // Five pairs on the long elevation. The two central recesses are blind.
    for(int I=0;I<5;++I){
        const double Pair=225.+454.*I;
        for(double X:{Pair-76.,Pair+76.}){
            if(I==2){
                Skin(Lime,X-57,X+57,7,4840,5075);
                Skin(PaleStone,X-52,X+52,8,4844,5071);
                Box(HonedLimestone,X-65,X+65,5,22,4831,4840);
            }else OfficeLight(X,107,4840,231,2,I*6+int(X));
        }
        for(double X:{Pair-178.,Pair+178.})Skin(Chalk,X-3,X+3,6,4779,5198);
    }
    // Low segmental arches, grilles and two steel tie bars.
    for(double X:{799.,1456.,1995.}){
        const double Z=4452.,H=4632.;
        Skin(DeepGlass,X-41,X+41,7,Z,H);
        for(int I=0;I<10;++I){
            auto Top=[&](int J,double R){
                const double T=J*.2-1.;
                return V(X+T*(41.+R),8,H+(1.-T*T)*12.+R);
            };
            const V A=Top(I,0),B=Top(I+1,0);
            Face(DeepGlass,V(A.X,8,H-1),V(B.X,8,H-1),B,A,V::RightVector);
            Face(Cap,A,B,Top(I+1,7),Top(I,7),V::RightVector);
        }
        for(int I=-3;I<=3;++I)Rod(Forged,V(X+I*11.,13,Z),V(X+I*11.,13,H+10-I*I),1.3,5);
        for(double H0:{Z+45,H-35})Box(Forged,X-46,X+46,10,14,H0,H0+4);
        Box(Zinc,X-50,X+50,6,19,Z-6,Z);
    }
    // Existing roof drip edge is 110 cm out. Exposed rafter tails track that slope.
    for(int K=0;K<34;++K){
        const double X=K*70.-28.;
        const V A(X-5,4,5218),B(X-5,111,5154),D(10,0,0),H(0,0,14);
        for(double Side:{0.,1.}){
            const V Offset=D*Side;
            Face(PaleStone,A+Offset,B+Offset,B+Offset+H,A+Offset+H,Side?V::ForwardVector:-V::ForwardVector);
        }
        Face(Chalk,A,B,B+D,A+D,-V::UpVector);
        Face(PaleStone,B,B+D,B+D+H,B+H,V::RightVector);
    }
    Rod(Zinc,V(-104,113,5169),V(2348,113,5166),6.,8);
    Rod(Zinc,V(29,20,4400),V(29,20,5122),5.1,8);
    Rod(Zinc,V(29,20,5122),V(29,113,5169),5.1,8);
    for(int I=0;I<4;++I)Box(Forged,21,37,7,26,4448+I*201,4451+I*201);
    Patina(TEXT("WaterStain_03"),V(42,4,4565),76,261,1,.32);
    Patina(TEXT("WaterStain_02"),V(229,4,4800),164,42,1,.26);
    Patina(TEXT("WaterStain_01"),V(1939,4,4709),92,98,1,.24);
    // Two small irregular blue-grey marks embedded in the painted brickwork.
    for(double U:{961.,1110.}){
        const double W=U<1000.?1.:.67;
        const V Stroke[]={{0,0,38},{31,0,68},{20,0,5},{68,0,65},{51,0,11},
                         {81,0,40},{59,0,57},{24,0,0},{94,0,18}};
        auto Ink=[&](int J){return V(U,5.7,4462)+Stroke[J]*W;};
        for(int I=1;I<9;++I)Face(RailShade,Ink(I-1),Ink(I),Ink(I)+V(-2,0,4),Ink(I-1)+V(-2,0,4),V::RightVector);
    }
    // Freestanding sign and meter on the edge of the forecourt.
    Box(GraniteBase,-458,-382,93,124,4406,4425);
    Box(PaleStone,-451,-389,100,116,4425,4616);
    Skin(SbbBlue,-450,-390,117,4567,4615);
    Letter(TEXT("3"),V(-420,118,4591),36.,FColor::White);
    Letter(TEXT("SNF"),V(-420,118,4546),16.,FColor(26,65,123));
    Letter(TEXT("FNS"),V(-420,118,4528),16.,FColor(26,65,123));
    Rod(BridgeSteel,V(-525,108,4410),V(-525,108,4528),6.,7);
    Box(PowderSteel,-544,-506,95,121,4510,4588);
    Skin(SbbBlue,-542,-508,122,4562,4586);
    Letter(TEXT("P"),V(-525,123,4574),19.,FColor::White);
    Skin(FactoryGlass,-537,-513,122,4544,4558);
    Box(Zinc,-532,-518,121,123,4524,4531);
    QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                 V(1248,21,4361),28.,92.,34.);
}
