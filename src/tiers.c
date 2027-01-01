#include "global.h"
#include "tiers.h"
#include "event_data.h"
#include "battle_setup.h"
#include "script.h"
#include "fieldmap.h"
#include "constants/flags.h"
#include "constants/map_types.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "caps.h"
#include "random.h"
#include "constants/species.h"

#if IS_HNS

#include "data/tier_tables.h"

// The eight leaders of each region (their first, flag-carrying trainer id). A region counts as cleared at the
// current tier once all eight are defeated again.
static const u16 sRegionLeaders[TIER_REGION_COUNT][8] =
{
    [TIER_REGION_JOHTO] =
    {
        TRAINER_FALKNER_1_HNS, TRAINER_BUGSY_1_HNS, TRAINER_WHITNEY_1_HNS, TRAINER_MORTY_1_HNS,
        TRAINER_CHUCK_1_HNS, TRAINER_JASMINE_1_HNS, TRAINER_PRYCE_1_HNS, TRAINER_CLAIR_1_HNS,
    },
    [TIER_REGION_KANTO] =
    {
        TRAINER_BROCK_HNS, TRAINER_MISTY_HNS, TRAINER_LTSURGE_HNS, TRAINER_ERIKA_HNS,
        TRAINER_JANINE_HNS, TRAINER_SABRINA_HNS, TRAINER_BLAINE_HNS, TRAINER_BLUE_HNS,
    },
    [TIER_REGION_HOENN] =
    {
        TRAINER_ROXANNE_1, TRAINER_BRAWLY_1, TRAINER_WATTSON_1, TRAINER_FLANNERY_1,
        TRAINER_NORMAN_1, TRAINER_WINONA_1, TRAINER_TATE_AND_LIZA_1, TRAINER_JUAN_1,
    },
};

static const struct { const u16 *list; u16 count; } sResetLists[TIER_REGION_COUNT] =
{
    [TIER_REGION_JOHTO] = { sTierReset_johto, ARRAY_COUNT(sTierReset_johto) },
    [TIER_REGION_KANTO] = { sTierReset_kanto, ARRAY_COUNT(sTierReset_kanto) },
    [TIER_REGION_HOENN] = { sTierReset_hoenn, ARRAY_COUNT(sTierReset_hoenn) },
};

static const u16 sClearFlags[2][TIER_REGION_COUNT] =
{
    { FLAG_TIER2_CLEAR_JOHTO, FLAG_TIER2_CLEAR_KANTO, FLAG_TIER2_CLEAR_HOENN },
    { FLAG_TIER3_CLEAR_JOHTO, FLAG_TIER3_CLEAR_KANTO, FLAG_TIER3_CLEAR_HOENN },
};

u32 Tier_Get(void)
{
    if (FlagGet(FLAG_TIER3_ACTIVE))
        return 3;
    if (FlagGet(FLAG_TIER2_ACTIVE))
        return 2;
    return 1;
}

static const u16 sGymFirstFlags[3][2] =
{
    { FLAG_TIER1_STEEL_FIRST, FLAG_TIER1_ICE_FIRST },
    { FLAG_TIER2_STEEL_FIRST, FLAG_TIER2_ICE_FIRST },
    { FLAG_TIER3_STEEL_FIRST, FLAG_TIER3_ICE_FIRST },
};

// Called when a trainer battle is won. The first of OLIVINE's / MAHOGANY's leaders to fall in a tier is recorded, so
// the other gym fields its second team (and the first gym keeps its first team for rematches).
void Tier_OnTrainerFought(u16 trainerId)
{
    u32 tier = Tier_Get();
    const u16 *flags = sGymFirstFlags[tier - 1];

    if (FlagGet(flags[TIER_ALT_STEEL]) || FlagGet(flags[TIER_ALT_ICE]))
        return;
    // each leader is fought as _1, _1_2 or _1_3 depending on how far the player has got (see the gym scripts)
    if (trainerId == TRAINER_JASMINE_1_HNS || trainerId == TRAINER_JASMINE_1_2_HNS || trainerId == TRAINER_JASMINE_1_3_HNS)
        FlagSet(flags[TIER_ALT_STEEL]);
    else if (trainerId == TRAINER_PRYCE_1_HNS || trainerId == TRAINER_PRYCE_1_2_HNS || trainerId == TRAINER_PRYCE_1_3_HNS)
        FlagSet(flags[TIER_ALT_ICE]);
}

