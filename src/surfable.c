#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "main.h"
#include "party_menu.h"
#include "sprite.h"
#include "surfable.h"
#include "palette.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"
#include "pokemon.h"
#include "constants/field_effects.h"
#include "constants/moves.h"
#include "constants/species.h"

extern const struct OamData gObjectEventBaseOam_32x32;
extern const struct OamData gObjectEventBaseOam_64x64;
extern const struct SpriteTemplate *const gFieldEffectObjectTemplatePointers[];

extern void SynchroniseSurfAnim(struct ObjectEvent *playerObj, struct Sprite *sprite);
extern void SynchroniseSurfPosition(struct ObjectEvent *playerObj, struct Sprite *sprite);

static void CreateOverlaySprite(bool8 isShiny);
static void UpdateSurfMonOverlay(struct Sprite *sprite);

struct RideablePokemon
{
    u16 species;
    u8 trainerPose;
};

#include "data/object_events/surfable/surfable_pokemon.h"
#include "data/object_events/surfable/surfable_pokemon_graphics.h"
#include "data/object_events/surfable/surfable_pokemon_pic_tables.h"
#include "data/object_events/surfable/surfable_pokemon_templates.h"

static EWRAM_DATA u16 sCurrentSurfMon = {0};

static bool8 IsDiveRiderActive(void);

static u16 GetSurfMonSpecies(void)
{
    if (IsDiveRiderActive())
        return SPECIES_SQUIRTLE;
    u8 i;
	u16 species;
	
	i = VarGet(VAR_SURF_MON_SLOT);
	species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
    return species;
}

static u16 GetSurfablePokemonSprite(void)
{
    u8 i;
    u16 mon = GetSurfMonSpecies();

    for (i = 0; i < ARRAY_COUNT(gSurfablePokemon); i++)
    {
        if (mon == gSurfablePokemon[i].species)
            return i;
    }
    return 0xFFFF;
}

static void LoadSurfOverworldPalette(bool8 isShiny)
{
    u8 palette;

    if (isShiny == TRUE
        && gSaveBlock3Ptr != NULL
        && gSaveBlock3Ptr->challengeSettings.tx_Features_ShinyColors)
        palette = LoadSpritePalette(&sSurfablePokemonShinyModernPalettes[sCurrentSurfMon]);
    else if (isShiny == TRUE)
        palette = LoadSpritePalette(&sSurfablePokemonShinyPalettes[sCurrentSurfMon]);
    else
        palette = LoadSpritePalette(&sSurfablePokemonPalettes[sCurrentSurfMon]);

    UpdateSpritePaletteWithWeather(palette, TRUE);
}

// TRUE if the party Pokémon the player last used Surf with has a rideable overworld sprite. Diving uses the same
// Pokémon, so the player keeps riding it underwater and surfaces on it again.
bool8 IsSurfMonRideable(void)
{
    return GetSurfablePokemonSprite() != 0xFFFF;
}

u32 CreateSurfablePokemonSprite(void)
{
    u8 spriteId;
    bool8 isShiny;
    struct Sprite *sprite;

    isShiny = IsDiveRiderActive() ? FALSE : IsMonShiny(&gPlayerParty[VarGet(VAR_SURF_MON_SLOT)]);

    SetSpritePosToOffsetMapCoords((s16 *)&gFieldEffectArguments[0], (s16 *)&gFieldEffectArguments[1], 8, 8);

    sCurrentSurfMon = GetSurfablePokemonSprite();
    if (sCurrentSurfMon != 0xFFFF)
    {
        LoadSurfOverworldPalette(isShiny);

        if (isShiny == TRUE)
            spriteId = CreateSpriteAtEnd(&gSurfablePokemonOverworldShinySprites[sCurrentSurfMon], gFieldEffectArguments[0], gFieldEffectArguments[1], 0x96);
        else
            spriteId = CreateSpriteAtEnd(&gSurfablePokemonOverworldSprites[sCurrentSurfMon], gFieldEffectArguments[0], gFieldEffectArguments[1], 0x96);

        if (gSurfablePokemonOverlaySprites[sCurrentSurfMon].tileTag == 0xFFFF)
        {
            CreateOverlaySprite(isShiny);
        }
    }
    else
    { // Create surf blob
        spriteId = CreateSpriteAtEnd(gFieldEffectObjectTemplatePointers[FLDEFFOBJ_SURF_BLOB], gFieldEffectArguments[0], gFieldEffectArguments[1], 0x96);
    }

    if (spriteId != MAX_SPRITES)
    {
        sprite = &gSprites[spriteId];
        sprite->coordOffsetEnabled = TRUE;
        if (sCurrentSurfMon == 0xFFFF)
            sprite->oam.paletteNum = LoadPlayerObjectEventPalette(gSaveBlock2Ptr->playerGender);
        sprite->data[2] = gFieldEffectArguments[2];
        sprite->data[3] = -1;
        sprite->data[6] = -1;
        sprite->data[7] = -1;
    }
    FieldEffectActiveListRemove(FLDEFF_SURF_BLOB);
    return spriteId;
}

