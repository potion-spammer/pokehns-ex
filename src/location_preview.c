#include "global.h"
#include "bg.h"
#include "gpu_regs.h"
#include "location_preview.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/map_groups.h"
#include "constants/region_map_sections.h"

#if IS_HNS

// The pictures are the FireRed/LeafGreen location previews. Some are shown
// with recolored palettes (a palette is only 64 bytes).
#define PIC(dir, file) { sTiles_##dir, sTilemap_##dir, sPal_##dir##_##file }

static const u8 sTiles_viridian_forest[] = INCBIN_U8("graphics/map_preview/viridian_forest/tiles.4bpp.smol");
static const u8 sTilemap_viridian_forest[] = INCBIN_U8("graphics/map_preview/viridian_forest/tilemap.bin.smolTM");
static const u16 sPal_viridian_forest_base[] = INCBIN_U16("graphics/map_preview/viridian_forest/tiles.gbapal");
static const u8 sTiles_berry_forest[] = INCBIN_U8("graphics/map_preview/berry_forest/tiles.4bpp.smol");
static const u8 sTilemap_berry_forest[] = INCBIN_U8("graphics/map_preview/berry_forest/tilemap.bin.smolTM");
static const u16 sPal_berry_forest_base[] = INCBIN_U16("graphics/map_preview/berry_forest/tiles.gbapal");
static const u8 sTiles_mt_moon[] = INCBIN_U8("graphics/map_preview/mt_moon/tiles.4bpp.smol");
static const u8 sTilemap_mt_moon[] = INCBIN_U8("graphics/map_preview/mt_moon/tilemap.bin.smolTM");
static const u16 sPal_mt_moon_base[] = INCBIN_U16("graphics/map_preview/mt_moon/tiles.gbapal");
static const u8 sTiles_digletts_cave[] = INCBIN_U8("graphics/map_preview/digletts_cave/tiles.4bpp.smol");
static const u8 sTilemap_digletts_cave[] = INCBIN_U8("graphics/map_preview/digletts_cave/tilemap.bin.smolTM");
static const u16 sPal_digletts_cave_base[] = INCBIN_U16("graphics/map_preview/digletts_cave/tiles.gbapal");
static const u8 sTiles_rock_tunnel[] = INCBIN_U8("graphics/map_preview/rock_tunnel/tiles.4bpp.smol");
static const u8 sTilemap_rock_tunnel[] = INCBIN_U8("graphics/map_preview/rock_tunnel/tilemap.bin.smolTM");
static const u16 sPal_rock_tunnel_base[] = INCBIN_U16("graphics/map_preview/rock_tunnel/tiles.gbapal");
static const u8 sTiles_pokemon_tower[] = INCBIN_U8("graphics/map_preview/pokemon_tower/tiles.4bpp.smol");
static const u8 sTilemap_pokemon_tower[] = INCBIN_U8("graphics/map_preview/pokemon_tower/tilemap.bin.smolTM");
static const u16 sPal_pokemon_tower_base[] = INCBIN_U16("graphics/map_preview/pokemon_tower/tiles.gbapal");
static const u8 sTiles_safari_zone[] = INCBIN_U8("graphics/map_preview/safari_zone/tiles.4bpp.smol");
static const u8 sTilemap_safari_zone[] = INCBIN_U8("graphics/map_preview/safari_zone/tilemap.bin.smolTM");
static const u16 sPal_safari_zone_base[] = INCBIN_U16("graphics/map_preview/safari_zone/tiles.gbapal");
static const u8 sTiles_seafoam_islands[] = INCBIN_U8("graphics/map_preview/seafoam_islands/tiles.4bpp.smol");
static const u8 sTilemap_seafoam_islands[] = INCBIN_U8("graphics/map_preview/seafoam_islands/tilemap.bin.smolTM");
static const u16 sPal_seafoam_islands_base[] = INCBIN_U16("graphics/map_preview/seafoam_islands/tiles.gbapal");
static const u8 sTiles_pokemon_mansion[] = INCBIN_U8("graphics/map_preview/pokemon_mansion/tiles.4bpp.smol");
static const u8 sTilemap_pokemon_mansion[] = INCBIN_U8("graphics/map_preview/pokemon_mansion/tilemap.bin.smolTM");
static const u16 sPal_pokemon_mansion_base[] = INCBIN_U16("graphics/map_preview/pokemon_mansion/tiles.gbapal");
static const u8 sTiles_rocket_hideout[] = INCBIN_U8("graphics/map_preview/rocket_hideout/tiles.4bpp.smol");
static const u8 sTilemap_rocket_hideout[] = INCBIN_U8("graphics/map_preview/rocket_hideout/tilemap.bin.smolTM");
static const u16 sPal_rocket_hideout_base[] = INCBIN_U16("graphics/map_preview/rocket_hideout/tiles.gbapal");
static const u8 sTiles_silph_co[] = INCBIN_U8("graphics/map_preview/silph_co/tiles.4bpp.smol");
static const u8 sTilemap_silph_co[] = INCBIN_U8("graphics/map_preview/silph_co/tilemap.bin.smolTM");
static const u16 sPal_silph_co_base[] = INCBIN_U16("graphics/map_preview/silph_co/tiles.gbapal");
static const u8 sTiles_victory_road[] = INCBIN_U8("graphics/map_preview/victory_road/tiles.4bpp.smol");
static const u8 sTilemap_victory_road[] = INCBIN_U8("graphics/map_preview/victory_road/tilemap.bin.smolTM");
static const u16 sPal_victory_road_base[] = INCBIN_U16("graphics/map_preview/victory_road/tiles.gbapal");
static const u8 sTiles_cerulean_cave[] = INCBIN_U8("graphics/map_preview/cerulean_cave/tiles.4bpp.smol");
static const u8 sTilemap_cerulean_cave[] = INCBIN_U8("graphics/map_preview/cerulean_cave/tilemap.bin.smolTM");
static const u16 sPal_cerulean_cave_base[] = INCBIN_U16("graphics/map_preview/cerulean_cave/tiles.gbapal");
static const u8 sTiles_power_plant[] = INCBIN_U8("graphics/map_preview/power_plant/tiles.4bpp.smol");
static const u8 sTilemap_power_plant[] = INCBIN_U8("graphics/map_preview/power_plant/tilemap.bin.smolTM");
static const u16 sPal_power_plant_base[] = INCBIN_U16("graphics/map_preview/power_plant/tiles.gbapal");
static const u8 sTiles_mt_ember[] = INCBIN_U8("graphics/map_preview/mt_ember/tiles.4bpp.smol");
static const u8 sTilemap_mt_ember[] = INCBIN_U8("graphics/map_preview/mt_ember/tilemap.bin.smolTM");
static const u16 sPal_mt_ember_base[] = INCBIN_U16("graphics/map_preview/mt_ember/tiles.gbapal");
static const u8 sTiles_monean_chamber[] = INCBIN_U8("graphics/map_preview/monean_chamber/tiles.4bpp.smol");
static const u8 sTilemap_monean_chamber[] = INCBIN_U8("graphics/map_preview/monean_chamber/tilemap.bin.smolTM");
static const u16 sPal_monean_chamber_base[] = INCBIN_U16("graphics/map_preview/monean_chamber/tiles.gbapal");
static const u8 sTiles_icefall_cave[] = INCBIN_U8("graphics/map_preview/icefall_cave/tiles.4bpp.smol");
static const u8 sTilemap_icefall_cave[] = INCBIN_U8("graphics/map_preview/icefall_cave/tilemap.bin.smolTM");
static const u16 sPal_icefall_cave_base[] = INCBIN_U16("graphics/map_preview/icefall_cave/tiles.gbapal");
static const u8 sTiles_lost_cave[] = INCBIN_U8("graphics/map_preview/lost_cave/tiles.4bpp.smol");
static const u8 sTilemap_lost_cave[] = INCBIN_U8("graphics/map_preview/lost_cave/tilemap.bin.smolTM");
static const u16 sPal_lost_cave_base[] = INCBIN_U16("graphics/map_preview/lost_cave/tiles.gbapal");
static const u8 sTiles_altering_cave[] = INCBIN_U8("graphics/map_preview/altering_cave/tiles.4bpp.smol");
static const u8 sTilemap_altering_cave[] = INCBIN_U8("graphics/map_preview/altering_cave/tilemap.bin.smolTM");
static const u16 sPal_altering_cave_base[] = INCBIN_U16("graphics/map_preview/altering_cave/tiles.gbapal");

