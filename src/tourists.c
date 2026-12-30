#include "global.h"
#if IS_HNS
#include "tourists.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "field_weather.h"
#include "overworld.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "constants/weather.h"
#include "battle_message.h"
#include "trainer_see.h"
#include "constants/battle_setup.h"
#include "party_menu.h"

// ---- town crowds: who is standing in the pilot towns right now ----
//
// Each pilot town has four crowd slots: two tourist trainers (a visitor with their lead POKéMON beside them,
// open to a friendly battle) and two chatty passers-by. Everything is derived from a per-town record, so nothing
// needs flags: the record counts visits, the "epoch" changes every few visits and after each Elite Four clear,
// and the epoch seeds who stands where. Story NPCs and residents are never touched.

#define TOURIST_CAT_LOCAL   0
#define TOURIST_CAT_EVENT   1
#define TOURIST_CAT_TOURIST 2
#define TOURIST_CAT_CHAMP   3
#define TOURIST_CAT_WEATHER 4

#define TOURIST_DEST_J (1 << 0)
#define TOURIST_DEST_K (1 << 1)
#define TOURIST_DEST_H (1 << 2)

#define TOURIST_ORIGIN_J    0
#define TOURIST_ORIGIN_K    1
#define TOURIST_ORIGIN_H    2
#define TOURIST_ORIGIN_NONE 3

enum {
    TOURIST_GATE_NONE, TOURIST_GATE_HOF, TOURIST_GATE_JOHTO_CHAMP, TOURIST_GATE_KANTO_CHAMP, TOURIST_GATE_HOENN_CHAMP,
    TOURIST_GATE_RADIO, TOURIST_GATE_JOHTO_SWEEP, TOURIST_GATE_KANTO_TITLE, TOURIST_GATE_TRAIN, TOURIST_GATE_SNORLAX,
    TOURIST_GATE_TRUCE, TOURIST_GATE_GIOVANNI, TOURIST_GATE_LILYCOVE,
};
enum { TOURIST_WEATHER_ANY, TOURIST_WEATHER_RAIN, TOURIST_WEATHER_CLEAR };

struct TouristLine
{
    u8 cat;
    u8 dest;
    u8 origin;
    u8 town;
    u8 gate;
    u8 weather;
    const u8 *text;
};

static const struct TouristLine sTouristLines[] = {
#include "data/tourist_lines.h"
};

static const u8 gText_TouristDefeat[] = _("That was a great battle!\nYou have a real bond with your team.");

struct TouristTown
{
    u16 mapSec;
    u8 region;      // 0 Johto, 1 Kanto, 2 Hoenn
    u8 refreshEvery; // visits between refreshes
};

static const struct TouristTown sTowns[] = {
    {MAPSEC_OLIVINE_CITY,   0, 3}, // port hub: refreshes quickly
    {MAPSEC_GOLDENROD_CITY, 0, 3},
    {MAPSEC_VERMILION_CITY, 1, 3},
    {MAPSEC_LILYCOVE_CITY,  2, 3},
};

struct TouristTrainer
{
    u16 trainerId;
    u16 gfx;
};

