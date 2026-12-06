/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08058348.c
 * Original SHA-256: 56f93322332cc2f59264b34e6aca28109c3a667e4a387fb97a9dcb9b1c161d6a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x0C];
    u16 *tiles;
    u8 unknown_10[5];
    u8 stride;
    u8 unknown_16[9];
    u8 palette;
} TileWindow;

/* Complete target: [0x08058348, 0x080583C8), 128 bytes. */
void func_08058348(TileWindow *window, s8 row, u8 palette, u8 column, u8 width)
{
    u16 tileRow = row;
    u16 *tiles = window->tiles + column + tileRow * window->stride;
    int y;
    int x;

    if (palette == 0xFF)
        palette = window->palette;

    for (y = 0; y < 2; y++) {
        for (x = 0; x < width; x++)
            tiles[x] = (tiles[x] & 0x0FFF) | (palette << 12);
        tiles += window->stride;
    }
}
