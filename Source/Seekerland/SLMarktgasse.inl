// Between Kaefigturm and Zytglogge. Slide the inventory points to the median of
// the two surveyed tracks. Dimensions in cm, faces in each fountain's own frame.
void Marktbrunnen(bool Seiler,bool Detail)
{
    const V Foot=Seiler?V(-57000,-17654,4165):V(-40800,-14993,4109);
    Frame(Foot,Foot+(Seiler?V(1000,279,0):V(1000,61,0)));
    const V Up=V::UpVector;
    const double Long=Seiler?157.:187.,Wide=Seiler?73.:89.;
    const bool Render=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    if(!Detail){
        // The short ends leave a bypass. The stepped edge is walkable, the bowl is not.
        Block(0,0,50,Long-43,Wide,47);
        Block(0,0,50,Long,Wide-34,47);
        Block(0,0,297,28,28,200);
        for(double S:{-1.,1.})Block(S*(Long+78.),0,27,9,9,34);
    }
    if(!Render)return;
    auto Radial=[](double T){return V(FMath::Cos(T),FMath::Sin(T),0);};
    auto Profile=[&](int Id,V Base,double X,double Y,double H,double A,double B,int N=12){
        for(int I=0;I<N;++I){
            const V P=Radial(2.*UE_DOUBLE_PI*I/N),Q=Radial(2.*UE_DOUBLE_PI*(I+1)/N);
            Face(Id,Base+V(P.X*X,P.Y*Y,0),Base+V(Q.X*X,Q.Y*Y,0),
                Base+V(Q.X*A,Q.Y*B,H),Base+V(P.X*A,P.Y*B,H),P+Q);
        }
    };
    if(!Detail){
        // Eight unequal sides, a low plinth, recessed stonework and an overhanging coping.
        auto Corner=[&](int I,double Margin,double Z){
            const double L=Long+Margin,W=Wide+Margin;
            const V Ring[]={{L,W-36,Z},{L-44,W,Z},{44-L,W,Z},{-L,W-36,Z},
                            {-L,36-W,Z},{44-L,-W,Z},{L-44,-W,Z},{L,36-W,Z}};
            return Ring[I%8];
        };
        auto Course=[&](int Id,double R,double Z,double T,double H){
            for(int I=0;I<8;++I){
                const V A=Corner(I,R,Z),B=Corner(I+1,R,Z),C=Corner(I+1,T,H),D=Corner(I,T,H);
                Face(Id,A,B,C,D,(B-A)^(D-A));
            }
        };
        Course(GraniteBase,17,-19,17,12);
        Course(HonedLimestone,17,12,12,16);
        Course(CutStone,12,16,-6,16);
        Course(GraniteBase,-6,16,-6,27);
        Course(CutStone,-6,27,0,35);
        Course(HonedLimestone,0,35,-2,76);
        Course(GraniteBase,-2,76,1,82);
        Course(CutStone,1,82,4,86);
        Course(HonedLimestone,4,86,4,95);
        Course(HonedLimestone,4,95,-11,95);
        Course(GraniteBase,-11,95,-12,77);
        for(int I=0;I<8;++I){
            const V A=Corner(I,-11,80),B=Corner(I+1,-11,80);
            Face(BasinWater,A,B,.001*B+79.92*Up,.001*A+79.92*Up,Up);
        }
        for(double S:{-1.,1.}){
            const V End=V(S*(Long+78.),0,0);
            Rod(GraniteBase,End-16.*Up,End+54.*Up,9.,14);
            Rod(Zinc,End+53.*Up,End+57.*Up,9.4,14);
            Rod(Forged,V(-Long,S*13,97),V(Long,S*13,97),1.7,6);
            Rod(Forged,V(S*15,-Wide,99),V(S*15,Wide,99),1.5,6);
        }
        Box(CutStone,-31,31,-31,31,77,147);
        Box(HonedLimestone,-35,35,-35,35,147,156);
        Rod(Oxblood,149.*Up,176.*Up,30,16);
        Rod(Brass,175.*Up,183.*Up,33,16);
        Profile(Seiler?HonedLimestone:SageMetal,181.*Up,25,25,128,20,20,16);
        Rod(Brass,308.*Up,317.*Up,24,16);
        Profile(Oxblood,316.*Up,23,23,21,39,39);
        Rod(Brass,337.*Up,344.*Up,40,16);
        Box(CutStone,-38,38,-37,37,344,355);

        // Anna with tilted jug and receiving bowl, or the armoured standard-bearer.
        if(Seiler){
            Profile(RailBlue,V(0,0,355),31,34,79,14,16);
            Profile(SbbBlue,V(0,0,434),14,16,36,16,23);
            Rod(Brass,430.*Up,435.*Up,16.5,16);
            Rod(RailBlue,V(0,-17,463),V(14,-30,449),10,9);
            Rod(RailBlue,V(14,-30,449),V(32,-22,475),7,9);
            Rod(RailBlue,V(0,17,463),V(11,29,439),10,9);
            Rod(RailBlue,V(11,29,439),V(37,8,442),7,9);
            Rod(WarmAshlar,V(32,-22,475),V(37,-15,479),5.8,8);
            Rod(WarmAshlar,V(37,8,442),V(41,1,443),5.8,8);
            Rod(Brass,V(40,0,443),V(40,0,449),12.,16);
            Rod(BasinWater,V(40,0,449),V(40,0,450),10.,16);
            Rod(Brass,V(35,-22,484),V(40,-9,479),9.,12);
            Rod(Brass,V(40,-9,479),V(41,-3,475),5.,14);
            Rod(ClearPane,V(41,-3,475),V(42,-1,450),1.25,5);
            Rod(Chalk,V(-3,0,466),V(-4,0,491),15.,16);
            Rod(WarmAshlar,V(0,0,467),V(5,0,490),11.,14);
            Rod(Chalk,V(1,0,489),V(-1,0,496),14.,14);
        }else{
            for(double S:{-1.,1.}){
                const V Boot(4*S,16*S,364),Knee(5+3*S,14*S,394);
                Rod(Forged,Boot-Up*3.,Boot+V(12,0,-1),8.,8);
                Rod(BridgeSteel,Boot,Knee,8.,8);
                Rod(Zinc,Knee,V(0,10*S,429),10.,9);
                Rod(Brass,Knee-2.*Up,Knee+3.*Up,10.,8);
            }
            Profile(BridgeSteel,419.*Up,17,24,8,15,19);
            Profile(Zinc,427.*Up,15,19,39,19,25);
            Rod(Brass,427.*Up,432.*Up,19.,16);
            Rod(BridgeSteel,V(0,-22,459),V(23,-32,444),9.,8);
            Rod(Zinc,V(23,-32,444),V(26,-35,465),7.,8);
            Rod(BridgeSteel,V(0,22,459),V(12,35,437),9.,8);
            Rod(Zinc,V(12,35,437),V(20,18,430),7.,8);
            Rod(WarmAshlar,463.*Up,488.*Up,12.,14);
            Rod(Forged,V(4,0,481),V(4,0,485),16.,14);
            Profile(BridgeSteel,484.*Up,14,14,15,3,4);
            Rod(Brass,498.*Up,506.*Up,4.,8);
            Rod(Brass,V(26,-35,355),V(26,-35,543),2.4,8);
            // Two-sided folds, trimmed above and below.
            for(int I=0;I<6;++I){
                auto Cloth=[](int J){return V(26.+6.*FMath::Sin(1.19*J),-35.-12.*J,535.+2.*FMath::Sin(J*.81)-J);};
                const V A=Cloth(I),B=Cloth(I+1);
                for(double S:{-1.,1.})Face(I==2?Brass:Oxblood,A,B,B-54.*Up,A-54.*Up,S*V::ForwardVector);
                for(double H:{0.,54.})Rod(Brass,A-H*Up,B-H*Up,1.,5);
            }
            Rod(Forged,V(7,0,355),V(11,0,379),8.,10);
            Rod(Forged,V(10,0,378),V(21,0,381),8.,14);
            for(double S:{-1.,1.})Rod(Forged,V(12,S*5,383),V(12,S*6,390),3.,7);
        }
        return;
    }

    // Keep small-scale carving, flowers and the falling water in a short-range batch.
    for(int I=0;I<4;++I){
        const V R=Radial(.5*UE_DOUBLE_PI*I);
        const V Spout=R*58.+138.*Up;
        Rod(Brass,R*29.+138.*Up,Spout,3.2,8);
        Rod(Brass,Spout,Spout-5.*Up,4.,8);
        auto Jet=[&](double T){return Spout+R*(7.*T)-Up*(5.+53.*T*T);};
        for(int J=0;J<5;++J)Rod(ClearPane,Jet(.2*J),Jet(.2*(J+1)),1.15,5);
        const V Centre=Jet(1.)+.7*Up;
        for(int J=0;J<10;++J)
            Rod(Chalk,Centre+5.*Radial(.2*UE_DOUBLE_PI*J),Centre+5.*Radial(.2*UE_DOUBLE_PI*(J+1)),.36,4);
    }
    for(int I=0;I<16;++I){
        const double T=I*UE_DOUBLE_PI/8.;
        const V R=Radial(T),Tangent(-R.Y,R.X,0);
        const V A=R*24.+316.*Up,B=R*39.+336.*Up;
        Face(I%2?Myrtle:Brass,A-2.*Tangent,A+2.*Tangent,B+6.*Tangent,B-6.*Tangent,R);
        Rod(Brass,R*29.+162.*Up,R*33.+175.*Up,2.1,5);
        if(Seiler)Rod(SbbBlue,R*31.+359.*Up,R*15.+429.*Up,1.25,5);
        const V Bud=R*43.+Up*(110.+I%3*2.);
        Rod(Myrtle,R*36.+97.*Up,Bud,4.7,5);
        Rod(Vermilion,Bud-2.*Up,Bud+5.*Up,4.8,7);
        Rod(Myrtle,R*41.+103.*Up,Radial(T+UE_DOUBLE_PI/8.)*41.+103.*Up,4.5,6);
    }
}

