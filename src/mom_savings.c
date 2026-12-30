#include "global.h"
#include "mom_savings.h"
#include "main.h"
#include "item.h"
#include "random.h"
#include "constants/items.h"
#include "constants/decorations.h"
#include "constants/vars.h"
#include "constants/flags.h"
#include "event_data.h"
#include "string_util.h"
#include "strings.h"
#include "script.h"
#include "menu_helpers.h"
#include "money.h"
#include "menu.h"
#include "task.h"
#include "sound.h"
#include "constants/songs.h"
#include "constants/region_map_sections.h"
#include "text_window.h"
#include "palette.h"
#include "window.h"
#include "bg.h"
#include "fieldmap.h"
#include "constants/map_types.h"
#include "decoration_inventory.h"
#include "decoration.h"
#include "randomizer.h"

extern const u8 EventScript_MomGiftCall_Item[];
extern const u8 EventScript_MomGiftCall_Berry[];
extern const u8 EventScript_MomGiftCall_Decoration[];
extern const u8 PartnerSolo_EventScript_GiftStones1[];
extern const u8 PartnerSolo_EventScript_GiftStones2[];
extern const u8 PartnerSolo_EventScript_GiftCandy[];
extern const u8 PartnerSolo_EventScript_GiftCapsule[];

#define MAX_PLAYER_MONEY 9999999
#define MOM_GIFT_STARTER_DOLL 0xFFFF


static const struct MomGiftSequential sMomGifts_Sequential[] = {
    {ITEM_SUPER_POTION,      900,    600,   FALSE},
    {ITEM_REPEL,             4000,   270,   FALSE},
    {ITEM_SILK_SCARF,        7000,   600,   FALSE},
    {MOM_GIFT_STARTER_DOLL,  10000,  1000,   TRUE},
    {ITEM_MOON_STONE,        15000,  2100,  FALSE},
    {ITEM_HYPER_POTION,      19000,  1200,  FALSE},
    {ITEM_LEFTOVERS,         30000,  1500,  FALSE},
    {ITEM_CHOICE_BAND,       40000,  100,   FALSE},
    {DECOR_SWABLU_DOLL,      50000,  22800, TRUE},
    {ITEM_MASTER_BALL,       100000, 50000, FALSE},
};

#define MOM_ITEMS_SEQUENTIAL_COUNT ARRAY_COUNT(sMomGifts_Sequential)

// Decoration ids share the table's id field with item ids; make sure they never collide.
STATIC_ASSERT(DECOR_SWABLU_DOLL != ITEM_SUPER_POTION && DECOR_SWABLU_DOLL != ITEM_REPEL && DECOR_SWABLU_DOLL != ITEM_SILK_SCARF
           && DECOR_SWABLU_DOLL != ITEM_MOON_STONE && DECOR_SWABLU_DOLL != ITEM_HYPER_POTION && DECOR_SWABLU_DOLL != ITEM_LEFTOVERS
           && DECOR_SWABLU_DOLL != ITEM_CHOICE_BAND && DECOR_SWABLU_DOLL != ITEM_MASTER_BALL, mom_gift_id_clash);

static const u16 sMomGifts_Berries[] = {
    ITEM_PECHA_BERRY,
    ITEM_RAWST_BERRY,
    ITEM_CHERI_BERRY,
    ITEM_ORAN_BERRY,
    ITEM_CHESTO_BERRY,
    ITEM_ASPEAR_BERRY,
    ITEM_PERSIM_BERRY,
};

#define MOM_BERRIES_COUNT ARRAY_COUNT(sMomGifts_Berries)

static bool8 Mom_CheckSequentialGifts(u32 balance, u16 *purchasedItem);
static bool8 Mom_CheckRandomBerries(u32 newBalance, u32 oldBalance, u16 *purchasedItem);
static void Mom_AddItemToPC(u16 itemId, u16 quantity, bool8 isDecoration);

void InitMomSavings(void)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    mom->momsMoney = 0;
    mom->normalGiftFlags = 0;
    mom->isSavingMoney = FALSE;
    mom->isInitialized = TRUE;
}

