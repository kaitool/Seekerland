#if defined(SL_GLEIS_GEHRAND)
                // 41.48 m between the end of the Hirsch platform and the bend.
                // Narrow behind the last door to clear the corner house. The
                // opposite bank is already the gravel promenade (Mode 3).
                if((Start.X==-109100. || Start.X==-109650.) && Hi>=407. && Lo<=954.){
                    const bool TaperWalk=Start.X==-109100.;
                    if(TaperWalk)Paint(8,0.,765.,470.,954.,0.,154./765.);
                    Paint(8,TaperWalk?765.:0.,Len,470.,800.);
                    Paint(6,0.,Len,470.,509.);
                    for(double D:{548.,756.})Paint(1,0.,Len,D,D+1.1);
                    for(double U=103.;U<Len-3.;U+=156.){
                        if(U+2.<L || U>R)continue;
                        const double Edge=TaperWalk?FMath::Max(800.,954.-U*154./765.):800.;
                        Paint(1,U,U+1.6,470.,Edge-.5);
                    }
                    if(Lo<=470.){
                        const double Drain=TaperWalk?805.:1573.;
                        Paint(1,Drain,Drain+62.,420.,451.);
                        for(int J=0;J<10;++J)
                            Paint(2,Drain+4.+6.*J,Drain+6.+6.*J,422.,449.);
                    }
                }
#elif defined(SL_GLEIS_BELAG)
                // Survey-aligned rolling surfaces. Reuse the round-off and clip
                // planes of the road triangle itself, including across tile seams.
                if(Mode==25 && Start.X>=-111489.){
                    // Check rails on the inside of each tight curve, flared entry.
                    for(double Rail:{-150.,250.}){
                        if(Hi<Rail-30. || Lo>Rail)continue;
                        if(Start.X==-110200. || Start.X==-111489.){
                            const bool Into=Start.X==-110200.;
                            const double A=Rail-(Into?24.:12.),B=Into?Len:140.;
                            Paint(7,0.,B,A-4.,A+4.,(Into?-12.:12.)/B);
                            Paint(2,0.,B,A-2.,A+2.,(Into?-12.:12.)/B);
                        }else{
                            Paint(7,0.,Len,Rail-16.,Rail-8.);
                            Paint(2,0.,Len,Rail-14.,Rail-10.);
                        }
                    }
                }
                if(Mode==25 && Start.X==-133000. && R>4020. && Lo<310. && Hi>-320.){
                    // The pair of switch drives, access lids, heel plates and
                    // crossing noses projected on the Effinger tangent.
                    for(double D:{-200.,200.}){
                        const double U=4468.+.07*D;
                        Paint(1,U-94.,U+83.,D-39.,D+39.);
                        for(double Y0:{-18.,18.}){
                            Paint(2,U-77.,U+67.,D+Y0-1.8,D+Y0+1.8);
                            for(double X0:{-70.,59.})
                                Paint(2,U+X0-3.,U+X0+3.,D+Y0+4.,D+Y0+9.);
                        }
                        for(double S:{-1.,1.}){
                            const double Rail=D+50.*S;
                            // Widen towards the heel, keep the blade tips against the head.
                            const double Slope=-7./339.;
                            const double Edge=Rail+4.+Slope*(U-114.);
                            Paint(2,U-114.,U+225.,Edge-.9,Edge+1.4,Slope);
                        }
                    }
                    // Opposite running rails get short check bars at the two frogs.
                    for(double D:{-150.,250.}){
                        const double U=D<0.?5090.:5159.,C=D-13.;
                        Paint(7,U-118.,U+119.,C-4.,C+4.);
                        Paint(2,U-118.,U+119.,C-2.,C+2.);
                    }
                    // Diamond where the outbound curve crosses the inbound rails.
                    for(double D:{-250.,-150.}){
                        const double U=D<-200.?5777.:5605.;
                        Paint(6,U-58.,FMath::Min(Len,U+223.),D-19.,D+19.);
                    }
                }
#elif defined(SL_GLEIS_KANTE)
                    // Clear both mouths of the Belpstrasse turnout. The old kerb
                    // crossed the southernmost diverging rail by 70 centimetres.
                    if(Mode==25 && Sign<0. && End.X==-138900.)EndU=4926.;
                    if(Mode==25 && Sign<0. && Start.X==-138900.){
                        // Mitred footway return to the outside of the branch.
                        Paint(8,420.,780.,-20.,-440.,1.,-1.);
                        Paint(8,780.,880.,-800.,-440.);
                        Paint(5,407.,880.,-438.,-418.);
                        Paint(1,407.,880.,-417.5,-414.5);
                        Begin=880.;
                    }
                    if(Mode==28 && Start.Y<(Sign<0.?7732.:8149.))continue;
                    if(Mode==28 && Start.X==-138947. && Sign>0.)Begin=179.;
