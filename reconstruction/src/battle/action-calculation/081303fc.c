/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
extern u32 RetailCall_080c7ea4(const u8 *,u32);
extern u32 RetailCall_0812f704(const u8 *,u32);
extern u32 RetailCall_08002804(void);
extern s32 RetailCall_08142950(s32,s32);


s32 CalculateRandomizedUnitValue(const u8 *unit)
{
    s16 base=RetailCall_080c7ea4(unit,22);
    s16 modifier=RetailCall_0812f704(unit,1);
    u32 random=RetailCall_08002804();
    s32 adjusted=(base+modifier)/16-5;
    s16 value=adjusted+RetailCall_08142950((s16)random,11);
    if (value<=0)
        value=1;
    return value;
}
