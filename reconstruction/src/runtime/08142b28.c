#include "ffta/types.h"
extern void DivideByZeroHook(void);
static __inline__ __attribute__((noreturn)) void ReturnSmallRemainder(u32 value)
{
    register u32 result asm("r0") = value;
    asm volatile ("mov pc, lr" : : "r"(result));
}
static __inline__ __attribute__((noreturn)) void ReturnFramedRemainder(u32 value)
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

/* Original192B unsigned remainder. The final partial nibble needs its own
 * rotated subtraction markers and restoration, unlike the quotient routine.
 * C retains bounds, divisor scaling, mask construction and correction values; each final rotate is a real ROR.
 * The arithmetic packets have only internal labels and truthful register
 * effects. The conditional frame-exit packet returns the original caller
 * when no correction is needed; otherwise it falls through without SP change. */
__attribute__((naked))
u32 CompilerUnsignedRemainder(u32 dividend, u32 denominator)
{
    register u32 remainder asm("r0") = dividend;
    register u32 divisor asm("r1") = denominator;
    register u32 corrections asm("r2");
    register u32 bit asm("r3");
    register u32 last_bit asm("r12");
    register u32 limit asm("r4");
    register u32 high_bits asm("r4");
    if (divisor == 0)
        goto divide_zero;
    bit = 1;
    asm volatile ("" : "+r"(bit));
    if (remainder >= divisor)
        goto save_frame;
    ReturnSmallRemainder(remainder);
save_frame:
    asm volatile ("push {r4}" : : "r"(remainder), "r"(divisor), "r"(bit) : "memory");
    limit = 1;
    asm ("" : "+r"(limit));
    limit <<= 28;
scale_by_nibble:
    if (divisor >= limit) goto scale_by_bit_begin;
    if (divisor >= remainder) goto scale_by_bit_begin;
    divisor <<= 4;
    bit <<= 4;
    goto scale_by_nibble;
scale_by_bit_begin:
    limit <<= 3;
scale_by_bit:
    if (divisor >= limit) goto remainder_kernel;
    if (divisor >= remainder) goto remainder_kernel;
    divisor <<= 1;
    bit <<= 1;
    goto scale_by_bit;
remainder_kernel:
    asm volatile (
        "1:\n\tmov %2, #0\n\tcmp %0, %1\n\tbcc 2f\n\tsub %0, %0, %1\n"
        "2:\n\tlsr r4, %1, #1\n\tcmp %0, r4\n\tbcc 3f\n\tsub %0, %0, r4\n\t"
        "mov %4, %3\n\tmov r4, #1\n\tror %3, r4\n\torr %2, %3\n\tmov %3, %4\n"
        "3:\n\tlsr r4, %1, #2\n\tcmp %0, r4\n\tbcc 4f\n\tsub %0, %0, r4\n\t"
        "mov %4, %3\n\tmov r4, #2\n\tror %3, r4\n\torr %2, %3\n\tmov %3, %4\n"
        "4:\n\tlsr r4, %1, #3\n\tcmp %0, r4\n\tbcc 5f\n\tsub %0, %0, r4\n\t"
        "mov %4, %3\n\tmov r4, #3\n\tror %3, r4\n\torr %2, %3\n\tmov %3, %4\n"
        "5:\n\tmov %4, %3\n\tcmp %0, #0\n\tbeq 6f\n\tlsr %3, %3, #4\n\t"
        "beq 6f\n\tlsr %1, %1, #4\n\tb 1b\n6:"
        : "+r"(remainder), "+r"(divisor), "=r"(corrections), "+r"(bit), "=h"(last_bit)
        : : "r4", "cc");
    high_bits = 14;
    asm ("" : "+r"(high_bits));
    high_bits <<= 28;
    /* Actual AND/BNE plus early saved-R4 return, all inside one packet. */
    asm volatile ("and %0, %1\n\tbne 1f\n\tpop {r4}\n\tmov pc, lr\n1:"
                  : "+r"(corrections), "+r"(high_bits)
                  : "r"(remainder) : "cc", "memory");
    {
        register u32 pattern asm("r3") = last_bit;
        register u32 rotation asm("r4") = 3;
        asm ("" : "+r"(rotation));
        asm ("ror %0, %1" : "+r"(pattern) : "r"(rotation) : "cc");
        asm volatile ("tst %2, %3\n\tbeq 1f\n\tlsr r4, %1, #3\n\tadd %0, %0, r4\n1:"
                      : "+r"(remainder) : "r"(divisor), "r"(corrections), "r"(pattern) : "r4", "cc");
    }
    {
        register u32 pattern asm("r3") = last_bit;
        register u32 rotation asm("r4") = 2;
        asm ("" : "+r"(rotation));
        asm ("ror %0, %1" : "+r"(pattern) : "r"(rotation) : "cc");
        asm volatile ("tst %2, %3\n\tbeq 1f\n\tlsr r4, %1, #2\n\tadd %0, %0, r4\n1:"
                      : "+r"(remainder) : "r"(divisor), "r"(corrections), "r"(pattern) : "r4", "cc");
    }
    {
        register u32 pattern asm("r3") = last_bit;
        register u32 rotation asm("r4") = 1;
        asm ("" : "+r"(rotation));
        asm ("ror %0, %1" : "+r"(pattern) : "r"(rotation) : "cc");
        asm volatile ("tst %2, %3\n\tbeq 1f\n\tlsr r4, %1, #1\n\tadd %0, %0, r4\n1:"
                      : "+r"(remainder) : "r"(divisor), "r"(corrections), "r"(pattern) : "r4", "cc");
    }
    ReturnFramedRemainder(remainder);
divide_zero:
    ReturnDivideByZero();
}