#else
    // From the last Hirschengraben span to the first Kocherpark hanger.
    // The contact wires and support kit are batched with the existing west stop.
    void GleisKnoten(){
        const auto& H=SLRegion::FGrid::TramRoute;
        const auto& E=SLRegion::FGrid::Effinger;
        Frame(V(-127800,8230,0),V(-138900,7598,0));
        const V EndWire[]={At(V(3300,-200,3781)),At(V(3300,200,3781))};
        Frame(V::ZeroVector,V::ForwardVector);
        const V Approach=(H[17]-H[16]).GetSafeNormal2D(),In(-Approach.Y,Approach.X,0);
        V Last[]={H[17]-In*200.+V(0,0,614),H[17]+In*200.+V(0,0,614)};
        const V First=H[17]-In*569.+V(0,0,696);
        // Side pulls hold the contact wires above the small-radius arc.
        // They span the street from existing and new poles, not the traffic lanes.
        const double Heights[]={3766,3763,3757,3750,3743,3737,3732,3726,3720};
        for(int I=1;I<=8;++I){
            const V A=(E[I]-E[I-1]).GetSafeNormal2D(),B=(E[I+1]-E[I]).GetSafeNormal2D();
            const V N=V(-A.Y-B.Y,A.X+B.X,0)/(1.+V::DotProduct(A,B));
            const V Mid=E[I]+V(0,0,Heights[I]+614.-3.*I);
            for(int J=0;J<2;++J){
                const V Wire=Mid+N*(J?200.:-200.);
                Rod(Bronze,Last[J],Wire,1.6,5);
                Last[J]=Wire;
            }
            if(I==2 || I==5 || I==8){
                const V Corner=Mid-N*241.+V(0,0,37);
                const V Tangent=(E[10]-E[9]).GetSafeNormal2D();
                const V Outside=I==2?First:E[9]+V(Tangent.Y,-Tangent.X,0)*547.+V(0,0,4421);
                Rod(Lead,Outside,Corner,1.45,5);
                const V EndPull=Mid+N*228.+V(0,0,37);
                Rod(Lead,Corner,EndPull,1.4,5);
                Rod(Lead,EndPull,I<5?First+In*1138.:E[9]+V(-Tangent.Y,Tangent.X,0)*547.+V(0,0,4421),1.35,5);
                for(const V& P:Last){
                    Rod(Forged,P,P+V(0,0,37),1.7,6);
                    Rod(Zinc,P-N*12.,P+N*12.,2.6,6);
                }
            }
        }
        struct FMast {int I; double T,Contact,Left,Right;};
        constexpr FMast Spans[]={
            {9,0,4301,3701,3724},{10,.06,4247,3653,3659},
            {10,.57,4154,3570,3574},{11,.03,4067,3474,3494},
            {11,.38,3994,3401,3418},{11,.79,3898,3315,3328}};
        for(const FMast& M:Spans){
            const V A=E[M.I],B=E[M.I+1],F=(B-A).GetSafeNormal2D(),N(-F.Y,F.X,0);
            const V Mid=FMath::Lerp(A,B,M.T)+V(0,0,M.Contact);
            for(int J=0;J<2;++J){
                const double S=J?1.:-1.;
                const V Wire=Mid+N*(S*200.),Pin=Wire+V(0,0,72);
                Rod(Bronze,Last[J],Wire,1.55,5);
                Last[J]=Wire;
                const V Crown=Mid+N*(S*547.)+V(0,0,120);
                const V Foot(Crown.X,Crown.Y,J?M.Right:M.Left);
                Rod(Lead,Foot-V(0,0,16),Crown+V(0,0,12),7.5,9);
                Rod(Forged,Foot-V(0,0,12),Foot+V(0,0,45),10.5,10);
                Block(Foot.X,Foot.Y,Foot.Z+145.,8.,8.,157.);
                Rod(Lead,Crown,Pin,1.5,5);
                Rod(Lead,Pin,Mid+V(0,0,49),1.4,5);
                Rod(Forged,Wire,Pin,1.55,6);
                Rod(Zinc,Wire-N*12.,Wire+N*12.,2.6,6);
                for(double K:{45.,52.,59.})Rod(Lime,Wire+V(0,0,K),Wire+V(0,0,K+3.),4.,8);
            }
            if(M.I==9 || M.T>.5){
                Rod(Lead,Mid+V(0,0,49),Mid+V(0,0,20),2.3,6);
                Rod(Grey,Mid+V(0,0,18),Mid+V(0,0,9),28.,14);
                Rod(Linen,Mid+V(0,0,9),Mid+V(0,0,6),24.,14);
            }
        }
        for(int J=0;J<2;++J)Rod(Bronze,Last[J],EndWire[J],1.55,5);
    }
#endif
