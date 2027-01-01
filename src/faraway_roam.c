#include "global.h"
#include "faraway_roam.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "battle_message.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "surfable.h"
#include "string_util.h"
#include "text.h"
#include "constants/event_objects.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/species.h"
#include "constants/vars.h"

// FARAWAY ISLAND ("the Tree House"): six boxed POKéMON roam the island each visit.
// Object events 1-6 of the island map are the roamers; their sprites, places and movement are decided in
// FarawayRoamersSetup, which runs while the map loads. Everything here is tiny on purpose (EWRAM is full).

#define FAR_ROAMERS      6
#define MAX_LARGE         2
#define FRIENDSHIP_PER_VISIT 2

#define ROAM_LAND   0   // stays on land
#define ROAM_SWIM   1   // small water POKéMON: land and water, crossing at the shore
#define ROAM_WATER  2   // large water POKéMON: water only

#define ELEV_WATER 1
#define ELEV_LAND  3

struct FarawayRoamer
{
    u16 slot;   // box * 30 + position; 0xFFFF = unused
    u8 kind;
    u8 gains;   // friendship given during this visit
    u8 surf[2]; // surf art sprites while in the water (MAX_SPRITES = none)
};

static EWRAM_DATA struct FarawayRoamer sRoamers[FAR_ROAMERS] = {0};

static const u16 sHideFlags[FAR_ROAMERS] = {
    FLAG_TOURIST_HIDE_0, FLAG_TOURIST_HIDE_1, FLAG_TOURIST_HIDE_2,
    FLAG_TOURIST_HIDE_3, FLAG_TOURIST_HIDE_4, FLAG_TOURIST_HIDE_5,
};
static const u16 sGfxVars[FAR_ROAMERS] = {
    VAR_OBJ_GFX_ID_0, VAR_OBJ_GFX_ID_1, VAR_OBJ_GFX_ID_2, VAR_OBJ_GFX_ID_3, VAR_OBJ_GFX_ID_4, VAR_OBJ_GFX_ID_5,
};

static const u8 sText_Happy0[] = _("{STR_VAR_1} nuzzles up to you happily!");
static const u8 sText_Happy1[] = _("{STR_VAR_1} lets out a cheerful cry!");
static const u8 sText_Happy2[] = _("{STR_VAR_1} bounds around you,\nhaving the time of its life.");
static const u8 sText_Happy3[] = _("{STR_VAR_1} seems to love the island.");
static const u8 sText_Happy4[] = _("{STR_VAR_1} stretches out and\nenjoys the attention.");
static const u8 *const sHappyTexts[] = { sText_Happy0, sText_Happy1, sText_Happy2, sText_Happy3, sText_Happy4 };
static const u8 sText_Content0[] = _("{STR_VAR_1} is relaxed and content.\nIt has had plenty of attention today.");
static const u8 sText_Content1[] = _("{STR_VAR_1} gives you a calm look and\nsettles down to rest.");
static const u8 sText_Content2[] = _("{STR_VAR_1} is enjoying the quiet.\nIt doesn't need anything right now.");
static const u8 *const sContentTexts[] = { sText_Content0, sText_Content1, sText_Content2 };