u16 Tier_MapTrainerId(u16 trainerId)
{
    u32 tier = Tier_Get();
    u32 i;

    // The gym that is challenged second uses its second team. The decision only reads flags, so it is stable
    // however often the trainer's data is looked at.
    for (i = 0; i < ARRAY_COUNT(sTierAltMap); i++)
    {
        if (sTierAltMap[i].base == trainerId)
        {
            u32 other = sTierAltMap[i].gym == TIER_ALT_STEEL ? TIER_ALT_ICE : TIER_ALT_STEEL;
            u16 alt = tier == 1 ? sTierAltMap[i].tier1 : (tier == 2 ? sTierAltMap[i].tier2 : sTierAltMap[i].tier3);

            if (alt != 0 && FlagGet(sGymFirstFlags[tier - 1][other]))
                return alt;
            break;
        }
    }
    if (tier == 1)
        return trainerId;
    for (i = 0; i < ARRAY_COUNT(sTierTrainerMap); i++)
    {
        if (sTierTrainerMap[i].base == trainerId)
            return tier == 2 ? sTierTrainerMap[i].tier2 : sTierTrainerMap[i].tier3;
    }
    return trainerId;
}

// The base trainer id for any tier's id (a base id maps to itself). Used to find trainer slides (battle lines).
u16 Tier_GetBaseTrainerId(u16 trainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTierAltMap); i++)
    {
        if ((sTierAltMap[i].tier1 != 0 && sTierAltMap[i].tier1 == trainerId)
         || sTierAltMap[i].tier2 == trainerId || sTierAltMap[i].tier3 == trainerId)
            return sTierAltMap[i].base;
    }

    for (i = 0; i < ARRAY_COUNT(sTierTrainerMap); i++)
    {
        if (sTierTrainerMap[i].tier2 == trainerId || sTierTrainerMap[i].tier3 == trainerId)
            return sTierTrainerMap[i].base;
    }
    return trainerId;
}

// Sets the clear flag of every region whose eight leaders have been beaten again at this tier.
static void UpdateRegionClears(u32 tier)
{
    u32 region, i;

    for (region = 0; region < TIER_REGION_COUNT; region++)
    {
        u16 flag = sClearFlags[tier - 2][region];

        if (FlagGet(flag))
            continue;
        for (i = 0; i < 8; i++)
        {
            if (!HasTrainerBeenFought(sRegionLeaders[region][i]))
                break;
        }
        if (i == 8)
            FlagSet(flag);
    }
}

bool8 Tier_IsRegionCleared(u32 region)
{
    u32 tier = Tier_Get();

    if (tier == 1)
        return FALSE;
    return FlagGet(sClearFlags[tier - 2][region]);
}

void Tier_StartNext(void)
{
    u32 region, i;

    if (!FlagGet(FLAG_TIER2_ACTIVE))
        FlagSet(FLAG_TIER2_ACTIVE);
    else
        FlagSet(FLAG_TIER3_ACTIVE);

    for (region = 0; region < TIER_REGION_COUNT; region++)
    {
        for (i = 0; i < sResetLists[region].count; i++)
            ClearTrainerFlag(sResetLists[region].list[i]);
    }
}

// Which generation of wild Pokemon a region's routes have unlocked (0 = none yet).
u32 Tier_GetUnlockedGen(u32 region)
{
    static const u8 sGens[TIER_REGION_COUNT][2] =
    {
        [TIER_REGION_JOHTO] = { 4, 7 },
        [TIER_REGION_KANTO] = { 5, 8 },
        [TIER_REGION_HOENN] = { 6, 9 },
    };

    if (FlagGet(sClearFlags[1][region]))
        return sGens[region][1];
    if (FlagGet(sClearFlags[0][region]))
        return sGens[region][0];
    return 0;
}

