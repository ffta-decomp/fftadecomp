/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08089E1C.c
 * Original SHA-256: 826164d413b0b0e6fe2fcf4156536d0e23ef94cd932ae74a89adb739d2fa7c41
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* 0x08089E1C..0x08089EB4: 152 bytes. */
typedef struct {
    u8 unknown_00[0x1C];
    u16 *tiles;
    u8 unknown_20[8];
    u8 stride;
} TileSurface;

typedef struct {
    s8 x;
    s8 y;
} TilePoint;

typedef struct {
    s32 x : 8;
    s32 y : 8;
    s32 width : 8;
    s32 height : 8;
} TileRect;

static inline void copy_row(const u16 *source, u16 *destination, s8 width)
{
    s32 column;

    for (column = 0; column < width; ++column)
        destination[column] = source[column];
}

void func_08089E1C(TileSurface *source, TileSurface *destination,
                   TilePoint point, TileRect rect)
{
    s32 row;

    for (row = 0; row < rect.height; ++row) {
        const u16 *source_row = source->tiles + point.x
            + (point.y + row) * source->stride;
        u16 *destination_row = destination->tiles + rect.x
            + (rect.y + row) * destination->stride;
        s32 width = rect.width;

        copy_row(source_row, destination_row, width);
    }
}