void Mom_EnsureInitialized(void)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    if (mom->isInitialized == TRUE)
        return;

    mom->momsMoney = 0;
    mom->normalGiftFlags = 0;
    mom->isSavingMoney = FALSE;
    mom->isInitialized = TRUE;
}

void Mom_EnableSaving(bool8 enable)
{
    gSaveBlock1Ptr->momSavings.isSavingMoney = enable;
}

bool8 Mom_IsSavingEnabled(void)
{
    return gSaveBlock1Ptr->momSavings.isSavingMoney;
}

u32 Mom_GetBalance(void)
{
    return gSaveBlock1Ptr->momSavings.momsMoney;
}

bool8 Mom_TryDepositMoney(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    u32 oldBalance = mom->momsMoney;

    mom->momsMoney += amount;
    if (mom->momsMoney > MOM_MAX_MONEY)
        mom->momsMoney = MOM_MAX_MONEY;

    Mom_CheckForGiftPurchase(mom->momsMoney, oldBalance, FALSE);
    return TRUE;
}

bool8 Mom_AutoDepositFromBattle(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;
    u32 oldBalance = mom->momsMoney;

    mom->momsMoney += amount;
    if (mom->momsMoney > MOM_MAX_MONEY)
        mom->momsMoney = MOM_MAX_MONEY;

    Mom_CheckForGiftPurchase(mom->momsMoney, oldBalance, TRUE);
    return TRUE;
}

bool8 Mom_TryWithdrawMoney(u32 amount)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    if (mom->momsMoney < amount)
        return FALSE;

    mom->momsMoney -= amount;
    return TRUE;
}

bool8 Mom_CheckForGiftPurchase(u32 newBalance, u32 oldBalance, bool8 isAutomatic)
{
    u16 purchasedItem = ITEM_NONE;
    u16 quantity = 1;
    bool8 isDecoration = FALSE;

    if (FlagGet(FLAG_MOM_HAS_GIFT))
        return FALSE;

    if (Mom_CheckSequentialGifts(newBalance, &purchasedItem))
    {
        if (purchasedItem == MOM_GIFT_STARTER_DOLL)
        {
            // Mom's own starter doll is the KANTO starter whose type beats the player's starter
            // (Chikorita -> Charizard, Cyndaquil -> Blastoise, Totodile -> Venusaur).
            switch (VarGet(VAR_STARTER_MON))
            {
                case 0:
                    purchasedItem = DECOR_CHARIZARD_DOLL;
                    break;
                case 1:
                    purchasedItem = DECOR_BLASTOISE_DOLL;
                    break;
                case 2:
                    purchasedItem = DECOR_VENUSAUR_DOLL;
                    break;
                default:
                    purchasedItem = DECOR_TOGEPI_DOLL;
                    break;
            }
            isDecoration = TRUE;
        }
        else
        {
            for (u32 i = 0; i < MOM_ITEMS_SEQUENTIAL_COUNT; i++)
            {
                if (sMomGifts_Sequential[i].itemId == purchasedItem)
                {
                    isDecoration = sMomGifts_Sequential[i].isDecoration;
                    break;
                }
            }

#if RANDOMIZER_AVAILABLE
            if (!isDecoration && RandomizerFeatureEnabled(RANDOMIZE_FIELD_ITEMS))
                purchasedItem = RandomizeFoundItem(purchasedItem, 0, 0, 0);
#endif
        }

        quantity = 1;
        Mom_AddItemToPC(purchasedItem, quantity, isDecoration);

        VarSet(VAR_MOM_GIFT_ITEM, purchasedItem);
        VarSet(VAR_MOM_GIFT_QUANTITY, isDecoration ? 0 : quantity);
        FlagSet(FLAG_MOM_HAS_GIFT);

        return TRUE;
    }

    if (isAutomatic && Mom_CheckRandomBerries(newBalance, oldBalance, &purchasedItem))
    {
        quantity = MOM_BERRY_QUANTITY;
        Mom_AddItemToPC(purchasedItem, quantity, FALSE);

        VarSet(VAR_MOM_GIFT_ITEM, purchasedItem);
        VarSet(VAR_MOM_GIFT_QUANTITY, quantity);
        FlagSet(FLAG_MOM_HAS_GIFT);

        return TRUE;
    }

    return FALSE;
}

