/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080071E8.c
 * Original SHA-256: f03a6352adc57b5370b15f56557c56b32b7933f579d296a6341b3e60eedf2e13
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern const s16 g_table_08149568[];

/* Complete target [0x080071E8, 0x08007234), 76 bytes. */
s16 func_080071E8(s16 degrees)
{
    s32 angle = degrees;

    while ((u32)angle > 359) {
        if (angle < 0)
            angle += 360;
        if (angle > 359)
            angle -= 360;
    }
    angle = (angle << 8) / 360;
    return g_table_08149568[angle];
}