static const u16 sPal_mt_ember_ice[] = INCBIN_U16("graphics/map_preview/mt_ember/ice.gbapal");
static const u16 sPal_mt_ember_volcano[] = INCBIN_U16("graphics/map_preview/mt_ember/volcano.gbapal");
static const u16 sPal_seafoam_islands_deep[] = INCBIN_U16("graphics/map_preview/seafoam_islands/deep.gbapal");
static const u16 sPal_pokemon_tower_sky[] = INCBIN_U16("graphics/map_preview/pokemon_tower/sky.gbapal");
static const u16 sPal_rocket_hideout_aqua[] = INCBIN_U16("graphics/map_preview/rocket_hideout/aqua.gbapal");
static const u16 sPal_rocket_hideout_magma[] = INCBIN_U16("graphics/map_preview/rocket_hideout/magma.gbapal");

enum LocPic
{
    LPIC_NONE,
    LPIC_VIRIDIAN_FOREST,
    LPIC_BERRY_FOREST,
    LPIC_MT_MOON,
    LPIC_DIGLETTS_CAVE,
    LPIC_ROCK_TUNNEL,
    LPIC_POKEMON_TOWER,
    LPIC_POKEMON_TOWER_SKY,
    LPIC_SAFARI_ZONE,
    LPIC_SEAFOAM_ISLANDS,
    LPIC_SEAFOAM_DEEP,
    LPIC_POKEMON_MANSION,
    LPIC_ROCKET_HIDEOUT,
    LPIC_AQUA_HIDEOUT,
    LPIC_MAGMA_HIDEOUT,
    LPIC_SILPH_CO,
    LPIC_VICTORY_ROAD,
    LPIC_CERULEAN_CAVE,
    LPIC_POWER_PLANT,
    LPIC_MT_EMBER_ICE,
    LPIC_MT_EMBER_VOLCANO,
    LPIC_MONEAN_CHAMBER,
    LPIC_ICEFALL_CAVE,
    LPIC_LOST_CAVE,
    LPIC_ALTERING_CAVE,
    LPIC_COUNT
};

