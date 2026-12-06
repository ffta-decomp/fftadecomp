#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08092198.c; original SHA256 809cbcf5259523391574ee6636933e00a51355c84040c83ac0b79c32d7bb5082; original notices retained; no additional license grant. */

typedef struct {
    u8 *scanlines;
    s16 center;
    s16 limit;
    s16 position;
    u16 unknown_0A;
    u16 mode;
} ScanlineContext;

void func_08092198(ScanlineContext *context, s16 center, s16 limit)
{
    context->center = center;
    context->limit = limit;
    context->position = 0;
    context->mode = 1;
}
