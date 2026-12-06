#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08002E4C.c; original SHA256 fa043eb34c8d6bc8b94ceab6aa539c6b4ecac9c4d922eff99d8addc6944a6e0f; original notices retained; no additional license grant. */

/* Complete [0x08002E4C, 0x08002ECA): 126 bytes. */
void func_08002E4C(s16 value, u16 *output, u16 flags)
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
        *output-- = (value % 10 + '0') | flags;
        remaining--;
        value /= 10;
    } while (value);
    *output-- = sign | flags;
    remaining--;
    while (remaining) {
        *output-- = ' ' | flags;
        remaining--;
    }
}
