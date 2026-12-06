#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct { u8 before_slots[0x1f3c]; u16 slots[20]; } SavedInventoryView;
typedef char SavedSlotsOffset[((u32)&((SavedInventoryView*)0)->slots==0x1f3c)?1:-1];
extern SavedInventoryView gSaveData;
extern u32 NextRandom15(void);
extern s32 SignedModulo(s32 dividend, s32 divisor);
extern void ClearSavedInventorySlot(u32 slot);
extern void CompactPendingHalfwordRecords(void);
