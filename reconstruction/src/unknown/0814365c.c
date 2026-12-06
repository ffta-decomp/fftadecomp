/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0814365C.c
 * Original SHA-256: ffb81c86edc1d801e9fd67c2a244e203b1c0b00eac12510eb456cd8a7d15e01e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: complete [0x0814365C, 0x081436AA), 78 bytes. */
typedef struct {
    u32 classification;
    u32 sign;
    s32 exponent;
    u32 fraction_low;
    u32 fraction_high;
} Number0814365C;

extern void func_08142D34(const double *value, Number0814365C *number);
extern s32 func_08143528(const Number0814365C *first,
                         const Number0814365C *second);

static inline s32 number_is_nan(const Number0814365C *number)
{
    s32 result = 0;

    if (number->classification <= 1)
        result = 1;
    return result;
}

s32 func_0814365C(double first, double second)
{
    Number0814365C first_number;
    Number0814365C second_number;

    func_08142D34(&first, &first_number);
    func_08142D34(&second, &second_number);
    if (number_is_nan(&first_number) || number_is_nan(&second_number))
        return 1;
    return func_08143528(&first_number, &second_number);
}