struct LocPicGfx
{
    const u8 *tiles;
    const u8 *tilemap;
    const u16 *pal;
};

static const struct LocPicGfx sPics[LPIC_COUNT] =
{
    [LPIC_VIRIDIAN_FOREST]  = PIC(viridian_forest, base),
    [LPIC_BERRY_FOREST]     = PIC(berry_forest, base),
    [LPIC_MT_MOON]          = PIC(mt_moon, base),
    [LPIC_DIGLETTS_CAVE]    = PIC(digletts_cave, base),
    [LPIC_ROCK_TUNNEL]      = PIC(rock_tunnel, base),
    [LPIC_POKEMON_TOWER]    = PIC(pokemon_tower, base),
    [LPIC_POKEMON_TOWER_SKY]= PIC(pokemon_tower, sky),
    [LPIC_SAFARI_ZONE]      = PIC(safari_zone, base),
    [LPIC_SEAFOAM_ISLANDS]  = PIC(seafoam_islands, base),
    [LPIC_SEAFOAM_DEEP]     = PIC(seafoam_islands, deep),
    [LPIC_POKEMON_MANSION]  = PIC(pokemon_mansion, base),
    [LPIC_ROCKET_HIDEOUT]   = PIC(rocket_hideout, base),
    [LPIC_AQUA_HIDEOUT]     = PIC(rocket_hideout, aqua),
    [LPIC_MAGMA_HIDEOUT]    = PIC(rocket_hideout, magma),
    [LPIC_SILPH_CO]         = PIC(silph_co, base),
    [LPIC_VICTORY_ROAD]     = PIC(victory_road, base),
    [LPIC_CERULEAN_CAVE]    = PIC(cerulean_cave, base),
    [LPIC_POWER_PLANT]      = PIC(power_plant, base),
    [LPIC_MT_EMBER_ICE]     = PIC(mt_ember, ice),
    [LPIC_MT_EMBER_VOLCANO] = PIC(mt_ember, volcano),
    [LPIC_MONEAN_CHAMBER]   = PIC(monean_chamber, base),
    [LPIC_ICEFALL_CAVE]     = PIC(icefall_cave, base),
    [LPIC_LOST_CAVE]        = PIC(lost_cave, base),
    [LPIC_ALTERING_CAVE]    = PIC(altering_cave, base),
};

