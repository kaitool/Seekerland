// Uni Bern, Grosse Schanze. South-facing wall runs from region.bin layer 2.
// The central portal and the surveyed mansards are retained. The side pavilions
// have three axes each, joined to the portal by two five-axis galleries.
#include "SLUniHoefe.inl"
void Langgasse()
{
    struct FRun { V A,B; int N; double Toe; };
    const FRun Rows[]={
        {{-107514,-40381,0},{-106198,-40746,0},3,6109},
        {{-106224,-40842,0},{-104307,-41373,0},5,6086},
        {{-103993,-40859,0},{-103574,-41132,0},1,6105},
        {{-102424,-41864,0},{-102000,-42128,0},1,6100},
        {{-102332,-42628,0},{-101039,-44140,0},5,6105},
        {{-100964,-44075,0},{-100075,-45117,0},3,6101}};
    const bool Render=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
    int Seed=0;
    for(const auto& Row:Rows){
        Frame(Row.A,Row.B);
        const double C=Span*.5;
        const bool Gallery=Row.N==5, Tower=Row.N==3;
        const double Roof=Tower?7773.:7998.;
        if(Tower) Block(C,123,Row.Toe+12,209,51,28);
        if(!Render)continue;
        // Keep the surveyed collision wall. Shallow relief stays within the capsule margin.
        Box(GraniteBase,0,Span,-4,12,6000,6214);
        Box(WarmAshlar,0,Span,-4,9,6214,6732);
        Box(AgedLime,0,Span,-3,6,6732,Roof-42);
        for(int J=0;J<14;++J){
            const double H=6219.+35.*J;
            Box(J%4?Cap:CutStone,0,Span,9,14,H,H+32.);
        }
        for(double H:{6210.,6709.,7178.,Roof-76.}){
            Box(PaleStone,-4,Span+4,4,33,H,H+26);
            Box(Zinc,-5,Span+5,19,36,H+26,H+29);
        }
        Box(Lead,-9,Span+9,0,47,Roof-29,Roof-5);
        for(double U=19;U<Span-10;U+=43.) Box(Cap,U-8,U+8,9,39,Roof-47,Roof-29);
        const double Pitch=(Span-90.)/Row.N;
        for(int J=0;J<Row.N;++J){
            const double X=45.+(J+.5)*Pitch;
            const double W=Row.N==1?117.:Tower?179.:191.;
            QuartierWindow(X,15,6340,W-16,267,2,++Seed,true);
            Arch(X,42,6563,W*.5-7.,46,17,6679);
            QuartierWindow(X,9,6784,W,347,3,++Seed,true);
            QuartierWindow(X,9,7278,W,358,3,++Seed,true);
            // Reddish timber casements, middle balusters and basement grilles.
            for(double Z:{6784.,7278.})for(int K=-1;K<=1;K+=2)
                Box(Oxblood,X+K*W/6.-3,X+K*W/6.+3,15,21,Z+4,Z+337);
            Box(Recess,X-59,X+59,13,15,6145,6202);
            for(int K=-4;K<=4;++K){
                Box(Forged,X+K*13-1.6,X+K*13+1.6,15,18,6145,6202);
                Box(Cap,X+K*19-4,X+K*19+4,32,40,7207,7277);
            }
            Box(PaleStone,X-94,X+94,24,48,7267,7278);
            if(Gallery){
                // Arched dormers inset into the existing roof.
                Box(Lead,X-77,X+77,-145,8,7994,8118);
                QuartierWindow(X,10,8001,96,124,2,Seed,false);
                Arch(X,26,8094,49,39,9,8156);
            }
        }
        for(int J=0;J<=Row.N;++J){
            const double X=45.+J*Pitch;
            Box(Cap,X-32,X+32,6,32,6740,Roof-76.);
            if(Tower){
                Rod(PaleStone,V(X,33,6767),V(X,33,Roof-133.),24.,10);
                Box(WarmAshlar,X-40,X+40,7,63,Roof-143.,Roof-79.);
            }
        }
        for(double X:{16.,Span-16.}){
            Rod(CopperShade,V(X,38,6198),V(X,38,Roof-17.),5.,6);
            for(int I=0;I<5;++I) Box(Zinc,X-7,X+7,25,45,6237+I*304,6242+I*304);
        }
        if(!Tower)continue;
        if(Row.A.X< -107000.){
            Rod(Bronze,V(C,-562,8410),V(C,-562,9210),4.);
            for(int I=0;I<12;++I){
                auto Cloth=[&](int K,double T){
                    const double U=K/12.;
                    return V(C+U*249.,-562.+U*28.*FMath::Sin(11.*U+T),9180.-181.*T-16.*U);
                };
                for(int J=0;J<3;++J){
                    const auto Cut=[](int K,int Q){return Q==0?0.:Q==3?1.:.04+(Q-1)*.32+K*.05;};
                    const V A=Cloth(I,Cut(I,J)), B=Cloth(I+1,Cut(I+1,J));
                    const V D=Cloth(I,Cut(I,J+1)), E=Cloth(I+1,Cut(I+1,J+1));
                    for(double S:{-1.,1.}) Face(J==1?TrafficYellow:Vermilion,A,B,E,D,V(0,S,0));
                }
            }
        }
        // Round oculus and profiled stone surround at the foot of each pavilion roof.
        Rod(Cap,V(C,-194,8039),V(C,9,8039),117.,22);
        Rod(DeepGlass,V(C,10,8039),V(C,17,8039),80.,18);
        for(int I=-1;I<=1;++I){
            const double H=I?66.:79.;
            Box(Bronze,C+42*I-3,C+42*I+3,18,22,8039-H,8039+H);
        }
        Box(Bronze,C-80,C+80,18,22,8036,8042);
        Box(WarmAshlar,C-210,C+210,71,175,Row.Toe-21,Row.Toe+30);
        Box(Masonry,C-199,C+199,79,167,Row.Toe+30,Row.Toe+32);
        for(int K=-2;K<=2;++K){
            QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_08_02.ground_08_02"),
                         V(C+K*78,120+K*3,Row.Toe+29),67.+5*K,137.51*K,92.);
            if(K%2)QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/flowerMesh/flower_01_01.flower_01_01"),
                         V(C+K*125,149,Row.Toe+30),46.,83.*K,39.);
        }
    }
    UniBuecherhof();
    UniTeegarten();
}
