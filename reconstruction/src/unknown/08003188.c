#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08003188.c; SHA256 d703319fa332092725d296e55b152836e98171671e715f06e570877b1b1273b0; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: [0x08003188, 0x080031E8), 96 bytes, 48 instructions. */
void func_08003188(s16 value, u16 *buffer, u16 attributes)
{
    int remaining;
    int digit;

    buffer += 6;
    *buffer-- = 0;
    remaining = 6;
    do {
        *buffer-- = ((digit = value & 0xf) < 10 ? digit + '0'
                                                : digit + 'A' - 10) | attributes;
        remaining--;
    } while ((value = (value >> 4) & 0xfff) != 0);

    while (remaining-- != 0)
        *buffer-- = ' ' | attributes;
}
