/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/081428AC.c
 * Original SHA-256: 805afb0a5979651b7a5a312805b73035597882f963c7777b7f108b50c3ced469
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Target: 56 bytes. */
u32 func_081428AC(float value)
{
    u32 result;

    if (value < 2147483648.0f)
        result = (s32)value;
    else
        result = (u32)(s32)(value + -2147483648.0f) + 0x80000000u;
    return result;
}
