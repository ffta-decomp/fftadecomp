/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802ACD4.c
 * Original SHA-256: 6825c82c6b445b55b517d29403b2e8e899260730e5f1ec7f53158dd94893acdb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 *tiles;
    u8 unknown_10[5];
    u8 width;
    u8 unknown_16[9];
    u8 palette;
} Window;

/* Complete target: [0x0802ACD4, 0x0802AD54), 128 bytes, 62 instructions. */
void func_0802ACD4(Window *window, s8 row, u8 palette, u8 column, u8 length)
{
    u16 rowIndex = row * 2;
    u16 *tiles = window->tiles + column + rowIndex * window->width;
    s32 i;
    s32 j;

    if (palette == 0xFF)
        palette = window->palette;
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < length; j++)
            tiles[j] = (tiles[j] & 0xFFF) | (palette << 12);
        tiles += window->width;
    }
}
