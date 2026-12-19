//
// Created by Louis-Philippe on 12/16/2026.
//

#ifndef TOTALBATTLE2D_CHARACTERS_H
#define TOTALBATTLE2D_CHARACTERS_H
#include <vector>

//general stats
struct CharactersStats {
    //character general stats
    int age = 0;
    int influence = 0;
    int loyalty = 0;//for nobles only
    int command = 0;
    int governance = 0;
    int zeal = 0;
    //Only to Leader and Noble.
    int characterLevel = 1;
    float baseTurnExpGain = 25.f;

    //if has a estate
    int estateAmount = 0;
};

struct LeaderAndNobleTraits{


};

struct WifeTraits {
    //traits desc
    const char* name;
    const char* desc;
    SDL_Texture* wifeTraitIcon;
    int publicOrderModifier = 0;
    float pregnantChance = 1.0f;
    int influenceBonus = 0;
    int loyaltyBonus = 0;
    int commandBonus = 0;
    int governanceBonus = 0;
    int zealBonus = 0;
    float illegitimateChance = 1.0f;
    int factionAllegiance = 0;
    int usurperAllegiance = 0;
    int diplomacyModifier = 0;
    float corruptionModifier = 0.0f;
    float incomeModifier = 0.0f;
    float commerceIncomeModifier = 0.0f;
    float researchRateModifier = 0.0f;
    int suppliesBonus = 0;
    int siegeHoldoutBonus = 0;
};

//database of the different traits for the wife and the benefits/malus
inline std::vector<WifeTraits> GetWifeTraits(){
    // name, desc, icon, publicOrder, pregnant, influence, loyalty, command, governance, zeal,
    // illegitimate, factionAlleg, usurperAlleg, diplomacy, corruption, income, commerceIncome, research, supplies, siege
    static const std::vector<WifeTraits> database = {
        {"MidWife", "She understands how to nurse pregnant mothers to successful births, considerably decreasing the chances that their offspring will be stillborn.", wifeTraitMidWifeIconTexture, 2, 1.20f, 0, 0, 0, 0, 0},
        {"Strict", "This woman is a harpy - she demands that the rules be observed to the very letter.", wifeTraitStrictIconTexture, 0, 1.0f, 0, 1, 1, 0, 1},
        {"Loyal", "This lady is utterly loyal to her husband and inspired the same devotion in others.", wifeTraitLoyalIconTexture, 0, 1.0f, 0, 2, 0, 0, 0, 1.0f, 2},
        {"Faithful", "This lady adores her chosen husband and would never cuckold and betray him.", wifeTraitFaithfulIconTexture, 2, 1.0f, 0, 0, 0, 0, 1, 0.5f},
        {"Unfaithful", "This one is an adulterer. Her husband may not be aware, but her dalliances are common knowledge among the people.", wifeTraitUnfaithfulIconTexture, 0, 1.0f, 0, -1, 0, 0, -1, 1.5f},
        {"Wise", "Calm yourself, husband, the plan will come to fruition eventually - we just have to wait.", wifeTraitWiseIconTexture, 0, 1.0f, 0, -1, 0, 0, -2, 1.0f, 0, 0, 1},
        {"Demanding", "This woman's husband wishes he'd died on campaign years prior.", wifeTraitDemandingIconTexture, 0, 1.0f, 0, -2, 0, 0, 2},
        {"Wasteful", "What? We take what we desire - have you forgotten?", wifeTraitWastefulIconTexture, 0, 1.0f, 0, 0, 0, -1, 0, 1.0f, 0, 0, 0, 0.20f},
        {"Natural Beauty", "This one needs no adornment but the morning sun, so pleasing is her countenance.", wifeTraitNaturalBeautyIconTexture, 0, 1.20f, 0, 0, 0, 0, 1},
        {"Educated", "Unusually for the times, this lady has been taught well, which has bestowed advantage upon her husband and his men.", wifeTraitEducatedIconTexture, 0, 1.0f, 0, 0, 1, 1, 0, 1.0f, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.20f},
        {"Well Connected", "It's not what you know, but who.", wifeTraitWellConnectedIconTexture, 0, 1.0f, 0, 0, 0, 1, 0, 1.0f, 0, 0, 0, 0.0f, 0.10f},
        {"Sensible", "Prudent, good sense abounds when this woman is present - she calms hot heads with her cool words.", wifeTraitSensibleIconTexture, 0, 1.0f, 0, 1, 0, 1, 1},
        {"Renowned", "This lady is well known and liked by her husband's people, which has considerably smoothed his passage through life.", wifeTraitRenownedIconTexture, 0, 1.0f, 0, 0, 1, 1, 0},
        {"Wealthy", "This woman has somehow accumulated much gold. No one knows for sure how, but they have some very nasty suspicions!", wifeTraitWealthyIconTexture, 0, 1.0f, 0, -1, 0, 0, 0, 1.0f, 0, 0, 0, -0.10f, 0.0f, 0.10f},
        {"Charming", "Her warm, pleasant nature and natural charm do much to improve her husband's stature.", wifeTraitCharmingIconTexture, 0, 1.0f, 1, 0, 0, 0, 0},
        {"Ugly", "Well, she's rich, which takes the edge off a little.", wifeTraitUglyIconTexture, 0, 0.80f, 0, 0, 0, 0, -1, 1.20f},
        {"Gossip", "Unhelpfully, she speaks when she should stay silent, spreading rumours that may not even be true.", wifeTraitGossipIconTexture, 0, 1.0f, 0, -1, 0, 0, 0, 1.0f, 0, 2},
        {"Arrogant", "This woman has an inflated sense of her own importance and abilities, which has proved unhelpful to her husband's career.", wifeTraitArrogantIconTexture, 0, 1.0f, 0, 0, 1, -1, 1},
        {"Noble", "It's a matter of breeding, you understand.", wifeTraitNobleIconTexture, 0, 1.0f, 1, -1, 0, 0, 0},
        {"Ambitious", "This woman is consumed with ambition, for her husband, his faction, and for herself.", wifeTraitAmbitiousIconTexture, 3, 1.0f, 0, 0, 0, 0, 0, 1.0f, 0, 2, -1},
        {"Organised", "She knows how to keep her head cool and stick to the plan when all around are floundering in panic.", wifeTraitOrganisedIconTexture, 0, 1.0f, 0, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 5, 1},
        {"Brutal", "This woman is every bit the savage, with a taste for blood that's difficult to sate. People obey her husband for fear of what her influence might mean for them.", wifeTraitBrutalIconTexture, -3, 1.0f, 0, -1, 1, 0, 0},
    };
    return database;
}

#endif //TOTALBATTLE2D_CHARACTERS_H
