#define ADDRESS_02015744 0x02015744
#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
typedef void (*ClearStateBytes)(void *, u32);
struct WorkSubregion {
    u8 unknown_000[2];
    u8 field_002;
    u8 unknown_003;
    u16 field_004;
    u16 field_006;
};


/* Field meanings are unresolved; preserve the original widths and write order. */
void InitializeBattleWorkSubregion(void) __asm__("CoreConsumer_000C7214");
void InitializeBattleWorkSubregion(void)
{
    struct WorkSubregion *region = (struct WorkSubregion *)ADDRESS_02015744;
    (*(ClearStateBytes *)ADDRESS_0836D4B8)(region, 144);
    region->field_002 = 0;
    region->field_004 = 216;
    region->field_006 = 152;
}
