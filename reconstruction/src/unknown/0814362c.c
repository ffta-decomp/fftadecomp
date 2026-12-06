/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0814362C.c
 * Original SHA-256: b1753675b8a2ef1ba27c1ed43fa6da58c925c00ee3d8b8895fa07d2d173ebdbd
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Five observed words shared by the unpack and comparison interfaces. */
typedef struct {
    u32 classification;
    u32 sign;
    s32 exponent;
    u32 fraction_low;
    u32 fraction_high;
} Number0814362C;

/* Conditional views from the complete entries and the by-value root transport. */
extern void func_08142D34(const double *value, Number0814362C *number);
extern s32 func_08143528(const Number0814362C *first,
                         const Number0814362C *second);

s32 func_0814362C(double first, double second)
{
    Number0814362C first_number;
    Number0814362C second_number;

    func_08142D34(&first, &first_number);
    func_08142D34(&second, &second_number);
    return func_08143528(&first_number, &second_number);
}
