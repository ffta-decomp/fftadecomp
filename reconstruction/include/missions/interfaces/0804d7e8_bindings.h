#include "ffta/unsigned_types.h"
typedef struct {
    u8 identity;
    u8 flags;
    u16 mission_link;
} MissionInventoryRecord;
typedef char MissionRecordSize[(sizeof(MissionInventoryRecord)==4)?1:-1];
typedef char MissionLinkOffset[((u32)&((MissionInventoryRecord*)0)->mission_link==2)?1:-1];
extern MissionInventoryRecord *GetSelectedMissionRecord(void);
extern void *AllocateInventoryScratch(u32 byte_length);
extern void CompactSaveRecordsAndDispatch(void *context);
extern void FreeInventoryScratch(void *allocation);
extern void RefreshInventoryList(u32 mode);