// Visitors are recycled from their own region's route trainers.
static const struct TouristTrainer sPoolJohto[] = {
    {TRAINER_PHIL_HNS,   OBJ_EVENT_GFX_PSYCHIC_M_HNS},    {TRAINER_EDGAR_HNS,  OBJ_EVENT_GFX_FISHERMAN_HNS},
    {TRAINER_ALLEN_HNS,  OBJ_EVENT_GFX_COOLTRAINER_M_HNS}, {TRAINER_CYBIL_HNS, OBJ_EVENT_GFX_COOLTRAINER_F_HNS},
    {TRAINER_BEVERLY_HNS, OBJ_EVENT_GFX_BEAUTY_HNS},       {TRAINER_KRISE_HNS,  OBJ_EVENT_GFX_LASS_HNS},
    {TRAINER_ALBERT_HNS, OBJ_EVENT_GFX_YOUNGSTER_HNS},     {TRAINER_LIZ_HNS,    OBJ_EVENT_GFX_PICNICKER_HNS},
    {TRAINER_ROLAND_HNS, OBJ_EVENT_GFX_CAMPER_HNS},        {TRAINER_EUGENE_HNS, OBJ_EVENT_GFX_SAILOR_HNS},
    {TRAINER_DANIEL_HNS, OBJ_EVENT_GFX_HIKER_HNS},         {TRAINER_DON_HNS,    OBJ_EVENT_GFX_BUG_CATCHER_HNS},
    {TRAINER_KELLY_HNS,  OBJ_EVENT_GFX_BATTLE_GIRL_HNS},   {TRAINER_KENJI_HNS,  OBJ_EVENT_GFX_BLACK_BELT_HNS},
};
static const struct TouristTrainer sPoolKanto[] = {
    {TRAINER_MARTIN_HNS, OBJ_EVENT_GFX_FISHERMAN_HNS},     {TRAINER_JEROME_HNS, OBJ_EVENT_GFX_SWIMMER_M_HNS},
    {TRAINER_JIMMY_HNS,  OBJ_EVENT_GFX_YOUNGSTER_HNS},     {TRAINER_FIDEL_HNS,  OBJ_EVENT_GFX_PSYCHIC_M_HNS},
    {TRAINER_SID_HNS,    OBJ_EVENT_GFX_CAMPER_HNS},        {TRAINER_EDNA_HNS,   OBJ_EVENT_GFX_PICNICKER_HNS},
    {TRAINER_TIM_HNS,    OBJ_EVENT_GFX_HIKER_HNS},         {TRAINER_ROY_HNS,    OBJ_EVENT_GFX_BIKER_HNS},
    {TRAINER_TREVOR_HNS, OBJ_EVENT_GFX_JUGGLER_HNS},       {TRAINER_JAKE_HNS,   OBJ_EVENT_GFX_COOLTRAINER_M_HNS},
    {TRAINER_JOYCE_HNS,  OBJ_EVENT_GFX_COOLTRAINER_F_HNS}, {TRAINER_DOUG_HNS,   OBJ_EVENT_GFX_BUG_CATCHER_HNS},
    {TRAINER_SAM_HNS,    OBJ_EVENT_GFX_SUPER_NERD_HNS},    {TRAINER_ALEX_HNS,   OBJ_EVENT_GFX_BATTLE_GIRL_HNS},
};
static const struct TouristTrainer sPoolHoenn[] = {
    {TRAINER_MARK,       OBJ_EVENT_GFX_MANIAC},            {TRAINER_ZANDER,     OBJ_EVENT_GFX_BLACK_BELT},
    {TRAINER_LEAH,       OBJ_EVENT_GFX_HEX_MANIAC},        {TRAINER_WILLIAM,    OBJ_EVENT_GFX_PSYCHIC_M},
    {TRAINER_RICK,       OBJ_EVENT_GFX_BUG_CATCHER},       {TRAINER_ANDREW,     OBJ_EVENT_GFX_FISHERMAN},
    {TRAINER_ISABELLE,   OBJ_EVENT_GFX_SWIMMER_F},         {TRAINER_FOSTER,     OBJ_EVENT_GFX_HIKER},
    {TRAINER_CORY_1,     OBJ_EVENT_GFX_SAILOR},            {TRAINER_JOHANNA,    OBJ_EVENT_GFX_BEAUTY},
    {TRAINER_JASMINE,    OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F}, {TRAINER_TIMOTHY_1, OBJ_EVENT_GFX_EXPERT_M},
    {TRAINER_JAIDEN,     OBJ_EVENT_GFX_NINJA_BOY},         {TRAINER_DYLAN_1,    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M},
};

