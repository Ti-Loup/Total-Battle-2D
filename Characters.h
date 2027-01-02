//
// Created by Louis-Philippe on 12/16/2026.
//

#ifndef TOTALBATTLE2D_CHARACTERS_H
#define TOTALBATTLE2D_CHARACTERS_H
#include <vector>
#include <algorithm>
#include <array>
#include "Date.h"

enum class AgeStage {
Baby, Young, Adult, OldAdult
};
constexpr int nmbTurnsPerYear = Date::kTurnsPerYear;
inline AgeStage GetAgeStage(int age){
    if (age < 6) return AgeStage::Baby;
    if (age < 17) return AgeStage::Young;
    if (age < 36) return AgeStage::Adult;
    return AgeStage::OldAdult;
}

enum class LeaderAndNobleTraitsType{//in general
    Experience, Heroic, Legendary, Personality, Sinful, Wise, Industrious, Noble, Virtuous, Brutish
};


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

    //random starting trait
    std::vector<LeaderAndNobleTraitsType> traits;

    //if has a estate
    int estateAmount = 0;
    //Aging age = spawnAge + (turns since spawn) / 4
    int spawnTurn = 1;//turn the character appeared
    int spawnAge = 0;//age on that turn

    void RefreshAge(int currentTurn) {
        if (bCharacterDead)return;//to stop aging if dead
        age = spawnAge + std::max(0, currentTurn - spawnTurn) / nmbTurnsPerYear;
    }
    AgeStage GetStage() const { return GetAgeStage(age); }

    //die of old age or in battle
    bool bCharacterDead = false;
};


enum class LeaderAndNobleTraitsSpecificType{

};

struct LeaderAndNobleTraits{
    LeaderAndNobleTraitsType type;
    const char* name;
    const char* desc;
};

struct LeaderAndNobleSpecificTraits{

};

//database
inline const std::vector<LeaderAndNobleTraits>& GetLeaderAndNobleTraits(){
    static const std::vector<LeaderAndNobleTraits> database{
        {LeaderAndNobleTraitsType::Experience, "Experience", "desc"},
        {LeaderAndNobleTraitsType::Heroic, "Heroic", "desc"},
        {LeaderAndNobleTraitsType::Legendary, "Legendary", "desc"},
        {LeaderAndNobleTraitsType::Personality, "Personality", "desc"},
        {LeaderAndNobleTraitsType::Sinful, "Sinful", "desc"},
        {LeaderAndNobleTraitsType::Wise, "Wise", "desc"},
        {LeaderAndNobleTraitsType::Industrious, "Industrious", "desc"},
        {LeaderAndNobleTraitsType::Noble, "Noble", "desc"},
        {LeaderAndNobleTraitsType::Virtuous, "Virtuous", "desc"},
        {LeaderAndNobleTraitsType::Brutish, "Brutish", "desc"}
    };
    return database;
}
constexpr int kMaleTraitsTypeCount = (int)LeaderAndNobleTraitsType::Brutish + 1;
constexpr int kMaxStartingTraits = 3;//per character

enum class WifeTraitType {
    MidWife, Strict, Loyal, Faithful, Unfaithful, Wise, Demanding, Wasteful,
    NaturalBeauty, Educated, WellConnected, Sensible, Renowned, Wealthy,
    Charming, Ugly, Gossip, Arrogant, Noble, Ambitious, Organised, Brutal
};

