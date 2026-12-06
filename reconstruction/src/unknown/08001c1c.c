#include "ffta/unsigned_types.h"
#define ADDRESS_03002C50 0x03002c50
#define ADDRESS_03000028 0x03000028

/* Access the active IWRAM OAM bank. */
void SetOamBank48Index(u32 next_index)
{
    register volatile u32 *indices __asm__("r2") = (volatile u32 *)ADDRESS_03002C50;
    u8 bank;
    /* Keep the retail base-load order before the volatile bank read. */
    __asm__ volatile ("" : "+r" (indices));
    bank = *(volatile u8 *)ADDRESS_03000028;
    indices[bank] = next_index;
}