static void CreateOverlaySprite(bool8 isShiny)
{
    u8 overlaySprite;
    u8 subpriority;
    struct Sprite *sprite;

    subpriority = gSprites[gPlayerAvatar.spriteId].subpriority - 1;
    if (isShiny == TRUE)
        overlaySprite = CreateSpriteAtEnd(&gSurfablePokemonOverlayShinySprites[sCurrentSurfMon], gFieldEffectArguments[0], gFieldEffectArguments[1], subpriority);
    else
        overlaySprite = CreateSpriteAtEnd(&gSurfablePokemonOverlaySprites[sCurrentSurfMon], gFieldEffectArguments[0], gFieldEffectArguments[1], subpriority);

    if (overlaySprite != MAX_SPRITES)
    {
        sprite = &gSprites[overlaySprite];
        sprite->coordOffsetEnabled = TRUE;
        sprite->data[2] = gFieldEffectArguments[2];
        sprite->data[3] = -1;
        sprite->data[6] = -1;
        sprite->data[7] = -1;
        sprite->oam.priority = 2;
    }
    SetSurfBlob_BobState(overlaySprite, BOB_PLAYER_AND_MON);
}

static void UpdateSurfMonOverlay(struct Sprite *sprite)
{
    struct ObjectEvent *playerObj;
    struct Sprite *linkedSprite;
    u8 subpriority;
	
    playerObj = &gObjectEvents[gPlayerAvatar.objectEventId];
    linkedSprite = &gSprites[playerObj->spriteId];

    SynchroniseSurfAnim(playerObj, sprite);
    SynchroniseSurfPosition(playerObj, sprite);

    // Ensure Fishing whilst surfing has overlay sprite "bob" up and down appropriately
    if (VarGet(VAR_FREEZE_SURF_BLOB) == 0)
	{
        UpdateBobbingEffect(playerObj, linkedSprite, sprite);
    }

    // Reset the subpriority for the overlay sprite so it shows on top of the player
    // We need this here so the subprio is correct after a screen transition (e.g. after exiting a battle)
    subpriority = gSprites[gPlayerAvatar.spriteId].subpriority - 1;
    sprite->subpriority = subpriority;

    if (linkedSprite->animNum < MOVEMENT_ACTION_DELAY_16)
    {
        sprite->x = linkedSprite->x;
        sprite->y = linkedSprite->y + 8;
        sprite->y2 = linkedSprite->y2;
    }
    if (!(gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_SURFING | PLAYER_AVATAR_FLAG_UNDERWATER)))
        DestroySprite(sprite);
}


#if IS_HNS
// Underwater, the player keeps riding the surf Pokémon, and the whole group (player, mount, overlay) is tinted blue
// to look submerged. Only the unfaded and faded copies of the palettes are changed; they are reloaded with the map.
static void TintPaletteBlue(u16 *pal)
{
    u32 i;

    for (i = 0; i < 16; i++)
    {
        u32 r = GET_R(pal[i]) * 8 / 16;
        u32 g = GET_G(pal[i]) * 11 / 16;
        u32 b = GET_B(pal[i]) * 15 / 16 + 5;

        if (b > 31)
            b = 31;
        pal[i] = RGB2(r, g, b);
    }
}

// Dive works like an Alola-style ride: Squirtle always takes the player underwater, whatever is in the party.
// While diving, the surf mount is Squirtle's surf art instead of the party Pokémon the player surfed on.
static EWRAM_DATA bool8 sDiveRiderActive = FALSE;

void SetDiveRiderActive(bool8 active)
{
    sDiveRiderActive = active;
}

void TintDiveGroupBlue(void)
{
    u8 slots[3];
    u8 count = 0, i, j;
    u8 ids[3];
    struct ObjectEvent *playerObj = &gObjectEvents[gPlayerAvatar.objectEventId];

    ids[0] = playerObj->spriteId;
    ids[1] = playerObj->fieldEffectSpriteId;
    ids[2] = MAX_SPRITES;
    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].callback == UpdateSurfMonOverlay)
            ids[2] = i;
    }

    for (i = 0; i < 3; i++)
    {
        u8 slot;
        bool8 dupe = FALSE;

        if (ids[i] >= MAX_SPRITES || !gSprites[ids[i]].inUse)
            continue;
        slot = gSprites[ids[i]].oam.paletteNum;
        for (j = 0; j < count; j++)
            if (slots[j] == slot)
                dupe = TRUE;
        if (dupe)
            continue;
        slots[count++] = slot;
        TintPaletteBlue(&gPlttBufferUnfaded[OBJ_PLTT_ID(slot)]);
        CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(slot)], &gPlttBufferFaded[OBJ_PLTT_ID(slot)], PLTT_SIZE_4BPP);
    }
}
#endif

