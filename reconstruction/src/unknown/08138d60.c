/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08138D60.c
 * Original SHA-256: c3cbb99941fcde01d8726ffe248bc83a141278897f6136282b7f44da26f15d45
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: complete [0x08138D60, 0x08138DA4), 68 bytes, 28 instructions. */
extern u8 data_02003CB0[];
extern u32 func_0813B480(u32, const void *);

u8 func_08138D60(void)
{
    u8 mask = func_0813B480(0, data_02003CB0) != 0;

    if (func_0813B480(1, data_02003CB0))
        mask |= 2;
    if (func_0813B480(2, data_02003CB0))
        mask |= 4;
    return mask;
}