static bool8 Mom_CheckSequentialGifts(u32 balance, u16 *purchasedItem)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    for (u32 i = 0; i < MOM_ITEMS_SEQUENTIAL_COUNT; i++)
    {
        if (mom->normalGiftFlags & (1 << i))
            continue;

        if (balance < sMomGifts_Sequential[i].threshold)
            continue;

        mom->normalGiftFlags |= (1 << i);
        mom->momsMoney -= sMomGifts_Sequential[i].cost;
        *purchasedItem = sMomGifts_Sequential[i].itemId;

        return TRUE;
    }

    return FALSE;
}

static bool8 Mom_CheckRandomBerries(u32 newBalance, u32 oldBalance, u16 *purchasedItem)
{
    struct MomSavingsData *mom = &gSaveBlock1Ptr->momSavings;

    u32 newTier = newBalance / MOM_RANDOM_THRESHOLD;
    u32 oldTier = oldBalance / MOM_RANDOM_THRESHOLD;

    if (newTier <= oldTier)
        return FALSE;

    u32 randomIndex = Random() % MOM_BERRIES_COUNT;
    u16 berryId = sMomGifts_Berries[randomIndex];

    mom->momsMoney -= MOM_BERRY_COST;
    *purchasedItem = berryId;

    return TRUE;
}

static bool8 Mom_GiftIsBerry(void)
{
    u16 item = VarGet(VAR_MOM_GIFT_ITEM);
    return (item >= ITEM_CHERI_BERRY && item <= ITEM_ENIGMA_BERRY);
}

static bool8 Mom_GiftIsDecoration(void)
{
    return (VarGet(VAR_MOM_GIFT_QUANTITY) == 0);
}

bool8 Mom_TryTriggerGiftCall(void)
{
    u8 mapType = gMapHeader.mapType;

    if (!FlagGet(FLAG_MOM_HAS_GIFT))
        return FALSE;

    // Mom uses the phone, so respect the Match Call option being turned off.
    if (gSaveBlock3Ptr->challengeSettings.disableMatchCall)
        return FALSE;

    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    if (Mom_GiftIsDecoration())
        ScriptContext_SetupScript(EventScript_MomGiftCall_Decoration);
    else if (Mom_GiftIsBerry())
        ScriptContext_SetupScript(EventScript_MomGiftCall_Berry);
    else
        ScriptContext_SetupScript(EventScript_MomGiftCall_Item);

    return TRUE;
}