static const u16 sLocalGfx[] = {
    OBJ_EVENT_GFX_WOMAN_1_HNS, OBJ_EVENT_GFX_WOMAN_2_HNS, OBJ_EVENT_GFX_WOMAN_3_HNS, OBJ_EVENT_GFX_OLD_MAN_HNS,
    OBJ_EVENT_GFX_FAT_MAN_HNS, OBJ_EVENT_GFX_MAN_HNS,     OBJ_EVENT_GFX_GIRL_1_HNS,  OBJ_EVENT_GFX_LITTLE_BOY_HNS,
    OBJ_EVENT_GFX_LITTLE_GIRL_HNS, OBJ_EVENT_GFX_OLD_WOMAN_HNS, OBJ_EVENT_GFX_BOY_2_HNS, OBJ_EVENT_GFX_GENTLEMAN_HNS,
};

// object graphics variables: pair 0 human/mon, pair 1 human/mon, crowd 0, crowd 1
static const u16 sGfxVars[] = {
    VAR_OBJ_GFX_ID_4, VAR_OBJ_GFX_ID_5, VAR_OBJ_GFX_ID_6, VAR_OBJ_GFX_ID_7, VAR_OBJ_GFX_ID_8, VAR_OBJ_GFX_ID_9,
};

// per-town record (one var each)
static const u16 sTownVars[] = {
    VAR_TOURIST_TOWN_0, VAR_TOURIST_TOWN_1, VAR_TOURIST_TOWN_2, VAR_TOURIST_TOWN_3,
    VAR_TOURIST_TOWN_4, VAR_TOURIST_TOWN_5, VAR_TOURIST_TOWN_6, VAR_TOURIST_TOWN_7,
};
#define REC_VISITS(r)   ((r) & 0x7)
#define REC_EPOCH(r)    (((r) >> 3) & 0xF)
#define REC_BATTLED(r)  (((r) >> 7) & 0x3)
#define REC_HOF(r)      (((r) >> 9) & 0x3)

struct TouristSlot
{
    u8 kind;      // TOURIST_CAT_*; 0xFF = slot is empty
    u8 origin;
    u16 trainerId;
    u16 species;
    u8 lastLine;
};

EWRAM_DATA static struct TouristSlot sSlots[4] = {0};
EWRAM_DATA static u8 sTown = 0;

static u32 sRng;
static u32 NextRng(u32 mod)
{
    sRng = sRng * 1664525 + 1013904223;
    return (sRng >> 16) % mod;
}

static u8 FindTown(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sTowns); i++)
        if (gMapHeader.regionMapSectionId == sTowns[i].mapSec)
            return i;
    return 0xFF;
}

static const struct TouristTrainer *GetPool(u8 origin, u32 *count)
{
    switch (origin)
    {
    case TOURIST_ORIGIN_J: *count = ARRAY_COUNT(sPoolJohto); return sPoolJohto;
    case TOURIST_ORIGIN_K: *count = ARRAY_COUNT(sPoolKanto); return sPoolKanto;
    default:               *count = ARRAY_COUNT(sPoolHoenn); return sPoolHoenn;
    }
}

// Which regions' visitors may be here, by how far the world has opened up.
static u8 GetOriginMask(u8 region)
{
    u8 mask = 0;
    switch (region)
    {
    case 0: // Johto: Hoenn visitors after OLIVINE, Kanto ones once the train runs
        if (FlagGet(FLAG_VISITED_OLIVINE_CITY) || FlagGet(FLAG_VISITED_LILYCOVE_CITY))
            mask |= 1 << TOURIST_ORIGIN_H;
        if (FlagGet(FLAG_RETURNED_MACHINE_PART))
            mask |= 1 << TOURIST_ORIGIN_K;
        break;
    case 1: // Kanto: Hoenn visitors and Johto commuters once the train runs
        if (FlagGet(FLAG_RETURNED_MACHINE_PART))
            mask |= (1 << TOURIST_ORIGIN_H) | (1 << TOURIST_ORIGIN_J);
        break;
    default: // Hoenn: standing in a Hoenn town means the SS ANNE route is open
        mask = (1 << TOURIST_ORIGIN_J) | (1 << TOURIST_ORIGIN_K);
        break;
    }
    return mask;
}

