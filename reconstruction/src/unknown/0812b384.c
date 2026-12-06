/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0812B384.c
 * Original SHA-256: a8c0e6ec470fbb6d79a89d3baa1988d8f8c9bb2a046baf2d9c335f12fd3becd5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern s32 func_081426B8(s32 numerator, s32 denominator);
extern s32 func_08007A4C(u8 angle);

/* Complete target [0x0812B384, 0x0812B3CC), 72 bytes. */
s16 func_0812B384(u16 time, u16 duration, u16 start, u16 end)
{
    s16 from = start;
    s16 to = end;
    s16 weight;

    if (time >= duration)
        return to;
    weight = func_08007A4C(func_081426B8(time << 6, duration));
    return from + (((to - from) * weight) >> 8);
}