#include "data/tier_wild_pool.h"

#define TIER_WILD_GEN_CHANCE 30 // percent of encounters that come from the unlocked newer generations

static bool8 GetRegionOfMapSec(u32 mapSec, u32 *region)
{
    if (mapSec >= MAPSEC_LITTLEROOT_TOWN && mapSec <= MAPSEC_SECRET_BASE)
        *region = TIER_REGION_HOENN;
    else if (mapSec >= KANTO_MAPSEC_START && mapSec <= KANTO_MAPSEC_END)
        *region = TIER_REGION_KANTO;
    else if (mapSec >= JOHTO_MAPSEC_START && mapSec <= JOHTO_MAPSEC_END)
        *region = TIER_REGION_JOHTO;
    else
        return FALSE;
    return TRUE;
}

// Tiered wild encounters: once a region has been cleared again, its routes ADD every newer-generation evolution
// family (base stages) on top of the normal table by swapping a share of the encounters.
void Tier_TryAddWildGen(u16 *species, bool8 water)
{
    u32 region, unlocked, gen, idx, count;
    const u16 *pool;

    if (!GetRegionOfMapSec(gMapHeader.regionMapSectionId, &region))
        return;

    unlocked = Tier_GetUnlockedGen(region);
    if (unlocked == 0 || Random() % 100 >= TIER_WILD_GEN_CHANCE)
        return;

    // Tier 3 unlocks a second generation (3 later) on top of the tier 2 one.
    gen = unlocked;
    if (unlocked >= 7 && (Random() & 1))
        gen = unlocked - 3;

    idx = gen - 4;
    pool = water ? sTierPools[idx].water : sTierPools[idx].land;
    count = water ? sTierPools[idx].waterCount : sTierPools[idx].landCount;
    if (count == 0)
        return;
    *species = pool[Random() % count];
}

static bool8 PoolHasSpecies(const u16 *pool, u32 count, u16 species)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (pool[i] == species)
            return TRUE;
    }
    return FALSE;
}

// For the Pokedex area map: can this species turn up on a map of this region section right now through the
// tier wild pools? Only the generations the region has already unlocked count, so nothing shows before then.
bool8 Tier_SpeciesInUnlockedWildPool(u16 species, u32 mapSec, bool8 water)
{
    u32 region, unlocked, idx;

    if (!GetRegionOfMapSec(mapSec, &region))
        return FALSE;
    unlocked = Tier_GetUnlockedGen(region);
    if (unlocked == 0)
        return FALSE;

    idx = unlocked - 4;
    if (PoolHasSpecies(water ? sTierPools[idx].water : sTierPools[idx].land,
                       water ? sTierPools[idx].waterCount : sTierPools[idx].landCount, species))
        return TRUE;
    if (unlocked >= 7)
    {
        idx -= 3;
        if (PoolHasSpecies(water ? sTierPools[idx].water : sTierPools[idx].land,
                           water ? sTierPools[idx].waterCount : sTierPools[idx].landCount, species))
            return TRUE;
    }
    return FALSE;
}

extern const u8 HeroCall_EventScript_1[];
extern const u8 HeroCall_EventScript_2[];
extern const u8 HeroCall_EventScript_3[];
extern const u8 ExRivalCall_EventScript[];
extern const u8 ExRivalCall0_EventScript[];
extern const u8 GreenCall_EventScript_H1[];
extern const u8 GreenCall_EventScript_H2[];
extern const u8 GreenCall_EventScript_Hoenn[];
extern const u8 TrailCall_EventScript_1[];
extern const u8 TrailCall_EventScript_2[];
extern const u8 TrailCall_EventScript_3[];

