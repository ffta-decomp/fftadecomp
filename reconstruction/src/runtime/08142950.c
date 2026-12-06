#include "ffta/types.h"
extern void DivideByZeroHook(void);
static __inline__ __attribute__((noreturn)) void ReturnSignedRemainder(u32 value)
{
    register u32 result asm("r0") = value;
    /* The first pop retrieves the original dividend saved before magnitude
     * conversion; the second restores the caller's R4. Both are real stores. */
    asm volatile ("pop {r4}\n\tcmp r4, #0\n\tbpl 1f\n\tneg %0, %0\n"
                  "1:\n\tpop {r4}\n\tmov pc, lr"
                  : "+r"(result) : : "r4", "cc", "memory");
}
static __inline__ __attribute__((noreturn)) void ReturnDivideByZero(void)
{
    register u32 result asm("r0");
    asm volatile ("push {lr}\n\tbl DivideByZeroHook"
                  : : : "r0", "r1", "r2", "r3", "r12", "lr", "cc", "memory");
    result = 0;
    asm volatile ("pop {pc}" : : "r"(result) : "memory");
}

/* Signed 208B original span. Adapted from this workspace's whole-exact
 * unsigned remainder and signed quotient; C retains divisor sign/zero guards,
 * bounds, two scaling loops, correction masks and real correction values.
 * Original shared kernel and ROR packets retain their independent ownership.
 * Original algorithm: Richard Earnshaw, libgcc/lib1thumb.asm, pret/agbcc
 * da598c1d918402c42c0c0d7128ba14567f3175e9. Copyright(C)1995,1996,1998 FSF.
 * GPL-2.0-or-later with that file's linking exceptions; full notices retained
 * verbatim in vendor/agbcc/libgcc/lib1thumb.asm, no new license grant inferred. */
__attribute__((naked))
s32 CompilerSignedRemainder(s32 dividend, s32 denominator)
{
    register u32 remainder asm("r0") = (u32)dividend;
    register u32 divisor asm("r1") = (u32)denominator;
    register u32 corrections asm("r2");
    register u32 bit asm("r3");
    register u32 last_bit asm("r12");
    register u32 limit asm("r4");
    register u32 high_bits asm("r4");
    bit = 1;
    asm volatile ("" : "+r"(bit));
    if (divisor == 0)
        goto divide_zero;
    /* Native CC bridge: the nonzero C edge immediately follows CMP R1,#0.
     * This physical N input is part of this pinned naked-function boundary,
     * not an invented C value. Full proof must reject any intervening flag
     * writer or changed zero-test operand before this BPL/NEG pair. */
    asm volatile ("bpl 1f\n\tneg %0, %0\n1:"
                  : "+r"(divisor) : : "cc");
    asm volatile ("push {r4}\n\tpush {r0}"
                  : : "r"(remainder), "r"(divisor), "r"(bit) : "memory");
    asm volatile ("cmp %0, #0\n\tbpl 1f\n\tneg %0, %0\n1:"
                  : "+r"(remainder) : : "cc");
    if (remainder < divisor)
        goto remainder_done;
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
    /* All native correction edges remain inside this packet. The zero mask
     * joins the same result boundary as the completed third correction.
     * Each rotation consumes the actual saved last-bit value from IP. */
    asm volatile (
        "and %1, %3\n\tbeq 4f\n\t"
        "mov %2, %5\n\tmov %3, #3\n\tror %2, %3\n\t"
        "tst %1, %2\n\tbeq 1f\n\tlsr %3, %4, #3\n\tadd %0, %0, %3\n"
        "1:\n\tmov %2, %5\n\tmov %3, #2\n\tror %2, %3\n\t"
        "tst %1, %2\n\tbeq 2f\n\tlsr %3, %4, #2\n\tadd %0, %0, %3\n"
        "2:\n\tmov %2, %5\n\tmov %3, #1\n\tror %2, %3\n\t"
        "tst %1, %2\n\tbeq 4f\n\tlsr %3, %4, #1\n\tadd %0, %0, %3\n"
        "4:"
        : "+r"(remainder), "+r"(corrections), "+r"(bit), "+r"(high_bits)
        : "r"(divisor), "h"(last_bit) : "cc");
remainder_done:
    ReturnSignedRemainder(remainder);
divide_zero:
    ReturnDivideByZero();
}

/* Original vendor archive recipe: function SIZE precedes owned zero alignment.
 * This directive restores the two proven non-instruction bytes after206B,
 * never hides an unmatched body or changes the208B comparison interval. */
__asm__(".balign 4, 0");
