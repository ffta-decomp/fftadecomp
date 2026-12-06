#include "ffta/unsigned_types.h"
#define ADDRESS_03002F60 0x03002f60
#define ADDRESS_03002F58 0x03002f58

/* Access the active IWRAM OAM bank. */
void SetOamBank32Index(u32 next_index)
{
    register volatile u32 *indices __asm__("r2") = (volatile u32 *)ADDRESS_03002F60;
    u8 bank;
    /* Keep the retail base-load order before the volatile bank read. */
    __asm__ volatile ("" : "+r" (indices));
    bank = *(volatile u8 *)ADDRESS_03002F58;
    indices[bank] = next_index;
}
