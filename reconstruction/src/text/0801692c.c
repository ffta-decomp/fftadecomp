#include "ffta/types.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801692C.c; SHA256 51aa0c893ac621ff3e7ff675387f47d6e616824de564de617334839e0f086142; upstream contributors; original notices retained; no additional license grant inferred. */

enum { TEXT_TILE_FLIP_HORIZONTAL = 0x400, TEXT_TILE_FLIP_VERTICAL = 0x800,
       TEXT_TILE_FLIP_BOTH = 0xC00 };

/* 0x0801692C .. 0x08016A08: 220 bytes.
 * Write the corner tile to the four corners of the rectangle (flip bits
 * 0, 0x400, 0x800, 0xC00) and the fill tile to every other cell. */
void DrawTextFrameWithFlippedCorners(void *destination, u8 width, u8 height, u16 flags,
                   u8 stride, u16 corner_tile, u16 fill_tile, u8 palette)
    __asm__("func_0801692C");

void DrawTextFrameWithFlippedCorners(void *destination, u8 width, u8 height, u16 flags,
                   u8 stride, u16 corner_tile, u16 fill_tile, u8 palette)
{
    u16 *buffer;
    u16 tile;
    u16 right;
    u16 bottom_offset;
    s32 row;
    s32 x;

    if (width < 2 || height < 2)
        return;

    buffer = destination;
    tile = corner_tile + (palette << 12);
    right = width - 1;
    bottom_offset = (height - 1) * stride;
    buffer[0] = tile;
    buffer[right] = tile + TEXT_TILE_FLIP_HORIZONTAL;
    buffer[bottom_offset] = tile + TEXT_TILE_FLIP_VERTICAL;
    (buffer + right)[bottom_offset] = tile + TEXT_TILE_FLIP_BOTH;

    tile = fill_tile + (palette << 12);
    for (x = 1; x < width - 1; x++) {
        buffer[x] = tile;
        buffer[bottom_offset + x] = tile;
    }

    buffer += stride;
    for (row = height - 2; row != 0; row--) {
        for (x = 0; x < width; x++)
            buffer[x] = tile;
        buffer += stride;
    }
}