// PokeGear calls from the other New Bark hero, once each scene of the KANTO journey is over and the next badge is in.
bool8 HeroCall_TryTrigger(void)
{
    u8 mapType = gMapHeader.mapType;
    const u8 *script = NULL;
    u16 flag = 0;

    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    if (FlagGet(FLAG_HERO_S1_DONE) && FlagGet(FLAG_BADGE10_GET) && !FlagGet(FLAG_HERO_CALL1))
    {
        script = HeroCall_EventScript_1;
        flag = FLAG_HERO_CALL1;
    }
    else if (FlagGet(FLAG_HERO_S2_DONE) && FlagGet(FLAG_BADGE14_GET) && !FlagGet(FLAG_HERO_CALL2))
    {
        script = HeroCall_EventScript_2;
        flag = FLAG_HERO_CALL2;
    }
    else if (FlagGet(FLAG_HERO_S3_DONE) && FlagGet(FLAG_BADGE16_GET) && !FlagGet(FLAG_HERO_CALL3))
    {
        script = HeroCall_EventScript_3;
        flag = FLAG_HERO_CALL3;
    }
    else if (FlagGet(FLAG_PARTNER_WEATHER_SCENE_DONE) && FlagGet(FLAG_EX_RIVAL_CONFRONTED) && !FlagGet(FLAG_EXRIVAL_CALL0))
    {
        script = ExRivalCall0_EventScript;
        flag = FLAG_EXRIVAL_CALL0;
    }
    else if (FlagGet(FLAG_GIOVANNI_FINAL_DONE) && FlagGet(FLAG_EX_RIVAL_CONFRONTED) && !FlagGet(FLAG_EXRIVAL_CALL))
    {
        script = ExRivalCall_EventScript;
        flag = FLAG_EXRIVAL_CALL;
    }
    // KANTO "trail" calls: GREEN and the other hero chase ROCKET's tracks after each errand.
    else if (FlagGet(FLAG_RETURNED_MACHINE_PART) && !FlagGet(FLAG_TRAIL_CALL1))
    {
        script = TrailCall_EventScript_1;
        flag = FLAG_TRAIL_CALL1;
    }
    else if (FlagGet(FLAG_HIDE_VERMILION_SNORLAX) && FlagGet(FLAG_TRAIL_CALL1) && !FlagGet(FLAG_TRAIL_CALL2))
    {
        script = TrailCall_EventScript_2;
        flag = FLAG_TRAIL_CALL2;
    }
    else if (FlagGet(FLAG_DEFEATED_CINNABAR_ISLAND_GYM) && FlagGet(FLAG_TRAIL_CALL2) && !FlagGet(FLAG_TRAIL_CALL3))
    {
        script = TrailCall_EventScript_3;
        flag = FLAG_TRAIL_CALL3;
    }
    else if (FlagGet(FLAG_BADGE19_GET) && !FlagGet(FLAG_GREEN_CALL_H1))
    {
        script = GreenCall_EventScript_H1;
        flag = FLAG_GREEN_CALL_H1;
    }
    else if (FlagGet(FLAG_HOENN_TRUCE_DONE) && !FlagGet(FLAG_GREEN_CALL_H2))
    {
        script = GreenCall_EventScript_H2;
        flag = FLAG_GREEN_CALL_H2;
    }
    else if (FlagGet(FLAG_GIOVANNI_FINAL_DONE) && !FlagGet(FLAG_GREEN_CALL_HOENN))
    {
        script = GreenCall_EventScript_Hoenn;
        flag = FLAG_GREEN_CALL_HOENN;
    }
    if (script == NULL)
        return FALSE;
    FlagSet(flag);
    VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
    ScriptContext_SetupScript(script);
    return TRUE;
}

extern const u8 FriendCall_Silver_0[];
extern const u8 FriendCall_Silver_1[];
extern const u8 FriendCall_Silver_2[];
extern const u8 FriendCall_Green_0[];
extern const u8 FriendCall_Green_1[];
extern const u8 FriendCall_Green_2[];
extern const u8 FriendCall_Wally_0[];
extern const u8 FriendCall_Wally_1[];
extern const u8 FriendCall_Wally_2[];
extern const u8 FriendCall_Partner_0[];
extern const u8 FriendCall_Partner_1[];
extern const u8 FriendCall_Partner_2[];


