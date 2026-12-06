/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
extern const u16 gU16Table_083937B2[];
extern u32 RetailCall_080c9540(u16);

u32 CollectFlagFilteredRecordIds(u32 *output)
{
    u32 count=0;
    const u16 *entry=gU16Table_083937B2;
    u32 *cursor=output;
    int remaining=5;
    do {
        if (*entry != 79 || (u8)RetailCall_080c9540(0x207)) {
            *cursor++ = *entry;
            count++;
        }
        entry++;
        remaining--;
    } while (remaining >= 0);
    return count;
}
