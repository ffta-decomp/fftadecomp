#include "ffta/unsigned_types.h"
typedef signed short s16;
extern void ReadSceneSelectionPair(u8 *,u8 *);
extern void ApplyScenePaletteBank(s16,const u8 *);
extern u32 ReadSceneSelectionIndex(s16);
extern void ApplySceneSelectionIndex(u16);
extern u8 gScenePaletteBuffer[];

void RefreshScenePaletteSelection(void)
{
    u8 selection[2];
    ReadSceneSelectionPair(&selection[0],&selection[1]);
    ApplyScenePaletteBank(-1,gScenePaletteBuffer+((u32)selection[0]<<5));
    ApplySceneSelectionIndex((u8)ReadSceneSelectionIndex(-1));
}
