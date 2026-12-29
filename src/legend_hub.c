#include "global.h"
#include "legend_hub.h"
#include "event_data.h"
#include "pokedex.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/species.h"
#include "constants/items.h"
#include "item.h"

#if IS_HNS

struct LegendEntry
{
    u16 species;
    u8 generation;
};

static const struct LegendEntry sLegends[] =
{
    { SPECIES_UXIE, 4 },
    { SPECIES_MESPRIT, 4 },
    { SPECIES_AZELF, 4 },
    { SPECIES_DIALGA, 4 },
    { SPECIES_PALKIA, 4 },
    { SPECIES_HEATRAN, 4 },
    { SPECIES_GIRATINA, 4 },
    { SPECIES_CRESSELIA, 4 },
    { SPECIES_MANAPHY, 4 },
    { SPECIES_DARKRAI, 4 },
    { SPECIES_SHAYMIN, 4 },
    { SPECIES_ARCEUS, 4 },
    { SPECIES_VICTINI, 5 },
    { SPECIES_COBALION, 5 },
    { SPECIES_TERRAKION, 5 },
    { SPECIES_VIRIZION, 5 },
    { SPECIES_TORNADUS, 5 },
    { SPECIES_THUNDURUS, 5 },
    { SPECIES_RESHIRAM, 5 },
    { SPECIES_ZEKROM, 5 },
    { SPECIES_LANDORUS, 5 },
    { SPECIES_KYUREM, 5 },
    { SPECIES_KELDEO, 5 },
    { SPECIES_MELOETTA, 5 },
    { SPECIES_GENESECT, 5 },
    { SPECIES_XERNEAS, 6 },
    { SPECIES_YVELTAL, 6 },
    { SPECIES_ZYGARDE, 6 },
    { SPECIES_DIANCIE, 6 },
    { SPECIES_HOOPA, 6 },
    { SPECIES_VOLCANION, 6 },
    { SPECIES_TYPE_NULL, 7 },
    { SPECIES_COSMOG, 7 },
    { SPECIES_SOLGALEO, 7 },
    { SPECIES_LUNALA, 7 },
    { SPECIES_NECROZMA, 7 },
    { SPECIES_MAGEARNA, 7 },
    { SPECIES_MARSHADOW, 7 },
    { SPECIES_ZERAORA, 7 },
    { SPECIES_MELTAN, 7 },
    { SPECIES_NIHILEGO, 7 },
    { SPECIES_BUZZWOLE, 7 },
    { SPECIES_PHEROMOSA, 7 },
    { SPECIES_XURKITREE, 7 },
    { SPECIES_CELESTEELA, 7 },
    { SPECIES_KARTANA, 7 },
    { SPECIES_GUZZLORD, 7 },
    { SPECIES_POIPOLE, 7 },
    { SPECIES_STAKATAKA, 7 },
    { SPECIES_BLACEPHALON, 7 },
    { SPECIES_ZACIAN, 8 },
    { SPECIES_ZAMAZENTA, 8 },
    { SPECIES_ETERNATUS, 8 },
    { SPECIES_KUBFU, 8 },
    { SPECIES_ZARUDE, 8 },
    { SPECIES_GLASTRIER, 8 },
    { SPECIES_SPECTRIER, 8 },
    { SPECIES_CALYREX, 8 },
    { SPECIES_ENAMORUS, 8 },
    { SPECIES_ARTICUNO_GALAR, 8 },
    { SPECIES_ZAPDOS_GALAR, 8 },
    { SPECIES_MOLTRES_GALAR, 8 },
    { SPECIES_WO_CHIEN, 9 },
    { SPECIES_CHIEN_PAO, 9 },
    { SPECIES_TING_LU, 9 },
    { SPECIES_CHI_YU, 9 },
    { SPECIES_KORAIDON, 9 },
    { SPECIES_MIRAIDON, 9 },
    { SPECIES_OKIDOGI, 9 },
    { SPECIES_MUNKIDORI, 9 },
    { SPECIES_FEZANDIPITI, 9 },
    { SPECIES_OGERPON, 9 },
    { SPECIES_TERAPAGOS, 9 },
    { SPECIES_PECHARUNT, 9 },
    { SPECIES_GREAT_TUSK, 9 },
    { SPECIES_SCREAM_TAIL, 9 },
    { SPECIES_BRUTE_BONNET, 9 },
    { SPECIES_FLUTTER_MANE, 9 },
    { SPECIES_SLITHER_WING, 9 },
    { SPECIES_SANDY_SHOCKS, 9 },
    { SPECIES_ROARING_MOON, 9 },
    { SPECIES_WALKING_WAKE, 9 },
    { SPECIES_GOUGING_FIRE, 9 },
    { SPECIES_RAGING_BOLT, 9 },
    { SPECIES_IRON_TREADS, 9 },
    { SPECIES_IRON_BUNDLE, 9 },
    { SPECIES_IRON_HANDS, 9 },
    { SPECIES_IRON_JUGULIS, 9 },
    { SPECIES_IRON_MOTH, 9 },
    { SPECIES_IRON_THORNS, 9 },
    { SPECIES_IRON_VALIANT, 9 },
    { SPECIES_IRON_LEAVES, 9 },
    { SPECIES_IRON_BOULDER, 9 },
    { SPECIES_IRON_CROWN, 9 },
};

