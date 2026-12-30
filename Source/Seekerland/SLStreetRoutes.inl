// Included in SLLanes. Stationing and elevation in centimetres. Heights
// were sampled from region.bin along both road lanes and the outer cycle
// lines, not from the centre of the carriageway. See street_routes_test.py.
constexpr int ExtraTraffic=24;
struct FDistrictKnot { uint16 Distance,Forward,Reverse,CycleOut=0,CycleBack=0; };
static constexpr FDistrictKnot LaupenLevels[]={
    {700,4028,4024,4027,4023},{1510,4021,4018,4020,4016},{1750,4018,4015,4014,4013},{2230,4016,4013,4012,4010},
    {2950,4006,4004,4003,4001},{3790,3996,3997,3993,3996},{4630,3987,3987,3985,3983},{4930,3983,3985,3982,3983},
    {5320,3979,3980,3978,3978},{5890,3977,3980,3976,3977},{6550,3973,3974,3973,3972},{6940,3966,3971,3966,3969},
    {7720,3960,3962,3959,3962},{8920,3953,3954,3954,3955},{9520,3945,3950,3944,3952},{10120,3943,3947,3941,3949},
    {10690,3938,3940,3936,3941},{11950,3931,3933,3928,3934},{12550,3920,3924,3916,3925},{12850,3921,3922,3917,3921},
    {13300,3922,3923,3921,3922},{13780,3919,3922,3917,3920},{14260,3914,3917,3911,3916},{14560,3911,3916,3908,3918},
    {15100,3906,3912,3903,3915},{15550,3906,3908,3905,3911},{16120,3901,3902,3900,3905},{16690,3895,3893,3896,3894},
    {17290,3891,3890,3891,3891},{17920,3892,3888,3894,3888},{18520,3887,3880,3890,3877},{18790,3891,3884,3887,3877},
    {19570,3886,3884,3881,3878},{19720,3885,3879,3882,3876},{19780,3884,3879,3885,3876},{21610,3887,3882,3886,3879},
    {21940,3888,3881,3887,3876},{22780,3884,3880,3884,3876},{23890,3885,3884,3885,3883},{24370,3881,3881,3882,3879},
    {24880,3883,3880,3883,3878},{25150,3882,3882,3882,3879},{25360,3881,3880,3880,3874},{25630,3878,3879,3876,3873},
    {25900,3875,3879,3873,3877},{26260,3876,3877,3876,3876},{26530,3876,3875,3876,3871},{26950,3876,3874,3876,3870},
    {27130,3877,3875,3878,3876},{27490,3880,3878,3881,3878},{28120,3882,3877,3884,3878},{28330,3881,3876,3884,3884},
    {28810,3881,3875,3884,3879},{29320,3881,3876,3884,3879},{29440,3880,3875,3883,3875},{29860,3878,3872,3881,3871},
    {30610,3882,3875,3885,3874},{31150,3883,3874,3885,3869},{31690,3889,3879,3888,3872},{32440,3890,3878,3890,3872},
    {33550,3894,3887,3892,3883},{33940,3894,3892,3893,3890},{34660,3896,3892,3895,3889},{35050,3896,3896,3896,3895},
    {35800,3901,3900,3901,3899},{36190,3901,3902,3900,3903},{36580,3904,3902,3905,3902},{37750,3912,3910,3913,3912},
    {38830,3922,3916,3926,3913},{39550,3928,3923,3933,3921},{39730,3932,3924,3936,3922},{39910,3935,3927,3940,3925},
    {40360,3939,3934,3941,3931},{40960,3947,3941,3949,3939},{41260,3943,3943,3951,3941},{41380,3940,3940,3952,3941},
    {41590,3939,3941,3964,3942},{41980,3962,3946,3986,3946},{42160,3973,3945,3996,3945},{42280,3980,3948,4003,3944},
    {42400,3988,3950,4011,3947},{42490,3993,3952,4004,3949},{42730,3972,3957,3983,3955},{42820,3970,3958,3976,3955},
    {43000,3972,3961,3974,3957},{43090,3970,3963,3973,3957},{43360,3964,3960,3972,3959},{43570,3965,3962,3983,3960},
    {43840,3978,3965,3995,3963},{43930,3981,3966,3991,3965},{44110,3974,3971,3982,3970},{44320,3972,3973,3979,3974},
    {44470,3973,3973,3978,3973},{44800,3979,3977,3987,3974},{44980,3984,3978,3986,3975},{45370,3977,3975,3987,3975},
    {45520,3981,3976,3987,3974},{45700,3986,3982,3987,3979},{45850,3990,3986,3991,3983},{45970,3997,3988,3999,3985},
    {46030,3996,3988,4003,3986},{46240,3993,3989,4000,3987},{46360,3991,3989,3994,3987},{46510,3991,3990,3991,3987},
    {46720,3994,3993,3999,3989},{46870,3996,3994,3999,3990},{47170,4003,3996,4005,3992},{47290,4009,3998,4011,3993},
    {47350,4007,3998,4015,3994},{47440,4006,4001,4014,3995},{47620,4002,3999,4011,3997},{48010,4002,4003,4003,4002},
    {48130,4004,4005,4008,4001},{48310,4007,4003,4017,3998},{48460,4014,4005,4024,4000},{48670,4016,4007,4021,4002},
    {48820,4018,4008,4023,4003},{48970,4020,4010,4023,4008},{49090,4017,4012,4019,4009},{49390,4011,4010,4012,4009},
    {49570,4014,4009,4021,4008},{49750,4017,4013,4030,4011},{49810,4021,4014,4033,4011},{49870,4024,4015,4032,4012},
    {50020,4024,4017,4029,4015},{50230,4029,4021,4034,4018},{50320,4031,4022,4033,4020},{50500,4026,4024,4028,4022},
    {50710,4022,4022,4022,4022},{50770,4022,4022,4023,4022},{50890,4025,4021,4031,4021},{51160,4033,4027,4049,4024},
    {51220,4037,4028,4047,4025},{51280,4035,4028,4045,4025},{51340,4037,4029,4042,4026},{51610,4044,4035,4049,4032},
    {51670,4046,4037,4048,4033},{51880,4042,4041,4043,4040},{52060,4041,4042,4041,4042},{52510,4050,4047,4058,4045},
    {52720,4055,4047,4059,4046},{52960,4061,4053,4065,4049},{53050,4063,4055,4064,4052},{53200,4060,4060,4061,4057},
    {53350,4062,4062,4061,4061},{53712,4067,4065,4068,4066},
};
static constexpr FDistrictKnot EffingerLevels[]={
    {700,3651,3650,3653,3648},{1030,3641,3639,3641,3638},{1210,3638,3637,3638,3633},{1600,3630,3632,3628,3628},
    {1780,3622,3626,3621,3626},{2260,3608,3607,3608,3608},{3370,3579,3581,3579,3581},{3970,3562,3562,3561,3562},
    {4660,3547,3546,3548,3547},{5290,3528,3526,3529,3525},{5770,3518,3514,3520,3513},{6370,3499,3497,3501,3496},
    {7000,3481,3475,3484,3472},{7570,3469,3467,3471,3466},{8230,3450,3446,3450,3445},{8770,3437,3434,3438,3432},
    {9340,3423,3417,3425,3413},{10330,3397,3390,3400,3386},{11290,3366,3363,3367,3360},{11620,3358,3355,3360,3354},
    {12400,3338,3334,3341,3333},{12880,3326,3319,3329,3315},{13030,3319,3315,3326,3312},{13240,3316,3309,3320,3305},
    {13630,3304,3299,3308,3300},{13780,3304,3298,3308,3296},{13960,3304,3298,3302,3295},{14200,3296,3298,3295,3295},
    {14350,3288,3290,3288,3291},{14560,3278,3278,3283,3279},{14800,3274,3264,3278,3266},{15040,3268,3259,3272,3256},
    {15520,3255,3246,3260,3243},{15640,3251,3242,3261,3239},{16060,3251,3231,3261,3226},{16690,3232,3215,3238,3209},
    {17170,3220,3206,3224,3199},{17950,3199,3185,3203,3177},{18460,3185,3170,3186,3163},{18790,3178,3160,3179,3153},
    {19060,3173,3156,3174,3147},{19330,3164,3153,3164,3144},{19450,3160,3149,3160,3143},{19810,3147,3137,3147,3132},
    {20770,3109,3103,3112,3099},{21160,3098,3092,3100,3089},{21730,3084,3076,3089,3072},{22210,3070,3064,3072,3060},
    {22450,3062,3056,3068,3054},{22720,3058,3049,3064,3046},{23410,3039,3031,3044,3028},{23830,3033,3021,3040,3018},
    {24850,3010,2995,3018,2990},{25270,3005,2987,3013,2983},{25510,3002,2983,3007,2979},{26110,2983,2972,2990,2970},
    {26380,2978,2966,2983,2961},{26890,2961,2951,2965,2946},{28000,2938,2926,2943,2920},{28450,2931,2924,2935,2918},
    {28660,2927,2920,2931,2917},{29770,2916,2911,2917,2910},{30310,2911,2904,2910,2900},{31600,2899,2893,2896,2890},
    {32170,2886,2884,2886,2882},{32680,2881,2876,2880,2871},{33370,2871,2867,2870,2862},{33730,2867,2866,2866,2864},
    {34030,2864,2862,2863,2860},{34300,2860,2861,2860,2862},{35350,2846,2849,2843,2850},{36351,2835,2837,2834,2838},
};
static constexpr FDistrictKnot BundesgasseLevels[]={
    {700,3825,3825,3827,3825},{1270,3836,3834,3837,3835},{1810,3851,3850,3847,3847},{2140,3855,3858,3852,3855},
    {2410,3859,3861,3861,3862},{3040,3868,3870,3867,3871},{3670,3885,3882,3886,3877},{4300,3889,3887,3891,3886},
    {4960,3891,3892,3893,3891},{5050,3895,3892,3893,3892},{5470,3905,3909,3900,3906},{5680,3907,3917,3902,3914},
    {5980,3908,3913,3907,3910},{6280,3913,3910,3911,3906},{6610,3914,3914,3913,3909},{6910,3916,3913,3915,3913},
    {7120,3918,3923,3916,3916},{7480,3925,3924,3921,3924},{7540,3926,3924,3922,3923},{7600,3928,3926,3922,3921},
    {7750,3931,3933,3926,3923},{7960,3934,3929,3932,3925},{8110,3935,3933,3933,3926},{8230,3936,3935,3930,3929},
    {8440,3940,3936,3937,3931},{8680,3944,3940,3935,3932},{8860,3945,3940,3940,3934},{9070,3947,3941,3941,3933},
    {9220,3946,3940,3942,3936},{9340,3946,3944,3944,3938},{9430,3948,3947,3946,3939},{9670,3953,3947,3947,3942},
    {10090,3955,3949,3951,3947},{10450,3957,3955,3953,3948},{10660,3957,3954,3954,3951},{10870,3960,3959,3957,3951},
    {11200,3962,3959,3958,3957},{11380,3966,3963,3960,3957},{11470,3965,3965,3960,3959},{11680,3964,3963,3962,3962},
    {12130,3969,3971,3969,3963},{12400,3974,3973,3971,3971},{12610,3979,3974,3977,3972},{12880,3979,3980,3976,3977},
    {13030,3978,3980,3977,3978},{13210,3983,3982,3980,3980},{13450,3983,3985,3983,3982},{13690,3991,3984,3981,3984},
    {13840,3987,3986,3984,3984},{14050,3987,3987,3985,3985},{14200,3990,3987,3988,3986},{14530,3991,3992,3987,3990},
    {14740,3992,3989,3991,3990},{15040,3995,4000,3994,3997},{15190,3998,4001,3996,4001},{15430,4000,4001,3999,3997},
    {15760,4001,4005,4001,4000},{16000,4004,4007,4004,4006},{16270,4009,4008,4007,4005},{16480,4008,4010,4005,4006},
    {16810,4013,4014,4011,4012},{17230,4018,4016,4017,4011},{17470,4019,4020,4014,4018},{17560,4018,4020,4016,4019},
    {18040,4026,4021,4023,4022},{18280,4028,4027,4023,4021},{18490,4028,4029,4025,4027},{18700,4030,4030,4027,4027},
    {19090,4035,4035,4031,4035},{19540,4039,4039,4036,4036},{20050,4043,4044,4040,4043},{20470,4045,4044,4041,4040},
    {20770,4045,4050,4043,4049},{21070,4050,4051,4049,4047},{21310,4056,4055,4052,4052},{21670,4055,4055,4056,4054},
    {21880,4061,4058,4058,4054},{22030,4062,4059,4057,4057},{22240,4062,4060,4059,4055},{22450,4065,4064,4064,4060},
    {22840,4067,4068,4065,4065},{23050,4071,4065,4065,4064},{23200,4074,4065,4070,4065},{23260,4075,4066,4073,4066},
    {23470,4077,4069,4074,4065},{23620,4076,4072,4076,4068},{23800,4078,4071,4078,4072},{23950,4079,4072,4078,4072},
    {24160,4080,4075,4080,4067},{24370,4086,4076,4085,4077},{24580,4084,4076,4084,4077},{24820,4084,4079,4088,4078},
    {25150,4090,4082,4091,4086},{25300,4092,4087,4092,4084},{25420,4092,4087,4091,4086},{25630,4098,4089,4091,4088},
    {26110,4101,4100,4098,4097},{26380,4105,4103,4108,4101},{26500,4109,4106,4107,4103},{26800,4107,4110,4104,4109},
    {26950,4107,4109,4105,4112},{27130,4108,4112,4106,4111},{27280,4108,4113,4103,4113},{27550,4109,4115,4106,4115},
    {27760,4111,4111,4109,4114},{27940,4113,4116,4111,4114},{28270,4119,4118,4113,4114},{28450,4120,4120,4117,4117},
    {28690,4121,4123,4115,4121},{28990,4121,4123,4120,4123},{29140,4121,4126,4120,4125},{29470,4126,4131,4119,4130},
    {29650,4128,4131,4124,4133},{30070,4131,4136,4125,4137},{30250,4133,4135,4128,4135},{30460,4135,4137,4131,4137},
    {30700,4137,4140,4131,4140},{30910,4137,4142,4127,4141},{31390,4141,4147,4138,4145},{31480,4142,4148,4139,4145},
    {31690,4146,4152,4140,4153},{31930,4149,4154,4144,4153},{32230,4148,4159,4146,4158},{32410,4154,4160,4149,4159},
    {32590,4155,4161,4148,4160},{32800,4160,4161,4154,4162},{32950,4161,4164,4154,4162},{33220,4161,4169,4159,4167},
    {33400,4165,4170,4163,4170},{33850,4171,4173,4167,4172},{34000,4174,4175,4166,4175},{34150,4176,4178,4169,4179},
    {34510,4178,4184,4174,4179},{34750,4182,4188,4177,4183},{34990,4185,4187,4182,4182},{35260,4188,4187,4183,4186},
    {35530,4191,4190,4186,4185},{35800,4193,4195,4188,4189},{35860,4192,4195,4189,4190},{36070,4193,4195,4205,4192},
    {36280,4198,4196,4193,4193},{36460,4198,4199,4193,4196},{36700,4201,4202,4200,4197},{36970,4199,4205,4199,4201},
    {37540,4209,4209,4205,4205},{37750,4206,4211,4209,4208},{37960,4212,4213,4210,4209},{38140,4213,4216,4209,4212},
    {38350,4217,4218,4216,4214},{38500,4219,4220,4214,4213},{38860,4223,4225,4217,4220},{39100,4224,4224,4220,4221},
    {39340,4227,4229,4225,4221},{39790,4229,4231,4224,4226},{39910,4230,4230,4226,4228},{40120,4234,4236,4230,4230},
    {40480,4240,4237,4235,4230},{40870,4238,4238,4237,4235},{40990,4241,4239,4237,4236},{41260,4241,4247,4238,4237},
    {41350,4242,4249,4239,4241},{41530,4245,4248,4240,4239},{41890,4243,4245,4241,4239},{42070,4249,4248,4241,4238},
    {42370,4244,4250,4243,4243},{42670,4245,4250,4246,4240},{42850,4246,4249,4241,4246},{43060,4246,4249,4244,4244},
    {43210,4247,4251,4242,4243},{43510,4245,4247,4242,4243},{43720,4251,4248,4246,4244},{43900,4249,4250,4248,4244},
    {44050,4249,4250,4246,4245},{44260,4250,4251,4247,4241},{44530,4251,4252,4243,4246},{44710,4251,4253,4247,4247},
    {45040,4251,4256,4248,4248},{45220,4253,4252,4248,4246},{45370,4253,4253,4248,4245},{45520,4255,4253,4252,4247},
    {45640,4255,4252,4251,4249},{46049,4251,4248,4250,4245},
};
static constexpr FDistrictKnot InselZufahrtLevels[]={
    {700,2874,2875},{1120,2897,2892},{1360,2907,2901},{1900,2937,2929},
    {2260,2947,2946},{3130,2991,2989},{4510,3090,3084},{7090,3266,3264},
    {8020,3329,3325},{10060,3439,3438},{11710,3533,3528},{14710,3695,3692},
    {15850,3704,3706},{15970,3710,3708},{16300,3731,3725},{16630,3746,3740},
    {17080,3768,3768},{17320,3789,3783},{17890,3814,3818},{18340,3829,3839},
    {18610,3845,3855},{19030,3868,3869},{19540,3897,3898},{19840,3922,3916},
    {20170,3942,3938},{20410,3969,3951},{20770,3982,3970},{20980,3986,3982},
    {21370,4004,4007},{21760,4030,4029},{22150,4057,4058},{22450,4079,4075},
    {23277,4113,4115},
};
static constexpr FDistrictKnot EffingerWestLevels[]={
    {700,2822,2824},{1000,2821,2819},{1210,2827,2816},{1630,2820,2814},
    {1870,2810,2810},{3040,2808,2805},{3760,2802,2799},{4210,2792,2795},
    {4780,2797,2796},{5380,2794,2795},{5710,2796,2796},{6100,2792,2798},
    {7180,2791,2794},{7540,2792,2792},{8740,2797,2795},{9700,2796,2797},
    {10240,2794,2795},{11650,2804,2803},{12160,2804,2809},{12760,2807,2810},
    {13660,2816,2815},{14290,2821,2822},{14440,2825,2822},{15010,2822,2822},
    {16240,2828,2830},{16930,2838,2837},{17590,2840,2841},{18100,2846,2844},
    {18700,2852,2854},{18970,2853,2854},{19240,2858,2854},{20050,2861,2856},
    {20579,2866,2862},
};

