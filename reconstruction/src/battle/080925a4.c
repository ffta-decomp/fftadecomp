/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
extern u32 GetGameFlag(u16);
extern u32 UnitStateEAHasBit3(const u8 *);
extern u32 UnitStateEBHasBit7(const u8 *);
extern u32 UnitStateEBHasBit6(const u8 *);


u32 UnitPassesSideFlagRule(const u8 *unit)
{
    if (((u8)GetGameFlag(3) && (u8)GetGameFlag(4)) || (u8)UnitStateEAHasBit3(unit))
        return 0;
    if ((u8)GetGameFlag(3) || (u8)GetGameFlag(4)) {
        if ((u8)GetGameFlag(4)==1 && !(u8)GetGameFlag(3)) {
            if ((u8)UnitStateEBHasBit7(unit))
                return 0;
        } else if (!(u8)GetGameFlag(4) && (u8)GetGameFlag(3)==1) {
            if ((u8)UnitStateEBHasBit6(unit))
                return 0;
        }
    }
    return 1;
}
