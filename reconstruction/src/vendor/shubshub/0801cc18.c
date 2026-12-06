#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/0801CC18.c; original SHA256 189d1660d847bc89a8874ecc68ea562040b7803f34229832d88a9a27545e6ab3; original notices retained; no additional license grant. */
#define MAP_STATE_ADDRESS 0x02007F10
typedef struct {
    u32 unknown_00;
    u8 *entries;
    u8 width;
} MapState;

u8 func_0801CC18(u8 column, u8 row)
{
    MapState *state = (MapState *)MAP_STATE_ADDRESS;
    s32 offset = state->width;
    u8 *entries;

    offset *= row;
    offset *= 2;
    entries = state->entries + offset;
    entries += column * 2;
    return entries[0];
}
