#define ADDRESS_03000020 0x03000020
#define ADDRESS_03000028 0x03000028
typedef unsigned char u8;
typedef unsigned int u32;

/* Read the active 128-entry OAM bank's next free slot. */
u32 GetOamBank128Index(void)
{
    register volatile u32 *indices __asm__("r1") = (volatile u32 *)ADDRESS_03000020;
    u8 bank;
    /* Keep the retail base-load order before the volatile bank read. */
    __asm__ volatile ("" : "+r" (indices));
    bank = *(volatile u8 *)ADDRESS_03000028;
    return indices[bank];
}
