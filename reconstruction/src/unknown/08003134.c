#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08003134.c; SHA256 edeee57794b908f3f19cd5adb61a92b4ec35472bdc88e3a9c45fb9ba736f2a82; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: [0x08003134, 0x08003188), 84 bytes, 42 instructions. */
void func_08003134(s16 value, u8 *buffer)
{
    int remaining;
    int digit;

    buffer += 6;
    *buffer-- = 0;
    remaining = 6;
    do {
        *buffer-- = (digit = value & 0xf) < 10 ? digit + '0'
                                               : digit + 'A' - 10;
        remaining--;
    } while ((value = (value >> 4) & 0xfff) != 0);

    while (remaining-- != 0)
        *buffer-- = ' ';
}