// Region map sections that get a picture.
static const u8 sSectionPics[MAPSEC_COUNT] =
{
    // Kanto
    [MAPSEC_VIRIDIAN_FOREST] = LPIC_VIRIDIAN_FOREST,
    [MAPSEC_MT_MOON] = LPIC_MT_MOON,
    [MAPSEC_DIGLETTS_CAVE] = LPIC_DIGLETTS_CAVE,
    [MAPSEC_ROCK_TUNNEL] = LPIC_ROCK_TUNNEL,
    [MAPSEC_SAFARI_ZONE] = LPIC_SAFARI_ZONE,
    [MAPSEC_SEAFOAM_ISLANDS] = LPIC_SEAFOAM_ISLANDS,
    [MAPSEC_ROCKET_HIDEOUT_HNS] = LPIC_ROCKET_HIDEOUT,
    [MAPSEC_VICTORY_ROAD_HNS] = LPIC_VICTORY_ROAD,
    [MAPSEC_CERULEAN_CAVE] = LPIC_CERULEAN_CAVE,
    [MAPSEC_POWER_PLANT] = LPIC_POWER_PLANT,
    // Johto
    [MAPSEC_UNION_CAVE] = LPIC_MT_MOON,
    [MAPSEC_DARK_CAVE] = LPIC_ROCK_TUNNEL,
    [MAPSEC_CLIFF_CAVE] = LPIC_ICEFALL_CAVE,
    [MAPSEC_MT_MORTAR] = LPIC_DIGLETTS_CAVE,
    [MAPSEC_SLOWPOKE_WELL] = LPIC_LOST_CAVE,
    [MAPSEC_TOHJO_FALLS] = LPIC_ALTERING_CAVE,
    [MAPSEC_WHIRL_ISLANDS] = LPIC_SEAFOAM_ISLANDS,
    [MAPSEC_ICE_PATH] = LPIC_MT_EMBER_ICE,
    [MAPSEC_DRAGONS_DEN] = LPIC_CERULEAN_CAVE,
    [MAPSEC_MT_SILVER] = LPIC_ICEFALL_CAVE,
    [MAPSEC_ILEX_FOREST] = LPIC_VIRIDIAN_FOREST,
    [MAPSEC_BURNED_TOWER] = LPIC_POKEMON_MANSION,
    [MAPSEC_SPROUT_TOWER] = LPIC_POKEMON_TOWER,
    [MAPSEC_TIN_TOWER] = LPIC_POKEMON_TOWER,
    [MAPSEC_EMBEDDED_TOWER] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_RUINS_OF_ALPH] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_OLIVINE_LIGHTHOUSE] = LPIC_SILPH_CO,
    // Hoenn
    [MAPSEC_GRANITE_CAVE] = LPIC_ROCK_TUNNEL,
    [MAPSEC_RUSTURF_TUNNEL] = LPIC_DIGLETTS_CAVE,
    [MAPSEC_FIERY_PATH] = LPIC_MT_EMBER_VOLCANO,
    [MAPSEC_MT_CHIMNEY] = LPIC_MT_EMBER_VOLCANO,
    [MAPSEC_SCORCHED_SLAB] = LPIC_MT_EMBER_VOLCANO,
    [MAPSEC_JAGGED_PASS] = LPIC_MT_MOON,
    [MAPSEC_METEOR_FALLS] = LPIC_MT_MOON,
    [MAPSEC_ARTISAN_CAVE] = LPIC_LOST_CAVE,
    [MAPSEC_ALTERING_CAVE] = LPIC_ALTERING_CAVE,
    [MAPSEC_TERRA_CAVE] = LPIC_ALTERING_CAVE,
    [MAPSEC_ISLAND_CAVE] = LPIC_LOST_CAVE,
    [MAPSEC_MARINE_CAVE] = LPIC_SEAFOAM_ISLANDS,
    [MAPSEC_SHOAL_CAVE] = LPIC_SEAFOAM_ISLANDS,
    [MAPSEC_SEAFLOOR_CAVERN] = LPIC_SEAFOAM_DEEP,
    [MAPSEC_CAVE_OF_ORIGIN] = LPIC_LOST_CAVE,
    [MAPSEC_SEALED_CHAMBER] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_DESERT_UNDERPASS] = LPIC_DIGLETTS_CAVE,
    [MAPSEC_DESERT_RUINS] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_ANCIENT_TOMB] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_MIRAGE_TOWER] = LPIC_MONEAN_CHAMBER,
    [MAPSEC_SKY_PILLAR] = LPIC_POKEMON_TOWER_SKY,
    [MAPSEC_MT_PYRE] = LPIC_POKEMON_TOWER,
    [MAPSEC_NAVEL_ROCK] = LPIC_POKEMON_TOWER_SKY,
    [MAPSEC_VICTORY_ROAD] = LPIC_VICTORY_ROAD,
    [MAPSEC_PETALBURG_WOODS] = LPIC_BERRY_FOREST,
    [MAPSEC_AQUA_HIDEOUT] = LPIC_AQUA_HIDEOUT,
    [MAPSEC_MAGMA_HIDEOUT] = LPIC_MAGMA_HIDEOUT,
    [MAPSEC_NEW_MAUVILLE] = LPIC_POWER_PLANT,
    // Hisui
    [MAPSEC_SNOWSWEPT_CAVERN] = LPIC_MT_EMBER_ICE,
    [MAPSEC_SINJOH_RUINS] = LPIC_MONEAN_CHAMBER,
};

