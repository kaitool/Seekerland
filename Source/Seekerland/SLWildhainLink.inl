    // Wildhainweg: from the bend below no.21 to the forecourt at no.3.
    // The centreline follows the 2023 swissSURFACE3D survey, not a nav spline.
    // Drape against the actual six-metre triangles of the playable terrain.
    void WildhainLink()
    {
        Frame(V::ZeroVector,V::ForwardVector);
        const bool Show=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Up=V::UpVector;
        static constexpr int16 Levels[24][21]={
            {6192,5981,5990,5935,5928,5872,5875,5947,6196,6443,6441,6437,6426,6367,6380,6408,6428,6455,6429,6433,6353},
            {5903,5944,5938,5771,5709,5760,5845,5929,6076,6375,6381,6378,6241,6385,6436,6423,6429,6375,6350,6341,6282},
            {6023,5915,5898,5646,5633,5678,5744,5781,5945,6271,6221,6166,6388,6440,6444,6438,6413,6301,6269,6248,6212},
            {5830,5869,5846,5693,5646,5650,5641,5656,5908,6164,6140,6180,6432,6436,6443,6451,6297,6217,6197,6194,6202},
            {5812,5841,5802,5720,5652,5651,5622,5571,5536,5540,6116,6066,6323,6445,6190,6192,6191,6192,6194,6193,6196},
            {5824,5792,5779,5690,5642,5564,5521,5491,5500,5529,5884,6021,5998,6071,5937,5935,5941,6194,6195,5929,5735},
            {5789,5757,5709,5647,5605,5546,5485,5467,5512,5512,5745,5956,5949,5931,5926,5922,5853,5552,5697,5329,5322},
            {5788,5767,5644,5540,5486,5477,5447,5386,5326,5463,5512,5881,5839,5322,5322,5320,5325,5320,5322,5322,5328},
            {5776,5772,5521,5418,5411,5354,5329,5305,5300,5217,5185,5236,5328,5327,5287,5283,5313,5312,5310,5312,5317},
            {5753,5753,5737,5331,5328,5278,5220,5209,5232,5186,5117,5245,5308,5308,5228,5214,5244,5302,5298,5303,5305},
            {5306,5283,5245,5209,5169,5146,5118,5074,5064,5035,5051,5054,5330,5250,5169,5143,5175,5233,5291,5291,5292},
            {5225,5182,5156,5131,5075,5032,5037,5039,5034,5026,5003,4958,5007,5178,5111,5069,5106,5164,5210,5297,5301},
            {5106,5048,5053,5022,5066,5034,5006,5018,5009,5001,4942,4879,4854,4890,5020,4996,5036,5040,5076,5121,5155},
            {5074,5053,5026,4995,4990,4977,4965,4986,5002,4982,4854,4798,4814,4851,4894,4935,4978,4903,4895,4902,4906},
            {5063,5054,5034,4981,4953,4886,4859,4962,4867,4782,4757,4725,4733,4672,4609,4553,4892,4866,4835,4794,4754},
            {5076,5059,5051,4954,4919,4863,4824,4814,4781,4729,4709,4665,4653,4669,4619,4565,4751,4693,4651,4620,4572},
            {5047,5019,4985,4928,4883,4842,4804,4770,4684,4464,4487,4463,4588,4648,4571,4495,4560,4527,4531,4550,4549},
            {5033,5006,4952,4920,4852,4827,4632,4554,4510,4493,4472,4461,4526,4522,4525,4478,4516,4516,4514,4511,4518},
            {5032,4964,4921,4710,4639,4531,4320,4509,4497,4499,4493,4486,4477,4457,4474,4486,4502,4395,4518,4499,4513},
            {5006,4807,4649,4591,4503,4512,4356,4490,4506,4489,4485,4466,4459,4428,4446,4462,4467,4461,4511,4471,4510},
            {4918,4801,4522,4473,4500,4491,4414,4441,4474,4470,4473,4468,4467,4411,4420,4430,4429,4406,4505,4486,4420},
            {4816,4747,4531,4499,4485,4475,4470,4464,4450,4457,4488,4455,4421,4395,4406,4413,4421,4341,4333,4333,4330},
            {4770,4698,4610,4478,4473,4462,4455,4463,4430,4388,4413,4405,4389,4374,4373,4395,4382,4345,4243,4212,4204},
            {4736,4657,4618,4498,4466,4458,4435,4446,4332,4409,4389,4398,4390,4365,4357,4317,4286,4337,4196,4201,4205}};
        auto Node=[](int I,int J){return V(-156600.+I*600.,-42600.+J*600.,Levels[J][I]);};
        // At the 126 metre grid's cell seams the source mesh is a fan through
        // (200,200), with measured intermediate points rather than a diagonal.
        auto Tris=[&](int I,int J,auto&& Emit){
            const V O=Node(I,J),L=Node(I,J+1),R=Node(I+1,J),B=Node(I+1,J+1);
            static constexpr int16 Fans[][11]={
                {5,7,5420,0,0,5355,5329,0,0,0,0},
                {5,8,5325,0,0,0,0,0,0,5329,5355},
                {6,7,5388,0,0,5321,5313,0,0,0,0},
                {6,8,5304,0,0,0,0,0,0,5313,5321},
                {7,7,5356,0,0,5297,5306,0,0,0,0},
                {7,8,5277,0,0,0,0,0,0,5306,5297},
                {8,5,5507,0,0,0,0,5514,5518,0,0},
                {8,6,5514,0,0,0,0,5518,5513,0,0},
                {8,7,5292,0,0,5270,5239,5235,5254,0,0},
                {8,8,5266,0,0,0,0,5203,5204,5239,5270},
                {8,9,5169,0,0,0,0,5055,5106,0,0},
                {8,10,5045,0,0,0,0,5029,5032,0,0},
                {8,11,5023,0,0,0,0,5012,5023,0,0},
                {9,5,5523,5518,5514,0,0,0,0,0,0},
                {9,6,5522,5513,5518,0,0,0,0,0,0},
                {9,7,5353,5254,5235,5203,5186,0,0,0,0},
                {9,8,5182,5204,5203,0,0,0,0,5186,5203},
                {9,9,5110,5106,5055,0,0,0,0,0,0},
                {9,10,5028,5032,5029,0,0,0,0,0,0},
                {9,11,5006,5023,5012,0,0,0,0,0,0},
                {10,7,5636,0,0,5256,5246,0,0,0,0},
                {10,8,5171,0,0,0,0,0,0,5246,5256},
                {11,7,5481,0,0,5290,5320,0,0,0,0},
                {11,8,5277,0,0,0,0,0,0,5320,5290}};
            if(I>=5 && I<=11 && J>=5 && J<=11)for(const auto& Row:Fans){
                if(I!=Row[0] || J!=Row[1])continue;
                const V M(O.X+200,O.Y+200,Row[2]),Ends[]={O,L,B,R,O};
                for(int K=0;K<4;++K){
                    const V A=Ends[K],E=Ends[K+1];
                    if(Row[3+K*2]){
                        V P=(A*2.+E)/3.,Q=(A+E*2.)/3.;
                        P.Z=Row[3+K*2];Q.Z=Row[4+K*2];
                        Emit(A,P,M);Emit(P,Q,M);Emit(Q,E,M);
                    }else Emit(A,E,M);
                }
                return;
            }
            Emit(O,L,R);Emit(R,L,B);
        };
        auto Touch=[&](V P,double Raise){
            const int I=FMath::FloorToInt((P.X+156600.)/600.);
            const int J=FMath::FloorToInt((P.Y+42600.)/600.);
            Tris(I,J,[&](V A,V B,V C){
                const V U=B-A,W=C-A,E=P-A;
                const double Den=(U^W).Z,S=(E^W).Z/Den,T=(U^E).Z/Den;
                if(S>=-1.e-7 && T>=-1.e-7 && S+T<=1.0000001)P.Z=A.Z+U.Z*S+W.Z*T+Raise;
            });
            return P;
        };
        auto Pave=[&](int Finish,V A,V B,V C,V E,double Raise){
            const V Bound[]={A,B,C,E};
            const double Sign=((B-A)^(C-A)).Z>0.?1.:-1.;
            const V Lo=A.ComponentMin(B).ComponentMin(C).ComponentMin(E);
            const V Hi=A.ComponentMax(B).ComponentMax(C).ComponentMax(E);
            auto Clip=[&](V T0,V T1,V T2){
                V F[10]={T0,T1,T2};int K=3;
                for(int S=0;S<4 && K;++S){
                    const V Edge=Bound[(S+1)%4]-Bound[S],Normal(-Edge.Y*Sign,Edge.X*Sign,0);
                    V Tmp[10],P=F[K-1];int N=0;
                    double W=(P-Bound[S])|Normal;
                    for(int I=0;I<K;++I){
                        const V Q=F[I];const double H=(Q-Bound[S])|Normal;
                        if((H<0.)!=(W<0.))Tmp[N++]=P+(Q-P)*(W/(W-H));
                        if(H>=0.)Tmp[N++]=Q;
                        W=H;P=Q;
                    }
                    K=N;for(int I=0;I<N;++I)F[I]=Tmp[I];
                }
                if(K<3)return;
                V M=V::ZeroVector;
                for(int I=0;I<K;++I){F[I].Z+=Raise;M+=F[I];}
                M/=double(K);
                for(int I=0;I<K;++I)
                    Face(Finish,F[I],(F[I]+F[(I+1)%K])*.5,M,(F[I]+F[(I+K-1)%K])*.5,Up);
            };
            const int X0=FMath::Max(0,FMath::FloorToInt((Lo.X+156600.)/600.));
            const int Y0=FMath::Max(0,FMath::FloorToInt((Lo.Y+42600.)/600.));
            const int X1=FMath::Min(19,FMath::FloorToInt((Hi.X+156600.)/600.));
            const int Y1=FMath::Min(22,FMath::FloorToInt((Hi.Y+42600.)/600.));
            for(int J=Y0;J<=Y1;++J)for(int I=X0;I<=X1;++I){
                Tris(I,J,Clip);
            }
        };
        const V Route[]={
            {-155679.44,-42252.17,0},{-155300,-41167,0},{-154933,-40017,0},{-154700,-39533,0},{-154417,-39283,0},{-153950,-39117,0},{-153317,-39000,0},{-152820,-38711,0},{-152286,-38241,0},{-151700,-37850,0},{-150983,-37450,0},{-150683,-37083,0},{-150500,-36667,0},{-150267,-35817,0},{-150000,-34750,0},{-149750,-33867,0},{-149450,-32700,0},{-149183,-31267,0},{-148944,-30167,0},{-148871,-29717,0}};
        constexpr int Last=UE_ARRAY_COUNT(Route)-1;
        auto Across=[&](int I){
            if(!I)return V(2374,-755,0).GetSafeNormal2D();
            const V A=(Route[I]-Route[I-1]).GetSafeNormal2D();
            const V B=I==Last?A:(Route[I+1]-Route[I]).GetSafeNormal2D();
            const V T=(A+B).GetSafeNormal2D();
            return V(T.Y,-T.X,0)/(T|A);
        };
        if(Show)for(int I=0;I<Last;++I){
            const V A=Route[I],B=Route[I+1],E=Across(I),F=Across(I+1),T=(B-A).GetSafeNormal2D();
            auto Strip=[&](int Id,double L,double R){
                Pave(Id,A+E*L,B+F*L,B+F*R,A+E*R,1.36);
            };
            Strip(Asphalt,-239.5,239.5);
            Strip(GraniteBase,-268.5,-239.5);Strip(GraniteBase,239.5,262.5);
            if(I%3==1){
                const double D=I%2?-252.:251.;
                const V R(T.Y,-T.X,0),M=(A+B+(E+F)*D)*.5;
                auto Slot=[&](int Id,double C,double W,double H,double Lift){
                    const V P=M+T*C;
                    Face(Id,Touch(P-T*W-R*H,Lift),Touch(P+T*W-R*H,Lift),
                        Touch(P+T*W+R*H,Lift),Touch(P-T*W+R*H,Lift),Up);
                };
                Slot(Graphite,0,34,11,2.4);
                for(int J=-4;J<=4;++J)Slot(Zinc,J*7.,1.1,10,3.);
            }
        }
        // Small fenced garden opening on the uphill arc, leaving the verge clear.
        const V H0=Route[9],Dir=(Route[10]-H0).GetSafeNormal2D(),R(Dir.Y,-Dir.X,0);
        auto Fence=[&](double X,double Z){return Touch(H0+Dir*X+R*431.,Z);};
        for(int I=0;I<9;++I){
            if(I==4)continue;
            const double X=I*105.;
            const V A=Fence(X,62),B=Fence(X+105,62),M=(A+B)*.5;
            Block(M.X,M.Y,M.Z-8,(B-A).Size()*.5,8,61,B-A);
            if(!Show)continue;
            for(double K:{36.,109.})Rod(BridgeSteel,Fence(X,K),Fence(X+105,K),2.,6);
            for(int J=0;J<8;++J){
                const double Q=X+J*13.125;
                Rod(J?Graphite:Forged,Fence(Q,17),Fence(Q,J?111:123),J?1.1:2.8,5);
            }
            const V S=R*9;
            Face(Concrete,Fence(X,-18)-S,Fence(X+105,-18)-S,Fence(X+105,24)-S,Fence(X,24)-S,-R);
            Face(CutStone,Fence(X,24)-S,Fence(X+105,24)-S,Fence(X+105,24)+S,Fence(X,24)+S,Up);
            Face(Concrete,Fence(X,-18)+S,Fence(X+105,-18)+S,Fence(X+105,24)+S,Fence(X,24)+S,R);
        }
        if(Show){
            for(double X:{420.,945.})Rod(Forged,Fence(X,-4),Fence(X,121),3.,6);
            for(int I:{4,10,16}){
                const V E=Across(I)*(I==4?1.:-1.),P=Touch(Route[I]+E*380.,-6);
                const V T=P+Up*427.,Head=T-E*95.+Up*27.;
                Rod(BridgeSteel,P,T,5.,8);
                Rod(Graphite,P,P+Up*58,7.,8);
                Rod(Zinc,T,Head,3.4,6);
                Rod(Lead,Head-E*27.,Head+E*24.,8.,6);
                Rod(Chalk,Head-E*23.-Up*6,Head+E*21.-Up*6,5.,5);
            }
            for(int I:{6,12})for(double Side:{-1.,1.}){
                const V P=Touch(Route[I]+Across(I)*Side*550.,-14);
                QuartierProp(TEXT("/Game/CommonHazel/Geometry/SimpleWind/SM_CommonHazel_Field_02.SM_CommonHazel_Field_02"),P,I==6?274.:196.,Side*33.+I*11.,310.);
            }
        }
        const V Corner(-148654,-32556,0),Next(-147164,-32877,0);
        Frame(Corner,Next);
        const V Xaxis=Along,Yaxis=Out;
        Block(-304,715,4555,24,16,118);
        Block(672,278,4558,181,54,56);
        Block(1464,282,4563,180,54,59);
        if(!Show){Frame(V::ZeroVector,V::ForwardVector);return;}
        Frame(V::ZeroVector,V::ForwardVector);
        auto Yard=[&](double U,double D){return Corner+Xaxis*U+Yaxis*D;};
        Pave(Concrete,Yard(-477,-510),Yard(-477,1513),Yard(-6,1513),Yard(-6,-510),1.47);
        Pave(Asphalt,Yard(-6,6),Yard(-6,1513),Yard(2700,1513),Yard(2700,6),1.47);

        // No. 7/7a: measured 15.24 m offset and adjoining recessed frontage.
        // Rounded corner, inset balcony bands and blue directory from the city's
        // 2023 property report, section 4.2. Existing wall collision is retained.
        Frame(Corner,Next);
        auto Ribbon=[&](double L,double End,double Z,double H,int N,int Key){
            const double W=(End-L)/N;
            Box(Graphite,L,End,1,8,Z,Z+H);
            for(int I=0;I<N;++I){
                const double X=L+W*I;
                const int K=(I*13+Key*7)%19;
                Box(K%4?FactoryGlass:DeepGlass,X+2,X+W-2,8,10,Z+3,Z+H-4);
                Box(ShopPane,X+3,X+W-3,10,11,Z+5,Z+H-6);
                Box(PowderSteel,X-2,X+2,8,14,Z,Z+H);
                if(K%5==0){
                    const double Top=Z+H;
                    Box(Louvres,X+3,X+W-3,11,13,Top-36.-K*3.,Top-4);
                }
            }
            Box(Zinc,L-1,End+1,3,18,Z-4,Z+1);
        };
        Box(Concrete,0,1524,-1,5,4460,4565);
        Ribbon(6,1524,4560,209,12,1);
        Ribbon(6,1524,4820,204,12,2);
        for(double Z:{4771.,5026.})Box(Graphite,-6,1524,0,21,Z,Z+48);
        for(int I=0;I<2;++I){
            const double Z=5072.+I*269.;
            Ribbon(4,1519,Z,224,10,I+3);
            Box(AgedLime,0,1526,0,146,Z+222,Z+269);
            Box(PaleStone,0,1526,27,142,Z-9,Z+10);
            Box(ClearPane,0,1525,139,142,Z+10,Z+96);
            for(int J=0;J<=10;++J)Box(BridgeSteel,J*152-2,J*152+2,135,144,Z+7,Z+99);
            Rod(Lead,V(0,142,Z+100),V(1529,142,Z+100),2.4,5);
            for(int J=0;J<9;++J){
                auto Arc=[&](int K,double W,double H){
                    const double T=K*PI/18.;
                    return V(-W*FMath::Sin(T),W*FMath::Cos(T),Z+H);
                };
                for(int K=0;K<3;++K){
                    const double Lo=K==0?-9.:K==1?10.:222.,Hi=K==0?10.:K==1?96.:269.;
                    const int Id=K==1?ClearPane:PaleStone;
                    Face(Id,Arc(J,142,Lo),Arc(J+1,142,Lo),Arc(J+1,142,Hi),Arc(J,142,Hi),V(-1,1,0));
                    if(K!=1)Face(Id,Arc(J,142,Lo),Arc(J+1,142,Lo),Arc(J+1,.2,Lo),Arc(J,.2,Lo),-Up);
                }
                Rod(Lead,Arc(J,142,100),Arc(J+1,142,100),2.4,5);
                if(J%3==0)Rod(BridgeSteel,Arc(J,142,8),Arc(J,142,101),2.,5);
            }
        }
        Box(PaleStone,1496,1529,0,145,5065,5611);
        Box(Zinc,0,1532,5,150,5610,5615);
        Frame(Corner-Yaxis*1169.,Corner);
        Box(Concrete,0,1169,-21,3,4515,5072);
        for(int I=0;I<2;++I){
            const double Z=5072.+I*269.;
            Ribbon(487,1169,Z,224,6,I+4);
            Box(AgedLime,483,1169,0,146,Z+222,Z+269);
            Box(PaleStone,482,1169,23,142,Z-9,Z+10);
            Box(ClearPane,482,1169,139,142,Z+10,Z+96);
            Rod(Lead,V(482,142,Z+100),V(1169,142,Z+100),2.4,5);
            for(int J=0;J<=5;++J)Box(BridgeSteel,481+J*137.,485+J*137.,136,144,Z+7,Z+99);
        }
        Box(PaleStone,473,504,0,142,5065,5611);
        Ribbon(933,1169,4570,197,2,3);Ribbon(933,1169,4819,205,2,1);
        Patina(TEXT("WaterStain_03"),V(627,4,4760),182,241,2,.23);
        Frame(V(-147166,-32887,0),V(-142957,-33796,0));
        Box(Concrete,0,Span,0,8,4380,4554);
        for(int I=0;I<7;++I){
            const double L=I*Span/7.,End=(I+1.)*Span/7.;
            Ribbon(L,End,4556,208,5,6+I);Ribbon(L,End,4816,206,5,9+I);
            Box(Graphite,L,End,0,21,4764,4814);
            Box(AgedLime,L,End,0,36,5022,5096);
            for(int J=0;J<2;++J){
                const double Z=5096.+J*261.;
                Ribbon(L+32,End-32,Z,183,5,13+I+J);
                Box(PaleStone,L,End,0,33,Z+183,Z+255);
                Box(PaleStone,L-4,L+33,0,33,Z,Z+185);
                Box(PaleStone,End-33,End,0,33,Z,Z+185);
            }
        }
        Patina(TEXT("WaterStain_01"),V(718,37,5060),165,67,2,.2);
        Frame(Corner,Next);
        for(int I=0;I<2;++I){
            const double X=I?1464.:672.,H=I?4618.:4604.;
            Box(Concrete,X-181,X+181,224,332,4460,H);
            Box(CutStone,X-183,X+183,222,334,H,H+5.);
            Box(Graphite,X-171,X+171,233,323,H+5.,H+6.);
            Patina(TEXT("WaterStain_02"),V(X,333,H-48),166,92,2,.28);
            for(int K=0;K<3;++K)
                QuartierProp(TEXT("/Game/PN_FoliageCollection/Meshes/groundPlantMesh/ground_05_04.ground_05_04"),V(X+(K-1)*101.,278,H+1),47.,79.*K,118.);
        }
        Box(Concrete,-337,-271,696,730,4421,4519);
        Box(SbbBlue,-336,-272,705,721,4519,4661);
        Box(PaleStone,-336,-272,705,721,4661,4692);
        Letter(TEXT("7"),V(-304,722,4676),21,FColor(26,43,57));
        Letter(TEXT("SNF"),V(-304,722,4640),13,FColor::White);
        Letter(TEXT("FNS"),V(-304,722,4619),12,FColor::White);
        for(int I=0;I<3;++I)Box(Alloy,-323,-286,721,722,4555+I*12,4557+I*12);
        QuartierProp(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack.SM_Bike_Rack"),V(1055,228,4483),79,0,206);
        QuartierProp(TEXT("/Game/dumpsters/Meshes/SM_dumpster_closed.SM_dumpster_closed"),V(176,215,4523),123,6,194);
        Frame(V::ZeroVector,V::ForwardVector);
    }
