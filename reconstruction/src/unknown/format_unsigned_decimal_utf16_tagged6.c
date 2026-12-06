/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08003014.c
 * Original SHA-256: 2aad3584ffcf59ab0b54bde268c8db8141bee6862b36c0748cf18cc9c69b9696
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Six right-aligned decimal tiles followed by a zero terminator. */
void func_08003014(s16 value, u16 *text, u16 attributes)
{
    s32 remaining;

    text += 6;
    *text-- = 0;
    remaining = 6;
    do {
        s32 low_bit = value & 1;
        s32 half = (u16)value >> 1;
        *text-- = (half % 5 * 2 + low_bit + '0') | attributes;
        remaining--;
        value = half / 5;
    } while (value != 0);
    while (--remaining != -1)
        *text-- = ' ' | attributes;
}