struct WifeTraits {
    WifeTraitType type;
    const char* name;
    const char* desc;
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

inline const std::vector<WifeTraits>& GetWifeTraits() {
    // type, name, desc, publicOrder, pregnant, influence, loyalty, command, governance, zeal,
    // illegitimate, factionAlleg, usurperAlleg, diplomacy, corruption, income, commerceIncome, research, supplies, siege
    static const std::vector<WifeTraits> database = {
        {WifeTraitType::MidWife, "MidWife", "She understands how to nurse pregnant mothers to successful births, considerably decreasing the chances that their offspring will be stillborn.", 2, 1.20f, 0, 0, 0, 0, 0},
        {WifeTraitType::Strict, "Strict", "This woman is a harpy - she demands that the rules be observed to the very letter.", 0, 1.0f, 0, 1, 1, 0, 1},
        {WifeTraitType::Loyal, "Loyal", "This lady is utterly loyal to her husband and inspired the same devotion in others.", 0, 1.0f, 0, 2, 0, 0, 0, 1.0f, 2},
        {WifeTraitType::Faithful, "Faithful", "This lady adores her chosen husband and would never cuckold and betray him.", 2, 1.0f, 0, 0, 0, 0, 1, 0.5f},
        {WifeTraitType::Unfaithful, "Unfaithful", "This one is an adulterer. Her husband may not be aware, but her dalliances are common knowledge among the people.", 0, 1.0f, 0, -1, 0, 0, -1, 1.5f},
        {WifeTraitType::Wise, "Wise", "Calm yourself, husband, the plan will come to fruition eventually - we just have to wait.", 0, 1.0f, 0, -1, 0, 0, -2, 1.0f, 0, 0, 1},
        {WifeTraitType::Demanding, "Demanding", "This woman's husband wishes he'd died on campaign years prior.", 0, 1.0f, 0, -2, 0, 0, 2},
        {WifeTraitType::Wasteful, "Wasteful", "What? We take what we desire - have you forgotten?", 0, 1.0f, 0, 0, 0, -1, 0, 1.0f, 0, 0, 0, 0.20f},
        {WifeTraitType::NaturalBeauty, "Natural Beauty", "This one needs no adornment but the morning sun, so pleasing is her countenance.", 0, 1.20f, 0, 0, 0, 0, 1},
        {WifeTraitType::Educated, "Educated", "Unusually for the times, this lady has been taught well, which has bestowed advantage upon her husband and his men.", 0, 1.0f, 0, 0, 1, 1, 0, 1.0f, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.20f},
        {WifeTraitType::WellConnected, "Well Connected", "It's not what you know, but who.", 0, 1.0f, 0, 0, 0, 1, 0, 1.0f, 0, 0, 0, 0.0f, 0.10f},
        {WifeTraitType::Sensible, "Sensible", "Prudent, good sense abounds when this woman is present - she calms hot heads with her cool words.", 0, 1.0f, 0, 1, 0, 1, 1},
        {WifeTraitType::Renowned, "Renowned", "This lady is well known and liked by her husband's people, which has considerably smoothed his passage through life.", 0, 1.0f, 0, 0, 1, 1, 0},
        {WifeTraitType::Wealthy, "Wealthy", "This woman has somehow accumulated much gold. No one knows for sure how, but they have some very nasty suspicions!", 0, 1.0f, 0, -1, 0, 0, 0, 1.0f, 0, 0, 0, -0.10f, 0.0f, 0.10f},
        {WifeTraitType::Charming, "Charming", "Her warm, pleasant nature and natural charm do much to improve her husband's stature.", 0, 1.0f, 1, 0, 0, 0, 0},
        {WifeTraitType::Ugly, "Ugly", "Well, she's rich, which takes the edge off a little.", 0, 0.80f, 0, 0, 0, 0, -1, 1.20f},
        {WifeTraitType::Gossip, "Gossip", "Unhelpfully, she speaks when she should stay silent, spreading rumours that may not even be true.", 0, 1.0f, 0, -1, 0, 0, 0, 1.0f, 0, 2},
        {WifeTraitType::Arrogant, "Arrogant", "This woman has an inflated sense of her own importance and abilities, which has proved unhelpful to her husband's career.", 0, 1.0f, 0, 0, 1, -1, 1},
        {WifeTraitType::Noble, "Noble", "It's a matter of breeding, you understand.", 0, 1.0f, 1, -1, 0, 0, 0},
        {WifeTraitType::Ambitious, "Ambitious", "This woman is consumed with ambition, for her husband, his faction, and for herself.", 3, 1.0f, 0, 0, 0, 0, 0, 1.0f, 0, 2, -1},
        {WifeTraitType::Organised, "Organised", "She knows how to keep her head cool and stick to the plan when all around are floundering in panic.", 0, 1.0f, 0, 0, 0, 0, 0, 1.0f, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 5, 1},
        {WifeTraitType::Brutal, "Brutal", "This woman is every bit the savage, with a taste for blood that's difficult to sate. People obey her husband for fear of what her influence might mean for them.", -3, 1.0f, 0, -1, 1, 0, 0},
    };
    return database;
}

//Followers traits for the Leader and Noble
enum FollowersTraitsType{
    Champion, Scribe, Bard, Forager, Pillager,
    Quartermaster, Priest, SiegeEngineer
};

struct FollowersTraits{
    FollowersTraitsType type;
    const char* name;
    const char* desc;
    int level = 1;//(5 levels)
    //champion
    int command = 0;
    float commanderArmour = 0.f;//%
    float commanderChargeBonus = 0.f;//%
    int commanderMeleeSkill = 0;
    //Scribe
    int constructionTimeTB = 0;//(local province)
    float incomeBonusAll = 0.f;//(local province)%
    int governance = 0;
    //Bard
    int fame = 0;
    float unitReplenishmentMultiplier = 0.f;//(commanded force or own armies in governed province)%
    int zeal = 0;
    int commanderMorale = 0;//(commanded army)
    //Forager
    bool bImmuneSnowAttrition = false;//(commanded force or own armies in govered province)
    int foodProduction = 0;//(local province)
    int foodProductionEnemyProvince = 0;//(local enemy province)
    //Pillager
    int supplies = 0;//(commanded force or own armies in govered province)
    float incomeRaidingSacking = 0.f;//(commanded army)%
    bool bStopForeignReplenishment = false;//(in province)
    int enemySupplies = 0;//(local province)
    int enemyMorale = 0;//(local province)
    //Quartermaster
    float campaignMovementRange = 0.f;//%
    float upkeepCostUnits = 0.f;//% (commanded force or own armies in governed province)
    float recruitmentCostUnits = 0.f;//% (commanded force or own armies in governed province)
    //Priest
    int factionAllegiance = 0;
    float enemyCampaignMovementRange = 0.f;//%(local province)
    bool bEnemyUnitAttrition = false;//(local province)
    int loyalty = 0;
    int publicOrderEnemy = 0;//(local enemy province)
    //SiegeEngineer
    float catapultsAmmunition = 0.f;//(commanded force)
    float catapultsRange = 0.f;//(comanded force)
    int siegeHoldoutTime = 0;//(local settlement)
    int unitMoraleUnderSiege = 0;//(local settlement)
    int enemySiegeHoldoutTime = 0;//(enemy in province)
};

inline const std::vector<FollowersTraits>& GetFollowersTraits() {
    static const char* champ = "Powerful men attract enemies; this one ensures they never get close enough to strike.";
    static const char* scribe = "In this increasingly complex world, there is an ever-increasing number of documents to be created, copied and preserved.";
    static const char* bard = "Everyone stops to hear his hummable tunes and enticing rhymes.";
    static const char* forager = "When campaigning, it makes sense to bring someone who knows how to find provisions anywhere and everywhere.";
    static const char* pillager = "In war, there is no time for niceties - this mans will ruthlessly strip the area for money or goods,using violence where necessary.";
    static const char* quarter = "This fellow is essential - he keeps the army fed, watered, armed and, most importantly, moving.";
    static const char* priest = "This man has heard the Word and wishes to pass it on to others.";
    static const char* siege = "If breaking into places is your goal, this man will make it happen.";

    static const std::vector<FollowersTraits> database = {
        // Champion
        {.type=Champion, .name="Champion", .desc=champ, .level=1, .command=1, .commanderMeleeSkill=5},
        {.type=Champion, .name="Champion", .desc=champ, .level=2, .command=1, .commanderMeleeSkill=10},
        {.type=Champion, .name="Champion", .desc=champ, .level=3, .command=2, .commanderChargeBonus=1.10f, .commanderMeleeSkill=10},
        {.type=Champion, .name="Champion", .desc=champ, .level=4, .command=2, .commanderArmour=1.10f, .commanderChargeBonus=1.10f, .commanderMeleeSkill=10},
        {.type=Champion, .name="Champion", .desc=champ, .level=5, .command=3, .commanderArmour=1.10f, .commanderChargeBonus=1.10f, .commanderMeleeSkill=15},

        // Scribe
        {.type=Scribe, .name="Scribe", .desc=scribe, .level=1, .incomeBonusAll=1.05f, .governance=1},
        {.type=Scribe, .name="Scribe", .desc=scribe, .level=2, .incomeBonusAll=1.10f, .governance=1},
        {.type=Scribe, .name="Scribe", .desc=scribe, .level=3, .incomeBonusAll=1.15f, .governance=2},
        {.type=Scribe, .name="Scribe", .desc=scribe, .level=4, .incomeBonusAll=1.20f, .governance=2},
        {.type=Scribe, .name="Scribe", .desc=scribe, .level=5, .constructionTimeTB=-2, .incomeBonusAll=1.25f, .governance=3},

        // Bard
        {.type=Bard, .name="Bard", .desc=bard, .level=1, .unitReplenishmentMultiplier=1.05f, .zeal=1},
        {.type=Bard, .name="Bard", .desc=bard, .level=2, .unitReplenishmentMultiplier=1.10f, .zeal=1},
        {.type=Bard, .name="Bard", .desc=bard, .level=3, .unitReplenishmentMultiplier=1.15f, .zeal=2},
        {.type=Bard, .name="Bard", .desc=bard, .level=4, .unitReplenishmentMultiplier=1.20f, .zeal=2},
        {.type=Bard, .name="Bard", .desc=bard, .level=5, .fame=10, .unitReplenishmentMultiplier=1.25f, .zeal=3, .commanderMorale=10},

        // Forager
        {.type=Forager, .name="Forager", .desc=forager, .level=1, .foodProduction=5},
        {.type=Forager, .name="Forager", .desc=forager, .level=2, .foodProduction=10, .foodProductionEnemyProvince=-7},
        {.type=Forager, .name="Forager", .desc=forager, .level=3, .foodProduction=20, .foodProductionEnemyProvince=-10},
        {.type=Forager, .name="Forager", .desc=forager, .level=4, .foodProduction=35, .foodProductionEnemyProvince=-12},
        {.type=Forager, .name="Forager", .desc=forager, .level=5, .bImmuneSnowAttrition=true, .foodProduction=50, .foodProductionEnemyProvince=-15},

        // Pillager
        {.type=Pillager, .name="Pillager", .desc=pillager, .level=1, .incomeRaidingSacking=1.05f, .enemyMorale=-2},
        {.type=Pillager, .name="Pillager", .desc=pillager, .level=2, .supplies=5, .incomeRaidingSacking=1.10f, .enemySupplies=-5, .enemyMorale=-4},
        {.type=Pillager, .name="Pillager", .desc=pillager, .level=3, .supplies=5, .incomeRaidingSacking=1.15f, .enemySupplies=-5, .enemyMorale=-6},
        {.type=Pillager, .name="Pillager", .desc=pillager, .level=4, .supplies=10, .incomeRaidingSacking=1.20f, .enemySupplies=-10, .enemyMorale=-8},
        {.type=Pillager, .name="Pillager", .desc=pillager, .level=5, .supplies=10, .incomeRaidingSacking=1.25f, .bStopForeignReplenishment=true, .enemySupplies=-10, .enemyMorale=-10},

        // Quartermaster
        {.type=Quartermaster, .name="Quartermaster", .desc=quarter, .level=1, .campaignMovementRange=1.05f},
        {.type=Quartermaster, .name="Quartermaster", .desc=quarter, .level=2, .campaignMovementRange=1.10f},
        {.type=Quartermaster, .name="Quartermaster", .desc=quarter, .level=3, .campaignMovementRange=1.15f, .upkeepCostUnits=-1.05f},
        {.type=Quartermaster, .name="Quartermaster", .desc=quarter, .level=4, .campaignMovementRange=1.20f, .upkeepCostUnits=-1.10f},
        {.type=Quartermaster, .name="Quartermaster", .desc=quarter, .level=5, .campaignMovementRange=1.30f, .upkeepCostUnits=-1.15f, .recruitmentCostUnits=-1.20f},

        // Priest
        {.type=Priest, .name="Priest", .desc=priest, .level=1, .factionAllegiance=2, .loyalty=1, .publicOrderEnemy=-2},
        {.type=Priest, .name="Priest", .desc=priest, .level=2, .factionAllegiance=2, .enemyCampaignMovementRange=-1.10, .loyalty=2, .publicOrderEnemy=-4},
        {.type=Priest, .name="Priest", .desc=priest, .level=3, .factionAllegiance=4, .enemyCampaignMovementRange=-1.10f, .loyalty=3, .publicOrderEnemy=-4},
        {.type=Priest, .name="Priest", .desc=priest, .level=4, .factionAllegiance=4, .enemyCampaignMovementRange=-1.20f, .loyalty=4, .publicOrderEnemy=-8},
        {.type=Priest, .name="Priest", .desc=priest, .level=5, .factionAllegiance=6, .enemyCampaignMovementRange=-1.20f, .bEnemyUnitAttrition=true, .loyalty=5, .publicOrderEnemy=-8},

        // SiegeEngineer
        {.type=SiegeEngineer, .name="Siege Engineer", .desc=siege, .level=1, .siegeHoldoutTime=1, .enemySiegeHoldoutTime=-1},
        {.type=SiegeEngineer, .name="Siege Engineer", .desc=siege, .level=2, .siegeHoldoutTime=1, .unitMoraleUnderSiege=5, .enemySiegeHoldoutTime=-1},
        {.type=SiegeEngineer, .name="Siege Engineer", .desc=siege, .level=3, .siegeHoldoutTime=2, .unitMoraleUnderSiege=5, .enemySiegeHoldoutTime=-2},
        {.type=SiegeEngineer, .name="Siege Engineer", .desc=siege, .level=4, .catapultsAmmunition=1.25f, .catapultsRange=1.10f, .siegeHoldoutTime=2, .unitMoraleUnderSiege=10, .enemySiegeHoldoutTime=-2},
        {.type=SiegeEngineer, .name="Siege Engineer", .desc=siege, .level=5, .catapultsAmmunition=1.50f, .catapultsRange=1.20f, .siegeHoldoutTime=3, .unitMoraleUnderSiege=10, .enemySiegeHoldoutTime=-3},
    };
    return database;
}
// return the followers trait of a character
inline const FollowersTraits* FindFollowerTrait(FollowersTraitsType type, int level) {
    for (const auto& trait : GetFollowersTraits()) {
        if (trait.type == type && trait.level == level) return &trait;
    }
    return nullptr;
}

// level of each followers for a character
constexpr int kFollowerTypeCount = SiegeEngineer + 1;
struct CharacterFollowers {
    std::array<int, kFollowerTypeCount> levels{};
};
#endif