static bool8 GateOk(u8 gate)
{
    switch (gate)
    {
    case TOURIST_GATE_NONE:        return TRUE;
    case TOURIST_GATE_HOF:         return GetGameStat(GAME_STAT_ENTERED_HOF) > 0;
    case TOURIST_GATE_JOHTO_CHAMP: return FlagGet(FLAG_IS_CHAMPION);
    case TOURIST_GATE_KANTO_CHAMP: return FlagGet(FLAG_IS_KANTO_CHAMPION);
    case TOURIST_GATE_HOENN_CHAMP: return FlagGet(FLAG_IS_HOENN_CHAMPION);
    case TOURIST_GATE_RADIO:       return FlagGet(FLAG_ENABLE_RADIO);
    case TOURIST_GATE_JOHTO_SWEEP: return FlagGet(FLAG_BADGE08_GET);
    case TOURIST_GATE_KANTO_TITLE: return FlagGet(FLAG_BADGE10_GET);
    case TOURIST_GATE_TRAIN:       return FlagGet(FLAG_RETURNED_MACHINE_PART);
    case TOURIST_GATE_SNORLAX:     return FlagGet(FLAG_HIDE_VERMILION_SNORLAX);
    case TOURIST_GATE_TRUCE:       return FlagGet(FLAG_HOENN_TRUCE_DONE);
    case TOURIST_GATE_GIOVANNI:    return FlagGet(FLAG_GIOVANNI_FINAL_DONE);
    default:                       return FlagGet(FLAG_VISITED_LILYCOVE_CITY);
    }
}

static bool8 WeatherOk(u8 weather)
{
    u8 w;
    if (weather == TOURIST_WEATHER_ANY)
        return TRUE;
    w = GetCurrentWeather();
    if (weather == TOURIST_WEATHER_RAIN)
        return w == WEATHER_RAIN || w == WEATHER_RAIN_THUNDERSTORM || w == WEATHER_DOWNPOUR;
    return w == WEATHER_SUNNY || w == WEATHER_SUNNY_CLOUDS || w == WEATHER_NONE;
}

static bool8 LineOk(const struct TouristLine *l, u8 cat, u8 origin, u8 town, u8 region)
{
    return l->cat == cat && (l->dest & (1 << region)) && l->origin == origin
        && (l->town == 0xFF || l->town == town) && GateOk(l->gate) && WeatherOk(l->weather);
}

static u32 CountLines(u8 cat, u8 origin, u8 town, u8 region)
{
    u32 i, n = 0;
    for (i = 0; i < ARRAY_COUNT(sTouristLines); i++)
        if (LineOk(&sTouristLines[i], cat, origin, town, region))
            n++;
    return n;
}

static const struct TouristLine *PickLine(u8 cat, u8 origin, u8 town, u8 region, u8 slot)
{
    u8 eligible[64];
    u32 i, n = 0, pick;

    for (i = 0; i < ARRAY_COUNT(sTouristLines) && n < ARRAY_COUNT(eligible); i++)
        if (LineOk(&sTouristLines[i], cat, origin, town, region))
            eligible[n++] = i;
    if (n == 0)
        return NULL;
    pick = Random() % n;
    if (n > 1 && eligible[pick] == sSlots[slot].lastLine)
        pick = (pick + 1) % n; // never repeat the line just heard
    sSlots[slot].lastLine = eligible[pick];
    return &sTouristLines[eligible[pick]];
}