// Maps that share a region map section with a town (generated).
struct LocPreviewMap
{
    u8 mapGroup;
    u8 mapNum;
    u16 key;
    u8 pic;
    const u8 *tabText;
};

#include "data/location_preview_maps.h"

#define KEY_NONE 0xFFFF

static const struct LocPicGfx *GetPreviewForMap(u8 mapGroup, u8 mapNum, u16 *key, const u8 **tabText)
{
    u32 i;
    mapsec_u16_t section;
    u8 pic;

    *tabText = NULL;
    for (i = 0; i < ARRAY_COUNT(sLocPreviewMaps); i++)
    {
        if (sLocPreviewMaps[i].mapGroup == mapGroup && sLocPreviewMaps[i].mapNum == mapNum)
        {
            *key = sLocPreviewMaps[i].key;
            *tabText = sLocPreviewMaps[i].tabText;
            return &sPics[sLocPreviewMaps[i].pic];
        }
    }
    section = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId;
    if (section == MAPSEC_NONE || section >= MAPSEC_COUNT)
    {
        *key = KEY_NONE;
        return NULL;
    }
    *key = section;
    pic = sSectionPics[section];
    return pic == LPIC_NONE ? NULL : &sPics[pic];
}

#define HOLD_FRAMES   100
#define SKIP_AFTER    30

static EWRAM_DATA bool8 sSkipNextPreview = FALSE;
static EWRAM_DATA u16 sHoldTimer = 0;
static EWRAM_DATA const struct LocPicGfx *sCurPic = NULL;
static EWRAM_DATA const u8 *sCurTabText = NULL;
static EWRAM_DATA u8 *sTilemapBuf = NULL;
static EWRAM_DATA u8 sWindowId = 0;

static const struct BgTemplate sPreviewBg[1] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    }
};

