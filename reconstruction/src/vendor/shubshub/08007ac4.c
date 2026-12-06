#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08007AC4.c; original SHA256 31562aaa09a11c87f037897d776204a236b75e1fb350bc117f9a03a5b9f292f5; original notices retained; no additional license grant. */

typedef struct {
    u8 unknown_00[0x28];
    s32 remaining;
} LineState;

/* 0x08007AC4..0x08007AC8: 4 bytes. */
s32 func_08007AC4(const LineState *state)
{
    return state->remaining;
}
