#define ADDRESS_02008168 0x02008168
#define ADDRESS_0836D4B8 0x0836D4B8

#include "ffta/unsigned_types.h"
typedef void (*BufferCallback)(void *, u32);
extern void CpuFastSet(const u32 *, void *, u32);
extern void CallBufferCallback(void *, u32, BufferCallback);

void CoreFrontier_0001D938(void)
{
    register BufferCallback *callback_cell __asm__("r2");
    u8 *state = (u8 *)ADDRESS_02008168;
    u32 fill = *(u16 *)(state + 8);
    CpuFastSet(&fill, *(void **)(state + 16), 0x01001000);
    callback_cell = (BufferCallback *)ADDRESS_0836D4B8;
    /* Preserve native callback-address lifetime before constructing arguments. */
    __asm__("" : "+r"(callback_cell));
    CallBufferCallback(state + 40, 512, *callback_cell);
    state -= 552;
    {
        register u32 previous __asm__("r1") = *(u16 *)(state + 44);
        register u32 mask __asm__("r0") = 2;
        /* Defined values retain native halfword/mask register lifetimes. */
        __asm__("" : "+r"(previous), "+r"(mask));
        *(u16 *)(state + 44) = mask | previous;
    }
}
