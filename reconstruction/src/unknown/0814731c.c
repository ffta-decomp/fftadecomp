#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0814731C.c; SHA256 e204b7f23d051969dffe573e435ce13790ccf4f069fd776cc8c6d2c620d1f5df; upstream contributors; original notices retained; no additional license grant inferred. */

typedef struct {
    u16 color;
    u8 unknown_02[10];
} PaletteEntry;

typedef struct PaletteTransition PaletteTransition;

extern u16 data_03003860[];
extern PaletteEntry data_03003E68[];
extern u16 func_08148384(u16 color, u16 red, u16 green, u16 blue);
extern PaletteTransition *func_08146E54(u16 start, u16 end, u16 duration, u16 mode);

/* 0x0814731C..0x081473E4 - 200 bytes including literal pool.
 * As func_081473E4, with one scale applied to all three channels. */
PaletteTransition *func_0814731C(u16 start, u16 count, u16 duration, u16 scale)
{
    u16 end = start + count - 1;
    u16 index;

    if (end > 511)
        end = 511;

    for (index = start; index <= end; index++) {
        u16 source_red = data_03003860[index] & 0x1F;
        u16 source_green = (data_03003860[index] & 0x3E0) >> 5;
        u16 source_blue = (data_03003860[index] & 0x7C00) >> 10;

        source_red = source_red > 2 ? source_red : 3;
        source_green = source_green > 2 ? source_green : 3;
        source_blue = source_blue > 2 ? source_blue : 3;

        data_03003860[index] = source_red | (source_green << 5) | (source_blue << 10);
        data_03003E68[index].color = func_08148384(data_03003860[index], scale, scale, scale);
    }

    return func_08146E54(start, end, duration, 0);
}
