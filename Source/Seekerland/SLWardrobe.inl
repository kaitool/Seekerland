// One hundred additional cooked MetaHuman instances. Never instantiate
// the entire catalogue. The first eight entries dress the road crews.
// The street cast samples a rotating set of looks per world.
static FSoftObjectPath CityLook(int Index)
{
    static constexpr const TCHAR* People[]={
        TEXT("MHI_g0_bbody_4_fface_24_v0"),
        TEXT("MHI_g8_bbody_7_fface_37_v8"),
        TEXT("MHI_g4_bbody_8_fface_42_v4"),
        TEXT("MHI_g4_bbody_2_fface_14_v4"),
        TEXT("MHI_g3_bbody_9_fface_47_v3"),
        TEXT("MHI_g7_bbody_4_fface_23_v7"),
        TEXT("MHI_g10_bbody_3_fface_15_v10"),
        TEXT("MHI_g0_bbody_2_fface_13_v0"),
        TEXT("MHI_g0_bbody_3_fface_15_v0"),
        TEXT("MHI_g12_bbody_3_fface_17_v12"),
        TEXT("MHI_g11_bbody_4_fface_23_v11"),
        TEXT("MHI_g1_bbody_6_fface_32_v1"),
        TEXT("MHI_g11_bbody_8_fface_40_v11"),
        TEXT("MHI_g12_bbody_8_fface_41_v12"),
        TEXT("MHI_g5_bbody_5_fface_28_v5"),
        TEXT("MHI_g5_bbody_5_fface_25_v5"),
        TEXT("MHI_g8_bbody_0_fface_0_v8"),
        TEXT("MHI_g13_bbody_0_fface_2_v13"),
        TEXT("MHI_g1_bbody_3_fface_16_v1"),
        TEXT("MHI_g0_bbody_7_fface_37_v0"),
        TEXT("MHI_g13_bbody_0_fface_4_v13"),
        TEXT("MHI_g12_bbody_7_fface_39_v12"),
        TEXT("MHI_g3_bbody_5_fface_26_v3"),
        TEXT("MHI_g5_bbody_9_fface_47_v5"),
        TEXT("MHI_g7_bbody_5_fface_25_v7"),
        TEXT("MHI_g10_bbody_5_fface_25_v10"),
        TEXT("MHI_g1_bbody_2_fface_14_v1"),
        TEXT("MHI_g10_bbody_3_fface_18_v10"),
        TEXT("MHI_g7_bbody_3_fface_18_v7"),
        TEXT("MHI_g10_bbody_2_fface_10_v10"),
        TEXT("MHI_g6_bbody_3_fface_17_v6"),
        TEXT("MHI_g4_bbody_4_fface_22_v4"),
        TEXT("MHI_g1_bbody_2_fface_12_v1"),
        TEXT("MHI_g1_bbody_0_fface_3_v1"),
        TEXT("MHI_g0_bbody_2_fface_12_v0"),
        TEXT("MHI_g2_bbody_7_fface_36_v2"),
        TEXT("MHI_g11_bbody_1_fface_6_v11"),
        TEXT("MHI_g6_bbody_2_fface_14_v6"),
        TEXT("MHI_g4_bbody_7_fface_38_v4"),
        TEXT("MHI_g6_bbody_0_fface_3_v6"),
        TEXT("MHI_g1_bbody_2_fface_13_v1"),
        TEXT("MHI_g8_bbody_7_fface_35_v8"),
        TEXT("MHI_g5_bbody_8_fface_43_v5"),
        TEXT("MHI_g12_bbody_6_fface_33_v12"),
        TEXT("MHI_g10_bbody_4_fface_23_v10"),
        TEXT("MHI_g3_bbody_1_fface_7_v3"),
        TEXT("MHI_g8_bbody_0_fface_2_v8"),
        TEXT("MHI_g12_bbody_1_fface_5_v12"),
        TEXT("MHI_g4_bbody_8_fface_41_v4"),
        TEXT("MHI_g10_bbody_2_fface_11_v10"),
        TEXT("MHI_g12_bbody_0_fface_2_v12"),
        TEXT("MHI_g7_bbody_7_fface_38_v7"),
        TEXT("MHI_g3_bbody_4_fface_24_v3"),
        TEXT("MHI_g8_bbody_5_fface_25_v8"),
        TEXT("MHI_g12_bbody_1_fface_6_v12"),
        TEXT("MHI_g6_bbody_1_fface_5_v6"),
        TEXT("MHI_g6_bbody_1_fface_8_v6"),
        TEXT("MHI_g11_bbody_4_fface_24_v11"),
        TEXT("MHI_g1_bbody_9_fface_49_v1"),
        TEXT("MHI_g7_bbody_3_fface_17_v7"),
        TEXT("MHI_g2_bbody_0_fface_1_v2"),
        TEXT("MHI_g11_bbody_2_fface_14_v11"),
        TEXT("MHI_g6_bbody_1_fface_6_v6"),
        TEXT("MHI_g5_bbody_4_fface_22_v5"),
        TEXT("MHI_g0_bbody_3_fface_19_v0"),
        TEXT("MHI_g6_bbody_8_fface_40_v6"),
        TEXT("MHI_g10_bbody_7_fface_39_v10"),
        TEXT("MHI_g4_bbody_1_fface_9_v4"),
        TEXT("MHI_g7_bbody_9_fface_48_v7"),
        TEXT("MHI_g5_bbody_2_fface_11_v5"),
        TEXT("MHI_g4_bbody_7_fface_36_v4"),
        TEXT("MHI_g11_bbody_9_fface_47_v11"),
        TEXT("MHI_g11_bbody_7_fface_39_v11"),
        TEXT("MHI_g2_bbody_1_fface_6_v2"),
        TEXT("MHI_g8_bbody_2_fface_13_v8"),
        TEXT("MHI_g1_bbody_6_fface_31_v1"),
        TEXT("MHI_g10_bbody_7_fface_35_v10"),
        TEXT("MHI_g0_bbody_9_fface_49_v0"),
        TEXT("MHI_g2_bbody_2_fface_14_v2"),
        TEXT("MHI_g3_bbody_8_fface_40_v3"),
        TEXT("MHI_g11_bbody_7_fface_36_v11"),
        TEXT("MHI_g6_bbody_8_fface_41_v6"),
        TEXT("MHI_g12_bbody_7_fface_36_v12"),
        TEXT("MHI_g4_bbody_0_fface_0_v4"),
        TEXT("MHI_g11_bbody_5_fface_27_v11"),
        TEXT("MHI_g1_bbody_9_fface_48_v1"),
        TEXT("MHI_g9_bbody_6_fface_32_v9"),
        TEXT("MHI_g7_bbody_8_fface_40_v7"),
        TEXT("MHI_g7_bbody_2_fface_11_v7"),
        TEXT("MHI_g4_bbody_2_fface_10_v4"),
        TEXT("MHI_g3_bbody_9_fface_45_v3"),
        TEXT("MHI_g4_bbody_8_fface_40_v4"),
        TEXT("MHI_g7_bbody_4_fface_20_v7"),
        TEXT("MHI_g0_bbody_0_fface_1_v0"),
        TEXT("MHI_g2_bbody_6_fface_34_v2"),
        TEXT("MHI_g7_bbody_9_fface_49_v7"),
        TEXT("MHI_g11_bbody_9_fface_46_v11"),
        TEXT("MHI_g10_bbody_3_fface_16_v10"),
        TEXT("MHI_g3_bbody_8_fface_43_v3"),
        TEXT("MHI_g6_bbody_4_fface_20_v6"),
    };
    static_assert(UE_ARRAY_COUNT(People)==100);
    const auto* Name=People[Index%100];
    return FSoftObjectPath(FString::Printf(TEXT("/MetaHumanCrowdContent/Instances/%s.%s"),Name,Name));
}

struct FStreetWardrobe
{
    TSharedPtr<FStreamableHandle> Garments[16];
    int Start=FMath::RandRange(0,91);
    // Launch four requests at a time as streets activate. Completed handles
    // are shared by the resident and neighbourhood queues for this world.
    UObject* Pick(int Index,UObject* Fallback){
        if(!UAssetManager::IsInitialized() || Index%5==0)return Fallback;
        const int Slot=(Index*7)%16;
        auto& Kit=Garments[Slot];
        if(!Kit){
            auto& Stream=UAssetManager::GetStreamableManager();
            for(int I=Slot/4*4;I<Slot/4*4+4;++I)
                if(!Garments[I])Garments[I]=Stream.RequestAsyncLoad(CityLook(8+(Start+I*17)%92));
        }
        if(Kit && Kit->HasLoadCompleted()){
            if(auto* Selected=Kit->GetLoadedAsset())return Selected;
        }
        return Fallback;
    }
};
