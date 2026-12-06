/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08143930.c
 * Original SHA-256: 34044b9c98271b3fb102886f05c68d544420dffb8d7826a82f7e64bed25c80bd
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct NumberParts08143930 {
    u32 kind;
    u32 sign;
    s32 exponent;
    u32 fraction_low;
    u32 fraction_high;
} NumberParts08143930;

extern void func_08142D34(const double *, NumberParts08143930 *);
extern double func_08142BE8(const NumberParts08143930 *);

/* Complete indexed owner:0x08143930..0x08143958. */
double func_08143930(double value)
{
    NumberParts08143930 parts;

    func_08142D34(&value, &parts);
    parts.sign = !parts.sign;
    return func_08142BE8(&parts);
}
