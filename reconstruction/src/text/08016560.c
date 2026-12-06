#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08016560.c; SHA256 d0ea539ca135207478478ceb8ed532bbc78580de831a7ba3cd0e25324141d80c; upstream contributors; original notices retained; no additional license grant inferred. */

/* 0x08016560 .. 0x080165C4: 100 bytes.
 * Fill rows 2 .. height - 2 of a buffer of stride-tile rows: width cells
 * per row, each fill_tile + (palette << 12).  Nothing is drawn unless
 * width >= 2 and height >= 4; flags is not read. */
void FillTextFrameInteriorRows(void *destination, u8 width, u8 height, u16 flags,
                   u8 stride, u16 fill_tile, u8 palette)
    __asm__("func_08016560");

void FillTextFrameInteriorRows(void *destination, u8 width, u8 height, u16 flags,
                   u8 stride, u16 fill_tile, u8 palette)
{
    u16 *buffer;
    u16 tile;
    u16 rows;
    u16 columns;
    s32 row;
    s32 x;

    if (width < 2 || height < 4)
        return;

    buffer = destination;
    columns = width;
    buffer += stride * 2;
    rows = height - 3;
    tile = fill_tile + (palette << 12);
    for (row = rows; row != 0; row--) {
        for (x = 0; x < columns; x++)
            buffer[x] = tile;
        buffer += stride;
    }
}
