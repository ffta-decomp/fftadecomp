/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D8D98.c
 * Original SHA-256: dc4e8149b756c95bedc1083f2ba64caa3b631debffa1379880dc0bbaca629ba5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u16 func_0801BB94(s16 x, s16 y, u8 mode, u8 effect, u8 option);

/* 080D8D98..080D8DC0: 40 bytes, 19 instructions. */
u8 func_080D8D98(s16 x, s16 y)
{
    return func_0801BB94(x, y, 4, 16, 4) != 0;
}