static void HideObjects(u8 slot)
{
    // slot 0/1: human + mon hidden via FLAG_TEMP_11..14; crowd slots are never hidden
    if (slot == 0) { FlagSet(FLAG_TEMP_11); FlagSet(FLAG_TEMP_12); }
    else if (slot == 1) { FlagSet(FLAG_TEMP_13); FlagSet(FLAG_TEMP_14); }
}

void TouristOnTransition(void)
{
    u32 town = FindTown(), i;
    u16 rec, epoch, visits, battled, hof;
    u8 region, originMask, lastSec = 0xFF;
    u16 hofNow;

    sTown = town;
    for (i = 0; i < ARRAY_COUNT(sSlots); i++)
        sSlots[i].kind = 0xFF;
    if (town == 0xFF)
        return;

    region = sTowns[town].region;
    rec = VarGet(sTownVars[town]);
    visits = REC_VISITS(rec);
    epoch = REC_EPOCH(rec);
    battled = REC_BATTLED(rec);
    hof = REC_HOF(rec);
    hofNow = GetGameStat(GAME_STAT_ENTERED_HOF) & 3;

    {
        const struct MapHeader *prev = Overworld_GetMapHeaderByGroupAndId(gLastUsedWarp.mapGroup, gLastUsedWarp.mapNum);
        lastSec = prev->regionMapSectionId;
    }

    if (hof != hofNow)
    {
        // an Elite Four clear freshens every town
        visits = 0;
        epoch = (epoch + 1) & 0xF;
        battled = 0;
        hof = hofNow;
    }
    else if (lastSec != gMapHeader.regionMapSectionId)
    {
        visits++;
        if (visits >= sTowns[town].refreshEvery)
        {
            visits = 0;
            epoch = (epoch + 1) & 0xF;
            battled = 0;
        }
    }
    VarSet(sTownVars[town], visits | (epoch << 3) | (battled << 7) | (hof << 9));

    sRng = ((town + 1) * 0x9E3779B1u) ^ ((epoch + 1) * 0x85EBCA6Bu) ^ ((hofNow + 1) * 0xC2B2AE35u) ^ (GetGameStat(GAME_STAT_ENTERED_HOF) << 8);
    NextRng(1);
    originMask = GetOriginMask(region);

    // slots 0 and 1: tourist trainers with a POKéMON at their side
    for (i = 0; i < 2; i++)
    {
        u32 poolCount, tries;
        const struct TouristTrainer *pool;
        u8 origin;
        u16 id;

        if (originMask == 0)
        {
            HideObjects(i);
            continue;
        }
        do { origin = NextRng(3); } while (!(originMask & (1 << origin)));
        pool = GetPool(origin, &poolCount);
        tries = 0;
        do { id = NextRng(poolCount); tries++; } while (i == 1 && sSlots[0].kind != 0xFF && pool[id].trainerId == sSlots[0].trainerId && tries < 20);
        sSlots[i].kind = TOURIST_CAT_TOURIST;
        sSlots[i].origin = origin;
        sSlots[i].trainerId = pool[id].trainerId;
        sSlots[i].species = GetTrainerStructFromId(pool[id].trainerId)->party[0].species;
        sSlots[i].lastLine = 0xFF;
        VarSet(sGfxVars[i * 2], pool[id].gfx);
        VarSet(sGfxVars[i * 2 + 1], OBJ_EVENT_GFX_MON_BASE + sSlots[i].species);
    }

    // slots 2 and 3: passers-by who only chat
    for (i = 2; i < 4; i++)
    {
        u8 kinds[7], n = 0, kind, origin = TOURIST_ORIGIN_NONE;
        u16 gfx;

        kinds[n++] = TOURIST_CAT_LOCAL;
        kinds[n++] = TOURIST_CAT_LOCAL;
        if (CountLines(TOURIST_CAT_EVENT, TOURIST_ORIGIN_NONE, town, region))
            kinds[n++] = TOURIST_CAT_EVENT;
        if (CountLines(TOURIST_CAT_CHAMP, TOURIST_ORIGIN_NONE, town, region))
            kinds[n++] = TOURIST_CAT_CHAMP;
        if (CountLines(TOURIST_CAT_WEATHER, TOURIST_ORIGIN_NONE, town, region))
            kinds[n++] = TOURIST_CAT_WEATHER;
        if (originMask)
        {
            kinds[n++] = TOURIST_CAT_TOURIST;
            kinds[n++] = TOURIST_CAT_TOURIST;
        }
        kind = kinds[NextRng(n)];
        if (kind == TOURIST_CAT_TOURIST)
        {
            u32 poolCount;
            const struct TouristTrainer *pool;
            do { origin = NextRng(3); } while (!(originMask & (1 << origin)));
            pool = GetPool(origin, &poolCount);
            gfx = pool[NextRng(poolCount)].gfx;
        }
        else
        {
            gfx = sLocalGfx[NextRng(ARRAY_COUNT(sLocalGfx))];
        }
        sSlots[i].kind = kind;
        sSlots[i].origin = origin;
        sSlots[i].trainerId = 0;
        sSlots[i].species = 0;
        sSlots[i].lastLine = 0xFF;
        VarSet(sGfxVars[i + 2], gfx);
    }
}

