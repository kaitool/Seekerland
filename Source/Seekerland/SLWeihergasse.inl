// Weihergasse 4. The long side of the surveyed dining room faces the courtyard.
// Keep the two mature trees in the terrain layer. One slab carries all the planks.
void Weihergasse(){
    Frame(V(-51200,9250,0),V(-49200,9250,0));
    Box(Slate,112,1980,68,745,290,349);
    Box(Stone,140,620,12,268,609,651);
    Block(1034,36,489,986,32,171);
    for(double X:{870.,1350.})Block(X,608,382,105,104,43);
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

    const V Front=V::RightVector,Up=V::UpVector;
    auto Panel=[&](int Id,double L,double R,double Depth,double Low,double High){
        Face(Id,V(L,Depth,Low),V(R,Depth,Low),V(R,Depth,High),V(L,Depth,High),Front);
    };
    // Split the curtain wall into a recessed entry and two rows of fixed lights.
    Panel(Recess,45,2020,20,310,932);
    for(int I=0;I<12;++I){
        const double X=73.+160.*I;
        const bool Door=I==1 || I==2;
        Panel(I%3==2?DeepGlass:Glass,X+5,X+155,28,Door?349.:376.,584);
        Panel(DeepGlass,X+5,X+155,28,682,866);
        Box(Oak,X-5,X+5,23,62,342,891);
        if(Door){
            Panel(Chalk,X+6,X+154,32,457,461);
            const double Grip=I==1?X+137:X+23;
            Rod(Brass,V(Grip,41,423),V(Grip,41,478),2.7);
            for(double H:{423.,478.})Rod(Brass,V(Grip,29,H),V(Grip,41,H),2.7);
        }else{
            Box(WalnutSeat,X+5,X+155,24,56,344,376);
            Panel(Linen,X+5,X+23+(I%3)*17,31,377,584);
        }
        for(int J=1;J<4;++J)Box(Oak,X+40.*J-3,X+40.*J+3,28,59,670,884);
    }
    Box(Oak,1988,1998,23,62,342,891);
    for(double Z:{584.,658.,868.})Box(Z==584.?CopperShade:Oak,44,2010,27,66,Z,Z+17.);
    Box(CopperShade,40,2015,14,72,913,942);
    Box(SageMetal,136,624,266,273,609,653);
    Letter(TEXT("JUGENDHERBERGE"),V(380,274,632),29,FColor(255,243,209));
    for(double X:{219.,381.,543.})Box(LitShade,X-41,X+41,105,116,605,609);

    // Use one quad per plank. The collision surface has no joints that can catch a wheel.
    for(int I=0;I<34;++I){
        const double D=68.+19.9*I;
        Face(I%5==0?WornWood:Oak,V(112,D,349.6),V(1980,D,349.6),
             V(1980,D+19.1,349.6),V(112,D+19.1,349.6),Up);
    }
    Box(WornWood,112,1980,745,746,291,349);
    for(double X:{870.,1350.}){
        for(int J=-2;J<=2;++J)
            Box(WalnutSeat,X-105,X+105,601.+16.*J,615.+16.*J,418,425);
        for(double S:{-1.,1.}){
            Box(WalnutSeat,X-105,X+105,594.+90.*S,622.+90.*S,387,394);
            const double Leg=X+71.*S;
            Box(SageMetal,Leg-4,Leg+4,509,707,379,387);
            for(double Side:{-1.,1.})
                Rod(SageMetal,V(Leg,608+Side*61,349),V(Leg,608+Side*24,418),4.8,5);
        }
        // Folded menu in a brass holder on each table.
        Box(Brass,X-53,X-33,603,613,425,428);
        Box(Linen,X-51,X-35,607,609,428,451);
        for(int J=0;J<4;++J)Panel(J?Lead:Oxblood,X-49,X-38,609.4,446.-4.*J,447.-4.*J);
    }
}
