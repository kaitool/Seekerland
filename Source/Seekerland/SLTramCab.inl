// One open saloon per bogie. The two bellows overlap at the articulation,
// even when the bogies independently follow a bend or crest.
    bool OpenSaloon=false,StationTrain=false;
    void TramSaloon()
    {
        Frame(V::ZeroVector,V::ForwardVector);
        const int Skin=StationTrain?Chalk:Vermilion;
        Box(Lead,-254,254,-108,108,18,36);
        Box(Graphite,-254,254,-114,114,36,41);
        Box(Skin,-254,254,-113,113,265,304);
        Box(Linen,-251,251,-110,110,259,265);
        Box(Lead,-222,222,-94,94,304,328);
        for(int J=0;J<7;++J)Box(Alloy,-111+J*32,-106+J*32,-73,73,328,330);
        for(double Sign:{-1.,1.}){
            const bool End=Sign<0.?TramUnit==0:TramUnit==6;
            auto Panel=[&](int Id,double X,double W,double Y,double Depth,double H,double T){
                Box(Id,X*Sign-W,X*Sign+W,Y-Depth,Y+Depth,H,T);
            };
            Panel(RailBlue,249,3,0,105,237,259);
            if(End){
                Panel(Lead,249,3,0,110,41,104);
                Panel(DeepGlass,249,2,0,110,104,237);
            }else{
                // Two interleaving sliding plates with staggered heights.
                const double Z=Sign<0.?40.6:41.;
                Panel(Graphite,272,28,0,76,33,Z);
                Panel(Lead,272,28,0,92,247,298);
                Panel(Alloy,248,4,0,58,41,42);
                for(double S:{-1.,1.}){
                    Panel(PowderSteel,249,4,S*86,26,41,237);
                    Panel(Recess,272,27,S*86,5,35,262);
                    for(double X:{258.,268.,278.,288.})Panel(Lead,X,2,S*88,11,35,272);
                    Rod(Alloy,V(243*Sign,S*57,41),V(243*Sign,S*57,238),2.,6);
                }
            }
        }
        for(double S:{-1.,1.}){
            auto Trim=[&](int M,double A,double B,double Y,double Depth,double H,double T){
                Box(M,A,B,S*Y-Depth,S*Y+Depth,H,T);
            };
            Trim(LitShade,-237,237,70,5,255,259);
            Trim(Lead,-254,254,110,5,243,265);
            Trim(TrafficYellow,4,123,107,7,41,42);
            Trim(Alloy,4,123,115,2,36,41);
            Trim(Honey,8,119,116,2,247,251);
            for(double U:{-254.,-127.,127.}){
                Trim(Skin,U,U+127,109,5,29,108);
                Trim(StationTrain?Vermilion:Chalk,U,U+127,115,1,103,107);
                Trim(Linen,U,U+127,103,2,44,108);
                Trim(Recess,U,U+127,111,4,108,115);
                Trim(Recess,U,U+5,111,4,114,244);
                Trim(Recess,U+122,U+127,111,4,114,244);
                Face(ShopPane,V(U+5,112*S,115),V(U+122,112*S,115),V(U+122,112*S,243),V(U+5,112*S,243),V(0,S,0));
                Trim(StationTrain?Graphite:RailBlue,U+5,U+122,116,1,218,232);
                Trim(Lead,U+5,U+122,116,1,215,218);
            }
            for(double U:{-1.,123.})Trim(Vermilion,U,U+5,110,5,41,244);
            Rod(TrafficYellow,V(-230,59*S,231),V(230,59*S,231),1.9,8);
            for(double U:{-216.,-14.,141.,227.}){
                Rod(TrafficYellow,V(U,S*59,41),V(U,S*59,231),1.8,8);
                Rod(Lead,V(U,S*59,41),V(U,S*59,46),3.1,8);
            }
            for(double U:{-146.,-65.,61.,185.}){
                Rod(Graphite,V(U,59*S,231),V(U,59*S,210),1.5,6);
                for(double X:{-8.,8.})Rod(Lead,V(U,59*S,210),V(U+X,59*S,200),1.25,6);
                Rod(TrafficYellow,V(U-8,59*S,200),V(U+8,59*S,200),1.6,8);
            }
            for(double U:{-184.,-75.,184.}){
                Trim(Lead,U-9,U+9,81,9,41,81);
                Trim(RailBlue,U-23,U+23,81,21,81,89);
                Trim(RailShade,U-24,U-18,81,21,89,149);
                Trim(RailBlue,U-18,U-14,81,19,92,143);
                Trim(Alloy,U-25,U-15,81,21,148,151);
                if(TramUnit==3)for(int D=0;D<4;++D)Trim(Chalk,U-14,U-13.6,67+D*9,1.,97,99);
            }
            if(TramUnit%2==0)for(double X:{-81.,81.}){
                const double Track=StationTrain?75.:50.;
                Rod(Recess,V(X,(Track-5.)*S,26),V(X,(Track+5.)*S,26),26.,16);
                Rod(Zinc,V(X,(Track+5.)*S,26),V(X,(Track+8.)*S,26),18.,14);
            }
        }
    }

    void TramLeaf(int Half,double S)
    {
        Frame(V::ZeroVector,V::ForwardVector);
        double A=4.+59.5*Half, B=A+59.5;
        {
            const double Y=119*S;
            Box(Vermilion,A,B,Y-2,Y+2,41,65);
            Box(Recess,A,B,Y-2,Y+2,232,244);
            for(double X:{A,B-4})Box(Recess,X,X+4,Y-2,Y+2,65,232);
            Face(ShopPane,V(A+4,Y,65),V(B-4,Y,65),V(B-4,Y,232),V(A+4,Y,232),V(0,S,0));
            Box(Lead,A+4,B-4,Y-1,Y+1,142,146);
            Rod(Recess,V(A+30,117*S,144),V(A+30,122*S,144),7,12);
            Rod(Amber,V(A+30,122*S,144),V(A+30,123*S,144),5,12);
        }
    }