int TrafficModel(int Index)
{
    // First three corridors each carry two cars and a cycle in each direction.
    static constexpr int Models[]={0,1,2,3,5,4, 6,8,2,3,9,7, 7,5,2,3,1,0, 9,6,4,0, 8,1};
    static_assert(UE_ARRAY_COUNT(Models)==ExtraTraffic);
    return Models[Index];
}

struct FDistrictPath
{
    TArray<FVector> Nodes;
    double Length=0.,Scale=0.;
    FDistrictPath(const FVector* Axis,int Count,const FDistrictKnot* Levels,int Knots,bool Reverse,bool Bike)
    {
        // Round survey corners once at setup. Preserve absolute height from
        // the lane profile. Runtime lookup needs just two adjacent points.
        TArray<double,TInlineAllocator<20>> Arc;
        Arc.Add(0.);
        for(int K=1;K<Count;++K)Arc.Add(Arc.Last()+FVector::Dist2D(Axis[K-1],Axis[K]));
        auto Smooth=[&](double S){
            FVector Sum=FVector::ZeroVector;
            int J=1;
            for(int Offset=-330;Offset<=330;Offset+=55){
                const double D=S+Offset;
                while(J+1<Count && D>Arc[J])++J;
                Sum+=FMath::Lerp(Axis[J-1],Axis[J],(D-Arc[J-1])/(Arc[J]-Arc[J-1]));
            }
            return Sum/13.;
        };
        auto Height=[&](int J)->double{
            const auto& K=Levels[J];
            return Bike?(Reverse?K.CycleBack:K.CycleOut):(Reverse?K.Reverse:K.Forward);
        };
        const double Side=(Reverse?-1.:1.)*(Bike?325.:165.);
        Length=Levels[Knots-1].Distance-Levels[0].Distance;
        const int Steps=FMath::CeilToInt(Length/80.);
        Scale=Steps/Length;
        Nodes.Reserve(Steps+1);
        int J=1;
        for(int K=0;K<=Steps;++K){
            const double S=Levels[0].Distance+K/Scale;
            while(J+1<Knots && S>Levels[J].Distance)++J;
            const double T=(S-Levels[J-1].Distance)/(Levels[J].Distance-Levels[J-1].Distance);
            const FVector Dir=(Smooth(S+36.)-Smooth(S-36.)).GetSafeNormal2D();
            FVector P=Smooth(S)+FVector(-Dir.Y,Dir.X,0)*Side;
            P.Z=FMath::Lerp(Height(J-1),Height(J),T)+.65;
            Nodes.Add(P);
        }
        if(Reverse)Algo::Reverse(Nodes);
    }
    FVector At(double D) const
    {
        const double K=FMath::Clamp(D,0.,Length)*Scale;
        const int J=FMath::Min(Nodes.Num()-2,FMath::FloorToInt32(K));
        return FMath::Lerp(Nodes[J],Nodes[J+1],K-J);
    }
    FVector Heading(double D,bool Bike) const
    {
        const double Axle=Bike?54.:135.;
        return (At(D+Axle)-At(D-Axle)).GetSafeNormal();
    }
};

