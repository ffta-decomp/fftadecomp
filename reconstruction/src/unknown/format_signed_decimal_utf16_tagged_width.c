/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002F34.c
 * Original SHA-256: 6cfcab4e1efc0cd08e51c6c63632bddb768a108e432caf8318a641ff043a2608
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Right-aligned signed decimal tiles with a fixed-width sign field. */
void func_08002F34(s16 value, u16 *text, u16 attributes, u8 width)
{
    u8 sign;
    u16 sign_tile;
    s32 remaining;

    if (value < 0) {
        value = -value;
        sign = '-';
    } else {
        sign = ' ';
    }
    text += width;
    *text-- = 0;
    remaining = width;
    sign_tile = sign | attributes;
    do {
        *text-- = (value % 10 + '0') | attributes;
        remaining--;
        value /= 10;
    } while (value != 0);
    *text-- = sign_tile;
    while (--remaining != 0)
        *text-- = ' ' | attributes;
}
