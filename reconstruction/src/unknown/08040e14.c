#include "ffta/unsigned_types.h"
extern void PrepareSelectionContents(u8*);
extern void DrawSelectionAtOffset(u8*,u32);


void RefreshSelectionAtCurrentOffset(u32 unused_owner,u8 *object) __asm__("CoreRegion_00040E14");
void RefreshSelectionAtCurrentOffset(u32 unused_owner,u8 *object)
{
    PrepareSelectionContents(object);
    DrawSelectionAtOffset(object,(u16)(*(u16*)(object+26)<<1));
}
