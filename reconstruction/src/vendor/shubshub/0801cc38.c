#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801CC38.c; original SHA256 d8a94fb37a61366a3818846c7313c8e99e0f1f44809944aecdd1f96760837e95; original notices retained; no additional license grant. */
#define MAP_STATE_ADDRESS 0x02007F10
typedef struct {
    u32 unknown_00;
    u8 *entries;
    u8 width;
} MapState;

s16 func_0801CC38(u8 column, u8 row, u8 mode)
{
    MapState *state = (MapState *)MAP_STATE_ADDRESS;
    s32 offset = row * state->width;
    u8 *entries;
    s16 height;

    offset *= 2;
    entries = state->entries + offset;
    entries += column * 2;
    height = entries[0];
    if (!(mode & 1) && (entries[1] & 2))
        height--;
    return height;
}
