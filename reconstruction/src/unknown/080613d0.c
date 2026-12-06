/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080613D0.c
 * Original SHA-256: 2a42dc778697b31e39ed210f4e69a88462190ceea883699aecf975acf5b814d8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[0x14];
    u16 *tilemap;
} Graphics080613D0;

extern Graphics080613D0 data_030008B0;

/* Complete [0x080613D0, 0x0806144C): 124 bytes including literals. */
void func_080613D0(void)
{
    u16 *tilemap = data_030008B0.tilemap;
    u16 *row = tilemap + 0x153;

    row[0] = 0xd069;
    row[1] = 0xd06a;
    row[2] = 0xd06b;
    row[3] = 0xd06c;
    row[4] = 0xd06d;
    tilemap[0x173] = 0xd06e;
    tilemap[0x174] = 0xd06f;
    tilemap[0x175] = 0xd070;
    tilemap[0x176] = 0xd071;
    tilemap[0x177] = 0xd072;
}
