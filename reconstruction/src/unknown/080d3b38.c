#include "ffta/unsigned_types.h"
struct RecordFlags {
    u8 unknown_before_04[4];
    u16 flags;
};
extern struct RecordFlags *GetRecordIdentity(void *record);


u32 HasRecordFlagBitThree(void *record) __asm__("CoreContinuation_000D3B38");
u32 HasRecordFlagBitThree(void *record)
{
    struct RecordFlags *fields = GetRecordIdentity(record);
    if ((fields->flags & 8) != 0)
        return 1;
    return 0;
}
