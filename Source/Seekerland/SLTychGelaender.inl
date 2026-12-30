// North embankment at Schifflaube. The post bases interpolate the measured
// crest, not a constant height above water. Leave both bridge landings clear.
    void TychGelaender(){
        Frame(V::ZeroVector,V::ForwardVector);
        const V Coping[]={
            {8540,5504,81.14},{8773.3,5482,83.52},{9006.7,5460,81.23},{9240,5438,79.26},
            {9473.3,5416,80.69},{9706.7,5394,84.02},{9940,5372,86.16},{10180,5327.3,87.42},
            {10420,5282.7,77.43},{10660,5238,73.92},{10900,5193.3,76.9},{11140,5148.7,76.88},
            {11380,5104,74.3},{11620,5059.3,68.26},{11860,5014.7,68.43},{12100,4970,69.55},
            {12337.5,4919.4,70.15},{12575,4868.8,72.47},{12812.5,4818.1,66.65},{13050,4767.5,66.81},
            {13287.5,4716.9,62.85},{13525,4666.2,57.3},{13762.5,4615.6,63.11},{14000,4565,61.55},
            {14250,4520.5,58.29},{14500,4476,53.08},{14750,4431.5,57.81},{15000,4387,59.09},
            {15250,4342.5,56.4},{15500,4298,51.33},{15750,4253.5,52.63},{16000,4209,55.38},
            {16250,4130.7,51.3},{16500,4052.3,44.68},{16750,3974,46.19},{17000,3895.7,45.26},
            {17250,3817.3,41.62},{17500,3739,45.62},{17741.7,3675.8,40.41},{17983.3,3612.7,41.47},
            {18225,3549.5,43.34},{18466.7,3486.3,42.77},{18708.3,3423.2,44.64},{18950,3360,43.2},
            {19185.7,3308.1,43.24},{19421.4,3256.3,43.01},{19657.1,3204.4,44.68},{19892.9,3152.6,45.3},
            {20128.6,3100.7,44.65},{20364.3,3048.9,43.04},{20600,2997,44.95},{20825.7,2946,42.13},
            {21051.4,2895,43.95},{21277.1,2844,44.05},{21502.9,2793,44.41},{21728.6,2742,45.42},
            {21954.3,2691,46.14},{22180,2640,46.2}};
        const bool Draw=FApp::CanEverRender() && Host->GetNetMode()!=NM_DedicatedServer;
        const V Up=V::UpVector;
        for(int I=1;I<int(UE_ARRAY_COUNT(Coping));++I){
            const V A=Coping[I-1],B=Coping[I],T=(B-A).GetSafeNormal2D(),N(-T.Y,T.X,0.);
            const V Inside=-N*13.,Outside=N*16.;
            auto Lip=[&](int Id,V L,V R,V Normal){
                Face(Id,A+L,B+L,B+R,A+R,Normal);
            };
            Lip(Stone,Inside-38.*Up,Inside+32.*Up,-N);
            Lip(Stone,Outside-70.*Up,Outside+32.*Up,N);
            Lip(Stone,Inside+32.*Up,Outside+32.*Up,Up);
            // Only eight simple blockers for the handrail; keep fine pickets visual.
            if(!Draw)continue;
            Lip(GraniteBase,Inside-N-19.*Up,Inside-N+31.*Up,-N);
            Lip(GraniteBase,Outside+N-68.*Up,Outside+N+31.*Up,N);
            Lip(PolishedSill,Inside-N+33.*Up,Outside+N+33.*Up,Up);
            for(double Z:{44.,103.}){
                Rod(Zinc,A+Z*Up,B+Z*Up,2.5,6);
            }
            auto Stanchion=[&](V P){
                Rod(Alloy,P-14.*N-Up*3.,P-14.*N+Up*102.,5.4,6);
                Rod(Alloy,P-14.*N+Up*102.,P+Up*103.,5.4,6);
                for(double Z:{7.,26.})Rod(Forged,P-19.*N+Up*Z,P-22.*N+Up*Z,1.25,6);
            };
            Stanchion(A);
            if(I==int(UE_ARRAY_COUNT(Coping))-1)Stanchion(B);
            const int Bars=FMath::RoundToInt32(V::Dist2D(A,B)/16.);
            for(int K=1;K<Bars;++K){
                const V P=FMath::Lerp(A,B,double(K)/Bars);
                Rod(Zinc,P+Up*44.,P+Up*103.,1.46,4);
            }
            if(I==5 || I==16 || I==27 || I==39 || I==52){
                const V P=A-N*51.;
                Rod(PowderSteel,P-12.*Up,P+Up*84.,8.2,8);
                Rod(Zinc,P+84.*Up,P+Up*657.,5.5,8);
                Rod(Alloy,P+Up*657.,P+Up*668.,6.,14);
                for(double Sign:{-1.,1.}){
                    V Neck=P+(Sign<0.?587.:649.)*Up;
                    const V Tip=Neck+Sign*78.*N+Up*13.;
                    Rod(PowderSteel,Neck,Tip,3.1,8);
                    Rod(PowderSteel,Tip,Tip+Sign*42.*N,10.,14);
                    Rod(LitShade,Tip-Up*5.,Tip+Sign*41.*N-Up*5.,8.7,8);
                }
            }
        }
        const auto& Belt=SLRegion::Aare::TychQuay;
        int First=0;
        for(int J=1;J<int(UE_ARRAY_COUNT(Belt));++J){
            int Last=First+1;
            while(Last<int(UE_ARRAY_COUNT(Coping))-1 && Coping[Last].X<Belt[J].X)++Last;
            const V A=Coping[First],B=Coping[Last],M=.5*(A+B);
            Block(M.X,M.Y,M.Z+52.,V::Distance(A,B)*.5+1.,12.,52.,B-A);
            First=Last;
        }
    }