// Flying POKéMON that deliver Mom's POKéZON packages, by region (see Task_MomDelivery in field_effect.c).
static const u16 sDeliverersJohto[] = { SPECIES_PIDGEOT, SPECIES_NOCTOWL, SPECIES_XATU, SPECIES_CROBAT, SPECIES_TOGETIC, SPECIES_SKARMORY, SPECIES_HONCHKROW, SPECIES_DELIBIRD };
static const u16 sDeliverersKanto[] = { SPECIES_PIDGEOT, SPECIES_FEAROW, SPECIES_DODRIO, SPECIES_BUTTERFREE, SPECIES_CHARIZARD, SPECIES_AERODACTYL, SPECIES_DRAGONITE };
static const u16 sDeliverersHoenn[] = { SPECIES_SWELLOW, SPECIES_ALTARIA, SPECIES_TROPIUS, SPECIES_MASQUERAIN, SPECIES_NINJASK, SPECIES_FLYGON, SPECIES_SALAMENCE };

u16 MomDelivery_PickSpecies(void)
{
    u32 mapSec = gMapHeader.regionMapSectionId;

    if (IsInHoennMap())
        return sDeliverersHoenn[Random() % ARRAY_COUNT(sDeliverersHoenn)];
    if (mapSec >= KANTO_MAPSEC_START && mapSec <= KANTO_MAPSEC_END)
        return sDeliverersKanto[Random() % ARRAY_COUNT(sDeliverersKanto)];
    return sDeliverersJohto[Random() % ARRAY_COUNT(sDeliverersJohto)];
}

#define FRIEND_CALL_COOLDOWN_STEPS 3000

static const u8 *const sFriendScripts[4][3] =
{
    { FriendCall_Silver_0, FriendCall_Silver_1, FriendCall_Silver_2 },
    { FriendCall_Green_0, FriendCall_Green_1, FriendCall_Green_2 },
    { FriendCall_Wally_0, FriendCall_Wally_1, FriendCall_Wally_2 },
    { FriendCall_Partner_0, FriendCall_Partner_1, FriendCall_Partner_2 },
};

static bool8 FriendCall_MilestoneMet(u32 line)
{
    switch (line)
    {
    case 0:
        return TRUE;
    case 1:
        return FlagGet(FLAG_TIER2_CLEAR_JOHTO) || FlagGet(FLAG_TIER2_CLEAR_KANTO) || FlagGet(FLAG_TIER2_CLEAR_HOENN);
    default:
        return FlagGet(FLAG_TIER3_CLEAR_JOHTO) || FlagGet(FLAG_TIER3_CLEAR_KANTO) || FlagGet(FLAG_TIER3_CLEAR_HOENN);
    }
}

// Occasional friend calls once the Giovanni finale is over: contacts take turns, at most one call per cooldown, and each has only 3 lines.
bool8 FriendCall_TryTrigger(void)
{
    u8 mapType = gMapHeader.mapType;
    u32 steps, turn, progress, i;

    if (!FlagGet(FLAG_GIOVANNI_FINAL_DONE))
        return FALSE;
    steps = VarGet(VAR_FRIEND_CALL_STEPS);
    if (steps < FRIEND_CALL_COOLDOWN_STEPS)
    {
        VarSet(VAR_FRIEND_CALL_STEPS, steps + 1);
        return FALSE;
    }
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    turn = VarGet(VAR_FRIEND_CALL_TURN) & 3;
    progress = VarGet(VAR_FRIEND_CALL_PROGRESS);
    for (i = 0; i < 4; i++)
    {
        u32 who = (turn + i) & 3;
        u32 line = (progress >> (who * 4)) & 0xF;

        if (line >= 3 || (who == 3 && FlagGet(FLAG_PARTNER_DECLINED)) || !FriendCall_MilestoneMet(line))
            continue;
        VarSet(VAR_FRIEND_CALL_PROGRESS, progress + (1 << (who * 4)));
        VarSet(VAR_FRIEND_CALL_TURN, (who + 1) & 3);
        VarSet(VAR_FRIEND_CALL_STEPS, 0);
        VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
        ScriptContext_SetupScript(sFriendScripts[who][line]);
        return TRUE;
    }
    return FALSE;
}

