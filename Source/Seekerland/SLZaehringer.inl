// Badgasse 1. The white timber wing bridges the stair, set back from the
// dark timber return. Survey stays in place behind the applied woodwork.
#if defined(SL_QUARTIER_TRIM)
            if(Foot==-154. && ((Site.X==7399.5 && Site.Y==3360.) ||
                                (Site.X==8070.5 && Site.Y==3494.5)))continue;
            if(Foot==-169. && Site.X==6813. && Site.Y==3657.)continue;
#else
    void Zaehringer(){
        Frame(V::ZeroVector,V(1,0,0));
        // Circulation from the stair landing continues behind the tables.
        Box(Stone,6680,7124,3620,3880,75,222);
        Box(Stone,7124,7540,3354,3780,75,222);
        Box(Stone,7540,8472,3490,3798,75,222);
        for(int I=0;I<7;++I){
            const double Front=3780.+39.*I;
            Box(Slate,7250,7480,Front,Front+39,80,207.-15.*I);
        }
        Block(6690,3772,267,6,107,45);
        Block(6902,3875,267,222,5,45);
        Block(7118,3826,267,6,49,45);
        Block(8006,3792,267,466,5,45);
        Block(8466,3644,267,6,148,45);
        Block(7780,3708,257,104,39,35);
        Block(8235,3708,257,104,39,35);
        Block(6897,3790,257,93,38,35);
        if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;

        const V Fwd=V::RightVector,Up=V::UpVector;
        Box(PaintedPlaster,6678,7126,3632,3669,222,548);
        Box(WornPlaster,7126,7540,3355,3373,222,534);
        Box(PaintedPlaster,7540,8474,3487,3503,222,548);
        Box(Lime,7126,7540,3363,3500,515,549);
        Box(CutStone,7124,7156,3354,3534,222,527);
        Box(CutStone,7520,7560,3363,3521,222,527);
        Box(DeepGlass,7270,7422,3374,3384,223,475);
        for(double X:{7268.,7346.,7424.})Box(WornWood,X-4,X+4,3383,3390,224,475);
        for(double Z:{233.,437.,474.})Box(WornWood,7263,7429,3383,3392,Z-4,Z+4);
        Rod(Brass,V(7361,3396,306),V(7361,3396,343),1.7);
        Box(GraniteBase,7540,8470,3798,3800,80,211);
        Box(HonedLimestone,7540,8476,3799,3809,211,222);
        Box(DeepGlass,8318,8448,3800,3802,101,208);
        for(int K=0;K<9;++K)Rod(Forged,V(8321+15*K,3806,101),V(8321+15*K,3806,208),1.8,5);
        for(double Z:{113.,199.})Box(Forged,8316,8450,3803,3808,Z,Z+4);
        for(int I=0;I<7;++I){
            const double Y=3819.+39*I,Z=207.-15.*I;
            Box(PolishedSill,7251,7479,Y-6,Y+.8,Z-2,Z+.5);
            if(I%2==0)Rod(Forged,V(7254,Y-18,Z),V(7254,Y-18,Z+91),1.8);
        }
        Rod(Forged,V(7254,3762,313),V(7254,4053,201),2.4);
        auto Guard=[&](V A,V B){
            for(double H:{9.,90.})Rod(Forged,A+H*Up,B+H*Up,1.85);
            const int CountPosts=FMath::CeilToInt(V::Dist2D(A,B)/12.5);
            for(int J=0;J<=CountPosts;++J){
                V P=FMath::Lerp(A,B,double(J)/CountPosts);
                Rod(Forged,P+Up*(J%8?9.:0.),P+90.*Up,J%8?.68:1.65,5);
            }
        };
        Guard(V(7541,3792,222),V(8466,3792,222));
        Guard(V(8466,3792,222),V(8466,3500,222));
        Guard(V(6690,3875,222),V(7118,3875,222));
        Guard(V(6690,3875,222),V(6690,3665,222));
        Guard(V(7118,3875,222),V(7118,3780,222));
        Box(WornWood,6678,7130,3643,3687,508,593);
        for(int I=0;I<24;++I)Box(I%5?WalnutSeat:WornWood,6681+18.5*I,6698+18.5*I,3687,3690,510,589);
        Box(PaleStone,7126,8474,3357,3507,539,869);
        for(int I=0;I<72;++I){
            const double X=7136.+18.7*I;
            Box(Linen,X,X+1.25,3506.5,3508.3,544,867);
        }
        Box(Zinc,7110,8489,3496,3546,867,879);
        Rod(Zinc,V(7110,3547,875),V(8490,3547,875),6.7,12);
        auto Mullions=[&](double X,double Y,double Z,double H,bool Door){
            Box(Recess,X-61,X+61,Y,Y+2,Z,Z+H);
            Box(ShopPane,X-54,X+54,Y+2,Y+4,Z+4,Z+H-4);
            for(double D:{-56.,0.,56.})Box(Linen,X+D-2.5,X+D+2.5,Y+4,Y+10,Z,Z+H);
            for(double B:{Z,Z+H-35.,Z+H-3.})Box(Linen,X-58,X+58,Y+4,Y+10,B,B+4);
            if(!Door)Box(PolishedSill,X-64,X+64,Y+1,Y+17,Z-6,Z);
            else Box(Brass,X+7,X+9,Y+11,Y+14,Z+86,Z+111);
        };
        for(double X:{7658.,7866.,8068.,8287.}){
            const bool Door=X==7866. || X==8287.;
            Mullions(X,3503,Door?223.:292.,Door?231.:162.,Door);
        }
        for(double X:{6796.,7001.}){
            Mullions(X,3669,222,241,true);
            Mullions(X,3669,594,218,true);
        }
        // Diagonal heraldic slats. Clip the end stripes to the rectangular leaves.
        for(double X:{7568.,8032.}){
            Mullions(X,3509,659,165,false);
            for(double Sign:{-1.,1.}){
                const double L=X+Sign*98.-30.;
                Box(Graphite,L,L+60,3508,3515,654,830);
                for(int K=-3;K<9;++K){
                    const double Z=655.+28.*K;
                    auto P=[&](double A,double B){
                        return V(L+A,3515.6,FMath::Clamp(Z+B+Sign*A,654.,830.));
                    };
                    for(int J=0;J<6;++J){
                        const double A=10.*J,B=A+10.;
                        if(P(A,0).Z==P(A,14).Z && P(B,0).Z==P(B,14).Z)continue;
                        Face(RedCedar,P(A,0),P(B,0),P(B,14),P(A,14),Fwd);
                    }
                }
                for(double H:{680.,811.})Box(Forged,L,L+60,3516,3518,H,H+3);
            }
            for(double H:{664.,689.})Rod(Forged,V(X-65,3532,H),V(X+65,3532,H),1.3);
        }
        Letter(TEXT("Restaurant"),V(7631,3514,606),34.,FColor(161,94,49));
        Letter(TEXT("Zähringer"),V(7974,3514,606),34.,FColor(161,94,49));
        Box(Oxblood,7767,7834,3510,3516,580,641);
        Face(Oxblood,V(7767,3516,580),V(7834,3516,580),V(7805,3516,556),V(7796,3516,556),Fwd);
        Letter(TEXT("Z"),V(7800,3519,607),48.,FColor(227,188,95));

        auto Store=[&](double L,double R,double Y,double Z,int Strips){
            const double W=(R-L)/Strips;
            Rod(Zinc,V(L,Y,Z),V(R,Y,Z),6.3,10);
            for(int I=0;I<Strips;++I){
                const double A=L+I*W,B=A+W;
                const int Finish=(I%2)?Canvas:Linen;
                V P(A,Y,Z),Q(B,Y,Z),S(A,Y+298.,Z-58.),T(B,Y+298.,Z-58.);
                Face(Finish,P,Q,T,S,Up);
                Face(Finish,S,T,Q,P,-Up);
                // Folded valance with four chords per repeat.
                for(int J=0;J<4;++J){
                    auto Hem=[&](int K){return V(A+W*K*.25,Y+298.,Z-73.-6.*FMath::Sin(PI*.25*K));};
                    V H0=Hem(J),H1=Hem(J+1);
                    Face(Finish,V(H0.X,H0.Y,S.Z),V(H1.X,H1.Y,T.Z),H1,H0,Fwd);
                }
            }
            for(double X:{L+14.,R-14.})Rod(Alloy,V(X,Y,Z-37),V(X,Y+298,Z-61),2.1);
            Rod(Zinc,V(L,Y+297,Z-59),V(R,Y+297,Z-59),2.6);
        };
        Store(7534,8480,3526,537,34);
        Store(6691,7113,3692,507,16);
        for(double X:{7552.,7959.,8391.}){
            Rod(Forged,V(X,3501,395),V(X,3543,423),2.8);
            Rod(Amber,V(X,3543,423),V(X,3543,452),5.5,14);
            Rod(Forged,V(X,3543,452),V(X,3543,455),6.2,14);
        }
        auto Dining=[&](double X,double Y){
            Rod(Forged,V(X,Y,222),V(X,Y,294),3.8);
            Rod(Forged,V(X,Y,222),V(X,Y,225),22.,16);
            Box(Linen,X-44,X+44,Y-35,Y+35,292,296);
            for(int J=0;J<12;++J){
                const double L=X-44.+J*(88./12.),R=L+88./12.;
                const double H=275.-6.*FMath::Abs(J-5.5)/5.5;
                Face(J%3?Linen:Canvas,V(L,Y+35,296),V(R,Y+35,296),
                    V(R,Y+36,H+FMath::Sin(J+1.)),V(L,Y+36,H+FMath::Sin(double(J))),Fwd);
            }
            for(double S:{-1.,1.}){
                const double A=X+64.*S;
                Box(BridgeSteel,A-18,A+18,Y-20,Y+20,265,268);
                for(double D:{-17.,17.}){
                    Rod(Zinc,V(A-17,Y+D,223),V(A+15,Y+D,269),1.3);
                    Rod(Zinc,V(A+17,Y+D,223),V(A-15,Y+D,269),1.3);
                    Rod(Zinc,V(A+S*17,Y+D,266),V(A+S*24,Y+D,304),1.4);
                }
                for(int I=0;I<3;++I){
                    const double B=A+S*(21+I*1.5);
                    Box(BridgeSteel,B-1,B+1,Y-18,Y+18,287+7*I,292+7*I);
                }
                QuartierProp(TEXT("/Game/RestaurantScene/Meshes/SM_Plate.SM_Plate"),V(X+S*23,Y,296),3.,0.,25.);
                Rod(ClearPane,V(X+S*20,Y+S*21,296),V(X+S*20,Y+S*21,310),3.4,12);
            }
        };
        Dining(7780,3708);
        Dining(8235,3708);
        Dining(6897,3790);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),V(7685,3881,101),133.,12.,129.);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),V(7904,3893,99),179.,116.,158.);
        QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_03.SM_CommonHazel_Field_03"),V(8175,3881,101),128.,188.,121.);
        Patina(TEXT("RisingDamp_01"),V(6940,3880,157),243.,82.,1,.53);
        Patina(TEXT("WallScuffs_02"),V(7166,3780,167),114.,83.,2,.43);
        Patina(TEXT("RustStreak_02"),V(8416,3800,168),48.,66.,2,.32);
        Patina(TEXT("SillDrip_02"),V(8032,3507,632),119.,43.,2,.4);
    }
#endif
