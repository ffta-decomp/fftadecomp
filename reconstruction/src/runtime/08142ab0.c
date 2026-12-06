#include "ffta/types.h"
extern void DivideByZeroHook(void);

/* Both exits return to the original caller, never to an inline C call site. */
static __inline__ __attribute__((noreturn)) void ReturnUnsignedQuotient(u32 value)
{
    register u32 result asm("r0") = value;
    asm volatile ("pop {r4}\n\tmov pc, lr" : : "r"(result) : "memory");
}
static __inline__ __attribute__((noreturn)) void ReturnDivideByZero(void)
{
    register u32 result asm("r0");
    asm volatile ("push {lr}\n\tbl DivideByZeroHook"
                  : : : "r0", "r1", "r2", "r3", "r12", "lr", "cc", "memory");
    result = 0;
    asm volatile ("pop {pc}" : : "r"(result) : "memory");
}

/* Original120B unsigned quotient routine. C retains the two divisor-scaling
 * loops, bounds and shortcut. The contained56B four-bit kernel carries each
 * native subtraction decision and shift-zero edge without an extra flag test.
 * Its register outputs are the actual remainder/divisor/quotient/bit values;
 * it has no stack effect and no jump into a compiler label. Mixed, not pure C. */
__attribute__((naked))
u32 CompilerUnsignedDivide(u32 dividend, u32 denominator)
{
    register u32 numerator asm("r0") = dividend;
    register u32 divisor asm("r1") = denominator;
    register u32 quotient asm("r2");
    register u32 bit asm("r3");
    register u32 limit asm("r4");
    if (divisor == 0)
        goto divide_zero;
    bit = 1;
    quotient = 0;
    asm volatile ("push {r4}" : : "r"(numerator), "r"(divisor),
                  "r"(bit), "r"(quotient) : "memory");
    if (numerator < divisor)
        goto quotient_done;
    limit = 1;
    asm ("" : "+r"(limit));
    limit <<= 28;
scale_by_nibble:
    if (divisor >= limit)
        goto scale_by_bit_begin;
    if (divisor >= numerator)
        goto scale_by_bit_begin;
    divisor <<= 4;
    bit <<= 4;
    goto scale_by_nibble;
scale_by_bit_begin:
    limit <<= 3;
scale_by_bit:
    if (divisor >= limit)
        goto quotient_kernel;
    if (divisor >= numerator)
        goto quotient_kernel;
    divisor <<= 1;
    bit <<= 1;
    goto scale_by_bit;
quotient_kernel:
    asm volatile (
        "1:\n\tcmp %0, %1\n\tbcc 2f\n\tsub %0, %0, %1\n\torr %2, %3\n"
        "2:\n\tlsr r4, %1, #1\n\tcmp %0, r4\n\tbcc 3f\n\tsub %0, %0, r4\n\t"
        "lsr r4, %3, #1\n\torr %2, r4\n"
        "3:\n\tlsr r4, %1, #2\n\tcmp %0, r4\n\tbcc 4f\n\tsub %0, %0, r4\n\t"
        "lsr r4, %3, #2\n\torr %2, r4\n"
        "4:\n\tlsr r4, %1, #3\n\tcmp %0, r4\n\tbcc 5f\n\tsub %0, %0, r4\n\t"
        "lsr r4, %3, #3\n\torr %2, r4\n"
        "5:\n\tcmp %0, #0\n\tbeq 6f\n\tlsr %3, %3, #4\n\tbeq 6f\n\t"
        "lsr %1, %1, #4\n\tb 1b\n6:"
        : "+r"(numerator), "+r"(divisor), "+r"(quotient), "+r"(bit)
        : : "r4", "cc");
quotient_done:
    ReturnUnsignedQuotient(quotient);
divide_zero:
    ReturnDivideByZero();
}
