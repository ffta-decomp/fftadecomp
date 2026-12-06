typedef unsigned char u8;
typedef unsigned int u32;
/* Custom audio ABI: R1 state, R3 guarded byte, R0/R1/IP preserved by
 * the original helper. Its real R2 cursor update and flags are clobbers.
 * Explicit eight-byte call/return islands remain mixed, not pure C. */
__attribute__((naked)) void CoreLibrary42_001449EC(u32 saved_r0, u8 *state,
                                                u32 old_cursor, u32 incoming)
{
    register u8 *context asm("r1") = state;
    register u32 value asm("r3") = incoming;
    asm volatile("mov ip, lr");
    asm volatile("bl RetailCall_08144960" : "+r"(value)
                 : "r"(context) : "r2", "lr", "cc", "memory");
    context[29] = value;
    asm volatile("bx ip");
}