static bool8 IsDiveRiderActive(void)
{
    return sDiveRiderActive;
}

#if IS_HNS
// ---- FARAWAY ISLE roamers: water POKéMON that are in the water show their surf art, whatever their size ----

// Index into gSurfablePokemon for this species, or 0xFFFF when there is no surf art.
u16 RoamerSurfIndex(u16 species)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gSurfablePokemon); i++)
        if (gSurfablePokemon[i].species == species)
            return i;
    return 0xFFFF;
}

// The front half of the mount follows the back half, drawn just in front of it.
static void UpdateRoamerSurfOverlay(struct Sprite *sprite)
{
    struct Sprite *main = &gSprites[sprite->data[0]];

    if (!main->inUse || main->callback != UpdateSurfBlobFieldEffect)
    {
        DestroySprite(sprite);
        return;
    }
    sprite->x = main->x;
    sprite->y = main->y;
    sprite->x2 = main->x2;
    sprite->y2 = main->y2;
    sprite->invisible = main->invisible;
    sprite->oam.priority = main->oam.priority;
    sprite->subpriority = main->subpriority ? main->subpriority - 1 : 0;
    StartSpriteAnimIfDifferent(sprite, main->animNum);
}

// ids[0] = mount sprite, ids[1] = front overlay (MAX_SPRITES when there is none)
void RoamerSurfCreate(struct ObjectEvent *obj, u16 idx, bool8 shiny, u8 *ids)
{
    u8 palette, spriteId;
    s16 x, y;
    struct Sprite *sprite;
    u16 objId = obj - gObjectEvents;

    ids[0] = ids[1] = MAX_SPRITES;
    if (shiny == TRUE && gSaveBlock3Ptr != NULL && gSaveBlock3Ptr->challengeSettings.tx_Features_ShinyColors)
        palette = LoadSpritePalette(&sSurfablePokemonShinyModernPalettes[idx]);
    else if (shiny == TRUE)
        palette = LoadSpritePalette(&sSurfablePokemonShinyPalettes[idx]);
    else
        palette = LoadSpritePalette(&sSurfablePokemonPalettes[idx]);
    UpdateSpritePaletteWithWeather(palette, TRUE);

    x = obj->currentCoords.x;
    y = obj->currentCoords.y;
    SetSpritePosToOffsetMapCoords(&x, &y, 8, 8);
    if (shiny == TRUE)
        spriteId = CreateSpriteAtEnd(&gSurfablePokemonOverworldShinySprites[idx], x, y, gSprites[obj->spriteId].subpriority);
    else
        spriteId = CreateSpriteAtEnd(&gSurfablePokemonOverworldSprites[idx], x, y, gSprites[obj->spriteId].subpriority);
    if (spriteId == MAX_SPRITES)
        return;
    sprite = &gSprites[spriteId];
    sprite->coordOffsetEnabled = TRUE;
    sprite->data[2] = objId;
    sprite->data[3] = -1;
    sprite->data[6] = -1;
    sprite->data[7] = -1;
    SetSurfBlob_BobState(spriteId, BOB_JUST_MON);
    ids[0] = spriteId;

    if (gSurfablePokemonOverlaySprites[idx].tileTag == 0xFFFF)
    {
        u8 overlayId;

        if (shiny == TRUE)
            overlayId = CreateSpriteAtEnd(&gSurfablePokemonOverlayShinySprites[idx], x, y, 0);
        else
            overlayId = CreateSpriteAtEnd(&gSurfablePokemonOverlaySprites[idx], x, y, 0);
        if (overlayId != MAX_SPRITES)
        {
            gSprites[overlayId].coordOffsetEnabled = TRUE;
            gSprites[overlayId].callback = UpdateRoamerSurfOverlay;
            gSprites[overlayId].data[0] = spriteId;
            ids[1] = overlayId;
        }
    }
}

void RoamerSurfDestroy(u8 *ids)
{
    u8 i;

    for (i = 0; i < 2; i++)
    {
        if (ids[i] < MAX_SPRITES && gSprites[ids[i]].inUse)
            DestroySprite(&gSprites[ids[i]]);
        ids[i] = MAX_SPRITES;
    }
}
#endif