static const struct WindowTemplate sPreviewWindows[] =
{
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 13,
        .height = 2,
        .paletteNum = 14,
        .baseBlock = 0x1C2,
    },
    DUMMY_WIN_TEMPLATE
};

static void CB2_LocationPreview(void);
static void VBlankCB_LocationPreview(void);

bool8 LocationPreview_TryStart(void)
{
    u16 destKey, prevKey;
    const u8 *tabText, *unused;
    const struct LocPicGfx *pic;

    if (sSkipNextPreview)
    {
        sSkipNextPreview = FALSE;
        return FALSE;
    }
    pic = GetPreviewForMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, &destKey, &tabText);
    if (pic == NULL)
        return FALSE;
    GetPreviewForMap(gLastUsedWarp.mapGroup, gLastUsedWarp.mapNum, &prevKey, &unused);
    if (prevKey == destKey)
        return FALSE; // moving between floors of the same place

    sCurPic = pic;
    sCurTabText = tabText;
    if (tabText == NULL)
        GetMapName(gStringVar4, Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum)->regionMapSectionId, 0);
    else
        StringCopy(gStringVar4, tabText);
    gMain.state = 0;
    SetMainCallback2(CB2_LocationPreview);
    return TRUE;
}

static void VBlankCB_LocationPreview(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_LocationPreview(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        ScanlineEffect_Stop();
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_WININ, 0);
        SetGpuReg(REG_OFFSET_WINOUT, 0);
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        gMain.state++;
        break;
    case 2:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sPreviewBg, ARRAY_COUNT(sPreviewBg));
        sTilemapBuf = Alloc(BG_SCREEN_SIZE);
        SetBgTilemapBuffer(0, sTilemapBuf);
        ResetTempTileDataBuffers();
        DecompressAndCopyTileDataToVram(0, sCurPic->tiles, 0, 0, 0);
        gMain.state++;
        break;
    case 3:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        CopyToBgTilemapBuffer(0, sCurPic->tilemap, 0, 0);
        LoadPalette(sCurPic->pal, BG_PLTT_ID(13), 2 * PLTT_SIZE_4BPP);
        CopyBgTilemapBufferToVram(0);
        gMain.state++;
        break;
    case 4:
    {
        static const u8 sColors[3] = { TEXT_COLOR_WHITE, TEXT_COLOR_RED, TEXT_COLOR_LIGHT_GRAY };
        u32 x;

        InitWindows(sPreviewWindows);
        sWindowId = 0;
        FillWindowPixelBuffer(sWindowId, PIXEL_FILL(1));
        PutWindowTilemap(sWindowId);
        x = 104 - GetStringWidth(FONT_NORMAL, gStringVar4, 0);
        AddTextPrinterParameterized4(sWindowId, FONT_NORMAL, x / 2, 2, 0, 0, sColors, TEXT_SKIP_DRAW, gStringVar4);
        CopyWindowToVram(sWindowId, COPYWIN_FULL);
        gMain.state++;
        break;
    }
    case 5:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        ShowBg(0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_BG0_ON);
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        sHoldTimer = 0;
        SetVBlankCallback(VBlankCB_LocationPreview);
        gMain.state++;
        break;
    case 6: // fading in, then hold (A/B skips)
        if (gPaletteFade.active)
            break;
        sHoldTimer++;
        if (sHoldTimer >= HOLD_FRAMES || (sHoldTimer >= SKIP_AFTER && (gMain.newKeys & (A_BUTTON | B_BUTTON))))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gMain.state++;
        }
        break;
    case 7:
        if (gPaletteFade.active)
            break;
        SetVBlankHBlankCallbacksToNull();
        FreeAllWindowBuffers();
        Free(sTilemapBuf);
        sTilemapBuf = NULL;
        ResetBgsAndClearDma3BusyFlags(0);
        gMain.state = 0;
        sSkipNextPreview = TRUE;
        CB2_LoadMap();
        return;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

#else

bool8 LocationPreview_TryStart(void)
{
    return FALSE;
}

#endif // IS_HNS