// Runs while the map is still loading, before the map grid exists, so this reads the layout's own block data:
// bits 10-11 are the collision, bits 12-15 the elevation (1 = water, 3 = ground on this island).
static bool8 IsRoamerTile(s32 x, s32 y, u8 elevation)
{
    const struct MapLayout *layout = gMapHeader.mapLayout;
    u16 block;

    if (x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return FALSE;
    block = layout->map[y * layout->width + x];
    return ((block >> 10) & 3) == 0 && (block >> 12) == elevation;
}

static bool8 TileIsFree(s32 x, s32 y, u8 count, const s16 *px, const s16 *py)
{
    u32 i;

    // keep the harbor and the doorsteps clear
    if (x >= gSaveBlock1Ptr->pos.x - 4 && x <= gSaveBlock1Ptr->pos.x + 4
     && y >= gSaveBlock1Ptr->pos.y - 4 && y <= gSaveBlock1Ptr->pos.y + 4)
        return FALSE;
    for (i = 0; i < gMapHeader.events->warpCount; i++)
    {
        s32 dx = x - gMapHeader.events->warps[i].x;
        s32 dy = y - gMapHeader.events->warps[i].y;
        if (dx >= -2 && dx <= 2 && dy >= -2 && dy <= 2)
            return FALSE;
    }
    for (i = 0; i < count; i++)
    {
        if (px[i] >= 0 && x >= px[i] - 1 && x <= px[i] + 1 && y >= py[i] - 1 && y <= py[i] + 1)
            return FALSE;
    }
    return TRUE;
}

static bool8 IsLargeSpecies(u16 species)
{
    return gSpeciesInfo[species].height >= 20 || gSpeciesInfo[species].weight >= 2000;
}

static bool8 HasWaterType(u16 species)
{
    return gSpeciesInfo[species].types[0] == TYPE_WATER || gSpeciesInfo[species].types[1] == TYPE_WATER;
}

static u16 GetRoamerSpecies(u16 slot)
{
    return GetBoxMonData(GetBoxedMonPtr(slot / IN_BOX_COUNT, slot % IN_BOX_COUNT), MON_DATA_SPECIES);
}

static bool8 HasOverworldSprite(u16 species)
{
    return species != SPECIES_NONE && species < NUM_SPECIES && gSpeciesInfo[species].overworldData.images != NULL;
}

static u16 GfxIdForBoxMon(struct BoxPokemon *boxMon, u16 species)
{
    u16 gfx = OBJ_EVENT_GFX_MON_BASE + species;
    if (GetBoxMonData(boxMon, MON_DATA_IS_SHINY))
        gfx += OBJ_EVENT_MON_SHINY;
    if (GetBoxMonGender(boxMon) == MON_FEMALE)
        gfx += OBJ_EVENT_MON_FEMALE;
    return gfx;
}

static bool8 PlaceRoamer(u8 i, u8 kind, s16 *px, s16 *py)
{
    u32 tries;
    u8 wantElev = (kind == ROAM_WATER) ? ELEV_WATER : ELEV_LAND;
    u8 placed = 0;

    if (kind == ROAM_SWIM && (Random() & 1))
        wantElev = ELEV_WATER;   // small water POKéMON start in the water half the time

    for (tries = 0; tries < 500; tries++)
    {
        s32 x = 2 + Random() % (gMapHeader.mapLayout->width - 4);
        s32 y = 2 + Random() % (gMapHeader.mapLayout->height - 4);
        u8 rx, ry;

        if (!IsRoamerTile(x, y, wantElev) || !TileIsFree(x, y, i, px, py))
            continue;
        // must have at least one free neighbour of the right kind so it can actually move
        if (!(IsRoamerTile(x + 1, y, wantElev) || IsRoamerTile(x - 1, y, wantElev)
           || IsRoamerTile(x, y + 1, wantElev) || IsRoamerTile(x, y - 1, wantElev)))
            continue;
        rx = (kind == ROAM_WATER) ? 4 : 3;
        ry = (kind == ROAM_WATER) ? 3 : 3;
        SetObjEventTemplateRoam(i + 1, x, y, wantElev, rx, ry);
        px[i] = x;
        py[i] = y;
        placed = 1;
        break;
    }
    return placed;
}

void FarawayRoamersSetup(void)
{
    s16 px[FAR_ROAMERS], py[FAR_ROAMERS];
    u8 i;
    u32 chosen = 0, large = 0, attempts;
    u16 slot;
    u16 count = 0;

    for (i = 0; i < FAR_ROAMERS; i++)
    {
        sRoamers[i].slot = 0xFFFF;
        sRoamers[i].gains = 0;
        sRoamers[i].surf[0] = sRoamers[i].surf[1] = MAX_SPRITES;
        px[i] = py[i] = -1;
        FlagSet(sHideFlags[i]);
    }

    // count boxed POKéMON that have an overworld sprite
    for (slot = 0; slot < TOTAL_BOXES_COUNT * IN_BOX_COUNT; slot++)
    {
        u16 sp = GetRoamerSpecies(slot);
        if (sp != SPECIES_NONE && HasOverworldSprite(sp)
         && !GetBoxMonData(GetBoxedMonPtr(slot / IN_BOX_COUNT, slot % IN_BOX_COUNT), MON_DATA_IS_EGG))
            count++;
    }
    if (count == 0)
        return;

    for (attempts = 0; attempts < 60 && chosen < FAR_ROAMERS && chosen < count; attempts++)
    {
        u16 pick = 0;
        u16 r = Random() % count, seen = 0;
        u16 sp;
        u8 kind, j;
        struct BoxPokemon *bm;
        bool8 dup = FALSE;

        // the r-th boxed POKéMON that can roam
        for (slot = 0; slot < TOTAL_BOXES_COUNT * IN_BOX_COUNT; slot++)
        {
            u16 sp2 = GetRoamerSpecies(slot);
            if (sp2 != SPECIES_NONE && HasOverworldSprite(sp2)
             && !GetBoxMonData(GetBoxedMonPtr(slot / IN_BOX_COUNT, slot % IN_BOX_COUNT), MON_DATA_IS_EGG))
            {
                if (seen++ == r)
                {
                    pick = slot;
                    break;
                }
            }
        }
        bm = GetBoxedMonPtr(pick / IN_BOX_COUNT, pick % IN_BOX_COUNT);

        sp = GetBoxMonData(bm, MON_DATA_SPECIES);
        if (sp == SPECIES_NONE || !HasOverworldSprite(sp) || GetBoxMonData(bm, MON_DATA_IS_EGG))
            continue;
        for (j = 0; j < chosen; j++)
            if (sRoamers[j].slot == pick)
                dup = TRUE;
        if (dup)
            continue;
        if (IsLargeSpecies(sp) && large >= MAX_LARGE)
            continue;
        if (!HasWaterType(sp))
            kind = ROAM_LAND;
        else
            kind = IsLargeSpecies(sp) ? ROAM_WATER : ROAM_SWIM;
        if (!PlaceRoamer(chosen, kind, px, py))
            continue;
        if (IsLargeSpecies(sp))
            large++;
        sRoamers[chosen].slot = pick;
        sRoamers[chosen].kind = kind;
        VarSet(sGfxVars[chosen], GfxIdForBoxMon(bm, sp));
        FlagClear(sHideFlags[chosen]);
        chosen++;
    }
}

// Lets the collision code know which roamers may cross between land and water.
bool8 FarawayRoamerMayCross(u8 localId, u8 curElevation, s16 x, s16 y)
{
    u8 destElev;

    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_FARAWAY_ISLE_HNS)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_FARAWAY_ISLE_HNS))
        return FALSE;
    if (localId < 1 || localId > FAR_ROAMERS || sRoamers[localId - 1].slot == 0xFFFF || sRoamers[localId - 1].kind != ROAM_SWIM)
        return FALSE;
    destElev = MapGridGetElevationAt(x, y);
    return (curElevation == ELEV_LAND || curElevation == ELEV_WATER) && (destElev == ELEV_LAND || destElev == ELEV_WATER);
}

