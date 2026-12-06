/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08143980.c
 * Original SHA-256: dd0b408941947f6f66cb49dffad9c8df721bc03be4a0d321c00e3c6465970b02
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef unsigned long long u64;

typedef struct {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} DoubleParts;

void func_08142D34(const double *value, DoubleParts *parts);
float func_08144314(u32 kind, u32 sign, s32 exponent, u32 fraction);

float func_08143980(double value)
{
    DoubleParts parts;
    u32 fraction;

    func_08142D34(&value, &parts);
    fraction = parts.fraction >> 30;
    if (parts.fraction & 0x3FFFFFFFULL)
        fraction |= 1;
    return func_08144314(parts.kind, parts.sign, parts.exponent, fraction);
}