// Solo path (FLAG_PARTNER_DECLINED): Mom calls and a flying POKéMON delivers the presents the partner would
// have given at the Littleroot house (stones at badge 18/20, candy at 22, capsule at 24). A set is only sent
// once the bag has room for all of it, so nothing is lost.
bool8 Partner_TryTriggerSoloGiftCall(void)
{
    u8 mapType = gMapHeader.mapType;
    const u8 *script = NULL;

    if (!FlagGet(FLAG_PARTNER_DECLINED) || !FlagGet(FLAG_BADGE18_GET))
        return FALSE;
    if (gSaveBlock3Ptr->challengeSettings.disableMatchCall)
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    if (!FlagGet(FLAG_PARTNER_GIFT_STONES_1))
    {
        if (CheckBagHasSpace(ITEM_FIRE_STONE, 1) && CheckBagHasSpace(ITEM_WATER_STONE, 1)
         && CheckBagHasSpace(ITEM_THUNDER_STONE, 1) && CheckBagHasSpace(ITEM_LEAF_STONE, 1)
         && CheckBagHasSpace(ITEM_MOON_STONE, 1))
            script = PartnerSolo_EventScript_GiftStones1;
    }
    else if (FlagGet(FLAG_BADGE20_GET) && !FlagGet(FLAG_PARTNER_GIFT_STONES_2))
    {
        if (CheckBagHasSpace(ITEM_SUN_STONE, 1) && CheckBagHasSpace(ITEM_SHINY_STONE, 1)
         && CheckBagHasSpace(ITEM_DUSK_STONE, 1) && CheckBagHasSpace(ITEM_DAWN_STONE, 1)
         && CheckBagHasSpace(ITEM_ICE_STONE, 1))
            script = PartnerSolo_EventScript_GiftStones2;
    }
    else if (FlagGet(FLAG_BADGE22_GET) && FlagGet(FLAG_PARTNER_GIFT_STONES_2) && !FlagGet(FLAG_PARTNER_GIFT_CANDY))
    {
        if (CheckBagHasSpace(ITEM_RARE_CANDY, 5) && CheckBagHasSpace(ITEM_PP_MAX, 3))
            script = PartnerSolo_EventScript_GiftCandy;
    }
    else if (FlagGet(FLAG_BADGE24_GET) && FlagGet(FLAG_PARTNER_GIFT_CANDY) && !FlagGet(FLAG_PARTNER_GIFT_CAPSULE))
    {
        if (CheckBagHasSpace(ITEM_ABILITY_CAPSULE, 1) && CheckBagHasSpace(ITEM_GOLD_BOTTLE_CAP, 1))
            script = PartnerSolo_EventScript_GiftCapsule;
    }

    if (script == NULL)
        return FALSE;

    ScriptContext_SetupScript(script);
    return TRUE;
}

// Milestone presents from Mom in JOHTO and KANTO (every second BADGE, 2 to 16). Mom calls and a flying POKéMON
// delivers the package. A present is only sent once the bag has room for all of it, so nothing is lost.
extern const u8 MomMilestone_EventScript_Gift1[];
extern const u8 MomMilestone_EventScript_Gift2[];
extern const u8 MomMilestone_EventScript_Gift3[];
extern const u8 MomMilestone_EventScript_Gift4[];
extern const u8 MomMilestone_EventScript_Gift5[];
extern const u8 MomMilestone_EventScript_Gift6[];
extern const u8 MomMilestone_EventScript_Gift7[];
extern const u8 MomMilestone_EventScript_Gift8[];

struct MomMilestoneGift
{
    u16 badgeFlag;
    u16 doneFlag;
    u16 item1;
    u16 qty1;
    u16 item2;
    u16 qty2;
    const u8 *script;
};

static const struct MomMilestoneGift sMomMilestoneGifts[] = {
    {FLAG_BADGE02_GET, FLAG_MOM_MILESTONE_GIFT_1, ITEM_SUPER_POTION, 5, ITEM_REPEL, 5, MomMilestone_EventScript_Gift1},
    {FLAG_BADGE04_GET, FLAG_MOM_MILESTONE_GIFT_2, ITEM_GREAT_BALL, 10, ITEM_REVIVE, 2, MomMilestone_EventScript_Gift2},
    {FLAG_BADGE06_GET, FLAG_MOM_MILESTONE_GIFT_3, ITEM_HYPER_POTION, 5, ITEM_FULL_HEAL, 5, MomMilestone_EventScript_Gift3},
    {FLAG_BADGE08_GET, FLAG_MOM_MILESTONE_GIFT_4, ITEM_MAX_REVIVE, 2, ITEM_RARE_CANDY, 2, MomMilestone_EventScript_Gift4},
    {FLAG_BADGE10_GET, FLAG_MOM_MILESTONE_GIFT_5, ITEM_ULTRA_BALL, 10, ITEM_MAX_REPEL, 5, MomMilestone_EventScript_Gift5},
    {FLAG_BADGE12_GET, FLAG_MOM_MILESTONE_GIFT_6, ITEM_FULL_RESTORE, 3, ITEM_MAX_REVIVE, 2, MomMilestone_EventScript_Gift6},
    {FLAG_BADGE14_GET, FLAG_MOM_MILESTONE_GIFT_7, ITEM_RARE_CANDY, 3, ITEM_PP_UP, 3, MomMilestone_EventScript_Gift7},
    {FLAG_BADGE16_GET, FLAG_MOM_MILESTONE_GIFT_8, ITEM_RARE_CANDY, 3, ITEM_PP_MAX, 1, MomMilestone_EventScript_Gift8},
};