// Generation -> the flag set when its region is cleared again: GEN 4/5/6 at tier 2 (JOHTO/KANTO/HOENN),
// GEN 7/8/9 at tier 3 (JOHTO/KANTO/HOENN).
static u16 GetGenUnlockFlag(u32 generation)
{
    switch (generation)
    {
    case 4: return FLAG_TIER2_CLEAR_JOHTO;
    case 5: return FLAG_TIER2_CLEAR_KANTO;
    case 6: return FLAG_TIER2_CLEAR_HOENN;
    case 7: return FLAG_TIER3_CLEAR_JOHTO;
    case 8: return FLAG_TIER3_CLEAR_KANTO;
    case 9: return FLAG_TIER3_CLEAR_HOENN;
    }
    return 0;
}

// Items the KEEPER hands over once the matching legend is in the POKeDEX as caught. One flag per row.
static const struct { u16 species; u16 item; } sGifts[] =
{
    { SPECIES_KYUREM, ITEM_DNA_SPLICERS },
    { SPECIES_NECROZMA, ITEM_N_SOLARIZER },
    { SPECIES_NECROZMA, ITEM_N_LUNARIZER },
    { SPECIES_CALYREX, ITEM_REINS_OF_UNITY },
    { SPECIES_ZYGARDE, ITEM_ZYGARDE_CUBE },
    { SPECIES_HOOPA, ITEM_PRISON_BOTTLE },
    { SPECIES_SHAYMIN, ITEM_GRACIDEA },
    { SPECIES_TORNADUS, ITEM_REVEAL_GLASS },
    { SPECIES_ZACIAN, ITEM_RUSTED_SWORD },
    { SPECIES_ZAMAZENTA, ITEM_RUSTED_SHIELD },
    { SPECIES_DIANCIE, ITEM_DIANCITE },
    { SPECIES_GENESECT, ITEM_SHOCK_DRIVE },
    { SPECIES_GENESECT, ITEM_BURN_DRIVE },
    { SPECIES_GENESECT, ITEM_CHILL_DRIVE },
    { SPECIES_GENESECT, ITEM_DOUSE_DRIVE },
    { SPECIES_DIALGA, ITEM_ADAMANT_ORB },
    { SPECIES_DIALGA, ITEM_ADAMANT_CRYSTAL },
    { SPECIES_PALKIA, ITEM_LUSTROUS_ORB },
    { SPECIES_PALKIA, ITEM_LUSTROUS_GLOBE },
    { SPECIES_GIRATINA, ITEM_GRISEOUS_ORB },
    { SPECIES_GIRATINA, ITEM_GRISEOUS_CORE },
    { SPECIES_TYPE_NULL, ITEM_FIRE_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_WATER_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_ELECTRIC_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_GRASS_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_ICE_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_FIGHTING_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_POISON_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_GROUND_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_FLYING_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_PSYCHIC_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_BUG_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_ROCK_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_GHOST_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_DRAGON_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_DARK_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_STEEL_MEMORY },
    { SPECIES_TYPE_NULL, ITEM_FAIRY_MEMORY },
    { SPECIES_MILCERY, ITEM_STRAWBERRY_SWEET },
    { SPECIES_MILCERY, ITEM_BERRY_SWEET },
    { SPECIES_MILCERY, ITEM_LOVE_SWEET },
    { SPECIES_MILCERY, ITEM_STAR_SWEET },
    { SPECIES_MILCERY, ITEM_CLOVER_SWEET },
    { SPECIES_MILCERY, ITEM_FLOWER_SWEET },
    { SPECIES_MILCERY, ITEM_RIBBON_SWEET },
    { SPECIES_KUBFU, ITEM_SCROLL_OF_DARKNESS },
    { SPECIES_KUBFU, ITEM_SCROLL_OF_WATERS },
};

void LegendHub_IsGenUnlocked(void)
{
    u16 flag = GetGenUnlockFlag(VarGet(VAR_0x8004));

    gSpecialVar_Result = (flag != 0 && FlagGet(flag));
}

// Next legend of the generation that is not in the player's POKeDEX as caught, starting at the cursor and wrapping.
void LegendHub_NextUncaught(void)
{
    u32 generation = VarGet(VAR_0x8004);
    u32 cursor = VarGet(VAR_0x8005);
    u32 i, idx;

    gSpecialVar_Result = SPECIES_NONE;
    for (i = 0; i < ARRAY_COUNT(sLegends); i++)
    {
        idx = (cursor + i) % ARRAY_COUNT(sLegends);
        if (sLegends[idx].generation != generation)
            continue;
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(sLegends[idx].species), FLAG_GET_CAUGHT))
            continue;
        gSpecialVar_Result = sLegends[idx].species;
        VarSet(VAR_0x8005, idx + 1);
        VarSet(VAR_0x8007, generation <= 6 ? 85 : 100);
        return;
    }
}

void LegendHub_PrepareBattle(void)
{
    CreateScriptedWildMon(VarGet(VAR_0x8006), VarGet(VAR_0x8007), ITEM_NONE);
}

// Gives every gift whose legend is caught and which has not been handed out yet. Result = number of items given.
void LegendHub_GiveCaughtGifts(void)
{
    u32 i, given = 0;

    for (i = 0; i < ARRAY_COUNT(sGifts); i++)
    {
        u16 flag = FLAG_LEGEND_GIFT_BASE + i;

        if (FlagGet(flag))
            continue;
        if (!GetSetPokedexFlag(SpeciesToNationalPokedexNum(sGifts[i].species), FLAG_GET_CAUGHT))
            continue;
        if (!CheckBagHasSpace(sGifts[i].item, 1))
            continue;
        AddBagItem(sGifts[i].item, 1);
        FlagSet(flag);
        given++;
    }
    gSpecialVar_Result = given;
}

void LegendHub_HasCaught(void)
{
    gSpecialVar_Result = GetSetPokedexFlag(SpeciesToNationalPokedexNum(VarGet(VAR_0x8004)), FLAG_GET_CAUGHT);
}

#endif // IS_HNS
