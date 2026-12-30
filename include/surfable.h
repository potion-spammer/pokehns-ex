#ifndef GUARD_SURFABLE_H
#define GUARD_SURFABLE_H

bool8 IsSurfMonRideable(void);
void TintDiveGroupBlue(void);
bool8 CanDiveWithSurfMon(void);
bool8 SurfMonIsTallForDive(void);
void CreateDiveMountSprite(struct ObjectEvent *playerObj);

#endif // GUARD_SURFABLE_H
