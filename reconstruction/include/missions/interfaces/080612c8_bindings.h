#include "ffta/unsigned_types.h"
typedef signed int s32;
struct MissionInventoryRecord {
    u8 item_id;
    u8 reservation_flags;
    u16 mission_id;
};
typedef char MissionInventoryRecordSize[(sizeof(struct MissionInventoryRecord) == 4) ? 1 : -1];
typedef char MissionInventoryBindingOffset[((u32)&((struct MissionInventoryRecord*)0)->mission_id == 2) ? 1 : -1];
extern struct MissionInventoryRecord gMissionInventory[64];
extern void (*const gMissionInventoryClear)(u8 *, s32);
