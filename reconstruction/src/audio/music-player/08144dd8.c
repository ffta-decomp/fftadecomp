/* Adapted from shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d
 * Parked/08144DD8/08144DD8.c, J Lynn/upstream contributors.
 * Original leaf ABI: R4=channel, R5=track, scratch R0-R3, return LR.
 * C expresses both gain formulas and unsigned clamps. Explicit ABI loads,
 * stores and return emit 20B, all declared mixed, never pure C.
 */
#include "abi/upstream/shubshub/headers-6765b013491ac075-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/08144DD8/08144DD8.c; original notices retained, no additional license grant. */
__attribute__((naked)) void func_08144DD8(void)
{
    register s32 volume asm("r1");
    register s32 balance asm("r2");
    register s32 weighted asm("r3");
    register s32 value asm("r0");
    /* Defined outputs: real channel volume and signed pan loads, not empty
     * output operands. Original custom ABI pointers R4/R5 are preserved. */
    asm volatile("ldrb %0, [r4, #18]\n\tmovs r0, #20\n\tldrsb %1, [r4, r0]"
        : "=l"(volume), "=l"(balance) : : "r0", "cc", "memory");
    weighted=128;
    /* The actual constant and destructive sum have distinct R3 definitions. */
    asm("" : "+r"(weighted));
    weighted+=balance;
    asm("" : "+r"(weighted));
    weighted*=volume;
    /* Loading the gain and consuming the actual weighted C value is the
     * register-ABI bridge; its load/multiply are 4 emitted bytes. */
    asm volatile("ldrb %0, [r5, #16]\n\tmul %0, %0, %1"
        : "=&l"(value) : "l"(weighted) : "cc", "memory");
    value>>=14;
    if((u32)value>255)
        value=255;
    asm volatile("strb %0, [r4, #2]" : : "l"(value) : "memory");
    weighted=127;
    /* The actual constant and destructive sum have distinct R3 definitions. */
    asm("" : "+r"(weighted));
    weighted-=balance;
    asm("" : "+r"(weighted));
    weighted*=volume;
    asm volatile("ldrb %0, [r5, #17]\n\tmul %0, %0, %1"
        : "=&l"(value) : "l"(weighted) : "cc", "memory");
    value>>=14;
    if((u32)value>255)
        value=255;
    asm volatile("strb %0, [r4, #3]" : : "l"(value) : "memory");
    asm volatile("bx lr");
}
