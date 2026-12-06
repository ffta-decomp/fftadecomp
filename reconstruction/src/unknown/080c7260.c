#define ADDRESS_02015738 0x02015738
#define ADDRESS_0836D4B8 0x0836d4b8

#include "ffta/unsigned_types.h"
typedef void (*ClearStateBytes)(void *, u32);


/* The caller owns the configuration guard; retain this complete reset order. */
void ResetBattleActivationWorkRegion(void) __asm__("CoreConsumer_000C7260");
void ResetBattleActivationWorkRegion(void)
{
    u8 *region = (u8 *)ADDRESS_02015738;
    (*(ClearStateBytes *)ADDRESS_0836D4B8)(region, 248);
    *(u16 *)(region + 176) = 1;
}
