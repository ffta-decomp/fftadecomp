/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/081440F0.c
 * Original SHA-256: f8c20d804583b5418b783718e5d1a9dc7dee244c7e627a8df3c4ca56e7ea78d3
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef enum
{
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} FloatCategory;

typedef struct
{
    FloatCategory category;
    u32 negative;
    s32 exponent;
    u32 significand;
} FloatParts;

void func_08143A84(const float *representation, FloatParts *parts);
int func_08143F44(FloatParts *left, FloatParts *right);

static inline int is_nan(FloatParts *parts)
{
    return parts->category == CLASS_SNAN || parts->category == CLASS_QNAN;
}

/* Complete target: 0x081440F0..0x0814413C, 76 bytes. */
int func_081440F0(float left, float right)
{
    FloatParts left_parts;
    FloatParts right_parts;

    func_08143A84(&left, &left_parts);
    func_08143A84(&right, &right_parts);
    if (is_nan(&left_parts) || is_nan(&right_parts))
        return -1;
    return func_08143F44(&left_parts, &right_parts);
}
