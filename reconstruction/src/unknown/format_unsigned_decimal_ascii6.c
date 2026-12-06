/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08002FB8.c
 * Original SHA-256: 59723d6f17b3d7b8ae48c78b85e691c89d55c6b1aea17bebdd7798ad962d9b0d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Six right-aligned decimal characters followed by a zero terminator. */
void func_08002FB8(s16 value, u8 *text)
{
    s32 remaining;

    text += 6;
    *text-- = 0;
    remaining = 6;
    do {
        s32 low_bit = value & 1;
        s32 half = (u16)value >> 1;
        *text-- = half % 5 * 2 + low_bit + '0';
        remaining--;
        value = half / 5;
    } while (value != 0);
    while (--remaining != -1)
        *text-- = ' ';
}
