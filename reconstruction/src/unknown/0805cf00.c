/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0805CF00.c
 * Original SHA-256: 161a4c1e270ab67773100a1fb946990b3a812ddac6364c5417d0729a652de99d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern s32 func_081426B8(s32 numerator, s32 denominator);

/* Complete target [0x0805CF00, 0x0805CF3C): 60 bytes. */
s16 func_0805CF00(u16 start, u16 end, u16 width, u16 position)
{
    if (position >= width)
        return (s16)end;

    {
        s16 value = start;
        s16 limit = end;

        value += func_081426B8((limit - value) * position, width);
        return value;
    }
}
