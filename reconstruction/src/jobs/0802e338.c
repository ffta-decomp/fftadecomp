/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct ContentRecord {void *unit; u8 gap[44]; u32 flags;};
struct MissionState {u8 gap[0x3c32];u8 count;u8 alignment;u16 entries[0];};
struct Selection {u8 gap[6];u8 selected;};
extern struct ContentRecord *GetContentContextPointerAt4(void);
extern void *GetContentConsumerContext(void);
extern u8 GetGameFlag(u32);
extern void *FindContentEntryWithUnitFlag12(void *);
extern u8 UnitField27HasBit15(void *);
extern u8 Predicate8260(void *);
extern int CheckContextUnit(void *,void *);
extern u8 CheckOption(int);
extern struct Selection *gSelectionSlot_0200F444;



extern struct MissionState gMission;

u32 GetPolicyAllowedSelection(void)
{
    struct ContentRecord *record = GetContentContextPointerAt4();
    int index;
    int count;
    u16 *entry;
    struct MissionState *mission;
    if (!GetGameFlag(0x207)) goto unavailable;
    index = 0;
    mission = &gMission;
    if (index < mission->count) {
        count = mission->count;
        entry = mission->entries;
        do {
            switch (*entry) {
            case 0: break;
            case 83: goto unavailable;
            }
            entry++;
            index++;
        } while (index < count);
    }
    if (!FindContentEntryWithUnitFlag12(GetContentConsumerContext())) goto unavailable;
    if (UnitField27HasBit15(record->unit)) goto unavailable;
    if (Predicate8260(record->unit)) goto unavailable;
    if (record->flags & 0x8000) goto unavailable;
    if (CheckContextUnit(GetContentConsumerContext(),record->unit)) goto unavailable;
    if (CheckOption(1)) goto unavailable;
    return gSelectionSlot_0200F444->selected;
unavailable:
    return 0;
}
