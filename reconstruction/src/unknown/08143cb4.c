/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/08143CB4.c
 * Original SHA-256: 02555791fbb7a0a12691898a390b0c1d04985cc7bb1557505cfb281c71b27aab
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct FloatParts {
    u32 classification;
    u32 sign;
    s32 exponent;
    u32 fraction;
};

extern void func_08143A84(const float *, struct FloatParts *);
extern struct FloatParts *func_08143B04(const struct FloatParts *,
                                      const struct FloatParts *,
                                      struct FloatParts *);
extern float func_081439C8(const struct FloatParts *);

float func_08143CB4(float first, float second)
{
    struct FloatParts left;
    struct FloatParts right;
    struct FloatParts result;

    func_08143A84(&first, &left);
    func_08143A84(&second, &right);
    right.sign ^= 1;
    return func_081439C8(func_08143B04(&left, &right, &result));
}