// Tie wires terminate in the measured facades, including the narrowing near the clock.
// Heights follow the grade. Keep the hanging lamps above the two contact wires.
void MarktLeitung()
{
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    Frame(V::ZeroVector,V::ForwardVector);
    struct FSpan {double X,Y,Z,North,South;};
    const FSpan Anchors[]={
        {-57600,-17810,4169,-18494,-16796},{-56000,-17328,4153,-18194,-16462},
        {-54000,-16884,4139,-17823,-16009},{-52000,-16441,4133,-17341,-15564},
        {-50000,-15997,4129,-16800,-15194},{-47000,-15482,4123,-16227,-14652},
        {-46000,-15310,4123,-16094,-14527},{-44000,-15188,4111,-15930,-14396},
        {-40600,-14981,4105,-15797,-14129},{-38000,-14985,4082,-15646,-14187},
        {-36000,-15026,4068,-15602,-14451}
    };
    for(int I=0;I<int(UE_ARRAY_COUNT(Anchors));++I){
        const auto& SpanAt=Anchors[I];
        const V Mid(SpanAt.X,SpanAt.Y,SpanAt.Z+681.);
        for(double S:{-1.,1.}){
            const V Clamp=Mid+V(0,S*200.,-102.);
            const V Bolt(SpanAt.X,S<0.?SpanAt.North:SpanAt.South,SpanAt.Z+736.);
            Rod(Forged,Bolt,Mid,1.2,5);
            Rod(BridgeSteel,Bolt-V(0,8.*S,0),Bolt+V(0,8.*S,0),7.,8);
            const V Hanger=FMath::Lerp(Mid,Bolt,200./FMath::Abs(Bolt.Y-Mid.Y));
            Rod(Forged,Hanger,Clamp,1.55,5);
            if(I){
                const auto& Prev=Anchors[I-1];
                Rod(CopperShade,V(Prev.X,Prev.Y+200.*S,Prev.Z+579.),Clamp,1.35,6);
            }
        }
        if(I%2==0){
            Rod(Forged,Mid,Mid-V(0,0,27),2.,6);
            Rod(BridgeSteel,Mid-V(0,0,27),Mid-V(0,0,32),21.,14);
            Rod(LitShade,Mid-V(0,0,32),Mid-V(0,0,42),17.,14);
        }
    }
    AltstadtFrontage(EGasse::MarktNord);
    AltstadtFrontage(EGasse::MarktSued);
}
