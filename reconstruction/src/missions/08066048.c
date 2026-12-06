#include "missions/interfaces/08066048_bindings.h"
void SelectGeneratedMissionRecord(u32 identifier) __asm__("RemainingCore48_00066048");
void SelectGeneratedMissionRecord(u32 identifier)
{
    int found = 0;
    int restore_flag = 0;
    struct Record *records;
    struct Record *record;
    int count;
    int index;
    u32 *copy_routine;
    records = AllocateBuffer(gContext->allocator,192);
    if (!GetGameFlag(54)) {
        restore_flag = 1;
        SetGameFlag(54,1);
    }
    count = FillRecords(records);
    if (restore_flag) SetGameFlag(54,0);
    record = records;
    index = 0;
    copy_routine = &gCopyRoutine;
    for (; index < count; index++,record++) {
        if (record->identifier == identifier) {
            found = 1;
            CopyTrampoline(&gContext->selection,record,16,*copy_routine);
            break;
        }
    }
    if (!found) {
        u32 *fallback_copy_address = &gCopyRoutine;
        /* The original defines the real copy-word address before preparing
           the destination, then reads the word for the fourth argument. */
        asm("" : "+l" (fallback_copy_address));
        CopyTrampoline(&gContext->selection,records,16,*fallback_copy_address);
    }
    FreeBuffer(gContext->allocator,records);
    gContext->selected = &gContext->selection;
}
