#ifndef GUARD_TOURISTS_H
#define GUARD_TOURISTS_H

// Town Crowds: visitors from the other regions who fill every town once the regions are connected.
void TouristOnTransition(void);
void TouristPrepareTalk(void);
void TouristBufferMon(void);
void TouristStartBattle(void);
void TouristAfterBattle(void);

// Scaling of a visitor's team to the player's party (used while the battle team is built).
s32 TouristGetLevelDelta(u16 trainerId);
s32 ReplayGetLevelDelta(u16 trainerId);
u16 TouristFitSpecies(u16 species, u32 level);
void TouristFixMoveset(struct Pokemon *mon);

#endif // GUARD_TOURISTS_H
