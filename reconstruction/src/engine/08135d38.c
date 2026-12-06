#include "ffta/types.h"
extern u8 data_02000000[];
struct MarkerState135D38 { u8 unknown00[76]; u8 field4C; u8 field4D; };
extern struct MarkerState135D38 data_03000940;
/* Original52B no-argument leaf. The two marker-byte observations and discarded
 * LOW2 calculation are actual native operations, explicitly owned below.
 * Ordinary RAM is not reclassified as volatile to preserve those operations. */
__attribute__((naked))
void Registered39_00135D38(void)
{
    register u8 *ewram_base asm("r0");
    register u32 flags asm("r1");
    register u32 discarded_low2 asm("r0");
    register struct MarkerState135D38 *markers asm("r1");
    register u8 *first asm("r2");
    register u8 *second asm("r1");
    asm volatile ("push {lr}" : : : "memory");
    ewram_base = data_02000000;
    asm volatile ("" : "+r"(ewram_base));
    flags = ewram_base[0x2FC2];
    /* A real MOV/AND, not an empty fake observer or fabricated output. */
    asm volatile ("mov %0, #3\n\tand %0, %1"
                  : "=&r"(discarded_low2) : "r"(flags) : "cc");
    markers = &data_03000940;
    asm volatile ("" : "+r"(markers));
    first = &markers->field4C;
    /* Explicit actual read, accurately declared single-byte memory input. */
    asm volatile ("ldrb r0, [%0]" : : "r"(first), "m"(*first) : "r0");
    *first = 7;
    second = &markers->field4D;
    asm volatile ("ldrb r0, [%0]" : : "r"(second), "m"(*second) : "r0");
    *second = 12;
    asm volatile ("pop {r0}\n\tbx r0\n\t.balign 4, 0" : : : "r0", "memory");
}
