/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0814379C.c
 * Original SHA-256: 05b2980bf6656a4620f8c285c5e35fd1f5bcac623c39667594679fa4cb23f7ee
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: complete [0x0814379C, 0x081437EA), 78 bytes. */
typedef struct {
    u32 classification;
    u32 sign;
    s32 exponent;
    u32 fraction_low;
    u32 fraction_high;
} Number;

extern void func_08142D34(const double *value, Number *number);
extern s32 func_08143528(const Number *first, const Number *second);

static inline s32 number_is_nan(const Number *number)
{
    s32 result = 0;

    if (number->classification <= 1)
        result = 1;
    return result;
}

s32 func_0814379C(double first, double second)
{
    Number first_number;
    Number second_number;

    func_08142D34(&first, &first_number);
    func_08142D34(&second, &second_number);
    if (number_is_nan(&first_number) || number_is_nan(&second_number))
        return 1;
    return func_08143528(&first_number, &second_number);
}