bool8 Mom_TryTriggerMilestoneCall(void)
{
    u8 mapType = gMapHeader.mapType;
    u32 i;

    if (!FlagGet(FLAG_BADGE02_GET))
        return FALSE;
    if (gSaveBlock3Ptr->challengeSettings.disableMatchCall)
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    for (i = 0; i < ARRAY_COUNT(sMomMilestoneGifts); i++)
    {
        const struct MomMilestoneGift *gift = &sMomMilestoneGifts[i];

        if (!FlagGet(gift->badgeFlag) || FlagGet(gift->doneFlag))
            continue;
        if (!CheckBagHasSpace(gift->item1, gift->qty1) || !CheckBagHasSpace(gift->item2, gift->qty2))
            return FALSE;
        ScriptContext_SetupScript(gift->script);
        return TRUE;
    }
    return FALSE;
}

// Presents from the partner for the player's room: five story-linked presents (the player's starter, the partner's starter, WAILMER, LAPRAS, SNORLAX). Mom calls (one per map
// change) and the decoration goes straight to the PC; a present waits if the PC has no room.
extern const u8 PartnerDecor_EventScript_Gift1[];
extern const u8 PartnerDecor_EventScript_Gift2[];
extern const u8 PartnerDecor_EventScript_Gift3[];
extern const u8 PartnerDecor_EventScript_Gift4[];
extern const u8 PartnerDecor_EventScript_Gift5[];

struct PartnerDecorGift
{
    u16 requireFlag;    // the story beat that unlocks it
    u16 doneFlag;
    u8 decoration;      // 0 = the player's starter doll, 1 = the partner's starter doll
    const u8 *script;
};

static const struct PartnerDecorGift sPartnerDecorGifts[] = {
    // 1: as the player sets out from MAHOGANY (ROUTE 44), thanks for AMPHAROS and JASMINE (Mom does not know the sender yet)   2: on first reaching BLACKTHORN (before the partner moves in)
    {0,                             FLAG_PARTNER_DECOR_1, 0,                  PartnerDecor_EventScript_Gift1},
    {FLAG_VISITED_BLACKTHORN_CITY,  FLAG_PARTNER_DECOR_2, 1,                  PartnerDecor_EventScript_Gift2},
    {FLAG_VISITED_VERMILION_CITY,   FLAG_PARTNER_DECOR_3, DECOR_WAILMER_DOLL, PartnerDecor_EventScript_Gift3},
    {FLAG_VISITED_CINNABAR_ISLAND,  FLAG_PARTNER_DECOR_4, DECOR_LAPRAS_DOLL,  PartnerDecor_EventScript_Gift4},
    {FLAG_VISITED_CELADON_CITY,     FLAG_PARTNER_DECOR_5, DECOR_SNORLAX_DOLL, PartnerDecor_EventScript_Gift5},
};

static u8 GetPartnerDecorGiftDecoration(const struct PartnerDecorGift *gift)
{
    // VAR_STARTER_MON: 0 = Chikorita, 1 = Cyndaquil, 2 = Totodile. The partner's starter has the same type.
    static const u8 sPlayerStarterDolls[] = { DECOR_CHIKORITA_DOLL, DECOR_CYNDAQUIL_DOLL, DECOR_TOTODILE_DOLL };
    static const u8 sPartnerStarterDolls[] = { DECOR_TREECKO_DOLL, DECOR_TORCHIC_DOLL, DECOR_MUDKIP_DOLL };
    u16 starter = VarGet(VAR_STARTER_MON);

    if (starter > 2)
        starter = 0;
    if (gift->decoration == 0)
        return sPlayerStarterDolls[starter];
    if (gift->decoration == 1)
        return sPartnerStarterDolls[starter];
    return gift->decoration;
}

