#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080D8D18.c; SHA256 9457cfa5cfaf5a8344a0cf3c6942811cce2856e3b2a227a1baced9ba57380333; upstream contributors; original notices retained; no additional license grant inferred. */

extern u8 func_0801CC18(u8 column, u8 row);
extern void func_0801CA78(s16 first, s16 second, s16 third,
                         s16 *first_output, s16 *second_output,
                         s16 *third_output);
extern void func_080A92E4(s32 mode, s32 x, s32 height, s32 y, s32 effect);

/* Complete target: [0x080D8D18, 0x080D8D76), 94 bytes. */
void func_080D8D18(u8 column, u8 row)
{
    s16 x, height, y;
    u8 tile_height;

    tile_height = func_0801CC18(column, row);
    func_0801CA78(column, tile_height, row, &x, &height, &y);
    func_080A92E4(0, x, height, y, 0x15);
}
