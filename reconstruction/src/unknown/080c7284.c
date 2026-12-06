#define ADDRESS_02015738 0x02015738
#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
typedef void (*ClearStateBytes)(void *, u32);


/* These offsets and defaults are observed; their wider interpretation is unknown. */
void ResetBattleWorkRegionMode(void) __asm__("CoreFrontier_000C7284");
void ResetBattleWorkRegionMode(void)
{
    u8 *region = (u8 *)ADDRESS_02015738;
    (*(ClearStateBytes *)ADDRESS_0836D4B8)(region, 248);
    *(u16 *)(region + 176) = 1;
    region[172] = 7;
}
