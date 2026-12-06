#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/080921B0.c; original SHA256 581f6a74093844631f7dcdbb2608ebffe6729b12c40d71a58ce322478d7c3cf6; original notices retained; no additional license grant. */

typedef struct {
    u8 *scanlines;
    s16 center;
    s16 limit;
    s16 position;
    u16 unknown_0A;
    u16 mode;
} ScanlineContext;

void func_080921B0(ScanlineContext *context, s16 position)
{
    context->position = position;
}
