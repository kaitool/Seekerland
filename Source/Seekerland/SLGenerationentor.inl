    // Burgerspital, southern risalit and the public passage from Bubenbergplatz.
    // Surveyed open ends are paired with the 7+4 removed wall triangles in BernPreview.
    // The reception layout is an interpretation, the octagon is on the terrain crest.
    void Generationentor()
    {
        Frame(V(-94510,-11635,0),V(-93564,-11866,0));
        const V O=Origin,U=Along,Up=V::UpVector,Front=V::RightVector;
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        constexpr double C=485.,F=4216.;
        Box(Stone,-1,353,-48,4,3829,5642);
        Box(Stone,617,975,-48,4,3829,5642);
        Box(Stone,353,617,-48,4,4609,5642);
        Arch(C,4,4500,132,94,52,4609);
        // Return wall follows the actual diagonal upper edge of the removed face.
        for(double Y:{-1437.,-1407.})
            Face(Stone,V(303,Y,4620),V(663,Y,4620),V(663,Y,5256),V(303,Y,5732),Y< -1420.?-Front:Front);
        Box(Stone,228,353,-1438,-1407,3829,4654);
        Box(Stone,617,742,-1438,-1407,3829,4654);
        Frame(O+U*970.,O);
        Arch(C,1438,4496,132,119,31,4620);
        Frame(O,O+U*974.);
        Box(Stone,224,246,-1411,-45,3829,4653);
        Box(Stone,724,746,-1411,-45,3829,4653);
        Box(Stone,239,731,-1408,-47,4638,4655);
        Box(Slate,238,732,-1550,110,4188,F);
        Box(Stone,247,350,-889,-445,F,4312);
        // Walkable, gently graded centre path with a splayed gravel edge.
        constexpr double Yp[]={-1550,-2040,-2770,-3375,-3670};
        constexpr double Zp[]={F,4207.5,4207.5,4206.,4219.};
        for(int I=0;I<4;++I){
            const V A(329,Yp[I],Zp[I]),B(329,Yp[I+1],Zp[I+1]),Across(312,0,0);
            Face(Slate,A,A+Across,B+Across,B,Up);
            if(Draw)Face(HonedLimestone,A+Up*.45,A+Across+Up*.45,B+Across+Up*.45,B+Up*.45,Up);
            for(double S:{-1.,1.}){
                const V Shift=S>0.?Across:V::ZeroVector,Slope(23*S,0,-20);
                Face(Stone,A+Shift,B+Shift,B+Shift+Slope,A+Shift+Slope,Up);
            }
        }
        // Octagonal fountain, closed collision on both the steps and coping.
        const V Hub(C,-3870,0);
        auto Collar=[&](int M,double A,double B,double Z,double H){
            auto Point=[&](int J,double R,double T){double W=(J+.5)*PI/4.;return Hub+V(R*FMath::Cos(W),R*FMath::Sin(W),T);};
            for(int J=0;J<8;++J)
                Face(M,Point(J,A,Z),Point(J+1,A,Z),Point(J+1,B,H),Point(J,B,H),Z==H?Up:Point(J,1.,0)-Hub);
        };
        Collar(Stone,257,257,4180,4225); Collar(Stone,257,211,4225,4225);
        Collar(Stone,211,211,4225,4300); Collar(Stone,211,.001,4300,4300);
        Rod(Stone,Hub+Up*4290,Hub+Up*4530,35.,16);
        for(double S:{-1.,1.}){
            const double X=C+260*S,Z=S<0.?4202.:4198.;
            Block(X,-2815,Z+25,26,99,29);
            if(!Draw)continue;
            for(double Y:{-2886.,-2744.}){
                Rod(Forged,V(X-19,Y,Z-7),V(X-19,Y,Z+42),2.4,6);
                Rod(Forged,V(X+19,Y,Z-7),V(X+19,Y,Z+42),2.4,6);
                Rod(Forged,V(X-22,Y,Z+41),V(X+22,Y,Z+41),2.4,6);
                Rod(Forged,V(X+21*S,Y,Z+41),V(X+31*S,Y,Z+87),2.1,6);
            }
            for(int I=0;I<4;++I){
                Box(RedMetal,X-24+12*I,X-13+12*I,-2915,-2715,Z+42,Z+46);
                const double B=X+S*(21+2.3*I);
                Box(RedMetal,B-2,B+2,-2915,-2715,Z+50+10*I,Z+59+10*I);
            }
        }
        if(!Draw){Frame(V::ZeroVector,V::ForwardVector);return;}
        Collar(GraniteBase,258,258,4190,4225);
        Collar(PolishedSill,211,217,4288,4300);
        Collar(HonedLimestone,217,217,4300,4309);
        Collar(HonedLimestone,217,192,4309,4309);
        Collar(Glass,194,1,4302,4302);
        Collar(CutStone,83,51,4301,4380);
        Collar(WarmAshlar,51,63,4380,4391);
        Collar(PaleStone,63,37,4391,4398);
        Collar(CutStone,38,49,4501,4530);
        Rod(PolishedSill,Hub+Up*4529,Hub+Up*4542,55.,16);
        Rod(Copper,Hub+Up*4542,Hub+Up*4590,24.,16);
        for(double S:{-1.,1.}){
            Rod(Bronze,Hub+V(20*S,0,4438),Hub+V(96*S,0,4438),5.);
            Rod(ClearPane,Hub+V(94*S,0,4436),Hub+V(99*S,0,4303),1.25,5);
        }
        // Recessed lobby, floor modules and open wrought-iron leaves folded to the returns.
        auto Sheet=[&](int M,double L,double R,double Y,double Z,double T){
            Face(M,V(L,Y,Z),V(R,Y,Z),V(R,Y,T),V(L,Y,T),Front);
        };
        for(int I=0;I<18;++I)for(int J=0;J<6;++J){
            const double X=246.+J*79.66,Y=-1550.+I*92.2;
            Face(ConcourseGranite,V(X,Y,F+.5),V(X+79,Y,F+.5),V(X+79,Y+91.4,F+.5),V(X,Y+91.4,F+.5),Up);
        }
        for(double S:{-1.,1.}){
            const double X=C+136*S;
            for(int I=0;I<=8;++I)
                Rod(Forged,V(X,-49-15*I,4224),V(X,-49-15*I,4500),1.1,5);
            for(double Z:{4223.,4262.,4460.,4499.})Box(Graphite,X-2,X+2,-175,-45,Z,Z+5);
            const double L=C+238*S;
            Box(AgedLime,L-2,L+2,-1407,-48,4220,4638);
            Box(GraniteBase,L-3,L+3,-1407,-48,F,4244);
            for(double Y:{-256.,-665.,-1110.}){
                Box(PaleStone,L-7,L+7,Y-148,Y+148,4256,4509);
                Box(S<0.&&Y== -665.?RailBlue:DeepGlass,L-8,L+8,Y-135,Y+135,4268,4497);
                for(int I=-2;I<=2;++I)Box(Canvas,L-10,L+10,Y+I*45-2,Y+I*45+2,4268,4497);
                for(double Z:{4342.,4418.})Box(Canvas,L-10,L+10,Y-135,Y+135,Z,Z+3);
            }
        }
        for(double Y:{-265.,-760.,-1210.}){
            Rod(Lead,V(C,Y,4638),V(C,Y,4567),1.2);
            Box(LitShade,C-15,C+15,Y-15,Y+15,4526,4569);
            for(double Z:{4525.,4569.})Box(Forged,C-17,C+17,Y-17,Y+17,Z,Z+3);
            for(double X:{469.,501.})for(double D:{Y-16.,Y+16.})Rod(Forged,V(X,D,4525),V(X,D,4570),1.,4);
        }
        Glow(V(C,-704,4502),980.f,778.f,3250.f,3100.f);
        Box(Oak,246,351,-890,-444,F,4313);
        Box(WalnutSeat,244,357,-896,-438,4313,4319);
        for(double Y:{-720.,-570.}){
            Box(Graphite,292,299,Y-27,Y+27,4326,4361);
            Box(Lead,286,297,Y-3,Y+3,4319,4332);
        }
        QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot.SM_PlantPot"),V(296,-999,F),135.,21.,79.);
        QuartierProp(TEXT("/Game/SDG/Packs/Exec_Office/Furniture_Starter/Meshes/SM_Ottoman_Exec_01.SM_Ottoman_Exec_01"),V(660,-920,F),47.,35.,88.);
        Frame(O,O+V(-231,-946,0));
        Letter(TEXT("Empfang"),V(667,353,4276),21.,FColor::White);
        Frame(O,O+U*974.);
        for(double X:{397.,573.}){
            Rod(Brass,V(X,-215,4523),V(X,-215,4638),1.1,5);
            Rod(Brass,V(X,-1398,4524),V(X,-1398,4638),1.1,5);
        }
        Box(Graphite,373,597,-220,-211,4487,4523);
        Letter(TEXT("Innenhof"),V(C,-210,4505),24.,FColor::White);
        // Bubenbergplatz. Banded stone, fanlight and single-axis arched niche.
        auto Bow=[&](int M,double X,double Y,double Z,double Radius,double Rise,double Rim){
            for(int J=0;J<20;++J){
                auto P=[&](int I,double W){
                    const double A=(I-10)*PI/20.;
                    return V(X+(Radius+W)*FMath::Sin(A),Y,Z+(Rise+W)*FMath::Cos(A));
                };
                Face(M,P(J,0),P(J+1,0),P(J+1,Rim),P(J,Rim),Front);
            }
        };
        for(double S:{-1.,1.}){
            const double X=C+352*S;
            Box(GraniteBase,X-127,X+127,3,27,4180,4264);
            for(int I=0;I<14;++I)Box(CutStone,X-127,X+127,3,20,4265+34*I,4297+34*I);
            for(int I=0;I<10;++I)Box(WarmAshlar,X-61,X+61,4,23,4780+80*I,4856+80*I);
            for(double A:{195.,255.}){
                const double X0=C+A*S;
                Box(Cap,X0-16,X0+16,3,48,4610,4751);
                Box(PaleStone,X0-26,X0+26,10,51,4718,4740);
            }
            Box(PaleStone,C+145*S-13,C+145*S+13,2,30,4211,4504);
            Box(Cap,C+192*S-13,C+192*S+13,3,21,4800,5328);
            Rod(CutStone,V(C+123*S,19,5175),V(C,19,5226),12.,5);
            Patina(TEXT("WaterStain_02"),V(X,21,4315),203,178,2,.20);
        }
        Bow(Cap,C,24,5328,180,167,24);
        Bow(PaleStone,C,28,5328,175,162,6);
        Bow(GraniteBase,C,25,4742,183,38,21);
        Bow(PaleStone,C,32,4742,180,38,9);
        Bow(Forged,C,10,4500,127,89,5);
        for(int J=1;J<=9;++J)
            Rod(Forged,V(C,11,4500),V(C+130*FMath::Cos(J*PI/10.),11,4500+92*FMath::Sin(J*PI/10.)),1.5,5);
        Box(Forged,352,618,8,15,4494,4502);
        Box(GraniteBase,361,609,3,19,4622,4713);
        Letter(TEXT("CHRISTO"),V(C,21,4679),25.,FColor(238,210,145));
        Letter(TEXT("IN PAVPERIBVS"),V(C,21,4646),18.,FColor(238,210,145));
        QuartierWindow(C,6,4840,138,257,4,4);
        QuartierWindow(C,6,5273,119,139,4,6);
        for(double Z:{5160.,5235.})Box(Cap,C-130,C+130,3,30,Z,Z+13);
        Box(Cap,-3,978,2,40,5615,5641);
        Bow(CutStone,C,16,5642,469,177,24);
        Box(Graphite,103,184,18,41,4211,4437);
        Letter(TEXT("Berner"),V(143,43,4380),14.,FColor::White);
        Letter(TEXT("Generationenhaus"),V(143,43,4361),8.,FColor::White);

        // Eight measured arcade axes flanking the courtyard gate.
        Frame(O+U*970.,O);
        Box(Cap,317,653,1435,1554,4684,4706);
        for(int I=0;I<=20;++I)Rod(Forged,V(323+16*I,1547,4705),V(323+16*I,1547,4794),1.6,4);
        for(double Z:{4717.,4794.})Box(Bronze,320,650,1544,1552,Z,Z+4);
        for(double X:{324.,646.})Box(Bronze,X-3,X+3,1435,1545,4794,4798);
        QuartierWindow(C,1439,4705,134,292,4,1);
        QuartierWindow(C,1439,5183,131,190,4,7);
        for(double X:{-700.,-398.,-96.,199.,774.,1067.,1366.,1669.}){
            const bool Near=FMath::Abs(X-C)<340.;
            const double Y=Near?1459.:1379.;
            Sheet(DeepGlass,X-91,X+91,Y,4205,4530);
            for(int J=0;J<16;++J){
                auto Edge=[&](int I){
                    const double A=(I-8)*PI/16.;
                    return V(X+91*FMath::Sin(A),Y,4530+91*FMath::Cos(A));
                };
                V A=Edge(J),B=Edge(J+1);
                Face(Glass,A,B,V(B.X,Y,4529),V(A.X,Y,4529),Front);
                if(J%2)Rod(Canvas,V(X,Y+2,4530),A+Front*2.,1.6,4);
            }
            Bow(CutStone,X,Y+6,4530,91,91,12);
            for(int J=-3;J<=3;++J)Sheet(Canvas,X+J*30-2,X+J*30+2,Y+4,4206,4532);
            for(int J=0;J<7;++J)Sheet(Canvas,X-91,X+91,Y+4.6,4226+50*J,4230+50*J);
            Box(GraniteBase,X-96,X+96,Y-4,Y+13,4180,4224);
            PlasterSkin(AgedLime,X-103,X+103,Y,4645,5605,4645);
            for(double Z:{4640.,5094.,5576.})Box(Cap,X-107,X+107,Y-7,Y+16,Z,Z+15);
            QuartierWindow(X,Y+1,4730,124,252,4,3);
            QuartierWindow(X,Y+1,5205,124,190,4,8);
            if(Near)Patina(TEXT("WaterStain_03"),V(X,Y+2,5050),169,131,2,.16);
        }
        Box(Graphite,349,621,1394,1401,4483,4524);
        Letter(TEXT("Bubenbergplatz"),V(C,1403,4503),21.,FColor::White);
        Frame(O,O+U*974.);
        QuartierProp(TEXT("/Game/NorwayMaple/Geometry/SimpleWind/SM_NorwayMaple_Field_02.SM_NorwayMaple_Field_02"),V(78,-2224,4191),437.,-19.,302.);
        Frame(V::ZeroVector,V::ForwardVector);
    }