// A sprinter can cross an entire cycle lane between two predicted positions.
// Clip the continuous pedestrian segment to the vehicle's lateral corridor.
static void YieldToWalkers(const Ride::FSession& Fleet,const FVector& P,const FVector& Heading,
                           const FVector& Half,double& Free)
{
    const FVector Across(-Heading.Y,Heading.X,0.);
    const double Width=Half.Y+51.;
    for(const auto& Ped:Fleet.Walkers){
        const auto* Walker=Ped.Body.Get();
        if(!Walker || Walker->IsHidden())continue;
        const FVector Q=Walker->GetActorLocation()-P;
        if(Q.SizeSquared2D()>FMath::Square(2100.) || !Ride::WalkerLevel(0.,2.*Half.Z,Q.Z))continue;
        const double Y=Q|Across, DY=(Ped.Velocity|Across)*.38;
        double A=0.,B=1.;
        if(FMath::Abs(DY)<.001){
            if(FMath::Abs(Y)>Width)continue;
        }else{
            const double Left=(-Width-Y)/DY,Right=(Width-Y)/DY;
            A=FMath::Max(0.,FMath::Min(Left,Right));
            B=FMath::Min(1.,FMath::Max(Left,Right));
            if(A>B)continue;
        }
        const double X=Q|Heading, DX=(Ped.Velocity|Heading)*.38;
        if(FMath::Max(X+A*DX,X+B*DX)<=0.)continue;
        Free=FMath::Min(Free,FMath::Max(0.,FMath::Min(X+A*DX,X+B*DX)-Half.X-125.));
    }
}

