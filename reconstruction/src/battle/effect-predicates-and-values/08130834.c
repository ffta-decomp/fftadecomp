/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
extern u8 ReadSaveByte(u16 index);
extern u8 UnitField27HasBit15(const void *unit);
extern u8 UnitField27HasBit14(const void *unit);

/* Declaration-only target binding from the original direct BL; no helper body. */

/* Save byte 13 gates the two observed unit-status predicates. */
u32 UnitPassesSaveGatedStatusPair(const void *unit)
{
    if (ReadSaveByte(13) && UnitField27HasBit15(unit) && UnitField27HasBit14(unit))
        return 1;
    return 0;
}
