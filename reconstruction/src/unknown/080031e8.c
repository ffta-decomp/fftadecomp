#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080031E8.c; SHA256 613273d312a6819ab79af5698222c4151a5d3cb3d91bdb09657b214483a0fbea; upstream contributors; original notices retained; no additional license grant inferred. */

/* Target: [0x080031E8, 0x0800323A), 82 bytes, 41 instructions. */
void func_080031E8(s16 value, u8 *buffer, int width)
{
    int digit;

    buffer += width;
    *buffer-- = 0;
    do {
        *buffer-- = (digit = value & 0xf) < 10 ? digit + '0'
                                               : digit + 'A' - 10;
        width--;
    } while ((value = (value >> 4) & 0xfff) != 0);

    while (width-- != 0)
        *buffer-- = ' ';
}
