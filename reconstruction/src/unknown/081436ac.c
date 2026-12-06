/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/081436AC.c
 * Original SHA-256: f3566aaa71ff44429a0464b5855eae2426c2b8c22fbda4e93f9d5b0e43121c35
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct DoubleParts {
    u32 kind;
    u32 sign;
    s32 exponent;
    u32 fraction[2];
};

extern void func_08142D34(const double *, struct DoubleParts *);
extern s32 func_08143528(const struct DoubleParts *, const struct DoubleParts *);

static inline int is_nan(const struct DoubleParts *parts)
{
    return parts->kind == 0 || parts->kind == 1;
}

s32 func_081436AC(double first, double second)
{
    struct DoubleParts first_parts;
    struct DoubleParts second_parts;

    func_08142D34(&first, &first_parts);
    func_08142D34(&second, &second_parts);
    if (is_nan(&first_parts) || is_nan(&second_parts))
        return 1;
    return func_08143528(&first_parts, &second_parts);
}
