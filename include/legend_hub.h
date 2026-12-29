#ifndef GUARD_LEGEND_HUB_H
#define GUARD_LEGEND_HUB_H

// The Keeper of the Legends (SINJOH RUINS temple) lets the player face every legendary, mythical, ULTRA BEAST and
// paradox POKeMON of GEN 4-9. A generation opens once its region has been cleared again at the matching tier.
void LegendHub_IsGenUnlocked(void);   // special: VAR_0x8004 = generation (4-9) -> VAR_RESULT
void LegendHub_NextUncaught(void);    // special: VAR_0x8004 = generation, VAR_0x8005 = cursor -> VAR_RESULT species (0 = none), VAR_0x8007 = level
void LegendHub_PrepareBattle(void);
void LegendHub_GiveCaughtGifts(void);
void LegendHub_HasCaught(void);   // special: VAR_0x8006 = species, VAR_0x8007 = level

#endif // GUARD_LEGEND_HUB_H
