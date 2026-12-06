#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080B448C.c; SHA256 53b3996ced9f445c5be14dec736ef0ffb78c819290e20fe157dfcedc4160f39a; upstream contributors; original notices retained; no additional license grant inferred. */

extern s32 func_080CA7A4(u16 entry, u8 selector);
extern u32 func_080CCD50(u16 entry, u8 selector);

/* Complete target: [0x080B448C, 0x080B44F8), 108 bytes, 50 instructions. */
u8 func_080B448C(u16 first, u16 second)
{
    u16 value4;
    s32 value;

    if (first == 0) {
        if (second == 0)
            value = 1;
        else
            value = func_080CA7A4(second, 5);
        return value;
    }
    value4 = func_080CCD50(first, 4);
    if (value4 & 0x80) {
        if (second == 0)
            value = 1;
        else
            value = func_080CA7A4(second, 5);
        return value;
    }
    if ((value4 & 0xC0) == 0)
        return value4;
    return func_080CCD50(first, 7) & 0x3F;
}
