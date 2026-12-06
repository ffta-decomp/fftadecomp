#include "ffta/unsigned_types.h"
#define ADDRESS_0836D4B8 0x0836d4b8
#define ADDRESS_030034C0 0x030034c0
#define ADDRESS_030034D0 0x030034d0
#define ADDRESS_030034B8 0x030034b8

typedef struct DisplayStateNode {
    struct DisplayStateNode *next;
    u16 state;
    u16 unused;
} DisplayStateNode;

extern void CallR2Trampoline(void *destination, u32 length, u32 target);

/* Clear both list nodes, then activate the first node in state 11. */
void ResetDisplayStateList(void)
{
    register const u32 *clear_routine __asm__("r6") = (const u32 *)ADDRESS_0836D4B8;
    register DisplayStateNode *nodes __asm__("r4") = (DisplayStateNode *)ADDRESS_030034C0;
    u32 clear_target = *clear_routine;

    CallR2Trampoline(nodes, 16, clear_target);
    {
        register volatile u8 *flag __asm__("r1") = (volatile u8 *)ADDRESS_030034D0;
        register DisplayStateNode *volatile *head __asm__("r5");
        /* Keep the flag address load before the head address load. */
        __asm__ volatile("" : "+r"(flag));
        head = (DisplayStateNode *volatile *)ADDRESS_030034B8;
        *flag = 1;
        *head = nodes;
        clear_target = *clear_routine;
        CallR2Trampoline(nodes, 8, clear_target);
        (*head)->state = 11;
    }
}
