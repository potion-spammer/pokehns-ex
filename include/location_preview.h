#ifndef GUARD_LOCATION_PREVIEW_H
#define GUARD_LOCATION_PREVIEW_H

// Heart & Soul: full-screen picture shown when entering certain dungeons,
// towers and big buildings. Returns TRUE if a preview screen was started
// (it hands control back to CB2_LoadMap when done).
bool8 LocationPreview_TryStart(void);

#endif // GUARD_LOCATION_PREVIEW_H
