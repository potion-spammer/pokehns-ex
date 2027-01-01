#ifndef GUARD_FARAWAY_ROAM_H
#define GUARD_FARAWAY_ROAM_H

struct ObjectEvent;

void FarawayRoamersSetup(void);
void FarawayRoamerTalk(void);
void FarawayRoamerSync(struct ObjectEvent *obj);
bool8 FarawayRoamerMayCross(u8 localId, u8 curElevation, s16 x, s16 y);

#endif // GUARD_FARAWAY_ROAM_H