extern const u8 PelipperNews_EventScript_1[];
extern const u8 PelipperNews_EventScript_2[];
extern const u8 PelipperNews_EventScript_3[];
extern const u8 PelipperNews_EventScript_4[];
extern const u8 PelipperNews_EventScript_5[];
extern const u8 PelipperNews_EventScript_6[];
extern const u8 PelipperNews_EventScript_7[];
extern const u8 PelipperNews_EventScript_8[];
extern const u8 PelipperNews_EventScript_9[];
extern const u8 PelipperNews_EventScript_10[];
extern const u8 PelipperNews_EventScript_11[];
extern const u8 PelipperNews_EventScript_12[];
extern const u8 PelipperNews_EventScript_13[];
extern const u8 PelipperNews_EventScript_14[];

struct PelipperNewsItem
{
    u16 requireFlag;
    u16 doneFlag;
    const u8 *script;
};

// One headline per story beat, in the order they happen across the three regions.
static const struct PelipperNewsItem sPelipperNews[] = {
    {FLAG_ENABLE_RADIO,                FLAG_PELIPPER_NEWS_1, PelipperNews_EventScript_1}, // the RADIO TOWER takeover
    {FLAG_BADGE08_GET,                FLAG_PELIPPER_NEWS_2, PelipperNews_EventScript_2}, // the other hero sweeps the JOHTO gyms
    {FLAG_BADGE10_GET,                FLAG_PELIPPER_NEWS_3, PelipperNews_EventScript_3}, // the partner's KANTO title
    {FLAG_RETURNED_MACHINE_PART,      FLAG_PELIPPER_NEWS_4, PelipperNews_EventScript_4},
    {FLAG_HIDE_VERMILION_SNORLAX,     FLAG_PELIPPER_NEWS_5, PelipperNews_EventScript_5},
    {FLAG_HOENN_TRUCE_DONE,           FLAG_PELIPPER_NEWS_6, PelipperNews_EventScript_6},
    {FLAG_GIOVANNI_FINAL_DONE,        FLAG_PELIPPER_NEWS_7, PelipperNews_EventScript_7},
    {FLAG_VISITED_ECRUTEAK_CITY,      FLAG_PELIPPER_NEWS_8, PelipperNews_EventScript_8}, // cruises open (stage 1)
    {FLAG_VISITED_LILYCOVE_CITY,      FLAG_PELIPPER_NEWS_9, PelipperNews_EventScript_9}, // SS ANNE reaches HOENN (stage 4)
    {FLAG_IS_CHAMPION,                FLAG_PELIPPER_NEWS_10, PelipperNews_EventScript_10}, // the crowds notice the new JOHTO champion
    {FLAG_IS_KANTO_CHAMPION,          FLAG_PELIPPER_NEWS_11, PelipperNews_EventScript_11},
    {FLAG_IS_HOENN_CHAMPION,          FLAG_PELIPPER_NEWS_12, PelipperNews_EventScript_12},
    {FLAG_TIER2_ACTIVE,               FLAG_PELIPPER_NEWS_13, PelipperNews_EventScript_13}, // the gyms reopen
    {FLAG_TIER3_ACTIVE,               FLAG_PELIPPER_NEWS_14, PelipperNews_EventScript_14},
};

bool8 News_TryTrigger(void)
{
    u8 mapType = gMapHeader.mapType;
    u32 i;

    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sPelipperNews); i++)
    {
        if (FlagGet(sPelipperNews[i].doneFlag) || !FlagGet(sPelipperNews[i].requireFlag))
            continue;
        ScriptContext_SetupScript(sPelipperNews[i].script);
        return TRUE;
    }
    return FALSE;
}

extern const u8 PartnerJohto_EventScript_StayCall[];

