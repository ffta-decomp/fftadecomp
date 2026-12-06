/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804018C.c
 * Original SHA-256: 1bf04a5ba9203c5a12d0cfbf3b4b43f581a0f112bb7a2543640491d1381be5a7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0xC];
    u16 *tiles;
    u8 unknown_10[5];
    u8 width;
    u8 unknown_16;
    u8 height;
    u8 unknown_18[4];
    u16 first_tile;
    u8 unknown_1E;
    u8 palette;
} TilePanel;

/* Complete target: 0x0804018C..0x080401F2, 102 bytes. */
void func_0804018C(TilePanel *panel)
{
    u16 *row;
    u16 tile;
    s32 width, rows, x;

    row = panel->tiles;
    tile = (panel->palette << 12) + panel->first_tile;
    width = panel->width;
    rows = panel->height;

    for (; rows != 0; rows--)
    {
        for (x = 0; x < width; x++)
        {
            u16 *destination = row + x;

            *destination = tile++;
            destination[panel->width] = tile++;
        }
        row += panel->width * 2;
    }
}
