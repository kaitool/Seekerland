// Eglise française, Zeughausgasse 8. Surveyed west wall and two independently aligned south walls.
    void FranzoesischeKirche(){
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
        Frame(V(-43644,-27946,0),V(-43855,-26843,0));
        auto Bay=[&](double X,double Y,double W,double Z,double H,double Rise,bool Gothic=false){
            Box(DeepGlass,X-W,X+W,Y,Y+2,Z,H);
            Box(Cap,X-W-26,X+W+26,Y-3,Y+24,Z-18,Z);
            for(double S:{-1.,1.}){
                Box(Grey,X+S*(W+10)-11,X+S*(W+10)+11,Y-4,Y+17,Z,H);
                Box(Lime,X+S*W-3,X+S*W+3,Y+3,Y+12,Z,H);
            }
            auto Arc=[&](int I,double R,double D){
                const double A=I*PI/16.,U=FMath::Cos(A);
                return V(X+(W+R)*U,Y+D,H+(Rise+R)*(Gothic?1.-FMath::Pow(FMath::Abs(U),1.46):FMath::Sin(A)));
            };
            for(int I=0;I<16;++I){
                const V P=Arc(I,0,2),Q=Arc(I+1,0,2);
                Face(DeepGlass,P,Q,V(Q.X,Q.Y,H-.1),V(P.X,P.Y,H-.1),V::RightVector);
                Face(I%4?Grey:Cap,Arc(I,0,17),Arc(I+1,0,17),Arc(I+1,21,17),Arc(I,21,17),V::RightVector);
                Face(Cap,P,Q,Arc(I+1,0,17),Arc(I,0,17),V(0,0,-1));
                Rod(Lime,Arc(I,1,14),Arc(I+1,1,14),3.,5);
            }
            if(!Gothic)for(int I=2;I<=14;I+=2)Rod(Grey,V(X,Y+6,H),Arc(I,0,6),1.6,4);
            for(int I=-2;I<=2;++I){
                const double U=I/3.,D=X+U*W;
                Box(I?Zinc:Grey,D-2,D+2,Y+3,Y+8,Z,H+Rise*(Gothic?1.-FMath::Pow(FMath::Abs(U),1.46):FMath::Sqrt(1.-U*U)));
            }
            for(double L=H;L>Z;L-=67.)Box(Zinc,X-W,X+W,Y+3,Y+7,L-2,L+2);
        };
        // Curved shoulders descending from the triangular pediment to the two aisles.
        Box(PaintedPlaster,0,1123,-8,5,3890,5592);
        constexpr double C=561.5;
        for(double S:{-1.,1.}){
            const double X=C+S*C,Y=S<0?-73.:-36.,E=X+S*664.;
            const double L=FMath::Min(X,E),R=FMath::Max(X,E);
            Box(PaintedPlaster,L,R,Y-21,Y,3890,4810);
            Box(Grey,L,R,Y-6,Y+16,3880,S<0?4005:4065);
            Bay(X+S*310,Y+1,94,4148,4601,108);
            auto Scroll=[&](int I){
                const double A=I*PI/32.;
                return V(X+S*(625.-625.*FMath::Cos(A)),Y+6,5440.-613.*FMath::Sin(A));
            };
            for(int I=0;I<16;++I){
                const V P=Scroll(I),Q=Scroll(I+1);
                Face(PaintedPlaster,P,Q,V(Q.X,Q.Y,4799),V(P.X,P.Y,4799),V::RightVector);
                Rod(Grey,P,Q,26.,8);
                Rod(Cap,P+V(0,18,8),Q+V(0,18,8),6.,6);
            }
            for(double P:{X+S*48.,E-S*42.})for(int J=0;J<16;++J)
                Box(WarmAshlar,P-45,P+45,Y-4,Y+17,3910+54*J,3962+54*J);
            for(double P:{X-S*46.,X-S*262.}){
                Box(Grey,P-40,P+40,4,27,3965,5572);
                for(double Z:{4720.,5493.})Box(Cap,P-49,P+49,5,36,Z,Z+53);
            }
            Box(Cap,L-12,R+12,Y-16,Y+38,4769,4814);
            const V A(X,22,5580),B(C,22,5855);
            Face(PaintedPlaster,A,B,V(C,22,5575),V(X,22,5575),V::RightVector);
            Rod(Grey,A,B,33.,8);
            Rod(Cap,A+V(0,18,26),B+V(0,18,26),11.,6);
        }
        for(double Z:{4774.,5532.}){
            Box(Grey,-24,1147,-14,42,Z-15,Z+36);
            Box(Cap,-32,1155,-15,57,Z+36,Z+52);
        }
        Bay(C,7,120,4854,5341,127);
        Bay(C,8,153,3986,4487,165);
        for(double S:{-1.,1.}){
            const double X=C+S*76.;
            Box(Oak,X-75,X+75,13,22,3950,4489);
            for(int I=0;I<3;++I){
                const double Z=4015.+153.*I;
                Box(Bronze,X-60,X+60,21,24,Z,Z+132);
                Box(Oak,X-52,X+52,24,26,Z+9,Z+123);
            }
            Rod(Brass,V(C+19*S,31,4079),V(C+19*S,31,4148),3.,8);
            Box(Grey,X+S*121-17,X+S*121+17,5,42,3950,4600);
        }
        Box(Cap,C-30,C+30,6,47,4634,4719);
        // South aisle, lower overhang and the seven high bays of the nave.
        Frame(V(-43940,-26168,0),V(-39122,-25217,0));
        Box(PaintedPlaster,0,4910,-7,6,3890,4804);
        Box(Grey,0,4910,-7,12,3870,4070);
        Box(Cap,0,4910,-25,37,4750,4797);
        Rod(Bronze,V(-8,46,4795),V(4910,46,4795),10.);
        for(double X:{60.,1880.,3390.,4850.}){
            Rod(Bronze,V(X,17,3900),V(X,17,4706),6.,6);
            Rod(Bronze,V(X,17,4706),V(X,46,4741),6.,6);
            Rod(Bronze,V(X,46,4741),V(X,46,4794),6.,6);
        }
        for(double X:{558.,1182.,1805.,2428.,3051.,3674.})Bay(X,7,82,4170,4564,111);
        Bay(4390,7,130,3985,4564,130);
        Box(Pine,4260,4520,16,22,3945,4410);
        for(double X:{4378.,4402.})Rod(Brass,V(X,26,4070),V(X,26,4095),2.2,6);
        for(double X:{4326.,4454.})for(int I=0;I<3;++I){
            const double Z=4000.+132.*I;
            Box(Bronze,X-56,X+56,22,25,Z,Z+117);
            Box(Pine,X-50,X+50,25,27,Z+7,Z+110);
        }
        Box(Cap,4226,4554,8,48,4410,4443);
        Frame(V(-43007,-26582,0),V(-39318,-25845,0));
        Box(PaintedPlaster,-575,3760,-9,7,5080,5509);
        for(int J=0;J<7;++J)Bay(-234.+604.*J,9,81,5172,5347,95);
        Frame(V(-38768,-25753,0),V(-37322,-25516,0));
        Box(PaintedPlaster,-200,1460,-56,-17,3830,5507);
        for(int J=0;J<4;++J){
            const double X=J*383.;
            Box(WarmAshlar,X-30,X+30,-24,11,3840,5508);
            if(J%2==0)Rod(Bronze,V(X,17,3860),V(X,17,5497),5.,6);
            Bay(X+186,2,97,4188,5175,235,true);
        }
        Frame(V(-38968,-26439,0),V(-38967,-26439,0));
        for(int J=0;J<8;++J){
            auto Tip=[](int I,double R,double H){return V(FMath::Cos(I*PI/4.)*R,FMath::Sin(I*PI/4.)*R,H);};
            const V N=Tip(J,1,0);
            Face(J%2?Copper:CopperShade,Tip(J,119,6790),Tip(J+1,119,6790),Tip(J+1,4,7947),Tip(J,4,7947),N);
            Rod(CopperShade,Tip(J,119,6790),Tip(J,4,7947),2.,5);
        }
        Rod(Brass,V(0,0,7940),V(0,0,8010),4.,8);
    }