// After the DRAGON'S DEN (the BLACKTHORN scene is done): the partner calls to ask for the spare room.
bool8 Partner_TryTriggerStayCall(void)
{
    u8 mapType = gMapHeader.mapType;

    if (!FlagGet(FLAG_PARTNER_SCENE_BLACKTHORN_DONE) || FlagGet(FLAG_PARTNER_SCENE_VERMILION_DONE) || FlagGet(FLAG_PARTNER_DECLINED))
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    if (gMapHeader.regionMapSectionId == MAPSEC_BLACKTHORN_CITY)
        return FALSE; // wait until the player has left town
    VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
    ScriptContext_SetupScript(PartnerJohto_EventScript_StayCall);
    return TRUE;
}

bool8 Partner_TryTriggerDecorCall(void)
{
    u8 mapType = gMapHeader.mapType;
    u32 i;

    if (!FlagGet(FLAG_AMPHAROS_HEALED) || !FlagGet(FLAG_PARTNER_MET) || FlagGet(FLAG_PARTNER_DECLINED))
        return FALSE;
    if (gSaveBlock3Ptr->challengeSettings.disableMatchCall)
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    for (i = 0; i < ARRAY_COUNT(sPartnerDecorGifts); i++)
    {
        const struct PartnerDecorGift *gift = &sPartnerDecorGifts[i];
        u8 decor;

        if (FlagGet(gift->doneFlag))
            continue;
        if (i == 0 ? (gMapHeader.regionMapSectionId != MAPSEC_ROUTE_44 || !FlagGet(FLAG_VISITED_MAHOGANY_TOWN)) : !FlagGet(gift->requireFlag))
            continue;
        decor = GetPartnerDecorGiftDecoration(gift);
        if (!DecorationCheckSpace(decor))
            return FALSE;
        DecorationAdd(decor);
        StringCopy(gStringVar1, gDecorations[decor].name);
        ScriptContext_SetupScript(gift->script);
        return TRUE;
    }
    return FALSE;
}

// ===== Money Input UI =====

#define MOM_MAX_INPUT 999999

enum {
    WIN_MOM_MONEY,
    WIN_MOM_INPUT,
    WIN_MOM_MESSAGE,
};

static const struct WindowTemplate sMomInputWindowTemplates[] = {
    [WIN_MOM_MONEY] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 10,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x001E,
    },
    [WIN_MOM_INPUT] = {
        .bg = 0,
        .tilemapLeft = 19,
        .tilemapTop = 11,
        .width = 9,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x018E,
    },
    [WIN_MOM_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x01A2,
    },
    DUMMY_WIN_TEMPLATE
};

static u32 sMomInputAmount = 0;
static u32 sMomInputMaxAmount = 0;

#define tIsDeposit      data[0]
#define tWindowMoney    data[1]
#define tWindowInput    data[2]
#define tWindowMessage  data[3]

static void Task_MomInput_ShowMessage(u8 taskId);
static void Task_MomInput_InitAmountDialogue(u8 taskId);
static void Task_MomInput_HandleInput(u8 taskId);
static void MomInput_CleanupWindows(u8 taskId);

static void MomInput_DisplayMessage(u8 taskId, const u8 *text, TaskFunc callback)
{
    s16 *data = gTasks[taskId].data;
    DisplayMessageAndContinueTask(taskId, tWindowMessage, 10, 14, FONT_NORMAL, GetPlayerTextSpeedDelay(), text, callback);
    ScheduleBgCopyTilemapToVram(0);
}

static void MomInput_PrintAmount(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    FillWindowPixelBuffer(tWindowInput, PIXEL_FILL(1));
    PrintMoneyAmount(tWindowInput, 0, 1, sMomInputAmount, 0);
}

static void Task_MomInput_ShowMessage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const u8 *text = tIsDeposit ? gText_MomHowMuchDeposit : gText_MomHowMuchWithdraw;
    MomInput_DisplayMessage(taskId, text, Task_MomInput_InitAmountDialogue);
}

static void Task_MomInput_InitAmountDialogue(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    DrawStdFrameWithCustomTileAndPalette(tWindowInput, FALSE, 1, 13);
    MomInput_PrintAmount(taskId);
    ScheduleBgCopyTilemapToVram(0);

    gTasks[taskId].func = Task_MomInput_HandleInput;
}

