/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0814432C.c
 * Original SHA-256: a27c464ab83ccac76e6de9a5ec8c78d92e110a5eb5c24bc9f5656849def65eab
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0814432C: unpack a single-precision value for double-precision packing. */
#include "abi/interfaces/08001fec_bindings.h"

typedef unsigned long long u64;

typedef struct FloatParts {
    u32 classification;
    u32 sign;
    s32 exponent;
    u32 fraction;
} FloatParts;

extern void func_08143A84(const float *, FloatParts *);
extern double func_08143958(u32, u32, s32, u64);

double func_0814432C(float value)
{
    FloatParts parts;

    func_08143A84(&value, &parts);
    return func_08143958(parts.classification, parts.sign, parts.exponent,
                         (u64)parts.fraction << 30);
}
