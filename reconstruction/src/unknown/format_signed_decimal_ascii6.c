/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002DE8.c
 * Original SHA-256: 905cc6479fcd3ea27993949842a79a3c5c288330f983de002b6c5f5a6167e0c2
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x08002DE8, 0x08002E4C): 100 bytes. */
void func_08002DE8(s16 value, u8 *output)
{
    u8 sign;
    s32 remaining;

    if (value < 0) {
        value = -value;
        sign = '-';
    } else {
        sign = ' ';
    }
    output += 6;
    *output-- = 0;
    remaining = 6;
    do {
        *output-- = value % 10 + '0';
        remaining--;
        value /= 10;
    } while (value);
    *output-- = sign;
    remaining--;
    while (remaining) {
        *output-- = ' ';
        remaining--;
    }
}