static void Task_MomInput_HandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput_MomVersion(&sMomInputAmount, sMomInputMaxAmount) == TRUE)
    {
        MomInput_PrintAmount(taskId);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = sMomInputAmount;

        if (tIsDeposit)
        {
            RemoveMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
            Mom_TryDepositMoney(sMomInputAmount);
        }
        else
        {
            Mom_TryWithdrawMoney(sMomInputAmount);
            AddMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
        }

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = 0;

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

static void MomInput_CleanupWindows(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    RemoveMoneyLabelObject();

    ClearStdWindowAndFrameToTransparent(tWindowMoney, FALSE);
    ClearWindowTilemap(tWindowMoney);
    RemoveWindow(tWindowMoney);

    ClearStdWindowAndFrameToTransparent(tWindowInput, FALSE);
    ClearWindowTilemap(tWindowInput);
    RemoveWindow(tWindowInput);

    ClearDialogWindowAndFrameToTransparent(tWindowMessage, FALSE);
    ClearWindowTilemap(tWindowMessage);
    RemoveWindow(tWindowMessage);

    ScheduleBgCopyTilemapToVram(0);
}

static void MomInput_Open(bool8 isDeposit)
{
    u8 taskId = CreateTask(Task_MomInput_ShowMessage, 8);
    s16 *data = gTasks[taskId].data;

    tWindowMoney = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MONEY]);
    tWindowInput = AddWindow(&sMomInputWindowTemplates[WIN_MOM_INPUT]);
    tWindowMessage = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MESSAGE]);

    DeactivateAllTextPrinters();
    LoadUserWindowBorderGfx(tWindowMoney, 1, BG_PLTT_ID(13));
    LoadMessageBoxGfx(tWindowMoney, 0xA, BG_PLTT_ID(14));
    PutWindowTilemap(tWindowMoney);
    PutWindowTilemap(tWindowMessage);

    tIsDeposit = isDeposit;
    sMomInputAmount = 1;

    if (isDeposit)
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, GetMoney(&gSaveBlock1Ptr->money));
    else
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, Mom_GetBalance());

    AddMoneyLabelObject(19, 11);

    if (isDeposit)
    {
        u32 momsRemainingCapacity = MOM_MAX_MONEY - Mom_GetBalance();
        u32 playersAvailableMoney = GetMoney(&gSaveBlock1Ptr->money);
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(playersAvailableMoney, momsRemainingCapacity));
    }
    else
    {
        u32 playersWalletCapacity = MAX_PLAYER_MONEY - GetMoney(&gSaveBlock1Ptr->money);
        u32 momsAvailableMoney = Mom_GetBalance();
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(momsAvailableMoney, playersWalletCapacity));
    }

    ScriptContext_Stop();
}

static void Mom_AddItemToPC(u16 itemId, u16 quantity, bool8 isDecoration)
{
    if (isDecoration)
        DecorationAdd(itemId);
    else
        AddPCItem(itemId, quantity);
}

void Special_MomEnableSaving(void)
{
    Mom_EnableSaving(TRUE);
}

void Special_MomDisableSaving(void)
{
    Mom_EnableSaving(FALSE);
}

void Special_MomGetBalance(void)
{
    u32 balance = Mom_GetBalance();
    ConvertIntToDecimalStringN(gStringVar1, balance, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar2, gText_PokedollarVar1);
    gSpecialVar_Result = balance;
}

void Special_MomDeposit(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryDepositMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomWithdraw(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryWithdrawMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomIsSavingEnabled(void)
{
    gSpecialVar_Result = Mom_IsSavingEnabled();
}

void Special_MomEnsureInitialized(void)
{
    Mom_EnsureInitialized();
}

void Special_MomOpenDepositInput(void)
{
    MomInput_Open(TRUE);
}

void Special_MomOpenWithdrawInput(void)
{
    MomInput_Open(FALSE);
}

#undef tIsDeposit
#undef tWindowMoney
#undef tWindowInput
#undef tWindowMessage
