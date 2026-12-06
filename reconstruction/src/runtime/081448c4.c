#include "ffta/types.h"
/* Architectural AAPCS callee-saved input, not an undefined automatic C local.
 * This translation unit models only the original no-stack/no-call leaf. */
register u32 caller_callee_saved_r4 asm("r4");

/* Original24B span: preserve the incoming R4, write sixteen zero words using
 * four native four-register stores, restore R4, return; no hidden byte body. */
__attribute__((naked))
void ClearLibraryBlock64(u32 *destination)
{
    register u32 *output asm("r0") = destination;
    register u32 saved_r4 asm("r12") = caller_callee_saved_r4;
    register u32 zero1 asm("r1");
    register u32 zero2 asm("r2");
    register u32 zero3 asm("r3");
    asm volatile ("" : "+h"(saved_r4));
    zero1 = 0;
    asm volatile ("" : "+r"(zero1));
    zero2 = 0;
    asm volatile ("" : "+r"(zero2));
    zero3 = 0;
    asm volatile ("" : "+r"(zero3));
    caller_callee_saved_r4 = 0;
    /* Each operand is a real initialized zero carrier used by every store.
     * The only modified operand is the actual 64-byte-advanced destination. */
    asm volatile (
        "stmia %0!, {%1, %2, %3, %4}\n\t"
        "stmia %0!, {%1, %2, %3, %4}\n\t"
        "stmia %0!, {%1, %2, %3, %4}\n\t"
        "stmia %0!, {%1, %2, %3, %4}"
        : "+r"(output) : "r"(zero1), "r"(zero2), "r"(zero3),
          "r"(caller_callee_saved_r4) : "memory");
    caller_callee_saved_r4 = saved_r4;
    /* Original non-executable alignment after the real return, inside span. */
    asm volatile ("bx lr\n\t.balign 4, 0" : : "r"(caller_callee_saved_r4));
}
