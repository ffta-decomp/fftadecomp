#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/0801CBF8.c; original notices retained; no additional license grant. */
#define MAP_STATE_ADDRESS 0x02007F10
typedef struct {
    u32 unknown_00;
    u8 *entries;
    u8 width;
} MapState;

u8 *func_0801CBF8(u8 column, u8 row)
{
    MapState *state = (MapState *)MAP_STATE_ADDRESS;

    return state->entries + row * state->width * 2 + column * 2;
}
