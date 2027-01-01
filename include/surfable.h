#ifndef GUARD_SURFABLE_H
#define GUARD_SURFABLE_H

bool8 IsSurfMonRideable(void);
void TintDiveGroupBlue(void);
void SetDiveRiderActive(bool8 active);
u16 RoamerSurfIndex(u16 species);
void RoamerSurfCreate(struct ObjectEvent *obj, u16 idx, bool8 shiny, u8 *ids);
void RoamerSurfDestroy(u8 *ids);

#endif // GUARD_SURFABLE_H
