/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801B73C.c
 * Original SHA-256: 47c8cebc6eb1fb1521f236cf79f9eb441ab4f34e59a5330a254c749eef6e885b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0801B73C..0801B796: 90 bytes. */
struct Rectangle {
    u8 left;
    u8 unknown_01;
    u8 top;
    u8 unknown_03;
    s16 right;
    s16 bottom;
};

struct TileMap {
    u16 tiles[64 * 64];
};

extern u16 *func_0801AD1C(u8 layer);

void func_0801B73C(const struct Rectangle *rectangle, u8 layer, u16 tile)
{
    struct TileMap *map = (struct TileMap *)func_0801AD1C(layer);
    u8 y;
    u8 x;

    for (y = rectangle->top; y < rectangle->bottom && y < 64; y++) {
        for (x = rectangle->left; x < rectangle->right && x < 64; x++)
            map->tiles[y * 64 + x] = tile;
    }
}