void DistrictDrive(UWorld* W,AActor* Vehicle,int Index,const TArray<USceneComponent*>& Wheels,
                   USLStrokeMesh* Body,FTimerHandle& Handle)
{
    using Grid=SLRegion::FGrid;
    struct FStreet { const FVector* Axis; int Count; const FDistrictKnot* Heights; int Knots; };
    static const FStreet Roads[]={
        {Grid::Laupen+2,15,LaupenLevels,UE_ARRAY_COUNT(LaupenLevels)},
        {Grid::Effinger+10,7,EffingerLevels,UE_ARRAY_COUNT(EffingerLevels)},
        {Grid::Bundesgasse+2,17,BundesgasseLevels,UE_ARRAY_COUNT(BundesgasseLevels)},
        {Grid::InselZufahrt,8,InselZufahrtLevels,UE_ARRAY_COUNT(InselZufahrtLevels)},
        {Grid::EffingerWest,8,EffingerWestLevels,UE_ARRAY_COUNT(EffingerWestLevels)}
    };
    const int Street=Index<18?Index/6:Index<22?3:4;
    const FStreet& Road=Roads[Street];
    const bool Reverse=(Index&1)!=0,Bike=TrafficModel(Index)==2 || TrafficModel(Index)==3;
    const auto Path=MakeShared<FDistrictPath>(Road.Axis,Road.Count,Road.Heights,Road.Knots,Reverse,Bike);
    const double Cruise=Bike?(Reverse?386.:445.):(Street==3?612.:715.+23.*(Index%5));
    const double Seed=Path->Length*(Index>=22?.42:Index>=18?(Index<20?.17:.64):Index%6<2?.12:Bike?.41:.65);
    FVector Half=Bike?FVector(95,29,86):FVector(222,100,86);
    auto& RoadsNow=Ride::Session(W);
    const int32 FleetSlot=Ride::TrafficVehicleIndex(RoadsNow,Vehicle);
    for(const auto& T:RoadsNow.Traffic)if(T.Unit.Get()==Vehicle){Half=T.Half;break;}
    TArray<TWeakObjectPtr<USceneComponent>> Rotors;
    for(auto* Wheel:Wheels)Rotors.Emplace(Wheel);
    auto Show=[Vehicle,Rotors](bool Visible){
        if(!Visible && !Vehicle->IsHidden())Ride::RetireTrafficHull(Vehicle);
        if(Vehicle->IsHidden()==Visible)Vehicle->SetActorHiddenInGame(!Visible);
        for(const auto& Ref:Rotors)if(auto* Part=Ref.Get())if(auto* Hub=Part->GetOwner())
            if(Hub->IsHidden()==Visible)Hub->SetActorHiddenInGame(!Visible);
    };
    Vehicle->SetActorLocationAndRotation(Path->At(Seed),Path->Heading(Seed,Bike).Rotation());
    Show(false);
    // The caller retains this single handle for a driver change. The weak
    // delegate never owns the vehicle, rider or articulated wheel actors.
    W->GetTimerManager().SetTimer(Handle,FTimerDelegate::CreateWeakLambda(Vehicle,
        [W,Vehicle,Path,Bike,Half,Show,FleetSlot,Rotors=MoveTemp(Rotors),Rider=TWeakObjectPtr<USLStrokeMesh>(Body),
         Cruise,D=Seed,Speed=Cruise,Travel=0.,Last=W->GetTimeSeconds(),Delay=0.,Retry=0.]()mutable{
        const double Now=W->GetTimeSeconds();
        if(Now<Delay)return;
        const double Dt=FMath::Clamp(Now-Last,0.,.36);
        Last=Now;
        auto* PC=W->GetFirstPlayerController();
        const APawn* Player=PC?PC->GetPawn():nullptr;
        const auto* Camera=PC?PC->PlayerCameraManager.Get():nullptr;
        const FVector Eye=Camera?Camera->GetCameraLocation():Player?Player->GetActorLocation():FVector::ZeroVector;
        const FVector P=Path->At(D);
        const double Dist=FVector::DistSquared2D(P,Eye);
        const bool Visible=Player && Dist<FMath::Square(Vehicle->IsHidden()?6550.:7100.);
        const double StepTime=Visible?FMath::Min(.08,Dt):Dt;
        Delay=Now+(!Visible?.31:Dist>FMath::Square(4000.)?.041:0.);
        auto& Fleet=Ride::Session(W);
        const FVector Heading=Path->Heading(D,Bike).GetSafeNormal2D();
        const FVector Across(-Heading.Y,Heading.X,0);
        // Atlas travel can place a walker or their newly parked vehicle
        // inside a dormant lane. Never materialise around an occupied spot.
        if(Visible && Vehicle->IsHidden()){
            auto Occupies=[&](FVector Point,double Padding){
                const FVector Delta=Point-P;
                return FMath::Abs(Delta.Z)<235. && FMath::Abs(Delta|Heading)<Half.X+Padding &&
                       FMath::Abs(Delta|Across)<Half.Y+Padding;
            };
            if(Occupies(Player->GetActorLocation(),Player->ActorHasTag(TEXT("SLMounted"))?320.:85.))return;
            for(const auto& Car:Fleet.Vehicles){
                const auto* Other=Car.Object.Get();
                if(Other && Other!=Vehicle && !Car.Occupied && !Other->IsHidden() &&
                   Occupies(Other->GetActorLocation(),Car.Half.Size2D()+8.))return;
            }
            if(Ride::WalkerInLane(Fleet,P,P,Heading,Heading,Half,0.))return;
        }
        const double Left=Path->Length-D;
        if(Left<1.){
            // Even after a long wait, never recycle through the camera.
            if(Visible==Vehicle->IsHidden())Show(Visible);
            Speed=0.;
            if(Now<Retry)return;
            Retry=Now+.35;
            const FVector Start=Path->At(0.);
            auto Offscreen=[&](FVector Point){
                const FVector Gap=Point-Eye;
                return Gap.SizeSquared2D()>FMath::Square(8350.) ||
                    (Camera && Gap.SizeSquared2D()>FMath::Square(1550.) &&
                      (Gap|Camera->GetCameraRotation().Vector())< -650.);
            };
            if(!Offscreen(P) || !Offscreen(Start))return;
            for(const auto& T:Fleet.Traffic){
                auto* Other=T.Unit.Get();
                if(Other && Other!=Vehicle && FVector::DistSquared2D(Other->GetActorLocation(),Start)<FMath::Square(1020.))return;
            }
            const FVector Entry=Path->Heading(0.,Bike).GetSafeNormal2D();
            if(ParkedAhead(W,Start,Entry,Half.X,Half.Y,1200.)<650.)return;
            Show(false);
            Vehicle->SetActorLocationAndRotation(Start,Entry.Rotation());
            D=0.;Speed=Cruise*.56;return;
        }
        double Free=Left;
        double FootGap=Free;
        auto Avoid=[&](FVector Point,double Nose,double Width,double Gap,bool CanOverrun=false){
            const FVector Relative=Point-P;
            if(FMath::Abs(Relative.Z)>220. || Relative.SizeSquared2D()>FMath::Square(2850.))return;
            const double Forward=Relative|Heading;
            if(Forward<=0. || FMath::Abs(Relative|Across)>Half.Y+Width+13.)return;
            double& Clearance=CanOverrun?FootGap:Free;
            Clearance=FMath::Min(Clearance,FMath::Max(0.,Forward-Half.X-Nose-Gap));
        };
        for(const auto& T:Fleet.Traffic){
            auto* Unit=T.Unit.Get();
            if(!Unit || Unit==Vehicle)continue;
            const FVector Q=Unit->GetActorLocation();
            if(FVector::DistSquared2D(P,Q)>FMath::Square(2850.))continue;
            const FVector U=Unit->GetActorForwardVector().GetSafeNormal2D();
            const double C=FMath::Abs(U|Heading),S=FMath::Abs(U|Across);
            const double Extent=T.Half.X*C+T.Half.Y*S,Width=T.Half.Y*C+T.Half.X*S;
            if(!Unit->IsHidden() && Vehicle->IsHidden() && Ride::Touch(T,P,Heading,Half))return;
            Avoid(Q,Extent,Width,100.);
            if(C<.90)Avoid(Q+T.Velocity*.45,Extent,Width,130.);
        }
        if(Visible){
            if(Player && !Player->ActorHasTag(TEXT("SL.TramPassenger"))){
                const bool Mounted=Player->ActorHasTag(TEXT("SLMounted"));
                // An unavoidable last-second crossing reaches Contact on foot
                // or the physics solver in a car. Keep both cycle guards.
                const bool LimitedBrake=(!Bike && !Mounted) ||
                    (Fleet.Chaos.IsValid() && Ride::TrafficHullIndex(Fleet,Vehicle)!=INDEX_NONE);
                Avoid(Player->GetActorLocation(),Mounted?260.:47.,Mounted?178.:52.,98.,LimitedBrake);
                Avoid(Player->GetActorLocation()+Player->GetVelocity().GetClampedToMaxSize2D(880.)*.42,
                      Mounted?260.:47.,Mounted?178.:52.,90.,LimitedBrake);
            }
            YieldToWalkers(Fleet,P,Heading,Half,Free);
            Free=ParkedAhead(W,P,Heading,Half.X,Half.Y,Free);
        }
        const double Brake=Bike?232.:370.;
        const double Wanted=FMath::Min(Cruise,FMath::Sqrt(2.*Brake*FMath::Min(Free,FootGap)));
        Speed=FMath::FInterpConstantTo(Speed,Wanted,StepTime,Wanted<Speed?Brake:154.);
        if(Ride::TrafficImpactHold(Fleet,FleetSlot,Now))Speed=0.;
        double Step=FMath::Min(Speed*StepTime,Free);
        if(Visible && Step>.001 && Ride::WalkerInLane(Fleet,P,Path->At(D+Step),Heading,
                Path->Heading(D+Step,Bike).GetSafeNormal2D(),Half,StepTime)){
            Speed=0.;Step=0.;
        }
        D+=Step;Travel+=Step;
        if(Free<.01)Speed=0.;
        FRotator Facing=Path->Heading(D,Bike).Rotation();
        if(Bike && Visible){
            if(auto* Mesh=Rider.Get())Mesh->Phase=FMath::Fmod(Travel/68.,2.*UE_DOUBLE_PI);
            for(int K=0;K<Rotors.Num();++K)if(auto* Rotor=Rotors[K].Get())
                Rotor->SetRelativeRotation(FRotator(-FMath::RadiansToDegrees(Travel/(K==2?68.:34.)),0,0));
        }
        if(Step>.001 || Visible==Vehicle->IsHidden())
            Vehicle->SetActorLocationAndRotation(Path->At(D),Facing);
        if(Visible==Vehicle->IsHidden())Show(Visible);
    }),1.f/60.f,FTimerManagerTimerParameters{true,true,.025f+.009f*Index});
}
