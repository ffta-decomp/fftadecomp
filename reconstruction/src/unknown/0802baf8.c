/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802BAF8.c
 * Original SHA-256: c406cd7343d33f86970491fc6fb8e755b9a560ccaabedf99e0ed1aad03995694
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct { u8 bytes[0x20]; } TileRow;
typedef struct { TileRow rows[4][2]; } InterleavedBlock;
typedef struct { TileRow lanes[2][4]; } PlanarBlock;

extern void (*data_0836D4BC)(void *destination, const void *source, u32 size);

/* Complete [0x0802BAF8,0x0802BB70): 120 bytes. */
void func_0802BAF8(PlanarBlock *destination, const InterleavedBlock *source)
{
    s32 block;
    for (block = 0; block < 3; block++) {
        s32 row;
        for (row = 0; row < 4; row++) {
            data_0836D4BC(&destination->lanes[0][row],
                          &source->rows[row][0], sizeof(TileRow));
            data_0836D4BC(&destination->lanes[1][row],
                          &source->rows[row][1], sizeof(TileRow));
        }
        source++;
        destination++;
    }
}