// Script special: VAR_LAST_TALKED is the roamer's local id.
void FarawayRoamerTalk(void)
{
    u8 i = gSpecialVar_LastTalked - 1;
    struct BoxPokemon *bm;
    u16 species;

    if (i >= FAR_ROAMERS || sRoamers[i].slot == 0xFFFF)
    {
        StringCopy(gStringVar4, gText_EmptyString3);
        return;
    }
    bm = GetBoxedMonPtr(sRoamers[i].slot / IN_BOX_COUNT, sRoamers[i].slot % IN_BOX_COUNT);
    species = GetBoxMonData(bm, MON_DATA_SPECIES);
    GetBoxMonData(bm, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    PlayCry_Normal(species, 0);

    if (sRoamers[i].gains < FRIENDSHIP_PER_VISIT)
    {
        u32 f = GetBoxMonData(bm, MON_DATA_FRIENDSHIP);
        sRoamers[i].gains++;
        if (f < 255)
        {
            u8 nf = f + 1;
            SetBoxMonData(bm, MON_DATA_FRIENDSHIP, &nf);
        }
        StringExpandPlaceholders(gStringVar4, sHappyTexts[Random() % ARRAY_COUNT(sHappyTexts)]);
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, sContentTexts[Random() % ARRAY_COUNT(sContentTexts)]);
    }
}

// Called every frame for every object event on the island: water POKéMON show their surf art while they are in the
// water (when they have any) and their normal walking sprite on land.
void FarawayRoamerSync(struct ObjectEvent *obj)
{
    struct FarawayRoamer *r;
    bool8 inWater;

    if (obj->localId < 1 || obj->localId > FAR_ROAMERS || obj->spriteId >= MAX_SPRITES)
        return;
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_FARAWAY_ISLE_HNS)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_FARAWAY_ISLE_HNS))
        return;
    r = &sRoamers[obj->localId - 1];
    if (r->slot == 0xFFFF || r->kind == ROAM_LAND)
        return;

    inWater = (MapGridGetElevationAt(obj->currentCoords.x, obj->currentCoords.y) == ELEV_WATER);
    if (inWater && r->surf[0] >= MAX_SPRITES)
    {
        struct BoxPokemon *bm = GetBoxedMonPtr(r->slot / IN_BOX_COUNT, r->slot % IN_BOX_COUNT);
        u16 idx = RoamerSurfIndex(GetBoxMonData(bm, MON_DATA_SPECIES));

        if (idx != 0xFFFF)
        {
            RoamerSurfCreate(obj, idx, GetBoxMonData(bm, MON_DATA_IS_SHINY), r->surf);
            if (r->surf[0] < MAX_SPRITES)
                obj->invisible = TRUE;
        }
    }
    else if (!inWater && r->surf[0] < MAX_SPRITES)
    {
        RoamerSurfDestroy(r->surf);
        obj->invisible = FALSE;
    }
}