extern const u8 SquirtleCall[];

// One-time joke call from the DIVE RIDE SQUIRTLE, some time after STEVEN registers it in the POKéGEAR.
bool8 SquirtleCall_TryTrigger(void)
{
    u8 mapType = gMapHeader.mapType;

    if (!FlagGet(FLAG_RECEIVED_HM_DIVE) || FlagGet(FLAG_SQUIRTLE_CALL_DONE))
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    if (Random() % 300 != 0)
        return FALSE;
    FlagSet(FLAG_SQUIRTLE_CALL_DONE);
    VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
    ScriptContext_SetupScript(SquirtleCall);
    return TRUE;
}

extern const u8 GreenReplayCall[];

// After the Giovanni finale GREEN occasionally calls to offer a replay of the Sootopolis battle (ArceOS kept a recording).
bool8 GreenReplayCall_TryTrigger(void)
{
    u8 mapType = gMapHeader.mapType;

    if (!FlagGet(FLAG_GIOVANNI_FINAL_DONE))
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    if (Random() % 1200 != 0)
        return FALSE;
    ScriptContext_SetupScript(GreenReplayCall);
    return TRUE;
}

extern const u8 TierCall_EventScript_Tier2[];
extern const u8 TierCall_EventScript_Tier3[];

extern const u8 TierProf_Johto2[];
extern const u8 TierProf_Johto3[];
extern const u8 TierProf_Kanto2[];
extern const u8 TierProf_Kanto3[];
extern const u8 TierProf_Hoenn2[];
extern const u8 TierProf_Hoenn3[];

static const struct { u8 region; u8 tier; u16 flag; const u8 *script; } sProfCalls[] =
{
    { TIER_REGION_JOHTO, 2, FLAG_PROF_CALL_J2, TierProf_Johto2 },
    { TIER_REGION_JOHTO, 3, FLAG_PROF_CALL_J3, TierProf_Johto3 },
    { TIER_REGION_KANTO, 2, FLAG_PROF_CALL_K2, TierProf_Kanto2 },
    { TIER_REGION_KANTO, 3, FLAG_PROF_CALL_K3, TierProf_Kanto3 },
    { TIER_REGION_HOENN, 2, FLAG_PROF_CALL_H2, TierProf_Hoenn2 },
    { TIER_REGION_HOENN, 3, FLAG_PROF_CALL_H3, TierProf_Hoenn3 },
};

// One professor call the first time a region has been cleared at a tier.
static bool8 TryTriggerProfessorCall(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sProfCalls); i++)
    {
        if (FlagGet(sProfCalls[i].flag) || !FlagGet(sClearFlags[sProfCalls[i].tier - 2][sProfCalls[i].region]))
            continue;
        FlagSet(sProfCalls[i].flag);
        VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
        ScriptContext_SetupScript(sProfCalls[i].script);
        return TRUE;
    }
    return FALSE;
}

bool8 Tier_TryTriggerCall(void)
{
    u8 mapType = gMapHeader.mapType;
    u32 tier = Tier_Get();

    if (!FlagGet(FLAG_GIOVANNI_FINAL_DONE))
        return FALSE;
    if (tier >= 2)
        UpdateRegionClears(tier);
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;

    if (tier == 1)
    {
        VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
        ScriptContext_SetupScript(TierCall_EventScript_Tier2);
        return TRUE;
    }
    if (tier == 2 && FlagGet(FLAG_TIER2_CLEAR_JOHTO) && FlagGet(FLAG_TIER2_CLEAR_KANTO) && FlagGet(FLAG_TIER2_CLEAR_HOENN))
    {
        VarSet(VAR_0x8004, gSaveBlock3Ptr->challengeSettings.disableMatchCall);
        ScriptContext_SetupScript(TierCall_EventScript_Tier3);
        return TRUE;
    }
    return TryTriggerProfessorCall();
}

#endif // IS_HNS