// VAR_0x8004 = slot. VAR_RESULT: 0 plain chat, 1 offers a battle, 2 already battled this refresh.
void TouristPrepareTalk(void)
{
    u8 slot = gSpecialVar_0x8004;
    const struct TouristLine *line = NULL;
    u16 rec;

    gSpecialVar_Result = 0;
    if (slot > 3 || sTown == 0xFF || sSlots[slot].kind == 0xFF)
    {
        StringCopy(gStringVar4, gText_EmptyString3);
        return;
    }
    line = PickLine(sSlots[slot].kind, sSlots[slot].origin, sTown, sTowns[sTown].region, slot);
    if (line == NULL) // the weather moved on: fall back to plain town talk
        line = PickLine(TOURIST_CAT_LOCAL, TOURIST_ORIGIN_NONE, sTown, sTowns[sTown].region, slot);
    if (line != NULL)
        StringExpandPlaceholders(gStringVar4, line->text);
    if (slot < 2)
    {
        rec = VarGet(sTownVars[sTown]);
        gSpecialVar_Result = (REC_BATTLED(rec) & (1 << slot)) ? 2 : 1;
        StringCopy(gStringVar1, GetSpeciesName(sSlots[slot].species));
    }
}

void TouristBufferMon(void)
{
    u8 slot = gSpecialVar_0x8004;

    if (slot < 2 && sSlots[slot].kind != 0xFF)
    {
        StringCopy(gStringVar1, GetSpeciesName(sSlots[slot].species));
        PlayCry_Normal(sSlots[slot].species, 0);
    }
}

void TouristStartBattle(void)
{
    u8 slot = gSpecialVar_0x8004;

    gTouristBattle = TRUE;
    TRAINER_BATTLE_PARAM.mode = TRAINER_BATTLE_SINGLE;
    TRAINER_BATTLE_PARAM.opponentA = sSlots[slot].trainerId;
    TRAINER_BATTLE_PARAM.opponentB = 0;
    TRAINER_BATTLE_PARAM.rivalBattleFlags = 0;
    TRAINER_BATTLE_PARAM.defeatTextA = (u8 *)gText_TouristDefeat;
    TRAINER_BATTLE_PARAM.victoryText = (u8 *)gText_TouristDefeat;
    gNoOfApproachingTrainers = 0;
    BattleSetup_StartTrainerBattle();
}

void TouristAfterBattle(void)
{
    u8 slot = gSpecialVar_0x8004;
    u16 rec;

    if (sTown == 0xFF || slot > 1)
        return;
    rec = VarGet(sTownVars[sTown]);
    rec |= (1 << (7 + slot));
    VarSet(sTownVars[sTown], rec);
}
#endif // IS_HNS
