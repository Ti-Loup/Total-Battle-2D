#define SDL_MAIN_USE_CALLBACKS

//La librairie
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <iostream>
#include <vector>
#include <numeric>
#include <string>
#include <algorithm>
#include <cmath>
#include <limits>
#include <unordered_set>
#include <cctype>
//les classes
#include "State.h"
#include "Entity.h"
#include "TileMap.h"
#include "Camera.h"
#include "Date.h"
#include "Province.h"
#include "Settlements.h"
#include "Player.h"
#include "AiBehaviour.h"
#include "AiContruction.h"
#include "WorldEvents.h"
#include "Decrees.h"
#include "WinConditions.h"
#include "FactionsAttributes.h"
#include "NameGenerator.h"
#include "Characters.h"

/*
 * --------------------------------------------
 * 0.3.9 (Jan)
 * //Family Tree Part 2 + buttons under minimap
 * ToDo | Level increasing per turn
 * ToDo | Assassination mechanic
 * ToDo | Intrigue to increase loyalty ex:(Torture or Bribe with words, purification)
 * TODO | Level can be gain (over time + fighting battle)
 * ToDo | Offices bonuses can be given to one character per office
 * ToDo | during a ai faction turn it can propose a treaty with the player or ai.
 * ToDo | Buttons under minimap ,Event Messages, Armies tab, Provinces tab and Factions tab + textures.
 * ToDo | Information when character, baby, born/desease,
 * ToDo | Information when trade agreement done
 * ToDO | Information when at war or treaties made
 *
 * Bugs :
 * ToDo | Force the ai to not construct everything at once. (Max 2 to 4 constructions at the same time). Give Ai a bonus in start income.
 *
 * --------------------------------------------
 *
 * 0.4.0 (Feb)
 * Kingdom -> different houses from 1 kingdom. Logo next to castle name
 * ~ Battle Conquests of settlements and battle army ~
 * Creation of lods and armies, Unit cards in the campaign
 * Different Movement Army stance
 * --------------------------------------------
 * 0.4.5
 * Ai uses everything implemented
 * Technology Tree
 *
 *
 * --------------------------------------------
 * 0.5.0
 * REAL TIME BATTLES FOCUS + NAVAL BATTLES
 *----------------------------------------------
 *
 *TO GET A PLAYABLE CAMPAIGN :
 *Population System
 *Roads
 *Technology
 * 1 Special mechanic per factio
 * Introduction narrator
 * camera movement at the start (cinematic vibe, black rect under and top)
 *
 *
 *----------------------------------------------
 *Character +Movement Maximum per turn
 *
 *       FINISHED:                    FINISHED:                     FINISHED:                        FINISHED:                   FINISHED:
 *TileMap
 *Camera (missing mouse touch edge)
 * Buildings of a region + UI of that region
 * Money System
 * Turn base system
 * food storage System
 * public order works with food storage system
 * Money UI mouse hovered -> to describe the different money income and upkeep
 * Fix a bug when a building is pending you can buy an other one + if a pending building is clicked on->its refounded and removed when pending
* fix Textures errors
* ReadMe -> Github
* Hovered Population
* (population is affected by food storage system)
* If time add place holders for commerce and industrial buildings for 0.3
* Having population texture positive and negative
* Having money and food texture positive and negative
* 0.2.0
* POPULATION SYSTEM
* Update Province and building info in UI +/-
 *---------------------------------------------
 * 0.2.5
 * WORLD EVENTS (plague, exceed food production, thunder) + SEASONS + DATE (12 turns a year) 3 turn per season
 * 1. different seasons changes public order, death rate + Food produced
 * - works with seasons multiplier
 * Food : YES
 * Public Order : YES
 * BirthRate : YES
 * DeathRate : YES
 * 2. make a Mini Map in the corner right + a rect inside to show camera current view.
 * Add Church candle building + craft
 * 3. create randoms events that pop on (plague, exceed food production, thunder)
 * Add Ports buildings If a main settlement or village is close to the sea it has a port. For villages/Fishing port, and Main settlements military port.
 *
 * 3.5 make the Worldevents works with buildings and world Population
 * fishing ports gives food / produce fish -> stocked
 * Done -> pannel buttons popup ui element for each .exemple -> Add some win Achievements (UPDATE THEM HERE IF TIME OTHER 0.3.0)
 * Done -> Make the Income based on Farm,Commerce,Industry,Religion and not just all income instantly.
 * Done -> Different Food Production (Food From Farm, Food From Ports)
 * Done ->Make the Goods manager (To stop production, make a max amount an item can produce)
 * Done -> Can now destroy constructed buildings.
 * Done -> Rework the food system for the food stocks to be in the different castles instead of a general value.
 * Done -> Being able to destroy a constructed building.
 * Done -> Fix positionning
 * Done -> if a building is damaged, it produce nothing and would need to wait for it to gradualy repair itself (4 to 6 turns) or / Instant repair (Cost 50% of the building price)
 * Done -> Add Missing Textures
 * Done -> Update Season to work with money
 *
 * World Events Working (3 / 12) - Storm, Earthquake, drought
 *
 * Fixed | issue with vikings religious buildings crashing the game
 * Fixed | camera never stop when touch edge
 * Fixed | Viking Unzoom Texture added
 * Fixed | the population need to start with a baseamount, not 0
 * Fixed | building maintenants shown but didnt actually work
 * Fixed | Food storage was stuck at 0
 * Fixed | When building Tier Max, should stop showing the upgradable popup
 * Fixed | Both branches assign 120. So regardless of unlocked/built/locked status, every non-hovered tile renders at the same dim alpha.
 * Fixed | settlementTier only tells the maximum tier the settlement allows you to build
 * Fixed | Income Tooltip Wrong TTF Size compare to others Tooltips
 * Fixed | WareHouse and Granary Tier 3 was still grey while in tier 3 .

* -------------------------------------------
 * 0.3.0
 *
 * RESOURCE SETTLEMENTS/BUILDINGS + TRADE/MILITARY PORTS + industrial/clergy buildings production
 *
 * Done -> Code the remaining World Events Curently(10/12)
 * Done - Work on Degree, Win achievments, and more.
 *
 * Done -> THE RESSOURCES ARE STORED IN (warehouse or castle).
 * Done -> Mines produced their own orb
 * Done -> fishing ports gives food and produce fish
 * Done -> If you have the raw material you can then construct industrial buildings from this material.(gold mine -> jewlery) Forged Steel Production, FISH, medicine plants, Candle
 * Done -> Industrial buildings can only be buy if you have the raw material
 * Done -> Settlement next to the name shows a texture of mine to show its a mine + fish for a fish port and boat for military
 * Done -> Goods Manager
 * Done -> World Events Icons next to settlements name
 *
 * Fixes:
 * Fixed | The repair button wasnt disappearing for ports after repairing.
 * Fixed | Fix the Goods manager displaying the goods outside of the ui
 * Fixed | Plague not spreading to next province when the current province is all infected
 * Fixed | Earthquake event doesnt show the damage Buildings Effects.
 * --------------------------------------------
 *
 * 0.3.25
 * Ai Focus
 * Done | faction ai has base income and next turn one based on their settlements
 * Done | faction ai has Food system like The player
 * Done | Goods system. Must be able to collect their goods
 * Done | Make them build buildings and upgrade them strategicly. based on whats missing and what they need.
 * Done -> Tooltip repair Cost and description + Destroy tooltip
 * Player vs AI
 * Income Yes | Yes
 * Food Yes | Yes
 * Building YES | YES
 * Goods Yes | Yes
 * Population Yes | No
 *
 * --------------------------------------------
 * 0.3.5
 * DIPLOMACY & EXCHANGE
 * EXANGE MONEY OR RESSOURCES FOR FOOD. IN TRADE.
 * Province buffs.
 * Done | Treasury posibility to increase of reduce taxes. that increase the public order or reduce it
 * Done | UI remove when diplomacy button precess To show Different UI
 * Done | improve the Diplomacy Ui elements
 * Done | New Buttons textures
 * Done | Different treaties possible to do.
 * Done | Factions attitude to everyone. Possibility to trade goods make peace, war, alliances.
 * Done | Possibility to give money to improve relations
 * Done (raw Goods)| Trade raw goods only with others. but transformed goods with a distant buyer
 * Done| Can trade goods periodicly instead (Like troy)
 *
 * Bugs:
 * Fixed | The UI overlaps
 * Fixed | taxe rate ui of the settlements modifies with the current tax rate
 * Fixed | The import export arrow wrongly showing
 * --------------------------------------------
 * 0.3.6 Refactor , ai can make trade offers (1 month, November)
 * Done | Refactor
 *
 * Done | If not enough resources to maintain a barter trade, the trade agreement is stopped and it reduce Attitude towards the parter by around 50 points. Also reduce your reliability(from 100 to 66, to 33 to 0)
 * Done | Add Current proposal if deal gets accepted. which work with attitude with faction + base value from those demands amount
 * Done | Per faction Ui Textures scalable. (With 9slice technic)
 * Done | make some goods more desirable for some oher faction
 * Done | Add Visual to character portrait.
 * Done | Able to stop a trade agreement with button but reduce Attitude towards the other faction. (~ -10 per turn remaining) or any agreements with a negative in attitude towards other faction.(reducing over time)
 * Done | Show the current faction turn instead of all being instant.
 *
 * Bugs:
 * Fixed | The import and export arrow isn't showing
 * Fixed | If you have a current Trade agreement you soudn't be able to get an other one with same faction
 * Fixed | Vassal Bonus attitude now shows correcly
 * Fixed | If you have a vassal after being in war with an other faction, he will join with you. (Also should show in war panel)
 * Fixed | If you have a military alliance with a faction and you declare war after, it should show in the war panel your allies. and their allies if they have one.
 * --------------------------------------------
 * 0.3.75 (December)
 * Add family tree + influence feature + assassination
 * Done | Task Bar Game Logo icon
 * Done | Family Hierarchy UI Base
 * Done | Name generator for diversity cultures name
 * Done | Fame and Influence
 * Done | Loyalty feature
 * Done | ages and death macanic per age more chance to die each turn after reaching 50. 51 =~ 1% of dying
 * Done | can find a wife , pregnency and birth. (Natural,adopted, bastard) baby
 * Done | designate the heir
 * Done | Characters has abilities that can be unlocked with level.
 * Done | Character Trait + Female Trait with the male married + Icons.

 * Bugs :
 * Fixed| The UI Was still showing during diplomacy or familyHierarchy button pressed.
 * Fixed | Should show the current king portrait in deplomacy
 * Utility :
 * Done | Fix turn per season instead of per month.so easier to build a family and
 */



//Fonction FPS
static Uint32 TimerCallback(void *userdata, SDL_TimerID timerID, Uint32 interval) {
    bool *updateFlag = static_cast<bool *>(userdata);
    *updateFlag = true;
    return interval;
}
//to render a circle
struct Circle { float circleX, circleY, radius; };

//rgb
Uint8 r = 0, g = 0, b = 0;
class GameApp final {
public:
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *spritesheet = nullptr;
    //Ajout du state Menu
    State StateActuel = State::Menu;
    float colorTime = 0.0f;
    //cursor
    SDL_Cursor *cursor = nullptr;

    //TEXT ET FONT
    // -> MENU <-
    TTF_Font *gameVersionFont = nullptr;
    TTF_Text *gameVersionText = nullptr;
    TTF_Font *gameInProgressFont = nullptr;
    TTF_Text * gameInProgressText = nullptr;
    TTF_Font *menuFont = nullptr;
    TTF_Text *menuText = nullptr;

    TTF_Font *StartFont = nullptr;
    TTF_Font *TutorialFont = nullptr;
    TTF_Font *OptionsFont = nullptr;
    TTF_Font *QuitFont = nullptr;
    TTF_Font *CreditsFont = nullptr;
    TTF_Text *textStart = nullptr;
    TTF_Text *textTutorial = nullptr;
    TTF_Text *textOptions = nullptr;
    TTF_Text *textQuit = nullptr;
    TTF_Text *textCredits = nullptr;

    //Bouton Menu
    SDL_FRect BoutonPlay = {760, 600, 400, 80};
    SDL_FRect BoutonTutorial = {785, 700, 350, 70};
    SDL_FRect BoutonOptions = {810, 790, 300, 60};
    SDL_FRect BoutonQuit = {835, 870, 250, 50};
    SDL_FRect BoutonCredits = {860, 940, 200, 40};

    // -> Choose Faction <-
    TTF_Font *factionSelectionTitleFont = nullptr;
    TTF_Text *factionSelectionTitleText = nullptr;
    TTF_Font *factionSelectionFactionBonusFont = nullptr;
    TTF_Text *factionSelectionFactionBonusText = nullptr;
    TTF_Font *factionSelectionGeneralKnightFont = nullptr;
    TTF_Font *factionSelectionGeneralVikingFont = nullptr;
    TTF_Font *factionSelectionGeneralSamuraiFont = nullptr;
    TTF_Text *factionSelectionGeneralKnightText = nullptr;
    TTF_Text *factionSelectionLoreknightText = nullptr;
    TTF_Text *factionSelectionGeneralVikingText = nullptr;
    TTF_Text *factionSelectionLoreVikingText = nullptr;
    TTF_Text *factionSelectionGeneralSamuraiText = nullptr;
    TTF_Text *factionSelectionLoreSamuraiText = nullptr;
    TTF_Text *factionSelectionStartCampaignText = nullptr;

    SDL_FRect BoutonKnight = {400, 150, 100,100};
    SDL_FRect BoutonViking = {900, 150, 100, 100};
    SDL_FRect BoutonSamurai = {1400, 150, 100, 100};
    SDL_FRect BoutonStartCampaign = {850, 1000, 250, 40};
    //Texture of the Buttons
    SDL_Texture *chooseFactionKnightIcon = nullptr;
    SDL_Texture *chooseFactionVikingIcon = nullptr;
    SDL_Texture *chooseFactionSamuraiIcon = nullptr;
    int selectedFaction = 0;

    // -> OPTION <-
    struct VolumeSlider {
        float x, y, width, height;  // volume bar
        float value;
        bool bCursorIsSliding = false;
    };
    //slider for the music
    VolumeSlider volumeMusicSlider = {650,500,600,20,0.5f};

    TTF_Font *optionsTitleFont = nullptr;
    TTF_Font *optionsMusicFont = nullptr;
    TTF_Text *optionsTitleText = nullptr;
    TTF_Text *optionsMusicText = nullptr;

    // -> GAME <-
    //kingdomNames
    TTF_Font *gameKingdomNameFont = nullptr;
    TTF_Text *gameKingdomKnightNameText = nullptr;
    TTF_Text *gameKingdomVikingNameText = nullptr;
    TTF_Text *gameKingdomSamuraiNameText = nullptr;
    TTF_Font *gameGeneralFont = nullptr;
    TTF_Font *gameCurrentMoneyUiFont = nullptr;
    TTF_Text *gameCurrentMoneyUiText = nullptr;
    TTF_Text *gameAnticipatedMoneyUiText = nullptr;
    TTF_Font *gameCurrentFoodUiFont = nullptr;
    TTF_Text *gameCurrentFoodUiText = nullptr;
    TTF_Font *gameMoneyIndicatorUiFont = nullptr;
    TTF_Text *gameMoneyIndicatorUiText = nullptr;
    TTF_Font *gameFoodIndicatorUiFont = nullptr;
    TTF_Text *gameFoodIndicatorUiText = nullptr;
    TTF_Font *gamePopulationIndicatorUiFont = nullptr;
    TTF_Text *gamePopulationIndicatorUiText = nullptr;
    TTF_Font *gameCurrentPopulationUiFont = nullptr;
    TTF_Text *gameCurrentPopulationUiText = nullptr;
    TTF_Text *gameTurnUiText = nullptr;
    TTF_Font *gameBuildingCostUIFont = nullptr;
    TTF_Text *gameBuildingCostUIText = nullptr;
    TTF_Font *gameBuildingConstructionTimeFont = nullptr;
    TTF_Text *gameBuildingConstructionTimeText = nullptr;
    TTF_Font *gameBuildingCategoriesNameFont = nullptr;
    TTF_Text *gameBuildingCategoriesNameText = nullptr;
    TTF_Font *gameSeasonUiTitleFont = nullptr;
    TTF_Font *gameSeasonUiSmallFont = nullptr;
    TTF_Text *gameSeasonUiTitleText = nullptr;
    TTF_Text *gameSeasonUiSmallText = nullptr;
    TTF_Font *gameGoodsStorageUiTitleFont = nullptr;
    TTF_Font *gameGoodsStorageUiDescFont = nullptr;
    TTF_Text *gameGoodsStorageUiTitleText = nullptr;
    TTF_Text *gameGoodsStorageUiDescText = nullptr;
    TTF_Font *gameGoodsStorageManagerTitleFont = nullptr;
    TTF_Font *gameGoodsStorageManagerDescFont = nullptr;
    TTF_Text *gameGoodsStorageManagerTitleText = nullptr;
    TTF_Text *gameGoodsStorageManagerDescText = nullptr;
    //decree text
    TTF_Font *gameDecreeTitleFont = nullptr;
    TTF_Font *gameDecreeSousTitleFont = nullptr;
    TTF_Font *gameDecreeDescFont = nullptr;
    TTF_Text *gameDecreeTitleText = nullptr;
    TTF_Text *gameDecreeSousTitleText = nullptr;
    TTF_Text *gameDecreeDescText = nullptr;
    //Objective / Win conditions text
    TTF_Font *gameObjectivesTitleFont = nullptr;
    TTF_Font *gameObjectivesSousTitleFont = nullptr;
    TTF_Font *gameObjectivesDescFont = nullptr;
    TTF_Text *gameObjectivesTitleText = nullptr;
    TTF_Text *gameObjectivesSousTitleText = nullptr;
    TTF_Text *gameObjectivesDescText = nullptr;
    //Treasury text
    TTF_Font *gameTreasuryInfoTitleFont = nullptr;
    TTF_Font *gameTreasuryInfoSousTitleFont = nullptr;
    TTF_Font *gameTreasuryInfoDescFont = nullptr;
    TTF_Text *gameTreasuryInfoTitleText = nullptr;
    TTF_Text *gameTreasuryInfoSousTitleText = nullptr;
    TTF_Text *gameTreasuryInfoDescText = nullptr;
    //Treasury Icon + Buttons
    SDL_Texture *gameTreasuryChestIconTexture = nullptr;
    //Diplomacy Text Font
    TTF_Font *gameDiplomacyTitleFont = nullptr;
    TTF_Font *gameDiplomacySousTitleFont = nullptr;
    TTF_Font *gameDiplomacyDescFont = nullptr;
    TTF_Text *gameDiplomacyTitleText = nullptr;
    TTF_Text *gameDiplomacySousTitleText = nullptr;
    TTF_Text *gameDiplomacyDescText = nullptr;
    //Family Hierarchy Font
    TTF_Font *gameFamilyHierarchyTitleFont = nullptr;
    TTF_Font *gameFamilyHierarchySousTitleFont = nullptr;
    TTF_Font *gameFamilyHierarchyDescFont = nullptr;
    TTF_Text *gameFamilyHierarchyTitleText = nullptr;
    TTF_Text *gameFamilyHierarchySousTitleText = nullptr;
    TTF_Text *gameFamilyHierarchyDescText = nullptr;

    //Buttons UI
    bool bButtonUIBuildingIsPressed = true;
    bool bButtonUIGarrisonIsPressed = false;
    float firstButton = 800.f;
    SDL_FRect provinceButtonUIBuilding = {firstButton,1030.f,40.f,40.f};
    SDL_FRect provinceButtonUIGarrison = {firstButton + 50.f,1030.f,40.f,40.f};
    SDL_Texture *provinceTextureUIBuilding = nullptr;
    SDL_Texture *provinceTextureUIGarrison = nullptr;
    //Circle next turn button
    Circle NextTurnButton = {1775.f, 1000.f, 45};
    //Circle for Decrees
    Circle DecreesPannel = {1655.f, 18.f, 15};
    SDL_Texture *decreesPannelTexture = nullptr;
    //Circle for win condition
    Circle WinConditionPannel = {1695.f , 18.f, 15};
    SDL_Texture *winConditionPannelTexture = nullptr;
    //Circle for Tresure and increase taxation
    Circle TreasuryPannel = {1735.f, 18.f, 15};
    SDL_Texture *treasuryPannelTexture = nullptr;
    //Circle for technologies
    Circle TechnologyPannel = {1775.f, 18.f, 15};
    SDL_Texture *technologyPannelTexture = nullptr;
    //Circle diplomacy
    Circle DiplomacyPannel = {1815.f, 18.f, 15};
    SDL_Texture *diplomacyPannelTexture = nullptr;
    //Circle Family Hierarchy
    Circle FamilyHierarchyPannel = {1855.f, 18.f, 15};
    SDL_Texture *familyHierarchyPannelTexture = nullptr;
    //Circle camera reset
    Circle CameraResetPannel = {1895.f, 18.f, 15};
    SDL_Texture *cameraResetPannelTexture = nullptr;

    //Circles to return to game - - - - -
    Circle DecreesButtonReturnGame = {1000.f, 900.f, 25};
    Circle WinConditionButtonReturnGame = {960.f, 900.f, 25};
    Circle TreasuryButtonReturnGame = {1000.f, 990.f, 25};
    Circle DiplomacyButtonReturnGame = {993.f, 1042.f, 25};
    Circle FamilyHierarchyButtonReturnGame = {960.f, 945.f, 25};
    //Circle to return to game when in technology section
    Circle TechnologyButtonReturnGame = {900.f, 1000.f, 25};

    //Circle to bring World events info popup to false again
    Circle WorldEventsButtonReturnGame = {1000.f, 770.f, 20};
    SDL_Texture *gameReturnButtons = nullptr;
    //Diplomacy Button to start negiciations with specific faction
    Circle DiplomacyButtonStartGame = {927.f, 1042.f, 25};
    SDL_Texture *gameStartDiplomacyTexture = nullptr;
    bool bIsTradingWithSpecificFaction = false; // if true it changes ui to specific
    //Diplomatic Inside Negitiating with specific faction
    Circle DiplomacyCounterDealButton = {904.f, 1042.f, 25};
    SDL_Texture *gameCounterDealTexture = nullptr;
    Circle DiplomacyMakeDealButton = {961.f, 1042.f, 25};
    SDL_Texture *gameMakeDealTexture = nullptr;
    Circle DiplomacyQuitDealButton = {1018.f, 1042.f, 25};
    SDL_Texture *gameQuitDealTexture = nullptr;
    SDL_FRect DiplomacyAddOfferDemandButton = {0.f, 0.f, 300.f, 40.f};
    //Circle for goods Production manager
    Circle GoodsProductionMaganerButton = {1182.f, 20.f, 12};
    SDL_Texture *goodsProductionManagerButtonTexture = nullptr;
    bool bGoodsProductionManagerPopup = false;
    //Circle for goods Production manager Close
    Circle GoodsProductionManagerReturnGame = {1010.f, 950.f, 25};
    //diplomacy textures export import indicator.
    SDL_Texture *diplomacyGoodsExportArrowIndicatorTexture = nullptr;
    SDL_Texture *diplomacyGoodsImportArrowIndicatorTexture = nullptr;

    //Goods Production Manager Scroll state for the Raw / Modified sections
    float goodsManagerRawScrollOffset = 0.f;
    float goodsManagerModifiedScrollOffset = 0.f;
    SDL_FRect goodsManagerRawViewportRect      = {500.f, 245.f, 1000.f, 300.f};
    SDL_FRect goodsManagerModifiedViewportRect = {500.f, 595.f, 1000.f, 300.f};
    //Left click drag scrolling Goods Production Manager scrollbars
    bool bIsDraggingGoodsManagerScroll = false;
    int draggingGoodsManagerViewport = -1;   //0Raw 1Modified Goods
    float lastGoodsManagerDragY = 0.f;
    SDL_FRect goodsManagerRawScrollbarTrackRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect goodsManagerModifiedScrollbarTrackRect = {0.f, 0.f, 0.f, 0.f};
    float goodsManagerRawMaxScroll = 0.f;
    float goodsManagerModifiedMaxScroll = 0.f;
    float goodsManagerRawThumbHeight = 0.f;
    float goodsManagerModifiedThumbHeight = 0.f;

    //End Turn
    int currentTurn = 1;
    FactionZone currentFactionTurn = FactionZone::Knight;//start with player
    //Faction turns after End Turn
    bool bFactionTurnsRunning = false;
    bool bCurrentFactionTurnProcessed = false;
    std::vector<FactionZone> factionTurnQueue;
    int factionTurnQueueIndex = 0;
    bool  bFactionTurnSliding = false;//true while the banners slide left
    float factionTurnSlideT = 0.f; //slide progress
    float factionTurnEndHoldTimer = 0.f;// short pause on banners
    static constexpr float kFactionTurnSlideDuration = 0.75f; // visual only
    static constexpr float kFactionTurnEndHold = 1.0f; // visual only little hold while waiting for army movements
    //texture next turn button
    SDL_Texture  *gameNextTurnTexture = nullptr;

    //filled Segment of food -> each segment change the food stored per turn
    int filledSegs;
    //GoodsProduced each turn
    int goodsProducedThisTurn = 0;
    //Per-resourcetype
    //maps pick it up automatically
    std::unordered_map<ResourceType, int> goodsProducedThisTurnByType;
    std::unordered_map<ResourceType, int> goodsStoredByType;
    //Goods actually sitting in each region's own warehouses: [provinceID][ResourceType] -> amount
    std::unordered_map<int, std::unordered_map<ResourceType, int>> goodsStoredByProvinceAndType;
    //Goods produced this turn per region: [provinceID][ResourceType] -> amount
    std::unordered_map<int, std::unordered_map<ResourceType, int>> goodsProducedThisTurnByProvinceAndType;
    //Storage capacity of each region (sum of resourcesStorage of its own buildings)
    std::unordered_map<int, int> goodsStorageCapacityByProvince;
    //Goods Production Manager -> toggle to produce or not / Defautl -> True
    std::unordered_map<ResourceType, int> goodsMaxProductionByType;
    std::unordered_map<ResourceType, bool> goodsProductionEnabledByType;
    //Food actually sitting in each region's own food storage ()granaries) [provinceID] -> amount
    std::unordered_map<int, int> foodStoredByProvince;
    // capacity of each region food storage
    std::unordered_map<int, int> foodStorageCapacityByProvince;

    //Click rects rebuilt every frame the Goods Manager popup is open
    std::vector<std::pair<SDL_FRect, ResourceType>> goodsManagerMinusRects; // <-
    std::vector<std::pair<SDL_FRect, ResourceType>> goodsManagerPlusRects; // ->
    std::vector<std::pair<SDL_FRect, ResourceType>> goodsManagerToggleRects;
    //Texture coin + Turn time
    SDL_Texture *gameCoinMoneyTexture = nullptr;
    SDL_Texture *gameTurnAmountTexture = nullptr;

    //Texture Toggle Tax Settlement
    SDL_Texture *gameToggleTaxSettlementFalse = nullptr;
    SDL_Texture *gameToggleTaxSettlementTrue = nullptr;

    //Texture Public order (Green if happy, red if not, gray if 0)
    SDL_Texture *gamePublicOrderPositifTexture = nullptr;
    SDL_Texture *gamePublicOrderNegatifTexture = nullptr;
    SDL_Texture *gamePublicOrderNeutralTexture = nullptr;
    //texture population growth
    SDL_Texture *gamePopulationGrowth = nullptr;

    //inizialise the rect for the publicOrder so i can use it when i put my mouse on it it shows the public order next turn
    SDL_FRect publicOrderIcon = {0.f, 0.f, 0.f, 0.f};
    bool bMouseOnPublicOrderIcon = false;
    int hoveredPublicOrderSettlementIndex = -1;//when on top of Public order
    float publicOrderTooltipX = 0.f;
    float publicOrderTooltipY = 0.f;
    //Buildings Texture
    //hammer
    SDL_Texture *hammerUIBuildingUpgradeTexture = nullptr;

    //Win conditions textures
    SDL_Texture *gameWinConditionConquestShortIconTexture = nullptr;
    SDL_Texture *gameWinConditionConquestLongIconTexture = nullptr;
    SDL_Texture *gameWinConditionConstructionShortIconTexture = nullptr;
    SDL_Texture *gameWinConditionConstructionLongIconTexture = nullptr;
    SDL_Texture *gameWinConditionTradeShortIconTexture = nullptr;
    SDL_Texture *gameWinConditionTradeLongIconTexture = nullptr;
    SDL_Texture *gameWinConditionUltimateIconTexture = nullptr;

    //Under Minimap buttons textures (Event Messages, Armies, Provinces, Factions)
    SDL_Texture *gameEventMessagesButtonIconTexture = nullptr;
    SDL_Texture *gameArmiesButtonIconTexture = nullptr;
    SDL_Texture *gameProvincesButtonIconTexture = nullptr;
    SDL_Texture *gameFactionsButtonIconTexture = nullptr;


    //mains settlements buildings textures
    //                 ~ KNIGHT ~
    //capital
    SDL_Texture *capitalBuildingUpgrade1Knight = nullptr;
    SDL_Texture *capitalBuildingUpgrade2Knight = nullptr;
    SDL_Texture *capitalBuildingUpgrade3Knight = nullptr;
    SDL_Texture *capitalBuildingUpgrade4Knight = nullptr;
    SDL_Texture *capitalBuildingUpgrade5Knight = nullptr;
    //castle
    SDL_Texture *castleBuildingUpgrade1Knight = nullptr;
    SDL_Texture *castleBuildingUpgrade2Knight = nullptr;
    SDL_Texture *castleBuildingUpgrade3Knight = nullptr;
    SDL_Texture *castleBuildingUpgrade4Knight = nullptr;
    SDL_Texture *castleBuildingUpgrade5Knight = nullptr;
    //Village
    SDL_Texture *villageBuildingUpgrade1Knight = nullptr;
    SDL_Texture *villageBuildingUpgrade2Knight = nullptr;
    SDL_Texture *villageBuildingUpgrade3Knight = nullptr;
    //Unavailable Slot
    SDL_Texture *gameNotAvailableSlotKnight = nullptr;
    //Available Slot
    SDL_Texture *gameAvailableSlotKnight = nullptr;
    //buildings types grouping
    SDL_Texture *gameBuildingTypesGroupingMilitaryKnight = nullptr;
    SDL_Texture *gameBuildingTypesGroupingAdvMilitaryKnight = nullptr;
    SDL_Texture *gameBuildingTypesGroupingDefenceKnight = nullptr;
    SDL_Texture *gameBuildingTypesGroupingEconomyKnight = nullptr;
    SDL_Texture *gameBuildingTypesGroupingIndustryKnight = nullptr;
    SDL_Texture *gameBuildingTypesGroupingReligionKnight = nullptr;
    //                 ~ VIKING ~
    //capital
    SDL_Texture *capitalBuildingUpgrade1Viking = nullptr;
    SDL_Texture *capitalBuildingUpgrade2Viking = nullptr;
    SDL_Texture *capitalBuildingUpgrade3Viking = nullptr;
    SDL_Texture *capitalBuildingUpgrade4Viking = nullptr;
    SDL_Texture *capitalBuildingUpgrade5Viking = nullptr;
    //Castle
    SDL_Texture *castleBuildingUpgrade1Viking = nullptr;
    SDL_Texture *castleBuildingUpgrade2Viking = nullptr;
    SDL_Texture *castleBuildingUpgrade3Viking = nullptr;
    SDL_Texture *castleBuildingUpgrade4Viking = nullptr;
    SDL_Texture *castleBuildingUpgrade5Viking = nullptr;
    //Village
    SDL_Texture *villageBuildingUpgrade1Viking = nullptr;
    SDL_Texture *villageBuildingUpgrade2Viking = nullptr;
    SDL_Texture *villageBuildingUpgrade3Viking = nullptr;
    //Unavailable Slot
    SDL_Texture *gameNotAvailableSlotViking = nullptr;
    //Available Slot
    SDL_Texture *gameAvailableSlotViking = nullptr;
    //buildings types grouping
    SDL_Texture *gameBuildingTypesGroupingMilitaryViking = nullptr;
    SDL_Texture *gameBuildingTypesGroupingAdvMilitaryViking = nullptr;
    SDL_Texture *gameBuildingTypesGroupingDefenceViking = nullptr;
    SDL_Texture *gameBuildingTypesGroupingEconomyViking = nullptr;
    SDL_Texture *gameBuildingTypesGroupingIndustryViking = nullptr;
    SDL_Texture *gameBuildingTypesGroupingReligionViking = nullptr;
    //                 ~ SAMURAI ~
    //capital
    SDL_Texture *capitalBuildingUpgrade1Samurai = nullptr;
    SDL_Texture *capitalBuildingUpgrade2Samurai = nullptr;
    SDL_Texture *capitalBuildingUpgrade3Samurai = nullptr;
    SDL_Texture *capitalBuildingUpgrade4Samurai = nullptr;
    SDL_Texture *capitalBuildingUpgrade5Samurai = nullptr;
    //castle
    SDL_Texture *castleBuildingUpgrade1Samurai = nullptr;
    SDL_Texture *castleBuildingUpgrade2Samurai = nullptr;
    SDL_Texture *castleBuildingUpgrade3Samurai = nullptr;
    SDL_Texture *castleBuildingUpgrade4Samurai = nullptr;
    SDL_Texture *castleBuildingUpgrade5Samurai = nullptr;
    //village
    SDL_Texture *villageBuildingUpgrade1Samurai = nullptr;
    SDL_Texture *villageBuildingUpgrade2Samurai = nullptr;
    SDL_Texture *villageBuildingUpgrade3Samurai = nullptr;
    //Unavailable Slot
    SDL_Texture *gameNotAvailableSlotSamurai = nullptr;
    //Available Slot
    SDL_Texture *gameAvailableSlotSamurai = nullptr;
    //buildings types grouping
    SDL_Texture *gameBuildingTypesGroupingMilitarySamurai = nullptr;
    SDL_Texture *gameBuildingTypesGroupingAdvMilitarySamurai = nullptr;
    SDL_Texture *gameBuildingTypesGroupingDefenceSamurai= nullptr;
    SDL_Texture *gameBuildingTypesGroupingEconomySamurai = nullptr;
    SDL_Texture *gameBuildingTypesGroupingIndustrySamurai = nullptr;
    SDL_Texture *gameBuildingTypesGroupingReligionSamurai = nullptr;
    //food icon Texture
    SDL_Texture *gameFoodIconUi = nullptr;
    //Growth textures
    SDL_Texture *gamePeasantryIconUi = nullptr;
    SDL_Texture *gameNobilityIconUi = nullptr;
    SDL_Texture *gameClergyIconUi = nullptr;
    //Positive and negative UI Icon to put on top of diffrent Icons
    SDL_Texture *gamePositiveUiIcon = nullptr;
    SDL_Texture *gameNegativeUiIcon = nullptr;
    //Texture Storages
    SDL_Texture *gameFoodStorageUiIcon = nullptr;
    SDL_Texture *gameGoodsStorageUiIcon = nullptr;
    //Textures for the 4 seasons Icons
    SDL_Texture *gameSeasonWinterIconUiTexture = nullptr;
    SDL_Texture *gameSeasonSpringIconUiTexture = nullptr;
    SDL_Texture *gameSeasonSummerIconUiTexture = nullptr;
    SDL_Texture *gameSeasonAutumnIconUiTexture = nullptr;

    //Textures for Destroyed and Repaired buttons Buildings
    SDL_Texture *gameDestroyBuildingButtonIconUi = nullptr;
    SDL_Texture *gameRepairBuildingButtonIconUi = nullptr;
    //UI TextFont
    TTF_Font *gameStatUITitleFont = nullptr;

    TTF_Font *gameStatUIFont = nullptr;
    TTF_Text *gameStatUITitleText = nullptr;
    TTF_Text *gameStatUIText = nullptr;
    TTF_Font *gameBuildingDescriptionFont = nullptr;
    TTF_Text *gameBuildingDescriptionText = nullptr;
    TTF_Font *gameWorldEventsTitleFont = nullptr;
    TTF_Font *gameWorldEventsDescFont = nullptr;
    TTF_Text *gameWorldEventsTitleText = nullptr;
    TTF_Text *gameWorldEventsDescText = nullptr;

    //texture provinces when Unzoom
    SDL_Texture *provinceKnightBannerTexture = nullptr;
    SDL_Texture *provinceVikingBannerTexture = nullptr;
    SDL_Texture *provinceSamuraiBannerTexture = nullptr;
    //Texture Faction campaign Flag
    SDL_Texture *settlementKnightBannerTexture = nullptr;
    SDL_Texture *settlementVikingBannerTexture = nullptr;
    SDL_Texture *settlementSamuraiBannerTexture = nullptr;

    SDL_Texture *gameMilitaryPortIconTexture = nullptr;
    // ~ TEXTURES RESOURCES ~
    //raw
    SDL_Texture *gameResourceFishIconTexture = nullptr;
    SDL_Texture *gameResourceIronIconTexture = nullptr;
    SDL_Texture *gameResourceGoldIconTexture = nullptr;
    SDL_Texture *gameResourceSilverIconTexture = nullptr;
    SDL_Texture *gameResourceCopperIconTexture = nullptr;
    SDL_Texture *gameResourceTinIconTexture = nullptr;
    SDL_Texture *gameResourceLumberIconTexture = nullptr;
    SDL_Texture *gameResourceWoolIconTexture = nullptr;
    //religion raw resources
    SDL_Texture *gameResourceCandleIconTexture = nullptr;
    SDL_Texture *gameResourceBeerIconTexture = nullptr;
    SDL_Texture *gameResourceGreenTeaIconTexture = nullptr;
    //Transformed
    SDL_Texture *gameResourceFishOilIconTexture = nullptr;
    SDL_Texture *gameResourceHardWoodIconTexture = nullptr;
    SDL_Texture *gameResourceTextileIconTexture = nullptr;
    SDL_Texture *gameResourceToolsIconTexture = nullptr;
    SDL_Texture *gameResourceCopperJewleryIconTexture = nullptr;
    SDL_Texture *gameResourcePewterIconTexture = nullptr;
    SDL_Texture *gameResourceSilverCoinsIconTexture = nullptr;
    SDL_Texture *gameResourceGoldJewleryIconTexture = nullptr;

    // Texture Goods Manager <- ->
    SDL_Texture *gameGoodsManagerMinusTexture = nullptr;
    SDL_Texture *gameGoodsManagerPlusTexture = nullptr;
    //TradeValue Texture
    SDL_Texture *gameGoodsTradeValueTexture = nullptr;

    //Texture of the tilemap for the minimap
    SDL_Texture *tileMapTexture = nullptr;
    //Actual on-screen rect the minimap texture is drawn into
    SDL_FRect miniMapDrawRect = {0.f, 0.f, 0.f, 0.f};
    //Scale factor minimap pixels
    float miniMapWorldScale = 1.f;
    float miniMapSquareSize = 240.f;
    //Fixed square the minimap always renders into (never changes size/shape)
    SDL_FRect miniMapBoxRect = {1675.f, 45.f, 240.f, 240.f};
    //Current minimap zoom
    float miniMapZoom = 1.f;
    float miniMapMinZoom = 1.f;
    float miniMapMaxZoom = 6.f;
    //Screen position that corresponds to world (0,0) on the minimap — needed to convert clicks back to world coords once the minimap is zoomed
    float miniMapOriginX = 0.f;
    float miniMapOriginY = 0.f;

    //Bool to access the Ui of each Topright buttons
    bool bDecreesInfoPopup = false;
    //Decree state tracking
    std::unordered_map<int, int> decreeDurationRemaining;
    std::unordered_map<int, int> decreeCooldownRemaining;
    std::vector<std::pair<SDL_FRect, int>> decreeEnactButtonRects;//rebuilt each frame the rect
    bool bWinConditionsInfoPopup = false;
    bool bTreasuryInfoPopup = false;
    std::vector<SDL_FRect>treasuryTaxRateRects;
    int treasuryTaxRateIndex = 2;//2 neutral, 0 dark red, 5 dark red
    int hoveredTaxRateIndex = -1;//For rgb higger when mouse on it
    SDL_Texture *gameTreasuryTaxRateIndicatorTexture = nullptr;
    //technology doesnt need it
    //diplomacy
    bool bDiplomacyInfoPopup = false;
    FactionZone selectedDiplomacyFaction = FactionZone::Viking;
    std::vector<std::pair<SDL_FRect, FactionZone>> diplomacyFactionRowRects;
    //family tree
    bool bFamilyHierarchyInfoPopup= false;
    //resetCamera doesnt need it

    //texture of all buildings for different factions
    std::unordered_map<BuildingType, SDL_Texture *> buildingTypeTextures;

    //texture of all WorldEvents pictures
    std::unordered_map<WorldEventsType, SDL_Texture *> worldEventsImageTextures;
    //Texture of all WorldEvents Icon
    std::unordered_map<WorldEventsType, SDL_Texture *> worldEventsIconTextures;


    //texture of all settlements (On the Campaign map)
    struct SettlementTextureMap {
        FactionZone faction;
        SettlementType settlementType;
        int tier;
        bool operator==(const SettlementTextureMap &texture) const {
            return faction == texture.faction && settlementType == texture.settlementType && tier == texture.tier;
        }
    };
    //securing
    struct SettlementTextureMapHash {
        size_t operator()(const SettlementTextureMap &m) const {
            return std::hash<int>()((int)m.faction * 100 + (int)m.settlementType * 10 + m.tier);
        }
    };
    std::unordered_map<SettlementTextureMap, SDL_Texture*, SettlementTextureMapHash> settlementTextureCampaign;

    //Textures of Decree Faction (different for each faction)
    SDL_Texture *gameDecree1KnightTexture = nullptr;
    SDL_Texture *gameDecree2KnightTexture = nullptr;
    SDL_Texture *gameDecree3KnightTexture = nullptr;
    SDL_Texture *gameDecree1VikingTexture = nullptr;
    SDL_Texture *gameDecree2VikingTexture = nullptr;
    SDL_Texture *gameDecree3VikingTexture = nullptr;
    SDL_Texture *gameDecree1SamuraiTexture = nullptr;
    SDL_Texture *gameDecree2SamuraiTexture = nullptr;
    SDL_Texture *gameDecree3SamuraiTexture = nullptr;

    //textures Character portraits
    SDL_Texture *knightBabyCharacterPortraitTexture = nullptr;
    //young (ages 6 - 18)
    SDL_Texture *knightYoungMaleCharacterPortraitTexture = nullptr;
    SDL_Texture *knightYoungFemaleCharacterPortraitTexture = nullptr;
    //Viking
    SDL_Texture *vikingBabyCharacterPortraitTexture = nullptr;
    SDL_Texture *vikingYoungMaleCharacterPortraitTexture = nullptr;
    SDL_Texture *vikingYoungFemaleCharacterPortraitTexture = nullptr;
    //Samurai
    SDL_Texture *samuraiBabyCharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiYoungMaleCharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiYoungFemaleCharacterPortraitTexture = nullptr;

    //Character variants
//knight
    SDL_Texture *knightMaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleLeaderVariant1CharacterPortraitTexture = nullptr;//if variant 1 is king
    SDL_Texture *knightMaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleLeaderOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleVariant2CharacterPortraitTexture = nullptr;
	SDL_Texture *knightMaleLeaderVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleOldVariant2CharacterPortraitTexture = nullptr;
	SDL_Texture *knightMaleLeaderOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleVariant3CharacterPortraitTexture = nullptr;
	SDL_Texture *knightMaleLeaderVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *knightMaleOldVariant3CharacterPortraitTexture = nullptr;
	SDL_Texture *knightMaleLeaderOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *knightFemaleOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *noKnightWifeTexture = nullptr;
//Viking
    SDL_Texture *vikingMaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderVariant1CharacterPortraitTexture = nullptr;//if variant 1 is king
    SDL_Texture *vikingMaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingMaleLeaderOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *vikingFemaleOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *noVikingWifeTexture = nullptr;

//Samurai
    SDL_Texture *samuraiMaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderVariant1CharacterPortraitTexture = nullptr;//if variant 1 is king
    SDL_Texture *samuraiMaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiMaleLeaderOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleOldVariant1CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleOldVariant2CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *samuraiFemaleOldVariant3CharacterPortraitTexture = nullptr;
    SDL_Texture *noSamuraiWifeTexture = nullptr;


    //mouse icons
    SDL_Texture *hierarchyAssassinationMouseIcon = nullptr;


    //Special Characters (Kings, queens, jarl... )
    SDL_Texture *kingKnightStartYoungPortraitTexture = nullptr;
    SDL_Texture *kingKnightStartOldPortraitTexture = nullptr;
    SDL_Texture *jarlVikingStartYoungPortraitTexture = nullptr;
    SDL_Texture *jarlVikingStartOldPortraitTexture = nullptr;
    SDL_Texture *daimyoSamuraiStartYoungPortraitTexture = nullptr;
    SDL_Texture *daimyoSamuraiStartOldPortraitTexture = nullptr;

    //Hierarchy icons
    SDL_Texture *hierarchyAssassinationIcon = nullptr;
    SDL_Texture *hierarchyHeirButtonIcon = nullptr;
    SDL_Texture *hierarchyHeirIcon = nullptr;
    SDL_Texture *hierarchyFeastIcon = nullptr;
    SDL_Texture *hierarchyInfluenceIcon = nullptr;
    SDL_Texture *hierarchyReduceInfluenceIcon = nullptr;
    SDL_Texture *hierarchyFindWifeIcon = nullptr;
    SDL_Texture *hierarchyBreakUpWifeIcon = nullptr;
    SDL_Texture *hierarchyLoyaltyIcon = nullptr;
    SDL_Texture *hierarchySecureLoyaltyIcon = nullptr;
    SDL_Texture *hierarchyBabyTypeInformationIcon = nullptr;
    SDL_Texture *hierarchyAdoptCharacterIcon = nullptr;
    //Estate, can be given to some characters (a castle and its land)and they become governor of this region(player still upgrade buildings)
    SDL_Texture *hierarchyEstateIcon = nullptr;
    //character level + governance + zeal
    SDL_Texture *gameCharacterCommandIcon = nullptr;
    SDL_Texture *gameCharacterGovernanceIcon = nullptr;
    SDL_Texture *gameCharacterZealIcon = nullptr;
    SDL_Texture *gameCharacterFactionLevelIcon = nullptr;
    //Offices textures
    SDL_Texture *hierarchyOfficeChamberlainIcon = nullptr;
    SDL_Texture *hierarchyOfficeJusticarIcon = nullptr;
    SDL_Texture *hierarchyOfficeKingCaptainIcon = nullptr;//King's Captain
    SDL_Texture *gameFactionAllegianceIcon = nullptr;
    SDL_Texture *gameUsurperAllegianceIcon = nullptr;
    SDL_Texture *gameCorruptionIcon = nullptr;
    SDL_Texture *gameResearchRateIcon = nullptr;
    SDL_Texture *gameSiegeHoldoutBonusIcon = nullptr;
    SDL_Texture *hierarchyCharacterDetailsIcon = nullptr;


    //Male Traits textures
    SDL_Texture *hierarchyMaleTraitsExperiencePanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsHeroicPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsLegendaryPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsPersonalityPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsSinfulPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsWisePanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsIndustriousPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsNoblePanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsVirtuousPanel = nullptr;
    SDL_Texture *hierarchyMaleTraitsBrutishPanel = nullptr;


    //     Champion, Scribe, Bard, Forager, Pillager,
    //     Quartermaster, Priest, SiegeEngineer
    //Followers textures
    SDL_Texture *hierarchyFollowerChampionIcon = nullptr;
    SDL_Texture *hierarchyFollowerScribeIcon = nullptr;
    SDL_Texture *hierarchyFollowerBardIcon = nullptr;
    SDL_Texture *hierarchyFollowerForagerIcon = nullptr;
    SDL_Texture *hierarchyFollowerPillagerIcon = nullptr;
    SDL_Texture *hierarchyFollowerQuartermasterIcon = nullptr;
    SDL_Texture *hierarchyFollowerPriestIcon = nullptr;
    SDL_Texture *hierarchyFollowerSiegeEngineerIcon = nullptr;

    //Characters
    //different wifes bonuses icon
    SDL_Texture *wifeTraitMidWifeIconTexture = nullptr;//increase the chance to be pregnant(+20%) and if husband governor + 2 public order.
    SDL_Texture *wifeTraitStrictIconTexture = nullptr;//+1 Command, +1 zeal, +1 loyalty
    SDL_Texture *wifeTraitLoyalIconTexture = nullptr; //+2 Loyalty +2 faction Allegiance (local province)
    SDL_Texture *wifeTraitFaithfulIconTexture = nullptr;//+2 public order (when husband governor), +1 Zeal, -50% Chance of having illegitimate children.
    SDL_Texture *wifeTraitUnfaithfulIconTexture = nullptr;// -1 zeal -1 loyalty (husband) + +50% Chance of having illegitimate children.
    SDL_Texture *wifeTraitWiseIconTexture = nullptr; //-2 zeal, -1 loyalty, minor diplomatic bonus towatds other factions
    SDL_Texture *wifeTraitDemandingIconTexture = nullptr; // +2 zeal, -2 loyalty;
    SDL_Texture *wifeTraitWastefulIconTexture = nullptr;//-1 Governance, + 20% corruption (husband when governing)
    SDL_Texture *wifeTraitNaturalBeautyIconTexture = nullptr;//+1 Zeal, +20% change to have children
    SDL_Texture *wifeTraitEducatedIconTexture = nullptr;//+1 Command +1 Governance + 20% ResearchRate (husband)
    SDL_Texture *wifeTraitWellConnectedIconTexture = nullptr;//+1 Governance , +10% income (all) when husband governor
    SDL_Texture *wifeTraitSensibleIconTexture = nullptr;//+1 Governance, +1 Zeal, +1 Loyalty
    SDL_Texture *wifeTraitRenownedIconTexture = nullptr;// +1 Command +1 Governance
    SDL_Texture *wifeTraitWealthyIconTexture = nullptr;//-10% Corruption (Husband governor), -1 loyalty, +10% Income (Commerce)(Husband governor)
    SDL_Texture *wifeTraitCharmingIconTexture = nullptr;// +1 Influence
    SDL_Texture *wifeTraitUglyIconTexture = nullptr;//-1 zeal, -20% having children , +20% having illegitimate children (husband)
    SDL_Texture *wifeTraitGossipIconTexture = nullptr;//+2 usurper allegiance(local region), -1 Loyalty
    SDL_Texture *wifeTraitArrogantIconTexture = nullptr;//+1 Command, -1 Governace, +1 Zeal
    SDL_Texture *wifeTraitNobleIconTexture = nullptr;//+1 Influence, -1 Loyalty
    SDL_Texture *wifeTraitAmbitiousIconTexture = nullptr;//+3 public order(governor), +2 to Usurper allegiance(local region), Minor diplomatic penalty towards all other factions
    SDL_Texture *wifeTraitOrganisedIconTexture = nullptr;//+5 supplies(husband when commanding), +1 Siege holdout time
    SDL_Texture *wifeTraitBrutalIconTexture = nullptr;//-3 public order, +1 Command, -1 loyalty

    //characters has abilities that can be deblock


    //Trade and diplomacy Icons
    SDL_Texture *tradeDiplomacyIconTexture = nullptr;//current trade parters
    SDL_Texture *vassalDiplomacyIconTexture = nullptr;
    SDL_Texture *defensiveAllianceDiplomacyIconTexture = nullptr;
    SDL_Texture *militaryAllianceDiplomacyIconTexture = nullptr;
    SDL_Texture *warDiplomacyIconTexture = nullptr;
    SDL_Texture *friendshipDiplomacyIconTexture = nullptr;
    SDL_Texture *militaryAccessDiplomacyIconTexture = nullptr;
    //Offer Gift
    SDL_Texture *smallGiftDiplomacyIconTexture = nullptr;
    SDL_Texture *mediumGiftDiplomacyIconTexture = nullptr;
    SDL_Texture *largeGiftDiplomacyIconTexture = nullptr;
    SDL_Texture *gameGiftSelectedCheckTexture = nullptr;
    //Demand gift
    SDL_Texture *gameDemandMinusArrowTexture = nullptr;
    SDL_Texture *gameDemandPlusArrowTexture = nullptr;

    //Texture Factions UI
    //Knight
    SDL_Texture *knightBuildingConstructionBackgroundUITexture = nullptr;
    SDL_Texture *knightGeneralUIAreaTexture = nullptr;
    SDL_Texture *knightIndicatorLeftPanelTexture = nullptr;
    SDL_Texture *knightEndTurnIndicatorTexture = nullptr;
    SDL_Texture *knightEndTurnCurrentFactionTurnIndicatorTexture = nullptr;
    //Viking
    SDL_Texture *vikingBuildingConstructionBackgroundUITexture = nullptr;
    SDL_Texture *vikingGeneralUIAreaTexture = nullptr;
    SDL_Texture *vikingIndicatorLeftPanelTexture = nullptr;
    SDL_Texture *vikingEndTurnIndicatorTexture = nullptr;
    SDL_Texture *vikingEndTurnCurrentFactionTurnIndicatorTexture = nullptr;

    //Samurai
    SDL_Texture *samuraiBuildingConstructionBackgroundUITexture = nullptr;
    SDL_Texture *samuraiGeneralUIAreaTexture = nullptr;
    SDL_Texture *samuraiIndicatorLeftPanelTexture = nullptr;
    SDL_Texture *samuraiEndTurnIndicatorTexture = nullptr;
    SDL_Texture *samuraiEndTurnCurrentFactionTurnIndicatorTexture = nullptr;



    //buttons Win condition +Missions
    //900.f, 185.f, 200, 40
    SDL_FRect WinConditionsButton = {800.f, 250.f, 200, 40};
    SDL_FRect WinMissionsButton = {1000.f, 250.f, 200, 40};
    bool bIsWinConditionsButton = true;//button active by default.
    bool bIsWinMissonsButton = false;
    // -> CREDITS <-
    TTF_Font *creditsTitleFont = nullptr;
    TTF_Text *creditsTitleText = nullptr;
    TTF_Font *creditsRoleTitleFont = nullptr;
    TTF_Text *creditsRoleTitleText = nullptr;
    TTF_Font *creditsRoleNameFont = nullptr;
    TTF_Text *creditsRoleNameText = nullptr;

    // -> OTHER <-
    TTF_Font *fpsFont = nullptr;
    TTF_Text *fpsText = nullptr;
    TTF_TextEngine *textEngine = nullptr;

    //Return Menu Button
    Circle BoutonReturn = {1875,1025,30};

    //Pour le FPS
    std::vector<float> frameTimes;
    const size_t MAX_SAMPLES = 100;
    bool shouldUpdateText = false;
    SDL_TimerID fpsTimerID;
    SDL_TimerID ShootTimerID;
    float currentFPS = 0.0f;

    float deltaTime = 0.f;


    //PATRON DE CONCEPTION SINGLETON
    static GameApp &GetInstance() {
        static GameApp instance;
        return instance;
    }

    GameApp(GameApp const &) = delete;

    void operator=(GameApp const &) = delete;

    //AUDIO
    MIX_Mixer *mixer = nullptr;
    MIX_Track *trackMusique = nullptr;
    MIX_Track *trackGame = nullptr;
    MIX_Track *trackSFX = nullptr;

    //For the tileMap
    TileMap* tileMap = nullptr;
    //For the camera
    Camera camera;
    bool bIsMovingCamera = false;
    float lastMouseX = 0;
    float lastMouseY = 0;

    std::vector<Settlement> settlements;

    // UI Campaign
    bool bHasClickedOnASettlement = false;
    int selectedSettlementIndex = -1;
    int hoveredSettlementIndex = -1;
    int hoveredTierPopupIndex = -1;
    int hoveredSlotIndex = -1;
    int buildMenuSlotIndex       = -1;
    int buildMenuSettlementIndex = -1;
    int hoveredCategory          = -1;
    int hoveredCardIndex = -1;
    //hovered an available construction building.
    int hoveredAvailableSlot = -1;
    int hoveredAvailableBuilding = -1;
    SDL_FRect hoveredAvailableSlotRect = {0,0,0,0};
    SDL_FRect categoryButtonsPopupRect = {0,0,0,0};
    //for the differents Buildings category
    int hoveredBuildingCategoryIndex = -1;
    int categoryPopupCardIndex = -1;
    BuildingType hoveredCategoryBuildingType = BuildingType::None;
    std::vector<std::pair<SDL_FRect, BuildingType>> categoryEvolutionTileRects;
    SDL_FRect categoryEvolutionPopupRect = {0,0,0,0};
    std::vector<SDL_FRect> availableSlotRects;
    std::vector<std::pair<int,int>> availableSlotInfo;
    //For the pending fix
    std::vector<SDL_FRect> pendingSlotRects;
    std::vector<std::pair<int,int>> pendingSlotInfo;
    //For the Destroy building fix
    std::unordered_map<int, int> buildingsMarkedDestroyed;
    std::vector<std::pair<SDL_FRect, std::pair<int,int>>> destroyButtonRects;
    std::vector<std::pair<SDL_FRect, std::pair<int, int>>> cancelDestroyButtonRects; // To cancel a building being destroyed (In Red )
    //For the Repair building Fix
    std::vector<std::pair<SDL_FRect, std::pair<int, int>>> repairButtonRects;
    //For cancelling a building currently being repaired
    std::vector<std::pair<SDL_FRect, std::pair<int, int>>> beingRepairedSlotRects;
    //For the repair building system
    std::unordered_map<int, int> buildingDamageRepairTimer;
    std::unordered_map<int, int> buildingsBeingRepaired;//If paid to repair it
    //Remembers the damage timer that was active right before a paid repair started () to restore it
    std::unordered_map<int, int> buildingsBeingRepairedOriginalTimer;
    //Damage building texture
    SDL_Texture *gameBuildingDamagedIconUi = nullptr;


    // 0=Military 1=AdvMilitary 2=Defence 3=Economy 4=Religion
    BuildingType hoveredBuilding = BuildingType::None;
    std::vector<SDL_FRect> categoryButtonsRects;//5 rects for the buildings categories UI

    std::vector<SDL_FRect> mainBuildingSlotRects;
    SDL_FRect mainBuildingPopupRect = {0,0,0,0};
    float provinceLeftPanelTopY = 700.; //top y for the left province panel
    bool hoveredBuildingSlotUpgradable = false;
    BuildingType upgradableSlotRootBuilding = BuildingType::None;

    //Money Mouse Hovered UI
    bool bMouseOnMoneyIcon = false;
    float moneyTooltipX = 0.0f;
    float moneyTooltipY = 0.0f;

    //Food Mouse Hovered New UI
    bool bMouseOnFoodIcon = false;
    float foodTooltipX = 0.0f;
    float foodTooltipY = 0.0f;

    //Season Mouse hovered New UI
    bool bMouseOnSeasonIcon = false;
    float seasonTooltipX = 0.0f;
    float seasonTooltipY = 0.0f;

    //Goods Stored hovered New Ui
    bool bMouseOnGoodsStorageIcon = false;
    float goodsStorageTooltipX = 0.0f;
    float goodsStorageTooltipY = 0.0f;

    //Population Mouse Hovered UI
    bool bMouseOnPopulationIcon = false;
    float populationTooltipX = 0.0f;
    float populationTooltipY = 0.0f;
    int hoveredPopulationType = -1;

    //Different UI Buttons Hovered Ui
    bool bMouseOnHoveredTopRightButtons = false;
    float hoveredTopRightButtonsTooltipX = 0.0f;
    float hoveredTopRightButtonsTooltipY = 0.0f;
    int hoveredTopRightButtonIndex = -1;

    //Repair Button Hovered Ui
    bool bMouseOnRepairIcon = false;
    float repairTooltipX = 0.0f;
    float repairTooltipY = 0.0f;
    BuildingType hoveredRepairBuildingType = BuildingType::None;//to know which building repair is hovered on.

    //toggle tax province
    //bool bToggleCollectIncome = true; is global and for each settlement i need to use Province.h
    SDL_FRect toggleTaxIncomeCollect = {0.f,0.f,14.f,14.f};


    //Provinces name + Faction Zone + which region is a capital
    std::vector<Province> provinces = {
        //knight
        {0, "NameRegion1", FactionZone::Knight, true},
        {1, "NameRegion2", FactionZone::Knight, false},//north
        {2, "NameRegion3", FactionZone::Knight, false},//south
        //viking
        {3, "NameRegion1", FactionZone::Viking, true},
        {4, "NameRegion2", FactionZone::Viking, false},//west
        {5, "NameRegion3", FactionZone::Viking, false},//est
        //samurai
        {6, "NameRegion1", FactionZone::Samurai,true},
        {7, "NameRegion2", FactionZone::Samurai,false},//est
        {8, "NameRegion3", FactionZone::Samurai,false},//west
    };


    //Date Year and month to chose at the start.
    int dateStartYear = 874;
    Date::Season dateStartSeason = Date::Season::Spring;//start in spring instead of a specific month

    //bool popup when World event starts
    bool bWorldEventInfoPopup = false;
    WorldEventsType currentWorldsEvent = WorldEventsType::None;//Start with none event
    //World Events Calculate trigger each turn
    int worldEventCountdown = 0;
    //How many turn the world event is active
    int activeWorldEventTurnsRemaining = 0;
    //Justice Event Choice
    bool bJusticeChoiceResolved = false;
    int justiceChoiceMade = 0; //0 none, 1 Protect, 2 Deliver
    SDL_FRect JusticeProtectButton = {800.f, 780.f, 120.f, 30};
    SDL_FRect JusticeDeliverButton = {1075.f, 780.f, 120.f, 30};


    std::vector<SDL_FRect> tierPopupRects; // 1 rect per building
    int tierPopupMaxTier = 0;

    //Player
    Player player;
    //AiFactions
    AiBehaviour aiBehaviour;

    void LoadTextures();
    void DestroyTextures();
    SDL_Texture* LoadTex(const char* path);

    //to get the leaders name
    const char* GetLeaderName() {
        return leaderName.c_str();
    }
    CharactersStats leaderStats;
    CharactersStats wifeStats;
    CharacterFollowers leaderFollowers;
    std::string leaderName = "Leader";
    int rulerIndex = -1;//to get the heir texture if become leader

    //1 to 3 different traits per character
    void RollStartingMaleTraits(CharactersStats& stats) {
        if (!stats.traits.empty()) return;
        std::vector<int> pool(kMaleTraitsTypeCount);
        std::iota(pool.begin(), pool.end(), 0);
        const int amount = 1 + (int)SDL_rand(kMaxStartingTraits);//3
        for (int i = 0; i < amount; i++) {
            const int pick = (int)SDL_rand((int)pool.size());
            stats.traits.push_back((LeaderAndNobleTraitsType)pool[pick]);
            pool.erase(pool.begin() + pick);
        }
    }

    //Leader base stats
    void LeaderBaseStats() {
        leaderStats = CharactersStats();
        leaderFollowers = CharacterFollowers();
        switch (player.faction) {
            case FactionZone::Knight: leaderStats.spawnAge = 29; leaderStats.influence = 10; leaderStats.command = 3; leaderStats.governance = 5; leaderStats.zeal = 4;
                break;
            case FactionZone::Viking: leaderStats.spawnAge = 38; leaderStats.influence = 6; leaderStats.command = 6; leaderStats.governance = 1; leaderStats.zeal = 1;
                break;
            case FactionZone::Samurai: leaderStats.spawnAge = 26; leaderStats.influence = 8; leaderStats.command = 2; leaderStats.governance = 6; leaderStats.zeal = 7;
                break;
            default: break;
        }
        leaderStats.characterLevel = 1;
        leaderStats.spawnTurn = currentTurn;
        leaderStats.RefreshAge(currentTurn);
        RollStartingMaleTraits(leaderStats);
        rulerIndex = -1;
        switch (player.faction) {
            case FactionZone::Knight: leaderName = "KingIdea1"; break;
            case FactionZone::Viking: leaderName = "JarlIdea1"; break;
            case FactionZone::Samurai: leaderName = "daimyoIdea1"; break;
            default: break;
        }
    }
    int GetLeaderAge() {
        leaderStats.RefreshAge(currentTurn);
        return leaderStats.age;
    }
    int GetWifeAge() {
        wifeStats.RefreshAge(currentTurn);
        return wifeStats.age;
    }
private://constructor
    GameApp() {

        //SDL INIT
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == false) {
            SDL_LogCritical(1, "failed to initialize SDL %s", SDL_GetError());
            abort();
        }
        //window + renderer
        window = SDL_CreateWindow("Total Battle 2D",1280,720,0);
        if (window == nullptr) {
            SDL_LogCritical(1,"SDL failed to create the window! &s", SDL_GetError());
            abort();
        }
        SDL_Surface* iconSurface = IMG_Load("assets/GameLogo.png");
        if (iconSurface) {
            SDL_SetWindowIcon(window, iconSurface);
            SDL_DestroySurface(iconSurface);
        } else {
            SDL_LogWarn(0, "Failed to load window icon: %s", SDL_GetError());
        }

        renderer = SDL_CreateRenderer(window, nullptr);
        if (renderer == nullptr) {
            SDL_LogCritical(1,"SDL failed to create the renderer &s", SDL_GetError());
            abort();
        }
        //Pour mettre en fullscreen
        SDL_SetRenderLogicalPresentation(renderer, 1920,1080, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        //Pour render les text
        textEngine = TTF_CreateRendererTextEngine(renderer);
        if (textEngine == nullptr) {
            SDL_LogCritical(1, "Failed to create textEngine", SDL_GetError());
        }
        //TTF_INIT
        if (TTF_Init() == false) {
            SDL_LogCritical(1, "SDL_ttf failed to initialize! %s", SDL_GetError());
            abort();
        }
        //cursor
        SDL_Surface* cursorSurface = IMG_Load("assets/cursor.png");
        if (cursorSurface) {
            // Scale to desired size (e.g. 64x64)
            SDL_Surface* scaledSurface = SDL_ScaleSurface(cursorSurface, 32, 32, SDL_SCALEMODE_NEAREST);
            SDL_DestroySurface(cursorSurface);

            if (scaledSurface) {
                cursor = SDL_CreateColorCursor(scaledSurface, 0, 0);
                SDL_DestroySurface(scaledSurface);
                SDL_SetCursor(cursor);
            }
        }
        //Music Menu
        if (!MIX_Init()) {
            SDL_LogCritical(1, "SDL_mixer failed to initialize! %s", SDL_GetError());
            abort();
        }
        mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!mixer) {
            SDL_LogWarn(0, "Couldn't create mixer: %s", SDL_GetError());
        }

        // Musique Menu
        char *pathMenu = nullptr;
        SDL_asprintf(&pathMenu, "assets/The Fall of Arcana.mp3", SDL_GetBasePath());
        MIX_Audio *audioMenu = MIX_LoadAudio(mixer, pathMenu, false);
        if (audioMenu == nullptr) {
            SDL_Log("impossible de charger audio de audioMenu%s", SDL_GetError());
        } else {
            SDL_Log("audio is working");
        }
        SDL_free(pathMenu);

        if (audioMenu) {
            trackMusique = MIX_CreateTrack(mixer);
            MIX_SetTrackAudio(trackMusique, audioMenu);
            MIX_PlayTrack(trackMusique, -1); //loop infini
            MIX_SetTrackGain(trackMusique, 0.5f);//volume
        }




        // -> MENU <-
        gameInProgressFont = TTF_OpenFont("assets/KnightFont.ttf", 40);
        gameVersionFont = TTF_OpenFont("assets/Rubik.ttf", 35);
        gameVersionText = TTF_CreateText (textEngine, gameVersionFont, "Version (0.3.9)", 16);
        if (gameVersionText == nullptr) {
            SDL_LogWarn(0,"failed to create text for gameVersionText", SDL_GetError());
        }
        gameInProgressText = TTF_CreateText(textEngine, gameInProgressFont, "WORK IN PROGRESS", 16);
        if (gameInProgressText == nullptr) {
            SDL_LogWarn(0,"failed to create text for gameInProgressText", SDL_GetError());
        }
        if (TTF_SetTextColor(gameInProgressText, 255,255,255,222)==false) {
            SDL_LogWarn(1,"failed to set the color of gameInProgressText", SDL_GetError());
        }

        // GAME VERSION

        //WORK IN PROGRESS TEXT

        menuFont = TTF_OpenFont("assets/KnightFont.ttf",108);
        if (menuFont == nullptr) {
            SDL_LogCritical(1, "Failed to load font: %s", SDL_GetError());
            abort();
        }
        menuText = TTF_CreateText(textEngine, menuFont, "Total Battle 2D", 25);
        if (menuText == nullptr) {
            SDL_LogWarn(0,"failed to create text for menuText", SDL_GetError());
        }
        if (TTF_SetTextColor(menuText, 0,0,0,255)==false) {
            SDL_LogWarn(1,"failed to set the color of menuText", SDL_GetError());
        }
        //bouton Menu
        StartFont = TTF_OpenFont("assets/font.ttf",75);
        TutorialFont = TTF_OpenFont("assets/font.ttf",60);
        OptionsFont = TTF_OpenFont("assets/font.ttf",50);
        QuitFont = TTF_OpenFont("assets/font.ttf",40);
        CreditsFont = TTF_OpenFont("assets/font.ttf",30);

        textStart = TTF_CreateText(textEngine, StartFont, "Start", 25);
        if (textStart == nullptr) {
            SDL_LogWarn(1,"failed to create text for textStart", SDL_GetError());
        }
        textTutorial = TTF_CreateText(textEngine, TutorialFont, "Tutorial", 25);
        if (textTutorial == nullptr) {
            SDL_LogWarn(1,"failed to create text for textTutorial", SDL_GetError());
        }
        textOptions = TTF_CreateText(textEngine, OptionsFont, "Options", 25);
        if (textOptions == nullptr) {
            SDL_LogWarn(1,"failed to create text for textOptions", SDL_GetError());
        }
        textQuit = TTF_CreateText(textEngine, QuitFont, "Quit", 25);
        if (textQuit == nullptr) {
            SDL_LogWarn(1,"failed to create text for textQuit", SDL_GetError());
        }
        textCredits = TTF_CreateText(textEngine, CreditsFont, "Credits", 25);
        if (textCredits == nullptr) {
            SDL_LogWarn(1,"failed to create text for textCredits", SDL_GetError());
        }

        // -> Faction Selection <-
        factionSelectionTitleFont = TTF_OpenFont("assets/font.ttf",50);
        factionSelectionFactionBonusFont = TTF_OpenFont("assets/font.ttf",40);
        factionSelectionGeneralKnightFont = TTF_OpenFont("assets/KnightFont.ttf",35);
        factionSelectionGeneralVikingFont = TTF_OpenFont("assets/VikingFont.otf",30);
        factionSelectionGeneralSamuraiFont = TTF_OpenFont("assets/SamuraiFont.ttf",15);
        factionSelectionTitleText = TTF_CreateText(textEngine,factionSelectionTitleFont, "Faction Selection", 25);
        if (factionSelectionTitleText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of factionSelectionTitleText ", SDL_GetError());
        }
        factionSelectionFactionBonusText = TTF_CreateText(textEngine, factionSelectionFactionBonusFont,"Faction Bonus", 25);
        if (factionSelectionFactionBonusText == nullptr) {
            SDL_LogWarn(0, "failed to lad the text of factionSelectionFactionBonus");
        }
        factionSelectionGeneralKnightText = TTF_CreateText(textEngine, factionSelectionGeneralKnightFont, "Strong start economie\nand crossbows\nFaith is all \n ", 50);
        if (factionSelectionGeneralKnightText == nullptr) {
            SDL_LogWarn(0, "failed to load the text of factionSelectionGeneralKnightText", SDL_GetError());
        }
        factionSelectionLoreknightText = TTF_CreateText(textEngine, factionSelectionGeneralKnightFont,"The Knight are a very respected and a united country\nWith strong crossbow and cavalry, They're putting all their ennemy to their knees\nThey will fight anyone who denies they're rightful King", 250);
        if (factionSelectionLoreknightText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of factionSelectionLoreKnightText", SDL_GetError());
        }
        factionSelectionGeneralVikingText = TTF_CreateText(textEngine, factionSelectionGeneralVikingFont, "Raiding Bonuses \nHas access to strong berserkers\nCan call Odin \nWeak settlements incomes ", 150);
        if (factionSelectionGeneralVikingText == nullptr) {
            SDL_LogWarn(0, "failed to load the text of factionSelectionGeneralVikingText", SDL_GetError());
        }
        factionSelectionLoreVikingText = TTF_CreateText(textEngine, factionSelectionGeneralVikingFont,"These proud fighters of the north,The Vikings, are strong warriors who's melee skills exceeds all.\nStrenght is the only answer\nThey are ready to fight anyone who denies their jarl ", 250);
        if (factionSelectionLoreVikingText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of factionSelectionLoreVikingText", SDL_GetError());
        }
        factionSelectionGeneralSamuraiText = TTF_CreateText(textEngine, factionSelectionGeneralSamuraiFont, "Ambush Bonuses\nPowerful Religion Bonuses \nStrong Powder Units \n ", 50);
        if (factionSelectionGeneralSamuraiText == nullptr) {
            SDL_LogWarn(0, "failed to load the text of factionSelectionGeneralSamuraiText", SDL_GetError());
        }
        factionSelectionLoreSamuraiText = TTF_CreateText(textEngine, factionSelectionGeneralSamuraiFont,"The Samurai have a great respect for tradition and honor\nThey are great fighter with very strong Katana units and strong cavalery\nThey are ready to fight anyone Who denies they're Shogun   ", 250);
        if (factionSelectionLoreSamuraiText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of factionSelectionLoreSamuraiText", SDL_GetError());
        }
        factionSelectionStartCampaignText = TTF_CreateText(textEngine, factionSelectionGeneralKnightFont, "Start Campaign",25);
        if (factionSelectionStartCampaignText == nullptr) {

        }
        //texture
        chooseFactionKnightIcon = IMG_LoadTexture(renderer,"assets/ChooseFactionKnightIcon.png");
        if (chooseFactionKnightIcon == nullptr) {
            SDL_LogWarn(0, "failed to load the texture chooseFactionKnightIcon", SDL_GetError());
        }
        SDL_SetTextureScaleMode(chooseFactionKnightIcon, SDL_SCALEMODE_NEAREST);
        chooseFactionVikingIcon = IMG_LoadTexture(renderer,"assets/ChooseFactionVikingIcon.png");
        if (chooseFactionVikingIcon == nullptr) {
            SDL_LogWarn(0, "failed to load the texture chooseFactionVikingIcon", SDL_GetError());
        }
        SDL_SetTextureScaleMode(chooseFactionVikingIcon, SDL_SCALEMODE_NEAREST);
        chooseFactionSamuraiIcon = IMG_LoadTexture(renderer,"assets/ChooseFactionSamuraiIcon.png");
        if (chooseFactionSamuraiIcon == nullptr) {
            SDL_LogWarn(0, "failed to load the texture chooseFactionSamuraiIcon", SDL_GetError());
        }
        SDL_SetTextureScaleMode(chooseFactionSamuraiIcon, SDL_SCALEMODE_NEAREST);
        // -> OPTION <-
        optionsTitleFont = TTF_OpenFont("assets/font.ttf", 50);
        optionsMusicFont = TTF_OpenFont("assets/font.ttf", 20);
        optionsTitleText = TTF_CreateText(textEngine, optionsTitleFont,"Options", 25);
        optionsMusicText = TTF_CreateText(textEngine, optionsMusicFont,"Volume Music", 25);
        // -> GAME <-
        //CREATION OF TILES
        tileMap = new TileMap("assets/TileMap.png",16);
        tileMap->BakeToTexture(renderer);
        tileMap->LoadProvinceMap("assets/ProvinceMap.png");
        camera.SetMapBounds((float)(tileMap->cols * tileMap->tileSize),(float)(tileMap->rows * tileMap->tileSize),1920.f, 1080.f);
        //Texture of the tilemap for minimap
        tileMapTexture = IMG_LoadTexture(renderer,"assets/TileMap.png");
        if (tileMapTexture == nullptr) {
            SDL_LogWarn(0, "failed to load the texture tileMapTexture", SDL_GetError());
        }
        SDL_SetTextureScaleMode(tileMapTexture,SDL_SCALEMODE_NEAREST);

        //UI Font
        gameStatUITitleFont = TTF_OpenFont("assets/Rubik.ttf", 20);
        gameStatUIFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameBuildingCostUIFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameBuildingConstructionTimeFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameStatUITitleText = TTF_CreateText(textEngine, gameStatUITitleFont,"GameStatue", 25);
        if (gameStatUITitleText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameStatUITitleText",SDL_GetError());
        }
        gameStatUIText = TTF_CreateText(textEngine, gameStatUIFont, "GameStatue", 25);
        if (gameStatUIText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameStatUIText",SDL_GetError());
        }
        gameGeneralFont = TTF_OpenFont("assets/Rubik.ttf", 20);
        gameCurrentMoneyUiFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameCurrentMoneyUiText = TTF_CreateText(textEngine, gameCurrentMoneyUiFont, "0", 25);
        if (gameCurrentMoneyUiText == nullptr) {
            SDL_LogWarn(0, "failed to create the text gameCurrentMoneyUiText",SDL_GetError());
        }
        gameAnticipatedMoneyUiText = TTF_CreateText(textEngine, gameGeneralFont, "(0)", 25);
        if (gameAnticipatedMoneyUiText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameAnticipatedMoneyUiText", SDL_GetError());
        }
        gameCurrentFoodUiFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameFoodIndicatorUiFont = TTF_OpenFont ("assets/Rubik.ttf", 19);
        gameMoneyIndicatorUiFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gamePopulationIndicatorUiFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameCurrentPopulationUiFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameSeasonUiTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameSeasonUiSmallFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameWorldEventsTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameWorldEventsDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameGoodsStorageUiTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameGoodsStorageUiDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameGoodsStorageManagerTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameGoodsStorageManagerDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameDecreeTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameDecreeSousTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameDecreeDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameObjectivesTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameObjectivesSousTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameObjectivesDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameTreasuryInfoTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameTreasuryInfoSousTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameTreasuryInfoDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameDiplomacyTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameDiplomacySousTitleFont = TTF_OpenFont("assets/Rubik.ttf", 19);
        gameDiplomacyDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameFamilyHierarchyTitleFont = TTF_OpenFont("assets/Rubik.ttf", 25);
        gameFamilyHierarchySousTitleFont = TTF_OpenFont("assets/Rubik.ttf",19);
        gameFamilyHierarchyDescFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        //same font has AnticipatedMoneyUiText
        gameCurrentFoodUiText = TTF_CreateText(textEngine, gameCurrentFoodUiFont, "", 25);
        if (gameCurrentFoodUiText == nullptr) {
            SDL_LogWarn(0, "failed to create the text for gameAnticipatedFoodUiText", SDL_GetError());
        }
        gameMoneyIndicatorUiText = TTF_CreateText(textEngine, gameMoneyIndicatorUiFont, "", 25);
        if (gameMoneyIndicatorUiText == nullptr) {
            SDL_LogWarn(0, "failed to create text gameMoneyIndicatorUiText", SDL_GetError());
        }
        gameFoodIndicatorUiText = TTF_CreateText (textEngine, gameFoodIndicatorUiFont, "", 25);
        if (gameFoodIndicatorUiText == nullptr) {
            SDL_LogWarn(0, "failed to create tex of gameFoodIndicatorUiText", SDL_GetError());
        }
        gamePopulationIndicatorUiText = TTF_CreateText (textEngine, gamePopulationIndicatorUiFont, "", 25);
        if (gamePopulationIndicatorUiText == nullptr) {
            SDL_LogWarn(0, "failed to create text of gamePopulationIndicatorUiText ", SDL_GetError());
        }
        gameCurrentPopulationUiText = TTF_CreateText (textEngine, gameCurrentPopulationUiFont, "", 25);
        if (gameCurrentPopulationUiText == nullptr) {
            SDL_LogWarn(0, "failed to load text of gameCurrentPopulationUiText", SDL_GetError());
        }
        //Text Season
        gameSeasonUiTitleText = TTF_CreateText(textEngine, gameSeasonUiTitleFont, "", 25);
        if (gameSeasonUiTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text of gameSeasonUiTitleText", SDL_GetError());
        }
        gameSeasonUiSmallText = TTF_CreateText(textEngine, gameSeasonUiSmallFont, "", 25);
        if (gameSeasonUiSmallText == nullptr) {
            SDL_LogWarn(0, "failed to load text of gameSeasonUiSmallText", SDL_GetError());
        }
        gameTurnUiText = TTF_CreateText(textEngine, gameGeneralFont, "0", 25);
        if (gameTurnUiText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameNumberOfTurn",SDL_GetError());
        }
        gameBuildingCostUIText = TTF_CreateText(textEngine, gameBuildingCostUIFont, "0", 25);
        if (gameBuildingCostUIText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameBuildingCostUIText", SDL_GetError());
        }
        gameBuildingConstructionTimeText = TTF_CreateText(textEngine, gameBuildingConstructionTimeFont, "0", 25);
        if (gameBuildingConstructionTimeText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameBuildingConstructionTimeText", SDL_GetError());
        }
        gameBuildingDescriptionFont = TTF_OpenFont("assets/Rubik.ttf", 15);
        gameBuildingDescriptionText = TTF_CreateText(textEngine, gameBuildingDescriptionFont, "", 25);
        if (gameBuildingDescriptionText == nullptr) {
            SDL_LogWarn(0,"failed to create the text gameBuildingDescriptionText", SDL_GetError());
        }
        gameBuildingCategoriesNameFont = TTF_OpenFont("assets/Rubik.ttf",  16);
        gameBuildingCategoriesNameText = TTF_CreateText(textEngine, gameBuildingCategoriesNameFont, "Military", 25);
        if (gameBuildingCategoriesNameText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameBuildingCategoriesNameText" , SDL_GetError());
        }
        //WorldEvents
        gameWorldEventsTitleText = TTF_CreateText(textEngine, gameWorldEventsTitleFont, "", 25);
        if (gameWorldEventsTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text of gameWorldEventsTitleText", SDL_GetError);
        }
        gameWorldEventsDescText = TTF_CreateText(textEngine, gameWorldEventsDescFont, "", 25);
        if (gameWorldEventsDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameWorldEventsDescText", SDL_GetError());
        }
        //Goods Storage Text
        gameGoodsStorageUiTitleText = TTF_CreateText(textEngine, gameGoodsStorageUiTitleFont, "", 25);
        if (gameGoodsStorageUiTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameGoodsStorageUiTitleText", SDL_GetError());
        }
        gameGoodsStorageUiDescText = TTF_CreateText(textEngine, gameGoodsStorageUiDescFont, "", 25);
        if (gameGoodsStorageUiDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text game GoodsStorageUiDescText", SDL_GetError);
        }
        //Goods Storage Manager
        gameGoodsStorageManagerTitleText = TTF_CreateText(textEngine, gameGoodsStorageManagerTitleFont, "", 25);
        if (gameGoodsStorageManagerTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameGoodsStorageManagerTitleText", SDL_GetError());
        }
        gameGoodsStorageManagerDescText = TTF_CreateText(textEngine, gameGoodsStorageManagerDescFont, "", 25);
        if (gameGoodsStorageManagerDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameGoodsStorageManagerDescText", SDL_GetError());
        }
        //Decree Text
        gameDecreeTitleText = TTF_CreateText(textEngine, gameDecreeTitleFont, "", 25);
        if (gameDecreeTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDecreeTitleText", SDL_GetError());
        }
        gameDecreeSousTitleText = TTF_CreateText(textEngine, gameDecreeSousTitleFont, "", 25);
        if (gameDecreeSousTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDecreeSousTitleText", SDL_GetError());
        }
        gameDecreeDescText = TTF_CreateText(textEngine, gameDecreeDescFont, "", 25);
        if (gameDecreeDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDecreeDescText", SDL_GetError());
        }
        //Objectives Text
        gameObjectivesTitleText = TTF_CreateText(textEngine, gameObjectivesTitleFont, "", 25);
        if (gameObjectivesTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameobjectivesTitleText", SDL_GetError());
        }
        gameObjectivesSousTitleText = TTF_CreateText(textEngine, gameObjectivesSousTitleFont, "", 25);
        if (gameObjectivesSousTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameObjectivesSousTitleText", SDL_GetError());
        }
        gameObjectivesDescText = TTF_CreateText(textEngine, gameObjectivesDescFont, "", 25);
        if (gameObjectivesDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameObjectivesDescText", SDL_GetError());
        }
        //Treasury Text
        gameTreasuryInfoTitleText = TTF_CreateText(textEngine, gameTreasuryInfoTitleFont, "", 25);
        if (gameTreasuryInfoTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameTreasuryInfoTitleText", SDL_GetError());
        }
        gameTreasuryInfoSousTitleText = TTF_CreateText(textEngine, gameTreasuryInfoSousTitleFont, "", 25);
        if (gameTreasuryInfoSousTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameTreasuryInfoSousTitleText", SDL_GetError());
        }
        gameTreasuryInfoDescText = TTF_CreateText(textEngine, gameTreasuryInfoDescFont, "", 25);
        if (gameTreasuryInfoDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameTreasuryInfoDescText",SDL_GetError());
        }
        //diplomacy text
        gameDiplomacyTitleText = TTF_CreateText(textEngine, gameDiplomacyTitleFont, "", 25);
        if (gameDiplomacyTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDiplomacyTitleText", SDL_GetError());
        }
        gameDiplomacySousTitleText = TTF_CreateText(textEngine, gameDiplomacySousTitleFont, "", 25);
        if (gameDiplomacySousTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDiplomaySousTitleText", SDL_GetError());
        }
        gameDiplomacyDescText = TTF_CreateText(textEngine, gameDiplomacyDescFont, "", 25);
        if (gameDiplomacyDescText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameDiplomacyDescText", SDL_GetError());
        }
        //Family Hierarchy Text
        gameFamilyHierarchyTitleText = TTF_CreateText(textEngine, gameFamilyHierarchyTitleFont, "", 25);
        if (gameFamilyHierarchyTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameFamilyHierarchyTitleText", SDL_GetError());
        }
        gameFamilyHierarchySousTitleText = TTF_CreateText(textEngine, gameFamilyHierarchySousTitleFont, "", 25);
        if (gameFamilyHierarchySousTitleText == nullptr) {
            SDL_LogWarn(0, "failed to load text gameFamilyHierarchySousTitleText",SDL_GetError());
        }
        gameFamilyHierarchyDescText = TTF_CreateText(textEngine, gameFamilyHierarchyDescFont, "", 25);
        if (gameFamilyHierarchyDescText == nullptr){
            SDL_LogWarn(0, "failed to load text gameFamilyHierarchyDescText", SDL_GetError());
        }
        //CREATION OF THE SETTLEMENTS
        //KNIGHT
        //CAPITAL REGION
        settlements.emplace_back(SettlementType::Capital, 0, 42, 50, FactionZone::Knight);
        settlements.back().settlementData.cityName = "CapitalName";
        settlements.emplace_back(SettlementType::Village, 0, 46, 35, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.emplace_back(SettlementType::Village, 0, 54, 43, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsLumberMine = true;
        settlements.emplace_back(SettlementType::Village, 0, 39, 63, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsSheepPasture = true;
        //NORTH REGION
        settlements.emplace_back(SettlementType::Castle, 1, 28, 23, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 1, 18, 19, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.emplace_back(SettlementType::Village, 1, 29, 34, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsGoldMine = true;
        settlements.emplace_back(SettlementType::Village, 1, 25, 46, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsCopperMine = true;
        //SOUTH REGION
        settlements.emplace_back(SettlementType::Castle, 2, 61,56, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.emplace_back(SettlementType::Village, 2, 67, 48, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 2, 56, 67, FactionZone::Knight);
        settlements.back().settlementData.cityName = "Village3Name";
        // Vikings
        //NORTH CAPITAL
        settlements.emplace_back(SettlementType::Capital, 3, 60, 10, FactionZone::Viking);
        settlements.back().settlementData.cityName = "CapitalName";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 3, 50, 15, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 3, 70, 8, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 3, 83, 15, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsIronMine = true;
        //OUEST REGION
        settlements.emplace_back(SettlementType::Castle, 4, 58, 25, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.emplace_back(SettlementType::Village, 4, 40, 22, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 4, 70, 25, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsCopperMine = true;
        settlements.emplace_back(SettlementType::Village, 4, 68, 16, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsSheepPasture = true;
        //EST REGION
        settlements.emplace_back(SettlementType::Castle, 5, 78, 34, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 5, 88, 30, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.emplace_back(SettlementType::Village, 5, 97, 24, FactionZone::Viking);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.back().bIsTinMine = true;


        // Samurai
        //CAPITAL REGION
        settlements.emplace_back(SettlementType::Capital, 6, 103, 53, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "CapitalName";
        settlements.emplace_back(SettlementType::Village, 6, 102, 69, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.back().bIsLumberMine = true;
        settlements.emplace_back(SettlementType::Village, 6, 101, 44, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.emplace_back(SettlementType::Village, 6, 89, 41, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsSheepPasture = true;
        //EST REGION
        settlements.emplace_back(SettlementType::Castle, 7, 80, 50, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.emplace_back(SettlementType::Village, 7, 72, 62, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.emplace_back(SettlementType::Village, 7, 81, 73, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village12Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 7, 87, 64, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village3Name";
        settlements.back().bIsSilverMine = true;
        //OUEST REGION
        settlements.emplace_back(SettlementType::Castle, 8, 105, 28, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Castle1Name";
        settlements.back().bIsPort = true;
        settlements.emplace_back(SettlementType::Village, 8, 118, 56, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village1Name";
        settlements.back().bIsIronMine = true;
        settlements.emplace_back(SettlementType::Village, 8, 118, 18, FactionZone::Samurai);
        settlements.back().settlementData.cityName = "Village2Name";
        settlements.back().bIsPort = true;

        // Initialize buildings[0] and baseIncome for spawned tier
        for (auto& s : settlements) {
            FactionZone faction = provinces[s.settlementData.provinceID].owner;
            s.settlementData.buildings[0] = GetSettlementBuildingType(
                s.settlementData.type, faction, s.settlementData.settlementTier);
            const BuildingData* data = GetBuildingData(s.settlementData.buildings[0]);
            if (data) s.settlementData.baseIncome = data->incomeBonus;
            //if you have a port
            //if you have a port -> always starts at tier 1, then upgrades independently
            if (s.bIsPort) {
                s.settlementData.buildings[1] = GetPortBuildingType(//take the building position 1.
                    s.settlementData.type, faction, 1);
            }
            //Raw resource buildings
            if (s.bIsIronMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Iron, 1);
            if (s.bIsGoldMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Gold, 1);
            if (s.bIsCopperMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Copper, 1);
            if (s.bIsSilverMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Silver, 1);
            if (s.bIsTinMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Tin, 1);
            if (s.bIsLumberMine) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Lumber, 1);
            if (s.bIsSheepPasture) s.settlementData.buildings[1] = GetMineBuildingType(ResourceType::Wool, 1);
        }
        gameKingdomNameFont = TTF_OpenFont("assets/KnightFont.ttf", 40);
        gameKingdomKnightNameText = TTF_CreateText(textEngine, gameKingdomNameFont, "Knight\nKingdom", 25);
        if (gameKingdomKnightNameText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of gameKingdomKnightNameText");
        }
        gameKingdomVikingNameText = TTF_CreateText(textEngine, gameKingdomNameFont, "Viking\nKingdom", 25);
        if (gameKingdomVikingNameText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of gameKingdomVikingNameText");
        }
        gameKingdomSamuraiNameText = TTF_CreateText(textEngine, gameKingdomNameFont, "Samurai\nKingdom", 25);
        if (gameKingdomSamuraiNameText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of gameKingdomSamuraiNameText");
        }

        //Call Texture Loader
        LoadTextures();

        // -> CREDITS <-
        creditsTitleFont = TTF_OpenFont("assets/font.ttf", 50);
        creditsRoleTitleFont = TTF_OpenFont("assets/font.ttf", 40);
        creditsRoleNameFont = TTF_OpenFont("assets/font.ttf", 30);
        creditsTitleText = TTF_CreateText(textEngine, creditsTitleFont,"Credits", 20);
        if (creditsTitleText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of creditsTitleText");
        }
        creditsRoleTitleText = TTF_CreateText(textEngine, creditsRoleTitleFont,"Programmer", 25);
        if (creditsRoleTitleText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of creditsRoleTitleText");
        }

        creditsRoleNameText = TTF_CreateText(textEngine, creditsRoleNameFont, "Louis-Philippe Gauvin", 25);
        if (creditsRoleNameText == nullptr) {
            SDL_LogWarn(0,"failed to load the text of creditsRoleNameText");
        }
        //Autre
        fpsFont = TTF_OpenFont("assets/font.ttf", 24);
        fpsText = TTF_CreateText(textEngine, fpsFont, "FPS: 0", 20);
        if (fpsText == nullptr) {
            SDL_LogWarn(0,"failed to create text for fpsText FPS: 0", SDL_GetError());
        }
        if (TTF_SetTextColor(fpsText, 255,255,255,255)==false) {
            SDL_LogWarn(1,"failed to set the color of fpsText",SDL_GetError());
        }
        fpsTimerID = SDL_AddTimer(250, TimerCallback, &shouldUpdateText);


        //calcul current population / Need Bonus from buildings + base start
        player.currentPeasantryAmount = player.basePeasantryBirth - player.basePeasantryDeath + 1000;
        player.currentNobilityAmount = player.baseNobilityBirth - player.baseNobilityDeath + 100;
        player.currentClergyAmount = player.baseClergyGrowth - player.baseClergyDeath + 10;

        //Register every faction's AI economy
        aiBehaviour.RegisterFaction(FactionZone::Knight);
        aiBehaviour.RegisterFaction(FactionZone::Viking);
        aiBehaviour.RegisterFaction(FactionZone::Samurai);
        //RNG WorldEvent random
        SDL_srand(0);
        worldEventCountdown = RollWorldEventCountdown();

    }

    //DESTRUCTEUR
    ~GameApp() {
        // Timer
        SDL_RemoveTimer(fpsTimerID);
        // ---------------------------------
        TTF_DestroyText(fpsText);
        TTF_DestroyText(menuText);
        TTF_DestroyText(textStart);
        TTF_DestroyText(textTutorial);
        TTF_DestroyText(textOptions);
        TTF_DestroyText(textQuit);
        TTF_DestroyText(textCredits);
        TTF_DestroyText(factionSelectionTitleText);
        TTF_DestroyText(factionSelectionFactionBonusText);
        TTF_DestroyText(factionSelectionGeneralKnightText);
        TTF_DestroyText(factionSelectionLoreknightText);
        TTF_DestroyText(factionSelectionGeneralVikingText);
        TTF_DestroyText(factionSelectionLoreVikingText);
        TTF_DestroyText(factionSelectionGeneralSamuraiText);
        TTF_DestroyText(factionSelectionLoreSamuraiText);
        TTF_DestroyText(factionSelectionStartCampaignText);
        TTF_DestroyText(creditsTitleText);
        TTF_DestroyText(creditsRoleTitleText);
        TTF_DestroyText(creditsRoleNameText);
        TTF_DestroyText(optionsTitleText);
        TTF_DestroyText(optionsMusicText);
        TTF_DestroyText(gameKingdomKnightNameText);
        TTF_DestroyText(gameKingdomVikingNameText);
        TTF_DestroyText(gameKingdomSamuraiNameText);
        TTF_DestroyText(gameStatUITitleText);
        TTF_DestroyText(gameStatUIText);
        TTF_DestroyText(gameCurrentMoneyUiText);
        TTF_DestroyText(gameAnticipatedMoneyUiText);
        TTF_DestroyText(gameCurrentFoodUiText);
        TTF_DestroyText(gameMoneyIndicatorUiText);
        TTF_DestroyText(gameFoodIndicatorUiText);
        TTF_DestroyText(gameTurnUiText);
        TTF_DestroyText(gameBuildingCostUIText);
        TTF_DestroyText(gameBuildingConstructionTimeText);
        TTF_DestroyText(gameBuildingDescriptionText);
        TTF_DestroyText(gameBuildingCategoriesNameText);
        TTF_DestroyText(gameInProgressText);
        TTF_DestroyText(gameVersionText);
        TTF_DestroyText(gamePopulationIndicatorUiText);
        TTF_DestroyText(gameCurrentPopulationUiText);
        TTF_DestroyText(gameSeasonUiTitleText);
        TTF_DestroyText(gameSeasonUiSmallText);
        TTF_DestroyText(gameWorldEventsTitleText);
        TTF_DestroyText(gameWorldEventsDescText);
        TTF_DestroyText(gameGoodsStorageManagerTitleText);
        TTF_DestroyText(gameGoodsStorageManagerDescText);
        TTF_DestroyText(gameDecreeTitleText);
        TTF_DestroyText(gameDecreeSousTitleText);
        TTF_DestroyText(gameDecreeDescText);
        TTF_DestroyText(gameObjectivesTitleText);
        TTF_DestroyText(gameObjectivesSousTitleText);
        TTF_DestroyText(gameObjectivesDescText);
        TTF_DestroyText(gameTreasuryInfoTitleText);
        TTF_DestroyText(gameTreasuryInfoSousTitleText);
        TTF_DestroyText(gameTreasuryInfoDescText);
        TTF_DestroyText(gameDiplomacyTitleText);
        TTF_DestroyText(gameDiplomacySousTitleText);
        TTF_DestroyText(gameDiplomacyDescText);
        TTF_DestroyText(gameFamilyHierarchyTitleText);
        TTF_DestroyText(gameFamilyHierarchySousTitleText);
        TTF_DestroyText(gameFamilyHierarchyDescText);
        // ---------------------------------
        TTF_DestroyRendererTextEngine(textEngine);
        // -----------------------------------
        TTF_CloseFont(fpsFont);
        TTF_CloseFont(menuFont);
        TTF_CloseFont(StartFont);
        TTF_CloseFont(TutorialFont);
        TTF_CloseFont(OptionsFont);
        TTF_CloseFont(QuitFont);
        TTF_CloseFont(CreditsFont);
        TTF_CloseFont(factionSelectionTitleFont);
        TTF_CloseFont(factionSelectionFactionBonusFont);
        TTF_CloseFont(factionSelectionGeneralKnightFont);
        TTF_CloseFont(factionSelectionGeneralVikingFont);
        TTF_CloseFont(factionSelectionGeneralSamuraiFont);
        TTF_CloseFont(creditsTitleFont);
        TTF_CloseFont(creditsRoleTitleFont);
        TTF_CloseFont(creditsRoleNameFont);
        TTF_CloseFont(optionsTitleFont);
        TTF_CloseFont(optionsMusicFont);
        TTF_CloseFont(gameKingdomNameFont);
        TTF_CloseFont(gameStatUITitleFont);
        TTF_CloseFont(gameStatUIFont);
        TTF_CloseFont(gameGeneralFont);
        TTF_CloseFont(gameBuildingCostUIFont);
        TTF_CloseFont(gameBuildingConstructionTimeFont);
        TTF_CloseFont(gameBuildingDescriptionFont);
        TTF_CloseFont(gameBuildingCategoriesNameFont);
        TTF_CloseFont(gameCurrentFoodUiFont);
        TTF_CloseFont(gameCurrentMoneyUiFont);
        TTF_CloseFont(gameMoneyIndicatorUiFont);
        TTF_CloseFont(gameFoodIndicatorUiFont);
        TTF_CloseFont(gamePopulationIndicatorUiFont);
        TTF_CloseFont(gameCurrentPopulationUiFont);
        TTF_CloseFont(gameInProgressFont);
        TTF_CloseFont(gameVersionFont);
        TTF_CloseFont(gameSeasonUiTitleFont);
        TTF_CloseFont(gameSeasonUiSmallFont);
        TTF_CloseFont(gameWorldEventsTitleFont);
        TTF_CloseFont(gameWorldEventsDescFont);
        TTF_CloseFont(gameGoodsStorageManagerTitleFont);
        TTF_CloseFont(gameGoodsStorageManagerDescFont);
        TTF_CloseFont(gameDecreeTitleFont);
        TTF_CloseFont(gameDecreeSousTitleFont);
        TTF_CloseFont(gameDecreeDescFont);
        TTF_CloseFont(gameObjectivesTitleFont);
        TTF_CloseFont(gameObjectivesSousTitleFont);
        TTF_CloseFont(gameObjectivesDescFont);
        TTF_CloseFont(gameTreasuryInfoTitleFont);
        TTF_CloseFont(gameTreasuryInfoSousTitleFont);
        TTF_CloseFont(gameTreasuryInfoDescFont);
        TTF_CloseFont(gameDiplomacyTitleFont);
        TTF_CloseFont(gameDiplomacySousTitleFont);
        TTF_CloseFont(gameDiplomacyDescFont);
        TTF_CloseFont(gameFamilyHierarchyTitleFont);
        TTF_CloseFont(gameFamilyHierarchySousTitleFont);
        TTF_CloseFont(gameFamilyHierarchyDescFont);
        // ---------------------------------
        DestroyTextures();
        // ---------------------------------
        delete tileMap;
        SDL_DestroyCursor(cursor);
        // ---------------------------------
        for (auto& [color, gray] : grayscaleCache) SDL_DestroyTexture(gray);
        // ---------------------------------
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        TTF_Quit();
    }


    BuildingType GetSettlementBuildingType(SettlementType type, FactionZone faction, int tier) {
        if (faction == FactionZone::Knight) {
            if (type == SettlementType::Village) {
                if (tier == 1) return BuildingType::Settlement_Village_Knight_T1;
                if (tier == 2) return BuildingType::Settlement_Village_Knight_T2;
                if (tier == 3) return BuildingType::Settlement_Village_Knight_T3;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return BuildingType::Settlement_Castle_Knight_T1;
                if (tier == 2) return BuildingType::Settlement_Castle_Knight_T2;
                if (tier == 3) return BuildingType::Settlement_Castle_Knight_T3;
                if (tier == 4) return BuildingType::Settlement_Castle_Knight_T4;
                if (tier == 5) return BuildingType::Settlement_Castle_Knight_T5;
            }
            else if (type == SettlementType::Capital) {
                if (tier == 1) return BuildingType::Settlement_Capital_Knight_T1;
                if (tier == 2) return BuildingType::Settlement_Capital_Knight_T2;
                if (tier == 3) return BuildingType::Settlement_Capital_Knight_T3;
                if (tier == 4) return BuildingType::Settlement_Capital_Knight_T4;
                if (tier == 5) return BuildingType::Settlement_Capital_Knight_T5;
            }
        }
        else if (faction == FactionZone::Viking) {
            if (type == SettlementType::Village) {
                if (tier == 1) return BuildingType::Settlement_Village_Viking_T1;
                if (tier == 2) return BuildingType::Settlement_Village_Viking_T2;
                if (tier == 3) return BuildingType::Settlement_Village_Viking_T3;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return BuildingType::Settlement_Castle_Viking_T1;
                if (tier == 2) return BuildingType::Settlement_Castle_Viking_T2;
                if (tier == 3) return BuildingType::Settlement_Castle_Viking_T3;
                if (tier == 4) return BuildingType::Settlement_Castle_Viking_T4;
                if (tier == 5) return BuildingType::Settlement_Castle_Viking_T5;
            }
            else if (type == SettlementType::Capital) {
                if (tier == 1) return BuildingType::Settlement_Capital_Viking_T1;
                if (tier == 2) return BuildingType::Settlement_Capital_Viking_T2;
                if (tier == 3) return BuildingType::Settlement_Capital_Viking_T3;
                if (tier == 4) return BuildingType::Settlement_Capital_Viking_T4;
                if (tier == 5) return BuildingType::Settlement_Capital_Viking_T5;
            }
        }
        else if (faction == FactionZone::Samurai) {
            if (type == SettlementType::Village) {
                if (tier == 1) return BuildingType::Settlement_Village_Samurai_T1;
                if (tier == 2) return BuildingType::Settlement_Village_Samurai_T2;
                if (tier == 3) return BuildingType::Settlement_Village_Samurai_T3;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return BuildingType::Settlement_Castle_Samurai_T1;
                if (tier == 2) return BuildingType::Settlement_Castle_Samurai_T2;
                if (tier == 3) return BuildingType::Settlement_Castle_Samurai_T3;
                if (tier == 4) return BuildingType::Settlement_Castle_Samurai_T4;
                if (tier == 5) return BuildingType::Settlement_Castle_Samurai_T5;
            }
            else if (type == SettlementType::Capital) {
                if (tier == 1) return BuildingType::Settlement_Capital_Samurai_T1;
                if (tier == 2) return BuildingType::Settlement_Capital_Samurai_T2;
                if (tier == 3) return BuildingType::Settlement_Capital_Samurai_T3;
                if (tier == 4) return BuildingType::Settlement_Capital_Samurai_T4;
                if (tier == 5) return BuildingType::Settlement_Capital_Samurai_T5;
            }
        }
        return BuildingType::None;
    }

int GetWinConditionProgress(WinConditionCategory category, int objectiveIndex) {
    switch (category) {
        case WinConditionCategory::Conquest: {
            if (objectiveIndex == 0) {
                int count = 0;
                for (const auto& s : settlements)
                    if (provinces[s.settlementData.provinceID].owner == player.faction) count++;
                return count;
            }
            if (objectiveIndex == 1) {
                int count = 0;
                for (const auto& p : provinces)
                    if (p.owner == player.faction) count++;
                return count;
            }
            return 0;
        }
        case WinConditionCategory::Construction: {
            if (objectiveIndex == 0) {
                int count = 0;
                for (const auto& s : settlements) {
                    if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
                    for (BuildingType bt : s.settlementData.buildings) {
                        if (bt == BuildingType::None) continue;
                        const BuildingData* bd = GetBuildingData(bt);
                        if (bd && bd->Tier >= 3) count++;
                    }
                }
                return count;
            }
            if (objectiveIndex == 1) {
                int count = 0;
                for (const auto& s : settlements) {
                    if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
                    int maxTier = (s.settlementData.type == SettlementType::Village) ? 3 : 5;
                    if (s.settlementData.settlementTier >= maxTier) count++;
                }
                return count;
            }
            return 0;
        }
        case WinConditionCategory::Trade: {
            if (objectiveIndex == 0) return player.currentGold;
            if (objectiveIndex == 1) {
                int totalValue = 0;
                for (auto& [type, amount] : goodsStoredByType) {
                    const ResourceData* resData = GetResourceData(type);
                    if (resData) totalValue += resData->ResourceValue * amount;
                }
                return totalValue;
            }
            return 0;
        }
        default:
            return 0;
    }
}


    //to render the Buttons
    void RenderBoutons(const SDL_FRect &rect, TTF_Text *buttonText, Uint8 buttonr, Uint8 buttong, Uint8 buttonb, Uint8 buttona) {
        SDL_SetRenderDrawColor(renderer, buttonr, buttong, buttonb, buttona);
        SDL_RenderFillRect(renderer, &rect);
        //Dessiner Texte au centre du boutton
        if (buttonText != nullptr) {
            int textW, textH; //Longeur/Largeur
            TTF_GetTextSize(buttonText, &textW, &textH);


            float textX = rect.x + (rect.w - textW) / 2.0f;
            float textY = rect.y + (rect.h - textH) / 2.0f;

            TTF_DrawRendererText(buttonText, textX, textY);
        }
    }

    //To render the sliders
    void RenderSlider(const VolumeSlider &volumeSlider, const char *music) {
        //empty part
        SDL_SetRenderDrawColor(renderer, 255, 204, 204, 255);
        SDL_FRect emptySlider = {volumeSlider.x, volumeSlider.y, volumeSlider.width, volumeSlider.height};
        SDL_RenderFillRect(renderer, &emptySlider);
        //full part
        SDL_SetRenderDrawColor(renderer, 255, 102, 102, 255);
        SDL_FRect fullSlider = {volumeSlider.x, volumeSlider.y, volumeSlider.width * volumeSlider.value, volumeSlider.height};
        SDL_RenderFillRect(renderer, &fullSlider);

        float handleX = volumeSlider.x + volumeSlider.width * volumeSlider.value - 10;
        float handleY = volumeSlider.y - 10;
        SDL_FRect handle = {handleX, handleY, 20,40};
        SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
        SDL_RenderFillRect(renderer, &handle);
        std::string percentage = std::to_string((int)(volumeSlider.value * 100)) + "%";
    }

    //Settlement textures Campaign
    SDL_Texture* GetSettlementTexture(FactionZone faction, SettlementType type, int tier) {
        auto it = settlementTextureCampaign.find({faction, type, tier});
        if (it != settlementTextureCampaign.end()) return it->second;
        return nullptr;
    }


    //To not repeat the texture of settlements
    SDL_Texture* GetSettlementBuildingUpgradeTexture(FactionZone faction, SettlementType type, int tier) {
        if (faction == FactionZone::Knight) {
            if (type == SettlementType::Capital) {
                if (tier == 1) return capitalBuildingUpgrade1Knight;
                if (tier == 2) return capitalBuildingUpgrade2Knight;
                if (tier == 3) return capitalBuildingUpgrade3Knight;
                if (tier == 4) return capitalBuildingUpgrade4Knight;
                if (tier == 5) return capitalBuildingUpgrade5Knight;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return castleBuildingUpgrade1Knight;
                if (tier == 2) return castleBuildingUpgrade2Knight;
                if (tier == 3) return castleBuildingUpgrade3Knight;
                if (tier == 4) return castleBuildingUpgrade4Knight;
                if (tier == 5) return castleBuildingUpgrade5Knight;
            }
            else if (type == SettlementType::Village) {
                if (tier == 1) return villageBuildingUpgrade1Knight;
                if (tier == 2) return villageBuildingUpgrade2Knight;
                if (tier == 3) return villageBuildingUpgrade3Knight;
            }
        }
        else if (faction == FactionZone::Viking) {
            if (type == SettlementType::Capital) {
                if (tier == 1) return capitalBuildingUpgrade1Viking;
                if (tier == 2) return capitalBuildingUpgrade2Viking;
                if (tier == 3) return capitalBuildingUpgrade3Viking;
                if (tier == 4) return capitalBuildingUpgrade4Viking;
                if (tier == 5) return capitalBuildingUpgrade5Viking;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return castleBuildingUpgrade1Viking;
                if (tier == 2) return castleBuildingUpgrade2Viking;
                if (tier == 3) return castleBuildingUpgrade3Viking;
                if (tier == 4) return castleBuildingUpgrade4Viking;
                if (tier == 5) return castleBuildingUpgrade5Viking;
            }
            else if (type == SettlementType::Village) {
                if (tier == 1) return villageBuildingUpgrade1Viking;
                if (tier == 2) return villageBuildingUpgrade2Viking;
                if (tier == 3) return villageBuildingUpgrade3Viking;
            }
        }
        else if (faction == FactionZone::Samurai) {
            if (type == SettlementType::Capital) {
                if (tier == 1) return capitalBuildingUpgrade1Samurai;
                if (tier == 2) return capitalBuildingUpgrade2Samurai;
                if (tier == 3) return capitalBuildingUpgrade3Samurai;
                if (tier == 4) return capitalBuildingUpgrade4Samurai;
                if (tier == 5) return capitalBuildingUpgrade5Samurai;
            }
            else if (type == SettlementType::Castle) {
                if (tier == 1) return castleBuildingUpgrade1Samurai;
                if (tier == 2) return castleBuildingUpgrade2Samurai;
                if (tier == 3) return castleBuildingUpgrade3Samurai;
                if (tier == 4) return castleBuildingUpgrade4Samurai;
                if (tier == 5) return castleBuildingUpgrade5Samurai;
            }
            else if (type == SettlementType::Village) {
                if (tier == 1) return villageBuildingUpgrade1Samurai;
                if (tier == 2) return villageBuildingUpgrade2Samurai;
                if (tier == 3) return villageBuildingUpgrade3Samurai;
            }
        }
        return nullptr;
    }
    //textures for buildings & World events image
    SDL_Texture* GetBuildingTexture(BuildingType type) {
        auto it = buildingTypeTextures.find(type);
        return (it != buildingTypeTextures.end()) ? it->second : nullptr;
    }
    SDL_Texture* GetWorldEventTexture(WorldEventsType type) {
        auto it = worldEventsImageTextures.find(type);
        return (it != worldEventsImageTextures.end()) ? it->second : nullptr;
    }
    //Decree Textures per faction
    SDL_Texture *GetDecreeTexture(FactionZone faction, int slotIndex) {
        if (faction == FactionZone::Knight) {
            if (slotIndex == 0) return gameDecree1KnightTexture;
            if (slotIndex == 1) return gameDecree2KnightTexture;
            if (slotIndex == 2) return gameDecree3KnightTexture;
        }
        else if (faction == FactionZone::Viking) {
            if (slotIndex == 0) return gameDecree1VikingTexture;
            if (slotIndex == 1) return gameDecree2VikingTexture;
            if (slotIndex == 2) return gameDecree3VikingTexture;
        }
        else if (faction == FactionZone::Samurai) {
            if (slotIndex == 0) return gameDecree1SamuraiTexture;
            if (slotIndex == 1) return gameDecree2SamuraiTexture;
            if (slotIndex == 2) return gameDecree3SamuraiTexture;
        }
        return nullptr;
    }

    //Textures of icons for the tooltip next to the Name
    SDL_Texture *GetWorldEventIconTooltipTexture(WorldEventsType type) {
        auto it = worldEventsIconTextures.find(type);
        return (it != worldEventsIconTextures.end()) ? it->second: nullptr;
    }
    //The active world event Icon should appear
    //Storm Only when ports affected
    //earthquake Icon only affect the damaged ones.
    //Plague Icon on infected settlements
    //Fire on settlements on fire
    SDL_Texture *GetWorldEventSettlementIcon(const Settlement &s) {
        if (activeWorldEventTurnsRemaining <= 0) return nullptr;

        bool bShouldShow = false;
        switch (currentWorldsEvent) {
            case WorldEventsType::Storm:
                bShouldShow = (s.settlementData.type == SettlementType::Village && s.bIsPort); // only ports affected not military ones
                break;
            case WorldEventsType::Earthquake: {
                int globalSettlementIndex = (int)(&s - &settlements[0]);
                for (int b = 0; b < (int)s.settlementData.buildings.size(); b++) {
                    if (IsBuildingSlotDamaged(globalSettlementIndex, b)) {
                        bShouldShow = true;
                        break;
                    }
                }
                break;
            }
            case WorldEventsType::Drought: {
                bool bIsFarmVillage = (s.settlementData.type == SettlementType::Village);
                bool bFarmBuilding = false;
                for (BuildingType bt : s.settlementData.buildings) {
                    if (bt == BuildingType::None) continue;
                    if (GetFoodCategory(bt) == FoodCategory::Farm || GetTaxCategory(bt) == TaxCategory::Farm) {
                        bFarmBuilding = true;
                        break;
                    }
                }
                bShouldShow = bIsFarmVillage || bFarmBuilding;
                break;
            }
            case WorldEventsType::Plague:
                bShouldShow = s.bIsInfectedByPlague;
                break;
            case WorldEventsType::Fire:
                bShouldShow = s.bIsOnFire;
                break;
            default:
                bShouldShow = false;
                break;
        }
        if (!bShouldShow) return nullptr;

        auto it = worldEventsIconTextures.find(currentWorldsEvent);
        return (it != worldEventsIconTextures.end()) ? it->second : nullptr;
    }
    //Wife Trait Icon texture based on the enum
    SDL_Texture *GetWifeTraitIcon(WifeTraitType iconType) {
        switch (iconType) {
            case WifeTraitType::MidWife: return wifeTraitMidWifeIconTexture;
            case WifeTraitType::Strict: return wifeTraitStrictIconTexture;
            case WifeTraitType::Loyal: return wifeTraitLoyalIconTexture;
            case WifeTraitType::Faithful: return wifeTraitFaithfulIconTexture;
            case WifeTraitType::Unfaithful: return wifeTraitUnfaithfulIconTexture;
            case WifeTraitType::Wise: return wifeTraitWiseIconTexture;
            case WifeTraitType::Demanding: return wifeTraitDemandingIconTexture;
            case WifeTraitType::Wasteful: return wifeTraitWastefulIconTexture;
            case WifeTraitType::NaturalBeauty: return wifeTraitNaturalBeautyIconTexture;
            case WifeTraitType::Educated: return wifeTraitEducatedIconTexture;
            case WifeTraitType::WellConnected: return wifeTraitWellConnectedIconTexture;
            case WifeTraitType::Sensible: return wifeTraitSensibleIconTexture;
            case WifeTraitType::Renowned: return wifeTraitRenownedIconTexture;
            case WifeTraitType::Wealthy: return wifeTraitWealthyIconTexture;
            case WifeTraitType::Charming: return wifeTraitCharmingIconTexture;
            case WifeTraitType::Ugly: return wifeTraitUglyIconTexture;
            case WifeTraitType::Gossip: return wifeTraitGossipIconTexture;
            case WifeTraitType::Arrogant: return wifeTraitArrogantIconTexture;
            case WifeTraitType::Noble: return wifeTraitNobleIconTexture;
            case WifeTraitType::Ambitious: return wifeTraitAmbitiousIconTexture;
            case WifeTraitType::Organised: return wifeTraitOrganisedIconTexture;
            case WifeTraitType::Brutal: return wifeTraitBrutalIconTexture;
        }
        return nullptr;
    }
    SDL_Texture *GetWifeTraitIconFromVariant(int textureVariant) {
        if (textureVariant < 1 || textureVariant > 22) return nullptr;//if not a texture
        return GetWifeTraitIcon((WifeTraitType)(textureVariant - 1));
    }



    //To know if a building can be constructed here to show the hammer on settlement
    bool CanSettlementConstruct(const Settlement &s) {
        int provinceID = s.settlementData.provinceID;
        if (provinces[provinceID].owner != player.faction) return false;//Only the player sees its upgradable settlements

        int gsi = (int)(&s - &settlements[0]);

        //Amelioration du batiment principal
        int maxTierCheck = 3;
        if (s.settlementData.type == SettlementType::Castle || s.settlementData.type == SettlementType::Capital)
            maxTierCheck = 5;

        bool mainMarkedForDemolition = buildingsMarkedDestroyed.count(gsi * 100 + 0) > 0;
        if (!s.settlementData.bBuidingUnderConstruction && !IsBuildingSlotDamaged(gsi, 0) && !mainMarkedForDemolition &&
            s.settlementData.settlementTier < maxTierCheck) {
            BuildingType mainBuilding = s.settlementData.buildings[0];
            int upgradeCost = player.GetUpgradeCost(s.settlementData.settlementTier, mainBuilding);
            if (player.currentGold >= upgradeCost) return true;
        }

        int tier = s.settlementData.settlementTier;
        for (int b = 1; b < (int)s.settlementData.buildings.size(); b++) {
            int slotThreshold = tier;
            if (s.settlementData.type == SettlementType::Capital) slotThreshold = tier + 1;
            if (b > slotThreshold) continue; //Not unlocked yet

            if (s.settlementData.pendingBuildings[b] != BuildingType::None) continue; //deja en construction

            BuildingType buildingType = s.settlementData.buildings[b];
            if (buildingType == BuildingType::None) {
                return true;//Empty so can add the texture
            }

            if (IsBuildingSlotDamaged(gsi, b)) continue;
            if (buildingsMarkedDestroyed.count(gsi * 100 + b) > 0) continue;

            const BuildingData* bd = GetBuildingData(buildingType);
            if (bd && bd->upgradesTo != BuildingType::None) {
                const BuildingData* nextBd = GetBuildingData(bd->upgradesTo);
                if (nextBd && nextBd->Tier <= tier && player.currentGold >= nextBd->cost) {
                    return true;
                }
            }
        }

        return false;
    }


    //For the rendering on screen of the settlements. Texture to do
    void RenderSettlements() {
        //update public order bool
        bMouseOnPublicOrderIcon = false;
        hoveredPublicOrderSettlementIndex = -1;
        for (const auto& s : settlements) {
            float positionX = (float)(s.tileCol * tileMap->tileSize) * camera.zoom - camera.startX * camera.zoom;
            float positionY = (float)(s.tileRow * tileMap->tileSize) * camera.zoom - camera.startY * camera.zoom;
            float size = (float)tileMap->tileSize * camera.zoom;

            FactionZone zone = provinces[s.settlementData.provinceID].owner;

            //Square color based of faction Color
            SDL_Color factionColor;
            if (zone == FactionZone::Knight) {
                factionColor = {255, 215, 0,   255};
            }
            else if (zone == FactionZone::Viking) {
                factionColor = {255, 0,   0,   255};
            }
            else if (zone == FactionZone::Samurai) {
                factionColor = {0, 200, 160, 255};
            }
            else {
                factionColor = {150, 150, 150, 255};
            }

            // size of the building based of what they are
            float displaySize = size;
            if (s.settlementData.type == SettlementType::Capital) {
                displaySize = size * 4.f; //4x4
            }
            else if (s.settlementData.type == SettlementType::Castle) {
                displaySize = size * 3.f; //3x3
            }
            else if (s.settlementData.type == SettlementType::Village) {
                displaySize = size * 2.f; //2x2
            }
            //aligns all sizes to the grid
            SDL_FRect dst = {
                positionX,
                positionY,
                displaySize,
                displaySize
            };

            //color and texture of settlements
            //test
            SDL_SetRenderDrawColor(renderer, factionColor.r, factionColor.g, factionColor.b, 100);
            SDL_RenderFillRect(renderer, &dst);
            //Settlement texture that changes based on tier
            int tier = s.settlementData.settlementTier;
            SDL_Texture* tex = GetSettlementTexture(zone, s.settlementData.type, tier);
            if (tex) SDL_RenderTexture(renderer, tex, nullptr, &dst);


            // black border
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderRect(renderer, &dst);

            //UI elements to show (Public order / Current income of this settlement / Population )
            if (camera.zoom >= 1.1f) {
                // center of the settlement for the UI to show
                float centerX = positionX + displaySize / 2.f;
                float bottomY = positionY + displaySize;

                // size of all UI elements
                float barW   = 110.f;
                float barH   = 20.f;
                float barGap = 3.f;
                float barX   = centerX - barW / 2.f;
                float barY   = bottomY + barGap;

                // the name of the settlement
                TTF_SetTextString(gameStatUITitleText, s.settlementData.cityName.c_str(), 0);
                TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameStatUITitleText, &nameW, &nameH);

                //settlements raw buildings
                bool bIsFishingVillage = (s.settlementData.type == SettlementType::Village && s.bIsPort);
                bool bIsMilitaryPort = (s.settlementData.type == SettlementType::Capital || s.settlementData.type == SettlementType::Castle) && s.bIsPort;
                bool bIsLumberCampVillage = (s.settlementData.type == SettlementType::Village && s.bIsLumberMine);
                bool bIsIronMineVillage = (s.settlementData.type == SettlementType::Village && s.bIsIronMine);
                bool bIsCopperMineVillage = (s.settlementData.type == SettlementType::Village && s.bIsCopperMine);
                bool bIsTinMineVillage = (s.settlementData.type == SettlementType::Village && s.bIsTinMine);
                bool bIsSilverMineVillage = (s.settlementData.type == SettlementType::Village && s.bIsSilverMine);
                bool bIsGoldMineVillage = (s.settlementData.type == SettlementType::Village && s.bIsGoldMine);
                bool bIsSheepPastureVillage = (s.settlementData.type == SettlementType::Village && s.bIsSheepPasture);

                //Icons of the Resources per Village
                SDL_Texture* settlementResourceIcon = nullptr;
                ResourceType settlementResourceType = ResourceType::Fish; //default value
                bool bHasResourceType = false;

                if (bIsFishingVillage) {
                    settlementResourceIcon = gameResourceFishIconTexture;
                    settlementResourceType = ResourceType::Fish;
                    bHasResourceType = true;
                }
                else if (bIsMilitaryPort) {
                    settlementResourceIcon = gameMilitaryPortIconTexture;
                    bHasResourceType = false; // No resources
                }
                else if (bIsLumberCampVillage) {
                    settlementResourceIcon = gameResourceLumberIconTexture;
                    settlementResourceType = ResourceType::Lumber;
                    bHasResourceType = true;
                }
                else if (bIsIronMineVillage) {
                    settlementResourceIcon = gameResourceIronIconTexture;
                    settlementResourceType = ResourceType::Iron;
                    bHasResourceType = true;
                }
                else if (bIsCopperMineVillage) {
                    settlementResourceIcon = gameResourceCopperIconTexture;
                    settlementResourceType = ResourceType::Copper;
                    bHasResourceType = true;
                }
                else if (bIsTinMineVillage) {
                    settlementResourceIcon = gameResourceTinIconTexture;
                    settlementResourceType = ResourceType::Tin;
                    bHasResourceType = true;
                }
                else if (bIsSilverMineVillage) {
                    settlementResourceIcon = gameResourceSilverIconTexture;
                    settlementResourceType = ResourceType::Silver;
                    bHasResourceType = true;
                }
                else if (bIsGoldMineVillage) {
                    settlementResourceIcon = gameResourceGoldIconTexture;
                    settlementResourceType = ResourceType::Gold;
                    bHasResourceType = true;
                }
                else if (bIsSheepPastureVillage) {
                    settlementResourceIcon = gameResourceWoolIconTexture;
                    settlementResourceType = ResourceType::Wool;
                    bHasResourceType = true;
                }

                //hammer
                const float hammerSlotSize = 32.f;
                const float hammerSlotGap  = 0.f;
                const float sideReserved   = hammerSlotGap + hammerSlotSize - 10.f;
                //resourcesicon
                const float resourceSlotSize = 32.f;
                const float resourceSlotGap  = 6.f;
                const float namePad = 4.f;

                bool bCanConstruct = CanSettlementConstruct(s);

                //name always on the center
                float nameX = centerX - nameW / 2.f;
                float nameY = barY - nameH - 2.f;

                //the background always same size
                float backgroundX = nameX - namePad - sideReserved;
                float backgroundW = (float)nameW + namePad * 2.f + sideReserved * 2.f;

                SDL_SetRenderDrawColor(renderer, 200, 173, 127, 200);
                SDL_FRect nameBackground = {backgroundX, nameY - 2.f, backgroundW, (float)nameH + 2.f};
                SDL_RenderFillRect(renderer, &nameBackground);
                SDL_SetRenderDrawColor(renderer, factionColor.r, factionColor.g, factionColor.b, 160);
                SDL_RenderRect(renderer, &nameBackground);
                TTF_DrawRendererText(gameStatUITitleText, nameX, nameY);


                //rect of the texture
                float bannerIconSize = 45.f;
                float bannerIconGap = 6.f;
                SDL_FRect factionSettlementBannerRect = {nameX - bannerIconGap - bannerIconSize,  nameY +(nameH - bannerIconSize) / 2, bannerIconSize, bannerIconSize
                };
                FactionZone zone = provinces[s.settlementData.provinceID].owner;

                if (zone == FactionZone::Knight) {
                    SDL_RenderTexture(renderer,settlementKnightBannerTexture, nullptr, &factionSettlementBannerRect);
                }
                if (zone == FactionZone::Viking) {
                    SDL_RenderTexture(renderer, settlementVikingBannerTexture, nullptr, &factionSettlementBannerRect);
                }
                if (zone == FactionZone::Samurai) {
                    SDL_RenderTexture(renderer, settlementSamuraiBannerTexture, nullptr, &factionSettlementBannerRect);
                }

                if (bCanConstruct && hammerUIBuildingUpgradeTexture) {
                    SDL_FRect hammerIconRect = {
                        nameX + nameW + hammerSlotGap,
                        nameY + (nameH - hammerSlotSize) / 2.f,
                        hammerSlotSize, hammerSlotSize
                    };
                    SDL_RenderTexture(renderer, hammerUIBuildingUpgradeTexture, nullptr, &hammerIconRect);
                    //Tooltip to show hammer name
                   const char *nameHammer = "Constructions available";
                    // mouse position in logical coords
                    float mouseXBtn, mouseYBtn;
                    SDL_GetMouseState(&mouseXBtn, &mouseYBtn);
                    float lxBtn, lyBtn;
                    SDL_RenderCoordinatesFromWindow(renderer, mouseXBtn, mouseYBtn, &lxBtn, &lyBtn);
                    SDL_FPoint mouseHammerPt = {lxBtn, lyBtn};
                    //verefy if it hovers on top of the icon
                    if (SDL_PointInRectFloat(&mouseHammerPt, &hammerIconRect)) {
                        //Render ~!
                        TTF_SetTextString(gameStatUIText, nameHammer, 0);
                        int nameW = 0, nameH = 0;
                        TTF_GetTextSize(gameStatUIText, &nameW, &nameH);

                        float padX = 8.f, padY = 5.f;
                        float tw = nameW + padX * 2.f;
                        float th = nameH + padY * 2.f;

                        float tx = lxBtn + 30.f;
                        float ty = lyBtn + 30.f;
                        if (tx + tw > 1915.f) tx = lxBtn - tw - 15.f;
                        if (ty < 5.f) ty = 5.f;
                        if (ty + th > 1075.f) ty = 1075.f - th;

                        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                        SDL_FRect tooltipBg = {tx, ty, tw, th};
                        SDL_RenderFillRect(renderer, &tooltipBg);
                        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
                        SDL_RenderRect(renderer, &tooltipBg);

                        TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
                        TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
                    }
                }

                //Outside the main Bare, Resource Icon
                if (settlementResourceIcon) {
                    SDL_FRect resourceIconRect = {backgroundX + backgroundW + resourceSlotGap,nameY + (nameH - resourceSlotSize) / 2.f, resourceSlotSize, resourceSlotSize};
                    SDL_RenderTexture(renderer, settlementResourceIcon, nullptr, &resourceIconRect);

                    //Tooltip to show the Resource Icon name
                    // mouse position in logical coords
                    float mouseXBtn, mouseYBtn;
                    SDL_GetMouseState(&mouseXBtn, &mouseYBtn);
                    float lxBtn, lyBtn;
                    SDL_RenderCoordinatesFromWindow(renderer, mouseXBtn, mouseYBtn, &lxBtn, &lyBtn);
                    SDL_FPoint mouseResourceNamePt = {lxBtn, lyBtn};

                    if (SDL_PointInRectFloat(&mouseResourceNamePt, &resourceIconRect)) {

                        const char* hoveredResourceIconName = bHasResourceType? GetResourceTypeName(settlementResourceType) : "Military Port";
                        TTF_SetTextString(gameStatUIText, hoveredResourceIconName, 0);
                        int nameW = 0, nameH = 0;
                        TTF_GetTextSize(gameStatUIText, &nameW, &nameH);
                        float padX = 8.f, padY = 5.f;
                        float tw = nameW + padX * 2.f;
                        float th = nameH + padY * 2.f;

                        float tx = lxBtn + 30.f;
                        float ty = lyBtn + 30.f;
                        if (tx + tw > 1915.f) tx = lxBtn - tw - 15.f;
                        if (ty < 5.f) ty = 5.f;
                        if (ty + th > 1075.f) ty = 1075.f - th;

                        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                        SDL_FRect tooltipBg = {tx, ty, tw, th};
                        SDL_RenderFillRect(renderer, &tooltipBg);
                        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
                        SDL_RenderRect(renderer, &tooltipBg);

                        TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
                        TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
                    }
                }

                //World event icon -> sits next to the resource icon, or takes its slot if there isn't one
                SDL_Texture* worldEventSettlementIcon = GetWorldEventSettlementIcon(s);
                if (worldEventSettlementIcon) {
                    float eventIconX = settlementResourceIcon
                        ? (backgroundX + backgroundW + resourceSlotGap + resourceSlotSize + resourceSlotGap)
                        : (backgroundX + backgroundW + resourceSlotGap);

                    SDL_FRect worldEventIconRect = {
                        eventIconX,
                        nameY + (nameH - resourceSlotSize) / 2.f,
                        resourceSlotSize, resourceSlotSize
                    };
                    SDL_RenderTexture(renderer, worldEventSettlementIcon, nullptr, &worldEventIconRect);

                    //Tooltip to show the WorldEvent Name
                    // mouse position in logical coords
                    float mouseXBtn, mouseYBtn;
                    SDL_GetMouseState(&mouseXBtn, &mouseYBtn);
                    float lxBtn, lyBtn;
                    SDL_RenderCoordinatesFromWindow(renderer, mouseXBtn, mouseYBtn, &lxBtn, &lyBtn);
                    SDL_FPoint mouseWorldEventNamePt = {lxBtn, lyBtn};

                    if (SDL_PointInRectFloat(&mouseWorldEventNamePt, &worldEventIconRect)) {

                        const WorldEventsData* hoveredEventData = GetWorldEventData(currentWorldsEvent);
                        if (hoveredEventData) {
                            TTF_SetTextString(gameStatUIText, hoveredEventData->name.c_str(), 0);
                            int nameW = 0, nameH = 0;
                            TTF_GetTextSize(gameStatUIText, &nameW, &nameH);
                            float padX = 8.f, padY = 5.f;
                            float tw = nameW + padX * 2.f;
                            float th = nameH + padY * 2.f;

                            float tx = lxBtn + 30.f;
                            float ty = lyBtn + 30.f;
                            if (tx + tw > 1915.f) tx = lxBtn - tw - 15.f;
                            if (ty < 5.f) ty = 5.f;
                            if (ty + th > 1075.f) ty = 1075.f - th;

                            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                            SDL_FRect tooltipBg = {tx, ty, tw, th};
                            SDL_RenderFillRect(renderer, &tooltipBg);
                            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
                            SDL_RenderRect(renderer, &tooltipBg);

                            TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
                            TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
                        }
                    }
                }


                // INFO BAR smallest under the big one
                SDL_SetRenderDrawColor(renderer, 10, 10, 10, 210);
                SDL_FRect infoBar = {barX, barY, barW, barH};
                SDL_RenderFillRect(renderer, &infoBar);
                SDL_SetRenderDrawColor(renderer, factionColor.r, factionColor.g, factionColor.b, 180);
                SDL_RenderRect(renderer, &infoBar);

                float iconSize = 11.f;
                float cursor = barX + 5.f;
                float iconY = barY + (barH - iconSize) / 2.f;
                float textY = barY - 2.f;

                // iconeIncome gold
                SDL_SetRenderDrawColor(renderer, 220, 180, 40, 255);
                SDL_FRect incomeIcon = {cursor, iconY, iconSize, iconSize};
                // SDL_RenderFillRect(renderer, &incomeIcon);
                // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
                // SDL_RenderRect(renderer, &incomeIcon);
                SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &incomeIcon);
                cursor += iconSize + 3.f;
                //the number that shows the income per settlement(baseIncome)
                //bool toggle income to show 0 if no income
                //Treasury money modifier
                bool bIsPlayerSettlement = (provinces[s.settlementData.provinceID].owner == player.faction);
                float treasurySettlementGoldModifier = bIsPlayerSettlement ? GetTreasuryModifiers(treasuryTaxRateIndex).incomeMultiplier : 1.0f;
                bool collectingIncome = provinces[s.settlementData.provinceID].bToggleCollectIncome;
                int totalSettlementIncome = s.settlementData.baseIncome * treasurySettlementGoldModifier;
                for (int b = 1; b < (int)s.settlementData.buildings.size(); b++) {
                    if (s.settlementData.buildings[b] != BuildingType::None) {
                        const BuildingData* bd = GetBuildingData(s.settlementData.buildings[b]);
                        if (bd) totalSettlementIncome += bd->incomeBonus;
                    }
                }
                std::string incomeStr = std::to_string(collectingIncome ? totalSettlementIncome : 0); // it shows 0 if the bool is true. otherwise it shows the base income for the ui settlement
                TTF_SetTextString(gameStatUIText, incomeStr.c_str(), 0);
                TTF_SetTextColor(gameStatUIText, 180, 230, 100, 255);
                TTF_DrawRendererText(gameStatUIText, cursor, textY + 2.0f);
                int incW = 0, incH = 0;
                TTF_GetTextSize(gameStatUIText, &incW, &incH);
                cursor += incW + 7.f;


                SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
                SDL_RenderLine(renderer, cursor, barY + 3.f, cursor, barY + barH - 3.f);
                cursor += 6.f;

                // public order icon
                int publicOrder = s.settlementData.publicOrder;
                Uint8 poR = publicOrder > 0 ? 80  : (publicOrder < 0 ? 220 : 130);
                Uint8 poG = publicOrder > 0 ? 200 : (publicOrder < 0 ? 50  : 130);
                float poSectionStartX = cursor;

                SDL_FRect poInconRect = {cursor, iconY, iconSize, iconSize};
                float mxPO, myPO;
                SDL_GetMouseState(&mxPO, &myPO);
                float lxPO, lyPO;
                SDL_RenderCoordinatesFromWindow(renderer, mxPO, myPO, &lxPO, &lyPO);
                SDL_FPoint msPO = {lxPO, lyPO};

                SDL_Texture* poTex = (publicOrder > 0) ? gamePublicOrderPositifTexture
                    : (publicOrder < 0) ? gamePublicOrderNegatifTexture
                    : gamePublicOrderNeutralTexture;
                if (poTex) SDL_RenderTexture(renderer, poTex, nullptr, &poInconRect);
                cursor += iconSize + 3.f;

                std::string orderStr = std::to_string(publicOrder);
                TTF_SetTextString(gameStatUIText, orderStr.c_str(), 0);
                TTF_SetTextColor(gameStatUIText, poR, poG, 80, 255);
                TTF_DrawRendererText(gameStatUIText, cursor, textY + 2.f);

                int poTextW = 0, poTextH = 0;
                TTF_GetTextSize(gameStatUIText, &poTextW, &poTextH);

                SDL_FRect poHoverRect = {
                    poSectionStartX,
                    iconY,
                    (cursor + poTextW) - poSectionStartX,
                    iconSize
                    };
                if (SDL_PointInRectFloat(&msPO, &poHoverRect)) {
                    bMouseOnPublicOrderIcon = true;
                    hoveredPublicOrderSettlementIndex = (int)(&s - &settlements[0]);
                    publicOrderTooltipX = lxPO;
                    publicOrderTooltipY = lyPO;
                }

            }
        }
    }
    //UI of the region with their castle/villages when you click on a settlement from that province ID
    void RenderProvinceUI() {
        if (!bHasClickedOnASettlement || selectedSettlementIndex < 0) return;
        bMouseOnRepairIcon = false;//reset
        hoveredRepairBuildingType = BuildingType::None;//reset

        const Settlement& clickedSettlement = settlements[selectedSettlementIndex];
        int provinceID = clickedSettlement.settlementData.provinceID;//name of the province
        const Province& province = provinces[provinceID];

        std::vector<const Settlement*> provinceSettlements;
        for (const auto& s : settlements)
            if (s.settlementData.provinceID == provinceID)provinceSettlements.push_back(&s);

        //TreasuryTaxModifier applied In Ui Province + Season
        Date::Season provinceIncomeSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers provinceIncomeSeasonMod = GetSeasonModifiers(provinceIncomeSeason);
        float treasurySettlementTaxModifier = GetTreasuryModifiers(treasuryTaxRateIndex).incomeMultiplier;

        //Provinces Own Income, Public order and stored Goods amount.
        int incomeTotal = 0;
        int publicOrderTotal = 0;
        int provinceGoodsCapacity = 0;
        //Public order modifier treasury based

        for (auto* s : provinceSettlements) {
    int settlementGlobalIndex = (int)(s - &settlements[0]);

            float worldEventFarmMult = 1.0f, worldEventCommerceMult = 1.0f, worldEventIndustryMult = 1.0f, worldEventReligionMult = 1.0f, worldEventMaritimeMult = 1.0f;
    if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
        if (IsSettlementAffectedByCurrentWorldEvent(*s)) {
            worldEventFarmMult = activeEvent->goldIncomeFarmMultiplier;
            worldEventCommerceMult = activeEvent->goldIncomeCommerceMultiplier;
            worldEventIndustryMult = activeEvent->goldIncomeIndustryMultiplier;
            worldEventReligionMult = activeEvent->goldIncomeReligionMultiplier;
            worldEventMaritimeMult = activeEvent->goldIncomeMaritimeMultiplier;
        }
    }

    //main building
    if (!IsBuildingSlotDamaged(settlementGlobalIndex, 0)) {
    int mainIncome = (int)(s->settlementData.baseIncome * treasurySettlementTaxModifier);
    if (GetTaxCategory(s->settlementData.buildings[0]) == TaxCategory::Farm)
        mainIncome = (int)std::round(mainIncome * provinceIncomeSeasonMod.incomeFarmMultiplier * worldEventFarmMult);
    incomeTotal += mainIncome;
}

    //other buildings
    for (int slot_index = 1; slot_index < (int)s->settlementData.buildings.size(); slot_index++) {
        if (s->settlementData.buildings[slot_index] == BuildingType::None) continue;
        const BuildingData* bd = GetBuildingData(s->settlementData.buildings[slot_index]);
        if (!bd || IsBuildingSlotDamaged(settlementGlobalIndex, slot_index)) continue;

        int incomeBonus = bd->incomeBonus;
        switch (GetTaxCategory(s->settlementData.buildings[slot_index])) {
            case TaxCategory::Farm:      incomeBonus = (int)std::round(incomeBonus * provinceIncomeSeasonMod.incomeFarmMultiplier * worldEventFarmMult); break;
            case TaxCategory::Commerce:  incomeBonus = (int)std::round(incomeBonus * worldEventCommerceMult); break;
            case TaxCategory::Industry:  incomeBonus = (int)std::round(incomeBonus * worldEventIndustryMult); break;
            case TaxCategory::Religious: incomeBonus = (int)std::round(incomeBonus * worldEventReligionMult); break;
            case TaxCategory::Maritime:  incomeBonus = (int)std::round(incomeBonus * worldEventMaritimeMult); break;
            default: break;
        }
        incomeTotal += (int)(incomeBonus * treasurySettlementTaxModifier);
    }

    publicOrderTotal = s->settlementData.publicOrder;
    for (BuildingType bt : s->settlementData.buildings) {
        if (bt == BuildingType::None) continue;
        const BuildingData* bd = GetBuildingData(bt);
        if (bd) provinceGoodsCapacity += bd->resourcesStorage;
    }
}

        //what's inside that region warehouse right now
        //hard coded just for the player
        //now we want it to be for the palyer but also the other factions
        // int provinceGoodsCurrent = 0;
        // if (goodsStoredByProvinceAndType.count(provinceID)) {
        //     for (auto& [type, amount] : goodsStoredByProvinceAndType[provinceID])
        //         provinceGoodsCurrent += amount;
        // }
        const std::unordered_map<int, std::unordered_map<ResourceType, int>>* provinceGoodsMapPtr = nullptr;
        if (province.owner == player.faction) {
            provinceGoodsMapPtr = &goodsStoredByProvinceAndType;
        } else if (AiFactionState* aiState = aiBehaviour.GetState(province.owner)) {
            provinceGoodsMapPtr = &aiState->goodsStoredByProvinceAndType;
        }

        int provinceGoodsCurrent = 0;
        if (provinceGoodsMapPtr && provinceGoodsMapPtr->count(provinceID)) {
            for (auto& [type, amount] : provinceGoodsMapPtr->at(provinceID))
                provinceGoodsCurrent += amount;
        }
        player.perProvinceGoodsStorage = provinceGoodsCapacity;
        player.perProvinceCurrentGoods = provinceGoodsCurrent;

        //breakdown of exactly what's stored here, for the icon+amount rows under "Region Goods Stored"
        std::vector<std::pair<ResourceType,int>> provinceGoodsList;
        if (provinceGoodsMapPtr && provinceGoodsMapPtr->count(provinceID)) {
            for (auto& [type, amount] : provinceGoodsMapPtr->at(provinceID)) {
                if (amount > 0) provinceGoodsList.push_back({type, amount});
            }
        }
        std::sort(provinceGoodsList.begin(), provinceGoodsList.end(),
            [](const auto& a, const auto& b) { return (int)a.first < (int)b.first; });


        //set the color
        SDL_Color factionColor;
        if(province.owner == FactionZone::Knight) {
            factionColor = {255, 215, 0,   255};
        }
        else if (province.owner == FactionZone::Viking) {
            factionColor = {255,0,0,255};
        }
        else if (province.owner == FactionZone::Samurai) {
            factionColor = {0,255, 215,255};
        }
        else {
            factionColor = {150, 150, 150, 255};
        }
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        // LEFT UI PART
        //PROVINCE
        float goodsRowH = 26.f;
        float goodsChipW = 55.f; // fixed slot per icon+number
        float goodsUsableW = 250.f - 40.f;
        int goodsChipsPerRow = std::max(1, (int)(goodsUsableW / goodsChipW));
        int provinceGoodsRowCount = provinceGoodsList.empty()
            ? 1
            : (int)std::ceil((float)provinceGoodsList.size() / goodsChipsPerRow);
        float goodsSectionReservedSpace = 86.f;
        float extraGoodsHeight = std::max(0.f, provinceGoodsRowCount * goodsRowH - goodsSectionReservedSpace);
        float leftW = 250.f, leftH = 380.f + extraGoodsHeight + 68;//size
        float leftX = 0.f, leftY = 1080.f - leftH;//position
        provinceLeftPanelTopY = leftY;

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 210);
        SDL_FRect leftPanel = {leftX, leftY, leftW, leftH};
        SDL_RenderFillRect(renderer, &leftPanel);

        // Title Province Name
        SDL_FRect titleBar = {leftX, leftY, leftW, 40.f};
        if (province.owner == FactionZone::Knight)
            Render9GridTextureTiled(knightIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Viking)
            Render9GridTextureTiled(vikingIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Samurai)
            Render9GridTextureTiled(samuraiIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);

        // Name province
        TTF_SetTextString(gameStatUITitleText, province.name.c_str(), 0);
        TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
        int provinceNameW = 0, provinceNameH = 0;
        TTF_GetTextSize(gameStatUITitleText, &provinceNameW, &provinceNameH);
        TTF_DrawRendererText(gameStatUITitleText,
            titleBar.x + (titleBar.w - provinceNameW) / 2.f,
            titleBar.y + (titleBar.h - provinceNameH) / 2.f);


        // Stats
        float statY = leftY + 55.f;

        // TAXE PROVINCE TITLE
        if (province.owner == FactionZone::Knight) {
            SDL_SetRenderDrawColor(renderer, 60, 40, 20, 200);
        }
        else if (province.owner == FactionZone::Viking) {
            SDL_SetRenderDrawColor(renderer, 60, 20, 20, 200);
        }
        else if (province.owner == FactionZone::Samurai) {
            SDL_SetRenderDrawColor(renderer, 20, 60, 45, 200);
        }
        SDL_FRect taxBar = {leftX + 5.f, statY, leftW - 10.f, 28.f};
        SDL_RenderFillRect(renderer, &taxBar);
        TTF_SetTextString(gameStatUITitleText, "Tax Province", 0);
        TTF_SetTextColor(gameStatUITitleText, 220, 180, 60, 255);
        TTF_DrawRendererText(gameStatUITitleText, leftX + 10.f, statY + 2.f);
        statY += 35.f;

        // income + gold icone
        SDL_SetRenderDrawColor(renderer, 220, 180, 40, 255);
        SDL_FRect incomeIconRect = {leftX + 8.f, statY, 20.f, 20.f};
        SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &incomeIconRect);
        // SDL_RenderFillRect(renderer, &incomeIconRect);
        // SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
        // SDL_RenderRect(renderer, &incomeIconRect);
        TTF_SetTextString(gameStatUIText, "Income", 0);
        TTF_SetTextColor(gameStatUIText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 35.f, statY);
        int displayedIncome = province.bToggleCollectIncome ? incomeTotal : 0;
        TTF_SetTextString(gameStatUIText, std::to_string(displayedIncome).c_str(), 0);
        TTF_SetTextColor(gameStatUIText, 180, 230, 100, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 170.f, statY);
        statY += 34.f;

        //Toggle to tax the settlement. (collect income)
        //rect in gameapp
        toggleTaxIncomeCollect = {leftX + 8.f, statY, 20.f, 20.f};
        if (provinces[provinceID].bToggleCollectIncome) {
            // SDL_SetRenderDrawColor(renderer, 80, 200, 80, 255);  //green
            // SDL_RenderFillRect(renderer, &toggleTaxIncomeCollect);
            // SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            SDL_RenderTexture(renderer, gameToggleTaxSettlementTrue, nullptr, &toggleTaxIncomeCollect);
        } else {
            // SDL_SetRenderDrawColor(renderer, 160, 50, 50, 255); //red
            // SDL_RenderFillRect(renderer, &toggleTaxIncomeCollect);
            // SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            SDL_RenderTexture(renderer, gameToggleTaxSettlementFalse, nullptr, &toggleTaxIncomeCollect);
        }


        TTF_SetTextString(gameStatUIText, "Tax Province", 0);
        TTF_SetTextColor(gameStatUIText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 35.f, statY);


        statY += 34.f;
        // public Order Icon
        Uint8 poR  = publicOrderTotal > 0 ? 80  : (publicOrderTotal < 0 ? 220 : 130);
        Uint8 poG  = publicOrderTotal > 0 ? 200 : (publicOrderTotal < 0 ? 50  : 130);
        Uint8 poB2 = 80;
        SDL_FRect poIconRect = {leftX + 8.f, statY, 20.f, 20.f};
        SDL_Texture* poTex = (publicOrderTotal > 0) ? gamePublicOrderPositifTexture
                           : (publicOrderTotal < 0) ? gamePublicOrderNegatifTexture
                                                    : gamePublicOrderNeutralTexture;
        if (poTex) SDL_RenderTexture(renderer, poTex, nullptr, &poIconRect);
        TTF_SetTextString(gameStatUIText, "Public order", 0);
        TTF_SetTextColor(gameStatUIText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 35.f, statY - 3.f);
        TTF_SetTextString(gameStatUIText, std::to_string(publicOrderTotal).c_str(), 0);
        TTF_SetTextColor(gameStatUIText, poR, poG, poB2, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 170.f, statY);
        statY += 34.f;

        // Capital
        TTF_SetTextString(gameStatUIText, "Capital:", 0);
        TTF_SetTextColor(gameStatUIText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 28.f, statY);
        TTF_SetTextString(gameStatUIText, province.isCapital ? "Yes" : "No", 0);
        TTF_SetTextColor(gameStatUIText, 255, 215, 0, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 170.f, statY);
        statY += 34.f;
        //Food Per settlements stock
        if (province.owner == FactionZone::Knight) {
            SDL_SetRenderDrawColor(renderer, 60, 40, 20, 200);
        }
        else if (province.owner == FactionZone::Viking) {
            SDL_SetRenderDrawColor(renderer, 60, 20, 20, 200);
        }
        else if (province.owner == FactionZone::Samurai) {
            SDL_SetRenderDrawColor(renderer, 20, 60, 45, 200);
        }
        SDL_FRect foodStoragePerProvinceBar = {leftX + 5.f, statY, leftW - 10.f, 28.f};
        SDL_RenderFillRect(renderer, &foodStoragePerProvinceBar);
        TTF_SetTextString(gameStatUITitleText, "Region Food Stored", 0);
        TTF_SetTextColor(gameStatUITitleText, 160, 160, 160, 255);
        TTF_DrawRendererText(gameStatUITitleText, leftX + 5.f, statY + 2.f);
        statY += 34.f;
        //Province Food
        int provinceFoodCurrent  = foodStoredByProvince.count(provinceID) ? foodStoredByProvince[provinceID] : 0;
        int provinceFoodCapacity = foodStorageCapacityByProvince.count(provinceID) ? foodStorageCapacityByProvince[provinceID] : 0;
        SDL_FRect foodStorageIcon = {leftX + 75.f, statY, 28.f, 28.f};
        SDL_RenderTexture(renderer, gameFoodStorageUiIcon, nullptr, &foodStorageIcon);
        std::string perProvinceFoodStockStr = std::to_string(provinceFoodCurrent) + "/" + std::to_string(provinceFoodCapacity);
        TTF_SetTextString(gameStatUIText, perProvinceFoodStockStr.c_str(), 0);
        TTF_SetTextColor(gameStatUIText,
            provinceFoodCurrent >= 0 ? 255 : 220,
            provinceFoodCurrent >= 0 ? 255 : 60,
            provinceFoodCurrent >= 0 ? 255 : 60, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 105.f, statY + 5.f);
        statY += 34.f;


        //Goods Per settlements stock
        if (province.owner == FactionZone::Knight) {
            SDL_SetRenderDrawColor(renderer, 60, 40, 20, 200);
        }
        else if (province.owner == FactionZone::Viking) {
            SDL_SetRenderDrawColor(renderer, 60, 20, 20, 200);
        }
        else if (province.owner == FactionZone::Samurai) {
            SDL_SetRenderDrawColor(renderer, 20, 60, 45, 200);
        }
        SDL_FRect goodsStoragePerProvinceBar = {leftX + 5.f, statY, leftW - 10.f, 28.f};
        SDL_RenderFillRect(renderer, &goodsStoragePerProvinceBar);
        TTF_SetTextString(gameStatUITitleText, "Region Goods Stored", 0);
        TTF_SetTextColor(gameStatUITitleText, 160, 160, 160, 255);
        TTF_DrawRendererText(gameStatUITitleText, leftX + 5.f, statY + 2.f);
        statY += 34.f;
        //Province Goods
        SDL_FRect goodsStorageIcon = {leftX + 75.f, statY, 28.f, 28.f};
        SDL_RenderTexture(renderer, gameGoodsStorageUiIcon, nullptr, &goodsStorageIcon);
        //per province stock
        std::string perProvinceStockStr = std::to_string(player.perProvinceCurrentGoods) + "/" + std::to_string(player.perProvinceGoodsStorage);
        TTF_SetTextString(gameStatUIText, perProvinceStockStr.c_str(), 0);
        TTF_SetTextColor(gameStatUIText, 255, 255, 255, 255);
        TTF_DrawRendererText(gameStatUIText, leftX + 105.f, statY + 5.f);
        statY += 34.f;
        //Icon of the icon being added + the number
        if (provinceGoodsList.empty()) {
            TTF_SetTextString(gameStatUIText, "No goods stored here.", 0);
            TTF_SetTextColor(gameStatUIText, 140, 140, 140, 255);
            TTF_DrawRendererText(gameStatUIText, leftX + 20.f, statY + 3.f);
            statY += goodsRowH;
        } else {
            float chipCursorX = leftX + 20.f;
            float chipCursorY = statY;
            int chipsInRow = 0;
            for (auto& [goodsType, goodsAmount] : provinceGoodsList) {
                if (chipsInRow >= goodsChipsPerRow) {
                    chipCursorX = leftX + 20.f;
                    chipCursorY += goodsRowH;
                    chipsInRow = 0;
                }

                SDL_Texture* goodsIcon = GetResourceTypeIcon(goodsType);
                SDL_FRect chipIconRect = {chipCursorX, chipCursorY, 20.f, 20.f};
                if (goodsIcon) SDL_RenderTexture(renderer, goodsIcon, nullptr, &chipIconRect);

                TTF_SetTextString(gameStatUIText, std::to_string(goodsAmount).c_str(), 0);
                TTF_SetTextColor(gameStatUIText, 180, 230, 100, 255);
                TTF_DrawRendererText(gameStatUIText, chipCursorX + 24.f, chipCursorY + 2.f);

                chipCursorX += goodsChipW;
                chipsInRow++;
            }
            chipCursorY += goodsRowH;
            statY = chipCursorY;
        }




        //Province UI Different Buttons (buildings, garrison, All buildings, recruit a lord, recruit a hero)
        //Render those Buttons
        RenderBoutons(provinceButtonUIBuilding, nullptr,40,40,40,100);
        SDL_RenderTexture(renderer,provinceTextureUIBuilding,nullptr,&provinceButtonUIBuilding);
        RenderBoutons(provinceButtonUIGarrison, nullptr,40,40,40,100);
        SDL_RenderTexture(renderer,provinceTextureUIGarrison,nullptr,&provinceButtonUIGarrison);

//Everything lear each frame
        availableSlotRects.clear();
        availableSlotInfo.clear();
        pendingSlotInfo.clear();
        pendingSlotRects.clear();
        destroyButtonRects.clear();
        repairButtonRects.clear();
        cancelDestroyButtonRects.clear();
        beingRepairedSlotRects.clear();

        //-> BOTTOM UI PANNEL <-
        int   count = (int)provinceSettlements.size();
        float cardW = 280.f;
        float cardH = 200.f;
        float cardGap = 16.f;
        float totalW = count * cardW + (count - 1) * cardGap;
        float startX = (1920.f - totalW) / 2.f;
        float panelY = 1080.f - cardH - 65.f;
        //clear mainBuildingSlot before the for
        mainBuildingSlotRects.clear();
        mainBuildingSlotRects.resize(count, {0,0,0,0});
        for (int i = 0; i < count; i++) {
            const Settlement* s = provinceSettlements[i];
            bool isSelected = (s == &clickedSettlement);

            float cx = startX + i * (cardW + cardGap);

            // Fond carte
            SDL_SetRenderDrawColor(renderer, isSelected ? 40 : 25, isSelected ? 40 : 25, isSelected ? 40 : 25, 220);
            SDL_FRect card = {cx, panelY, cardW, cardH};
            SDL_RenderFillRect(renderer, &card);

            // Border
            if (isSelected)
                SDL_SetRenderDrawColor(renderer, factionColor.r, factionColor.g, factionColor.b, 255);
            else
                SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderRect(renderer, &card);

            // title of each settlement UI changes the color
            SDL_Color typeColor;
            std::string typeName;
            if (s->settlementData.type == SettlementType::Capital) {
                if (province.owner == FactionZone::Knight) {
                    typeColor = {255,215,  0,255}; typeName = "Capital";
                }
                else if (province.owner == FactionZone::Samurai) {
                    typeColor = {0,255, 215,255}; typeName = "Capital";
                }
                else if (province.owner == FactionZone::Viking) {
                    typeColor = {255,0,0,255}; typeName = "Capital";
                }
            }
            else if (s->settlementData.type == SettlementType::Castle) {
                if (province.owner == FactionZone::Knight) {
                    typeColor = {255,215,0,255}; typeName = "Castle";
                }
                else if (province.owner == FactionZone::Samurai) {
                    typeColor = {0,255, 215,255}; typeName = "Castle";
                }
                else if (province.owner == FactionZone::Viking) {
                    typeColor = {255,0,0,255}; typeName = "Castle";
                }
            }
            else if (s->settlementData.type == SettlementType::Village) {
                if (province.owner == FactionZone::Knight) {
                    typeColor = {255,215,0,255}; typeName = "Village";
                }
                else if (province.owner == FactionZone::Samurai) {
                    typeColor = {0,255, 215,255}; typeName = "Village";
                }
                else if (province.owner == FactionZone::Viking) {
                    typeColor = {255,0,0,255}; typeName = "Village";
                }
            }

            SDL_SetRenderDrawColor(renderer, typeColor.r/3, typeColor.g/3, typeColor.b/3, 200);
            SDL_FRect cardTitle = {cx, panelY, cardW, 38.f};
            SDL_RenderFillRect(renderer, &cardTitle);

            // Icon
            SDL_SetRenderDrawColor(renderer, typeColor.r, typeColor.g, typeColor.b, 255);
            SDL_FRect icon = {cx + 10.f, panelY + 10.f, 18.f, 18.f};
            SDL_RenderFillRect(renderer, &icon);
            //each settlement Title -> now centered
            TTF_SetTextString(gameStatUITitleText, s->settlementData.cityName.c_str(), 0);
            TTF_SetTextColor(gameStatUITitleText, 230, 230, 230, 255);
            int settlementNameW = 0, settlementNameH = 0;
            TTF_GetTextSize(gameStatUITitleText, &settlementNameW, &settlementNameH);
            TTF_DrawRendererText(gameStatUITitleText,cardTitle.x + (cardTitle.w - settlementNameW) / 2.f,cardTitle.y + (cardTitle.h - settlementNameH) / 2.f);

            // building slots
            if (bButtonUIBuildingIsPressed) {
                float slotSize = 60.f;
                float slotGap  = 6.f;
                int cols = 0;
                if (s->settlementData.type == SettlementType::Village) cols = 2;
                else if (s->settlementData.type == SettlementType::Castle)  cols = 3;
                else if (s->settlementData.type == SettlementType::Capital) cols = 4;

                float gridW      = cols * slotSize + (cols - 1) * slotGap;
                float slotStartX = cx + (cardW - gridW) / 2.f;
                float row0Y      = panelY + cardH - (slotSize * 2 + slotGap) - 12.f;
                float row1Y      = row0Y + slotSize + slotGap;


                for (int b = 0; b < (int)s->settlementData.buildings.size(); b++) {
                    BuildingType buildingType = s->settlementData.buildings[b];

                    int col = b % cols;
                    int row = b / cols;

                    float sx = slotStartX + col * (slotSize + slotGap);
                    float sy = (row == 0) ? row0Y : row1Y;

                    // unique building per faction
                    //slot 0
                    if (b == 0) {
                        if (province.owner == FactionZone::Knight)
                            SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
                        else if (province.owner == FactionZone::Viking)
                            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
                        else if (province.owner == FactionZone::Samurai)
                            SDL_SetRenderDrawColor(renderer, 0, 200, 160, 255);
                        else
                            SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);

                    } else {

                        // capital start with 2 buildings available instead of 1
                        bool built = (buildingType != BuildingType::None);
                        int tier = s->settlementData.settlementTier;

                        int slotThreshold = tier;
                        if (s->settlementData.type == SettlementType::Capital) slotThreshold = tier + 1;

                        if (b <= slotThreshold) {
                            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255); // available

                        } else {
                            SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);  // not available
                        }

                    }

                    SDL_FRect slot = {sx, sy, slotSize, slotSize};
                    SDL_RenderFillRect(renderer, &slot);

                    //Main settlement (0)
                    if (b == 0) {
                        int gsi = (int)(s - &settlements[0]);
                        bool markedForDemolitionMain = buildingsMarkedDestroyed.count(gsi * 100 + 0) > 0;
                        // Texture
                        int tierToRender = s->settlementData.bBuidingUnderConstruction? s->settlementData.pendingTier: s->settlementData.settlementTier;
                        SDL_Texture* tex = GetSettlementBuildingUpgradeTexture(province.owner, s->settlementData.type, tierToRender);
                        if (tex) SDL_RenderTexture(renderer, tex, nullptr, &slot);

                        std::string tierStr = "T" + std::to_string(s->settlementData.settlementTier);
                        TTF_SetTextString(gameStatUIText, tierStr.c_str(), 0);
                        TTF_SetTextColor(gameStatUIText, 255, 255, 255, 255);
                        TTF_DrawRendererText(gameStatUIText, sx + 4.f, sy + 4.f);

                        int maxTierCheck = 3;
                        if (s->settlementData.type == SettlementType::Castle)  maxTierCheck = 5;
                        if (s->settlementData.type == SettlementType::Capital) maxTierCheck = 5;

                        //if not full tier than the hammer shows
                        BuildingType mainBuilding = s->settlementData.buildings[0];
                        int upgradeCost = player.GetUpgradeCost(s->settlementData.settlementTier, mainBuilding);
                        if (provinces[s->settlementData.provinceID].owner == player.faction) {
                        if (s->settlementData.settlementTier < maxTierCheck && hammerUIBuildingUpgradeTexture && player.currentGold  >= upgradeCost && s->settlementData.bBuidingUnderConstruction == false && !IsBuildingSlotDamaged(gsi, 0) && !markedForDemolitionMain) {                                SDL_FRect hammerRect = { sx + slotSize - 30.f, sy + 4.f, 35.f, 35.f };
                                SDL_RenderTexture(renderer, hammerUIBuildingUpgradeTexture, nullptr, &hammerRect);
                            }
                        }
                        // turn green to show the building is being upgraded
                        if (s->settlementData.bBuidingUnderConstruction) {
                            SDL_FRect baseTurnConstructionRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                            SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
                            SDL_RenderFillRect(renderer, &baseTurnConstructionRect);

                            // the number of Turn remaining before the construction is finished
                            std::string turnRemainingString = std::to_string(s->settlementData.constructionTime);
                            TTF_SetTextString(gameBuildingConstructionTimeText, turnRemainingString.c_str(), 0);
                            TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);

                            //for main buildings beeing able to refound a pending upgrade
                            pendingSlotRects.push_back(slot);
                            pendingSlotInfo.push_back({i,0});
                        }
                    //Damage and repair for the  main Building
                       {
                            bool awaitingPayment = IsBuildingSlotAwaitingPayment(gsi, 0);
                            bool beingRepaired = IsBuildingSlotBeingRepaired(gsi, 0);

                            if (beingRepaired) {
                                SDL_FRect repairingRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                                SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
                                SDL_RenderFillRect(renderer, &repairingRect);
                                std::string turnsLeftStr = std::to_string(buildingsBeingRepaired[gsi * 100]);
                                TTF_SetTextString(gameBuildingConstructionTimeText, turnsLeftStr.c_str(), 0);
                                TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);
                                beingRepairedSlotRects.push_back({slot, {i, 0}});
                            }
                            else if (awaitingPayment) {
                                if (gameBuildingDamagedIconUi) SDL_RenderTexture(renderer, gameBuildingDamagedIconUi, nullptr, &slot);

                                int repairTimer = buildingDamageRepairTimer[gsi * 100];
                                float repairProgress = std::clamp((6.f - (float)repairTimer) / 6.f, 0.f, 1.f);
                                float barW = 5.f, insetH = slotSize - 4.f;
                                SDL_FRect vBarBg = {sx + 2.f, sy + 2.f, barW, insetH};
                                SDL_SetRenderDrawColor(renderer, 40, 15, 15, 230);
                                SDL_RenderFillRect(renderer, &vBarBg);
                                float filledH = insetH * repairProgress;
                                SDL_FRect vBarFill = {sx + 2.f, sy + 2.f + (insetH - filledH), barW, filledH};
                                SDL_SetRenderDrawColor(renderer, 80, 210, 80, 255);
                                SDL_RenderFillRect(renderer, &vBarFill);
                                SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
                                SDL_RenderRect(renderer, &vBarBg);
                            }
                        }

                        //Marked for demolition || same red overlay and click to cancel as other slots.
                        if (markedForDemolitionMain) {
                            SDL_FRect destructionRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                            SDL_SetRenderDrawColor(renderer, 220, 60, 60, 255);
                            SDL_RenderFillRect(renderer, &destructionRect);
                            std::string destroyTurnStr = std::to_string(buildingsMarkedDestroyed[gsi * 100]);
                            TTF_SetTextString(gameBuildingConstructionTimeText, destroyTurnStr.c_str(), 0);
                            TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);

                            cancelDestroyButtonRects.push_back({slot, {i, 0}});
                        }

                        mainBuildingSlotRects[i] = slot;
                        //which card is the mouse on
                        float mx, my;
                        SDL_GetMouseState(&mx, &my);
                        float lx, ly;
                        SDL_RenderCoordinatesFromWindow(renderer, mx, my, &lx, &ly);
                        SDL_FPoint mousePt = {lx, ly};
                        SDL_FRect slotCheck = {sx, sy, slotSize, slotSize};
                        if (SDL_PointInRectFloat(&mousePt, &slotCheck)) {
                            hoveredCardIndex = i;
                        }
                    }
                    else {
                        int tier = s->settlementData.settlementTier;
                        int slotThreshold = tier;
                        if (s->settlementData.type == SettlementType::Capital) {
                            slotThreshold = tier + 1; // capital start with 2 tier
                        }
                        bool slotAvailable = (b <= slotThreshold);
                        bool hasBuilding = (buildingType != BuildingType::None);

                        if (hasBuilding) {
                            SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
                            SDL_RenderFillRect(renderer, &slot);

                            bool upgradePending = (s->settlementData.pendingBuildings[b] != BuildingType::None);
                            int globalSettlementIndex = (int)(s - &settlements[0]);
                            int destroyKey = globalSettlementIndex * 100 + b;
                            bool markedForDestruction = buildingsMarkedDestroyed.count(destroyKey) > 0;
                            // Render T2 if in construction, else T1
                            SDL_Texture* textureToRender = upgradePending
                                ? GetBuildingTexture(s->settlementData.pendingBuildings[b])
                                : GetBuildingTexture(buildingType);
                            if (textureToRender) SDL_RenderTexture(renderer, textureToRender, nullptr, &slot);

                            const BuildingData* bd = GetBuildingData(buildingType);
                            if (bd) {
                                std::string tierStr = "T" + std::to_string(bd->Tier);
                                TTF_SetTextString(gameStatUIText, tierStr.c_str(), 0);
                                TTF_SetTextColor(gameStatUIText, 255, 255, 255, 255);
                                TTF_DrawRendererText(gameStatUIText, sx + 4.f, sy + 4.f);

                                if (upgradePending) {
                                    SDL_FRect constructionRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                                    SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
                                    SDL_RenderFillRect(renderer, &constructionRect);
                                    std::string turnStr = std::to_string(s->settlementData.slotConstructionTimes[b]);
                                    TTF_SetTextString(gameBuildingConstructionTimeText, turnStr.c_str(), 0);
                                    TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);
                                    pendingSlotRects.push_back(slot);
                                    pendingSlotInfo.push_back({i, b});
                                } else {
                                    bool thisSlotDamaged = IsBuildingSlotDamaged(globalSettlementIndex, b);
                                    if (!markedForDestruction && provinces[s->settlementData.provinceID].owner == player.faction) {
                                        // Hammer only if there's a next tier, tier's unlocked, affordable, and not damaged
                                        if (bd->upgradesTo != BuildingType::None) {
                                            const BuildingData* nextBd = GetBuildingData(bd->upgradesTo);
                                            if (nextBd) {
                                                bool tierUnlocked = (nextBd->Tier <= s->settlementData.settlementTier);
                                                if (tierUnlocked && player.currentGold >= nextBd->cost && hammerUIBuildingUpgradeTexture && !thisSlotDamaged) {
                                                    SDL_FRect hammerRect = { sx + slotSize - 30.f, sy + 4.f, 35.f, 35.f };
                                                    SDL_RenderTexture(renderer, hammerUIBuildingUpgradeTexture, nullptr, &hammerRect);
                                                }
                                            }
                                        }
                                        // Always register the slot even at max tier, even damaged — so the
                                        // destroy/repair popup stays reachable regardless of upgrade state.
                                        availableSlotRects.push_back(slot);
                                        availableSlotInfo.push_back({i, b});
                                    }
                                }
                                //To check a building name and what they do even if it's not upgradable yet.
                                float mxCheck, myCheck;
                                SDL_GetMouseState(&mxCheck, &myCheck);
                                float lxCheck, lyCheck;
                                SDL_RenderCoordinatesFromWindow(renderer, mxCheck, myCheck, &lxCheck, &lyCheck);
                                SDL_FPoint mpCheck = {lxCheck, lyCheck};
                                if (SDL_PointInRectFloat(&mpCheck, &slot) && categoryEvolutionPopupRect.w <= 0) {
                                    // if upgrade pending, show the current [ending building being constructed.
                                    bool upgPend = (s->settlementData.pendingBuildings[b] != BuildingType::None);
                                    hoveredCategoryBuildingType = upgPend
                                        ? s->settlementData.pendingBuildings[b]
                                        : buildingType;
                                }
                                //If its a port slot and in position 2 (0-1) then this building cant be destroyed
                                bool isPermanentSlot = (b == 1 && (s->bIsPort || s->bIsIronMine || s->bIsGoldMine || s->bIsCopperMine || s->bIsSilverMine || s->bIsTinMine || s->bIsLumberMine || s->bIsSheepPasture));
                                {
                                    int gsi = (int)(s - &settlements[0]);
                                    bool awaitingPayment = IsBuildingSlotAwaitingPayment(gsi, b);
                                    bool beingRepaired = IsBuildingSlotBeingRepaired(gsi, b);

                                    if (beingRepaired && !markedForDestruction) {
                                        SDL_FRect repairingRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                                        SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
                                        SDL_RenderFillRect(renderer, &repairingRect);
                                        std::string turnsLeftStr = std::to_string(buildingsBeingRepaired[gsi * 100 + b]);
                                        TTF_SetTextString(gameBuildingConstructionTimeText, turnsLeftStr.c_str(), 0);
                                        TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);
                                        beingRepairedSlotRects.push_back({slot, {i, b}});
                                    }
                                    else if (awaitingPayment && !markedForDestruction) {
                                        if (gameBuildingDamagedIconUi) SDL_RenderTexture(renderer, gameBuildingDamagedIconUi, nullptr, &slot);

                                        int repairTimer = buildingDamageRepairTimer[gsi * 100 + b];
                                        float repairProgress = std::clamp((6.f - (float)repairTimer) / 6.f, 0.f, 1.f);
                                        float barW = 5.f, insetH = slotSize - 4.f;
                                        SDL_FRect vBarBg = {sx + 2.f, sy + 2.f, barW, insetH};
                                        SDL_SetRenderDrawColor(renderer, 40, 15, 15, 230);
                                        SDL_RenderFillRect(renderer, &vBarBg);
                                        float filledH = insetH * repairProgress;
                                        SDL_FRect vBarFill = {sx + 2.f, sy + 2.f + (insetH - filledH), barW, filledH};
                                        SDL_SetRenderDrawColor(renderer, 80, 210, 80, 255);
                                        SDL_RenderFillRect(renderer, &vBarFill);
                                        SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
                                        SDL_RenderRect(renderer, &vBarBg);
                                    }
                                }


                                // Destroyed Building section
                                if (markedForDestruction) {
                                    // Red overlay while the building is being torn down
                                    SDL_FRect destructionRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                                    SDL_SetRenderDrawColor(renderer, 220, 60, 60, 255);
                                    SDL_RenderFillRect(renderer, &destructionRect);
                                    std::string destroyTurnStr = std::to_string(buildingsMarkedDestroyed[destroyKey]);
                                    TTF_SetTextString(gameBuildingConstructionTimeText, destroyTurnStr.c_str(), 0);
                                    TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);

                                    //whole slot can be clicked to cancel the destruction
                                    cancelDestroyButtonRects.push_back({slot, {i, b}});
                                }

                            }
                        }
                        else if (slotAvailable && s->settlementData.pendingBuildings[b] == BuildingType::None) {
                            if (province.owner == FactionZone::Knight)
                                SDL_RenderTexture(renderer, gameAvailableSlotKnight, nullptr, &slot);
                            else if (province.owner == FactionZone::Viking)
                                SDL_RenderTexture(renderer, gameAvailableSlotViking, nullptr, &slot);
                            else if (province.owner == FactionZone::Samurai)
                                SDL_RenderTexture(renderer, gameAvailableSlotSamurai, nullptr, &slot);

                            // Only register it as hoverable/clickable if its the settlement
                            if (province.owner == player.faction) {
                                availableSlotRects.push_back(slot);
                                availableSlotInfo.push_back({i, b});
                            }
                        }
                        else if (slotAvailable && s->settlementData.pendingBuildings[b] != BuildingType::None) {
                            // Texture pending building
                            SDL_Texture* pendingTex = GetBuildingTexture(s->settlementData.pendingBuildings[b]);
                            if (pendingTex) SDL_RenderTexture(renderer, pendingTex, nullptr, &slot);

                            // small rect to construct
                            SDL_FRect constructionRect = {sx + 8.f, sy + 20.f, slotSize - 15.f, slotSize - 40.f};
                            SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255);
                            SDL_RenderFillRect(renderer, &constructionRect);

                            // the turn amount before completion
                            std::string turnStr = std::to_string(s->settlementData.slotConstructionTimes[b]);
                            TTF_SetTextString(gameBuildingConstructionTimeText, turnStr.c_str(), 0);
                            TTF_DrawRendererText(gameBuildingConstructionTimeText, sx + 25.f, sy + 20.f);
                            //to fix the pending bug
                            pendingSlotRects.push_back(slot);
                            pendingSlotInfo.push_back({i, b});
                        }
                        else {
                            // Not Available Slot
                            if (province.owner == FactionZone::Knight)
                                SDL_RenderTexture(renderer, gameNotAvailableSlotKnight, nullptr, &slot);
                            else if (province.owner == FactionZone::Viking)
                                SDL_RenderTexture(renderer, gameNotAvailableSlotViking, nullptr, &slot);
                            else if (province.owner == FactionZone::Samurai)
                                SDL_RenderTexture(renderer, gameNotAvailableSlotSamurai, nullptr, &slot);
                        }
                    }
                }
            }
        }
        // Title bottomProvince Title
        float middleTitlePositionX = 835.f;
        float middleTitlePositionY = 770.f;

        SDL_FRect titleBottomBar = {middleTitlePositionX, middleTitlePositionY, 250.f, 40.f};
        if (province.owner == FactionZone::Knight)
            Render9GridTextureTiled(knightIndicatorLeftPanelTexture, titleBottomBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Viking)
            Render9GridTextureTiled(vikingIndicatorLeftPanelTexture, titleBottomBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Samurai)
            Render9GridTextureTiled(samuraiIndicatorLeftPanelTexture, titleBottomBar, 16.f, 1.3f, 255);


        // Name province for bottomProvince Title
        TTF_SetTextString(gameStatUITitleText, province.name.c_str(), 0);
        TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
        int bottomProvinceNameW = 0, bottomProvinceNameH = 0;
        TTF_GetTextSize(gameStatUITitleText, &bottomProvinceNameW, &bottomProvinceNameH);
        TTF_DrawRendererText(gameStatUITitleText,titleBottomBar.x + (titleBottomBar.w - bottomProvinceNameW) / 2.f,titleBottomBar.y + (titleBottomBar.h - bottomProvinceNameH) / 2.f);

        // Restore
        TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);


        //render of the Popup for the general Buildings
        //just to get mouse position
        float mouseX;
        float mouseY;
        SDL_GetMouseState (&mouseX, &mouseY);
        float lenghtX, lenghtY;
        SDL_RenderCoordinatesFromWindow(renderer, mouseX, mouseY, &lenghtX, &lenghtY);
        SDL_FPoint mousePt = {lenghtX, lenghtY};

        bool previousUpgradableState = hoveredBuildingSlotUpgradable;
        hoveredAvailableSlot = -1;
        hoveredAvailableBuilding = -1;
        hoveredBuildingSlotUpgradable = false;

        //to not let a upgradable slot take the priority over the one building that is trying to be upgraded/constructed
        SDL_FRect expandedCatPopup = categoryButtonsPopupRect;
        expandedCatPopup.h += 10.f;
        bool mouseInCategoryButtons = categoryButtonsPopupRect.w > 0
                                      && SDL_PointInRectFloat(&mousePt, &expandedCatPopup);
        if (!mouseInCategoryButtons) {
            for (int s = 0; s < (int)availableSlotRects.size(); s++) {
                if (SDL_PointInRectFloat(&mousePt, &availableSlotRects[s])){
                    hoveredAvailableBuilding = availableSlotInfo[s].first;
                    hoveredAvailableSlot = availableSlotInfo[s].second;
                    hoveredAvailableSlotRect = availableSlotRects[s];
                    hoveredCardIndex = availableSlotInfo[s].first;
                    categoryPopupCardIndex = hoveredCardIndex;
                    buildMenuSlotIndex = hoveredAvailableSlot;

                    // verifie if slot with existing building
                    std::vector<const Settlement*> provSCheck;
                    for (const auto& st : settlements)
                        if (st.settlementData.provinceID == provinceID) provSCheck.push_back(&st);
                    if (hoveredCardIndex < (int)provSCheck.size()) {
                        BuildingType existing = provSCheck[hoveredCardIndex]->settlementData.buildings[buildMenuSlotIndex];
                        if (existing != BuildingType::None) {
                            hoveredBuildingSlotUpgradable = true;
                            hoveredBuildingCategoryIndex = (int)GetBuildingCategory(existing);
                            BuildingType root = existing;
                            const auto& db = GetBuildingDatabase();
                            bool found = true;
                            while (found) {
                                found = false;
                                for (const auto& [key, val] : db) {
                                    if (val.upgradesTo == root) { root = key; found = true; break; }
                                }
                            }
                            hoveredCategoryBuildingType = root;
                            upgradableSlotRootBuilding = root;
                        }
                    }
                }
            }
        }
        //if mouse on popupEvolution, keep the current state
        SDL_FRect expandedEvolKeep = categoryEvolutionPopupRect;
        expandedEvolKeep.h += 20.f;
        if (hoveredAvailableSlot < 0 && previousUpgradableState &&
            categoryEvolutionPopupRect.w > 0 &&
            SDL_PointInRectFloat(&mousePt, &expandedEvolKeep)) {
            hoveredBuildingSlotUpgradable = true;
            }

        // To keep the popup of the constructions
        if (hoveredAvailableSlot < 0) {
            SDL_FRect expandedPopup = categoryButtonsPopupRect;
            expandedPopup.h += 10.f;

            // For an upgradable slot, only the evolution popup keep his state open
            bool bInBuildingCategoryButtons = !previousUpgradableState && categoryButtonsPopupRect.w > 0 && SDL_PointInRectFloat(&mousePt, &expandedPopup);
            SDL_FRect expandedEvolution = categoryEvolutionPopupRect;
            expandedEvolution.h += 20.f; // cover the gap between evolution popup and building categoriesButtons
            bool bInBuildingEvolitionButtons = categoryEvolutionPopupRect.w > 0 && SDL_PointInRectFloat(&mousePt, &expandedEvolution);
            if (bInBuildingCategoryButtons || bInBuildingEvolitionButtons) {
                hoveredAvailableSlot = 0; // keep popup open

                if (bInBuildingEvolitionButtons && previousUpgradableState) {
                    hoveredBuildingSlotUpgradable = true;
                }
            } else {
                categoryButtonsPopupRect = {0.f, 0.f, 0.f, 0.f}; // reset the rect
                categoryEvolutionPopupRect = {0.f,0.f,0.f,0.f};
                hoveredBuildingCategoryIndex = -1;
                upgradableSlotRootBuilding = BuildingType::None;
            }
        }

        // ~ Buildings Categories ~
        //military, Adv military, Defence, Economy, Religion,
        if (hoveredAvailableSlot >=0) {
            //const char* categoryNames[] = {"Mil", "Adv", "Def", "Eco","Industry", "Rel"};
            SDL_Color categoryColors[] = {
                {255, 26,  26,  255},
                {93, 23,  255,  255},
                {255,  255,  23, 255},
                {0, 131, 57,  255},
                {130, 130, 130, 255},
                {152, 0,  198, 255},
            };
            float buttonW = 65.f;
            float buttonH = 65.f;
            float buttonGap = 4.f;
            float totalButtonW = 6 * buttonW + 5 * buttonGap;
            float buttonStartX = hoveredAvailableSlotRect.x + (hoveredAvailableSlotRect.w - totalButtonW) / 2.f;
            float buttonY = hoveredAvailableSlotRect.y - buttonH - 6.f;

            //The rect of the buttons category
            categoryButtonsPopupRect = {buttonStartX, buttonY, totalButtonW, buttonW};
            SDL_FRect expandedEvolCheck = categoryEvolutionPopupRect;
            expandedEvolCheck.h += 20.f; // cover the gap that stop the buttons
            bool mouseOnEvolutionPopup = categoryEvolutionPopupRect.w > 0 && SDL_PointInRectFloat(&mousePt, &expandedEvolCheck);

            if (!hoveredBuildingSlotUpgradable) {
                for (int k = 0; k < 6; k++) {
                    SDL_FRect buttonsRect = {buttonStartX + k * (buttonW + buttonGap), buttonY, buttonW, buttonH};
                    //font de la couleur
                    SDL_SetRenderDrawColor(renderer, categoryColors[k].r, categoryColors[k].g, categoryColors[k].b, 200);
                    SDL_RenderFillRect(renderer, &buttonsRect);
                    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
                    SDL_RenderRect(renderer, &buttonsRect);

                    //render textures based of faction culture instead of text
                    if (province.owner == FactionZone::Knight) {
                        if (k == 0) SDL_RenderTexture(renderer, gameBuildingTypesGroupingMilitaryKnight, nullptr, &buttonsRect);
                        else if (k == 1) SDL_RenderTexture(renderer, gameBuildingTypesGroupingAdvMilitaryKnight, nullptr, &buttonsRect);
                        else if (k == 2) SDL_RenderTexture(renderer, gameBuildingTypesGroupingDefenceKnight, nullptr, &buttonsRect);
                        else if (k == 3) SDL_RenderTexture(renderer, gameBuildingTypesGroupingEconomyKnight, nullptr, &buttonsRect);
                        else if (k == 4) SDL_RenderTexture(renderer, gameBuildingTypesGroupingIndustryKnight, nullptr, &buttonsRect);
                        else if (k == 5) SDL_RenderTexture(renderer, gameBuildingTypesGroupingReligionKnight, nullptr, &buttonsRect);
                    }
                    else if (province.owner == FactionZone::Viking) {
                        if (k == 0) SDL_RenderTexture(renderer, gameBuildingTypesGroupingMilitaryViking, nullptr, &buttonsRect);
                        else if (k == 1) SDL_RenderTexture(renderer, gameBuildingTypesGroupingAdvMilitaryViking, nullptr, &buttonsRect);
                        else if (k == 2) SDL_RenderTexture(renderer, gameBuildingTypesGroupingDefenceViking, nullptr, &buttonsRect);
                        else if (k == 3) SDL_RenderTexture(renderer, gameBuildingTypesGroupingEconomyViking, nullptr, &buttonsRect);
                        else if (k == 4) SDL_RenderTexture(renderer, gameBuildingTypesGroupingIndustryViking, nullptr, &buttonsRect);
                        else if (k == 5) SDL_RenderTexture(renderer, gameBuildingTypesGroupingReligionViking, nullptr, &buttonsRect);
                    }
                    else if (province.owner == FactionZone::Samurai) {
                        if (k == 0) SDL_RenderTexture(renderer, gameBuildingTypesGroupingMilitarySamurai, nullptr, &buttonsRect);
                        else if (k == 1) SDL_RenderTexture(renderer, gameBuildingTypesGroupingAdvMilitarySamurai, nullptr, &buttonsRect);
                        else if (k == 2) SDL_RenderTexture(renderer, gameBuildingTypesGroupingDefenceSamurai, nullptr, &buttonsRect);
                        else if (k == 3) SDL_RenderTexture(renderer, gameBuildingTypesGroupingEconomySamurai, nullptr, &buttonsRect);
                        else if (k == 4) SDL_RenderTexture(renderer, gameBuildingTypesGroupingIndustrySamurai, nullptr, &buttonsRect);
                        else if (k == 5) SDL_RenderTexture(renderer, gameBuildingTypesGroupingReligionSamurai, nullptr, &buttonsRect);
                    }

                    // //TTF_SetTextString(gameStatUIText, categoryNames[k], 0);
                    // TTF_SetTextColor(gameStatUIText, 255, 255, 255, 255);
                    // int tw = 0, th = 0;
                    // TTF_GetTextSize(gameStatUIText, &tw, &th);
                    // TTF_DrawRendererText(gameStatUIText,buttonsRect.x + (buttonW - tw) / 2.f,buttonsRect.y + (buttonH - th) / 2.f);
                }
            }
            if (!mouseOnEvolutionPopup && !hoveredBuildingSlotUpgradable) {
                hoveredBuildingCategoryIndex = -1;
                for (int k = 0; k < 6; k++) {
                    SDL_FRect buttonsRect = {buttonStartX + k * (buttonW + buttonGap), buttonY, buttonW, buttonH};
                    if (SDL_PointInRectFloat(&mousePt, &buttonsRect)) {
                        hoveredBuildingCategoryIndex = k;
                    }
                }
            }
            // INDICATOR ON TOP OF THE BUILDING CATEGORIES
            if (hoveredBuildingCategoryIndex >= 0 && hoveredBuildingCategoryIndex < 6 && !mouseOnEvolutionPopup && !hoveredBuildingSlotUpgradable) {
                const char* categoryNames[] = {"Military", "Adv. Military", "Defence", "Economy", "Industry","Religion"};

                int tw = 0, th = 0;
                TTF_GetTextSize(gameBuildingCategoriesNameText, &tw, &th);

                float textX = lenghtX + 15.f;
                float textY = lenghtY - th;

                //rect
                SDL_SetRenderDrawColor(renderer, 10, 10, 10, 200);
                SDL_FRect categoryNamesBackground = {textX - 4.f, textY - 2.f, (float)tw + 8.f, (float)th + 4.f};
                SDL_RenderFillRect(renderer, &categoryNamesBackground);

                //text name
                TTF_SetTextString(gameBuildingCategoriesNameText, categoryNames[hoveredBuildingCategoryIndex], 0);
                TTF_SetTextColor(gameBuildingCategoriesNameText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameBuildingCategoriesNameText, textX, textY);
            }


            //to stock their rectangles
            categoryButtonsRects.resize(6);
            for (int k = 0; k < 6; k++) {
                categoryButtonsRects[k] = {buttonStartX + k * (buttonW + buttonGap), buttonY, buttonW, buttonH};
            }
        }

        //TIER CHAIN POPUP (FOR THE MAIN SETTLEMENT BUILDING)
        float mxTier, myTier;
        SDL_GetMouseState(&mxTier, &myTier);
        float lxTier, lyTier;
        SDL_RenderCoordinatesFromWindow(renderer, mxTier, myTier, &lxTier, &lyTier);
        SDL_FPoint msPtTier = {lxTier, lyTier};

        int mainHoveredCard = -1;
        for (int i = 0; i < (int)mainBuildingSlotRects.size(); i++) {
            if (SDL_PointInRectFloat(&msPtTier, &mainBuildingSlotRects[i])) {
                mainHoveredCard = i;
                break;
            }
        }

        RenderBuildingCategoryEvolution();
        SDL_FRect expandedMainPopup = mainBuildingPopupRect;
        expandedMainPopup.h += 20.f;
        bool mouseOnExistingPopup = mainBuildingPopupRect.w > 0 && SDL_PointInRectFloat(&msPtTier, &expandedMainPopup);

         if ((mainHoveredCard >= 0 || mouseOnExistingPopup) && bButtonUIBuildingIsPressed
            && categoryButtonsPopupRect.w <= 0 && categoryEvolutionPopupRect.w <= 0 && province.owner == player.faction) {
            if (mainHoveredCard >= 0) hoveredCardIndex = mainHoveredCard;

            if (hoveredCardIndex >= 0 && hoveredCardIndex < (int)provinceSettlements.size()) {

                const Settlement* provinceSettl = provinceSettlements[hoveredCardIndex];
                int gsiMain = (int)(provinceSettl - &settlements[0]);
                int currentTier = provinceSettl->settlementData.settlementTier;
                int maxTier = 3;//for the villages
                //for castle and capital its 5
                if (provinceSettl->settlementData.type == SettlementType::Castle || provinceSettl->settlementData.type == SettlementType::Capital) {
                    maxTier = 5;
                }

                bool showTierChain = currentTier < maxTier; // false once at max tier
                bool mainAwaitingRepair = IsBuildingSlotAwaitingPayment(gsiMain, 0);
                // Main settlement buildings can never be destroyed/downgraded — only the tier chain and repair matter here.

                //If nothing to show at all, hide the popup rect and clear tier-click rects.
                if (!showTierChain && !mainAwaitingRepair) {
                    mainBuildingPopupRect = {0.f, 0.f, 0.f, 0.f};
                    tierPopupMaxTier = 0;
                }
                else {
                    float tileW  = 64.f;
                    float tileH  = 64.f;
                    float arrowH = 22.f;
                    float tilesTotalH = showTierChain ? (maxTier * tileH + (maxTier - 1) * arrowH) : 0.f;

                    float actionBtnSize = 26.f;
                    float actionRowGap  = 14.f;
                    bool  hasActionRow  = mainAwaitingRepair;
                    float extraActionHeight = hasActionRow ? (actionRowGap + actionBtnSize) : 0.f;
                    float totalH = tilesTotalH + extraActionHeight;
                    if (totalH <= 0.f) totalH = actionBtnSize;

                    float popX = mainBuildingSlotRects[hoveredCardIndex].x + (mainBuildingSlotRects[hoveredCardIndex].w - tileW) / 2.f;
                    float popY = mainBuildingSlotRects[hoveredCardIndex].y - totalH - 15.f;
                    if (popY < 5.f) popY = 5.f;

                    // Background of popup
                    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                    SDL_FRect bgRect = {popX - 12.f, popY - 8.f, tileW + 24.f, totalH + 16.f};
                    mainBuildingPopupRect = bgRect;

                    if (province.owner == FactionZone::Knight) {
                        Render9GridTextureTiled(knightBuildingConstructionBackgroundUITexture, bgRect, 12.f, 2.f, 220, 1.f);
                    }
                    else if (province.owner == FactionZone::Viking) {
                        Render9GridTextureTiled(vikingBuildingConstructionBackgroundUITexture, bgRect, 16.f, 2.f, 220);
                    }
                    else if (province.owner == FactionZone::Samurai) {
                        Render9GridTextureTiled(samuraiBuildingConstructionBackgroundUITexture, bgRect, 16.f, 2.f, 220);
                    }

                    if (showTierChain) {
                        // Tier 5 is UP → Tier 1 if down
                        for (int t = maxTier; t >= 1; t--) {
                            int idx = maxTier - t;  // 0 = tier5(top), 4 = tier1(down)
                            float tierSquareY = popY + idx * (tileH + arrowH);

                            bool isCurrent  = (t == currentTier);
                            bool isNext = t == currentTier + 1 && currentTier < maxTier;
                            bool isUnlocked = (t < currentTier);

                            // square of tier
                            if (isCurrent) {
                                SDL_SetRenderDrawColor(renderer, factionColor.r, factionColor.g, factionColor.b, 255);
                            }
                            else if (isNext) {
                                SDL_SetRenderDrawColor(renderer, factionColor.r/2,factionColor.g/2,factionColor.b/2,255);
                            }
                            else if (isUnlocked) {
                                SDL_SetRenderDrawColor(renderer, factionColor.r,factionColor.g,factionColor.b,255);
                            }
                            else
                                SDL_SetRenderDrawColor(renderer, 22, 22, 22, 255);

                            SDL_FRect tierRect = {popX, tierSquareY, tileW, tileH};
                            SDL_RenderFillRect(renderer, &tierRect);

                            //textures of the building
                            SDL_Texture* textureBuilding = GetSettlementBuildingUpgradeTexture(province.owner,provinceSettl->settlementData.type, t );
                            if (textureBuilding) {
                                Uint8 alpha = isCurrent ? 255 : (isNext ? 180 : 60);
                                SDL_SetTextureAlphaMod(textureBuilding, alpha);
                                SDL_RenderTexture(renderer, textureBuilding, nullptr, &tierRect);
                                SDL_SetTextureAlphaMod(textureBuilding, 255); // reset
                            }
                            // Bordure
                            SDL_SetRenderDrawColor(renderer,
                                isCurrent ? factionColor.r : 65,
                                isCurrent ? factionColor.g : 65,
                                isCurrent ? factionColor.b : 65, 255);
                            SDL_RenderRect(renderer, &tierRect);
                            // Chiffre romain
                            const char* rn[] = {"I", "II", "III", "IV", "V"};
                            TTF_SetTextString(gameStatUIText, rn[t - 1], 0);
                            Uint8 la = isCurrent ? 255 : (isUnlocked ? 180 : 80);
                            TTF_SetTextColor(gameStatUIText, la, la, la, 255);
                            int tw = 0, th = 0;
                            TTF_GetTextSize(gameStatUIText, &tw, &th);
                            TTF_DrawRendererText(gameStatUIText,popX + (tileW - tw) / 2.f,tierSquareY + tileH - th - 5.f);


                            if (t > currentTier && t <= maxTier) {
                                BuildingType buildingAtTier = GetSettlementBuildingType(provinceSettl->settlementData.type, province.owner, t - 1);

                                const BuildingData* tierData = GetBuildingData(buildingAtTier);
                                const BuildingData* nextData = (tierData && tierData->upgradesTo != BuildingType::None)? GetBuildingData(tierData->upgradesTo) : nullptr;
                                int cost = nextData ? nextData->cost : 123456; // if the cost cannot be get from the dataBuilding section it returns 123456 (error)
                                int constructionTurns = nextData ? nextData->constructionTurns : 1;

                                std::string costString = std::to_string(cost);
                                TTF_SetTextString(gameBuildingCostUIText, costString.c_str(), 0);

                                //green if can purchase and red if to expensive
                                if (player.currentGold >= cost) {
                                    TTF_SetTextColor(gameBuildingCostUIText, 127, 255, 0, 255);
                                }else {
                                    TTF_SetTextColor(gameBuildingCostUIText, 220, 60, 60, 255);
                                }

                                //texture gold
                                SDL_FRect goldUI = {popX + 25.f, tierSquareY + tileH - 10.f, 12.f, 12.f};
                                SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &goldUI);
                                TTF_DrawRendererText(gameBuildingCostUIText, popX + 40.f, tierSquareY + tileH - 14.f);

                                //Show the amount of turn before the building is constructed.
                                std::string timeConstructionAmountString = std::to_string(constructionTurns);
                                TTF_SetTextString(gameBuildingConstructionTimeText, timeConstructionAmountString.c_str(), 0);

                                //texture TurnTime Icon
                                SDL_FRect turnUI = {popX + tileW - 65.f, tierSquareY + tileH - 65.f, 12.f, 12.f};
                                SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &turnUI);
                                TTF_DrawRendererText(gameBuildingConstructionTimeText, popX + tileW - 52.f, tierSquareY + tileH - 68.f);
                            }


                            // up arrow between this current and next building upgrade
                            if (t > 1) {
                                float cx  = popX + tileW / 2.f;
                                float tipY = tierSquareY + tileH + 2.f;
                                float baseY = tierSquareY + tileH + arrowH - 2.f;
                                SDL_SetRenderDrawColor(renderer, 0, 180, 0, 200);
                                SDL_RenderLine(renderer, (int)cx, (int)tipY,  (int)cx, (int)baseY);
                                SDL_RenderLine(renderer, (int)cx, (int)tipY,  (int)(cx - 6), (int)(tipY + 8));
                                SDL_RenderLine(renderer, (int)cx, (int)tipY,  (int)(cx + 6), (int)(tipY + 8));
                            }
                            // Save the rect to detect the clic
                            if ((int)tierPopupRects.size() < maxTier)
                                tierPopupRects.resize(maxTier);
                            tierPopupRects[t - 1] = tierRect;
                            tierPopupMaxTier = maxTier;
                        }
                    }
                    else {
                        // At max tier — no tier ladder to click, only repair/destroy below.
                        tierPopupMaxTier = 0;
                    }

                    if (hasActionRow) {
                        // Only repair exists here now — center it since there's no destroy button to share space with.
                        float actionBtnY = popY + tilesTotalH + actionRowGap;
                        float repairBtnX = popX + (tileW - actionBtnSize) / 2.f;

                        SDL_FRect repairButtonRect = {repairBtnX, actionBtnY, actionBtnSize, actionBtnSize};
                        float btnRadius = actionBtnSize / 2.f;
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
                        RenderCircle(repairButtonRect.x + btnRadius, repairButtonRect.y + btnRadius, btnRadius);
                        SDL_SetRenderDrawColor(renderer, 40, 90, 150, 230);
                        RenderCircle(repairButtonRect.x + btnRadius, repairButtonRect.y + btnRadius, btnRadius - 1.f);
                        if (gameRepairBuildingButtonIconUi) {
                            float pad = -2.f;
                            SDL_FRect r = {repairButtonRect.x + pad, repairButtonRect.y + pad, actionBtnSize - pad*2.f, actionBtnSize - pad*2.f};
                            SDL_RenderTexture(renderer, gameRepairBuildingButtonIconUi, nullptr, &r);
                        }
                        repairButtonRects.push_back({repairButtonRect, {hoveredCardIndex, 0}});

                        //main Building hovered
                        float mouseXmainBuildingRepair;
                        float mouseYmainBuildingRepair;
                        SDL_GetMouseState(&mouseXmainBuildingRepair, &mouseYmainBuildingRepair);
                        float lenghtXmainBuildingRepair;
                        float lenghtYmainBuildingRepair;
                        SDL_RenderCoordinatesFromWindow(renderer, mouseXmainBuildingRepair, mouseYmainBuildingRepair, &lenghtXmainBuildingRepair, &lenghtYmainBuildingRepair);
                        SDL_FPoint mainBuildingRepairPt= {lenghtXmainBuildingRepair, lenghtYmainBuildingRepair};
                        if (SDL_PointInRectFloat(&mainBuildingRepairPt, &repairButtonRect)) {
                            bMouseOnRepairIcon = true;
                            repairTooltipX = lenghtXmainBuildingRepair;
                            repairTooltipY = lenghtYmainBuildingRepair;
                            hoveredRepairBuildingType = provinceSettl->settlementData.buildings[0];//mainbuilding
                        }
                    }
                }
            }
        }

        if (bButtonUIGarrisonIsPressed) {
            //To Do later the garrison with Their Unit cards
        }

    }
    //fonction to buy a new building on a constructable square in RenderProvinceUI
    //Same has the main building
    void RenderBuildingCategoryEvolution() {
        categoryEvolutionTileRects.clear();
        if (hoveredBuildingCategoryIndex < 0 || !bHasClickedOnASettlement || selectedSettlementIndex < 0) return;
        if (categoryPopupCardIndex < 0 || categoryButtonsPopupRect.w <= 0) return;

        const Settlement& clickedSett = settlements[selectedSettlementIndex];
        int provID = clickedSett.settlementData.provinceID;
        const Province& prov = provinces[provID];
        FactionZone faction = prov.owner;

        std::vector<const Settlement*> provS;
        for (const auto& s : settlements)
            if (s.settlementData.provinceID == provID)
                provS.push_back(&s);
        if (categoryPopupCardIndex>= (int)provS.size()) return;
        const Settlement* cardSett = provS[categoryPopupCardIndex];
        int settlementTier = cardSett->settlementData.settlementTier;
        // find what's actually constructed in this slot
        int currentBuiltTier = 0;
        BuildingType builtHere = BuildingType::None;
        if (buildMenuSlotIndex > 0 && buildMenuSlotIndex < (int)cardSett->settlementData.buildings.size()) {
            builtHere = cardSett->settlementData.buildings[buildMenuSlotIndex];
            if (builtHere != BuildingType::None) {
                const BuildingData* builtData = GetBuildingData(builtHere);
                if (builtData) currentBuiltTier = builtData->Tier;
            }
        }

        // faction color
        SDL_Color fc;
        if (faction == FactionZone::Knight) fc = {255, 215,   0, 255};
        else if (faction == FactionZone::Viking) fc = {255,   0,   0, 255};
        else fc = {  0, 200, 160, 255};


        BuildingCategory cat = (BuildingCategory)hoveredBuildingCategoryIndex;
        std::vector<BuildingType> rootBuildings;
        if (hoveredBuildingSlotUpgradable && upgradableSlotRootBuilding != BuildingType::None) {
            rootBuildings = { upgradableSlotRootBuilding };
        } else {
            rootBuildings = GetBuildingsForCategory(cat, faction, 5);
        }
        if (rootBuildings.empty()) return;

        // upgrade chain chain.tiers[0]=T1, [last]=T_max
        struct Chain { std::vector<BuildingType> tiers; };
        std::vector<Chain> chains;
        for (BuildingType root : rootBuildings) {
            Chain c;
            BuildingType cur = root;
            while (cur != BuildingType::None) {
                c.tiers.push_back(cur);
                const BuildingData* d = GetBuildingData(cur);
                cur = (d && d->upgradesTo != BuildingType::None) ? d->upgradesTo : BuildingType::None;
            }
            chains.push_back(c);
        }

        int maxTierOverall = 0;
        for (auto& c : chains) {
            for (BuildingType bt : c.tiers) {
                const BuildingData* d = GetBuildingData(bt);
                if (d) maxTierOverall = std::max(maxTierOverall, d->Tier);
            }
        }
        //Main building Building W/H
        // float buttonW = 65.f;
        // float buttonH = 65.f;
        // float buttonGap = 4.f;
        // Layout
        float tileW  = 64.f;
        float tileH  = 64.f;
        float arrowH = 22.f;
        float colGap = 10.f;

        int maxLen = 0;
        for (auto& c : chains) maxLen = std::max(maxLen, (int)c.tiers.size());

        float totalW = (float)chains.size() * tileW + ((float)chains.size() - 1.f) * colGap;
        float tilesTotalH = (float)maxTierOverall * tileH + ((float)(maxTierOverall - 1)) * arrowH;

        // Destroyed Button only shows on an existing building, non-port, no current upgrades
        float destroyBtnSize = 26.f;
        float destroyRowGap  = 14.f;
        bool bCanShowDestroy = false;
        bool bCanShowRepair = false;
        bool bIsMarkedForDestruction = false;
        int destroyKeyValue = -1;
        int repairKeyValue  = -1;

        if (hoveredBuildingSlotUpgradable && builtHere != BuildingType::None &&
            buildMenuSlotIndex > 0 && prov.owner == player.faction)
        {
            bool isPermanentSlot = (buildMenuSlotIndex == 1 && (cardSett->bIsPort ||
        cardSett->bIsIronMine   || cardSett->bIsGoldMine  || cardSett->bIsCopperMine ||
        cardSett->bIsSilverMine || cardSett->bIsTinMine   || cardSett->bIsLumberMine || cardSett->bIsSheepPasture));

            bool upgradePendingHere = cardSett->settlementData.pendingBuildings[buildMenuSlotIndex] != BuildingType::None;
            int globalSettlementIndex = (int)(cardSett - &settlements[0]);
            repairKeyValue = globalSettlementIndex * 100 + buildMenuSlotIndex;
            bCanShowRepair = IsBuildingSlotAwaitingPayment(globalSettlementIndex, buildMenuSlotIndex);
            if (!isPermanentSlot && !upgradePendingHere) {
                bCanShowDestroy = true;
                destroyKeyValue = repairKeyValue;
                bIsMarkedForDestruction = buildingsMarkedDestroyed.count(destroyKeyValue) > 0;
            }
        }
        bool bHasActionRow = bCanShowDestroy || bCanShowRepair;
        float extraDestroyHeight = bHasActionRow ? (destroyRowGap + destroyBtnSize) : 0.f;
        float totalH = tilesTotalH + extraDestroyHeight;

        // Position on top
        float popX = 400.f, popY = 300.f;
        if (hoveredBuildingSlotUpgradable) {
            // Position on top of the constructed building
            popX = hoveredAvailableSlotRect.x + hoveredAvailableSlotRect.w / 2.f - totalW / 2.f;
            popY = hoveredAvailableSlotRect.y - totalH - 14.f;
        }
        else if (hoveredBuildingCategoryIndex < (int)categoryButtonsRects.size()) {
            const SDL_FRect& btn = categoryButtonsRects[hoveredBuildingCategoryIndex];
            popX = btn.x + btn.w / 2.f - totalW / 2.f;
            popY = btn.y - totalH - 14.f;
        }
        if (popX < 5.f) popX = 5.f;
        if (popX + totalW > 1915.f) popX = 1915.f - totalW;
        if (popY < 5.f) popY = 5.f;

        // Fond of the popup
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_FRect bg = {popX - 10.f, popY - 8.f, totalW + 20.f, totalH + 16.f};
        categoryEvolutionPopupRect = bg;
        //background textures UI
        if (faction == FactionZone::Knight) {
            Render9GridTextureTiled(knightBuildingConstructionBackgroundUITexture, bg, 12.f, 2.f,  220,  1.f);
        }
        else if (faction == FactionZone::Viking) {
            Render9GridTextureTiled(vikingBuildingConstructionBackgroundUITexture, bg, 16.f, 2.f, 220);
        }
        else if (faction == FactionZone::Samurai){
            Render9GridTextureTiled(samuraiBuildingConstructionBackgroundUITexture, bg, 16.f, 2.f, 220);
        }


        //Render each col for the building upgrades
        for (int ci = 0; ci < (int)chains.size(); ci++) {
            const Chain& chain = chains[ci];
            int numTiers = (int)chain.tiers.size();
            float colX = popX + ci * (tileW + colGap);

            // Tier higer is 5 and lower is 1
            int currentTierForThisChain = 0;
            for (BuildingType chainBt : chain.tiers) {
                if (chainBt == builtHere) { currentTierForThisChain = currentBuiltTier; break; }
            }
            int chainBaseTier = 1;
            if (!chain.tiers.empty()) {
                if (const BuildingData* baseData = GetBuildingData(chain.tiers[0])) chainBaseTier = baseData->Tier;
            }
            int nextTierToBuild = (currentTierForThisChain == 0) ? chainBaseTier : currentTierForThisChain + 1;

            // Tier higer is 5 and lower is 1
            for (int ti = 0; ti < numTiers; ti++) {
                BuildingType bt = chain.tiers[numTiers - 1 - ti];
                const BuildingData* data = GetBuildingData(bt);
                if (!data) continue;

                int rowIndex = maxTierOverall - data->Tier; // 0 = top
                float tileY = popY + rowIndex * (tileH + arrowH);
                bool isBuilt = (currentTierForThisChain > 0) && (data->Tier <= currentTierForThisChain);
                bool isNextAvailable = (data->Tier == nextTierToBuild) && (data->Tier <= settlementTier);
                // background
                if (isBuilt)
                    SDL_SetRenderDrawColor(renderer, fc.r, fc.g, fc.b, 255);
                else if (isNextAvailable)
                    SDL_SetRenderDrawColor(renderer, fc.r / 2, fc.g / 2, fc.b / 2, 255);
                else
                    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
                SDL_FRect tileRect = {colX, tileY, tileW, tileH};
                SDL_RenderFillRect(renderer, &tileRect);

                // texture
                SDL_Texture* texture = GetBuildingTexture(bt);
                if (texture) {
                    Uint8 alpha;
                    if (bt == hoveredCategoryBuildingType) alpha = 255;
                    else if (isBuilt) alpha = 255;//when built
                    else if (isNextAvailable) alpha = 180; // Next one to be bought
                    else alpha = 60; // Building Locked
                    SDL_SetTextureAlphaMod(texture, alpha);
                    SDL_RenderTexture(renderer, texture, nullptr, &tileRect);
                    SDL_SetTextureAlphaMod(texture, 255);
                }
                //To show the Tier number next to the building for clarity
                if (data->Tier == 1) {
                    TTF_SetTextString(gameStatUIText, "I", 0);
                    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
                    TTF_DrawRendererText(gameStatUIText, colX, tileY + tileH - 18.f);
                }
                if (data->Tier == 2) {
                    TTF_SetTextString(gameStatUIText, "II", 0);
                    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
                    TTF_DrawRendererText(gameStatUIText, colX + 1.0f, tileY + tileH - 18.f);
                }
                if (data->Tier == 3) {
                    TTF_SetTextString(gameStatUIText, "III", 0);
                    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
                    TTF_DrawRendererText(gameStatUIText, colX + 1.0f, tileY + tileH - 18.f);
                }
                if (data->Tier == 4) {
                    TTF_SetTextString(gameStatUIText, "IV", 0);
                    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
                    TTF_DrawRendererText(gameStatUIText, colX + 1.0f, tileY + tileH - 18.f);
                }
                if (data->Tier == 5) {
                    TTF_SetTextString(gameStatUIText, "V", 0);
                    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
                    TTF_DrawRendererText(gameStatUIText, colX + 1.0f, tileY + tileH - 18.f);
                }

                categoryEvolutionTileRects.push_back({tileRect, bt});//detection click
                // // Building name
                // TTF_SetTextString(gameStatUIText, data->name.c_str(), 0);
                // Uint8 nameAlpha = isUnlocked ? 220 : 80;
                // TTF_SetTextColor(gameStatUIText, nameAlpha, nameAlpha, nameAlpha, 255);
                // TTF_DrawRendererText(gameStatUIText, colX + 1.f, tileY + 3.f);

                // Cost + Icon
                std::string costStr = std::to_string(data->cost);
                TTF_SetTextString(gameBuildingCostUIText, costStr.c_str(), 0);
                //green
                if (player.currentGold >= data->cost)
                    TTF_SetTextColor(gameBuildingCostUIText, 127, 255, 0, 255);
                else //red
                    TTF_SetTextColor(gameBuildingCostUIText, 220, 60, 60, 255);
                //SDL_SetRenderDrawColor(renderer, 220, 180, 40, 255);
                SDL_FRect goldIcon = {colX + 25.f, tileY + tileH - 10.f, 12.f, 12.f};
                //SDL_RenderFillRect(renderer, &goldIcon);
                SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &goldIcon);
                TTF_DrawRendererText(gameBuildingCostUIText, colX + 40.f, tileY + tileH - 14.f);

                // time construction
                std::string turnStr = std::to_string(data->constructionTurns);
                TTF_SetTextString(gameBuildingConstructionTimeText, turnStr.c_str(), 0);
                TTF_SetTextColor(gameBuildingConstructionTimeText, 180, 180, 255, 255);
                //SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
                SDL_FRect turnIcon = {colX + tileW - 65.f, tileY + tileH - 65.f, 12.f, 12.f};
                //SDL_RenderFillRect(renderer, &turnIcon);
                SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &turnIcon);
                TTF_DrawRendererText(gameBuildingConstructionTimeText, colX + tileW - 52.f, tileY + tileH - 68.f);

                //Industry buildings showing the raw building that need to be available for construction
                ResourceType requiredRawResource;
                if (GetIndustryBuildingRawResource(bt, requiredRawResource)) {
                    SDL_Texture* rawResourceIcon = GetResourceTypeIcon(requiredRawResource);
                    if (rawResourceIcon) {
                        int haveInProvince = 0;
                        if (goodsStoredByProvinceAndType.count(provID) &&
                            goodsStoredByProvinceAndType[provID].count(requiredRawResource)) {
                            haveInProvince = goodsStoredByProvinceAndType[provID][requiredRawResource];
                            }
                        bool bHasRawResource = haveInProvince > 0;

                        float rawIconSize = 24.f;
                        SDL_FRect rawResourceIconRect = {
                            colX + tileW - rawIconSize - 2.f,
                            tileY + 2.f,
                            rawIconSize, rawIconSize
                        };

                        if (bHasRawResource) SDL_SetTextureColorMod(rawResourceIcon, 255, 255, 255);
                        else SDL_SetTextureColorMod(rawResourceIcon, 60, 60, 60);
                        SDL_RenderTexture(renderer, rawResourceIcon, nullptr, &rawResourceIconRect);
                        SDL_SetTextureColorMod(rawResourceIcon, 255, 255, 255);
                    }
                }




                //arrow towards next tier
                if (ti < numTiers - 1) {
                    BuildingType nextBt = chain.tiers[numTiers - 1 - (ti + 1)];
                    const BuildingData* nextData = GetBuildingData(nextBt);
                    if (nextData) {
                        int nextRowIndex = maxTierOverall - nextData->Tier;
                        float nextTileY = popY + nextRowIndex * (tileH + arrowH);
                        float cx   = colX + tileW / 2.f;
                        float tipY = tileY + tileH + 2.f;
                        float botY = nextTileY - 2.f;
                        SDL_SetRenderDrawColor(renderer, 0, 180, 0, 200);
                        SDL_RenderLine(renderer, (int)cx, (int)tipY, (int)cx,      (int)botY);
                        SDL_RenderLine(renderer, (int)cx, (int)tipY, (int)(cx - 5),(int)(tipY + 7));
                        SDL_RenderLine(renderer, (int)cx, (int)tipY, (int)(cx + 5),(int)(tipY + 7));
                    }
                }
            }
        }
        if (bHasActionRow) {
            float actionBtnY = popY + tilesTotalH + destroyRowGap;
            float btnRadius = destroyBtnSize / 2.f;

            if (bCanShowRepair) {
                float repairBtnX = bCanShowDestroy
                    ? (popX + (totalW - destroyBtnSize) + 5.f) - destroyBtnSize - 22.f
                    : popX + (totalW - destroyBtnSize) / 2.f; // center if no destroy button
                SDL_FRect repairButtonRect = {repairBtnX, actionBtnY, destroyBtnSize, destroyBtnSize};

                float rcx = repairButtonRect.x + btnRadius, rcy = repairButtonRect.y + btnRadius;
                SDL_SetRenderDrawColor(renderer, 255,255,255,0);
                RenderCircle(rcx, rcy, btnRadius);
                SDL_SetRenderDrawColor(renderer, 40,90,150,230);
                RenderCircle(rcx, rcy, btnRadius - 1.f);

                bool repairAvailableHere = (repairKeyValue >= 0) &&
                    IsBuildingSlotAwaitingPayment(repairKeyValue / 100, repairKeyValue % 100);

                if (gameRepairBuildingButtonIconUi) {
                    float pad = -2.f;
                    SDL_FRect iconRect = {repairButtonRect.x+pad, repairButtonRect.y+pad,
                                           destroyBtnSize-pad*2.f, destroyBtnSize-pad*2.f};
                    SDL_SetTextureAlphaMod(gameRepairBuildingButtonIconUi, repairAvailableHere ? 255 : 90);
                    SDL_RenderTexture(renderer, gameRepairBuildingButtonIconUi, nullptr, &iconRect);
                    SDL_SetTextureAlphaMod(gameRepairBuildingButtonIconUi, 255);
                }
                if (repairAvailableHere)
                    repairButtonRects.push_back({repairButtonRect, {categoryPopupCardIndex, buildMenuSlotIndex}});

                //Mouse hovered Repair button
                float mouseXRepair;
                float mouseYRepair;
                SDL_GetMouseState(&mouseXRepair, &mouseYRepair);
                float lenghtXRepair;
                float lenghtYRepair;
                SDL_RenderCoordinatesFromWindow(renderer, mouseXRepair, mouseYRepair, &lenghtXRepair, &lenghtYRepair);
                SDL_FPoint mouseRepairPt = {lenghtXRepair, lenghtYRepair};
                bMouseOnRepairIcon = SDL_PointInRectFloat(&mouseRepairPt, &repairButtonRect);
                if (bMouseOnRepairIcon) {
                    repairTooltipX = lenghtXRepair;
                    repairTooltipY = lenghtYRepair;
                    hoveredRepairBuildingType = builtHere;
                }
            }
        }

        //destroyed button && Repair Button
        if (bCanShowDestroy) {
    float destroyBtnX = popX + (totalW - destroyBtnSize) + 5.f;
    float destroyBtnY = popY + tilesTotalH + destroyRowGap;
    SDL_FRect destroyButtonRect = {destroyBtnX, destroyBtnY, destroyBtnSize, destroyBtnSize};
    //Repair Button -placeholder
    float repairBtnGap = 22.f;
    SDL_FRect repairButtonRect = {destroyBtnX - destroyBtnSize - repairBtnGap, destroyBtnY, destroyBtnSize, destroyBtnSize};

    float btnRadius = destroyBtnSize / 2.f;

    //Repair circle (outline then fill, RenderCircle only fills)
    float repairCenterX = repairButtonRect.x + btnRadius;
    float repairCenterY = repairButtonRect.y + btnRadius;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
    RenderCircle(repairCenterX, repairCenterY, btnRadius);
    SDL_SetRenderDrawColor(renderer, 40, 90, 150, 230);
    RenderCircle(repairCenterX, repairCenterY, btnRadius - 1.f);
    //Texture repair button
            bool repairAvailableHere = (destroyKeyValue >= 0) && IsBuildingSlotAwaitingPayment(destroyKeyValue / 100, destroyKeyValue % 100);
            if (gameRepairBuildingButtonIconUi) {
                float iconPad = -2.f;
                SDL_FRect repairIconRect = {
                    repairButtonRect.x + iconPad,
                    repairButtonRect.y + iconPad,
                       destroyBtnSize - iconPad * 2.f,
                       destroyBtnSize - iconPad * 2.f
                   };
                SDL_SetTextureAlphaMod(gameRepairBuildingButtonIconUi, repairAvailableHere ? 255 : 90);
                SDL_RenderTexture(renderer, gameRepairBuildingButtonIconUi, nullptr, &repairIconRect);
                SDL_SetTextureAlphaMod(gameRepairBuildingButtonIconUi, 255);
            }
            if (repairAvailableHere) {
                repairButtonRects.push_back({repairButtonRect, {categoryPopupCardIndex, buildMenuSlotIndex}});
            }

    float destroyCenterX = destroyButtonRect.x + btnRadius;
    float destroyCenterY = destroyButtonRect.y + btnRadius;

    if (bIsMarkedForDestruction) {
        // show destroyTimer, click to stop it
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        RenderCircle(destroyCenterX, destroyCenterY, btnRadius);
        SDL_SetRenderDrawColor(renderer, 220, 60, 60, 0);
        RenderCircle(destroyCenterX, destroyCenterY, btnRadius - 1.f);
        //destroy icon
        if (gameDestroyBuildingButtonIconUi) {
            float iconPad = -2.f;
            SDL_FRect destroyIconRect = {
                destroyButtonRect.x + iconPad,
                destroyButtonRect.y + iconPad,
                destroyBtnSize - iconPad * 2.f,
                destroyBtnSize - iconPad * 2.f
            };
            SDL_SetTextureAlphaMod(gameDestroyBuildingButtonIconUi, 140);
            SDL_RenderTexture(renderer, gameDestroyBuildingButtonIconUi, nullptr, &destroyIconRect);
            SDL_SetTextureAlphaMod(gameDestroyBuildingButtonIconUi, 255);
        }
        int turnsLeft = buildingsMarkedDestroyed.count(destroyKeyValue) ? buildingsMarkedDestroyed[destroyKeyValue] : 0;
        std::string destroyTurnStr = std::to_string(turnsLeft);
        TTF_SetTextString(gameBuildingConstructionTimeText, destroyTurnStr.c_str(), 0);
        int dtw = 0, dth = 0;
        TTF_GetTextSize(gameBuildingConstructionTimeText, &dtw, &dth);
        TTF_DrawRendererText(gameBuildingConstructionTimeText,
            destroyButtonRect.x + (destroyBtnSize - dtw) / 2.f,
            destroyButtonRect.y + (destroyBtnSize - dth) / 2.f);

        cancelDestroyButtonRects.push_back({destroyButtonRect, {categoryPopupCardIndex, buildMenuSlotIndex}});
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        RenderCircle(destroyCenterX, destroyCenterY, btnRadius);
        SDL_SetRenderDrawColor(renderer, 150, 25, 25, 230);
        RenderCircle(destroyCenterX, destroyCenterY, btnRadius - 1.f);
        // Destroy icon at full opacity
        if (gameDestroyBuildingButtonIconUi) {
            float iconPad = -2.f;
            SDL_FRect destroyIconRect = {
                destroyButtonRect.x + iconPad,
                destroyButtonRect.y + iconPad,
                destroyBtnSize - iconPad * 2.f,
                destroyBtnSize - iconPad * 2.f
            };
            SDL_RenderTexture(renderer, gameDestroyBuildingButtonIconUi, nullptr, &destroyIconRect);
        }
        destroyButtonRects.push_back({destroyButtonRect, {categoryPopupCardIndex, buildMenuSlotIndex}});
    }
}

    }

    //Returns the texture for the current Season currently just the color
    SDL_Texture *GetSeasonTexture(Date::Season currentSeason) {
        switch (currentSeason) {
            case Date::Season::Winter: return gameSeasonWinterIconUiTexture;
            case Date::Season::Spring: return gameSeasonSpringIconUiTexture;
            case Date::Season::Summer: return gameSeasonSummerIconUiTexture;
            case Date::Season::Autumn: return gameSeasonAutumnIconUiTexture;
        }
        return nullptr;
    }

    SDL_Texture *GetNotificationButtonsTexture(int index){
        switch (index) {
            case 0:
                return gameEventMessagesButtonIconTexture;
            case 1:
                return gameArmiesButtonIconTexture;
            case 2:
                return gameProvincesButtonIconTexture;
            case 3:
                return gameFactionsButtonIconTexture;
            default: return nullptr;
        }
    }

    //The top UI bar for the money / turn area
    void RenderGeneralUI() {
        FactionZone faction = player.faction;

        //rectangle of the top ui part
        // Bordure
        float thickness = 5.0f;
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_FRect borderRect = {600, 0, 800, 40};
        SDL_RenderFillRect(renderer, &borderRect);

        //inner UI rectangle
        SDL_FRect contentRect = {600 + thickness,0 + thickness,800 - (thickness * 2),40 - (thickness * 2)};
        //add 9GridTexture texture for all different factions
        if (faction == FactionZone::Knight) {
            Render9GridTexture(knightGeneralUIAreaTexture, borderRect, 16.f, 1.3f, 255);
        }
        else if (faction == FactionZone::Viking) {
            Render9GridTexture(vikingGeneralUIAreaTexture, borderRect, 16.f, 1.3f, 255);
        }
        else if (faction == FactionZone::Samurai) {
            Render9GridTexture(samuraiGeneralUIAreaTexture, borderRect, 16.f,1.3f, 255);
        }

        //icon Gold
        SDL_FRect goldIcon = {contentRect.x + 45.f, borderRect.y  + 10.f,20.f,20.f};
        // SDL_SetRenderDrawColor(renderer, 255,234,90,255);
        // SDL_RenderFillRect(renderer, &goldIcon);
        SDL_RenderTexture(renderer,gameCoinMoneyTexture, nullptr, &goldIcon);

        //current Gold
        std::string goldStr = std::to_string(player.currentGold);
        TTF_SetTextString(gameCurrentMoneyUiText, goldStr.c_str(), 0);
        TTF_SetTextColor(gameCurrentMoneyUiText, 255, 255, 255, 255); // keep in white
        TTF_DrawRendererText (gameCurrentMoneyUiText, contentRect.x + 70.f, contentRect.y + 4.f);

        //calculate money next turn
        player.nextTurnGold = 0;
        Date::Season coinSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers coinSeasonModifier = GetSeasonModifiers(coinSeason);
        //Treasury Money bonus
        TreasuryModifiers coinTreasuryModifier = GetTreasuryModifiers(treasuryTaxRateIndex);
        float taxTreasuryModifier = GetTreasuryModifiers(treasuryTaxRateIndex).incomeMultiplier;
        for (const auto& s: settlements) {
            if (provinces[s.settlementData.provinceID].owner == player.faction) {
                int settlement_index = (int)(&s - &settlements[0]);
                //World Events Gold modifiers are now per settlement
                float worldEventFarmGoldMultiplier = 1.0f;
                float worldEventCommerceGoldMultiplier = 1.0f;
                float worldEventIndustryGoldMultiplier = 1.0f;
                float worldEventReligionGoldMultiplier = 1.0f;
                float worldEventMaritimeGoldMultiplier = 1.0f;
                if (const WorldEventsData *activeEvent = GetActiveWorldEventData()) {
                    if (IsSettlementAffectedByCurrentWorldEvent(s)) {
                        worldEventFarmGoldMultiplier = activeEvent->goldIncomeFarmMultiplier;
                        worldEventCommerceGoldMultiplier = activeEvent->goldIncomeCommerceMultiplier;
                        worldEventIndustryGoldMultiplier = activeEvent->goldIncomeIndustryMultiplier;
                        worldEventReligionGoldMultiplier = activeEvent->goldIncomeReligionMultiplier;
                        worldEventMaritimeGoldMultiplier = activeEvent->goldIncomeMaritimeMultiplier; //No income from ports during Storm * 0
                    }
                }
                // Upkeep du main building toujours déduit (même sans collecte de taxe)
                const BuildingData* mainBd = GetBuildingData(s.settlementData.buildings[0]);
                if (mainBd) player.nextTurnGold -= mainBd->upkeep;
                bool mainDamaged = IsBuildingSlotDamaged(settlement_index, 0); //Slot 0 since its for the the main buildings repairs
                if (provinces[s.settlementData.provinceID].bToggleCollectIncome) {
                    //If main building isnt damaged
                    if (!mainDamaged){
                        int mainIncome = s.settlementData.baseIncome * taxTreasuryModifier;//main sourec of income (base)
                        if (GetTaxCategory(s.settlementData.buildings[0]) == TaxCategory::Farm)
                        mainIncome = (int)std::round(mainIncome * coinSeasonModifier.incomeFarmMultiplier * worldEventFarmGoldMultiplier);
                        player.nextTurnGold += mainIncome;
                }
                    //for the buildinds (no main)
                    for (int b = 1; b < (int)s.settlementData.buildings.size(); b++) {
                        if (s.settlementData.buildings[b] != BuildingType::None) {
                            const BuildingData* bd = GetBuildingData(s.settlementData.buildings[b]);
                            if (bd) {
                                bool slotDamaged = IsBuildingSlotDamaged(settlement_index, b);
                                int incomeBonus = slotDamaged ? 0 : bd->incomeBonus;
                                TaxCategory cat = GetTaxCategory(s.settlementData.buildings[b]);
                                if (cat == TaxCategory::Farm) //Coin Season modifier for Farm income
                                    incomeBonus = (int)std::round(incomeBonus * coinSeasonModifier.incomeFarmMultiplier * worldEventFarmGoldMultiplier);
                                if (cat == TaxCategory::Commerce)
                                    incomeBonus = (int)std::round(incomeBonus * worldEventCommerceGoldMultiplier);
                                if (cat == TaxCategory::Industry)
                                    incomeBonus = (int)std::round(incomeBonus * worldEventIndustryGoldMultiplier);
                                if (cat == TaxCategory::Religious)
                                    incomeBonus = (int)std::round(incomeBonus * worldEventReligionGoldMultiplier);
                                if (cat == TaxCategory::Maritime) // Coin World Event modifier for Maritime Income
                                    incomeBonus = (int)std::round(incomeBonus * worldEventMaritimeGoldMultiplier);
                                player.nextTurnGold += incomeBonus * taxTreasuryModifier;
                                player.nextTurnGold -= bd->upkeep;
                            }
                        }
                    }
                }
            }
        }
        //Gold Next turn + (green) - (red)
        std::string nextTurnStr = "(" + (player.nextTurnGold >= 0 ? std::string("+") : std::string("")) + std::to_string(player.nextTurnGold) + ")";
        TTF_SetTextString(gameAnticipatedMoneyUiText, nextTurnStr.c_str(), 0);
        TTF_SetTextColor(gameAnticipatedMoneyUiText, player.nextTurnGold >= 0 ? 127 : 220, player.nextTurnGold >= 0 ? 255 : 60, 0, 255);
        TTF_DrawRendererText(gameAnticipatedMoneyUiText,contentRect.x + 125.f, contentRect.y + 4.f);

        //hovered Money Hoved Zone
        SDL_FRect moneyHoveredZone = {contentRect.x + 125.f, contentRect.y - 5.f, 50.f, 40.f };
        float mouseXMoney;
        float mouseYMoney;
        SDL_GetMouseState(&mouseXMoney, &mouseYMoney);
        float lenghtXMoney;
        float lenghtYMoney;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXMoney, mouseYMoney, &lenghtXMoney, &lenghtYMoney);
        SDL_FPoint mousePointMoney = {lenghtXMoney, lenghtYMoney};
        //when bool true
        bMouseOnMoneyIcon = SDL_PointInRectFloat (&mousePointMoney, &moneyHoveredZone);
        moneyTooltipX = lenghtXMoney;
        moneyTooltipY = lenghtYMoney;


        //FOOD SECTION Player only
        player.nextTurnFood = 0;
        player.foodStorage = 0;
        foodStorageCapacityByProvince.clear();
        int rawFoodTotal = 0;
        // float worldEventFarmFoodMultiplier = 1.0f;
        // float worldEventMaritimeFoodMultiplier = 1.0f; // For World Event Storm
        // if (const WorldEventsData *activeEvent = GetActiveWorldEventData()) {
        //     worldEventFarmFoodMultiplier = activeEvent->foodProductionFarmMultiplier;
        //     worldEventMaritimeFoodMultiplier = activeEvent->foodProductionMaritimeMultiplier;//Food production is stopped for the ports
        // }
        //SHARED - granary capacity belongs to a province regardless of who owns
        //it, so this runs over every settlement, not just the player's
        for (const auto &s : settlements) {
            for (BuildingType bt : s.settlementData.buildings) {
                if (bt == BuildingType::None) continue;
                const BuildingData* bd = GetBuildingData(bt);
                if (bd) foodStorageCapacityByProvince[s.settlementData.provinceID] += bd->foodStorage;
            }
        }


        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
            int settlement_index = (int)(&s - &settlements[0]);
            //world events are now per settlements
            float worldEventFarmFoodMultiplier = 1.0f;
            float worldEventMaritimeFoodMultiplier = 1.0f;
            if (const WorldEventsData *activeEvent = GetActiveWorldEventData()) {
                if (IsSettlementAffectedByCurrentWorldEvent(s)) {
                    worldEventFarmFoodMultiplier = activeEvent->foodProductionFarmMultiplier;
                    worldEventMaritimeFoodMultiplier = activeEvent->foodProductionMaritimeMultiplier;
                }
            }
            for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType building_type = s.settlementData.buildings[slot_index];
                if (building_type == BuildingType::None) continue;
                const BuildingData *building_data = GetBuildingData(building_type);
                if (!building_data) continue;
                bool damaged = IsBuildingSlotDamaged(settlement_index, slot_index);

                //When damaged it doesnt produce food !!
                int foodFromBuilding = damaged ? 0 : building_data->foodProduced;
                FoodCategory food_category = GetFoodCategory(building_type);
                if (food_category == FoodCategory::Maritime) {
                    foodFromBuilding = (int)std::round(foodFromBuilding * worldEventMaritimeFoodMultiplier);
                }
                else if (food_category == FoodCategory::Farm) {
                    foodFromBuilding = (int)std::round(foodFromBuilding * worldEventFarmFoodMultiplier);
                }

                rawFoodTotal += foodFromBuilding;
                player.nextTurnFood -= building_data->foodUpkeep;
                player.foodStorage += building_data->foodStorage;
            }
        }

        Date::Season foodSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers foodMods = GetSeasonModifiers(foodSeason);
        float treasuryFoodModifier = GetTreasuryModifiers(treasuryTaxRateIndex).foodProductionMultiplier;
        player.nextTurnFood += (int)std::round(rawFoodTotal * foodMods.foodProductionMultiplier * treasuryFoodModifier);

        //Food texture
        SDL_FRect foodIconUIRect = {contentRect.x + 230.f, contentRect.y, 30.f,30.f};
        // SDL_SetRenderDrawColor(renderer, 120,255,255,255);
        // SDL_RenderFillRect(renderer, &foodIconUIRect);
        SDL_RenderTexture(renderer, gameFoodIconUi, nullptr, &foodIconUIRect);
        //food amount
        std::string foodAmountStr = std::to_string(player.currentFood);
        TTF_SetTextString(gameFoodIndicatorUiText, foodAmountStr.c_str(), 0);
        TTF_SetTextColor(gameFoodIndicatorUiText, 255,255,255,255);
        TTF_DrawRendererText(gameFoodIndicatorUiText, contentRect.x + 256.f, contentRect.y + 4.f);

        //hovered food Zone
        SDL_FRect foodHoveredZone = {contentRect.x + 235.f, borderRect.y, 40.f, 40.f};
        float mouseXFood;
        float mouseYFood;
        SDL_GetMouseState(&mouseXFood, &mouseYFood);
        float lenghtXFood;
        float lenghtYFood;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXFood, mouseYFood, &lenghtXFood, &lenghtYFood);
        SDL_FPoint mousePointFood = {lenghtXFood,lenghtYFood};
        //true if
        bMouseOnFoodIcon = SDL_PointInRectFloat(&mousePointFood, &foodHoveredZone);
        foodTooltipX = lenghtXFood;
        foodTooltipY = lenghtYFood;


        //food added because it is the production it increase only based on building not each turns with endturns
        player.currentFood = player.nextTurnFood;
        //SDL_Log("Food: %d ", player.currentFood, player.nextTurnFood);

        //Segment bar
        //food + bonus public order bonus
        if (player.currentFood >=  300) {
            filledSegs = 6;
        }
        else if (player.currentFood >= 150 && player.currentFood <300) {
            filledSegs = 5;
        }
        else if (player.currentFood >= 0 && player.currentFood < 150) {
            filledSegs = 4;
        }
        else if (player.currentFood < 0 && player.currentFood > -150) {
            filledSegs = 3;
        }
        else if (player.currentFood >= -150 && player.currentFood > -300) {
            filledSegs = 2;
        }
        else if (player.currentFood >= -300) {
            filledSegs = 1;
        }


        SDL_Color segColors[6] = {
            {190,  30,  30, 255},   // deep red
            {210,  80,  30, 255},   // orange-red
            {220, 160,  30, 255},   // orange-yellow
            {210, 210,  30, 255},   // yellow-green
            { 80, 200,  50, 255},   // green
            { 30, 170,  30, 255},   // deep green
        };
        const float segW = 20.f;
        const float segH = 14.f;
        const float segGap =  1.f;
        const float barX = contentRect.x + 280.f;
        const float barY = borderRect.y  +  13.f;

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        for (int seg = 0; seg < 6; seg++) {
            SDL_FRect segRect = {barX + seg * (segW + segGap), barY, segW, segH};

            bool isActive = (seg < filledSegs);
            Uint8 segAlpha = 255;

            SDL_SetRenderDrawColor(renderer,
                segColors[seg].r, segColors[seg].g, segColors[seg].b, segAlpha);
            SDL_RenderFillRect(renderer, &segRect);
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 200);
            SDL_RenderRect(renderer, &segRect);
        }

        // Arrow indicator
        int indicatorSeg = std::clamp(filledSegs - 1, 0, 5);
        float arrowCX = barX + indicatorSeg * (segW + segGap) + segW / 2.f;
        float tipY = barY + segH + 2.f;   // points up towards the bar
        float arrowH = 6.f;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 220);
        for (int dy = 0; dy <= (int)arrowH; dy++) {
            float t     = (float)dy / arrowH;
            float halfW = t * 5.f;   // widens as it goes down
            SDL_RenderLine(renderer,
                (int)(arrowCX - halfW), (int)(tipY + dy),
                (int)(arrowCX + halfW), (int)(tipY + dy));
        }

        //Current Season inducator (TOP RIGHT OF UI)
        Date::Season currentSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SDL_FRect seasonIconRect = {contentRect.x + 800.f, contentRect.y + 10.f, 60.f, 60.f};

        SDL_Texture* seasonTex = GetSeasonTexture(currentSeason);
        if (seasonTex) {
            SDL_RenderTexture(renderer, seasonTex, nullptr, &seasonIconRect);
        } else {
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
            SDL_RenderFillRect(renderer, &seasonIconRect);
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderRect(renderer, &seasonIconRect);

        //Hovered Season Zone to show bonuses and debuff
        SDL_FRect seasonHoveredZone = {contentRect.x + 800.f, contentRect.y + 10.f, 60.f, 60.f};
        float mouseXSeason;
        float mouseYSeason;
        SDL_GetMouseState(&mouseXSeason, &mouseYSeason);
        float lenghtXSeason;
        float lenghtYSeason;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXSeason, mouseYSeason, &lenghtXSeason, &lenghtYSeason);
        SDL_FPoint mousePointSeason = {lenghtXSeason, lenghtYSeason};
        //bool if true (mouse on icon)
        bMouseOnSeasonIcon = SDL_PointInRectFloat(&mousePointSeason, &seasonHoveredZone);
        seasonTooltipX = lenghtXSeason;
        seasonTooltipY = lenghtYSeason;


        //GOODS STORAGE SECTION
        player.goodsStorage = 0;
        goodsStorageCapacityByProvince.clear();
        goodsProducedThisTurn = 0;
        goodsProducedThisTurnByType.clear();
        goodsProducedThisTurnByProvinceAndType.clear();

        float worldEventFishMultiplier = 1.0f;
        if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
            worldEventFishMultiplier = activeEvent->resourceFishingProductionMultiplier;
        }

        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
            int provID = s.settlementData.provinceID;
            int settlement_index = (int)(&s - &settlements[0]);
            for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType bt = s.settlementData.buildings[slot_index];
                if (bt == BuildingType::None) continue;
                const BuildingData* bd = GetBuildingData(bt);
                if (!bd) continue;
                player.goodsStorage += bd->resourcesStorage;
                goodsStorageCapacityByProvince[provID] += bd->resourcesStorage;
                if (IsBuildingSlotDamaged(settlement_index, slot_index)) continue;
                for (const auto& resource_amount : bd->resourcesProduced) {
                    int amount = resource_amount.amount;
                    if (resource_amount.type == ResourceType::Fish) {
                        amount = (int)std::round(amount * worldEventFishMultiplier);
                    }
                    goodsProducedThisTurnByType[resource_amount.type] += amount;
                    goodsProducedThisTurnByProvinceAndType[provID][resource_amount.type] += amount;
                }
            }
        }
        // Apply Goods Production Manager disabled goods production building enabled
        for (auto& [type, amount] : goodsProducedThisTurnByType) {
            bool enabled = goodsProductionEnabledByType.count(type) ? goodsProductionEnabledByType[type] : true;
            if (!enabled) {
                amount = 0;
                continue;
            }
            goodsProducedThisTurn += amount;
        }
        for (auto& [provID, typeMap] : goodsProducedThisTurnByProvinceAndType) {
            for (auto& [type, amount] : typeMap) {
                bool enabled = goodsProductionEnabledByType.count(type) ? goodsProductionEnabledByType[type] : true;
                if (!enabled) amount = 0;
            }
        }
        //GOODS Indication UI TOP
        //Icone
        SDL_FRect wareHouseAmountIndicator = {contentRect.x + 465.f, contentRect.y, 30.f,30.f};
        SDL_RenderTexture(renderer,gameGoodsStorageUiIcon, nullptr, &wareHouseAmountIndicator);
        //current and max storage amount next to texture
        std::string currentMaxGoodsStorageStr = std::to_string(player.currentGoods) + "/" + std::to_string(player.goodsStorage);
        TTF_SetTextString(gameGoodsStorageUiTitleText, currentMaxGoodsStorageStr.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageUiTitleText, 255,255,255,255);
        TTF_DrawRendererText(gameGoodsStorageUiTitleText, contentRect.x + 500.f, contentRect.y + 3.f);
        //measure the text so the button follows it along
        int goodsStorageTextW = 0;
        int goodsStorageTextH = 0;
        TTF_GetTextSize(gameGoodsStorageUiTitleText, &goodsStorageTextW, &goodsStorageTextH);
        float goodsManagerButtonGap = 8.f; // room between text and button
        GoodsProductionMaganerButton.circleX = contentRect.x + 500.f + (float)goodsStorageTextW+ goodsManagerButtonGap + GoodsProductionMaganerButton.radius;

        //Hovered Goods Indicator
        SDL_FRect goodsStorageHoveredZone = {contentRect.x + 465.f, contentRect.y, 90.f, 25.f};
        float mouseXGoodsStorage;
        float mouseYGoodsStorage;
        SDL_GetMouseState(&mouseXGoodsStorage, &mouseYGoodsStorage);
        float lenghtXGoodsStorage;
        float lenghtYGoodsStorage;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXGoodsStorage, mouseYGoodsStorage, &lenghtXGoodsStorage, &lenghtYGoodsStorage);
        SDL_FPoint mousePointGoodsStorage = {lenghtXGoodsStorage, lenghtYGoodsStorage};
        bMouseOnGoodsStorageIcon = SDL_PointInRectFloat(&mousePointGoodsStorage, &goodsStorageHoveredZone);
        goodsStorageTooltipX = lenghtXGoodsStorage;
        goodsStorageTooltipY = lenghtYGoodsStorage;

        //Goods Production manager Button

        RenderBoutonCercle(GoodsProductionMaganerButton, nullptr, goodsProductionManagerButtonTexture, 139, 69, 19);
        // Hovered tooltip for the Goods Manager button
        {
            float mouseXGM, mouseYGM;
            SDL_GetMouseState(&mouseXGM, &mouseYGM);
            float lxGM, lyGM;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXGM, mouseYGM, &lxGM, &lyGM);

            if (ClickInsideCircle(lxGM, lyGM, GoodsProductionMaganerButton)) {
                const char* goodsManagerLabel = "Goods Manager";

                TTF_SetTextString(gameStatUIText, goodsManagerLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameStatUIText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float tw = nameW + padX * 2.f;
                float th = nameH + padY * 2.f;

                float tx = lxGM + 15.f;// offset to the right of the cursor
                float ty = lyGM - th / 2.f;// vertically centered on the cursor
                if (tx + tw > 1915.f) tx = lxGM - tw - 15.f; // flip left if it'd go off-screen
                if (ty < 5.f) ty = 5.f;
                if (ty + th > 1075.f) ty = 1075.f - th;

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipBg = {tx, ty, tw, th};
                SDL_RenderFillRect(renderer, &tooltipBg);
                SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
                SDL_RenderRect(renderer, &tooltipBg);

                TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
            }
        }


        //TIME PERIOD SECTION
        //far Rect to display the time period
        SDL_FRect dateBorderRect = {1775.f, 960.f, 145, 80};
        SDL_SetRenderDrawColor(renderer, 20, 20,20,255);
        SDL_RenderFillRect(renderer, &dateBorderRect);
        //close Rect to display the time period
        SDL_FRect dateBorderRect2 = {1775.f, 965.f, 140, 70 };
        SDL_SetRenderDrawColor(renderer, 80,80,80,255 );
        SDL_RenderFillRect(renderer, &dateBorderRect2);

        //Month and year showing
        int currentYear = 0;
        Date::Season dateSeason = dateStartSeason;
        Date::GetCurrentDate(currentTurn, currentYear, dateSeason, dateStartYear, dateStartSeason);

        std::string yearStr = std::to_string(currentYear)+ " AD";
        TTF_SetTextString(gameTurnUiText, yearStr.c_str(), 0);
        TTF_SetTextColor(gameTurnUiText, 255, 255, 255, 255); //
        TTF_DrawRendererText(gameTurnUiText, NextTurnButton.circleX + 55.f, NextTurnButton.circleY - 35.f);

        std::string seasonStr = Date::GetSeasonName(dateSeason);
        TTF_SetTextString(gameTurnUiText, seasonStr.c_str(), 0);
        TTF_SetTextColor(gameTurnUiText, 220, 220, 220, 255);
        TTF_DrawRendererText(gameTurnUiText, NextTurnButton.circleX + 55.f, NextTurnButton.circleY - 15.f);

        //text to show the current Turn
        std::string endTurn = "Turn: " + std::to_string(currentTurn);
        TTF_SetTextString(gameTurnUiText, endTurn.c_str(), 0);
        TTF_SetTextColor(gameTurnUiText, 255, 255, 255, 255);
        TTF_DrawRendererText(gameTurnUiText, NextTurnButton.circleX+55.f, NextTurnButton.circleY + 5.f);


        //circle  button for the NextTurn Button
        //Mouse detection Alpha
        float mouseXNextTurn;
        float mouseYNextTurn;
        SDL_GetMouseState(&mouseXNextTurn, &mouseYNextTurn);
        float lenghtXNextTurn;
        float lenghtYNextTurn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXNextTurn, mouseYNextTurn, &lenghtXNextTurn, &lenghtYNextTurn);
        SDL_FPoint mouseNextTurnPt = {lenghtXNextTurn, lenghtYNextTurn};
        bool bHoveredNextTurnButton = ClickInsideCircle(lenghtXNextTurn, lenghtYNextTurn, NextTurnButton);
        //opacity
        Uint8 returnAlpha = bHoveredNextTurnButton ? 255: 220;
        SDL_SetTextureAlphaMod(gameNextTurnTexture, returnAlpha);
        SDL_SetRenderDrawColor(renderer, 0,80,255,0);
        RenderBoutonCercle(NextTurnButton, nullptr, gameNextTurnTexture,180, 180, 180);
        SDL_SetTextureAlphaMod(gameNextTurnTexture, 255);

        //Ui for Technology/win/diplomacy button area
        SDL_FRect topRightUiButtons = {1625.f, 0.f,295.f ,40.f};
        SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
        SDL_RenderFillRect(renderer, &topRightUiButtons);

        // list every circle button + its label
        struct TopRightButtonInfo { Circle* circle; const char* name; };
        TopRightButtonInfo topRightButtons[] = {
            { &DecreesPannel, "Decrees" },
            { &WinConditionPannel, "Objectives" },
            { &TreasuryPannel, "Treasury" },
            { &TechnologyPannel, "Technology" },
            { &DiplomacyPannel, "Diplomacy" },
            { &FamilyHierarchyPannel, "Family Hierarchy" },
            { &CameraResetPannel, "Reset Camera" },
        };
        const int topRightButtonCount = 7;

        // mouse position in logical coords
        float mouseXBtn, mouseYBtn;
        SDL_GetMouseState(&mouseXBtn, &mouseYBtn);
        float lxBtn, lyBtn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXBtn, mouseYBtn, &lxBtn, &lyBtn);

        hoveredTopRightButtonIndex = -1;
        for (int i = 0; i < topRightButtonCount; i++) {
            if (ClickInsideCircle(lxBtn, lyBtn, *topRightButtons[i].circle)) {
                hoveredTopRightButtonIndex = i;
                break;
            }
        }

        //Circle for Degrees
        SDL_SetRenderDrawColor(renderer, 0, 0,144,255);
        RenderBoutonCercle(DecreesPannel, nullptr, decreesPannelTexture, 180, 180, 180);
        //Circle for Win conditions
        SDL_SetRenderDrawColor(renderer, 0, 0,144,255);
        RenderBoutonCercle(WinConditionPannel, nullptr, winConditionPannelTexture, 180, 180, 180);
        //Circle for treasury and taxation
        SDL_SetRenderDrawColor(renderer, 0, 144,0,255);
        RenderBoutonCercle(TreasuryPannel, nullptr, treasuryPannelTexture, 180, 180, 180);
        //Circle for the Technology Button
        SDL_SetRenderDrawColor(renderer, 0, 144,144,255);
        RenderBoutonCercle(TechnologyPannel, nullptr, technologyPannelTexture, 180, 180, 180);
        //Circle for diplomacy
        SDL_SetRenderDrawColor(renderer, 240, 0,144,255);
        RenderBoutonCercle(DiplomacyPannel, nullptr, diplomacyPannelTexture, 180, 180, 180);
        //Circle for Family/hierarchy
        SDL_SetRenderDrawColor(renderer, 0, 244,0,255);
        RenderBoutonCercle(FamilyHierarchyPannel, nullptr, familyHierarchyPannelTexture, 180, 180, 180);
        //Circle for Reset Camera
        SDL_SetRenderDrawColor(renderer, 20, 244,50,255);
        RenderBoutonCercle(CameraResetPannel, nullptr, cameraResetPannelTexture, 180, 180, 180);
        // Draw the name tooltip for whichever button is hovered
        if (hoveredTopRightButtonIndex >= 0) {
            const TopRightButtonInfo& info = topRightButtons[hoveredTopRightButtonIndex];

            TTF_SetTextString(gameStatUIText, info.name, 0);
            int nameW = 0, nameH = 0;
            TTF_GetTextSize(gameStatUIText, &nameW, &nameH);

            float padX = 8.f, padY = 5.f;
            float tw = nameW + padX * 2.f;
            float th = nameH + padY * 2.f;

            float tx = lxBtn + 15.f;   // offset to the right of the cursor
            float ty = lyBtn - th / 2.f; // vertically centered on the cursor
            if (tx + tw > 1915.f) tx = lxBtn - tw - 15.f; // flip to the left if it'd go off-screen
            if (ty < 5.f) ty = 5.f;
            if (ty + th > 1075.f) ty = 1075.f - th;

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_FRect tooltipBg = {tx, ty, tw, th};
            SDL_RenderFillRect(renderer, &tooltipBg);
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderRect(renderer, &tooltipBg);

            TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
            TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
        }

        // --------------------------------
        // UI under the contentRect for The growth of the farmers, nobility and church prest.
        //thickness 5.f
        //border


        SDL_FRect growthBorderRect = {825.f, 40.f, 350, 35};
        //Background
        SDL_FRect growthContentRect = {825.f + thickness, 35.f + thickness , 350 - (thickness * 2),40 - (thickness * 2)};
        //add 9GridTexture texture for all different factions
        if (faction == FactionZone::Knight) {
            Render9GridTexture(knightGeneralUIAreaTexture, growthBorderRect, 16.f, 1.3f, 210);
        }
        else if (faction == FactionZone::Viking) {
            Render9GridTexture(vikingGeneralUIAreaTexture, growthBorderRect, 16.f, 1.3f, 210);
        }
        else if (faction == FactionZone::Samurai) {
            Render9GridTexture(samuraiGeneralUIAreaTexture, growthBorderRect, 16.f,1.3f, 210);
        }
        //inter lines to seperate the 3 types of population
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_FRect growthFirstLine = {935.f + thickness, 35.f + thickness, 10 - thickness , 40 - (thickness * 2)};
        SDL_RenderFillRect(renderer, &growthFirstLine);
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_FRect growthSecondLine = {1055.f + thickness, 35.f + thickness, 10 - thickness, 40 - (thickness * 2)};
        SDL_RenderFillRect(renderer, &growthSecondLine);
        //The rect of the different paysant type. Texture has well
        //paysantry
        //texture
        SDL_FRect peasantryGrowthLogoRect = {835.f + thickness, 30.f + thickness, 35 - thickness, 35 - thickness };
        SDL_RenderTexture(renderer,gamePeasantryIconUi, nullptr, &peasantryGrowthLogoRect);
        //population amount
        std::string peasantryAmountStr = std::to_string(player.currentPeasantryAmount);
        TTF_SetTextString(gamePopulationIndicatorUiText, peasantryAmountStr.c_str(), 0);//convert to string
        TTF_SetTextColor(gamePopulationIndicatorUiText, 255,255,255,255);
        TTF_DrawRendererText(gamePopulationIndicatorUiText, 865.f + thickness, 38.f + thickness); // 30 from logo
        //Nobility
        //texture
        SDL_FRect nobilityGrowthLogoRect = {945.f + thickness, 35.f + thickness, 35 - thickness, 35 - thickness };
        SDL_RenderTexture(renderer, gameNobilityIconUi, nullptr, &nobilityGrowthLogoRect);
        //Population Amount
        std::string nobilityAmountStr = std::to_string(player.currentNobilityAmount);
        TTF_SetTextString(gamePopulationIndicatorUiText, nobilityAmountStr.c_str(), 0);
        TTF_SetTextColor(gamePopulationIndicatorUiText, 255,255,255,255);
        TTF_DrawRendererText(gamePopulationIndicatorUiText, 980.f + thickness, 38.f + thickness);
        //Church Clergy
        //texture
        SDL_FRect clergyGrowthLogoRect = {1065.f + thickness, 35.f + thickness, 35 - thickness, 35 - thickness};
        SDL_RenderTexture(renderer, gameClergyIconUi, nullptr, &clergyGrowthLogoRect);
        //Population Amount
        std::string clergyAmountStr = std::to_string(player.currentClergyAmount);
        TTF_SetTextString(gamePopulationIndicatorUiText, clergyAmountStr.c_str(), 0);
        TTF_SetTextColor(gamePopulationIndicatorUiText, 255,255,255,255);
        TTF_DrawRendererText(gamePopulationIndicatorUiText, 1100.f + thickness,38.f + thickness);

        //hovered Different Populations Zone
        SDL_FRect peasantryHoveredZone = {825.f + thickness, 38.f + thickness, 60, 28};
        SDL_FRect nobilityHoveredZone = {940.f + thickness, 38.f + thickness, 60, 28};
        SDL_FRect clergyHoveredZone = {1060.f + thickness, 38.f + thickness, 60, 28 };

        float mouseXPopulation;
        float mouseYPopulation;
        SDL_GetMouseState(&mouseXPopulation, &mouseYPopulation);
        float lenghtXPopulation;
        float lenghtYPopulation;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXPopulation, mouseYPopulation, &lenghtXPopulation, &lenghtYPopulation);
        SDL_FPoint mousePointPopulation = {lenghtXPopulation, lenghtYPopulation};
        //true if on peasantry or nobility or clergy zone
        if (SDL_PointInRectFloat(&mousePointPopulation, &peasantryHoveredZone)) {
            hoveredPopulationType = 0;
        } else if (SDL_PointInRectFloat(&mousePointPopulation, &nobilityHoveredZone)) {
            hoveredPopulationType = 1;
        } else if (SDL_PointInRectFloat(&mousePointPopulation, &clergyHoveredZone)) {
            hoveredPopulationType = 2;
        } else {
            hoveredPopulationType = -1;
        }
        bMouseOnPopulationIcon = (hoveredPopulationType >= 0);

        populationTooltipX = lenghtXPopulation;
        populationTooltipY = lenghtYPopulation;

        //Campaign Minimap
        SDL_FRect miniMapBorderCampaign = {
            miniMapBoxRect.x - 5.f,
            miniMapBoxRect.y - 5.f,
            miniMapBoxRect.w + 10.f,
            miniMapBoxRect.h + 10.f
        };
        //add 9GridTexture texture for all different factions
        if (faction == FactionZone::Knight) {
            Render9GridTexture(knightGeneralUIAreaTexture, miniMapBorderCampaign, 16.f, 1.3f, 255);
        }
        else if (faction == FactionZone::Viking) {
            Render9GridTexture(vikingGeneralUIAreaTexture, miniMapBorderCampaign, 16.f, 1.3f, 255);
        }
        else if (faction == FactionZone::Samurai) {
            Render9GridTexture(samuraiGeneralUIAreaTexture, miniMapBorderCampaign, 16.f,1.3f, 255);
        }

        float texW = 0.f, texH = 0.f;
        SDL_GetTextureSize(tileMapTexture, &texW, &texH);

        if (texW > 0.f && texH > 0.f) {
            float baseCropSize = std::min(texW, texH);
            float cropSize = baseCropSize / miniMapZoom;

            float camCenterWorldX = camera.startX + (1920.f / camera.zoom) / 2.f;
            float camCenterWorldY = camera.startY + (1080.f / camera.zoom) / 2.f;
            float camCenterTexX = camCenterWorldX / (float)tileMap->tileSize;
            float camCenterTexY = camCenterWorldY / (float)tileMap->tileSize;

            SDL_FRect srcRect = {
                camCenterTexX - cropSize / 2.f,
                camCenterTexY - cropSize / 2.f,
                cropSize,
                cropSize
            };
            if (srcRect.x < 0.f) srcRect.x = 0.f;
            if (srcRect.y < 0.f) srcRect.y = 0.f;
            if (srcRect.x + srcRect.w > texW) srcRect.x = texW - srcRect.w;
            if (srcRect.y + srcRect.h > texH) srcRect.y = texH - srcRect.h;

            // Crop is square and box is square -> this always fills the box exactly,
            miniMapDrawRect = miniMapBoxRect;

            float scale = miniMapBoxRect.w / cropSize;
            miniMapWorldScale = scale / (float)tileMap->tileSize;
            miniMapOriginX = miniMapDrawRect.x - srcRect.x * scale;
            miniMapOriginY = miniMapDrawRect.y - srcRect.y * scale;

            SDL_RenderTexture(renderer, tileMapTexture, &srcRect, &miniMapDrawRect);

            // Camera viewport rectangle
            float viewWorldW = 1920.f / camera.zoom;
            float viewWorldH = 1080.f / camera.zoom;

            SDL_FRect camViewRect = {
                miniMapOriginX + camera.startX * miniMapWorldScale,
                miniMapOriginY + camera.startY * miniMapWorldScale,
                viewWorldW * miniMapWorldScale,
                viewWorldH * miniMapWorldScale
            };

            if (camViewRect.x < miniMapBoxRect.x) camViewRect.x = miniMapBoxRect.x;
            if (camViewRect.y < miniMapBoxRect.y) camViewRect.y = miniMapBoxRect.y;
            if (camViewRect.x + camViewRect.w > miniMapBoxRect.x + miniMapBoxRect.w)
                camViewRect.w = (miniMapBoxRect.x + miniMapBoxRect.w) - camViewRect.x;
            if (camViewRect.y + camViewRect.h > miniMapBoxRect.y + miniMapBoxRect.h)
                camViewRect.h = (miniMapBoxRect.y + miniMapBoxRect.h) - camViewRect.y;

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderRect(renderer, &camViewRect);

            //Feature add events of what happend last turn (eventsmessage, Active armies, provinces, factions)
            //background under minimap
            SDL_FRect notificationEventsBackground = {miniMapBorderCampaign.x,miniMapBorderCampaign.y + miniMapBorderCampaign.h,miniMapBorderCampaign.w,25.f};
            SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
            SDL_RenderFillRect(renderer, &notificationEventsBackground);
            SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
            SDL_RenderRect(renderer, &notificationEventsBackground);
            //rects 4 needed
            float gapX = 3.f;
            float gapY = 2.f;
            int count = 4;
            float rectW = (notificationEventsBackground.w - gapX * (count + 1)) / count;


            for (int i = 0; i < count; i++) {


                SDL_FRect insideNotificationEventsRect = {notificationEventsBackground.x + gapX + i * (rectW + gapX),notificationEventsBackground.y + gapY, rectW, notificationEventsBackground.h - 4.f};

                SDL_SetRenderDrawColor(renderer, 40, 40, 120, 255);
                SDL_RenderFillRect(renderer, &insideNotificationEventsRect);
                SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
                SDL_RenderRect(renderer, &insideNotificationEventsRect);

                float iconSize = insideNotificationEventsRect.h - 2.f;
                SDL_FRect iconRect = {
                    insideNotificationEventsRect.x + (insideNotificationEventsRect.w - iconSize) / 2.f,
                    insideNotificationEventsRect.y + 1.f,
                    iconSize, iconSize
                };
                if (SDL_Texture* notificationTex = GetNotificationButtonsTexture(i)) {
                    float iconSize = insideNotificationEventsRect.h - 2.f;
                    SDL_FRect iconRect = {
                        insideNotificationEventsRect.x + (insideNotificationEventsRect.w - iconSize) / 2.f,
                        insideNotificationEventsRect.y + 1.f,
                        iconSize, iconSize
                    };

                    SDL_RenderTexture(renderer, notificationTex, nullptr, &iconRect);
                }
            }



        }
    }
    //PLAYER public order based on food (FILLEDS SEGS 1,2,3,4,5,6)
    /*
     * The famine arrives only when the foodStored reach 0. Otherwise theres no penalty
     */
    int GetFoodPublicOrderModifier() {
        switch (filledSegs) {
            case 1:
                return (player.foodStored > 0) ? 0 : -6;
            case 2:
                return (player.foodStored > 0) ? 0 : -4;
            case 3:
                return (player.foodStored > 0) ? 0 : -2;
            case 4:
                return 1;
            case 5:
                return 2;
            case 6:
                return 3;

            default: return 0;
        }
    }
    //PLAYER: So each province (castle) brings a +1 if food positive in their food storage. etc etc
    //gaining or losing a province never changes what your existing provinces get.
    int GetFoodSurplusPerProvince() {
        return GetFoodSurplusPerProvinceForSegs(filledSegs);
    }

    //PLAYER: PopulationGrowth modifier based on Food
    float GetFoodPopulationGrowthMultiplier() {
        switch (filledSegs) {
            case 6: return 3.0f; //200% BonusPG
            case 5: return 2.0f; //100%
            case 4: return 1.5f; //50% bonus from base
            case 3: return 0.8f;  // -20%
            case 2: return 0.4f;  // -60%
            case 1: return 0.0f;  // -100% No growth
            default: return 1.0f;
        }
    }
    // SHARED (PLAYER + AI) food helpers — take an explicit segs value
    int GetFoodSegmentsForAmount(int foodAmount) {
        if (foodAmount >= 300)  return 6;
        if (foodAmount >= 150)  return 5;
        if (foodAmount >= 0)    return 4;
        if (foodAmount > -150)  return 3;
        if (foodAmount > -300)  return 2;
        return 1;
    }

    int GetFoodSurplusPerProvinceForSegs(int segs) {
        switch (segs) {
            case 1: return -3;
            case 2: return -2;
            case 3: return -1;
            case 4: return  1;
            case 5: return  2;
            case 6: return  3;
            default: return 0;
        }
    }

    //AI ONLY: same has the food section for the player in RenderGeneralUi()
    //building production, food upkeep, per-settlement world events, season.
int CalculateFactionFoodNextTurn(FactionZone faction) {
        int nextTurnFoodForFaction = 0;
        int rawFoodTotal = 0;

        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != faction) continue;
            int settlement_index = (int)(&s - &settlements[0]);

            float worldEventFarmFoodMultiplier = 1.0f;
            float worldEventMaritimeFoodMultiplier = 1.0f;
            if (const WorldEventsData *activeEvent = GetActiveWorldEventData()) {
                if (IsSettlementAffectedByCurrentWorldEvent(s)) {
                    worldEventFarmFoodMultiplier = activeEvent->foodProductionFarmMultiplier;
                    worldEventMaritimeFoodMultiplier = activeEvent->foodProductionMaritimeMultiplier;
                }
            }
            //Same script has for the player food system but for the other factions.
            //Player own script
            //Other factions own script
            for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType building_type = s.settlementData.buildings[slot_index];
                if (building_type == BuildingType::None) continue;
                const BuildingData *building_data = GetBuildingData(building_type);
                if (!building_data) continue;
                bool damaged = IsBuildingSlotDamaged(settlement_index, slot_index);

                int foodFromBuilding = damaged ? 0 : building_data->foodProduced;
                FoodCategory food_category = GetFoodCategory(building_type);
                if (food_category == FoodCategory::Maritime)
                    foodFromBuilding = (int)std::round(foodFromBuilding * worldEventMaritimeFoodMultiplier);
                else if (food_category == FoodCategory::Farm)
                    foodFromBuilding = (int)std::round(foodFromBuilding * worldEventFarmFoodMultiplier);

                rawFoodTotal += foodFromBuilding;
                nextTurnFoodForFaction -= building_data->foodUpkeep;
            }
        }

        Date::Season foodSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers foodMods = GetSeasonModifiers(foodSeason);
        nextTurnFoodForFaction += (int)std::round(rawFoodTotal * foodMods.foodProductionMultiplier);
        return nextTurnFoodForFaction;
    }

    //AI ONLY: Same per-province surplus/deficit distribution, writing into the share foodStoredByProvince map
    void ProcessAiFactionFoodForTurn(FactionZone faction, AiFactionState &aiState) {
        aiState.nextTurnFood = CalculateFactionFoodNextTurn(faction);
        aiState.currentFood = aiState.nextTurnFood;

        int aiFilledSegs = GetFoodSegmentsForAmount(aiState.currentFood);
        int aiFoodSurplusPerProvince = GetFoodSurplusPerProvinceForSegs(aiFilledSegs);

        std::vector<int> aiOwnedProvinceIDs;
        for (int provID = 0; provID < (int)provinces.size(); provID++)
            if (provinces[provID].owner == faction) aiOwnedProvinceIDs.push_back(provID);

        // total granary capacity across this ai faction's provinces
        aiState.foodStorage = 0;
        for (int provID : aiOwnedProvinceIDs)
            aiState.foodStorage += foodStorageCapacityByProvince.count(provID) ? foodStorageCapacityByProvince[provID] : 0;

        if (aiFoodSurplusPerProvince < 0 && !aiOwnedProvinceIDs.empty()) {
            int perProvinceDeficit = -aiFoodSurplusPerProvince;
            int totalShortfall = 0;
            for (int provID : aiOwnedProvinceIDs) {
                int& stock = foodStoredByProvince[provID];
                if (stock >= perProvinceDeficit) stock -= perProvinceDeficit;
                else { totalShortfall += (perProvinceDeficit - stock); stock = 0; }
            }
            if (totalShortfall > 0) {
                for (int provID : aiOwnedProvinceIDs) {
                    if (totalShortfall <= 0) break;
                    int& stock = foodStoredByProvince[provID];
                    if (stock <= 0) continue;
                    int take = std::min(stock, totalShortfall);
                    stock -= take;
                    totalShortfall -= take;
                }
            }
        }
        else if (aiFoodSurplusPerProvince > 0 && !aiOwnedProvinceIDs.empty()) {
            for (int provID : aiOwnedProvinceIDs) {
                int capacity = foodStorageCapacityByProvince.count(provID) ? foodStorageCapacityByProvince[provID] : 0;
                int& stock = foodStoredByProvince[provID];
                stock = std::min(stock + aiFoodSurplusPerProvince, capacity);
            }
        }

        aiState.foodStored = 0;
        for (int provID : aiOwnedProvinceIDs)
            aiState.foodStored += foodStoredByProvince.count(provID) ? foodStoredByProvince[provID] : 0;
    }


    //AI FACTION: Calculates a faction's income for this turn. Player was hard coded now its all working for player and for ai (season modifiers, world event modifiers, upkeep)
    int CalculateFactionIncome(FactionZone faction) {
        int income = 0;
        Date::Season coinSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers coinSeasonModifier = GetSeasonModifiers(coinSeason);
        //Same script has for the player one in RenderGeneralUi()
        for (const auto& s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != faction) continue;
            int settlement_index = (int)(&s - &settlements[0]);

            float worldEventFarmGoldMultiplier = 1.0f;
            float worldEventCommerceGoldMultiplier = 1.0f;
            float worldEventIndustryGoldMultiplier = 1.0f;
            float worldEventReligionGoldMultiplier = 1.0f;
            float worldEventMaritimeGoldMultiplier = 1.0f;
            if (const WorldEventsData *activeEvent = GetActiveWorldEventData()) {
                if (IsSettlementAffectedByCurrentWorldEvent(s)) {
                    worldEventFarmGoldMultiplier = activeEvent->goldIncomeFarmMultiplier;
                    worldEventCommerceGoldMultiplier = activeEvent->goldIncomeCommerceMultiplier;
                    worldEventIndustryGoldMultiplier = activeEvent->goldIncomeIndustryMultiplier;
                    worldEventReligionGoldMultiplier = activeEvent->goldIncomeReligionMultiplier;
                    worldEventMaritimeGoldMultiplier = activeEvent->goldIncomeMaritimeMultiplier;
                }
            }

            const BuildingData* mainBd = GetBuildingData(s.settlementData.buildings[0]);
            if (mainBd) income -= mainBd->upkeep;
            bool mainDamaged = IsBuildingSlotDamaged(settlement_index, 0);

            if (provinces[s.settlementData.provinceID].bToggleCollectIncome) {
                if (!mainDamaged) {
                    int mainIncome = s.settlementData.baseIncome;
                    if (GetTaxCategory(s.settlementData.buildings[0]) == TaxCategory::Farm)
                        mainIncome = (int)std::round(mainIncome * coinSeasonModifier.incomeFarmMultiplier * worldEventFarmGoldMultiplier);
                    income += mainIncome;
                }

                for (int b = 1; b < (int)s.settlementData.buildings.size(); b++) {
                    if (s.settlementData.buildings[b] == BuildingType::None) continue;
                    const BuildingData* bd = GetBuildingData(s.settlementData.buildings[b]);
                    if (!bd) continue;

                    bool slotDamaged = IsBuildingSlotDamaged(settlement_index, b);
                    int incomeBonus = slotDamaged ? 0 : bd->incomeBonus;
                    TaxCategory categoryTax = GetTaxCategory(s.settlementData.buildings[b]);
                    if (categoryTax == TaxCategory::Farm)
                        incomeBonus = (int)std::round(incomeBonus * coinSeasonModifier.incomeFarmMultiplier * worldEventFarmGoldMultiplier);
                    if (categoryTax == TaxCategory::Commerce)
                        incomeBonus = (int)std::round(incomeBonus * worldEventCommerceGoldMultiplier);
                    if (categoryTax == TaxCategory::Industry)
                        incomeBonus = (int)std::round(incomeBonus * worldEventIndustryGoldMultiplier);
                    if (categoryTax == TaxCategory::Religious)
                        incomeBonus = (int)std::round(incomeBonus * worldEventReligionGoldMultiplier);
                    if (categoryTax == TaxCategory::Maritime)
                        incomeBonus = (int)std::round(incomeBonus * worldEventMaritimeGoldMultiplier);

                    income += incomeBonus;
                    income -= bd->upkeep;
                }
            }
        }
        return income;
    }

    // AI ONLY: mirrors the player's per-settlement goods production loop
std::unordered_map<int, std::unordered_map<ResourceType, int>> CalculateFactionGoodsProductionByProvince(
    FactionZone faction, std::unordered_map<int, int>& outStorageCapacityByProvince)
{
    std::unordered_map<int, std::unordered_map<ResourceType, int>> producedByProvince;
    outStorageCapacityByProvince.clear();

    float worldEventFishMultiplier = 1.0f;
    if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
        worldEventFishMultiplier = activeEvent->resourceFishingProductionMultiplier;
    }

    for (const auto &s : settlements) {
        if (provinces[s.settlementData.provinceID].owner != faction) continue;
        int provID = s.settlementData.provinceID;
        int settlement_index = (int)(&s - &settlements[0]);

        for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
            BuildingType bt = s.settlementData.buildings[slot_index];
            if (bt == BuildingType::None) continue;
            const BuildingData* bd = GetBuildingData(bt);
            if (!bd) continue;

            outStorageCapacityByProvince[provID] += bd->resourcesStorage;
            if (IsBuildingSlotDamaged(settlement_index, slot_index)) continue;

            for (const auto& resource_amount : bd->resourcesProduced) {
                int amount = resource_amount.amount;
                if (resource_amount.type == ResourceType::Fish) {
                    amount = (int)std::round(amount * worldEventFishMultiplier);
                }
                producedByProvince[provID][resource_amount.type] += amount;
            }
        }
    }
    return producedByProvince;
}

// AI ONLY: same distribution logic as the player's goods/ Process the Raw materials into transformed
void ProcessAiFactionGoodsForTurn(FactionZone faction, AiFactionState &aiState) {
    std::unordered_map<int, int> storageCapacityByProvince;
    auto producedThisTurnByProvince = CalculateFactionGoodsProductionByProvince(faction, storageCapacityByProvince);
    aiState.goodsStorageCapacityByProvince = storageCapacityByProvince;

    for (auto& [provinceID, producedByType] : producedThisTurnByProvince) {
        int capacity = storageCapacityByProvince.count(provinceID) ? storageCapacityByProvince[provinceID] : 0;
        auto& provinceStock = aiState.goodsStoredByProvinceAndType[provinceID];

        int currentStoredInProvince = 0;
        for (auto& [type, amount] : provinceStock) currentStoredInProvince += amount;

        // Raw materials first
        for (auto& [type, producedAmount] : producedByType) {
            const ResourceData* resData = GetResourceData(type);
            if (!resData || resData->goodsCategory != ResourceCategory::Raw) continue;

            int spaceLeft = capacity - currentStoredInProvince;
            if (spaceLeft <= 0) break;

            int toAdd = std::min(producedAmount, spaceLeft);
            provinceStock[type] += toAdd;
            currentStoredInProvince += toAdd;
        }

        // Transformed goods second, consuming raw stock
        for (auto& [type, producedAmount] : producedByType) {
            const ResourceData* resData = GetResourceData(type);
            if (!resData || resData->goodsCategory != ResourceCategory::Transformed) continue;

            int spaceLeft = capacity - currentStoredInProvince;
            if (spaceLeft <= 0) break;

            int toAdd = producedAmount;
            ResourceType rawType = ResourceType::Fish;
            int consumePerUnit = 0;
            bool needsRaw = GetRawResourceForTransformed(type, rawType, consumePerUnit);
            if (needsRaw) {
                int rawAvailable = provinceStock.count(rawType) ? provinceStock[rawType] : 0;
                toAdd = std::min(toAdd, rawAvailable / consumePerUnit);
            }
            toAdd = std::min(toAdd, spaceLeft);
            if (toAdd <= 0) continue;

            provinceStock[type] += toAdd;
            currentStoredInProvince += toAdd;

            if (needsRaw) {
                int consumedAmount = toAdd * consumePerUnit;
                provinceStock[rawType] -= consumedAmount;
                currentStoredInProvince -= consumedAmount;
            }
        }
    }

    // Rebuild faction-wide totals from the per-province stockpiles
    aiState.currentGoods = 0;
    aiState.goodsStorage = 0;
    for (auto& [provID, cap] : aiState.goodsStorageCapacityByProvince) aiState.goodsStorage += cap;

    aiState.goodsStoredByType.clear();
    for (auto& [provinceID, typeMap] : aiState.goodsStoredByProvinceAndType) {
        for (auto& [type, amount] : typeMap) {
            aiState.currentGoods += amount;
            aiState.goodsStoredByType[type] += amount;
        }
    }
}
    //AI ONLY: true if any settlement in the faction already has this production chain built or pending.
    bool FactionAlreadyHasChainBuilt(const std::unordered_map<int, std::vector<int>>& settlementsByProvince, BuildingType chainRoot) {
        if (chainRoot == BuildingType::None) return false;
        for (auto& [provinceID, settlementIndices] : settlementsByProvince) {
            for (int idx : settlementIndices) {
                if (SettlementAlreadyHasChain(settlements[idx], chainRoot)) return true;
            }
        }
        return false;
    }
    //AI ONLY
    void ProcessAiFactionConstructionForTurn(FactionZone faction, AiFactionState &aiState) {
    std::unordered_map<int, std::vector<int>> settlementsByProvince;
    for (int i = 0; i < (int)settlements.size(); i++) {
        if (provinces[settlements[i].settlementData.provinceID].owner != faction) continue;
        settlementsByProvince[settlements[i].settlementData.provinceID].push_back(i);
    }
    if (settlementsByProvince.empty()) return;

    ResourceType factionRawGoodType = GetFactionRawGoodResourceType(faction);
    BuildingType factionRawGoodRoot = GetFactionRawGoodBuildingRoot(faction);

    std::unordered_map<int, bool> settlementUsedThisTurn;

    while (true) {
        int factionNextTurnGold = CalculateFactionIncome(faction);
        int factionRawGoodStored = aiState.goodsStoredByType.count(factionRawGoodType) ? aiState.goodsStoredByType[factionRawGoodType] : 0;
        bool factionAlreadyHasRawGoodBuilding = FactionAlreadyHasChainBuilt(settlementsByProvince, factionRawGoodRoot);

        // Lowest settlementTier anywhere in the faction right now.
        int factionMinSettlementTier = std::numeric_limits<int>::max();
        for (auto& [provinceID, settlementIndices] : settlementsByProvince) {
            for (int idx : settlementIndices) {
                factionMinSettlementTier = std::min(factionMinSettlementTier, settlements[idx].settlementData.settlementTier);
            }
        }
        if (factionMinSettlementTier == std::numeric_limits<int>::max()) factionMinSettlementTier = 1;

        std::vector<AiConstructionCandidate> candidates;
        for (auto& [provinceID, settlementIndices] : settlementsByProvince) {
            int provinceFoodStored = foodStoredByProvince.count(provinceID) ? foodStoredByProvince[provinceID] : 0;
            int provinceFoodCapacity = foodStorageCapacityByProvince.count(provinceID) ? foodStorageCapacityByProvince[provinceID] : 0;

            int provinceGoodsStored = 0;
            if (aiState.goodsStoredByProvinceAndType.count(provinceID)) {
                for (auto& [type, amount] : aiState.goodsStoredByProvinceAndType[provinceID]) provinceGoodsStored += amount;
            }
            int provinceGoodsCapacity = aiState.goodsStorageCapacityByProvince.count(provinceID) ? aiState.goodsStorageCapacityByProvince[provinceID] : 0;

            EvaluateProvinceConstructionNeeds(provinceID, settlementIndices, settlements, faction,
                provinceFoodStored, provinceFoodCapacity,
                provinceGoodsStored, provinceGoodsCapacity,
                factionNextTurnGold, factionRawGoodStored, factionAlreadyHasRawGoodBuilding,
                candidates,
                aiState.currentGold, 0, factionMinSettlementTier);
        }

        if (candidates.empty()) break;

        std::sort(candidates.begin(), candidates.end(),
            [](const auto& a, const auto& b) { return a.buildingPriority > b.buildingPriority; });

        // If a settlement's own main-settlement upgrade is sitting at full,
        // unthrottled priority (i.e. this settlement isn't ahead of anyone -
        // see kMainUpgradeMaxTierLead) but the faction can't afford it yet,
        constexpr float kFullMainUpgradePriority = AiConstructionTuning::kMainUpgradeBaseline + AiConstructionTuning::kMainUpgradeSlotsFullBonus;
        bool bReservingForMainUpgrade = false;
        for (auto& c : candidates) {
            if (c.actionType != AiConstructionActionType::MainSettlementUpgrade) continue;
            if (c.buildingPriority < kFullMainUpgradePriority - 0.01f) continue; // throttled - not what we're saving for
            const BuildingData* mainData = GetBuildingData(settlements[c.settlementIndex].settlementData.buildings[0]);
            const BuildingData* nextData = (mainData && mainData->upgradesTo != BuildingType::None)
                ? GetBuildingData(mainData->upgradesTo) : nullptr;
            if (nextData && aiState.currentGold < nextData->cost) { bReservingForMainUpgrade = true; break; }
        }

        const AiConstructionCandidate* chosen = nullptr;
        for (auto& candidate : candidates) {
            if (settlementUsedThisTurn.count(candidate.settlementIndex)) continue;
            if (bReservingForMainUpgrade && candidate.buildingPriority < kFullMainUpgradePriority - 0.01f) continue;
            const Settlement& sel = settlements[candidate.settlementIndex];

            if (candidate.actionType == AiConstructionActionType::MainSettlementUpgrade) {
                if (sel.settlementData.bBuidingUnderConstruction) continue;
                const BuildingData* mainData = GetBuildingData(sel.settlementData.buildings[0]);
                const BuildingData* nextData = (mainData && mainData->upgradesTo != BuildingType::None)
                    ? GetBuildingData(mainData->upgradesTo) : nullptr;
                if (!nextData || aiState.currentGold < nextData->cost) continue;
            }
            else {
                const BuildingData* data = GetBuildingData(candidate.buildingToConstruct);
                if (!data || aiState.currentGold < data->cost) continue;

                bool slotOccupied = sel.settlementData.buildings[candidate.slotIndex] != BuildingType::None;
                bool slotPending  = sel.settlementData.pendingBuildings[candidate.slotIndex] != BuildingType::None;
                if (slotPending) continue;
                if (candidate.actionType == AiConstructionActionType::NewBuilding && slotOccupied) continue;
                if (candidate.actionType == AiConstructionActionType::UpgradeBuilding && !slotOccupied) continue;
            }

            chosen = &candidate;
            break;
        }

        if (!chosen) {
            if (bReservingForMainUpgrade) {
                // Purely for visibility in the log name what we're saving
                for (auto& c : candidates) {
                    if (c.actionType != AiConstructionActionType::MainSettlementUpgrade) continue;
                    if (c.buildingPriority < kFullMainUpgradePriority - 0.01f) continue;
                    const BuildingData* mainData = GetBuildingData(settlements[c.settlementIndex].settlementData.buildings[0]);
                    const BuildingData* nextData = (mainData && mainData->upgradesTo != BuildingType::None)
                        ? GetBuildingData(mainData->upgradesTo) : nullptr;
                    if (nextData && aiState.currentGold < nextData->cost) {
                        SDL_Log("AI faction %d saving up for %s's next tier (%d/%d gold)",
                            (int)faction, settlements[c.settlementIndex].settlementData.cityName.c_str(),
                            aiState.currentGold, nextData->cost);
                        break;
                    }
                }
            }
            break; // plus rien d'abordable/possible ce tour-ci
        }

        Settlement& sel = settlements[chosen->settlementIndex];

        if (chosen->actionType == AiConstructionActionType::MainSettlementUpgrade) {
            const BuildingData* mainData = GetBuildingData(sel.settlementData.buildings[0]);
            const BuildingData* nextData = GetBuildingData(mainData->upgradesTo);

            aiState.currentGold -= nextData->cost;
            sel.settlementData.bBuidingUnderConstruction = true;
            sel.settlementData.pendingTier = sel.settlementData.settlementTier + 1;
            sel.settlementData.constructionTime = nextData->constructionTurns;
            settlementUsedThisTurn[chosen->settlementIndex] = true;

            SDL_Log("AI faction %d upgrades main settlement of %s to tier %d (%s)",
                (int)faction, sel.settlementData.cityName.c_str(), sel.settlementData.pendingTier, chosen->buildingReason);
        }
        else {
            const BuildingData* chosenData = GetBuildingData(chosen->buildingToConstruct);

            aiState.currentGold -= chosenData->cost;
            sel.settlementData.pendingBuildings[chosen->slotIndex] = chosen->buildingToConstruct;
            sel.settlementData.slotConstructionTimes[chosen->slotIndex] = chosenData->constructionTurns;
            settlementUsedThisTurn[chosen->settlementIndex] = true;

            SDL_Log("AI faction %d building %d in slot %d of %s (%s)",
                (int)faction, (int)chosen->buildingToConstruct, chosen->slotIndex,
                sel.settlementData.cityName.c_str(), chosen->buildingReason);
        }
    }
}




    //MONEY HOVERED UI FR DETAILS OF INCOME/UPKEEP
    void RenderMoneyTooltip() {
    if (!bMouseOnMoneyIcon) return;

        int taxIncome = 0;
        int farmIncomeBased = 0;//raw farm base
        int farmSeasonBonus = 0;//from buildings still producing undamaged
        int commerceIncome = 0;
        int industryIncome = 0;
        int religiousIncome = 0;
        int maritimeIncome = 0;//maritime base
        int farmWorldEventGoldDelta = 0;
        int commerceWorldEventGoldDelta = 0;
        int religiousWorldEventGoldDelta = 0;
        int industryWorldEventGoldDelta = 0;
        int maritimeWorldEventGoldDelta = 0;
        int mainUpkeep = 0;
        int buildingMaintenance = 0;

        int armyUpkeep = 0;
        int damagedIncomeLoss = 0;//raw income being lost to damage, across all categories
        int treasuryIncomeDelta = 0;
        Date::Season coinTooltipSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers coinTooltipSeasonModifier = GetSeasonModifiers(coinTooltipSeason);
        TreasuryModifiers TaxTooltipTreasuryModifier = GetTreasuryModifiers(treasuryTaxRateIndex);
        float taxTooltipTreasuryModifier = GetTreasuryModifiers(treasuryTaxRateIndex).incomeMultiplier;
        for (const auto& s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
            int settlement_index = (int)(&s - &settlements[0]);
            //World Events Gold modifiers are now per settlement
            float worldEventCommerceGoldMultiplier = 1.0f;
            float worldEventFarmGoldMultiplier = 1.0f;
            float worldEventIndustryGoldMultiplier = 1.0f;
            float worldEventReligionGoldMultiplier = 1.0f;
            float worldEventMaritimeGoldMultiplier = 1.0f;
            if (const WorldEventsData* activeGoldEvent = GetActiveWorldEventData()) {
                if (IsSettlementAffectedByCurrentWorldEvent(s)) {
                    worldEventCommerceGoldMultiplier = activeGoldEvent->goldIncomeCommerceMultiplier;
                    worldEventFarmGoldMultiplier = activeGoldEvent->goldIncomeFarmMultiplier;
                    worldEventIndustryGoldMultiplier = activeGoldEvent->goldIncomeIndustryMultiplier;
                    worldEventReligionGoldMultiplier = activeGoldEvent->goldIncomeReligionMultiplier;
                    worldEventMaritimeGoldMultiplier = activeGoldEvent->goldIncomeMaritimeMultiplier;
                }
            }
            const BuildingData* mainBuilding = GetBuildingData(s.settlementData.buildings[0]);
            if (mainBuilding) mainUpkeep += mainBuilding->upkeep;

            if (provinces[s.settlementData.provinceID].bToggleCollectIncome) {
            bool mainDamaged = IsBuildingSlotDamaged(settlement_index, 0);
            int mainRaw = s.settlementData.baseIncome;
            TaxCategory mainCat = GetTaxCategory(s.settlementData.buildings[0]);

            switch (mainCat) {
                case TaxCategory::Farm: farmIncomeBased += mainRaw; break;
                case TaxCategory::Commerce: commerceIncome  += mainRaw; break;
                case TaxCategory::Industry: industryIncome  += mainRaw; break;
                case TaxCategory::Religious: religiousIncome += mainRaw; break;
                case TaxCategory::Maritime: maritimeIncome  += mainRaw; break;
                default: taxIncome += mainRaw; break;
            }


            if (mainDamaged) {
                damagedIncomeLoss += mainRaw; // raw amount, not season-modified
            } else if (mainCat == TaxCategory::Farm) {
                farmSeasonBonus += (int)std::round(mainRaw * coinTooltipSeasonModifier.incomeFarmMultiplier) - mainRaw;
                farmWorldEventGoldDelta += (int)std::round(mainRaw * worldEventFarmGoldMultiplier) - mainRaw; // ligne à ajouter
            }
            else if (mainCat == TaxCategory::Commerce) {
                commerceWorldEventGoldDelta += (int)std::round(mainRaw * worldEventCommerceGoldMultiplier) - mainRaw;
            }
            else if (mainCat == TaxCategory::Industry) {
                industryWorldEventGoldDelta += (int)std::round(mainRaw * worldEventIndustryGoldMultiplier) - mainRaw;
            }
            else if (mainCat == TaxCategory::Religious) {
                religiousWorldEventGoldDelta += (int)std::round(mainRaw * worldEventReligionGoldMultiplier) - mainRaw;
            }
            else if (mainCat == TaxCategory::Maritime) {
                maritimeWorldEventGoldDelta += (int)std::round(mainRaw * worldEventMaritimeGoldMultiplier) - mainRaw;
            }

            //for all the other buildings
                if (!mainDamaged) {
                    int mainAfterTreasury = (int)(mainRaw * taxTooltipTreasuryModifier);
                    treasuryIncomeDelta += mainAfterTreasury - mainRaw;
                }
            for (int slot_index = 1; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType bt = s.settlementData.buildings[slot_index];
                if (bt == BuildingType::None) continue;
                const BuildingData* building_data = GetBuildingData(bt);
                if (!building_data) continue;

                buildingMaintenance += building_data->upkeep;
                bool slotDamaged = IsBuildingSlotDamaged(settlement_index, slot_index);
                int raw = building_data->incomeBonus;
                TaxCategory cat = GetTaxCategory(bt);

                switch (cat) {
                    case TaxCategory::Farm: farmIncomeBased += raw; break;
                    case TaxCategory::Commerce: commerceIncome  += raw; break;
                    case TaxCategory::Industry: industryIncome  += raw; break;
                    case TaxCategory::Religious: religiousIncome += raw; break;
                    case TaxCategory::Maritime: maritimeIncome  += raw; break;
                    default: break;
                }

                if (slotDamaged) {
                    damagedIncomeLoss += raw; // raw amount, not season-modified
                }
                else if (cat == TaxCategory::Farm) {
                    farmSeasonBonus += (int)std::round(raw * coinTooltipSeasonModifier.incomeFarmMultiplier) - raw;
                    farmWorldEventGoldDelta += (int)std::round(raw * worldEventFarmGoldMultiplier) - raw;
                }
                else if (cat == TaxCategory::Commerce) {
                    commerceWorldEventGoldDelta += (int)std::round(raw * worldEventCommerceGoldMultiplier) - raw;
                }
                else if (cat == TaxCategory::Industry) {
                    industryWorldEventGoldDelta += (int)std::round(raw * worldEventIndustryGoldMultiplier) - raw;
                }
                else if (cat == TaxCategory::Religious) {
                    religiousWorldEventGoldDelta += (int)std::round(raw * worldEventReligionGoldMultiplier) - raw;
                }
                else if (cat == TaxCategory::Maritime) {
                    maritimeWorldEventGoldDelta += (int)std::round(raw * worldEventMaritimeGoldMultiplier) - raw;
                }
                if (!slotDamaged) {
                    int modified = raw;
                    if (cat == TaxCategory::Farm)
                        modified = (int)std::round(raw * coinTooltipSeasonModifier.incomeFarmMultiplier * worldEventFarmGoldMultiplier);
                    else if (cat == TaxCategory::Commerce)
                        modified = (int)std::round(raw * worldEventCommerceGoldMultiplier);
                    else if (cat == TaxCategory::Industry)
                        modified = (int)std::round(raw * worldEventIndustryGoldMultiplier);
                    else if (cat == TaxCategory::Religious)
                        modified = (int)std::round(raw * worldEventReligionGoldMultiplier);
                    else if (cat == TaxCategory::Maritime)
                        modified = (int)std::round(raw * worldEventMaritimeGoldMultiplier);

                    int afterTreasury = (int)(modified * taxTooltipTreasuryModifier);
                    treasuryIncomeDelta += afterTreasury - modified;
                }
            }
        }
    }
    int worldEventGoldDelta = farmWorldEventGoldDelta + commerceWorldEventGoldDelta + religiousWorldEventGoldDelta + industryWorldEventGoldDelta + maritimeWorldEventGoldDelta;
    int knownIncomeBeforeTreasury = taxIncome + farmIncomeBased + commerceIncome + industryIncome + religiousIncome + maritimeIncome + farmSeasonBonus - mainUpkeep - armyUpkeep - buildingMaintenance - damagedIncomeLoss + worldEventGoldDelta;

    // Calcul dynamique de la hauteur
    float rowH   = 24.f;
    float titleH = 30.f;
    float sepH   = 10.f;
    float padTop =  4.f;
    float padBot =  8.f;

    //if  seasonModifier is an expense it will go to the second row where we calculate all the negative values.
    bool seasonModifierIsExpense = (farmSeasonBonus < 0);
        //Treasury tax expense showing
        bool treasuryIsExpense = (treasuryIncomeDelta < 0);
    //The Row shows if its not 0 and has a value
    int incomeRows = 0;
    if (taxIncome != 0) incomeRows++;
    if (farmIncomeBased != 0) incomeRows++;
    if (farmSeasonBonus != 0 && !seasonModifierIsExpense) incomeRows++;
        if (treasuryIncomeDelta != 0 && !treasuryIsExpense) incomeRows++;
    if (commerceIncome != 0)  incomeRows++;
    if (industryIncome != 0)  incomeRows++;
    if (religiousIncome != 0) incomeRows++;
    if (maritimeIncome != 0) incomeRows++;

    int expenseRows = 0;
    if (mainUpkeep != 0) expenseRows++;
    if (armyUpkeep != 0) expenseRows++;
    if (buildingMaintenance != 0) expenseRows++;
    if (seasonModifierIsExpense) expenseRows++;
        if (treasuryIsExpense) expenseRows++;
    if (farmWorldEventGoldDelta != 0) expenseRows++;
    if (commerceWorldEventGoldDelta != 0) expenseRows++;
    if (industryWorldEventGoldDelta != 0) expenseRows++;
    if (religiousWorldEventGoldDelta != 0) expenseRows++;
    if (maritimeWorldEventGoldDelta != 0) expenseRows++;
    if (damagedIncomeLoss != 0) expenseRows++;

    int totalIncome = taxIncome + commerceIncome + industryIncome + religiousIncome + maritimeIncome + farmIncomeBased+ (farmSeasonBonus > 0 ? farmSeasonBonus : 0)+ (treasuryIncomeDelta > 0 ? treasuryIncomeDelta : 0);
    int totalExpense = mainUpkeep + armyUpkeep + buildingMaintenance + damagedIncomeLoss - worldEventGoldDelta+ (farmSeasonBonus < 0 ? -farmSeasonBonus : 0) + (treasuryIncomeDelta < 0 ? -treasuryIncomeDelta : 0);
    int goldNextTurn = totalIncome - totalExpense;

    float incomeSepH  = 0.f;
    if (incomeRows  > 0) incomeSepH  = sepH;

    float expenseSepH = 0.f;
    if (expenseRows > 0) expenseSepH = sepH;


    float tooltipW = 270.f;
        float tooltipH = titleH + padTop + incomeRows * rowH + incomeSepH + expenseRows * rowH + expenseSepH + 2 * rowH + sepH + rowH + padBot;

        float tooltipX = moneyTooltipX + 30.f;
        float tooltipY = moneyTooltipY + 30.f;
        if (tooltipX + tooltipW > 1910.f) tooltipX = moneyTooltipX - tooltipW - 12.f;
        if (tooltipY < 5.f) tooltipY = 5.f;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Background
    SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
    SDL_FRect background = {tooltipX, tooltipY, tooltipW, tooltipH};
    SDL_RenderFillRect(renderer, &background);

    // Title bar
    SDL_SetRenderDrawColor(renderer, 130, 100, 0, 255);
    SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, titleH};
    SDL_RenderFillRect(renderer, &titleBar);

    // Border
    SDL_SetRenderDrawColor(renderer, 180, 150, 30, 220);
    SDL_RenderRect(renderer, &background);

    // Title
    TTF_SetTextString(gameCurrentMoneyUiText, "Income", 0);
    TTF_SetTextColor(gameCurrentMoneyUiText, 255, 255, 255, 255);
    int textW, textH;
    TTF_GetTextSize(gameCurrentMoneyUiText, &textW, &textH);
    TTF_DrawRendererText(gameCurrentMoneyUiText,tooltipX + (tooltipW - textW) / 2.f, tooltipY + (titleH - textH) / 2.f);
    float lineY  = tooltipY + titleH + padTop;
    float labelX = tooltipX + 10.f;
    float rightX = tooltipX + tooltipW - 10.f;

    // Lambda row it skip if value is 0
    auto drawRow = [&](const char* label, int value, bool isExpense) {
        if (value == 0) return;

        TTF_SetTextString(gameMoneyIndicatorUiText, label, 0);
        TTF_SetTextColor(gameMoneyIndicatorUiText, 175, 170, 150, 255);
        TTF_DrawRendererText(gameMoneyIndicatorUiText, labelX, lineY);


        int displayValue = isExpense ? -std::abs(value) : value;
        std::string operatorString = (displayValue >= 0 ? "+" : "") + std::to_string(displayValue);
        TTF_SetTextString(gameMoneyIndicatorUiText, operatorString.c_str(), 0);
        TTF_SetTextColor(gameMoneyIndicatorUiText,
            displayValue >= 0 ? 100 : 220,
            displayValue >= 0 ? 220 : 60,
            60, 255);
        int operatorStringW, operatorStringH;
        TTF_GetTextSize(gameMoneyIndicatorUiText, &operatorStringW, &operatorStringH);
        TTF_DrawRendererText(gameMoneyIndicatorUiText, rightX - operatorStringW, lineY);
        lineY += rowH;
    };

    // Lambda to separate de different types ----------------
    auto drawSep = [&]() {
        SDL_SetRenderDrawColor(renderer, 80, 70, 20, 200);
        SDL_RenderLine(renderer,tooltipX + 6.f,  lineY + 2.f,tooltipX + tooltipW - 6.f, lineY + 2.f);
        lineY += sepH;
    };

    // Lambda total This one is always shown to show total income and total upkeep
    auto drawTotal = [&](const char* label, int value, bool isExpense) {
        TTF_SetTextString(gameMoneyIndicatorUiText, label, 0);
        TTF_SetTextColor(gameMoneyIndicatorUiText, 215, 215, 215, 255);
        TTF_DrawRendererText(gameMoneyIndicatorUiText, labelX, lineY);

        std::string operatorString = "";
        if (isExpense) {
            operatorString = "-" + std::to_string(std::abs(value));
        } else {
            operatorString = "+" + std::to_string(value);
        }
        TTF_SetTextString(gameMoneyIndicatorUiText, operatorString.c_str(), 0);
        if (isExpense) {
            TTF_SetTextColor(gameMoneyIndicatorUiText, 220, 60, 60, 255);
        } else {
            TTF_SetTextColor(gameMoneyIndicatorUiText, 127, 255, 0, 255);
        }
        int operatorStringW, operatorStringH;
        TTF_GetTextSize(gameMoneyIndicatorUiText, &operatorStringW, &operatorStringH);
        TTF_DrawRendererText(gameMoneyIndicatorUiText, rightX - operatorStringW, lineY);
        lineY += rowH;
    };

        // Incomes
        drawRow("Tax (Province)", taxIncome, false);
        drawRow("Tax (Farm)", farmIncomeBased, false);
        if (!seasonModifierIsExpense)//positive
            drawRow("Season Modifier (Farm)", farmSeasonBonus, false); //bonus = modified - based
        if (!treasuryIsExpense)
            drawRow("Treasury Tax Rate", treasuryIncomeDelta, false);
        drawRow("Tax (Commerce)", commerceIncome, false);
        drawRow("Tax (Industry)", industryIncome, false);
        drawRow("Tax (Religious)", religiousIncome, false);
        drawRow("Tax (Maritime)", maritimeIncome, false);

        if (incomeRows > 0) drawSep();

        // Expenses
        drawRow("Main Building Upkeep", mainUpkeep, true);
        drawRow("Army Upkeep",     armyUpkeep,          true);
        drawRow("Building Maint.", buildingMaintenance, true);
        if (seasonModifierIsExpense)
            drawRow("Season Modifier (Farm)", farmSeasonBonus, true); //negative season penalty
        if (treasuryIsExpense)
            drawRow("Treasury Tax Rate", treasuryIncomeDelta, true);
        drawRow("Damaged Buildings", damagedIncomeLoss, true);
        const WorldEventsData* activeGoldEventForLabel = GetActiveWorldEventData();
        std::string worldEventName = activeGoldEventForLabel ? activeGoldEventForLabel->name : "";
        std::string worldEventFarmGoldLabel  = worldEventName.empty() ? "World Event (Farm)"      : ("World Event (" + worldEventName + ") - Farm");
        std::string worldEventCommerceGoldLabel = worldEventName.empty() ? "World Event (Commerce)"  : ("World Event (" + worldEventName + ") - Commerce");
        std::string worldEventIndustryGoldLabel = worldEventName.empty() ? "World Event (Industry)"  : ("World Event (" + worldEventName + ") - Industry");
        std::string worldEventReligiousGoldLabel = worldEventName.empty() ? "World Event (Religious)" : ("World Event (" + worldEventName + ") - Religious");
        std::string worldEventMaritimeGoldLabel = worldEventName.empty() ? "World Event (Maritime)"  : ("World Event (" + worldEventName + ") - Maritime");
        drawRow(worldEventFarmGoldLabel.c_str(), farmWorldEventGoldDelta, false);
        drawRow(worldEventCommerceGoldLabel.c_str(), commerceWorldEventGoldDelta, false);
        drawRow(worldEventIndustryGoldLabel.c_str(), industryWorldEventGoldDelta, false);
        drawRow(worldEventReligiousGoldLabel.c_str(), religiousWorldEventGoldDelta, false);
        drawRow(worldEventMaritimeGoldLabel.c_str(), maritimeWorldEventGoldDelta, false);


    if (expenseRows > 0) drawSep();
    // Totals
    drawTotal("Total Income",  totalIncome,  false);
    drawTotal("Total Expense", totalExpense, true);
    drawSep();

    // Gold Next Turn
    TTF_SetTextString(gameMoneyIndicatorUiText, "Gold Next Turn", 0);
    TTF_SetTextColor(gameMoneyIndicatorUiText, 255, 230, 100, 255);
    TTF_DrawRendererText(gameMoneyIndicatorUiText, labelX, lineY);
    {
        std::string operatorString = "";
        if (goldNextTurn >= 0) {
            operatorString = "+" + std::to_string(goldNextTurn);
            TTF_SetTextString(gameMoneyIndicatorUiText, operatorString.c_str(), 0);
            TTF_SetTextColor(gameMoneyIndicatorUiText, 127, 255, 0, 255);
        } else {
            operatorString = std::to_string(goldNextTurn);
            TTF_SetTextString(gameMoneyIndicatorUiText, operatorString.c_str(), 0);
            TTF_SetTextColor(gameMoneyIndicatorUiText, 220, 60, 60, 255);
        }
        int operatorStringW, operatorStringH;
        TTF_GetTextSize(gameMoneyIndicatorUiText, &operatorStringW, &operatorStringH);
        TTF_DrawRendererText(gameMoneyIndicatorUiText, rightX - operatorStringW, lineY);
    }
}

    //FOOD HOVERED UI
    //FOOD HOVERED UI
    void RenderFoodTooltip() {
    if (!bMouseOnFoodIcon) return;

//calcul food from buildings + units food cost (placeholders)
        int rawFarmFoodProduced = 0;
        int rawMaritimeFoodProduced = 0;
        int buildingFoodUpkeepTotal = 0;
        int damagedFarmFoodLoss = 0;
        int damagedMaritimeFoodLoss = 0;
        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
            int settlement_index = (int)(&s - &settlements[0]);
            for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType bt = s.settlementData.buildings[slot_index];
                if (bt == BuildingType::None) continue;
                const BuildingData *bd = GetBuildingData(bt);
                if (!bd) continue;
                bool damaged = IsBuildingSlotDamaged(settlement_index, slot_index);
                FoodCategory food_category = GetFoodCategory(bt);

                switch (food_category) {
                    case FoodCategory::Farm: rawFarmFoodProduced += bd->foodProduced; break;
                    case FoodCategory::Maritime: rawMaritimeFoodProduced += bd->foodProduced; break;
                    default: break;
                }
                if (damaged) {
                    if (food_category == FoodCategory::Farm) damagedFarmFoodLoss += bd->foodProduced;
                    else if (food_category == FoodCategory::Maritime) damagedMaritimeFoodLoss += bd->foodProduced;
                }
                buildingFoodUpkeepTotal += bd->foodUpkeep;
            }
        }
         int unitsFoodTotal = 0; // placeholder
        const WorldEventsData* activeFoodEvent = GetActiveWorldEventData();
        float worldEventFarmFoodMultiplier = 1.0f;
        float worldEventMaritimeFoodMultiplier = 1.0f;
        if (activeFoodEvent) {
            worldEventFarmFoodMultiplier = activeFoodEvent->foodProductionFarmMultiplier;
            worldEventMaritimeFoodMultiplier = activeFoodEvent->foodProductionMaritimeMultiplier;
        }
        int farmFoodProducedModified = (int)std::round(rawFarmFoodProduced * worldEventFarmFoodMultiplier);
        int maritimeFoodProducedModified = (int)std::round(rawMaritimeFoodProduced * worldEventMaritimeFoodMultiplier);

        // combined delta from both categories
        int worldEventFoodDelta = (farmFoodProducedModified - rawFarmFoodProduced)+ (maritimeFoodProducedModified - rawMaritimeFoodProduced);

        // Season is calculated
        Date::Season currentFoodSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers foodSeasonMods = GetSeasonModifiers(currentFoodSeason);

        int damagedFarmFoodLossModified = (int)std::round(damagedFarmFoodLoss * worldEventFarmFoodMultiplier);
        int damagedMaritimeFoodLossModified = (int)std::round(damagedMaritimeFoodLoss * worldEventMaritimeFoodMultiplier);
        int totalDamagedFoodLoss = damagedFarmFoodLossModified + damagedMaritimeFoodLossModified;


        // mirrors the EndTurn granary distribution logic
        std::vector<int> ownedProvinceIDsPreview;
        for (int provID = 0; provID < (int)provinces.size(); provID++) {
            if (provinces[provID].owner == player.faction) ownedProvinceIDsPreview.push_back(provID);
        }
        int foodSurplusPerProvince = GetFoodSurplusPerProvince();
        std::unordered_map<int, int> perProvinceFoodDeltaPreview;
        for (int provID : ownedProvinceIDsPreview) perProvinceFoodDeltaPreview[provID] = 0;

        if (foodSurplusPerProvince < 0 && !ownedProvinceIDsPreview.empty()) {
            int perProvinceDeficit = -foodSurplusPerProvince;
            int totalShortfall = 0;
            for (int provID : ownedProvinceIDsPreview) {
                int stock = foodStoredByProvince.count(provID) ? foodStoredByProvince[provID] : 0;
                if (stock >= perProvinceDeficit) {
                    perProvinceFoodDeltaPreview[provID] -= perProvinceDeficit;
                } else {
                    perProvinceFoodDeltaPreview[provID] -= stock;
                    totalShortfall += (perProvinceDeficit - stock);
                }
            }
            if (totalShortfall > 0) {
                for (int provID : ownedProvinceIDsPreview) {
                    if (totalShortfall <= 0) break;
                    int stockAfterOwnPayment = (foodStoredByProvince.count(provID) ? foodStoredByProvince[provID] : 0)
                                               + perProvinceFoodDeltaPreview[provID];
                    if (stockAfterOwnPayment <= 0) continue;
                    int take = std::min(stockAfterOwnPayment, totalShortfall);
                    perProvinceFoodDeltaPreview[provID] -= take;
                    totalShortfall -= take;
                }
            }
        }
        else if (foodSurplusPerProvince > 0 && !ownedProvinceIDsPreview.empty()) {
            for (int provID : ownedProvinceIDsPreview) {
                int capacity = foodStorageCapacityByProvince.count(provID) ? foodStorageCapacityByProvince[provID] : 0;
                int stock = foodStoredByProvince.count(provID) ? foodStoredByProvince[provID] : 0;
                int newStock = std::min(stock + foodSurplusPerProvince, capacity);
                perProvinceFoodDeltaPreview[provID] = newStock - stock;
            }
        }


        int regionRowCount = (int)ownedProvinceIDsPreview.size();
        const float regionRowH = 22.f;
        float extraRegionHeight = (float)std::max(0, regionRowCount - 1) * regionRowH;
        const float foodRegionSeparatorHeight = 14.f;

        // Income/Expense breakdown values
        int netFoodBeforeSeason = (farmFoodProducedModified - damagedFarmFoodLossModified) + (maritimeFoodProducedModified - damagedMaritimeFoodLossModified);
        int seasonedNetFood = (int)std::round(netFoodBeforeSeason * foodSeasonMods.foodProductionMultiplier);
        int seasonFoodDelta = seasonedNetFood - netFoodBeforeSeason;
        //treasury
        float treasuryFoodModifierPreview = GetTreasuryModifiers(treasuryTaxRateIndex).foodProductionMultiplier;
        int treasuryFoodDelta = (int)std::round(netFoodBeforeSeason * treasuryFoodModifierPreview) - netFoodBeforeSeason;

        int totalFoodIncome = farmFoodProducedModified + maritimeFoodProducedModified + (seasonFoodDelta > 0 ? seasonFoodDelta : 0) + (treasuryFoodDelta > 0 ? treasuryFoodDelta:0);
        int totalFoodExpense = buildingFoodUpkeepTotal + totalDamagedFoodLoss + std::abs(unitsFoodTotal) + (seasonFoodDelta < 0 ? -seasonFoodDelta : 0) + (treasuryFoodDelta < 0 ? -treasuryFoodDelta:0);
        int netFoodThisTurnComputed = totalFoodIncome - totalFoodExpense;

        const float foodRowH = 20.f;
        const float foodSepH = 10.f;
        int foodIncomeRowCount = 2 + (seasonFoodDelta > 0 ? 1 : 0) + (treasuryFoodDelta > 0 ? 1 : 0);
        int foodExpenseRowCount = (unitsFoodTotal != 0 ? 1 : 0) + (buildingFoodUpkeepTotal != 0 ? 1 : 0)
                                 + (totalDamagedFoodLoss != 0 ? 1 : 0) + (seasonFoodDelta < 0 ? 1 : 0) + (treasuryFoodDelta < 0 ? 1 : 0);
        float foodSectionHeight = foodIncomeRowCount * foodRowH
                                 + foodSepH
                                 + foodExpenseRowCount * foodRowH
                                 + (foodExpenseRowCount > 0 ? foodSepH : 0.f)
                                 + foodRowH  // Total Income
                                 + foodRowH  // Total Expense
                                 + foodSepH
                                 + foodRowH; // Net Food This Turn
        float foodSectionHeightDelta = foodSectionHeight - 100.f;

    //Food hoved Rectangle
        float tooltipW = 260.f;
        float tooltipH = 280.f + extraRegionHeight + foodRegionSeparatorHeight + foodSectionHeightDelta;


        float tooltipX = foodTooltipX + 30.f;
        float tooltipY = foodTooltipY + 30.f;
        if (tooltipX + tooltipW > 1910.f) tooltipX = foodTooltipX - tooltipW - 12.f;
        if (tooltipY + tooltipH > 1075.f) tooltipY = 1075.f - tooltipH;
        if (tooltipY < 5.f) tooltipY = 5.f;

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        // Background
        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
        SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
        SDL_RenderFillRect(renderer, &bg);

        // Title bar
        SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
        SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, 28.f};
        SDL_RenderFillRect(renderer, &titleBar);
        //Text Title
        std::string currentFoodString = std::to_string(player.currentFood);
        TTF_SetTextString(gameFoodIndicatorUiText, currentFoodString.c_str() , 0);
        //color red/Green
        if (player.currentFood > 0) {
            TTF_SetTextColor(gameFoodIndicatorUiText, 0, 255, 0, 255); //Green positif
        }
        else {
            TTF_SetTextColor (gameFoodIndicatorUiText, 255, 0, 0, 255); //red if negatif
        }
        TTF_DrawRendererText(gameFoodIndicatorUiText, tooltipX + 25.f, tooltipY + 3.f);
        TTF_SetTextString (gameFoodIndicatorUiText, "Net Food This Turn", 0);
        TTF_SetTextColor (gameFoodIndicatorUiText, 255,255,255,255);
        TTF_DrawRendererText(gameFoodIndicatorUiText, tooltipX + 50.f, tooltipY + 3.f);

        //food stored amount
        std::string foodStoredString = "You have " + std::to_string (player.foodStored) + "/" + std::to_string (player.foodStorage) + " Food Stores.";
        TTF_SetTextString(gameCurrentFoodUiText,  foodStoredString.c_str(), 0);
        TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 5.f, tooltipY + 40.f);
        //Texture Food Stored
        SDL_FRect foodStoredRect = {tooltipX + 210.f, tooltipY + 38.f, 25.f, 25.f};
        SDL_RenderTexture(renderer, gameFoodStorageUiIcon, nullptr, &foodStoredRect);
        //surplus
        float rightEdge = tooltipX + tooltipW - 10.f;

        // Per-region surplus/deficit rows: region name on the left, granary stock changed on the right
        float regionRowY = tooltipY + 60.f;
        for (int provID : ownedProvinceIDsPreview) {
            int regionDelta = perProvinceFoodDeltaPreview[provID];

            std::string regionLabel = "Surplus: " + provinces[provID].name;
            TTF_SetTextString(gameCurrentFoodUiText, regionLabel.c_str(), 0);
            TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
            TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 5.f, regionRowY);

            std::string regionDeltaString = (regionDelta >= 0 ? std::string("+") : std::string("")) + std::to_string(regionDelta);
            TTF_SetTextString(gameCurrentFoodUiText, regionDeltaString.c_str(), 0);
            if (regionDelta >= 0) TTF_SetTextColor(gameCurrentFoodUiText, 0, 255, 0, 255);
            else                  TTF_SetTextColor(gameCurrentFoodUiText, 255, 0, 0, 255);
            int rdW, rdH;
            TTF_GetTextSize(gameCurrentFoodUiText, &rdW, &rdH);
            TTF_DrawRendererText(gameCurrentFoodUiText, rightEdge - rdW, regionRowY);

            regionRowY += regionRowH;
        }

        // Separator line between the region list and Units Upkeep
        SDL_SetRenderDrawColor(renderer, 90, 170, 140, 150);
        SDL_RenderLine(renderer, tooltipX + 5.f, regionRowY + 4.f, tooltipX + tooltipW - 5.f, regionRowY + 4.f);
        float shiftedY = tooltipY + extraRegionHeight + foodRegionSeparatorHeight;

        // NEW:
        // ~~~ Income / Expense breakdown (mirrors the Gold tooltip) ~~~
        float lineY = shiftedY + 82.f;
        float rightEdgeFood = tooltipX + tooltipW - 5.f;

        auto drawFoodRow = [&](const char* label, int value, bool isExpense, bool forceShow = false) {
            if (value == 0 && !forceShow) return;
            TTF_SetTextString(gameCurrentFoodUiText, label, 0);
            TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
            TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 5.f, lineY);

            int displayValue = isExpense ? -std::abs(value) : value;
            std::string valStr = (displayValue >= 0 ? "+" : "") + std::to_string(displayValue);
            TTF_SetTextString(gameCurrentFoodUiText, valStr.c_str(), 0);
            TTF_SetTextColor(gameCurrentFoodUiText,
                displayValue >= 0 ? 127 : 220,
                displayValue >= 0 ? 255 : 60,
                displayValue >= 0 ? 0   : 60, 255);
            int vW, vH;
            TTF_GetTextSize(gameCurrentFoodUiText, &vW, &vH);
            TTF_DrawRendererText(gameCurrentFoodUiText, rightEdgeFood - vW, lineY);
            lineY += foodRowH;
        };

        auto drawFoodSep = [&]() {
            SDL_SetRenderDrawColor(renderer, 90, 170, 140, 150);
            SDL_RenderLine(renderer, tooltipX + 5.f, lineY + 4.f, tooltipX + tooltipW - 5.f, lineY + 4.f);
            lineY += foodSepH;
        };

        auto drawFoodTotal = [&](const char* label, int value, bool isExpense) {
            TTF_SetTextString(gameCurrentFoodUiText, label, 0);
            TTF_SetTextColor(gameCurrentFoodUiText, 215, 215, 215, 255);
            TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 5.f, lineY);

            std::string valStr = isExpense ? ("-" + std::to_string(std::abs(value))) : ("+" + std::to_string(value));
            TTF_SetTextString(gameCurrentFoodUiText, valStr.c_str(), 0);
            TTF_SetTextColor(gameCurrentFoodUiText,
                isExpense ? 220 : 127,
                isExpense ? 60  : 255,
                isExpense ? 60  : 0, 255);
            int vW, vH;
            TTF_GetTextSize(gameCurrentFoodUiText, &vW, &vH);
            TTF_DrawRendererText(gameCurrentFoodUiText, rightEdgeFood - vW, lineY);
            lineY += foodRowH;
        };

        // Income
        std::string farmLabel = "Farm Production";
        if (activeFoodEvent && worldEventFarmFoodMultiplier != 1.0f) farmLabel += " (" + activeFoodEvent->name + ")";
        drawFoodRow(farmLabel.c_str(), farmFoodProducedModified, false, true);

        std::string maritimeLabel = "Maritime Production";
        if (activeFoodEvent && worldEventMaritimeFoodMultiplier != 1.0f) maritimeLabel += " (" + activeFoodEvent->name + ")";
        drawFoodRow(maritimeLabel.c_str(), maritimeFoodProducedModified, false, true);

        if (seasonFoodDelta > 0) drawFoodRow("Season Modifier", seasonFoodDelta, false);
        if (treasuryFoodDelta > 0) drawFoodRow("Treasury Tax Rate", treasuryFoodDelta, false);

        drawFoodSep();

        // Expense
        drawFoodRow("Units Upkeep", unitsFoodTotal, true);
        drawFoodRow("Building Upkeep", buildingFoodUpkeepTotal, true);
        drawFoodRow("Damaged Buildings", totalDamagedFoodLoss, true);
        if (seasonFoodDelta < 0) drawFoodRow("Season Modifier", seasonFoodDelta, true);
        if (treasuryFoodDelta < 0) drawFoodRow("Treasury Tax Rate", treasuryFoodDelta, true);
        if (foodExpenseRowCount > 0) drawFoodSep();

        // Totals
        drawFoodTotal("Total Income", totalFoodIncome, false);
        drawFoodTotal("Total Expense", totalFoodExpense, true);
        drawFoodSep();
        drawFoodTotal("Net Food This Turn", netFoodThisTurnComputed, netFoodThisTurnComputed < 0);

// Effects to show the user
    float effectsY = shiftedY + foodSectionHeightDelta;
    TTF_SetTextString(gameFoodIndicatorUiText, "Effects", 0);
    TTF_SetTextColor(gameFoodIndicatorUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameFoodIndicatorUiText, tooltipX + 90.f, effectsY + 190.f);

if (player.currentFood >= 300) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderPositifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (+3) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 0, 255, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "200% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //PositiveUiShow
    SDL_FRect populationPositiveGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gamePositiveUiIcon, nullptr, &populationPositiveGrowthIcon);
}
else if (player.currentFood >= 150 && player.currentFood < 300) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderPositifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (+2) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 0, 255, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "100% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //PositiveUiShow
    SDL_FRect populationPositiveGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gamePositiveUiIcon, nullptr, &populationPositiveGrowthIcon);
}
else if (player.currentFood >= 0 && player.currentFood < 150) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderPositifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (+1) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 0, 255, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "50% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //PositiveUiShow
    SDL_FRect populationPositiveGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gamePositiveUiIcon, nullptr, &populationPositiveGrowthIcon);
}
else if (player.currentFood < 0 && player.currentFood > -150) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderNegatifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (-2) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 0, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "-20% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //negativeUiShow
    SDL_FRect populationNegativeGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gameNegativeUiIcon, nullptr, &populationNegativeGrowthIcon);
}
else if (player.currentFood >= -150 && player.currentFood > -300) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderNegatifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (-4) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 0, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "-60% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //negativeUiShow
    SDL_FRect populationNegativeGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gameNegativeUiIcon, nullptr, &populationNegativeGrowthIcon);
}
else if (player.currentFood >= -300) {
    SDL_FRect publicOrderBonusIcon = {tooltipX + 5.f, effectsY + 215.f, 20, 20};
    SDL_RenderTexture(renderer, gamePublicOrderNegatifTexture, nullptr, &publicOrderBonusIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "Public Order :", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 215.f);
    TTF_SetTextString(gameCurrentFoodUiText, " (-6) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 0, 0, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 130.f, effectsY + 215.f);
    SDL_FRect populationGrowthIcon = {tooltipX - 2.f, effectsY + 230.f, 35, 35};
    SDL_RenderTexture(renderer, gamePopulationGrowth, nullptr, &populationGrowthIcon);
    TTF_SetTextString(gameCurrentFoodUiText, "-100% Base Population Growth \n                        (All Provinces) ", 0);
    TTF_SetTextColor(gameCurrentFoodUiText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameCurrentFoodUiText, tooltipX + 35.f, effectsY + 242.f);
    //negativeUiShow
    SDL_FRect populationNegativeGrowthIcon = {tooltipX + 15.f, effectsY + 255.f, 20.f, 10.f};
    SDL_RenderTexture(renderer, gameNegativeUiIcon, nullptr, &populationNegativeGrowthIcon);
}

// Border
SDL_SetRenderDrawColor(renderer, 90, 170, 140, 255);
SDL_RenderRect(renderer, &bg);

}
    //Population Hovered Ui Show
    void RenderPopulationTooltip() {

    if (!bMouseOnPopulationIcon) return;
        float tooltipX = populationTooltipX + 30.f;
        float tooltipY = populationTooltipY + 30.f;
        //Population hoved Rectangle
        float tooltipW = 260.f;
        float titleBarH = 28.f;
        float padH = 10.f;
        float wrapW = tooltipW - 10.f; //5px margin for each side
        float lineSpacing = 5.f;

        if (tooltipX + tooltipW > 1910.f) tooltipX = populationTooltipX - tooltipW - 12.f;
        if (tooltipY < 5.f) tooltipY = 5.f;
    const char *populationTitleStr = "";
    const char *populationDescriptionStr = "";
    const char *populationDescriptionYellowStr = "";
    const char *populationDescriptionGreenStr = "";//for peasantry and clergy
    const char *populationDescriptionRedStr = "";//For nobility
    int amount = 0;

    //peasantry
    if (hoveredPopulationType == 0) {
        amount = player.currentPeasantryAmount;
        populationTitleStr = "Peasantry";
        populationDescriptionStr = "The sound of the whetstone and the lowing of cattle return to the shires.There is enough labor to maintain the status quo.";
        populationDescriptionYellowStr = "Peasant manpower grows over time, and grows faster when food is plentiful. When peasants are recruited into armies, settleents are raided or sacked, or famine strikes, manpower will be lost.";
        populationDescriptionGreenStr = "When peasants are plentiful, the economy and construction time will improve, your kingdom will also be able to replenish armies faster.";
    }
    //Nobility
    else if (hoveredPopulationType == 1) {
        amount = player.currentNobilityAmount;
        populationTitleStr = "Nobility";
        populationDescriptionStr = "An established noble class ensures the King's peace. From the highest jarl to the lowest thegn, the chain of command is unbroken and effective.";
        populationDescriptionYellowStr = "Noble manpower grows over time, and can be increased by improving the Allegiance of your regions. When nobles are recruited into armies, settlements are raided or sacked, or famine strikes, manpower will be lost.";
        populationDescriptionRedStr = "Authority falters when the Lords are outnumbered by more than ten-to-one, or when the noble headcount falls too low to oversee the King's lands.";
    }
    //Clergy
    else if (hoveredPopulationType == 2) {
        amount = player.currentClergyAmount;
        populationTitleStr = "Clergy";
        populationDescriptionStr = "Humble chapels begin to rise, faith is the most important to have a united Kingdom. The faith is a flickering candle in the dark.";
        populationDescriptionYellowStr = "Clergy are trained over time in Abbeys and Monasteries throughout your kingdom. When settlements containing your churchers are sacked, clergy will be lost.";
        populationDescriptionGreenStr = "A large clergy brings improved Public Order, improved allegiance, faster Research Rate, and a decrease in monastery building costs and time.";
    }

    float labelX = 0.f;
    float rightX = 0.f;
    float rowH = 22.f;
    float sepH = 8.f;

    // calculate bonus building for population and death bonus
    int buildingBonus = 0;
    int buildingDeathBonus = 0;
    for (const auto& s : settlements) {
        if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
        for (BuildingType bt : s.settlementData.buildings) {
            if (bt == BuildingType::None) continue;
            const BuildingData* bd = GetBuildingData(bt);
            if (!bd) continue;
            if (hoveredPopulationType == 0) {
                buildingBonus += bd->peasantryBornBonus;
                buildingDeathBonus += bd->peasantryDeathBonus;
            }
            else if (hoveredPopulationType == 1) buildingBonus += bd->nobilityBornBonus;
            else if (hoveredPopulationType == 2) buildingBonus += bd->clergyTrainedBonus;
        }
    }

        // World Event multipliers
        float worldEventPopMultiplier = 1.0f;
        float worldEventDeathMultiplier = 1.0f;
        bool bFactionAffected = PlayerFactionAffectedSettlement();
        if (bFactionAffected) {
            if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
                if (hoveredPopulationType == 0) {
                    worldEventPopMultiplier = activeEvent->populationGrowthPaysantryMultiplier;
                    worldEventDeathMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathPaysantryMultiplier);
                } else if (hoveredPopulationType == 1) {
                    worldEventPopMultiplier = activeEvent->populationGrowthNobilityMultiplier;
                    worldEventDeathMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathNobilityMultiplier);
                } else if (hoveredPopulationType == 2) {
                    worldEventPopMultiplier = activeEvent->populationGrowthClergyMultiplier;
                    worldEventDeathMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathClergyMultiplier);
                }
            }
        }

        if (currentWorldsEvent == WorldEventsType::Justice) {
            worldEventDeathMultiplier = 1.0f;
            if (hoveredPopulationType == 0) worldEventPopMultiplier = GetJusticePaysantryGrowthMultiplier();
            else if (hoveredPopulationType == 1) worldEventPopMultiplier = GetJusticeNobilityGrowthMultiplier();
            else worldEventPopMultiplier = 1.0f;
        }

    // measure description before laying out the rec
        TTF_SetTextWrapWidth(gameCurrentPopulationUiText, (int)wrapW);

    TTF_SetTextString(gameCurrentPopulationUiText, populationDescriptionStr, 0);
    int descW, descH;
    TTF_GetTextSize(gameCurrentPopulationUiText, &descW, &descH);

    TTF_SetTextString(gameCurrentPopulationUiText, populationDescriptionYellowStr, 0);
    int yellowW, yellowH;
    TTF_GetTextSize(gameCurrentPopulationUiText, &yellowW, &yellowH);

    // Green or Red
    const char* bonusStr = (hoveredPopulationType == 1)
                           ? populationDescriptionRedStr
                           : populationDescriptionGreenStr;
    TTF_SetTextString(gameCurrentPopulationUiText, bonusStr, 0);
    int bonusW, bonusH;
    TTF_GetTextSize(gameCurrentPopulationUiText, &bonusW, &bonusH);

    float tooltipH = titleBarH + padH
                   + descH + lineSpacing
                   + yellowH + lineSpacing
                   + bonusH + padH;

        if (hoveredPopulationType == 0) tooltipH += 260.f;
        else if (hoveredPopulationType == 1) tooltipH += 260.f;
        else if (hoveredPopulationType == 2) tooltipH += 260.f;
        if (worldEventPopMultiplier != 1.0f) tooltipH += 20.f;   // ligne naissance (si tu l'as ajoutée)
        if (worldEventDeathMultiplier != 1.0f) tooltipH += 20.f; // ligne mort
        if (hoveredPopulationType == 0 && buildingDeathBonus != 0)tooltipH += 20.f;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
    SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
    SDL_RenderFillRect(renderer, &bg);

    SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
    SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, titleBarH};
    SDL_RenderFillRect(renderer, &titleBar);

    SDL_SetRenderDrawColor(renderer, 90, 170, 140, 255);
    SDL_RenderRect(renderer, &bg);

    // Titre
    TTF_SetTextWrapWidth(gamePopulationIndicatorUiText, 0);
    TTF_SetTextString(gamePopulationIndicatorUiText, populationTitleStr, 0);
    TTF_SetTextColor(gamePopulationIndicatorUiText, 255, 255, 255, 255);
    int titleW, titleH;
    TTF_GetTextSize(gamePopulationIndicatorUiText, &titleW, &titleH);
    TTF_DrawRendererText(gamePopulationIndicatorUiText,
        tooltipX + (tooltipW - titleW) / 2.f,
        tooltipY + (titleBarH - titleH) / 2.f);

    float currentY = tooltipY + titleBarH + padH / 2.f;

    // Text white description
    TTF_SetTextWrapWidth(gameCurrentPopulationUiText, (int)wrapW);
    TTF_SetTextString(gameCurrentPopulationUiText, populationDescriptionStr, 0);
    TTF_SetTextColor(gameCurrentPopulationUiText, 200, 200, 200, 255);
    TTF_DrawRendererText(gameCurrentPopulationUiText, tooltipX + 5.f, currentY);
    currentY += descH + lineSpacing;

    // Text yellow
    TTF_SetTextString(gameCurrentPopulationUiText, populationDescriptionYellowStr, 0);
    TTF_SetTextColor(gameCurrentPopulationUiText, 255, 255, 0, 255);
    TTF_DrawRendererText(gameCurrentPopulationUiText, tooltipX + 5.f, currentY);
    currentY += yellowH + lineSpacing;

    // green or red text
    if (bonusStr && bonusStr[0] != '\0') {
        TTF_SetTextString(gameCurrentPopulationUiText, bonusStr, 0);
        if (hoveredPopulationType == 1)
            TTF_SetTextColor(gameCurrentPopulationUiText, 220, 60, 60, 255);
        else
            TTF_SetTextColor(gameCurrentPopulationUiText, 80, 220, 80, 255);
        TTF_DrawRendererText(gameCurrentPopulationUiText, tooltipX + 5.f, currentY);
    }
        currentY += bonusH + lineSpacing;

        TTF_SetTextWrapWidth(gameCurrentPopulationUiText, 0);
float rightEdge2 = tooltipX + tooltipW - 5.f;

// similar values calculated like endTurn to show results
        float foodPopulationMultiplier = GetFoodPopulationGrowthMultiplier();
        Date::Season tooltipPopSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
        SeasonModifiers tooltipPopSeasonMods = GetSeasonModifiers(tooltipPopSeason);
        int baseBirth = 0, baseDeath = 0;
        //based on the different population type
        if (hoveredPopulationType == 0) {
            baseBirth = player.basePeasantryBirth;
            baseDeath = player.basePeasantryDeath;
        } else if (hoveredPopulationType == 1) {
            baseBirth = player.baseNobilityBirth;
            baseDeath = player.baseNobilityDeath;
        } else if (hoveredPopulationType == 2) {
            baseBirth = player.baseClergyGrowth;
            baseDeath = player.baseClergyDeath;
        }

        int effectiveBirths = (int)((float)(baseBirth + buildingBonus) * foodPopulationMultiplier * tooltipPopSeasonMods.birthRateMultiplier * worldEventPopMultiplier);
        int effectiveDeaths = (int)((float)(baseDeath + buildingDeathBonus) * tooltipPopSeasonMods.deathRateMultiplier * worldEventDeathMultiplier);
        int netChange = effectiveBirths - effectiveDeaths;
        // sous title
        TTF_SetTextString(gamePopulationIndicatorUiText, "This Turn", 0);
        TTF_SetTextColor(gamePopulationIndicatorUiText, 255, 255, 255, 255);
        int hW, hH;
        TTF_GetTextSize(gamePopulationIndicatorUiText, &hW, &hH);
        TTF_DrawRendererText(gamePopulationIndicatorUiText,
            tooltipX + (tooltipW - hW) / 2.f, currentY);
        currentY += hH + 8.f;

        // Lambda to show label lines and values are to the right
        auto drawStatRow = [&](const char* label, const std::string& valStr,
                               Uint8 r2, Uint8 g2, Uint8 b2) {
            TTF_SetTextString(gameCurrentPopulationUiText, label, 0);
            TTF_SetTextColor(gameCurrentPopulationUiText, 180, 180, 180, 255);
            TTF_DrawRendererText(gameCurrentPopulationUiText, tooltipX + 5.f, currentY);
            TTF_SetTextString(gameCurrentPopulationUiText, valStr.c_str(), 0);
            TTF_SetTextColor(gameCurrentPopulationUiText, r2, g2, b2, 255);
            int vW, vH;
            TTF_GetTextSize(gameCurrentPopulationUiText, &vW, &vH);
            TTF_DrawRendererText(gameCurrentPopulationUiText, rightEdge2 - vW, currentY);
            currentY += 20.f;
        };

        // actual population
        int curPop = (hoveredPopulationType == 0) ? player.currentPeasantryAmount
                   : (hoveredPopulationType == 1) ? player.currentNobilityAmount
                                                  : player.currentClergyAmount;
        drawStatRow("Current Population", std::to_string(curPop), 210, 210, 210);

        // base growth

        drawStatRow("Base Birth Rate", "+" + std::to_string(baseBirth), 100, 220, 60);

        if (buildingBonus != 0) {
            bool good = (buildingBonus > 0);
            drawStatRow("Building Bonus",
                        (good ? "+" : "") + std::to_string(buildingBonus),
                        good ? 100 : 220, good ? 220 : 60, 60);
        }
        float runningBirthsFloat = (float)(baseBirth + buildingBonus);
        int   runningBirthsInt   = baseBirth + buildingBonus;

        // Multiplicator population (food)
        int multiplierPopulation = (int)std::round((foodPopulationMultiplier - 1.0f) * 100.f);//was -19.999 so -19, round so goes to nearest whole integer which is -20
        bool multGood = (foodPopulationMultiplier >= 1.0f);
        runningBirthsFloat *= foodPopulationMultiplier;
        int newBirthsInt1 = (int)runningBirthsFloat;
        int foodBirthsDelta = newBirthsInt1 - runningBirthsInt;
        runningBirthsInt = newBirthsInt1;
        std::string multiplierPopulationStr = (multiplierPopulation >= 0 ? "+" : "") + std::to_string(multiplierPopulation)
            + "% (" + (foodBirthsDelta >= 0 ? "+" : "") + std::to_string(foodBirthsDelta) + ")";
        drawStatRow("Food Growth Multiplier", multiplierPopulationStr,
                    multGood ? 100 : 220, multGood ? 220 : 60, 60);

        // Season birth/death modifiers
        int seasonBirthPercent = (int)std::round((tooltipPopSeasonMods.birthRateMultiplier - 1.0f) * 100.f);
        bool seasonBirthGood = (tooltipPopSeasonMods.birthRateMultiplier >= 1.0f);
        runningBirthsFloat *= tooltipPopSeasonMods.birthRateMultiplier;
        int newBirthsInt2 = (int)runningBirthsFloat;
        int seasonBirthsDelta = newBirthsInt2 - runningBirthsInt;
        runningBirthsInt = newBirthsInt2;
        std::string seasonBirthStr = (seasonBirthPercent >= 0 ? "+" : "") + std::to_string(seasonBirthPercent)
            + "% (" + (seasonBirthsDelta >= 0 ? "+" : "") + std::to_string(seasonBirthsDelta) + ")";
        drawStatRow("Season Birth Modifier", seasonBirthStr,
                    seasonBirthGood ? 100 : 220, seasonBirthGood ? 220 : 60, 60);

        // World Event birth modifier (only shown when an event actually affects it)
        if (worldEventPopMultiplier != 1.0f) {
            int weBirthPercent = (int)std::round((worldEventPopMultiplier - 1.0f) * 100.f);
            bool weBirthGood = (worldEventPopMultiplier >= 1.0f);
            runningBirthsFloat *= worldEventPopMultiplier;
            int newBirthsInt3 = (int)runningBirthsFloat;
            int eventBirthsDelta = newBirthsInt3 - runningBirthsInt;
            runningBirthsInt = newBirthsInt3;
            std::string weBirthStr = (weBirthPercent >= 0 ? "+" : "") + std::to_string(weBirthPercent)
                + "% (" + (eventBirthsDelta >= 0 ? "+" : "") + std::to_string(eventBirthsDelta) + ")";
            std::string weBirthLabel = std::string(populationTitleStr) + " Birth (Event)";
            drawStatRow(weBirthLabel.c_str(), weBirthStr, weBirthGood ? 100 : 220, weBirthGood ? 220 : 60, 60);
        }
        // separator
        SDL_SetRenderDrawColor(renderer, 80, 70, 30, 200);
        SDL_RenderLine(renderer, tooltipX + 5.f, currentY, tooltipX + tooltipW - 5.f, currentY);
        currentY += 8.f;

        float runningDeathsFloat = (float)baseDeath;
        int   runningDeathsInt = baseDeath;


        drawStatRow("Base Death Rate", "+" + std::to_string(baseDeath), 220, 60, 60);
        if (hoveredPopulationType == 0 && buildingDeathBonus != 0) {
            // red if positive
            drawStatRow("Work Decease", (buildingDeathBonus >= 0 ? "+" : "") + std::to_string(buildingDeathBonus), buildingDeathBonus <= 0 ? 100 : 220, buildingDeathBonus <= 0 ? 220 : 60, 60);
            runningDeathsInt += buildingDeathBonus;
            runningDeathsFloat = (float)runningDeathsInt;
        }

        int seasonDeathPercent = (int)std::round((tooltipPopSeasonMods.deathRateMultiplier - 1.0f) * 100.f);
        bool seasonDeathGood = (tooltipPopSeasonMods.deathRateMultiplier <= 1.0f); // lower death rate is favorable
        runningDeathsFloat *= tooltipPopSeasonMods.deathRateMultiplier;
        int newDeathsInt1 = (int)runningDeathsFloat;
        int seasonDeathsDelta = newDeathsInt1 - runningDeathsInt;
        runningDeathsInt = newDeathsInt1;
        std::string seasonDeathStr = (seasonDeathPercent >= 0 ? "+" : "") + std::to_string(seasonDeathPercent)
            + "% (" + (seasonDeathsDelta >= 0 ? "+" : "") + std::to_string(seasonDeathsDelta) + ")";
        drawStatRow("Season Death Modifier", seasonDeathStr,
                    seasonDeathGood ? 100 : 220, seasonDeathGood ? 220 : 60, 60);

        // World Event death modifier (only shown when an event actually affects it)
        if (worldEventDeathMultiplier != 1.0f) {
            int weDeathPercent = (int)std::round((worldEventDeathMultiplier - 1.0f) * 100.f);
            bool weDeathGood = (worldEventDeathMultiplier <= 1.0f); // less death is good
            runningDeathsFloat *= worldEventDeathMultiplier;
            int newDeathsInt2 = (int)runningDeathsFloat;
            int eventDeathsDelta = newDeathsInt2 - runningDeathsInt;
            runningDeathsInt = newDeathsInt2;
            std::string weDeathStr = (weDeathPercent >= 0 ? "+" : "") + std::to_string(weDeathPercent)
                + "% (" + (eventDeathsDelta >= 0 ? "+" : "") + std::to_string(eventDeathsDelta) + ")";
            std::string deathSuffix = "";
            std::string weDeathLabel = std::string(populationTitleStr) + " Death" + deathSuffix;
            drawStatRow(weDeathLabel.c_str(), weDeathStr, weDeathGood ? 100 : 220, weDeathGood ? 220 : 60, 60);
        }
        // separator
        SDL_SetRenderDrawColor(renderer, 80, 70, 30, 200);
        SDL_RenderLine(renderer, tooltipX + 5.f, currentY, tooltipX + tooltipW - 5.f, currentY);
        currentY += 8.f;

        //Total
        drawStatRow("Total Births", "+" + std::to_string(effectiveBirths), 100, 220, 60);
        drawStatRow("Total Deaths", "-" + std::to_string(effectiveDeaths), 220, 60, 60);

        // separator
        SDL_SetRenderDrawColor(renderer, 80, 70, 30, 200);
        SDL_RenderLine(renderer, tooltipX + 5.f, currentY, tooltipX + tooltipW - 5.f, currentY);
        currentY += 8.f;

        // color green if positive and red if negative
        bool netPos = (netChange >= 0);
        drawStatRow("Net Change / Turn",
                    (netPos ? "+" : "") + std::to_string(netChange),
                    netPos ? 100 : 220, netPos ? 220 : 60, 60);
        }
    struct SeasonModifiers {
        int publicOrderBonus = 0;
        float foodProductionMultiplier = 1.0f;//xfoodProduced
        float birthRateMultiplier = 1.0f;//xBirthrate
        float deathRateMultiplier = 1.0f;//xdeathRate
        float incomeFarmMultiplier = 1.0f;//xIncome from farm modifier Income(Farm)
    };
    SeasonModifiers GetSeasonModifiers(Date::Season season) {
        switch (season) {
            case Date::Season::Winter: return { -2, 0.50f, 0.75f, 1.25f, 0.50f };
            case Date::Season::Spring: return {  1, 1.10f, 1.20f, 0.90f, 1.00f };
            case Date::Season::Summer: return {  2, 1.25f, 1.10f, 0.85f, 1.10f };
            case Date::Season::Autumn: return {  1, 1.50f, 1.05f, 0.95f, 1.00f };
        }
    }
    //treasury public order modifier.
    struct TreasuryModifiers {
        int publicOrderModifier = 0;
        float foodProductionMultiplier = 1.0f;//multiplicator
        float incomeMultiplier = 1.0f;//base
    };
    //5 rects so 5 cases
    TreasuryModifiers GetTreasuryModifiers(int taxRateIndex) {
        switch (taxRateIndex) {
            case 0: return {-8, 1.25f, 1.25f};//darkred
            case 1: return {-4, 1.10f, 1.10f};
            case 2: return {0, 1.0f, 1.0f};//neutral
            case 3: return {4, 0.90f, 0.90f};
            case 4: return {8, 0.75f, 0.75f };    //darkred
        }
    }


    //When hovered Season is true, the interface will show next to the mouse
    void RenderSeasonTooltip() {
        if (!bMouseOnSeasonIcon) return;

        float tooltipW = 260.f;
        float tooltipH = 270.f;
        float tooltipX = seasonTooltipX + 30.f;
        float tooltipY = seasonTooltipY - tooltipH + 290.f;

        if (tooltipX + tooltipW > 1910.f) tooltipX = seasonTooltipX - tooltipW - 12.f;
        if (tooltipY < 5.f) tooltipY = 5.f;
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        // Background
        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
        SDL_FRect background = {tooltipX, tooltipY, tooltipW, tooltipH};
        SDL_RenderFillRect(renderer, &background);

        // Title bar
        SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
        SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, 28.f};
        SDL_RenderFillRect(renderer, &titleBar);

        SDL_SetRenderDrawColor(renderer, 90, 170, 140, 255);
        SDL_RenderRect(renderer, &background);
        // Title Text change based
        const char *SeasonTitleString = "";
        Date::Season currentSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);

        const char *seasonTitleString = "";
        const char *seasonDescriptionString = "";

        switch (currentSeason) {
            case Date::Season::Winter:
                seasonTitleString = "Winter";
                seasonDescriptionString = "The land lies frozen and unforgiving. Stores dwindle, and only the well-prepared kingdoms will see the thaw.";

                break;
            case Date::Season::Spring:
                seasonTitleString = "Spring";
                seasonDescriptionString = "The frost recedes and fields turn green once more. New life stirs across the kingdom as families grow and crops take root.";
                break;
            case Date::Season::Summer:
                seasonTitleString = "Summer";
                seasonDescriptionString = "Long days and warm winds favor the realm. Harvests ripen under the sun and spirits run high among the people.";
                break;
            case Date::Season::Autumn:
                seasonTitleString = "Autumn";
                seasonDescriptionString = "Golden leaves fall as the harvest comes in. Granaries fill to the brim before the coming cold reminds all to prepare.";
                break;
        }
        //Title
        TTF_SetTextString(gameSeasonUiTitleText, seasonTitleString, 0);
        TTF_SetTextColor(gameSeasonUiTitleText, 255, 255, 255, 255);
        int titleW, titleH;
        TTF_GetTextSize(gameSeasonUiTitleText, &titleW, &titleH);
        TTF_DrawRendererText(gameSeasonUiTitleText, tooltipX + 90.f, tooltipY + 3.f);

        // Description et wrap
        float wrapW = tooltipW - 10.f;
        TTF_SetTextWrapWidth(gameSeasonUiSmallText, (int)wrapW);
        TTF_SetTextString(gameSeasonUiSmallText, seasonDescriptionString, 0);
        TTF_SetTextColor(gameSeasonUiSmallText, 200, 200, 200, 255);
        TTF_DrawRendererText(gameSeasonUiSmallText, tooltipX + 5.f, tooltipY + 36.f);

        //Effects
        TTF_SetTextString(gameSeasonUiTitleText, "Effects", 0);
        TTF_SetTextColor(gameSeasonUiTitleText, 255, 255, 255, 255);
        TTF_DrawRendererText(gameSeasonUiTitleText, tooltipX + 90.f, tooltipY + 130.f);


        //Should display the different bonuses and negatives based on current season
        float rightEdge = tooltipX + tooltipW - 10.f;
        const float iconSlot = 18.f;
        auto drawEffectRow = [&](float rowY, SDL_Texture* texture, const char* seasonEffects, const std::string& valStr, Uint8 r2, Uint8 g2, Uint8 b2, float textureZoom = 1.0f) {
            SDL_FRect slotRect = {tooltipX + 8.f, rowY - 1.f, iconSlot, iconSlot};

            if (texture) {
                float textureW = 0.f, textureH = 0.f;
                SDL_GetTextureSize(texture, &textureW, &textureH);

                float scale = 1.f;
                if (textureW > 0.f && textureH > 0.f) {
                    scale = std::min(iconSlot / textureW, iconSlot / textureH) * textureZoom;
                }
                float drawW = textureW * scale;
                float drawH = textureH * scale;

                // center inside the icon slot so different aspect ratios still align
                SDL_FRect iconRect = {
                    slotRect.x + (iconSlot - drawW) / 2.f,
                    slotRect.y + (iconSlot - drawH) / 2.f,
                    drawW, drawH
                };
                SDL_RenderTexture(renderer, texture, nullptr, &iconRect);

                // small positive/negative badge, bottom-right corner of the icon slot.
                bool isPositive = (g2 > r2);//positive if the number of g is higher than the number of r
                SDL_Texture* badgeTexture = isPositive ? gamePositiveUiIcon : gameNegativeUiIcon;
                if (badgeTexture) {
                    float badgeW = 12.f, badgeH = 6.f;
                    SDL_FRect badgeRect = {
                        slotRect.x + iconSlot - badgeW * 0.65f,
                        slotRect.y + iconSlot - badgeH * 0.65f,
                        badgeW, badgeH
                    };
                    SDL_RenderTexture(renderer, badgeTexture, nullptr, &badgeRect);
                }
            }

            TTF_SetTextWrapWidth(gameSeasonUiSmallText, 0);
            TTF_SetTextString(gameSeasonUiSmallText, seasonEffects, 0);
            TTF_SetTextColor(gameSeasonUiSmallText, 200, 200, 200, 255);
            TTF_DrawRendererText(gameSeasonUiSmallText, tooltipX + 8.f + iconSlot + 6.f, rowY);

            TTF_SetTextString(gameSeasonUiSmallText, valStr.c_str(), 0);
            TTF_SetTextColor(gameSeasonUiSmallText, r2, g2, b2, 255);
            int valueW, valueH;
            TTF_GetTextSize(gameSeasonUiSmallText, &valueW, &valueH);
            TTF_DrawRendererText(gameSeasonUiSmallText, rightEdge - valueW, rowY);
        };

        float rowY = tooltipY + 158.f;
        const float rowH = 22.f;
        //Should display the different bonuses and negatives based on current season
        //Winter -> hardest time, cold so more death rate, people are unhappy by the cold , no food are produced, birthrate is then less than normal
        //Texture zoom is default 1.f if not modified/added
        //INCOME Farm modifier. Winter less Income generated, Summer more. other 2 stay same
        if (currentSeason == Date::Season::Winter) {
            drawEffectRow(rowY, gamePublicOrderNegatifTexture, "Public Order","-2",220,60,60); rowY += rowH;
            drawEffectRow(rowY, gameFoodIconUi,"Food Production","-50%", 220, 60, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth, "Birth Rate","-25%", 220, 60, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth,"Death Rate", "+25%", 220, 60, 60,1.4f); rowY += rowH;
            drawEffectRow(rowY, gameCoinMoneyTexture, "Income(Farm) Modifier", "-50%", 220, 60, 60, 1.0f); rowY += rowH;
        }
        //Spring -> mild weather, growth season, new life begins after winter
        else if (currentSeason == Date::Season::Spring) {
            drawEffectRow(rowY, gamePublicOrderPositifTexture, "Public Order","+1",60,220, 60); rowY += rowH;
            drawEffectRow(rowY, gameFoodIconUi,"Food Production","+10%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth, "Birth Rate","+20%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth,"Death Rate","-10%",60, 220, 60, 1.4f); rowY += rowH;
        }
        //Summer -> warm weather, good conditions, high morale, Farm income increased
        else if (currentSeason == Date::Season::Summer) {
            drawEffectRow(rowY, gamePublicOrderPositifTexture, "Public Order",   "+2",   60, 220, 60); rowY += rowH;
            drawEffectRow(rowY, gameFoodIconUi,"Food Production","+25%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth, "Birth Rate","+10%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth,"Death Rate", "-15%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gameCoinMoneyTexture, "Income(Farm) Modifier", "+10%", 60, 220, 60, 1.0f); rowY += rowH;
        }
        //Autumn -> harvest season, best food production, population still happy, calm before winter
        else if (currentSeason == Date::Season::Autumn) {
            drawEffectRow(rowY, gamePublicOrderPositifTexture,"Public Order","+1",60,220,60); rowY += rowH;
            drawEffectRow(rowY, gameFoodIconUi,"Food Production","+50%", 60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth,"Birth Rate","+5%",  60, 220, 60, 1.4f); rowY += rowH;
            drawEffectRow(rowY, gamePopulationGrowth,"Death Rate","-5%",  60, 220, 60, 1.4f); rowY += rowH;
        }
    }


    //Texture for a resource type. expendable
    SDL_Texture* GetResourceTypeIcon(ResourceType type) {
        switch (type) {
            case ResourceType::Fish: return gameResourceFishIconTexture;
            case ResourceType::Lumber: return gameResourceLumberIconTexture;
            case ResourceType::Candle: return gameResourceCandleIconTexture;
            case ResourceType::Beer: return gameResourceBeerIconTexture;
            case ResourceType::GreenTea: return gameResourceGreenTeaIconTexture;
            case ResourceType::Wool: return gameResourceWoolIconTexture;
            case ResourceType::Iron: return gameResourceIronIconTexture;
            case ResourceType::Copper: return gameResourceCopperIconTexture;
            case ResourceType::Tin: return gameResourceTinIconTexture;
            case ResourceType::Silver: return gameResourceSilverIconTexture;
            case ResourceType::Gold: return gameResourceGoldIconTexture;
            case ResourceType::FishOil: return gameResourceFishOilIconTexture;
            case ResourceType::HardWood: return gameResourceHardWoodIconTexture;
            case ResourceType::Textile: return gameResourceTextileIconTexture;
            case ResourceType::Tools: return gameResourceToolsIconTexture;
            case ResourceType::CopperJewlery: return gameResourceCopperJewleryIconTexture;
            case ResourceType::Pewter: return gameResourcePewterIconTexture;
            case ResourceType::SilverCoins: return gameResourceSilverCoinsIconTexture;
            case ResourceType::GoldJewlery: return gameResourceGoldJewleryIconTexture;
            default:
                return nullptr;
        }
    }
public:

    //Need amount of raw resource to build the industryial building
    bool GetIndustryBuildingRawResource(BuildingType type, ResourceType &outResource) {
        switch (type) {

            //OilPress -> Fish (Fish Oil)
            case BuildingType::KnightOilPress_T1: case BuildingType::KnightOilPress_T2:
            case BuildingType::VikingOilPress_T1: case BuildingType::VikingOilPress_T2:
            case BuildingType::SamuraiOilPress_T1: case BuildingType::SamuraiOilPress_T2:
                outResource = ResourceType::Fish; return true;

                //Carpentry -> Lumber (HardWood)
            case BuildingType::KnightCarpentry_T1: case BuildingType::KnightCarpentry_T2:
            case BuildingType::VikingCarpentry_T1: case BuildingType::VikingCarpentry_T2:
            case BuildingType::SamuraiCarpentry_T1: case BuildingType::SamuraiCarpentry_T2:
                outResource = ResourceType::Lumber; return true;

                //Textile -> Wool (Textile)
            case BuildingType::KnightTextile_T1: case BuildingType::KnightTextile_T2: case BuildingType::KnightTextile_T3:
            case BuildingType::VikingTextile_T1: case BuildingType::VikingTextile_T2: case BuildingType::VikingTextile_T3:
            case BuildingType::SamuraiTextile_T1: case BuildingType::SamuraiTextile_T2: case BuildingType::SamuraiTextile_T3:
                outResource = ResourceType::Wool; return true;

                //Artisan -> Copper (Copper Jewlery)
            case BuildingType::KnightArtisan_T1: case BuildingType::KnightArtisan_T2: case BuildingType::KnightArtisan_T3:
            case BuildingType::VikingArtisan_T1: case BuildingType::VikingArtisan_T2: case BuildingType::VikingArtisan_T3:
            case BuildingType::SamuraiArtisan_T1: case BuildingType::SamuraiArtisan_T2: case BuildingType::SamuraiArtisan_T3:
                outResource = ResourceType::Copper; return true;

                //Tinsmith -> Tin (Pewter)
            case BuildingType::KnightTinsmith_T2: case BuildingType::KnightTinsmith_T3: case BuildingType::KnightTinsmith_T4:
            case BuildingType::VikingTinsmith_T2: case BuildingType::VikingTinsmith_T3: case BuildingType::VikingTinsmith_T4:
            case BuildingType::SamuraiTinsmith_T2: case BuildingType::SamuraiTinsmith_T3: case BuildingType::SamuraiTinsmith_T4:
                outResource = ResourceType::Tin; return true;

                //Mint -> Silver (Silver Coins)
            case BuildingType::KnightMint_T2: case BuildingType::KnightMint_T3: case BuildingType::KnightMint_T4:
            case BuildingType::VikingMint_T2: case BuildingType::VikingMint_T3: case BuildingType::VikingMint_T4:
            case BuildingType::SamuraiMint_T2: case BuildingType::SamuraiMint_T3: case BuildingType::SamuraiMint_T4:
                outResource = ResourceType::Silver; return true;

                //Forge -> Iron (Tools)
            case BuildingType::KnightForge_T3: case BuildingType::KnightForge_T4: case BuildingType::KnightForge_T5:
            case BuildingType::VikingForge_T3: case BuildingType::VikingForge_T4: case BuildingType::VikingForge_T5:
            case BuildingType::SamuraiForge_T3: case BuildingType::SamuraiForge_T4: case BuildingType::SamuraiForge_T5:
                outResource = ResourceType::Iron; return true;

                //Jeweller -> Gold (Gold Jewlery)
            case BuildingType::KnightJeweller_T3: case BuildingType::KnightJeweller_T4: case BuildingType::KnightJeweller_T5:
            case BuildingType::VikingJeweller_T3: case BuildingType::VikingJeweller_T4: case BuildingType::VikingJeweller_T5:
            case BuildingType::SamuraiJeweller_T3: case BuildingType::SamuraiJeweller_T4: case BuildingType::SamuraiJeweller_T5:
                outResource = ResourceType::Gold; return true;

            default:
                return false;
        }
    }
    //how much of that raw resource is needed per transformed material produced
    bool GetRawResourceForTransformed(ResourceType transformedType, ResourceType &outRawType, int &outConsumePerUnit) {
        const auto& db = GetBuildingDatabase();
        for (const auto& [buildingType, data] : db) {
            if (data.resourcesConsumed.empty()) continue;
            for (const auto& produced : data.resourcesProduced) {
                if (produced.type == transformedType) {
                    outRawType = data.resourcesConsumed[0].type;
                    outConsumePerUnit = data.resourcesConsumed[0].consume;
                    return true;
                }
            }
        }
        return false;
    }

private:
    // names inside ResourceData
    const char* GetResourceTypeName(ResourceType type) {
        const ResourceData* data = GetResourceData(type);
        return data ? data->name.c_str() : "Goods";//Goods if no the right type
    }
    //Tooptip for the goods storage
   void RenderGoodsStorageTooltip() {
    if (!bMouseOnGoodsStorageIcon) return;

    // Split goods into raw materials vs transformed goods 2 vectors
    std::vector<std::pair<ResourceType,int>> rawGoods;
    std::vector<std::pair<ResourceType,int>> transformedGoods;
    for (auto& [goodsType, amount] : goodsStoredByType) {
        const ResourceData* resData = GetResourceData(goodsType);
        bool isTransformed = resData && resData->goodsCategory == ResourceCategory::Transformed;
        (isTransformed ? transformedGoods : rawGoods).push_back({goodsType, amount});
    }
    auto sortByType = [](const auto& a, const auto& b) { return (int)a.first < (int)b.first; };
    std::sort(rawGoods.begin(), rawGoods.end(), sortByType);
    std::sort(transformedGoods.begin(), transformedGoods.end(), sortByType);

    const float rowH = 26.f;
    const float titleH = 28.f;
    const float subHeaderH = 22.f;
    const float padTop = 10.f;
    const float padBot = 10.f;
    const float sectionGap = 8.f;

    bool hasRaw = !rawGoods.empty();
    bool hasTransformed = !transformedGoods.empty();

    float contentH = 0.f;
    if (hasRaw) contentH += subHeaderH + (float)rawGoods.size() * rowH;
    if (hasTransformed) contentH += subHeaderH + (float)transformedGoods.size() * rowH;
    if (hasRaw && hasTransformed) contentH += sectionGap;
    if (!hasRaw && !hasTransformed) contentH = rowH;

    float tooltipW = 220.f;
    float tooltipH = titleH + padTop + contentH + padBot;

    float tooltipX = goodsStorageTooltipX + 30.f;
    float tooltipY = goodsStorageTooltipY + 30.f;
    if (tooltipX + tooltipW > 1910.f) tooltipX = goodsStorageTooltipX - tooltipW - 12.f;
    if (tooltipY + tooltipH > 1075.f) tooltipY = 1075.f - tooltipH;
    if (tooltipY < 5.f) tooltipY = 5.f;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Background
    SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
    SDL_FRect background = {tooltipX, tooltipY, tooltipW, tooltipH};
    SDL_RenderFillRect(renderer, &background);

    // Title bar
    SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
    SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, titleH};
    SDL_RenderFillRect(renderer, &titleBar);

    SDL_SetRenderDrawColor(renderer, 90, 170, 140, 255);
    SDL_RenderRect(renderer, &background);

    // Title
    TTF_SetTextString(gameGoodsStorageUiTitleText, "Goods Stored", 0);
    TTF_SetTextColor(gameGoodsStorageUiTitleText, 255, 255, 255, 255);
    int titleW, titleH2;
    TTF_GetTextSize(gameGoodsStorageUiTitleText, &titleW, &titleH2);
    TTF_DrawRendererText(gameGoodsStorageUiTitleText,
        tooltipX + (tooltipW - titleW) / 2.f, tooltipY + (titleH - titleH2) / 2.f);

    float lineY     = tooltipY + titleH + padTop / 2.f;
    float rightEdge = tooltipX + tooltipW - 10.f;
    const float iconSize = 18.f;

    if (!hasRaw && !hasTransformed) {
        TTF_SetTextString(gameGoodsStorageUiDescText, "No goods stored yet.", 0);
        TTF_SetTextColor(gameGoodsStorageUiDescText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameGoodsStorageUiDescText, tooltipX + 10.f, lineY);
        return;
    }

    //small section header
    auto drawSectionHeader = [&](const char* label, SDL_Color color) {
        TTF_SetTextString(gameGoodsStorageUiDescText, label, 0);
        TTF_SetTextColor(gameGoodsStorageUiDescText, color.r, color.g, color.b, 255);
        TTF_DrawRendererText(gameGoodsStorageUiDescText, tooltipX + 8.f, lineY);
        lineY += subHeaderH;
    };

    // draws one goods row (icon, name, amount)
    auto drawGoodsRow = [&](ResourceType type, int amount) {
        SDL_Texture* icon = GetResourceTypeIcon(type);
        if (icon) {
            SDL_FRect iconRect = {tooltipX + 8.f, lineY, iconSize, iconSize};
            SDL_RenderTexture(renderer, icon, nullptr, &iconRect);
        }

        TTF_SetTextString(gameGoodsStorageUiDescText, GetResourceTypeName(type), 0);
        TTF_SetTextColor(gameGoodsStorageUiDescText, 200, 200, 200, 255);
        TTF_DrawRendererText(gameGoodsStorageUiDescText, tooltipX + iconSize + 14.f, lineY);

        std::string amountStr = std::to_string(amount);
        TTF_SetTextString(gameGoodsStorageUiDescText, amountStr.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageUiDescText, 180, 230, 100, 255);
        int aw, ah;
        TTF_GetTextSize(gameGoodsStorageUiDescText, &aw, &ah);
        TTF_DrawRendererText(gameGoodsStorageUiDescText, rightEdge - aw, lineY);

        lineY += rowH;
    };

    if (hasRaw) {
        drawSectionHeader("Raw Materials", {210, 180, 120, 255});
        for (auto& [type, amount] : rawGoods) drawGoodsRow(type, amount);
    }

    if (hasRaw && hasTransformed) {
        SDL_SetRenderDrawColor(renderer, 70, 90, 85, 200);
        SDL_RenderLine(renderer, tooltipX + 6.f, lineY + 2.f, tooltipX + tooltipW - 6.f, lineY + 2.f);
        lineY += sectionGap;
    }

    if (hasTransformed) {
        drawSectionHeader("Transformed Goods", {130, 200, 190, 255});
        for (auto& [type, amount] : transformedGoods) drawGoodsRow(type, amount);
    }
}

    //
     void RenderGoodsManagerInfo() {
    if (!bGoodsProductionManagerPopup) return;

    //Background
    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    SDL_FRect goodsManagerBackground = {500.f, 150.f, 1000.f, 800.f};
    SDL_RenderFillRect(renderer, &goodsManagerBackground);
    SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
    SDL_RenderRect(renderer, &goodsManagerBackground);

    //Title bar
    SDL_SetRenderDrawColor(renderer, 130, 100, 0, 255);
    SDL_FRect goodsManagerTitleBar = {500.f, 150.f, 1000.f, 50.f};
    SDL_RenderFillRect(renderer, &goodsManagerTitleBar);

    TTF_SetTextString(gameGoodsStorageManagerTitleText, "Goods Production Manager", 0);
    TTF_SetTextColor(gameGoodsStorageManagerTitleText, 255, 255, 255, 255);
    int gmTitleW, gmTitleH;
    TTF_GetTextSize(gameGoodsStorageManagerTitleText, &gmTitleW, &gmTitleH);
    TTF_DrawRendererText(gameGoodsStorageManagerTitleText,
        goodsManagerTitleBar.x + (goodsManagerTitleBar.w - gmTitleW) / 2.f,
        goodsManagerTitleBar.y + (goodsManagerTitleBar.h - gmTitleH) / 2.f);

    //Rebuild click rects this frame
    goodsManagerMinusRects.clear();
    goodsManagerPlusRects.clear();
    goodsManagerToggleRects.clear();

    //ALL resource types that exist not just the ones own
    std::vector<ResourceType> rawGoodTypes;
    std::vector<ResourceType> transformedTypes;
    for (auto& [type, data] : GetResourceDatabase()) {
        (data.goodsCategory == ResourceCategory::Transformed ? transformedTypes : rawGoodTypes).push_back(type);
    }
    std::sort(rawGoodTypes.begin(), rawGoodTypes.end());
    std::sort(transformedTypes.begin(), transformedTypes.end());

    float columnX  = 520.f;
    float iconSize = 26.f;
    float rowH     = 46.f;

    //Fixed (non-scrolling) section headers
    TTF_SetTextString(gameGoodsStorageManagerTitleText, "Raw Goods", 0);
    TTF_SetTextColor(gameGoodsStorageManagerTitleText, 220, 200, 140, 255);
    TTF_DrawRendererText(gameGoodsStorageManagerTitleText, columnX, 218.f);

    TTF_SetTextString(gameGoodsStorageManagerTitleText, "Modified Goods", 0);
    TTF_SetTextColor(gameGoodsStorageManagerTitleText, 220, 200, 140, 255);
    TTF_DrawRendererText(gameGoodsStorageManagerTitleText, columnX, 568.f);

    //Draws one resource row at a given Y
    auto drawGoodsRow = [&](ResourceType type, float rowY) {
        int  storedAmount  = goodsStoredByType.count(type) ? goodsStoredByType[type] : 0;
        int  maxProduction = goodsMaxProductionByType.count(type) ? goodsMaxProductionByType[type] : -1;
        bool owned = goodsProducedThisTurnByType.count(type) > 0 || storedAmount > 0;

        const ResourceData* resourceDataForDefault = GetResourceData(type);
        bool isRawGood = resourceDataForDefault && resourceDataForDefault->goodsCategory == ResourceCategory::Raw;
        bool defaultEnabled = !(isRawGood && !owned);
        bool enabled = goodsProductionEnabledByType.count(type) ? goodsProductionEnabledByType[type] : defaultEnabled;

        Uint8 rowAlpha  = owned ? 255 : 100;
        Uint8 textShade = owned ? 220 : 110;

        //Icon
        SDL_Texture* icon = GetResourceTypeIcon(type);
        SDL_FRect iconRect = {columnX, rowY, iconSize, iconSize};
        if (icon) {
            SDL_SetTextureAlphaMod(icon, rowAlpha);
            SDL_RenderTexture(renderer, icon, nullptr, &iconRect);
            SDL_SetTextureAlphaMod(icon, 255);
        }

        //Name + current stored amount
        std::string nameLabel = std::string(GetResourceTypeName(type)) + " (" + std::to_string(storedAmount) + ")";
        TTF_SetTextString(gameGoodsStorageManagerDescText, nameLabel.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageManagerDescText, textShade, textShade, textShade, 255);
        TTF_DrawRendererText(gameGoodsStorageManagerDescText, columnX + iconSize + 10.f, rowY + 4.f);

        //Value per unit
        const ResourceData* resourceData = GetResourceData(type);
        int resourceValue = resourceData ? resourceData->ResourceValue : 0;
        float valueIconSize = 42.f;
        float valueX = 750.f;
        SDL_FRect valueIconRect = {valueX, rowY - 8.f, valueIconSize, valueIconSize};
        SDL_SetTextureAlphaMod(gameGoodsTradeValueTexture, rowAlpha);
        SDL_RenderTexture(renderer, gameGoodsTradeValueTexture, nullptr, &valueIconRect);
        SDL_SetTextureAlphaMod(gameGoodsTradeValueTexture, 255);

        std::string valueStr = std::to_string(resourceValue);
        TTF_SetTextString(gameGoodsStorageManagerDescText, valueStr.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageManagerDescText, owned ? 220 : 120, owned ? 180 : 120, owned ? 40 : 80, 255);
        float valueTextX = valueX + valueIconSize - 8.f;
        TTF_DrawRendererText(gameGoodsStorageManagerDescText, valueTextX, rowY + 4.f);
        int valueTextW = 0, valueTextH = 0;
        TTF_GetTextSize(gameGoodsStorageManagerDescText, &valueTextW, &valueTextH);

        int totalGoldValue = resourceValue * storedAmount;
        std::string totalValueStr = "(" + std::to_string(totalGoldValue) + ")";
        TTF_SetTextString(gameGoodsStorageManagerDescText, totalValueStr.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageManagerDescText, owned ? 220 : 120, owned ? 180 : 120, owned ? 40 : 80, 255);
        TTF_DrawRendererText(gameGoodsStorageManagerDescText, valueTextX + valueTextW + 1.0f, rowY + 4.f);

        //Minus button
        float minusX = 925.f;
        SDL_FRect minusRect = {minusX, rowY, 28.f, 28.f};
        SDL_SetTextureAlphaMod(gameGoodsManagerMinusTexture, rowAlpha);
        SDL_RenderTexture(renderer, gameGoodsManagerMinusTexture, nullptr, &minusRect);
        SDL_SetTextureAlphaMod(gameGoodsManagerMinusTexture, 255);
        if (owned) goodsManagerMinusRects.push_back({minusRect, type});

        //Max production amount
        std::string maxStr = (maxProduction < 0) ? "No Limit" : std::to_string(maxProduction);
        TTF_SetTextString(gameGoodsStorageManagerDescText, maxStr.c_str(), 0);
        TTF_SetTextColor(gameGoodsStorageManagerDescText, owned ? 230 : 120, owned ? 230 : 120, owned ? 150 : 120, 255);
        int maxW, maxH;
        TTF_GetTextSize(gameGoodsStorageManagerDescText, &maxW, &maxH);
        float maxNumX = minusX + 28.f + 10.f;
        float maxNumW = 90.f;
        TTF_DrawRendererText(gameGoodsStorageManagerDescText,
            maxNumX + (maxNumW - maxW) / 2.f, rowY + 4.f);

        //Plus button
        float plusX = maxNumX + maxNumW + 10.f;
        SDL_FRect plusRect = {plusX, rowY, 28.f, 28.f};
        SDL_SetTextureAlphaMod(gameGoodsManagerPlusTexture, rowAlpha);
        SDL_RenderTexture(renderer, gameGoodsManagerPlusTexture, nullptr, &plusRect);
        SDL_SetTextureAlphaMod(gameGoodsManagerPlusTexture, 255);
        if (owned) goodsManagerPlusRects.push_back({plusRect, type});

        //Toggle
        float toggleX = plusX + 28.f + 30.f + 250.f;
        SDL_FRect toggleRect = {toggleX, rowY, 28.f, 28.f};
        SDL_Texture* toggleTex = enabled ? gameToggleTaxSettlementTrue : gameToggleTaxSettlementFalse;
        SDL_SetTextureAlphaMod(toggleTex, rowAlpha);
        SDL_RenderTexture(renderer, toggleTex, nullptr, &toggleRect);
        SDL_SetTextureAlphaMod(toggleTex, 255);
        if (owned) goodsManagerToggleRects.push_back({toggleRect, type});

        TTF_SetTextString(gameGoodsStorageManagerDescText, "Produce", 0);
        TTF_SetTextColor(gameGoodsStorageManagerDescText, textShade > 150 ? 180 : 110, textShade > 150 ? 180 : 110, textShade > 150 ? 180 : 110, 255);
        TTF_DrawRendererText(gameGoodsStorageManagerDescText, toggleX + 34.f, rowY + 4.f);

        //Grey overlay when production is toggled off
        if (owned && !enabled) {
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 160);
            SDL_FRect disabledRowOverlay = {columnX - 10.f, rowY - 4.f, 1480.f - (columnX - 10.f), rowH - 6.f};
            SDL_RenderFillRect(renderer, &disabledRowOverlay);
        }
    };

    //The list of goods with the scroll
        auto renderScrollableGoodsList = [&](const std::vector<ResourceType>& types, const SDL_FRect& viewport, float& scrollOffset, SDL_FRect& trackRectOut, float& maxScrollOut, float& thumbHeightOut) {
        float contentHeight = (float)types.size() * rowH;
        float maxScroll = std::max(0.f, contentHeight - viewport.h);
        scrollOffset = std::clamp(scrollOffset, 0.f, maxScroll);
        maxScrollOut = maxScroll;
        SDL_Rect clipRect = { (int)viewport.x, (int)viewport.y, (int)viewport.w, (int)viewport.h };
        SDL_SetRenderClipRect(renderer, &clipRect);

        float rowY = viewport.y - scrollOffset;
        for (ResourceType t : types) {
            if (rowY + rowH >= viewport.y && rowY <= viewport.y + viewport.h) {
                drawGoodsRow(t, rowY);
            }
            rowY += rowH;
        }

        SDL_SetRenderClipRect(renderer, nullptr);

        //Scrollbar indicator
        if (maxScroll > 0.f) {
            float trackX = viewport.x + viewport.w - 6.f;
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 200);
            SDL_FRect track = {trackX - 4.f, viewport.y, 8.f, viewport.h};
            SDL_RenderFillRect(renderer, &track);
            trackRectOut = track; //clickable area to match the track
            float thumbH = std::max(20.f, viewport.h * (viewport.h / contentHeight));
            thumbHeightOut = thumbH;
            float thumbY = viewport.y + (viewport.h - thumbH) * (scrollOffset / maxScroll);
            SDL_SetRenderDrawColor(renderer, 180, 150, 60, 255);
            SDL_FRect thumb = {trackX - 4.f, thumbY, 8.f, thumbH};
            SDL_RenderFillRect(renderer, &thumb);
        }
        else {
            trackRectOut = {0.f, 0.f, 0.f, 0.f};
            thumbHeightOut = 0.f;
        }
    };

        renderScrollableGoodsList(rawGoodTypes, goodsManagerRawViewportRect, goodsManagerRawScrollOffset,goodsManagerRawScrollbarTrackRect, goodsManagerRawMaxScroll, goodsManagerRawThumbHeight);
        renderScrollableGoodsList(transformedTypes, goodsManagerModifiedViewportRect, goodsManagerModifiedScrollOffset,goodsManagerModifiedScrollbarTrackRect, goodsManagerModifiedMaxScroll, goodsManagerModifiedThumbHeight);

    //Button To return
    //Mouse detection Button Return
    float mouseXReturn;
    float mouseYReturn;
    SDL_GetMouseState(&mouseXReturn,&mouseYReturn);
    float lenghtXReturn;
    float lenghtYReturn;
    SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
    SDL_FPoint mouseReturnPt = {lenghtXReturn, lenghtYReturn};
    bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, GoodsProductionManagerReturnGame);
        //opacity

    Uint8 returnAlpha = bHoveredReturnButton ? 255 : 200;
    SDL_SetTextureAlphaMod(gameReturnButtons, returnAlpha);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
    RenderBoutonCercle(GoodsProductionManagerReturnGame, nullptr, gameReturnButtons, 255, 255, 255);
    SDL_SetTextureAlphaMod(gameReturnButtons, 255);
}

    //Render Repair tooltip
void RenderRepairTooltip() {
    if (!bMouseOnRepairIcon || hoveredRepairBuildingType == BuildingType::None) return;

    int repairCost = GetRepairCost(hoveredRepairBuildingType);
    const char* descText = "If you do not repair this building, it will slowly repair itself over time.";

    float tooltipW = 260.f;
    float titleH   = 28.f;
    float wrapW    = tooltipW - 20.f;

    TTF_SetTextWrapWidth(gameStatUIText, (int)wrapW);
    TTF_SetTextString(gameStatUIText, descText, 0);
    int descW, descH;
    TTF_GetTextSize(gameStatUIText, &descW, &descH);

    float costRowH = 26.f;
    float tooltipH = titleH + 10.f + (float)descH + 12.f + costRowH + 10.f;

    float tooltipX = repairTooltipX + 20.f;
    float tooltipY = repairTooltipY + 20.f;
    if (tooltipX + tooltipW > 1910.f) tooltipX = repairTooltipX - tooltipW - 12.f;
    if (tooltipY + tooltipH > 1075.f) tooltipY = 1075.f - tooltipH;
    if (tooltipY < 5.f) tooltipY = 5.f;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
    SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
    SDL_RenderFillRect(renderer, &bg);

    SDL_SetRenderDrawColor(renderer, 40, 90, 150, 255);
    SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, titleH};
    SDL_RenderFillRect(renderer, &titleBar);

    SDL_SetRenderDrawColor(renderer, 90, 140, 190, 255);
    SDL_RenderRect(renderer, &bg);

    TTF_SetTextWrapWidth(gameStatUITitleText, 0);
    TTF_SetTextString(gameStatUITitleText, "Repair", 0);
    TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
    TTF_DrawRendererText(gameStatUITitleText, tooltipX + 10.f, tooltipY + 4.f);

    float lineY = tooltipY + titleH + 6.f;

    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
    TTF_DrawRendererText(gameStatUIText, tooltipX + 10.f, lineY);
    TTF_SetTextWrapWidth(gameStatUIText, 0);
    lineY += (float)descH + 12.f;

    TTF_SetTextString(gameStatUIText, "Cost to repair:", 0);
    TTF_SetTextColor(gameStatUIText, 220, 220, 220, 255);
    TTF_DrawRendererText(gameStatUIText, tooltipX + 10.f, lineY + 4.f);
    int labelW, labelH;
    TTF_GetTextSize(gameStatUIText, &labelW, &labelH);

    float coinSize = 20.f;
    SDL_FRect coinRect = {tooltipX + 15.f + labelW, lineY, coinSize, coinSize};
    SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &coinRect);

    std::string costStr = std::to_string(repairCost);
    TTF_SetTextString(gameStatUIText, costStr.c_str(), 0);
    bool canAfford = player.currentGold >= repairCost;
    TTF_SetTextColor(gameStatUIText, canAfford ? 127 : 220, canAfford ? 255 : 60, canAfford ? 0 : 60, 255);
    TTF_DrawRendererText(gameStatUIText, coinRect.x + coinSize + 6.f, lineY + 4.f);
}


    //For Decrees, you can activate them for bonuses.
    // 3 different ones and each need a certain amount of raw goods and money. (candle, beer, greentea)
        //For Decrees, you can activate them for bonuses.
    void RenderDecreesInfoPopup() {
    if (!bDecreesInfoPopup) return;
        decreeEnactButtonRects.clear();
    // General ---
    //background
    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    SDL_FRect DecreesBackGroundRect = {400.f, 200.f, 1200, 700};
    SDL_RenderFillRect(renderer, &DecreesBackGroundRect);
    SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
    SDL_RenderRect(renderer, &DecreesBackGroundRect);

    //Title Background
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
    SDL_FRect DecreesTitleRect = {900.f, 185.f, 200, 40};
    SDL_RenderFillRect(renderer, &DecreesTitleRect);
    //Title
    TTF_SetTextString(gameDecreeTitleText, "Decrees", 0);
    TTF_SetTextColor(gameDecreeTitleText, 255,255,255,255);
    int decreeTitleW, decreeTitleH;
    TTF_GetTextSize(gameDecreeTitleText, &decreeTitleW, &decreeTitleH);
    TTF_DrawRendererText(gameDecreeTitleText,
        DecreesTitleRect.x + (DecreesTitleRect.w - decreeTitleW) / 2.f,
        DecreesTitleRect.y + (DecreesTitleRect.h - decreeTitleH) / 2.f);

    //SUB AREA -> 3 slots
    float cardMargin = 30.f;
    float cardGap = 30.f;
    float cardsTopY = DecreesBackGroundRect.y + 45.f;
    float cardsAreaW = DecreesBackGroundRect.w - cardMargin * 2.f;
    float cardW = (cardsAreaW - cardGap * 2.f) / 3.f;
    float cardH = 590.f;

    for (int slot = 0; slot < 3; slot++) {
        float cardX = DecreesBackGroundRect.x + cardMargin + slot * (cardW + cardGap);
        float cardY = cardsTopY;

        const DecreeData* decreeData = GetDecreeData(player.faction, slot);
        if (!decreeData) continue;

        //background of the Slot
        SDL_FRect cardRect = {cardX, cardY, cardW, cardH};
        SDL_SetRenderDrawColor(renderer, 25, 25, 25, 230);
        SDL_RenderFillRect(renderer, &cardRect);
        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
        SDL_RenderRect(renderer, &cardRect);

        //Slot title
        if (player.faction == FactionZone::Knight) {
            SDL_SetRenderDrawColor(renderer, 60, 50, 20, 255);
        }
        else if (player.faction == FactionZone::Viking) {
            SDL_SetRenderDrawColor(renderer, 60, 20, 20, 255);
        }
        else if (player.faction == FactionZone::Samurai) {
            SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
        }
        SDL_FRect cardTitleBar = {cardX, cardY, cardW, 40.f};
        SDL_RenderFillRect(renderer, &cardTitleBar);
        TTF_SetTextString(gameDecreeSousTitleText, decreeData->name.c_str(), 0);
        TTF_SetTextColor(gameDecreeSousTitleText, 240, 220, 160, 255);
        int nameW, nameH;
        TTF_GetTextSize(gameDecreeSousTitleText, &nameW, &nameH);
        TTF_DrawRendererText(gameDecreeSousTitleText,
            cardTitleBar.x + (cardTitleBar.w - nameW) / 2.f,
            cardTitleBar.y + (cardTitleBar.h - nameH) / 2.f);

        //Cooldown / Duration row
        float infoRowY = cardY + 45.f;
        float infoIconSize = 16.f;
        float infoIconGap = 4.f;

        //Cooldown label, icon, number
        std::string cooldownLabelStr = "Cooldown:";
        TTF_SetTextString(gameDecreeDescText, cooldownLabelStr.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, 220, 220, 220, 255);
        TTF_DrawRendererText(gameDecreeDescText, cardX + 15.f, infoRowY);
        int cooldownLabelW, cooldownLabelH;
        TTF_GetTextSize(gameDecreeDescText, &cooldownLabelW, &cooldownLabelH);

        float cooldownIconX = cardX + 15.f + cooldownLabelW + infoIconGap;
        SDL_FRect cooldownIconRect = {cooldownIconX, infoRowY, infoIconSize, infoIconSize};
        SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &cooldownIconRect);

        std::string cooldownNumStr = std::to_string(decreeData->decreeCooldown);
        TTF_SetTextString(gameDecreeDescText, cooldownNumStr.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, 220, 220, 220, 255);
        TTF_DrawRendererText(gameDecreeDescText, cooldownIconX + infoIconSize + infoIconGap, infoRowY);

        //Duration label, icon, number
        std::string durationLabelStr = "Duration:";
        TTF_SetTextString(gameDecreeDescText, durationLabelStr.c_str(), 0);
        int durationLabelW, durationLabelH;
        TTF_GetTextSize(gameDecreeDescText, &durationLabelW, &durationLabelH);

        std::string durationNumStr = std::to_string(decreeData->decreeDuration);
        TTF_SetTextString(gameDecreeDescText, durationNumStr.c_str(), 0);
        int durationNumW, durationNumH;
        TTF_GetTextSize(gameDecreeDescText, &durationNumW, &durationNumH);

        float durationTotalW = durationLabelW + infoIconGap + infoIconSize + infoIconGap + durationNumW;
        float durationStartX = cardX + cardW - 15.f - durationTotalW;

        TTF_SetTextString(gameDecreeDescText, durationLabelStr.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, 220, 220, 220, 255);
        TTF_DrawRendererText(gameDecreeDescText, durationStartX, infoRowY);

        float durationIconX = durationStartX + durationLabelW + infoIconGap;
        SDL_FRect durationIconRect = {durationIconX, infoRowY, infoIconSize, infoIconSize};
        SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &durationIconRect);

        TTF_SetTextString(gameDecreeDescText, durationNumStr.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, 220, 220, 220, 255);
        TTF_DrawRendererText(gameDecreeDescText, durationIconX + infoIconSize + infoIconGap, infoRowY);

        //Texture Image
        SDL_FRect imageRect = {cardX + 15.f, infoRowY + 24.f, cardW - 30.f, 175.f};
        SDL_SetRenderDrawColor(renderer, 20, 40, 15, 255);
        SDL_RenderFillRect(renderer, &imageRect);
        SDL_Texture* decreeTexture = GetDecreeTexture(player.faction, slot);
        if (decreeTexture) SDL_RenderTexture(renderer, decreeTexture, nullptr, &imageRect);

        //Description (effects)
        float descY = imageRect.y + imageRect.h + 15.f;
        TTF_SetTextWrapWidth(gameDecreeDescText, (int)(cardW - 30.f));
        TTF_SetTextString(gameDecreeDescText, decreeData->description.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, 210, 210, 210, 255);
        TTF_DrawRendererText(gameDecreeDescText, cardX + 15.f, descY);
        TTF_SetTextWrapWidth(gameDecreeDescText, 0);

        //Affordability checks
        int haveResourceAmount = goodsStoredByType.count(decreeData->costResourceType) ? goodsStoredByType[decreeData->costResourceType] : 0;
        bool bHasEnoughResource = haveResourceAmount >= decreeData->costResourceAmount;
        bool bHasEnoughGold = player.currentGold >= decreeData->decreeCost;
        bool bCanAfford = bHasEnoughResource && bHasEnoughGold;

        //Decree activity state
        bool bIsActive = decreeDurationRemaining.count(slot) > 0;
        bool bIsCooldown = decreeCooldownRemaining.count(slot) > 0;
        bool bClickable = !bIsActive && !bIsCooldown && bCanAfford;//button can be clicked if all false

        //Status message box
        float statusY = cardY + cardH - 200.f;
        SDL_SetRenderDrawColor(renderer, 15, 15, 15, 180);
        SDL_FRect statusRect = {cardX + 10.f, statusY, cardW - 20.f, 80.f};
        SDL_RenderFillRect(renderer, &statusRect);
        SDL_SetRenderDrawColor(renderer, 90, 90, 90, 150);
        SDL_RenderRect(renderer, &statusRect);

        std::string statusStr;
        SDL_Color statusColor = {220, 220, 220, 255};
        if (bIsActive) {
            statusStr = "Active - " + std::to_string(decreeDurationRemaining[slot]) + " turn(s) remaining.";
            statusColor = {100, 220, 255, 255};
        } else if (bIsCooldown) {
            statusStr = "On cooldown - " + std::to_string(decreeCooldownRemaining[slot]) + " turn(s) remaining.";
            statusColor = {180, 180, 180, 255};
        } else if (bCanAfford) {
            statusStr = "This decree is available.";
        } else {
            statusStr = "You can not afford to enact this decree.";
            statusColor = {220, 60, 60, 255};
        }

        TTF_SetTextWrapWidth(gameDecreeDescText, (int)(cardW - 40.f));
        TTF_SetTextString(gameDecreeDescText, statusStr.c_str(), 0);
        TTF_SetTextColor(gameDecreeDescText, statusColor.r, statusColor.g, statusColor.b, 255);
        int statusW, statusH;
        TTF_GetTextSize(gameDecreeDescText, &statusW, &statusH);
        TTF_DrawRendererText(gameDecreeDescText,
            statusRect.x + (statusRect.w - statusW) / 2.f,
            statusRect.y + (statusRect.h - statusH) / 2.f);
        TTF_SetTextWrapWidth(gameDecreeDescText, 0);

        //Cost row (resource + gold), colored green if affordable, red if not
        float costY = cardY + cardH - 90.f;
        SDL_SetRenderDrawColor(renderer, 15, 15, 15, 200);
        SDL_FRect costRow = {cardX + 10.f, costY, cardW - 20.f, 35.f};
        SDL_RenderFillRect(renderer, &costRow);

        //Resource cost (left side)
        SDL_Texture* costIcon = GetResourceTypeIcon(decreeData->costResourceType);
        SDL_FRect costIconRect = {costRow.x + 5.f, costRow.y + 5.f, 25.f, 25.f};
        if (costIcon) SDL_RenderTexture(renderer, costIcon, nullptr, &costIconRect);

        std::string resourceCostStr = "-" + std::to_string(decreeData->costResourceAmount);
        TTF_SetTextString(gameDecreeDescText, resourceCostStr.c_str(), 0);
        if (bHasEnoughResource) TTF_SetTextColor(gameDecreeDescText, 127, 255, 0, 255);
        else TTF_SetTextColor(gameDecreeDescText, 220, 60, 60, 255);
        TTF_DrawRendererText(gameDecreeDescText, costIconRect.x + 32.f, costIconRect.y + 3.f);

        //Gold cost (right side)
        float goldIconSize = 25.f;
        SDL_FRect goldIconRect = {costRow.x + costRow.w - 90.f, costRow.y + 5.f, goldIconSize, goldIconSize};
        SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &goldIconRect);

        std::string goldCostStr = "-" + std::to_string(decreeData->decreeCost);
        TTF_SetTextString(gameDecreeDescText, goldCostStr.c_str(), 0);
        if (bHasEnoughGold) TTF_SetTextColor(gameDecreeDescText, 255, 255, 255, 255);
        else TTF_SetTextColor(gameDecreeDescText, 220, 60, 60, 255);
        TTF_DrawRendererText(gameDecreeDescText, goldIconRect.x + 32.f, goldIconRect.y + 3.f);

        //Button Enact
        SDL_FRect enactButtonRect = {cardX + 10.f, cardY + cardH - 45.f, cardW - 20.f, 35.f};
        //Mouse detection
        float mouseXEnact;
        float mouseYEnact;
        SDL_GetMouseState(&mouseXEnact, &mouseYEnact);
        float lenghtXEnact;
        float lenghtYEnact;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXEnact, mouseYEnact, &lenghtXEnact, &lenghtYEnact);
        SDL_FPoint mouseEnactPt = {lenghtXEnact,lenghtYEnact};
        bool bHoveredEnact = SDL_PointInRectFloat(&mouseEnactPt, &enactButtonRect);

        SDL_Color enactBg;
        const char* enactLabel = "Enact";
        if (bIsActive) { enactBg = {40, 70, 90, 255}; enactLabel = "Active"; }
        else if (bIsCooldown) { enactBg = {50, 50, 50, 255}; enactLabel = "Cooldown"; }
        else {
            if (bClickable && bHoveredEnact) {
                enactBg = {60, 95, 140, 255};
            }else {
                enactBg = {40, 70, 110, 255};
            }
            enactLabel = "Enact";
        }

        SDL_SetRenderDrawColor(renderer, enactBg.r, enactBg.g, enactBg.b, 255);
        SDL_RenderFillRect(renderer, &enactButtonRect);
        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
        SDL_RenderRect(renderer, &enactButtonRect);
        TTF_SetTextString(gameDecreeSousTitleText, enactLabel, 0);
        TTF_SetTextColor(gameDecreeSousTitleText, bClickable ? 255 : 150, bClickable ? 255 : 150, bClickable ? 255 : 150, 255);
        int enactW, enactH;
        TTF_GetTextSize(gameDecreeSousTitleText, &enactW, &enactH);
        TTF_DrawRendererText(gameDecreeSousTitleText,
            enactButtonRect.x + (enactButtonRect.w - enactW) / 2.f,
            enactButtonRect.y + (enactButtonRect.h - enactH) / 2.f);

        if (bClickable) {
            decreeEnactButtonRects.push_back({enactButtonRect, slot});
        }
    }
    //Mouse detection Button Return
     float mouseXReturn;
     float mouseYReturn;
     SDL_GetMouseState(&mouseXReturn,&mouseYReturn);
     float lenghtXReturn;
     float lenghtYReturn;
     SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
     SDL_FPoint mouseReturnPt = {lenghtXReturn, lenghtYReturn};
     bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, DecreesButtonReturnGame);
    //ButtonToReturn
    Uint8 returnAlpha = bHoveredReturnButton ? 255 : 200;
    SDL_SetTextureAlphaMod(gameReturnButtons, returnAlpha);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
    RenderBoutonCercle(DecreesButtonReturnGame, nullptr, gameReturnButtons, 0, 0, 0);
    SDL_SetTextureAlphaMod(gameReturnButtons, 255);
    }
    /*
     *Objectives
     * Win Condition to show the player what he must do to complete the campaign and also see progress.
     * +
     * Show current missions. (Need own mecanic)
     */
    SDL_Texture* GetWinConditionSectionIcon(WinConditionCategory category, WinConditionLength length) {
        bool isShort = (length == WinConditionLength::Short);
        if (category == WinConditionCategory::Conquest)
            return isShort ? gameWinConditionConquestShortIconTexture : gameWinConditionConquestLongIconTexture;
        if (category == WinConditionCategory::Construction)
            return isShort ? gameWinConditionConstructionShortIconTexture : gameWinConditionConstructionLongIconTexture;
        if (category == WinConditionCategory::Trade)
            return isShort ? gameWinConditionTradeShortIconTexture : gameWinConditionTradeLongIconTexture;
        return nullptr;
    }
    void RenderVictorySection(float x, float y, float w, float h, WinConditionCategory category, WinConditionLength length, SDL_Texture* icon) {
        const WinConditionData* data = GetWinConditionData(category, length);
        if (!data) return;

        if (player.faction == FactionZone::Knight)       SDL_SetRenderDrawColor(renderer, 60, 50, 20, 255);
        else if (player.faction == FactionZone::Viking)  SDL_SetRenderDrawColor(renderer, 60, 20, 20, 255);
        else if (player.faction == FactionZone::Samurai) SDL_SetRenderDrawColor(renderer, 25, 65, 55, 255);
        float titleH = 30.f;
        SDL_FRect titleBar = {x, y, w, titleH};
        SDL_RenderFillRect(renderer, &titleBar);

        TTF_SetTextString(gameObjectivesSousTitleText, data->name.c_str(), 0);
        TTF_SetTextColor(gameObjectivesSousTitleText, 240, 220, 160, 255);
        int nameW, nameH;
        TTF_GetTextSize(gameObjectivesSousTitleText, &nameW, &nameH);
        TTF_DrawRendererText(gameObjectivesSousTitleText,
        titleBar.x + (titleBar.w - nameW) / 2.f,
        titleBar.y + (titleBar.h - nameH) / 2.f);

        float contentTop = y + titleH + 8.f;
        float contentBottom = y + h - 8.f;
        float iconPad = 12.f;
        float desiredIconSize = std::clamp(w * 0.22f, 55.f, 85.f);
        float availableIconSpace = std::max(20.f, contentBottom - contentTop - 4.f);
        float iconSize = icon ? std::min(desiredIconSize, availableIconSpace) : 0.f;
        float wrapW = icon ? (w - iconSize - iconPad * 2.f - 10.f) : (w - 20.f);

        float lineY = contentTop;
        for (int i = 0; i < (int)data->objectives.size(); i++) {
           const auto& objective = data->objectives[i];
           std::string line = FormatWinConditionObjective(objective);

            TTF_SetTextWrapWidth(gameObjectivesDescText, (int)wrapW);
            TTF_SetTextString(gameObjectivesDescText, line.c_str(), 0);
            TTF_SetTextColor(gameObjectivesDescText, 220, 220, 220, 255);
            TTF_DrawRendererText(gameObjectivesDescText, x + 10.f, lineY);
            int descW, descH;
            TTF_GetTextSize(gameObjectivesDescText, &descW, &descH);
            TTF_SetTextWrapWidth(gameObjectivesDescText, 0);
            lineY += descH + 3.f;

            int currentAmount = GetWinConditionProgress(category, i);
            std::string currentStr = "(Current: " + std::to_string(currentAmount) + ")";
            TTF_SetTextString(gameObjectivesDescText, currentStr.c_str(), 0);
            bool met = currentAmount >= objective.targetAmount;
            TTF_SetTextColor(gameObjectivesDescText, met ? 127 : 220, met ? 255 : 200, met ? 0 : 100, 255);
            TTF_DrawRendererText(gameObjectivesDescText, x + 10.f, lineY);
            lineY += 18.f;
        }

        if (icon) {
            float iconY = contentTop;
            SDL_FRect iconRect = {x + w - iconSize - iconPad, iconY, iconSize, iconSize};

            SDL_SetRenderDrawColor(renderer, 15, 15, 15, 200);
            SDL_FRect iconFrame = {iconRect.x - 4.f, iconRect.y - 4.f, iconSize + 8.f, iconSize + 8.f};
            SDL_RenderFillRect(renderer, &iconFrame);
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderRect(renderer, &iconFrame);

            SDL_RenderTexture(renderer, icon, nullptr, &iconRect);
        }
}
    void RenderVictoryConditionsTab(const SDL_FRect& background) {
        WinConditionCategory columns[3] = {
            WinConditionCategory::Conquest,
            WinConditionCategory::Construction,
            WinConditionCategory::Trade
        };

        float cardMargin = 20.f;
        float cardGap = 15.f;
        float columnsTopY = background.y + 100.f;
        float ultimateBarHeight = 90.f;
        float ultimateBarGap = 15.f;
        float bottomMargin = 15.f;
        float columnsAreaW = background.w - cardMargin * 2.f;
        float columnW = (columnsAreaW - cardGap * 2.f) / 3.f;
        float columnsAreaH = background.h - 100.f - ultimateBarHeight - ultimateBarGap - bottomMargin;
        float sectionH = columnsAreaH / 2.f; // Short and long has same slot

        float middleColumnX = background.x + cardMargin + (columnW + cardGap);

        for (int c = 0; c < 3; c++) {
            float columnX = background.x + cardMargin + c * (columnW + cardGap);


            SDL_SetRenderDrawColor(renderer, 25, 25, 25, 230);
            SDL_FRect columnRect = {columnX, columnsTopY, columnW, columnsAreaH};
            SDL_RenderFillRect(renderer, &columnRect);
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderRect(renderer, &columnRect);

            RenderVictorySection(columnX, columnsTopY, columnW, sectionH,
                columns[c], WinConditionLength::Short, GetWinConditionSectionIcon(columns[c], WinConditionLength::Short));
            //small line
            SDL_SetRenderDrawColor(renderer, 90, 75, 35, 200);
            SDL_RenderLine(renderer, columnX + 4.f, columnsTopY + sectionH, columnX + columnW - 4.f, columnsTopY + sectionH);

            RenderVictorySection(columnX, columnsTopY + sectionH, columnW, sectionH,
                columns[c], WinConditionLength::Long, GetWinConditionSectionIcon(columns[c], WinConditionLength::Long));
        }

    // Ultimate Victory
        float ultimateY = columnsTopY + columnsAreaH + ultimateBarGap;
        SDL_FRect ultimateRect = {middleColumnX, ultimateY, columnW, ultimateBarHeight};
        SDL_SetRenderDrawColor(renderer, 25, 25, 25, 230);
        SDL_RenderFillRect(renderer, &ultimateRect);
        SDL_SetRenderDrawColor(renderer, 200, 170, 60, 255);
        SDL_RenderRect(renderer, &ultimateRect);

        const WinConditionData* ultimateData = GetWinConditionData(WinConditionCategory::Ultimate, WinConditionLength::None);
        if (ultimateData) {
            SDL_SetRenderDrawColor(renderer, 90, 70, 20, 255);
            float ultimateTitleH = 26.f;
            SDL_FRect ultimateTitleBar = {ultimateRect.x, ultimateRect.y, ultimateRect.w, ultimateTitleH};
            SDL_RenderFillRect(renderer, &ultimateTitleBar);

            TTF_SetTextString(gameObjectivesSousTitleText, ultimateData->name.c_str(), 0);
            TTF_SetTextColor(gameObjectivesSousTitleText, 240, 220, 160, 255);
            int nameW, nameH;
            TTF_GetTextSize(gameObjectivesSousTitleText, &nameW, &nameH);
            TTF_DrawRendererText(gameObjectivesSousTitleText,
                ultimateTitleBar.x + (ultimateTitleBar.w - nameW) / 2.f,
                ultimateTitleBar.y + (ultimateTitleBar.h - nameH) / 2.f);

            float contentTop = ultimateTitleBar.y + ultimateTitleBar.h + 6.f;
            float contentBottom = ultimateRect.y + ultimateRect.h - 6.f;
            float ultimateIconPad = 10.f;
            float desiredUltimateIconSize = std::clamp(ultimateRect.w * 0.16f, 30.f, 60.f);
            float availableUltimateIconSpace = std::max(20.f, contentBottom - contentTop - 4.f);
            float ultimateIconSize = gameWinConditionUltimateIconTexture
                ? std::min(desiredUltimateIconSize, availableUltimateIconSpace)
                : 0.f;
            float wrapW = ultimateRect.w - ultimateIconSize - ultimateIconPad * 2.f - 10.f;

            float lineY = contentTop;
            for (const auto& objective : ultimateData->objectives) {
                TTF_SetTextWrapWidth(gameObjectivesDescText, (int)wrapW);
                TTF_SetTextString(gameObjectivesDescText, objective.descriptionTemplate.c_str(), 0);
                TTF_SetTextColor(gameObjectivesDescText, 210, 210, 210, 255);
                TTF_DrawRendererText(gameObjectivesDescText, ultimateRect.x + 10.f, lineY);
                int descW, descH;
                TTF_GetTextSize(gameObjectivesDescText, &descW, &descH);
                TTF_SetTextWrapWidth(gameObjectivesDescText, 0);
                lineY += descH + 4.f;
            }

        if (gameWinConditionUltimateIconTexture) {
            float iconY = contentTop;
            SDL_FRect ultimateIconRect = {ultimateRect.x + ultimateRect.w - ultimateIconSize - ultimateIconPad, iconY, ultimateIconSize, ultimateIconSize};

            SDL_SetRenderDrawColor(renderer, 15, 15, 15, 200);
            SDL_FRect ultimateIconFrame = {ultimateIconRect.x - 3.f, ultimateIconRect.y - 3.f, ultimateIconSize + 6.f, ultimateIconSize + 6.f};
            SDL_RenderFillRect(renderer, &ultimateIconFrame);
            SDL_SetRenderDrawColor(renderer, 200, 170, 60, 255);
            SDL_RenderRect(renderer, &ultimateIconFrame);

            SDL_RenderTexture(renderer, gameWinConditionUltimateIconTexture, nullptr, &ultimateIconRect);
        }
    }
}
    void RenderWinConditionsInfoPopup() {
        if (!bWinConditionsInfoPopup) return;

        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_FRect ObjectivesBackgroundRect = {410.f, 200.f, 1100, 680};
        SDL_RenderFillRect(renderer, &ObjectivesBackgroundRect);
        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
        SDL_RenderRect(renderer, &ObjectivesBackgroundRect);

        SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
        SDL_FRect ObjectivesTitleRect = {860.f, 185.f, 200, 40};
        SDL_RenderFillRect(renderer, &ObjectivesTitleRect);
        TTF_SetTextString(gameObjectivesTitleText, "Objectives", 0);
        TTF_SetTextColor(gameObjectivesTitleText, 255, 255, 255, 255);
        int objectivesTitleW, objectivesTitleH;
        TTF_GetTextSize(gameObjectivesTitleText, &objectivesTitleW, &objectivesTitleH);
        TTF_DrawRendererText(gameObjectivesTitleText,
            ObjectivesTitleRect.x + (ObjectivesTitleRect.w - objectivesTitleW) / 2.f,
            ObjectivesTitleRect.y + (ObjectivesTitleRect.h - objectivesTitleH) / 2.f);

        WinConditionsButton = {750.f, 250.f, 200, 40};
        WinMissionsButton   = {970.f, 250.f, 200, 40};

        SDL_Color winConditionsFill   = bIsWinConditionsButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color winConditionsBorder = bIsWinConditionsButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, winConditionsFill.r, winConditionsFill.g, winConditionsFill.b, winConditionsFill.a);
        SDL_RenderFillRect(renderer, &WinConditionsButton);
        SDL_SetRenderDrawColor(renderer, winConditionsBorder.r, winConditionsBorder.g, winConditionsBorder.b, winConditionsBorder.a);
        SDL_RenderRect(renderer, &WinConditionsButton);
        TTF_SetTextString(gameObjectivesSousTitleText, "Victory Conditions", 0);
        TTF_SetTextColor(gameObjectivesSousTitleText, 255, 255, 255, 255);
        int vW, vH;
        TTF_GetTextSize(gameObjectivesSousTitleText, &vW, &vH);
        TTF_DrawRendererText(gameObjectivesSousTitleText,
            WinConditionsButton.x + (WinConditionsButton.w - vW) / 2.f,
            WinConditionsButton.y + (WinConditionsButton.h - vH) / 2.f);

        SDL_Color winMissionsFill   = bIsWinMissonsButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color winMissionsBorder = bIsWinMissonsButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, winMissionsFill.r, winMissionsFill.g, winMissionsFill.b, winMissionsFill.a);
        SDL_RenderFillRect(renderer, &WinMissionsButton);
        SDL_SetRenderDrawColor(renderer, winMissionsBorder.r, winMissionsBorder.g, winMissionsBorder.b, winMissionsBorder.a);
        SDL_RenderRect(renderer, &WinMissionsButton);
        TTF_SetTextString(gameObjectivesSousTitleText, "Missions", 0);
        TTF_SetTextColor(gameObjectivesSousTitleText, 255, 255, 255, 255);
        int mW, mH;
        TTF_GetTextSize(gameObjectivesSousTitleText, &mW, &mH);
        TTF_DrawRendererText(gameObjectivesSousTitleText,
            WinMissionsButton.x + (WinMissionsButton.w - mW) / 2.f,
            WinMissionsButton.y + (WinMissionsButton.h - mH) / 2.f);

        if (bIsWinConditionsButton) RenderVictoryConditionsTab(ObjectivesBackgroundRect);

        float mouseXReturn, mouseYReturn;
        SDL_GetMouseState(&mouseXReturn, &mouseYReturn);
        float lenghtXReturn, lenghtYReturn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
        bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, WinConditionButtonReturnGame);
        Uint8 returnAlpha = bHoveredReturnButton ? 255 : 200;
        SDL_SetTextureAlphaMod(gameReturnButtons, returnAlpha);
        RenderBoutonCercle(WinConditionButtonReturnGame, nullptr, gameReturnButtons, 0, 0, 0);
        SDL_SetTextureAlphaMod(gameReturnButtons, 255);
    }

    void RenderTreasuryInfoPopup() {
        if (!bTreasuryInfoPopup) return;

        //background of the treasury info
        SDL_SetRenderDrawColor(renderer, 60, 60,60,255);
        SDL_FRect TreasuryInfoBackground = {625.f, 700.f, 750, 275};
        SDL_RenderFillRect(renderer, &TreasuryInfoBackground);
        SDL_SetRenderDrawColor(renderer, 238, 177, 71, 255);
        SDL_RenderRect(renderer, &TreasuryInfoBackground);

        //Title rect
        SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
        SDL_FRect TreasuryInfoTitleRect = {900.f, 665.f, 200, 40};
        SDL_RenderFillRect(renderer, &TreasuryInfoTitleRect);
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_RenderRect(renderer, &TreasuryInfoTitleRect);

        //Title text
        TTF_SetTextString(gameTreasuryInfoTitleText, "Treasury", 0);
        TTF_SetTextColor(gameTreasuryInfoTitleText, 255, 255, 255, 255);
        int treasuryTitleW, treasuryTitleH;
        TTF_GetTextSize(gameTreasuryInfoTitleText, &treasuryTitleW, &treasuryTitleH);
        TTF_DrawRendererText(gameTreasuryInfoTitleText, TreasuryInfoTitleRect.x + (TreasuryInfoTitleRect.w - treasuryTitleW) /2, TreasuryInfoTitleRect.y +(TreasuryInfoTitleRect.h - treasuryTitleH) / 2.f);

        //Ajout Texture Gap + 5 rect clickable ~
        float xGap = TreasuryInfoBackground.x + 15.f;
        float yGap = TreasuryInfoBackground.y + 5.f;

        //Chest Icon
        SDL_FRect ChestIconPosition = {xGap, yGap, 40, 40};
        SDL_RenderTexture(renderer, gameTreasuryChestIconTexture, nullptr, &ChestIconPosition);
        //Red Size Public order decrees, Food Production Increase + money increasetextures
        SDL_FRect DarkRedPublicOrderIcon = {xGap + 45.f, yGap + 55.f, 25, 25};
        SDL_FRect DarkRedFoodIcon = {xGap + 65.f, yGap + 50.f, 35, 35};
        SDL_FRect DarkRedFoodIndicator = {xGap + 77.f, yGap + 70.f, 20, 10};
        SDL_FRect DarkRedCoinIcon = {xGap + 95.f, yGap + 55.f, 25, 25};
        SDL_FRect DarkRedCoinIndicator = {xGap + 105.f, yGap + 70.f, 20, 10};
        SDL_RenderTexture(renderer, gamePublicOrderNegatifTexture, nullptr, &DarkRedPublicOrderIcon);
        SDL_RenderTexture(renderer, gameFoodIconUi, nullptr, &DarkRedFoodIcon);
        SDL_RenderTexture(renderer, gamePositiveUiIcon, nullptr, &DarkRedFoodIndicator);
        SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &DarkRedCoinIcon);
        SDL_RenderTexture(renderer, gamePositiveUiIcon, nullptr, &DarkRedCoinIndicator);
        //Green Side, Public Order bonus, Reduce Food Production and reduce Money taxation textures
        SDL_FRect DarkGreenPublicOrderIcon = {xGap + 275.f, yGap + 55.f, 25, 25};
        SDL_FRect DarkGreenFoodIcon = {xGap + 245.f, yGap + 50.f, 35, 35};
        SDL_FRect DarkGreenFoodIndicator = {xGap + 250.f, yGap + 75.f, 20, 10};
        SDL_FRect DarkGreenCoinIcon = {xGap + 225.f, yGap + 55.f, 25, 25};
        SDL_FRect DarkGreenCoinIndicator = {xGap + 220.f, yGap + 75.f, 20, 10};
        SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &DarkGreenCoinIcon);
        SDL_RenderTexture(renderer, gameNegativeUiIcon, nullptr, &DarkGreenCoinIndicator);
        SDL_RenderTexture(renderer, gameFoodIconUi, nullptr, &DarkGreenFoodIcon);
        SDL_RenderTexture(renderer, gameNegativeUiIcon, nullptr, &DarkGreenFoodIndicator);
        SDL_RenderTexture(renderer, gamePublicOrderPositifTexture, nullptr, &DarkGreenPublicOrderIcon);


        // little rect background
        //5 buttons (red /->/ green)
        SDL_Color TreasuryTaxColors[5] = {
            {150,  30,  30, 255},
            {220, 120, 120, 255},
            {150, 150, 150, 255},
            {150, 220, 150, 255},
            { 30, 130,  30, 255},
        };
        //position
        float rectPositionX = (ChestIconPosition.x + ChestIconPosition.w) + 60.f;
        float rectPositionY = ChestIconPosition.y + ChestIconPosition.h / 2 + 15.f;

        float rectangleW = 25.f;
        float rectangleH = 15.f;
        float gapW = rectangleW + 5.f;
        float gapH = rectangleH + 5.f;



        //small background for the rects
        SDL_SetRenderDrawColor(renderer, 30, 30 ,30 ,255);
        SDL_FRect TreasuryTaxRateBackgroundRect = {rectPositionX - 4.f, rectPositionY - 4.f, gapW * 5 + 3, gapH + 3};
        SDL_RenderFillRect (renderer, &TreasuryTaxRateBackgroundRect);

        //for to create the rects
        for (int i = 0; i < 5; i++) {
            //color change when hovered
            SDL_Color color = TreasuryTaxColors[i];
            if (i == hoveredTaxRateIndex) {
                const int colorBrigten = 40;
                color.r = (Uint8)std::min(255, color.r + colorBrigten);
                color.g = (Uint8)std::min(255, color.g + colorBrigten);
                color.b = (Uint8)std::min(255, color.b + colorBrigten);
            }
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
            //Rectangle
            //SDL_SetRenderDrawColor(renderer, TreasuryTaxColors[i].r, TreasuryTaxColors[i].g, TreasuryTaxColors[i].b, TreasuryTaxColors[i].a);

            SDL_FRect TreasuryTaxRateRect = {rectPositionX, rectPositionY, rectangleW, rectangleH};
            SDL_RenderFillRect (renderer, &TreasuryTaxRateRect);

            //to click the right rect
            treasuryTaxRateRects.push_back(TreasuryTaxRateRect);

            //hightlight the one currently selected + texture
            if (i == treasuryTaxRateIndex) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                SDL_FRect selectedOutline = {TreasuryTaxRateRect.x - 2.f, TreasuryTaxRateRect.y - 2.f, TreasuryTaxRateRect.w + 4.f, TreasuryTaxRateRect.h + 4.f};
                SDL_RenderRect(renderer, &selectedOutline);
                SDL_FRect selectedIndicator = {TreasuryTaxRateRect.x + 6.f, TreasuryTaxRateRect.y + 1.f, 13, 13};
                SDL_RenderTexture(renderer, gameTreasuryTaxRateIndicatorTexture, nullptr, &selectedIndicator);
            }

            //Change position of Rect each time
            rectPositionX += rectangleW + 5.f;
        }
        //Rect position text
        float descTextBackgroundGapX= 1.6f;
        float descTextBackgroundGapY= 10.f;
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_FRect TreasuryDescriptionTextRect = {TreasuryInfoBackground.x * descTextBackgroundGapX, TreasuryInfoBackground.y + descTextBackgroundGapY, TreasuryInfoBackground.w - 385, TreasuryInfoBackground.h - 20.f};
        SDL_RenderFillRect(renderer, &TreasuryDescriptionTextRect);
        SDL_SetRenderDrawColor(renderer,238, 177, 71, 255);
        SDL_RenderRect(renderer, &TreasuryDescriptionTextRect);
        //Descriptiontext of the different Tax options
         struct TreasuryTaxDescription { const char*categoryName; const char* description;};
        TreasuryTaxDescription treasuryTaxDescriptions[5] {
            {"Dark Red:", "-8 Public Order, +25% Food Production, +25% Tax Rate"},
            {"Light Red:", "-4 Public Order, +10% Food Production, +10% Tax Rate"},
            {"Neutral:", "No Modifier"},
            {"Light Green:", "+4 Public Order, -10% Food Production, -10% Tax Rate"},
            {"Dark Green:", "+8 Public Order, -25% Food Production, -25% Tax Rate"},
        };

        //gap x y
        float treasuryDescLeftGapX = 4.f;
        float treasuryDescTopGapY = TreasuryDescriptionTextRect.y + 4.f;
        //Right edge for the text not to go over
        float treasuryDescRightEdge = TreasuryDescriptionTextRect.x + TreasuryDescriptionTextRect.w - treasuryDescLeftGapX;
        //for loop if the different categories
        for (int i = 0; i < 5; i++) {
            float treasuryDescLeftEdgeStart = TreasuryDescriptionTextRect.x + treasuryDescLeftGapX;
            //Titles
            TTF_SetTextWrapWidth(gameTreasuryInfoDescText, 0);
            TTF_SetTextString(gameTreasuryInfoDescText, treasuryTaxDescriptions[i].categoryName, 0);
            //title same color has the rect
            TTF_SetTextColor(gameTreasuryInfoDescText, TreasuryTaxColors[i].r,TreasuryTaxColors[i].g, TreasuryTaxColors[i].b, TreasuryTaxColors[i].a);
            TTF_DrawRendererText(gameTreasuryInfoDescText, treasuryDescLeftEdgeStart, treasuryDescTopGapY);
            // int categoryNameW;
             int categoryNameH;
             TTF_GetTextSize(gameTreasuryInfoDescText, nullptr, &categoryNameH);
            float descTextStart = 85.f;

            //description of treasuryTaxDescriptions In struct
            float descStartX = treasuryDescLeftEdgeStart + descTextStart ;//takes the name + the left edge start to be at the right place
            TTF_SetTextWrapWidth(gameTreasuryInfoDescText, (int)std::max(20.f, treasuryDescRightEdge - descStartX ));
            TTF_SetTextString(gameTreasuryInfoDescText, treasuryTaxDescriptions[i].description, 0);
            TTF_SetTextColor(gameTreasuryInfoDescText, 255, 255, 255, 255);
            TTF_DrawRendererText(gameTreasuryInfoDescText, descStartX, treasuryDescTopGapY);
            int categoryDescriptionW;
            int categoryDescriptionH;
            TTF_GetTextSize(gameTreasuryInfoDescText, &categoryDescriptionW, &categoryDescriptionH);
            //Skip next line when full at the right Height
            treasuryDescTopGapY += std::max((float )categoryNameH, (float )categoryDescriptionH) + 8.f;
        }
        TTF_SetTextWrapWidth(gameTreasuryInfoDescText, 0); //reset ~!


        //return button
        SDL_SetRenderDrawColor(renderer, 0,0,0,0);
        float mouseXReturn, mouseYReturn;
        SDL_GetMouseState(&mouseXReturn, &mouseYReturn);
        float lenghtXReturn, lenghtYReturn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
        bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, TreasuryButtonReturnGame);
        Uint8 returnAlpha = bHoveredReturnButton ? 255 : 200;
        SDL_SetTextureAlphaMod(gameReturnButtons, returnAlpha);
        RenderBoutonCercle(TreasuryButtonReturnGame, nullptr, gameReturnButtons, 0, 0, 0);
        SDL_SetTextureAlphaMod(gameReturnButtons, 255);

    }
    //Technology tree
    void TechnologyTree(float deltaTime) {

        UpdateBackgroundTint(deltaTime);
        UpdateFactionTurns(deltaTime);
        //Clear everything
        SDL_SetRenderDrawColor(renderer, 0,0,0,255);
        SDL_RenderClear(renderer);

        //Render Return Button
        SDL_SetRenderDrawColor(renderer, 255,255,255,255);
        RenderBoutonCercle(TechnologyButtonReturnGame,nullptr, nullptr, 255,255,255);
        SDL_RenderPresent(renderer);
    }

    //Temporary strenght score with constructions. (need with army)
    int GetFactionStrength(FactionZone faction) {
        int strength = 0;
        for (const auto&s: settlements) {
            if (provinces[s.settlementData.provinceID].owner != faction) continue;
            strength += s.settlementData.settlementTier * 10;
            for (BuildingType buildingType : s.settlementData.buildings ) {
                if (buildingType != BuildingType::None) strength += 2;
            }
        }
        return strength;
    }
public:
    //Diplomacy Treaties ~ area ~
    enum class TreatyType {
        Payment, Trade, ArrangeMarriage, MilitaryAccess, CancelVassal,
        MilitaryAlliance, CreateVassal, DeclareWar, MakePeace,
        DeclarationOfFriendship, DefensivePact, Count
    };
    struct TreatyData {
        TreatyType treatyType;
        const char *name;
        const char *description;
        bool bCanChoose; // true if the player can ask of make a demand to the other faction
        int demandValue;//the base value of the treaty. will be mix with attitude towards faction
    };
// Name of the different Treaties possible with 1 faction
    const TreatyData treatyDatabase[(int)TreatyType::Count] = {
        {TreatyType::Payment, "Payment", "Offer or demand payments. Offering payments makes the deal more attractive. If you offer payment and ask nothing in return there will be a diplomatic relations bonus.", true, 0},//if you demand its negatif but if you offer its positif value bonus
        {TreatyType::Trade, "Trade", "Make a trade with factions to increase your relations. It will open up your borders to allow trade if there is a direct route between your capital and theirs.", true, 0},//some values are more desirable then other
        {TreatyType::ArrangeMarriage, "Arrange Marriage", "Diplomatic marriage can be used to strengthen ties between two factions. Offering or asking for a wife both improve relations, although factions might be reluctant to let one of their own go.", true, -35},
        {TreatyType::MilitaryAccess, "Military access", "Military access removes the diplomatic penalty for trespassing on another faction's territory.",false, -17},
        {TreatyType::CancelVassal, "Cancel vassal Kingdom status for", "Offer or demand the breaking of an existing treaty with a third party. Where the third party is disliked this option may make a deal more attractive.", false,0},//depends of the other faction status
        {TreatyType::MilitaryAlliance, "Military alliance", "Military allies are sworn to support each other if attacked or attacking another faction. This is the strongest form of treaty. When signed, it replaces a defensive pact.", false, -72},
        {TreatyType::CreateVassal, "Create vassal kingdom", "Ask this faction to become your vassal kingdom. If you are strong enough and they accept your offer, they'll gain your protection but lose most of their diplomatic freedom, effectively becoming your puppets.", false},
        {TreatyType::DeclareWar, "Declare war", "Declaring war will end any agreements with this faction. This sometimes comes at the cost of deals with other factions, as they will pick sides.", false, 0},
        {TreatyType::MakePeace, "Peace treaty", "Signing a peace treaty with a faction will end your current war with them.", false, 0},//based on war duration. more likely to peace after a long war.
        {TreatyType::DeclarationOfFriendship, "Declaration of friendship", "A declaration of friendship improves the relations betweem factions. It is an ideal first step in building good relations.", false,-5},
        {TreatyType::DefensivePact, "Defensive pact", "Defensive allies are sworn to protect each other if war is declared. It is useful to be on friendly terms with a faction before requesting an alliance.", false, -40}
    };
    const TreatyData& GetTreatyData(TreatyType treatyType) { return treatyDatabase[(int)treatyType]; }
    //To know when a treaty is available or not
    struct DiplomacyState {
        bool bAtWar = false;
        bool bMilitaryAccess = false;
        bool bDefensivePact = false;
        bool bMilitaryAlliance = false;
        bool bVassal = false;
        bool bTrade = false;
        bool bFriendship = false;
        bool bMarriage = false;
        //periodic trade agreement
        int tradeTurnsRemaining = 0;
        std::vector<std::pair<ResourceType,int>> tradeGive;// what the player give each turn
        std::vector<std::pair<ResourceType,int>> tradeReceive;//what other faction give each turn
    };

    //Treaties the player can end with the X button in the Treaties panel
    enum class EndableTreaty { None, Trade, Vassal, DefensivePact, MilitaryAlliance, Friendship, MilitaryAccess };

    const char* GetEndableTreatyName(EndableTreaty t) {
        switch (t) {
            case EndableTreaty::Trade: return "Trade agreement";
            case EndableTreaty::Vassal: return "Vassal kingdom";
            case EndableTreaty::DefensivePact: return "Defensive pact";
            case EndableTreaty::MilitaryAlliance: return "Military alliance";
            case EndableTreaty::Friendship: return "Declaration of friendship";
            case EndableTreaty::MilitaryAccess: return "Military access";
            default: return "Treaty";
        }
    }


    std::unordered_map<int, DiplomacyState> diplomacyWithFaction;
    std::unordered_map<int, std::vector<AttitudeModifier>> dynamicAttitudeModifiers; //(int)FactionZone

    bool bShowTreatyList = false; //for the add/demand offer button
    std::vector<std::pair<SDL_FRect, TreatyType>> treatyListRects;
    std::vector<TreatyType> dealDemands;
    float dealDemandsScrollOffset = 0.f; //for scroll offset for demands
    float dealDemandsMaxScroll = 0.f;
    SDL_FRect dealDemandsViewportRect = {0.f, 0.f, 0.f, 0.f};
    std::vector<std::pair<SDL_FRect, int>> dealDemandRemoveRects;// for the buttons rect for the index in dealDemands
    //Declare War confirmation panel ~~ replaces the deal UI
    bool bShowDeclareWarPanel = false;
    //End treaty confirmation panel replaces the deal UI
    bool bShowEndTreatyPanel = false;
    EndableTreaty treatyToEnd = EndableTreaty::None;
    std::vector<std::pair<SDL_FRect, EndableTreaty>> endTreatyButtonRects; // rebuilt each frame
    Circle EndTreatyConfirmButton = {930.f, 1042.f, 25};
    Circle EndTreatyCancelButton  = {990.f, 1042.f, 25};
    Circle DeclareWarConfirmButton = {930.f, 1042.f, 25};
    Circle DeclareWarCancelButton  = {990.f, 1042.f, 25};
    //Deal rejected panel
    bool bShowDealRejectedPanel = false;//when refused
    bool bShowDealAcceptedPanel = false;//when accepted
    Circle DealRejectedOkButton = {960.f, 1042.f, 25};
    //payment panel || Replace the current one
    bool bShowPaymentPanel = false;
    Circle PaymentConfirmButton = {930.f, 1042.f, 25};
    Circle PaymentCancelButton  = {990.f, 1042.f, 25};
    bool bOfferGift = true;
    bool bDemandPayment = false;
    //Trade panel
    bool bShowTradePanel = false;
    Circle TradeConfirmButton = {930.f, 1042.f, 25};
    Circle TradeCancelButton = {990.f, 1042.f, 25};
    //circleButton
    Circle PaymentOfferGiftDot = {0.f, 0.f, 12.f};
    Circle PaymentDemandDot    = {0.f, 0.f, 12.f};
    //offer buttons bool to select
    bool bIsSmallGift = false;
    bool bIsMediumGift = false;
    bool bIsLargeGift = false;
    std::vector<SDL_FRect> giftOptionRects; //small/medium/large.
    //demand income to demand
    int demandIncomeAmount = 100;
    int demandMinAmount = 0;
    int demandMaxAmount = 0;
    SDL_FRect arrowMinusRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect arrowPlusRect  = {0.f, 0.f, 0.f, 0.f};//to use them for the click

    //Trade panel -> amounts chosen per resource
    std::unordered_map<ResourceType, int> tradeOfferAmounts;
    std::unordered_map<ResourceType, int> tradeDemandAmounts;
    //Click rects rebuilt each frame
    std::vector<std::pair<SDL_FRect, ResourceType>> tradeOfferMinusRects;
    std::vector<std::pair<SDL_FRect, ResourceType>> tradeOfferPlusRects;
    std::vector<std::pair<SDL_FRect, ResourceType>> tradeDemandMinusRects;
    std::vector<std::pair<SDL_FRect, ResourceType>> tradeDemandPlusRects;

    //Slider Turn amount
    int sliderAmount = 1; //1 base
    int dealTradeTurns = 1;// turns chosen with the slider, stored in the deal
    SDL_FRect tradeSliderRect = {0.f, 0.f, 0.f, 0.f};
    bool bIsDraggingTradeSlider = false;
    //Gift prices (small / medium / large)
    static constexpr int giftCosts[3] = {100, 450, 1000};


    int GetSelectedGiftIndex() const {
        if (bIsSmallGift) return 0;
        if (bIsMediumGift) return 1;
        if (bIsLargeGift) return 2;
        return -1;
    }

    //Offers the player makes in the current deal
    enum class OfferType { GoldGift , Resource};
    struct DealOffer {
        OfferType type;
        int amount = 0;//for payment
        ResourceType resourceType = ResourceType::Fish;
    };
    std::vector<DealOffer> dealOffers;
    struct DealResourceDemand { ResourceType type; int amount; };
    std::vector<DealResourceDemand> dealResourceDemands;
    std::vector<std::pair<SDL_FRect, int>> dealOfferRemoveRects; // rect of the x to remove a offer
    SDL_FRect dealOffersViewportRect = {0.f, 0.f, 0.f, 0.f};
    float dealOffersScrollOffset = 0.f;
    float dealOffersMaxScroll = 0.f;
    int dealGoldDemandOffer = 0;

    int GetTotalGoldOffered() const {
        int total = 0;
        for (const DealOffer& o : dealOffers)
            if (o.type == OfferType::GoldGift) total += o.amount;
        return total;
    }
    void CommitTradePanelToDeal() {
        dealTradeTurns = std::clamp(sliderAmount, 1, 10);
        // OFFER What player gives
        std::vector<std::pair<ResourceType,int>> offers;
        for (auto& [type, amount] : tradeOfferAmounts)
            if (amount > 0) offers.push_back({type, amount});
        std::sort(offers.begin(), offers.end(), [](auto& a, auto& b){ return (int)a.first < (int)b.first; });

        for (auto& [type, amount] : offers) {
            // one line per ressource.
            dealOffers.erase(std::remove_if(dealOffers.begin(), dealOffers.end(),
                [&](const DealOffer& o){ return o.type == OfferType::Resource && o.resourceType == type; }),
                dealOffers.end());
            dealOffers.push_back({OfferType::Resource, amount, type});
        }

        // DEMANDS what goods are ask from other player
        std::vector<std::pair<ResourceType,int>> demands;
        for (auto& [type, amount] : tradeDemandAmounts)
            if (amount > 0) demands.push_back({type, amount});
        std::sort(demands.begin(), demands.end(), [](auto& a, auto& b){ return (int)a.first < (int)b.first; });

        for (auto& [type, amount] : demands) {
            dealResourceDemands.erase(std::remove_if(dealResourceDemands.begin(), dealResourceDemands.end(),
                [&](const DealResourceDemand& d){ return d.type == type; }),
                dealResourceDemands.end());
            dealResourceDemands.push_back({type, amount});
        }

        tradeOfferAmounts.clear();
        tradeDemandAmounts.clear();
    }
    //capacity of storage if enough available
    std::unordered_map<int, int> GetFactionGoodsCapacityByProvince(FactionZone faction) {
        std::unordered_map<int, int> cap;
        for (const auto& s : settlements) {
            int provID = s.settlementData.provinceID;
            if (provinces[provID].owner != faction) continue;
            for (BuildingType bt : s.settlementData.buildings) {
                if (bt == BuildingType::None) continue;
                const BuildingData* buildingData = GetBuildingData(bt);
                if (buildingData) cap[provID] += buildingData->resourcesStorage;
            }
        }
        return cap;
    }

    //total free space
    int GetFreeGoodsSpace(const std::unordered_map<int, int>& cap, const std::unordered_map<int, std::unordered_map<ResourceType, int>>& stored) {
        int freeSpace = 0;
        for (const auto& [provID, c] : cap) {
            int used = 0;
            auto it = stored.find(provID);
            if (it != stored.end()) for (const auto& [t, a] : it->second) used += a;
            freeSpace += std::max(0, c - used);
        }
        return freeSpace;
    }

    bool RemoveGoodsFromStock(std::unordered_map<int, std::unordered_map<ResourceType, int>>& byProvince, std::unordered_map<ResourceType, int>& byType, int& currentGoods, ResourceType type, int amount) {
        int total = 0;
        for (auto& [provID, typeMap] : byProvince) {
            auto it = typeMap.find(type);
            if (it != typeMap.end()) total += it->second;
        }
        if (total < amount) return false;

        int remaining = amount;
        for (auto& [provID, typeMap] : byProvince) {
            if (remaining <= 0) break;
            auto it = typeMap.find(type);
            if (it == typeMap.end()) continue;
            int take = std::min(it->second, remaining);
            it->second -= take;
            remaining -= take;
        }
        byType[type] = std::max(0, byType[type] - amount);
        currentGoods = std::max(0, currentGoods - amount);
        return true;
    }

    //add goods to available stock in region
    int AddGoodsToStock(const std::unordered_map<int, int>& cap, std::unordered_map<int, std::unordered_map<ResourceType, int>>& byProvince, std::unordered_map<ResourceType, int>& byType, int& currentGoods, ResourceType type, int amount) {
        int remaining = amount;
        for (const auto& [provID, c] : cap) {
            if (remaining <= 0) break;
            auto& provinceStock = byProvince[provID];
            int used = 0;
            for (const auto& [t, a] : provinceStock) used += a;
            int space = c - used;
            if (space <= 0) continue;
            int put = std::min(space, remaining);
            provinceStock[type] += put;
            remaining -= put;
        }
        int added = amount - remaining;
        byType[type] += added;
        currentGoods += added;
        return added;
    }
    //Executes ONE turn of a trade agreement. Returns false if it had to be skipped
    bool ExecuteTradeExchange(FactionZone otherFaction, const DiplomacyState& agreement, bool *bPlayerAtFault = nullptr) {
        if (bPlayerAtFault) *bPlayerAtFault = false;
        AiFactionState* ai = aiBehaviour.GetState(otherFaction);
        if (!ai) return false;

        int totalGive = 0, totalReceive = 0;
        for (const auto& [type, amount] : agreement.tradeGive) {
            auto it = goodsStoredByType.find(type);
            int have = (it == goodsStoredByType.end()) ? 0 : it->second;
            if (have < amount) {
                if (bPlayerAtFault) *bPlayerAtFault = true;   // player can't pay || player's fault
                return false;
            }
            totalGive += amount;
        }
        for (const auto& [type, amount] : agreement.tradeReceive) {
            auto it = ai->goodsStoredByType.find(type);
            if ((it == ai->goodsStoredByType.end() ? 0 : it->second) < amount)
                return false; // AI can't pay
            totalReceive += amount;
        }

        auto playerCap = GetFactionGoodsCapacityByProvince(player.faction);
        auto aiCap = GetFactionGoodsCapacityByProvince(otherFaction);
        if (GetFreeGoodsSpace(playerCap, goodsStoredByProvinceAndType) + totalGive < totalReceive) {
            if (bPlayerAtFault) *bPlayerAtFault = true;
            return false;
        }
        if (GetFreeGoodsSpace(aiCap, ai->goodsStoredByProvinceAndType) + totalReceive < totalGive) return false;

        //all removals first, then all additions
        for (const auto& [type, amount] : agreement.tradeGive)
            RemoveGoodsFromStock(goodsStoredByProvinceAndType, goodsStoredByType, player.currentGoods, type, amount);
        for (const auto& [type, amount] : agreement.tradeReceive)
            RemoveGoodsFromStock(ai->goodsStoredByProvinceAndType, ai->goodsStoredByType, ai->currentGoods, type, amount);
        for (const auto& [type, amount] : agreement.tradeGive)
            AddGoodsToStock(aiCap, ai->goodsStoredByProvinceAndType, ai->goodsStoredByType, ai->currentGoods, type, amount);
        for (const auto& [type, amount] : agreement.tradeReceive)
            AddGoodsToStock(playerCap, goodsStoredByProvinceAndType, goodsStoredByType, player.currentGoods, type, amount);
        return true;
    }

    void OnPeaceMade(FactionZone other) {
        // Collect the war-length value
        int attrition = 0;// negative
        auto it = dynamicAttitudeModifiers.find((int)other);
        if (it != dynamicAttitudeModifiers.end()) {
            for (const AttitudeModifier& m : it->second) {
                if (m.name == AttitudeValues::attritionWar || m.name == AttitudeValues::PastWarName)
                    attrition += m.value;
            }
        }
        RemoveAttitudeModifier(other, AttitudeValues::attritionWar);
        RemoveAttitudeModifier(other, AttitudeValues::PastWarName);

        // Longer war = bigger scar now, and a lower floor later
        int startValue = AttitudeValues::RecentWarValue + attrition;
        int floorSize  = std::min(
            AttitudeValues::RecentWarFloor + (-attrition) / 3,
            AttitudeValues::RecentWarFloor + AttitudeValues::PastWarFloorMax);

        AddDecayingAttitude(other, AttitudeValues::RecentWarName,
            startValue, -AttitudeValues::RecentWarValue + AttitudeValues::AtWarAttritionMax,
            -floorSize, floorSize,
            AttitudeValues::RecentWarDecay);
    }

    // If new war start.the scar is replaced by the -150 at war, and attrition starts from 0
    void ResumeWarAttrition(FactionZone other) {
        RemoveAttitudeModifier(other, AttitudeValues::RecentWarName);
    }
// true if other faction at war with same faction has player
bool HasCommonEnemyWithPlayer(FactionZone other) {
    if (other == player.faction) return false;
    for (FactionZone enemy : {FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai}) {
        if (enemy == player.faction || enemy == other) continue;
        if (IsAtWarWithPlayer(enemy) && IsFactionAtWarWith(other, enemy)) return true;
    }
    return false;
}

//called one after end turn
    void ProcessCommonEnemyAttitudeForTurn(bool bGrow = true) {
        JoinAlliesToPlayerWars();
        constexpr int kNoMax = 999;

        for (FactionZone other : {FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai}) {
            if (other == player.faction) continue;

            if (HasCommonEnemyWithPlayer(other)) {
                std::vector<AttitudeModifier>& mods = dynamicAttitudeModifiers[(int)other];

                AttitudeModifier* active = nullptr;
                int carried = 0;
                for (AttitudeModifier& m : mods) {
                    if (m.name == AttitudeValues::WarWithSameEnemyName) active = &m;
                    else if (m.name == AttitudeValues::PastWarWithSameEnemyName) carried += m.value;
                }

                if (active) {
                    if (bGrow) active->value += AttitudeValues::WarWithSameEnemyGain;
                    active->minValue = 0;
                    active->decayPerTurn = 0;
                    active->turnsRemaining = -1;
                }
                else {
                    RemoveAttitudeModifier(other, AttitudeValues::PastWarWithSameEnemyName);
                    int startValue = std::max(AttitudeValues::WarWithSameEnemy, carried);
                    AddDecayingAttitude(other, AttitudeValues::WarWithSameEnemyName,
                        startValue, kNoMax,
                        0, 0, 0);
                }
            }
            else {
                auto it = dynamicAttitudeModifiers.find((int)other);
                if (it == dynamicAttitudeModifiers.end()) continue;
                for (AttitudeModifier& m : it->second) {
                    if (m.name != AttitudeValues::WarWithSameEnemyName) continue;
                    m.name = AttitudeValues::PastWarWithSameEnemyName;
                    m.minValue = 0;
                    m.decayPerTurn = AttitudeValues::PastWarWithSameEnemyDecay;
                    m.turnsRemaining = -1;
                }
            }
        }
    }
    // called once per end turn
    void ProcessWarAttritionForTurn() {
        for (auto& [factionKey, state] : diplomacyWithFaction) {
            if (!state.bAtWar) continue;// not at war

            FactionZone other = (FactionZone)factionKey;
            ResumeWarAttrition(other);// remove recent war
            AddDecayingAttitude(other, AttitudeValues::attritionWar,
                -AttitudeValues::AtWarAttrition, AttitudeValues::AtWarAttritionMax,
                0, 0, 0);//no decay during war
        }
    }


    //Called once per EndTurn
    //Runs ONE exchange of a trade agreement + gives the relation bonus if it worked
    void BreakTradeAgreement(FactionZone other, DiplomacyState& agreement) {
        int turnsLeft = std::max(1, agreement.tradeTurnsRemaining);
        int brokenTradePenalty = AttitudeValues::BrokenTradePerTurnRemaining * turnsLeft;
        agreement.bTrade = false;
        agreement.tradeTurnsRemaining = 0;
        agreement.tradeGive.clear();
        agreement.tradeReceive.clear();

        RemoveAttitudeModifier(other, AttitudeValues::TradeHistoryName);

        // If an old "past" broken treaty is still decaying, fold it into the new one
        int carriedPenalty = 0;
        auto it = dynamicAttitudeModifiers.find((int)other);
        if (it != dynamicAttitudeModifiers.end()) {
            for (const AttitudeModifier& m : it->second)
                if (m.name == AttitudeValues::PastBrokenTradeName) carriedPenalty += m.value;
        }
        RemoveAttitudeModifier(other, AttitudeValues::PastBrokenTradeName);

        AddDecayingAttitude(other, AttitudeValues::BrokenTradeName,
     brokenTradePenalty + carriedPenalty, AttitudeValues::BrokenTradeMax,
            AttitudeValues::BrokenTradeFloorGain, AttitudeValues::BrokenTradeFloorMax,
            AttitudeValues::BrokenTradeDecay);

        playerTrustworthiness = std::max(0, playerTrustworthiness - 33);
        SDL_Log("Trade with faction %d broken with %d turn(s) left (%d attitude)! Trustworthiness now %d", (int)other, turnsLeft, brokenTradePenalty, playerTrustworthiness);
    }
    //Player ends a treaty with the X button. Flat attitude penalty that decays over time.
    void EndTreaty(FactionZone other, EndableTreaty treaty) {
        DiplomacyState& state = diplomacyWithFaction[(int)other];

        switch (treaty) {
            case EndableTreaty::Trade:
                BreakTradeAgreement(other, state); // already handles attitude + trustworthiness
                return;
            case EndableTreaty::Vassal:
                state.bVassal = false;
                RemoveAttitudeModifier(other, "Vassal");
                break;
            case EndableTreaty::DefensivePact:
                state.bDefensivePact = false;
                RemoveAttitudeModifier(other, "Defensive pact");
                break;
            case EndableTreaty::MilitaryAlliance:
                state.bMilitaryAlliance = false;
                RemoveAttitudeModifier(other, "Military alliance");
                break;
            case EndableTreaty::Friendship:
                state.bFriendship = false;
                RemoveAttitudeModifier(other, "Declaration of friendship");
                break;
            case EndableTreaty::MilitaryAccess:
                state.bMilitaryAccess = false;
                RemoveAttitudeModifier(other, "Military access");
                break;
            default:
                return;
        }

        AddDecayingAttitude(other, AttitudeValues::BrokenTreatyName,
            AttitudeValues::BrokenTreaty, AttitudeValues::BrokenTreatyMax,
            AttitudeValues::BrokenTreatyFloorGain, AttitudeValues::BrokenTreatyFloorMax,
            AttitudeValues::BrokenTreatyDecay);

        playerTrustworthiness = std::max(0, playerTrustworthiness - brokenTreatyTrustPenalty);
        SDL_Log("Player ended treaty %d with faction %d. Trustworthiness now %d", (int)treaty, (int)other, playerTrustworthiness);
    }

    void RunTradeExchange(FactionZone other, DiplomacyState& agreement) {
        bool bPlayerAtFault = false;
        if (ExecuteTradeExchange(other, agreement, &bPlayerAtFault)) {
            SDL_Log("Trade with faction %d executed (%d turn(s) left)", (int)other, agreement.tradeTurnsRemaining);
            AddDecayingAttitude(other, AttitudeValues::TradeHistoryName, AttitudeValues::TradeHistoryPerTurn, AttitudeValues::TradeHistoryMax,
                AttitudeValues::TradeHistoryFloorGain, AttitudeValues::TradeHistoryFloorMax, AttitudeValues::TradeHistoryDecay);
            return;
        }

        SDL_Log("Trade with faction %d skipped (missing goods or storage space)", (int)other);
        if (bPlayerAtFault) BreakTradeAgreement(other, agreement);
    }

    //Called once per EndTurn.if the agreement continues, exchange the goods for the new turn.
    void ProcessTradeAgreementsForTurn() {
        for (auto& [factionKey, state] : diplomacyWithFaction) {
            if (state.tradeTurnsRemaining <= 0) continue;
            FactionZone other = (FactionZone)factionKey;

            state.tradeTurnsRemaining--;
            if (state.tradeTurnsRemaining <= 0) {
                state.bTrade = false;
                state.tradeGive.clear();
                state.tradeReceive.clear();
                SDL_Log("Trade agreement with faction %d ended", factionKey);
                continue;
            }
            RunTradeExchange(other, state);
        }
    }

    void ApplyTreaty(TreatyType t, DiplomacyState& s) {
        switch (t) {
            case TreatyType::Trade: s.bTrade = true;
                break;
            case TreatyType::ArrangeMarriage: s.bMarriage = true;
                break;
            case TreatyType::MilitaryAccess: s.bMilitaryAccess = true;
                break;
            case TreatyType::DefensivePact: s.bDefensivePact = true;
                if (!s.bMilitaryAlliance) s.bDefensivePact = true;
                break;
            case TreatyType::MilitaryAlliance:s.bMilitaryAlliance = true;s.bDefensivePact = false;// an alliance replaces a defensive pact
                break;
            case TreatyType::CreateVassal: s.bVassal = true;
                break;
            case TreatyType::CancelVassal: s.bVassal = false;
                break;
            case TreatyType::DeclareWar:
                s = DiplomacyState(); // war cancels every other agreement
                s.bAtWar = true;
                break;
            case TreatyType::MakePeace: s.bAtWar = false;
                break;
            case TreatyType::DeclarationOfFriendship: s.bFriendship = true;
                break;
            default: break; // Payment, Marriage, Friendship: nothing permanent to store
        }
    }
    //Removes a dynamic modifier by name
    void RemoveAttitudeModifier(FactionZone faction, const std::string& name) {
        auto it = dynamicAttitudeModifiers.find((int)faction);
        if (it == dynamicAttitudeModifiers.end()) return;
        auto& mods = it->second;
        mods.erase(std::remove_if(mods.begin(), mods.end(),
            [&](const AttitudeModifier& m) { return m.name == name; }), mods.end());
    }

    //War cancels every treaty, so their attitude bonuses go away too
    void ClearTreatyAttitudes(FactionZone faction) {
        RemoveAttitudeModifier(faction, "Declaration of friendship");
        RemoveAttitudeModifier(faction, "Military access");
        RemoveAttitudeModifier(faction, "Royal marriage");
        RemoveAttitudeModifier(faction, "Defensive pact");
        RemoveAttitudeModifier(faction, "Military alliance");
    }

    //Call after ApplyTreaty~!~! Gives the attitude bonus that will decay each turn.
    //AddDecayingAttitude
    void ApplyTreatyAttitude(FactionZone faction, TreatyType t, const DiplomacyState& s) {
        switch (t) {
            case TreatyType::DeclarationOfFriendship:
                //friendship is hidden if a pact/alliance already exists
                if (!s.bDefensivePact && !s.bMilitaryAlliance)
                    AddDecayingAttitude(faction, "Declaration of friendship",
                        AttitudeValues::Friendship, AttitudeValues::Friendship,
                        AttitudeValues::FriendshipFloor, AttitudeValues::FriendshipFloor,
                        AttitudeValues::FriendshipDecay);
                break;
            case TreatyType::MilitaryAccess:
                AddDecayingAttitude(faction, "Military access",
                    AttitudeValues::MilitaryAccess, AttitudeValues::MilitaryAccess,
                    AttitudeValues::MilitaryAccessFloor, AttitudeValues::MilitaryAccessFloor,
                    AttitudeValues::MilitaryAccessDecay);
                break;
            case TreatyType::ArrangeMarriage:
                AddDecayingAttitude(faction, "Royal marriage",
                    AttitudeValues::Marriage, AttitudeValues::Marriage,
                    AttitudeValues::MarriageFloor, AttitudeValues::MarriageFloor,
                    AttitudeValues::MarriageDecay);
                break;
            case TreatyType::DefensivePact:
                RemoveAttitudeModifier(faction, "Declaration of friendship"); //replaced by the pact
                if (!s.bMilitaryAlliance)
                    AddDecayingAttitude(faction, "Defensive pact",
                        AttitudeValues::DefensivePact, AttitudeValues::DefensivePact,
                        AttitudeValues::DefensivePactFloor, AttitudeValues::DefensivePactFloor,
                        AttitudeValues::DefensivePactDecay);
                break;
            case TreatyType::MilitaryAlliance:
                RemoveAttitudeModifier(faction, "Declaration of friendship");
                RemoveAttitudeModifier(faction, "Defensive pact"); //replaced by the alliance
                AddDecayingAttitude(faction, "Military alliance",
                    AttitudeValues::MilitaryAlliance, AttitudeValues::MilitaryAlliance,
                    AttitudeValues::MilitaryAllianceFloor, AttitudeValues::MilitaryAllianceFloor,
                    AttitudeValues::MilitaryAllianceDecay);
                break;
            case TreatyType::CreateVassal:
                AddDecayingAttitude(faction, "Vassal", AttitudeValues::VassalAlliance,AttitudeValues::VassalAlliance,
                    AttitudeValues::VassalAllianceFloor,AttitudeValues::VassalAllianceFloor, AttitudeValues::VassalAllianceDecay);
                break;

            default: break;
        }
    }

    bool IsTreatyAvailable(TreatyType t, const DiplomacyState& s) {//if at war some treaties can't be signed.
        switch (t) {
            case TreatyType::Payment: return !s.bAtWar;
            case TreatyType::Trade: return !s.bAtWar && s.tradeTurnsRemaining <=0;
            case TreatyType::ArrangeMarriage: return !s.bAtWar;
            case TreatyType::DeclarationOfFriendship: return !s.bAtWar && !s.bFriendship;
            case TreatyType::MilitaryAccess: return !s.bAtWar && !s.bMilitaryAccess;
            case TreatyType::DefensivePact: return !s.bAtWar && !s.bDefensivePact && !s.bMilitaryAlliance;
            case TreatyType::MilitaryAlliance: return !s.bAtWar && !s.bMilitaryAlliance;
            case TreatyType::CreateVassal: return !s.bAtWar && !s.bVassal;
            case TreatyType::CancelVassal: return !s.bAtWar;
            case TreatyType::DeclareWar: return !s.bAtWar;
            case TreatyType::MakePeace: return s.bAtWar;
            default: return false;
        }
    }

    //To know if this faction is currently the player's vassal
    bool IsVassalOfPlayer(FactionZone faction) {
        if (faction == player.faction) return false;
        auto it = diplomacyWithFaction.find((int)faction);
        return it != diplomacyWithFaction.end() && it->second.bVassal;
    }
    bool IsAtWarWithPlayer(FactionZone faction) {
        if (faction == player.faction) return false;
        auto it = diplomacyWithFaction.find((int)faction);
        return it != diplomacyWithFaction.end() && it->second.bAtWar;
    }
    // Wars between two non-player factions independent
    std::unordered_set<int> factionWars;

    int FactionWarKey(FactionZone a, FactionZone b) {
        int lo = std::min((int)a, (int)b);
        int hi = std::max((int)a, (int)b);
        return lo * 16 + hi;
    }
    void SetFactionsAtWar(FactionZone a, FactionZone b)  { if (a != b) factionWars.insert(FactionWarKey(a, b)); }
    void SetFactionsAtPeace(FactionZone a, FactionZone b) { factionWars.erase(FactionWarKey(a, b)); }
    bool AreFactionsAtWarDirect(FactionZone a, FactionZone b) {
        return a != b && factionWars.count(FactionWarKey(a, b)) > 0;
    }

    // Military allies only join the player's current wars. (not vasssal here)
    // After that their war is their own. a player peace doesnt change the war between those 2 other factions.
    void JoinAlliesToPlayerWars() {
        for (FactionZone ally : {FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai}) {
            if (ally == player.faction) continue;
            if (!IsMilitaryAllyOfPlayer(ally) || IsVassalOfPlayer(ally)) continue;
            for (FactionZone enemy : {FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai}) {
                if (enemy == player.faction || enemy == ally) continue;
                if (IsAtWarWithPlayer(enemy)) SetFactionsAtWar(ally, enemy);
            }
        }
    }
    bool IsMilitaryAllyOfPlayer(FactionZone faction) {
        if (faction == player.faction) return false;
        auto it = diplomacyWithFaction.find((int)faction);
        return it != diplomacyWithFaction.end()
            && it->second.bMilitaryAlliance
            && !it->second.bAtWar;
    }

    // vassals and military allies join war.
    bool JoinsPlayerSideInWar(FactionZone faction) {
        return IsVassalOfPlayer(faction) || IsMilitaryAllyOfPlayer(faction);
    }

    bool IsFactionAtWarWith(FactionZone factionZoneOne, FactionZone factionZoneTwo) {
        if (factionZoneOne == factionZoneTwo) return false;
        if (factionZoneOne == player.faction) return IsAtWarWithPlayer(factionZoneTwo);
        if (factionZoneTwo == player.faction) return IsAtWarWithPlayer(factionZoneOne);

        // Vassals still follow their master
        if (IsVassalOfPlayer(factionZoneOne) && IsAtWarWithPlayer(factionZoneTwo)) return true;
        if (IsVassalOfPlayer(factionZoneTwo) && IsAtWarWithPlayer(factionZoneOne)) return true;

        // Military allies and everyone else: their own stored wars
        return AreFactionsAtWarDirect(factionZoneOne, factionZoneTwo);
    }

    //stock max of a ressource offer(player) and faction(demand)
    int GetTradeStock(bool bOfferSide, ResourceType type) {
        const std::unordered_map<ResourceType, int> *stock = nullptr;
        if (bOfferSide) {
            stock = &goodsStoredByType;
        }
        else if (AiFactionState *ai = aiBehaviour.GetState(selectedDiplomacyFaction)) {
            stock = &ai->goodsStoredByType;
        }
        if (!stock) return 0;//0 is the base
        auto it = stock->find(type);
        return (it != stock->end()) ? it->second : 0;
    }

//treaties attitude between factions from FactionsAttributes script
    struct TreatyAttitudeEntry {
        bool DiplomacyState::*flag;
        const char* name;
        int value;
    };

    std::vector<AttitudeModifier> BuildAttitudeModifiers(FactionZone other) {
        static const TreatyAttitudeEntry treatyAttitudeTable[] = {
            {&DiplomacyState::bAtWar, "At war", AttitudeValues::AtWar},
            {&DiplomacyState::bTrade, "Trade agreement", AttitudeValues::Trade},
        };

        std::vector<AttitudeModifier> mods = GetBaseAttitudeModifiers(other, player.faction);

        auto diplomacyIt = diplomacyWithFaction.find((int)other);
        if (diplomacyIt != diplomacyWithFaction.end()) {
            const DiplomacyState& d = diplomacyIt->second;
            for (const TreatyAttitudeEntry& entry : treatyAttitudeTable) {
                if (!(d.*(entry.flag))) continue;
                mods.push_back({ entry.name, entry.value, -1 });
            }
        }

        auto dynamicIt = dynamicAttitudeModifiers.find((int)other);
        if (dynamicIt != dynamicAttitudeModifiers.end())
            mods.insert(mods.end(), dynamicIt->second.begin(), dynamicIt->second.end());

        return mods;
    }

    //Adds or stack,modifier that decays over time toward a floor but never reaches 0
    void AddDecayingAttitude(FactionZone faction, const std::string& name, int amount, int maxAbsValue, int floorGain, int maxAbsFloor, int decayPerTurn) {
        std::vector<AttitudeModifier>& mods = dynamicAttitudeModifiers[(int)faction];
        AttitudeModifier* existing = nullptr;
        for (AttitudeModifier& m : mods) {
            if (m.name == name) { existing = &m; break; }
        }
        if (!existing) {
            AttitudeModifier fresh;
            fresh.name = name;
            mods.push_back(fresh);
            existing = &mods.back();
        }
        existing->value = std::clamp(existing->value + amount, -maxAbsValue, maxAbsValue);
        existing->minValue = std::clamp(existing->minValue + floorGain, -maxAbsFloor, maxAbsFloor);
        existing->decayPerTurn = std::max(existing->decayPerTurn, decayPerTurn);
        existing->turnsRemaining = -1; // never removed, it only decays to its floor
    }

    //small / medium / large gift based on the gold given
    void AddGiftAttitude(FactionZone faction, int goldGiven) {
        int value = AttitudeValues::SmallGiftValue;
        int floorGain = AttitudeValues::SmallGiftFloor;
        int decay = AttitudeValues::SmallGiftDecay;
        if (goldGiven >= giftCosts[2]) {
            value = AttitudeValues::LargeGiftValue;
            floorGain = AttitudeValues::LargeGiftFloor;
            decay = AttitudeValues::LargeGiftDecay;
        } else if (goldGiven >= giftCosts[1]) {
            value = AttitudeValues::MediumGiftValue;
            floorGain = AttitudeValues::MediumGiftFloor;
            decay = AttitudeValues::MediumGiftDecay;
        }
        AddDecayingAttitude(faction, "Gifts received", value, AttitudeValues::GiftMaxValue, floorGain, AttitudeValues::GiftMaxFloor, decay);

    }
 //Deal evaluation (Current proposal)
    enum class ProposalRating { Empty, Insulting, Intriguing, Sufficient, Excessive };
    struct DealEvaluation {
        int attitude = 0;
        int treatyValue = 0;
        int offeredValue = 0;
        int demandedValue = 0;
        int total = 0;
        ProposalRating rating = ProposalRating::Empty;
    };
    //Tuning
    static constexpr int dealGoldPerPoint = 10;// 100 gold (or gold-value of goods) = 10 points
    static constexpr int dealIntriguingRange = 25;// total in [-25, 0[ -> Intriguing
    static constexpr int dealExcessiveFrom = 40;// total >= 40 -> Excessive
    //how goods are desirable (green ++, grey ~, red no)
    static constexpr int goodsNeedBelow = 10;
    static constexpr int goodsAbundantFrom = 50;
    static constexpr float goodsNeedMultiplier = 1.5f;
    static constexpr float goodsNormalMultiplier = 1.0f;
    static constexpr float goodsAbundantMultiplier = 0.6;//less valuable when lots of ressources already.
    enum class GoodsDemandLevel { Need, Normal, Abundant };

    GoodsDemandLevel GetGoodsDemandLevel(FactionZone faction, ResourceType type) {
        int stock = 0;
        if (faction == player.faction) {
            auto it = goodsStoredByType.find(type);
            if (it != goodsStoredByType.end()) stock = it->second;
        }
        else if (AiFactionState* ai = aiBehaviour.GetState(faction)) {
            auto it = ai->goodsStoredByType.find(type);
            if (it != ai->goodsStoredByType.end()) stock = it->second;
        }
        if (stock < goodsNeedBelow) return GoodsDemandLevel::Need;//need green
        if (stock >= goodsAbundantFrom) return GoodsDemandLevel::Abundant;//no needs red
        return GoodsDemandLevel::Normal;
    }

    //How much the faction values 1 unit of this good, compared to its base ResourceValue
    float GetGoodsDesirabilityMultiplier(FactionZone faction, ResourceType type) {
        switch (GetGoodsDemandLevel(faction, type)) {
            case GoodsDemandLevel::Need: return goodsNeedMultiplier;
            case GoodsDemandLevel::Abundant: return goodsAbundantMultiplier;
            default: return goodsNormalMultiplier;
        }
    }
    DealEvaluation EvaluateCurrentDeal(FactionZone otherFaction) {
        DealEvaluation eval;

        bool bHasOffer = !dealOffers.empty();
        bool bHasAsk = !dealDemands.empty() || !dealResourceDemands.empty() || dealGoldDemandOffer > 0;
        if (!bHasOffer && !bHasAsk) {
            eval.rating = ProposalRating::Empty;
            return eval;
        }

        //Their attitude towards the player
        eval.attitude = GetTotalAttitude(BuildAttitudeModifiers(otherFaction));

        //demandValue of every treaty asked (negative values = the treaty costs points)
        for (TreatyType t : dealDemands) eval.treatyValue += GetTreatyData(t).demandValue;

        //Goods are exchanged each turn so value x number of turns. Gold is one time.
        int turns = std::max(1, dealTradeTurns);

        //gold equivalents to goods
        //What the player gives to ai
        float offeredGoldEquivalent = (float)GetTotalGoldOffered();
        for (const DealOffer& o : dealOffers) {
            if (o.type != OfferType::Resource) continue;
            const ResourceData* resData = GetResourceData(o.resourceType);
            if (resData) {
                offeredGoldEquivalent += resData->ResourceValue * o.amount * turns
                                       * GetGoodsDesirabilityMultiplier(otherFaction, o.resourceType);
            }
        }
        //What the player asks to ai
        float demandedGoldEquivalent = (float)std::max(0, dealGoldDemandOffer);
        for (const DealResourceDemand& d : dealResourceDemands) {
            const ResourceData* resData = GetResourceData(d.type);
            if (resData) {
                demandedGoldEquivalent += resData->ResourceValue * d.amount * turns
                                        * GetGoodsDesirabilityMultiplier(otherFaction, d.type);
            }
        }

        eval.offeredValue  = (int)(offeredGoldEquivalent  / dealGoldPerPoint);
        eval.demandedValue = (int)(demandedGoldEquivalent / dealGoldPerPoint);

        //Pure gift (nothing asked) -> attitude doesnt matter, they always take it
        if (!bHasAsk) {
            eval.total = eval.offeredValue;
        } else {
            eval.total = eval.attitude + eval.treatyValue + eval.offeredValue - eval.demandedValue;
        }

        if (eval.total < -dealIntriguingRange) eval.rating = ProposalRating::Insulting;
        else if (eval.total < 0) eval.rating = ProposalRating::Intriguing;
        else if (eval.total < dealExcessiveFrom) eval.rating = ProposalRating::Sufficient;
        else eval.rating = ProposalRating::Excessive;
        return eval;
    }

    const char* GetProposalLabel(ProposalRating rating) {
        switch (rating) {
            case ProposalRating::Insulting: return "Insulting";
            case ProposalRating::Intriguing: return "Intriguing";
            case ProposalRating::Sufficient: return "Sufficient";
            case ProposalRating::Excessive: return "Excessive";
            default: return "";
        }
    }
    SDL_Color GetProposalColor(ProposalRating rating) {
        switch (rating) {
            case ProposalRating::Insulting: return {220, 60, 60, 255};
            case ProposalRating::Intriguing: return {230, 160, 40, 255};
            case ProposalRating::Sufficient: return {100, 220, 60, 255};
            case ProposalRating::Excessive: return {235, 200, 70, 255};
            default: return {255, 255, 255, 255};
        }
    }



    //Reliability of the player in diplomacy (start with maximum )
    static constexpr int trustworthinessMax = 100;
    int playerTrustworthiness = trustworthinessMax;
    static constexpr int brokenTreatyTrustPenalty = 15;
    const char *GetTrustworthinessLabel(int value) {
        if (value == 100) return "Steadfast";
        if (value >= 66) return "Trustworthy";
        if (value >= 33) return "Untrustworthy";
        return "Unreliable";
    }
    SDL_Color GetTrustworthinessColor(int value) {
        if (value == 100) return {100,220,60,255};
        if (value >= 66) return {170,220,60,255};
        if (value >= 33) return {230,120,40,255};
        return {220,60,60,255};
    }

private:

    void RenderDiplomacyInfoPopup() {
        if (!bDiplomacyInfoPopup) return;

        //Render of both pannels
        //list of the factions that are not the player
        std::vector<FactionZone> allFactions = {FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai};
        std::vector<FactionZone> otherFactions;//other factions than the player currently is playing
        for (FactionZone faction_zone: allFactions) {
            if (faction_zone != player.faction)otherFactions.push_back(faction_zone);
        }
        if (selectedDiplomacyFaction == player.faction && !otherFactions.empty()) {
            selectedDiplomacyFaction = otherFactions[0];
        }
        FactionZone otherFaction = selectedDiplomacyFaction;



        const SDL_Color white = {255,255,255,255};
        const SDL_Color grey = {190,190,190,255};
        //precise position text with color
        auto drawText = [&](TTF_Text *text, const char *string, float x, float y, SDL_Color color) {
            TTF_SetTextWrapWidth(text, 0);
            TTF_SetTextString(text, string, 0);
            TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
            TTF_DrawRendererText(text, x, y);
        };
        //For Middle text inside rect with color &&If wrapPadding >= 0 the text wraps inside the rect
        auto drawTextCentered = [&](TTF_Text *text, const char *string, const SDL_FRect &rect, SDL_Color color, float wrapPadding = -1.f) {
            bool bWrap = wrapPadding >= 0.f;
            TTF_SetTextWrapWidth(text, bWrap ? (int)(rect.w - wrapPadding * 2.f) : 0);
            if (bWrap) TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_CENTER);
            TTF_SetTextString(text, string, 0);
            TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
            int w = 0;
            int h = 0;
            TTF_GetTextSize(text, &w, &h);
            TTF_DrawRendererText(text, rect.x + (rect.w - w) / 2.f, rect.y + (rect.h - h) / 2.f);
            //reset because the font/text are shared
            if (bWrap) {
                TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_LEFT);
                TTF_SetTextWrapWidth(text, 0);
            }
        };
        //Banner + Name of the faction ~~ + texture king
        auto getBanner = [&](FactionZone faction_zone) -> SDL_Texture* {
            switch (faction_zone) {
                case FactionZone::Knight: return settlementKnightBannerTexture;
                case FactionZone::Viking: return settlementVikingBannerTexture;
                case FactionZone::Samurai: return settlementSamuraiBannerTexture;
                default: return nullptr;
            }
        };
        auto getName = [&](FactionZone faction_zone) -> const char* {
            switch (faction_zone) {
                case FactionZone::Knight: return "Knight";
                case FactionZone::Viking: return "Viking";
                case FactionZone::Samurai: return "Samurai";
                default: return "?";
            }
        };
        auto getLeaderPortrait = [&](FactionZone faction_zone) ->SDL_Texture* {//placeholder
            if (faction_zone == player.faction) return GetRulerPortraitTexture();//for the heir
            switch (faction_zone) {
                case FactionZone::Knight: return kingKnightStartYoungPortraitTexture;
                case FactionZone::Viking: return jarlVikingStartYoungPortraitTexture;
                case FactionZone::Samurai: return daimyoSamuraiStartYoungPortraitTexture;
                    default: return nullptr;
            }
        };
        auto getLeaderTitle = [&](FactionZone faction_zone) -> const char* {
            switch (faction_zone) {
                case FactionZone::Knight: return "King";
                case FactionZone::Viking: return "Jarl";
                case FactionZone::Samurai: return "Shogun";
                default: return "Leader";
            }
        };
        //based Rect for each
        auto drawSection = [&](const SDL_FRect &background_rect, const char* title) -> SDL_FRect {
            const float headerH = 26.f;
            SDL_SetRenderDrawColor(renderer, 12,18,28,255);
            SDL_RenderFillRect(renderer, &background_rect);
            SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
            SDL_RenderRect(renderer, &background_rect);

            SDL_FRect header = {background_rect.x, background_rect.y, background_rect.w, headerH}; // <-- headerH
            SDL_SetRenderDrawColor(renderer, 25,45,70,255);
            SDL_RenderFillRect(renderer, &header);
            drawTextCentered(gameDiplomacySousTitleText, title, header, white);

            return {background_rect.x + 4.f, background_rect.y + headerH + 6.f, background_rect.w - 8.f, background_rect.h - headerH - 10.f};
        };

        //Faction strenght
        std::unordered_map<FactionZone, int> strengthByFaction;
        std::unordered_map<FactionZone, int> settlementCountByFaction;
        for (FactionZone f : allFactions) {
            strengthByFaction[f] = GetFactionStrength(f);
            settlementCountByFaction[f] = 0;
        }
        for (const auto& st : settlements) {
            FactionZone owner = provinces[st.settlementData.provinceID].owner;
            settlementCountByFaction[owner]++;
        }


        auto isRankedAbove = [&](FactionZone a, FactionZone b) -> bool {
            if (strengthByFaction[a] != strengthByFaction[b])
                return strengthByFaction[a] > strengthByFaction[b];
            if (settlementCountByFaction[a] != settlementCountByFaction[b])
                return settlementCountByFaction[a] > settlementCountByFaction[b];
            return (int)a < (int)b;
        };

        //rank 1 strongest
        auto getStrengthRank = [&](FactionZone faction) {
            int rank = 1;
            for (FactionZone other : allFactions) {
                if (other != faction && isRankedAbove(other, faction)) rank++;
            }
            return rank;
        };

        //Faction panel 1 left and 1 right (this script just to show one) || bool different from palyer vs other faction
        auto drawFactionPanel = [&](const SDL_FRect &panel_rect, FactionZone faction, bool bIsPlayer) {
            //banner
            const float bannerSize = 50.f;
            SDL_FRect factionBanner = {
                panel_rect.x + (panel_rect.w - bannerSize) / 2.f,
                panel_rect.y,
                bannerSize, bannerSize
            };
            if (SDL_Texture *texture = getBanner(faction)) SDL_RenderTexture(renderer, texture, nullptr, &factionBanner);

            SDL_FRect bodyRect = {panel_rect.x,panel_rect.y + bannerSize,panel_rect.w,panel_rect.h - bannerSize};
            SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
            SDL_RenderFillRect(renderer, &bodyRect);
            SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
            SDL_RenderRect(renderer, &bodyRect);

            // faction name
            SDL_FRect nameRect = {bodyRect.x, bodyRect.y + 6.f, bodyRect.w, 24.f};
            drawTextCentered(gameDiplomacySousTitleText, getName(faction), nameRect, white);

            //leader name
            SDL_FRect titleRow = {bodyRect.x, nameRect.y + nameRect.h, bodyRect.w, 22.f};
            drawTextCentered(gameDiplomacyDescText, getLeaderTitle(faction), titleRow, SDL_Color{230, 200, 120, 255});
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderLine(renderer, bodyRect.x + 10.f, titleRow.y + titleRow.h + 2.f, bodyRect.x + bodyRect.w - 10.f, titleRow.y + titleRow.h + 2.f);

            //portrait
            const float portraitSize = 120.f;
            SDL_FRect factionLeaderPortrait = {bodyRect.x + 10.f, titleRow.y + titleRow.h + 8.f, 83.f, portraitSize};
            if (SDL_Texture *portraitTexture = getLeaderPortrait(faction))
                SDL_RenderTexture(renderer, portraitTexture, nullptr, &factionLeaderPortrait);

            //TODOOOOOO
            //ADD AGE AND INFLUENCE NEXT TO PORTRAIT IN FUTURE




            float boxY = factionLeaderPortrait.y + factionLeaderPortrait.h + 10.f;
            const float gap = 10.f;
            const float boxX = panel_rect.x + 10.f;
            const float boxW = panel_rect.w - 20.f;
            //Attributes area
            {
                SDL_FRect attributesRect = {boxX, boxY, boxW, 120.f};
                SDL_FRect attributesContent = drawSection(attributesRect, "Attributes");

                drawText(gameDiplomacyDescText, ("Strength Ranking: " + std::to_string(getStrengthRank(faction))).c_str(),attributesContent.x + 6.f, attributesContent.y, grey);
                float attributeY = attributesContent.y + 22.f;

                if (bIsPlayer) {
                    //Player, Trustworthiness replaces the trait list, same font/size as Strength Rank
                    int trust = std::clamp(playerTrustworthiness, 0, trustworthinessMax);
                    SDL_Color trustColor = GetTrustworthinessColor(trust);

                    drawText(gameDiplomacyDescText, "Trustworthiness:", attributesContent.x + 6.f, attributeY, grey);
                    int trustLabelW = 0, trustLabelH = 0;
                    TTF_GetTextSize(gameDiplomacyDescText, &trustLabelW, &trustLabelH); //string is still the label
                    drawText(gameDiplomacyDescText, GetTrustworthinessLabel(trust),
                             attributesContent.x + 6.f + trustLabelW + 6.f, attributeY, trustColor);
                }
                else if (const FactionAttributesData* attributeData = GetFactionAttributes(faction)) {
                    for (const std::string& attribute : attributeData->attributes) {
                        drawText(gameDiplomacyDescText, attribute.c_str(),
                                 attributesContent.x + 6.f, attributeY, grey);
                        attributeY += 18.f;
                    }
                }
                boxY += attributesRect.h + gap;
            }

            //Relations
            struct RelationBlock { SDL_Texture* icon; const char* title; bool DiplomacyState::*factionFlag;};
            RelationBlock relationBlocks[5] = {
            {vassalDiplomacyIconTexture,  "Vassals", &DiplomacyState::bVassal},
            {militaryAllianceDiplomacyIconTexture, "Military Allies", &DiplomacyState::bMilitaryAlliance},
            {defensiveAllianceDiplomacyIconTexture, "Defensive Pacts", &DiplomacyState::bDefensivePact},
            {warDiplomacyIconTexture, "Enemies", &DiplomacyState::bAtWar},
            {tradeDiplomacyIconTexture, "Trade Treaties", &DiplomacyState::bTrade}
            };
            const float blockTitleH = 20.f;
            const float blockBoxH  = 26.f;
            const float blockGap = 6.f;
            const float blockH = blockTitleH + blockBoxH + blockGap;
            const float relationH   = 36.f + 5 * blockH;

            SDL_FRect relationRect = {boxX, boxY, boxW, relationH};
            SDL_FRect relationContent = drawSection(relationRect, "Relations");

            float blockY = relationContent.y;
            for (const RelationBlock &block: relationBlocks) {
                const bool bIsVassalBlock = (block.factionFlag == &DiplomacyState::bVassal);

                // Other faction vassal panel if is vassal
                bool bIsVassalOfPlayer = false;
                if (bIsVassalBlock && !bIsPlayer) {
                    auto itVassal = diplomacyWithFaction.find((int) faction);
                    bIsVassalOfPlayer = (itVassal != diplomacyWithFaction.end() && itVassal->second.bVassal);
                }

                // Vassal kingdom of: [Player]
                if (bIsVassalOfPlayer) {
                    const float vassalBannerSize = 34.f;
                    const float vassalIconSize = 18.f;

                    TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                    TTF_SetTextString(gameDiplomacyDescText, "Vassal kingdom of:", 0);
                    int vassalTextW = 0, vassalTextH = 0;
                    TTF_GetTextSize(gameDiplomacyDescText, &vassalTextW, &vassalTextH);

                    float totalH = blockTitleH + blockBoxH;
                    float rowW = vassalIconSize + 4.f + vassalTextW + 8.f + vassalBannerSize;
                    float rowX = relationContent.x + (relationContent.w - rowW) / 2.f;
                    float centerY = blockY + totalH / 2.f;

                    SDL_FRect vassalIconRect = {rowX, centerY - vassalIconSize / 2.f, vassalIconSize, vassalIconSize};
                    if (vassalDiplomacyIconTexture) SDL_RenderTexture(renderer, vassalDiplomacyIconTexture, nullptr,
                                                                      &vassalIconRect);

                    TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                    TTF_DrawRendererText(gameDiplomacyDescText, rowX + vassalIconSize + 4.f,
                                         centerY - vassalTextH / 2.f);

                    // Player flag
                    SDL_FRect masterBannerRect = {
                        rowX + vassalIconSize + 4.f + vassalTextW + 8.f, centerY - vassalBannerSize / 2.f,
                        vassalBannerSize, vassalBannerSize
                    };
                    if (SDL_Texture *masterTex = getBanner(player.faction))
                        SDL_RenderTexture(renderer, masterTex, nullptr, &masterBannerRect);

                    blockY += blockH;
                    continue;
                }

                //title centered with Icon + text
                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                TTF_SetTextString(gameDiplomacyDescText, block.title, 0);
                int blockTitleW = 0, blockTitleTextH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &blockTitleW, &blockTitleTextH);

                const float blockIconSize = 18.f;
                float rowW = blockIconSize + 4.f + blockTitleW;
                float rowX = relationContent.x + (relationContent.w - rowW) / 2.f;

                SDL_FRect blockIconRect = {
                    rowX, blockY + (blockTitleH - blockIconSize) / 2.f, blockIconSize, blockIconSize
                };
                if (block.icon) SDL_RenderTexture(renderer, block.icon, nullptr, &blockIconRect);

                TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, rowX + blockIconSize + 4.f,
                                     blockY + (blockTitleH - blockTitleTextH) / 2.f);

                //box where the factions will be listed
                SDL_FRect listBox = {relationContent.x + 2.f, blockY + blockTitleH, relationContent.w - 4.f, blockBoxH};
                SDL_SetRenderDrawColor(renderer, 18, 30, 48, 255);
                SDL_RenderFillRect(renderer, &listBox);
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                SDL_RenderRect(renderer, &listBox);

                // banners of the factions that have this treaty
                std::vector<FactionZone> relatedFactions;
                if (bIsPlayer) {
                    // player panel: every other faction we have this treaty with
                    for (FactionZone f: otherFactions) {
                        auto it = diplomacyWithFaction.find((int) f);
                        if (it != diplomacyWithFaction.end() && it->second.*(block.factionFlag))
                            relatedFactions.push_back(f);
                    }
                } else if (!bIsVassalBlock) {
                    // other faction panel: the player's banner if they have this treaty with us
                    // (jamais pour Vassals : le joueur n'est pas le vassal de l'autre faction)
                    auto it = diplomacyWithFaction.find((int) faction);
                    if (it != diplomacyWithFaction.end() && it->second.*(block.factionFlag))
                        relatedFactions.push_back(player.faction);
                }
                // Enemies of the other faction also include wars joined through the player's vassals
                if (!bIsPlayer && block.factionFlag == &DiplomacyState::bAtWar) {
                    for (FactionZone f : allFactions) {
                        if (f == player.faction || f == faction) continue;
                        if (IsFactionAtWarWith(faction, f)) relatedFactions.push_back(f);
                    }
                }


                const float relBannerSize = blockBoxH - 4.f;
                float relBannerX = listBox.x + 3.f;
                for (FactionZone relatedFaction: relatedFactions) {
                    SDL_FRect relBannerRect = {relBannerX, listBox.y + 2.f, relBannerSize, relBannerSize};
                    if (SDL_Texture *relTex = getBanner(relatedFaction))
                        SDL_RenderTexture(renderer, relTex, nullptr, &relBannerRect);
                    relBannerX += relBannerSize + 4.f;
                }

                blockY += blockH;
            }
            boxY += relationRect.h + gap;

            //Trade Goods
            {
                SDL_FRect tradeRect = {boxX, boxY, boxW, 100.f};
                SDL_FRect tradeContent = drawSection(tradeRect, "Trade goods");

                if (bIsTradingWithSpecificFaction) {

                    // stock of this faction player or AI
                    const std::unordered_map<ResourceType, int> *storedPtr = nullptr;
                    if (bIsPlayer) storedPtr = &goodsStoredByType;
                    else if (AiFactionState *aiState = aiBehaviour.GetState(faction))
                        storedPtr = &aiState->goodsStoredByType;

                    // all raw goods that exist
                    std::vector<ResourceType> rawTypes;
                    for (const auto &[type, data]: GetResourceDatabase()) {
                        if (data.goodsCategory != ResourceCategory::Transformed) rawTypes.push_back(type);
                    }
                    std::sort(rawTypes.begin(), rawTypes.end());

                    const int cols = 4;
                    const float cellGap = 3.f;
                    const float cellW = (tradeContent.w - cellGap * (cols - 1)) / cols;
                    const float cellH = 20.f;
                    const float tradeCellIconSize = 16.f;

                    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

                    for (int i = 0; i < (int) rawTypes.size(); i++) {
                        ResourceType type = rawTypes[i];
                        int amount = 0;
                        if (storedPtr) {
                            auto it = storedPtr->find(type);
                            if (it != storedPtr->end()) amount = it->second;
                        }

                        int col = i % cols;
                        int row = i / cols;
                        SDL_FRect cell = {
                            tradeContent.x + col * (cellW + cellGap),
                            tradeContent.y + row * (cellH + 2.f),
                            cellW, cellH
                        };

                        GoodsDemandLevel demandLevel = GetGoodsDemandLevel(faction, type);
                        bool bNeed = (demandLevel == GoodsDemandLevel::Need);
                        bool bAbundant = (demandLevel == GoodsDemandLevel::Abundant);

                        // frame that is green ,red or gray
                        if (bNeed) {
                            SDL_SetRenderDrawColor(renderer, 60, 200, 80, 50);
                            SDL_RenderFillRect(renderer, &cell);
                            SDL_SetRenderDrawColor(renderer, 60, 200, 80, 255);
                        } else if (bAbundant) {
                            SDL_SetRenderDrawColor(renderer, 220, 60, 60, 50);
                            SDL_RenderFillRect(renderer, &cell);
                            SDL_SetRenderDrawColor(renderer, 220, 60, 60, 255);
                        } else {
                            SDL_SetRenderDrawColor(renderer, 70, 80, 95, 255);
                        }
                        SDL_RenderRect(renderer, &cell);
                        SDL_FRect cellInner = {cell.x + 1.f, cell.y + 1.f, cell.w - 2.f, cell.h - 2.f};
                        SDL_RenderRect(renderer, &cellInner); // 2px frame

                        // icon
                        SDL_Texture *goodsIcon = GetResourceTypeIcon(type);
                        SDL_FRect goodsIconRect = {
                            cell.x + 3.f, cell.y + (cell.h - tradeCellIconSize) / 2.f, tradeCellIconSize,
                            tradeCellIconSize
                        };
                        if (goodsIcon) SDL_RenderTexture(renderer, goodsIcon, nullptr, &goodsIconRect);

                        // amount
                        std::string amountStr = std::to_string(amount);
                        TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                        TTF_SetTextString(gameDiplomacyDescText, amountStr.c_str(), 0);
                        TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                        int amountW = 0, amountH = 0;
                        TTF_GetTextSize(gameDiplomacyDescText, &amountW, &amountH);
                        TTF_DrawRendererText(gameDiplomacyDescText, goodsIconRect.x + tradeCellIconSize + 4.f,cell.y + (cell.h - amountH) / 2.f);
                    }
                } else {
                    // Known Factions screen: only what the faction really produces
                    auto factionProduces = [&](ResourceType type) -> bool {
                        for (int i = 0; i < (int) settlements.size(); i++) {
                            const Settlement &st = settlements[i];
                            if (provinces[st.settlementData.provinceID].owner != faction) continue;
                            for (int slot = 0; slot < (int) st.settlementData.buildings.size(); slot++) {
                                BuildingType bt = st.settlementData.buildings[slot];
                                if (bt == BuildingType::None) continue;
                                if (IsBuildingSlotDamaged(i, slot)) continue;
                                const BuildingData *bd = GetBuildingData(bt);
                                if (!bd) continue;
                                for (const auto &produced: bd->resourcesProduced) {
                                    if (produced.type == type) return true;
                                }
                            }
                        }
                        return false;
                    };
                    // player , ai stock
                    const std::unordered_map<ResourceType, int> *tradeStockPtr = nullptr;
                    if (bIsPlayer) tradeStockPtr = &goodsStoredByType;
                    else if (AiFactionState *aiStockState = aiBehaviour.GetState(faction))
                        tradeStockPtr = &aiStockState->goodsStoredByType;

                    auto factionHasStock = [&](ResourceType type) -> bool {
                        if (!tradeStockPtr) return false;
                        auto it = tradeStockPtr->find(type);
                        return it != tradeStockPtr->end() && it->second > 0;
                    };

                    // 1| export, -1| import, 0| nothing
                    auto getTradeFlow = [&](ResourceType type) -> int {
                        for (FactionZone f : otherFactions) {
                            auto it = diplomacyWithFaction.find((int)f);
                            if (it == diplomacyWithFaction.end() || it->second.tradeTurnsRemaining <= 0) continue;

                            if (bIsPlayer) {
                                for (const auto &[t, a] : it->second.tradeGive)    if (t == type && a > 0) return 1;
                                for (const auto &[t, a] : it->second.tradeReceive) if (t == type && a > 0) return -1;
                            } else if (f == faction) {
                                for (const auto &[t, a] : it->second.tradeReceive) if (t == type && a > 0) return 1;
                                for (const auto &[t, a] : it->second.tradeGive)    if (t == type && a > 0) return -1;
                            }
                        }
                        return 0;
                    };


                    std::vector<ResourceType> rawTradeTypes;
                    std::vector<ResourceType> transformedTradeTypes;
                    for (const auto &[type, data]: GetResourceDatabase()) {
                        if (!factionProduces(type) && !factionHasStock(type)) continue;
                        (data.goodsCategory == ResourceCategory::Transformed ? transformedTradeTypes : rawTradeTypes).
                                push_back(type);
                    }
                    std::sort(rawTradeTypes.begin(), rawTradeTypes.end());
                    std::sort(transformedTradeTypes.begin(), transformedTradeTypes.end());

                    const float tradeIconSize = 20.f;
                    const float tradeIconGap = 3.f;
                    int iconsPerRow = std::max(
                        1, (int) ((tradeContent.w + tradeIconGap) / (tradeIconSize + tradeIconGap)));

                    float tradeRowY = tradeContent.y;

                    //is this good part of an active trade agreement?/if so export icon or import icons.
                    auto isGoodExported = [&](ResourceType type) -> bool {
                        for (FactionZone f : otherFactions) {
                            auto it = diplomacyWithFaction.find((int)f);
                            if (it == diplomacyWithFaction.end() || it->second.tradeTurnsRemaining <= 0) continue;
                            for (const auto& [t, amount] : it->second.tradeGive)
                                if (t == type && amount > 0) return true;
                        }
                        return false;
                    };
                    auto isGoodImported = [&](ResourceType type) -> bool {
                        auto it = diplomacyWithFaction.find((int)faction);
                        if (it == diplomacyWithFaction.end() || it->second.tradeTurnsRemaining <= 0) return false;
                        for (const auto& [t, amount] : it->second.tradeReceive)
                            if (t == type && amount > 0) return true;
                        return false;
                    };

                    auto drawTradeIconGroup = [&](const std::vector<ResourceType> &types) {
                        int iconIndex = 0;
                        for (ResourceType type: types) {
                            SDL_Texture *goodsIcon = GetResourceTypeIcon(type);
                            if (!goodsIcon) continue;

                            int col = iconIndex % iconsPerRow;
                            int row = iconIndex / iconsPerRow;
                            SDL_FRect goodsIconRect = {
                                tradeContent.x + 1.f + col * (tradeIconSize + tradeIconGap),
                                tradeRowY + row * (tradeIconSize + tradeIconGap),
                                tradeIconSize, tradeIconSize
                            };
                            SDL_RenderTexture(renderer, goodsIcon, nullptr, &goodsIconRect);

                            // import / export indicator
                            int tradeFlow = getTradeFlow(type);
                            SDL_Texture *arrowTexture = nullptr;
                            if (tradeFlow == 1) arrowTexture = diplomacyGoodsExportArrowIndicatorTexture;
                            else if (tradeFlow == -1) arrowTexture = diplomacyGoodsImportArrowIndicatorTexture;
                            if (arrowTexture) {
                                const float tradeArrowSize = 10.f;
                                SDL_FRect arrowRect = {
                                    goodsIconRect.x + goodsIconRect.w - tradeArrowSize * 0.6f,
                                    goodsIconRect.y + goodsIconRect.h - tradeArrowSize * 0.6f,
                                    tradeArrowSize, tradeArrowSize
                                };
                                SDL_RenderTexture(renderer, arrowTexture, nullptr, &arrowRect);
                            }
                            iconIndex++;
                        }
                        if (iconIndex > 0) {
                            int rowsUsed = (iconIndex + iconsPerRow - 1) / iconsPerRow;
                            tradeRowY += rowsUsed * (tradeIconSize + tradeIconGap);
                        }
                    };

                    drawTradeIconGroup(rawTradeTypes);
                    drawTradeIconGroup(transformedTradeTypes);
                }
            }

        };

        //rects
        SDL_FRect playerPanel = {0.f, 300.f, 280.f, 780.f};
        SDL_FRect otherPanel  = {1640.f, 300.f, 280.f, 780.f};
        drawFactionPanel(playerPanel, player.faction, true);
        drawFactionPanel(otherPanel, otherFaction, false);

        //Faction selection background
        SDL_FRect factionSelectionBackgroundRect = {605.f, 745.f, 710.f, 335.f};
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderFillRect(renderer, &factionSelectionBackgroundRect);
        SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
        SDL_RenderRect(renderer, &factionSelectionBackgroundRect);

        if (!bIsTradingWithSpecificFaction) {
            //Title + Text
            SDL_FRect factionSelectionTitleRect = { 830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &factionSelectionTitleRect);
            TTF_SetTextWrapWidth(gameDiplomacyTitleText, 0);
            TTF_SetTextString(gameDiplomacyTitleText, "Known Factions", 0);
            TTF_SetTextColor(gameDiplomacyTitleText, 255, 255, 255, 255);
            int w= 0;
            int h= 0;
            TTF_GetTextSize(gameDiplomacyTitleText, &w, &h);
            TTF_DrawRendererText(gameDiplomacyTitleText, factionSelectionTitleRect.x + (factionSelectionTitleRect.w - w) / 2.f, factionSelectionTitleRect.y + (factionSelectionTitleRect.h - h) / 2.f);
            //Inside background Rect
            float rectBackgroundCategoriesX = 10.f + factionSelectionBackgroundRect.x;
            float rectBackgroundCategoriesY = 20.f + factionSelectionBackgroundRect.y;
            //categories like faction, strength rank, regions, treaties, attitude.
            SDL_FRect factionSelectionCategoriesRect = {rectBackgroundCategoriesX,rectBackgroundCategoriesY, factionSelectionBackgroundRect.w - 20.f, 25};
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
            SDL_RenderFillRect(renderer, &factionSelectionCategoriesRect);
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
            SDL_RenderRect(renderer, &factionSelectionCategoriesRect);

            //different col for each selection categories
            const float colFactionNameX = factionSelectionCategoriesRect.x + 15.f;
            const float colStrengthX = factionSelectionCategoriesRect.x + 185.f;
            const float colRegionControlledX = factionSelectionCategoriesRect.x + 345.f;
            const float colCurrentTreatiesX = factionSelectionCategoriesRect.x + 440.f;
            const float colAttitudeX = factionSelectionCategoriesRect.x + 560.f;
            float categoryTextY = factionSelectionCategoriesRect.y + 2.f;
            //Names attributed to each col
            drawText(gameDiplomacyDescText, "Faction", colFactionNameX, categoryTextY, white);
            drawText(gameDiplomacyDescText, "Strength Rank", colStrengthX, categoryTextY, white);
            drawText(gameDiplomacyDescText, "Regions", colRegionControlledX, categoryTextY, white);
            drawText(gameDiplomacyDescText, "Treaties", colCurrentTreatiesX, categoryTextY, white);
            drawText(gameDiplomacyDescText, "Attitude", colAttitudeX, categoryTextY, white);

            //mouse hovered the rows
            float mouseXRow;
            float mouseYRow;
            SDL_GetMouseState(&mouseXRow, &mouseYRow);
            float lenghtXRow;
            float lenghtYRow;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXRow, mouseYRow, &lenghtXRow, &lenghtYRow);
            SDL_FPoint mouseRowPt = {lenghtXRow, lenghtYRow};

            //One row per other factions
            diplomacyFactionRowRects.clear();
            const float rowH = 60.f;
            const float rowGap = 6.0f;
            float rowY = factionSelectionCategoriesRect.y + factionSelectionCategoriesRect.h + 8.f;
            bool bHoveredAttitudeIcon = false;
            FactionZone hoveredAttitudeFaction = FactionZone::Knight;
            SDL_FRect hoveredAttitudeIconRect = {0.f, 0.f, 0.f, 0.f};

            //for|| to create the rect for each factions other than the player decided earlier
            for (FactionZone faction_zone: otherFactions) {
                //rowrects
                SDL_FRect rowRect = {factionSelectionBackgroundRect.x + 10.f, rowY, factionSelectionBackgroundRect.w - 20.f, rowH};

                //hovered row rect color change
                bool bIsSelected = (faction_zone == selectedDiplomacyFaction);
                bool bIsHovered = SDL_PointInRectFloat(&mouseRowPt, &rowRect);

                if (bIsSelected)SDL_SetRenderDrawColor(renderer, 60, 75, 105, 255);
                else if (bIsHovered) SDL_SetRenderDrawColor(renderer, 45, 45, 55, 255);
                else SDL_SetRenderDrawColor(renderer, 22, 22, 22, 255);
                SDL_RenderFillRect(renderer, &rowRect);
                SDL_SetRenderDrawColor(renderer, bIsSelected ? 200: 90, bIsSelected ? 200:90, bIsSelected ? 200: 90, 255);
                SDL_RenderRect(renderer, &rowRect);
                float textY = rowRect.y + (rowRect.h - 22.f) / 2.0f;

                //Faction name + Banner
                SDL_FRect bannerRect = {colFactionNameX, rowRect.y + 8.0f, 44.f, 44.f};
                if (SDL_Texture *bannerTexture = getBanner(faction_zone)) {
                    SDL_RenderTexture(renderer, bannerTexture, nullptr, &bannerRect);
                }
                drawText(gameDiplomacySousTitleText, getName(faction_zone), colFactionNameX + 52.f, textY, white);

                //Strength rank section
                int strength = strengthByFaction[faction_zone];
                int playerStrength = strengthByFaction[player.faction];

                //Rank 1
                drawText(gameDiplomacySousTitleText, std::to_string(getStrengthRank(faction_zone)).c_str(), colStrengthX, textY, white);
                //yellow red Bar
                float totalStrength = (float)(strength + playerStrength);
                float playerShare = (totalStrength > 0.f) ? ((float)playerStrength / totalStrength) : 0.5f;

                SDL_FRect strengthBarBg = {colStrengthX + 45.f, rowRect.y + (rowRect.h - 12.f) / 2.f, 90.f, 12.f};
                SDL_SetRenderDrawColor(renderer, 120, 20, 20, 255);   //red others
                SDL_RenderFillRect(renderer, &strengthBarBg);
                SDL_FRect strengthBarFill = {strengthBarBg.x, strengthBarBg.y, strengthBarBg.w * playerShare, strengthBarBg.h};
                SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);  //yellowplayer
                SDL_RenderFillRect(renderer, &strengthBarFill);
                SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
                SDL_RenderRect(renderer, &strengthBarBg);

                //Regions settlements amount per settlements
                int settlementcount = 0;
                for (const auto& settlementsOwns: settlements) {
                    if (provinces[settlementsOwns.settlementData.provinceID].owner == faction_zone) {
                        settlementcount ++;
                    }
                }
                drawText(gameDiplomacySousTitleText, std::to_string(settlementcount).c_str(), colRegionControlledX, textY, white);

                //Treaties
                //nothing for now
                //attitude + info icon
                std::vector<AttitudeModifier> attitudeMods = BuildAttitudeModifiers(faction_zone);
                int attitudeTotal = GetTotalAttitude(attitudeMods);
                AttitudeColor attitudeCol = GetAttitudeColor(attitudeTotal);
                drawText(gameDiplomacySousTitleText, GetAttitudeLabel(attitudeTotal), colAttitudeX, textY,
                         SDL_Color{attitudeCol.r, attitudeCol.g, attitudeCol.b, 255});

                //the label is still the current string, so its width tells us where the icon goes
                int attitudeLabelW = 0, attitudeLabelH = 0;
                TTF_GetTextSize(gameDiplomacySousTitleText, &attitudeLabelW, &attitudeLabelH);

                const float infoIconRadius = 9.f;
                Circle attitudeInfoCircle = {
                    std::min(colAttitudeX + attitudeLabelW + 16.f, rowRect.x + rowRect.w - 20.f),
                    rowRect.y + rowRect.h / 2.f,
                    infoIconRadius
                };
                bool bOnAttitudeInfoIcon = ClickInsideCircle(mouseRowPt.x, mouseRowPt.y, attitudeInfoCircle);

                SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); //outline
                RenderCircle(attitudeInfoCircle.circleX, attitudeInfoCircle.circleY, attitudeInfoCircle.radius);
                SDL_SetRenderDrawColor(renderer, bOnAttitudeInfoIcon ? 70 : 30, bOnAttitudeInfoIcon ? 100 : 45,
                                       bOnAttitudeInfoIcon ? 170 : 80, 255); //fill
                RenderCircle(attitudeInfoCircle.circleX, attitudeInfoCircle.circleY, attitudeInfoCircle.radius - 1.5f);

                SDL_FRect attitudeInfoIconRect = {
                    attitudeInfoCircle.circleX - infoIconRadius, attitudeInfoCircle.circleY - infoIconRadius,
                    infoIconRadius * 2.f, infoIconRadius * 2.f
                };
                drawTextCentered(gameDiplomacyDescText, "i", attitudeInfoIconRect, white);

                if (bOnAttitudeInfoIcon) {
                    bHoveredAttitudeIcon = true;
                    hoveredAttitudeFaction = faction_zone;
                    hoveredAttitudeIconRect = attitudeInfoIconRect;
                }
                //Clickable of the vector
                diplomacyFactionRowRects.push_back({rowRect, faction_zone});
                rowY += rowH + rowGap; //to spawn the other rects after this one
            }
            //Button to start diplomacywith specific faction
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            float mouseXStartDiplomacy, mouseYStartDiplomacy;
            SDL_GetMouseState(&mouseXStartDiplomacy, &mouseYStartDiplomacy);
            float lenghtXStartDiplomacy, lenghtYStartDiplomacy;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXStartDiplomacy, mouseYStartDiplomacy, &lenghtXStartDiplomacy, &lenghtYStartDiplomacy);
            bool bHoveredStartDiplomacyButton = ClickInsideCircle(lenghtXStartDiplomacy, lenghtYStartDiplomacy, DiplomacyButtonStartGame);
            Uint8 startAlpha = bHoveredStartDiplomacyButton ? 255:200;
            SDL_SetTextureAlphaMod(gameStartDiplomacyTexture, startAlpha);
            RenderBoutonCercle(DiplomacyButtonStartGame, nullptr, gameStartDiplomacyTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameStartDiplomacyTexture, 255);

            //Retour Game
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            float mouseXReturn, mouseYReturn;
            SDL_GetMouseState(&mouseXReturn, &mouseYReturn);
            float lenghtXReturn, lenghtYReturn;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
            bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, DiplomacyButtonReturnGame);
            Uint8 returnAlpha = bHoveredReturnButton ? 255:200;
            SDL_SetTextureAlphaMod(gameQuitDealTexture, returnAlpha);
            RenderBoutonCercle(DiplomacyButtonReturnGame, nullptr, gameQuitDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);


            //Hovered mouse on top of start diplomacy (initiate Diplomacy)
            if (bHoveredStartDiplomacyButton) {
                const char *startDiplomacySpecificFactionLabel = "Initiate Diplomacy";
                TTF_SetTextString(gameDiplomacyDescText, startDiplomacySpecificFactionLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXStartDiplomacy + 15.f; //offset on the cursor
                float textY = lenghtYStartDiplomacy - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8, 240);
                SDL_FRect tooltipStartDipBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipStartDipBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipStartDipBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX+ padX, textY + padY);
            }
            //hovered mouse on top of Quit diplomacy (`Cancel``)
            if (bHoveredReturnButton) {
                const char *quitDiplomacyLabel = "Cancel";
                TTF_SetTextString(gameDiplomacyDescText, quitDiplomacyLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXReturn + 15.f;//offset on the cursor
                float textY = lenghtYReturn - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8,240);
                SDL_FRect tooltipReturnDipBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipReturnDipBackground);
                SDL_SetRenderDrawColor(renderer, 40,90,110,255);
                SDL_RenderRect(renderer, &tooltipReturnDipBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }

            //Attitude tooltip: every modifier + total
            if (bHoveredAttitudeIcon) {
                std::vector<AttitudeModifier> tipMods = BuildAttitudeModifiers(hoveredAttitudeFaction);
                int tipTotal = GetTotalAttitude(tipMods);
                AttitudeColor tipTotalCol = GetAttitudeColor(tipTotal);

                const float tipW = 320.f;
                const float tipTitleH = 28.f;
                const float tipRowH = 22.f;
                const float tipPad = 8.f;
                int tipLines = tipMods.empty() ? 1 : (int) tipMods.size();
                float tipH = tipTitleH + tipPad + tipLines * tipRowH + 12.f + tipRowH + tipPad;

                float tipX = hoveredAttitudeIconRect.x + hoveredAttitudeIconRect.w + 12.f;
                float tipY = hoveredAttitudeIconRect.y + hoveredAttitudeIconRect.h / 2.f - tipH / 2.f;
                if (tipX + tipW > 1910.f) tipX = hoveredAttitudeIconRect.x - tipW - 12.f;
                if (tipY < 5.f) tipY = 5.f;
                if (tipY + tipH > 1075.f) tipY = 1075.f - tipH;

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tipBg = {tipX, tipY, tipW, tipH};
                SDL_RenderFillRect(renderer, &tipBg);
                SDL_SetRenderDrawColor(renderer, 25, 45, 70, 255);
                SDL_FRect tipTitleBar = {tipX, tipY, tipW, tipTitleH};
                SDL_RenderFillRect(renderer, &tipTitleBar);
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                SDL_RenderRect(renderer, &tipBg);

                std::string tipTitle = std::string(getName(hoveredAttitudeFaction)) + " Attitude";
                drawTextCentered(gameDiplomacySousTitleText, tipTitle.c_str(), tipTitleBar, white);

                //right aligned text
                auto drawRightText = [&](const char *str, float rightX, float y, SDL_Color c) {
                    TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                    TTF_SetTextString(gameDiplomacyDescText, str, 0);
                    TTF_SetTextColor(gameDiplomacyDescText, c.r, c.g, c.b, c.a);
                    int w = 0, h = 0;
                    TTF_GetTextSize(gameDiplomacyDescText, &w, &h);
                    TTF_DrawRendererText(gameDiplomacyDescText, rightX - w, y);
                };

                float tipLineY = tipY + tipTitleH + tipPad;
                float tipRightX = tipX + tipW - 10.f;

                if (tipMods.empty()) {
                    drawText(gameDiplomacyDescText, "No modifiers", tipX + 10.f, tipLineY, grey);
                    tipLineY += tipRowH;
                } else {
                    for (const AttitudeModifier &m: tipMods) {
                        std::string label = m.name;
                        if (m.turnsRemaining > 0) label += " (" + std::to_string(m.turnsRemaining) + " turns)";
                        drawText(gameDiplomacyDescText, label.c_str(), tipX + 10.f, tipLineY, grey);

                        std::string valueStr = (m.value > 0 ? "+" : "") + std::to_string(m.value);
                        SDL_Color valueColor = m.value > 0
                                                   ? SDL_Color{100, 220, 60, 255}
                                                   : m.value < 0
                                                         ? SDL_Color{220, 60, 60, 255}
                                                         : SDL_Color{180, 180, 180, 255};
                        drawRightText(valueStr.c_str(), tipRightX, tipLineY, valueColor);
                        tipLineY += tipRowH;
                    }
                }

                //separator + total
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 200);
                SDL_RenderLine(renderer, tipX + 6.f, tipLineY + 3.f, tipX + tipW - 6.f, tipLineY + 3.f);
                tipLineY += 12.f;

                drawText(gameDiplomacyDescText, "Total", tipX + 10.f, tipLineY, white);
                std::string totalStr = std::string(GetAttitudeLabel(tipTotal)) + " (" + (tipTotal > 0 ? "+" : "") +
                                       std::to_string(tipTotal) + ")";
                drawRightText(totalStr.c_str(), tipRightX, tipLineY,
                              SDL_Color{tipTotalCol.r, tipTotalCol.g, tipTotalCol.b, 255});
            }

        }
        //Inside Specific trade with other faction
        if (bIsTradingWithSpecificFaction && !bShowDeclareWarPanel && !bShowPaymentPanel && !bShowTradePanel && !bShowDealRejectedPanel && !bShowEndTreatyPanel) {
            SDL_FRect tradeTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &tradeTitleRect);
            SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
            SDL_RenderRect(renderer, &tradeTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "Diplomacy", tradeTitleRect, white);

            //Button to show the different possibilities to trade. If already have the treaty with the specific faction, must not show
            //2 different areas (Offer, Demand)
            const float tradePadding = 24.f;
            const float tradePanelGap = 21.f;

            //Button Add Offer/Demand top center
            DiplomacyAddOfferDemandButton = {
                factionSelectionBackgroundRect.x + (factionSelectionBackgroundRect.w - 256.f) / 2.f,
                factionSelectionBackgroundRect.y + 34.f, 256.f, 35.f
            };
            float mouseXAddOffer, mouseYAddOffer;
            SDL_GetMouseState(&mouseXAddOffer, &mouseYAddOffer);
            float lenghtXAddOffer, lenghtYAddOffer;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXAddOffer, mouseYAddOffer, &lenghtXAddOffer, &lenghtYAddOffer);
            SDL_FPoint mouseAddOfferPt = {lenghtXAddOffer, lenghtYAddOffer};
            bool bHoveredAddOffer = SDL_PointInRectFloat(&mouseAddOfferPt, &DiplomacyAddOfferDemandButton);

            if (bHoveredAddOffer) SDL_SetRenderDrawColor(renderer, 0, 60, 220, 255);
            else SDL_SetRenderDrawColor(renderer, 0, 0, 100, 255);
            SDL_RenderFillRect(renderer, &DiplomacyAddOfferDemandButton);
            SDL_SetRenderDrawColor(renderer, 80, 150, 255, 255);
            SDL_RenderRect(renderer, &DiplomacyAddOfferDemandButton);
            drawTextCentered(gameDiplomacySousTitleText, "Add Offer/Demand", DiplomacyAddOfferDemandButton, white);
            //Money of player currently
            SDL_FRect dealGoldIconRect = {
                factionSelectionBackgroundRect.x + 24.f,
                factionSelectionBackgroundRect.y + 23.f,
                18.f, 18.f
            };
            SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &dealGoldIconRect);
            drawText(gameDiplomacySousTitleText, std::to_string(player.currentGold).c_str(), dealGoldIconRect.x + 24.f, factionSelectionBackgroundRect.y + 21.f, white);

            float dealPlayerStrength = (float)strengthByFaction[player.faction];
            float dealOtherStrength = (float)strengthByFaction[otherFaction];
            float dealTotalStrength = dealPlayerStrength + dealOtherStrength;
            float dealPlayerShare = (dealTotalStrength > 0.f) ? (dealPlayerStrength / dealTotalStrength) : 0.5f;

            SDL_FRect dealBarRect = {factionSelectionBackgroundRect.x + 565.f,factionSelectionBackgroundRect.y + 32.f,80.f, 8.f};
            SDL_SetRenderDrawColor(renderer, 120, 20, 20, 255);   //Red other factions
            SDL_RenderFillRect(renderer, &dealBarRect);
            SDL_FRect dealBarFill = {dealBarRect.x, dealBarRect.y, dealBarRect.w * dealPlayerShare, dealBarRect.h};
            SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);  //yellow player
            SDL_RenderFillRect(renderer, &dealBarFill);
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderRect(renderer, &dealBarRect);

            //3 different pannels
            const float panelsTop = factionSelectionBackgroundRect.y + 73.f;
            const float panelsH = 191.f;
            const float offersW = 250.f;
            const float demandsW = 250.f;
            const float treatiesW = 115.f;;
            const float panelsStartX = factionSelectionBackgroundRect.x + tradePadding;

            SDL_FRect yourOffersRect = {panelsStartX, panelsTop, offersW, panelsH};
            SDL_FRect yourDemandsRect = {yourOffersRect.x + offersW + tradePanelGap, panelsTop, demandsW, panelsH};
            SDL_FRect treatiesRect = {yourDemandsRect.x + demandsW + tradePanelGap, panelsTop, treatiesW, panelsH};

            //drawSection to the contents
            SDL_FRect yourOffersContent = drawSection(yourOffersRect, "Your Offers");
            SDL_FRect yourDemandsContent = drawSection(yourDemandsRect, "Your Demands");
            SDL_FRect treatiesContent = drawSection(treatiesRect, "Treaties");
            //Player offer section
            {
                const SDL_FRect& offersViewport = yourOffersContent;
                dealOffersViewportRect = offersViewport;
                dealOfferRemoveRects.clear();

                const float offerPad = 8.f;
                const float offerRowH = 58.f;
                const float offerRowGap = 8.f;
                const float offerRemoveSize = 22.f;
                const float offerRemoveGap = 8.f;
                const float offerScrollbarW = 6.f;

                int offerCount = (int)dealOffers.size();
                float offersContentHeight = offerPad * 2.f + offerCount * offerRowH + std::max(0, offerCount - 1) * offerRowGap;
                dealOffersMaxScroll = std::max(0.f, offersContentHeight - offersViewport.h);
                dealOffersScrollOffset = std::clamp(dealOffersScrollOffset, 0.f, dealOffersMaxScroll);
                bool bOffersNeedScroll = dealOffersMaxScroll > 0.f;

                float offerRowW = offersViewport.w - offerPad * 2.f - offerRemoveSize - offerRemoveGap - (bOffersNeedScroll ? offerScrollbarW + 4.f : 0.f);

                SDL_Rect offersClip = {(int)offersViewport.x, (int)offersViewport.y, (int)offersViewport.w, (int)offersViewport.h};
                SDL_SetRenderClipRect(renderer, &offersClip);

                float offerY = offersViewport.y + offerPad - dealOffersScrollOffset;
                for (int i = 0; i < offerCount; i++) {
                    const DealOffer& offer = dealOffers[i];
                    bool bOfferVisible = (offerY + offerRowH >= offersViewport.y) && (offerY <= offersViewport.y + offersViewport.h);
                    if (bOfferVisible) {
                        SDL_FRect offerRect = {offersViewport.x + offerPad, offerY, offerRowW, offerRowH};
                        SDL_SetRenderDrawColor(renderer, 25, 32, 45, 255);
                        SDL_RenderFillRect(renderer, &offerRect);
                        SDL_SetRenderDrawColor(renderer, 120, 135, 160, 255);
                        SDL_RenderRect(renderer, &offerRect);
                        SDL_FRect offerInner = {offerRect.x + 3.f, offerRect.y + 3.f, offerRect.w - 6.f, offerRect.h - 6.f};
                        SDL_SetRenderDrawColor(renderer, 60, 75, 100, 255);
                        SDL_RenderRect(renderer, &offerInner);

                        float offerHalfH = offerRect.h / 2.f;
                        SDL_FRect offerTitleRect = {offerRect.x, offerRect.y, offerRect.w, offerHalfH};

                        switch (offer.type) {
                            case OfferType::GoldGift: {
                                drawTextCentered(gameDiplomacyDescText, "Payments (Gift)", offerTitleRect, white);

                                SDL_SetRenderDrawColor(renderer, 60, 75, 100, 255);
                                SDL_RenderLine(renderer, offerInner.x, offerRect.y + offerHalfH, offerInner.x + offerInner.w, offerRect.y + offerHalfH);

                                std::string offerAmountStr = std::to_string(offer.amount);
                                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                                TTF_SetTextString(gameDiplomacyDescText, offerAmountStr.c_str(), 0);
                                TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                                int offerAmountW = 0, offerAmountH = 0;
                                TTF_GetTextSize(gameDiplomacyDescText, &offerAmountW, &offerAmountH);
                                const float offerCoinSize = 16.f;
                                float offerAmountTotalW = offerCoinSize + 6.f + offerAmountW;
                                float offerAmountX = offerRect.x + (offerRect.w - offerAmountTotalW) / 2.f;
                                float offerAmountCenterY = offerRect.y + offerHalfH + offerHalfH / 2.f;
                                SDL_FRect offerCoinRect = {offerAmountX, offerAmountCenterY - offerCoinSize / 2.f, offerCoinSize, offerCoinSize};
                                SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &offerCoinRect);
                                TTF_DrawRendererText(gameDiplomacyDescText, offerAmountX + offerCoinSize + 6.f, offerAmountCenterY - offerAmountH / 2.f);
                                break;
                            }
                            case OfferType::Resource: {
                                drawTextCentered(gameDiplomacyDescText, "Trade (Goods)", offerTitleRect, white);

                                SDL_SetRenderDrawColor(renderer, 60, 75, 100, 255);
                                SDL_RenderLine(renderer, offerInner.x, offerRect.y + offerHalfH, offerInner.x + offerInner.w, offerRect.y + offerHalfH);

                                std::string resStr = std::string(GetResourceTypeName(offer.resourceType)) + " x" + std::to_string(offer.amount);
                                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                                TTF_SetTextString(gameDiplomacyDescText, resStr.c_str(), 0);
                                TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                                int resW = 0, resH = 0;
                                TTF_GetTextSize(gameDiplomacyDescText, &resW, &resH);

                                const float resIconSize = 16.f;
                                float resTotalW = resIconSize + 6.f + resW;
                                float resX = offerRect.x + (offerRect.w - resTotalW) / 2.f;
                                float resCenterY = offerRect.y + offerHalfH + offerHalfH / 2.f;

                                SDL_FRect resIconRect = {resX, resCenterY - resIconSize / 2.f, resIconSize, resIconSize};
                                if (SDL_Texture* icon = GetResourceTypeIcon(offer.resourceType))
                                    SDL_RenderTexture(renderer, icon, nullptr, &resIconRect);
                                TTF_DrawRendererText(gameDiplomacyDescText, resX + resIconSize + 6.f, resCenterY - resH / 2.f);
                                break;
                            }
                        }


                        //Round X button to cancel this offer
                        float offerBtnR = offerRemoveSize / 2.f;
                        float offerBtnCX = offerRect.x + offerRect.w + offerRemoveGap + offerBtnR;
                        float offerBtnCY = offerRect.y + offerRect.h / 2.f;
                        SDL_FRect offerRemoveRect = {offerBtnCX - offerBtnR, offerBtnCY - offerBtnR, offerRemoveSize, offerRemoveSize};
                        bool bHoveredOfferRemove = SDL_PointInRectFloat(&mouseAddOfferPt, &offerRemoveRect) &&
                                                   SDL_PointInRectFloat(&mouseAddOfferPt, &offersViewport);

                        SDL_SetRenderDrawColor(renderer, 200, 210, 230, 255);
                        RenderCircle(offerBtnCX, offerBtnCY, offerBtnR);
                        SDL_SetRenderDrawColor(renderer, bHoveredOfferRemove ? 70 : 40, bHoveredOfferRemove ? 100 : 70, bHoveredOfferRemove ? 170 : 130, 255);
                        RenderCircle(offerBtnCX, offerBtnCY, offerBtnR - 1.5f);
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                        const float offerXs = 4.f;
                        SDL_RenderLine(renderer, offerBtnCX - offerXs, offerBtnCY - offerXs, offerBtnCX + offerXs, offerBtnCY + offerXs);
                        SDL_RenderLine(renderer, offerBtnCX - offerXs, offerBtnCY + offerXs, offerBtnCX + offerXs, offerBtnCY - offerXs);

                        dealOfferRemoveRects.push_back({offerRemoveRect, i});
                    }
                    offerY += offerRowH + offerRowGap;
                }
                SDL_SetRenderClipRect(renderer, nullptr);

                // scrollbar
                if (bOffersNeedScroll) {
                    SDL_FRect offersTrack = {offersViewport.x + offersViewport.w - offerScrollbarW - 2.f, offersViewport.y + 2.f, offerScrollbarW, offersViewport.h - 4.f};
                    SDL_SetRenderDrawColor(renderer, 20, 28, 42, 255);
                    SDL_RenderFillRect(renderer, &offersTrack);
                    float offersThumbH = std::max(20.f, offersTrack.h * (offersViewport.h / offersContentHeight));
                    float offersThumbY = offersTrack.y + (offersTrack.h - offersThumbH) * (dealOffersScrollOffset / dealOffersMaxScroll);
                    SDL_FRect offersThumb = {offersTrack.x, offersThumbY, offerScrollbarW, offersThumbH};
                    SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                    SDL_RenderFillRect(renderer, &offersThumb);
                }
            }
            // player demands inset rows + remove button + scroll
            {
                const SDL_FRect& viewport = yourDemandsContent;
                dealDemandsViewportRect = viewport;
                dealDemandRemoveRects.clear();

                const float demandPad = 8.f;
                const float demandRowH = 58.f;
                const float demandRowGap = 8.f;
                const float removeBtnSize = 22.f;
                const float removeBtnGap = 8.f;
                const float scrollbarW = 6.f;

                int goldDemandRow = (dealGoldDemandOffer > 0) ? 1 : 0;
                int resourceDemandCount = (int)dealResourceDemands.size();
                int demandCount = goldDemandRow + resourceDemandCount + (int)dealDemands.size();
                float contentHeight = demandPad * 2.f + demandCount * demandRowH + std::max(0, demandCount - 1) * demandRowGap;
                dealDemandsMaxScroll = std::max(0.f, contentHeight - viewport.h);
                dealDemandsScrollOffset = std::clamp(dealDemandsScrollOffset, 0.f, dealDemandsMaxScroll);
                bool bNeedsScroll = dealDemandsMaxScroll > 0.f;

                // row width leaves room for the X button on the right (and the scrollbar if needed)
                float rowW = viewport.w - demandPad * 2.f - removeBtnSize - removeBtnGap - (bNeedsScroll ? scrollbarW + 4.f : 0.f);

                SDL_Rect clip = {(int)viewport.x, (int)viewport.y, (int)viewport.w, (int)viewport.h};
                SDL_SetRenderClipRect(renderer, &clip);

                float rowY = viewport.y + demandPad - dealDemandsScrollOffset;
                for (int i = 0; i < demandCount; i++) {
                    bool bDemandVisible = (rowY + demandRowH >= viewport.y) && (rowY <= viewport.y + viewport.h);
                    if (bDemandVisible) {
                        bool bIsGoldRow = (goldDemandRow == 1 && i == 0);
                        int afterGold = i - goldDemandRow;
                        bool bIsResourceRow = !bIsGoldRow && afterGold < resourceDemandCount;
                        int resourceIndex = afterGold;
                        int treatyIndex = afterGold - resourceDemandCount;
                        // framed row (inset from the panel edges)
                        SDL_FRect demandRect = {viewport.x + demandPad, rowY, rowW, demandRowH};
                        SDL_SetRenderDrawColor(renderer, 25, 32, 45, 255);
                        SDL_RenderFillRect(renderer, &demandRect);
                        SDL_SetRenderDrawColor(renderer, 120, 135, 160, 255);
                        SDL_RenderRect(renderer, &demandRect);
                        SDL_FRect innerRect = {demandRect.x + 3.f, demandRect.y + 3.f, demandRect.w - 6.f, demandRect.h - 6.f};
                        SDL_SetRenderDrawColor(renderer, 60, 75, 100, 255);
                        SDL_RenderRect(renderer, &innerRect);

                        // treaty name warped inside those rects created
                        if (bIsResourceRow) {
                            // same 2-line layout
                            const DealResourceDemand& rd = dealResourceDemands[resourceIndex];
                            float demandHalfH = demandRect.h / 2.f;
                            SDL_FRect demandTitleRect = {demandRect.x, demandRect.y, demandRect.w, demandHalfH};
                            drawTextCentered(gameDiplomacyDescText, "Trade (Goods)", demandTitleRect, white);

                            SDL_SetRenderDrawColor(renderer, 60, 75, 100, 255);
                            SDL_RenderLine(renderer, innerRect.x, demandRect.y + demandHalfH, innerRect.x + innerRect.w, demandRect.y + demandHalfH);

                            std::string demandResStr = std::string(GetResourceTypeName(rd.type)) + " x" + std::to_string(rd.amount);
                            TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                            TTF_SetTextString(gameDiplomacyDescText, demandResStr.c_str(), 0);
                            TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                            int demandResW = 0, demandResH = 0;
                            TTF_GetTextSize(gameDiplomacyDescText, &demandResW, &demandResH);

                            const float demandResIconSize = 16.f;
                            float demandResTotalW = demandResIconSize + 6.f + demandResW;
                            float demandResX = demandRect.x + (demandRect.w - demandResTotalW) / 2.f;
                            float demandResCenterY = demandRect.y + demandHalfH + demandHalfH / 2.f;

                            SDL_FRect demandResIconRect = {demandResX, demandResCenterY - demandResIconSize / 2.f, demandResIconSize, demandResIconSize};
                            if (SDL_Texture* icon = GetResourceTypeIcon(rd.type))
                                SDL_RenderTexture(renderer, icon, nullptr, &demandResIconRect);
                            TTF_DrawRendererText(gameDiplomacyDescText, demandResX + demandResIconSize + 6.f, demandResCenterY - demandResH / 2.f);
                        }
                        else {
                            // gold demand or treaty: single centered label
                            std::string demandLabel;
                            if (bIsGoldRow) demandLabel = "Payment: " + std::to_string(dealGoldDemandOffer);
                            else demandLabel = GetTreatyData(dealDemands[treatyIndex]).name;

                            TTF_SetTextWrapWidth(gameDiplomacyDescText, (int)(demandRect.w - 16.f));
                            TTF_SetTextString(gameDiplomacyDescText, demandLabel.c_str(), 0);
                            TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                            int tw = 0, th = 0;
                            TTF_GetTextSize(gameDiplomacyDescText, &tw, &th);
                            TTF_DrawRendererText(gameDiplomacyDescText,
                                demandRect.x + (demandRect.w - tw) / 2.f,
                                demandRect.y + (demandRect.h - th) / 2.f);
                            TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                        }
                        // round X button to the right of the demand Rect to cancel it
                        float btnR = removeBtnSize / 2.f;
                        float btnCX = demandRect.x + demandRect.w + removeBtnGap + btnR;
                        float btnCY = demandRect.y + demandRect.h / 2.f;
                        SDL_FRect removeRect = {btnCX - btnR, btnCY - btnR, removeBtnSize, removeBtnSize};
                        bool bHoveredRemove = SDL_PointInRectFloat(&mouseAddOfferPt, &removeRect) &&
                                  SDL_PointInRectFloat(&mouseAddOfferPt, &viewport);

                        SDL_SetRenderDrawColor(renderer, 200, 210, 230, 255);
                        RenderCircle(btnCX, btnCY, btnR);
                        SDL_SetRenderDrawColor(renderer, bHoveredRemove ? 70 : 40, bHoveredRemove ? 100 : 70, bHoveredRemove ? 170 : 130, 255);
                        RenderCircle(btnCX, btnCY, btnR - 1.5f);
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                        const float xs = 4.f;
                        SDL_RenderLine(renderer, btnCX - xs, btnCY - xs, btnCX + xs, btnCY + xs);
                        SDL_RenderLine(renderer, btnCX - xs, btnCY + xs, btnCX + xs, btnCY - xs);

                        int removeIndex = bIsGoldRow ? -1 : (bIsResourceRow ? (-2 - resourceIndex) : treatyIndex);
                        dealDemandRemoveRects.push_back({removeRect, removeIndex});                 }
                    rowY += demandRowH + demandRowGap;
                }
                SDL_SetRenderClipRect(renderer, nullptr);

                // scrollbar
                if (bNeedsScroll) {
                    SDL_FRect track = {viewport.x + viewport.w - scrollbarW - 2.f, viewport.y + 2.f, scrollbarW, viewport.h - 4.f};
                    SDL_SetRenderDrawColor(renderer, 20, 28, 42, 255);
                    SDL_RenderFillRect(renderer, &track);
                    float thumbH = std::max(20.f, track.h * (viewport.h / contentHeight));
                    float thumbY = track.y + (track.h - thumbH) * (dealDemandsScrollOffset / dealDemandsMaxScroll);
                    SDL_FRect thumb = {track.x, thumbY, scrollbarW, thumbH};
                    SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                    SDL_RenderFillRect(renderer, &thumb);
                }
            }

            //list of available treaties when pressed the show treaty button
            treatyListRects.clear();
            if (bShowTreatyList) {
                const DiplomacyState &diplomacyState = diplomacyWithFaction[(int)otherFaction];
                //Only keep available treaties
                std::vector<TreatyType> availableTreaties;
                for (int i = 0; i < (int)TreatyType::Count; i++) {
                    TreatyType treaty = (TreatyType)i;
                    bool bAlreadyInDeal = std::find(dealDemands.begin(), dealDemands.end(), treaty) != dealDemands.end();

                    // a military alliance in the deal makes a defensive pact pointless
                    bool bConflictsWithDeal = (treaty == TreatyType::DefensivePact) &&
                        std::find(dealDemands.begin(), dealDemands.end(), TreatyType::MilitaryAlliance) != dealDemands.end();

                    if (IsTreatyAvailable(treaty, diplomacyState) && !bAlreadyInDeal && !bConflictsWithDeal) {
                        availableTreaties.push_back(treaty);
                    }
                }
                const float treatyRowH = 30.f;
                const float treatyRowGap = 4.f;
                const float treatyListPad = 6.f;
                float treatyListH = (float)availableTreaties.size() * (treatyRowH + treatyRowGap) - treatyRowGap + treatyListPad * 2.f;

                //the background that scale based on the treaties amount
                SDL_FRect treatyListBg = {DiplomacyAddOfferDemandButton.x - 10.f,DiplomacyAddOfferDemandButton.y - treatyListH - 4.f,DiplomacyAddOfferDemandButton.w + 20.f,treatyListH};
                if (treatyListBg.y < 5.f) treatyListBg.y = 5.f;

                SDL_SetRenderDrawColor(renderer, 12, 18, 28, 255);
                SDL_RenderFillRect(renderer, &treatyListBg);
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                SDL_RenderRect(renderer, &treatyListBg);

                float treatyRowY = treatyListBg.y + treatyListPad;
                const char *hoveredTreatyDescription = nullptr;
                for (TreatyType treaty : availableTreaties) {
                    SDL_FRect treatyRowRect = {treatyListBg.x + treatyListPad, treatyRowY, treatyListBg.w - treatyListPad * 2.f, treatyRowH};

                    bool bHoveredTreaty = SDL_PointInRectFloat(&mouseAddOfferPt, &treatyRowRect);
                    if (bHoveredTreaty) hoveredTreatyDescription = treatyDatabase[(int)treaty].description;
                    else SDL_SetRenderDrawColor(renderer, 25, 32, 45, 255);
                    SDL_RenderFillRect(renderer, &treatyRowRect);
                    SDL_SetRenderDrawColor(renderer, 70, 85, 110, 255);
                    SDL_RenderRect(renderer, &treatyRowRect);

                    // text centered
                    drawTextCentered(gameDiplomacyDescText, GetTreatyData(treaty).name, treatyRowRect, white);

                    treatyListRects.push_back({treatyRowRect, treaty});
                    treatyRowY += treatyRowH + treatyRowGap;
                    }
                //show mouse hovered to show description of the treaties
                if (hoveredTreatyDescription) {
                    const char *descriptionTradeLabel = hoveredTreatyDescription;
                    TTF_SetTextWrapWidth(gameDiplomacyDescText, 300);
                    TTF_SetTextString(gameDiplomacyDescText, descriptionTradeLabel,0);
                    int nameW = 0, nameH = 0;
                    TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                    float padX = 8.f, padY = 5.f;
                    float textW = nameW + padX * 2.f;
                    float textH = nameH + padY * 2.f;
                    float textX = lenghtXAddOffer + 15.f; //offset on the cursor
                    float textY = lenghtYAddOffer - textH / 2.f;//centered on cursor

                    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                    SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                    SDL_FRect tooltipTradeDescriptionBackground = {textX, textY, textW, textH};
                    SDL_RenderFillRect(renderer, &tooltipTradeDescriptionBackground);
                    SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                    SDL_RenderRect(renderer, &tooltipTradeDescriptionBackground);

                    drawTextCentered(gameDiplomacyDescText, descriptionTradeLabel, tooltipTradeDescriptionBackground, white, padX);
                }


            }
             // Icons of the current treaties with this faction + X button to end each one
            {
                endTreatyButtonRects.clear();
                const DiplomacyState& currentDiplomacy = diplomacyWithFaction[(int)otherFaction];
                struct TreatyIconEntry { SDL_Texture* icon; int turnsRemaining; EndableTreaty endType; };
                std::vector<TreatyIconEntry> treatyIcons;
                if (currentDiplomacy.bAtWar) treatyIcons.push_back({warDiplomacyIconTexture, 0, EndableTreaty::None}); // war ends with a peace deal
                if (currentDiplomacy.bTrade) treatyIcons.push_back({tradeDiplomacyIconTexture, currentDiplomacy.tradeTurnsRemaining, EndableTreaty::Trade});
                if (currentDiplomacy.bVassal) treatyIcons.push_back({vassalDiplomacyIconTexture, 0, EndableTreaty::Vassal});
                if (currentDiplomacy.bDefensivePact) treatyIcons.push_back({defensiveAllianceDiplomacyIconTexture, 0, EndableTreaty::DefensivePact});
                if (currentDiplomacy.bMilitaryAlliance) treatyIcons.push_back({militaryAllianceDiplomacyIconTexture, 0, EndableTreaty::MilitaryAlliance});
                if (currentDiplomacy.bFriendship) treatyIcons.push_back({friendshipDiplomacyIconTexture, 0, EndableTreaty::Friendship});
                if (currentDiplomacy.bMilitaryAccess) treatyIcons.push_back({militaryAccessDiplomacyIconTexture, 0, EndableTreaty::MilitaryAccess});

                const float treatyIconSize = 32.f;
                const float treatyIconGap  = 4.f;
                const float treatyTurnIconSize = 14.f;
                const float endBtnSize = 20.f;
                float treatyIconX = treatiesContent.x + 10.f;

                for (int i = 0; i < (int)treatyIcons.size(); i++) {
                    SDL_FRect treatyIconRect = {
                        treatyIconX,
                        treatiesContent.y + i * (treatyIconSize + treatyIconGap),
                        treatyIconSize, treatyIconSize
                    };
                    if (treatyIcons[i].icon) SDL_RenderTexture(renderer, treatyIcons[i].icon, nullptr, &treatyIconRect);

                    if (treatyIcons[i].turnsRemaining > 0) {
                        SDL_FRect treatyTurnIconRect = {
                            treatyIconRect.x + treatyIconSize + 6.f,
                            treatyIconRect.y + (treatyIconSize - treatyTurnIconSize) / 2.f,
                            treatyTurnIconSize, treatyTurnIconSize
                        };
                        SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &treatyTurnIconRect);

                        std::string treatyTurnsStr = std::to_string(treatyIcons[i].turnsRemaining);
                        TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                        TTF_SetTextString(gameDiplomacyDescText, treatyTurnsStr.c_str(), 0);
                        TTF_SetTextColor(gameDiplomacyDescText, 255, 255, 255, 255);
                        int ttw = 0, tth = 0;
                        TTF_GetTextSize(gameDiplomacyDescText, &ttw, &tth);
                        TTF_DrawRendererText(gameDiplomacyDescText, treatyTurnIconRect.x + treatyTurnIconSize + 3.f, treatyIconRect.y + (treatyIconSize - tth) / 2.f);
                    }

                    //Round X button on the right of the icon
                    if (treatyIcons[i].endType != EndableTreaty::None) {
                        SDL_FRect endBtnRect = {
                            treatiesContent.x + treatiesContent.w - endBtnSize - 4.f,
                            treatyIconRect.y + (treatyIconSize - endBtnSize) / 2.f,
                            endBtnSize, endBtnSize
                        };
                        bool bHoveredEnd = SDL_PointInRectFloat(&mouseAddOfferPt, &endBtnRect);
                        float endR = endBtnSize / 2.f;
                        float endCX = endBtnRect.x + endR;
                        float endCY = endBtnRect.y + endR;

                        SDL_SetRenderDrawColor(renderer, 200, 210, 230, 255);
                        RenderCircle(endCX, endCY, endR);
                        SDL_SetRenderDrawColor(renderer, bHoveredEnd ? 70 : 40, bHoveredEnd ? 100 : 70, bHoveredEnd ? 170 : 130, 255);
                        RenderCircle(endCX, endCY, endR - 1.5f);
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                        const float endXs = 4.f;
                        SDL_RenderLine(renderer, endCX - endXs, endCY - endXs, endCX + endXs, endCY + endXs);
                        SDL_RenderLine(renderer, endCX - endXs, endCY + endXs, endCX + endXs, endCY - endXs);

                        endTreatyButtonRects.push_back({endBtnRect, treatyIcons[i].endType});
                    }
                }
            }

            //Current proposal
            {
                DealEvaluation dealEval = EvaluateCurrentDeal(otherFaction);
                if (dealEval.rating != ProposalRating::Empty) {
                    const char* proposalPrefix = "Current proposal:";
                    const char* proposalLabel = GetProposalLabel(dealEval.rating);
                    const float proposalGap = 6.f;

                    int prefixW = 0, prefixH = 0, labelW = 0, labelH = 0;
                    TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                    TTF_SetTextString(gameDiplomacyDescText, proposalPrefix, 0);
                    TTF_GetTextSize(gameDiplomacyDescText, &prefixW, &prefixH);
                    TTF_SetTextString(gameDiplomacyDescText, proposalLabel, 0);
                    TTF_GetTextSize(gameDiplomacyDescText, &labelW, &labelH);

                    float proposalAreaX = DiplomacyQuitDealButton.circleX + DiplomacyQuitDealButton.radius + 20.f;
                    float proposalAreaW = (factionSelectionBackgroundRect.x + factionSelectionBackgroundRect.w - 24.f) - proposalAreaX;
                    float proposalTotalW = prefixW + proposalGap + labelW;
                    float proposalX = proposalAreaX + (proposalAreaW - proposalTotalW) / 2.f;
                    float proposalY = DiplomacyQuitDealButton.circleY - prefixH / 2.f;

                    drawText(gameDiplomacyDescText, proposalPrefix, proposalX, proposalY, white);
                    drawText(gameDiplomacyDescText, proposalLabel, proposalX + prefixW + proposalGap, proposalY, GetProposalColor(dealEval.rating));
                }
            }


            //Counter offer Deal button
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            float mouseXCounterDeal,mouseYCounterDeal;
            SDL_GetMouseState(&mouseXCounterDeal, &mouseYCounterDeal);
            float lenghtXCounterDeal, lenghtYCounterDeal;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXCounterDeal, mouseYCounterDeal, &lenghtXCounterDeal, &lenghtYCounterDeal);
            bool bHoveredCounterDealButton = ClickInsideCircle(lenghtXCounterDeal, lenghtYCounterDeal, DiplomacyCounterDealButton);
            Uint8 counterDealAlpha = bHoveredCounterDealButton ? 255: 200;
            SDL_SetTextureAlphaMod(gameCounterDealTexture, counterDealAlpha);
            RenderBoutonCercle(DiplomacyCounterDealButton, nullptr, gameCounterDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameCounterDealTexture, 255);

            //Make Deal button
            SDL_SetRenderDrawColor(renderer, 0, 0, 0,0);
            float mouseXDeal, mouseYDeal;
            SDL_GetMouseState(&mouseXDeal, &mouseYDeal);
            float lenghtXDeal, lenghtYDeal;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXDeal, mouseYDeal, &lenghtXDeal, &lenghtYDeal);
            bool bHoveredDealButton = ClickInsideCircle(lenghtXDeal, lenghtYDeal, DiplomacyMakeDealButton);
            Uint8 dealAlpha = bHoveredDealButton ? 255:200;
            SDL_SetTextureAlphaMod(gameMakeDealTexture, dealAlpha);//same texture just to text positions
            RenderBoutonCercle(DiplomacyMakeDealButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);

            //Return To Faction Selection button
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            float mouseXQuitDeal, mouseYQuitDeal;
            SDL_GetMouseState(&mouseXQuitDeal, &mouseYQuitDeal);
            float lenghtXQuitDeal, lenghtYQuitDeal;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXQuitDeal, mouseYQuitDeal, &lenghtXQuitDeal, &lenghtYQuitDeal);
            bool bHoveredQuitDealButton = ClickInsideCircle(lenghtXQuitDeal, lenghtYQuitDeal, DiplomacyQuitDealButton);
            Uint8 quitDealAlpha = bHoveredQuitDealButton ? 255:200;
            SDL_SetTextureAlphaMod(gameQuitDealTexture, quitDealAlpha);
            RenderBoutonCercle(DiplomacyQuitDealButton, nullptr, gameQuitDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);

            //Counter offer houvered mouse text (Counter-offer)
            if (bHoveredCounterDealButton) {
                const char *counterOfferFactionLabel = "Counter-offer";
                TTF_SetTextString(gameDiplomacyDescText, counterOfferFactionLabel, 0);
                int nameW = 0,nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXCounterDeal + 15.f;//offset on the cursor
                float textY = lenghtYCounterDeal - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8,240);
                SDL_FRect tooltipCounterOfferBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipCounterOfferBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipCounterOfferBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
            //hovered mouse text "Propose offer"
            if (bHoveredDealButton) {
                const char *makeDealOfferLabel = "Propose offer";
                TTF_SetTextString(gameDiplomacyDescText, makeDealOfferLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXDeal + 15.f; //offset on the cursor
                float textY = lenghtYDeal - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8,240);
                SDL_FRect tooltipMakeOfferBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipMakeOfferBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipMakeOfferBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240,240,240,255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }

            //hovered mouseText "Cancel"
            if (bHoveredQuitDealButton) {
                const char* quitDealOfferLabel = "Cancel";
                TTF_SetTextString(gameDiplomacyDescText, quitDealOfferLabel, 0);
                int nameW=0, nameH=0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXQuitDeal + 15.f;//offset on the cursor
                float textY = lenghtYQuitDeal - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipQuitDealBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipQuitDealBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipQuitDealBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240,240,240,255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
        }

//Deal rejected panel
        if (bIsTradingWithSpecificFaction && bShowDealRejectedPanel) {
            const SDL_FRect &rejectedBackground = factionSelectionBackgroundRect;

            //Title
            SDL_FRect rejectedTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &rejectedTitleRect);
            SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
            SDL_RenderRect(renderer, &rejectedTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "Diplomacy", rejectedTitleRect, white);

            //Gold of the player
            SDL_FRect rejectedGoldIconRect = {rejectedBackground.x + 24.f, rejectedBackground.y + 23.f, 18.f, 18.f};
            SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &rejectedGoldIconRect);
            drawText(gameDiplomacySousTitleText, std::to_string(player.currentGold).c_str(), rejectedGoldIconRect.x + 24.f, rejectedBackground.y + 21.f, white);

            //Strength bar
            float rejectedPlayerStrength = (float)strengthByFaction[player.faction];
            float rejectedOtherStrength = (float)strengthByFaction[otherFaction];
            float rejectedTotalStrength = rejectedPlayerStrength + rejectedOtherStrength;
            float rejectedPlayerShare = (rejectedTotalStrength > 0.f) ? (rejectedPlayerStrength / rejectedTotalStrength) : 0.5f;
            SDL_FRect rejectedBarRect = {rejectedBackground.x + 565.f, rejectedBackground.y + 32.f, 80.f, 8.f};
            SDL_SetRenderDrawColor(renderer, 120, 20, 20, 255);
            SDL_RenderFillRect(renderer, &rejectedBarRect);
            SDL_FRect rejectedBarFill = {rejectedBarRect.x, rejectedBarRect.y, rejectedBarRect.w * rejectedPlayerShare, rejectedBarRect.h};
            SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);
            SDL_RenderFillRect(renderer, &rejectedBarFill);
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderRect(renderer, &rejectedBarRect);

            //Framed message
            SDL_FRect rejectedMessageRect = {rejectedBackground.x + 24.f, rejectedBackground.y + 60.f, rejectedBackground.w - 48.f, 170.f};
            SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            SDL_RenderRect(renderer, &rejectedMessageRect);

            //"They have" + "rejected" (red) + "your offer" on one line, centered
            const char *rejectedPartA = "They have";
            const char *rejectedPartB = bShowDealAcceptedPanel ? "accepted" : "rejected";
            const char *rejectedPartC = "your offer";
            const float rejectedWordGap = 7.f;
            int rejectedWA = 0, rejectedHA = 0, rejectedWB = 0, rejectedHB = 0, rejectedWC = 0, rejectedHC = 0;
            TTF_SetTextWrapWidth(gameDiplomacySousTitleText, 0);
            TTF_SetTextString(gameDiplomacySousTitleText, rejectedPartA, 0);
            TTF_GetTextSize(gameDiplomacySousTitleText, &rejectedWA, &rejectedHA);
            TTF_SetTextString(gameDiplomacySousTitleText, rejectedPartB, 0);
            TTF_GetTextSize(gameDiplomacySousTitleText, &rejectedWB, &rejectedHB);
            TTF_SetTextString(gameDiplomacySousTitleText, rejectedPartC, 0);
            TTF_GetTextSize(gameDiplomacySousTitleText, &rejectedWC, &rejectedHC);

            float rejectedTotalW = rejectedWA + rejectedWordGap + rejectedWB + rejectedWordGap + rejectedWC;
            float rejectedTextX = rejectedMessageRect.x + (rejectedMessageRect.w - rejectedTotalW) / 2.f;
            float rejectedTextY = rejectedMessageRect.y + (rejectedMessageRect.h - rejectedHA) / 2.f;
            drawText(gameDiplomacySousTitleText, rejectedPartA, rejectedTextX, rejectedTextY, white);
            SDL_Color rejectedPartBColor = bShowDealAcceptedPanel ? SDL_Color{60, 170, 60, 255} : SDL_Color{220, 40, 40, 255};
            drawText(gameDiplomacySousTitleText, rejectedPartB, rejectedTextX + rejectedWA + rejectedWordGap, rejectedTextY, rejectedPartBColor);
            drawText(gameDiplomacySousTitleText, rejectedPartC, rejectedTextX + rejectedWA + rejectedWordGap + rejectedWB + rejectedWordGap, rejectedTextY, white);

            //OK button
            float mouseXRejected, mouseYRejected;
            SDL_GetMouseState(&mouseXRejected, &mouseYRejected);
            float lenghtXRejected, lenghtYRejected;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXRejected, mouseYRejected, &lenghtXRejected, &lenghtYRejected);

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            bool bHoveredRejectedOk = ClickInsideCircle(lenghtXRejected, lenghtYRejected, DealRejectedOkButton);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, bHoveredRejectedOk ? 255 : 200);
            RenderBoutonCercle(DealRejectedOkButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);

            if (bHoveredRejectedOk) {
                const char *rejectedOkLabel = "OK";
                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                TTF_SetTextString(gameDiplomacyDescText, rejectedOkLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXRejected + 15.f; //offset on the cursor
                float textY = lenghtYRejected - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipRejectedOkBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipRejectedOkBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipRejectedOkBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
        }


        //Declare War panel
        if (bIsTradingWithSpecificFaction && bShowDeclareWarPanel) {
            const SDL_FRect& factionSelectbackground = factionSelectionBackgroundRect;

            //Title
            SDL_FRect warTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &warTitleRect);
            SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
            SDL_RenderRect(renderer, &warTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "Declare War", warTitleRect, white);

            //"sous title position
            std::string electedStr = std::string("You have elected to declare war on:  ") + getName(otherFaction);
            SDL_FRect electedRect = {factionSelectbackground.x, factionSelectbackground.y + 14.f, factionSelectbackground.w, 30.f};
            drawTextCentered(gameDiplomacySousTitleText, electedStr.c_str(), electedRect, white);

            //Strength bar (same as the deal screen)
            float warPlayerStrength = (float)strengthByFaction[player.faction];
            float warOtherStrength = (float)strengthByFaction[otherFaction];
            float warTotalStrength = warPlayerStrength + warOtherStrength;
            float warPlayerShare = (warTotalStrength > 0.f) ? (warPlayerStrength / warTotalStrength) : 0.5f;
            SDL_FRect warBarRect = {factionSelectbackground.x + factionSelectbackground.w - 120.f, factionSelectbackground.y + 25.f, 80.f, 8.f};
            SDL_SetRenderDrawColor(renderer, 120, 20, 20, 255);
            SDL_RenderFillRect(renderer, &warBarRect);
            SDL_FRect warBarFill = {warBarRect.x, warBarRect.y, warBarRect.w * warPlayerShare, warBarRect.h};
            SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);
            SDL_RenderFillRect(renderer, &warBarFill);
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderRect(renderer, &warBarRect);

            //Two columns to show the allies and ennemy allies
            const float warPad = 24.f;
            const float warGap = 21.f;
            const float colW   = (factionSelectbackground.w - warPad * 2.f - warGap) / 2.f;
            const float colTop = factionSelectbackground.y + 55.f;
            const float colH   = 190.f;
            SDL_FRect yourAlliesRect  = {factionSelectbackground.x + warPad, colTop, colW, colH};
            SDL_FRect theirAlliesRect = {yourAlliesRect.x + colW + warGap, colTop, colW, colH};
            SDL_FRect yourAlliesContent  = drawSection(yourAlliesRect, "Your Allies");
            SDL_FRect theirAlliesContent = drawSection(theirAlliesRect, "Their Allies");

            //Allies listsbanner + name + type of alliance
            std::vector<std::pair<FactionZone, const char*>> yourAllies;
            std::vector<std::pair<FactionZone, const char*>> theirAllies; // no AI-vs-AI relations stored yet, vector always empy
            for (FactionZone f : allFactions) {
                if (f == player.faction || f == otherFaction) continue;
                auto it = diplomacyWithFaction.find((int)f);
                if (it == diplomacyWithFaction.end()) continue;
                if (it->second.bVassal) yourAllies.push_back({f, "Vassal (joins the war)"});
                else if (it->second.bMilitaryAlliance) yourAllies.push_back({f, "Military alliance"});
                //else if (it->second.bDefensivePact) yourAllies.push_back({f, "Defensive pact"});
            }

            auto drawAllyRows = [&](const SDL_FRect& content, const std::vector<std::pair<FactionZone, const char*>>& allies) {
                if (allies.empty()) {
                drawTextCentered(gameDiplomacyDescText, "No allies", content, grey);
                return;
                }
                float rowY = content.y + 4.f;
                for (const auto& [allyFaction, relationLabel] : allies) {
                    SDL_FRect allyBanner = {content.x + 8.f, rowY, 44.f, 44.f};
                    if (SDL_Texture* allyTex = getBanner(allyFaction)) SDL_RenderTexture(renderer, allyTex, nullptr, &allyBanner);
                    drawText(gameDiplomacySousTitleText, getName(allyFaction), content.x + 62.f, rowY, white);
                    drawText(gameDiplomacyDescText, relationLabel, content.x + 62.f, rowY + 24.f, SDL_Color{230, 200, 120, 255});
                    rowY += 52.f;
                }
            };

            //Render ally ennemy row
            drawAllyRows(yourAlliesContent, yourAllies);
            drawAllyRows(theirAlliesContent, theirAllies);

            //Warning text
            SDL_FRect warningRect = {factionSelectbackground.x, colTop + colH + 2.f, factionSelectbackground.w, 24.f};
            drawTextCentered(gameDiplomacyDescText, "Declaring war will end every agreement with this faction.", warningRect, SDL_Color{220, 90, 90, 255});

            //Confirm / Cancel buttons
            float mouseXWar, mouseYWar;
            SDL_GetMouseState(&mouseXWar, &mouseYWar);
            float lenghtXWar, lenghtYWar;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXWar, mouseYWar, &lenghtXWar, &lenghtYWar);

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            bool bHoveredWarConfirm = ClickInsideCircle(lenghtXWar, lenghtYWar, DeclareWarConfirmButton);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, bHoveredWarConfirm ? 255 : 200);
            RenderBoutonCercle(DeclareWarConfirmButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);

            bool bHoveredWarCancel = ClickInsideCircle(lenghtXWar, lenghtYWar, DeclareWarCancelButton);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, bHoveredWarCancel ? 255 : 200);
            RenderBoutonCercle(DeclareWarCancelButton, nullptr, gameQuitDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);

            //hovered on each to accept / cancel text
            if (bHoveredWarConfirm) {
                const char *acceptDiplomacyWarLabel = "Accept";
                TTF_SetTextString(gameDiplomacyDescText, acceptDiplomacyWarLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXWar + 15.f; //offset on the cursor
                float textY = lenghtYWar - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8,240);
                SDL_FRect tooltipAcceptWarBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipAcceptWarBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipAcceptWarBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
            if (bHoveredWarCancel) {
                const char *cancelDiplomacyWarLabel = "Cancel";
                TTF_SetTextString(gameDiplomacyDescText, cancelDiplomacyWarLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXWar + 15.f; //offset on the cursor
                float textY = lenghtYWar - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8,240);
                SDL_FRect tooltipCancelWarBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipCancelWarBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipCancelWarBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
        }
        if (bIsTradingWithSpecificFaction && bShowEndTreatyPanel) {
            const SDL_FRect& endBackground = factionSelectionBackgroundRect;

            //Title
            SDL_FRect endTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &endTitleRect);
            SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
            SDL_RenderRect(renderer, &endTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "End Treaty", endTitleRect, white);

            std::string treatyName = GetEndableTreatyName(treatyToEnd);
            std::string treatyNameLower = treatyName;
            if (!treatyNameLower.empty()) treatyNameLower[0] = (char)std::tolower((unsigned char)treatyNameLower[0]);

            //Heading "End defensive pact" + line under it
            std::string endHeading = "End " + treatyNameLower;
            SDL_FRect endHeadingRect = {endBackground.x, endBackground.y + 25.f, endBackground.w, 30.f};
            drawTextCentered(gameDiplomacySousTitleText, endHeading.c_str(), endHeadingRect, white);
            SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
            SDL_RenderLine(renderer, endBackground.x + 120.f, endHeadingRect.y + endHeadingRect.h + 4.f,
                                     endBackground.x + endBackground.w - 120.f, endHeadingRect.y + endHeadingRect.h + 4.f);

            //Question
            std::string endQuestion = "Do you want to end your " + treatyNameLower + " with " + getName(otherFaction) + "?";
            SDL_FRect endQuestionRect = {endBackground.x + 24.f, endBackground.y + 80.f, endBackground.w - 48.f, 60.f};
            drawTextCentered(gameDiplomacyDescText, endQuestion.c_str(), endQuestionRect, white, 20.f);

            //Warning
            SDL_FRect endWarningRect = {endBackground.x + 24.f, endBackground.y + 170.f, endBackground.w - 48.f, 60.f};
            drawTextCentered(gameDiplomacyDescText, "Ending a treaty will hurt your relations with this faction and your reputation.",
                             endWarningRect, SDL_Color{220, 90, 90, 255}, 20.f);

            //Confirm / Cancel buttons
            float mouseXEnd, mouseYEnd;
            SDL_GetMouseState(&mouseXEnd, &mouseYEnd);
            float lenghtXEnd, lenghtYEnd;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXEnd, mouseYEnd, &lenghtXEnd, &lenghtYEnd);

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            bool bHoveredEndConfirm = ClickInsideCircle(lenghtXEnd, lenghtYEnd, EndTreatyConfirmButton);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, bHoveredEndConfirm ? 255 : 200);
            RenderBoutonCercle(EndTreatyConfirmButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);

            bool bHoveredEndCancel = ClickInsideCircle(lenghtXEnd, lenghtYEnd, EndTreatyCancelButton);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, bHoveredEndCancel ? 255 : 200);
            RenderBoutonCercle(EndTreatyCancelButton, nullptr, gameQuitDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);

            //Same tooltip style as the other buttons
            auto drawEndTreatyTooltip = [&](const char* label) {
                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                TTF_SetTextString(gameDiplomacyDescText, label, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);
                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXEnd + 15.f;
                float textY = lenghtYEnd - textH / 2.f;

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipBg = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipBg);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipBg);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            };
            if (bHoveredEndConfirm) drawEndTreatyTooltip("Accept");
            if (bHoveredEndCancel) drawEndTreatyTooltip("Cancel");
        }

        if (bIsTradingWithSpecificFaction && bShowPaymentPanel) {
            const SDL_FRect &factionPaymentSelectBackground = factionSelectionBackgroundRect;//same rect

            //title
            SDL_FRect paymentTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &paymentTitleRect);
            SDL_SetRenderDrawColor(renderer, 190,190,190,255);
            SDL_RenderRect(renderer, &paymentTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "Payments", paymentTitleRect, white);

            //Show player current gold on left side
            //Money of player currently
            SDL_FRect dealGoldIconRect = {
                factionPaymentSelectBackground.x + 24.f,
                factionPaymentSelectBackground.y + 23.f,
                18.f, 18.f
            };
            SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &dealGoldIconRect);
            drawText(gameDiplomacySousTitleText, std::to_string(player.currentGold).c_str(), dealGoldIconRect.x + 24.f, factionPaymentSelectBackground.y + 21.f, white);

            //sous title offer gift vs demand payment different text
            SDL_FRect PaymentDescRect = {factionPaymentSelectBackground.x + 24.f, factionPaymentSelectBackground.y + 50.f, factionPaymentSelectBackground.w - 48.f, 70.f};
            SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            SDL_RenderRect(renderer, &PaymentDescRect);
            if (bOfferGift) {
                std::string paymentDescStr = std::string("Gifts can be given to increase standing with the target faction, provided no deal demands are made(Otherwise they will be treated as payments).");
                drawTextCentered(gameDiplomacyDescText, paymentDescStr.c_str(), PaymentDescRect, white, 20.f);
            }
            else if (bDemandPayment) {
                std::string paymentDescStr = std::string("Payments can be used as deal components, either to extract money from another faction or to make your own offer more desirable.");
                drawTextCentered(gameDiplomacyDescText, paymentDescStr.c_str(), PaymentDescRect, white, 20.f);
            }

            //Rect Offer gift / Demand Payment
            SDL_FRect paymentModeRect = {factionPaymentSelectBackground.x + 24.f, PaymentDescRect.y + PaymentDescRect.h + 15.f, 240.f, 120.f};
            SDL_SetRenderDrawColor(renderer, 12, 18, 28, 255);
            SDL_RenderFillRect(renderer, &paymentModeRect);
            SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
            SDL_RenderRect(renderer, &paymentModeRect);

            PaymentOfferGiftDot.circleX = paymentModeRect.x + 35.f;
            PaymentOfferGiftDot.circleY = paymentModeRect.y + 40.f;
            PaymentDemandDot.circleX = paymentModeRect.x + 35.f;
            PaymentDemandDot.circleY = paymentModeRect.y + 80.f;

            auto drawDot = [&](const Circle &dot, bool selected, const char *label) {
                SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);//outline
                RenderCircle(dot.circleX, dot.circleY, 9.f);
                SDL_SetRenderDrawColor(renderer, 15, 20, 30, 255);//inside
                RenderCircle(dot.circleX, dot.circleY, 7.f);
                if (selected) {
                    SDL_SetRenderDrawColor(renderer, 70, 110, 190, 255); //active dot
                    RenderCircle(dot.circleX, dot.circleY, 4.f);
                }
                drawText(gameDiplomacySousTitleText, label, dot.circleX + 28.f, dot.circleY - 11.f, white);
            };
            drawDot(PaymentOfferGiftDot, bOfferGift, "Offer gift");
            drawDot(PaymentDemandDot, bDemandPayment, "Demand Payment");

             //a gift that became unaffordable can't stay selected
            if (bIsSmallGift  && player.currentGold < giftCosts[0]) bIsSmallGift  = false;
            if (bIsMediumGift && player.currentGold < giftCosts[1]) bIsMediumGift = false;
            if (bIsLargeGift  && player.currentGold < giftCosts[2]) bIsLargeGift  = false;

            giftOptionRects.clear();
            if (bOfferGift) {
                float giftMouseX, giftMouseY;
                SDL_GetMouseState(&giftMouseX, &giftMouseY);
                float giftLogicX, giftLogicY;
                SDL_RenderCoordinatesFromWindow(renderer, giftMouseX, giftMouseY, &giftLogicX, &giftLogicY);
                SDL_FPoint giftMousePt = {giftLogicX, giftLogicY};
                //Frame that holds the 3 gifts + the text on the right
                float giftFrameX = paymentModeRect.x + paymentModeRect.w + 20.f;
                float giftFrameRight = factionPaymentSelectBackground.x + factionPaymentSelectBackground.w - 24.f;
                SDL_FRect giftFrameRect = {giftFrameX, paymentModeRect.y, giftFrameRight - giftFrameX, paymentModeRect.h};
                SDL_SetRenderDrawColor(renderer, 12, 18, 28, 255);
                SDL_RenderFillRect(renderer, &giftFrameRect);
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                SDL_RenderRect(renderer, &giftFrameRect);

                //Layout text area next to the 3 textures gifts
                const float giftPad = 12.f;
                const float giftGap = 12.f;
                const float giftTextAreaW = 110.f;
                float giftAvailableW = giftFrameRect.w - giftPad - giftTextAreaW - 10.f;
                float giftSize = std::min(giftFrameRect.h - 20.f, (giftAvailableW - giftGap * 2.f) / 3.f);
                float giftY = giftFrameRect.y + (giftFrameRect.h - giftSize) / 2.f;

                SDL_Texture* giftTextures[3] = {
                    smallGiftDiplomacyIconTexture,
                    mediumGiftDiplomacyIconTexture,
                    largeGiftDiplomacyIconTexture
                };
                const char* giftNames[3] = {"Small gift", "Medium gift", "Large gift"};
                bool giftSelected[3] = {bIsSmallGift, bIsMediumGift, bIsLargeGift};

                for (int i = 0; i < 3; i++) {
                    SDL_FRect giftOptionsRect = {giftFrameRect.x + giftPad + i * (giftSize + giftGap), giftY, giftSize, giftSize};
                    bool bCanAffordGift = player.currentGold >= giftCosts[i];
                    bool bHoveredGift = SDL_PointInRectFloat(&giftMousePt, &giftOptionsRect);

                    if (!bCanAffordGift)
                        SDL_SetTextureColorMod(giftTextures[i], 80, 80, 80);
                    else if (bHoveredGift || giftSelected[i])
                        SDL_SetTextureColorMod(giftTextures[i], 255, 255, 255);
                    else
                        SDL_SetTextureColorMod(giftTextures[i], 170, 170, 170);

                    SDL_RenderTexture(renderer, giftTextures[i], nullptr, &giftOptionsRect);
                    SDL_SetTextureColorMod(giftTextures[i], 255, 255, 255);

                    //Check mark on the selected gift (bottom right of the icon)
                    if (giftSelected[i]) {
                        float checkSize = giftSize * 0.5f;
                        SDL_FRect checkRect = {
                            giftOptionsRect.x + giftOptionsRect.w - checkSize * 0.85f,
                            giftOptionsRect.y + giftOptionsRect.h - checkSize * 0.85f,
                            checkSize, checkSize
                        };
                        if (gameGiftSelectedCheckTexture) {
                            SDL_RenderTexture(renderer, gameGiftSelectedCheckTexture, nullptr, &checkRect);
                        } else {
                            //thick green check drawn with lines
                            SDL_FPoint p1 = {checkRect.x + checkRect.w * 0.10f, checkRect.y + checkRect.h * 0.55f};
                            SDL_FPoint p2 = {checkRect.x + checkRect.w * 0.38f, checkRect.y + checkRect.h * 0.85f};
                            SDL_FPoint p3 = {checkRect.x + checkRect.w * 0.92f, checkRect.y + checkRect.h * 0.15f};
                            for (int pass = 0; pass < 2; pass++) {
                                if (pass == 0) SDL_SetRenderDrawColor(renderer, 10, 40, 10, 255);
                                else SDL_SetRenderDrawColor(renderer, 60, 210, 70, 255);
                                int thickness = (pass == 0) ? 3 : 1;
                                for (int o = -thickness; o <= thickness; o++) {
                                    SDL_RenderLine(renderer, p1.x, p1.y + o, p2.x, p2.y + o);
                                    SDL_RenderLine(renderer, p2.x, p2.y + o, p3.x, p3.y + o);
                                }
                            }
                        }
                    }

                    giftOptionRects.push_back(giftOptionsRect); //always 3 -> index = gift index
                }

                //Text on the right, hovered gift, else selected gift, else the small one
                int displayGift = GetSelectedGiftIndex();
                if (displayGift < 0) displayGift = 0; // Small pdefault
                bool bDisplayAffordable = player.currentGold >= giftCosts[displayGift];

                SDL_FRect giftTextArea = {
                    giftFrameRect.x + giftFrameRect.w - giftTextAreaW - 8.f,
                    giftFrameRect.y, giftTextAreaW, giftFrameRect.h
                };

                //name white if affordable, grey if not
                SDL_Color giftNameColor = bDisplayAffordable ? SDL_Color{255, 255, 255, 255} : SDL_Color{130, 130, 130, 255};
                SDL_FRect giftNameRect = {giftTextArea.x, giftTextArea.y, giftTextArea.w, giftTextArea.h / 2.f};
                drawTextCentered(gameDiplomacySousTitleText, giftNames[displayGift], giftNameRect, giftNameColor);

                //coin + price
                std::string giftPriceStr = std::to_string(giftCosts[displayGift]);
                TTF_SetTextWrapWidth(gameDiplomacyDescText, 0);
                TTF_SetTextString(gameDiplomacyDescText, giftPriceStr.c_str(), 0);
                int giftPriceW = 0, giftPriceH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &giftPriceW, &giftPriceH);
                const float giftCoinSize = 16.f;
                float giftPriceTotalW = giftCoinSize + 6.f + giftPriceW;
                float giftPriceX = giftTextArea.x + (giftTextArea.w - giftPriceTotalW) / 2.f;
                float giftPriceCenterY = giftTextArea.y + giftTextArea.h / 2.f + 14.f;

                SDL_FRect giftCoinRect = {giftPriceX, giftPriceCenterY - giftCoinSize / 2.f, giftCoinSize, giftCoinSize};
                if (!bDisplayAffordable) SDL_SetTextureColorMod(gameCoinMoneyTexture, 110, 110, 110);
                SDL_RenderTexture(renderer, gameCoinMoneyTexture, nullptr, &giftCoinRect);
                SDL_SetTextureColorMod(gameCoinMoneyTexture, 255, 255, 255);

                if (bDisplayAffordable) TTF_SetTextColor(gameDiplomacyDescText, 235, 200, 70, 255);
                else TTF_SetTextColor(gameDiplomacyDescText, 130, 130, 130, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, giftPriceX + giftCoinSize + 6.f, giftPriceCenterY - giftPriceH / 2.f);
            }
            //demand money amount += 50 per amount added (max is other faction money income total ). Can also direcly type the amount. if higher go to maximum possible
            arrowMinusRect = {0.f, 0.f, 0.f, 0.f};//reset
            arrowPlusRect  = {0.f, 0.f, 0.f, 0.f};
            if (bDemandPayment) {
                //mouse for buttons
                float demandMouseX, demandMouseY;
                SDL_GetMouseState(&demandMouseX,&demandMouseY);
                float demandLogicX, demandLogicY;
                SDL_RenderCoordinatesFromWindow(renderer,demandMouseX, demandMouseY, &demandLogicX, &demandLogicY);

                float demandFrameX = paymentModeRect.x + paymentModeRect.w + 20.f;
                float demandFrameRight =  factionPaymentSelectBackground.x + factionPaymentSelectBackground.w - 24.f;
                //rect next to payment mode (Same size)
                SDL_FRect demandMoneyRect = {demandFrameX, paymentModeRect.y, demandFrameRight - demandFrameX, paymentModeRect.h};
                SDL_SetRenderDrawColor(renderer, 12, 18, 28, 255);
                SDL_RenderFillRect(renderer, &demandMoneyRect);
                SDL_SetRenderDrawColor(renderer, 90, 110, 140, 255);
                SDL_RenderRect(renderer, &demandMoneyRect);
                //amount
                float firstRowX = 160.f;
                float firstRowY = 10.f;
                TTF_SetTextString(gameDiplomacySousTitleText, "Amount: ", 0);
                int amountTextSizeX = 0, amountTextSizeY = 0;
                TTF_GetTextSize(gameDiplomacySousTitleText, &amountTextSizeX, &amountTextSizeY);
                TTF_DrawRendererText(gameDiplomacySousTitleText, demandMoneyRect.x + firstRowX, demandMoneyRect.y +firstRowY);
                //render -button +button and text inside rect.
                //left button
                float leftArrowX = amountTextSizeX + demandMoneyRect.x + firstRowX;
                float leftArrowY = demandMoneyRect.y + firstRowY;
                arrowMinusRect = {leftArrowX, leftArrowY, 25, 25};
                SDL_RenderTexture(renderer, gameDemandMinusArrowTexture, nullptr, &arrowMinusRect);
                //inside rect [  100  ]
                float demandMoneyIndicatorW = 75.f;
                float demandMoneyIndicatorH = 20.f;
                SDL_FRect demandMoneyIndicatorRect = {arrowMinusRect.w + leftArrowX, leftArrowY + 2.f, demandMoneyIndicatorW, demandMoneyIndicatorH};
                SDL_SetRenderDrawColor(renderer, 50,50,50,255);
                SDL_RenderFillRect(renderer, &demandMoneyIndicatorRect);
                SDL_SetRenderDrawColor(renderer, 40,60,160,255);
                SDL_RenderRect(renderer, &demandMoneyIndicatorRect);
                //Text centered inside rect
                std::string demandPriceAmountStr = std::to_string(demandIncomeAmount);
                drawTextCentered(gameDiplomacyDescText, demandPriceAmountStr.c_str(), demandMoneyIndicatorRect, white);
                //right arrow
                float rightArrowX = demandMoneyIndicatorRect.x + demandMoneyIndicatorW;
                float rightArrowY = leftArrowY;
                arrowPlusRect  = {rightArrowX, rightArrowY, 25, 25};
                SDL_RenderTexture(renderer, gameDemandPlusArrowTexture, nullptr, &arrowPlusRect);

                //Section 2 Min/Max 100/other faction income
                int otherFactionGold = 0;//to show the other faction current income
                if (AiFactionState *demandAiState = aiBehaviour.GetState(otherFaction)) {
                    otherFactionGold = demandAiState->currentGold;
                }
                demandMaxAmount = std::max(0, otherFactionGold);
                demandMinAmount = std::min(100, demandMaxAmount);
                demandIncomeAmount = std::clamp(demandIncomeAmount, demandMinAmount, demandMaxAmount);

                //row 2
                float secondRowY = demandMoneyRect.y + firstRowY + 40.f;
                //text
                const char *minMaxLabel = "Min/Max: ";
                TTF_SetTextWrapWidth(gameDiplomacySousTitleText, 0);
                TTF_SetTextString(gameDiplomacySousTitleText, minMaxLabel, 0);
                TTF_SetTextColor(gameDiplomacySousTitleText, 255, 255, 255, 255);
                int minMaxLabelW = 0, minMaxLabelH = 0;
                TTF_GetTextSize(gameDiplomacySousTitleText, &minMaxLabelW, &minMaxLabelH);
                TTF_DrawRendererText(gameDiplomacySousTitleText, leftArrowX - minMaxLabelW ,secondRowY);
                //values
                std::string minMaxValueStr = std::to_string(demandMinAmount) + "/" + std::to_string(demandMaxAmount);
                TTF_SetTextString(gameDiplomacySousTitleText, minMaxValueStr.c_str(), 0);
                TTF_DrawRendererText(gameDiplomacySousTitleText, demandMoneyIndicatorRect.x, secondRowY);
                //Section 3 Their Economic Power: Very weak, Weak, Strong, Very strong. (based on each turn income (not the current gold))
                int otherFactionEconomicPower = CalculateFactionIncome(otherFaction);
                //very weak default 0 - 100
                const int weakIncome = 250;
                const int strongIncome = 600;
                const int veryStrongIncome = 1000;

                const char *economicPowerStr = "Very weak";
                if (otherFactionEconomicPower >= veryStrongIncome) economicPowerStr = "Very strong";
                else if (otherFactionEconomicPower >= strongIncome) economicPowerStr = "Strong";
                else if (otherFactionEconomicPower >= weakIncome) economicPowerStr = "Weak";
                //else very weak default

                //row 3
                float thirdRowY = secondRowY + 40.f;
                //text
                TTF_SetTextWrapWidth(gameDiplomacySousTitleText, 0);
                TTF_SetTextString(gameDiplomacySousTitleText, "Their Economic Power:", 0);
                TTF_SetTextColor(gameDiplomacySousTitleText, 255, 255, 255, 255);
                int economicLabelW = 0, economicLabelH = 0;
                TTF_GetTextSize(gameDiplomacySousTitleText, &economicLabelW, &economicLabelH);
                float economicLabelX = std::max(demandMoneyRect.x + 8.f, leftArrowX - economicLabelW - 5.f);
                TTF_DrawRendererText(gameDiplomacySousTitleText, economicLabelX, thirdRowY);
                //values
                TTF_SetTextString(gameDiplomacySousTitleText, economicPowerStr, 0);
                TTF_DrawRendererText(gameDiplomacySousTitleText, demandMoneyIndicatorRect.x, thirdRowY);
            }
            //render buttons textures
            float mouseXPayment, mouseYPayment;
            SDL_GetMouseState(&mouseXPayment, &mouseYPayment);
            float lenghtXPayment, lenghtYPayment;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXPayment, mouseYPayment, &lenghtXPayment, &lenghtYPayment);

            SDL_SetRenderDrawColor(renderer, 0,0,0,0);//reset
            int selectedGiftIndex = GetSelectedGiftIndex();
            bool bCanConfirmPayment = (bDemandPayment && demandMaxAmount > 0) || (bOfferGift && selectedGiftIndex >= 0 && player.currentGold >= giftCosts[selectedGiftIndex]);

            bool bHoveredPaymentConfirm = ClickInsideCircle(lenghtXPayment, lenghtYPayment, PaymentConfirmButton);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, (bHoveredPaymentConfirm && bCanConfirmPayment) ? 255 : 200);
            if (!bCanConfirmPayment) SDL_SetTextureColorMod(gameMakeDealTexture, 110, 110, 110); //grisé
            RenderBoutonCercle(PaymentConfirmButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureColorMod(gameMakeDealTexture, 255, 255, 255);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);

            bool bHoveredPaymentCancel = ClickInsideCircle(lenghtXPayment, lenghtYPayment, PaymentCancelButton);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, bHoveredPaymentCancel ? 255 : 200);
            RenderBoutonCercle(PaymentCancelButton, nullptr, gameQuitDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);
            //bHovered on mouse buttons ("Accept/Cancel")
            if (bHoveredPaymentConfirm) {
                const char *paymentDiplomacyAcceptLabel = "Accept";
                TTF_SetTextString(gameDiplomacyDescText, paymentDiplomacyAcceptLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXPayment + 15.f; //offset on the cursor
                float textY = lenghtYPayment - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8, 240);
                SDL_FRect tooltipAcceptPaymentBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipAcceptPaymentBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipAcceptPaymentBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX+ padX, textY + padY);
            }
            if (bHoveredPaymentCancel) {
                const char *paymentDiplomacyCancelLabel = "Cancel";
                TTF_SetTextString(gameDiplomacyDescText, paymentDiplomacyCancelLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);

                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXPayment + 15.f; //offset on the cursor
                float textY = lenghtYPayment - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12,10,8, 240);
                SDL_FRect tooltipCancelPaymentBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipCancelPaymentBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipCancelPaymentBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX+ padX, textY + padY);            }
        }
        //trade panel when tradign with specific faction
        //can decide to trade speficif goods. and can be recurant up to 10 turns
        if (bIsTradingWithSpecificFaction && bShowTradePanel) {
            const SDL_FRect &factionTradeBackground = factionSelectionBackgroundRect;

            //Title
            SDL_FRect tradeTitleRect = {830.f, 730.f, 260.f, 30.f};
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &tradeTitleRect);
            SDL_SetRenderDrawColor(renderer, 190, 190, 190, 255);
            SDL_RenderRect(renderer, &tradeTitleRect);
            drawTextCentered(gameDiplomacyTitleText, "Trade", tradeTitleRect, white);

            //sous title
            SDL_FRect TradeDescRect = {factionTradeBackground.x + 24.f, factionTradeBackground.y + 30.f, factionTradeBackground.w - 48.f, 70.f};
            SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            SDL_RenderRect(renderer, &TradeDescRect);
            std::string tradeDescStr = std::string("Barters are exchange of resources. Other factions will place greater value on goods they don't have and vice-versa. Use the slider below to adjust the number of turns, during which the barter agreement will be in effect.");
            drawTextCentered(gameDiplomacyDescText, tradeDescStr.c_str(), TradeDescRect, white, 20.f);

            //slider area (amount of turns for this offer demand)
            SDL_FRect sliderBackgroundTurnRect = {TradeDescRect.x + TradeDescRect.w / 4 + 40, TradeDescRect.y + TradeDescRect.h + 10.f, 250, 20};
            tradeSliderRect = sliderBackgroundTurnRect;
            sliderAmount = std::clamp(sliderAmount, 1, 10);
            float sliderT = (float)(sliderAmount - 1) / 9.f;

            SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            SDL_RenderFillRect(renderer, &sliderBackgroundTurnRect);
            SDL_FRect sliderFillRect = {sliderBackgroundTurnRect.x, sliderBackgroundTurnRect.y, sliderBackgroundTurnRect.w * sliderT, sliderBackgroundTurnRect.h};
            SDL_SetRenderDrawColor(renderer, 120, 160, 60, 255);
            SDL_RenderFillRect(renderer, &sliderFillRect);
            SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            SDL_RenderRect(renderer, &sliderBackgroundTurnRect);
            SDL_FRect sliderHandleRect = {sliderBackgroundTurnRect.x + sliderBackgroundTurnRect.w * sliderT - 5.f, sliderBackgroundTurnRect.y - 4.f, 10.f, sliderBackgroundTurnRect.h + 8.f};
            SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
            SDL_RenderFillRect(renderer, &sliderHandleRect);

            //texture + number of turns next to the slider
            SDL_FRect sliderTurnAmountTextureRect = {sliderBackgroundTurnRect.x + sliderBackgroundTurnRect.w + 14.f, sliderBackgroundTurnRect.y, 25,25};
            SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &sliderTurnAmountTextureRect);
            {
                std::string sliderTurnsStr = std::to_string(sliderAmount);
                TTF_SetTextWrapWidth(gameDiplomacySousTitleText, 0);
                TTF_SetTextString(gameDiplomacySousTitleText, sliderTurnsStr.c_str(), 0);
                TTF_SetTextColor(gameDiplomacySousTitleText, 255, 255, 255, 255);
                int stw = 0, sth = 0;
                TTF_GetTextSize(gameDiplomacySousTitleText, &stw, &sth);
                TTF_DrawRendererText(gameDiplomacySousTitleText, sliderTurnAmountTextureRect.x + sliderTurnAmountTextureRect.w + 8.f, sliderTurnAmountTextureRect.y + (sliderTurnAmountTextureRect.h - sth) / 2.f);
            }
            //2 Your offer / Your demands
            //Titles
            float tradeGap = 3.f;
            float tradeTitleH = 30.f;
            SDL_FRect YourOfferTitleRect ={factionTradeBackground.x + tradeGap, sliderBackgroundTurnRect.y + sliderBackgroundTurnRect.h + 10.f, factionTradeBackground.w/2 - tradeGap, tradeTitleH};
            SDL_FRect YourDemandTitleRect ={YourOfferTitleRect.x + YourOfferTitleRect.w, sliderBackgroundTurnRect.y + sliderBackgroundTurnRect.h + 10.f, YourOfferTitleRect.w, tradeTitleH};
            SDL_SetRenderDrawColor(renderer, 120,120,40,255);
            SDL_RenderFillRect(renderer, &YourOfferTitleRect);
            SDL_RenderFillRect(renderer, &YourDemandTitleRect);
            SDL_SetRenderDrawColor(renderer, 120, 160, 60, 255);
            SDL_RenderRect(renderer, &YourOfferTitleRect);
            SDL_RenderRect(renderer, &YourDemandTitleRect);
            //text
            drawTextCentered(gameDiplomacySousTitleText, "Your Offer", YourOfferTitleRect, white);
            drawTextCentered(gameDiplomacySousTitleText, "Your Demands", YourDemandTitleRect, white);
            //Rect for offer demand
            SDL_FRect YourOfferContentRect ={YourOfferTitleRect.x, YourOfferTitleRect.y + YourOfferTitleRect.h, YourOfferTitleRect.w, 100.f};
            SDL_SetRenderDrawColor(renderer, 120,160,60,255);
            SDL_RenderRect(renderer, &YourOfferContentRect);
            SDL_FRect YourDemandContentRect ={YourDemandTitleRect.x, YourDemandTitleRect.y + YourDemandTitleRect.h, YourDemandTitleRect.w, 100.f};
            SDL_SetRenderDrawColor(renderer, 120,160,60,255);
            SDL_RenderRect(renderer, &YourDemandContentRect);

            //all raw goods
            std::vector<ResourceType> rawGoodsTypes;
            for (const auto &[type,data]: GetResourceDatabase()) {
                if (data.goodsCategory != ResourceCategory::Transformed) rawGoodsTypes.push_back(type);
            }
            std::sort(rawGoodsTypes.begin(), rawGoodsTypes.end());

            // stock of each side left player / right other faction /max for each side
            const std::unordered_map<ResourceType, int> *tradePlayerStock = &goodsStoredByType;
            const std::unordered_map<ResourceType, int> *tradeOtherStock = nullptr;
            if (AiFactionState *tradeAiState = aiBehaviour.GetState(otherFaction))
                tradeOtherStock = &tradeAiState->goodsStoredByType;

            //vectors of buttons reset
            tradeOfferMinusRects.clear();
            tradeOfferPlusRects.clear();
            tradeDemandMinusRects.clear();
            tradeDemandPlusRects.clear();

            //Draws the grid of all the raw goods inside one content rect
            auto drawTradeGoodsGrid = [&](const SDL_FRect &area,
                const std::unordered_map<ResourceType, int> *stock,
                std::unordered_map<ResourceType, int> &amounts,
                std::vector<std::pair<SDL_FRect, ResourceType>> &minusRects,
                std::vector<std::pair<SDL_FRect, ResourceType>> &plusRects) {

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

                const int cols = 3;
                const float pad = 2.f;
                const int count = (int)rawGoodsTypes.size();
                const int rows = std::max(1, (count + cols - 1) / cols);
                const float cellW = (area.w - pad * 2.f) / cols;
                const float cellH = (area.h - pad * 2.f) / rows;
                const float tradeGoodsIconSize = 16.f;
                const float arrowSize = 14.f;
                const float amountBoxW = 40.f;

                for (int i = 0; i < count; i++) {
                    ResourceType type = rawGoodsTypes[i];

                    //max = what this side really has
                    int maxAmount = 0;
                    if (stock) {
                        auto it = stock->find(type);
                        if (it != stock->end()) maxAmount = it->second;
                    }
                    bool bHasResource = maxAmount > 0;
                    int &amount = amounts[type];// 0 by default
                    amount = std::clamp(amount, 0, maxAmount);

                    Uint8 alpha = bHasResource ? 255 : 90;// more transparent if dont have resource

                    SDL_FRect cell = {
                        area.x + pad + (i % cols) * cellW,
                        area.y + pad + (i / cols) * cellH,
                        cellW - 2.f, cellH - 1.f
                    };
                    SDL_SetRenderDrawColor(renderer, 18, 30, 48, bHasResource ? 255 : 110);
                    SDL_RenderFillRect(renderer, &cell);
                    SDL_SetRenderDrawColor(renderer, 70, 85, 110, bHasResource ? 255 : 80);
                    SDL_RenderRect(renderer, &cell);

                    float centerY = cell.y + cell.h / 2.f;

                    //icon of the resource
                    SDL_FRect goodsIconRect = {cell.x + 3.f, centerY - tradeGoodsIconSize / 2.f, tradeGoodsIconSize, tradeGoodsIconSize};
                    if (SDL_Texture *goodsIcon = GetResourceTypeIcon(type)) {
                        SDL_SetTextureAlphaMod(goodsIcon, alpha);
                        SDL_RenderTexture(renderer, goodsIcon, nullptr, &goodsIconRect);
                        SDL_SetTextureAlphaMod(goodsIcon, 255);
                    }

                    //left arrow (decrease) NEED TO CHANGE TEXTURES
                    SDL_FRect leftArrow = {goodsIconRect.x + tradeGoodsIconSize + 4.f, centerY - arrowSize / 2.f, arrowSize, arrowSize};
                    SDL_SetTextureAlphaMod(gameGoodsManagerMinusTexture, alpha);
                    SDL_RenderTexture(renderer, gameGoodsManagerMinusTexture, nullptr, &leftArrow);
                    SDL_SetTextureAlphaMod(gameGoodsManagerMinusTexture, 255);

                    //amount
                    SDL_FRect amountRect = {leftArrow.x + arrowSize, cell.y, amountBoxW, cell.h};
                    drawTextCentered(gameDiplomacyDescText, std::to_string(amount).c_str(), amountRect,
                                     SDL_Color{255, 255, 255, alpha});

                    //right arrow (increase)
                    SDL_FRect rightArrow = {amountRect.x + amountBoxW, centerY - arrowSize / 2.f, arrowSize, arrowSize};
                    SDL_SetTextureAlphaMod(gameGoodsManagerPlusTexture, alpha);
                    SDL_RenderTexture(renderer, gameGoodsManagerPlusTexture, nullptr, &rightArrow);
                    SDL_SetTextureAlphaMod(gameGoodsManagerPlusTexture, 255);

                    //Clickable only if the resource is available
                    if (bHasResource) {
                        minusRects.push_back({leftArrow, type});
                        plusRects.push_back({rightArrow, type});
                    }
                }
            };

            drawTradeGoodsGrid(YourOfferContentRect, tradePlayerStock, tradeOfferAmounts, tradeOfferMinusRects, tradeOfferPlusRects);
            drawTradeGoodsGrid(YourDemandContentRect, tradeOtherStock, tradeDemandAmounts, tradeDemandMinusRects, tradeDemandPlusRects);

            //buttons conclude , cancel
            //make deal button
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            float mouseXDeal, mouseYDeal;
            SDL_GetMouseState(&mouseXDeal, &mouseYDeal);
            float lenghtXDeal, lenghtYDeal;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXDeal, mouseYDeal, &lenghtXDeal, &lenghtYDeal);
            bool bHoveredTradeDealButton = ClickInsideCircle(lenghtXDeal, lenghtYDeal, TradeConfirmButton);
            Uint8 tradeDealAlpha = bHoveredTradeDealButton ? 255:200;
            SDL_SetTextureAlphaMod(gameMakeDealTexture, tradeDealAlpha);
            RenderBoutonCercle(TradeConfirmButton, nullptr, gameMakeDealTexture, 0, 0, 0);
            SDL_SetTextureAlphaMod(gameMakeDealTexture, 255);
            //return to faction selection
            SDL_SetRenderDrawColor(renderer, 0, 0, 0,0);
            float mouseXCancel, mouseYCancel;
            SDL_GetMouseState(&mouseXCancel, &mouseYCancel);
            float lenghtXCancel, lenghtYCancel;
            SDL_RenderCoordinatesFromWindow(renderer, mouseXCancel, mouseYCancel, &lenghtXCancel, &lenghtYCancel);
            bool bHoveredTradeCancelButton = ClickInsideCircle(lenghtXDeal, lenghtYDeal, TradeCancelButton);
            Uint8 tradeCancelAlpha = bHoveredTradeCancelButton ? 255:200;
            SDL_SetTextureAlphaMod(gameQuitDealTexture, tradeCancelAlpha);
            RenderBoutonCercle(TradeCancelButton, nullptr, gameQuitDealTexture, 0,0,0);
            SDL_SetTextureAlphaMod(gameQuitDealTexture, 255);

            //hovered buttons
            if (bHoveredTradeDealButton) {
                const char *tradeDealFactionLabel = "Make Offer";
                TTF_SetTextString(gameDiplomacyDescText, tradeDealFactionLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);
                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXDeal + 15.f;//offset on the cursor
                float textY = lenghtYDeal - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipTradeDealBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipTradeDealBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipTradeDealBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
            if (bHoveredTradeCancelButton) {
                const char *tradeCancelDealFactionLabel = "Cancel";
                TTF_SetTextString(gameDiplomacyDescText, tradeCancelDealFactionLabel, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameDiplomacyDescText, &nameW, &nameH);
                float padX = 8.f, padY = 5.f;
                float textW = nameW + padX * 2.f;
                float textH = nameH + padY * 2.f;
                float textX = lenghtXCancel + 15.f;//offset on the cursor
                float textY = lenghtYCancel - textH / 2.f;//centered on cursor

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
                SDL_FRect tooltipCancelTradeDealBackground = {textX, textY, textW, textH};
                SDL_RenderFillRect(renderer, &tooltipCancelTradeDealBackground);
                SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
                SDL_RenderRect(renderer, &tooltipCancelTradeDealBackground);

                TTF_SetTextColor(gameDiplomacyDescText, 240, 240, 240, 255);
                TTF_DrawRendererText(gameDiplomacyDescText, textX + padX, textY + padY);
            }
        }

    }

public:
     //family tree
    //when buttons are selected
    bool bfamilyTreePoliticsSelectedButton = true; //for now
    bool bGovernorsAndEstatesSelectedButton = false;
    bool bRecordsSelectedButton = false;
    bool bStatisticsSelectedButton = false;
    //member type buttons (under the family tree area)
    bool bMemberGeneralsSelectedButton = true;
    bool bMemberGovernorsSelectedButton = false;
    bool bMemberFamilyMembersSelectedButton = false;
    SDL_FRect memberGeneralsButtonRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect memberGovernorsButtonRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect memberFamilyMembersButtonRect = {0.f, 0.f, 0.f, 0.f};

    bool bPlayerConfirmSeekingWifeBrokeUp = false;
    Circle confirmSeekingWifeBrokeUpButton = {0.f, 0.f, 0.f,};
    enum class MarriagePopup { None, SeekWife, Divorce, BrideOffer, DivorceDone };
    MarriagePopup marriagePopup = MarriagePopup::None;
    Circle cancelSeekingWifeBrokeUpButton = {0.f, 0.f, 0.f};
    int popupWifeVariant = 0; // woman shown in the second panel
    int popupWifeAge = 0; // age of the woman shown in the bride / divorce panel
    static constexpr int wifeMinStartAge = 16;//when she gets married min and max
    static constexpr int wifeMaxStartAge = 40;
    SDL_FRect takeHandButtonRect = {665.f, 730.f, 285.f, 50.f};
    SDL_FRect turnDownButtonRect = {970.f, 730.f, 285.f, 50.f};
    Circle divorceDoneOkButton = {960.f, 800.f, 30.f};
    int popupWifeTraitVariant = 0;

    //creation of baby
    bool bWifeIsPregnant = false;
    int pregnancyTurnsRemaining = 0;//time left
    static constexpr int pregnancyDurationTurns = 3;//3 seasons
    static constexpr int pregnancyBaseChance = 1;//~ 6% chance base to be pregnant each turn
    static constexpr int pregnancyChanceOutOf = 15;//out of 15


    //character description
    SDL_FRect characterDetailsButtonRect = {0.f, 0.f, 0.f, 0.f};
    bool bShowCharacterDetails = false;
    SDL_FRect declareHeirButtonRect = {0.f, 0.f, 0.f, 0.f};
    int heirConfirmIndex = -1;//waiting for confirmation
    Circle confirmHeirButton = {922.f, 692.f, 30.f};
    Circle cancelHeirButton = {998.f, 692.f, 30.f};
    SDL_Texture* heirGreySnapshot = nullptr;//grey background of the family tree
    void DeclareHeir(int index) {
        if (index < 0 || index >= (int)baby.size()) return;
        if (!baby[index].bMale || baby[index].stats.bCharacterDead) return;
        for (FamilyChild& child : baby) child.bIsHeir = false;//only one heir
        baby[index].bIsHeir = true;
        for (int& holder : officeHolder)
            if (holder == index) holder = -1;
        SDL_Log("%s is now the heir", baby[index].babyName.c_str());
    }
    //character details
    Circle characterDetailsAcceptButton = {930.f, 937.f, 25.f};
    Circle characterDetailsCloseButton  = {990.f, 937.f, 25.f};

    struct FamilyChild {
        std::string babyName;
        bool bMale = true;
        //if baby adopted or bastard
        bool bIsBastard = false;
        bool bIsAdopted = false;
        CharactersStats stats;
        CharacterFollowers followers;
        int noblePortraitVariant = 1; //(1 to 3)
        //once adult they can have a wife and babies
        //BABY ONCE NOBLE
        int parentIndex = -1;
        int spouseVariant = 0;//0 = not mRRIED
        int spouseTraitVariant = 0;
        std::string spouseName;
        CharactersStats spouseStats;
        bool bSpousePregnant = false;
        int spousePregnancyTurns = 0;
        //Heir
        bool bIsHeir = false;
    };
    std::vector<FamilyChild> baby;
    //offices only 1 per noble allowed
 static constexpr int kOfficeCount = 3; //0 Chamberlain, 1 King's Captain, 2 Justicar
    static constexpr int officeBonus = 2;
    static constexpr int officeLostLoyaltyPenalty = 2;
    int officeHolder[kOfficeCount] = {-1, -1, -1};//index in baby, -1 = vacant
    SDL_FRect officeButtonRects[kOfficeCount] = {};
    int hoveredOffice = -1;
    int officeConfirmOffice = -1;//office waiting for confirmation
    int officeConfirmIndex = -1;//character who would receive it
    //adult male noble, alive, not ruling and not the heir
    bool CanHoldOffice(int index) {
        if (index < 0 || index >= (int)baby.size() || index == rulerIndex) return false;
        FamilyChild& c = baby[index];
        return c.bMale && !c.bIsHeir && !c.stats.bCharacterDead && IsNoble(c);
    }
    //asks for confirmation if someone else already holds the office
    void RequestOffice(int office, int index) {
        if (!CanHoldOffice(index)) return;
        const int holder = officeHolder[office];
        if (holder != index && CanHoldOffice(holder)) {
            officeConfirmOffice = office;
            officeConfirmIndex = index;
            return;
        }
        ToggleOffice(office, index);
    }
    //a dead or ruling character no longer counts as holder
    int GetOfficeOf(int index) {
        if (!CanHoldOffice(index)) return -1;
        for (int o = 0; o < kOfficeCount; o++)
            if (officeHolder[o] == index) return o;
        return -1;
    }
    void ToggleOffice(int office, int index) {
        if (!CanHoldOffice(index)) return;
        const int previous = officeHolder[office];
        if (CanHoldOffice(previous)) { //whoever loses the title is unhappy
            CharactersStats& s = baby[previous].stats;
            s.loyalty = std::max(0, s.loyalty - officeLostLoyaltyPenalty);
        }
        if (previous == index) { //click again = remove
            officeHolder[office] = -1;
            return;
        }
        for (int& holder : officeHolder)
            if (holder == index) holder = -1; //only one office per character
        officeHolder[office] = index;
    }
    //base stats + office bonus (base stats are never modified by the bonus)
    CharactersStats GetEffectiveStats(int index) {
        CharactersStats s = baby[index].stats;
        const int office = GetOfficeOf(index);
        if (office < 0) return s;
        s.influence += officeBonus;
        s.loyalty += officeBonus;
        if (office == 0) s.governance += officeBonus;
        if (office == 1) s.command += officeBonus;
        if (office == 2) s.zeal += officeBonus;
        return s;
    }
    SDL_Texture* GetOfficeIcon(int office) const {
        SDL_Texture* icons[kOfficeCount] = {hierarchyOfficeChamberlainIcon,
            hierarchyOfficeKingCaptainIcon, hierarchyOfficeJusticarIcon};
        return icons[office];
    }
    void RenderOfficeTooltip() {
        if (hoveredOffice < 0) return;
        const char* names[kOfficeCount] = {"Chamberlain", "King's Captain", "Justicar"};
        const char* statNames[kOfficeCount] = {"Governance", "Command", "Zeal"};
        SDL_Texture* statIcons[kOfficeCount] = {gameCharacterGovernanceIcon,
            gameCharacterCommandIcon, gameCharacterZealIcon};
        SDL_Texture* rowIcons[3] = {statIcons[hoveredOffice], hierarchyInfluenceIcon, hierarchyLoyaltyIcon};
        const char* rowNames[3] = {statNames[hoveredOffice], "Influence", "Loyalty"};

        const float tipW = 430.f, pad = 14.f, titleH = 36.f, rowH = 30.f, iconSize = 22.f;
        const char* desc = "Assign office to character.\n\nEach office can only be held by one "
                           "character at a time. If someone else already has this title they will "
                           "be removed from office and take a penalty to loyalty.\n\nEffects:";

        TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_ITALIC);
        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)(tipW - pad * 2.f));
        TTF_SetTextString(gameFamilyHierarchyDescText, desc, 0);
        int descW = 0, descH = 0;
        TTF_GetTextSize(gameFamilyHierarchyDescText, &descW, &descH);

        const float tipH = titleH + 10.f + descH + 8.f + rowH * 3.f + 8.f;
        const float tipX = officeButtonRects[hoveredOffice].x;
        const float tipY = std::max(5.f, officeButtonRects[hoveredOffice].y - tipH - 10.f);

        SDL_FRect bg = {tipX, tipY, tipW, tipH};
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 245);
        SDL_RenderFillRect(renderer, &bg);
        SDL_SetRenderDrawColor(renderer, 110, 110, 110, 255);
        SDL_RenderRect(renderer, &bg);
        SDL_RenderLine(renderer, tipX + pad, tipY + titleH, tipX + tipW - pad, tipY + titleH);

        TTF_SetTextColor(gameFamilyHierarchyDescText, 232, 215, 150, 255);
        TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + pad, tipY + titleH + 10.f);
        TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_NORMAL);
        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);

        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, names[hoveredOffice], 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 255, 255, 255, 255);
        int nameW = 0, nameH = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &nameW, &nameH);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText,
            tipX + (tipW - nameW) / 2.f, tipY + (titleH - nameH) / 2.f);

        float lineY = tipY + titleH + 10.f + descH + 8.f;
        for (int i = 0; i < 3; i++) {
            SDL_FRect iconRect = {tipX + pad, lineY + (rowH - iconSize) / 2.f, iconSize, iconSize};
            if (rowIcons[i]) SDL_RenderTexture(renderer, rowIcons[i], nullptr, &iconRect);
            const std::string row = "+" + std::to_string(officeBonus) + " " + rowNames[i];
            TTF_SetTextString(gameFamilyHierarchyDescText, row.c_str(), 0);
            TTF_SetTextColor(gameFamilyHierarchyDescText, 235, 230, 210, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + pad + iconSize + 10.f, lineY + 5.f);
            lineY += rowH;
        }
    }

    //for the current Age of the child
    int GetChildAge(FamilyChild &child) {
        child.stats.RefreshAge(currentTurn);
        return child.stats.age;
    }
    int marriageTargetIndex = -1;//for the right marriage
    std::vector<SDL_FRect>nobleSpouseCardRects;
    std::vector<SDL_FRect>nobleMarryButtonRects;
    //if a child has become noble
    bool IsNoble(FamilyChild& child) {
        const AgeStage stage = GetAgeStage(GetChildAge(child));
        return stage != AgeStage::Baby && stage != AgeStage::Young;
    }
    //if that noble has a spouse
    bool HasSpouse(int target) const {
        return target < 0 ? HasAlreadyWife() : baby[target].spouseVariant >=1;
    }
    //random spouse age for the noble
    int GetSpouseAge(FamilyChild &child) {
        child.spouseStats.RefreshAge(currentTurn);
        return child.spouseStats.age;
    }
    const char* GetCharacterName(int target) {
        return target < 0 ? GetLeaderName() : baby[target].babyName.c_str();
    }
    int GetRectIndexAt(const std::vector<SDL_FRect>& rects, const SDL_FPoint& pt) const {
        if (!SDL_PointInRectFloat(&pt, &familyTreeViewportRect)) return -1;
        for (int i = 0; i < (int)rects.size(); i++)
            if (rects[i].w > 0.f && SDL_PointInRectFloat(&pt, &rects[i])) return i;
        return -1;
    }
    std::vector<int> GetChildrenOf(int parentIndex) const {
        std::vector<int> result;
        for (int i = 0; i < (int)baby.size(); i++)
            if (baby[i].parentIndex == parentIndex) result.push_back(i);
        return result;
    }
    float GetFamilyRowWidth(int parentIndex, float coupleW, float gap) const {
        const std::vector<int> kids = GetChildrenOf(parentIndex);
        float total = 0.f;
        for (int i : kids) total += std::max(coupleW, GetFamilyRowWidth(i, coupleW, gap));
        if (!kids.empty()) total += gap * (float)(kids.size() - 1);
        return total;
    }
    void AcceptBride() {
        CharactersStats stats;
        stats.spawnAge = popupWifeAge;
        stats.spawnTurn = currentTurn;
        stats.RefreshAge(currentTurn);
        if (marriageTargetIndex < 0) {
            wifeVariantTextureIndex = popupWifeVariant;
            wifeTraitVariantIndex = popupWifeTraitVariant;
            wifeName = popupWifeName;
            wifeStats = stats;
        } else {
            FamilyChild& child = baby[marriageTargetIndex];
            child.spouseVariant = popupWifeVariant;
            child.spouseTraitVariant = popupWifeTraitVariant;
            child.spouseName = popupWifeName;
            child.spouseStats = stats;
        }
    }
    //FAMILY TREE view (pan + zoom)
    //enum to show the right ui if clicked on the leader, wife, child, normal (for 4 different ui type)
    enum class FamilyHierarchyUIType {
        Leader, Wife, BabyChild, YoungChild, Noble, NobleSpouse,
    };
    SDL_FRect arrangeMBreakUpMButtonRect = {0.f, 0.f, 0.f, 0.f};
    FamilyHierarchyUIType selectedFamilyCharacter = FamilyHierarchyUIType::Leader;//default selecting the Leader
    SDL_FRect leaderCardRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect wifeCardRect = {0.f, 0.f, 0.f, 0.f};
    //baby
    int selectedBabyIndex = -1;
    std::vector<SDL_FRect> babyCardRects;
    //index of the child card under the point, -1 if none
    int GetBabyCardIndexAt(const SDL_FPoint& pt) const {
        if (!SDL_PointInRectFloat(&pt, &familyTreeViewportRect)) return -1; // cards clipped by the viewport aren't clickableFL
        for (int i = 0; i < (int)babyCardRects.size(); i++) {
            if (SDL_PointInRectFloat(&pt, &babyCardRects[i])) return i;
        }
        return -1;
    }
    //young
    int selectedYoungIndex = -1;
    //noble


    SDL_FRect outerCharacterSelectRect = {0.f, 0.f, 0.f, 0.f};
    SDL_FRect familyTreeViewportRect = {0.f, 0.f, 0.f, 0.f}; // filled every frame by RenderFamilyTree
    float familyTreeZoom = 1.f;
    float familyTreeMinZoom = 0.75f;
    float familyTreeMaxZoom = 1.35f;
    //Size of the tree in world units (leader = 0,0).
    float familyTreeBoundsMinX = -150.f;
    float familyTreeBoundsMaxX = 150.f;
    float familyTreeBoundsMinY = 0.f;
    float familyTreeBoundsMaxY = 200.f;

    float familyTreePanX = 0.f; // offset in screen pixels
    float familyTreePanY = 0.f;
    bool  bIsDraggingFamilyTree = false;
    float lastFamilyTreeDragX = 0.f;
    float lastFamilyTreeDragY = 0.f;

    //age and stats per character (command, governance, Zeal)
    //age and stats randomizer per characters but base values for leaders




    void ResetFamilyTreeView() {
        familyTreeZoom = 1.f;
        familyTreePanX = 0.f;
        familyTreePanY = 0.f;
        bIsDraggingFamilyTree = false;
    }

    void ZoomFamilyTree(float factor, float /*mouseX*/, float /*mouseY*/) {
        float oldZoom = familyTreeZoom;
        float newZoom = std::clamp(oldZoom * factor, familyTreeMinZoom, familyTreeMaxZoom);
        if (newZoom == oldZoom) return;

        // World (0,0) is the top-center of the leader card, so the card's middle is cardH/2 below it.
        // Must match cardH in RenderFamilyTree (82.f).
        const float cardCenterWorldY = 82.f / 2.f;

        // Keep the card's middle fixed on screen: X is already centered on the origin, only Y needs correcting.
        familyTreePanY += cardCenterWorldY * (oldZoom - newZoom);

        familyTreeZoom = newZoom;
        ClampFamilyTreePan();
    }

    //Keeps the middle of the viewport inside the tree bounds, so you can't drift away forever
    void ClampFamilyTreePan() {
        const float z = familyTreeZoom;
        float worldCenterX = std::clamp(-familyTreePanX / z, familyTreeBoundsMinX, familyTreeBoundsMaxX);
        familyTreePanX = -worldCenterX * z;
        float worldCenterY = (familyTreeViewportRect.h / 6.f - familyTreePanY) / z;
        worldCenterY = std::clamp(worldCenterY, familyTreeBoundsMinY, familyTreeBoundsMaxY);
        familyTreePanY = familyTreeViewportRect.h / 6.f - worldCenterY * z;
    }

    int wifeVariantTextureIndex= 0;
    int wifeTraitVariantIndex = 0; //trait of the current wife
    int nobleVariantTextureIndex = 0;//for textures of the nobles
    std::string wifeName;// name of the current wife
    std::string popupWifeName;// name shown in the bride / divorce panel

    static constexpr int wifeMarriageCost = 500; //price to get married
    bool HasAlreadyWife() const{
        return wifeVariantTextureIndex >= 1;
    }
    //bool fonction to determine if can buy a wife
    bool bCanPurchaseWifeAmount() const {
        return player.currentGold >= wifeMarriageCost;
    }

    //randomizer for the wife portrait per faction can be young or old
    void RollWifePortraitVariant() {
        popupWifeVariant = 1 + (int)SDL_rand(3); // 1 to 3
        //random age
        popupWifeAge = wifeMinStartAge + (int)SDL_rand(wifeMaxStartAge - wifeMinStartAge + 1); // random age
        popupWifeName = GenerateName(player.faction, false, false);
        SDL_Log("Bride candidate variant: %d (%s)", popupWifeVariant, popupWifeName.c_str());
    }
    //fonction to call RollWifeVariant if true
    bool TryArrangeMarriage(int target = -1) {
        if (target < 0 && leaderStats.bCharacterDead) return false;
        if (HasSpouse(target)) return false;
        if (!bCanPurchaseWifeAmount()) return false;
        marriageTargetIndex = target;
        marriagePopup = MarriagePopup::SeekWife;
        return true;
    }
    //Randomizer for the wife Trait
    void RollWifeTraitVariant() {
        popupWifeTraitVariant = 1 + (int)SDL_rand(22);//1 to 22 textures
        SDL_Log("Wife Trait gain: %d", popupWifeTraitVariant);
    }

    void RenderMarriageResultPanel() {
    const bool bOffer = marriagePopup == MarriagePopup::BrideOffer;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    //Main panel
    SDL_FRect backgroundMarriageResultRect = {510.f, 230.f, 900.f, 550.f};
    SDL_Texture* panel = knightBuildingConstructionBackgroundUITexture;
    if (player.faction == FactionZone::Viking) panel = vikingBuildingConstructionBackgroundUITexture;
    if (player.faction == FactionZone::Samurai) panel = samuraiBuildingConstructionBackgroundUITexture;
    Render9GridTextureTiled(panel, backgroundMarriageResultRect, player.faction == FactionZone::Knight ? 12.f : 16.f, 2.f, 255);

    auto centered = [&](const char* str, float cx, float cy) {
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, str, 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
        int w = 0, h = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &w, &h);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, cx - w / 2.f, cy - h / 2.f);
    };

    //Title plate sitting on the top edge of the panel
    SDL_FRect titlePlate = {960.f - 190.f, backgroundMarriageResultRect.y - 20.f, 380.f, 40.f};
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
    SDL_RenderFillRect(renderer, &titlePlate);
    SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
    SDL_RenderRect(renderer, &titlePlate);
    centered(bOffer ? "A Worthy Bride" : "Divorce", 960.f, titlePlate.y + titlePlate.h / 2.f);

    //One framed rect per character
    const float frameW = 280.f, frameH = 250.f, frameGap = 30.f;
    const float frameY = backgroundMarriageResultRect.y + 75.f;
    SDL_FRect leftFrame  = {960.f - frameGap / 2.f - frameW, frameY, frameW, frameH};
    SDL_FRect rightFrame = {960.f + frameGap / 2.f, frameY, frameW, frameH};

    auto drawCharacter = [&](const SDL_FRect& frame, const char* name, SDL_Texture* portrait, int age) {
        //name above the frame
        centered(name, frame.x + frame.w / 2.f, frame.y - 25.f);

        //frame
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderFillRect(renderer, &frame);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &frame);

        //portrait inside the frame
        SDL_FRect portraitRect = {frame.x + 35.f, frame.y + (frame.h - 172.f) / 2.f, 130.f, 172.f};
        SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
        SDL_RenderFillRect(renderer, &portraitRect);
        if (portrait) SDL_RenderTexture(renderer, portrait, nullptr, &portraitRect);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &portraitRect);

        //age next to the portrait ony place holder for now need character script
        SDL_FRect ageIconRect = {portraitRect.x + portraitRect.w + 14.f, portraitRect.y, 18.f, 18.f};
        if (gameTurnAmountTexture) SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &ageIconRect);
        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
        TTF_SetTextString(gameFamilyHierarchyDescText, std::to_string(age).c_str(), 0);
        TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
        TTF_DrawRendererText(gameFamilyHierarchyDescText, ageIconRect.x + ageIconRect.w + 6.f, ageIconRect.y + 1.f);
    };

    const char* wifeLabel = popupWifeName.empty() ? (bOffer ? "Bride" : "Former wife") : popupWifeName.c_str();
    drawCharacter(leftFrame, wifeLabel, GetWifePortraitTexture(popupWifeVariant, popupWifeAge), popupWifeAge);    SDL_Texture* groomPortrait = marriageTargetIndex < 0
        ? GetLeaderPortraitTexture() : GetChildPortraitTexture(baby[marriageTargetIndex]);
    const int groomAge = marriageTargetIndex < 0
        ? GetLeaderAge() : GetChildAge(baby[marriageTargetIndex]);
    drawCharacter(rightFrame, GetCharacterName(marriageTargetIndex), groomPortrait, groomAge);
    //TODO: Add the current level of the character. (influence, loyalty, governor)

    //wife trait texture showing
    const float wifeTraitIconSize = 50.f;
    const float wifePortraitX = leftFrame.x + 35.f;
    const float wifePortraitY = leftFrame.y + (leftFrame.h - 172.f) / 2.f;
    const float wifePortraitW = 130.f;

    SDL_FRect wifeTraitRect = {wifePortraitX + wifePortraitW + 14.f, wifePortraitY + wifePortraitW - 9.f, wifeTraitIconSize, wifeTraitIconSize};
    if (SDL_Texture* traitTexture = GetWifeTraitIconFromVariant(popupWifeTraitVariant))
        SDL_RenderTexture(renderer, traitTexture, nullptr, &wifeTraitRect);
    //tooltip when the mouse is on top of Wife Trait Icon
    auto drawWifeTraitTooltip = [&]() {
        const std::vector<WifeTraits>& traitDatabase = GetWifeTraits();//call for the GetWifeTraits database
        if (popupWifeTraitVariant < 1 || popupWifeTraitVariant > (int)traitDatabase.size())return;//verification
        //mouse
        float wifeTraitMouseX, wifeTraitMouseY, wifeTraitLogicX, wifeTraitLogicY;
        SDL_GetMouseState(&wifeTraitMouseX, &wifeTraitMouseY);
        SDL_RenderCoordinatesFromWindow(renderer, wifeTraitMouseX, wifeTraitMouseY, &wifeTraitLogicX, &wifeTraitLogicY);
        SDL_FPoint wifeTraitMousePt = {wifeTraitLogicX, wifeTraitLogicY};
        if (!SDL_PointInRectFloat(&wifeTraitMousePt, &wifeTraitRect))return;

        const WifeTraits &trait = traitDatabase[popupWifeTraitVariant -1];//same order has enum to show the database
        //build stat row
        struct TraitRow {
            SDL_Texture *traitIcon;
            std::string text;
        };
        std::vector<TraitRow>rows;
        auto signedInt = [](int value) {
            return std::string(value > 0 ? "+" : "") + std::to_string(value);
        };
        //multiplier based 1.2 => +20%
        auto pctFromMultiplier = [](float m) {
            int pct = (int)std::round((m - 1.f) * 100.f);
            return std::string(pct > 0 ? "+" : "") + std::to_string(pct) + "%";
        };
        //fraction based 0.20 => +20%
        auto pctFromFraction = [](float f) {
            int pct = (int)std::round(f * 100.f);
            return std::string(pct > 0 ? "+" : "") + std::to_string(pct) + "%";
        };
        //if not base value from database they show in tooltip (from struct WifeTraits )
        //pctFromMultiplier when % to int and signedInt for int
        if (trait.publicOrderModifier != 0)
            rows.push_back({trait.publicOrderModifier > 0 ? gamePublicOrderPositifTexture : gamePublicOrderNegatifTexture,
                signedInt(trait.publicOrderModifier) + " Public Order (husband when governing)"});
        if (trait.pregnantChance != 1.0f)
            rows.push_back({gamePopulationGrowth, pctFromMultiplier(trait.pregnantChance) + " Chance of having children (husband)"});
        if (trait.influenceBonus != 0)
            rows.push_back({hierarchyInfluenceIcon, signedInt(trait.influenceBonus) + " Influence (husband)"});
        if (trait.loyaltyBonus != 0)
            rows.push_back({hierarchyLoyaltyIcon, signedInt(trait.loyaltyBonus) + " Loyalty (husband)"});
        if (trait.commandBonus != 0)
            rows.push_back({gameCharacterCommandIcon, signedInt(trait.commandBonus) + " Command (husband)"});//placeholder icon until a Command icon exists
        if (trait.governanceBonus != 0)
            rows.push_back({gameCharacterGovernanceIcon, signedInt(trait.governanceBonus) + " Governance (husband)"});
        if (trait.zealBonus != 0)
            rows.push_back({gameCharacterZealIcon, signedInt(trait.zealBonus) + " Zeal (husband)"});
        if (trait.illegitimateChance != 1.0f)
            rows.push_back({gamePopulationGrowth, pctFromMultiplier(trait.illegitimateChance) + " Chance of having illegitimate children (husband)"});
        if (trait.factionAllegiance != 0)
            rows.push_back({gameFactionAllegianceIcon, signedInt(trait.factionAllegiance) + " to Faction Allegiance (local region)"});
        if (trait.usurperAllegiance != 0)
            rows.push_back({gameUsurperAllegianceIcon, signedInt(trait.usurperAllegiance) + " to Usurper Allegiance (local region)"});
        if (trait.diplomacyModifier != 0)
            rows.push_back({friendshipDiplomacyIconTexture, std::string(trait.diplomacyModifier > 0 ? "Minor diplomatic bonus towards all other factions (husband)" : "Minor diplomatic penalty towards all other factions (husband)") + " (all factions)"});
        if (trait.corruptionModifier != 0.f)
            rows.push_back({gameCorruptionIcon, pctFromFraction(trait.corruptionModifier) + " Corruption (husband when governing)"});
        if (trait.incomeModifier != 0.f)
            rows.push_back({gameCoinMoneyTexture, pctFromFraction(trait.incomeModifier) + " Income (All) (husband when governing)"});
        if (trait.commerceIncomeModifier != 0.f)
            rows.push_back({gameCoinMoneyTexture, pctFromFraction(trait.commerceIncomeModifier) + " Income (Commerce) (husband when governing)"});
        if (trait.researchRateModifier != 0.f)
            rows.push_back({gameResearchRateIcon, pctFromFraction(trait.researchRateModifier) + " Research Rate (husband)"});
        if (trait.suppliesBonus != 0)
            rows.push_back({gameGoodsStorageUiIcon, signedInt(trait.suppliesBonus) + " Supplies (husband when commanding)"});
        if (trait.siegeHoldoutBonus != 0)
            rows.push_back({gameSiegeHoldoutBonusIcon, signedInt(trait.siegeHoldoutBonus) + " Siege holdout time (double for city-ports) (husband when governing)"});


        //layout
        const float tipW = 430.f;
        const float tipPad = 12.f;
        const float tipTitleH = 34.f;
        const float tipIconSize = 20.f;
        const float tipRowH = 30.f;

        //measure the description
        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)(tipW - tipPad * 2.f));
        TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_ITALIC);
        TTF_SetTextString(gameFamilyHierarchyDescText, trait.desc, 0);
        int tipDescW = 0, tipDescH = 0;
        TTF_GetTextSize(gameFamilyHierarchyDescText, &tipDescW, &tipDescH);

        float tipH = tipTitleH + 12.f + (float)tipDescH + 14.f + (float)rows.size() * tipRowH + tipPad;
        float tipX = wifeTraitLogicX + 20.f;
        float tipY = wifeTraitLogicY + 10.f;
        if (tipX + tipW > 1915.f) tipX = wifeTraitLogicX - tipW - 20.f;
        if (tipY + tipH > 1075.f) tipY = 1075.f - tipH;
        if (tipY < 5.f) tipY = 5.f;

        //background
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_FRect tipBg = {tipX, tipY, tipW, tipH};
        SDL_SetRenderDrawColor(renderer, 12, 10, 8, 245);
        SDL_RenderFillRect(renderer, &tipBg);
        SDL_SetRenderDrawColor(renderer, 95, 95, 95, 255);
        SDL_RenderRect(renderer, &tipBg);

        //title centered
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, trait.name, 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
        int tipNameW = 0, tipNameH = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &tipNameW, &tipNameH);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, tipX + (tipW - tipNameW) / 2.f, tipY + (tipTitleH - tipNameH) / 2.f);

        //separator with small arrows at both ends
        float sepY = tipY + tipTitleH;
        float sepL = tipX + tipPad;
        float sepR = tipX + tipW - tipPad;
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, sepL, sepY, sepR, sepY);
        SDL_RenderLine(renderer, sepL, sepY, sepL + 5.f, sepY - 3.f);
        SDL_RenderLine(renderer, sepL, sepY, sepL + 5.f, sepY + 3.f);
        SDL_RenderLine(renderer, sepR, sepY, sepR - 5.f, sepY - 3.f);
        SDL_RenderLine(renderer, sepR, sepY, sepR - 5.f, sepY + 3.f);

        //description
        float tipLineY = sepY + 12.f;
        TTF_SetTextColor(gameFamilyHierarchyDescText, 232, 215, 150, 255);
        TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + tipPad, tipLineY);
        //reset the shared font/text
        TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_NORMAL);
        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
        tipLineY += (float)tipDescH + 14.f;

        //stat rows
        for (const TraitRow& row : rows) {
            if (row.traitIcon) {
                SDL_FRect rowIconRect = {tipX + tipPad, tipLineY + (tipRowH - tipIconSize) / 2.f, tipIconSize, tipIconSize};
                SDL_RenderTexture(renderer, row.traitIcon, nullptr, &rowIconRect);
            }
            TTF_SetTextString(gameFamilyHierarchyDescText, row.text.c_str(), 0);
            TTF_SetTextColor(gameFamilyHierarchyDescText, 235, 230, 210, 255);
            int rowTextW = 0, rowTextH = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &rowTextW, &rowTextH);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + tipPad + tipIconSize + 8.f, tipLineY + (tipRowH - rowTextH) / 2.f);
            tipLineY += tipRowH;
        }

    };



    //Buttons right under the frames, side by side
    const float buttonW = 240.f, buttonH = 40.f, buttonGap = 6.f;
    const float buttonsY = frameY + frameH + 20.f;
    takeHandButtonRect = {960.f - buttonGap / 2.f - buttonW, buttonsY, buttonW, buttonH};
    turnDownButtonRect = {960.f + buttonGap / 2.f, buttonsY, buttonW, buttonH};
    divorceDoneOkButton = {960.f, buttonsY + buttonH / 2.f, 30.f};

    //Separator bar + message section at the bottom
    //Separator bar under the buttons
    SDL_FRect separatorBar = {backgroundMarriageResultRect.x + 4.f, buttonsY + buttonH + 18.f, backgroundMarriageResultRect.w - 8.f, 8.f};
    SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
    SDL_RenderFillRect(renderer, &separatorBar);
    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderRect(renderer, &separatorBar);

    //Section line that sits under the separator (top of the "Characters marry" area)
    SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
    SDL_RenderLine(renderer, backgroundMarriageResultRect.x + 4.f, separatorBar.y + separatorBar.h + 6.f,
                             backgroundMarriageResultRect.x + backgroundMarriageResultRect.w - 4.f, separatorBar.y + separatorBar.h + 6.f);

    //Characters marry box icon + label
    SDL_FRect actionBox = {960.f - 240.f, separatorBar.y + separatorBar.h + 16.f, 240.f, 62.f};
    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 255);
    SDL_RenderFillRect(renderer, &actionBox);
    SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
    SDL_RenderRect(renderer, &actionBox);

    SDL_FRect actionIconRect = {actionBox.x + 10.f, actionBox.y + (actionBox.h - 24.f) / 2.f, 24.f, 24.f};
    if (hierarchyFindWifeIcon) SDL_RenderTexture(renderer, hierarchyFindWifeIcon, nullptr, &actionIconRect);

    const char* actionStr = bOffer ? "Characters marry" : "Characters divorce";
    TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
    TTF_SetTextString(gameFamilyHierarchySousTitleText, actionStr, 0);
    TTF_SetTextColor(gameFamilyHierarchySousTitleText, 240, 240, 240, 255);
    int actionW = 0, actionH = 0;
    TTF_GetTextSize(gameFamilyHierarchySousTitleText, &actionW, &actionH);
    TTF_DrawRendererText(gameFamilyHierarchySousTitleText, actionIconRect.x + actionIconRect.w + 10.f, actionBox.y + (actionBox.h - actionH) / 2.f);

    //Divider line then the message at the very bottom
    float messageLineY = actionBox.y + actionBox.h + 16.f;
    SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
    SDL_RenderLine(renderer, backgroundMarriageResultRect.x + 4.f, messageLineY, backgroundMarriageResultRect.x + backgroundMarriageResultRect.w - 4.f, messageLineY);

    const char* messageStr = bOffer ? "This bride seems suitable! Will you take her hand?": "For good or ill, this marriage has been dissolved.";
    TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
    TTF_SetTextString(gameFamilyHierarchySousTitleText, messageStr, 0);
    TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
    TTF_DrawRendererText(gameFamilyHierarchySousTitleText, backgroundMarriageResultRect.x + 30.f, messageLineY + 14.f);

    if (!bOffer) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        RenderBoutonCercle(divorceDoneOkButton, nullptr, gameMakeDealTexture, 0, 0, 0);
        drawWifeTraitTooltip();//to render the wife trait tooltip with mouse
        return;
    }

    float mx, my, lx, ly;
    SDL_GetMouseState(&mx, &my);
    SDL_RenderCoordinatesFromWindow(renderer, mx, my, &lx, &ly);
    SDL_FPoint mouse = {lx, ly};

    auto drawButton = [&](const SDL_FRect& rect, const char* label) {
        bool hovered = SDL_PointInRectFloat(&mouse, &rect);
        SDL_SetRenderDrawColor(renderer, 0, hovered ? 60 : 0, hovered ? 220 : 100, 255);
        SDL_RenderFillRect(renderer, &rect);
        SDL_SetRenderDrawColor(renderer, 80, 150, 255, 255);
        SDL_RenderRect(renderer, &rect);
        centered(label, rect.x + rect.w / 2.f, rect.y + rect.h / 2.f);
    };
    drawButton(takeHandButtonRect, "Take her hand");
    drawButton(turnDownButtonRect, "Turn her down");
    drawWifeTraitTooltip();
}


    //makes a UI verification for the player if TryArrangeMarriage is true
    void arrangeBrokeMarriageUiVerification() {
        if (marriagePopup == MarriagePopup::None) return;

        // accept check for both seeking and break up marriage
        if (bPlayerConfirmSeekingWifeBrokeUp) {
            if (marriagePopup == MarriagePopup::SeekWife) {
                //the cost is paid as soon as the player accepts to seek a wife
                if (!player.SpendGold(wifeMarriageCost)) {
                    SDL_Log("Not enough gold to seek a wife! Need: %d", wifeMarriageCost);
                    marriagePopup = MarriagePopup::None;
                    bPlayerConfirmSeekingWifeBrokeUp = false;
                    return;
                }
                RollWifePortraitVariant();
                RollWifeTraitVariant();
                marriagePopup = MarriagePopup::BrideOffer;
            } else {
                if (marriageTargetIndex < 0) {
                    popupWifeVariant = wifeVariantTextureIndex;
                    popupWifeAge = GetWifeAge();
                    popupWifeName = wifeName;
                    popupWifeTraitVariant = wifeTraitVariantIndex;
                } else {
                    FamilyChild& child = baby[marriageTargetIndex];
                    popupWifeVariant = child.spouseVariant;
                    popupWifeAge = GetSpouseAge(child);
                    popupWifeName = child.spouseName;
                    popupWifeTraitVariant = child.spouseTraitVariant;
                }
                BreakUpMarriage(marriageTargetIndex);
                marriagePopup = MarriagePopup::DivorceDone;
            }
            bPlayerConfirmSeekingWifeBrokeUp = false;
        }

        // darken the background
        SDL_FRect darkRect = {0.f, 0.f, 1920.f, 1080.f};
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
        SDL_RenderFillRect(renderer, &darkRect);

        if (marriagePopup == MarriagePopup::BrideOffer || marriagePopup == MarriagePopup::DivorceDone) {
            RenderMarriageResultPanel();
            return;
        }

        // popup panel
        SDL_FRect popupRect = {675.f, 380.f, 570.f, 310.f};
        SDL_Texture* panel = knightBuildingConstructionBackgroundUITexture;
        if (player.faction == FactionZone::Viking) panel = vikingBuildingConstructionBackgroundUITexture;
        if (player.faction == FactionZone::Samurai) panel = samuraiBuildingConstructionBackgroundUITexture;
        Render9GridTextureTiled(panel, popupRect, player.faction == FactionZone::Knight ? 12.f : 16.f, 2.f, 255);

        // question
        std::string question = marriagePopup == MarriagePopup::SeekWife
            ? "Are you sure you want to seek a wife for " + std::string(GetCharacterName(marriageTargetIndex)) + "?"
            : "Are you sure you want to end the marriage of " + std::string(GetCharacterName(marriageTargetIndex)) + "?";
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 420);
        TTF_SetFontWrapAlignment(gameFamilyHierarchySousTitleFont, TTF_HORIZONTAL_ALIGN_CENTER);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, question.c_str(), 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
        int w = 0, h = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &w, &h);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText,
            popupRect.x + (popupRect.w - w) / 2.f, popupRect.y + (popupRect.h - h) / 2.f);
        TTF_SetFontWrapAlignment(gameFamilyHierarchySousTitleFont, TTF_HORIZONTAL_ALIGN_LEFT);
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);

        // accept / cancel buttons
        confirmSeekingWifeBrokeUpButton = {922.f, 692.f, 30.f};
        cancelSeekingWifeBrokeUpButton  = {998.f, 692.f, 30.f};
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        RenderBoutonCercle(confirmSeekingWifeBrokeUpButton, nullptr, gameMakeDealTexture, 0, 0, 0);
        RenderBoutonCercle(cancelSeekingWifeBrokeUpButton, nullptr, gameQuitDealTexture, 0, 0, 0);
    }
    //break up marriage
    void BreakUpMarriage(int target = -1) {
        if (target >= 0) {
            FamilyChild& child = baby[target];
            child.spouseVariant = 0;
            child.spouseTraitVariant = 0;
            child.spouseName.clear();
            child.spouseStats = CharactersStats();
            child.bSpousePregnant = false;
            child.spousePregnancyTurns = 0;
            selectedFamilyCharacter = FamilyHierarchyUIType::BabyChild;
            selectedBabyIndex = target;
            return;
        }
        wifeVariantTextureIndex = 0;
        wifeTraitVariantIndex = 0;//remove the trait variant
        wifeName.clear();//save space vector
        wifeStats = CharactersStats();
        bWifeIsPregnant = false;
        pregnancyTurnsRemaining = 0;
        selectedFamilyCharacter = FamilyHierarchyUIType::Leader;
    }

    //function that verify if married or if already pregnant, each turn there will be a chance for the wife to be pregnant with baby
    bool WifeCanBePregnant() {
        return HasAlreadyWife() && !bWifeIsPregnant; //already has a wife and is not pregnant yet
    }
    //each turn, the wife has a chance to be pregnant around ~20% and some character trait (wife) will could increase this chance or reduce this chance amount.
    bool PregnancyRandomizer() {
        int baseChance = pregnancyBaseChance;
        //TODO: TRAIT CWOMEN CAN INCREASE THE CHANCE OR REDUCE IT
        baseChance = std::clamp(baseChance, 0, pregnancyChanceOutOf);

        int roll = (int)SDL_rand(pregnancyChanceOutOf);//roll a number between 1 and 10
        return roll < baseChance;
    }
    void StartPregnancy() {
        bWifeIsPregnant = true;
        pregnancyTurnsRemaining = pregnancyDurationTurns;
        SDL_Log("The wife is pregnant baby in %d turns", pregnancyTurnsRemaining);
    }
    //BABY BORN natural, adopted, bastard
    void OnBabyBorn(int parentIndex = -1) {
        if (parentIndex <0) {
            bWifeIsPregnant = false;
            pregnancyTurnsRemaining = 0;
        }
        FamilyChild newBaby;
        newBaby.parentIndex = parentIndex;
        newBaby.bMale = (SDL_rand(2) == 0);//1 chance out of 2 to be a male or a female
        newBaby.bIsBastard = (SDL_rand(10) == 0);// 1 chance out of 10.
        newBaby.babyName = GenerateName(player.faction, newBaby.bMale, false);
        newBaby.stats.spawnTurn = currentTurn + 1;
        newBaby.stats.spawnAge = 0;
        newBaby.stats.RefreshAge(currentTurn + 1);
        //when a baby is born it gets its own random stats command governance and zeal.
        newBaby.noblePortraitVariant = 1 + (int)SDL_rand(3);
        newBaby.stats.influence = 1 + (int)SDL_rand(5);
        newBaby.stats.loyalty = 1+ (int)SDL_rand(10);
        newBaby.stats.command = 1 + (int)SDL_rand(6);
        newBaby.stats.governance = 1 + (int)SDL_rand(6);
        newBaby.stats.zeal = 1 + (int)SDL_rand(6);

        baby.push_back(newBaby);
        SDL_Log("A baby is born: %s", newBaby.babyName.c_str());
        //TODO ADD A CHANCE FOR THE BABY TO BE A BASTARD
    }

    //TO call at the end of each turn to decrease the turn amount.
    void ProcessPregnancyEachTurn() {
        //character has no wife return
        if (!HasAlreadyWife() || leaderStats.bCharacterDead || wifeStats.bCharacterDead) {
            bWifeIsPregnant = false;
            pregnancyTurnsRemaining = 0;
            return;
        }
        //already pregnant
        if (bWifeIsPregnant) {
            pregnancyTurnsRemaining --;
            SDL_Log("Pregnancy: %d turn(s) remaining", pregnancyTurnsRemaining);
            if (pregnancyTurnsRemaining <= 0) OnBabyBorn();//when no longer turn remainings calls the OnBabyBorn
            return;
        }
        //not pregnant yet but has a wife
        if (WifeCanBePregnant() && PregnancyRandomizer()) {
            StartPregnancy();
        }
    }
    //for the noble and wife
     void ProcessNoblePregnancies() {
        const int count = (int)baby.size();
        for (int i = 0; i < count; i++) {
            if (baby[i].spouseVariant < 1 || baby[i].stats.bCharacterDead || baby[i].spouseStats.bCharacterDead) continue;
            if (baby[i].bSpousePregnant) {
                if (--baby[i].spousePregnancyTurns <= 0) {
                    baby[i].bSpousePregnant = false;
                    OnBabyBorn(i); //may reallocate baby
                }
            } else if (PregnancyRandomizer()) {
                baby[i].bSpousePregnant = true;
                baby[i].spousePregnancyTurns = pregnancyDurationTurns;
            }
        }
    }

    //dead options Die of old age
    bool RollDeathOfOldAge(CharactersStats &characterStats) {
        if (characterStats.bCharacterDead)return false;//if already dead return
        characterStats.RefreshAge(currentTurn);
        if (characterStats.age < 50)return false;//minimum 50 to start dying slowly

        float dieChance = (characterStats.age - 49) * 0.01f;//1 % chance per age increase
        if (SDL_randf() >= dieChance)return false;
        //if true
        characterStats.bCharacterDead = true;
        return true;
    }
      // Declared heir, then the ruler's legitimate sons (oldest), then any other male
    //so if no heir the older gets it anyway
    int FindSuccessorIndex() {
        int best = -1, bestScore = -1;
        for (int i = 0; i < (int)baby.size(); i++) {
            FamilyChild& c = baby[i];
            if (i == rulerIndex || !c.bMale || c.stats.bCharacterDead) continue;
            int score = GetChildAge(c);
            if (!c.bIsBastard) score += 1000;
            if (c.parentIndex == rulerIndex) score += 2000;
            if (c.bIsHeir) score += 10000;
            if (score > bestScore) { bestScore = score; best = i; }
        }
        return best;
    }

    // Only changes WHO rules. Nothing is moved or removed.
    void ProcessSuccession() {
        int next = FindSuccessorIndex();

        // no man left a cousin is adopted into the first row
        //In Future Adopte new character instead of a random cousin comming
        if (next < 0) {
            FamilyChild cousin;
            cousin.bIsAdopted = true;
            cousin.babyName = GenerateName(player.faction, true, false);
            cousin.noblePortraitVariant = 1 + (int)SDL_rand(3);
            cousin.stats.spawnAge = 20 + (int)SDL_rand(21);
            cousin.stats.spawnTurn = currentTurn;
            cousin.stats.command = 1 + (int)SDL_rand(6);
            cousin.stats.governance = 1 + (int)SDL_rand(6);
            cousin.stats.zeal = 1 + (int)SDL_rand(6);
            cousin.stats.RefreshAge(currentTurn);
            baby.push_back(cousin);
            next = (int)baby.size() - 1;
        }


        for (FamilyChild& child : baby) child.bIsHeir = false;
        rulerIndex = next;
        if (baby[next].stats.influence <= 0) baby[next].stats.influence = 1 + (int)SDL_rand(5);
        heirConfirmIndex = -1;
        SDL_Log("%s takes the throne", baby[next].babyName.c_str());
    }

    //called each turn
    void ProcessCharacterDieChance() {
        if (RollDeathOfOldAge(leaderStats)) SDL_Log("%s died", GetLeaderName());
        if (HasAlreadyWife() && RollDeathOfOldAge(wifeStats)) SDL_Log("%s died", wifeName.c_str());
        for (int i = 0; i < (int)baby.size(); i++) {
            if (RollDeathOfOldAge(baby[i].stats)) SDL_Log("%s died", baby[i].babyName.c_str());
            if (HasSpouse(i) && RollDeathOfOldAge(baby[i].spouseStats))
                SDL_Log("%s died", baby[i].spouseName.c_str());
        }
        const bool bRulerDead = rulerIndex < 0 ? leaderStats.bCharacterDead
                                               : baby[rulerIndex].stats.bCharacterDead;
        if (bRulerDead) ProcessSuccession();
    }

    void ProcessNobleTraits() {
        for (FamilyChild& child : baby)
            if (child.bMale && !child.stats.bCharacterDead && IsNoble(child))
                RollStartingMaleTraits(child.stats);
    }

    void RenderConfirmPopup() {
        const bool bHeir = heirConfirmIndex >= 0 && heirConfirmIndex < (int)baby.size();
        const bool bOffice = officeConfirmOffice >= 0 && officeConfirmIndex >= 0
            && officeConfirmIndex < (int)baby.size();

        if (!bFamilyHierarchyInfoPopup || (!bHeir && !bOffice)) {
            // popup closed: free the grey copy
            if (heirGreySnapshot) {
                SDL_DestroyTexture(heirGreySnapshot);
                heirGreySnapshot = nullptr;
            }
            return;
        }

        // build the grey family tree only once
        if (!heirGreySnapshot) {
            SDL_Texture* snapshot = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_TARGET, 1920, 1080);
            if (snapshot) {
                SDL_Texture* previousTarget = SDL_GetRenderTarget(renderer);
                SDL_SetRenderTarget(renderer, snapshot);
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
                SDL_RenderClear(renderer);
                RenderFamilyHierarchyInfoPopup();
                SDL_SetRenderTarget(renderer, previousTarget);

                heirGreySnapshot = GetGrayscaleTexture(snapshot);
                grayscaleCache.erase(snapshot);
                if (heirGreySnapshot != snapshot) SDL_DestroyTexture(snapshot);
            }
        }

        SDL_FRect screen = {0.f, 0.f, 1920.f, 1080.f};
        if (heirGreySnapshot) SDL_RenderTexture(renderer, heirGreySnapshot, nullptr, &screen);

        // panel
        SDL_FRect popupRect = {675.f, 380.f, 570.f, 310.f};
        SDL_Texture* panel = knightBuildingConstructionBackgroundUITexture;
        if (player.faction == FactionZone::Viking) panel = vikingBuildingConstructionBackgroundUITexture;
        if (player.faction == FactionZone::Samurai) panel = samuraiBuildingConstructionBackgroundUITexture;
        Render9GridTextureTiled(panel, popupRect, player.faction == FactionZone::Knight ? 12.f : 16.f, 2.f, 255);

        // question
        std::string question = bHeir
            ? "Are you sure you want to declare " + std::string(GetCharacterName(heirConfirmIndex)) + " your heir?"
            : "A character already occupies this post. Do you want to assign the selected character to it?";
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 420);
        TTF_SetFontWrapAlignment(gameFamilyHierarchySousTitleFont, TTF_HORIZONTAL_ALIGN_CENTER);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, question.c_str(), 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
        int w = 0, h = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &w, &h);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText,
            popupRect.x + (popupRect.w - w) / 2.f, popupRect.y + (popupRect.h - h) / 2.f);
        TTF_SetFontWrapAlignment(gameFamilyHierarchySousTitleFont, TTF_HORIZONTAL_ALIGN_LEFT);
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);

        // accept / cancel buttons (same position for both popups)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        RenderBoutonCercle(confirmHeirButton, nullptr, gameMakeDealTexture, 0, 0, 0);
        RenderBoutonCercle(cancelHeirButton, nullptr, gameQuitDealTexture, 0, 0, 0);
    }

private:
    /*
     *function to make the texture gray once a character dies.
     */
    std::unordered_map<SDL_Texture *, SDL_Texture *> grayscaleCache;

    SDL_Texture *GetGrayscaleTexture(SDL_Texture *source) {
        if (!source) return nullptr;
        auto it = grayscaleCache.find(source);
        if (it != grayscaleCache.end()) return it->second;
        //to get texture size
        float width = 0.f, height = 0.f;
        SDL_GetTextureSize(source, &width, &height);
        SDL_Texture *target = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_TARGET, (int) width, (int) height);
        if (!target) return source;

        //draw the color texture offscreen
        SDL_Texture *previousTarget = SDL_GetRenderTarget(renderer);
        SDL_BlendMode previousBlend = SDL_BLENDMODE_BLEND;
        SDL_GetTextureBlendMode(source, &previousBlend);

        SDL_SetRenderTarget(renderer, target);
        SDL_SetTextureBlendMode(source, SDL_BLENDMODE_NONE);
        SDL_RenderTexture(renderer, source, nullptr, nullptr);
        SDL_Surface *pixels = SDL_RenderReadPixels(renderer, nullptr);
        SDL_SetTextureBlendMode(source, previousBlend);
        SDL_SetRenderTarget(renderer, previousTarget);
        SDL_DestroyTexture(target);
        if (!pixels) return source;

        SDL_Surface *rgba = SDL_ConvertSurface(pixels, SDL_PIXELFORMAT_RGBA32);
        SDL_DestroySurface(pixels);
        if (!rgba) return source;

        for (int y = 0; y < rgba->h; y++) {
            Uint8 *p = static_cast<Uint8 *>(rgba->pixels) + y * rgba->pitch;
            for (int x = 0; x < rgba->w; x++, p += 4) {
                Uint8 gray = (Uint8) ((p[0] * 299 + p[1] * 587 + p[2] * 114) / 1000);
                p[0] = p[1] = p[2] = gray;
            }
        }

        SDL_Texture *result = SDL_CreateTextureFromSurface(renderer, rgba);
        SDL_DestroySurface(rgba);
        if (!result) return source;

        SDL_ScaleMode scaleMode;
        if (SDL_GetTextureScaleMode(source, &scaleMode)) SDL_SetTextureScaleMode(result, scaleMode);

        grayscaleCache[source] = result;
        return result;
    }
    //for who to change the portrait
    SDL_Texture *DeadPortraitFor(SDL_Texture *texture, bool bDead) {
        return bDead ? GetGrayscaleTexture(texture) : texture;
    }


    //Portrait of the current player leader based on faction
    SDL_Texture *GetLeaderPortraitTexture() {
        const AgeStage stage = GetAgeStage(GetLeaderAge());
        const bool bOld = stage == AgeStage::OldAdult;

        SDL_Texture *texture = nullptr;
        switch (player.faction) {
            case FactionZone::Knight: texture = bOld ? kingKnightStartOldPortraitTexture : kingKnightStartYoungPortraitTexture;
                break;
            case FactionZone::Viking: texture = bOld ? jarlVikingStartOldPortraitTexture : jarlVikingStartYoungPortraitTexture;
                break;
            case FactionZone::Samurai: texture = bOld ? daimyoSamuraiStartOldPortraitTexture : daimyoSamuraiStartYoungPortraitTexture;
                break;
            default: break;
        }
        return texture ? texture : knightMaleLeaderVariant1CharacterPortraitTexture;
    }
    SDL_Texture *GetRulerPortraitTexture() {
        if (rulerIndex < 0) return GetLeaderPortraitTexture();
        FamilyChild& ruler = baby[rulerIndex];
        const AgeStage stage = GetAgeStage(GetChildAge(ruler));
        if (stage == AgeStage::Baby || stage == AgeStage::Young) return GetChildPortraitTexture(ruler);
        return GetNoblePortraitTexture(ruler.noblePortraitVariant, true, stage == AgeStage::OldAdult);
    }

    //Portrait of a random wife when ask for marriage
    SDL_Texture *GetWifePortraitTexture(int variant = -1, int age = -1) {
        if (variant == -1) variant = wifeVariantTextureIndex;
        if (variant < 1) return nullptr;
        if (age < 0) age = GetWifeAge();
        const int i = std::clamp(variant, 1, 3) - 1;

        SDL_Texture *youngWifeVariants[3] = {nullptr, nullptr, nullptr};
        SDL_Texture *oldWifeVariants[3] = {nullptr, nullptr, nullptr};

        switch (player.faction) {
            case FactionZone::Knight:
                youngWifeVariants[0] = knightFemaleVariant1CharacterPortraitTexture;
                youngWifeVariants[1] = knightFemaleVariant2CharacterPortraitTexture;
                youngWifeVariants[2] = knightFemaleVariant3CharacterPortraitTexture;
                oldWifeVariants[0] = knightFemaleOldVariant1CharacterPortraitTexture;
                oldWifeVariants[1] = knightFemaleOldVariant2CharacterPortraitTexture;
                oldWifeVariants[2] = knightFemaleOldVariant3CharacterPortraitTexture;
                break;
            case FactionZone::Viking:
                youngWifeVariants[0] = vikingFemaleVariant1CharacterPortraitTexture;
                youngWifeVariants[1] = vikingFemaleVariant2CharacterPortraitTexture;
                youngWifeVariants[2] = vikingFemaleVariant3CharacterPortraitTexture;
                oldWifeVariants[0] = vikingFemaleOldVariant1CharacterPortraitTexture;
                oldWifeVariants[1] = vikingFemaleOldVariant2CharacterPortraitTexture;
                oldWifeVariants[2] = vikingFemaleOldVariant3CharacterPortraitTexture;
                break;
            case FactionZone::Samurai:
                youngWifeVariants[0] = samuraiFemaleVariant1CharacterPortraitTexture;
                youngWifeVariants[1] = samuraiFemaleVariant2CharacterPortraitTexture;
                youngWifeVariants[2] = samuraiFemaleVariant3CharacterPortraitTexture;
                oldWifeVariants[0] = samuraiFemaleOldVariant1CharacterPortraitTexture;
                oldWifeVariants[1] = samuraiFemaleOldVariant2CharacterPortraitTexture;
                oldWifeVariants[2] = samuraiFemaleOldVariant3CharacterPortraitTexture;
                break;
            default: break;
        }

        const bool bOld = GetAgeStage(age) == AgeStage::OldAdult;
        SDL_Texture *texture = bOld ? oldWifeVariants[i] : youngWifeVariants[i];
        if (!texture) texture = youngWifeVariants[0]; //first young variant of the same faction
        return texture ? texture : knightFemaleVariant1CharacterPortraitTexture;
    }

    SDL_Texture *GetNoWifeTexture() {
        switch (player.faction) {
            case FactionZone::Knight: return noKnightWifeTexture;
            case FactionZone::Viking: return noVikingWifeTexture;
            case FactionZone::Samurai: return noSamuraiWifeTexture;
            default: return nullptr;
        }
    }

    //Portrait of the baby
    SDL_Texture *GetBabyPortraitTexture() {
        switch (player.faction) {
            case FactionZone::Knight: return knightBabyCharacterPortraitTexture;
            case FactionZone::Viking: return vikingBabyCharacterPortraitTexture;
            case FactionZone::Samurai: return samuraiBabyCharacterPortraitTexture;
            default: return nullptr;
        }
    }
    //children portraits follow their stage (baby to young to adult)
    SDL_Texture *GetChildPortraitTexture(FamilyChild &child) {
        const int age = GetChildAge(child);
        const AgeStage stage = GetAgeStage(age);

        if (stage == AgeStage::Baby) return GetBabyPortraitTexture();
        if (stage == AgeStage::Young) return GetYoungPortraitTexture(child.bMale);

        // Adult / OldAdult
        if (child.bMale)
            return GetNoblePortraitTexture(child.noblePortraitVariant, false, stage == AgeStage::OldAdult);

        return GetWifePortraitTexture(child.noblePortraitVariant, age);// women textures
    }
    //portrait of the young to do after
    SDL_Texture *GetYoungPortraitTexture(bool bYoungIsMale) {
        switch (player.faction) {
            case FactionZone::Knight: return bYoungIsMale ? knightYoungMaleCharacterPortraitTexture : knightYoungFemaleCharacterPortraitTexture;
            case FactionZone::Viking: return bYoungIsMale ? vikingYoungMaleCharacterPortraitTexture : vikingYoungFemaleCharacterPortraitTexture;
            case FactionZone::Samurai: return bYoungIsMale ? samuraiYoungMaleCharacterPortraitTexture : samuraiYoungFemaleCharacterPortraitTexture;
            default: return nullptr;
        }
    }
    //portrait of the young general variants && old general variants when old. only male ...females become female variants in wife portrait
    SDL_Texture *GetNoblePortraitTexture(int variant = -1, bool bNobleIsLeader = false, bool bOld = false) {
        if (variant == -1) variant = nobleVariantTextureIndex;
        if (variant < 1) return nullptr;
        const int i = std::clamp(variant, 1, 3) - 1;

        SDL_Texture *youngVariants[3] = {nullptr, nullptr, nullptr};
        SDL_Texture *oldVariants[3] = {nullptr, nullptr, nullptr};

        switch (player.faction) {
            case FactionZone::Knight:
                if (bNobleIsLeader) {
                    //only male can be leader
                    youngVariants[0] = knightMaleLeaderVariant1CharacterPortraitTexture;
                    youngVariants[1] = knightMaleLeaderVariant2CharacterPortraitTexture;
                    youngVariants[2] = knightMaleLeaderVariant3CharacterPortraitTexture;
                    oldVariants[0] = knightMaleLeaderOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = knightMaleLeaderOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = knightMaleLeaderOldVariant3CharacterPortraitTexture;
                } else {
                    youngVariants[0] = knightMaleVariant1CharacterPortraitTexture;
                    youngVariants[1] = knightMaleVariant2CharacterPortraitTexture;
                    youngVariants[2] = knightMaleVariant3CharacterPortraitTexture;
                    oldVariants[0] = knightMaleOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = knightMaleOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = knightMaleOldVariant3CharacterPortraitTexture;
                }
                break;
            case FactionZone::Viking:
                if (bNobleIsLeader) {
                    youngVariants[0] = vikingMaleLeaderVariant1CharacterPortraitTexture;
                    youngVariants[1] = vikingMaleLeaderVariant2CharacterPortraitTexture;
                    youngVariants[2] = vikingMaleLeaderVariant3CharacterPortraitTexture;
                    oldVariants[0] = vikingMaleLeaderOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = vikingMaleLeaderOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = vikingMaleLeaderOldVariant3CharacterPortraitTexture;
                } else {
                    youngVariants[0] = vikingMaleVariant1CharacterPortraitTexture;
                    youngVariants[1] = vikingMaleVariant2CharacterPortraitTexture;
                    youngVariants[2] = vikingMaleVariant3CharacterPortraitTexture;
                    oldVariants[0] = vikingMaleOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = vikingMaleOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = vikingMaleOldVariant3CharacterPortraitTexture;
                }
                break;
            case FactionZone::Samurai:
                if (bNobleIsLeader) {
                    youngVariants[0] = samuraiMaleLeaderVariant1CharacterPortraitTexture;
                    youngVariants[1] = samuraiMaleLeaderVariant2CharacterPortraitTexture;
                    youngVariants[2] = samuraiMaleLeaderVariant3CharacterPortraitTexture;
                    oldVariants[0] = samuraiMaleLeaderOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = samuraiMaleLeaderOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = samuraiMaleLeaderOldVariant3CharacterPortraitTexture;
                } else {
                    youngVariants[0] = samuraiMaleVariant1CharacterPortraitTexture;
                    youngVariants[1] = samuraiMaleVariant2CharacterPortraitTexture;
                    youngVariants[2] = samuraiMaleVariant3CharacterPortraitTexture;
                    oldVariants[0] = samuraiMaleOldVariant1CharacterPortraitTexture;
                    oldVariants[1] = samuraiMaleOldVariant2CharacterPortraitTexture;
                    oldVariants[2] = samuraiMaleOldVariant3CharacterPortraitTexture;
                }
                break;
            default: break;
        }

        SDL_Texture *texture = bOld ? oldVariants[i] : youngVariants[i];
        if (!texture) texture = youngVariants[i]; // old texture missing
        if (!texture) texture = youngVariants[0]; // first young variant of the same faction
        if (texture) return texture;

        return bNobleIsLeader? knightMaleLeaderVariant1CharacterPortraitTexture: knightMaleVariant1CharacterPortraitTexture;
    }
    //where it draw the babies to adult ..
    void DrawFamilyNoble(int parentIndex, float parentCenterX, float parentBarY, float plateWidth, bool bShowPlates) {
        const std::vector<int> kids = GetChildrenOf(parentIndex);
        if (kids.empty()) return;

        const float z = familyTreeZoom;
        const float cardW = 62.f * z, cardH = 82.f * z;
        const float innerGap = 14.f * z, buttonSize = 34.f * z;
        const float coupleW = cardW * 2.f + innerGap * 2.f + buttonSize;
        const float unitGap = 40.f * z;
        const float line = std::max(1.f, std::round(2.f * z));
        const float barY = std::round(parentBarY + 28.f * z);
        const float topY = barY + 40.f * z;
        const float plateH = 20.f;
//draw the line between leader and its children
        auto fillLine = [&](float x, float y, float w, float h, SDL_Color lineColor = {170, 170, 170, 255}) {
            SDL_SetRenderDrawColor(renderer, lineColor.r, lineColor.g, lineColor.b, lineColor.a);
            SDL_FRect r = {x, y, w, h};
            SDL_RenderFillRect(renderer, &r);
        };
        auto drawCard = [&](const SDL_FRect& card, SDL_Texture* portrait) {
            if (portrait) SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
            else SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
            SDL_RenderFillRect(renderer, &card);
            if (portrait) SDL_RenderTexture(renderer, portrait, nullptr, &card);
            SDL_SetRenderDrawColor(renderer, 110, 120, 150, 255);
            SDL_RenderRect(renderer, &card);
        };
        auto drawPlate = [&](float centerX, const std::string& name) {
            SDL_FRect plate = {centerX - plateWidth / 2.f, topY + cardH + 2.f, plateWidth, plateH};
            if (bShowPlates) {
                SDL_SetRenderDrawColor(renderer, 25, 25, 25, 240);
                SDL_RenderFillRect(renderer, &plate);
                SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
                SDL_RenderRect(renderer, &plate);
            }
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            TTF_SetTextString(gameFamilyHierarchyDescText, name.c_str(), 0);
            TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
            int w = 0, h = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &w, &h);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, plate.x + (plate.w - w) / 2.f, plate.y + (plate.h - h) / 2.f);
        };

        //position of each couple, leaving room for their own children
        float x = parentCenterX - GetFamilyRowWidth(parentIndex, coupleW, unitGap) / 2.f;
        std::vector<float> coupleXs;
        for (int i : kids) {
            const float unitW = std::max(coupleW, GetFamilyRowWidth(i, coupleW, unitGap));
            coupleXs.push_back(x + (unitW - coupleW) / 2.f);
            x += unitW + unitGap;
        }

        //lines from the parents to each child
        const float stemX = std::round(parentCenterX - line / 2.f);
        const float arrowH = std::round(7.f * z);
        const float arrowHalfW = 5.f * z;
        const float tipY = std::round(topY - 6.f * z);//small gap above the card to put an arrow down

        //pass 0 = bastards, pass 1 = legitimate, so shared parts end up grey
        for (int pass = 0; pass < 2; pass++) {
            const bool bDrawBastards = (pass == 0);
            for (int k = 0; k < (int)kids.size(); k++) {
                const FamilyChild& child = baby[kids[k]];
                if (child.bIsBastard != bDrawBastards) continue;

                const SDL_Color color = bDrawBastards ? SDL_Color{220, 40, 40, 255}
                : SDL_Color{170, 170, 170, 255};
                const float childCenterX = coupleXs[k] + (child.bMale ? cardW / 2.f : coupleW - cardW / 2.f);
                const float dropX = std::round(childCenterX - line / 2.f);

                fillLine(stemX, parentBarY, line, barY - parentBarY, color);// down from parents
                fillLine(std::min(stemX, dropX), barY, std::fabs(dropX - stemX) + line, line, color);// across
                fillLine(dropX, barY, line, tipY - arrowH - barY, color);// down to child

                //arrow head, one pixel row at a time
                for (float dy = 0.f; dy < arrowH; dy += 1.f) {
                    const float halfW = arrowHalfW * (1.f - dy / arrowH);
                    fillLine(dropX + line / 2.f - halfW, tipY - arrowH + dy, halfW * 2.f, 1.f, color);
                }
            }
        }
        for (int k = 0; k < (int)kids.size(); k++) {
            const int i = kids[k];
            FamilyChild& child = baby[i];
            const float coupleX = coupleXs[k];
            const float cardX = child.bMale ? coupleX : coupleX + coupleW - cardW;
            const float spouseX = child.bMale ? coupleX + coupleW - cardW : coupleX;
            const bool bMarried = child.spouseVariant >= 1;

            SDL_FRect card = {cardX, topY, cardW, cardH};
            SDL_FRect spouse = {spouseX, topY, cardW, cardH};
            drawCard(card, DeadPortraitFor(i == rulerIndex ? GetRulerPortraitTexture() : GetChildPortraitTexture(child),
                                           child.stats.bCharacterDead));
            if (i == rulerIndex) { // gold frame around the current king
                SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);
                SDL_FRect ring = {card.x - 4.f, card.y - 4.f, card.w + 8.f, card.h + 8.f};
                SDL_RenderRect(renderer, &ring);
            }
            drawCard(spouse, bMarried
                ? DeadPortraitFor(GetWifePortraitTexture(child.spouseVariant, GetSpouseAge(child)), child.spouseStats.bCharacterDead)
                : nullptr);
            babyCardRects[i] = card;
            drawPlate(cardX + cardW / 2.f, child.babyName);
            if (bMarried) {
                nobleSpouseCardRects[i] = spouse;
                drawPlate(spouseX + cardW / 2.f, child.spouseName);
            }
            //heir crown on the top left of the card
            if (child.bIsHeir && !child.stats.bCharacterDead && hierarchyHeirIcon) {
                const float crownSize = 24.f * z;
                SDL_FRect crownRect = {card.x - 1.f * z, card.y - 1.f * z, crownSize, crownSize};
                SDL_RenderTexture(renderer, hierarchyHeirIcon, nullptr, &crownRect);
            }
            //office badge, top left inside the card
            const int office = GetOfficeOf(i);
            if (office >= 0) {
                if (SDL_Texture* icon = GetOfficeIcon(office)) {
                    const float badgeSize = 22.f * z;
                    SDL_FRect badgeRect = {card.x + 2.f * z, card.y + 2.f * z, badgeSize, badgeSize};
                    SDL_RenderTexture(renderer, icon, nullptr, &badgeRect);
                }
            }
            if (child.bMale && IsNoble(child) && !child.stats.bCharacterDead) {
                SDL_FRect button = {coupleX + cardW + innerGap, topY + (cardH - buttonSize) / 2.f, buttonSize, buttonSize};
                SDL_RenderTexture(renderer, bMarried ? hierarchyBreakUpWifeIcon : hierarchyFindWifeIcon, nullptr, &button);
                nobleMarryButtonRects[i] = button;
            }

            const float coupleBarY = std::round(topY + cardH + 2.f + plateH + 6.f * z);
            fillLine(coupleX, coupleBarY, coupleW, line);
            DrawFamilyNoble(i, coupleX + coupleW / 2.f, coupleBarY, plateWidth, bShowPlates);
        }
    }
//Draws the tree inside the viewport with pan + zoom.
    void RenderFamilyTree(const SDL_FRect& viewport) {
        familyTreeViewportRect = viewport;

        //everything is clipped to the tree area
        SDL_Rect clip = {(int)viewport.x, (int)viewport.y, (int)viewport.w, (int)viewport.h};
        SDL_SetRenderClipRect(renderer, &clip);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        const float cardW = 62.f, cardH = 82.f;// world units
        const float plateW = 80.f, plateH = 20.f;
        const float fTreeZoom = familyTreeZoom;
        const float coupleShift = (14.f + 34.f + 14.f + cardW) / 2.f;
        const float originX = viewport.x + viewport.w / 2.f + familyTreePanX - coupleShift * fTreeZoom;
        const float originY = viewport.y + viewport.h / 3.f + familyTreePanY;



        //Leader card
        SDL_FRect leaderPortrait = {originX - cardW * fTreeZoom / 2.f, originY, cardW * fTreeZoom, cardH * fTreeZoom};

        SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
        SDL_RenderFillRect(renderer, &leaderPortrait);
        if (SDL_Texture* texture = DeadPortraitFor(GetLeaderPortraitTexture(), leaderStats.bCharacterDead)) SDL_RenderTexture(renderer, texture, nullptr, &leaderPortrait);
        // gold rect
        if (rulerIndex < 0) {
            SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);
            SDL_FRect ring = {leaderPortrait.x - 4.f, leaderPortrait.y - 4.f, leaderPortrait.w + 8.f, leaderPortrait.h + 8.f};
            SDL_RenderRect(renderer, &ring);
        }
        //Name plate under the portrait
        const bool bMaxZoomOut = fTreeZoom <= familyTreeMinZoom + 0.001f;
        float plateWidth = std::max(plateW * fTreeZoom, 90.f);
        float plateY = originY + cardH * fTreeZoom + 2.f;
        SDL_FRect plate = {originX - plateWidth / 2.f, plateY, plateWidth, plateH};
        if (!bMaxZoomOut) {//rect being drawn
            SDL_SetRenderDrawColor(renderer, 25, 25, 25, 240);
            SDL_RenderFillRect(renderer, &plate);
            SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
            SDL_RenderRect(renderer, &plate);
        }

        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
        TTF_SetTextString(gameFamilyHierarchyDescText, GetLeaderName(), 0);
        TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
        int tw = 0, th = 0;
        TTF_GetTextSize(gameFamilyHierarchyDescText, &tw, &th);
        TTF_DrawRendererText(gameFamilyHierarchyDescText, plate.x + (plate.w - tw) / 2.f, plate.y + (plate.h - th) / 2.f);


        // Everything is derived from leaderPortrait, so it pans and zooms as a single block.
        const float marriageBreakUpGap = 14.f * fTreeZoom;
        const float marriageBreakUPButtonSize = 34.f * fTreeZoom;
        const float leaderCenterY = leaderPortrait.y + leaderPortrait.h / 2.f;

        //arrange marriage button (become break up when already with a wife)
        arrangeMBreakUpMButtonRect = {leaderPortrait.x + leaderPortrait.w + marriageBreakUpGap,leaderCenterY - marriageBreakUPButtonSize / 2.f,marriageBreakUPButtonSize, marriageBreakUPButtonSize};

        //Wife square area find wife. when none just a empty square otherwise the wife texture
        SDL_FRect wifeSlot = { arrangeMBreakUpMButtonRect.x + arrangeMBreakUpMButtonRect.w + marriageBreakUpGap, leaderPortrait.y, leaderPortrait.w, leaderPortrait.h};

        //button becomes the break-up icon when married
        SDL_Texture* marriageIcon = GetWifePortraitTexture() ? hierarchyBreakUpWifeIcon : hierarchyFindWifeIcon;
        if (!leaderStats.bCharacterDead)
        SDL_RenderTexture(renderer, marriageIcon, nullptr, &arrangeMBreakUpMButtonRect);

        // Wife slot portrait if married, otherwise an empty outlined square
        if (SDL_Texture* wifeTexture = GetWifePortraitTexture()) {
            SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
            SDL_RenderFillRect(renderer, &wifeSlot);
            SDL_RenderTexture(renderer, DeadPortraitFor(wifeTexture, wifeStats.bCharacterDead), nullptr, &wifeSlot);

            //name plate for the wife same has leader
            const float wifeCenterX = wifeSlot.x + wifeSlot.w / 2.f;
            SDL_FRect wifeNamePlate = {wifeCenterX - plateWidth / 2.f, plateY, plateWidth, plateH};
            if (!bMaxZoomOut) {
                SDL_SetRenderDrawColor(renderer, 25, 25, 25, 240);
                SDL_RenderFillRect(renderer, &wifeNamePlate);
                SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
                SDL_RenderRect(renderer, &wifeNamePlate);
            }
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            TTF_SetTextString(gameFamilyHierarchyDescText, wifeName.c_str(), 0);
            TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
            int wifeTextWidth = 0, wifeTextHeight = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &wifeTextWidth, &wifeTextHeight);
            TTF_DrawRendererText(gameFamilyHierarchyDescText,
                wifeNamePlate.x + (wifeNamePlate.w - wifeTextWidth) / 2.f,
                wifeNamePlate.y + (wifeNamePlate.h - wifeTextHeight) / 2.f);
        } else {
            SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
            SDL_RenderFillRect(renderer, &wifeSlot);
        }
        SDL_SetRenderDrawColor(renderer, 110, 120, 150, 255);
        SDL_RenderRect(renderer, &wifeSlot);

        //bottom rect to show this binome (leader + wife)
        {
            const float binomeLineThickness = std::max(1.f, std::round(2.f * fTreeZoom));
            const float binomeGapBelowPlate = 6.f * fTreeZoom;
            const float binomeLeft = leaderPortrait.x;
            const float binomeRight = wifeSlot.x + wifeSlot.w;
            const float binomeY = std::round(plateY + plateH + binomeGapBelowPlate);
            const float binomeCenterX = binomeLeft + (binomeRight - binomeLeft) / 2.f;

            //horizontal bar under both characters
            SDL_SetRenderDrawColor(renderer, 170, 170, 170, 255);
            SDL_FRect bottomOneFamilyRect = {binomeLeft, binomeY, binomeRight - binomeLeft, binomeLineThickness};
            SDL_RenderFillRect(renderer, &bottomOneFamilyRect);

            babyCardRects.assign(baby.size(), {0.f, 0.f, 0.f, 0.f});
            nobleSpouseCardRects.assign(baby.size(), {0.f, 0.f, 0.f, 0.f});
            nobleMarryButtonRects.assign(baby.size(), {0.f, 0.f, 0.f, 0.f});
            //draws the stem, the children, their spouses and every next generation
            DrawFamilyNoble(-1, binomeCenterX, binomeY, plateWidth, !bMaxZoomOut);

            //let the drag reach every generation
            const float halfW = std::max(150.f, GetFamilyRowWidth(-1, 186.f, 40.f) / 2.f + 100.f);
            familyTreeBoundsMinX = -halfW;
            familyTreeBoundsMaxX = halfW;
            float lowest = 200.f;
            for (const SDL_FRect& rect : babyCardRects)
                lowest = std::max(lowest, (rect.y + rect.h - originY) / fTreeZoom);
            familyTreeBoundsMaxY = lowest;
        }

        //save rects position
        leaderCardRect = leaderPortrait;
        wifeCardRect = wifeSlot;

        //fall back to the leader if the selection no longer exists
        if (selectedFamilyCharacter == FamilyHierarchyUIType::Wife && !GetWifePortraitTexture()) {
            selectedFamilyCharacter = FamilyHierarchyUIType::Leader;
        }
        if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild &&
            (selectedBabyIndex < 0 || selectedBabyIndex >= (int)baby.size())) {
            selectedFamilyCharacter = FamilyHierarchyUIType::Leader;
        }
        if (selectedFamilyCharacter == FamilyHierarchyUIType::NobleSpouse &&
            (selectedBabyIndex < 0 || selectedBabyIndex >= (int)baby.size() || !HasSpouse(selectedBabyIndex))) {
            selectedFamilyCharacter = FamilyHierarchyUIType::Leader;
        }

        const SDL_FRect* selectedCardPtr = &leaderCardRect;
        if (selectedFamilyCharacter == FamilyHierarchyUIType::Wife) selectedCardPtr = &wifeCardRect;
        else if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) selectedCardPtr = &babyCardRects[selectedBabyIndex];
        else if (selectedFamilyCharacter == FamilyHierarchyUIType::NobleSpouse) selectedCardPtr = &nobleSpouseCardRects[selectedBabyIndex];
        const SDL_FRect& selectedCard = *selectedCardPtr;

        SDL_SetRenderDrawColor(renderer, 110, 170, 255, 255);
        SDL_RenderRect(renderer, &selectedCard);
        outerCharacterSelectRect = {selectedCard.x - 2.f, selectedCard.y - 2.f, selectedCard.w + 4.f, selectedCard.h + 4.f};
        SDL_RenderRect(renderer, &outerCharacterSelectRect);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        float mouseXArrangeMBreakUpM, mouseYArrangeMBreakUpM;
        SDL_GetMouseState(&mouseXArrangeMBreakUpM, &mouseYArrangeMBreakUpM);
        float lenghtXArrangeMBreakUpM, lenghtYArrangeMBreakUpM;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXArrangeMBreakUpM, mouseYArrangeMBreakUpM, &lenghtXArrangeMBreakUpM, &lenghtYArrangeMBreakUpM);
        SDL_FPoint arrangeMBreakUpMousePt = {lenghtXArrangeMBreakUpM, lenghtYArrangeMBreakUpM};
        const int hoveredNobleButton = GetRectIndexAt(nobleMarryButtonRects, arrangeMBreakUpMousePt);
        bool bHoveredArrangeMBreakUpButton = (hoveredNobleButton >= 0 || (!leaderStats.bCharacterDead && SDL_PointInRectFloat(&arrangeMBreakUpMousePt, &arrangeMBreakUpMButtonRect)))
            && SDL_PointInRectFloat(&arrangeMBreakUpMousePt, &viewport);        //Tooltip for the arrange marriage and breakup button
        if (bHoveredArrangeMBreakUpButton) {
            struct TooltipLine { std::string text; SDL_Color color; };
            const SDL_Color tipYellow = {235, 200, 0, 255};
            const SDL_Color tipWhite = {240, 240, 240, 255};
            const SDL_Color tipGreen = {70, 200, 70, 255};

            std::vector<TooltipLine> tooltipLines;
            if (HasSpouse(hoveredNobleButton)) {
                tooltipLines = {
                    {"Break Up Marriage", tipYellow},
                    {"", tipWhite},
                    {"End the marriage of this character.", tipWhite},
                };
            } else {
                tooltipLines = {
                    {"Seek Wife", tipYellow},
                    {"", tipWhite},
                    {"Find this character a suitable bride\namongst the ladies at court.", tipWhite},
                    {"", tipWhite},
                    {"This political action can be resolved instantly.", tipGreen},
                    {"", tipWhite},
                    {"Treasury cost: " + std::to_string(wifeMarriageCost), tipWhite},
                };
            }

            //measure every line to size the background
            const float padX = 10.f, padY = 8.f, blankGap = 10.f;
            float maxLineW = 0.f;
            float totalH = 0.f;
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            for (const TooltipLine& line : tooltipLines) {
                if (line.text.empty()) { totalH += blankGap; continue; }
                TTF_SetTextString(gameFamilyHierarchyDescText, line.text.c_str(), 0);
                int lw = 0, lh = 0;
                TTF_GetTextSize(gameFamilyHierarchyDescText, &lw, &lh);
                maxLineW = std::max(maxLineW, (float)lw);
                totalH += (float)lh;
            }

            float textW = maxLineW + padX * 2.f;
            float textH = totalH + padY * 2.f;
            float textX = lenghtXArrangeMBreakUpM + 15.f;
            float textY = lenghtYArrangeMBreakUpM - textH / 2.f;
            if (textX + textW > 1915.f) textX = lenghtXArrangeMBreakUpM - textW - 15.f;
            if (textY < 5.f) textY = 5.f;
            if (textY + textH > 1075.f) textY = 1075.f - textH;

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_FRect tooltipArrangeMBreakUpBackground = {textX, textY, textW, textH};
            SDL_RenderFillRect(renderer, &tooltipArrangeMBreakUpBackground);
            SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
            SDL_RenderRect(renderer, &tooltipArrangeMBreakUpBackground);

            //draw each line with its own color
            float tooltipLineY = textY + padY;
            for (const TooltipLine& line : tooltipLines) {
                if (line.text.empty()) { tooltipLineY += blankGap; continue; }
                TTF_SetTextString(gameFamilyHierarchyDescText, line.text.c_str(), 0);
                TTF_SetTextColor(gameFamilyHierarchyDescText, line.color.r, line.color.g, line.color.b, 255);
                int lw = 0, lh = 0;
                TTF_GetTextSize(gameFamilyHierarchyDescText, &lw, &lh);
                TTF_DrawRendererText(gameFamilyHierarchyDescText, textX + padX, tooltipLineY);
                tooltipLineY += (float)lh;
            }
        }

        //arrange the line info above everything + hovered
        //familyTreeViewportRect = viewport;
        float descendantLineIconSize = 25.f;
        SDL_FRect descendantLineKey = {viewport.x + viewport.w - descendantLineIconSize,viewport.y, descendantLineIconSize, descendantLineIconSize};
        SDL_RenderTexture(renderer, hierarchyBabyTypeInformationIcon, nullptr, &descendantLineKey);
        //hovered baby type
        if (SDL_PointInRectFloat(&arrangeMBreakUpMousePt, &descendantLineKey)) {
            SDL_FRect keyBg = {descendantLineKey.x - 220.f, descendantLineKey.y + descendantLineKey.h, 220.f, 130.f};
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_RenderFillRect(renderer, &keyBg);
            SDL_SetRenderDrawColor(renderer, 95, 95, 95, 255);
            SDL_RenderRect(renderer, &keyBg);
            SDL_RenderLine(renderer, keyBg.x + 10.f, keyBg.y + 38.f, keyBg.x + keyBg.w - 10.f, keyBg.y + 38.f);

            TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
            TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
            TTF_SetTextString(gameFamilyHierarchySousTitleText, "Descendant Line Key", 0);
            TTF_DrawRendererText(gameFamilyHierarchySousTitleText, keyBg.x + 20.f, keyBg.y + 8.f);

            const char *labels[] = {"Natural", "Adopted", "Bastard"};
            const SDL_Color colors[] = {{170, 170, 170, 255}, {220, 200, 40, 255}, {220, 40, 40, 255}};
            for (int i = 0; i < 3; i++) {
                const float rowY = keyBg.y + 48.f + i * 26.f;
                SDL_FRect swatch = {keyBg.x + 14.f, rowY + 11.f, 40.f, 2.f};
                SDL_SetRenderDrawColor(renderer, colors[i].r, colors[i].g, colors[i].b, 255);
                SDL_RenderFillRect(renderer, &swatch);
                TTF_SetTextString(gameFamilyHierarchySousTitleText, labels[i], 0);
                TTF_DrawRendererText(gameFamilyHierarchySousTitleText, keyBg.x + 62.f, rowY);
            }
        }
        SDL_SetRenderClipRect(renderer, nullptr); // always reset
    }

    const char* GetSelectedCharacterName() {
        const bool bValidIndex = selectedBabyIndex >= 0 && selectedBabyIndex < (int)baby.size();

        switch (selectedFamilyCharacter) {
            case FamilyHierarchyUIType::Leader:
                return GetLeaderName();
            case FamilyHierarchyUIType::Wife:
                return wifeName.c_str();
            case FamilyHierarchyUIType::BabyChild:
                return bValidIndex ? baby[selectedBabyIndex].babyName.c_str() : "";
            case FamilyHierarchyUIType::NobleSpouse:
                return bValidIndex ? baby[selectedBabyIndex].spouseName.c_str() : "";
            default:
                return "";
        }
    }
    //To render the left panel
    //shows the selected character
    void RenderFamilyLeftPanel(const SDL_FRect& panel) {
        for (SDL_FRect& rect : officeButtonRects) rect = {0.f, 0.f, 0.f, 0.f};
        hoveredOffice = -1;
        const char* characterName = GetSelectedCharacterName();
        SDL_Texture* characterPortrait = nullptr;
        int characterAge = 0;
        bool bShowFullStats = false;//children and wife doesnt show stats.
        bool bShowNobleStats = false;
        switch (selectedFamilyCharacter) {
            case FamilyHierarchyUIType::Leader:
                characterPortrait = GetLeaderPortraitTexture();
                characterAge = GetLeaderAge();
                bShowFullStats = true;
                break;
            case FamilyHierarchyUIType::Wife:
                characterPortrait = GetWifePortraitTexture();
                characterAge = GetWifeAge();
                break;
            case FamilyHierarchyUIType::BabyChild:
                if (selectedBabyIndex < 0 || selectedBabyIndex >= (int)baby.size()) return;
                characterPortrait = GetChildPortraitTexture(baby[selectedBabyIndex]);
                characterAge = GetChildAge(baby[selectedBabyIndex]);
                bShowNobleStats = baby[selectedBabyIndex].bMale && IsNoble(baby[selectedBabyIndex]);
                break;
            case FamilyHierarchyUIType::NobleSpouse: {
                if (selectedBabyIndex < 0 || selectedBabyIndex >= (int)baby.size()) return;
                FamilyChild& noble = baby[selectedBabyIndex];
                characterAge = GetSpouseAge(noble);
                characterPortrait = GetWifePortraitTexture(noble.spouseVariant, characterAge);
                break;
            }
            case FamilyHierarchyUIType::YoungChild:
                break;
            case FamilyHierarchyUIType::Noble:
                break;
            default:
                return;
        }
        //dead of a selected character
        bool bDead = false;
        if (selectedFamilyCharacter == FamilyHierarchyUIType::Leader) bDead = leaderStats.bCharacterDead;
        else if (selectedFamilyCharacter == FamilyHierarchyUIType::Wife) bDead = wifeStats.bCharacterDead;
        else if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) bDead = baby[selectedBabyIndex].stats.bCharacterDead;
        else if (selectedFamilyCharacter == FamilyHierarchyUIType::NobleSpouse) bDead = baby[selectedBabyIndex].spouseStats.bCharacterDead;
        characterPortrait = DeadPortraitFor(characterPortrait, bDead);
        //if the selected character heir
        //Name at the top
        TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, characterName, 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 230, 225, 200, 255);
        int leftNameW = 0, leftNameH = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &leftNameW, &leftNameH);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, panel.x + (panel.w - leftNameW) / 2.f, panel.y + 10.f);

        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, panel.x + 12.f, panel.y + 44.f, panel.x + panel.w - 12.f, panel.y + 44.f);

        //Portrait
        const float portraitW = 130.f, portraitH = 172.f;
        SDL_FRect portraitRect = {panel.x + (panel.w - portraitW) / 2.f, panel.y + 56.f, portraitW, portraitH};
        SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
        SDL_RenderFillRect(renderer, &portraitRect);
        if (characterPortrait) SDL_RenderTexture(renderer, characterPortrait, nullptr, &portraitRect);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &portraitRect);

        //button on the portrait right to show character info
        characterDetailsButtonRect = {0.f, 0.f, 0.f, 0.f};
        float textureSize = 30.f;
        if (selectedFamilyCharacter == FamilyHierarchyUIType::Leader || bShowNobleStats) {//nobles and leader can
            SDL_FRect characterDetailsRect = {portraitRect.x + portraitRect.w - textureSize, portraitRect.y + portraitRect.h - textureSize, textureSize, textureSize};
            SDL_RenderTexture(renderer, hierarchyCharacterDetailsIcon, nullptr, &characterDetailsRect);
            characterDetailsButtonRect = characterDetailsRect;
        }
        //hovered character description
        float mouseXCharacterDesc,mouseYCharacterDesc,lenghtXCharacterButton,lenghtYCharacterButton;
        SDL_GetMouseState(&mouseXCharacterDesc, &mouseYCharacterDesc);
        SDL_RenderCoordinatesFromWindow(renderer, mouseXCharacterDesc, mouseYCharacterDesc, &lenghtXCharacterButton, &lenghtYCharacterButton);
        SDL_FPoint CharacterDetailsPt = {lenghtXCharacterButton, lenghtYCharacterButton};
        if (SDL_PointInRectFloat(&CharacterDetailsPt, &characterDetailsButtonRect)) {
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            TTF_SetTextString(gameFamilyHierarchyDescText,
                "View character details", 0);
            int detailsW = 0, detailsH = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &detailsW, &detailsH);

            SDL_FRect detailsTooltipRect = {lenghtXCharacterButton + 30.f, lenghtYCharacterButton + 25.f, detailsW + 20.f, detailsH + 10.f};
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_RenderFillRect(renderer, &detailsTooltipRect);
            SDL_SetRenderDrawColor(renderer, 95, 95, 95, 255);
            SDL_RenderRect(renderer, &detailsTooltipRect);

            TTF_SetTextColor(gameFamilyHierarchyDescText, 230, 225, 200, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, detailsTooltipRect.x + 10.f, detailsTooltipRect.y + 5.f);
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
        }


        //button to designate a heir next to portrait. DeclareHeir() ==only showing if its a male, not already the heir and not the leader
        declareHeirButtonRect = {0.f, 0.f, 0.f, 0.f};//reset
        if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) {
            const FamilyChild& child = baby[selectedBabyIndex];
            if (child.bMale && !child.stats.bCharacterDead && selectedBabyIndex != rulerIndex) {
                const float textureSize = 30.f;
                const float gap = 5.f;
                SDL_FRect heirButtonRect = {portraitRect.x + portraitRect.w + gap,portraitRect.y + portraitRect.h - textureSize,textureSize, textureSize};
                SDL_FRect heirCrownRect = {portraitRect.x + gap, portraitRect.y + gap, textureSize, textureSize};
                if (child.bIsHeir) {//shows top left the crown icon without the button
                    SDL_RenderTexture(renderer, hierarchyHeirIcon, nullptr, &heirCrownRect);
                } else {
                    SDL_RenderTexture(renderer, hierarchyHeirButtonIcon, nullptr, &heirButtonRect);
                    declareHeirButtonRect = heirButtonRect; //clickable only when not already heir
                }
            }
        }


         //hovered HeirButton rect
        float mouseXHeir, mouseYHeir, lenghtXHeirButton, lenghtYHeirButton;
        SDL_GetMouseState(&mouseXHeir, &mouseYHeir);
        SDL_RenderCoordinatesFromWindow(renderer, mouseXHeir, mouseYHeir, &lenghtXHeirButton, &lenghtYHeirButton);
        SDL_FPoint HeirButtonPt = {lenghtXHeirButton, lenghtYHeirButton};
        if (heirConfirmIndex < 0 && declareHeirButtonRect.w > 0.f && SDL_PointInRectFloat(&HeirButtonPt, &declareHeirButtonRect)) {
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            TTF_SetTextString(gameFamilyHierarchyDescText,
                "The heir will take charge of the faction\nonce the current faction leader has\npassed on. Choose the candidate who\nyou feel is best suited to the task, but\nremember that disinheriting an heir\nwill have a drastic effect on their\nloyalty.\n\n"
                "Declaration of heirship takes\nimmediate effect.", 0);
            int heirW = 0, heirH = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &heirW, &heirH);

            SDL_FRect heirTooltipRect = {lenghtXHeirButton + 30.f, lenghtYHeirButton + 25.f, heirW + 20.f, heirH + 56.f};
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_RenderFillRect(renderer, &heirTooltipRect);
            SDL_SetRenderDrawColor(renderer, 95, 95, 95, 255);
            SDL_RenderRect(renderer, &heirTooltipRect);

            TTF_SetTextColor(gameFamilyHierarchyDescText, 230, 225, 200, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, heirTooltipRect.x + 10.f, heirTooltipRect.y + 46.f);
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);

            TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
            TTF_SetTextString(gameFamilyHierarchySousTitleText, "Declare Heir", 0);
            TTF_SetTextColor(gameFamilyHierarchySousTitleText, 220, 180, 20, 255);
            TTF_DrawRendererText(gameFamilyHierarchySousTitleText, heirTooltipRect.x + 10.f, heirTooltipRect.y + 8.f);
        }

        //Separator line between the portrait and the Age row
        float portraitSeparatorY = portraitRect.y + portraitRect.h + 12.f;
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, panel.x + 12.f, portraitSeparatorY, panel.x + panel.w - 12.f, portraitSeparatorY);

        //Stat rows
        float rowY = portraitSeparatorY + 14.f;
        const float rowH = 32.f;
        const float rowIconSize = 22.f;
        const float rightEdge = panel.x + panel.w - 14.f;

        auto drawStatRow = [&](SDL_Texture* icon, const char* label, int value) {
            SDL_FRect iconRect = {panel.x + 12.f, rowY + 1.f, rowIconSize, rowIconSize};
            if (icon) SDL_RenderTexture(renderer, icon, nullptr, &iconRect);

            TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
            TTF_SetTextString(gameFamilyHierarchySousTitleText, label, 0);
            TTF_SetTextColor(gameFamilyHierarchySousTitleText, 235, 230, 210, 255);
            TTF_DrawRendererText(gameFamilyHierarchySousTitleText, panel.x + 42.f, rowY);

            std::string valueStr = std::to_string(value);
            TTF_SetTextString(gameFamilyHierarchySousTitleText, valueStr.c_str(), 0);
            int valueW = 0, valueH = 0;
            TTF_GetTextSize(gameFamilyHierarchySousTitleText, &valueW, &valueH);
            TTF_DrawRendererText(gameFamilyHierarchySousTitleText, rightEdge - valueW, rowY);
            rowY += rowH;
        };

        //Age is always shown
        drawStatRow(gameTurnAmountTexture, "Age", characterAge);

        //Leader and adult nobles share the same layout, only the stats source changes
        CharactersStats nobleStats;
        if (bShowNobleStats) nobleStats = GetEffectiveStats(selectedBabyIndex);
        const CharactersStats* stats = nullptr;
        if (bShowFullStats) stats = &leaderStats;
        else if (bShowNobleStats) stats = &nobleStats;
        if (!stats) return; //children and wives only show their age

        drawStatRow(hierarchyInfluenceIcon, "Influence", stats->influence);

        //Loyalty row
        if (bShowNobleStats && selectedBabyIndex != rulerIndex)
            drawStatRow(hierarchyLoyaltyIcon, "Loyalty", stats->loyalty);
        else
            rowY += rowH;

        drawStatRow(gameCharacterCommandIcon, "Command", stats->command);
        drawStatRow(gameCharacterGovernanceIcon, "Governance", stats->governance);
        drawStatRow(gameCharacterZealIcon, "Zeal", stats->zeal);

        //Line between stats and estates
        const float estateLineY = rowY + 4.f;
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, panel.x + 12.f, estateLineY, panel.x + panel.w - 12.f, estateLineY);

        //All Estates
        const float estateY = estateLineY + 12.f;
        const float estateIconSize = 22.f;
        SDL_FRect estateIconRect = {panel.x + 12.f, estateY, estateIconSize, estateIconSize};
        SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
        SDL_RenderFillRect(renderer, &estateIconRect);

        TTF_SetTextString(gameFamilyHierarchySousTitleText, "All Estates", 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 235, 230, 210, 255);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, estateIconRect.x + estateIconRect.w + 5.f, estateY);

        SDL_FRect estateButtonRect = {rightEdge - 50.f, estateY, estateIconSize, estateIconSize};
        SDL_RenderTexture(renderer, hierarchyEstateIcon, nullptr, &estateButtonRect);

        const std::string estateStr = std::to_string(stats->estateAmount);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, estateStr.c_str(), 0);
        int amountW = 0, amountH = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &amountW, &amountH);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, rightEdge - amountW, estateY);

        //Line under estates
        const float secondEstateLineY = estateY + estateIconSize + 12.f;
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, panel.x + 12.f, secondEstateLineY, panel.x + panel.w - 12.f, secondEstateLineY);
        //OFFICES, grey if cant click on it
        const bool bCanHold = bShowNobleStats && CanHoldOffice(selectedBabyIndex);
        const int heldOffice = bCanHold ? GetOfficeOf(selectedBabyIndex) : -1;

        TTF_SetTextString(gameFamilyHierarchySousTitleText, "Offices", 0);
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 235, 230, 210, 255);
        int officesW = 0, officesH = 0;
        TTF_GetTextSize(gameFamilyHierarchySousTitleText, &officesW, &officesH);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText,
            panel.x + (panel.w - officesW) / 2.f, secondEstateLineY + 6.f);

        //Border with the current faction indicator texture
        SDL_Texture* frameTexture = nullptr;
        switch (player.faction) {
            case FactionZone::Knight: frameTexture = knightEndTurnCurrentFactionTurnIndicatorTexture; break;
            case FactionZone::Viking: frameTexture = vikingEndTurnCurrentFactionTurnIndicatorTexture; break;
            case FactionZone::Samurai: frameTexture = samuraiEndTurnCurrentFactionTurnIndicatorTexture; break;
            default: break;
        }
        const SDL_FRect officeFrame = {panel.x + 12.f, secondEstateLineY + 34.f, panel.w - 24.f, 56.f};
        Render9GridTextureTiled(frameTexture, officeFrame, 16.f, 1.f, 255);

        float mx, my, lx, ly;
        SDL_GetMouseState(&mx, &my);
        SDL_RenderCoordinatesFromWindow(renderer, mx, my, &lx, &ly);
        const SDL_FPoint mousePt = {lx, ly};

        const float officeSize = 44.f, officeGap = 14.f;
        const float officeStartX = panel.x
            + (panel.w - (officeSize * kOfficeCount + officeGap * (kOfficeCount - 1))) / 2.f;
        const float officeY = officeFrame.y + (officeFrame.h - officeSize) / 2.f;

        for (int o = 0; o < kOfficeCount; o++) {
            SDL_FRect rect = {officeStartX + o * (officeSize + officeGap), officeY, officeSize, officeSize};
            bool bHovered = false;
            if (bCanHold) { //only clickable when allowed
                officeButtonRects[o] = rect;
                bHovered = officeConfirmOffice < 0 && heirConfirmIndex < 0 && SDL_PointInRectFloat(&mousePt, &rect);
                if (bHovered) hoveredOffice = o;
            }

            if (SDL_Texture* icon = GetOfficeIcon(o)) {
                const Uint8 shade = !bCanHold ? 70 : (bHovered || heldOffice == o) ? 255 : 170;
                SDL_SetTextureColorMod(icon, shade, shade, shade);
                SDL_RenderTexture(renderer, icon, nullptr, &rect);
                SDL_SetTextureColorMod(icon, 255, 255, 255);
            }
            if (heldOffice == o) { //blue square, 2px
                SDL_SetRenderDrawColor(renderer, 110, 170, 255, 255);
                SDL_FRect inner = {rect.x - 2.f, rect.y - 2.f, rect.w + 4.f, rect.h + 4.f};
                SDL_FRect outer = {rect.x - 3.f, rect.y - 3.f, rect.w + 6.f, rect.h + 6.f};
                SDL_RenderRect(renderer, &inner);
                SDL_RenderRect(renderer, &outer);
            }
        }

        //Big Line before wife
        const SDL_FRect bigLine = {panel.x + 4.f, panel.y + panel.h - 112.f, panel.w - 8.f, 6.f};   // was 122.f
        SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
        SDL_RenderFillRect(renderer, &bigLine);
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderRect(renderer, &bigLine);

        //Current wife of selected character
        int spouseVariant = wifeVariantTextureIndex;
        std::string spouseName = wifeName;
        bool bSpouseDead = wifeStats.bCharacterDead;
        int spouseAge = spouseVariant >= 1 ? GetWifeAge() : 0;

        if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) {
            FamilyChild& noble = baby[selectedBabyIndex];
            spouseVariant = noble.spouseVariant;
            spouseName = noble.spouseName;
            bSpouseDead = noble.spouseStats.bCharacterDead;
            spouseAge = spouseVariant >= 1 ? GetSpouseAge(noble) : 0;
        }
        const bool bHasWife = spouseVariant >= 1;

        SDL_Texture* spouseTexture = bHasWife
            ? DeadPortraitFor(GetWifePortraitTexture(spouseVariant, spouseAge), bSpouseDead)
            : GetNoWifeTexture();

        const SDL_FRect spouseRect = {panel.x + 14.f, bigLine.y + bigLine.h + 8.f, 68.f, 90.f};
        SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
        SDL_RenderFillRect(renderer, &spouseRect);
        if (spouseTexture) SDL_RenderTexture(renderer, spouseTexture, nullptr, &spouseRect);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &spouseRect);

        const float spouseTextX = spouseRect.x + spouseRect.w + 12.f;
        TTF_SetTextColor(gameFamilyHierarchySousTitleText, 235, 230, 210, 255);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, "Wife", 0);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, spouseTextX, spouseRect.y + 4.f);
        TTF_SetTextString(gameFamilyHierarchySousTitleText, bHasWife ? spouseName.c_str() : "None", 0);
        TTF_DrawRendererText(gameFamilyHierarchySousTitleText, spouseTextX, spouseRect.y + 34.f);
    }




    void RenderFamilyHierarchyInfoPopup() {
        if (!bFamilyHierarchyInfoPopup) return;//protection
        const SDL_Color white = {255,255,255,255};
        const SDL_Color lightGrey = {222,222,222,222};
        //sub titles neeed centered rect text (centered lambda)
        auto drawTextCentered = [&](TTF_Text *text, const char *string, const SDL_FRect &rect, SDL_Color color, float wrapPadding = -1.f) {
            bool bWrap = wrapPadding >= 0.f;
            TTF_SetTextWrapWidth(text, bWrap ? (int)(rect.w - wrapPadding * 2.f) : 0);
            if (bWrap) TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_CENTER);
            TTF_SetTextString(text, string, 0);
            TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
            int w=0;
            int h=0;
            TTF_GetTextSize(text, &w, &h);
            TTF_DrawRendererText(text, rect.x + (rect.w - w) / 2.f, rect.y + (rect.h-h) /2.f);
            //reset
            if (bWrap) {
                TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_LEFT);
                TTF_SetTextWrapWidth(text,0);
            }
        };
        //to get the player faction name based on who he plays.
        auto getFactionName = [&](FactionZone faction_zone) -> const char* {
            switch (faction_zone) {
                case FactionZone::Knight: return "Knight";
                case FactionZone::Viking: return "Viking";
                case FactionZone::Samurai: return "Samurai";
                    default: return "Null found";
            }

        };
        auto getFactionBanner = [&](FactionZone faction_zone) ->SDL_Texture* {
            switch (faction_zone) {
                case FactionZone::Knight: return settlementKnightBannerTexture;
                case FactionZone::Viking: return settlementVikingBannerTexture;
                case FactionZone::Samurai: return settlementSamuraiBannerTexture;
            }
        };

        //Background
        const float panelW = 1560.f;
        const float panelH = 820.f;
        SDL_FRect familyHierarchyBackground = {(1920.f - panelW) / 2.f, 122.f, panelW, panelH};
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &familyHierarchyBackground);
        SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
        SDL_RenderRect(renderer, &familyHierarchyBackground);

        //Title plate
        const float titlePlateW = 450.f;
        const float titlePlateH = 40.f;
        SDL_FRect titleFaction = {960.f - titlePlateW / 2.f,familyHierarchyBackground.y - titlePlateH / 2.f,titlePlateW, titlePlateH};
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderFillRect(renderer, &titleFaction);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &titleFaction);
        drawTextCentered(gameFamilyHierarchyTitleText, getFactionName(player.faction), titleFaction, white);
        //sub titles buttons(Family Tree & Politics, Governors & Estates, Records, Statistics)
        float gapY = 30.f;
        float gapX = 10.f; //between each buttons and banner
        float buttonsW = 250.f;
        float buttonsH = 35.f;
        //FamilyTree & Politics
        float navBannerSize = 60.f;
        float navTotalW = buttonsW * 4.f + navBannerSize + gapX * 4.f; // 4 buttons + banner + 4 gaps
        float navStartX = familyHierarchyBackground.x + (familyHierarchyBackground.w - navTotalW) / 2.f;
        SDL_FRect familyTreePoliticsButton = {navStartX, familyHierarchyBackground.y + gapY, buttonsW,buttonsH};
        SDL_Color familyTreePoliticsSelectedFill = bfamilyTreePoliticsSelectedButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color familyTreePoliticsSelectedBorder = bfamilyTreePoliticsSelectedButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, familyTreePoliticsSelectedFill.r, familyTreePoliticsSelectedFill.g, familyTreePoliticsSelectedFill.b, familyTreePoliticsSelectedFill.a);
        SDL_RenderFillRect(renderer, &familyTreePoliticsButton);
        SDL_SetRenderDrawColor(renderer, familyTreePoliticsSelectedBorder.r, familyTreePoliticsSelectedBorder.g, familyTreePoliticsSelectedBorder.b, familyTreePoliticsSelectedBorder.a);
        SDL_RenderRect(renderer, &familyTreePoliticsButton);
        //text
        drawTextCentered(gameFamilyHierarchySousTitleText, "Family Tree & Politics", familyTreePoliticsButton, white);
        //Governors & Estates
        SDL_FRect governorsAndEstatesButton = {familyTreePoliticsButton.x + familyTreePoliticsButton.w + gapX, familyTreePoliticsButton.y, buttonsW, buttonsH};
        SDL_Color governorsAndEstatesSelectedFill = bGovernorsAndEstatesSelectedButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color governorsAndEstatesSelectedBorder = bGovernorsAndEstatesSelectedButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, governorsAndEstatesSelectedFill.r,governorsAndEstatesSelectedFill.g,governorsAndEstatesSelectedFill.b,governorsAndEstatesSelectedFill.a );
        SDL_RenderFillRect(renderer, &governorsAndEstatesButton);
        SDL_SetRenderDrawColor(renderer, governorsAndEstatesSelectedBorder.r,governorsAndEstatesSelectedBorder.g,governorsAndEstatesSelectedBorder.b,governorsAndEstatesSelectedBorder.a );
        SDL_RenderRect(renderer, &governorsAndEstatesButton);
        //text
        drawTextCentered(gameFamilyHierarchySousTitleText, "Governors & Estates", governorsAndEstatesButton, white);
        //player faction banner logo
        SDL_FRect playerBannerPosition = {governorsAndEstatesButton.x + governorsAndEstatesButton.w + gapX, governorsAndEstatesButton.y - 10, 60, 60};
        SDL_RenderTexture(renderer, getFactionBanner(player.faction), nullptr, &playerBannerPosition);
        //Records,
        SDL_FRect recordsButton = {playerBannerPosition.x + playerBannerPosition.w + gapX, governorsAndEstatesButton.y, buttonsW, buttonsH};
        SDL_Color recordsSelectedFill = bRecordsSelectedButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color recordsSelectedBorder = bRecordsSelectedButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, recordsSelectedFill.r,recordsSelectedFill.g,recordsSelectedFill.b,recordsSelectedFill.a );
        SDL_RenderFillRect(renderer, &recordsButton);
        SDL_SetRenderDrawColor(renderer, recordsSelectedBorder.r,recordsSelectedBorder.g,recordsSelectedBorder.b,recordsSelectedBorder.a );
        SDL_RenderRect(renderer, &recordsButton);
        //text
        drawTextCentered(gameFamilyHierarchySousTitleText, "Records", recordsButton, white);
        //Statistics
        SDL_FRect statisticsButton = {recordsButton.x + recordsButton.w + gapX, recordsButton.y, buttonsW, buttonsH};
        SDL_Color statisticsSelectedFill = bStatisticsSelectedButton ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
        SDL_Color statisticsSelectedBorder = bStatisticsSelectedButton ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
        SDL_SetRenderDrawColor(renderer, statisticsSelectedFill.r,statisticsSelectedFill.g,statisticsSelectedFill.b,statisticsSelectedFill.a );
        SDL_RenderFillRect(renderer, &statisticsButton);
        SDL_SetRenderDrawColor(renderer, statisticsSelectedBorder.r,statisticsSelectedBorder.g,statisticsSelectedBorder.b,statisticsSelectedBorder.a );
        SDL_RenderRect(renderer, &statisticsButton);
        //text
        drawTextCentered(gameFamilyHierarchySousTitleText, "Statistics", statisticsButton, white);

        //LeftPanelArea
        SDL_FRect selectedLeftPanel = {familyHierarchyBackground.x, familyHierarchyBackground.y + 80.f, 250.f, familyHierarchyBackground.h - 110.f};
        SDL_SetRenderDrawColor(renderer, 40,40,40,255);
        SDL_RenderFillRect(renderer, &selectedLeftPanel);
        SDL_SetRenderDrawColor(renderer, 160,160,160,255);
        SDL_RenderRect(renderer, &selectedLeftPanel);
        //left panel changes based on who's been selected


        //familyTree Indicator Rect
        SDL_FRect familyTreeIndicatorPanel = {familyHierarchyBackground.x + selectedLeftPanel.w, selectedLeftPanel.y, familyHierarchyBackground.w - 250.f, 30.f };
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &familyTreeIndicatorPanel);
        SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
        SDL_RenderRect(renderer, &familyTreeIndicatorPanel);

        //familyTree rect area
        SDL_FRect familyTreeBackgroundRect = {familyHierarchyBackground.x + selectedLeftPanel.w, familyTreeIndicatorPanel.y + familyTreeIndicatorPanel.h, familyHierarchyBackground.w - 250.f, selectedLeftPanel.h - 150.f- 30.f}; // -30 from familytree indicator
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &familyTreeBackgroundRect);
        SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
        SDL_RenderRect(renderer, &familyTreeBackgroundRect);
        RenderFamilyTree(familyTreeBackgroundRect);//call fonction to render on top
        RenderFamilyLeftPanel(selectedLeftPanel);
        //Generals, governors, family Members buttons
        //background
        SDL_FRect memberTypeBackgroundRect = {familyHierarchyBackground.x + selectedLeftPanel.w, familyTreeBackgroundRect.y + familyTreeBackgroundRect.h, familyHierarchyBackground.w - 250.f, 150.f};
        SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
        SDL_RenderFillRect(renderer, &memberTypeBackgroundRect);
        SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
        SDL_RenderRect(renderer, &memberTypeBackgroundRect);
        //buttons generals, governors, familyMembers
        {
            const float memberButtonW = 215.f;
            const float memberButtonH = 36.f;
            const int memberButtonCount = 3;
            const float memberTotalW = memberButtonW * memberButtonCount;

            float memberStartX = memberTypeBackgroundRect.x + (memberTypeBackgroundRect.w - memberTotalW) / 2.f;
            float memberButtonY = memberTypeBackgroundRect.y - memberButtonH / 2.f;
            // half over the tree area, half over the member area

            memberGeneralsButtonRect = {memberStartX, memberButtonY, memberButtonW, memberButtonH};
            memberGovernorsButtonRect = {memberStartX + memberButtonW, memberButtonY, memberButtonW, memberButtonH};
            memberFamilyMembersButtonRect = {
                memberStartX + memberButtonW * 2.f, memberButtonY, memberButtonW, memberButtonH
            };

            //dark frame behind the 3 joined buttons
            SDL_FRect memberButtonsFrame = {
                memberStartX - 4.f, memberButtonY - 4.f, memberTotalW + 8.f, memberButtonH + 8.f
            };
            SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
            SDL_RenderFillRect(renderer, &memberButtonsFrame);
            SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
            SDL_RenderRect(renderer, &memberButtonsFrame);

            struct MemberTypeButton {
                const SDL_FRect *rect;
                const char *label;
                bool selected;
            };
            MemberTypeButton memberButtons[memberButtonCount] = {
                {&memberGeneralsButtonRect, "Generals", bMemberGeneralsSelectedButton},
                {&memberGovernorsButtonRect, "Governors", bMemberGovernorsSelectedButton},
                {&memberFamilyMembersButtonRect, "Family Members", bMemberFamilyMembersSelectedButton},
            };

            for (const MemberTypeButton &memberButton: memberButtons) {
                SDL_Color fill = memberButton.selected ? SDL_Color{0, 60, 220, 255} : SDL_Color{0, 0, 100, 255};
                SDL_Color border = memberButton.selected ? SDL_Color{80, 150, 255, 255} : SDL_Color{0, 0, 140, 255};
                SDL_SetRenderDrawColor(renderer, fill.r, fill.g, fill.b, fill.a);
                SDL_RenderFillRect(renderer, memberButton.rect);
                SDL_SetRenderDrawColor(renderer, border.r, border.g, border.b, border.a);
                SDL_RenderRect(renderer, memberButton.rect);
                drawTextCentered(gameFamilyHierarchySousTitleText, memberButton.label, *memberButton.rect, white);
            }
        }
        //end Bottom indicator rect
        SDL_FRect bottomIndicatorRect = {familyHierarchyBackground.x, selectedLeftPanel.y + selectedLeftPanel.h, familyHierarchyBackground.w, familyHierarchyBackground.h - selectedLeftPanel.h - 80.f};
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect (renderer, &bottomIndicatorRect);
        SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
        SDL_RenderRect(renderer, &bottomIndicatorRect);

        //Quit button
        if (bShowCharacterDetails) return;
        FamilyHierarchyButtonReturnGame.circleX = 960.f;
        FamilyHierarchyButtonReturnGame.circleY = familyHierarchyBackground.y + familyHierarchyBackground.h + 3.f;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        float mouseXReturn, mouseYReturn;
        SDL_GetMouseState(&mouseXReturn, &mouseYReturn);
        float lenghtXReturn, lenghtYReturn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXReturn, mouseYReturn, &lenghtXReturn, &lenghtYReturn);
        bool bHoveredReturnButton = ClickInsideCircle(lenghtXReturn, lenghtYReturn, FamilyHierarchyButtonReturnGame);
        SDL_SetTextureAlphaMod(gameReturnButtons, bHoveredReturnButton ? 255 : 200);
        RenderBoutonCercle(FamilyHierarchyButtonReturnGame, nullptr, gameReturnButtons, 0, 0, 0);
        SDL_SetTextureAlphaMod(gameReturnButtons, 255);

        //hovered return button
        if (bHoveredReturnButton) {
            const char *quitFamilyHierarchyPanelLabel = "Quit";
            TTF_SetTextString(gameFamilyHierarchyDescText, quitFamilyHierarchyPanelLabel, 0);
            int nameW =0, nameH =0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &nameW, &nameH);

            float padX = 8.f, padY = 5.f;
            float textW = nameW + padX * 2.f;
            float textH = nameH + padY * 2.f;
            float textX = lenghtXReturn + 15.f;
            float textY = lenghtYReturn - textH / 2.f;

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_FRect tooltipQuitFamilyHierarchyBackground = {textX, textY, textW, textH};
            SDL_RenderFillRect(renderer, &tooltipQuitFamilyHierarchyBackground);
            SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
            SDL_RenderRect(renderer, &tooltipQuitFamilyHierarchyBackground);

            TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, textX+ padX, textY + padY);
        }
        RenderOfficeTooltip();//draw last
    }

    //fonction to show the selected Leader or noble Character details
    void RenderCharacterDetailsPanel() {
        if (!bFamilyHierarchyInfoPopup || !bShowCharacterDetails) return;
        SDL_Texture *characterPortrait = nullptr;
        int characterAge = 0;
        int characterLevel = 1;
        bool bDead = false;

        switch (selectedFamilyCharacter) {
            case FamilyHierarchyUIType::Leader:
                characterPortrait = GetLeaderPortraitTexture();
                characterAge = GetLeaderAge();
                characterLevel = leaderStats.characterLevel;
                bDead = leaderStats.bCharacterDead;
                break;
            case FamilyHierarchyUIType::BabyChild: {//a noble is a grown up child
                if (selectedBabyIndex < 0 || selectedBabyIndex >= (int)baby.size()) return;
                FamilyChild& noble = baby[selectedBabyIndex];
                characterPortrait = GetChildPortraitTexture(noble);
                characterAge = GetChildAge(noble);
                characterLevel = std::max(1, (int)noble.stats.characterLevel);//babies start at level 1 lock till they're 16
                bDead = noble.stats.bCharacterDead;
                break;
            }
            default: return;
        }

        //sub titles neeed centered rect text (centered lambda)
        auto drawTextCentered = [&](TTF_Text *text, const char *string, const SDL_FRect &rect, SDL_Color color, float wrapPadding = -1.f) {
            bool bWrap = wrapPadding >= 0.f;
            TTF_SetTextWrapWidth(text, bWrap ? (int)(rect.w - wrapPadding * 2.f) : 0);
            if (bWrap) TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_CENTER);
            TTF_SetTextString(text, string, 0);
            TTF_SetTextColor(text, color.r, color.g, color.b, color.a);
            int w=0;
            int h=0;
            TTF_GetTextSize(text, &w, &h);
            TTF_DrawRendererText(text, rect.x + (rect.w - w) / 2.f, rect.y + (rect.h-h) /2.f);
            //reset
            if (bWrap) {
                TTF_SetFontWrapAlignment(TTF_GetTextFont(text), TTF_HORIZONTAL_ALIGN_LEFT);
                TTF_SetTextWrapWidth(text,0);
            }
        };
        SDL_Color white = {255, 255, 255, 255};

        //background
        const float panelW = 1400.f;
        const float panelH = 810.f;
        const float parentY = 122.f;
        const float parentH = 820.f;


        SDL_FRect characterDetailsBackground = {(1920.f - panelW) / 2.f,parentY + (parentH - panelH) / 2.f,panelW, panelH};
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &characterDetailsBackground);
        if (player.faction == FactionZone::Knight) {
            Render9GridTextureTiled(knightGeneralUIAreaTexture,  characterDetailsBackground, 16.f, 1.3f, 255);
        }
        if (player.faction == FactionZone::Viking) {
            Render9GridTextureTiled(vikingGeneralUIAreaTexture, characterDetailsBackground, 16.f, 1.3f, 255);
        }
        if (player.faction == FactionZone::Samurai) {
            Render9GridTextureTiled(samuraiGeneralUIAreaTexture, characterDetailsBackground, 16.f, 1.3f, 255);
        }


        //top part (character, stats, wife, wife trait)
        SDL_FRect characterDetailsTopArea = {characterDetailsBackground.x + 10.f, characterDetailsBackground.y + 10.f, characterDetailsBackground.w - 20.f, 175.f};
        SDL_SetRenderDrawColor(renderer, 140,140,140,255);
        SDL_RenderRect(renderer, &characterDetailsTopArea);

        //portrait, age, level
        auto drawLeftText = [&](const std::string& str, float x, float centerY) {
            TTF_SetTextWrapWidth(gameFamilyHierarchySousTitleText, 0);
            TTF_SetTextString(gameFamilyHierarchySousTitleText, str.c_str(), 0);
            TTF_SetTextColor(gameFamilyHierarchySousTitleText, 235, 230, 210, 255);
            int w = 0, h = 0;
            TTF_GetTextSize(gameFamilyHierarchySousTitleText, &w, &h);
            TTF_DrawRendererText(gameFamilyHierarchySousTitleText, x, centerY - h / 2.f);
        };

        //selected character portrait
        const float portraitW = 100.f, portraitH = 132.f;
        SDL_FRect portraitRect = {characterDetailsTopArea.x + 10.f, characterDetailsTopArea.y + 10.f, portraitW, portraitH};
        SDL_SetRenderDrawColor(renderer, 60, 85, 140, 255);
        SDL_RenderFillRect(renderer, &portraitRect);
        if (SDL_Texture* portrait = DeadPortraitFor(characterPortrait, bDead))
            SDL_RenderTexture(renderer, portrait, nullptr, &portraitRect);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &portraitRect);

        //title + age next to the portrait
        const float infoX = portraitRect.x + portraitRect.w + 14.f;
        drawLeftText("General", infoX, portraitRect.y + 12.f);

        SDL_FRect ageTexture = {infoX, portraitRect.y + 32.f, 20.f, 20.f};
        SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &ageTexture);
        drawLeftText(std::to_string(characterAge), ageTexture.x + ageTexture.w + 8.f, ageTexture.y + ageTexture.h / 2.f);

        //level under the portrait
        SDL_FRect levelIconRect = {portraitRect.x, portraitRect.y + portraitRect.h + 6.f, 18.f, 18.f};
        const float levelCenterY = levelIconRect.y + levelIconRect.h / 2.f;
        if (gameCharacterFactionLevelIcon) SDL_RenderTexture(renderer, gameCharacterFactionLevelIcon, nullptr, &levelIconRect);
        drawLeftText(std::to_string(characterLevel), levelIconRect.x + levelIconRect.w + 8.f, levelCenterY);

        //experience bar
        const float xpProgress = 0.f;//TODO
        SDL_FRect xpBar = {portraitRect.x + 60.f, levelCenterY - 5.f, 200.f, 10.f};
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderFillRect(renderer, &xpBar);
        SDL_FRect xpFill = {xpBar.x, xpBar.y, xpBar.w * xpProgress, xpBar.h};
        SDL_SetRenderDrawColor(renderer, 90, 140, 30, 255);
        SDL_RenderFillRect(renderer, &xpFill);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &xpBar);

        //separator line between the left part and the rest
        SDL_FRect separatorLine = {xpBar.x + xpBar.w + 20.f, characterDetailsTopArea.y + 10.f, 2.f, characterDetailsTopArea.h - 20.f};
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderFillRect(renderer, &separatorLine);


        //section 2 each selected character stats
        const CharactersStats shownStats = (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild)? GetEffectiveStats(selectedBabyIndex) : leaderStats;

        const int maxTextureAmount = 10;//
        const float textureSize = 22.f;
        const float textureGap = 3.f;
        const float statLabelX = separatorLine.x + separatorLine.w + 16.f;
        const float statValueRightX = statLabelX + 270.f;//numbers are right aligned
        const float textureStartX = statValueRightX + 16.f;
        const float statsRight = textureStartX + maxTextureAmount * (textureSize + textureGap) - textureGap;

        auto drawStatCharacter = [&](const char* label, int value, SDL_Texture* icon, float centerY) {
            drawLeftText(label, statLabelX, centerY);

            const std::string valueStr = std::to_string(value);
            int valueW = 0, valueH = 0;
            TTF_SetTextString(gameFamilyHierarchySousTitleText, valueStr.c_str(), 0);
            TTF_GetTextSize(gameFamilyHierarchySousTitleText, &valueW, &valueH);
            drawLeftText(valueStr, statValueRightX - valueW, centerY);

            if (!icon) return;
            SDL_SetTextureBlendMode(icon, SDL_BLENDMODE_BLEND);
            for (int i = 0; i < maxTextureAmount; i++) {
                SDL_SetTextureAlphaMod(icon, i < value ? 255 : 128);//full = owned, 50% = empty
                SDL_FRect textureRect = {textureStartX + i * (textureSize + textureGap), centerY - textureSize / 2.f, textureSize, textureSize};
                SDL_RenderTexture(renderer, icon, nullptr, &textureRect);
            }
            SDL_SetTextureAlphaMod(icon, 255);//shared texture, reset it
        };

        const float statTopY = characterDetailsTopArea.y + 26.f;
        const float statRowH = 28.f;
        drawStatCharacter("Command", shownStats.command, gameCharacterCommandIcon, statTopY);
        drawStatCharacter("Governance", shownStats.governance, gameCharacterGovernanceIcon, statTopY + statRowH);
        drawStatCharacter("Zeal", shownStats.zeal, gameCharacterZealIcon, statTopY + statRowH * 2.f);

        //line between the 3 skills and influence
        const float influenceLineY = statTopY + statRowH * 2.f + 22.f;
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderLine(renderer, statLabelX, influenceLineY, statsRight, influenceLineY);

        drawStatCharacter("Influence", shownStats.influence, hierarchyInfluenceIcon, influenceLineY + 24.f);

        //big separator
        SDL_FRect secondSeparatorLine = {statsRight + 16.f, characterDetailsTopArea.y, 4.f, characterDetailsTopArea.h};
        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        SDL_RenderFillRect(renderer, &secondSeparatorLine);

        //current wife next to 2nd separator
        int spouseVariant = wifeVariantTextureIndex;
        int spouseTrait = wifeTraitVariantIndex;
        std::string spouseName = wifeName;
        int spouseAge = 0;
        bool bSpouseDead = wifeStats.bCharacterDead;

        if (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) {
            FamilyChild &noble = baby[selectedBabyIndex];
            spouseVariant = noble.spouseVariant;
            spouseTrait = noble.spouseTraitVariant;
            spouseName = noble.spouseName;
            bSpouseDead = noble.spouseStats.bCharacterDead;
            if (spouseVariant >= 1) spouseAge = GetSpouseAge(noble);
        } else if (spouseVariant >= 1) {
            spouseAge = GetWifeAge();
        }
        const bool bHasWife = spouseVariant >= 1;

        //portrait
        SDL_FRect spouseRect = {secondSeparatorLine.x + 18.f, portraitRect.y, portraitW, portraitH};
        SDL_Texture *spouseTexture = bHasWife ? DeadPortraitFor(GetWifePortraitTexture(spouseVariant, spouseAge), bSpouseDead) : GetNoWifeTexture();
        SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
        SDL_RenderFillRect(renderer, &spouseRect);
        if (spouseTexture) SDL_RenderTexture(renderer, spouseTexture, nullptr, &spouseRect);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &spouseRect);

        //name + age
        const float spouseInfoX = spouseRect.x + spouseRect.w + 14.f;
        drawLeftText("Wife", spouseInfoX, spouseRect.y + 12.f);
        drawLeftText(bHasWife ? spouseName : "None", spouseInfoX, spouseRect.y + 40.f);
        if (bHasWife) {
            SDL_FRect spouseAgeIcon = {spouseInfoX, spouseRect.y + 60.f, 20.f, 20.f};
            SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &spouseAgeIcon);
            drawLeftText(std::to_string(spouseAge), spouseAgeIcon.x + 28.f, spouseAgeIcon.y + 10.f);
        }

        //wife trait
        SDL_FRect traitIconRect = {0.f, 0.f, 0.f, 0.f};
        const auto &traits = GetWifeTraits();
        if (bHasWife && spouseTrait >= 1 && spouseTrait <= (int) traits.size()) {
            const WifeTraits &trait = traits[spouseTrait - 1];
            const float traitX = spouseRect.x + 270.f;

            SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
            SDL_RenderLine(renderer, traitX - 14.f, spouseRect.y, traitX - 14.f, spouseRect.y + spouseRect.h);

            traitIconRect = {traitX, spouseRect.y, 50.f, 50.f};
            if (SDL_Texture *icon = GetWifeTraitIconFromVariant(spouseTrait))
                SDL_RenderTexture(renderer, icon, nullptr, &traitIconRect);
            drawLeftText(trait.name, traitX + 60.f, spouseRect.y + 12.f);

            //small icon + value
            float chipX = traitX + 60.f;
            float chipY = spouseRect.y + 32.f;
            const float chipRight = characterDetailsTopArea.x + characterDetailsTopArea.w - 10.f;
            auto wifeTraitRender = [&](SDL_Texture *icon, float value, bool bPercent) {
                if (value == 0.f) return;
                std::string str = (value > 0.f ? "+" : "") + std::to_string((int) std::round(value));
                if (bPercent) str += "%";
                if (chipX + 80.f > chipRight) {
                    chipX = traitX + 60.f;
                    chipY += 26.f;
                }
                SDL_FRect r = {chipX, chipY, 20.f, 20.f};
                if (icon) SDL_RenderTexture(renderer, icon, nullptr, &r);
                drawLeftText(str, chipX + 24.f, chipY + 10.f);
                chipX += 80.f;
            };

            wifeTraitRender(trait.publicOrderModifier >= 0 ? gamePublicOrderPositifTexture : gamePublicOrderNegatifTexture,(float) trait.publicOrderModifier, false);
            wifeTraitRender(gamePopulationGrowth, (trait.pregnantChance - 1.f) * 100.f, true);
            wifeTraitRender(gamePopulationGrowth, (trait.illegitimateChance - 1.f) * 100.f, true);
            wifeTraitRender(hierarchyInfluenceIcon, (float) trait.influenceBonus, false);
            wifeTraitRender(hierarchyLoyaltyIcon, (float) trait.loyaltyBonus, false);
            wifeTraitRender(gameCharacterCommandIcon, (float) trait.commandBonus, false);
            wifeTraitRender(gameCharacterGovernanceIcon, (float) trait.governanceBonus, false);
            wifeTraitRender(gameCharacterZealIcon, (float) trait.zealBonus, false);
            wifeTraitRender(gameFactionAllegianceIcon, (float) trait.factionAllegiance, false);
            wifeTraitRender(gameUsurperAllegianceIcon, (float) trait.usurperAllegiance, false);
            wifeTraitRender(friendshipDiplomacyIconTexture, (float) trait.diplomacyModifier, false);
            wifeTraitRender(gameCorruptionIcon, trait.corruptionModifier * 100.f, true);
            wifeTraitRender(gameCoinMoneyTexture, trait.incomeModifier * 100.f, true);
            wifeTraitRender(gameCoinMoneyTexture, trait.commerceIncomeModifier * 100.f, true);
            wifeTraitRender(gameResearchRateIcon, trait.researchRateModifier * 100.f, true);
            wifeTraitRender(gameGoodsStorageUiIcon, (float) trait.suppliesBonus, false);
            wifeTraitRender(gameSiegeHoldoutBonusIcon, (float) trait.siegeHoldoutBonus, false);
        }


        //Title plate
        const float titlePlateW = 450.f;
        const float titlePlateH = 40.f;
        SDL_FRect titleFaction = {960.f - titlePlateW / 2.f,characterDetailsBackground.y - titlePlateH / 2.f,titlePlateW, titlePlateH};
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderFillRect(renderer, &titleFaction);
        SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
        SDL_RenderRect(renderer, &titleFaction);
        drawTextCentered(gameFamilyHierarchyTitleText, GetSelectedCharacterName(), titleFaction, white);

        //3 areas effects summary, traits & items, followers()
        float cardMargin = 0.f;
        float cardGap = 2.f;
        float cardsTopY = characterDetailsTopArea.y + characterDetailsTopArea.h;
        float cardsAreaW = characterDetailsTopArea.w - cardMargin * 2.f;
        float cardW = (cardsAreaW - cardGap * 2.f) / 3.f;//3 areas
        float cardH = characterDetailsBackground.h - characterDetailsTopArea.h - 40.f;

        //for loop to generate 3 areas
        for (int slot = 0; slot < 3; slot++) {
            float cardX = characterDetailsTopArea.x + cardMargin + slot * (cardW + cardGap);
            float cardY = cardsTopY;

            //background for 1 slot
            SDL_FRect cardRect = {cardX, cardY, cardW, cardH};
            SDL_SetRenderDrawColor(renderer, 25, 25, 25, 255);
            SDL_RenderFillRect(renderer, &cardRect);
            SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
            SDL_RenderRect(renderer, &cardRect);

            //Title area for each slot
            SDL_FRect cardTitleBar = {cardX, cardY, cardW, 40.f};
            SDL_SetRenderDrawColor(renderer, 70, 70 ,70, 255);
            SDL_RenderFillRect(renderer, &cardTitleBar);
            const char *cardTitles[3] = {"Effects Summary", "Traits & Items", "Followers"};
            drawTextCentered(gameFamilyHierarchySousTitleText, cardTitles[slot], cardTitleBar, white);
        }


        // accept / quit buttons
        float mouseX, mouseY, logicX, logicY;
        SDL_GetMouseState(&mouseX, &mouseY);
        SDL_RenderCoordinatesFromWindow(renderer, mouseX, mouseY, &logicX, &logicY);

        auto drawButton = [&](const Circle& button, SDL_Texture* texture, const char* label) {
            const bool bHovered = ClickInsideCircle(logicX, logicY, button);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
            SDL_SetTextureAlphaMod(texture, bHovered ? 255 : 200);
            RenderBoutonCercle(button, nullptr, texture, 0, 0, 0);
            SDL_SetTextureAlphaMod(texture, 255);
            if (!bHovered) return;

            //tooltip
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
            TTF_SetTextString(gameFamilyHierarchyDescText, label, 0);
            int w = 0, h = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &w, &h);
            SDL_FRect tip = {logicX + 15.f, logicY - (h + 10.f) / 2.f, w + 16.f, h + 10.f};
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_RenderFillRect(renderer, &tip);
            SDL_SetRenderDrawColor(renderer, 40, 90, 110, 255);
            SDL_RenderRect(renderer, &tip);
            TTF_SetTextColor(gameFamilyHierarchyDescText, 240, 240, 240, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, tip.x + 8.f, tip.y + 5.f);
        };

        drawButton(characterDetailsAcceptButton, gameMakeDealTexture, "Accept");
        drawButton(characterDetailsCloseButton, gameQuitDealTexture, "Quit");

        const LeaderAndNobleTraits* hoveredMaleTrait = nullptr; //tooltip is drawn at the end
        {//Male Traits
            //same order as enum LeaderAndNobleTraitsType
            SDL_Texture *maleTraitsIcons[kMaleTraitsTypeCount] = {
                hierarchyMaleTraitsExperiencePanel, hierarchyMaleTraitsHeroicPanel, hierarchyMaleTraitsLegendaryPanel,
                hierarchyMaleTraitsPersonalityPanel, hierarchyMaleTraitsSinfulPanel, hierarchyMaleTraitsWisePanel,
                hierarchyMaleTraitsIndustriousPanel, hierarchyMaleTraitsNoblePanel, hierarchyMaleTraitsVirtuousPanel,
                hierarchyMaleTraitsBrutishPanel
            };

            const float traitCardX = characterDetailsTopArea.x + cardMargin + (cardW + cardGap);//middle card
            const float traitPad = 20.f;
            const float traitGap = 16.f;
            const float traitW = cardW - traitPad * 2.f;
            const SDL_FPoint traitMousePt = {logicX, logicY};
            float traitY = cardsTopY + 40.f + traitGap;//under the title bar

            for (LeaderAndNobleTraitsType type : shownStats.traits) {
                const LeaderAndNobleTraits& trait = GetLeaderAndNobleTraits()[(int)type];
                SDL_Texture* texture = maleTraitsIcons[(int)type];

                //keep the proportions of the texture
                float texW = 0.f, texH = 0.f;
                float traitH = 90.f;
                if (texture && SDL_GetTextureSize(texture, &texW, &texH) && texW > 0.f)
                    traitH = std::min(160.f, traitW * texH / texW);

                const SDL_FRect traitRect = {traitCardX + traitPad, traitY, traitW, traitH};
                SDL_SetRenderDrawColor(renderer, 70, 55, 35, 255);//visible if the texture is missing
                SDL_RenderFillRect(renderer, &traitRect);
                if (texture) SDL_RenderTexture(renderer, texture, nullptr, &traitRect);

                const bool bHovered = SDL_PointInRectFloat(&traitMousePt, &traitRect);
                if (bHovered) hoveredMaleTrait = &trait;
                const Uint8 edge = bHovered ? 240 : 120;
                SDL_SetRenderDrawColor(renderer, edge, edge, edge, 255);
                SDL_RenderRect(renderer, &traitRect);

                //name with a shadow so it stays readable on the art
                TTF_SetTextWrapWidth(gameFamilyHierarchyTitleText, 0);
                TTF_SetTextString(gameFamilyHierarchyTitleText, trait.name, 0);
                int nameW = 0, nameH = 0;
                TTF_GetTextSize(gameFamilyHierarchyTitleText, &nameW, &nameH);
                const float nameX = traitRect.x + 20.f;
                const float nameY = traitRect.y + (traitRect.h - nameH) / 2.f;
                TTF_SetTextColor(gameFamilyHierarchyTitleText, 0, 0, 0, 255);
                TTF_DrawRendererText(gameFamilyHierarchyTitleText, nameX + 2.f, nameY + 2.f);
                TTF_SetTextColor(gameFamilyHierarchyTitleText, 255, 255, 255, 255);
                TTF_DrawRendererText(gameFamilyHierarchyTitleText, nameX, nameY);

                traitY += traitH + traitGap;
            }
        }


        { //FOLLOWERS
            const CharacterFollowers& followers = (selectedFamilyCharacter == FamilyHierarchyUIType::BabyChild) ? baby[selectedBabyIndex].followers : leaderFollowers;

            //same order as enum FollowersTraitsType
            SDL_Texture* followerIcons[kFollowerTypeCount] = {
                hierarchyFollowerChampionIcon, hierarchyFollowerScribeIcon, hierarchyFollowerBardIcon,
                hierarchyFollowerForagerIcon, hierarchyFollowerPillagerIcon, hierarchyFollowerQuartermasterIcon,
                hierarchyFollowerPriestIcon, hierarchyFollowerSiegeEngineerIcon
            };

            struct Effect { SDL_Texture* icon; std::string value; std::string text; };

            //turns the non-zero fields of a trait into rows (nullptr icon = blue  dot)
            auto buildEffects = [&](const FollowersTraits& followersTrait) {
                std::vector<Effect> effects;
                auto add = [&](SDL_Texture* icon, int v, const char* text, const char* suffix = "") {
                    if (v == 0) return;
                    const std::string value = (v > 0 ? "+" : "") + std::to_string(v) + suffix;
                    effects.push_back({icon, value, value + " " + text});
                };
                //multipliers: 1.10f = +10%, -1.10f = -10%, 0 = unused
                auto addPct = [&](SDL_Texture* icon, float m, const char* text) {
                    if (m == 0.f) return;
                    const int pct = (int)std::round((std::fabs(m) - 1.f) * 100.f);
                    add(icon, m < 0.f ? -pct : pct, text, "%");
                };
                auto addFlag = [&](SDL_Texture* icon, bool on, const char* text) {
                    if (on) effects.push_back({icon, "", text});
                };

                //Champion
                add(gameCharacterCommandIcon, followersTrait.command, "Command");
                addPct(nullptr, followersTrait.commanderArmour, "Armour for the commander's unit (commanded army)");
                addPct(nullptr, followersTrait.commanderChargeBonus, "Charge bonus for the commander's unit (commanded army)");
                add(nullptr, followersTrait.commanderMeleeSkill, "Melee skill for the commander's unit (commanded army)");
                //Scribe
                add(gameTurnAmountTexture, followersTrait.constructionTimeTB, "Construction time (local province)");
                addPct(gameCoinMoneyTexture, followersTrait.incomeBonusAll, "Income from all sources (local province)");
                add(gameCharacterGovernanceIcon, followersTrait.governance, "Governance");
                //Bard
                add(hierarchyInfluenceIcon, followersTrait.fame, "Fame");
                addPct(gamePopulationGrowth, followersTrait.unitReplenishmentMultiplier, "Unit replenishment (commanded force or own armies in governed province)");
                add(gameCharacterZealIcon, followersTrait.zeal, "Zeal");
                add(nullptr, followersTrait.commanderMorale, "Morale (commanded army)");
                //Forager
                addFlag(nullptr, followersTrait.bImmuneSnowAttrition, "Immune to snow attrition (commanded force or own armies in governed province)");
                add(gameFoodIconUi, followersTrait.foodProduction, "Food production (local province)");
                add(gameFoodIconUi, followersTrait.foodProductionEnemyProvince, "Food production (local enemy province)");
                //Pillager
                add(gameGoodsStorageUiIcon, followersTrait.supplies, "Supplies (commanded force or own armies in governed province)");
                addPct(gameCoinMoneyTexture, followersTrait.incomeRaidingSacking, "Income from raiding and sacking (commanded army)");
                addFlag(nullptr, followersTrait.bStopForeignReplenishment, "Stops foreign replenishment (in province)");
                add(gameGoodsStorageUiIcon, followersTrait.enemySupplies, "Enemy supplies (local province)");
                add(nullptr, followersTrait.enemyMorale, "Enemy morale (local province)");
                //Quartermaster
                addPct(nullptr, followersTrait.campaignMovementRange, "Campaign movement range");
                addPct(gameCoinMoneyTexture, followersTrait.upkeepCostUnits, "Unit upkeep (commanded force or own armies in governed province)");
                addPct(gameCoinMoneyTexture, followersTrait.recruitmentCostUnits, "Recruitment cost (commanded force or own armies in governed province)");
                //Priest
                add(gameFactionAllegianceIcon, followersTrait.factionAllegiance, "Faction allegiance");
                addPct(nullptr, followersTrait.enemyCampaignMovementRange, "Enemy campaign movement range (local province)");
                addFlag(nullptr, followersTrait.bEnemyUnitAttrition, "Enemy units suffer attrition (local province)");
                add(hierarchyLoyaltyIcon, followersTrait.loyalty, "Loyalty");
                add(gamePublicOrderNegatifTexture, followersTrait.publicOrderEnemy, "Public order (local enemy province)");
                //Siege Engineer
                addPct(nullptr, followersTrait.catapultsAmmunition, "Catapult ammunition (commanded force)");
                addPct(nullptr, followersTrait.catapultsRange, "Catapult range (commanded force)");
                add(gameSiegeHoldoutBonusIcon, followersTrait.siegeHoldoutTime, "Siege holdout time (local settlement)");
                add(nullptr, followersTrait.unitMoraleUnderSiege, "Unit morale under siege (local settlement)");
                add(gameSiegeHoldoutBonusIcon, followersTrait.enemySiegeHoldoutTime, "Enemy siege holdout time (enemy in province)");
                return effects;
            };

            auto drawEffectIcon = [&](SDL_Texture* icon, const SDL_FRect& r) {
                if (icon) { SDL_RenderTexture(renderer, icon, nullptr, &r); return; }
                SDL_SetRenderDrawColor(renderer, 40, 110, 170, 255);
                RenderCircle(r.x + r.w / 2.f, r.y + r.h / 2.f, r.w / 3.f);
            };

            //LIST
            const float followerCardX = characterDetailsTopArea.x + cardMargin + 2.f * (cardW + cardGap);
            const float listTop = cardsTopY + 44.f; //under the "Followers" title bar
            const float followerRowH = (cardH - 48.f) / kFollowerTypeCount;
            const float iconBox = followerRowH - 8.f;
            const SDL_FPoint mousePt = {logicX, logicY};
            const FollowersTraits* hoveredTrait = nullptr;

            for (int i = 0; i < kFollowerTypeCount; i++) {
                const FollowersTraitsType type = (FollowersTraitsType)i;
                const int level = std::clamp(followers.levels[i], 0, 5);
                const FollowersTraits* info = FindFollowerTrait(type, std::max(level, 1));
                if (!info) continue;
                const float rowY = listTop + i * followerRowH;

                //portrait, grey while not owned
                SDL_FRect iconRect = {followerCardX + 10.f, rowY + 4.f, iconBox, iconBox};
                SDL_SetRenderDrawColor(renderer, 45, 45, 45, 255);
                SDL_RenderFillRect(renderer, &iconRect);
                SDL_Texture* portraitTex = level > 0 ? followerIcons[i] : GetGrayscaleTexture(followerIcons[i]);
                if (portraitTex) SDL_RenderTexture(renderer, portraitTex, nullptr, &iconRect);
                SDL_SetRenderDrawColor(renderer, 140, 140, 140, 255);
                SDL_RenderRect(renderer, &iconRect);

                const float textX = iconRect.x + iconRect.w + 12.f;
                drawLeftText(info->name, textX, rowY + 18.f);

                //current bonuses under the name
                if (level > 0) {
                    float chipX = textX;
                    const float chipY = rowY + followerRowH - 26.f;
                    for (const Effect& e : buildEffects(*info)) {
                        if (e.value.empty()) continue;
                        SDL_FRect r = {chipX, chipY, 18.f, 18.f};
                        drawEffectIcon(e.icon, r);
                        TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
                        TTF_SetTextString(gameFamilyHierarchyDescText, e.value.c_str(), 0);
                        TTF_SetTextColor(gameFamilyHierarchyDescText, 235, 230, 210, 255);
                        int w = 0, h = 0;
                        TTF_GetTextSize(gameFamilyHierarchyDescText, &w, &h);
                        TTF_DrawRendererText(gameFamilyHierarchyDescText, chipX + 21.f, chipY + (18.f - h) / 2.f);
                        chipX += 31.f + w;
                    }
                }

                //hover portrait/name -> current level (level 1 if not owned)
                SDL_FRect nameArea = {iconRect.x, rowY, 230.f, followerRowH};
                if (SDL_PointInRectFloat(&mousePt, &nameArea)) hoveredTrait = info;

                //5 level diamonds, hover one it shows that level bonuses
                const float dW = 12.f, dH = 16.f, dGap = 34.f;
                const float diamondY = rowY + 18.f;
                for (int lv = 1; lv <= 5; lv++) {
                    const float cx = followerCardX + cardW - 22.f - (5 - lv) * dGap;
                    SDL_FRect hit = {cx - dGap / 2.f, diamondY - dH, dGap, dH * 2.f};
                    const bool bHovered = SDL_PointInRectFloat(&mousePt, &hit);

                    if (lv <= level) SDL_SetRenderDrawColor(renderer, 220, 180, 40, 255);
                    else SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);
                    for (float dy = -dH; dy <= dH; dy += 1.f) {
                        const float half = dW * (1.f - std::fabs(dy) / dH);
                        SDL_RenderLine(renderer, cx - half, diamondY + dy, cx + half, diamondY + dy);
                    }
                    const Uint8 edge = bHovered ? 240 : 120;
                    SDL_SetRenderDrawColor(renderer, edge, edge, edge, 255);
                    const SDL_FPoint pts[5] = {{cx, diamondY - dH}, {cx + dW, diamondY}, {cx, diamondY + dH},
                                               {cx - dW, diamondY}, {cx, diamondY - dH}};
                    SDL_RenderLines(renderer, pts, 5);

                    if (bHovered) hoveredTrait = FindFollowerTrait(type, lv);
                }
            }

            //TOOLTIP
            if (hoveredTrait) {
                const std::vector<Effect> effects = buildEffects(*hoveredTrait);
                const float tipW = 430.f, pad = 14.f, effectIconSize = 22.f;
                const float effectTextW = tipW - pad * 2.f - effectIconSize - 10.f;

                //measure the italic description
                TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_ITALIC);
                TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)(tipW - pad * 2.f));
                TTF_SetTextString(gameFamilyHierarchyDescText, hoveredTrait->desc, 0);
                int descW = 0, descH = 0;
                TTF_GetTextSize(gameFamilyHierarchyDescText, &descW, &descH);
                TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_NORMAL);

                //measure every effect row
                std::vector<float> rowHeights;
                float effectsH = 0.f;
                TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)effectTextW);
                for (const Effect& e : effects) {
                    TTF_SetTextString(gameFamilyHierarchyDescText, e.text.c_str(), 0);
                    int w = 0, h = 0;
                    TTF_GetTextSize(gameFamilyHierarchyDescText, &w, &h);
                    rowHeights.push_back(std::max((float)h, effectIconSize) + 10.f);
                    effectsH += rowHeights.back();
                }

                const float tipH = 46.f + descH + 12.f + 40.f + effectsH + 6.f;
                const float tipX = std::clamp(logicX - tipW + 20.f, 5.f, 1915.f - tipW);
                float tipY = logicY + 22.f;
                if (tipY + tipH > 1075.f) tipY = logicY - tipH - 12.f;
                tipY = std::max(tipY, 5.f);

                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_FRect tipBg = {tipX, tipY, tipW, tipH};
                SDL_SetRenderDrawColor(renderer, 12, 10, 8, 245);
                SDL_RenderFillRect(renderer, &tipBg);
                SDL_SetRenderDrawColor(renderer, 110, 110, 110, 255);
                SDL_RenderRect(renderer, &tipBg);

                auto divider = [&](float y) {
                    const float l = tipX + pad, rt = tipX + tipW - pad;
                    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
                    SDL_RenderLine(renderer, l, y, rt, y);
                    SDL_RenderLine(renderer, l, y, l + 5.f, y - 3.f);
                    SDL_RenderLine(renderer, l, y, l + 5.f, y + 3.f);
                    SDL_RenderLine(renderer, rt, y, rt - 5.f, y - 3.f);
                    SDL_RenderLine(renderer, rt, y, rt - 5.f, y + 3.f);
                };

                drawTextCentered(gameFamilyHierarchySousTitleText, hoveredTrait->name, {tipX, tipY, tipW, 36.f}, white);
                divider(tipY + 36.f);

                float lineY = tipY + 46.f;
                TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_ITALIC);
                TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)(tipW - pad * 2.f));
                TTF_SetTextString(gameFamilyHierarchyDescText, hoveredTrait->desc, 0);
                TTF_SetTextColor(gameFamilyHierarchyDescText, 232, 215, 150, 255);
                TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + pad, lineY);
                TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_NORMAL);
                lineY += descH + 12.f;

                const std::string levelStr = "Level " + std::to_string(hoveredTrait->level);
                drawTextCentered(gameFamilyHierarchySousTitleText, levelStr.c_str(), {tipX, lineY, tipW, 26.f}, white);
                divider(lineY + 30.f);
                lineY += 40.f;

                TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)effectTextW);
                for (int i = 0; i < (int)effects.size(); i++) {
                    SDL_FRect r = {tipX + pad, lineY + 2.f, effectIconSize, effectIconSize};
                    drawEffectIcon(effects[i].icon, r);
                    TTF_SetTextString(gameFamilyHierarchyDescText, effects[i].text.c_str(), 0);
                    TTF_SetTextColor(gameFamilyHierarchyDescText, 235, 230, 210, 255);
                    TTF_DrawRendererText(gameFamilyHierarchyDescText, r.x + effectIconSize + 10.f, lineY + 3.f);
                    lineY += rowHeights[i];
                }
                TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0); //shared text, reset
            }
        }
        //Trait tooltip
        if (hoveredMaleTrait) {
            const float tipW = 360.f, pad = 14.f, titleH = 36.f;

            TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_ITALIC);
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, (int)(tipW - pad * 2.f));
            TTF_SetTextString(gameFamilyHierarchyDescText, hoveredMaleTrait->desc, 0);
            int descW = 0, descH = 0;
            TTF_GetTextSize(gameFamilyHierarchyDescText, &descW, &descH);

            const float tipH = titleH + descH + pad * 2.f;
            const float tipX = std::clamp(logicX + 20.f, 5.f, 1915.f - tipW);
            const float tipY = std::clamp(logicY + 20.f, 5.f, 1075.f - tipH);

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            const SDL_FRect tipBg = {tipX, tipY, tipW, tipH};
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 245);
            SDL_RenderFillRect(renderer, &tipBg);
            SDL_SetRenderDrawColor(renderer, 110, 110, 110, 255);
            SDL_RenderRect(renderer, &tipBg);
            SDL_RenderLine(renderer, tipX + pad, tipY + titleH, tipX + tipW - pad, tipY + titleH);

            drawTextCentered(gameFamilyHierarchySousTitleText, hoveredMaleTrait->name, {tipX, tipY, tipW, titleH}, white);

            TTF_SetTextColor(gameFamilyHierarchyDescText, 232, 215, 150, 255);
            TTF_DrawRendererText(gameFamilyHierarchyDescText, tipX + pad, tipY + titleH + pad);

            //shared font and text, reset
            TTF_SetFontStyle(gameFamilyHierarchyDescFont, TTF_STYLE_NORMAL);
            TTF_SetTextWrapWidth(gameFamilyHierarchyDescText, 0);
        }

    }

    //Reset button only reset the camera position. no need a fonction for that
    //Done with INIT



    //Fonction to pick a random WorldEvent
    WorldEventsType PickRandomWorldEvents() {
        std::vector<WorldEventsType> allEvents = {
            WorldEventsType::Storm,
            WorldEventsType::Earthquake,
            WorldEventsType::Drought,
            WorldEventsType::Plague,
            WorldEventsType::Fire,
            WorldEventsType::PoorPopulation,
            WorldEventsType::GoodHarvest,
            WorldEventsType::MiraculousFishCatch,
            WorldEventsType::FavorableWinds,
            WorldEventsType::Justice,
            WorldEventsType::NewInvension,
            WorldEventsType::WarSign,
        };
        int idx = (int)SDL_rand((int)allEvents.size());
        return allEvents[idx];
    }


    // Returns the data of the event currently affecting stats. nullptr if none
    const WorldEventsData* GetActiveWorldEventData() const {
        if (activeWorldEventTurnsRemaining <= 0) return nullptr;
        return GetWorldEventData(currentWorldsEvent);
    }
public:
    //Justice choice
    void ResolveJusticeChoice(bool bProtect) {
        if (bJusticeChoiceResolved) return;
        bJusticeChoiceResolved = true;
        justiceChoiceMade = bProtect ? 1:2;//between protect and deliver
        if (bProtect) player.AddGold(2500);
    }
private:
int GetJusticePublicOrderModifier() const {
    if (currentWorldsEvent != WorldEventsType::Justice || !bJusticeChoiceResolved) return 0;
    return (justiceChoiceMade == 1) ? -4 : 2;
}
float GetJusticePaysantryGrowthMultiplier() const {
    if (currentWorldsEvent != WorldEventsType::Justice || !bJusticeChoiceResolved) return 1.0f;
    return (justiceChoiceMade == 1) ? 0.5f : 1.0f;
}
float GetJusticeNobilityGrowthMultiplier() const {
    if (currentWorldsEvent != WorldEventsType::Justice || !bJusticeChoiceResolved) return 1.0f;
    return (justiceChoiceMade == 2) ? 0.5f : 1.0f;
}

void RenderJusticeChoicePreview(float x, float rightEdge, float startY, float rowH) {
    float lineY = startY;
    const float iconSize = std::clamp(rowH - 4.f, 12.f, 18.f);

    auto drawHeader = [&](const char* label, SDL_Color color) {
        TTF_SetTextString(gameWorldEventsDescText, label, 0);
        TTF_SetTextColor(gameWorldEventsDescText, color.r, color.g, color.b, 255);
        TTF_DrawRendererText(gameWorldEventsDescText, x, lineY);
        lineY += rowH;
    };
    auto drawRow = [&](SDL_Texture* icon, const char* label, const std::string& valStr, bool positive) {
        SDL_FRect iconRect = {x, lineY, iconSize, iconSize};
        if (icon) SDL_RenderTexture(renderer, icon, nullptr, &iconRect);

        TTF_SetTextString(gameWorldEventsDescText, label, 0);
        TTF_SetTextColor(gameWorldEventsDescText, 20, 20, 20, 255);
        TTF_DrawRendererText(gameWorldEventsDescText, x + iconSize + 6.f, lineY + 1.f);

        TTF_SetTextString(gameWorldEventsDescText, valStr.c_str(), 0);
        TTF_SetTextColor(gameWorldEventsDescText, positive ? 30 : 180, positive ? 140 : 30, 30, 255);
        int vw, vh;
        TTF_GetTextSize(gameWorldEventsDescText, &vw, &vh);
        TTF_DrawRendererText(gameWorldEventsDescText, rightEdge - vw, lineY + 1.f);
        lineY += rowH;
    };

    drawHeader("If you Protect him:", {60, 130, 210, 255});
    drawRow(gamePublicOrderNegatifTexture, "Public Order", "-4", false);
    drawRow(gamePopulationGrowth, "Paysantry Growth", "-50%", false);
    drawRow(gameCoinMoneyTexture, "Gold", "+2500", true);

    lineY += 6.f;

    drawHeader("If you Deliver him:", {200, 60, 60, 255});
    drawRow(gamePublicOrderPositifTexture, "Public Order", "+2", true);
    drawRow(gamePopulationGrowth, "Nobility Growth", "-50%", false);
}

    // counts how many effect rows a worldEvent has
    int AmountWorldEventsEffectRows(const WorldEventsData *d) {
        int count = 1; // duration always shown

        if (d->publicOrderModifier != 0) count++;
        bool usesBuildingDamage = (currentWorldsEvent == WorldEventsType::Earthquake || currentWorldsEvent == WorldEventsType::Fire);
        if (usesBuildingDamage) count++;
        if (d->foodProductionFarmMultiplier == d->foodProductionMaritimeMultiplier) {
            if (d->foodProductionFarmMultiplier != 1.0f) count++;
        } else {
            if (d->foodProductionFarmMultiplier != 1.0f) count++;
            if (d->foodProductionMaritimeMultiplier != 1.0f) count++;
        }

        if (d->foodFlatBonus != 0) count++;
        if (d->resourceFishingProductionMultiplier != 1.0f) count++;

        bool incomeAllSame =
            d->goldIncomeFarmMultiplier == d->goldIncomeCommerceMultiplier &&
            d->goldIncomeFarmMultiplier == d->goldIncomeIndustryMultiplier &&
            d->goldIncomeFarmMultiplier == d->goldIncomeReligionMultiplier &&
            d->goldIncomeFarmMultiplier == d->goldIncomeMaritimeMultiplier;
        if (incomeAllSame) {
            if (d->goldIncomeFarmMultiplier != 1.0f) count++;
        } else {
            if (d->goldIncomeCommerceMultiplier != 1.0f) count++;
            if (d->goldIncomeFarmMultiplier != 1.0f) count++;
            if (d->goldIncomeIndustryMultiplier != 1.0f) count++;
            if (d->goldIncomeReligionMultiplier != 1.0f) count++;
            if (d->goldIncomeMaritimeMultiplier != 1.0f) count++;
        }

        if (d->goldFlatBonus != 0) count++;

        bool growthAllSame =
            d->populationGrowthPaysantryMultiplier == d->populationGrowthNobilityMultiplier &&
            d->populationGrowthPaysantryMultiplier == d->populationGrowthClergyMultiplier;
        if (growthAllSame) {
            if (d->populationGrowthPaysantryMultiplier != 1.0f) count++;
        } else {
            if (d->populationGrowthPaysantryMultiplier != 1.0f) count++;
            if (d->populationGrowthNobilityMultiplier != 1.0f) count++;
            if (d->populationGrowthClergyMultiplier != 1.0f) count++;
        }

        bool deathAllSame =
            d->populationDeathPaysantryMultiplier == d->populationDeathNobilityMultiplier &&
            d->populationDeathPaysantryMultiplier == d->populationDeathClergyMultiplier;
        if (deathAllSame) {
            if (d->populationDeathPaysantryMultiplier != 1.0f) count++;
        } else {
            if (d->populationDeathPaysantryMultiplier != 1.0f) count++;
            if (d->populationDeathNobilityMultiplier != 1.0f) count++;
            if (d->populationDeathClergyMultiplier != 1.0f) count++;
        }

        return count;
    }
// draws icon + label + value for every non-default field of a world event
void RenderWorldEventEffectRows(const WorldEventsData* data, float x, float rightEdge, float startY, float rowH) {
    float lineY = startY;
    const float iconSize = std::clamp(rowH - 4.f, 12.f, 18.f);

    auto drawRow = [&](SDL_Texture* icon, const char* label, const std::string& valStr, bool positive) {
        SDL_FRect iconRect = {x, lineY, iconSize, iconSize};
        if (icon) SDL_RenderTexture(renderer, icon, nullptr, &iconRect);

        TTF_SetTextString(gameWorldEventsDescText, label, 0);
        TTF_SetTextColor(gameWorldEventsDescText, 20, 20, 20, 255);
        TTF_DrawRendererText(gameWorldEventsDescText, x + iconSize + 6.f, lineY + 1.f);

        TTF_SetTextString(gameWorldEventsDescText, valStr.c_str(), 0);
        if (positive) TTF_SetTextColor(gameWorldEventsDescText, 30, 140, 30, 255);
        else TTF_SetTextColor(gameWorldEventsDescText, 180, 30, 30, 255);
        int vw, vh;
        TTF_GetTextSize(gameWorldEventsDescText, &vw, &vh);
        TTF_DrawRendererText(gameWorldEventsDescText, rightEdge - vw, lineY + 1.f);

        lineY += rowH;
    };

    auto drawPctRow = [&](SDL_Texture* icon, const char* label, float multiplier, bool higherIsGood) {
        if (multiplier == 1.0f) return;
        int pct = (int)std::round((multiplier - 1.0f) * 100.f);
        std::string v = (pct >= 0 ? "+" : "") + std::to_string(pct) + "%";
        bool positive = higherIsGood ? (pct >= 0) : (pct < 0);
        drawRow(icon, label, v, positive);
    };

    // Duration always shown neutral color
    {
        std::string durStr = std::to_string(data->durationTurns) + " turns";
        SDL_FRect iconRect = {x, lineY, iconSize, iconSize};
        SDL_RenderTexture(renderer, gameTurnAmountTexture, nullptr, &iconRect);
        TTF_SetTextString(gameWorldEventsDescText, "Duration", 0);
        TTF_SetTextColor(gameWorldEventsDescText, 20, 20, 20, 255);
        TTF_DrawRendererText(gameWorldEventsDescText, x + iconSize + 6.f, lineY + 1.f);
        TTF_SetTextString(gameWorldEventsDescText, durStr.c_str(), 0);
        TTF_SetTextColor(gameWorldEventsDescText, 60, 60, 60, 255);
        int vw, vh;
        TTF_GetTextSize(gameWorldEventsDescText, &vw, &vh);
        TTF_DrawRendererText(gameWorldEventsDescText, rightEdge - vw, lineY + 1.f);
        lineY += rowH;
    }

    if (data->publicOrderModifier != 0) {
        bool pos = data->publicOrderModifier > 0;
        std::string v = (pos ? "+" : "") + std::to_string(data->publicOrderModifier);
        drawRow(pos ? gamePublicOrderPositifTexture : gamePublicOrderNegatifTexture, "Public Order", v, pos);
    }

    bool usesBuildingDamage = (currentWorldsEvent == WorldEventsType::Earthquake || currentWorldsEvent == WorldEventsType::Fire);
    if (usesBuildingDamage) {
        drawRow(gameRepairBuildingButtonIconUi, "Buildings Damaged", "Yes", false);
    }

    if (data->foodProductionFarmMultiplier == data->foodProductionMaritimeMultiplier) {
        drawPctRow(gameFoodIconUi, "Food Production (All)", data->foodProductionFarmMultiplier, true);
    } else {
        drawPctRow(gameFoodIconUi, "Food Production (Farm)", data->foodProductionFarmMultiplier, true);
        drawPctRow(gameFoodIconUi, "Food Production (Maritime)", data->foodProductionMaritimeMultiplier, true);
    }

    if (data->foodFlatBonus != 0) {
        bool pos = data->foodFlatBonus > 0;
        std::string v = (pos ? "+" : "") + std::to_string(data->foodFlatBonus);
        drawRow(gameFoodIconUi, "Food Bonus", v, pos);
    }
    if (data->resourceFishingProductionMultiplier != 1.0f) {
        int pct = (int)std::round((data->resourceFishingProductionMultiplier - 1.0f) * 100.f);
        std::string v = (pct >= 0 ? "+" : "") + std::to_string(pct) + "%";
        drawRow(gameResourceFishIconTexture, "Fish Production", v, pct >= 0);
    }

    bool incomeAllSame =
        data->goldIncomeFarmMultiplier == data->goldIncomeCommerceMultiplier &&
        data->goldIncomeFarmMultiplier == data->goldIncomeIndustryMultiplier &&
        data->goldIncomeFarmMultiplier == data->goldIncomeReligionMultiplier &&
        data->goldIncomeFarmMultiplier == data->goldIncomeMaritimeMultiplier;

    if (incomeAllSame) {
        drawPctRow(gameCoinMoneyTexture, "Income (All)", data->goldIncomeFarmMultiplier, true);
    } else {
        drawPctRow(gameCoinMoneyTexture, "Income (Commerce)", data->goldIncomeCommerceMultiplier, true);
        drawPctRow(gameCoinMoneyTexture, "Income (Farm)", data->goldIncomeFarmMultiplier, true);
        drawPctRow(gameCoinMoneyTexture, "Income (Industry)", data->goldIncomeIndustryMultiplier, true);
        drawPctRow(gameCoinMoneyTexture, "Income (Religion)", data->goldIncomeReligionMultiplier, true);
        drawPctRow(gameCoinMoneyTexture, "Income (Maritime)", data->goldIncomeMaritimeMultiplier, true);
    }

    if (data->goldFlatBonus != 0) {
        bool pos = data->goldFlatBonus > 0;
        std::string v = (pos ? "+" : "") + std::to_string(data->goldFlatBonus);
        drawRow(gameCoinMoneyTexture, "Gold Bonus", v, pos);
    }

    bool growthAllSame =
        data->populationGrowthPaysantryMultiplier == data->populationGrowthNobilityMultiplier &&
        data->populationGrowthPaysantryMultiplier == data->populationGrowthClergyMultiplier;

    if (growthAllSame) {
        drawPctRow(gamePopulationGrowth, "Population Growth (All Classes)", data->populationGrowthPaysantryMultiplier, true);
    } else {
        drawPctRow(gamePopulationGrowth, "Paysantry Growth", data->populationGrowthPaysantryMultiplier, true);
        drawPctRow(gamePopulationGrowth, "Nobility Growth", data->populationGrowthNobilityMultiplier, true);
        drawPctRow(gamePopulationGrowth, "Clergy Growth", data->populationGrowthClergyMultiplier, true);
    }

        bool deathAllSame =
            data->populationDeathPaysantryMultiplier == data->populationDeathNobilityMultiplier &&
            data->populationDeathPaysantryMultiplier == data->populationDeathClergyMultiplier;

        std::string deathSuffix = "";
        if (currentWorldsEvent == WorldEventsType::Plague) deathSuffix = " (per settl.)";
        else if (currentWorldsEvent == WorldEventsType::Fire) deathSuffix = " (per settl.)";

        if (deathAllSame) {
            std::string label = "Population Death" + deathSuffix;
            drawPctRow(gamePopulationGrowth, label.c_str(), data->populationDeathPaysantryMultiplier, false);
        } else {
            std::string pLabel = "Paysantry Death" + deathSuffix;
            std::string nLabel = "Nobility Death" + deathSuffix;
            std::string cLabel = "Clergy Death" + deathSuffix;
            drawPctRow(gamePopulationGrowth, pLabel.c_str(), data->populationDeathPaysantryMultiplier, false);
            drawPctRow(gamePopulationGrowth, nLabel.c_str(), data->populationDeathNobilityMultiplier, false);
            drawPctRow(gamePopulationGrowth, cLabel.c_str(), data->populationDeathClergyMultiplier, false);
        }
    }
    //Events Popup every each random rounds
    void RenderWorldEventInfoPopup() {
    if (!bWorldEventInfoPopup) return;
    const WorldEventsData *events_data = GetWorldEventData(currentWorldsEvent);
    if (!events_data) return;

    bool bJusticeUnresolved = (currentWorldsEvent == WorldEventsType::Justice && !bJusticeChoiceResolved);
    float popupHeight = bJusticeUnresolved ? 700.f : 500.f;

    //border
    SDL_FRect WorldEventBorder = {650.f, 300.f, 700, popupHeight};
    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    SDL_RenderFillRect(renderer, &WorldEventBorder);
    //backround
    SDL_FRect WorldEventBackground = {655.f, 305.f, 690, popupHeight - 10.f};
    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    SDL_RenderFillRect(renderer, &WorldEventBackground);
    //title background
    SDL_FRect WorldEventTitleBackground = {655.f, 305.f, 690, 50};
    SDL_SetRenderDrawColor(renderer, 130, 100, 0, 255);
    SDL_RenderFillRect(renderer, &WorldEventTitleBackground);
    TTF_SetTextString(gameWorldEventsTitleText, events_data->name.c_str(), 0);
    TTF_SetTextColor(gameWorldEventsTitleText, 255, 255, 255, 255);
    int titleW, titleH;
    TTF_GetTextSize(gameWorldEventsTitleText, &titleW, &titleH);
    TTF_DrawRendererText(gameWorldEventsTitleText,
        WorldEventTitleBackground.x + (WorldEventTitleBackground.w - titleW) / 2.f,
        WorldEventTitleBackground.y + (WorldEventTitleBackground.h - titleH) / 2.f);

    SDL_Texture *worldEventIconTooltipTexture = GetWorldEventIconTooltipTexture(currentWorldsEvent);
    if (worldEventIconTooltipTexture) {
        float iconSize = 34.f;
        float iconPad  = 12.f;
        float iconY = WorldEventTitleBackground.y + (WorldEventTitleBackground.h - iconSize) / 2.f;
        SDL_FRect leftIconRect = {WorldEventTitleBackground.x + iconPad, iconY, iconSize, iconSize};
        SDL_RenderTexture(renderer, worldEventIconTooltipTexture, nullptr, &leftIconRect);
        SDL_FRect rightIconRect = {WorldEventTitleBackground.x + WorldEventTitleBackground.w - iconPad - iconSize, iconY, iconSize, iconSize};
        SDL_RenderTexture(renderer, worldEventIconTooltipTexture, nullptr, &rightIconRect);
    }

    SDL_FRect WorldEventImageBackground = {700.f, 375.f, 600, 300};
    SDL_SetRenderDrawColor(renderer, 80,120,41,255);
    SDL_RenderFillRect(renderer, &WorldEventImageBackground);
    SDL_Texture* worldEventImageTexture = GetWorldEventTexture(currentWorldsEvent);
    if (worldEventImageTexture) {
        SDL_RenderTexture(renderer, worldEventImageTexture, nullptr, &WorldEventImageBackground);
    }

    TTF_SetTextWrapWidth(gameWorldEventsDescText, 300);
    TTF_SetTextString(gameWorldEventsDescText, events_data->description.c_str(), 0);
    TTF_SetTextColor(gameWorldEventsDescText, 20, 20, 20, 255);
    TTF_DrawRendererText(gameWorldEventsDescText, 665.f, 700.f);
    TTF_SetTextWrapWidth(gameWorldEventsDescText, 0);

    float effectsX = 1050.f;
    float effectsRightEdge = 1335.f;
    float effectsAreaTop = 685.f;
    float effectsAreaBottom = WorldEventBackground.y + WorldEventBackground.h - 10.f;
    float effectsAvailableHeight = effectsAreaBottom - effectsAreaTop;

    int effectsRowCount = AmountWorldEventsEffectRows(events_data);
    float effectsRowH = (effectsRowCount > 0)? std::clamp(effectsAvailableHeight / (float)effectsRowCount, 16.f, 26.f) : 26.f;

    RenderWorldEventEffectRows(events_data, effectsX, effectsRightEdge, effectsAreaTop, effectsRowH);

    if (bJusticeUnresolved) {
        float previewStartY = effectsAreaTop + effectsRowH + 6.f;
        RenderJusticeChoicePreview(effectsX, effectsRightEdge, previewStartY, 20.f);

        float justiceButtonY = WorldEventBackground.y + WorldEventBackground.h - 60.f;
        JusticeProtectButton = {800.f, justiceButtonY, 120.f, 30.f};
        JusticeDeliverButton = {1075.f, justiceButtonY, 120.f, 30.f};

        float mouseXJ, mouseYJ;
        SDL_GetMouseState(&mouseXJ, &mouseYJ);
        float lxJ, lyJ;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXJ, mouseYJ, &lxJ, &lyJ);
        SDL_FPoint mouseJusticePt = {lxJ, lyJ};

        bool bHoveredProtect = SDL_PointInRectFloat(&mouseJusticePt, &JusticeProtectButton);
        SDL_SetRenderDrawColor(renderer, bHoveredProtect ? 60 : 40, bHoveredProtect ? 115 : 90, bHoveredProtect ? 190 : 150, 255);
        SDL_RenderFillRect(renderer, &JusticeProtectButton);
        TTF_SetTextString(gameStatUITitleText,"Protect", 0);
        TTF_SetTextColor(gameStatUITitleText, 255, 255 ,255 ,255);
        int protectW, protectH;
        TTF_GetTextSize(gameStatUITitleText, &protectW, &protectH);
        TTF_DrawRendererText(gameStatUITitleText,
            JusticeProtectButton.x + (JusticeProtectButton.w - protectW) / 2.f,
            JusticeProtectButton.y + (JusticeProtectButton.h - protectH) / 2.f);

        bool bHoveredDeliver = SDL_PointInRectFloat(&mouseJusticePt, &JusticeDeliverButton);
        SDL_SetRenderDrawColor(renderer, bHoveredDeliver ? 180 : 150, 25, 25, 255);
        SDL_RenderFillRect(renderer, &JusticeDeliverButton);
        TTF_SetTextString(gameStatUITitleText, "Deliver", 0);
        TTF_SetTextColor(gameStatUITitleText, 255, 255 ,255 ,255);
        int deliverW, deliverH;
        TTF_GetTextSize(gameStatUITitleText, &deliverW, &deliverH);
        TTF_DrawRendererText(gameStatUITitleText,
            JusticeDeliverButton.x + (JusticeDeliverButton.w - deliverW) / 2.f,
            JusticeDeliverButton.y + (JusticeDeliverButton.h - deliverH) / 2.f);

        auto drawJusticeHoverTooltip = [&](const char* text) {
            TTF_SetTextString(gameStatUIText, text, 0);
            int nameW = 0, nameH = 0;
            TTF_GetTextSize(gameStatUIText, &nameW, &nameH);
            float padX = 8.f, padY = 5.f;
            float tw = nameW + padX * 2.f;
            float th = nameH + padY * 2.f;
            float tx = lxJ + 15.f;
            float ty = lyJ - th - 10.f;
            if (tx + tw > 1915.f) tx = lxJ - tw - 15.f;
            if (ty < 5.f) ty = 5.f;

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_FRect tooltipBg = {tx, ty, tw, th};
            SDL_RenderFillRect(renderer, &tooltipBg);
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderRect(renderer, &tooltipBg);

            TTF_SetTextColor(gameStatUIText, 240, 240, 240, 255);
            TTF_DrawRendererText(gameStatUIText, tx + padX, ty + padY);
        };
        if (bHoveredProtect) drawJusticeHoverTooltip("Protect the nobleman in secret");
        else if (bHoveredDeliver) drawJusticeHoverTooltip("Deliver him to justice");

    } else {
        //mouse hovered on return button World Event
        float mouseXWEReturn;
        float mouseYWEReturn;
        SDL_GetMouseState(&mouseXWEReturn, &mouseYWEReturn);
        float lenghtXWEReturn;
        float lenghtYWEReturn;
        SDL_RenderCoordinatesFromWindow(renderer, mouseXWEReturn,mouseYWEReturn, &lenghtXWEReturn, &lenghtYWEReturn);
        SDL_FPoint mouseWEReturnPt = {lenghtXWEReturn, lenghtYWEReturn};
        bool bHoveredWEReturnButton = ClickInsideCircle(lenghtXWEReturn, lenghtYWEReturn, WorldEventsButtonReturnGame);
        //alpha modifier
        Uint8 WEReturnAlpha = bHoveredWEReturnButton ? 255:200;
        SDL_SetTextureAlphaMod(gameReturnButtons, WEReturnAlpha);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        RenderBoutonCercle(WorldEventsButtonReturnGame, nullptr, gameReturnButtons, 0, 0, 0);
        SDL_SetTextureAlphaMod(gameReturnButtons, 255);
    }
}


    //calculated the stats not null of a building (from buildingData stats/) -- If new variable added in building need to add it here too
    //int because it returns a value
    int InfoBuildingStatRows(const BuildingData *building_data) {
        int count = 0;
        if (building_data->cost != 0) {
            count++;
        }
        if (building_data->incomeBonus != 0) {
            count++;
        }
        if (building_data->upkeep != 0) {
            count++;
        }
        if (building_data->publicOrderBonus != 0) {
            count++;
        }
        if (building_data->foodProduced != 0) {
            count++;
        }
        if (building_data->foodUpkeep != 0) {
            count++;
        }
        if (building_data->foodStorage != 0) {
            count++;
        }
        //Raw resources Consume
        count += (int)building_data->resourcesConsumed.size();
        // raw resources produced
        count += (int)building_data->resourcesProduced.size();
        if (building_data->resourcesStorage != 0) {
            count++;
        }
        if (building_data->peasantryBornBonus != 0) {
            count++;
        }
        if (building_data->nobilityBornBonus != 0) {
            count++;
        }
        if (building_data->clergyTrainedBonus != 0) {
            count++;
        }
        if (building_data->peasantryDeathBonus != 0) {
            count++;
        }
        if (building_data->constructionTurns != 0) {
            count++;
        }
        return count;
    }
// draws all stats not null of a building
void RenderBuildingStatRows(const BuildingData* data, BuildingType type, float tooltipX, float rightEdge, float startY) {
    float lineY = startY;
    const float rowH = 32.f;
    const float iconSize = 14.f;

    auto drawRow = [&](SDL_Texture* icon, const char* label, const std::string& valueStr, SDL_Color valueColor) {
        SDL_FRect iconRect = {tooltipX + 8.f, lineY + 1.f, iconSize, iconSize};
        if (icon) SDL_RenderTexture(renderer, icon, nullptr, &iconRect);

        TTF_SetTextString(gameStatUIText, label, 0);
        TTF_SetTextColor(gameStatUIText, 180, 180, 180, 255);
        TTF_DrawRendererText(gameStatUIText, tooltipX + 28.f, lineY);

        TTF_SetTextString(gameStatUIText, valueStr.c_str(), 0);
        TTF_SetTextColor(gameStatUIText, valueColor.r, valueColor.g, valueColor.b, 255);
        int vw, vh;
        TTF_GetTextSize(gameStatUIText, &vw, &vh);
        TTF_DrawRendererText(gameStatUIText, rightEdge - vw, lineY);

        lineY += rowH;
    };

    if (data->cost != 0)
        drawRow(gameCoinMoneyTexture, "Cost:", std::to_string(data->cost), {220, 180, 40, 255});

   if (data->incomeBonus != 0) {
       const char* incomeLabel = "Income:";
       switch (GetTaxCategory(type)) {
           case TaxCategory::Farm:      incomeLabel = "Income(Farm):";      break;
           case TaxCategory::Commerce:  incomeLabel = "Income(Commerce):";  break;
           case TaxCategory::Industry:  incomeLabel = "Income(Industry):";  break;
           case TaxCategory::Religious: incomeLabel = "Income(Religious):"; break;
           default: break;
       }
       drawRow(gameCoinMoneyTexture, incomeLabel,(data->incomeBonus >= 0 ? "+" : "") + std::to_string(data->incomeBonus),{180, 230, 100, 255});
   }

    if (data->upkeep != 0)
        drawRow(gameCoinMoneyTexture, "Upkeep:", "-" + std::to_string(data->upkeep), {220, 60, 60, 255});

    if (data->publicOrderBonus != 0)
        drawRow(data->publicOrderBonus > 0 ? gamePublicOrderPositifTexture : gamePublicOrderNegatifTexture,
                "Public Order:", (data->publicOrderBonus >= 0 ? "+" : "") + std::to_string(data->publicOrderBonus), {71, 255, 164, 255});

    if (data->foodProduced != 0) {
        const char* foodLabel = "Food Produced:";
        switch (GetFoodCategory(type)) {
            case FoodCategory::Farm: foodLabel = "Food(Farm):";     break;
            case FoodCategory::Maritime: foodLabel = "Food(Maritime):"; break;
             default: break;
        }
        drawRow(gameFoodIconUi, foodLabel, "+" + std::to_string(data->foodProduced), {127, 255, 0, 255});
    }

    //Resources Use ~! (5 raw materials for 1 transformed);
    for (const auto &resource_consume : data->resourcesConsumed) {
        const char *consumeAmountLabel = "Raw Goods Consumed:";
        SDL_Texture *resIcon = gameResourceFishIconTexture;//default
        switch (resource_consume.type) {
            case ResourceType::Fish:consumeAmountLabel = "Fish Consumed:";
                resIcon = gameResourceFishIconTexture;
                break;
            case ResourceType::Lumber:consumeAmountLabel = "Lumber Consumed:";
                resIcon = gameResourceLumberIconTexture;
                break;
            case ResourceType::Wool:consumeAmountLabel = "Wool Consumed:";
                resIcon = gameResourceWoolIconTexture;
                break;
            case ResourceType::Iron:consumeAmountLabel = "Iron Consumed:";
                resIcon = gameResourceCopperIconTexture;
                break;
            case ResourceType::Copper:consumeAmountLabel = "Copper Consumed:";
                resIcon = gameResourceCopperIconTexture;
                break;
            case ResourceType::Tin:consumeAmountLabel = "Tin Consumed:";
                resIcon = gameResourceTinIconTexture;
                break;
            case ResourceType::Silver:consumeAmountLabel = "Silver Consumed:";
                resIcon = gameResourceSilverIconTexture;
                break;
            case ResourceType::Gold:consumeAmountLabel = "Gold Consumed:";
                resIcon = gameResourceGoldIconTexture;
                break;

            default:
                break;
        }
        drawRow(resIcon, consumeAmountLabel, "-" + std::to_string(resource_consume.consume), {255, 60, 60, 255});
    }

    //All Resources Production
    for (const auto& res : data->resourcesProduced) {
        const char* resLabel = "Resource Produced:";
        SDL_Texture* resIcon = gameResourceFishIconTexture;//default texture + name based?
        switch (res.type) {
            case ResourceType::Fish:resLabel = "Fish Produced:";
            resIcon = gameResourceFishIconTexture;
                break;
            case ResourceType::Lumber:resLabel = "Lumber Produced:";
                resIcon = gameResourceLumberIconTexture;
                break;
            case ResourceType::Candle:resLabel = "Candle Produced:";
                resIcon = gameResourceCandleIconTexture;
                break;
            case ResourceType::Beer:resLabel = "Beer Produced:";
                resIcon = gameResourceBeerIconTexture;
                break;
            case ResourceType::GreenTea:resLabel = "Green Tea Produced:";
                resIcon = gameResourceGreenTeaIconTexture;
                break;
            case ResourceType::Wool:resLabel = "Wool Produced:";
                resIcon = gameResourceWoolIconTexture;
                break;
            case ResourceType::Iron:resLabel = "Iron Produced:";
                resIcon = gameResourceIronIconTexture;
                break;
            case ResourceType::Copper:resLabel = "Copper Produced:";
                resIcon = gameResourceCopperIconTexture;
                break;
            case ResourceType::Tin:resLabel = "Tin Produced:";
                resIcon = gameResourceTinIconTexture;
                break;
            case ResourceType::Silver:resLabel = "Silver Produced:";
                resIcon = gameResourceSilverIconTexture;
                break;
            case ResourceType::Gold:resLabel = "Gold Produced:";
                resIcon = gameResourceGoldIconTexture;
                break;
            //Transformed goods
            case ResourceType::FishOil:resLabel = "Fish Oil Produced:";
                resIcon = gameResourceFishOilIconTexture;
                break;
            case ResourceType::HardWood:resLabel = "HardWood Produced:";
                resIcon = gameResourceHardWoodIconTexture;
                break;
            case ResourceType::Textile:resLabel = "Textile Produced:";
                resIcon = gameResourceTextileIconTexture;
                break;
            case ResourceType::Tools:resLabel = "Tools Produced:";
                resIcon = gameResourceToolsIconTexture;
                break;
            case ResourceType::CopperJewlery:resLabel = "Copper Jewlery Produced:";
                resIcon = gameResourceCopperJewleryIconTexture;
                break;
            case ResourceType::Pewter:resLabel = "Pewter Produced:";
                resIcon = gameResourcePewterIconTexture;
                break;
            case ResourceType::SilverCoins:resLabel = "Silver Coins Produced:";
                resIcon = gameResourceSilverCoinsIconTexture;
                break;
            case ResourceType::GoldJewlery:resLabel = "Gold Jewlery Produced:";
                resIcon = gameResourceGoldJewleryIconTexture;
                break;
            default:
                break;
        }
        drawRow(resIcon, resLabel, "+" + std::to_string(res.amount), {127, 255, 0, 255});
    }

    if (data->foodUpkeep != 0)
        drawRow(gameFoodIconUi, "Food Upkeep:", "-" + std::to_string(data->foodUpkeep), {220, 60, 60, 255});

    if (data->foodStorage != 0)
        drawRow(gameFoodStorageUiIcon, "Food Storage:", "+" + std::to_string(data->foodStorage), {180, 230, 100, 255});

    if (data->resourcesStorage != 0)
        drawRow(gameGoodsStorageUiIcon, "Goods Storage:", "+" + std::to_string(data->resourcesStorage), {180, 230, 100, 255});

    if (data->peasantryBornBonus != 0)
        drawRow(gamePeasantryIconUi, "Peasantry Growth:", "+" + std::to_string(data->peasantryBornBonus), {180, 230, 100, 255});

    if (data->nobilityBornBonus != 0)
        drawRow(gameNobilityIconUi, "Nobility Growth:", "+" + std::to_string(data->nobilityBornBonus), {180, 230, 100, 255});

    if (data->clergyTrainedBonus != 0)
        drawRow(gameClergyIconUi, "Clergy Growth:", "+" + std::to_string(data->clergyTrainedBonus), {180, 230, 100, 255});
    if (data->peasantryDeathBonus != 0)
        drawRow(gamePeasantryIconUi, "Peasantry Deasease:", "+" + std::to_string(data->peasantryDeathBonus), {180, 20, 20, 255});
    if (data->constructionTurns != 0)
        drawRow(gameTurnAmountTexture, "Construction:", std::to_string(data->constructionTurns) + " turns", {180, 180, 255, 255});
}

        //for the information about a specific Building when mouse on it
   void RenderBuildingInfoUI() {
    if (hoveredSlotIndex != 0 || hoveredCardIndex < 0 || !bHasClickedOnASettlement) return;

    const Settlement& clicked = settlements[selectedSettlementIndex];
    int provID = clicked.settlementData.provinceID;
    const Province& province = provinces[provID];

    std::vector<const Settlement*> provS;
    for (const auto& s : settlements)
        if (s.settlementData.provinceID == provID) provS.push_back(&s);

    if (hoveredCardIndex >= (int)provS.size()) return;
    const Settlement* s = provS[hoveredCardIndex];

    int tierToShow = (hoveredTierPopupIndex > 0)? hoveredTierPopupIndex: (s->settlementData.bBuidingUnderConstruction? s->settlementData.pendingTier: s->settlementData.settlementTier);

    BuildingType buildingType  = GetSettlementBuildingType(s->settlementData.type, province.owner, tierToShow); // to get the building name and is tier
    const BuildingData* data = GetBuildingData(buildingType);
    if (!data) return;

    SDL_Color fc;
    if (province.owner == FactionZone::Knight) fc = {255, 215,   0, 255};
    else if (province.owner == FactionZone::Viking) fc = {255,   0,   0, 255};
    else fc = {  0, 255, 215, 255};//samurai

    int rowCount = InfoBuildingStatRows(data);//data from BuildingData

        float tooltipX = 0.f;
        float tooltipW = 250.f;
        float descGap = 80.f; // for description
        float rowH = 22.f;
        float tooltipH = 36.f + descGap + (float)rowCount * rowH + 10.f;
        float tooltipY = provinceLeftPanelTopY - tooltipH;
        if (tooltipY < 5.f) tooltipY = 5.f;
        float rightEdge = tooltipX + tooltipW - 10.f;

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        SDL_SetRenderDrawColor(renderer, 15, 15, 15, 220);
        SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
        SDL_RenderFillRect(renderer, &bg);

        SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, 30.f};
        if (province.owner == FactionZone::Knight)
            Render9GridTextureTiled(knightIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Viking)
            Render9GridTextureTiled(vikingIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
        else if (province.owner == FactionZone::Samurai)
            Render9GridTextureTiled(samuraiIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);

        TTF_SetTextString(gameStatUITitleText, data->name.c_str(), 0);
        TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
        int buildingNameW = 0, buildingNameH = 0;
        TTF_GetTextSize(gameStatUITitleText, &buildingNameW, &buildingNameH);
        TTF_DrawRendererText(gameStatUITitleText,titleBar.x + (titleBar.w - buildingNameW) / 2.f,titleBar.y + (titleBar.h - buildingNameH) / 2.f);

        float lineY = tooltipY + 36.f;

        // description
        TTF_SetTextString(gameBuildingDescriptionText, data->description.c_str(), 0);
        TTF_SetTextColor(gameBuildingDescriptionText, 180, 230, 100, 255);
        TTF_DrawRendererText(gameBuildingDescriptionText, tooltipX + 15.f, lineY);
        lineY += descGap;

        // all != null stats
        RenderBuildingStatRows(data, buildingType, tooltipX, rightEdge, lineY);
}
void RenderCategoryBuildingInfoUI() {
    if (hoveredCategoryBuildingType == BuildingType::None) return;

    const BuildingData* data = GetBuildingData(hoveredCategoryBuildingType);
    if (!data) return;

    if (!bHasClickedOnASettlement || selectedSettlementIndex < 0) return;
    int provID = settlements[selectedSettlementIndex].settlementData.provinceID;
    const Province& province = provinces[provID];

    SDL_Color fc;
    if (province.owner == FactionZone::Knight) fc = {255, 215,   0, 255};
    else if (province.owner == FactionZone::Viking)  fc = {255,   0,   0, 255};
    else fc = {  0, 255, 215, 255};

    int rowCount = InfoBuildingStatRows(data);

    float tooltipX = 0.f;
    float tooltipW = 250.f;
    float descGap = 80.f;
    float rowH = 22.f;
    float tooltipH = 36.f + descGap + (float)rowCount * rowH + 10.f;
    float tooltipY = provinceLeftPanelTopY - tooltipH;
    if (tooltipY < 5.f) tooltipY = 5.f;
    float rightEdge = tooltipX + tooltipW - 10.f;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 220);
    SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
    SDL_RenderFillRect(renderer, &bg);

    SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, 30.f};
    if (province.owner == FactionZone::Knight)
        Render9GridTextureTiled(knightIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
    else if (province.owner == FactionZone::Viking)
        Render9GridTextureTiled(vikingIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);
    else if (province.owner == FactionZone::Samurai)
        Render9GridTextureTiled(samuraiIndicatorLeftPanelTexture, titleBar, 16.f, 1.3f, 255);

    TTF_SetTextString(gameStatUITitleText, data->name.c_str(), 0);
    TTF_SetTextColor(gameStatUITitleText, 255, 255, 255, 255);
    int categoryBuildingNameW = 0, categoryBuildingNameH = 0;
    TTF_GetTextSize(gameStatUITitleText, &categoryBuildingNameW, &categoryBuildingNameH);
    TTF_DrawRendererText(gameStatUITitleText,titleBar.x + (titleBar.w - categoryBuildingNameW) / 2.f,titleBar.y + (titleBar.h - categoryBuildingNameH) / 2.f);

    float lineY = tooltipY + 36.f;

    if (!data->description.empty()) {
        TTF_SetTextString(gameBuildingDescriptionText, data->description.c_str(), 0);
        TTF_SetTextColor(gameBuildingDescriptionText, 180, 230, 100, 255);
        TTF_DrawRendererText(gameBuildingDescriptionText, tooltipX + 8.f, lineY);
    }
        lineY += descGap;

    RenderBuildingStatRows(data, hoveredCategoryBuildingType ,tooltipX, rightEdge, lineY);
}

    void UpdateBackgroundTint(const float deltaTime) {
        constexpr float speed = 5.0f;
        colorTime += deltaTime * speed;

        constexpr float Amplitude = 60.0f;
        constexpr float MidPoint = 144.0f;

        r = static_cast<Uint8>(std::clamp(std::sin(colorTime) * Amplitude + MidPoint, 0.0f, 255.0f));
        g = static_cast<Uint8>(std::clamp(std::sin(colorTime + 2.0f) * Amplitude + MidPoint, 0.0f, 255.0f));
        b = static_cast<Uint8>(std::clamp(std::sin(colorTime + 4.0f) * Amplitude + MidPoint, 0.0f, 255.0f));
    }
//To calculate the fps ingame
    void CalculateFPS(const float deltaTime) {
        frameTimes.push_back(deltaTime);
        if (frameTimes.size() > MAX_SAMPLES) {
            frameTimes.erase(frameTimes.begin());
        }
        const float sum = std::accumulate(frameTimes.begin(), frameTimes.end(), 0.0f);
        const float avgDelta = sum / static_cast<float>(frameTimes.size());
        currentFPS = (avgDelta > 0) ? 1.0f / avgDelta : 0;

        if (shouldUpdateText) {
            std::string fpsStr = "FPS: " + std::to_string(static_cast<int>(currentFPS));
            TTF_SetTextString(fpsText, fpsStr.c_str(), 0);
            shouldUpdateText = false; // Reset the flag
        }
    }

    //Menu
    void Menu(float deltaTime) {
        SDL_Event MenuEvents;

        UpdateBackgroundTint(deltaTime);
        TTF_SetTextColor(menuText, r,g,b,255);

        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        //Background menu



        //Boutons menu
        RenderBoutons(BoutonPlay, textStart, 20, 20, 20,255);
        RenderBoutons(BoutonTutorial, textTutorial, 20, 20, 20,255);
        RenderBoutons(BoutonOptions, textOptions, 20, 20, 20,255);
        RenderBoutons(BoutonQuit, textQuit, 20, 20, 20,255);
        RenderBoutons(BoutonCredits, textCredits, 20, 20, 20,255);


        TTF_DrawRendererText(menuText, 700,150);
        TTF_DrawRendererText(fpsText, 1800, 10);
        TTF_DrawRendererText(gameVersionText, 10,10);
        SDL_RenderPresent(renderer);
    }

    //Choose Character
    void ChooseCharacter(float deltaTime) {
        UpdateBackgroundTint(deltaTime);


        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        //title
        TTF_DrawRendererText(factionSelectionTitleText, 750, 50);
        TTF_DrawRendererText(factionSelectionFactionBonusText, 1600,400);
        int knightAlpha = (selectedFaction == 0) ? 255 : 60;
        RenderBoutons(BoutonKnight, nullptr, 255, 215, 0,   knightAlpha);
        SDL_RenderTexture(renderer,chooseFactionKnightIcon, nullptr, &BoutonKnight);
        SDL_SetTextureAlphaMod(chooseFactionKnightIcon, knightAlpha);
        int vikingAlpha = (selectedFaction == 1) ? 255 : 60;
        RenderBoutons(BoutonViking, nullptr, 255, 50,  50,  vikingAlpha);
        SDL_RenderTexture(renderer, chooseFactionVikingIcon, nullptr, &BoutonViking);
        SDL_SetTextureAlphaMod(chooseFactionVikingIcon, vikingAlpha);
        int samuraiAlpha = (selectedFaction == 2) ? 255 : 60;
        RenderBoutons(BoutonSamurai, nullptr, 0,   200, 160, samuraiAlpha);
        SDL_RenderTexture(renderer, chooseFactionSamuraiIcon, nullptr, &BoutonSamurai);
        SDL_SetTextureAlphaMod(chooseFactionSamuraiIcon,  samuraiAlpha);
        RenderBoutons(BoutonStartCampaign, factionSelectionStartCampaignText, 60,60,60,255);

        if (selectedFaction == 0) {
            TTF_DrawRendererText(factionSelectionGeneralKnightText, 1600,500);
            TTF_DrawRendererText(factionSelectionLoreknightText, 200, 900);
        }
        else if (selectedFaction == 1) {
            TTF_DrawRendererText(factionSelectionGeneralVikingText, 1600,500);
            TTF_DrawRendererText(factionSelectionLoreVikingText, 200, 900);
        }
        else if (selectedFaction == 2) {
            TTF_DrawRendererText(factionSelectionGeneralSamuraiText, 1600,500);
            TTF_DrawRendererText(factionSelectionLoreSamuraiText, 200, 900);
        }

        RenderBoutonCercle(BoutonReturn, nullptr, nullptr,80, 80, 80);
        SDL_RenderPresent(renderer);
    }
    //Game
    void Game(float deltaTime) {
        UpdateBackgroundTint(deltaTime);
        UpdateFactionTurns(deltaTime);
        // camera wasd movement
        const bool* keys = SDL_GetKeyboardState(nullptr);
        float baseSpeed = 400.f;
        float multiplierSpeed = 2.f;
        float currentSpeed = baseSpeed;
        if (keys[SDL_SCANCODE_LSHIFT]) {
            currentSpeed *= multiplierSpeed;
        }
        if (keys[SDL_SCANCODE_W]) camera.Movement(0, -currentSpeed * deltaTime);
        if (keys[SDL_SCANCODE_S]) camera.Movement(0,  currentSpeed * deltaTime);
        if (keys[SDL_SCANCODE_A]) camera.Movement(-currentSpeed * deltaTime, 0);
        if (keys[SDL_SCANCODE_D]) camera.Movement( currentSpeed* deltaTime, 0);
        //camera mouse on edge
        float mouseX;
        float mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);
        float logicX, logicY;
        SDL_RenderCoordinatesFromWindow(renderer, mouseX,mouseY,&logicX,&logicY);

        float speed = 400.f;
        float edgeSize = 5.f;
        //left
        if (logicX < edgeSize) {
            camera.Movement(-speed * deltaTime, 0);
        }
        if (logicX > 1920 - edgeSize) {
            camera.Movement(speed * deltaTime, 0);
        }
        if (logicY < edgeSize) {
            camera.Movement(0, -speed * deltaTime);
        }
        if (logicY > 1080 - edgeSize) {
            camera.Movement(0, speed* deltaTime);
        }

        camera.Update(deltaTime,  1920.f,1080.f);

        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        //tilemap
        if (tileMap) tileMap->Render(renderer, camera);
        //provinces map
        if (tileMap) tileMap->RenderProvinceBorders(renderer, provinces, camera);

        //Render the settlements
        RenderSettlements();

        //if camera is far enough the texts of kingdoms + their texture shows
        if (camera.zoom < 1.8f && tileMap) {
            //faction names inside Territory
            struct FactionLabel {
                int      startProvince;
                int      endProvince;
                TTF_Text* text;
            };

            auto getFactionCenter = [&](int p1, int p2, int p3) -> SDL_FPoint {
                SDL_FPoint c1 = tileMap->GetProvinceCenter(p1);
                SDL_FPoint c2 = tileMap->GetProvinceCenter(p2);
                SDL_FPoint c3 = tileMap->GetProvinceCenter(p3);
                return {
                    (c1.x + c2.x + c3.x) / 3.f,
                    (c1.y + c2.y + c3.y) / 3.f
                };
            };

            // alpha based on zoom
            float alpha = std::clamp((1.1f - camera.zoom) / 0.3f, 0.f, 1.f);
            Uint8 a = (Uint8)(alpha * 255.f);

            SDL_FPoint knightCenter  = getFactionCenter(0, 1, 2);
            SDL_FPoint vikingCenter  = getFactionCenter(3, 4, 5);
            SDL_FPoint samuraiCenter = getFactionCenter(6, 7, 8);

            auto worldToScreen = [&](SDL_FPoint wp) -> SDL_FPoint {
                return {
                    wp.x * camera.zoom - camera.startX * camera.zoom,
                    wp.y * camera.zoom - camera.startY * camera.zoom
                };
            };

            SDL_FPoint kScreen = worldToScreen(knightCenter);
            SDL_FPoint vScreen = worldToScreen(vikingCenter);
            SDL_FPoint sScreen = worldToScreen(samuraiCenter);

            //Banner position for the kight
            auto renderKnightBanner = [&](SDL_Texture* provincesTexture, SDL_FPoint screenPos, Uint8 alpha) {
                if (!provincesTexture) return;
                SDL_FRect dst = {
                    screenPos.x - 145.f,
                    screenPos.y - 70.f,
                    275.f, 150.f
                };
                SDL_SetTextureAlphaMod(provincesTexture, alpha);
                SDL_SetTextureBlendMode(provincesTexture, SDL_BLENDMODE_BLEND);
                SDL_RenderTexture(renderer, provincesTexture, nullptr, &dst);
            };
            //render for the samurai
            auto renderSamuraiBanner = [&](SDL_Texture* provincesTexture, SDL_FPoint screenPos, Uint8 alpha) {
                if (!provincesTexture) return;
                SDL_FRect dst = {
                    screenPos.x - 140.f,
                    screenPos.y - 75.f,
                    275.f, 150.f
                };
                SDL_SetTextureAlphaMod(provincesTexture, alpha);
                SDL_SetTextureBlendMode(provincesTexture, SDL_BLENDMODE_BLEND);
                SDL_RenderTexture(renderer, provincesTexture, nullptr, &dst);
            };
            //render for the viking
            auto renderVikingBanner = [&](SDL_Texture* provincesTexture, SDL_FPoint screenPos, Uint8 alpha) {
                if (!provincesTexture) return;
                SDL_FRect dst = {
                    screenPos.x - 140.f,
                    screenPos.y - 70.f,
                    275.f, 150.f
                };
                SDL_SetTextureAlphaMod(provincesTexture, alpha);
                SDL_SetTextureBlendMode(provincesTexture, SDL_BLENDMODE_BLEND);
                SDL_RenderTexture(renderer, provincesTexture, nullptr, &dst);
            };

            renderKnightBanner(provinceKnightBannerTexture,  kScreen, a);
            renderVikingBanner(provinceVikingBannerTexture,  vScreen, a);
            renderSamuraiBanner(provinceSamuraiBannerTexture, sScreen, a);


            TTF_SetTextColor(gameKingdomKnightNameText, 140, 100, 42,   a);
            TTF_SetTextColor(gameKingdomVikingNameText, 220,50,50, a);
            TTF_SetTextColor(gameKingdomSamuraiNameText,0, 200,  160,  a);

            int textW, textH;

            TTF_GetTextSize(gameKingdomKnightNameText, &textW, &textH);
            TTF_DrawRendererText(gameKingdomKnightNameText, kScreen.x - textW/2.f, kScreen.y - textH/2.f);

            TTF_GetTextSize(gameKingdomVikingNameText, &textW, &textH);
            TTF_DrawRendererText(gameKingdomVikingNameText, vScreen.x - textW/2.f, vScreen.y - textH/2.f);

            TTF_GetTextSize(gameKingdomSamuraiNameText, &textW, &textH);
            TTF_DrawRendererText(gameKingdomSamuraiNameText, sScreen.x - textW/2.f, sScreen.y - textH/2.f);;
        }
//If diplomacy pressed the ui stop showing to show only the diplomacy area
    if (!bDiplomacyInfoPopup && !bFamilyHierarchyInfoPopup) {
        //Render the UI of provinces
        RenderProvinceUI();
        RenderGeneralUI();
        RenderMoneyTooltip();
        RenderFoodTooltip();
        RenderPopulationTooltip();
        RenderSeasonTooltip();
        RenderGoodsStorageTooltip();
        RenderRepairTooltip();
        RenderBuildingInfoUI();
        RenderCategoryBuildingInfoUI();
        RenderWorldEventInfoPopup();
        RenderGoodsManagerInfo();
        RenderDecreesInfoPopup();
        RenderWinConditionsInfoPopup();
        RenderTreasuryInfoPopup();

        // Tooltip public order
        if (bMouseOnPublicOrderIcon && hoveredPublicOrderSettlementIndex >= 0) {
            const Settlement& sPO = settlements[hoveredPublicOrderSettlementIndex];
            int provID = sPO.settlementData.provinceID;
            bool collecting = provinces[provID].bToggleCollectIncome;
            int po = sPO.settlementData.publicOrder;

            // Calcul province Building bonus
            int provinceBuildingBonus = 0;
            for (const auto& s : settlements) {
                if (s.settlementData.provinceID != provID) continue;
                for (auto bt : s.settlementData.buildings) {
                    if (bt == BuildingType::None) continue;
                    const BuildingData* bd = GetBuildingData(bt);
                    if (bd && bd->publicOrderBonus != 0)
                        provinceBuildingBonus += bd->publicOrderBonus;
                }
            }

            //public order based on food UI
            bool bIsPlayerProvince = (provinces[provID].owner == player.faction);
            int foodModifier = bIsPlayerProvince ? GetFoodPublicOrderModifier() : 0;
            //public order based on season
            Date::Season tooltipSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
            int seasonModifier = GetSeasonModifiers(tooltipSeason). publicOrderBonus;
            //Treasury punlic order modifier
            TreasuryModifiers treasuryModifiers = GetTreasuryModifiers(treasuryTaxRateIndex);
            int treasuryPublicOrderModifiers = bIsPlayerProvince ? GetTreasuryModifiers(treasuryTaxRateIndex).publicOrderModifier : 0;
            //Money public order penalty
            int taxPenalty = collecting ? -4 : 0;
            //Public order based on WorldEvents - global sauf pour Plague (colonie infectée seulement)
            const WorldEventsData *activePublicOrderEvent = GetActiveWorldEventData();
            int worldEventPublicOrder = 0;
            if (activePublicOrderEvent) {
                if (currentWorldsEvent == WorldEventsType::Plague || currentWorldsEvent == WorldEventsType::Fire) {
                    // add malus of infected settlementss in same province
                    // add malus from fire per settlements
                    for (const auto& other : settlements) {
                        if (other.settlementData.provinceID == provID && other.bIsInfectedByPlague) {
                            worldEventPublicOrder += activePublicOrderEvent->publicOrderModifier;
                        }
                        if (other.settlementData.provinceID == provID && other.bIsOnFire) {
                            worldEventPublicOrder += activePublicOrderEvent->publicOrderModifier;
                        }
                    }
                } else {
                    worldEventPublicOrder = activePublicOrderEvent->publicOrderModifier;
                }

                if (currentWorldsEvent == WorldEventsType::Justice) {
                    worldEventPublicOrder = GetJusticePublicOrderModifier();
                }
            }
            //total
            int totalDelta = taxPenalty + provinceBuildingBonus + foodModifier + seasonModifier + worldEventPublicOrder + treasuryPublicOrderModifiers;
            int nextPO  = std::clamp(po + totalDelta, -100, 100);

            // add the high difference for each categories
            float tooltipW = 260.f;
            float tooltipH = 36.f + 30.f + 12.f; // titre + current + separator
            if (provinceBuildingBonus != 0) tooltipH += 24.f;
            if (taxPenalty != 0) tooltipH += 24.f;
            if (foodModifier != 0) tooltipH += 24.f;
            if (seasonModifier != 0) tooltipH += 24.f;
            if (worldEventPublicOrder != 0) tooltipH += 24.f;
            if (treasuryPublicOrderModifiers != 0) tooltipH += 24.f;
            tooltipH += 10.f; // padding

            float tooltipX = publicOrderTooltipX + 12.f;
            float tooltipY = publicOrderTooltipY - tooltipH - 8.f;
            if (tooltipX + tooltipW > 1910.f) tooltipX = publicOrderTooltipX - tooltipW - 12.f;
            if (tooltipY < 5.f)               tooltipY = 5.f;

            float rightEdge = tooltipX + tooltipW - 12.f;

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

            // Font
            SDL_SetRenderDrawColor(renderer, 12, 10, 8, 240);
            SDL_FRect bg = {tooltipX, tooltipY, tooltipW, tooltipH};
            SDL_RenderFillRect(renderer, &bg);

            // Title Bar
            SDL_SetRenderDrawColor(renderer, 55, 45, 20, 255);
            SDL_FRect titleBar = {tooltipX, tooltipY, tooltipW, 28.f};
            SDL_RenderFillRect(renderer, &titleBar);

            // Border
            SDL_SetRenderDrawColor(renderer, 110, 90, 40, 255);
            SDL_RenderRect(renderer, &bg);

            // Title Public Order details
            TTF_SetTextString(gameStatUITitleText, "Public Order Details", 0);
            TTF_SetTextColor(gameStatUITitleText, 215, 190, 130, 255);
            int titleW, titleH;
            TTF_GetTextSize(gameStatUITitleText, &titleW, &titleH);
            TTF_DrawRendererText(gameStatUITitleText,
                tooltipX + (tooltipW - titleW) / 2.f,
                tooltipY + (28.f - titleH) / 2.f);

            float lineY = tooltipY + 36.f;

            TTF_SetTextString(gameStatUIText, "Current", 0);
            TTF_SetTextColor(gameStatUIText, 210, 210, 210, 255);
            TTF_DrawRendererText(gameStatUIText, tooltipX + 10.f, lineY);
            // current value (White)
            std::string poStr = std::to_string(po);
            TTF_SetTextString(gameStatUIText, poStr.c_str(), 0);
            int poW, poH; TTF_GetTextSize(gameStatUIText, &poW, &poH);

            // Delta red or green
            std::string deltaStr = std::string(" (") + (totalDelta >= 0 ? "+" : "") + std::to_string(totalDelta) + ")";
            TTF_SetTextString(gameStatUIText, deltaStr.c_str(), 0);
            int dW, dH; TTF_GetTextSize(gameStatUIText, &dW, &dH);

            float poX = rightEdge - poW - dW;
            TTF_SetTextString(gameStatUIText, poStr.c_str(), 0);
            TTF_SetTextColor(gameStatUIText, 255, 255, 255, 255);
            TTF_DrawRendererText(gameStatUIText, poX, lineY);

            TTF_SetTextString(gameStatUIText, deltaStr.c_str(), 0);
            TTF_SetTextColor(gameStatUIText,
                totalDelta >= 0 ? 80  : 220,
                totalDelta >= 0 ? 200 : 60, 80, 255);
            TTF_DrawRendererText(gameStatUIText, poX + poW, lineY);
            lineY += 28.f;

            // seperation
            SDL_SetRenderDrawColor(renderer, 80, 65, 30, 200);
            SDL_RenderLine(renderer,
                tooltipX + 5.f, lineY,
                tooltipX + tooltipW - 5.f, lineY);
            lineY += 10.f;

            // the lampda
            auto drawModLine = [&](const char* label, int value) {
                TTF_SetTextString(gameStatUIText, label, 0);
                TTF_SetTextColor(gameStatUIText, 150, 145, 130, 255);
                TTF_DrawRendererText(gameStatUIText, tooltipX + 22.f, lineY);

                std::string valStr = (value > 0 ? "+" : "") + std::to_string(value);
                TTF_SetTextString(gameStatUIText, valStr.c_str(), 0);
                TTF_SetTextColor(gameStatUIText,
                    value > 0 ? 80  : (value < 0 ? 220 : 130),
                    value > 0 ? 200 : (value < 0 ? 60  : 130),
                    80, 255);
                int vW, vH; TTF_GetTextSize(gameStatUIText, &vW, &vH);
                TTF_DrawRendererText(gameStatUIText, rightEdge - vW, lineY);
                lineY += 24.f;
            };

            if (provinceBuildingBonus != 0) drawModLine("Buildings", provinceBuildingBonus);
            if (taxPenalty != 0) drawModLine("Collected income",  taxPenalty);
            if (foodModifier != 0) drawModLine ("Food", foodModifier);
            if (seasonModifier != 0) drawModLine("Season", seasonModifier);
            if (treasuryPublicOrderModifiers != 0) drawModLine ("Tax Rate modifier", treasuryPublicOrderModifiers);
            if (worldEventPublicOrder != 0) {
                std::string worldEventPOLabel = activePublicOrderEvent? ("World Event (" + activePublicOrderEvent->name + ")") : "World Event";
                drawModLine(worldEventPOLabel.c_str(), worldEventPublicOrder);
            }
        }
    }
    //Diplomacy always shows when pressed
    RenderDiplomacyInfoPopup();
    //FamilyTree always shows when button pressed
    const bool bMarriageResultShowing = (marriagePopup == MarriagePopup::BrideOffer || marriagePopup == MarriagePopup::DivorceDone);
    if (!bMarriageResultShowing && heirConfirmIndex < 0 && officeConfirmOffice < 0) RenderFamilyHierarchyInfoPopup();
    RenderCharacterDetailsPanel();
    arrangeBrokeMarriageUiVerification();
    RenderConfirmPopup();
    RenderFactionTurnBanner();//for end turn


        //fps
        TTF_DrawRendererText(fpsText, 10, 10);


        //Work in progress Text
        TTF_DrawRendererText(gameInProgressText, 10, 30);
        SDL_RenderPresent(renderer);
    }


    //Tutorial
    void Tutorial (float deltaTime) {
        UpdateBackgroundTint(deltaTime);
        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        RenderBoutonCercle(BoutonReturn, nullptr, nullptr,80, 80, 80);
        SDL_RenderPresent(renderer);
    }
    //Options
    void Options(float deltaTime) {
        UpdateBackgroundTint(deltaTime);


        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        TTF_DrawRendererText(optionsTitleText, 850,50);
        TTF_DrawRendererText(optionsMusicText, 660,450);
        RenderSlider(volumeMusicSlider, "Volume Music");

        RenderBoutonCercle(BoutonReturn, nullptr, nullptr,80, 80, 80);
        SDL_RenderPresent(renderer);
    }

    void Credits(float deltaTime) {
        UpdateBackgroundTint(deltaTime);


        //clear everything out
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        TTF_DrawRendererText(creditsTitleText, 850,50);
        //role 1
        TTF_DrawRendererText(creditsRoleTitleText, 1500,400);
        TTF_DrawRendererText(creditsRoleNameText, 1450, 500);

        RenderBoutonCercle(BoutonReturn, nullptr, nullptr,80, 80, 80);
        SDL_RenderPresent(renderer);
    }


public:
    //9slice texture helper
    void Render9GridTexture(SDL_Texture* texture, const SDL_FRect& rect, float corner, float scaleSize = 1.f, Uint8 alpha = 255) {
        if (!texture) return;
        SDL_SetTextureAlphaMod(texture, alpha);
        SDL_RenderTexture9Grid(renderer, texture, nullptr, corner, corner, corner, corner, scaleSize, &rect);
        SDL_SetTextureAlphaMod(texture, 255);
    }
    //to use Render9GridTexture(GetPanelTexture(province.owner), leftPanel, 16.f, 1.f, 210);//faction owner texture
    //9slice texture helper (tiled center)
       void Render9GridTextureTiled(SDL_Texture* texture, const SDL_FRect& rect, float corner, float scaleSize = 1.f, Uint8 alpha = 255, float tileScale = 1.f) {
    if (!texture || rect.w <= 0.f || rect.h <= 0.f) return;

    float tw = 0.f, th = 0.f;
    SDL_GetTextureSize(texture, &tw, &th);
    const float midW = tw - corner * 2.f;
    const float midH = th - corner * 2.f;
    if (midW <= 0.f || midH <= 0.f) return;

    //pixel art: no filtering, otherwise tile seams blur and bleed
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureAlphaMod(texture, alpha);

    //snap the outer rect to whole screen pixels
    const float rx0 = std::round(rect.x);
    const float ry0 = std::round(rect.y);
    const float rw  = std::round(rect.x + rect.w) - rx0;
    const float rh  = std::round(rect.y + rect.h) - ry0;

    //border thickness wanted
    float c = std::round(corner * scaleSize);

    const float borderScale = c / corner;
    auto drawFitted = [&](const SDL_FRect& src, const SDL_FRect& area, float wantedTileW, float wantedTileH) {
        if (area.w < 1.f || area.h < 1.f || wantedTileW <= 0.f || wantedTileH <= 0.f) return;
        const int cols = std::max(1, (int)std::round(area.w / wantedTileW));
        const int rows = std::max(1, (int)std::round(area.h / wantedTileH));
        for (int row = 0; row < rows; row++) {
            const float y0 = std::round(area.y + area.h * row / rows);
            const float y1 = std::round(area.y + area.h * (row + 1) / rows);
            for (int col = 0; col < cols; col++) {
                const float x0 = std::round(area.x + area.w * col / cols);
                const float x1 = std::round(area.x + area.w * (col + 1) / cols);
                SDL_FRect d = {x0, y0, x1 - x0, y1 - y0};
                SDL_RenderTexture(renderer, texture, &src, &d);
            }
        }
    };

    const SDL_FRect inner = {rx0 + c, ry0 + c, rw - c * 2.f, rh - c * 2.f};

    // One uniform scale for width and height, auto-reduced if the area is smaller than a tile
    if (inner.w >= 1.f && inner.h >= 1.f) {
        const float fitScale = std::min(inner.w / midW, inner.h / midH);// biggest scale where 1 tile fits
        const float centerScale = std::min(tileScale, fitScale);// never bigger than the room available
        drawFitted({corner, corner, midW, midH}, inner, midW * centerScale, midH * centerScale);
    }

    // Borders
    const float edgeTileW = midW * borderScale;
    const float edgeTileH = midH * borderScale;
    drawFitted({corner, 0.f, midW, corner},{rx0 + c, ry0, rw - c * 2.f, c}, edgeTileW, c); // top
    drawFitted({corner, th - corner, midW, corner}, {rx0 + c,ry0 + rh - c,  rw - c * 2.f, c}, edgeTileW, c); // bottom
    drawFitted({0.f, corner, corner, midH}, {rx0,  ry0 + c,c, rh - c * 2.f}, c, edgeTileH); // left
    drawFitted({tw - corner, corner, corner, midH}, {rx0 + rw - c, ry0 + c,c, rh - c * 2.f}, c, edgeTileH); // right

    //Corners
    const SDL_FRect srcTL = {0.f, 0.f, corner, corner};
    const SDL_FRect srcTR = {tw - corner, 0.f, corner, corner};
    const SDL_FRect srcBL = {0.f, th - corner, corner, corner};
    const SDL_FRect srcBR = {tw - corner, th - corner, corner, corner};
    const SDL_FRect dstTL = {rx0, ry0, c, c};
    const SDL_FRect dstTR = {rx0 + rw - c, ry0, c, c};
    const SDL_FRect dstBL = {rx0, ry0 + rh - c, c, c};
    const SDL_FRect dstBR = {rx0 + rw - c, ry0 + rh - c, c, c};
    SDL_RenderTexture(renderer, texture, &srcTL, &dstTL);
    SDL_RenderTexture(renderer, texture, &srcTR, &dstTR);
    SDL_RenderTexture(renderer, texture, &srcBL, &dstBL);
    SDL_RenderTexture(renderer, texture, &srcBR, &dstBR);

    SDL_SetTextureAlphaMod(texture, 255);
}
    //To render the circles
    void RenderCircle(float circleX, float circleY, float radius) {
        for (float y = -radius; y <= radius; y++) {
            float distanceX = sqrtf(radius * radius - y * y);
            SDL_RenderLine(renderer, circleX - distanceX, circleY + y, circleX + distanceX,circleY + y);
        }
    }
    void RenderBoutonCercle(const Circle &circle, TTF_Text *buttonText, SDL_Texture *texture,Uint8 buttonr, Uint8 buttong, Uint8 buttonb) {
        //SDL_SetRenderDrawColor(renderer, 120,40,120,255);
        RenderCircle(circle.circleX, circle.circleY, circle.radius);

        // Render texture
        if (texture != nullptr) {
            SDL_FRect dst = {
                circle.circleX - circle.radius,
                circle.circleY - circle.radius,
                circle.radius * 2,
                circle.radius * 2
            };
            SDL_RenderTexture(renderer, texture, nullptr, &dst);
        }

        if (buttonText != nullptr) {
            int textW, textH;
            TTF_GetTextSize(buttonText, &textW, &textH);
            TTF_DrawRendererText(buttonText, circle.circleX - textW/2, circle.circleY - textH/2 );
        }
    }
    //if circle been clicked
    bool ClickInsideCircle(float mouseX, float mouseY, const Circle &circle) {
        float distanceX = mouseX - circle.circleX;
        float distanceY = mouseY - circle.circleY;
        return (distanceX* distanceX + distanceY * distanceY) <= (circle.radius * circle.radius);
    }


    //truefalse if a building is damaged
    bool IsBuildingSlotDamaged(int settlementIndex, int slotIndex) {
        int key = settlementIndex * 100 + slotIndex;
        return buildingDamageRepairTimer.count(key) > 0 || buildingsBeingRepaired.count(key) > 0;
    }

    bool IsBuildingSlotAwaitingPayment(int settlementIndex, int slotIndex) {
        return buildingDamageRepairTimer.count(settlementIndex * 100 + slotIndex) > 0;
    }

    bool IsBuildingSlotBeingRepaired(int settlementIndex, int slotIndex) {
        return buildingsBeingRepaired.count(settlementIndex * 100 + slotIndex) > 0;
    }
    //repair cost of a building
    int GetRepairCost(BuildingType type) {
        const BuildingData* data = GetBuildingData(type);
        if (!data) return 0;
        return (data->cost + 1) / 2;
    }

    //Spends a resource amount
    bool SpendResourceGlobal(ResourceType type, int amount) {
        int totalAvailable = goodsStoredByType.count(type) ? goodsStoredByType[type] : 0;
        if (totalAvailable < amount) return false;

        int remaining = amount;
        for (auto& [provID, typeMap] : goodsStoredByProvinceAndType) {
            if (remaining <= 0) break;
            auto it = typeMap.find(type);
            if (it == typeMap.end()) continue;
            int take = std::min(it->second, remaining);
            it->second -= take;
            remaining -= take;
        }
        goodsStoredByType[type] -= amount;
        player.currentGoods = std::max(0, player.currentGoods - amount); //total goods in sync
        return true;
    }

    void DamageSettlementBuildings(int settlementIndex) {
        if (settlementIndex < 0 || settlementIndex >= (int)settlements.size()) return;
        Settlement& sel = settlements[settlementIndex];
        for (int b = 0; b < (int)sel.settlementData.buildings.size(); b++) {
            if (sel.settlementData.buildings[b] == BuildingType::None) continue;
            buildingDamageRepairTimer[settlementIndex * 100 + b] = 6;
        }
        if (currentWorldsEvent == WorldEventsType::Earthquake)
            SDL_Log("Earthquake damaged buildings in %s", sel.settlementData.cityName.c_str());
        else if (currentWorldsEvent == WorldEventsType::Fire)
            SDL_Log("Fire damaged buildings in %s", sel.settlementData.cityName.c_str());
    }

    //To determine if a specific settlement is affected by world events
    bool IsSettlementAffectedByCurrentWorldEvent(const Settlement &settlement) const {
        if (activeWorldEventTurnsRemaining <= 0)
            return false;

        if (currentWorldsEvent == WorldEventsType::Plague) {
            return settlement.bIsInfectedByPlague;
        }
        if (currentWorldsEvent == WorldEventsType::Fire) {
            return settlement.bIsOnFire;
        }
            return true;
    }
    //To verify the plague or fire is on the player settlements and not others for the death rate
    bool PlayerFactionAffectedSettlement() const {
        if (activeWorldEventTurnsRemaining <=0)return false;
        for (const auto &s: settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction)continue;
            if (IsSettlementAffectedByCurrentWorldEvent(s)) return true;
        }
        return false;
    }
    // Number of own settlements currently infected/on fire
    int CountWorldEventAffectedOwnedSettlements() const {
        if (activeWorldEventTurnsRemaining <= 0) return 0;
        int count = 0;
        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;
            if (IsSettlementAffectedByCurrentWorldEvent(s)) count++;
        }
        return count;
    }

    // Plague/Fire multiplied by settlement touched
    float GetWorldEventScaledDeathMultiplier(float baseMultiplier) const {
        if (baseMultiplier == 1.0f) return 1.0f;
        if (currentWorldsEvent != WorldEventsType::Plague && currentWorldsEvent != WorldEventsType::Fire)
            return baseMultiplier;
        int affectedCount = CountWorldEventAffectedOwnedSettlements();
        if (affectedCount <= 0) return 1.0f;
        return std::pow(baseMultiplier, (float)affectedCount);
    }


    //infect the closest healthy city. If all province touched, spread towards the closest random province next to it.
    void SpreadPlague() {
        std::vector<int> infectedIndices;
        for (int i = 0; i < (int)settlements.size(); i++) {
            if (settlements[i].bIsInfectedByPlague) infectedIndices.push_back(i);
        }

        if (infectedIndices.empty())
            return;

        int closestSameProvinceTarget = -1;
        float closestSameProvinceDistSq = std::numeric_limits<float>::max();
        int closestProvinceTarget = -1;
        float closestGlobalDistSq = std::numeric_limits<float>::max();

        for (int infectedIndex : infectedIndices) {
            const Settlement &infectedSettlement = settlements[infectedIndex];
            int provinceID = infectedSettlement.settlementData.provinceID;

            for (int j = 0; j < (int)settlements.size(); j++) {
                if (settlements[j].bIsInfectedByPlague)continue;

                //get distance between each settlements to get the closest one.
                float distanceX = (float)(settlements[j].tileCol - infectedSettlement.tileCol);
                float distanceY = (float)(settlements[j].tileRow - infectedSettlement.tileRow);
                float distanceSq = distanceX * distanceX + distanceY * distanceY;

                // Priority 1 is colonie healthy the closest in the province
                if (settlements[j].settlementData.provinceID == provinceID && distanceSq < closestSameProvinceDistSq) {
                    closestSameProvinceDistSq = distanceSq;
                    closestSameProvinceTarget = j;
                }
                // Priority 2 when all settlements in 1 province infected it takes the closest one near the infected province.
                if (distanceSq < closestGlobalDistSq) {
                    closestGlobalDistSq = distanceSq;
                    closestProvinceTarget = j;
                }
            }
        }
        int targetIndex = (closestSameProvinceTarget >= 0) ? closestSameProvinceTarget : closestProvinceTarget;
        if (targetIndex >= 0) {
            settlements[targetIndex].bIsInfectedByPlague = true;
            SDL_Log("Plague spread to %s", settlements[targetIndex].settlementData.cityName.c_str());//To know which region
        }
    }

    //Spread for the fire
    void SpreadFire() {
        std::vector<int> fireIndices;
        for (int i = 0; i < (int)settlements.size(); i++) {
            if (settlements[i].bIsOnFire) fireIndices.push_back(i);
        }

        if (fireIndices.empty())
            return;

        int closestSameProvinceTarget = -1;
        float closestSameProvinceDistSq = std::numeric_limits<float>::max();
        int closestProvinceTarget = -1;
        float closestGlobalDistSq = std::numeric_limits<float>::max();

        for (int fireIndex : fireIndices) {
            const Settlement &onFireSettlement = settlements[fireIndex];
            int provinceID = onFireSettlement.settlementData.provinceID;

            for (int j = 0; j < (int)settlements.size(); j++) {
                if (settlements[j].bIsOnFire)continue;

                //get distance between each settlements to get the closest one.
                float distanceX = (float)(settlements[j].tileCol - onFireSettlement.tileCol);
                float distanceY = (float)(settlements[j].tileRow - onFireSettlement.tileRow);
                float distanceSq = distanceX * distanceX + distanceY * distanceY;

                // Priority 1 is colonie healthy the closest in the province
                if (settlements[j].settlementData.provinceID == provinceID && distanceSq < closestSameProvinceDistSq) {
                    closestSameProvinceDistSq = distanceSq;
                    closestSameProvinceTarget = j;
                }
                // Priority 2 when all settlements in 1 province has fire it takes the closest one near the fire province.
                if (distanceSq < closestGlobalDistSq) {
                    closestGlobalDistSq = distanceSq;
                    closestProvinceTarget = j;
                }
            }
        }
        int targetIndex = (closestSameProvinceTarget >= 0) ? closestSameProvinceTarget : closestProvinceTarget;
        if (targetIndex >= 0) {
            settlements[targetIndex].bIsOnFire = true;
            DamageSettlementBuildings(targetIndex);
            SDL_Log("Fire spread to %s", settlements[targetIndex].settlementData.cityName.c_str());//To know which region
        }
    }


    //To Know the construction time for a building
    int GetConstructionTurns(SettlementType type, int fromTier) {
        if (type == SettlementType::Village) {
            if (fromTier == 1) return 3;
            if (fromTier == 2) return 4;
        }
        else if (type == SettlementType::Castle) {
            if (fromTier == 1) return 3;
            if (fromTier == 2) return 4;
            if (fromTier == 3) return 6;
            if (fromTier == 4) return 8;
        }
        else if (type == SettlementType::Capital) {
            if (fromTier == 1) return 3;
            if (fromTier == 2) return 4;
            if (fromTier == 3) return 6;
            if (fromTier == 4) return 8;
        }
        return 1;
    }

    // Rolls a random amount of turns (6 - 12) before the next world event
    int RollWorldEventCountdown() {
        return 6 + (int)SDL_rand(5); //range [6,12]
    }

     //return true when the faction finished its turn
    //return false while an AI faction is stillplaying or asking the player for a treaty or army moving
    bool RunFactionTurn(FactionZone faction) {
        // UpdateFactionTurns can call this on several frames
        if (!bCurrentFactionTurnProcessed) {
            bCurrentFactionTurnProcessed = true;

            // The player's own turn is already handled in EndTurn(), only the AI acts here
            if (faction != player.faction) {
                if (AiFactionState *aiState = aiBehaviour.GetState(faction)) {
                    int income = CalculateFactionIncome(faction);
                    aiState->currentGold += income;
                    SDL_Log("AI faction %d earned %d gold (total: %d)", (int)faction, income, aiState->currentGold);

                    ProcessAiFactionFoodForTurn(faction, *aiState);
                    SDL_Log("AI faction %d food: %d/%d stored (net this turn: %d)", (int)faction, aiState->foodStored, aiState->foodStorage, aiState->nextTurnFood);

                    ProcessAiFactionGoodsForTurn(faction, *aiState);
                    SDL_Log("AI faction %d goods: %d/%d stored", (int)faction, aiState->currentGoods, aiState->goodsStorage);

                    ProcessAiFactionConstructionForTurn(faction, *aiState);
                }
            }
        }
        return true;

        // later: return false while an AI is still "thinking" or proposing a treaty
        //or when an army is currently moving.
    }

    void StartFactionTurns(const std::vector<FactionZone>& factionOrder) {
        factionTurnQueue = factionOrder;
        factionTurnQueueIndex = 0;
        factionTurnSlideT = 0.f;
        factionTurnEndHoldTimer = 0.f;
        bFactionTurnSliding = false;
        bFactionTurnsRunning = !factionOrder.empty();
        if (bFactionTurnsRunning) currentFactionTurn = factionOrder[0];
        bCurrentFactionTurnProcessed = false;
    }

    //Called every frame from Game()
    void UpdateFactionTurns(float dt) {
        if (!bFactionTurnsRunning) return;
        const int lastFactionIdx = (int)factionTurnQueue.size() - 1; // the last banner is now the last AI faction

        // - Sliding left, bringing the next banner to the middle whn turn finished
        if (bFactionTurnSliding) {
            factionTurnSlideT += dt / kFactionTurnSlideDuration;
            if (factionTurnSlideT >= 1.f) {
                factionTurnSlideT = 0.f;
                bFactionTurnSliding = false;
                factionTurnQueueIndex++;
                bCurrentFactionTurnProcessed = false;
                currentFactionTurn = factionTurnQueue[factionTurnQueueIndex];
            }
            return;
        }

        //- When Last faction in the queue: when it's done, short pause before closing banner
        if (factionTurnQueueIndex >= lastFactionIdx) {
            if (RunFactionTurn(currentFactionTurn)) {
                factionTurnEndHoldTimer += dt;
                if (factionTurnEndHoldTimer >= kFactionTurnEndHold) {
                    bFactionTurnsRunning = false;
                    factionTurnQueue.clear();
                    factionTurnQueueIndex = 0;
                    factionTurnEndHoldTimer = 0.f;
                    currentFactionTurn = player.faction;
                }
            }
            return;
        }

        // - Current faction is playing, and when RunFactionTurn says it's done we slide
        if (RunFactionTurn(currentFactionTurn)) {
            bFactionTurnSliding = true;
            factionTurnSlideT = 0.f;
        }
    }
     //current faction in the middle, next on the right, slides left when finished
    void RenderFactionTurnBanner() {
        if (!bFactionTurnsRunning) return;

        auto getPanelTexture = [&](FactionZone f) -> SDL_Texture* {
            switch (f) {
                case FactionZone::Knight: return knightEndTurnIndicatorTexture;
                case FactionZone::Viking: return vikingEndTurnIndicatorTexture;
                case FactionZone::Samurai: return samuraiEndTurnIndicatorTexture;
                default: return nullptr;
            }
        };
        auto getPanelIndicatorTexture = [&](FactionZone factionZone) -> SDL_Texture* {
            switch (factionZone) {
                case FactionZone::Knight: return knightEndTurnCurrentFactionTurnIndicatorTexture;
                case FactionZone::Viking: return vikingEndTurnCurrentFactionTurnIndicatorTexture;
                case FactionZone::Samurai: return samuraiEndTurnCurrentFactionTurnIndicatorTexture;
                    default: return nullptr;
            }
        };
        auto getBannerTexture = [&](FactionZone f) -> SDL_Texture* {
            switch (f) {
                case FactionZone::Knight: return settlementKnightBannerTexture;
                case FactionZone::Viking: return settlementVikingBannerTexture;
                case FactionZone::Samurai: return settlementSamuraiBannerTexture;
                default: return nullptr;
            }
        };
        auto getName = [&](FactionZone f) -> const char* {
            switch (f) {
                case FactionZone::Knight: return "Knight";
                case FactionZone::Viking: return "Viking";
                case FactionZone::Samurai: return "Samurai";
                default: return "Not Declared";
            }
        };

        // strip = the queue itself // The player is the one staring the queue
        const std::vector<FactionZone>& strip = factionTurnQueue;
        const int lastIdx = (int)strip.size() - 1;

        float t = bFactionTurnSliding ? std::clamp(factionTurnSlideT, 0.f, 1.f) : 0.f;
        t = t * t * (3.f - 2.f * t);// smoothstep easing
        const float focus = (float)factionTurnQueueIndex + t;// fractional index that sits in the middle

        const int curIdx = std::clamp(factionTurnQueueIndex, 0, lastIdx);
        const int nextIdx = std::min(curIdx + 1, lastIdx);
        const FactionZone current = strip[curIdx];
        const FactionZone nextFaction = strip[nextIdx];

        // panel background
        const float panelW = 400.f;
        const float panelH = 160.f;
        const float panelTopY = 180.f;
        SDL_FRect panel = {960.f - panelW / 2.f, panelTopY, panelW, panelH};
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        Render9GridTextureTiled(getPanelTexture(player.faction), panel, 16.f, 1.3f, 255);

        // BANNERS: offset 0 = middle one, +1 = right slot, negative = leaving to the left
        const float bigSize = 64.f;
        const float smallSize = 34.f;//the banners not in the center.
        const float spacing = 80.f; // distance between banner centers
        const float rowTopY = panel.y + 15.f;
        const float rowCenterY = rowTopY + bigSize / 2.f;
        const float centerX = panel.x + panel.w / 2.f;

        for (int i = 0; i < (int)strip.size(); i++) {
            float offset = (float)i - focus;
            float absOff = std::fabs(offset);
            if (offset <= -1.f) continue;// already gone skip rest

            float closeness = std::clamp(1.f - absOff, 0.f, 1.f);// 1 in the middle, 0 elsewhere
            float size = smallSize + (bigSize - smallSize) * closeness;

            float alpha;
            if (offset >= 0.f) alpha = 255.f - 105.f * std::min(offset, 1.f); // right side is dimmed
            else alpha = 255.f * (1.f + offset);               // fades out while leaving left

            SDL_FRect rect = {centerX + offset * spacing - size / 2.f, rowCenterY - size / 2.f, size, size};

            if (SDL_Texture* tex = getBannerTexture(strip[i])) {
                SDL_SetTextureAlphaMod(tex, (Uint8)alpha);
                SDL_RenderTexture(renderer, tex, nullptr, &rect);
                SDL_SetTextureAlphaMod(tex, 255);// texture is shared with other UI, always reset
            }
        }
        // Frame FIXE
        {
            const float framePad = 3.f;
            SDL_FRect centerFrame = {
                centerX - bigSize / 2.f - framePad,
                rowCenterY - bigSize / 2.f - framePad,
                bigSize + framePad * 2.f,
                bigSize + framePad * 2.f
            };
            Render9GridTextureTiled(getPanelIndicatorTexture(player.faction), centerFrame, 16.f, 1.f, 255, 1.f);
        }

        // FACTION NAME
        const float nameY = rowTopY + bigSize + 12.f;
        const float nameH = 24.f;
        const float warIconSize = 22.f;
        const float warIconGap = 6.f;

        auto drawFactionName = [&](FactionZone f, float alphaMul) {
            if (alphaMul <= 0.01f) return;
            const bool bWar = IsAtWarWithPlayer(f);
            const Uint8 a = (Uint8)(255.f * std::clamp(alphaMul, 0.f, 1.f));
            SDL_Color c = bWar ? SDL_Color{220, 60, 60, 255} : SDL_Color{255, 255, 255, 255};

            TTF_SetTextWrapWidth(gameDiplomacySousTitleText, 0);
            TTF_SetTextString(gameDiplomacySousTitleText, getName(f), 0);
            TTF_SetTextColor(gameDiplomacySousTitleText, c.r, c.g, c.b, a);
            int nw = 0, nh = 0;
            TTF_GetTextSize(gameDiplomacySousTitleText, &nw, &nh);

            const bool bShowWarIcon = bWar && warDiplomacyIconTexture;
            const float groupW = (float)nw + (bShowWarIcon ? warIconSize + warIconGap : 0.f);
            float gx = panel.x + (panel.w - groupW) / 2.f;
            if (bShowWarIcon) {
                SDL_FRect warRect = {gx, nameY + ((float)nh - warIconSize) / 2.f, warIconSize, warIconSize};
                SDL_SetTextureAlphaMod(warDiplomacyIconTexture, a);
                SDL_RenderTexture(renderer, warDiplomacyIconTexture, nullptr, &warRect);
                SDL_SetTextureAlphaMod(warDiplomacyIconTexture, 255);
                gx += warIconSize + warIconGap;
            }
            TTF_DrawRendererText(gameDiplomacySousTitleText, gx, nameY);
        };

        if (curIdx == nextIdx) {
            drawFactionName(current, 1.f);
        } else {
            drawFactionName(current, 1.f - t);
            drawFactionName(nextFaction, t);
        }

        // STRENGTH BAr ,yellow player and red ai, interpolated during the slide
        const float playerStrength = (float)GetFactionStrength(player.faction);
        auto shareAgainst = [&](FactionZone f) {
            float total = playerStrength + (float)GetFactionStrength(f);
            return (total > 0.f) ? playerStrength / total : 0.5f;
        };
        const float playerShare = shareAgainst(current) * (1.f - t) + shareAgainst(nextFaction) * t;

        const float barW = 220.f;
        const float barH = 12.f;
        SDL_FRect barRect = {panel.x + (panel.w - barW) / 2.f, nameY + nameH + 10.f, barW, barH};
        SDL_SetRenderDrawColor(renderer, 120, 20, 20, 255);
        SDL_RenderFillRect(renderer, &barRect);
        SDL_FRect barFill = {barRect.x, barRect.y, barRect.w * playerShare, barRect.h};
        SDL_SetRenderDrawColor(renderer, 230, 190, 20, 255);
        SDL_RenderFillRect(renderer, &barFill);
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderRect(renderer, &barRect);
    }

    //fonction to end a turn
    void EndTurn() {
        if (bFactionTurnsRunning) return;//protection
    //Bonus public order per province all buildings
    std::unordered_map<int, int> provincePublicOrderBonus;
    for (const auto& s : settlements) {
        int provID = s.settlementData.provinceID;
        int settlement_index = (int)(&s - &settlements[0]);
        for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
            BuildingType building_type = s.settlementData.buildings[slot_index];
            if (building_type == BuildingType::None) continue;
            if (IsBuildingSlotDamaged(settlement_index, slot_index)) continue;
            const BuildingData* building_data = GetBuildingData(building_type);
            if (building_data && building_data->publicOrderBonus != 0)
                provincePublicOrderBonus[provID] += building_data->publicOrderBonus;
        }

    }

    // money & food  // bonus public order inside a province
    int goldEarned = 0;
    int foodPublicOrderModifier = GetFoodPublicOrderModifier();
    //season public order modifier
    Date::Season endTurnSeason = Date::GetCurrentSeason(currentTurn, dateStartSeason);
    SeasonModifiers endTurnSeasonMods = GetSeasonModifiers(endTurnSeason);
    int seasonPublicOrderModifier = GetSeasonModifiers(endTurnSeason).publicOrderBonus;
    //Tresury public order modifier
    TreasuryModifiers  endTurnTreasuryModifiers = GetTreasuryModifiers(treasuryTaxRateIndex);
    int treasuryPublicOrderModifier = GetTreasuryModifiers(treasuryTaxRateIndex).publicOrderModifier;
    //World Events Public Order modifier (Is global exept for plague)
    int worldEventsPublicOrderModifier = 0;
    const WorldEventsData *activeEventForPublicOrder = GetActiveWorldEventData();
    if (activeEventForPublicOrder && currentWorldsEvent != WorldEventsType::Plague) {
        worldEventsPublicOrderModifier = activeEventForPublicOrder->publicOrderModifier;
    }
    //For Justice World Event
    if (currentWorldsEvent == WorldEventsType::Justice) {
        worldEventsPublicOrderModifier = GetJusticePublicOrderModifier();
    }

    // add +1 for each infected plage
    std::unordered_map<int, int> provincePlaguePublicOrderPenalty;
    std::unordered_map<int, int> provinceFirePublicOrderPenalty;
    if (currentWorldsEvent == WorldEventsType::Plague && activeEventForPublicOrder) {
         for (const auto& s : settlements) {
            if (s.bIsInfectedByPlague) {
            provincePlaguePublicOrderPenalty[s.settlementData.provinceID] += activeEventForPublicOrder->publicOrderModifier;
            }
        }
    }
    if (currentWorldsEvent == WorldEventsType::Fire && activeEventForPublicOrder) {
        for (const auto& s: settlements) {
            if (s.bIsOnFire) {
                provinceFirePublicOrderPenalty[s.settlementData.provinceID] += activeEventForPublicOrder->publicOrderModifier;
            }
        }
    }


    for (auto& s : settlements) {
        int provID = s.settlementData.provinceID;

        // tax only for player. with toggleCollectIncome (minus 4 from tax for all not just player)
        if (provinces[provID].owner == player.faction && provinces[provID].bToggleCollectIncome) {
            goldEarned += s.settlementData.baseIncome;
            //s.settlementData.publicOrder -= 4; //minus 4 if collected
        }
        if (provinces[provID].bToggleCollectIncome) {
            s.settlementData.publicOrder -= 4;
        }

        // applied bonus to all province
        s.settlementData.publicOrder += provincePublicOrderBonus[provID];
        // season effect, applies to everyone
        s.settlementData.publicOrder += seasonPublicOrderModifier;
        //Bonus from worldEvents
        s.settlementData.publicOrder += worldEventsPublicOrderModifier;
        //Plague public order penalty
        if (provincePlaguePublicOrderPenalty.count(provID)) {
            s.settlementData.publicOrder += provincePlaguePublicOrderPenalty[provID];
        }

        if (provinces[provID].owner == player.faction) {
            s.settlementData.publicOrder += foodPublicOrderModifier;
            //Public order Modifier based on Treasury
            s.settlementData.publicOrder += treasuryPublicOrderModifier;
        }

        s.settlementData.publicOrder = std::clamp(s.settlementData.publicOrder, -100, 100);
    }


    // Player gold added
    player.AddGold(player.nextTurnGold);
    // //food added
    // player.currentFood = player.nextTurnFood;
    //     SDL_Log("Food: %d ", player.currentFood, player.nextTurnFood);

    // building constructions
    for (auto& s : settlements) {
        for (int b = 1; b < (int)s.settlementData.pendingBuildings.size(); b++) {
            if (s.settlementData.pendingBuildings[b] != BuildingType::None) {
                s.settlementData.slotConstructionTimes[b]--;
                if (s.settlementData.slotConstructionTimes[b] <= 0) {
                    s.settlementData.buildings[b] = s.settlementData.pendingBuildings[b];
                    s.settlementData.pendingBuildings[b] = BuildingType::None;
                    SDL_Log("Building finished in slot %d of %s", b, s.settlementData.cityName.c_str());
                }
            }
        }
        // main building
        if (s.settlementData.bBuidingUnderConstruction) {
            s.settlementData.constructionTime--;
            if (s.settlementData.constructionTime <= 0) {
                s.settlementData.settlementTier = s.settlementData.pendingTier;
                s.settlementData.bBuidingUnderConstruction = false;
                s.settlementData.pendingTier = 0;
                SDL_Log("Construction finished: %s is now tier %d",
                    s.settlementData.cityName.c_str(), s.settlementData.settlementTier);
                FactionZone faction = provinces[s.settlementData.provinceID].owner;
                s.settlementData.buildings[0] = GetSettlementBuildingType(
                    s.settlementData.type, faction, s.settlementData.settlementTier);
                const BuildingData* data = GetBuildingData(s.settlementData.buildings[0]);
                if (data) s.settlementData.baseIncome = data->incomeBonus;
            }
        }
    }

        // Building destructions (takes 1 turn)
        for (auto it = buildingsMarkedDestroyed.begin(); it != buildingsMarkedDestroyed.end(); ) {
            it->second--;
            if (it->second <= 0) {
                int settlementIndex = it->first / 100;
                int slotIndex = it->first % 100;
                if (settlementIndex >= 0 && settlementIndex < (int)settlements.size()) {
                    Settlement& sel = settlements[settlementIndex];
                    if (slotIndex == 0) {
                        if (sel.settlementData.settlementTier > 1) {
                            sel.settlementData.settlementTier--;
                            FactionZone faction = provinces[sel.settlementData.provinceID].owner;
                            sel.settlementData.buildings[0] = GetSettlementBuildingType(
                                sel.settlementData.type, faction, sel.settlementData.settlementTier);
                            const BuildingData* mainData = GetBuildingData(sel.settlementData.buildings[0]);
                            if (mainData) sel.settlementData.baseIncome = mainData->incomeBonus;
                            SDL_Log("Main building of %s demolished down to tier %d",
                                sel.settlementData.cityName.c_str(), sel.settlementData.settlementTier);
                        }
                    }
                    else if (slotIndex < (int)sel.settlementData.buildings.size()) {
                        SDL_Log("Building destroyed in slot %d of %s", slotIndex, sel.settlementData.cityName.c_str());
                        sel.settlementData.buildings[slotIndex] = BuildingType::None;
                    }
                }
                it = buildingsMarkedDestroyed.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = buildingDamageRepairTimer.begin(); it != buildingDamageRepairTimer.end(); ) {
            it->second--;
            if (it->second <= 0) {
                int settlementIndex = it->first / 100;
                int slotIndex = it->first % 100;
                if (settlementIndex >= 0 && settlementIndex < (int)settlements.size())
                    SDL_Log("Building repaired in slot %d of %s", slotIndex, settlements[settlementIndex].settlementData.cityName.c_str());
                it = buildingDamageRepairTimer.erase(it);
            } else {
                ++it;
            }
        }
        // Buildings whose repair was paid for finish the next turn ()1turn
        for (auto it = buildingsBeingRepaired.begin(); it != buildingsBeingRepaired.end(); ) {
            it->second--;
            if (it->second <= 0) {
                int settlementIndex = it->first / 100;
                int slotIndex = it->first % 100;
                if (settlementIndex >= 0 && settlementIndex < (int)settlements.size())
                    SDL_Log("Paid repair finished in slot %d of %s", slotIndex, settlements[settlementIndex].settlementData.cityName.c_str());
                buildingsBeingRepairedOriginalTimer.erase(it->first); // <-- add this
                it = buildingsBeingRepaired.erase(it);
            } else {
                ++it;
            }
        }
        // Decrees tick active duration, then start cooldown
        for (auto it = decreeDurationRemaining.begin(); it != decreeDurationRemaining.end(); ) {
            it->second--;
            if (it->second <= 0) {
                int slot = it->first;
                const DecreeData* decreeData = GetDecreeData(player.faction, slot);
                decreeCooldownRemaining[slot] = decreeData ? decreeData->decreeCooldown : 20;
                SDL_Log("Decree in slot %d ended, cooldown started", slot);
                it = decreeDurationRemaining.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = decreeCooldownRemaining.begin(); it != decreeCooldownRemaining.end(); ) {
            it->second--;
            if (it->second <= 0) {
                SDL_Log("Decree in slot %d cooldown finished, available again", it->first);
                it = decreeCooldownRemaining.erase(it);
            } else {
                ++it;
            }
        }

    //Food (Old way)
        /*
         * if in segs 1,2,3 means produce less food than they consume.
         * foodStore gets negative. If reach 0, attrition, negative order, etc etc

        if (filledSegs == 1) {//consume food in storage before having famine
            if (player.foodStored > 0) {
                player.foodStored -= 9;
            }
        }
        else if (filledSegs == 2) {//consume food in storage
            if (player.foodStored > 0) {
                player.foodStored -= 6;
            }
        }
        else if (filledSegs == 3) {//consume food in storage
            if (player.foodStored > 0) {
                player.foodStored -=3;
            }
        }
        else if (filledSegs == 4) { // increase food in storage
           player.foodStored = std::min(player.foodStored+3, player.foodStorage);
        }
        else if (filledSegs == 5) {// increase food in storage
            player.foodStored = std::min(player.foodStored+6, player.foodStorage);
        }
        else if (filledSegs == 6) { // increase food in storage
            player.foodStored = std::min(player.foodStored+9, player.foodStorage);
        }
    */
        //FOOD New Way
        int foodSurplusPerProvince = GetFoodSurplusPerProvince();

        std::vector<int> ownedProvinceIDs;
        for (int provID = 0; provID < (int)provinces.size(); provID++) {
            if (provinces[provID].owner == player.faction) ownedProvinceIDs.push_back(provID);
        }

        if (foodSurplusPerProvince < 0 && !ownedProvinceIDs.empty()) {
            int perProvinceDeficit = -foodSurplusPerProvince; // positive amount each province owes this turn

            //Each province Use its own granary food rests first
            int totalShortfall = 0;
            for (int provID : ownedProvinceIDs) {
                int& stock = foodStoredByProvince[provID]; // creates entry at 0 the first time
                if (stock >= perProvinceDeficit) {
                    stock -= perProvinceDeficit;
                } else {
                    totalShortfall += (perProvinceDeficit - stock);
                    stock = 0;
                }
            }

            //Any emplty granary gets pulled from whichever other still has some
            // provinces still have food left, until covered or the whole kingdom is at 0.
            if (totalShortfall > 0) {
                for (int provID : ownedProvinceIDs) {
                    if (totalShortfall <= 0) break;
                    int& stock = foodStoredByProvince[provID];
                    if (stock <= 0) continue;
                    int take = std::min(stock, totalShortfall);
                    stock -= take;
                    totalShortfall -= take;
                }
            }
            // penalty in GetFoodPublicOrderModifier() applies when all granaries are empty
        }
        else if (foodSurplusPerProvince > 0 && !ownedProvinceIDs.empty()) {
            // Surplus: flat amount per province, capped at that province's own capacity
            for (int provID : ownedProvinceIDs) {
                int capacity = foodStorageCapacityByProvince.count(provID) ? foodStorageCapacityByProvince[provID] : 0;
                int& stock = foodStoredByProvince[provID];
                stock = std::min(stock + foodSurplusPerProvince, capacity);
            }
        }

        // Rebuild the kingdom-wide total from the per-province granaries
        player.foodStored = 0;
        for (auto& [provID, amount] : foodStoredByProvince) {
            player.foodStored += amount;
        }


        //GOODS STORAGE (per-type, expandablemore goods type)

        for (auto& [provinceID, producedByType] : goodsProducedThisTurnByProvinceAndType) {
        int capacity = goodsStorageCapacityByProvince.count(provinceID) ? goodsStorageCapacityByProvince[provinceID] : 0;

        auto& provinceStock = goodsStoredByProvinceAndType[provinceID];
        int currentStoredInProvince = 0;
        for (auto& [type, amount] : provinceStock) currentStoredInProvince += amount;

    // Raw Material calculation.
    for (auto& [type, producedAmount] : producedByType) {
        const ResourceData* resData = GetResourceData(type);
        bool isRaw = resData && resData->goodsCategory == ResourceCategory::Raw;
        if (!isRaw) continue;

        int spaceLeft = capacity - currentStoredInProvince;
        if (spaceLeft <= 0) break;

        int currentStoredForType = provinceStock.count(type) ? provinceStock[type] : 0;
        int typeCap = goodsMaxProductionByType.count(type) ? goodsMaxProductionByType[type] : -1;
        int toAdd = producedAmount;
        if (typeCap >= 0) {
            int roomUnderCap = typeCap - currentStoredForType;
            toAdd = std::min(toAdd, std::max(0, roomUnderCap));
        }
        toAdd = std::min(toAdd, spaceLeft);

        provinceStock[type] += toAdd;
        currentStoredInProvince += toAdd;
    }

    // Transformed goods calculation after the raw
    for (auto& [type, producedAmount] : producedByType) {
        const ResourceData* resData = GetResourceData(type);
        bool isTransformed = resData && resData->goodsCategory == ResourceCategory::Transformed;
        if (!isTransformed) continue;
        int spaceLeft = capacity - currentStoredInProvince;
        if (spaceLeft <= 0) break;

        int currentStoredForType = provinceStock.count(type) ? provinceStock[type] : 0;
        int typeCap = goodsMaxProductionByType.count(type) ? goodsMaxProductionByType[type] : -1;
        int toAdd = producedAmount;
        if (typeCap >= 0) {
            int roomUnderCap = typeCap - currentStoredForType;
            toAdd = std::min(toAdd, std::max(0, roomUnderCap));
        }
        toAdd = std::min(toAdd, spaceLeft);

        // production limite based on raw material
        ResourceType rawType = ResourceType::Fish; //default value
        int consumePerUnit = 0;
        bool needsRaw = GetRawResourceForTransformed(type, rawType, consumePerUnit);
        if (needsRaw) {
            int rawAvailable = provinceStock.count(rawType) ? provinceStock[rawType] : 0;
            toAdd = std::min(toAdd, rawAvailable / consumePerUnit);
        }

        if (toAdd <= 0) continue;

        provinceStock[type] += toAdd;
        currentStoredInProvince += toAdd;

        // consume raw materials
        if (needsRaw) {
            int consumedAmount = toAdd * consumePerUnit;
            provinceStock[rawType] -= consumedAmount;
            currentStoredInProvince -= consumedAmount;
        }
    }
}

        // Rebuild kingdom-wide totals from the per-province stockpiles
        player.currentGoods = 0;
        goodsStoredByType.clear();
        for (auto& [provinceID, typeMap] : goodsStoredByProvinceAndType) {
            for (auto& [type, amount] : typeMap) {
                player.currentGoods += amount;
                goodsStoredByType[type] += amount;
            }
        }


        ProcessWarAttritionForTurn();
        ProcessCommonEnemyAttitudeForTurn();

        //Attitude modifiers now temporary ones expire, decaying ones go down toward their floor (never 0)
        for (auto& [factionKey, mods] : dynamicAttitudeModifiers) {
            for (auto& m : mods) {
                if (m.turnsRemaining > 0) m.turnsRemaining--;

                if (m.name == AttitudeValues::BrokenTradeName)
                    m.name = AttitudeValues::PastBrokenTradeName;

                if (m.decayPerTurn > 0) {
                    if (m.value > m.minValue) m.value = std::max(m.minValue, m.value - m.decayPerTurn);
                    else if (m.value < m.minValue) m.value = std::min(m.minValue, m.value + m.decayPerTurn);
                }
            }
            // remove expired modifiers
            mods.erase(std::remove_if(mods.begin(), mods.end(),
                [](const AttitudeModifier& m) {
                    return m.turnsRemaining == 0 || (m.value == 0 && m.minValue == 0);
                }), mods.end());
        }

        ProcessTradeAgreementsForTurn();
        ProcessPregnancyEachTurn();
        ProcessNoblePregnancies();
        ProcessCharacterDieChance();

        //POPULATION
        //population increase each turn based on base random bonus + building bonus
        int buildingPeasantryBonus = 0;
        int buildingNobilityBonus = 0;
        int buildingClergyBonus = 0;
        int buildingPeasantryDeathBonus = 0;

        for (const auto &s : settlements) {
            if (provinces[s.settlementData.provinceID].owner != player.faction) continue;//Not player faction -> continue
            int settlement_index = (int)(&s - &settlements[0]);
            for (int slot_index = 0; slot_index < (int)s.settlementData.buildings.size(); slot_index++) {
                BuildingType building_type = s.settlementData.buildings[slot_index];
                if (building_type == BuildingType::None) continue;
                if (IsBuildingSlotDamaged(settlement_index, slot_index)) continue;
                const BuildingData *building_data = GetBuildingData(building_type);
                if (!building_data) continue;
                //birth bonus
                buildingPeasantryBonus += building_data->peasantryBornBonus;
                buildingNobilityBonus += building_data->nobilityBornBonus;
                buildingClergyBonus += building_data->clergyTrainedBonus;
                //death bonus
                buildingPeasantryDeathBonus += building_data->peasantryDeathBonus;
            }
        }
        float foodMultiplier = GetFoodPopulationGrowthMultiplier();
        //Population birth Modification from World Events.
        float worldEventBirthPeasantryMultiplier = 1.0f;
        float worldEventBirthNobilityMultiplier  = 1.0f;
        float worldEventBirthClergyMultiplier = 1.0f;
        if (PlayerFactionAffectedSettlement()) {
            if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
                worldEventBirthPeasantryMultiplier = activeEvent->populationGrowthPaysantryMultiplier;
                worldEventBirthNobilityMultiplier = activeEvent->populationGrowthNobilityMultiplier;
                worldEventBirthClergyMultiplier = activeEvent->populationGrowthClergyMultiplier;
            }
        }
        if (currentWorldsEvent == WorldEventsType::Justice) {
            worldEventBirthPeasantryMultiplier = GetJusticePaysantryGrowthMultiplier();
            worldEventBirthNobilityMultiplier = GetJusticeNobilityGrowthMultiplier();
        }


        int totalPeasantryBirths = (int)((float)(player.basePeasantryBirth + buildingPeasantryBonus) * foodMultiplier * endTurnSeasonMods.birthRateMultiplier * worldEventBirthPeasantryMultiplier);
        int totalNobilityBirths  = (int)((float)(player.baseNobilityBirth + buildingNobilityBonus) * foodMultiplier * endTurnSeasonMods.birthRateMultiplier * worldEventBirthNobilityMultiplier);
        int totalClergyBirths    = (int)((float)(player.baseClergyGrowth + buildingClergyBonus) * foodMultiplier * endTurnSeasonMods.birthRateMultiplier * worldEventBirthClergyMultiplier);

        float worldEventDeathPeasantryMultiplier = 1.0f;
        float worldEventDeathNobilityMultiplier = 1.0f;
        float worldEventDeathClergyMultiplier = 1.0f;
        if (PlayerFactionAffectedSettlement()) {
            if (const WorldEventsData* activeEvent = GetActiveWorldEventData()) {
                worldEventDeathPeasantryMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathPaysantryMultiplier);
                worldEventDeathNobilityMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathNobilityMultiplier);
                worldEventDeathClergyMultiplier = GetWorldEventScaledDeathMultiplier(activeEvent->populationDeathClergyMultiplier);
            }
        }

        // deaths scaled by season death multiplier (winter = harsher, summer = milder)
        int totalPeasantryDeaths = (int)((float)(player.basePeasantryDeath + buildingPeasantryDeathBonus) * endTurnSeasonMods.deathRateMultiplier * worldEventDeathPeasantryMultiplier);
        int totalNobilityDeaths  = (int)((float)player.baseNobilityDeath * endTurnSeasonMods.deathRateMultiplier * worldEventDeathNobilityMultiplier);
        int totalClergyDeaths    = (int)((float)player.baseClergyDeath * endTurnSeasonMods.deathRateMultiplier * worldEventDeathClergyMultiplier);

        // net change with death
        player.nextTurnPeasantryAmount = totalPeasantryBirths - totalPeasantryDeaths;
        player.nextTurnNobilityAmount  = totalNobilityBirths  - totalNobilityDeaths;
        player.nextTurnClergyAmount = totalClergyBirths - totalClergyDeaths;

        // Added to current population
        player.currentPeasantryAmount += player.nextTurnPeasantryAmount;
        player.currentNobilityAmount  += player.nextTurnNobilityAmount;
        player.currentClergyAmount    += player.nextTurnClergyAmount;

        // Population can't go lower than 0
        if (player.currentPeasantryAmount < 0) player.currentPeasantryAmount = 0;
        if (player.currentNobilityAmount < 0)  player.currentNobilityAmount = 0;
        if (player.currentClergyAmount < 0)    player.currentClergyAmount = 0;

        // Re randomize the base Birth and death of each population after the end turn for a different outcome each turn.
        player.basePeasantryBirth = 70 + rand() % 21;
        player.basePeasantryDeath = 25 + rand() % 16;
        player.baseNobilityBirth  = 8  + rand() % 13;
        player.baseNobilityDeath  = 2  + rand() % 9;
        player.baseClergyGrowth   = 1  + rand() % 5;
        player.baseClergyDeath    = 1  + rand() % 4;

        // FACTION TURNS~! -> player banner first, then the AI factions. Banner is drawn from Game()
        std::vector<FactionZone> turnOrder = { FactionZone::Knight, FactionZone::Viking, FactionZone::Samurai };
        int playerIndex = 0;
        for (int i = 0; i < (int)turnOrder.size(); i++) {
            if (turnOrder[i] == player.faction) { playerIndex = i; break; }
        }
        std::vector<FactionZone> factionTurnOrder;
        factionTurnOrder.push_back(player.faction); // the player is the FIRST banner now
        for (int i = 1; i < (int)turnOrder.size(); i++) {
            factionTurnOrder.push_back(turnOrder[(playerIndex + i) % turnOrder.size()]);
        }
        StartFactionTurns(factionTurnOrder);

    currentTurn++;
    SDL_Log("Turn %d || your turn (%d)", currentTurn, (int)player.faction);
    ProcessNobleTraits();

    // Tick down the currently active event, if any
    if (activeWorldEventTurnsRemaining > 0) {
        //plague is propaging each turn
        if (currentWorldsEvent == WorldEventsType::Plague) {
            SpreadPlague();
        }
        //fire is propagin each turn
        if (currentWorldsEvent == WorldEventsType::Fire) {
            SpreadFire();
        }

        activeWorldEventTurnsRemaining--;//decrease it after a turn
        if (activeWorldEventTurnsRemaining <= 0) {
            //remove plague effects
            if (currentWorldsEvent == WorldEventsType::Plague) {
                for (auto& s : settlements) s.bIsInfectedByPlague = false;
            }
            //remove fire effects
            if (currentWorldsEvent == WorldEventsType::Fire) {
                for (auto& s:settlements) s.bIsOnFire = false;
            }
            //For justice
            if (currentWorldsEvent == WorldEventsType::Justice) {
                bJusticeChoiceResolved = false;
                justiceChoiceMade = 0;
            }

            currentWorldsEvent = WorldEventsType::None; // go back to normal
            SDL_Log("World event ended. For now :o");
        }
    }

    // Only roll for a new event once no event is currently active
    if (activeWorldEventTurnsRemaining <= 0) {
        worldEventCountdown--;
        if (worldEventCountdown <= 0) {
           currentWorldsEvent = PickRandomWorldEvents();
            const WorldEventsData* newEventData = GetWorldEventData(currentWorldsEvent);
            activeWorldEventTurnsRemaining = newEventData ? newEventData->durationTurns : 1;
            bWorldEventInfoPopup = true;
            worldEventCountdown = RollWorldEventCountdown(); // countdown to the one after this

            //If its an earthquake, hit 6 random settlements anywhere on the map
            if (currentWorldsEvent == WorldEventsType::Earthquake && !settlements.empty()) {
                int settlementsToHit = std::min(6, (int)settlements.size());
                std::vector<int> availableIndices(settlements.size());
                std::iota(availableIndices.begin(), availableIndices.end(), 0);

                for (int i = 0; i < settlementsToHit; i++) {
                    int randomPick = (int)SDL_rand((int)availableIndices.size());
                    int hitSettlementIndex = availableIndices[randomPick];
                    DamageSettlementBuildings(hitSettlementIndex);

                    // remove it so it can't be picked twice
                    availableIndices.erase(availableIndices.begin() + randomPick);
                }
            }
            //if plague, infect one random clean settlement per turn
            if (currentWorldsEvent == WorldEventsType::Plague && !settlements.empty()) {
                int healtySettlementIndex = (int)SDL_rand((int)settlements.size());
                settlements[healtySettlementIndex].bIsInfectedByPlague = true;
                SDL_Log("Plague started in %s", settlements[healtySettlementIndex].settlementData.cityName.c_str());
            }
            if (currentWorldsEvent == WorldEventsType::Fire && !settlements.empty()) {
                int healtySettlementIndex = (int)SDL_rand((int)settlements.size());
                settlements[healtySettlementIndex].bIsOnFire = true;
                DamageSettlementBuildings(healtySettlementIndex);
                SDL_Log("Fire stated in %s", settlements[healtySettlementIndex].settlementData.cityName.c_str());
            }

        }
    }
}

    SDL_AppResult RunCallBacks() {
        static uint64_t lastTime = SDL_GetTicks();
        //temps global
        const uint64_t currentTime = SDL_GetTicks();
        deltaTime = static_cast<float>(currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        //fps
        CalculateFPS(deltaTime);
        switch (StateActuel) {
            case State::Menu:
                if (trackMusique && !MIX_TrackPlaying(trackMusique)) {
                    MIX_PlayTrack(trackMusique, -1);
                }
                Menu(deltaTime);
                break;
            case State::ChooseCharacter:
                ChooseCharacter(deltaTime);
                break;
            case State::Game:
                Game(deltaTime);
                break;
            case State::Tutorial:
                Tutorial(deltaTime);
                break;
            case State::Options:
                Options(deltaTime);
                break;
            case State::Credits:
                Credits(deltaTime);
                break;
            case State::Technology:
                TechnologyTree(deltaTime);
                break;
            case State::Quit:
                return SDL_APP_SUCCESS;
        }
        return SDL_APP_CONTINUE;
    }

};


#include "TextureLoader.h"

SDL_AppResult
SDL_AppInit(void **appstate, int argc, char *argv[]) {
    GameApp &app = GameApp::GetInstance();
    return SDL_APP_CONTINUE;
}
//les events touches etc
SDL_AppResult
SDL_AppEvent(void *appstate, SDL_Event *event) {
    GameApp &app = GameApp::GetInstance();

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && event->button.button == SDL_BUTTON_LEFT) {
        //Les variables
        float nouveauX, nouveauY;

        //new variables if fullScreen vs window mod
        SDL_RenderCoordinatesFromWindow(app.renderer, event->button.x, event->button.y, &nouveauX, &nouveauY);
        SDL_FPoint MousePT = {nouveauX, nouveauY};
        //protection during other ai turn
        if (app.StateActuel == State::Game && app.bFactionTurnsRunning) {
            return SDL_APP_CONTINUE;
        }
        //IF IN MENU
        if (app.StateActuel == State::Menu) {
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonPlay)) {
                app.StateActuel = State::ChooseCharacter;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonTutorial)) {
                app.StateActuel = State::Tutorial;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonOptions)) {
                app.StateActuel = State::Options;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonQuit)) {
                app.StateActuel = State::Quit;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonCredits)) {
                app.StateActuel = State::Credits;
            }
        }
        //IF IN CHOOSE FACTION
        if (app.StateActuel == State::ChooseCharacter) {
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonKnight)) {
                app.selectedFaction = 0;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonViking)) {
                app.selectedFaction = 1;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonSamurai)) {
                app.selectedFaction = 2;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.BoutonStartCampaign)) {
                if (app.selectedFaction == 0) {
                    app.player.faction = FactionZone::Knight;
                }
                else if (app.selectedFaction == 1) {
                    app.player.faction = FactionZone::Viking;
                }
                else if (app.selectedFaction == 2) {
                    app.player.faction = FactionZone::Samurai;
                }
                app.LeaderBaseStats();//load
                app.StateActuel= State::Game;
            }
            //Circle
            if (app.ClickInsideCircle(nouveauX, nouveauY, app.BoutonReturn)) {
                app.StateActuel = State::Menu;
            }

        }
        //IF IN GAME
        //When pressded it shows the position of 1 tile
        if (app.StateActuel == State::Game) {


            // In diplomacy popup only Return button Works and nothing else from the background
            if (app.bDiplomacyInfoPopup) {
                //Declare War panel: only its 2 buttons work, everything else is blocked
                //Deal rejected panel
                if (app.bShowDealRejectedPanel) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.DealRejectedOkButton)) {
                        app.bShowDealRejectedPanel = false; // back todeal screen
                    }
                    return SDL_APP_CONTINUE;
                }
                //End treaty confirmation panel
                if (app.bShowEndTreatyPanel) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.EndTreatyConfirmButton)) {
                        app.EndTreaty(app.selectedDiplomacyFaction, app.treatyToEnd);
                        app.bShowEndTreatyPanel = false;
                        app.treatyToEnd = GameApp::EndableTreaty::None;
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.EndTreatyCancelButton)) {
                        app.bShowEndTreatyPanel = false;
                        app.treatyToEnd = GameApp::EndableTreaty::None;
                    }
                    return SDL_APP_CONTINUE; // block everything behind the panel
                }

                if (app.bShowDeclareWarPanel) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.DeclareWarConfirmButton)) {
                        GameApp::DiplomacyState& warState = app.diplomacyWithFaction[(int)app.selectedDiplomacyFaction];
                        app.ApplyTreaty(GameApp::TreatyType::DeclareWar, warState); // resets every treaty + bAtWar = true
                        app.ClearTreatyAttitudes(app.selectedDiplomacyFaction);// remove their decaying bonuses
                        app.ResumeWarAttrition(app.selectedDiplomacyFaction);
                        app.ProcessCommonEnemyAttitudeForTurn(false);
                        app.dealDemands.clear();
                        app.dealDemandsScrollOffset = 0.f;
                        app.dealOffers.clear();
                        app.dealResourceDemands.clear();
                        app.dealOffersScrollOffset = 0.f;
                        app.dealGoldDemandOffer = 0.f;
                        app.bShowDeclareWarPanel = false;
                        app.bIsTradingWithSpecificFaction = false; // back to the Known Factions screen
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.DeclareWarCancelButton)) {
                        app.bShowDeclareWarPanel = false; // back to the deal screen, demands untouched
                    }
                    return SDL_APP_CONTINUE;
                }
                //Dots of the Payments panel: only one active at a time
                if (app.bShowPaymentPanel) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.PaymentOfferGiftDot)) {
                        app.bOfferGift = true;
                        app.bDemandPayment = false;
                        return SDL_APP_CONTINUE;
                    }
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.PaymentDemandDot)) {
                        app.bOfferGift = false;
                        app.bDemandPayment = true;
                        return SDL_APP_CONTINUE;
                    }
                    //Gifts are selectable only if the player has the gold
                    for (int i = 0; i < (int)app.giftOptionRects.size(); i++) {
                        if (SDL_PointInRectFloat(&MousePT, &app.giftOptionRects[i])) {
                            if (app.player.currentGold >= GameApp::giftCosts[i]) {
                                app.bIsSmallGift = (i == 0);
                                app.bIsMediumGift = (i == 1);
                                app.bIsLargeGift = (i == 2);
                            } else {
                                SDL_Log("Not enough gold for this gift! Need: %d, have: %d", GameApp::giftCosts[i], app.player.currentGold);
                            }
                            return SDL_APP_CONTINUE;
                        }
                    }
                    //Accept -> the gift goes into "Your Offers"
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.PaymentConfirmButton)) {
                        if (app.bOfferGift) {
                            int selectedGift = app.GetSelectedGiftIndex();
                            if (selectedGift < 0 || app.player.currentGold < GameApp::giftCosts[selectedGift]) {
                                return SDL_APP_CONTINUE; //nothing selected or can't afford
                            }
                            //a deal only holds one gold gift : replace the previous one
                            app.dealOffers.erase(
                                std::remove_if(app.dealOffers.begin(), app.dealOffers.end(),
                                    [](const GameApp::DealOffer& o) { return o.type == GameApp::OfferType::GoldGift; }),
                                app.dealOffers.end());
                            app.dealOffers.push_back({GameApp::OfferType::GoldGift, GameApp::giftCosts[selectedGift]});
                        }
                        else if (app.bDemandPayment) {
                            if (app.demandMaxAmount <=0) return SDL_APP_CONTINUE;
                            app.dealGoldDemandOffer = app.demandIncomeAmount;
                        }
                        app.bShowPaymentPanel = false;
                        app.bIsTradingWithSpecificFaction = true;
                        return SDL_APP_CONTINUE;
                    }
                    //Cancel -> back to the deal screen
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.PaymentCancelButton)) {
                        app.bShowPaymentPanel = false;
                        app.bIsSmallGift = app.bIsMediumGift = app.bIsLargeGift = false;
                        return SDL_APP_CONTINUE;
                    }
                    //Demand money. left and right arrow
                    if (app.bDemandPayment) {
                        if (SDL_PointInRectFloat(&MousePT, &app.arrowMinusRect)) {
                            app.demandIncomeAmount = std::max(app.demandIncomeAmount - 50, app.demandMinAmount);
                            return SDL_APP_CONTINUE;
                        }
                        if (SDL_PointInRectFloat(&MousePT, &app.arrowPlusRect)) {
                            app.demandIncomeAmount = std::min(app.demandIncomeAmount + 50, app.demandMaxAmount);
                            return SDL_APP_CONTINUE;
                        }
                    }

                    return SDL_APP_CONTINUE; //block everything behind the panel
                }
                //Trade panel +/- buttons for each resource + Confirm/Cancel
                if (app.bShowTradePanel) {
                    SDL_FRect sliderHit = {app.tradeSliderRect.x - 8.f, app.tradeSliderRect.y - 6.f, app.tradeSliderRect.w + 16.f, app.tradeSliderRect.h + 12.f};
                    if (SDL_PointInRectFloat(&MousePT, &sliderHit)) {
                        app.bIsDraggingTradeSlider = true;
                        float t = std::clamp((nouveauX - app.tradeSliderRect.x) / app.tradeSliderRect.w, 0.f, 1.f);
                        app.sliderAmount = 1 + (int)std::round(t * 9.f);
                        return SDL_APP_CONTINUE;
                    }

                    //Hold Shift to change by 5 instead of 1
                    const bool* tradeKeys = SDL_GetKeyboardState(nullptr);
                    const int tradeStep = tradeKeys[SDL_SCANCODE_LSHIFT] ? 5 : 1;
                    //sign = -1 for minus, +1 for plus
                    auto handleTradeArrows = [&](const std::vector<std::pair<SDL_FRect, ResourceType>>& rects, std::unordered_map<ResourceType, int>& amounts, bool bOfferSide, int sign) -> bool {
                        for (const auto& [rect, type] : rects) {
                            if (SDL_PointInRectFloat(&MousePT, &rect)) {
                                int maxAmount = app.GetTradeStock(bOfferSide, type);
                                int& amount = amounts[type];
                                amount = std::clamp(amount + sign * tradeStep, 0, maxAmount);
                                return true;
                            }
                        }
                        return false;
                    };

                    if (handleTradeArrows(app.tradeOfferMinusRects, app.tradeOfferAmounts, true, -1)) return SDL_APP_CONTINUE;
                    if (handleTradeArrows(app.tradeOfferPlusRects,app.tradeOfferAmounts, true, +1)) return SDL_APP_CONTINUE;
                    if (handleTradeArrows(app.tradeDemandMinusRects, app.tradeDemandAmounts, false, -1)) return SDL_APP_CONTINUE;
                    if (handleTradeArrows(app.tradeDemandPlusRects, app.tradeDemandAmounts, false, +1)) return SDL_APP_CONTINUE;

                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.TradeConfirmButton)) {
                        app.CommitTradePanelToDeal();
                        app.bShowTradePanel = false;
                        app.bIsTradingWithSpecificFaction = true;
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.TradeCancelButton)) {
                        app.tradeOfferAmounts.clear();
                        app.tradeDemandAmounts.clear();
                        app.bShowTradePanel = false;
                    }
                    return SDL_APP_CONTINUE;
                }
                //Add Offer/Demand + treaty list (only when negotiating)
                if (app.bIsTradingWithSpecificFaction) {
                    // remove a demand with its X button
                    if (SDL_PointInRectFloat(&MousePT, &app.dealOffersViewportRect)) {
                        for (auto& [rect, index] : app.dealOfferRemoveRects) {
                            if (SDL_PointInRectFloat(&MousePT, &rect)) {
                                if (index >= 0 && index < (int)app.dealOffers.size())
                                    app.dealOffers.erase(app.dealOffers.begin() + index);
                                return SDL_APP_CONTINUE;
                            }
                        }
                    }
                    for (auto& [rect, index] : app.dealDemandRemoveRects) {
                        if (SDL_PointInRectFloat(&MousePT, &rect)) {
                            if (index == -1) {
                                app.dealGoldDemandOffer = 0;
                            } else if (index <= -2) {
                                int resIdx = -2 - index;
                                if (resIdx >= 0 && resIdx < (int)app.dealResourceDemands.size())
                                    app.dealResourceDemands.erase(app.dealResourceDemands.begin() + resIdx);
                            } else if (index < (int)app.dealDemands.size()) {
                                app.dealDemands.erase(app.dealDemands.begin() + index);
                            }
                            return SDL_APP_CONTINUE;
                        }
                    }
                    if (app.bShowTreatyList) {
                        for (auto& [rect, treaty] : app.treatyListRects) {
                            if (SDL_PointInRectFloat(&MousePT, &rect)) {
                                //War is not a demand open the Declare War panel instead
                                if (treaty == GameApp::TreatyType::DeclareWar) {
                                    app.bShowDeclareWarPanel = true;
                                    app.bShowTreatyList = false;
                                    return SDL_APP_CONTINUE;
                                }
                                //Payments own panel
                                if (treaty == GameApp::TreatyType::Payment) {
                                    app.bShowPaymentPanel = true;
                                    app.bShowTreatyList = false;
                                    app.bOfferGift = true;
                                    app.bDemandPayment = false;
                                    app.bIsSmallGift = (app.player.currentGold >= GameApp::giftCosts[0]);
                                    app.bIsMediumGift = false;
                                    app.bIsLargeGift = false;
                                    return SDL_APP_CONTINUE;
                                }
                                //Trade
                                if (treaty == GameApp::TreatyType::Trade) {
                                    app.bShowTradePanel = true;
                                    app.bShowTreatyList = false;
                                    app.tradeOfferAmounts.clear();
                                    app.tradeDemandAmounts.clear();
                                    return SDL_APP_CONTINUE;

                                }
                                // milirary alliance replace a defensive while pending demand.
                                if (treaty == GameApp::TreatyType::MilitaryAlliance) {
                                    app.dealDemands.erase(
                                        std::remove(app.dealDemands.begin(), app.dealDemands.end(), GameApp::TreatyType::DefensivePact),
                                        app.dealDemands.end());
                                }
                                app.dealDemands.push_back(treaty);
                                app.bShowTreatyList = false;
                                return SDL_APP_CONTINUE;
                            }
                        }
                    }
                    //X button on a current treaty -> open the confirmation panel
                    for (auto& [rect, endType] : app.endTreatyButtonRects) {
                        if (SDL_PointInRectFloat(&MousePT, &rect)) {
                            app.treatyToEnd = endType;
                            app.bShowEndTreatyPanel = true;
                            app.bShowTreatyList = false;
                            return SDL_APP_CONTINUE;
                        }
                    }
                    if (SDL_PointInRectFloat(&MousePT, &app.DiplomacyAddOfferDemandButton)) {
                        app.bShowTreatyList = !app.bShowTreatyList;
                        return SDL_APP_CONTINUE;
                    }
                }

                // Les rangées de factions ne doivent marcher que hors négociation
                if (!app.bIsTradingWithSpecificFaction) {
                    for (auto& [rect, faction] : app.diplomacyFactionRowRects) {
                        if (SDL_PointInRectFloat(&MousePT, &rect)) {
                            app.selectedDiplomacyFaction = faction;
                            return SDL_APP_CONTINUE;
                        }
                    }
                }
                //Buttons before initiating Trade
                if (!app.bIsTradingWithSpecificFaction && app.ClickInsideCircle(nouveauX, nouveauY, app.DiplomacyButtonReturnGame)) {
                    app.bDiplomacyInfoPopup = false;
                }
                if (app.ClickInsideCircle(nouveauX, nouveauY, app.DiplomacyButtonStartGame)) {
                    app.bIsTradingWithSpecificFaction = true;
                }
                //Buttons after initiating Trade
                if (app.bIsTradingWithSpecificFaction && app.ClickInsideCircle(nouveauX, nouveauY, app.DiplomacyMakeDealButton)) {
                    GameApp::DealEvaluation makeDealEval = app.EvaluateCurrentDeal(app.selectedDiplomacyFaction);
                    if (makeDealEval.rating == GameApp::ProposalRating::Empty) return SDL_APP_CONTINUE;
                    SDL_Log("Deal eval: attitude %d + treaties %d + offered %d - demanded %d = %d (%s)",
                        makeDealEval.attitude, makeDealEval.treatyValue, makeDealEval.offeredValue,
                        makeDealEval.demandedValue, makeDealEval.total,
                        app.GetProposalLabel(makeDealEval.rating));
                    if (makeDealEval.rating == GameApp::ProposalRating::Insulting ||
                        makeDealEval.rating == GameApp::ProposalRating::Intriguing) {
                        SDL_Log("The other faction rejected the deal");
                        app.bShowTreatyList = false;
                        app.bShowDealAcceptedPanel = false;
                        app.bShowDealRejectedPanel = true;
                        return SDL_APP_CONTINUE;
                        }
                    AiFactionState *dealAiState = app.aiBehaviour.GetState(app.selectedDiplomacyFaction);

                    // ai can pay what you ask for
                    if (app.dealGoldDemandOffer > 0 && (
                            !dealAiState || dealAiState->currentGold < app.dealGoldDemandOffer)) {
                        SDL_Log("The other faction can't pay %d gold", app.dealGoldDemandOffer);
                        return SDL_APP_CONTINUE;
                    }

                    bool bHasGoodsInDeal = !app.dealResourceDemands.empty();
                    for (const auto &o: app.dealOffers)
                        if (o.type == GameApp::OfferType::Resource) bHasGoodsInDeal = true;

                    if (bHasGoodsInDeal) {
                        //security
                        const GameApp::DiplomacyState &currentState = app.diplomacyWithFaction[(int)app.selectedDiplomacyFaction];
                        if (currentState.bTrade || currentState.tradeTurnsRemaining > 0) {
                            SDL_Log("A trade agreement already exists with this faction");
                            return SDL_APP_CONTINUE;
                        }
                        if (!dealAiState) return SDL_APP_CONTINUE;
                        int totalOffered = 0, totalDemanded = 0;
                        for (const auto &o: app.dealOffers) {
                            if (o.type != GameApp::OfferType::Resource) continue;
                            if (app.GetTradeStock(true, o.resourceType) < o.amount) {
                                SDL_Log("You don't have enough of resource %d", (int) o.resourceType);
                                return SDL_APP_CONTINUE;
                            }
                            totalOffered += o.amount;
                        }
                        for (const auto &d: app.dealResourceDemands) {
                            if (app.GetTradeStock(false, d.type) < d.amount) {
                                SDL_Log("The other faction doesn't have enough of resource %d", (int) d.type);
                                return SDL_APP_CONTINUE;
                            }
                            totalDemanded += d.amount;
                        }

                        auto playerGoodsCap = app.GetFactionGoodsCapacityByProvince(app.player.faction);
                        auto aiGoodsCap = app.GetFactionGoodsCapacityByProvince(app.selectedDiplomacyFaction);
                        if (app.GetFreeGoodsSpace(playerGoodsCap, app.goodsStoredByProvinceAndType) + totalOffered <
                            totalDemanded) {
                            SDL_Log("Not enough goods storage space for the goods you would receive");
                            return SDL_APP_CONTINUE;
                        }
                        if (app.GetFreeGoodsSpace(aiGoodsCap, dealAiState->goodsStoredByProvinceAndType) + totalDemanded
                            < totalOffered) {
                            SDL_Log("The other faction doesn't have enough storage space");
                            return SDL_APP_CONTINUE;
                        }
                    }

                    // gold is only spent here, when the deal is proposed
                    int totalGoldOffered = app.GetTotalGoldOffered();
                    if (totalGoldOffered > 0 && !app.player.SpendGold(totalGoldOffered)) {
                        SDL_Log("Not enough gold for this deal! Need: %d", totalGoldOffered);
                        return SDL_APP_CONTINUE;
                    }
                    if (totalGoldOffered > 0 && dealAiState) {
                        dealAiState->currentGold += totalGoldOffered;
                    }
                    //Gift = gold offered and NOTHING asked in return //Bonus attribute
                    bool bPureGift = app.dealDemands.empty() && app.dealResourceDemands.empty() && app.dealGoldDemandOffer <= 0;
                    if (totalGoldOffered > 0 && bPureGift) {
                        app.AddGiftAttitude(app.selectedDiplomacyFaction, totalGoldOffered);
                    }
                    if (app.dealGoldDemandOffer > 0 && dealAiState) {
                        dealAiState->currentGold -= app.dealGoldDemandOffer;
                        app.player.AddGold(app.dealGoldDemandOffer);
                    }

                    // treaties apply whether or not goods are involved
                    GameApp::DiplomacyState &state = app.diplomacyWithFaction[(int) app.selectedDiplomacyFaction];
                    for (GameApp::TreatyType t: app.dealDemands) {
                        app.ApplyTreaty(t, state);
                        app.ApplyTreatyAttitude(app.selectedDiplomacyFaction, t, state);
                        if (t == GameApp::TreatyType::MakePeace) app.OnPeaceMade(app.selectedDiplomacyFaction);
                    }
                    app.ProcessCommonEnemyAttitudeForTurn(false);

                    if (bHasGoodsInDeal && dealAiState) {
                        state.tradeGive.clear();
                        state.tradeReceive.clear();
                        for (const auto &o: app.dealOffers)
                            if (o.type == GameApp::OfferType::Resource) state.tradeGive.push_back({
                                o.resourceType, o.amount
                            });
                        for (const auto &d: app.dealResourceDemands)
                            state.tradeReceive.push_back({d.type, d.amount});
                        state.tradeTurnsRemaining = std::max(1, app.dealTradeTurns);
                        app.ApplyTreaty(GameApp::TreatyType::Trade, state);
                        app.RunTradeExchange(app.selectedDiplomacyFaction, state);
                    }

                    app.dealTradeTurns = 1;
                    app.sliderAmount = 1;
                    app.dealDemands.clear();
                    app.dealDemandsScrollOffset = 0.f;
                    app.dealOffers.clear();
                    app.dealResourceDemands.clear();
                    app.dealOffersScrollOffset = 0.f;
                    app.dealGoldDemandOffer = 0;
                    app.bShowTreatyList = false;
                    app.bShowDealAcceptedPanel = true;
                    app.bShowDealRejectedPanel = true;
                    return SDL_APP_CONTINUE;
                }

                // Cancel
                if (app.bIsTradingWithSpecificFaction && app.ClickInsideCircle(
                        nouveauX, nouveauY, app.DiplomacyQuitDealButton)) {
                    app.bIsTradingWithSpecificFaction = false;
                    app.bShowTreatyList = false;
                    app.dealDemands.clear();
                    app.dealDemandsScrollOffset = 0.f;
                    app.dealOffers.clear();
                    app.dealResourceDemands.clear();
                    app.dealOffersScrollOffset = 0.f;
                    app.dealGoldDemandOffer = 0;
                    return SDL_APP_CONTINUE;
                }

                return SDL_APP_CONTINUE;
            }
            //only return buttons that works inside bFamiluHierarchy and nothing else
            if (app.bFamilyHierarchyInfoPopup) {
                if (app.officeConfirmOffice >= 0) {
                    const bool bAccept = app.ClickInsideCircle(nouveauX, nouveauY, app.confirmHeirButton);
                    if (bAccept)
                        app.ToggleOffice(app.officeConfirmOffice, app.officeConfirmIndex);
                    if (bAccept || app.ClickInsideCircle(nouveauX, nouveauY, app.cancelHeirButton)) {
                        app.officeConfirmOffice = -1;
                        app.officeConfirmIndex = -1;
                    }
                    return SDL_APP_CONTINUE; // block everything behind
                }
                if (app.heirConfirmIndex >= 0) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.confirmHeirButton)) {
                        app.DeclareHeir(app.heirConfirmIndex);
                        app.heirConfirmIndex = -1;
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.cancelHeirButton)) {
                        app.heirConfirmIndex = -1;
                    }
                    return SDL_APP_CONTINUE;
                }
                if (app.marriagePopup != GameApp::MarriagePopup::None) {
                    using Popup = GameApp::MarriagePopup;
                    if (app.marriagePopup == Popup::SeekWife || app.marriagePopup == Popup::Divorce) {
                        if (app.ClickInsideCircle(nouveauX, nouveauY, app.confirmSeekingWifeBrokeUpButton))
                            app.bPlayerConfirmSeekingWifeBrokeUp = true;
                        else if (app.ClickInsideCircle(nouveauX, nouveauY, app.cancelSeekingWifeBrokeUpButton))
                            app.marriagePopup = Popup::None;
                    }
                    else if (app.marriagePopup == Popup::BrideOffer) {
                        if (SDL_PointInRectFloat(&MousePT, &app.takeHandButtonRect)) {
                            //gold was already spent at "Are you sure"
                            app.AcceptBride();
                            app.marriagePopup = Popup::None;
                        }
                        else if (SDL_PointInRectFloat(&MousePT, &app.turnDownButtonRect))
                            app.marriagePopup = Popup::None;
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.divorceDoneOkButton))
                        app.marriagePopup = Popup::None;

                    return SDL_APP_CONTINUE; // block everything behind
                }
                if (SDL_PointInRectFloat(&MousePT, &app.characterDetailsButtonRect)) {
                    app.bShowCharacterDetails = true;
                }
                if (app.bShowCharacterDetails) {
                    if (app.ClickInsideCircle(nouveauX, nouveauY, app.characterDetailsAcceptButton)) {
                        //TODO: apply the changes (traits, followers) before closing
                        app.bShowCharacterDetails = false;
                    }
                    else if (app.ClickInsideCircle(nouveauX, nouveauY, app.characterDetailsCloseButton)) {
                        app.bShowCharacterDetails = false;
                    }
                    return SDL_APP_CONTINUE;
                }
                for (int i = 0; i < GameApp::kOfficeCount; i++) {
                    if (SDL_PointInRectFloat(&MousePT, &app.officeButtonRects[i])) {
                        app.RequestOffice(i, app.selectedBabyIndex);
                        return SDL_APP_CONTINUE;
                    }
                }
                if (app.ClickInsideCircle(nouveauX, nouveauY, app.FamilyHierarchyButtonReturnGame)) {
                    app.bFamilyHierarchyInfoPopup = false;
                }
                //member type buttons (placeholder)
                if (SDL_PointInRectFloat(&MousePT, &app.memberGeneralsButtonRect)) {
                    app.bMemberGeneralsSelectedButton = true;
                    app.bMemberGovernorsSelectedButton = false;
                    app.bMemberFamilyMembersSelectedButton = false;
                }
                else if (SDL_PointInRectFloat(&MousePT, &app.memberGovernorsButtonRect)) {
                    app.bMemberGeneralsSelectedButton = false;
                    app.bMemberGovernorsSelectedButton = true;
                    app.bMemberFamilyMembersSelectedButton = false;
                }
                else if (SDL_PointInRectFloat(&MousePT, &app.memberFamilyMembersButtonRect)) {
                    app.bMemberGeneralsSelectedButton = false;
                    app.bMemberGovernorsSelectedButton = false;
                    app.bMemberFamilyMembersSelectedButton = true;
                }
                else if (app.selectedFamilyCharacter == GameApp::FamilyHierarchyUIType::BabyChild && SDL_PointInRectFloat(&MousePT, &app.declareHeirButtonRect)) {
                    app.heirConfirmIndex = app.selectedBabyIndex;
                }
                else if (SDL_PointInRectFloat(&MousePT, &app.arrangeMBreakUpMButtonRect)) {
                    app.marriageTargetIndex = -1;
                    if (app.HasAlreadyWife()) app.marriagePopup = GameApp::MarriagePopup::Divorce;
                    else app.TryArrangeMarriage();
                }
                else if (int noble = app.GetRectIndexAt(app.nobleMarryButtonRects, MousePT); noble >= 0) {
                    app.marriageTargetIndex = noble;
                    if (app.HasSpouse(noble)) app.marriagePopup = GameApp::MarriagePopup::Divorce;
                    else app.TryArrangeMarriage(noble);
                }
                else if (int spouse = app.GetRectIndexAt(app.nobleSpouseCardRects, MousePT); spouse >= 0) {
                    app.selectedFamilyCharacter = GameApp::FamilyHierarchyUIType::NobleSpouse;
                    app.selectedBabyIndex = spouse;
                }
                //select a character
                else if (SDL_PointInRectFloat(&MousePT, &app.leaderCardRect)) {
                    app.selectedFamilyCharacter = GameApp::FamilyHierarchyUIType::Leader;
                }
                else if (app.wifeVariantTextureIndex >= 1 && SDL_PointInRectFloat(&MousePT, &app.wifeCardRect)) {
                    app.selectedFamilyCharacter = GameApp::FamilyHierarchyUIType::Wife;
                }//select a child
                else if (int clickedBaby = app.GetBabyCardIndexAt(MousePT); clickedBaby >= 0) {
                    app.selectedFamilyCharacter = GameApp::FamilyHierarchyUIType::BabyChild;
                    app.selectedBabyIndex = clickedBaby;
                }
                //FamilyTree viewport input
                else if (SDL_PointInRectFloat(&MousePT, &app.familyTreeViewportRect)) {
                    app.bIsDraggingFamilyTree = true;
                    app.lastFamilyTreeDragX = nouveauX;
                    app.lastFamilyTreeDragY = nouveauY;
                }
                return SDL_APP_CONTINUE;
            }


            // Minimap click -> jump camera there
            SDL_FPoint miniMapPt = {nouveauX, nouveauY};
            if (app.miniMapWorldScale > 0.f && SDL_PointInRectFloat(&miniMapPt, &app.miniMapBoxRect)) {
                float worldClickX = (nouveauX - app.miniMapOriginX) / app.miniMapWorldScale;
                float worldClickY = (nouveauY - app.miniMapOriginY) / app.miniMapWorldScale;

                app.camera.CenterOn(worldClickX, worldClickY, 1920.f, 1080.f);
                return SDL_APP_CONTINUE;
            }

            float worldX = (nouveauX + app.camera.startX * app.camera.zoom) / app.camera.zoom;
            float worldY = (nouveauY + app.camera.startY * app.camera.zoom) / app.camera.zoom;
            int tileC = (int) (worldX / app.tileMap->tileSize);
            int tileR = (int) (worldY / app.tileMap->tileSize);
            SDL_Log("Tile: col=%d, row=%d", tileC, tileR);


            if (app.ClickInsideCircle(nouveauX, nouveauY, app.BoutonReturn)) {
                app.bHasClickedOnASettlement = false;
                app.bButtonUIBuildingIsPressed = true;
                app.selectedSettlementIndex = -1;
                app.hoveredSlotIndex = -1;
                return SDL_APP_CONTINUE;
            }

            if (app.bHasClickedOnASettlement) {
                SDL_FPoint pt = {nouveauX, nouveauY};
                if (SDL_PointInRectFloat(&pt, &app.provinceButtonUIBuilding)) {
                    app.bButtonUIBuildingIsPressed = true;
                    app.bButtonUIGarrisonIsPressed = false;
                    return SDL_APP_CONTINUE;
                }
                if (SDL_PointInRectFloat(&pt, &app.provinceButtonUIGarrison)) {
                    app.bButtonUIGarrisonIsPressed = true;
                    app.bButtonUIBuildingIsPressed = false;
                    return SDL_APP_CONTINUE;
                }
            }

            // Clic on a popup of the main menu
            if (app.bHasClickedOnASettlement &&
                app.hoveredSlotIndex == 0 &&
                app.hoveredCardIndex >= 0 &&
                !app.tierPopupRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int t = 1; t <= app.tierPopupMaxTier; t++) {
                    if (SDL_PointInRectFloat(&pt, &app.tierPopupRects[t - 1])) {
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;
                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID)
                                provS.push_back(&s);

                        if (app.hoveredCardIndex < (int)provS.size()) {
                            Settlement* sel = provS[app.hoveredCardIndex];
                            int gsi = (int)(sel - &app.settlements[0]);
                            if (app.IsBuildingSlotDamaged(gsi, 0)) {
                                SDL_Log("Cannot upgrade a damaged building - repair it first.");
                                return SDL_APP_CONTINUE;
                            }

                            // Only upgrade if next tier
                            if (t == sel->settlementData.settlementTier + 1 && t <= app.tierPopupMaxTier) {
                                //continue if not player Faction
                                int provID = clicked.settlementData.provinceID;
                                if (app.provinces[provID].owner != app.player.faction) {
                                    return SDL_APP_CONTINUE;
                                }

                                BuildingType mainBuilding = sel->settlementData.buildings[0];
                                //cost of each settlement + if money of player is higher than the price -> can purchase other it doesnt
                                int cost = app.player.GetUpgradeCost(sel->settlementData.settlementTier, mainBuilding);
                                if (sel->settlementData.bBuidingUnderConstruction) {
                                    SDL_Log("Already in construction (%d turn remaining)",sel->settlementData.constructionTime);
                                }
                                else if (app.player.SpendGold(cost)) {
                                    // read the database of building types
                                    BuildingType currentBuilding = sel->settlementData.buildings[0];
                                    const BuildingData* currentData = GetBuildingData(currentBuilding);
                                    const BuildingData* nextTierData = (currentData && currentData->upgradesTo != BuildingType::None)? GetBuildingData(currentData->upgradesTo): nullptr;
                                    int turns = nextTierData ? nextTierData->constructionTurns : 1;
                                    sel->settlementData.bBuidingUnderConstruction = true;
                                    sel->settlementData.pendingTier = t;
                                    sel->settlementData.constructionTime= turns;
                                    SDL_Log("Construction started : tier %d in %d turns, or remaining: %d",t, turns, app.player.currentGold);
                                } else {
                                    SDL_Log("not enough gold! Need: %d, get: %d", cost, app.player.currentGold);
                                }
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }

            // click on a pending building -> cancel and refund
            if (app.bHasClickedOnASettlement && app.bButtonUIBuildingIsPressed &&
                !app.pendingSlotRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int p = 0; p < (int)app.pendingSlotRects.size(); p++) {
                    if (SDL_PointInRectFloat(&pt, &app.pendingSlotRects[p])) {
                        auto [cardIdx, slotIdx] = app.pendingSlotInfo[p];
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;

                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID) provS.push_back(&s);

                        //to refound a pending building for the main settlement
                        if (cardIdx < (int)provS.size()) {
                            Settlement* sel = provS[cardIdx];
                            if (slotIdx == 0) {
                                if (sel->settlementData.bBuidingUnderConstruction) {
                                    BuildingType currentBuilding = sel->settlementData.buildings[0];
                                    const BuildingData* currentData = GetBuildingData(currentBuilding);
                                    if (currentData && currentData->upgradesTo != BuildingType::None) {
                                        const BuildingData* nextData = GetBuildingData(currentData->upgradesTo);
                                        if (nextData) app.player.AddGold(nextData->cost);
                                    }
                                    sel->settlementData.bBuidingUnderConstruction = false;
                                    sel->settlementData.pendingTier = 0;
                                    sel->settlementData.constructionTime = 0;
                                }
                            } else {
                                BuildingType pendingBt = sel->settlementData.pendingBuildings[slotIdx];
                                if (pendingBt != BuildingType::None) {
                                    const BuildingData* data = GetBuildingData(pendingBt);
                                    if (data) app.player.AddGold(data->cost);
                                    sel->settlementData.pendingBuildings[slotIdx] = BuildingType::None;
                                    sel->settlementData.slotConstructionTimes[slotIdx] = 0;
                                }
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }

            // click on a Destroy Building button -> mark the building for destruction (1 turn)
            if (app.bHasClickedOnASettlement && app.bButtonUIBuildingIsPressed &&
                !app.destroyButtonRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int d = 0; d < (int)app.destroyButtonRects.size(); d++) {
                    if (SDL_PointInRectFloat(&pt, &app.destroyButtonRects[d].first)) {
                        auto [cardIdx, slotIdx] = app.destroyButtonRects[d].second;
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;

                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID) provS.push_back(&s);

                        if (cardIdx < (int)provS.size()) {
                            Settlement* sel = provS[cardIdx];
                            if (app.provinces[provID].owner == app.player.faction) {
                                int globalSettlementIndex = (int)(sel - &app.settlements[0]);
                                // slotIdx is always > 0 here — the main building can no longer be destroyed
                                if (slotIdx > 0 && sel->settlementData.buildings[slotIdx] != BuildingType::None &&
                                    sel->settlementData.pendingBuildings[slotIdx] == BuildingType::None)
                                {
                                    app.buildingsMarkedDestroyed[globalSettlementIndex * 100 + slotIdx] = 1;
                                    SDL_Log("Marked building in slot %d of %s for destruction", slotIdx, sel->settlementData.cityName.c_str());
                                }
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }

            // click on a building marked for destruction -> cancel it
            if (app.bHasClickedOnASettlement && app.bButtonUIBuildingIsPressed &&
                !app.cancelDestroyButtonRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int d = 0; d < (int)app.cancelDestroyButtonRects.size(); d++) {
                    if (SDL_PointInRectFloat(&pt, &app.cancelDestroyButtonRects[d].first)) {
                        auto [cardIdx, slotIdx] = app.cancelDestroyButtonRects[d].second;
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;

                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID) provS.push_back(&s);

                        if (cardIdx < (int)provS.size()) {
                            Settlement* sel = provS[cardIdx];
                            if (app.provinces[provID].owner == app.player.faction) {
                                int globalSettlementIndex = (int)(sel - &app.settlements[0]);
                                int destroyKey = globalSettlementIndex * 100 + slotIdx;
                                if (app.buildingsMarkedDestroyed.count(destroyKey)) {
                                    app.buildingsMarkedDestroyed.erase(destroyKey);
                                    SDL_Log("Cancelled destruction of building in slot %d of %s", slotIdx, sel->settlementData.cityName.c_str());
                                }
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }

            // click on a Repair Building button -> pay 50% cost, repairs in 1 turn
            if (app.bHasClickedOnASettlement && app.bButtonUIBuildingIsPressed &&
                !app.repairButtonRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int r = 0; r < (int)app.repairButtonRects.size(); r++) {
                    if (SDL_PointInRectFloat(&pt, &app.repairButtonRects[r].first)) {
                        auto [cardIdx, slotIdx] = app.repairButtonRects[r].second;
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;

                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID) provS.push_back(&s);

                        if (cardIdx < (int)provS.size() && app.provinces[provID].owner == app.player.faction) {
                            Settlement* sel = provS[cardIdx];
                            int globalSettlementIndex = (int)(sel - &app.settlements[0]);
                            int damageKey = globalSettlementIndex * 100 + slotIdx;
                            if (app.buildingDamageRepairTimer.count(damageKey)) {
                                BuildingType bt = sel->settlementData.buildings[slotIdx];
                                int repairCost = app.GetRepairCost(bt);
                                if (app.player.SpendGold(repairCost)) {
                                    app.buildingsBeingRepairedOriginalTimer[damageKey] = app.buildingDamageRepairTimer[damageKey]; //for money refund if cancel repair
                                    app.buildingDamageRepairTimer.erase(damageKey);
                                    app.buildingsBeingRepaired[damageKey] = 1;
                                    SDL_Log("Paid %d gold to rush-repair slot %d of %s", repairCost, slotIdx, sel->settlementData.cityName.c_str());
                                } else {
                                    SDL_Log("Not enough gold to repair! Need: %d, have: %d", repairCost, app.player.currentGold);
                                }
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }

            // click on a building currently being repaired (paid) -> cancel it and refund 50%
            if (app.bHasClickedOnASettlement && app.bButtonUIBuildingIsPressed &&
                !app.beingRepairedSlotRects.empty())
            {
                SDL_FPoint pt = {nouveauX, nouveauY};
                for (int r = 0; r < (int)app.beingRepairedSlotRects.size(); r++) {
                    if (SDL_PointInRectFloat(&pt, &app.beingRepairedSlotRects[r].first)) {
                        auto [cardIdx, slotIdx] = app.beingRepairedSlotRects[r].second;
                        const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
                        int provID = clicked.settlementData.provinceID;

                        std::vector<Settlement*> provS;
                        for (auto& s : app.settlements)
                            if (s.settlementData.provinceID == provID) provS.push_back(&s);

                        if (cardIdx < (int)provS.size() && app.provinces[provID].owner == app.player.faction) {
                            Settlement* sel = provS[cardIdx];
                            int globalSettlementIndex = (int)(sel - &app.settlements[0]);
                            int repairKey = globalSettlementIndex * 100 + slotIdx;
                            if (app.buildingsBeingRepaired.count(repairKey)) {
                                BuildingType bt = sel->settlementData.buildings[slotIdx];
                                int refund = app.GetRepairCost(bt);
                                app.player.AddGold(refund);
                                app.buildingsBeingRepaired.erase(repairKey);
                                int restoredTimer = app.buildingsBeingRepairedOriginalTimer.count(repairKey)
                                    ? app.buildingsBeingRepairedOriginalTimer[repairKey] : 6;
                                app.buildingDamageRepairTimer[repairKey] = restoredTimer;
                                app.buildingsBeingRepairedOriginalTimer.erase(repairKey);
                                SDL_Log("Cancelled rush-repair of slot %d of %s, refunded %d gold", slotIdx, sel->settlementData.cityName.c_str(), refund);
                            }
                        }
                        return SDL_APP_CONTINUE;
                    }
                }
            }



            // clic on a popup building of category
            if (app.bHasClickedOnASettlement &&
    app.categoryEvolutionPopupRect.w > 0 &&
    !app.categoryEvolutionTileRects.empty())
{
    SDL_FPoint pt = {nouveauX, nouveauY};
    SDL_Log("Click Check: tiles=%d, popupW=%.1f",
        (int)app.categoryEvolutionTileRects.size(),
        app.categoryEvolutionPopupRect.w);

    for (auto& [rect, bt] : app.categoryEvolutionTileRects) {
        if (SDL_PointInRectFloat(&pt, &rect)) {
            SDL_Log("Tile hit! bt=%d", (int)bt);

            const BuildingData* data = GetBuildingData(bt);
            if (!data) { SDL_Log("EXIT: no data"); return SDL_APP_CONTINUE; }

            const Settlement& clicked = app.settlements[app.selectedSettlementIndex];
            int provID = clicked.settlementData.provinceID;
            if (app.provinces[provID].owner != app.player.faction) { SDL_Log("EXIT: wrong faction"); return SDL_APP_CONTINUE; }

            std::vector<Settlement*> provS;
            for (auto& s : app.settlements)
                if (s.settlementData.provinceID == provID) provS.push_back(&s);

            if (app.categoryPopupCardIndex >= (int)provS.size()) { SDL_Log("EXIT: cardIndex %d >= %d", app.categoryPopupCardIndex, (int)provS.size()); return SDL_APP_CONTINUE; }
            Settlement* sel = provS[app.categoryPopupCardIndex];
            int gsiForUpgrade = (int)(sel - &app.settlements[0]);
            if (app.IsBuildingSlotDamaged(gsiForUpgrade, app.buildMenuSlotIndex)) {
                SDL_Log("EXIT: slot is damaged, repair it before upgrading");
                return SDL_APP_CONTINUE;
            }


            int slotB = app.buildMenuSlotIndex;
            SDL_Log("slotB=%d, buildings.size=%d", slotB, (int)sel->settlementData.buildings.size());
            if (slotB <= 0 || slotB >= (int)sel->settlementData.buildings.size()) { SDL_Log("EXIT: slotB invalid"); return SDL_APP_CONTINUE; }

            if (data->Tier > sel->settlementData.settlementTier) { SDL_Log("EXIT: tier %d > settlementTier %d", data->Tier, sel->settlementData.settlementTier); return SDL_APP_CONTINUE; }

            BuildingType currentInSlot = sel->settlementData.buildings[slotB];
            SDL_Log("currentInSlot=%d, bt=%d", (int)currentInSlot, (int)bt);

            if (currentInSlot == BuildingType::None) {
                bool hasPrerequisite = false;
                const auto& db = GetBuildingDatabase();
                for (const auto& [key, val] : db) {
                    if (val.upgradesTo == bt) { hasPrerequisite = true; break; }
                }
                if (hasPrerequisite) { SDL_Log("EXIT: must build base tier first"); return SDL_APP_CONTINUE; }
            } else {
                const BuildingData* currentBd = GetBuildingData(currentInSlot);
                if (!currentBd || currentBd->upgradesTo != bt) { SDL_Log("EXIT: invalid upgrade path, upgradesTo=%d, bt=%d", currentBd ? (int)currentBd->upgradesTo : -1, (int)bt); return SDL_APP_CONTINUE; }
            }

            // Walk backwards to find the root of bt's upgrade chain
            bool alreadyBuilt = false;
            {
                const auto& buildDb = GetBuildingDatabase();

                BuildingType chainRoot = bt;
                for (bool changed = true; changed; ) {
                    changed = false;
                    for (const auto& [k, v] : buildDb) {
                        if (v.upgradesTo == chainRoot) { chainRoot = k; changed = true; break; }
                    }
                }

                // Walk the full chain forward and check every slot (except the target slot)
                for (BuildingType c = chainRoot; c != BuildingType::None && !alreadyBuilt; ) {
                    for (int cs = 1; cs < (int)sel->settlementData.buildings.size() && !alreadyBuilt; cs++) {
                        if (cs == slotB) continue; // skip target slot
                        if (sel->settlementData.buildings[cs] == c ||
                            sel->settlementData.pendingBuildings[cs] == c)
                            alreadyBuilt = true;
                    }
                    const BuildingData* d = GetBuildingData(c);
                    c = (d && d->upgradesTo != BuildingType::None) ? d->upgradesTo : BuildingType::None;
                }
            }
            if (alreadyBuilt) { SDL_Log("Building chain already exists in another slot"); return SDL_APP_CONTINUE; }

            // Keep the block if exact type is already pending anywhere
            for (const auto& pb : sel->settlementData.pendingBuildings) {
                if (pb == bt) { SDL_Log("Already being built"); return SDL_APP_CONTINUE; }
            }
            if (sel->settlementData.pendingBuildings[slotB] != BuildingType::None) {
                SDL_Log("Slot already has a pending building");
                return SDL_APP_CONTINUE;
            }

            ResourceType requiredRawResourceForBuild;
            if (app.GetIndustryBuildingRawResource(bt, requiredRawResourceForBuild)) {
                int haveInProvinceForBuild = 0;
                if (app.goodsStoredByProvinceAndType.count(provID) &&
                    app.goodsStoredByProvinceAndType[provID].count(requiredRawResourceForBuild)) {
                    haveInProvinceForBuild = app.goodsStoredByProvinceAndType[provID][requiredRawResourceForBuild];
                    }
                if (haveInProvinceForBuild <= 0) {
                    SDL_Log("Missing raw resource %d", (int)requiredRawResourceForBuild);
                    return SDL_APP_CONTINUE;
                }
            }

            if (app.player.SpendGold(data->cost)) {
                sel->settlementData.pendingBuildings[slotB] = bt;
                sel->settlementData.slotConstructionTimes[slotB] = data->constructionTurns;
                SDL_Log("Construction started %d in %d turns", (int)bt, data->constructionTurns);
            } else {
                SDL_Log("Not enough gold, need=%d have=%d", data->cost, app.player.currentGold);
            }
            return SDL_APP_CONTINUE;
        }
    }
                SDL_Log("No tile hit at (%.1f, %.1f)", nouveauX, nouveauY);
}

    // detection if clicked a settlement
    bool bClickedOutsideOfUI = false;
    for (int i = 0; i < (int)app.settlements.size(); i++) {
        const auto &s = app.settlements[i];
        int settlementSize = 2;
        if (s.settlementData.type == SettlementType::Capital) settlementSize = 4;
        else if (s.settlementData.type == SettlementType::Castle) settlementSize = 3;

        if (tileC >= s.tileCol && tileC < s.tileCol + settlementSize &&
            tileR >= s.tileRow && tileR < s.tileRow + settlementSize) {
            app.bHasClickedOnASettlement = true;
            app.selectedSettlementIndex = i;
            bClickedOutsideOfUI = true;
            break;
        }
    }
            if (!bClickedOutsideOfUI) {

    // Otherwise, check if the click landed inside any UI panel
    bool bInsideUI = false;

    if (app.bHasClickedOnASettlement) {
        SDL_FPoint pt = {nouveauX, nouveauY};

        // Left panel (province stats)
        SDL_FRect leftPanel = {0.f, 700.f, 250.f, 380.f};
        // Bottom panel (settlement cards)
        SDL_FRect bottomPanel = {0.f, 815.f, 1600.f, 265.f};
        // Tab buttons (buildings / garrison)
        SDL_FRect buttonsArea = {app.firstButton - 10.f, 1025.f, 100.f, 55.f};
        // Top bar UI (gold / turns)
        SDL_FRect topBar = {600.f, 0.f, 800.f, 45.f};

        if (SDL_PointInRectFloat(&pt, &leftPanel)   ||
            SDL_PointInRectFloat(&pt, &bottomPanel) ||
            SDL_PointInRectFloat(&pt, &buttonsArea) ||
            SDL_PointInRectFloat(&pt, &topBar))
        {
            bInsideUI = true;
        }
        // Tier popup
        if (!bInsideUI && app.mainBuildingPopupRect.w > 0) {
            SDL_FRect popupExpanded = app.mainBuildingPopupRect;
            popupExpanded.h += 20.f;
            if (SDL_PointInRectFloat(&pt, &popupExpanded)) bInsideUI = true;
        }
        // Category buttons popup
        if (!bInsideUI && app.categoryButtonsPopupRect.w > 0) {
            if (SDL_PointInRectFloat(&pt, &app.categoryButtonsPopupRect)) bInsideUI = true;
        }
        // Evolution popup
        if (!bInsideUI && app.categoryEvolutionPopupRect.w > 0) {
            SDL_FRect evolExpanded = app.categoryEvolutionPopupRect;
            evolExpanded.h += 20.f;
            if (SDL_PointInRectFloat(&pt, &evolExpanded)) bInsideUI = true;
        }
    }

    if (!bInsideUI) {
        app.bHasClickedOnASettlement = false;
        app.bButtonUIBuildingIsPressed = true;
        app.selectedSettlementIndex = -1;
        app.hoveredSlotIndex = -1;
    }

    //toggle the tax Collect region
    if (SDL_PointInRectFloat(&MousePT, &app.toggleTaxIncomeCollect)) {
        int provID = app.settlements[app.selectedSettlementIndex].settlementData.provinceID;
        if (app.provinces[provID].owner == app.player.faction) { // if its our faction
            app.provinces[provID].bToggleCollectIncome = !app.provinces[provID].bToggleCollectIncome;//true and false can change between eachother
        }
        return SDL_APP_CONTINUE;
    }



}

//When End turn button is pressed it call the EnTurn fonction
    if (app.ClickInsideCircle(nouveauX,nouveauY, app.NextTurnButton)) {
        app.EndTurn();
        return SDL_APP_CONTINUE;
    }

     //Goods Button Manager pressed
     if (app.ClickInsideCircle(nouveauX, nouveauY, app.GoodsProductionMaganerButton)) {
         app.bGoodsProductionManagerPopup = true;
     }



    //Decree Ui button pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.DecreesPannel)) {
        //log message for now -> ui poping on later
        SDL_LogWarn(0, "Clicked DecreesPannel");
        app.bDecreesInfoPopup = true;
        app.bWinConditionsInfoPopup = false;
        app.bTreasuryInfoPopup = false;
        app.bDiplomacyInfoPopup = false;
        app.bFamilyHierarchyInfoPopup = false;
    }
    //WinAchivements Ui Button pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.WinConditionPannel)) {
         //log message for now -> ui poping on later
         SDL_LogWarn(0, "Clicked WinConditionPannel");
        app.bWinConditionsInfoPopup = true;
        app.bDecreesInfoPopup = false;
        app.bTreasuryInfoPopup = false;
        app.bDiplomacyInfoPopup = false;
        app.bFamilyHierarchyInfoPopup = false;

    }
    //Treasury Ui button pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.TreasuryPannel)) {
        //log message for now -> ui poping on later
        SDL_LogWarn(0, "Clicked TreasuryPannel");
        app.bTreasuryInfoPopup = true;
        app.bDecreesInfoPopup = false;
        app.bWinConditionsInfoPopup = false;
        app.bFamilyHierarchyInfoPopup = false;
    }
    //Diplomacy UiButton pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.DiplomacyPannel)) {
        SDL_LogWarn(0, "Clicked Diplomacy");
        app.bDiplomacyInfoPopup = true;
        app.bDecreesInfoPopup = false;
        app.bTreasuryInfoPopup = false;
        app.bWinConditionsInfoPopup = false;
        app.bFamilyHierarchyInfoPopup = false;
    }
    //When button Technology is pressed it goes to the Technology State
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.TechnologyPannel)) {
        app.StateActuel = State::Technology;
        return SDL_APP_CONTINUE;
    }
    //Hierarchy Family Ui Button pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.FamilyHierarchyPannel)) {
        //log message for now -> ui poping on later
        SDL_LogWarn(0, "Clicked FamilyHierarchy");
        app.bFamilyHierarchyInfoPopup = true;
        app.ResetFamilyTreeView();
        app.bDecreesInfoPopup = false;
        app.bTreasuryInfoPopup = false;
        app.bWinConditionsInfoPopup = false;
        app.bDiplomacyInfoPopup = false;
        //reset the selected character after escaping the tab
        app.selectedFamilyCharacter = GameApp::FamilyHierarchyUIType::Leader;//defualt
    }
    //Camera Zoom reset Ui Button Pressed
    if (app.ClickInsideCircle(nouveauX, nouveauY, app.CameraResetPannel)) {
        //log message for now -> ui poping on later
        SDL_LogWarn(0, "Clicked CameraResetPannel");
        //Reset camera
        app.camera.targetZoom = 0.8f;
    }

}

        //Button WorldEvent To remove Ui
        if (app.ClickInsideCircle(nouveauX, nouveauY, app.WorldEventsButtonReturnGame)) {
            app.bWorldEventInfoPopup = false;
            return SDL_APP_CONTINUE;
        }
        //Justice choice buttons
        if (app.currentWorldsEvent == WorldEventsType::Justice && app.bWorldEventInfoPopup && !app.bJusticeChoiceResolved) {
            if (SDL_PointInRectFloat(&MousePT, &app.JusticeProtectButton)) {
                app.ResolveJusticeChoice(true);
                return SDL_APP_CONTINUE;
            }
            if (SDL_PointInRectFloat(&MousePT, &app.JusticeDeliverButton)) {
                app.ResolveJusticeChoice(false);
                return SDL_APP_CONTINUE;
            }
        }
        //Goods Manager: Minus / Over / toggle buttons
        if (app.bGoodsProductionManagerPopup) {
            for (auto& [rect, type] : app.goodsManagerMinusRects) {
                if (SDL_PointInRectFloat(&MousePT, &rect)) {
                    int current = app.goodsMaxProductionByType.count(type) ? app.goodsMaxProductionByType[type] : -1;
                    current -= 5;
                    if (current < 0) current = -1; // clamp down to no Limit
                    app.goodsMaxProductionByType[type] = current;
                    return SDL_APP_CONTINUE;
                }
            }
            for (auto& [rect, type] : app.goodsManagerPlusRects) {
                if (SDL_PointInRectFloat(&MousePT, &rect)) {
                    int current = app.goodsMaxProductionByType.count(type) ? app.goodsMaxProductionByType[type] : -1;
                    if (current < 0) current = 0; // leaving no Limit
                    current += 5;
                    app.goodsMaxProductionByType[type] = current;
                    return SDL_APP_CONTINUE;
                }
            }
            for (auto& [rect, type] : app.goodsManagerToggleRects) {
                if (SDL_PointInRectFloat(&MousePT, &rect)) {
                    bool current = app.goodsProductionEnabledByType.count(type) ? app.goodsProductionEnabledByType[type] : true;
                    app.goodsProductionEnabledByType[type] = !current;
                    return SDL_APP_CONTINUE;
                }
            }
            //Start drag only when clicking the scrollbar track itself
            SDL_FRect expandedRawTrack = app.goodsManagerRawScrollbarTrackRect;
            if (expandedRawTrack.w > 0.f) {
                expandedRawTrack.x -= 6.f;
                expandedRawTrack.w += 12.f;
                if (SDL_PointInRectFloat(&MousePT, &expandedRawTrack)) {
                    app.bIsDraggingGoodsManagerScroll = true;
                    app.draggingGoodsManagerViewport = 0;
                    app.lastGoodsManagerDragY = nouveauY;
                    return SDL_APP_CONTINUE;
                }
            }
            SDL_FRect expandedModTrack = app.goodsManagerModifiedScrollbarTrackRect;
            if (expandedModTrack.w > 0.f) {
                expandedModTrack.x -= 6.f;
                expandedModTrack.w += 12.f;
                if (SDL_PointInRectFloat(&MousePT, &expandedModTrack)) {
                    app.bIsDraggingGoodsManagerScroll = true;
                    app.draggingGoodsManagerViewport = 1;
                    app.lastGoodsManagerDragY = nouveauY;
                    return SDL_APP_CONTINUE;
                }
            }

        }

        //Goods Manager Return Button
        if (app.ClickInsideCircle(nouveauX,nouveauY, app.GoodsProductionManagerReturnGame)) {
            app.bGoodsProductionManagerPopup = false;
            app.bIsDraggingGoodsManagerScroll = false;
        }

        //Decree Enact button clicks
        if (app.bDecreesInfoPopup) {
            for (auto& [rect, slot] : app.decreeEnactButtonRects) {
                if (SDL_PointInRectFloat(&MousePT, &rect)) {
                    const DecreeData* decreeData = GetDecreeData(app.player.faction, slot);
                    if (decreeData) {
                        if (app.player.currentGold >= decreeData->decreeCost &&
                            app.SpendResourceGlobal(decreeData->costResourceType, decreeData->costResourceAmount)) {
                            app.player.SpendGold(decreeData->decreeCost);
                            app.decreeDurationRemaining[slot] = decreeData->decreeDuration;
                            SDL_Log("Decree enacted in slot %d for %d turns", slot, decreeData->decreeDuration);
                            } else {
                                SDL_Log("Failed to enact decree in slot %d, insufficient funds/resources", slot);
                            }
                    }
                    return SDL_APP_CONTINUE;
                }
            }
        }
        //CheckButtonReturn
        if (app.ClickInsideCircle(nouveauX,nouveauY, app.DecreesButtonReturnGame)) {
            app.bDecreesInfoPopup = false;
        }
        if (app.ClickInsideCircle(nouveauX, nouveauY, app.WinConditionButtonReturnGame)) {
            app.bWinConditionsInfoPopup = false;
        }
        if (app.ClickInsideCircle(nouveauX, nouveauY, app.TreasuryButtonReturnGame)) {
            app.bTreasuryInfoPopup = false;
        }
        //rect clickable treasury
        if (app.bTreasuryInfoPopup) {
            for (int i = 0; i < (int)app.treasuryTaxRateRects.size(); i++) {
                if (SDL_PointInRectFloat(&MousePT, &app.treasuryTaxRateRects[i])) {
                    app.treasuryTaxRateIndex = i;
                    SDL_Log("Treasury taxe rate button set to %d", i);
                    return SDL_APP_CONTINUE;
                }
            }
        }
        //if (app.ClickInsideCircle(nouveauX, nouveauY, app.DiplomacyButtonReturnGame)) {
        //    app.bDiplomacyInfoPopup = false;
        //}
        if (app.ClickInsideCircle(nouveauX, nouveauY, app.FamilyHierarchyButtonReturnGame)) {
            app.bFamilyHierarchyInfoPopup = false;
        }
        //TECHNOLOGYTREE SECTION
        if (app.StateActuel == State::Technology) {
            if (app.ClickInsideCircle(nouveauX, nouveauY, app.TechnologyButtonReturnGame)) {
                app.StateActuel = State::Game;
                return SDL_APP_CONTINUE;
            }
        }

        //Win Conditions / Missions tab toggle
        if (app.bWinConditionsInfoPopup) {
            if (SDL_PointInRectFloat(&MousePT, &app.WinConditionsButton)) {
                app.bIsWinConditionsButton = true;
                app.bIsWinMissonsButton = false;
            }
            else if (SDL_PointInRectFloat(&MousePT, &app.WinMissionsButton)) {
                app.bIsWinConditionsButton = false;
                app.bIsWinMissonsButton = true;
            }
        }



        //TUTORIAL
        if (app.StateActuel == State::Tutorial) {
            if (app.ClickInsideCircle(nouveauX, nouveauY, app.BoutonReturn)) {
                app.StateActuel = State::Menu;
            }
        }

        //IF IN OPTIONS
        if (app.StateActuel == State::Options) {
            if (app.ClickInsideCircle(nouveauX, nouveauY, app.BoutonReturn)) {
                app.StateActuel = State::Menu;
            }
            GameApp::VolumeSlider &s = app.volumeMusicSlider;
            SDL_FRect sliderRect = {s.x, s.y - 10, s.width, s.height + 20};
            SDL_FPoint pt = {nouveauX, nouveauY};
            if (SDL_PointInRectFloat(&pt, &sliderRect)) {
                s.bCursorIsSliding = true;
                s.value = std::clamp((nouveauX - s.x) / s.width, 0.0f, 1.0f);
                MIX_SetTrackGain(app.trackMusique, s.value);//the value of the gain of the music is changing based of the slider
            }
        }
        //IF IN CREDITS
        if (app.StateActuel == State::Credits) {
            if (app.ClickInsideCircle(nouveauX, nouveauY, app.BoutonReturn)) {
                app.StateActuel = State::Menu;
            }
        }
    }

    if (event->type == SDL_EVENT_MOUSE_BUTTON_UP) {//to stop the drag
        app.volumeMusicSlider.bCursorIsSliding = false;
        app.bIsDraggingGoodsManagerScroll = false;
        app.draggingGoodsManagerViewport = -1;
        app.bIsDraggingTradeSlider = false;
        app.bIsDraggingFamilyTree = false;
    }
    //for the slider
    if (event->type == SDL_EVENT_MOUSE_MOTION && app.volumeMusicSlider.bCursorIsSliding) {
        float mouseX, mouseY;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mouseX, &mouseY);
        app.volumeMusicSlider.value = std::clamp((mouseX - app.volumeMusicSlider.x) / app.volumeMusicSlider.width, 0.0f, 1.0f);
        MIX_SetTrackGain(app.trackMusique, app.volumeMusicSlider.value);
    }
    //Trade slider
    if (event->type == SDL_EVENT_MOUSE_MOTION && app.bIsDraggingTradeSlider) {
        float mx, my;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mx, &my);
        float t = std::clamp((mx - app.tradeSliderRect.x) / app.tradeSliderRect.w, 0.f, 1.f);
        app.sliderAmount = 1 + (int)std::round(t * 9.f);
    }
    //Goods Manager scrollbar drag-scroll
    if (event->type == SDL_EVENT_MOUSE_MOTION && app.bIsDraggingGoodsManagerScroll) {
        float mx, my;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mx, &my);
        float deltaY = my - app.lastGoodsManagerDragY;

        if (app.draggingGoodsManagerViewport == 0) {
            float travel = app.goodsManagerRawScrollbarTrackRect.h - app.goodsManagerRawThumbHeight;
            if (travel > 0.f) {
                float ratio = app.goodsManagerRawMaxScroll / travel;
                app.goodsManagerRawScrollOffset += deltaY * ratio;
            }
        }
        else if (app.draggingGoodsManagerViewport == 1) {
            float travel = app.goodsManagerModifiedScrollbarTrackRect.h - app.goodsManagerModifiedThumbHeight;
            if (travel > 0.f) {
                float ratio = app.goodsManagerModifiedMaxScroll / travel;
                app.goodsManagerModifiedScrollOffset += deltaY * ratio;
            }
        }
        app.lastGoodsManagerDragY = my;
    }
    //Family tree drag-pan
    if (event->type == SDL_EVENT_MOUSE_MOTION && app.bIsDraggingFamilyTree) {
        float mouseX, mouseY;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mouseX, &mouseY);
        app.familyTreePanX += mouseX - app.lastFamilyTreeDragX;
        app.familyTreePanY += mouseY - app.lastFamilyTreeDragY;
        app.lastFamilyTreeDragX = mouseX;
        app.lastFamilyTreeDragY = mouseY;
        app.ClampFamilyTreePan();
    }

    //holding mouse wheel to move the camera
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&event->button.button == SDL_BUTTON_MIDDLE &&app.StateActuel == State::Game) {
        app.bIsMovingCamera = true;
        SDL_RenderCoordinatesFromWindow(app.renderer,event->button.x, event->button.y,&app.lastMouseX, &app.lastMouseY);
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_UP &&event->button.button == SDL_BUTTON_MIDDLE) {
        app.bIsMovingCamera= false;
        }
    if (event->type == SDL_EVENT_MOUSE_MOTION &&app.bIsMovingCamera &&app.StateActuel == State::Game) {
        float mx, my;
        SDL_RenderCoordinatesFromWindow(app.renderer,event->motion.x, event->motion.y, &mx, &my);
        app.camera.Movement(-(mx - app.lastMouseX), -(my - app.lastMouseY));
        app.lastMouseX = mx;
        app.lastMouseY = my;
    }// Hover slot of the principal building
    if (event->type == SDL_EVENT_MOUSE_MOTION &&app.StateActuel == State::Game &&app.bHasClickedOnASettlement &&app.bButtonUIBuildingIsPressed)
    {
        float mx, my;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mx, &my);
        SDL_FPoint pt = {mx, my};

        bool onAnySlot = false;
        for (int i = 0; i < (int)app.mainBuildingSlotRects.size(); i++) {
            if (SDL_PointInRectFloat(&pt, &app.mainBuildingSlotRects[i])) {
                app.hoveredSlotIndex = 0;
                app.hoveredCardIndex = i;
                onAnySlot = true;
                break;
            }
        }
        //little gap for the popup
        SDL_FRect popupWithGap = app.mainBuildingPopupRect;
        popupWithGap.h += 20.f; // couvre le gap de 15px + marge
        bool onPopup = SDL_PointInRectFloat(&pt, &popupWithGap);
        bool onCategoryPopup = app.categoryButtonsPopupRect.w > 0 && SDL_PointInRectFloat(&pt, &app.categoryButtonsPopupRect);
        SDL_FRect expandedEvol = app.categoryEvolutionPopupRect;
        expandedEvol.h += 20.f;
        bool onEvolutionPopup = app.categoryEvolutionPopupRect.w > 0 && SDL_PointInRectFloat(&pt, &expandedEvol);

        if (!onAnySlot && !onPopup && !onCategoryPopup && !onEvolutionPopup) {
            app.hoveredSlotIndex = -1;
            app.hoveredCardIndex = -1;
            app.hoveredCategoryBuildingType = BuildingType::None;
            app.categoryEvolutionPopupRect = {0,0,0,0};//reset the rect
        }
        //suppress tier popup when category popups are active
        if (onCategoryPopup || onEvolutionPopup) {
            app.hoveredSlotIndex = -1;
        }
        // Hover of the buttons categories ui
        if (!onEvolutionPopup) {
            app.hoveredBuildingCategoryIndex = -1;
            for (int k = 0; k < (int)app.categoryButtonsRects.size(); k++) {
                if (SDL_PointInRectFloat(&pt, &app.categoryButtonsRects[k])) {
                    app.hoveredBuildingCategoryIndex = k;
                    break;
                }
            }
        }
        //when mouse on top of the buiding
        app.hoveredTierPopupIndex = -1;
        if (app.hoveredSlotIndex == 0 && !app.tierPopupRects.empty()) {
            for (int t = 1; t <= app.tierPopupMaxTier; t++) {
                if (SDL_PointInRectFloat(&pt, &app.tierPopupRects[t - 1])) {
                    app.hoveredTierPopupIndex = t;
                    break;
                }
            }
        }


        // Hover on the tiles of the popup of the categories
        app.hoveredCategoryBuildingType = BuildingType::None;
        for (auto& [rect, bt] : app.categoryEvolutionTileRects) {
            if (SDL_PointInRectFloat(&pt, &rect)) {
                app.hoveredCategoryBuildingType = bt;
                break;
            }
        }
    }
    //if mouse on the rect of the public order of the settlement it shows the positive and negative public order buff and debuff
    if (event->type == SDL_EVENT_MOUSE_MOTION &&app.StateActuel == State::Game) {
        float nouveauX, nouveauY;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &nouveauX, &nouveauY);
        app.publicOrderTooltipX = nouveauX;
        app.publicOrderTooltipY = nouveauY;
    }
    if (event->type == SDL_EVENT_MOUSE_MOTION && app.StateActuel == State::Game && app.bTreasuryInfoPopup) {
        float mx, my;
        SDL_RenderCoordinatesFromWindow(app.renderer, event->motion.x, event->motion.y, &mx, &my);
        SDL_FPoint taxPt = {mx, my};

        app.hoveredTaxRateIndex = -1;
        for (int i = 0; i < (int)app.treasuryTaxRateRects.size(); i++) {
            if (SDL_PointInRectFloat(&taxPt, &app.treasuryTaxRateRects[i])) {
                app.hoveredTaxRateIndex = i;
                break;
            }
        }
    }

    // Zoom
    if (event->type == SDL_EVENT_MOUSE_WHEEL && app.StateActuel == State::Game) {
        float wheelMouseX, wheelMouseY;
        SDL_GetMouseState(&wheelMouseX, &wheelMouseY);
        float wheelLogicX, wheelLogicY;
        SDL_RenderCoordinatesFromWindow(app.renderer, wheelMouseX, wheelMouseY, &wheelLogicX, &wheelLogicY);
        SDL_FPoint wheelPt = {wheelLogicX, wheelLogicY};
        // Diplomacy open scroll the demands list, never zoom the map behind it
        //failyHierarchy now block the zoom has well
        if (app.bDiplomacyInfoPopup || app.bFamilyHierarchyInfoPopup) {
            if (app.bIsTradingWithSpecificFaction && SDL_PointInRectFloat(&wheelPt, &app.dealDemandsViewportRect)) {
                app.dealDemandsScrollOffset = std::clamp(app.dealDemandsScrollOffset - event->wheel.y * 30.f, 0.f, app.dealDemandsMaxScroll);
            }
            if (app.bIsTradingWithSpecificFaction && SDL_PointInRectFloat(&wheelPt, &app.dealOffersViewportRect)) {
                app.dealOffersScrollOffset = std::clamp(app.dealOffersScrollOffset - event->wheel.y * 30.f, 0.f, app.dealOffersMaxScroll);
            }
            if (app.bFamilyHierarchyInfoPopup && !app.bShowCharacterDetails
                && app.heirConfirmIndex < 0 && app.officeConfirmOffice < 0
                && SDL_PointInRectFloat(&wheelPt, &app.familyTreeViewportRect)) {
                app.ZoomFamilyTree(event->wheel.y > 0 ? 1.1f : 0.9f, wheelLogicX, wheelLogicY);
            }
            return SDL_APP_CONTINUE;
        }
        // Goods Production Manager: scroll Raw Goods / Modified Goods independently
        if (app.bGoodsProductionManagerPopup) {
            const float scrollStep = 40.f;
            if (SDL_PointInRectFloat(&wheelPt, &app.goodsManagerRawViewportRect)) {
                app.goodsManagerRawScrollOffset -= event->wheel.y * scrollStep;
                return SDL_APP_CONTINUE;
            }
            if (SDL_PointInRectFloat(&wheelPt, &app.goodsManagerModifiedViewportRect)) {
                app.goodsManagerModifiedScrollOffset -= event->wheel.y * scrollStep;
                return SDL_APP_CONTINUE;
            }
            return SDL_APP_CONTINUE; // don't let wheel zoom the map behind the popup
        }

        if (SDL_PointInRectFloat(&wheelPt, &app.miniMapBoxRect)) {
            float miniZoomFactor = (event->wheel.y > 0) ? 1.25f : 0.8f;
            app.miniMapZoom = std::clamp(app.miniMapZoom * miniZoomFactor, app.miniMapMinZoom, app.miniMapMaxZoom);
        } else {
            float factor = (event->wheel.y > 0) ? 1.1f : 0.9f;
            app.camera.Zoom(factor, 1920.f, 1080.f);
        }
    }


    if (event->type == SDL_EVENT_KEY_DOWN) {
        //To put game in fullscreen
        if (event->key.scancode == SDL_SCANCODE_F) {
            //flag
            Uint32 FullScreenflag = SDL_GetWindowFlags(app.window);

            //si on est en plein ecran alors on retourne en fenetrer
            if (FullScreenflag & SDL_WINDOW_FULLSCREEN) {
                SDL_SetWindowFullscreen(app.window, 0); //0 -> fenetrer
            }
            //Sinon on va en fullscreen
            else {
                SDL_SetWindowFullscreen(app.window, SDL_WINDOW_FULLSCREEN);
            }
        }

        //to make the game on pause P

        //To escape
        if (event->key.scancode == SDL_SCANCODE_ESCAPE) {
            app.StateActuel = State::Quit;
        }
    }

    //If pressed on windowX -> Exit
    if (event->type == SDL_EVENT_QUIT) {
        app.StateActuel = State::Quit;
        return SDL_APP_CONTINUE;
    }

    return SDL_APP_CONTINUE;
}
SDL_AppResult
SDL_AppIterate(void *appstate) {
    return GameApp::GetInstance().RunCallBacks();
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {

}