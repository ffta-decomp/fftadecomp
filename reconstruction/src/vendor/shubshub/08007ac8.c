#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08007AC8.c; original SHA256 0d3e02ec5b8c2a5eec935f05e97436b6ffb4993f8ac7578e9f8f72c2776661a9; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x14];
    s16 remaining;
} TransitionState;

/* 0x08007AC8..0x08007ACE: 6 bytes. */
s16 func_08007AC8(const TransitionState *state)
{
    return state->remaining;
}
