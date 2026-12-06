/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/081441D4.c
 * Original SHA-256: de68c82ef5c19b7353acd98c9e54be35d50c30f4345db702b9335cc4041deb97
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct FloatParts081441D4 {
    u32 kind;
    u32 sign;
    s32 exponent;
    u32 fraction;
} FloatParts081441D4;

extern void func_08143A84(const u32 *word, FloatParts081441D4 *parts);
extern s32 func_08143F44(const FloatParts081441D4 *first,
                       const FloatParts081441D4 *second);

static inline s32 parts_are_nan(const FloatParts081441D4 *parts)
{
    return parts->kind <= 1;
}

/* Complete indexed owner: 0x081441D4..0x0814421E (74 bytes). */
s32 func_081441D4(u32 first, u32 second)
{
    FloatParts081441D4 first_parts;
    FloatParts081441D4 second_parts;

    func_08143A84(&first, &first_parts);
    func_08143A84(&second, &second_parts);
    if (parts_are_nan(&first_parts) || parts_are_nan(&second_parts))
        return 1;
    return func_08143F44(&first_parts, &second_parts);
}
