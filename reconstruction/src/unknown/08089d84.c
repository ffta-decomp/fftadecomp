/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08089D84.c
 * Original SHA-256: 442071b765005d5c742fa0071ba8e426cde180d47300562990e8b7e461835b82
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

struct TileBuffer {
    u8 unknown_00[0x18];
    u16 *tiles;
    u8 unknown_1C[0xC];
    u8 width;
};

struct Point {
    s8 x;
    s8 y;
};

struct Rectangle {
    s32 x : 8;
    s32 y : 8;
    s32 width : 8;
    s32 height : 8;
};

static inline void copy_row(u16 *source, u16 *destination, s8 width)
{
    int column;

    for (column = 0; column < width; column++)
        destination[column] = source[column];
}

void func_08089D84(struct TileBuffer *source, struct TileBuffer *destination,
                   struct Point origin, struct Rectangle rectangle)
{
    int row;

    for (row = 0; row < rectangle.height; row++) {
        u16 *source_row = source->tiles + origin.x
            + (origin.y + row) * source->width;
        u16 *destination_row = destination->tiles + rectangle.x
            + (rectangle.y + row) * destination->width;
        int width = rectangle.width;

        copy_row(source_row, destination_row, width);
    }
}
