/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct Unit { u8 unknown00[24]; u16 field19; };
typedef char AssertField19[((u32)&((struct Unit *)0)->field19==24)?1:-1];
extern u8 TestE86(const void *unit);

extern u8 TestE97(const void *unit);

extern u8 TestEA7(const void *unit);

extern u8 TestEB2(const void *unit);

extern u8 TestEC1(const void *unit);


/* Retain both E9 bit7 calls: the original has two distinct read sites. */
u32 UnitPassesEffectStateGates(const struct Unit *unit)
{
    if (unit->field19 == 0 ||
        (u8)TestE86(unit) != 0 ||
        (u8)TestE97(unit) != 0 ||
        (u8)TestE97(unit) != 0 ||
        (u8)TestEA7(unit) != 0 ||
        (u8)TestEB2(unit) != 0 ||
        (u8)TestEC1(unit) != 0)
        goto reject;
    return 1;
reject:
    return 0;
}
