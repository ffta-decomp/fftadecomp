/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002ECC.c
 * Original SHA-256: ce294cc91f3030d8765f67cba6089d6ad922d46d4a139ff9aa5ed7a58a2bb632
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Complete [0x08002ECC, 0x08002F34): 104 bytes. */
void func_08002ECC(s16 value, u8 *output, u8 width)
{
    u8 sign;
    s32 remaining;

    if (value < 0) {
        value = -value;
        sign = '-';
    } else {
        sign = ' ';
    }
    output += width;
    *output-- = 0;
    remaining = width;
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
