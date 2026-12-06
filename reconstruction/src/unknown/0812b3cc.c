/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812B3CC.c
 * Original SHA-256: 4f5f0f4aa56dddbae8adb18d07d750d09f304326039356398f0db556844901c2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern s32 func_081426B8(s32 numerator, s32 denominator);
extern s16 func_08007A60(u8 angle);

/* Complete target [0x0812B3CC, 0x0812B41A), 78 bytes. */
s16 func_0812B3CC(u16 time, u16 duration, u16 start, u16 end)
{
    s16 from = start;
    s16 to = end;
    s16 weight;

    if (time >= duration)
        return to;
    weight = func_08007A60(func_081426B8(time << 6, duration));
    return from + (((to - from) * (0x100 - weight)) >> 8);
}
