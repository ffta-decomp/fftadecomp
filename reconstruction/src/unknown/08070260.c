/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08070260.c
 * Original SHA-256: c18bc0ccb21cfd00b00716f4311472f51e24e98322c5af3a09452b5053cf014e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* func_08070260: [0x08070260, 0x080702E8), 136 bytes */

void func_08070260(u16 *src, u16 *dst, u8 denominator, u8 numerator)
{
    u8 i;

    for (i = 0; i < 16; i++) {
        dst[i] = ((((src[i] >> 10) & 0x1F) * numerator / denominator) << 15)
               + ((((src[i] >> 5) & 0x1F) * numerator / denominator) << 5)
               + ((src[i] & 0x1F) * numerator / denominator);
    }
}
